// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"

#include "inet/common/checksum/Checksum.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragmentSerializer.h"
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
        (linkId == 17 && (type == 0 || type == 4 || type == 13 || (type >= 74 && type <= 76) ||
            type == 90 || type == 92 || type == 93)) ||
        (linkId == 19 && (type == 4 || type == 13 || (type >= 74 && type <= 76)));
}

bool validOrder(const std::vector<Ptr<const VdeTerMessage>>& messages)
{
    return messages.size() == 1 || (messages.size() == 2 &&
        (messages[0]->getMessageType() == 13 || messages[0]->getMessageType() == 90) &&
        messages[1]->getMessageType() == 4);
}

Ptr<const VdeTerMessage> decodeMessage(MemoryInputStream& stream, uint8_t messageType)
{
    const VdeTerMessageSerializer messages;
    const VdeTerResourceMessageSerializer resources;
    const VdeTerDataFragmentSerializer fragments;
    const FieldsChunkSerializer *serializer = &messages;
    const std::type_info *type = nullptr;
    switch (messageType) {
        case 0: type = &typeid(VdeTerMacControl); break;
        case 4: type = &typeid(VdeTerResourceAllocation); serializer = &resources; break;
        case 13: type = &typeid(VdeTerAcknowledgment); break;
        case 20: type = &typeid(VdeTerTbbStart); break;
        case 21:
        case 22: type = &typeid(VdeTerTbbContinuation); break;
        case 74:
        case 75:
        case 76: type = &typeid(VdeTerDataFragment); serializer = &fragments; break;
        case 90: type = &typeid(VdeTerResourceRequest); serializer = &resources; break;
        case 92:
        case 93: type = &typeid(VdeTerShortData); break;
        default: return nullptr;
    }
    return staticPtrCast<VdeTerMessage>(serializer->deserialize(stream, *type));
}

} // namespace

Ptr<BytesChunk> encodeVdeTerFrame(uint8_t linkId, const Ptr<const VdeTerMessage>& message)
{
    return encodeVdeTerFrames(linkId, {message});
}

Ptr<BytesChunk> encodeVdeTerFrames(uint8_t linkId, const std::vector<Ptr<const VdeTerMessage>>& messages)
{
    if (!validOrder(messages))
        throw cRuntimeError("Invalid VDE-TER message sequence");
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    const auto end = B(1 + mode.informationBytes - crcBytes);
    MemoryOutputStream stream;
    stream.writeByte(linkId);
    for (const auto& message : messages) {
        if (!supports(linkId, message->getMessageType()))
            throw cRuntimeError("VDE-TER Link ID does not support this message");
        if (stream.getLength() + message->getChunkLength() > end)
            throw cRuntimeError("VDE-TER messages exceed the information block");
        Chunk::serialize(stream, message);
    }
    stream.writeByteRepeatedly(padding, (end - stream.getLength()).get<B>());
    const auto& bytes = stream.getData();
    stream.writeUint32Be(crc32_mpeg2(bytes.data() + 1, bytes.size() - 1));
    return makeShared<BytesChunk>(stream.getData());
}

Ptr<const VdeTerMessage> decodeVdeTerFrame(const Packet& packet)
{
    auto messages = decodeVdeTerFrames(packet);
    return messages.size() == 1 ? messages.front() : nullptr;
}

std::vector<Ptr<const VdeTerMessage>> decodeVdeTerFrames(const Packet& packet)
{
    if (packet.hasBitError() || packet.getDataLength() < B(2))
        return {};
    const auto chunk = packet.peekDataAsBytes(Chunk::PF_ALLOW_NULLPTR);
    if (!chunk || !chunk->isComplete() || !chunk->isProperlyRepresented())
        return {};
    const auto& bytes = chunk->getBytes();
    const auto linkId = bytes[0];
    if (!supports(linkId, bytes[1]))
        return {};
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    if (bytes.size() != static_cast<size_t>(1 + mode.informationBytes) || crc32_mpeg2(bytes.data() + 1, bytes.size() - 1) != 0)
        return {};
    MemoryInputStream stream(bytes, B(bytes.size() - crcBytes), B(1));
    std::vector<Ptr<const VdeTerMessage>> messages;
    while (stream.getRemainingLength() > B(0)) {
        const auto position = stream.getPosition();
        const auto type = stream.readByte();
        if (type == padding) {
            if (!stream.readByteRepeatedly(padding, stream.getRemainingLength().get<B>()))
                return {};
            break;
        }
        if (!supports(linkId, type) || messages.size() == 2)
            return {};
        stream.seek(position);
        const auto message = decodeMessage(stream, type);
        if (!message || !message->isCorrect() || stream.getPosition() <= position)
            return {};
        messages.push_back(message);
    }
    return validOrder(messages) ? messages : std::vector<Ptr<const VdeTerMessage>>{};
}

} // namespace inet::vdes::ter
