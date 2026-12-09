// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESSLOTCLOCK_H
#define __INET_VDESSLOTCLOCK_H

#include <cmath>

#include "inet/common/INETDefs.h"

namespace inet::vdes {

/**
 * Maps the common UTC slot grid to the simulation clock. The configured epoch
 * is the integer number of POSIX seconds at simulation time zero.
 */
class VdesSlotClock
{
  private:
    int64_t epochSeconds;

  public:
    static constexpr int SLOTS_PER_MINUTE = 2250;

    explicit VdesSlotClock(int64_t epochSeconds = 0) : epochSeconds(epochSeconds) {}

    simtime_t atSlot(int64_t slot) const
    {
        // M.2092-2 A3-4.3.4. One slot is exactly 2/75 seconds.
        const auto remainder = (slot % 75 + 75) % 75;
        const auto scale = SimTime::getScale();
        const auto ticks = 2 * remainder * (scale / 75) +
                           (2 * remainder * (scale % 75) + 37) / 75;
        const auto seconds = 2 * ((slot - remainder) / 75) - epochSeconds;
        return SimTime(seconds, SIMTIME_S) + SimTime::fromRaw(ticks);
    }

    int64_t slotAt(simtime_t time) const
    {
        const auto elapsedSeconds = time.inUnit(SIMTIME_S);
        const auto seconds = epochSeconds + elapsedSeconds;
        const auto fraction = time - SimTime(elapsedSeconds, SIMTIME_S);
        auto slot = (seconds / 2) * 75 + static_cast<int64_t>(std::floor((seconds % 2 + fraction.dbl()) * 37.5));
        if (atSlot(slot + 1) <= time)
            ++slot;
        else if (atSlot(slot) > time)
            --slot;
        return slot;
    }
};

} // namespace inet::vdes

#endif
