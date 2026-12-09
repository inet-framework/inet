// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerResourceMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::ter {

Register_Serializer(VdeTerResourceRequest, VdeTerResourceMessageSerializer);
Register_Serializer(VdeTerResourceAllocation, VdeTerResourceMessageSerializer);

namespace {

constexpr int requestBytes = 24;
constexpr int allocationBytes = 17;
constexpr uint32_t terminalCapabilities = 2;

bool valid(const VdeTerResourceRequest& request)
{
    return request.getMessageType() == 90 && request.getSourceId() != 0 && request.getOriginalSourceId() != 0 &&
        (request.getDestinationId() != 0 || request.getOriginalDestinationId() == 0) &&
        request.getSourceId() != request.getDestinationId();
}

bool valid(const VdeTerResourceAllocation& value)
{
    return value.getMessageType() == 4 && value.getSourceId() != 0 &&
        value.getSourceId() != value.getDestinationId() && value.getFrameDelay() >= 1 &&
        (value.getLinkId() == 17 || value.getLinkId() == 19);
}

} // namespace

void VdeTerResourceMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    if (const auto request = dynamicPtrCast<const VdeTerResourceRequest>(chunk)) {
        if (!valid(*request) || request->getChunkLength() != B(requestBytes))
            throw cRuntimeError("Invalid VDE-TER resource request");
        stream.writeByte(90);
        stream.writeUint16Be(requestBytes);
        stream.writeUint32Be(request->getOriginalSourceId());
        stream.writeUint32Be(request->getSourceId());
        stream.writeUint32Be(request->getDestinationId());
        stream.writeUint32Be(request->getOriginalDestinationId());
        stream.writeByte(0);
        stream.writeUint32Be(terminalCapabilities);
    }
    else if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(chunk)) {
        if (!valid(*grant) || grant->getChunkLength() != B(allocationBytes))
            throw cRuntimeError("Invalid VDE-TER resource allocation");
        stream.writeByte(4);
        stream.writeUint16Be(allocationBytes);
        stream.writeUint32Be(grant->getSourceId());
        stream.writeUint32Be(grant->getDestinationId());
        stream.writeByte(grant->getTransmitChannel());
        stream.writeByte(grant->getReceiveChannel());
        stream.writeByte(grant->getLinkId());
        stream.writeByte(grant->getFrameDelay());
        stream.writeByte(0);
        stream.writeByte(grant->getChannelQuality());
    }
    else
        throw cRuntimeError("Unsupported VDE-TER resource message");
}

const Ptr<Chunk> VdeTerResourceMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const
{
    if (typeInfo == typeid(VdeTerResourceRequest)) {
        auto request = makeShared<VdeTerResourceRequest>();
        if (stream.getRemainingLength() < B(requestBytes) || stream.readByte() != 90 || stream.readUint16Be() != requestBytes) {
            request->markIncorrect();
            return request;
        }
        request->setOriginalSourceId(stream.readUint32Be());
        request->setSourceId(stream.readUint32Be());
        request->setDestinationId(stream.readUint32Be());
        request->setOriginalDestinationId(stream.readUint32Be());
        const auto priority = stream.readByte();
        const auto capabilities = stream.readUint32Be();
        if (!valid(*request) || priority != 0 || capabilities != terminalCapabilities)
            request->markIncorrect();
        return request;
    }
    if (typeInfo == typeid(VdeTerResourceAllocation)) {
        auto grant = makeShared<VdeTerResourceAllocation>();
        if (stream.getRemainingLength() < B(allocationBytes) || stream.readByte() != 4 || stream.readUint16Be() != allocationBytes) {
            grant->markIncorrect();
            return grant;
        }
        grant->setSourceId(stream.readUint32Be());
        grant->setDestinationId(stream.readUint32Be());
        grant->setTransmitChannel(stream.readByte());
        grant->setReceiveChannel(stream.readByte());
        grant->setLinkId(stream.readByte());
        grant->setFrameDelay(stream.readByte());
        const auto session = stream.readByte();
        grant->setChannelQuality(stream.readByte());
        if (!valid(*grant) || session != 0)
            grant->markIncorrect();
        return grant;
    }
    throw cRuntimeError("Unsupported VDE-TER resource message");
}

} // namespace inet::vdes::ter
