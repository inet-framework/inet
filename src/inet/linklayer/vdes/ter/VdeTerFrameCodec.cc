// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/linklayer/vdes/ter/VdeTerMessageSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessageSerializer.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

const Protocol vdeTerProtocol("vdeTer", "VDES Terrestrial VHF Data Exchange");

namespace {

constexpr uint8_t padding = 81;
constexpr int crcBytes = 4;

bool supports(uint8_t linkId, uint8_t type)
{
    return (linkId == 11 && type >= 20 && type <= 22) ||
        (linkId == 17 && (type == 0 || type == 4 || type == 13 || type == 90 || type == 92 || type == 93));
}

} // namespace

Ptr<BytesChunk> encodeVdeTerFrame(uint8_t linkId, const Ptr<const VdeTerMessage>& message)
{
    if (!supports(linkId, message->getMessageType()))
        throw cRuntimeError("VDE-TER Link ID does not support this message");
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    const auto end = B(1 + mode.informationBytes - crcBytes);
    if (message->getChunkLength() + B(1) > end)
        throw cRuntimeError("VDE-TER message exceeds the information block");
    MemoryOutputStream stream;
    stream.writeByte(linkId);
    Chunk::serialize(stream, message);
    stream.writeByteRepeatedly(padding, (end - stream.getLength()).get<B>());
    const auto& bytes = stream.getData();
    stream.writeUint32Be(crc32_mpeg2(bytes.data() + 1, bytes.size() - 1));
    return makeShared<BytesChunk>(stream.getData());
}

Ptr<const VdeTerMessage> decodeVdeTerFrame(const Packet& packet)
{
    if (packet.hasBitError() || packet.getDataLength() < B(2))
        return nullptr;
    const auto chunk = packet.peekDataAsBytes(Chunk::PF_ALLOW_NULLPTR);
    if (!chunk || !chunk->isComplete() || !chunk->isProperlyRepresented())
        return nullptr;
    const auto& bytes = chunk->getBytes();
    const auto linkId = bytes[0];
    if (!supports(linkId, bytes[1]))
        return nullptr;
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    if (bytes.size() != static_cast<size_t>(1 + mode.informationBytes) || crc32_mpeg2(bytes.data() + 1, bytes.size() - 1) != 0)
        return nullptr;
    MemoryInputStream stream(bytes, B(bytes.size() - crcBytes), B(1));
    const VdeTerMessageSerializer messages;
    const VdeTerResourceMessageSerializer resources;
    const FieldsChunkSerializer *serializer = &messages;
    const std::type_info *type = nullptr;
    switch (bytes[1]) {
        case 0: type = &typeid(VdeTerMacControl); break;
        case 4: type = &typeid(VdeTerResourceAllocation); serializer = &resources; break;
        case 13: type = &typeid(VdeTerAcknowledgment); break;
        case 20: type = &typeid(VdeTerTbbStart); break;
        case 21:
        case 22: type = &typeid(VdeTerTbbContinuation); break;
        case 90: type = &typeid(VdeTerResourceRequest); serializer = &resources; break;
        case 92:
        case 93: type = &typeid(VdeTerShortData); break;
        default: return nullptr;
    }
    const auto message = staticPtrCast<VdeTerMessage>(serializer->deserialize(stream, *type));
    if (!message->isCorrect() || !stream.readByteRepeatedly(padding, stream.getRemainingLength().get<B>()))
        return nullptr;
    return message;
}

} // namespace inet::vdes::ter
