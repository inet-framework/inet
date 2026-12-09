// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"

namespace inet::vdes::ter {

void VdeTerMac::observeBroadcastRequest(const VdeTerResourceRequest& request, int64_t slot)
{
    const auto board = getActiveBoard();
    const auto source = request.getSourceId();
    if (board == nullptr || source == stationId || request.getOriginalSourceId() != source ||
        request.getDestinationId() != std::get<0>(board->identity) || request.getOriginalDestinationId() != 0)
        return;
    for (auto it = broadcastRequests.begin(); it != broadcastRequests.end();)
        it = it->second.end <= slot ? broadcastRequests.erase(it) : std::next(it);
    broadcastRequests.insert_or_assign(source, BroadcastRequest{request.getDestinationId(), slot + 1, slot + 1 + getRacInterval(dataMap())});
}

bool VdeTerMac::observeBroadcastGrant(const VdeTerResourceAllocation& grant, int64_t slot)
{
    const auto observation = broadcastRequests.find(grant.getDestinationId());
    if (observation == broadcastRequests.end() || grant.getSourceId() != observation->second.controller ||
        slot < observation->second.first || slot >= observation->second.end)
        return false;
    const auto decoded = decodeAssignment(grant, slot, false);
    if (!decoded)
        return false;

    broadcastRequests.erase(observation);
    auto assignment = *decoded;
    assignment.broadcast = true;
    observeAssignment(assignment, VdeTerSlot::fromAbsoluteSlot(slot).frame);
    if (awaitingGrant || !transmitSessions.empty() || hasActiveReceiveSession())
        return true;
    startReceiveSession(assignment.vessel, assignment.vessel, 0, assignment.activation);
    auto& session = receiveSessions.at(assignment.vessel);
    session.receiveGrant = assignment;
    session.receiveGrantFrames.insert(assignment.activation);
    session.broadcast = true;
    return true;
}

} // namespace inet::vdes::ter
