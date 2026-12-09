// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERBULLETIN_H
#define __INET_VDETERBULLETIN_H

#include <array>
#include <optional>
#include <vector>

#include "inet/common/INETDefs.h"

namespace inet::vdes::ter {

/**
 * Decoded M.2092-2 Table 43 value for the controlled terrestrial profiles.
 * The two authentication fields are opaque under scenario trust.
 */
struct INET_API VdeTerBulletin
{
    static constexpr int64_t EPOCH = 946684800;
    static constexpr int WIRE_BYTES = 117;
    static constexpr int DUPLEX_WIRE_BYTES = 145;
    static constexpr int SHARING_WIRE_BYTES = 120;

    uint32_t startSeconds = 0;
    uint16_t lifetimeMinutes = 0;
    uint16_t racInterval = 0;
    uint8_t shortDataLimit = 8;
    bool mobileTransmit = true;
    bool duplex = false;
    bool sharingSimplex = false;
    uint16_t upperRacInterval = 0;
    uint8_t upperShortDataLimit = 8;
    bool upperMobileTransmit = true;
    int32_t east = 108000;
    int32_t north = 54000;
    int32_t west = -108000;
    int32_t south = -54000;
    uint8_t priority = 0;
    std::array<uint8_t, 6> certificate{};
    std::array<uint8_t, 64> authentication{};

    bool contains(int longitude, int latitude) const;
    int64_t getStartSlot() const;
    int64_t getExpirySlot() const;
    std::vector<uint8_t> encode() const;
    static std::optional<VdeTerBulletin> decode(const std::vector<uint8_t>& bytes);
};

} // namespace inet::vdes::ter

#endif
