// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATSLOTMAP_H
#define __INET_VDESATSLOTMAP_H

#include <array>
#include <optional>
#include <vector>

#include "inet/linklayer/vdes/VdesSlotClock.h"

namespace inet::vdes::sat {

enum class VdeSatSlotFunction : uint8_t { BBSC, ASC, DSCH, RAC, DC, EMPTY, GUARD };

struct INET_API VdeSatChannelPair
{
    uint16_t downlinkChannel;
    uint16_t uplinkChannel;
    uint8_t downlinkBandwidth;
    uint8_t uplinkBandwidth;
    std::array<uint8_t, 12> lengths;
    std::array<VdeSatSlotFunction, 12> functions;

    static VdeSatChannelPair defaultPair(size_t index);
};

struct VdeSatOpportunity
{
    int64_t first;
    int length;
    int logicalChannel;
    int64_t subframe;
    VdeSatSlotFunction function;
};

class INET_API VdeSatSlotMap
{
  private:
    std::vector<VdeSatOpportunity> opportunities;
    int subframes = 0;

  public:
    static std::optional<VdeSatSlotMap> expand(const VdeSatChannelPair& pair);
    static int slotInMinute(int64_t absoluteSlot);

    VdeSatOpportunity at(int64_t absoluteSlot) const;
    std::optional<VdeSatOpportunity> next(VdeSatSlotFunction function, int64_t first) const;
    bool fits(int64_t first, int slots, VdeSatSlotFunction function) const;
    std::optional<VdeSatOpportunity> inSubframe(VdeSatSlotFunction function, int64_t subframe) const;
    std::optional<VdeSatOpportunity> dataChannel(int64_t subframe, int logicalChannel) const;
    std::vector<int64_t> racStarts(int64_t first, int intervals) const;
    int64_t subframeAt(int64_t slot) const { return at(slot).subframe; }
    int subframesPerMinute() const { return subframes; }
};

} // namespace inet::vdes::sat

#endif
