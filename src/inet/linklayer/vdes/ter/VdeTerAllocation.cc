// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"

namespace inet::vdes::ter {

namespace {

constexpr int holdFrames = 3;
constexpr uint8_t resourceMode = 17;

} // namespace

const VdeTerAssignment *VdeTerMac::getUplinkAssignment(int64_t slot) const
{
    if (role != Role::SHIP || !uplink || !canUseDataAccess(uplink->dataMap) || uplink->autonomous != usesAutonomousAccess() ||
        (!uplink->autonomous && uplink->controller != accessController) ||
        !uplink->isActive(VdeTerSlot::fromAbsoluteSlot(slot).frame))
        return nullptr;
    return &*uplink;
}

bool VdeTerMac::observesUplinkAssignment(int logicalChannel, int64_t frame) const
{
    return observesAssignment(logicalChannel, frame, dataMap());
}

bool VdeTerMac::observesAssignment(int logicalChannel, int64_t frame, VdeTerMap map) const
{
    return std::any_of(assignments.begin(), assignments.end(), [logicalChannel, frame, map](const VdeTerAssignment& item) {
        return item.dataMap == map && item.transmitChannel == logicalChannel && item.isActive(frame);
    });
}

bool VdeTerMac::permitsAssignedData(int64_t slot) const
{
    const auto assignment = getUplinkAssignment(slot);
    const auto opportunity = getVdeTerOpportunity(assignment == nullptr ? dataMap() : assignment->dataMap, slot);
    return assignment != nullptr && opportunity.slot.frame == assignment->activation && opportunity.function == VdeTerSlotFunction::DC &&
        opportunity.logicalChannel == assignment->transmitChannel;
}

void VdeTerMac::processResourceRequest(const VdeTerResourceRequest& request, int64_t slot, simtime_t arrived)
{
    if (getActiveBoard() == nullptr || request.getDestinationId() != stationId ||
        request.getOriginalDestinationId() == request.getSourceId() ||
        request.getOriginalSourceId() != request.getSourceId())
        return;
    const auto peer = request.getSourceId();
    resourceReplies.erase(std::remove_if(resourceReplies.begin(), resourceReplies.end(), [peer](const ResourceReply& value) {
        return value.vessel == peer;
    }), resourceReplies.end());
    resourceReplies.push_back({peer, request.getOriginalSourceId(), request.getOriginalDestinationId(), arrived,
        resourceArrivalSequence++, slot + 1, slot + 1 + getRacInterval(dataMap())});
    std::sort(resourceReplies.begin(), resourceReplies.end(), [](const ResourceReply& left, const ResourceReply& right) {
        return std::tie(left.arrived, left.vessel, left.sequence) < std::tie(right.arrived, right.vessel, right.sequence);
    });
    scheduleShortAccess();
}

std::optional<VdeTerAssignment> VdeTerMac::decodeAssignment(const VdeTerResourceAllocation& grant, int64_t slot, bool downlink) const
{
    const auto board = getSelectedBoard();
    const auto autonomous = usesAutonomousAccess();
    if ((!autonomous && (board == nullptr || std::get<0>(board->identity) != grant.getSourceId())) ||
        (grant.getLinkId() != resourceMode && (!adaptiveMode || grant.getLinkId() != 19)))
        return std::nullopt;
    const auto frame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    const auto data = sessionDataMap(downlink);
    const auto reply = sessionReplyMap(downlink);
    int lane = 0;
    for (int candidate = 1; candidate < VdeTerSlot::TDMA_CHANNELS; candidate++) {
        const auto tx = getVdeTerOpportunity(data, VdeTerSlot::toAbsoluteSlot(frame, candidate, 0));
        const auto rx = getVdeTerOpportunity(reply, VdeTerSlot::toAbsoluteSlot(frame, candidate, 14));
        if (tx.logicalChannel == grant.getTransmitChannel() && rx.logicalChannel == grant.getReceiveChannel()) {
            lane = candidate;
            break;
        }
    }
    if (lane == 0)
        return std::nullopt;
    const auto activation = frame + grant.getFrameDelay();
    return VdeTerAssignment{grant.getSourceId(), grant.getDestinationId(), grant.getTransmitChannel(),
        grant.getReceiveChannel(), grant.getLinkId(), lane, activation, activation + holdFrames, downlink, false, autonomous, data, reply};
}

void VdeTerMac::observeAssignment(const VdeTerAssignment& assignment, int64_t frame)
{
    assignments.erase(std::remove_if(assignments.begin(), assignments.end(), [frame](const VdeTerAssignment& available) {
        return available.expiry <= frame;
    }), assignments.end());
    const auto duplicate = std::any_of(assignments.begin(), assignments.end(), [&assignment](const VdeTerAssignment& available) {
        return available.controller == assignment.controller && available.vessel == assignment.vessel &&
            available.transmitChannel == assignment.transmitChannel && available.receiveChannel == assignment.receiveChannel &&
            available.activation == assignment.activation && available.downlink == assignment.downlink &&
            available.broadcast == assignment.broadcast && available.dataMap == assignment.dataMap && available.replyMap == assignment.replyMap;
    });
    if (!duplicate)
        assignments.push_back(assignment);
}

void VdeTerMac::processAllocation(const VdeTerResourceAllocation& grant, int64_t slot, VdeTerMap map)
{
    const auto decoded = decodeAssignment(grant, slot, false);
    if (!decoded)
        return;
    auto assignment = *decoded;
    const auto opportunity = getVdeTerOpportunity(map, slot);
    if (opportunity.function == VdeTerSlotFunction::DSCH ? (opportunity.logicalChannel != assignment.receiveChannel || map != assignment.replyMap) :
        (map != (assignment.autonomous ? dataMap() : ascMap()) ||
            !matchesReplyResource(slot, assignment.autonomous ? VdeTerSlotFunction::RAC : VdeTerSlotFunction::ASC, map)))
        return;
    const auto frame = opportunity.slot.frame;
    observeAssignment(assignment, frame);
    if (!awaitingGrant || map != awaitingGrant->responseMap || !matchesReplyResource(slot, awaitingGrant->responseFunction, map) ||
        grant.getDestinationId() != stationId ||
        grant.getSourceId() != awaitingGrant->responder ||
        slot < awaitingGrant->first || slot >= awaitingGrant->end || simTime() > awaitingGrant->deadline ||
        (awaitingGrant->request.expiry != SIMTIME_ZERO && awaitingGrant->request.expiry < simTime()))
        return;
    if (hasActiveReceiveSession() ||
        (uplink && uplink->expiry > frame && (uplink->controller != assignment.controller || uplink->tdmaChannel != assignment.tdmaChannel)))
        return;
    auto request = std::move(awaitingGrant->request);
    awaitingGrant.reset();
    assignment.broadcast = request.transfer && request.destination == 0;
    uplink = assignment;
    if (request.transfer)
        startTransmitSession(std::move(request), assignment);
    else
        indicate(VDE_SEND, VDE_SUCCESS, request.socket, request.id);
    scheduleShortAccess();
}

void VdeTerMac::processResourceReply(int64_t slot)
{
    resourceReplies.erase(std::remove_if(resourceReplies.begin(), resourceReplies.end(), [slot](const ResourceReply& value) {
        return value.end <= slot;
    }), resourceReplies.end());
    if (resourceReplies.empty() ||
        getVdeTerOpportunity(ascMap(), slot).function != VdeTerSlotFunction::ASC)
        return;
    if (observedDataSlots[bandIndex(ascMap())].count(slot)) {
        for (auto& pending : resourceReplies)
            pending.next = std::max(pending.next, slot + 1);
        return;
    }

    const auto frame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    const auto activation = frame + allocationDelay;
    const auto expiry = activation + holdFrames;
    assignments.erase(std::remove_if(assignments.begin(), assignments.end(), [frame](const VdeTerAssignment& available) {
        return available.expiry <= frame;
    }), assignments.end());
    for (auto it = resourceReplies.begin(); it != resourceReplies.end(); ++it) {
        if (slot < it->next)
            continue;
        it->next = slot + 1;
        const auto peer = it->vessel;
        int lane = 0;
        const auto existing = std::find_if(assignments.begin(), assignments.end(), [&](const VdeTerAssignment& available) {
            return available.vessel == peer && !available.downlink && available.expiry > frame;
        });
        const auto first = existing == assignments.end() ? 1 : existing->tdmaChannel;
        const auto last = existing == assignments.end() ? uplinkLanes : existing->tdmaChannel;
        for (int candidate = first; candidate <= last && lane == 0; candidate++) {
            const auto occupied = std::any_of(assignments.begin(), assignments.end(), [&](const VdeTerAssignment& available) {
                return (available.vessel != peer || available.downlink) && available.tdmaChannel == candidate &&
                    available.overlaps(activation, expiry);
            });
            if (!occupied)
                lane = candidate;
        }
        if (lane == 0)
            continue;
        if (transmitSessions.count(peer))
            continue;
        const auto data = sessionDataMap(false);
        const auto reply = sessionReplyMap(false);
        const auto tx = getVdeTerOpportunity(data, VdeTerSlot::toAbsoluteSlot(frame, lane, 0));
        const auto rx = getVdeTerOpportunity(reply, VdeTerSlot::toAbsoluteSlot(frame, lane, 14));
        auto grant = makeShared<VdeTerResourceAllocation>();
        grant->setSourceId(stationId);
        grant->setDestinationId(peer);
        grant->setTransmitChannel(tx.logicalChannel);
        grant->setReceiveChannel(rx.logicalChannel);
        grant->setFrameDelay(allocationDelay);
        if (sendFrame(grant, resourceMode, frequencyOf(ascMap()), "VDE-TER Message 4")) {
            assignments.push_back({stationId, peer, grant->getTransmitChannel(), grant->getReceiveChannel(),
                resourceMode, lane, activation, expiry, false, it->originalDestination == 0, false, data, reply});
            startReceiveSession(peer, it->originalSource, it->originalDestination, activation);
            receiveSessions.at(peer).broadcast = it->originalDestination == 0;
            resourceReplies.erase(it);
            return;
        }
    }
}

} // namespace inet::vdes::ter
