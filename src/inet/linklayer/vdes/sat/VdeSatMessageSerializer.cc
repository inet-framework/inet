// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::sat {

Register_Serializer(VdeSatSbbStart, VdeSatMessageSerializer);
Register_Serializer(VdeSatShortUplink, VdeSatMessageSerializer);
Register_Serializer(VdeSatSbbChannels, VdeSatMessageSerializer);
Register_Serializer(VdeSatSbbSignature, VdeSatMessageSerializer);
Register_Serializer(VdeSatMacControl, VdeSatMessageSerializer);
Register_Serializer(VdeSatPage, VdeSatMessageSerializer);
Register_Serializer(VdeSatPageResponse, VdeSatMessageSerializer);
Register_Serializer(VdeSatShortDownlink, VdeSatMessageSerializer);
Register_Serializer(VdeSatShortAck, VdeSatMessageSerializer);
Register_Serializer(VdeSatResourceRequest, VdeSatMessageSerializer);
Register_Serializer(VdeSatAllocation, VdeSatMessageSerializer);
Register_Serializer(VdeSatUplinkAck, VdeSatMessageSerializer);
Register_Serializer(VdeSatDownlinkAck, VdeSatMessageSerializer);
Register_Serializer(VdeSatFragment, VdeSatMessageSerializer);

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
        if ((data->getMessageType() != 23 && data->getMessageType() != 33) ||
            data->getSourceId() == 0 || data->getChunkLength() != B(shortBytes))
            throw cRuntimeError("Invalid VDE-SAT short uplink");
        stream.writeByte(data->getMessageType());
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
    else if (const auto page = dynamicPtrCast<const VdeSatPage>(chunk)) {
        if (page->getMessageType() != 11 || page->getChunkLength() != B(35))
            throw cRuntimeError("Invalid VDE-SAT page");
        stream.writeByte(11);
        stream.writeUint16Be(32);
        for (size_t i = 0; i < page->getShipsArraySize(); i++)
            stream.writeUint32Be(page->getShips(i));
    }
    else if (const auto response = dynamicPtrCast<const VdeSatPageResponse>(chunk)) {
        if (response->getMessageType() != 21 || response->getShipId() == 0 || response->getChunkLength() != B(7))
            throw cRuntimeError("Invalid VDE-SAT paging response");
        stream.writeByte(21);
        stream.writeUint32Be(response->getShipId());
        stream.writeByte(response->getCapabilities());
        stream.writeByte(response->getDownlinkCqi());
    }
    else if (const auto data = dynamicPtrCast<const VdeSatShortDownlink>(chunk)) {
        const auto size = data->getPayloadArraySize();
        if ((data->getMessageType() != 14 && data->getMessageType() != 16) || data->getShipId() == 0 ||
            data->getSourceId() == 0 || size > 23 || data->getChunkLength() != B(size + 12))
            throw cRuntimeError("Invalid VDE-SAT short downlink");
        stream.writeByte(data->getMessageType());
        stream.writeUint16Be(9 + size);
        stream.writeByte(data->getSatelliteId());
        stream.writeUint32Be(data->getSourceId());
        stream.writeUint32Be(data->getShipId());
        for (size_t i = 0; i < size; i++)
            stream.writeByte(data->getPayload(i));
    }
    else if (const auto ack = dynamicPtrCast<const VdeSatShortAck>(chunk)) {
        const auto type = ack->getMessageType();
        if ((type != 34 && type != 36) || ack->getChunkLength() != B(type == 34 ? 34 : 7))
            throw cRuntimeError("Invalid VDE-SAT short acknowledgment");
        stream.writeByte(type);
        if (type == 34)
            stream.writeUint16Be(31);
        stream.writeByte(ack->getSatelliteId());
        for (int i = 0; i < (type == 34 ? 6 : 1); i++) {
            stream.writeUint32Be(ack->getShips(i));
            stream.writeByte(ack->getNack(i));
        }
    }
    else if (const auto request = dynamicPtrCast<const VdeSatResourceRequest>(chunk)) {
        if (request->getMessageType() != 20 || request->getShipId() == 0 || request->getPriority() > 15 ||
            request->getSizeBin() > 15 || request->getChunkLength() != B(10))
            throw cRuntimeError("Invalid VDE-SAT resource request");
        stream.writeByte(20);
        stream.writeUint32Be(request->getShipId());
        stream.writeByte(request->getSatelliteId());
        stream.writeByte((request->getPriority() << 4) | request->getSizeBin());
        stream.writeByte(request->getCapabilities());
        stream.writeByte(request->getDownlinkCqi());
        stream.writeByte(0);
    }
    else if (const auto allocation = dynamicPtrCast<const VdeSatAllocation>(chunk)) {
        if (allocation->getMessageType() != 12 || allocation->getChunkLength() != B(35))
            throw cRuntimeError("Invalid VDE-SAT resource allocation");
        stream.writeByte(12);
        stream.writeUint16Be(32);
        for (size_t i = 0; i < allocation->getShipsArraySize(); i++) {
            stream.writeUint32Be(allocation->getShips(i));
            stream.writeByte(allocation->getChannels(i));
            stream.writeByte(allocation->getLinkIds(i));
            stream.writeByte(allocation->getSessions(i));
            stream.writeByte(allocation->getUplinkCqi(i));
        }
    }
    else if (const auto ack = dynamicPtrCast<const VdeSatUplinkAck>(chunk)) {
        if (ack->getMessageType() != 13 || ack->getShipId() == 0 || ack->getSessionId() == 0 || ack->getChunkLength() != B(35))
            throw cRuntimeError("Invalid VDE-SAT uplink acknowledgment");
        stream.writeByte(13);
        stream.writeByte(ack->getSatelliteId());
        stream.writeUint32Be(ack->getShipId());
        stream.writeByte(ack->getSessionId());
        stream.writeByte(ack->getRenewal());
        stream.writeByte(ack->getUplinkCqi());
        stream.writeByte(ack->getLinkControl());
        for (size_t i = 0; i < ack->getLossArraySize(); i++)
            stream.writeByte(ack->getLoss(i));
    }
    else if (const auto ack = dynamicPtrCast<const VdeSatDownlinkAck>(chunk)) {
        if (ack->getMessageType() != 29 || ack->getShipId() == 0 || ack->getChunkLength() != B(10))
            throw cRuntimeError("Invalid VDE-SAT downlink acknowledgment");
        stream.writeByte(29);
        stream.writeByte(ack->getSatelliteId());
        stream.writeUint32Be(ack->getShipId());
        stream.writeByte(ack->getDownlinkCqi());
        for (size_t i = 0; i < ack->getLossArraySize(); i++)
            stream.writeByte(ack->getLoss(i));
    }
    else if (const auto fragment = dynamicPtrCast<const VdeSatFragment>(chunk)) {
        const auto size = fragment->getPayloadArraySize();
        const auto type = fragment->getMessageType();
        if (type < 30 || type > 32 || (type != 30 && fragment->getIndex() == 0) || fragment->getSessionId() == 0 ||
            fragment->getSourceId() == 0 || size == 0 || size > UINT16_MAX - 12 || fragment->getChunkLength() != B(15 + size))
            throw cRuntimeError("Invalid VDE-SAT data fragment");
        stream.writeByte(type);
        stream.writeUint16Be(12 + size);
        stream.writeUint32Be(fragment->getSourceId());
        stream.writeByte(fragment->getSatelliteId());
        stream.writeByte(fragment->getSessionId());
        stream.writeUint32Be(fragment->getDestinationId());
        stream.writeUint16Be(fragment->getIndex());
        for (size_t i = 0; i < size; i++)
            stream.writeByte(fragment->getPayload(i));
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
        if (stream.getRemainingLength() < B(shortBytes)) {
            data->markIncorrect();
            return data;
        }
        data->setMessageType(stream.readByte());
        data->setSourceId(stream.readUint32Be());
        data->setDestinationId(stream.readUint32Be());
        data->setData(stream.readByte());
        if ((data->getMessageType() != 23 && data->getMessageType() != 33) || data->getSourceId() == 0)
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
    if (typeInfo == typeid(VdeSatPage)) {
        auto page = makeShared<VdeSatPage>();
        if (stream.getRemainingLength() != B(35) || stream.readByte() != 11 || stream.readUint16Be() != 32) {
            page->markIncorrect();
            return page;
        }
        for (size_t i = 0; i < page->getShipsArraySize(); i++)
            page->setShips(i, stream.readUint32Be());
        return page;
    }
    if (typeInfo == typeid(VdeSatPageResponse)) {
        auto response = makeShared<VdeSatPageResponse>();
        if (stream.getRemainingLength() < B(7) || stream.readByte() != 21) {
            response->markIncorrect();
            return response;
        }
        response->setShipId(stream.readUint32Be());
        response->setCapabilities(stream.readByte());
        response->setDownlinkCqi(stream.readByte());
        if (response->getShipId() == 0)
            response->markIncorrect();
        return response;
    }
    if (typeInfo == typeid(VdeSatShortDownlink)) {
        auto data = makeShared<VdeSatShortDownlink>();
        if (stream.getRemainingLength() < B(12)) {
            data->markIncorrect();
            return data;
        }
        data->setMessageType(stream.readByte());
        const auto length = stream.readUint16Be();
        if ((data->getMessageType() != 14 && data->getMessageType() != 16) || length < 9 || length > 32 ||
            B(length) > stream.getRemainingLength()) {
            data->markIncorrect();
            return data;
        }
        data->setSatelliteId(stream.readByte());
        data->setSourceId(stream.readUint32Be());
        data->setShipId(stream.readUint32Be());
        data->setPayloadArraySize(length - 9);
        for (size_t i = 0; i < data->getPayloadArraySize(); i++)
            data->setPayload(i, stream.readByte());
        data->setChunkLength(B(length + 3));
        if (data->getShipId() == 0 || data->getSourceId() == 0)
            data->markIncorrect();
        return data;
    }
    if (typeInfo == typeid(VdeSatShortAck)) {
        auto ack = makeShared<VdeSatShortAck>();
        const auto type = stream.readByte();
        const auto entries = type == 34 ? 6 : 1;
        if ((type != 34 && type != 36) || stream.getRemainingLength() < B(type == 34 ? 33 : 6) ||
            (type == 34 && stream.readUint16Be() != 31)) {
            ack->markIncorrect();
            return ack;
        }
        ack->setMessageType(type);
        ack->setChunkLength(B(type == 34 ? 34 : 7));
        ack->setSatelliteId(stream.readByte());
        for (int i = 0; i < entries; i++) {
            const auto ship = stream.readUint32Be();
            const auto nack = stream.readByte();
            ack->setShips(i, ship);
            ack->setNack(i, nack != 0);
            if (nack > 1 || (ship == 0 && nack != 0))
                ack->markIncorrect();
        }
        return ack;
    }
    if (typeInfo == typeid(VdeSatResourceRequest)) {
        auto request = makeShared<VdeSatResourceRequest>();
        if (stream.getRemainingLength() < B(10) || stream.readByte() != 20) {
            request->markIncorrect();
            return request;
        }
        request->setShipId(stream.readUint32Be());
        request->setSatelliteId(stream.readByte());
        const auto size = stream.readByte();
        request->setPriority(size >> 4);
        request->setSizeBin(size & 15);
        request->setCapabilities(stream.readByte());
        request->setDownlinkCqi(stream.readByte());
        if (stream.readByte() != 0 || request->getShipId() == 0)
            request->markIncorrect();
        return request;
    }
    if (typeInfo == typeid(VdeSatAllocation)) {
        auto allocation = makeShared<VdeSatAllocation>();
        if (stream.getRemainingLength() != B(35) || stream.readByte() != 12 || stream.readUint16Be() != 32) {
            allocation->markIncorrect();
            return allocation;
        }
        for (size_t i = 0; i < allocation->getShipsArraySize(); i++) {
            allocation->setShips(i, stream.readUint32Be());
            allocation->setChannels(i, stream.readByte());
            allocation->setLinkIds(i, stream.readByte());
            allocation->setSessions(i, stream.readByte());
            allocation->setUplinkCqi(i, stream.readByte());
        }
        return allocation;
    }
    if (typeInfo == typeid(VdeSatUplinkAck)) {
        auto ack = makeShared<VdeSatUplinkAck>();
        if (stream.getRemainingLength() != B(35) || stream.readByte() != 13) {
            ack->markIncorrect();
            return ack;
        }
        ack->setSatelliteId(stream.readByte());
        ack->setShipId(stream.readUint32Be());
        ack->setSessionId(stream.readByte());
        ack->setRenewal(stream.readByte());
        ack->setUplinkCqi(stream.readByte());
        ack->setLinkControl(stream.readByte());
        for (size_t i = 0; i < ack->getLossArraySize(); i++)
            ack->setLoss(i, stream.readByte());
        if (ack->getShipId() == 0 || ack->getSessionId() == 0)
            ack->markIncorrect();
        return ack;
    }
    if (typeInfo == typeid(VdeSatDownlinkAck)) {
        auto ack = makeShared<VdeSatDownlinkAck>();
        if (stream.getRemainingLength() < B(10) || stream.readByte() != 29) {
            ack->markIncorrect();
            return ack;
        }
        ack->setSatelliteId(stream.readByte());
        ack->setShipId(stream.readUint32Be());
        ack->setDownlinkCqi(stream.readByte());
        for (size_t i = 0; i < ack->getLossArraySize(); i++)
            ack->setLoss(i, stream.readByte());
        if (ack->getShipId() == 0)
            ack->markIncorrect();
        return ack;
    }
    if (typeInfo == typeid(VdeSatFragment)) {
        auto fragment = makeShared<VdeSatFragment>();
        if (stream.getRemainingLength() < B(15)) {
            fragment->markIncorrect();
            return fragment;
        }
        const auto type = stream.readByte();
        const auto length = stream.readUint16Be();
        if (type < 30 || type > 32 || length <= 12 || B(length) > stream.getRemainingLength()) {
            fragment->markIncorrect();
            return fragment;
        }
        fragment->setMessageType(type);
        fragment->setSourceId(stream.readUint32Be());
        fragment->setSatelliteId(stream.readByte());
        fragment->setSessionId(stream.readByte());
        fragment->setDestinationId(stream.readUint32Be());
        fragment->setIndex(stream.readUint16Be());
        fragment->setChunkLength(B(length + 3));
        fragment->setPayloadArraySize(length - 12);
        for (size_t i = 0; i < fragment->getPayloadArraySize(); i++)
            fragment->setPayload(i, stream.readByte());
        if (fragment->getSessionId() == 0 || fragment->getSourceId() == 0 || (type != 30 && fragment->getIndex() == 0))
            fragment->markIncorrect();
        return fragment;
    }
    throw cRuntimeError("Unsupported VDE-SAT message");
}

} // namespace inet::vdes::sat
