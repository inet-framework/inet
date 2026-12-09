// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERSLOTMAP_H
#define __INET_VDETERSLOTMAP_H

#include "inet/common/Units.h"

namespace inet::vdes::ter {

enum class VdeTerLeg { LOWER, UPPER };
enum class VdeTerSlotFunction { BBSC, RAC, ASC, DC, DSCH };
enum class VdeTerMap { DEFAULT_LOWER, DEFAULT_UPPER, CONTROLLED_SIMPLEX, SHARING_SIMPLEX };

struct INET_API VdeTerSlot
{
    static constexpr int TDMA_CHANNELS = 6;
    static constexpr int FRAME_SLOTS_PER_CHANNEL = 15;
    static constexpr int FRAME_SLOTS = TDMA_CHANNELS * FRAME_SLOTS_PER_CHANNEL;
    static constexpr int FRAMES_PER_MINUTE = 25;

    int64_t frame;
    int cyclicFrame;
    int tdmaChannel;
    int frameSlot;

    static VdeTerSlot fromAbsoluteSlot(int64_t slot);
    static int64_t toAbsoluteSlot(int64_t frame, int tdmaChannel, int frameSlot);
};

struct INET_API VdeTerOpportunity
{
    VdeTerSlot slot;
    VdeTerLeg leg;
    int logicalChannel;
    VdeTerSlotFunction function;
    units::values::Hz frequency;
    units::values::Hz bandwidth;
};

INET_API units::values::Hz getVdeTerDataFrequency(VdeTerLeg leg);
INET_API units::values::Hz getVdeTerBbscFrequency(VdeTerLeg leg);
INET_API VdeTerOpportunity getVdeTerOpportunity(VdeTerMap map, int64_t slot);

} // namespace inet::vdes::ter

#endif
