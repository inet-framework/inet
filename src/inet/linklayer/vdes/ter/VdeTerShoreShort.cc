// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/ter/VdeTerMessageSerializer.h"

namespace inet::vdes::ter {

namespace {

constexpr uint8_t shortLinkId = 17;

} // namespace

Ptr<VdeTerShortData> VdeTerMac::makeShortData(const ShortRequest& request) const
{
    auto data = makeShared<VdeTerShortData>();
    data->setMessageType(request.acknowledged ? 92 : 93);
    data->setSourceId(stationId);
    data->setDestinationId(request.destination);
    data->setRetransmissionNumber(request.dataRetries);
    data->setPayloadArraySize(request.payload.size());
    for (size_t i = 0; i < request.payload.size(); i++)
        data->setPayload(i, request.payload[i]);
    const auto header = request.acknowledged ? VdeTerMessageSerializer::ACKNOWLEDGED_SHORT_HEADER_BYTES :
        VdeTerMessageSerializer::SHORT_DATA_HEADER_BYTES;
    data->setChunkLength(B(header + request.payload.size()));
    return data;
}

void VdeTerMac::completeShortTransmission(std::deque<ShortRequest>::iterator it, int64_t slot, uint32_t responder,
    VdeTerSlotFunction responseFunction, VdeTerMap responseMap)
{
    it->accessRetries = 0;
    if (it->resource || it->acknowledged) {
        const auto rac = responseFunction == VdeTerSlotFunction::RAC ? responseMap : dataMap();
        const auto end = slot + 1 + getRacInterval(rac);
        AckWait pending{std::move(*it), responder, slot + 1, end, clock.atSlot(end) + 2 * arrivalMargin, responseFunction, responseMap};
        if (pending.request.resource)
            awaitingGrant = std::move(pending);
        else
            awaitingAck.emplace(responder, std::move(pending));
    }
    else
        unacknowledgedOnAir = std::move(*it);
    shortQueue.erase(it);
}

void VdeTerMac::processShoreShort(int64_t slot)
{
    if (getVdeTerOpportunity(ascMap(), slot).function != VdeTerSlotFunction::ASC || slot < nextShoreShortSlot)
        return;
    nextShoreShortSlot = slot + 1;
    if (observedDataSlots[bandIndex(ascMap())].count(slot))
        return;
    const auto pending = std::find_if(shortQueue.begin(), shortQueue.end(), [this](const ShortRequest& request) {
        return !request.resource && canSearch(request);
    });
    if (pending == shortQueue.end())
        return;
    const auto message = makeShortData(*pending);
    if (sendFrame(message, shortLinkId, frequencyOf(ascMap()),
        pending->acknowledged ? "VDE-TER Message 92" : "VDE-TER Message 93"))
        completeShortTransmission(pending, slot, pending->destination, VdeTerSlotFunction::RAC, dataMap());
}

simtime_t VdeTerMac::shoreShortWake() const
{
    if (role != Role::SHORE || getActiveBoard() == nullptr ||
        std::none_of(shortQueue.begin(), shortQueue.end(), [this](const ShortRequest& request) {
            return !request.resource && canSearch(request);
        }))
        return SimTime::getMaxTime();
    auto slot = std::max(nextSlot(), nextShoreShortSlot);
    while (getVdeTerOpportunity(ascMap(), slot).function != VdeTerSlotFunction::ASC)
        slot++;
    return clock.atSlot(slot);
}

int64_t VdeTerMac::selectRacReply(int64_t first, int64_t end, VdeTerMap map)
{
    std::array<std::vector<int64_t>, 6> tiers;
    for (auto slot = first; slot < end; slot++)
        tiers[getRacCandidateTier(slot, false, map)].push_back(slot);
    for (size_t tier = 1; tier < tiers.size(); tier++)
        if (!tiers[tier].empty())
            return tiers[tier][intuniform(0, tiers[tier].size() - 1)];
    return end;
}

} // namespace inet::vdes::ter
