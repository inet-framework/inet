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
    return role == Role::SHIP && !accessController;
}

bool VdeTerMac::canUseDataAccess() const
{
    const auto board = getSelectedBoard();
    return role == Role::SHIP && (usesAutonomousAccess() || (board != nullptr && board->value.mobileTransmit));
}

VdeTerMap VdeTerMac::dataMap() const
{
    return usesAutonomousAccess() ? VdeTerMap::DEFAULT_UPPER : VdeTerMap::CONTROLLED_SIMPLEX;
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
    if (dataAccessInitialized && accessController == controller)
        return;
    const auto bandChanged = !dataAccessInitialized || controller.has_value() != accessController.has_value();
    accessController = controller;
    dataAccessInitialized = true;
    if (bandChanged) {
        const auto enabled = controller ? dataReceivers[0] : dataReceivers[1];
        const auto disabled = controller ? dataReceivers[1] : dataReceivers[0];
        disabled->setRadioMode(physicallayer::IRadio::RADIO_MODE_SLEEP);
        enabled->setRadioMode(physicallayer::IRadio::RADIO_MODE_RECEIVER);
        observedDataSlots.clear();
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

bool VdeTerMac::isRacOpportunity(int64_t slot) const
{
    const auto opportunity = getVdeTerOpportunity(dataMap(), slot);
    if (opportunity.function == VdeTerSlotFunction::RAC)
        return true;
    if (!reuseFreeDataForRac || opportunity.function != VdeTerSlotFunction::DC)
        return false;
    const auto frame = VdeTerSlot::fromAbsoluteSlot(clock.slotAt(simTime())).frame;
    return frame == opportunity.slot.frame && !observesUplinkAssignment(opportunity.logicalChannel, frame);
}

bool VdeTerMac::matchesReplyResource(int64_t slot, VdeTerSlotFunction function) const
{
    return function == VdeTerSlotFunction::RAC ? isRacOpportunity(slot) :
        getVdeTerOpportunity(dataMap(), slot).function == function;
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
        autonomousMode, lane, activation, activation + holdFrames, broadcast, broadcast, true};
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
    const auto end = slot + 1 + getRacInterval();
    const auto target = selectRacReply(std::max(nextSlot(), slot + 1), end);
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
        if (canReceive && !awaitingGrant && transmitSessions.empty() && isRacOpportunity(slot) && getRacCandidateTier(slot, false) != 0) {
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
        it->next = selectRacReply(slot + 1, it->end);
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
