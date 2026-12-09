// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerSlotMap.h"

namespace inet::vdes::ter {

using units::values::Hz;

VdeTerSlot VdeTerSlot::fromAbsoluteSlot(int64_t slot)
{
    const auto offset = (slot % FRAME_SLOTS + FRAME_SLOTS) % FRAME_SLOTS;
    const auto frame = (slot - offset) / FRAME_SLOTS;
    return {frame, static_cast<int>((frame % FRAMES_PER_MINUTE + FRAMES_PER_MINUTE) % FRAMES_PER_MINUTE),
        static_cast<int>(offset % TDMA_CHANNELS), static_cast<int>(offset / TDMA_CHANNELS)};
}

int64_t VdeTerSlot::toAbsoluteSlot(int64_t frame, int tdmaChannel, int frameSlot)
{
    if (tdmaChannel < 0 || tdmaChannel >= TDMA_CHANNELS || frameSlot < 0 || frameSlot >= FRAME_SLOTS_PER_CHANNEL)
        throw cRuntimeError("Invalid VDE-TER TDMA channel or frame slot");
    return frame * FRAME_SLOTS + frameSlot * TDMA_CHANNELS + tdmaChannel;
}

Hz getVdeTerDataFrequency(VdeTerLeg leg)
{
    return Hz(leg == VdeTerLeg::LOWER ? 157237500 : 161837500);
}

Hz getVdeTerBbscFrequency(VdeTerLeg leg)
{
    // Radio Regulations Appendix 18 physical channels 1024 and 2024.
    return Hz(leg == VdeTerLeg::LOWER ? 157200000 : 161800000);
}

VdeTerOpportunity getVdeTerOpportunity(VdeTerMap map, int64_t absolute)
{
    const auto slot = VdeTerSlot::fromAbsoluteSlot(absolute);
    const auto upper = map == VdeTerMap::DEFAULT_UPPER;
    const auto leg = upper ? VdeTerLeg::UPPER : VdeTerLeg::LOWER;
    if (slot.tdmaChannel == 0) {
        if (slot.frameSlot < 3)
            return {slot, leg, upper ? 12 : 0, VdeTerSlotFunction::BBSC, getVdeTerBbscFrequency(leg), Hz(25000)};
        if (map == VdeTerMap::SHARING_SIMPLEX && slot.frameSlot >= 9) {
            const auto function = slot.frameSlot == 9 ? VdeTerSlotFunction::ASC :
                slot.frameSlot == 14 ? VdeTerSlotFunction::DSCH : VdeTerSlotFunction::DC;
            return {slot, leg, static_cast<int>(function), function, getVdeTerDataFrequency(leg), Hz(100000)};
        }
        const auto announcement = upper ? slot.frameSlot % 2 == 0 :
            map == VdeTerMap::CONTROLLED_SIMPLEX && slot.frameSlot >= 9;
        const auto firstRac = upper ? 13 : 1;
        return {slot, leg, firstRac + announcement, announcement ? VdeTerSlotFunction::ASC : VdeTerSlotFunction::RAC,
            getVdeTerDataFrequency(leg), Hz(100000)};
    }

    const auto signaling = slot.frameSlot == VdeTerSlot::FRAME_SLOTS_PER_CHANNEL - 1;
    const auto firstData = upper ? 15 : map == VdeTerMap::SHARING_SIMPLEX ? 5 : map == VdeTerMap::CONTROLLED_SIMPLEX ? 3 : 2;
    const auto channel = firstData + 2 * (slot.tdmaChannel - 1) + signaling;
    return {slot, leg, channel, signaling ? VdeTerSlotFunction::DSCH : VdeTerSlotFunction::DC,
        getVdeTerDataFrequency(leg), Hz(100000)};
}

} // namespace inet::vdes::ter
