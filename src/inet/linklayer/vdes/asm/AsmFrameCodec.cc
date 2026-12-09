// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/linklayer/vdes/asm/AsmMessageSerializer.h"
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

    MemoryInputStream stream(bytes);
    stream.readByte();
    Serializer serializer;
    auto message = staticPtrCast<Message>(serializer.deserialize(stream, typeid(Message)));
    if (!message->isCorrect() || stream.getRemainingLength() < B(4) ||
        !stream.readBitRepeatedly(false, (stream.getRemainingLength() - B(4)).get<b>()))
        return nullptr;
    return message;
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

} // namespace inet::vdes::asm_
