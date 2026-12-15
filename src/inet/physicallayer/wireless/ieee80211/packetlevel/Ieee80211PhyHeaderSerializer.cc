//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (legacy PHY header serialization and OFDM SIGNAL encoding)
//


#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211PhyHeaderSerializer.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211OfdmSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211PhyHeader_m.h"

namespace inet {

namespace  physicallayer {

namespace {

constexpr uint8_t DSSS_LENGTH_EXTENSION = 0x80;

uint16_t packFhssFields(const Ieee80211FhssPhyHeader& header)
{
    return (header.getPlw() & 0x0FFF) | (header.getPsf() << 12);
}

bool isDsssSignal(uint8_t signal, bool highRate)
{
    return signal == 10 || signal == 20 || (highRate && (signal == 55 || signal == 110));
}

uint16_t encodeDsssLength(uint8_t signal, int64_t octets)
{
    // IEEE Std 802.11-2024, 15.3.3.6 and 16.2.3.6. SIGNAL is in 100 kb/s.
    if (signal == 0 || octets < 0 || octets > (65535 * signal) / 80)
        throw cRuntimeError("Cannot encode DSSS PLCP LENGTH for SIGNAL %u and %lld PSDU octets",
                unsigned(signal), static_cast<long long>(octets));
    return (octets * 80 + signal - 1) / signal;
}

void writeDsssHeader(MemoryOutputStream& stream, const Ieee80211DsssPhyHeader& header, bool highRate)
{
    auto signal = header.getSignal();
    if (!isDsssSignal(signal, highRate))
        throw cRuntimeError("Invalid DSSS PLCP SIGNAL %u", unsigned(signal));
    stream.writeByte(signal);
    stream.writeByte(header.getService());
    stream.writeUint16Le(encodeDsssLength(signal, header.getLengthField().get<B>()));
    stream.writeUint16Le(header.getFcs());
}

void readDsssHeader(MemoryInputStream& stream, Ieee80211DsssPhyHeader& header, bool highRate)
{
    auto signal = stream.readByte();
    auto service = stream.readByte();
    auto length = stream.readUint16Le();
    header.setSignal(signal);
    header.setService(service);
    header.setFcs(stream.readUint16Le());
    header.setFcsMode(FCS_COMPUTED);
    if (!isDsssSignal(signal, highRate)) {
        header.markIncorrect();
        return;
    }
    const bool lengthExtension = signal == 110 && (service & DSSS_LENGTH_EXTENSION) != 0;
    int octets = length * signal / 80 - lengthExtension;
    if (octets < 0 || encodeDsssLength(signal, octets) != length ||
            (signal == 110 && computeIeee80211DsssLengthExtension(signal, octets) != (service & DSSS_LENGTH_EXTENSION)))
        header.markIncorrect();
    else
        header.setLengthField(B(octets));
}

void writeOfdmSignal(MemoryOutputStream& stream, uint8_t rate, bool reserved, uint16_t length, bool parity, uint8_t tail)
{
    auto signal = packIeee80211OfdmSignalField(rate, reserved, length, parity, tail);
    stream.writeByte(signal & 0xFF);
    stream.writeByte((signal >> 8) & 0xFF);
    stream.writeByte((signal >> 16) & 0xFF);
}

void readOfdmSignal(MemoryInputStream& stream, uint8_t& rate, bool& reserved, uint16_t& length, bool& parity, uint8_t& tail)
{
    uint32_t signal = stream.readByte();
    signal |= stream.readByte() << 8;
    signal |= stream.readByte() << 16;
    auto field = unpackIeee80211OfdmSignalField(signal);
    rate = field.rate;
    reserved = field.reserved;
    length = field.length;
    parity = field.parity;
    tail = field.tail;
}

// IEEE Std 802.11-2024, 19.3.9.4.4. The register is reflected so C7 occupies
// bit 0 of the result, matching the first transmitted CRC bit.
uint8_t computeHtSignalCrc(uint64_t signal)
{
    uint8_t crc = 0xFF;
    for (int i = 0; i < 34; i++) {
        bool feedback = (crc ^ (signal >> i)) & 1;
        crc >>= 1;
        if (feedback)
            crc ^= 0xE0; // Reflected polynomial x^8 + x^2 + x + 1
    }
    return crc ^ 0xFF;
}

} // namespace

uint16_t computeIeee80211FhssPlcpHec(const Ieee80211FhssPhyHeader& header)
{
    // IEEE Std 802.11-2012, 14.4.3.3: feed PLW and PSF least significant bit first.
    // The reflected remainder puts the highest conventional coefficient in the first wire bit.
    auto fields = packFhssFields(header);
    const uint8_t bytes[] = {static_cast<uint8_t>(fields), static_cast<uint8_t>(fields >> 8)};
    return crc16_ccitt(bytes, sizeof(bytes), 0xFFFF) ^ 0xFFFF;
}

uint8_t computeIeee80211DsssLengthExtension(uint8_t signal, int64_t psduOctets)
{
    return signal == 110 && encodeDsssLength(signal, psduOctets) * signal - psduOctets * 80 >= 80 ?
            DSSS_LENGTH_EXTENSION : 0;
}

uint16_t computeIeee80211DsssPlcpCrc(const Ieee80211DsssPhyHeader& header)
{
    auto length = encodeDsssLength(header.getSignal(), header.getLengthField().get<B>());
    const uint8_t bytes[] = {header.getSignal(), header.getService(),
        static_cast<uint8_t>(length), static_cast<uint8_t>(length >> 8)};
    // IEEE Std 802.11-2024, 15.3.3.7 and 16.2.3.7.
    return crc16_ccitt(bytes, sizeof(bytes), 0xFFFF) ^ 0xFFFF;
}

Register_Serializer(Ieee80211FhssPhyHeader, Ieee80211FhssPhyHeaderSerializer);
Register_Serializer(Ieee80211IrPhyHeader, Ieee80211IrPhyHeaderSerializer);
Register_Serializer(Ieee80211DsssPhyHeader, Ieee80211DsssPhyHeaderSerializer);
Register_Serializer(Ieee80211HrDsssPhyHeader, Ieee80211HrDsssPhyHeaderSerializer);
Register_Serializer(Ieee80211OfdmPhyHeader, Ieee80211OfdmPhyHeaderSerializer);
Register_Serializer(Ieee80211ErpOfdmPhyHeader, Ieee80211ErpOfdmPhyHeaderSerializer);
Register_Serializer(Ieee80211HtPhyHeader, Ieee80211HtPhyHeaderSerializer);
Register_Serializer(Ieee80211VhtPhyHeader, Ieee80211VhtPhyHeaderSerializer);

/**
 * FHSS
 */
void Ieee80211FhssPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto fhssPhyHeader = dynamicPtrCast<const Ieee80211FhssPhyHeader>(chunk);
    stream.writeUint16Le(packFhssFields(*fhssPhyHeader));
    stream.writeUint16Le(fhssPhyHeader->getFcs());
}

const Ptr<Chunk> Ieee80211FhssPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto fhssPhyHeader = makeShared<Ieee80211FhssPhyHeader>();
    auto fields = stream.readUint16Le();
    auto plw = fields & 0x0FFF;
    fhssPhyHeader->setPlw(plw);
    fhssPhyHeader->setPsf(fields >> 12);
    fhssPhyHeader->setLengthField(B(plw));
    fhssPhyHeader->setFcs(stream.readUint16Le());
    fhssPhyHeader->setFcsMode(FCS_COMPUTED);
    if (plw == 0)
        fhssPhyHeader->markIncorrect();
    return fhssPhyHeader;
}

/**
 * IR
 */
void Ieee80211IrPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto irPhyHeader = dynamicPtrCast<const Ieee80211IrPhyHeader>(chunk);
    stream.writeUint16Be(irPhyHeader->getFcs());
}

const Ptr<Chunk> Ieee80211IrPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto irPhyHeader = makeShared<Ieee80211IrPhyHeader>();
    irPhyHeader->setFcs(stream.readUint16Be());
    irPhyHeader->setFcsMode(FCS_COMPUTED);
    return irPhyHeader;
}

/**
 * DSSS
 */
void Ieee80211DsssPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto dsssPhyHeader = dynamicPtrCast<const Ieee80211DsssPhyHeader>(chunk);
    writeDsssHeader(stream, *dsssPhyHeader, false);
}

const Ptr<Chunk> Ieee80211DsssPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto dsssPhyHeader = makeShared<Ieee80211DsssPhyHeader>();
    readDsssHeader(stream, *dsssPhyHeader, false);
    return dsssPhyHeader;
}

/**
 * HR/DSSS
 */
void Ieee80211HrDsssPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto hrDsssPhyHeader = dynamicPtrCast<const Ieee80211HrDsssPhyHeader>(chunk);
    writeDsssHeader(stream, *hrDsssPhyHeader, true);
}

const Ptr<Chunk> Ieee80211HrDsssPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto hrDsssPhyHeader = makeShared<Ieee80211HrDsssPhyHeader>();
    readDsssHeader(stream, *hrDsssPhyHeader, true);
    return hrDsssPhyHeader;
}

/**
 * OFDM
 */
void Ieee80211OfdmPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto ofdmPhyHeader = dynamicPtrCast<const Ieee80211OfdmPhyHeader>(chunk);
    writeOfdmSignal(stream, ofdmPhyHeader->getRate(), ofdmPhyHeader->getReserved(), ofdmPhyHeader->getLengthField().get<B>(), ofdmPhyHeader->getParity(), ofdmPhyHeader->getTail());
    stream.writeUint16Le(ofdmPhyHeader->getService());
}

const Ptr<Chunk> Ieee80211OfdmPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto ofdmPhyHeader = makeShared<Ieee80211OfdmPhyHeader>();
    uint8_t rate;
    bool reserved;
    uint16_t length;
    bool parity;
    uint8_t tail;
    readOfdmSignal(stream, rate, reserved, length, parity, tail);
    ofdmPhyHeader->setRate(rate);
    ofdmPhyHeader->setReserved(reserved);
    ofdmPhyHeader->setLengthField(B(length));
    ofdmPhyHeader->setParity(parity);
    ofdmPhyHeader->setTail(tail);
    ofdmPhyHeader->setService(stream.readUint16Le());
    return ofdmPhyHeader;
}

/**
 * ERP OFDM
 */
void Ieee80211ErpOfdmPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto erpOfdmPhyHeader = dynamicPtrCast<const Ieee80211ErpOfdmPhyHeader>(chunk);
    writeOfdmSignal(stream, erpOfdmPhyHeader->getRate(), erpOfdmPhyHeader->getReserved(), erpOfdmPhyHeader->getLengthField().get<B>(), erpOfdmPhyHeader->getParity(), erpOfdmPhyHeader->getTail());
    stream.writeUint16Le(erpOfdmPhyHeader->getService());
}

const Ptr<Chunk> Ieee80211ErpOfdmPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto erpOfdmPhyHeader = makeShared<Ieee80211ErpOfdmPhyHeader>();
    uint8_t rate;
    bool reserved;
    uint16_t length;
    bool parity;
    uint8_t tail;
    readOfdmSignal(stream, rate, reserved, length, parity, tail);
    erpOfdmPhyHeader->setRate(rate);
    erpOfdmPhyHeader->setReserved(reserved);
    erpOfdmPhyHeader->setLengthField(B(length));
    erpOfdmPhyHeader->setParity(parity);
    erpOfdmPhyHeader->setTail(tail);
    erpOfdmPhyHeader->setService(stream.readUint16Le());
    return erpOfdmPhyHeader;
}

/**
 * HT
 */
void Ieee80211HtPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto htPhyHeader = dynamicPtrCast<const Ieee80211HtPhyHeader>(chunk);
    auto length = htPhyHeader->getLengthField().get<B>();
    if (length < 0 || length > 0xFFFF)
        throw cRuntimeError("HT-SIG PSDU length is outside the 16-bit field");
    // IEEE Std 802.11-2024, Table 19-11 and Figure 19-6. Bit 0 is sent first.
    uint64_t signal = (htPhyHeader->getMcs() & 0x7F) |
            (uint64_t(htPhyHeader->getFortyMhz()) << 7) |
            (uint64_t(length) << 8) |
            (uint64_t(htPhyHeader->getSmoothing()) << 24) |
            (uint64_t(htPhyHeader->getNotSounding()) << 25) |
            (uint64_t(htPhyHeader->getReserved()) << 26) |
            (uint64_t(htPhyHeader->getAggregation()) << 27) |
            (uint64_t(htPhyHeader->getStbc() & 3) << 28) |
            (uint64_t(htPhyHeader->getLdpc()) << 30) |
            (uint64_t(htPhyHeader->getShortGuardInterval()) << 31) |
            (uint64_t(htPhyHeader->getNumExtensionSpatialStreams() & 3) << 32);
    signal |= (uint64_t(computeHtSignalCrc(signal)) << 34) | (uint64_t(htPhyHeader->getTail() & 0x3F) << 42);
    stream.writeUint32Le(signal);
    stream.writeUint16Le(signal >> 32);
}

const Ptr<Chunk> Ieee80211HtPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto htPhyHeader = makeShared<Ieee80211HtPhyHeader>();
    uint64_t signal = stream.readUint32Le();
    signal |= uint64_t(stream.readUint16Le()) << 32;
    htPhyHeader->setMcs(signal & 0x7F);
    htPhyHeader->setFortyMhz((signal >> 7) & 1);
    htPhyHeader->setLengthField(B((signal >> 8) & 0xFFFF));
    htPhyHeader->setSmoothing((signal >> 24) & 1);
    htPhyHeader->setNotSounding((signal >> 25) & 1);
    htPhyHeader->setReserved((signal >> 26) & 1);
    htPhyHeader->setAggregation((signal >> 27) & 1);
    htPhyHeader->setStbc((signal >> 28) & 3);
    htPhyHeader->setLdpc((signal >> 30) & 1);
    htPhyHeader->setShortGuardInterval((signal >> 31) & 1);
    htPhyHeader->setNumExtensionSpatialStreams((signal >> 32) & 3);
    htPhyHeader->setTail((signal >> 42) & 0x3F);
    if (((signal >> 34) & 0xFF) != computeHtSignalCrc(signal))
        htPhyHeader->markIncorrect();
    return htPhyHeader;
}

/**
 * VHT
 */
void Ieee80211VhtPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto vhtPhyHeader = dynamicPtrCast<const Ieee80211VhtPhyHeader>(chunk);
}

const Ptr<Chunk> Ieee80211VhtPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto vhtPhyHeader = makeShared<Ieee80211VhtPhyHeader>();
    return vhtPhyHeader;
}

} // namespace physicallayer

} // namespace inet
