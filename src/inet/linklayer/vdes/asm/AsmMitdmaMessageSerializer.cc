// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmMitdmaMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::asm_ {

Register_Serializer(AsmMitdmaMessage, AsmMitdmaMessageSerializer);

bool AsmMitdmaMessageSerializer::isValidState(const AsmMitdmaMessage& message)
{
    const auto count = message.getBlockCounter();
    const auto block = message.getBlockId();
    const auto addressed = message.getMessageId() == 3;
    if (count > MAX_BLOCKS || block >= MAX_BLOCKS || block + count > MAX_BLOCKS)
        return false;
    if (count == 0) {
        const auto& high = message.getReservations(0);
        const auto& low = message.getReservations(1);
        const auto& unused = message.getReservations(2);
        const auto period = (high.increment << 8) | low.increment;
        return !addressed && block == 0 && high.slots == 0 && low.slots == 1 && period > 0 &&
               period <= MAX_PERIOD && unused.increment == 0 && unused.slots == 0;
    }

    for (int i = 0; i < 3; i++) {
        const auto& reservation = message.getReservations(i);
        if (i < count - (addressed ? 0 : 1)) {
            if (reservation.increment < MIN_GAP || reservation.slots < 1 || reservation.slots > 3)
                return false;
            if (addressed && i == count - 1 && reservation.slots != 1)
                return false;
        }
        else if (reservation.increment != 0 || reservation.slots != 0)
            return false;
    }
    return true;
}

void AsmMitdmaMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    const auto message = staticPtrCast<const AsmMitdmaMessage>(chunk);
    const auto type = message->getMessageId();
    const auto addressed = type == 3;
    const auto dataBits = message->getApplicationBitsArraySize();
    const auto padding = message->getChunkLength() - b(HEADER_BITS + (addressed ? DESTINATION_BITS : 0) + TRAILER_BITS + dataBits);
    if (message->getSourceId() == 0 || message->getRepeatIndicator() > 3 || message->getSessionId() > 63 ||
        dataBits < (message->getBlockId() == 0 ? 16u : 1u) || dataBits > 1280 || padding < b(0) ||
        (type != 1 && type != 3) || (addressed && message->getDestinationId() == 0) || !isValidState(*message))
        throw cRuntimeError("Invalid ASM scheduled broadcast");

    // M.2092-2 Table 27 places zero fill inside the application-data field.
    stream.writeUint4(type);
    stream.writeBit(message->getRetransmit());
    stream.writeUint2(message->getRepeatIndicator());
    stream.writeNBitsOfUint64Be(message->getSessionId(), 6);
    stream.writeUint32Be(message->getSourceId());
    if (addressed)
        stream.writeUint32Be(message->getDestinationId());
    stream.writeNBitsOfUint64Be(dataBits, 11);
    for (size_t i = 0; i < dataBits; i++)
        stream.writeBit(message->getApplicationBits(i));
    stream.writeBitRepeatedly(false, padding.get<b>());
    stream.writeUint4(message->getBlockCounter());
    stream.writeUint4(message->getBlockId());
    for (size_t i = 0; i < message->getReservationsArraySize(); i++) {
        const auto& reservation = message->getReservations(i);
        stream.writeByte(reservation.increment);
        stream.writeUint2(reservation.slots);
    }
    stream.writeUint2(0);
}

const Ptr<Chunk> AsmMitdmaMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto message = makeShared<AsmMitdmaMessage>();
    const auto total = stream.getRemainingLength();
    if (total < b(HEADER_BITS + TRAILER_BITS + 1)) {
        message->markIncorrect();
        return message;
    }
    const auto id = stream.readUint4();
    const auto addressed = id == 3;
    message->setMessageId(id);
    message->setRetransmit(stream.readBit());
    message->setRepeatIndicator(stream.readUint2());
    message->setSessionId(stream.readNBitsToUint64Be(6));
    message->setSourceId(stream.readUint32Be());
    if (addressed) {
        if (stream.getRemainingLength() < b(DESTINATION_BITS + 11 + TRAILER_BITS + 1)) {
            message->markIncorrect();
            return message;
        }
        message->setDestinationId(stream.readUint32Be());
    }
    const auto dataBits = stream.readNBitsToUint64Be(11);
    const auto padding = stream.getRemainingLength() - b(TRAILER_BITS + dataBits);
    message->setChunkLength(total);
    if ((id != 1 && id != 3) || (addressed && message->getDestinationId() == 0) ||
        dataBits == 0 || dataBits > 1280 || padding < b(0) || message->getSourceId() == 0) {
        message->markIncorrect();
        return message;
    }
    message->setApplicationBitsArraySize(dataBits);
    for (size_t i = 0; i < dataBits; i++)
        message->setApplicationBits(i, stream.readBit());
    const auto paddingValid = stream.readBitRepeatedly(false, padding.get<b>());
    message->setBlockCounter(stream.readUint4());
    message->setBlockId(stream.readUint4());
    for (size_t i = 0; i < message->getReservationsArraySize(); i++) {
        AsmMitdmaReservation reservation;
        reservation.increment = stream.readByte();
        reservation.slots = stream.readUint2();
        message->setReservations(i, reservation);
    }
    if (stream.readUint2() != 0 || !paddingValid || (message->getBlockId() == 0 && dataBits < 16) ||
        !isValidState(*message))
        message->markIncorrect();
    return message;
}

} // namespace inet::vdes::asm_
