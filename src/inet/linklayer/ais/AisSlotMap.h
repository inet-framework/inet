// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISSLOTMAP_H
#define __INET_AISSLOTMAP_H

#include <map>
#include <utility>
#include <vector>

#include "inet/common/INETDefs.h"

namespace inet::ais {

class AisSlotMap
{
  public:
    struct Allocation {
        uint32_t mmsi;
        bool shore;
        bool recurring = false;
        bool timeoutZeroTarget = false;
    };

    using Allocations = std::vector<Allocation>;

  private:
    using Key = std::pair<int, int64_t>;
    std::map<Key, Allocations> slots;

    void addAllocation(const Key& key, const Allocation& allocation);

  public:
    const Allocations *find(int frequency, int64_t slot) const;
    bool hasShoreReservation(int frequency, int64_t first, int count) const;
    void reserve(int frequency, int64_t first, int count, uint32_t mmsi, bool shore, bool recurring = false);
    void updateSotdma(int frequency, int64_t currentSlot, uint32_t mmsi, unsigned timeout, unsigned submessage);
    void expireBefore(int64_t slot);
    void shift(int64_t offset);
    void clear() { slots.clear(); }
};

} // namespace inet::ais

#endif
