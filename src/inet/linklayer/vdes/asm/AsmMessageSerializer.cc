// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::asm_ {

Register_Serializer(AsmBroadcastMessage, AsmMessageSerializer);

void AsmMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    auto message = staticPtrCast<const AsmBroadcastMessage>(chunk);
    const auto applicationBits = APPLICATION_ID_BITS + message->getPayloadBitsArraySize();
    if (applicationBits > MAX_APPLICATION_BITS || message->getRepeatIndicator() > 3 || message->getSessionId() > 63 ||
        message->getChunkLength() != b(HEADER_BITS + applicationBits))
        throw cRuntimeError("Invalid ASM Message 2 field or length");

    // M.2092-2 Table 28. Data count includes the application identifier and excludes padding.
    stream.writeUint4(2);
    stream.writeBit(false);
    stream.writeUint2(message->getRepeatIndicator());
    stream.writeNBitsOfUint64Be(message->getSessionId(), 6);
    stream.writeUint32Be(message->getSourceId());
    stream.writeNBitsOfUint64Be(applicationBits, 11);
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
    const auto reserved = stream.readBit();
    message->setRepeatIndicator(stream.readUint2());
    message->setSessionId(stream.readNBitsToUint64Be(6));
    message->setSourceId(stream.readUint32Be());
    const auto applicationBits = stream.readNBitsToUint64Be(11);
    if (type != 2 || reserved || applicationBits < APPLICATION_ID_BITS ||
        applicationBits > MAX_APPLICATION_BITS || b(applicationBits) > stream.getRemainingLength()) {
        message->markIncorrect();
        return message;
    }

    message->setApplicationId(stream.readUint16Be());
    message->setPayloadBitsArraySize(applicationBits - APPLICATION_ID_BITS);
    for (size_t i = 0; i < message->getPayloadBitsArraySize(); i++)
        message->setPayloadBits(i, stream.readBit());
    return message;
}

} // namespace inet::vdes::asm_
