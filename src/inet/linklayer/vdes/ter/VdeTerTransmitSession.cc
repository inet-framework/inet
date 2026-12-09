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

simtime_t historyDeadline(const VdesSlotClock& clock, int64_t frame, simtime_t margin)
{
    return clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame + historyFrames, 0, 0)) + margin;
}

} // namespace

void VdeTerMac::startTransmitSession(ShortRequest&& request, const VdeTerAssignment& assignment)
{
    const auto peer = assignment.downlink ? assignment.vessel : assignment.controller;
    if ((role == Role::SHIP && !transmitSessions.empty()) || transmitSessions.count(peer))
        throw cRuntimeError("A VDE-TER data association is already active");
    auto segment = VdeTerUnsignedSegment::encode(request.segmentSequence.value_or(nextSegmentSequence), request.payload);
    if (!request.segmentSequence)
        nextSegmentSequence = (nextSegmentSequence + 1) % VdeTerUnsignedSegment::SEQUENCE_SPACE;
    VdeTerTransmitSession session{request.id, request.socket, request.expiry,
        assignment, std::move(segment), {}, {}, {}, {}, {}, request.originalSource, {}};
    fragmentRemainingSegment(session, assignment.linkId);
    transmitSessions.emplace(peer, std::move(session));
    scheduleDataSession();
}

void VdeTerMac::finishTransmitSession(uint32_t peer, VdeServiceResult result, bool notify)
{
    const auto item = transmitSessions.find(peer);
    if (item == transmitSessions.end())
        return;
    if (notify) {
        if (item->second.originalSource != 0)
            reportRelayOutcome(item->second.originalSource, peer, result);
        else
            indicate(VDE_SEND, result, item->second.socket, item->second.requestId);
    }
    if (!item->second.grant.downlink)
        uplink.reset();
    transmitSessions.erase(item);
    if (notify)
        scheduleShortAccess();
}

bool VdeTerMac::prepareDataFrame(VdeTerTransmitSession& session, int64_t frame)
{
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
    result.linkId = session.grant.linkId;
    for (int position = 0; position < VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS && result.positions.size() < due.size(); position++) {
        const auto slot = VdeTerSlot::toAbsoluteSlot(frame, lane, position);
        const auto begin = clock.atSlot(slot);
        if (begin < simTime() || (!session.grant.downlink && !permitsAssignedData(slot)) ||
            !coordinator->canAccess(VdesTransmissionCoordinator::Service::TER, begin,
                begin + physicallayer::getVdesPhyMode(session.grant.linkId).getDuration()))
            continue;
        result.positions.push_back({slot, due[result.positions.size()]});
    }
    const auto unresolved = std::count_if(fragments.begin(), fragments.end(), [](const auto& fragment) { return !fragment.confirmed; });
    result.continuation = static_cast<size_t>(unresolved) > result.positions.size();
    if (session.grant.broadcast && result.continuation)
        return false;
    if (session.grant.downlink && result.continuation) {
        session.renewalSlot = VdeTerSlot::toAbsoluteSlot(frame, 0, VdeTerSlot::FRAME_SLOTS_PER_CHANNEL - 1);
        scheduleShortAccess();
    }
    session.frames.emplace(frame, std::move(result));
    return true;
}

void VdeTerMac::sendDataPosition(VdeTerTransmitSession& session, VdeTerTransmitSession::Frame& frame)
{
    auto& next = frame.positions.at(frame.next);
    auto& state = session.fragments[next.ordinal];
    auto fragment = makeShared<VdeTerDataFragment>();
    const auto size = frame.positions.size();
    const auto position = frame.next + 1;
    fragment->setMessageType(position == 1 ? 74 : position == size ? 76 : 75);
    fragment->setSourceId(stationId);
    fragment->setDestinationId(session.grant.broadcast ? 0 : session.peer());
    fragment->setFragmentCount(size);
    fragment->setFramePosition(position);
    fragment->setFragmentNumber(next.ordinal % 256);
    fragment->setContinueResource(position == size && frame.continuation);
    const auto offset = state.offset;
    const auto count = state.length;
    fragment->setPayloadArraySize(count);
    for (size_t i = 0; i < count; i++)
        fragment->setPayload(i, session.segment[offset + i]);
    fragment->setChunkLength(B(VdeTerDataFragmentSerializer::HEADER_BYTES + count));
    const auto frameIndex = VdeTerSlot::fromAbsoluteSlot(next.slot).frame;
    if (clock.atSlot(next.slot) == simTime() &&
        (session.grant.downlink ? frameIndex == session.grant.activation : permitsAssignedData(next.slot)) &&
        sendFrame(fragment, session.grant.linkId, frequencyOf(session.grant.dataMap), "VDE-TER data fragment")) {
        next.sent = true;
        EV_INFO << "VDE-TER request " << session.requestId << " transmitted fragment " << next.ordinal
                << " on Link ID " << static_cast<int>(session.grant.linkId) << ", attempt " << state.attempts + 1 << endl;
        holdUsedAssignment(session.grant, frameIndex);
    }
    state.attempts++;
    state.retry = false;
    frame.next++;
}

simtime_t VdeTerMac::sessionResponseEnd(int64_t frame, int lane) const
{
    return clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame, lane, 14) + 1) + arrivalMargin;
}

simtime_t VdeTerMac::transmitSessionWake(const VdeTerTransmitSession& session) const
{
    auto wake = session.expiry == SIMTIME_ZERO ? SimTime::getMaxTime() : session.expiry;
    const auto board = getSelectedBoard();
    if (session.grant.autonomous != usesAutonomousAccess() || (!session.grant.autonomous &&
        (board == nullptr || (!session.grant.downlink && !board->value.mobileTransmit) ||
            std::get<0>(board->identity) != session.grant.controller)))
        return simTime();
    const auto activation = session.grant.activation;
    const auto lane = session.grant.tdmaChannel;
    if (!session.pendingLinkId && !session.frames.count(activation))
        wake = std::min(wake, clock.atSlot(VdeTerSlot::toAbsoluteSlot(activation, lane, 0)));
    if (session.missedSince)
        wake = std::min(wake, historyDeadline(clock, *session.missedSince, arrivalMargin));
    if (session.missingRenewal)
        wake = std::min(wake, session.grant.downlink ? historyDeadline(clock, *session.missingRenewal, arrivalMargin) :
            sessionResponseEnd(*session.missingRenewal, lane));
    for (const auto& entry : session.frames) {
        const auto& row = entry.second;
        if (row.next < row.positions.size())
            wake = std::min(wake, clock.atSlot(row.positions[row.next].slot));
        if (!row.checked) {
            const auto response = session.grant.broadcast && !row.positions.empty() ?
                clock.atSlot(row.positions.back().slot) + physicallayer::getVdesPhyMode(session.grant.linkId).getDuration() :
                sessionResponseEnd(entry.first, lane);
            wake = std::min(wake, response);
        }
    }
    return wake;
}

void VdeTerMac::stepTransmitSession(VdeTerTransmitSession& session)
{
    const auto now = simTime();
    const auto lane = session.grant.tdmaChannel;
    if (session.expiry != SIMTIME_ZERO && session.expiry <= now) {
        finishTransmitSession(session.peer(), VDE_EXPIRED, true);
        return;
    }
    const auto board = getSelectedBoard();
    if (session.grant.autonomous != usesAutonomousAccess() || (!session.grant.autonomous &&
        (board == nullptr || (!session.grant.downlink && !board->value.mobileTransmit) ||
            std::get<0>(board->identity) != session.grant.controller))) {
        finishTransmitSession(session.peer(), VDE_NO_ACCESS, true);
        return;
    }
    if ((session.missingRenewal && (session.grant.downlink ? historyDeadline(clock, *session.missingRenewal, arrivalMargin) :
        sessionResponseEnd(*session.missingRenewal, lane)) <= now) ||
        (session.missedSince && historyDeadline(clock, *session.missedSince, arrivalMargin) <= now)) {
        finishTransmitSession(session.peer(), VDE_NO_ACK, true);
        return;
    }
    const auto activation = session.grant.activation;
    if (!session.pendingLinkId && !session.frames.count(activation) &&
        clock.atSlot(VdeTerSlot::toAbsoluteSlot(activation, lane, 0)) <= now &&
        !prepareDataFrame(session, activation)) {
        finishTransmitSession(session.peer(), session.grant.broadcast ? VDE_NO_ACCESS : VDE_NO_ACK, true);
        return;
    }
    for (auto& entry : session.frames) {
        const auto frame = entry.first;
        auto& current = entry.second;
        if (current.next < current.positions.size() && clock.atSlot(current.positions[current.next].slot) <= now)
            sendDataPosition(session, current);
        if (session.grant.broadcast && current.next == current.positions.size()) {
            const auto sent = std::all_of(current.positions.begin(), current.positions.end(), [](const auto& position) {
                return position.sent;
            });
            if (sent && now < clock.atSlot(current.positions.back().slot) +
                physicallayer::getVdesPhyMode(session.grant.linkId).getDuration())
                return;
            finishTransmitSession(session.peer(), sent ? VDE_SUCCESS : VDE_NO_ACCESS, true);
            return;
        }
        if (!current.checked && sessionResponseEnd(frame, lane) <= now) {
            current.checked = true;
            if (!current.acknowledgment) {
                if (!session.missedSince)
                    session.missedSince = frame;
                if (session.grant.downlink && session.grant.activation <= frame && !session.renewalSlot) {
                    if (!current.continuation)
                        for (auto& fragment : session.fragments)
                            if (!fragment.confirmed && fragment.attempts != 0)
                                fragment.retry = true;
                    session.renewalSlot = VdeTerSlot::toAbsoluteSlot(frame + 1, 0, 0);
                    scheduleShortAccess();
                }
            }
        }
    }
    const auto currentFrame = VdeTerSlot::fromAbsoluteSlot(clock.slotAt(now)).frame;
    session.frames.erase(session.frames.begin(), session.frames.lower_bound(std::min(currentFrame - historyFrames, activation)));
}

void VdeTerMac::processSessionResponse(const VdeTerAcknowledgment *ack, const VdeTerResourceAllocation *renewal,
    int64_t slot, VdeTerMap map, uint8_t linkId)
{
    if (transmitSessions.empty())
        return;
    const auto selected = role == Role::SHIP ? transmitSessions.begin() :
        (ack == nullptr ? transmitSessions.end() : transmitSessions.find(ack->getSourceId()));
    if (selected == transmitSessions.end())
        return;
    auto& session = selected->second;
    const auto& grant = session.grant;
    if (grant.broadcast)
        return;
    const auto opportunity = getVdeTerOpportunity(map, slot);
    const auto frame = opportunity.slot.frame;
    const auto current = session.frames.find(frame);
    if (current == session.frames.end() || current->second.checked || current->second.linkId != linkId ||
        opportunity.function != VdeTerSlotFunction::DSCH ||
        opportunity.logicalChannel != grant.receiveChannel || map != grant.replyMap)
        return;

    const auto validAck = ack != nullptr && ack->getSourceId() == session.peer() && ack->getDestinationId() == stationId;
    bool historyClear = true;
    if (validAck) {
        current->second.acknowledgment = true;
        session.missedSince.reset();
        for (int i = 0; i < historyFrames; i++) {
            const auto mask = ack->getNackMask(i);
            historyClear &= mask == 0;
            const auto item = session.frames.find(frame - (historyFrames - 1 - i));
            if (item == session.frames.end())
                continue;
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
    }
    const auto adaptation = validAck ? ack->getAdaptation() : 0;
    const auto recommended = !adaptiveMode || adaptation == 0 || adaptation == 3 ? linkId : adaptation == 1 ? 19 : 17;
    const auto changesMode = recommended != linkId;
    const auto legalMode = !changesMode || (validAck && historyClear && canChangeLinkId(session));
    const auto acceptsRenewal = !grant.downlink && renewal != nullptr && renewal->getSourceId() == grant.controller &&
        renewal->getDestinationId() == stationId && renewal->getTransmitChannel() == grant.transmitChannel &&
        renewal->getReceiveChannel() == grant.receiveChannel && renewal->getLinkId() == recommended &&
        (ack == nullptr || validAck) && legalMode;
    if (validAck) {
        const auto done = std::all_of(session.fragments.begin(), session.fragments.end(), [](const auto& state) { return state.confirmed; });
        if (done || adaptation == 3) {
            finishTransmitSession(session.peer(), done ? VDE_SUCCESS : VDE_NO_ACK, true);
            scheduleDataSession();
            return;
        }
    }
    if (acceptsRenewal) {
        if (changesMode)
            fragmentRemainingSegment(session, recommended);
        session.grant.linkId = recommended;
        session.grant.activation = frame + renewal->getFrameDelay();
        session.grant.expiry = session.grant.activation + historyFrames;
        uplink = session.grant;
    }
    if (validAck && grant.downlink && (grant.activation <= frame || (changesMode && legalMode))) {
        if (changesMode && legalMode)
            session.pendingLinkId = recommended;
        if (!session.missingRenewal)
            session.missingRenewal = frame;
        session.renewalSlot = VdeTerSlot::toAbsoluteSlot(frame + 1, 0, 0);
        scheduleShortAccess();
    }
    else if (validAck && !grant.downlink && !acceptsRenewal && grant.activation <= frame)
        session.missingRenewal = frame;
    scheduleDataSession();
}

bool VdeTerMac::hasEquipmentCommitment(simtime_t start, simtime_t end) const
{
    const auto overlaps = [&](int64_t slot) { return clock.atSlot(slot) < end && start < clock.atSlot(slot + 1); };
    if (!isUp())
        return false;
    if (racAttempt && racAttempt->selected >= 0 && overlaps(racAttempt->selected))
        return true;
    for (const auto& entry : transmitSessions)
        for (const auto& row : entry.second.frames)
            for (size_t i = row.second.next; i < row.second.positions.size(); i++)
                if (overlaps(row.second.positions[i].slot))
                    return true;
    return false;
}

} // namespace inet::vdes::ter
