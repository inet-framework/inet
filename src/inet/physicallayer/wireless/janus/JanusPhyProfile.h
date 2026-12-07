// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSPHYPROFILE_H
#define __INET_JANUSPHYPROFILE_H

#include "inet/common/INETDefs.h"
#include "inet/common/Units.h"

namespace inet::janus {

inline constexpr int preambleChips = 32;
inline constexpr int encodedDataChips = 144;
inline constexpr int baselineChips = preambleChips + encodedDataChips;
inline constexpr int observationChips = 16;
inline constexpr int initialObservationChips = 2 * baselineChips;

inline simtime_t janusChipDuration(units::values::Hz bandwidth, int chips)
{
    return SimTime(chips * 26.0 / bandwidth.get());
}

} // namespace inet::janus

#endif
