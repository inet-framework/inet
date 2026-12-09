// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/socket/SocketTag_m.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragmentSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

namespace {

constexpr int historyFrames = 3;
constexpr int maxOutstanding = historyFrames * VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS;
constexpr int unknownFrameMask = (1 << VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS) - 1;
constexpr unsigned maxRetries = 3;

int capacityOf(uint8_t linkId)
{
    return physicallayer::getVdesPhyMode(linkId).informationBytes - 4 - VdeTerDataFragmentSerializer::HEADER_BYTES;
}

int unwrap(int wire, int firstMissing)
{
    const auto minimum = std::max(0, firstMissing - maxOutstanding);
    auto ordinal = (minimum / 256) * 256 + wire;
    if (ordinal < minimum)
        ordinal += 256;
    return ordinal < firstMissing + maxOutstanding ? ordinal : -1;
}

uint16_t missing(const VdeTerReceiveSession::Frame& frame)
{
    return ((1u << frame.count) - 1) & ~frame.received;
}

} // namespace

void VdeTerMac::holdUsedAssignment(const VdeTerAssignment& assignment, int64_t frame)
{
    const auto hold = frame + historyFrames + 1;
    for (auto& observed : assignments)
        if (observed.vessel == assignment.vessel && observed.controller == assignment.controller &&
            observed.transmitChannel == assignment.transmitChannel && observed.activation == assignment.activation &&
            observed.downlink == assignment.downlink && observed.dataMap == assignment.dataMap && observed.replyMap == assignment.replyMap) {
            observed.expiry = std::max(observed.expiry, hold);
            return;
        }
    assignments.push_back(assignment);
    assignments.back().expiry = std::max(assignments.back().expiry, hold);
}

void VdeTerMac::startReceiveSession(uint32_t peer, uint32_t originalSource, uint32_t originalDestination, int64_t frame)
{
    VdeTerReceiveSession session{};
    session.originalSource = originalSource;
    session.originalDestination = originalDestination;
    session.latestFrame = frame;
    receiveSessions[peer] = std::move(session);
}

void VdeTerMac::processFragment(const VdeTerDataFragment& fragment, int64_t slot, VdeTerMap map, uint8_t linkId, double meanSnir)
{
    const auto peer = fragment.getSourceId();
    const auto resource = getVdeTerOpportunity(map, slot);
    const auto frame = resource.slot.frame;
    const auto entry = receiveSessions.find(peer);
    if (entry == receiveSessions.end() || (role == Role::SHIP && !transmitSessions.empty()))
        return;
    auto& session = entry->second;
    if (fragment.getDestinationId() != (session.broadcast ? 0 : stationId) ||
        (session.broadcast && fragment.getContinueResource()))
        return;
    const auto receiveGrant = session.receiveGrant ? &*session.receiveGrant : nullptr;
    const auto downlink = receiveGrant != nullptr && receiveGrant->downlink;
    const auto controller = receiveGrant != nullptr ? receiveGrant->controller : stationId;
    const auto vessel = receiveGrant != nullptr ? receiveGrant->vessel : peer;
    const auto assigned = std::find_if(assignments.begin(), assignments.end(), [&](const VdeTerAssignment& item) {
        return item.downlink == downlink && item.autonomous == usesAutonomousAccess() && item.broadcast == session.broadcast &&
            item.vessel == vessel && item.controller == controller && item.dataMap == map &&
            item.activation == frame && item.transmitChannel == resource.logicalChannel && item.linkId == linkId &&
            (receiveGrant == nullptr || (receiveGrant->tdmaChannel == item.tdmaChannel && session.receiveGrantFrames.count(frame)));
    });
    if (assigned == assignments.end())
        return;
    session.latestFrame = std::max(session.latestFrame, frame);
    const auto assignment = *assigned;
    const auto reply = VdeTerSlot::toAbsoluteSlot(frame, assignment.tdmaChannel, 14);
    const auto count = fragment.getFragmentCount();
    auto& current = session.frames.try_emplace(frame, VdeTerReceiveSession::Frame{reply, count}).first->second;
    if (current.count != count || current.replied)
        return;

    // Even an entirely missing start may leave valid continuation and end headers.
    const auto position = fragment.getFramePosition() - 1;
    const auto ordinal = unwrap(fragment.getFragmentNumber(), session.firstMissing);
    const auto capacity = capacityOf(assignment.linkId);
    const auto minimumCapacity = capacityOf(17);
    const auto maximum = (VdeTerUnsignedSegment::HEADER_BYTES + VdeTerUnsignedSegment::MAX_PAYLOAD_BYTES + minimumCapacity - 1) /
        minimumCapacity;
    if (ordinal < 0 || ordinal >= maximum || fragment.getPayloadArraySize() > static_cast<size_t>(capacity)) {
        scheduleDataSession();
        return;
    }
    const auto stored = std::find(current.ordinals.begin(), current.ordinals.end(), ordinal);
    if ((current.ordinals[position] != -1 && current.ordinals[position] != ordinal) ||
        (stored != current.ordinals.end() && stored != current.ordinals.begin() + position))
        return;
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < fragment.getPayloadArraySize(); i++)
        bytes.push_back(fragment.getPayload(i));
    if (ordinal == 0) {
        const auto header = VdeTerUnsignedSegment::readHeader(bytes);
        if (!header || (session.header && session.header->sequence != header->sequence) ||
            (session.broadcast && header->payloadBytes + VdeTerUnsignedSegment::HEADER_BYTES >
                capacity * VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS)) {
            scheduleDataSession();
            return;
        }
        session.header = header;
    }
    if (session.header && ordinal == session.firstMissing) {
        const auto length = size_t(VdeTerUnsignedSegment::HEADER_BYTES + session.header->payloadBytes);
        if (session.contiguousBytes >= length ||
            bytes.size() != std::min(length - session.contiguousBytes, size_t(capacity))) {
            scheduleDataSession();
            return;
        }
    }
    const auto previous = session.fragments.find(ordinal);
    if (previous != session.fragments.end() && previous->second.bytes != bytes) {
        scheduleDataSession();
        return;
    }
    session.fragments.try_emplace(ordinal, VdeTerReceiveSession::Fragment{std::move(bytes), static_cast<size_t>(capacity)});
    current.ordinals[position] = ordinal;
    current.received |= 1u << position;
    current.quality.add(meanSnir, linkId);
    if (position == count - 1)
        current.continuation = fragment.getContinueResource();
    for (auto next = session.fragments.find(session.firstMissing); next != session.fragments.end(); next = session.fragments.find(session.firstMissing)) {
        session.contiguousBytes += next->second.bytes.size();
        session.firstMissing++;
    }
    holdUsedAssignment(assignment, frame);
    tryDeliverSegment(session, reply);
    scheduleDataSession();
}

void VdeTerMac::tryDeliverSegment(VdeTerReceiveSession& session, int64_t replySlot)
{
    if (session.delivered || !session.header)
        return;
    const auto segmentBytes = size_t(VdeTerUnsignedSegment::HEADER_BYTES + session.header->payloadBytes);
    if (session.contiguousBytes != segmentBytes)
        return;
    auto indication = makeShared<VdeTerSegmentData>();
    indication->setSourceId(session.originalSource);
    indication->setDestinationId(session.originalDestination);
    indication->setTransactionSequence(session.header->sequence);
    indication->setPayloadArraySize(session.header->payloadBytes);
    indication->setChunkLength(B(segmentBytes));
    size_t written = 0;
    size_t read = 0;
    for (int ordinal = 0; ordinal < session.firstMissing; ordinal++) {
        const auto& fragment = session.fragments.at(ordinal);
        if (fragment.bytes.size() != std::min(fragment.capacity, segmentBytes - read))
            return;
        read += fragment.bytes.size();
        for (size_t i = ordinal == 0 ? VdeTerUnsignedSegment::HEADER_BYTES : 0; i < fragment.bytes.size(); i++)
            indication->setPayload(written++, fragment.bytes[i]);
    }
    session.delivered = true;
    if (role == Role::SHORE && !session.broadcast && session.originalDestination != stationId)
        queueRelay(*indication, replySlot);
    else if (socketId >= 0 && gate("appOut")->isConnected()) {
        auto packet = new Packet("VDE-TER unsigned segment", indication);
        packet->addTag<SocketInd>()->setSocketId(socketId);
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
        send(packet, "appOut");
    }
}

void VdeTerMac::sendDataAcknowledgment(uint32_t peer, VdeTerReceiveSession& session, int64_t frame,
    VdeTerReceiveSession::Frame& received)
{
    const auto downlink = session.receiveGrant && session.receiveGrant->downlink;
    const auto autonomous = usesAutonomousAccess();
    const auto controller = downlink ? peer : stationId;
    const auto vessel = downlink ? stationId : peer;
    const auto assignment = std::find_if(assignments.begin(), assignments.end(), [&](const VdeTerAssignment& item) {
        return item.downlink == downlink && item.autonomous == autonomous && item.vessel == vessel && item.controller == controller &&
            item.activation == frame && (!downlink || (session.receiveGrant->tdmaChannel == item.tdmaChannel && session.receiveGrantFrames.count(frame)));
    });
    if (assignment == assignments.end())
        return;
    const auto old = *assignment;
    auto ack = makeShared<VdeTerAcknowledgment>();
    ack->setSourceId(stationId);
    ack->setDestinationId(peer);
    bool historyClear = true;
    for (int i = 0; i < historyFrames; i++) {
        const auto prior = frame - (historyFrames - 1 - i);
        const auto entry = session.frames.find(prior);
        auto mask = uint16_t(0);
        if (entry != session.frames.end())
            mask = missing(entry->second);
        else if (std::any_of(assignments.begin(), assignments.end(), [&](const VdeTerAssignment& assigned) {
            return assigned.vessel == vessel && assigned.controller == controller && assigned.activation == prior &&
                assigned.downlink == downlink && assigned.autonomous == autonomous && (!downlink || session.receiveGrantFrames.count(prior));
        }))
            mask = unknownFrameMask;
        ack->setNackMask(i, mask);
        historyClear &= mask == 0;
    }
    ack->setChannelQuality(received.quality.mean());
    const auto recommendation = adaptiveMode && historyClear && !session.delivered && session.firstMissing > 0 ?
        received.quality.recommendedLinkId(old.linkId) : old.linkId;
    if (recommendation != old.linkId)
        ack->setAdaptation(recommendation > old.linkId ? 1 : 2);

    const auto frequency = frequencyOf(old.replyMap);
    if (downlink) {
        if (canUseDataAccess(old.replyMap) && transmitSessions.empty() &&
            sendFrame(ack, old.linkId, frequency, "VDE-TER downlink acknowledgment") && recommendation != old.linkId)
            session.recommendedLinkId = recommendation;
        return;
    }

    const auto wanted = !session.delivered || received.continuation || missing(received) != 0;
    const auto canRetry = missing(received) == 0 || session.requestedRetries[session.firstMissing] < maxRetries;
    const auto conflict = std::any_of(assignments.begin(), assignments.end(), [peer, frame, &old](const VdeTerAssignment& item) {
        return (item.vessel != peer || item.downlink) && item.autonomous == old.autonomous && item.tdmaChannel == old.tdmaChannel &&
            item.overlaps(frame + 1, frame + 1 + historyFrames);
    });
    Ptr<VdeTerResourceAllocation> renewal;
    if (wanted && canRetry && !conflict) {
        renewal = makeShared<VdeTerResourceAllocation>();
        renewal->setSourceId(stationId);
        renewal->setDestinationId(peer);
        renewal->setTransmitChannel(old.transmitChannel);
        renewal->setReceiveChannel(old.receiveChannel);
        renewal->setLinkId(recommendation);
        renewal->setFrameDelay(1);
    }
    else if (wanted)
        ack->setAdaptation(3);

    const auto sent = renewal ? sendFrames({ack, renewal}, old.linkId, frequency, "VDE-TER Message 13 and 4") :
        sendFrame(ack, old.linkId, frequency, "VDE-TER data acknowledgment");
    if (sent && renewal) {
        assignments.push_back({stationId, peer, old.transmitChannel, old.receiveChannel, renewal->getLinkId(),
            old.tdmaChannel, frame + 1, frame + 1 + historyFrames, false, false, autonomous, old.dataMap, old.replyMap});
        if (autonomous)
            session.receiveGrantFrames.insert(frame + 1);
        if (missing(received) != 0)
            session.requestedRetries[session.firstMissing]++;
    }
}

void VdeTerMac::processDataSession()
{
    for (auto it = transmitSessions.begin(); it != transmitSessions.end();) {
        auto& session = (it++)->second;
        stepTransmitSession(session);
    }
    const auto slot = clock.slotAt(simTime());
    const auto frame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    for (auto it = receiveSessions.begin(); it != receiveSessions.end();) {
        auto& session = it->second;
        for (auto& entry : session.frames) {
            auto& received = entry.second;
            if (!received.replied && received.replySlot <= slot) {
                received.replied = true;
                if (!session.broadcast && clock.atSlot(received.replySlot) == simTime())
                    sendDataAcknowledgment(it->first, session, entry.first, received);
            }
        }
        session.frames.erase(session.frames.begin(), session.frames.lower_bound(frame - historyFrames));
        session.receiveGrantFrames.erase(session.receiveGrantFrames.begin(), session.receiveGrantFrames.lower_bound(frame - historyFrames));
        if (session.latestFrame + historyFrames + 1 <= frame) {
            it = receiveSessions.erase(it);
            scheduleShortAccess();
        }
        else
            ++it;
    }
    scheduleDataSession();
}

void VdeTerMac::scheduleDataSession()
{
    auto next = SimTime::getMaxTime();
    for (const auto& entry : transmitSessions)
        next = std::min(next, transmitSessionWake(entry.second));
    for (const auto& entry : receiveSessions) {
        const auto& session = entry.second;
        const auto end = VdeTerSlot::toAbsoluteSlot(session.latestFrame + historyFrames + 1, 0, 0);
        next = std::min(next, clock.atSlot(end));
        for (const auto& frame : session.frames)
            if (!frame.second.replied)
                next = std::min(next, clock.atSlot(frame.second.replySlot));
    }
    if (next == SimTime::getMaxTime())
        cancelEvent(dataSession);
    else
        rescheduleAt(std::max(next, simTime()), dataSession);
}

} // namespace inet::vdes::ter
