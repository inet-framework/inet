// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/linklayer/vdes/asm/AsmDeliveryMessageSerializer.h"
#include "inet/linklayer/vdes/asm/AsmMessageSerializer.h"
#include "inet/linklayer/vdes/asm/AsmMitdmaMessageSerializer.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::asm_ {

const Protocol asmProtocol("asm", "VDES Application Specific Messages");

namespace {

Ptr<BytesChunk> encodeFrame(uint8_t linkId, const Ptr<const FieldsChunk>& message)
{
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    MemoryOutputStream stream;
    stream.writeByte(mode.linkId);
    Chunk::serialize(stream, message);
    const auto padding = b(8 * (1 + mode.informationBytes - 4)) - stream.getLength();
    if (padding < b(0))
        throw cRuntimeError("ASM message exceeds Link ID %u information capacity", static_cast<unsigned>(linkId));
    stream.writeBitRepeatedly(false, padding.get<b>());
    // M.2092-2 A2-1.2.5. The PHY Link ID precedes the CRC-covered information.
    const auto& bytes = stream.getData();
    stream.writeUint32Be(crc32_mpeg2(bytes.data() + 1, bytes.size() - 1));
    return makeShared<BytesChunk>(stream.getData());
}

template<typename Message, typename Serializer>
Ptr<const Message> decodeFrame(uint8_t linkId, const Packet& packet)
{
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    if (packet.hasBitError() || packet.getDataLength() != B(1 + mode.informationBytes))
        return nullptr;
    const auto chunk = packet.peekDataAsBytes(Chunk::PF_ALLOW_NULLPTR);
    if (!chunk || !chunk->isComplete() || !chunk->isProperlyRepresented())
        return nullptr;
    const auto& bytes = chunk->getBytes();
    if (bytes.front() != mode.linkId || crc32_mpeg2(bytes.data() + 1, bytes.size() - 1) != 0)
        return nullptr;

    MemoryInputStream stream(bytes, b(8 * (bytes.size() - 4)), B(1));
    Serializer serializer;
    auto message = staticPtrCast<Message>(serializer.deserialize(stream, typeid(Message)));
    if (!message->isCorrect() || !stream.readBitRepeatedly(false, stream.getRemainingLength().get<b>()))
        return nullptr;
    return message;
}

Ptr<const BytesChunk> readPrefix(const Packet& packet)
{
    if (packet.hasBitError() || packet.getDataLength() < B(2))
        return nullptr;
    const auto prefix = packet.peekAtFront<BytesChunk>(B(2), Chunk::PF_ALLOW_NULLPTR);
    if (!prefix)
        return nullptr;
    const auto linkId = prefix->getByte(0);
    return linkId != 0 && linkId != 4 && linkId <= 7 ? prefix : nullptr;
}

} // namespace

Ptr<BytesChunk> encodeAsmFrame(const Ptr<const AsmBroadcastMessage>& message)
{
    return encodeFrame(1, message);
}

Ptr<const AsmBroadcastMessage> decodeAsmFrame(const Packet& packet)
{
    return decodeFrame<AsmBroadcastMessage, AsmMessageSerializer>(1, packet);
}

Ptr<BytesChunk> encodeAsmFatdmaFrame(const Ptr<const AsmFatdmaMessage>& message)
{
    return encodeFrame(5, message);
}

Ptr<const AsmFatdmaMessage> decodeAsmFatdmaFrame(const Packet& packet)
{
    return decodeFrame<AsmFatdmaMessage, AsmFatdmaMessageSerializer>(5, packet);
}

int getAsmMitdmaCapacity(uint8_t linkId, bool addressed)
{
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    return 8 * (mode.informationBytes - 4) - AsmMitdmaMessageSerializer::HEADER_BITS -
           AsmMitdmaMessageSerializer::TRAILER_BITS - (addressed ? AsmMitdmaMessageSerializer::DESTINATION_BITS : 0);
}

Ptr<BytesChunk> encodeAsmMitdmaFrame(uint8_t linkId, const Ptr<const AsmMitdmaMessage>& message)
{
    if (message->getBlockCounter() == 0 && physicallayer::getVdesPhyMode(linkId).slots != 1)
        throw cRuntimeError("Recurring ASM message must occupy one slot");
    auto sized = staticPtrCast<AsmMitdmaMessage>(message->dupShared());
    sized->setChunkLength(B(physicallayer::getVdesPhyMode(linkId).informationBytes - 4));
    return encodeFrame(linkId, sized);
}

Ptr<const AsmMitdmaMessage> decodeAsmMitdmaFrame(const Packet& packet)
{
    const auto prefix = readPrefix(packet);
    if (!prefix)
        return nullptr;
    const auto type = prefix->getByte(1) >> 4;
    if (type != 1 && type != 3)
        return nullptr;
    const auto linkId = prefix->getByte(0);
    const auto frame = decodeFrame<AsmMitdmaMessage, AsmMitdmaMessageSerializer>(linkId, packet);
    if (frame && frame->getBlockCounter() == 0 && physicallayer::getVdesPhyMode(linkId).slots != 1)
        return nullptr;
    return frame;
}

int getAsmDeliveryCapacity(uint8_t linkId, uint8_t messageId)
{
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    if (messageId == 4)
        return 8 * (mode.informationBytes - 4) - AsmDeliveryMessageSerializer::INDIVIDUAL_HEADER_BITS;
    if (messageId == 6)
        return 8 * (mode.informationBytes - 4) - AsmDeliveryMessageSerializer::GEOGRAPHIC_HEADER_BITS;
    throw cRuntimeError("ASM message has no variable application payload");
}

Ptr<BytesChunk> encodeAsmDeliveryFrame(uint8_t linkId, const Ptr<const AsmDeliveryMessage>& message)
{
    if (message->getMessageId() == 5 && linkId != 5)
        throw cRuntimeError("ASM acknowledgment must use Link ID 5");
    return encodeFrame(linkId, message);
}

Ptr<const AsmDeliveryMessage> decodeAsmDeliveryFrame(const Packet& packet)
{
    const auto prefix = readPrefix(packet);
    if (!prefix)
        return nullptr;
    const auto linkId = prefix->getByte(0);
    switch (prefix->getByte(1) >> 4) {
        case 4:
            return decodeFrame<AsmIndividualMessage, AsmDeliveryMessageSerializer>(linkId, packet);
        case 5:
            return linkId == 5 ? decodeFrame<AsmAcknowledgment, AsmDeliveryMessageSerializer>(linkId, packet) : nullptr;
        case 6:
            return decodeFrame<AsmGeographicMessage, AsmDeliveryMessageSerializer>(linkId, packet);
        default:
            return nullptr;
    }
}

} // namespace inet::vdes::asm_
