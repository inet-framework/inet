// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"

namespace inet::vdes::ter {

namespace {

const simsignal_t relayOutcome = cComponent::registerSignal("relayOutcome");

} // namespace

void VdeTerMac::queueRelay(const VdeTerSegmentData& segment, int64_t replySlot)
{
    const auto nowSlot = clock.slotAt(simTime());
    const auto hold = clock.atSlot(nowSlot + 3 * VdeTerSlot::FRAME_SLOTS) - clock.atSlot(nowSlot);
    std::vector<uint8_t> payload(segment.getPayloadArraySize());
    for (size_t i = 0; i < payload.size(); i++)
        payload[i] = segment.getPayload(i);
    shortQueue.push_back({0, -1, simTime() + hold, segment.getDestinationId(), true, std::move(payload),
        true, true, 0, 0, segment.getSourceId(), segment.getTransactionSequence(), replySlot + 1});
    scheduleShortAccess();
}

void VdeTerMac::reportRelayOutcome(uint32_t source, uint32_t destination, VdeServiceResult result)
{
    EV_INFO << "VDE-TER relay from " << source << " to " << destination << " completed with result " << result << endl;
    emit(relayOutcome, static_cast<intval_t>(result));
}

} // namespace inet::vdes::ter
