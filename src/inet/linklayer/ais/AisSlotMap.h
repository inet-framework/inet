// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISSLOTMAP_H
#define __INET_AISSLOTMAP_H

#include <map>
#include <utility>

#include "inet/common/INETDefs.h"

namespace inet::ais {

class AisSlotMap
{
  public:
    struct Allocation {
        uint32_t mmsi;
        bool shore;
    };

  private:
    using Key = std::pair<int, int64_t>;
    std::map<Key, Allocation> slots;

  public:
    const Allocation *find(int frequency, int64_t slot) const;
    void reserve(int frequency, int64_t first, int count, uint32_t mmsi, bool shore);
    void expireBefore(int64_t slot);
    void shift(int64_t offset);
    void clear() { slots.clear(); }
};

} // namespace inet::ais

#endif
