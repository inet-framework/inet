// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/janus/JanusHeaderSerializer.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::janus {

const Protocol janusProtocol("janus", "JANUS");

Register_Serializer(JanusHeader, JanusHeaderSerializer);

static uint64_t packInformation(const JanusHeader& header)
{
    if (header.getChunkLength() != b(64) || header.getVersion() > 15 ||
        header.getApplicationType() > 63 || header.getApplicationData() >= (uint64_t(1) << 34))
        throw cRuntimeError("JANUS baseline fields do not fit the packet format");
    // Bit positions are within the 56 information bits, excluding the CRC.
    return (uint64_t(header.getVersion()) << 52) |
           (uint64_t(header.getMobilityFlag()) << 51) |
           (uint64_t(header.getScheduleFlag()) << 50) |
           (uint64_t(header.getTxRxFlag()) << 49) |
           (uint64_t(header.getForwardingFlag()) << 48) |
           (uint64_t(header.getClassUserId()) << 40) |
           (uint64_t(header.getApplicationType()) << 34) | header.getApplicationData();
}

uint8_t computeJanusCrc(const JanusHeader& header)
{
    uint64_t information = packInformation(header);
    uint8_t bytes[7];
    for (int i = 0; i < 7; i++)
        bytes[i] = uint8_t(information >> (8 * (6 - i)));
    return generic_crc8(bytes, sizeof(bytes), 0x07, 0, false, false, 0);
}

Ptr<const JanusHeader> decodeJanusHeader(const Packet& packet)
{
    if (packet.getDataLength() != b(64))
        return nullptr;
    try {
        auto header = packet.peekAtFront<JanusHeader>(b(64));
        packInformation(*header);
        return header;
    }
    catch (const cRuntimeError&) {
        return nullptr;
    }
}

void JanusHeaderSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    const auto& header = staticPtrCast<const JanusHeader>(chunk);
    stream.writeUint64Be((packInformation(*header) << 8) | header->getCrc());
}

const Ptr<Chunk> JanusHeaderSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    uint64_t bits = stream.readUint64Be();
    auto header = makeShared<JanusHeader>();
    header->setVersion(bits >> 60);
    header->setMobilityFlag((bits >> 59) & 1);
    header->setScheduleFlag((bits >> 58) & 1);
    header->setTxRxFlag((bits >> 57) & 1);
    header->setForwardingFlag((bits >> 56) & 1);
    header->setClassUserId(uint8_t(bits >> 48));
    header->setApplicationType((bits >> 42) & 63);
    header->setApplicationData((bits >> 8) & ((uint64_t(1) << 34) - 1));
    header->setCrc(uint8_t(bits));
    return header;
}

} // namespace inet::janus
