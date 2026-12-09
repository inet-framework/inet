// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmDeliveryMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::asm_ {

Register_Serializer(AsmIndividualMessage, AsmDeliveryMessageSerializer);
Register_Serializer(AsmAcknowledgment, AsmDeliveryMessageSerializer);
Register_Serializer(AsmGeographicMessage, AsmDeliveryMessageSerializer);

namespace {

constexpr int identifierBits = 16;
constexpr int commonHeaderBits = 45;
constexpr int halfCircle = 108000;
constexpr int quarterCircle = 54000;

int readSigned(MemoryInputStream& stream, int bits)
{
    const int value = stream.readNBitsToUint64Be(bits);
    const auto sign = 1 << (bits - 1);
    return (value ^ sign) - sign;
}

void writeSigned(MemoryOutputStream& stream, int value, int bits)
{
    stream.writeNBitsOfUint64Be(value & ((1 << bits) - 1), bits);
}

template<typename Message>
void writeData(MemoryOutputStream& stream, const Message& message, int headerBits, bool spare)
{
    const auto size = message.getPayloadBitsArraySize();
    const auto count = identifierBits + size;
    if (count > 2047 || message.getChunkLength() != b(headerBits + count))
        throw cRuntimeError("Invalid ASM application data length");
    stream.writeNBitsOfUint64Be(count, 11);
    if (spare)
        stream.writeUint2(0);
    stream.writeUint16Be(message.getApplicationId());
    for (size_t i = 0; i < size; i++)
        stream.writeBit(message.getPayloadBits(i));
}

template<typename Message>
bool readData(MemoryInputStream& stream, Message& message, bool spare)
{
    const auto count = stream.readNBitsToUint64Be(11);
    if ((spare && stream.readUint2() != 0) || count < identifierBits || b(count) > stream.getRemainingLength())
        return false;
    message.setApplicationId(stream.readUint16Be());
    message.setPayloadBitsArraySize(count - identifierBits);
    for (size_t i = 0; i < message.getPayloadBitsArraySize(); i++)
        message.setPayloadBits(i, stream.readBit());
    return true;
}

} // namespace

bool isAsmGeographicAreaValid(const AsmGeographicArea& area)
{
    return area.east >= -halfCircle && area.east <= halfCircle &&
           area.west >= -halfCircle && area.west <= halfCircle &&
           area.south >= -quarterCircle && area.north <= quarterCircle && area.north >= area.south;
}

void AsmDeliveryMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    const auto message = staticPtrCast<const AsmDeliveryMessage>(chunk);
    const auto type = message->getMessageId();
    if (message->getSourceId() == 0 || message->getRepeatIndicator() > 3 || message->getSessionId() > 63)
        throw cRuntimeError("Invalid ASM delivery message header");
    stream.writeUint4(type);
    stream.writeBit(message->getRetransmit());
    stream.writeUint2(message->getRepeatIndicator());
    stream.writeNBitsOfUint64Be(message->getSessionId(), 6);
    stream.writeUint32Be(message->getSourceId());
    if (const auto individual = dynamicPtrCast<const AsmIndividualMessage>(chunk)) {
        if (type != 4 || individual->getDestinationId() == 0)
            throw cRuntimeError("Invalid ASM individual message");
        stream.writeUint32Be(individual->getDestinationId());
        writeData(stream, *individual, INDIVIDUAL_HEADER_BITS, false);
    }
    else if (const auto acknowledgment = dynamicPtrCast<const AsmAcknowledgment>(chunk)) {
        if (type != 5 || acknowledgment->getDestinationId() == 0 || (acknowledgment->getNackMask() & 0x8000) ||
            message->getRetransmit() || acknowledgment->getChunkLength() != b(ACKNOWLEDGMENT_BITS))
            throw cRuntimeError("Invalid ASM acknowledgment");
        stream.writeUint32Be(acknowledgment->getDestinationId());
        stream.writeUint16Be(acknowledgment->getNackMask());
        stream.writeUint2(0);
        stream.writeByte(acknowledgment->getSignalQuality());
    }
    else if (const auto geographic = dynamicPtrCast<const AsmGeographicMessage>(chunk)) {
        const auto& area = geographic->getArea();
        if (type != 6 || !isAsmGeographicAreaValid(area))
            throw cRuntimeError("Invalid ASM geographical area");
        writeSigned(stream, area.east, 18);
        writeSigned(stream, area.north, 17);
        writeSigned(stream, area.west, 18);
        writeSigned(stream, area.south, 17);
        writeData(stream, *geographic, GEOGRAPHIC_HEADER_BITS, true);
    }
    else
        throw cRuntimeError("Unsupported ASM delivery message type");
}

const Ptr<Chunk> AsmDeliveryMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const
{
    Ptr<AsmDeliveryMessage> message;
    int required = commonHeaderBits;
    if (typeInfo == typeid(AsmIndividualMessage)) {
        message = makeShared<AsmIndividualMessage>();
        required = INDIVIDUAL_HEADER_BITS;
    }
    else if (typeInfo == typeid(AsmAcknowledgment)) {
        message = makeShared<AsmAcknowledgment>();
        required = ACKNOWLEDGMENT_BITS;
    }
    else if (typeInfo == typeid(AsmGeographicMessage)) {
        message = makeShared<AsmGeographicMessage>();
        required = GEOGRAPHIC_HEADER_BITS;
    }
    else
        throw cRuntimeError("Unsupported ASM delivery message type");
    if (stream.getRemainingLength() < b(required)) {
        message->markIncorrect();
        return message;
    }
    const auto type = stream.readUint4();
    message->setRetransmit(stream.readBit());
    message->setRepeatIndicator(stream.readUint2());
    message->setSessionId(stream.readNBitsToUint64Be(6));
    message->setSourceId(stream.readUint32Be());
    bool valid = type == message->getMessageId() && message->getSourceId() != 0;
    if (auto individual = dynamicPtrCast<AsmIndividualMessage>(message)) {
        individual->setDestinationId(stream.readUint32Be());
        valid = readData(stream, *individual, false) && individual->getDestinationId() != 0 && valid;
    }
    else if (auto acknowledgment = dynamicPtrCast<AsmAcknowledgment>(message)) {
        acknowledgment->setDestinationId(stream.readUint32Be());
        acknowledgment->setNackMask(stream.readUint16Be());
        const auto coding = stream.readUint2();
        acknowledgment->setSignalQuality(stream.readByte());
        valid = valid && acknowledgment->getDestinationId() != 0 && !acknowledgment->getRetransmit() &&
                coding == 0 && (acknowledgment->getNackMask() & 0x8000) == 0;
    }
    else if (auto geographic = dynamicPtrCast<AsmGeographicMessage>(message)) {
        AsmGeographicArea area;
        area.east = readSigned(stream, 18);
        area.north = readSigned(stream, 17);
        area.west = readSigned(stream, 18);
        area.south = readSigned(stream, 17);
        geographic->setArea(area);
        valid = readData(stream, *geographic, true) && isAsmGeographicAreaValid(area) && valid;
    }
    if (!valid)
        message->markIncorrect();
    return message;
}

} // namespace inet::vdes::asm_
