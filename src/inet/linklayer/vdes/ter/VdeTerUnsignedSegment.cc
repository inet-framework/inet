// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerUnsignedSegment.h"

namespace inet::vdes::ter {

std::vector<uint8_t> VdeTerUnsignedSegment::encode(uint16_t sequence, const std::vector<uint8_t>& payload)
{
    if (sequence >= SEQUENCE_SPACE || payload.size() > MAX_PAYLOAD_BYTES)
        throw cRuntimeError("Invalid VDE-TER unsigned segment");
    const auto length = payload.size();
    std::vector<uint8_t> segment{
        static_cast<uint8_t>(sequence >> 8), static_cast<uint8_t>(sequence),
        static_cast<uint8_t>(length >> 8), static_cast<uint8_t>(length)
    };
    segment.insert(segment.end(), payload.begin(), payload.end());
    return segment;
}

std::optional<VdeTerUnsignedSegment> VdeTerUnsignedSegment::readHeader(const std::vector<uint8_t>& bytes)
{
    if (bytes.size() < HEADER_BYTES || (bytes[0] & 0xC0) != 0)
        return std::nullopt;
    return VdeTerUnsignedSegment{static_cast<uint16_t>(bytes[0] << 8 | bytes[1]),
        static_cast<uint16_t>(bytes[2] << 8 | bytes[3])};
}

} // namespace inet::vdes::ter
