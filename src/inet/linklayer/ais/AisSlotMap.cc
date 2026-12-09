// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisSlotMap.h"

#include <algorithm>

#include "inet/linklayer/ais/AisFrameCodec.h"

namespace inet::ais {

const AisSlotMap::Allocations *AisSlotMap::find(int frequency, int64_t slot) const
{
    const auto entry = slots.find({frequency, slot});
    return entry == slots.end() ? nullptr : &entry->second;
}

bool AisSlotMap::hasShoreReservation(int frequency, int64_t first, int count) const
{
    for (int i = 0; i < count; ++i) {
        const auto *allocations = find(frequency, first + i);
        if (allocations && std::any_of(allocations->begin(), allocations->end(),
                [](const auto& allocation) { return allocation.shore; }))
            return true;
    }
    return false;
}

void AisSlotMap::addAllocation(const Key& key, const Allocation& allocation)
{
    auto& allocations = slots[key];
    const auto existing = std::find_if(allocations.begin(), allocations.end(), [&](const auto& entry) {
            return entry.mmsi == allocation.mmsi && entry.shore == allocation.shore &&
                entry.recurring == allocation.recurring;
        });
    if (existing == allocations.end())
        allocations.push_back(allocation);
    else if (allocation.timeoutZeroTarget)
        existing->timeoutZeroTarget = true;
}

void AisSlotMap::reserve(int frequency, int64_t first, int count, uint32_t mmsi, bool shore, bool recurring)
{
    for (int i = 0; i < count; ++i)
        addAllocation({frequency, first + i}, {mmsi, shore, recurring});
}

void AisSlotMap::updateSotdma(int frequency, int64_t currentSlot, uint32_t mmsi, unsigned timeout, unsigned submessage)
{
    for (unsigned frame = 1; frame <= 3; ++frame) {
        const Key key{frequency, currentSlot + frame * AIS_SLOTS_PER_FRAME};
        if (frame <= timeout)
            addAllocation(key, {mmsi, false, true});
        else if (const auto entry = slots.find(key); entry != slots.end()) {
            auto& allocations = entry->second;
            const auto allocation = std::find_if(allocations.begin(), allocations.end(), [&](const auto& candidate) {
                return candidate.mmsi == mmsi && candidate.recurring;
            });
            if (allocation != allocations.end())
                allocations.erase(allocation);
            if (allocations.empty())
                slots.erase(entry);
        }
    }
    if (timeout == 0 && submessage != 0)
        addAllocation({frequency, currentSlot + submessage}, {mmsi, false, false, true});
}

void AisSlotMap::expireBefore(int64_t slot)
{
    for (auto entry = slots.begin(); entry != slots.end(); ) {
        if (entry->first.second < slot)
            entry = slots.erase(entry);
        else
            ++entry;
    }
}

void AisSlotMap::shift(int64_t offset)
{
    if (offset == 0)
        return;
    decltype(slots) shifted;
    for (auto& entry : slots)
        shifted.emplace(Key{entry.first.first, entry.first.second + offset}, std::move(entry.second));
    slots.swap(shifted);
}

} // namespace inet::ais
