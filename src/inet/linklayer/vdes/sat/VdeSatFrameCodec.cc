// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/linklayer/vdes/sat/VdeSatMessageSerializer.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::sat {

const Protocol vdeSatProtocol("vdeSat", "VDES Satellite VHF Data Exchange");

namespace {

constexpr auto padding = 35;

uint16_t satelliteCrc16(const std::vector<uint8_t>& bytes)
{
    return generic_crc16(bytes.data(), bytes.size(), 0x8005, 0, false, false, 0);
}

bool supports(uint8_t linkId, uint8_t messageType)
{
    if (linkId == 20)
        return messageType == 20 || messageType == 21 || messageType == 23 || messageType == 29 || messageType == 33 || messageType == 36;
    if (linkId == 32)
        return (messageType >= 1 && messageType <= 6) || (messageType >= 10 && messageType <= 14) ||
            messageType == 16 || messageType == 34;
    if (linkId == 21 || linkId == 25 || linkId == 28)
        return messageType >= 30 && messageType <= 32;
    return false;
}

const std::type_info& getMessageType(uint8_t type)
{
    switch (type) {
        case 1: return typeid(VdeSatSbbStart);
        case 2:
        case 3:
        case 4: return typeid(VdeSatSbbChannels);
        case 5:
        case 6: return typeid(VdeSatSbbSignature);
        case 10: return typeid(VdeSatMacControl);
        case 11: return typeid(VdeSatPage);
        case 12: return typeid(VdeSatAllocation);
        case 13: return typeid(VdeSatUplinkAck);
        case 14:
        case 16: return typeid(VdeSatShortDownlink);
        case 20: return typeid(VdeSatResourceRequest);
        case 21: return typeid(VdeSatPageResponse);
        case 23:
        case 33: return typeid(VdeSatShortUplink);
        case 29: return typeid(VdeSatDownlinkAck);
        case 30:
        case 31:
        case 32: return typeid(VdeSatFragment);
        case 34:
        case 36: return typeid(VdeSatShortAck);
        default: throw cRuntimeError("Unsupported VDE-SAT wire type");
    }
}

} // namespace

Ptr<BytesChunk> encodeVdeSatFrame(uint8_t linkId, const Ptr<const VdeSatMessage>& message)
{
    if (!supports(linkId, message->getMessageType()))
        throw cRuntimeError("VDE-SAT Link ID does not support this message");
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    const auto dataBytes = mode.informationBytes - (linkId == 20 ? 2 : 4);
    if (message->getChunkLength() > B(dataBytes))
        throw cRuntimeError("VDE-SAT message exceeds the information block");
    MemoryOutputStream stream;
    Chunk::serialize(stream, message);
    stream.writeByteRepeatedly(padding, (B(dataBytes) - stream.getLength()).get<B>());
    if (linkId == 20)
        stream.writeUint16Be(satelliteCrc16(stream.getData()));
    else
        stream.writeUint32Be(crc32_mpeg2(stream.getData()));
    return makeShared<BytesChunk>(stream.getData());
}

Ptr<const VdeSatMessage> decodeVdeSatFrame(uint8_t linkId, const Packet& packet)
{
    if (linkId != 20 && linkId != 21 && linkId != 25 && linkId != 28 && linkId != 32)
        return nullptr;
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    if (packet.hasBitError() || packet.getDataLength() != B(mode.informationBytes))
        return nullptr;
    const auto chunk = packet.peekDataAsBytes(Chunk::PF_ALLOW_NULLPTR);
    if (!chunk || !chunk->isComplete() || !chunk->isProperlyRepresented())
        return nullptr;
    const auto& bytes = chunk->getBytes();
    if (!supports(linkId, bytes.front()) || (linkId == 20 ? satelliteCrc16(bytes) != 0 : crc32_mpeg2(bytes) != 0))
        return nullptr;
    MemoryInputStream stream(bytes, B(bytes.size() - (linkId == 20 ? 2 : 4)));
    const VdeSatMessageSerializer serializer;
    const auto message = staticPtrCast<VdeSatMessage>(serializer.deserialize(stream, getMessageType(bytes.front())));
    if (!message->isCorrect() || !stream.readByteRepeatedly(padding, stream.getRemainingLength().get<B>()))
        return nullptr;
    return message;
}

} // namespace inet::vdes::sat
