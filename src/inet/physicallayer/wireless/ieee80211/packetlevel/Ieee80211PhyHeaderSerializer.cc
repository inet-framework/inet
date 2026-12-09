//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (legacy PHY header serialization and OFDM SIGNAL encoding)
//


#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211PhyHeaderSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211OfdmSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211HtSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211PhyHeader_m.h"

namespace inet {

namespace  physicallayer {

namespace {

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

} // namespace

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
    stream.writeNBitsOfUint64Be(fhssPhyHeader->getPlw(), 12);
    stream.writeUint4(fhssPhyHeader->getPsf());
    stream.writeUint16Be(fhssPhyHeader->getFcs());
}

const Ptr<Chunk> Ieee80211FhssPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto fhssPhyHeader = makeShared<Ieee80211FhssPhyHeader>();
    fhssPhyHeader->setPlw(stream.readNBitsToUint64Be(12));
    fhssPhyHeader->setPsf(stream.readUint4());
    fhssPhyHeader->setFcs(stream.readUint16Be());
    fhssPhyHeader->setFcsMode(FCS_COMPUTED);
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
    stream.writeByte(dsssPhyHeader->getSignal());
    stream.writeByte(dsssPhyHeader->getService());
    stream.writeUint16Le(dsssPhyHeader->getLengthField().get<B>());
    stream.writeUint16Le(dsssPhyHeader->getFcs());
}

const Ptr<Chunk> Ieee80211DsssPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto dsssPhyHeader = makeShared<Ieee80211DsssPhyHeader>();
    dsssPhyHeader->setSignal(stream.readByte());
    dsssPhyHeader->setService(stream.readByte());
    dsssPhyHeader->setLengthField(B(stream.readUint16Le()));
    dsssPhyHeader->setFcs(stream.readUint16Le());
    dsssPhyHeader->setFcsMode(FCS_COMPUTED);
    return dsssPhyHeader;
}

/**
 * HR/DSSS
 */
void Ieee80211HrDsssPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto hrDsssPhyHeader = dynamicPtrCast<const Ieee80211HrDsssPhyHeader>(chunk);
    stream.writeByte(hrDsssPhyHeader->getSignal());
    stream.writeByte(hrDsssPhyHeader->getService());
    stream.writeUint16Le(hrDsssPhyHeader->getLengthField().get<B>());
    stream.writeUint16Le(hrDsssPhyHeader->getFcs());
}

const Ptr<Chunk> Ieee80211HrDsssPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto hrDsssPhyHeader = makeShared<Ieee80211HrDsssPhyHeader>();
    hrDsssPhyHeader->setSignal(stream.readByte());
    hrDsssPhyHeader->setService(stream.readByte());
    hrDsssPhyHeader->setLengthField(B(stream.readUint16Le()));
    hrDsssPhyHeader->setFcs(stream.readUint16Le());
    hrDsssPhyHeader->setFcsMode(FCS_COMPUTED);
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
    auto bits = packIeee80211HtSignalField(*htPhyHeader);
    for (int byte = 0; byte < 6; byte++)
        stream.writeByte((bits >> (8 * byte)) & 0xFF);
}

const Ptr<Chunk> Ieee80211HtPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto htPhyHeader = makeShared<Ieee80211HtPhyHeader>();
    uint64_t bits = 0;
    for (int byte = 0; byte < 6; byte++)
        bits |= uint64_t(stream.readByte()) << (8 * byte);
    htPhyHeader->setMcs(bits & 0x7F);
    htPhyHeader->setChannelWidth40((bits >> 7) & 1);
    htPhyHeader->setLengthField(B((bits >> 8) & 0xFFFF));
    htPhyHeader->setSmoothing((bits >> 24) & 1);
    htPhyHeader->setNotSounding((bits >> 25) & 1);
    htPhyHeader->setReserved((bits >> 26) & 1);
    htPhyHeader->setAggregation((bits >> 27) & 1);
    htPhyHeader->setStbc((bits >> 28) & 3);
    htPhyHeader->setFecCoding((bits >> 30) & 1);
    htPhyHeader->setShortGi((bits >> 31) & 1);
    htPhyHeader->setExtensionSpatialStreams((bits >> 32) & 3);
    htPhyHeader->setCrc((bits >> 34) & 0xFF);
    htPhyHeader->setTail((bits >> 42) & 0x3F);
    return htPhyHeader;
}

/**
 * VHT
 */
static uint8_t computeVhtSignalCrc(uint64_t bits)
{
    // IEEE Std 802.11-2024, 21.3.8.3.3 and 19.3.9.4.4.
    uint8_t remainder = 0xFF;
    for (int bit = 0; bit < 34; bit++) {
        bool feedback = ((remainder >> 7) ^ (bits >> bit)) & 1;
        remainder <<= 1;
        if (feedback)
            remainder ^= 0x07;
    }
    uint8_t crc = 0;
    for (int bit = 0; bit < 8; bit++)
        crc |= (((remainder >> (7 - bit)) & 1) ^ 1) << bit;
    return crc;
}

void Ieee80211VhtPhyHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    const auto& header = staticPtrCast<const Ieee80211VhtPhyHeader>(chunk);
    auto streams = header->getNumSpaceTimeStreams();
    auto groupId = header->getGroupId();
    if (header->getChannelWidth() > 3 || (groupId != 0 && groupId != 63) ||
            streams < 1 || streams > 8 || header->getPartialAid() > 511 || header->getMcs() > 9 ||
            (header->getShortGiDisambiguation() && !header->getShortGi()))
        throw cRuntimeError("Invalid VHT SU SIG-A fields");
    // SU BCC, with TXOP power save disabled, no STBC and no beamforming.
    constexpr uint64_t fixedBits = (uint64_t(1) << 2) | (uint64_t(3) << 22) | (uint64_t(1) << 33);
    uint64_t bits = fixedBits | header->getChannelWidth() | (uint64_t(groupId) << 4) |
            (uint64_t(streams - 1) << 10) | (uint64_t(header->getPartialAid()) << 13) |
            (uint64_t(header->getShortGi()) << 24) | (uint64_t(header->getShortGiDisambiguation()) << 25) |
            (uint64_t(header->getMcs()) << 28);
    bits |= uint64_t(computeVhtSignalCrc(bits)) << 34;
    for (int octet = 0; octet < 6; octet++)
        stream.writeByte((bits >> (8 * octet)) & 0xFF);
}

const Ptr<Chunk> Ieee80211VhtPhyHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    uint64_t bits = 0;
    for (int octet = 0; octet < 6; octet++)
        bits |= uint64_t(stream.readByte()) << (8 * octet);
    auto header = makeShared<Ieee80211VhtPhyHeader>();
    header->setLengthField(B(0));
    header->setChannelWidth(bits & 3);
    header->setGroupId((bits >> 4) & 63);
    header->setNumSpaceTimeStreams(((bits >> 10) & 7) + 1);
    header->setPartialAid((bits >> 13) & 511);
    header->setShortGi((bits >> 24) & 1);
    header->setShortGiDisambiguation((bits >> 25) & 1);
    header->setMcs((bits >> 28) & 15);
    if (((bits >> 34) & 0xFF) != computeVhtSignalCrc(bits) || bits >> 42 ||
            (header->getGroupId() != 0 && header->getGroupId() != 63) || header->getMcs() > 9 ||
            (header->getShortGiDisambiguation() && !header->getShortGi()))
        header->markIncorrect();
    return header;
}

} // namespace physicallayer

} // namespace inet
