// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"

namespace inet::vdes::ter {

namespace {

constexpr int holdFrames = 3;
constexpr uint8_t autonomousMode = 17;

} // namespace

bool VdeTerMac::usesAutonomousAccess() const
{
    return role == Role::SHIP && !accessController && !overlap;
}

bool VdeTerMac::canUseDataAccess() const
{
    return canUseDataAccess(dataMap()) || (usesDuplexAccess() && canUseDataAccess(VdeTerMap::DEFAULT_UPPER));
}

bool VdeTerMac::canUseDataAccess(VdeTerMap map) const
{
    const auto board = getSelectedBoard();
    if (role != Role::SHIP)
        return false;
    if (usesAutonomousAccess())
        return map == VdeTerMap::DEFAULT_UPPER;
    return board != nullptr && (usesDuplexAccess() && map == VdeTerMap::DEFAULT_UPPER ?
        board->value.upperMobileTransmit : board->value.mobileTransmit);
}

VdeTerMap VdeTerMac::dataMap() const
{
    const auto board = getSelectedBoard();
    if (role == Role::SHORE ? shoreSharingSimplex : board && board->value.sharingSimplex)
        return VdeTerMap::SHARING_SIMPLEX;
    return usesAutonomousAccess() ? VdeTerMap::DEFAULT_UPPER :
        usesDuplexAccess() ? VdeTerMap::DEFAULT_LOWER : VdeTerMap::CONTROLLED_SIMPLEX;
}

units::values::Hz VdeTerMac::dataFrequency() const
{
    return getVdeTerDataFrequency(usesAutonomousAccess() ? VdeTerLeg::UPPER : VdeTerLeg::LOWER);
}

void VdeTerMac::updateDataAccess()
{
    if (role != Role::SHIP)
        return;
    const auto board = getSelectedBoard();
    const auto controller = board == nullptr ? std::nullopt : std::optional<uint32_t>(std::get<0>(board->identity));
    const auto duplex = board != nullptr && board->value.duplex;
    if (dataAccessInitialized && accessController == controller && activeDuplex == duplex)
        return;
    const auto bandChanged = !dataAccessInitialized || controller.has_value() != accessController.has_value() || activeDuplex != duplex;
    accessController = controller;
    activeDuplex = duplex;
    dataAccessInitialized = true;
    if (bandChanged) {
        const auto applyMode = [](physicallayer::IRadio *radio, bool receive) {
            radio->setRadioMode(receive ? physicallayer::IRadio::RADIO_MODE_RECEIVER : physicallayer::IRadio::RADIO_MODE_SLEEP);
        };
        applyMode(dataReceivers[0], monitorForSatelliteSharing || controller.has_value());
        applyMode(dataReceivers[1], monitorForSatelliteSharing || !controller || duplex);
        for (auto& slots : observedDataSlots)
            slots.clear();
    }

    racAttempt.reset();
    macOverride.reset();
    broadcastRequests.clear();
    resourceReplies.clear();
    ackReplies.clear();
    receiveSessions.clear();
    uplink.reset();
    if (awaitingGrant) {
        const auto& request = awaitingGrant->request;
        indicate(VDE_SEND, VDE_INTERRUPTED, request.socket, request.id);
        awaitingGrant.reset();
    }
    for (const auto& entry : awaitingAck) {
        const auto& request = entry.second.request;
        indicate(VDE_SEND, VDE_INTERRUPTED, request.socket, request.id);
    }
    awaitingAck.clear();
    while (!transmitSessions.empty())
        finishTransmitSession(transmitSessions.begin()->first, VDE_INTERRUPTED, true);
    nextSearchSlot = nextSlot();
    scheduleDataSession();
    scheduleShortAccess();
}

bool VdeTerMac::isRacOpportunity(int64_t slot, VdeTerMap map) const
{
    const auto opportunity = getVdeTerOpportunity(map, slot);
    if (opportunity.function == VdeTerSlotFunction::RAC)
        return true;
    if (!reuseFreeDataForRac || opportunity.function != VdeTerSlotFunction::DC)
        return false;
    const auto frame = VdeTerSlot::fromAbsoluteSlot(clock.slotAt(simTime())).frame;
    return frame == opportunity.slot.frame && !observesAssignment(opportunity.logicalChannel, frame, map);
}

bool VdeTerMac::matchesReplyResource(int64_t slot, VdeTerSlotFunction function, VdeTerMap map) const
{
    return function == VdeTerSlotFunction::RAC ? isRacOpportunity(slot, map) :
        getVdeTerOpportunity(map, slot).function == function;
}

std::optional<VdeTerAssignment> VdeTerMac::selectAutonomousAssignment(uint32_t peer, int64_t slot, bool broadcast)
{
    const auto frame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    const auto activation = frame + 1;
    std::vector<int> available;
    for (int lane = 1; lane < VdeTerSlot::TDMA_CHANNELS; lane++) {
        if (std::none_of(assignments.begin(), assignments.end(), [lane, frame, activation](const VdeTerAssignment& item) {
            return item.autonomous && item.tdmaChannel == lane && item.overlaps(frame, activation + holdFrames);
        }))
            available.push_back(lane);
    }
    if (available.empty())
        return std::nullopt;
    const auto lane = available[intuniform(0, available.size() - 1)];
    const auto dc = getVdeTerOpportunity(dataMap(), VdeTerSlot::toAbsoluteSlot(frame, lane, 0));
    const auto dsch = getVdeTerOpportunity(dataMap(), VdeTerSlot::toAbsoluteSlot(frame, lane, 14));
    return VdeTerAssignment{stationId, peer, static_cast<uint8_t>(dc.logicalChannel), static_cast<uint8_t>(dsch.logicalChannel),
        autonomousMode, lane, activation, activation + holdFrames, broadcast, broadcast, true, dataMap(), dataMap()};
}

Ptr<VdeTerResourceAllocation> VdeTerMac::makeAutonomousGrant(const VdeTerAssignment& assignment) const
{
    auto grant = makeShared<VdeTerResourceAllocation>();
    grant->setSourceId(assignment.controller);
    grant->setDestinationId(assignment.vessel);
    grant->setTransmitChannel(assignment.transmitChannel);
    grant->setReceiveChannel(assignment.receiveChannel);
    grant->setLinkId(assignment.linkId);
    return grant;
}

void VdeTerMac::processAutonomousRequest(const VdeTerResourceRequest& request, int64_t slot, simtime_t arrived)
{
    if (request.getSourceId() == stationId || request.getDestinationId() != stationId ||
        request.getOriginalDestinationId() != stationId || request.getOriginalSourceId() != request.getSourceId() ||
        !transmitSessions.empty() || awaitingGrant)
        return;
    const auto peer = request.getSourceId();
    const auto existing = receiveSessions.find(peer);
    if (hasActiveReceiveSession() && (existing == receiveSessions.end() || !existing->second.frames.empty()))
        return;
    const auto end = slot + 1 + getRacInterval(dataMap());
    const auto target = selectRacReply(std::max(nextSlot(), slot + 1), end, dataMap());
    resourceReplies.erase(std::remove_if(resourceReplies.begin(), resourceReplies.end(), [peer](const ResourceReply& value) {
        return value.vessel == peer;
    }), resourceReplies.end());
    resourceReplies.push_back({peer, peer, stationId, arrived, resourceArrivalSequence++, target, end});
    scheduleShortAccess();
}

void VdeTerMac::processAutonomousGrantReply(int64_t slot)
{
    for (auto it = resourceReplies.begin(); it != resourceReplies.end();) {
        if (slot >= it->end) {
            it = resourceReplies.erase(it);
            continue;
        }
        if (slot < it->next) {
            ++it;
            continue;
        }
        const auto existing = receiveSessions.find(it->vessel);
        const auto canReceive = !hasActiveReceiveSession() || (existing != receiveSessions.end() && existing->second.frames.empty());
        if (canReceive && !awaitingGrant && transmitSessions.empty() &&
            isRacOpportunity(slot, dataMap()) && getRacCandidateTier(slot, false, dataMap()) != 0) {
            const auto assignment = selectAutonomousAssignment(it->vessel, slot, false);
            if (assignment && sendFrame(makeAutonomousGrant(*assignment), autonomousMode, dataFrequency(), "VDE-TER autonomous Message 4")) {
                observeAssignment(*assignment, VdeTerSlot::fromAbsoluteSlot(slot).frame);
                startReceiveSession(it->vessel, it->originalSource, it->originalDestination, assignment->activation);
                auto& session = receiveSessions.at(it->vessel);
                session.receiveGrant = *assignment;
                session.receiveGrantFrames.insert(assignment->activation);
                resourceReplies.erase(it);
                return;
            }
        }
        it->next = selectRacReply(slot + 1, it->end, dataMap());
        ++it;
    }
}

void VdeTerMac::processAutonomousBroadcast(const VdeTerResourceRequest& announcement, const VdeTerResourceAllocation& grant, int64_t slot)
{
    if (announcement.getSourceId() != grant.getSourceId() || announcement.getOriginalSourceId() != grant.getSourceId() ||
        announcement.getSourceId() == stationId || announcement.getDestinationId() != 0 ||
        announcement.getOriginalDestinationId() != 0 || grant.getDestinationId() != 0)
        return;
    const auto decoded = decodeAssignment(grant, slot, true);
    if (!decoded)
        return;
    auto assignment = *decoded;
    assignment.broadcast = true;
    observeAssignment(assignment, VdeTerSlot::fromAbsoluteSlot(slot).frame);
    if (hasActiveReceiveSession() || awaitingGrant || !transmitSessions.empty())
        return;
    const auto peer = announcement.getSourceId();
    startReceiveSession(peer, peer, 0, assignment.activation);
    auto& session = receiveSessions.at(peer);
    session.receiveGrant = assignment;
    session.receiveGrantFrames.insert(assignment.activation);
    session.broadcast = true;
}

} // namespace inet::vdes::ter
