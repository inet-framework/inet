// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerDataFragmentSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::ter {

Register_Serializer(VdeTerDataFragment, VdeTerDataFragmentSerializer);

namespace {

bool valid(const VdeTerDataFragment& fragment)
{
    const auto type = fragment.getMessageType();
    const auto count = fragment.getFragmentCount();
    const auto position = fragment.getFramePosition();
    if (fragment.getSourceId() == 0 || count == 0 || count > VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS)
        return false;
    if (type == 74)
        return position == 1 && (count == 1 || !fragment.getContinueResource());
    if (type == 75)
        return position >= 2 && position < count && !fragment.getContinueResource();
    return type == 76 && count >= 2 && position == count;
}

} // namespace

void VdeTerDataFragmentSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    const auto fragment = staticPtrCast<const VdeTerDataFragment>(chunk);
    const auto type = fragment->getMessageType();
    const auto size = HEADER_BYTES + fragment->getPayloadArraySize();
    if (!valid(*fragment) || size <= HEADER_BYTES || size > UINT16_MAX || fragment->getChunkLength() != B(size))
        throw cRuntimeError("Invalid VDE-TER data fragment");
    stream.writeByte(type);
    stream.writeUint16Be(size);
    stream.writeUint32Be(fragment->getSourceId());
    stream.writeByte(0); // The Session ID field is reserved.
    stream.writeUint32Be(fragment->getDestinationId());
    stream.writeByte(fragment->getFragmentCount());
    if (type == 75)
        stream.writeByte(fragment->getFramePosition());
    stream.writeByte(fragment->getFragmentNumber());
    if (type != 75)
        stream.writeByte(fragment->getContinueResource());
    for (size_t i = 0; i < fragment->getPayloadArraySize(); i++)
        stream.writeByte(fragment->getPayload(i));
}

const Ptr<Chunk> VdeTerDataFragmentSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    auto fragment = makeShared<VdeTerDataFragment>();
    const auto available = stream.getRemainingLength();
    if (available < B(HEADER_BYTES + 1)) {
        fragment->markIncorrect();
        return fragment;
    }
    const auto type = stream.readByte();
    const auto size = stream.readUint16Be();
    if (size <= HEADER_BYTES || available < B(size) || type < 74 || type > 76) {
        fragment->markIncorrect();
        return fragment;
    }
    fragment->setMessageType(type);
    fragment->setSourceId(stream.readUint32Be());
    const auto session = stream.readByte();
    fragment->setDestinationId(stream.readUint32Be());
    const auto count = stream.readByte();
    fragment->setFragmentCount(count);
    fragment->setFramePosition(type == 75 ? stream.readByte() : type == 74 ? 1 : count);
    fragment->setFragmentNumber(stream.readByte());
    const auto continuation = type == 75 ? 0 : stream.readByte();
    fragment->setContinueResource(continuation == 1);
    if (session != 0 || continuation > 1 || !valid(*fragment)) {
        fragment->markIncorrect();
        return fragment;
    }
    fragment->setPayloadArraySize(size - HEADER_BYTES);
    for (size_t i = 0; i < fragment->getPayloadArraySize(); i++)
        fragment->setPayload(i, stream.readByte());
    return fragment;
}

} // namespace inet::vdes::ter
