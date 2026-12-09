// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::sat {

Register_Serializer(VdeSatSbbStart, VdeSatMessageSerializer);
Register_Serializer(VdeSatShortUplink, VdeSatMessageSerializer);

namespace {

constexpr auto boardBytes = 26;
constexpr auto shortBytes = 10;
constexpr auto capabilities = 0x20;
constexpr auto maximumLifetime = 45 * 24 * 60;

bool valid(const VdeSatSbbStart& board)
{
    return board.getMessageType() == 1 && board.getLifetimeMinutes() > 0 &&
        board.getLifetimeMinutes() <= maximumLifetime && board.getTotalBytes() >= boardBytes;
}

} // namespace

void VdeSatMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    if (const auto board = dynamicPtrCast<const VdeSatSbbStart>(chunk)) {
        if (!valid(*board) || board->getChunkLength() != B(boardBytes))
            throw cRuntimeError("Invalid VDE-SAT bulletin start");
        stream.writeByte(1);
        stream.writeByte(board->getSatelliteId());
        stream.writeByte(board->getPrimaryNetworkId());
        stream.writeByte(board->getRoamingNetworkId());
        stream.writeUint16Be(board->getVersion());
        stream.writeUint32Be(board->getStartSeconds());
        stream.writeUint16Be(board->getLifetimeMinutes());
        stream.writeByte(capabilities);
        stream.writeUint16Be(board->getBackupFrequency());
        stream.writeUint16Be(board->getMaximumUplinkKilobytes());
        stream.writeByte(0);
        stream.writeUint16Be(board->getTotalBytes());
        for (size_t i = 0; i < board->getCertificateArraySize(); i++)
            stream.writeByte(board->getCertificate(i));
    }
    else if (const auto data = dynamicPtrCast<const VdeSatShortUplink>(chunk)) {
        if (data->getMessageType() != 23 || data->getSourceId() == 0 || data->getChunkLength() != B(shortBytes))
            throw cRuntimeError("Invalid VDE-SAT short uplink");
        stream.writeByte(23);
        stream.writeUint32Be(data->getSourceId());
        stream.writeUint32Be(data->getDestinationId());
        stream.writeByte(data->getData());
    }
    else
        throw cRuntimeError("Unsupported VDE-SAT message");
}

const Ptr<Chunk> VdeSatMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const
{
    if (typeInfo == typeid(VdeSatSbbStart)) {
        auto board = makeShared<VdeSatSbbStart>();
        if (stream.getRemainingLength() < B(boardBytes) || stream.readByte() != 1) {
            board->markIncorrect();
            return board;
        }
        board->setSatelliteId(stream.readByte());
        board->setPrimaryNetworkId(stream.readByte());
        board->setRoamingNetworkId(stream.readByte());
        board->setVersion(stream.readUint16Be());
        board->setStartSeconds(stream.readUint32Be());
        board->setLifetimeMinutes(stream.readUint16Be());
        const auto service = stream.readByte();
        board->setBackupFrequency(stream.readUint16Be());
        board->setMaximumUplinkKilobytes(stream.readUint16Be());
        const auto reserved = stream.readByte();
        board->setTotalBytes(stream.readUint16Be());
        for (size_t i = 0; i < board->getCertificateArraySize(); i++)
            board->setCertificate(i, stream.readByte());
        if (service != capabilities || reserved != 0 || !valid(*board))
            board->markIncorrect();
        return board;
    }
    if (typeInfo == typeid(VdeSatShortUplink)) {
        auto data = makeShared<VdeSatShortUplink>();
        if (stream.getRemainingLength() < B(shortBytes) || stream.readByte() != 23) {
            data->markIncorrect();
            return data;
        }
        data->setSourceId(stream.readUint32Be());
        data->setDestinationId(stream.readUint32Be());
        data->setData(stream.readByte());
        if (data->getSourceId() == 0)
            data->markIncorrect();
        return data;
    }
    throw cRuntimeError("Unsupported VDE-SAT message");
}

} // namespace inet::vdes::sat
