// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::physicallayer {

const VdesPhyMode& getVdesPhyMode(uint8_t linkId)
{
    // M.2092-2 Table 7. The 248 symbols include the ramps, training and Link ID.
    static const VdesPhyMode asmMode1{1, units::values::Hz(16000), 48, 9600, 248, 1};
    static const VdesPhyMode asmMode5{5, units::values::Hz(16000), 36, 9600, 248, 1};
    if (linkId == asmMode1.linkId)
        return asmMode1;
    if (linkId == asmMode5.linkId)
        return asmMode5;
    throw cRuntimeError("Unsupported VDES Link ID %u", static_cast<unsigned>(linkId));
}

} // namespace inet::physicallayer
