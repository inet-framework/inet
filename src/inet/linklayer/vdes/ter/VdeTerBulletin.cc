// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerBulletin.h"

#include "inet/common/MemoryInputStream.h"
#include "inet/common/MemoryOutputStream.h"
#include "inet/linklayer/vdes/VdesSlotClock.h"

namespace inet::vdes::ter {

namespace {

struct LogicalChannel
{
    uint8_t function;
    uint8_t duration;
    bool repeats = false;
};

constexpr std::array<LogicalChannel, 13> simplexChannels{{
    {0, 3}, {1, 6}, {2, 6}, {3, 14}, {4, 1}, {3, 14}, {4, 1},
    {3, 14}, {4, 1}, {3, 14}, {4, 1}, {3, 14}, {4, 1}
}};
constexpr std::array<LogicalChannel, 15> sharingChannels{{
    {0, 3}, {1, 6}, {2, 1}, {3, 4}, {4, 1}, {3, 14}, {4, 1}, {3, 14},
    {4, 1}, {3, 14}, {4, 1}, {3, 14}, {4, 1}, {3, 14}, {4, 1}
}};
constexpr std::array<LogicalChannel, 12> lowerChannels{{
    {0, 3}, {1, 12}, {3, 14}, {4, 1}, {3, 14}, {4, 1},
    {3, 14}, {4, 1}, {3, 14}, {4, 1}, {3, 14}, {4, 1}
}};
constexpr std::array<LogicalChannel, 13> upperChannels{{
    {0, 3}, {1, 1, true}, {2, 1, true}, {3, 14}, {4, 1}, {3, 14}, {4, 1},
    {3, 14}, {4, 1}, {3, 14}, {4, 1}, {3, 14}, {4, 1}
}};
constexpr int antimeridian = 108000;
constexpr int pole = 54000;

bool valid(const VdeTerBulletin& bulletin)
{
    return bulletin.lifetimeMinutes != 0 && bulletin.racInterval <= 511 && bulletin.shortDataLimit <= 127 &&
        (!bulletin.duplex || (bulletin.upperRacInterval <= 511 && bulletin.upperShortDataLimit <= 127)) &&
        bulletin.east >= -antimeridian && bulletin.east <= antimeridian &&
        bulletin.west >= -antimeridian && bulletin.west <= antimeridian &&
        bulletin.north <= pole && bulletin.south >= -pole && bulletin.north >= bulletin.south &&
        bulletin.priority <= 3 && !(bulletin.duplex && bulletin.sharingSimplex);
}

void writeSigned(MemoryOutputStream& stream, int value, int bits)
{
    stream.writeNBitsOfUint64Be(value & ((1 << bits) - 1), bits);
}

int readSigned(MemoryInputStream& stream, int bits)
{
    const int value = stream.readNBitsToUint64Be(bits);
    const int sign = 1 << (bits - 1);
    return (value ^ sign) - sign;
}

template<size_t N>
void writePhysicalChannel(MemoryOutputStream& stream, uint8_t number, uint16_t frequency, bool mobileTransmit,
    uint16_t interval, uint8_t limit, const std::array<LogicalChannel, N>& channels)
{
    stream.writeByte(number);
    stream.writeNBitsOfUint64Be(frequency, 12);
    stream.writeBit(false);
    stream.writeUint2(2);
    stream.writeBit(mobileTransmit);
    stream.writeNBitsOfUint64Be(interval, 9);
    stream.writeNBitsOfUint64Be(limit, 7);
    for (int tdma = 0; tdma < 6; tdma++)
        stream.writeNBitsOfUint64Be(tdma == 0 ? N - 10 : 2, 6);
    for (const auto& channel : channels) {
        stream.writeNBitsOfUint64Be(channel.function, 3);
        stream.writeBit(channel.repeats);
        stream.writeByte(channel.duration);
    }
    if constexpr (N % 2 == 0)
        stream.writeNBitsOfUint64Be(0, 4);
}

template<size_t N>
bool readPhysicalChannel(MemoryInputStream& stream, uint8_t number, uint16_t frequency, bool& mobileTransmit,
    uint16_t& interval, uint8_t& limit, const std::array<LogicalChannel, N>& channels)
{
    if (stream.readByte() != number || stream.readNBitsToUint64Be(12) != frequency || stream.readBit() || stream.readUint2() != 2)
        return false;
    mobileTransmit = stream.readBit();
    interval = stream.readNBitsToUint64Be(9);
    limit = stream.readNBitsToUint64Be(7);
    for (int tdma = 0; tdma < 6; tdma++)
        if (stream.readNBitsToUint64Be(6) != (tdma == 0 ? N - 10 : 2))
            return false;
    for (const auto& channel : channels)
        if (stream.readNBitsToUint64Be(3) != channel.function || stream.readBit() != channel.repeats || stream.readByte() != channel.duration)
            return false;
    if constexpr (N % 2 == 0)
        return stream.readNBitsToUint64Be(4) == 0;
    return true;
}

} // namespace

bool VdeTerBulletin::contains(int longitude, int latitude) const
{
    // AIS reporting coordinates are in ten-thousandths of an arcminute.
    constexpr int scale = 1000;
    if (longitude < -antimeridian * scale || longitude > antimeridian * scale ||
        latitude < south * scale || latitude > north * scale)
        return false;
    const auto containsLongitude = [this](int value) {
        return west <= east ? value >= west * scale && value <= east * scale :
            value >= west * scale || value <= east * scale;
    };
    return containsLongitude(longitude) ||
        (std::abs(longitude) == antimeridian * scale && containsLongitude(-longitude));
}

int64_t VdeTerBulletin::getStartSlot() const
{
    // The first complete physical-slot start at or after the encoded UTC second.
    return ((EPOCH + startSeconds) * 75 + 1) / 2;
}

int64_t VdeTerBulletin::getExpirySlot() const
{
    return getStartSlot() + int64_t(lifetimeMinutes) * VdesSlotClock::SLOTS_PER_MINUTE;
}

std::vector<uint8_t> VdeTerBulletin::encode() const
{
    if (!valid(*this))
        throw cRuntimeError("Invalid VDE-TER bulletin-board fields");
    MemoryOutputStream stream;
    stream.writeUint32Be(startSeconds);
    stream.writeUint16Be(lifetimeMinutes);
    stream.writeByte(15);
    stream.writeByte(duplex ? 2 : 1);
    if (duplex) {
        writePhysicalChannel(stream, 0, 1284, mobileTransmit, racInterval, shortDataLimit, lowerChannels);
        writePhysicalChannel(stream, 1, 2284, upperMobileTransmit, upperRacInterval, upperShortDataLimit, upperChannels);
    }
    else if (sharingSimplex)
        writePhysicalChannel(stream, 0, 1284, mobileTransmit, racInterval, shortDataLimit, sharingChannels);
    else
        writePhysicalChannel(stream, 0, 1284, mobileTransmit, racInterval, shortDataLimit, simplexChannels);
    stream.writeByte(0);
    writeSigned(stream, east, 18);
    writeSigned(stream, north, 17);
    writeSigned(stream, west, 18);
    writeSigned(stream, south, 17);
    stream.writeUint2(priority);
    for (const auto byte : certificate)
        stream.writeByte(byte);
    for (const auto byte : authentication)
        stream.writeByte(byte);
    ASSERT(stream.getLength() == B(duplex ? DUPLEX_WIRE_BYTES : sharingSimplex ? SHARING_WIRE_BYTES : WIRE_BYTES));
    return stream.getData();
}

std::optional<VdeTerBulletin> VdeTerBulletin::decode(const std::vector<uint8_t>& bytes)
{
    if (bytes.size() != WIRE_BYTES && bytes.size() != DUPLEX_WIRE_BYTES && bytes.size() != SHARING_WIRE_BYTES)
        return std::nullopt;
    MemoryInputStream stream(bytes);
    VdeTerBulletin bulletin;
    bulletin.startSeconds = stream.readUint32Be();
    bulletin.lifetimeMinutes = stream.readUint16Be();
    bulletin.duplex = bytes.size() == DUPLEX_WIRE_BYTES;
    bulletin.sharingSimplex = bytes.size() == SHARING_WIRE_BYTES;
    if (stream.readByte() != 15 || stream.readByte() != (bulletin.duplex ? 2 : 1))
        return std::nullopt;
    if (bulletin.duplex) {
        if (!readPhysicalChannel(stream, 0, 1284, bulletin.mobileTransmit, bulletin.racInterval, bulletin.shortDataLimit, lowerChannels) ||
            !readPhysicalChannel(stream, 1, 2284, bulletin.upperMobileTransmit, bulletin.upperRacInterval, bulletin.upperShortDataLimit, upperChannels))
            return std::nullopt;
    }
    else if (bulletin.sharingSimplex ?
        !readPhysicalChannel(stream, 0, 1284, bulletin.mobileTransmit, bulletin.racInterval, bulletin.shortDataLimit, sharingChannels) :
        !readPhysicalChannel(stream, 0, 1284, bulletin.mobileTransmit, bulletin.racInterval, bulletin.shortDataLimit, simplexChannels))
        return std::nullopt;
    if (stream.readByte() != 0)
        return std::nullopt;
    bulletin.east = readSigned(stream, 18);
    bulletin.north = readSigned(stream, 17);
    bulletin.west = readSigned(stream, 18);
    bulletin.south = readSigned(stream, 17);
    bulletin.priority = stream.readUint2();
    for (auto& byte : bulletin.certificate)
        byte = stream.readByte();
    for (auto& byte : bulletin.authentication)
        byte = stream.readByte();
    if (!valid(bulletin))
        return std::nullopt;
    return bulletin;
}

} // namespace inet::vdes::ter
