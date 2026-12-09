// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/linklayer/vdes/asm/AsmMessageSerializer.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::asm_ {

const Protocol asmProtocol("asm", "VDES Application Specific Messages");

Ptr<BytesChunk> encodeAsmFrame(const Ptr<const AsmBroadcastMessage>& message)
{
    const auto& mode = physicallayer::getVdesPhyMode(1);
    AsmMessageSerializer serializer;
    MemoryOutputStream stream;
    stream.writeByte(mode.linkId);
    serializer.serialize(stream, message, b(0), b(-1));
    stream.writeBitRepeatedly(false, (b(8 * (1 + mode.informationBytes - 4)) - stream.getLength()).get<b>());
    // M.2092-2 A2-1.2.5. The PHY Link ID precedes the CRC-covered information.
    const auto& bytes = stream.getData();
    stream.writeUint32Be(crc32_mpeg2(bytes.data() + 1, bytes.size() - 1));
    return makeShared<BytesChunk>(stream.getData());
}

Ptr<const AsmBroadcastMessage> decodeAsmFrame(const Packet& packet)
{
    const auto& mode = physicallayer::getVdesPhyMode(1);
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
    AsmMessageSerializer serializer;
    auto message = staticPtrCast<AsmBroadcastMessage>(serializer.deserialize(stream, typeid(AsmBroadcastMessage)));
    if (!message->isCorrect() || stream.getRemainingLength() < B(4) ||
        !stream.readBitRepeatedly(false, (stream.getRemainingLength() - B(4)).get<b>()))
        return nullptr;
    return message;
}

} // namespace inet::vdes::asm_
