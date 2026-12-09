// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATBULLETIN_H
#define __INET_VDESATBULLETIN_H

#include "inet/linklayer/vdes/sat/VdeSatMessage_m.h"
#include "inet/linklayer/vdes/sat/VdeSatSlotMap.h"

namespace inet::vdes::sat {

struct INET_API VdeSatBulletin
{
    static constexpr int64_t EPOCH = 946684800;
    static constexpr int WIRE_BYTES = 197;
    static constexpr int FRAGMENTS = 6;

    Ptr<const VdeSatSbbStart> start;
    std::array<VdeSatChannelPair, 6> pairs;
    std::array<uint8_t, 64> signature{};

    using Fragments = std::array<Ptr<const VdeSatMessage>, FRAGMENTS>;

    static VdeSatBulletin makeDefault(const Ptr<const VdeSatSbbStart>& start);
    Fragments encode() const;
    static std::optional<VdeSatBulletin> decode(const Fragments& fragments);
};

} // namespace inet::vdes::sat

#endif
