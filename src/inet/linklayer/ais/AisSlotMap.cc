// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisSlotMap.h"

namespace inet::ais {

const AisSlotMap::Allocation *AisSlotMap::find(int frequency, int64_t slot) const
{
    const auto entry = slots.find({frequency, slot});
    return entry == slots.end() ? nullptr : &entry->second;
}

void AisSlotMap::reserve(int frequency, int64_t first, int count, uint32_t mmsi, bool shore)
{
    for (int i = 0; i < count; ++i) {
        const Key key{frequency, first + i};
        const auto previous = slots.find(key);
        if (previous == slots.end() || !previous->second.shore)
            slots.insert_or_assign(key, Allocation{mmsi, shore});
    }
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
    std::map<Key, Allocation> shifted;
    for (const auto& entry : slots)
        shifted.emplace(Key{entry.first.first, entry.first.second + offset}, entry.second);
    slots.swap(shifted);
}

} // namespace inet::ais
