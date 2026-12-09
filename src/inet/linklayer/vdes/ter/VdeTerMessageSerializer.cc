// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMessageSerializer.h"

#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::vdes::ter {

Register_Serializer(VdeTerTbbStart, VdeTerMessageSerializer);
Register_Serializer(VdeTerTbbContinuation, VdeTerMessageSerializer);
Register_Serializer(VdeTerShortData, VdeTerMessageSerializer);
Register_Serializer(VdeTerAcknowledgment, VdeTerMessageSerializer);
Register_Serializer(VdeTerMacControl, VdeTerMessageSerializer);

namespace {

void writeHeader(MemoryOutputStream& stream, const VdeTerMessage& message, uint8_t expected,
    size_t header, size_t payload)
{
    const auto length = header + payload;
    if (message.getMessageType() != expected || message.getSourceId() == 0 || length > UINT16_MAX ||
        message.getChunkLength() != B(length))
        throw cRuntimeError("Invalid VDE-TER message header");
    stream.writeByte(expected);
    stream.writeUint16Be(length);
    stream.writeUint32Be(message.getSourceId());
}

template<typename Message>
void writePayload(MemoryOutputStream& stream, const Message& message)
{
    for (size_t i = 0; i < message.getPayloadArraySize(); i++)
        stream.writeByte(message.getPayload(i));
}

template<typename Message>
int readHeader(MemoryInputStream& stream, Message& message, int headerBytes)
{
    const auto available = stream.getRemainingLength();
    if (available < B(headerBytes))
        return -1;
    const auto type = stream.readByte();
    const auto length = stream.readUint16Be();
    message.setSourceId(stream.readUint32Be());
    if (type != message.getMessageType() || message.getSourceId() == 0 || length < headerBytes || B(length) > available)
        return -1;
    return length - headerBytes;
}

template<typename Message>
void readPayload(MemoryInputStream& stream, Message& message, size_t size)
{
    message.setPayloadArraySize(size);
    for (size_t i = 0; i < size; i++)
        message.setPayload(i, stream.readByte());
}

} // namespace

void VdeTerMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    if (const auto start = dynamicPtrCast<const VdeTerTbbStart>(chunk)) {
        if (start->getServiceCapability() != 2 || start->getFragmentCount() < 1 || start->getFragmentCount() > 6 ||
            start->getPayloadArraySize() == 0)
            throw cRuntimeError("Invalid VDE-TER bulletin-board start");
        writeHeader(stream, *start, 20, TBB_START_HEADER_BYTES, start->getPayloadArraySize());
        stream.writeByte(start->getControllerId());
        stream.writeByte(start->getServiceCapability());
        stream.writeUint16Be(start->getVersion());
        stream.writeByte(start->getFragmentCount());
        writePayload(stream, *start);
    }
    else if (const auto fragment = dynamicPtrCast<const VdeTerTbbContinuation>(chunk)) {
        const auto type = fragment->getMessageType();
        if ((type != 21 && type != 22) || fragment->getFragmentNumber() < 1 ||
            fragment->getFragmentNumber() > 5 || fragment->getPayloadArraySize() == 0)
            throw cRuntimeError("Invalid VDE-TER bulletin-board continuation");
        writeHeader(stream, *fragment, type, TBB_CONTINUATION_HEADER_BYTES, fragment->getPayloadArraySize());
        stream.writeByte(fragment->getControllerId());
        stream.writeUint16Be(fragment->getVersion());
        stream.writeByte(fragment->getFragmentNumber());
        writePayload(stream, *fragment);
    }
    else if (const auto data = dynamicPtrCast<const VdeTerShortData>(chunk)) {
        const auto type = data->getMessageType();
        const auto acknowledged = type == 92;
        if ((type != 92 && type != 93) || (acknowledged && (data->getDestinationId() == 0 || data->getRetransmissionNumber() > 3)))
            throw cRuntimeError("Invalid VDE-TER short data");
        writeHeader(stream, *data, type, acknowledged ? ACKNOWLEDGED_SHORT_HEADER_BYTES : SHORT_DATA_HEADER_BYTES, data->getPayloadArraySize());
        stream.writeByte(0); // Table 41 reserves the session byte.
        stream.writeUint32Be(data->getDestinationId());
        if (acknowledged)
            stream.writeByte(data->getRetransmissionNumber());
        writePayload(stream, *data);
    }
    else if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(chunk)) {
        if (ack->getDestinationId() == 0 || ack->getAdaptation() > 3 || ack->getPowerSetting() != 0)
            throw cRuntimeError("Invalid VDE-TER acknowledgment");
        writeHeader(stream, *ack, 13, ACKNOWLEDGMENT_BYTES, 0);
        stream.writeUint32Be(ack->getDestinationId());
        stream.writeByte(0);
        for (size_t i = 0; i < ack->getNackMaskArraySize(); i++)
            stream.writeUint16Be(ack->getNackMask(i));
        stream.writeByte(ack->getChannelQuality());
        stream.writeByte(ack->getAdaptation());
        stream.writeByte(ack->getPowerSetting());
    }
    else if (const auto control = dynamicPtrCast<const VdeTerMacControl>(chunk)) {
        const auto status = control->getSystemStatus();
        if (control->getRacInterval() > 511 || control->getShortDataLimit() > 127 ||
            (status != 0 && status != 10 && status != 20 && status != 30))
            throw cRuntimeError("Invalid VDE-TER MAC control");
        writeHeader(stream, *control, 0, MAC_CONTROL_BYTES, 0);
        stream.writeByte(0);
        stream.writeUint16Be(control->getRacInterval());
        stream.writeByte(control->getShortDataLimit());
        stream.writeByte(status);
    }
    else
        throw cRuntimeError("Unsupported VDE-TER message type");
}

const Ptr<Chunk> VdeTerMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const
{
    if (typeInfo == typeid(VdeTerTbbStart)) {
        auto start = makeShared<VdeTerTbbStart>();
        const auto size = readHeader(stream, *start, TBB_START_HEADER_BYTES);
        if (size <= 0) {
            start->markIncorrect();
            return start;
        }
        start->setControllerId(stream.readByte());
        start->setServiceCapability(stream.readByte());
        start->setVersion(stream.readUint16Be());
        start->setFragmentCount(stream.readByte());
        if (start->getServiceCapability() != 2 || start->getFragmentCount() < 1 || start->getFragmentCount() > 6)
            start->markIncorrect();
        else
            readPayload(stream, *start, size);
        return start;
    }
    if (typeInfo == typeid(VdeTerTbbContinuation)) {
        auto fragment = makeShared<VdeTerTbbContinuation>();
        if (stream.getRemainingLength() < B(TBB_CONTINUATION_HEADER_BYTES + 1)) {
            fragment->markIncorrect();
            return fragment;
        }
        const auto position = stream.getPosition();
        const auto type = stream.readByte();
        stream.seek(position);
        fragment->setMessageType(type);
        const auto size = readHeader(stream, *fragment, TBB_CONTINUATION_HEADER_BYTES);
        if ((type != 21 && type != 22) || size <= 0) {
            fragment->markIncorrect();
            return fragment;
        }
        fragment->setControllerId(stream.readByte());
        fragment->setVersion(stream.readUint16Be());
        fragment->setFragmentNumber(stream.readByte());
        if (fragment->getFragmentNumber() < 1 || fragment->getFragmentNumber() > 5)
            fragment->markIncorrect();
        else
            readPayload(stream, *fragment, size);
        return fragment;
    }
    if (typeInfo == typeid(VdeTerShortData)) {
        auto data = makeShared<VdeTerShortData>();
        const auto position = stream.getPosition();
        const auto type = stream.readByte();
        stream.seek(position);
        data->setMessageType(type);
        const auto acknowledged = type == 92;
        const auto size = readHeader(stream, *data, acknowledged ? ACKNOWLEDGED_SHORT_HEADER_BYTES : SHORT_DATA_HEADER_BYTES);
        if (size < 0 || stream.readByte() != 0) {
            data->markIncorrect();
            return data;
        }
        data->setDestinationId(stream.readUint32Be());
        if (acknowledged) {
            data->setRetransmissionNumber(stream.readByte());
            if (data->getDestinationId() == 0 || data->getRetransmissionNumber() > 3) {
                data->markIncorrect();
                return data;
            }
        }
        readPayload(stream, *data, size);
        return data;
    }
    if (typeInfo == typeid(VdeTerAcknowledgment)) {
        auto ack = makeShared<VdeTerAcknowledgment>();
        if (readHeader(stream, *ack, ACKNOWLEDGMENT_BYTES) != 0) {
            ack->markIncorrect();
            return ack;
        }
        ack->setDestinationId(stream.readUint32Be());
        const auto session = stream.readByte();
        for (size_t i = 0; i < ack->getNackMaskArraySize(); i++)
            ack->setNackMask(i, stream.readUint16Be());
        ack->setChannelQuality(stream.readByte());
        ack->setAdaptation(stream.readByte());
        ack->setPowerSetting(stream.readByte());
        if (session != 0 || ack->getDestinationId() == 0 || ack->getAdaptation() > 3 || ack->getPowerSetting() != 0)
            ack->markIncorrect();
        return ack;
    }
    if (typeInfo == typeid(VdeTerMacControl)) {
        auto value = makeShared<VdeTerMacControl>();
        if (readHeader(stream, *value, MAC_CONTROL_BYTES) != 0) {
            value->markIncorrect();
            return value;
        }
        const auto priority = stream.readByte();
        value->setRacInterval(stream.readUint16Be());
        value->setShortDataLimit(stream.readByte());
        const auto status = stream.readByte();
        value->setSystemStatus(status);
        if (priority != 0 || value->getRacInterval() > 511 || value->getShortDataLimit() > 127 ||
            (status != 0 && status != 10 && status != 20 && status != 30))
            value->markIncorrect();
        return value;
    }
    throw cRuntimeError("Unsupported VDE-TER message type");
}

} // namespace inet::vdes::ter
