// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::sat {

Register_Serializer(VdeSatSbbStart, VdeSatMessageSerializer);
Register_Serializer(VdeSatShortUplink, VdeSatMessageSerializer);
Register_Serializer(VdeSatSbbChannels, VdeSatMessageSerializer);
Register_Serializer(VdeSatSbbSignature, VdeSatMessageSerializer);
Register_Serializer(VdeSatMacControl, VdeSatMessageSerializer);

namespace {

constexpr auto boardBytes = 26;
constexpr auto shortBytes = 10;
constexpr auto capabilities = 0x20;
constexpr auto maximumLifetime = 45 * 24 * 60;
constexpr auto controlPayload = 11;

bool valid(const VdeSatSbbStart& board)
{
    return board.getMessageType() == 1 && board.getLifetimeMinutes() > 0 &&
        board.getLifetimeMinutes() <= maximumLifetime && board.getTotalBytes() >= boardBytes;
}

bool valid(const VdeSatMacControl& settings)
{
    return settings.getMessageType() == 10 && (settings.getAccessClass() <= 2 || settings.getAccessClass() == 255) &&
        settings.getNetworkStatus() <= 2 && settings.getFragmentRetries() <= 15 && settings.getAdditionalRacModes() <= 15;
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
    else if (const auto channels = dynamicPtrCast<const VdeSatSbbChannels>(chunk)) {
        const auto type = channels->getMessageType();
        if (type < 2 || type > 4 || channels->getChunkLength() != B(35))
            throw cRuntimeError("Invalid VDE-SAT bulletin channel fragment");
        stream.writeByte(type);
        for (size_t i = 0; i < channels->getFieldsArraySize(); i++)
            stream.writeByte(channels->getFields(i));
    }
    else if (const auto signature = dynamicPtrCast<const VdeSatSbbSignature>(chunk)) {
        const auto type = signature->getMessageType();
        if ((type != 5 && type != 6) || signature->getChunkLength() != B(33))
            throw cRuntimeError("Invalid VDE-SAT bulletin signature fragment");
        stream.writeByte(type);
        for (size_t i = 0; i < signature->getSignatureArraySize(); i++)
            stream.writeByte(signature->getSignature(i));
    }
    else if (const auto settings = dynamicPtrCast<const VdeSatMacControl>(chunk)) {
        if (!valid(*settings) || settings->getChunkLength() != B(14))
            throw cRuntimeError("Invalid VDE-SAT MAC control");
        stream.writeByte(10);
        stream.writeUint16Be(controlPayload);
        stream.writeByte(settings->getSatelliteId());
        stream.writeByte(settings->getPrimaryNetworkId());
        stream.writeByte(settings->getRoamingNetworkId());
        stream.writeByte(settings->getAccessClass());
        stream.writeByte(settings->getSelectionInterval());
        stream.writeByte(settings->getRacLimit());
        stream.writeByte(settings->getNetworkStatus());
        stream.writeByte(settings->getFragmentRetries() << 4);
        stream.writeUint16Be(settings->getVersion());
        stream.writeByte(settings->getAdditionalRacModes());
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
    if (typeInfo == typeid(VdeSatSbbChannels)) {
        auto channels = makeShared<VdeSatSbbChannels>();
        if (stream.getRemainingLength() < B(35)) {
            channels->markIncorrect();
            return channels;
        }
        channels->setMessageType(stream.readByte());
        if (channels->getMessageType() < 2 || channels->getMessageType() > 4)
            channels->markIncorrect();
        for (size_t i = 0; i < channels->getFieldsArraySize(); i++)
            channels->setFields(i, stream.readByte());
        return channels;
    }
    if (typeInfo == typeid(VdeSatSbbSignature)) {
        auto signature = makeShared<VdeSatSbbSignature>();
        if (stream.getRemainingLength() < B(33)) {
            signature->markIncorrect();
            return signature;
        }
        signature->setMessageType(stream.readByte());
        if (signature->getMessageType() != 5 && signature->getMessageType() != 6)
            signature->markIncorrect();
        for (size_t i = 0; i < signature->getSignatureArraySize(); i++)
            signature->setSignature(i, stream.readByte());
        return signature;
    }
    if (typeInfo == typeid(VdeSatMacControl)) {
        auto settings = makeShared<VdeSatMacControl>();
        if (stream.getRemainingLength() < B(14) || stream.readByte() != 10 || stream.readUint16Be() != controlPayload) {
            settings->markIncorrect();
            return settings;
        }
        settings->setSatelliteId(stream.readByte());
        settings->setPrimaryNetworkId(stream.readByte());
        settings->setRoamingNetworkId(stream.readByte());
        settings->setAccessClass(stream.readByte());
        settings->setSelectionInterval(stream.readByte());
        settings->setRacLimit(stream.readByte());
        settings->setNetworkStatus(stream.readByte());
        const auto retry = stream.readByte();
        settings->setFragmentRetries(retry >> 4);
        settings->setVersion(stream.readUint16Be());
        settings->setAdditionalRacModes(stream.readByte());
        if ((retry & 15) != 0 || !valid(*settings))
            settings->markIncorrect();
        return settings;
    }
    throw cRuntimeError("Unsupported VDE-SAT message");
}

} // namespace inet::vdes::sat
