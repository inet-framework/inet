// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESPHYMODE_H
#define __INET_VDESPHYMODE_H

#include "inet/common/Units.h"

namespace inet::physicallayer {

struct INET_API VdesPhyMode
{
    uint8_t linkId;
    units::values::Hz bandwidth;
    int informationBytes;
    int symbolRate;
    int symbols;
    int slots;

    simtime_t getDuration() const { return SimTime(symbols) / symbolRate; }
};

INET_API const VdesPhyMode& getVdesPhyMode(uint8_t linkId);

} // namespace inet::physicallayer

#endif
