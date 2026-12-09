// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERUNSIGNEDSEGMENT_H
#define __INET_VDETERUNSIGNEDSEGMENT_H

#include <optional>
#include <vector>

#include "inet/common/INETDefs.h"

namespace inet::vdes::ter {

struct INET_API VdeTerUnsignedSegment
{
    static constexpr int HEADER_BYTES = 4;
    static constexpr int MAX_PAYLOAD_BYTES = UINT16_MAX;
    static constexpr int SEQUENCE_SPACE = 1 << 14;

    uint16_t sequence;
    uint16_t payloadBytes;

    static std::vector<uint8_t> encode(uint16_t sequence, const std::vector<uint8_t>& payload);
    static std::optional<VdeTerUnsignedSegment> readHeader(const std::vector<uint8_t>& bytes);
};

} // namespace inet::vdes::ter

#endif
