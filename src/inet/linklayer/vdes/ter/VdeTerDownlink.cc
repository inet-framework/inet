// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"

namespace inet::vdes::ter {

namespace {

constexpr int holdFrames = 3;
constexpr uint8_t downlinkMode = 17;

int64_t firstAsc(int64_t slot, VdeTerMap map)
{
    auto candidate = slot;
    while (getVdeTerOpportunity(map, candidate).function != VdeTerSlotFunction::ASC)
        candidate++;
    return candidate;
}

Ptr<VdeTerResourceAllocation> makeDownlinkGrant(const VdeTerAssignment& assignment, unsigned delay)
{
    auto grant = makeShared<VdeTerResourceAllocation>();
    grant->setSourceId(assignment.controller);
    grant->setDestinationId(assignment.vessel);
    grant->setTransmitChannel(assignment.transmitChannel);
    grant->setReceiveChannel(assignment.receiveChannel);
    grant->setLinkId(assignment.linkId);
    grant->setFrameDelay(delay);
    return grant;
}

} // namespace

bool VdeTerMac::hasActiveReceiveSession() const
{
    return role == Role::SHIP && std::any_of(receiveSessions.begin(), receiveSessions.end(), [](const auto& entry) {
        return !entry.second.delivered;
    });
}

simtime_t VdeTerMac::downlinkAccessWake() const
{
    if (role != Role::SHORE || getActiveBoard() == nullptr)
        return SimTime::getMaxTime();
    auto wake = SimTime::getMaxTime();
    for (const auto& entry : transmitSessions) {
        const auto& session = entry.second;
        if (session.renewalSlot)
            wake = std::min(wake, clock.atSlot(firstAsc(std::max(nextSlot(), *session.renewalSlot), ascMap())));
    }
    for (const auto& request : shortQueue)
        if (request.transfer && !transmitSessions.count(request.destination))
            wake = std::min(wake, clock.atSlot(firstAsc(std::max({nextSlot(), nextDownlinkSlot, request.earliestSlot}), ascMap())));
    return wake;
}

void VdeTerMac::processDownlinkAccess(int64_t slot)
{
    const auto opportunity = getVdeTerOpportunity(ascMap(), slot);
    if (opportunity.function != VdeTerSlotFunction::ASC)
        return;
    const auto frame = opportunity.slot.frame;
    assignments.erase(std::remove_if(assignments.begin(), assignments.end(), [frame](const VdeTerAssignment& entry) {
        return entry.expiry <= frame;
    }), assignments.end());
    const auto frequency = frequencyOf(ascMap());

    for (auto& entry : transmitSessions) {
        auto& session = entry.second;
        if (!session.renewalSlot || slot < *session.renewalSlot)
            continue;
        session.renewalSlot = slot + 1;
        if ((session.missedSince && frame + 1 >= *session.missedSince + holdFrames) ||
            (session.missingRenewal && frame + 1 >= *session.missingRenewal + holdFrames)) {
            session.renewalSlot.reset();
            continue;
        }
        const auto& current = session.grant;
        if (std::any_of(assignments.begin(), assignments.end(), [&current, frame](const VdeTerAssignment& item) {
            return item.tdmaChannel == current.tdmaChannel && (!item.downlink || item.vessel != current.vessel) &&
                item.overlaps(frame + 1, frame + 1 + holdFrames);
        }))
            continue;
        auto grant = makeDownlinkGrant(current, 1);
        if (session.pendingLinkId)
            grant->setLinkId(*session.pendingLinkId);
        if (sendFrame(grant, downlinkMode, frequency, "VDE-TER downlink renewal")) {
            if (session.pendingLinkId) {
                fragmentRemainingSegment(session, *session.pendingLinkId);
                session.grant.linkId = *session.pendingLinkId;
                session.pendingLinkId.reset();
            }
            session.grant.activation = frame + 1;
            session.grant.expiry = frame + 1 + holdFrames;
            assignments.push_back(session.grant);
            session.renewalSlot.reset();
            session.missingRenewal.reset();
            scheduleDataSession();
            return;
        }
    }

    if (slot < nextDownlinkSlot)
        return;
    nextDownlinkSlot = slot + 1;
    const auto activation = frame + allocationDelay;
    for (auto it = shortQueue.begin(); it != shortQueue.end(); ++it) {
        const auto peer = it->destination;
        if (!it->transfer || slot < it->earliestSlot || transmitSessions.count(peer))
            continue;
        const auto inbound = receiveSessions.find(peer);
        if (inbound != receiveSessions.end() && !inbound->second.delivered)
            continue;
        int lane = 1;
        for (; lane <= uplinkLanes; lane++) {
            if (std::none_of(assignments.begin(), assignments.end(), [lane, activation](const VdeTerAssignment& item) {
                return item.tdmaChannel == lane && item.overlaps(activation, activation + holdFrames);
            }))
                break;
        }
        if (lane > uplinkLanes)
            return;
        const auto data = sessionDataMap(true);
        const auto reply = sessionReplyMap(true);
        const auto dc = getVdeTerOpportunity(data, VdeTerSlot::toAbsoluteSlot(frame, lane, 0));
        const auto dsch = getVdeTerOpportunity(reply, VdeTerSlot::toAbsoluteSlot(frame, lane, 14));
        const VdeTerAssignment assignment{stationId, peer, static_cast<uint8_t>(dc.logicalChannel),
            static_cast<uint8_t>(dsch.logicalChannel), downlinkMode, lane, activation, activation + holdFrames,
            true, peer == 0, false, data, reply};
        auto announcement = makeShared<VdeTerResourceRequest>();
        announcement->setSourceId(stationId);
        announcement->setDestinationId(peer);
        announcement->setOriginalSourceId(it->originalSource == 0 ? stationId : it->originalSource);
        announcement->setOriginalDestinationId(peer);
        const auto grant = makeDownlinkGrant(assignment, allocationDelay);
        if (sendFrames({announcement, grant}, downlinkMode, frequency, "VDE-TER Message 90 and 4")) {
            assignments.push_back(assignment);
            auto request = std::move(*it);
            shortQueue.erase(it);
            if (request.originalSource != 0)
                request.expiry = SIMTIME_ZERO;
            startTransmitSession(std::move(request), assignment);
        }
        return;
    }
}

bool VdeTerMac::processDownlinkGrant(const VdeTerResourceRequest *announcement, const VdeTerResourceAllocation& grant, int64_t slot)
{
    const auto source = grant.getSourceId();
    const auto peer = grant.getDestinationId();
    if (announcement != nullptr) {
        if (announcement->getSourceId() != source || announcement->getDestinationId() != peer ||
            announcement->getOriginalSourceId() == peer || announcement->getOriginalDestinationId() != peer ||
            (peer == 0 && announcement->getOriginalSourceId() != source))
            return true;
    }
    else if (awaitingGrant && peer == stationId)
        return false;

    const auto decoded = decodeAssignment(grant, slot, true);
    if (!decoded)
        return announcement != nullptr;
    auto assignment = *decoded;
    assignment.broadcast = peer == 0;
    if (announcement == nullptr && std::none_of(assignments.begin(), assignments.end(), [&](const VdeTerAssignment& known) {
        return known.downlink && known.controller == source && known.vessel == peer && known.tdmaChannel == assignment.tdmaChannel &&
            known.expiry > VdeTerSlot::fromAbsoluteSlot(slot).frame;
    }))
        return false;
    observeAssignment(assignment, VdeTerSlot::fromAbsoluteSlot(slot).frame);
    if ((peer != stationId && peer != 0) || !transmitSessions.empty() || awaitingGrant)
        return true;
    if (announcement != nullptr) {
        if (hasActiveReceiveSession())
            return true;
        startReceiveSession(source, announcement->getOriginalSourceId(), announcement->getOriginalDestinationId(), assignment.activation);
        auto& session = receiveSessions.at(source);
        session.receiveGrant = assignment;
        session.receiveGrantFrames.insert(assignment.activation);
        session.broadcast = assignment.broadcast;
    }
    else {
        const auto existing = receiveSessions.find(source);
        if (existing == receiveSessions.end())
            return true;
        auto& session = existing->second;
        if (!session.receiveGrant || session.broadcast || session.receiveGrant->tdmaChannel != assignment.tdmaChannel)
            return true;
        if (session.receiveGrant->linkId != assignment.linkId) {
            if (!adaptiveMode || session.recommendedLinkId != assignment.linkId)
                return true;
            if (!session.frames.count(session.receiveGrant->activation))
                session.receiveGrantFrames.erase(session.receiveGrant->activation);
            session.recommendedLinkId.reset();
        }
        session.receiveGrant = assignment;
        session.receiveGrantFrames.insert(assignment.activation);
        session.latestFrame = std::max(session.latestFrame, assignment.activation);
        scheduleDataSession();
    }
    return true;
}

} // namespace inet::vdes::ter
