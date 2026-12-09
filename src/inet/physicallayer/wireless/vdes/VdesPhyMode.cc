// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::physicallayer {

const VdesPhyMode& getVdesPhyMode(uint8_t linkId)
{
    // M.2092-2 Tables 7–11. Burst symbols include ramps and training.
    static const VdesPhyMode modes[] = {
        {1, units::values::Hz(16000), 48, 9600, 248, 1},
        {2, units::values::Hz(16000), 112, 9600, 504, 2},
        {3, units::values::Hz(16000), 176, 9600, 760, 3},
        {5, units::values::Hz(16000), 36, 9600, 248, 1},
        {6, units::values::Hz(16000), 84, 9600, 504, 2},
        {7, units::values::Hz(16000), 132, 9600, 760, 3},
        {11, units::values::Hz(25000), 54, 19200, 496, 1},
        {17, units::values::Hz(100000), 234, 76800, 1984, 1},
        {19, units::values::Hz(100000), 702, 76800, 1984, 1},
        {20, units::values::Hz(50000), 12, 2100, 263, 5},
        {21, units::values::Hz(50000), 92, 33600, 627, 1},
        {25, units::values::Hz(50000), 597, 4200, 10046, 90},
        {28, units::values::Hz(100000), 2640, 36000, 86112, 90},
        {32, units::values::Hz(50000), 39, 4200, 1645, 15},
    };
    for (const auto& mode : modes)
        if (linkId == mode.linkId)
            return mode;
    throw cRuntimeError("Unsupported VDES Link ID %u", static_cast<unsigned>(linkId));
}

} // namespace inet::physicallayer
