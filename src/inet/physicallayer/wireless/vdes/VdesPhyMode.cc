// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::physicallayer {

const VdesPhyMode& getVdesPhyMode(uint8_t linkId)
{
    // M.2092-2 Table 7. The 248 symbols include the ramps, training and Link ID.
    static const VdesPhyMode modes[] = {
        {1, units::values::Hz(16000), 48, 9600, 248, 1},
        {2, units::values::Hz(16000), 112, 9600, 504, 2},
        {3, units::values::Hz(16000), 176, 9600, 760, 3},
        {5, units::values::Hz(16000), 36, 9600, 248, 1},
        {6, units::values::Hz(16000), 84, 9600, 504, 2},
        {7, units::values::Hz(16000), 132, 9600, 760, 3},
    };
    for (const auto& mode : modes)
        if (linkId == mode.linkId)
            return mode;
    throw cRuntimeError("Unsupported VDES Link ID %u", static_cast<unsigned>(linkId));
}

} // namespace inet::physicallayer
