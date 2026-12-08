// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/ais/AisNmeaEncoder.h"

#include <algorithm>
#include <cstdio>

namespace inet::ais {

std::vector<std::string> AisNmeaEncoder::encode(const std::vector<bool>& bits, bool own, char channel, int sequenceId)
{
    if (bits.empty() || bits.size() > 3240 || (channel != 'A' && channel != 'B') || sequenceId < 0 || sequenceId > 9)
        throw cRuntimeError("Invalid AIS NMEA encoder input");

    std::string payload;
    for (size_t offset = 0; offset < bits.size(); offset += 6) {
        unsigned value = 0;
        for (size_t index = 0; index < 6; ++index)
            value = (value << 1) | (offset + index < bits.size() && bits[offset + index]);
        payload.push_back(char(value < 40 ? value + 48 : value + 56));
    }
    const int fill = (6 - bits.size() % 6) % 6;
    const size_t count = payload.size() <= 61 ? 1 : (payload.size() + 59) / 60;
    std::vector<std::string> sentences;
    for (size_t index = 0; index < count; ++index) {
        auto fragment = payload.substr(index * 60, count == 1 ? 61 : 60);
        std::string body = std::string("AI") + (own ? "VDO," : "VDM,") + std::to_string(count) + "," +
            std::to_string(index + 1) + "," + (count > 1 ? std::to_string(sequenceId) : "") + "," + channel + "," +
            fragment + "," + std::to_string(index + 1 == count ? fill : 0);
        unsigned checksum = 0;
        for (unsigned char character : body)
            checksum ^= character;
        char suffix[6];
        std::snprintf(suffix, sizeof(suffix), "*%02X\r\n", checksum);
        sentences.push_back("!" + body + suffix);
    }
    return sentences;
}

} // namespace inet::ais
