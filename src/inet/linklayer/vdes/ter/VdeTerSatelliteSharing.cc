// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"

namespace inet::vdes::ter {

namespace {

using Function = VdeTerSlotFunction;
constexpr int holdFrames = 3;
constexpr int firstDataLane = 1;
constexpr int lastPosition = VdeTerSlot::FRAME_SLOTS_PER_CHANNEL - 1;

VdeTerMap lowerMap(const VdeTerBulletin& board)
{
    if (board.duplex)
        return VdeTerMap::DEFAULT_LOWER;
    return board.sharingSimplex ? VdeTerMap::SHARING_SIMPLEX : VdeTerMap::CONTROLLED_SIMPLEX;
}

bool overlapsPairCUplink(const VdeTerOpportunity& opportunity)
{
    const auto offset = std::abs(opportunity.frequency.get() - 157262500);
    return 2 * offset < opportunity.bandwidth.get() + 50000;
}

} // namespace

void VdeTerMac::observeSharedAllocation(const VdeTerResourceAllocation& grant, int64_t slot, bool incomingUpper, bool downlinkAnnouncement)
{
    if (grant.getLinkId() != 17 && grant.getLinkId() != 19)
        return;
    const auto frame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    for (const auto& entry : boards) {
        const auto& board = entry.second;
        if (std::get<0>(entry.first) != grant.getSourceId() || board.expiry <= simTime() ||
            board.eligibleFrame > frame || !isApplicable(board) || (incomingUpper && !board.value.duplex))
            continue;
        const auto lower = lowerMap(board.value);
        const auto signalMap = board.value.duplex ? VdeTerMap::DEFAULT_UPPER : lower;
        const auto incoming = incomingUpper ? VdeTerMap::DEFAULT_UPPER : lower;
        const auto received = getVdeTerOpportunity(incoming, slot);
        for (const auto downlink : {false, true}) {
            const auto data = downlink ? signalMap : lower;
            const auto reply = downlink ? lower : signalMap;
            if (received.function == Function::ASC) {
                if (incoming != signalMap || downlink != downlinkAnnouncement)
                    continue;
            }
            else if (received.function != Function::DSCH || incoming != reply ||
                received.logicalChannel != grant.getReceiveChannel() || downlinkAnnouncement)
                continue;
            const auto firstLane = board.value.sharingSimplex ? 0 : firstDataLane;
            for (int lane = firstLane; lane < VdeTerSlot::TDMA_CHANNELS; lane++) {
                const auto dataPosition = lane == 0 ? 10 : 0;
                const auto dc = getVdeTerOpportunity(data, VdeTerSlot::toAbsoluteSlot(frame, lane, dataPosition));
                const auto dsch = getVdeTerOpportunity(reply, VdeTerSlot::toAbsoluteSlot(frame, lane, lastPosition));
                if (dc.function != Function::DC || dc.logicalChannel != grant.getTransmitChannel() ||
                    dsch.function != Function::DSCH || dsch.logicalChannel != grant.getReceiveChannel())
                    continue;
                const auto activation = frame + grant.getFrameDelay();
                const VdeTerAssignment assignment{grant.getSourceId(), grant.getDestinationId(), grant.getTransmitChannel(),
                    grant.getReceiveChannel(), grant.getLinkId(), lane, activation, activation + holdFrames, downlink,
                    downlink && grant.getDestinationId() == 0, false, data, reply};
                const auto duplicate = std::any_of(sharingAssignments.begin(), sharingAssignments.end(), [&](const auto& existing) {
                    return existing.first == entry.first && existing.second.vessel == assignment.vessel &&
                        existing.second.activation == assignment.activation && existing.second.transmitChannel == assignment.transmitChannel &&
                        existing.second.downlink == assignment.downlink;
                });
                if (!duplicate)
                    sharingAssignments.emplace_back(entry.first, assignment);
            }
        }
    }
}

bool VdeTerMac::protectsSharedSatelliteUplink(simtime_t start, simtime_t end) const
{
    if (!isUp() || role != Role::SHIP || start >= end)
        return false;
    if (overlap && !getActiveBoard())
        return true;
    const auto first = clock.slotAt(start - arrivalMargin);
    const auto last = clock.slotAt(end + arrivalMargin);
    for (const auto& entry : boards) {
        const auto& board = entry.second;
        if (board.expiry <= start - arrivalMargin || !isApplicable(board))
            continue;
        const auto map = lowerMap(board.value);
        const auto bothLegsObserved = dataReceivers[0]->getRadioMode() == physicallayer::IRadio::RADIO_MODE_RECEIVER &&
            (!board.value.duplex || dataReceivers[1]->getRadioMode() == physicallayer::IRadio::RADIO_MODE_RECEIVER);
        for (auto slot = first; slot <= last; slot++) {
            if (clock.atSlot(slot) >= end + arrivalMargin || clock.atSlot(slot) >= board.expiry ||
                clock.atSlot(slot + 1) <= start - arrivalMargin)
                continue;
            const auto opportunity = getVdeTerOpportunity(map, slot);
            if (opportunity.slot.frame < board.eligibleFrame || !overlapsPairCUplink(opportunity))
                continue;
            const auto data = opportunity.function == Function::DC;
            const auto reply = opportunity.function == Function::DSCH;
            if ((!data && !reply) || !bothLegsObserved)
                return true;
            const auto protects = [&](const VdeTerAssignment& assignment) {
                return assignment.isActive(opportunity.slot.frame) &&
                    (data ? assignment.dataMap == map && assignment.transmitChannel == opportunity.logicalChannel :
                            assignment.replyMap == map && assignment.receiveChannel == opportunity.logicalChannel);
            };
            if (std::any_of(sharingAssignments.begin(), sharingAssignments.end(), [&](const auto& assigned) {
                    return assigned.first == entry.first && protects(assigned.second);
                }))
                return true;
        }
    }
    return false;
}

} // namespace inet::vdes::ter
