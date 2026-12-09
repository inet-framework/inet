// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::asm_ {

Register_Serializer(AsmBroadcastMessage, AsmMessageSerializer);
Register_Serializer(AsmFatdmaMessage, AsmFatdmaMessageSerializer);

namespace {

bool validFatdmaBlock(const AsmFatdmaBlock& block)
{
    return block.channel == 3 || (block.channel < 3 && block.offset > 0 && block.offset <= 4095 &&
        block.span > 0 && block.span <= 15 && block.timeout <= 15 && block.increment <= 13);
}

} // namespace

void AsmMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto message = staticPtrCast<const AsmBroadcastMessage>(chunk);
    const auto type = message->getMessageId();
    const auto applicationBits = (type == 2 ? APPLICATION_ID_BITS : 0) + message->getPayloadBitsArraySize();
    if ((type != 0 && type != 2) || applicationBits == 0 || applicationBits > MAX_APPLICATION_BITS ||
        message->getRepeatIndicator() > 3 || message->getSessionId() > 63 ||
        message->getChunkLength() != b(HEADER_BITS + applicationBits))
        throw cRuntimeError("Invalid ASM broadcast field or length");

    // M.2092-2 Tables 26 and 28. Data count includes the Message 2 identifier and excludes padding.
    stream.writeUint4(type);
    stream.writeBit(false);
    stream.writeUint2(message->getRepeatIndicator());
    stream.writeNBitsOfUint64Be(message->getSessionId(), 6);
    stream.writeUint32Be(message->getSourceId());
    stream.writeNBitsOfUint64Be(applicationBits, 11);
    if (type == 2)
        stream.writeUint16Be(message->getApplicationId());
    for (size_t i = 0; i < message->getPayloadBitsArraySize(); i++)
        stream.writeBit(message->getPayloadBits(i));
}

const Ptr<Chunk> AsmMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto message = makeShared<AsmBroadcastMessage>();
    if (stream.getRemainingLength() < b(HEADER_BITS)) {
        message->markIncorrect();
        return message;
    }

    const auto type = stream.readUint4();
    message->setMessageId(type);
    const auto reserved = stream.readBit();
    message->setRepeatIndicator(stream.readUint2());
    message->setSessionId(stream.readNBitsToUint64Be(6));
    message->setSourceId(stream.readUint32Be());
    const auto applicationBits = stream.readNBitsToUint64Be(11);
    const auto identifierBits = type == 2 ? APPLICATION_ID_BITS : 0;
    if ((type != 0 && type != 2) || reserved || applicationBits < std::max(1, identifierBits) ||
        applicationBits > MAX_APPLICATION_BITS || b(applicationBits) > stream.getRemainingLength()) {
        message->markIncorrect();
        return message;
    }

    if (type == 2)
        message->setApplicationId(stream.readUint16Be());
    message->setPayloadBitsArraySize(applicationBits - identifierBits);
    for (size_t i = 0; i < message->getPayloadBitsArraySize(); i++)
        message->setPayloadBits(i, stream.readBit());
    return message;
}

void AsmFatdmaMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    const auto message = staticPtrCast<const AsmFatdmaMessage>(chunk);
    if (message->getSourceId() == 0 || message->getRepeatIndicator() > 3 || message->getSessionId() > 63 ||
        message->getChunkLength() != b(256))
        throw cRuntimeError("Invalid ASM FATDMA message");

    // M.2092-2 A3-7.10, Table 33. Eight records followed by three spare bits.
    stream.writeUint4(7);
    stream.writeBit(false);
    stream.writeUint2(message->getRepeatIndicator());
    stream.writeNBitsOfUint64Be(message->getSessionId(), 6);
    stream.writeUint32Be(message->getSourceId());
    for (size_t i = 0; i < message->getBlocksArraySize(); i++) {
        const auto& block = message->getBlocks(i);
        if (!validFatdmaBlock(block))
            throw cRuntimeError("Invalid ASM FATDMA block");
        stream.writeUint2(block.channel);
        stream.writeNBitsOfUint64Be(block.channel == 3 ? 0 : block.offset, 12);
        stream.writeUint4(block.channel == 3 ? 0 : block.span);
        stream.writeUint4(block.channel == 3 ? 0 : block.timeout);
        stream.writeUint4(block.channel == 3 ? 0 : block.increment);
    }
    stream.writeNBitsOfUint64Be(0, 3);
}

const Ptr<Chunk> AsmFatdmaMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto message = makeShared<AsmFatdmaMessage>();
    if (stream.getRemainingLength() < b(256)) {
        message->markIncorrect();
        return message;
    }
    const auto id = stream.readUint4();
    const auto retransmit = stream.readBit();
    message->setRepeatIndicator(stream.readUint2());
    message->setSessionId(stream.readNBitsToUint64Be(6));
    message->setSourceId(stream.readUint32Be());
    bool valid = id == 7 && !retransmit && message->getSourceId() != 0;
    for (size_t i = 0; i < message->getBlocksArraySize(); i++) {
        AsmFatdmaBlock block;
        block.channel = stream.readUint2();
        block.offset = stream.readNBitsToUint64Be(12);
        block.span = stream.readUint4();
        block.timeout = stream.readUint4();
        block.increment = stream.readUint4();
        valid = validFatdmaBlock(block) && valid;
        message->setBlocks(i, block);
    }
    if (stream.readNBitsToUint64Be(3) != 0 || !valid)
        message->markIncorrect();
    return message;
}

} // namespace inet::vdes::asm_
