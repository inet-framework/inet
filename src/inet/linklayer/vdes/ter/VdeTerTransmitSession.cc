// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragmentSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

namespace {

constexpr int historyFrames = 3;
constexpr int maxOutstanding = historyFrames * VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS;
constexpr unsigned maxTransmissions = 4;

int getFragmentCapacity(uint8_t linkId)
{
    return physicallayer::getVdesPhyMode(linkId).informationBytes - 4 - VdeTerDataFragmentSerializer::HEADER_BYTES;
}

} // namespace

void VdeTerMac::startTransmitSession(ShortRequest&& request, const VdeTerAssignment& assignment)
{
    if (transmitSession)
        throw cRuntimeError("A VDE-TER data association is already active");
    const auto capacity = getFragmentCapacity(assignment.linkId);
    auto segment = VdeTerUnsignedSegment::encode(nextSegmentSequence, request.payload);
    nextSegmentSequence = (nextSegmentSequence + 1) % VdeTerUnsignedSegment::SEQUENCE_SPACE;
    const auto count = (segment.size() + capacity - 1) / capacity;
    transmitSession = VdeTerTransmitSession{request.id, request.socket, request.expiry, assignment, std::move(segment),
        std::vector<VdeTerTransmitSession::Fragment>(count), {}, std::nullopt, std::nullopt};
    scheduleDataSession();
}

void VdeTerMac::finishTransmitSession(VdeServiceResult result, bool notify)
{
    if (!transmitSession)
        return;
    if (notify)
        indicate(VDE_SEND, result, transmitSession->socket, transmitSession->requestId);
    transmitSession.reset();
    uplink.reset();
    if (notify)
        scheduleShortAccess();
}

bool VdeTerMac::prepareDataFrame(int64_t frame)
{
    auto& session = *transmitSession;
    const int lane = session.grant.tdmaChannel;
    const auto& fragments = session.fragments;
    auto oldest = std::find_if(fragments.begin(), fragments.end(), [](const auto& fragment) { return !fragment.confirmed; });
    const auto first = std::distance(fragments.begin(), oldest);
    const auto limit = std::min(static_cast<int64_t>(fragments.size()), first + maxOutstanding);
    std::vector<int> due;
    for (auto index = first; index < limit; index++) {
        const auto& state = fragments[index];
        if (!state.confirmed && (state.retry || state.attempts == 0)) {
            if (static_cast<unsigned>(state.attempts) >= maxTransmissions)
                return false;
            due.push_back(index);
        }
    }

    VdeTerTransmitSession::Frame result;
    for (int position = 0; position < VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS && result.positions.size() < due.size(); position++) {
        const auto slot = VdeTerSlot::toAbsoluteSlot(frame, lane, position);
        const auto begin = clock.atSlot(slot);
        if (begin < simTime() || !permitsAssignedData(slot) ||
            !coordinator->canAccess(VdesTransmissionCoordinator::Service::TER, begin,
                begin + physicallayer::getVdesPhyMode(session.grant.linkId).getDuration()))
            continue;
        result.positions.push_back({slot, due[result.positions.size()]});
    }
    const auto unresolved = std::count_if(fragments.begin(), fragments.end(), [](const auto& fragment) { return !fragment.confirmed; });
    result.continuation = static_cast<size_t>(unresolved) > result.positions.size();
    session.frames.emplace(frame, std::move(result));
    return true;
}

void VdeTerMac::sendDataPosition(VdeTerTransmitSession::Frame& frame)
{
    auto& session = *transmitSession;
    auto& next = frame.positions.at(frame.next);
    auto& state = session.fragments[next.ordinal];
    auto fragment = makeShared<VdeTerDataFragment>();
    const auto size = frame.positions.size();
    const auto position = frame.next + 1;
    fragment->setMessageType(position == 1 ? 74 : position == size ? 76 : 75);
    fragment->setSourceId(stationId);
    fragment->setDestinationId(session.grant.controller);
    fragment->setFragmentCount(size);
    fragment->setFramePosition(position);
    fragment->setFragmentNumber(next.ordinal % 256);
    fragment->setContinueResource(position == size && frame.continuation);
    const auto capacity = getFragmentCapacity(session.grant.linkId);
    const auto offset = static_cast<size_t>(next.ordinal) * capacity;
    const auto count = std::min(static_cast<size_t>(capacity), session.segment.size() - offset);
    fragment->setPayloadArraySize(count);
    for (size_t i = 0; i < count; i++)
        fragment->setPayload(i, session.segment[offset + i]);
    fragment->setChunkLength(B(VdeTerDataFragmentSerializer::HEADER_BYTES + count));
    if (clock.atSlot(next.slot) == simTime() && permitsAssignedData(next.slot) &&
        sendFrame(fragment, session.grant.linkId, getVdeTerDataFrequency(VdeTerLeg::LOWER), "VDE-TER data fragment")) {
        next.sent = true;
        const auto used = VdeTerSlot::fromAbsoluteSlot(next.slot).frame;
        holdUsedAssignment(session.grant, used);
    }
    state.attempts++;
    state.retry = false;
    frame.next++;
}

simtime_t VdeTerMac::sessionResponseEnd(int64_t frame, int lane) const
{
    return clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame, lane, 14) + 1) + arrivalMargin;
}

simtime_t VdeTerMac::transmitSessionWake() const
{
    if (!transmitSession)
        return SimTime::getMaxTime();
    const auto& session = *transmitSession;
    auto wake = session.expiry == SIMTIME_ZERO ? SimTime::getMaxTime() : session.expiry;
    const auto board = getActiveBoard();
    if (board == nullptr || !board->value.mobileTransmit || std::get<0>(board->identity) != session.grant.controller)
        return simTime();
    const auto activation = session.grant.activation;
    const auto lane = session.grant.tdmaChannel;
    if (!session.frames.count(activation))
        wake = std::min(wake, clock.atSlot(VdeTerSlot::toAbsoluteSlot(activation, lane, 0)));
    if (session.missedSince)
        wake = std::min(wake, clock.atSlot(VdeTerSlot::toAbsoluteSlot(*session.missedSince + historyFrames, 0, 0)) + arrivalMargin);
    if (session.missingRenewal)
        wake = std::min(wake, sessionResponseEnd(*session.missingRenewal, lane));
    for (const auto& entry : session.frames) {
        const auto& row = entry.second;
        if (row.next < row.positions.size())
            wake = std::min(wake, clock.atSlot(row.positions[row.next].slot));
        if (!row.checked)
            wake = std::min(wake, sessionResponseEnd(entry.first, lane));
    }
    return wake;
}

void VdeTerMac::stepTransmitSession()
{
    if (!transmitSession)
        return;
    auto& session = *transmitSession;
    const auto now = simTime();
    const auto lane = session.grant.tdmaChannel;
    if (session.expiry != SIMTIME_ZERO && session.expiry <= now) {
        finishTransmitSession(VDE_EXPIRED, true);
        return;
    }
    const auto board = getActiveBoard();
    if (board == nullptr || !board->value.mobileTransmit || std::get<0>(board->identity) != session.grant.controller) {
        finishTransmitSession(VDE_NO_ACCESS, true);
        return;
    }
    if ((session.missingRenewal && sessionResponseEnd(*session.missingRenewal, lane) <= now) ||
        (session.missedSince && clock.atSlot(VdeTerSlot::toAbsoluteSlot(*session.missedSince + historyFrames, 0, 0)) + arrivalMargin <= now)) {
        finishTransmitSession(VDE_NO_ACK, true);
        return;
    }
    const auto activation = session.grant.activation;
    if (!session.frames.count(activation) && clock.atSlot(VdeTerSlot::toAbsoluteSlot(activation, lane, 0)) <= now &&
        !prepareDataFrame(activation)) {
        finishTransmitSession(VDE_NO_ACK, true);
        return;
    }
    for (auto& entry : session.frames) {
        const auto frame = entry.first;
        auto& current = entry.second;
        if (current.next < current.positions.size() && clock.atSlot(current.positions[current.next].slot) <= now)
            sendDataPosition(current);
        if (!current.checked && sessionResponseEnd(frame, lane) <= now) {
            current.checked = true;
            if (!current.acknowledgment && !session.missedSince)
                session.missedSince = frame;
        }
    }
    const auto currentFrame = VdeTerSlot::fromAbsoluteSlot(clock.slotAt(now)).frame;
    session.frames.erase(session.frames.begin(), session.frames.lower_bound(std::min(currentFrame - historyFrames, activation)));
}

void VdeTerMac::processSessionResponse(const VdeTerAcknowledgment *ack, const VdeTerResourceAllocation *renewal, int64_t slot)
{
    if (!transmitSession)
        return;
    auto& session = *transmitSession;
    const auto& grant = session.grant;
    const auto opportunity = getVdeTerOpportunity(VdeTerMap::CONTROLLED_SIMPLEX, slot);
    const auto frame = opportunity.slot.frame;
    const auto current = session.frames.find(frame);
    if (current == session.frames.end() || current->second.checked || opportunity.function != VdeTerSlotFunction::DSCH ||
        opportunity.logicalChannel != grant.receiveChannel)
        return;

    const auto acceptsRenewal = renewal != nullptr && renewal->getSourceId() == grant.controller &&
        renewal->getDestinationId() == stationId && renewal->getTransmitChannel() == grant.transmitChannel &&
        renewal->getReceiveChannel() == grant.receiveChannel && renewal->getLinkId() == grant.linkId;
    if (acceptsRenewal) {
        session.grant.activation = frame + renewal->getFrameDelay();
        session.grant.expiry = session.grant.activation + historyFrames;
        uplink = session.grant;
    }
    if (ack == nullptr || ack->getSourceId() != grant.controller || ack->getDestinationId() != stationId) {
        scheduleDataSession();
        return;
    }
    current->second.acknowledgment = true;
    session.missedSince.reset();
    for (int i = 0; i < historyFrames; i++) {
        const auto item = session.frames.find(frame - (historyFrames - 1 - i));
        if (item == session.frames.end())
            continue;
        const auto mask = ack->getNackMask(i);
        for (size_t pos = 0; pos < item->second.positions.size(); pos++) {
            const auto& location = item->second.positions[pos];
            auto& state = session.fragments[location.ordinal];
            if (location.sent && (mask & (1u << pos)) == 0) {
                state.confirmed = true;
                state.retry = false;
            }
            else if (!state.confirmed)
                state.retry = true;
        }
    }
    const auto done = std::all_of(session.fragments.begin(), session.fragments.end(), [](const auto& state) { return state.confirmed; });
    if (done)
        finishTransmitSession(VDE_SUCCESS, true);
    else if (ack->getAdaptation() == 3)
        finishTransmitSession(VDE_NO_ACK, true);
    else if (!acceptsRenewal && grant.activation <= frame)
        session.missingRenewal = frame;
    scheduleDataSession();
}

} // namespace inet::vdes::ter
