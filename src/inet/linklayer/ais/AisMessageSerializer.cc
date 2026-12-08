// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisMessageSerializer.h"

#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::ais {

const Protocol aisProtocol("ais", "Automatic Identification System");

Register_Serializer(AisClassAPositionReport, AisMessageSerializer);
Register_Serializer(AisBaseStationReport, AisMessageSerializer);
Register_Serializer(AisStaticVoyageReport, AisMessageSerializer);
Register_Serializer(AisBinaryBroadcast, AisMessageSerializer);
Register_Serializer(AisAssignment, AisMessageSerializer);
Register_Serializer(AisClassBPositionReport, AisMessageSerializer);
Register_Serializer(AisDataLinkManagement, AisMessageSerializer);
Register_Serializer(AisRegionalChannelManagement, AisMessageSerializer);
Register_Serializer(AisAddressedChannelManagement, AisMessageSerializer);
Register_Serializer(AisGroupAssignment, AisMessageSerializer);
Register_Serializer(AisStaticDataReportA, AisMessageSerializer);
Register_Serializer(AisStaticDataReportB, AisMessageSerializer);

namespace {

void writeUnsigned(MemoryOutputStream& stream, uint64_t value, int width)
{
    if (value >= (uint64_t(1) << width))
        throw cRuntimeError("AIS unsigned field does not fit %d bits", width);
    stream.writeNBitsOfUint64Be(value, width);
}

void writeSigned(MemoryOutputStream& stream, int32_t value, int width)
{
    const auto limit = int32_t(1) << (width - 1);
    if (value < -limit || value >= limit)
        throw cRuntimeError("AIS signed field does not fit %d bits", width);
    writeUnsigned(stream, uint32_t(value) & ((uint32_t(1) << width) - 1), width);
}

int32_t readSigned(MemoryInputStream& stream, int width)
{
    const auto value = int32_t(stream.readNBitsToUint64Be(width));
    const auto sign = int32_t(1) << (width - 1);
    return (value ^ sign) - sign;
}

// Annex 7 Table 45 orders ASCII 64–95 before ASCII 32–63.
void writeText(MemoryOutputStream& stream, const char *text, int count)
{
    const auto size = strlen(text);
    if (size > size_t(count))
        throw cRuntimeError("AIS text field exceeds %d characters", count);
    for (int i = 0; i < count; ++i) {
        const auto ch = size_t(i) < size ? text[i] : '@';
        if (ch < ' ' || ch > '_')
            throw cRuntimeError("Invalid character in AIS text field");
        writeUnsigned(stream, ch & 63, 6);
    }
}

std::string readText(MemoryInputStream& stream, int count)
{
    std::string text;
    for (int i = 0; i < count; ++i) {
        const auto value = int(stream.readNBitsToUint64Be(6));
        text += char(value < 32 ? value + 64 : value);
    }
    while (!text.empty() && text.back() == '@')
        text.pop_back();
    return text;
}

void writeBody(MemoryOutputStream& stream, const AisBinaryBroadcast& message)
{
    const auto count = message.getApplicationDataArraySize();
    if (count > 119 || message.getChunkLength() != b(56 + 8 * count))
        throw cRuntimeError("Invalid AIS Message 8 length");
    stream.writeBitRepeatedly(false, 2);
    writeUnsigned(stream, message.getDac(), 10);
    writeUnsigned(stream, message.getFi(), 6);
    for (size_t i = 0; i < count; ++i)
        writeUnsigned(stream, message.getApplicationData(i), 8);
}

void readBody(MemoryInputStream& stream, AisBinaryBroadcast& message)
{
    const auto remaining = stream.getRemainingLength().get<b>();
    if (remaining < 18 || remaining > 18 + 119 * 8 || (remaining - 18) % 8 != 0)
        throw cRuntimeError("Invalid AIS Message 8 length");
    stream.readNBitsToUint64Be(2);
    message.setDac(stream.readNBitsToUint64Be(10));
    message.setFi(stream.readNBitsToUint64Be(6));
    const size_t count = (remaining - 18) / 8;
    message.setApplicationDataArraySize(count);
    for (size_t i = 0; i < count; ++i)
        message.setApplicationData(i, stream.readNBitsToUint64Be(8));
}

int reservationCount(b length)
{
    switch (length.get<b>()) {
        case 72: return 1;
        case 104: return 2;
        case 136: return 3;
        case 160: return 4;
        default: return 0;
    }
}

int assignmentCount(b length)
{
    return length == b(96) ? 1 : length == b(144) ? 2 : 0;
}

void writeBody(MemoryOutputStream& stream, const AisAssignment& message)
{
    const auto count = assignmentCount(message.getChunkLength());
    if (count == 0 || message.getAssignmentsArraySize() != size_t(count))
        throw cRuntimeError("Invalid AIS Message 16 length or assignment count");
    stream.writeBitRepeatedly(false, 2);
    for (int i = 0; i < count; ++i) {
        const auto& assignment = message.getAssignments(i);
        writeUnsigned(stream, assignment.destination, 30);
        writeUnsigned(stream, assignment.offset, 12);
        writeUnsigned(stream, assignment.increment, 10);
    }
    if (count == 1)
        stream.writeBitRepeatedly(false, 4);
}

void readBody(MemoryInputStream& stream, AisAssignment& message)
{
    const int count = assignmentCount(stream.getRemainingLength() + b(38));
    if (count == 0)
        throw cRuntimeError("Invalid AIS Message 16 length");
    stream.readNBitsToUint64Be(2);
    message.setAssignmentsArraySize(count);
    for (int i = 0; i < count; ++i) {
        AisAssignedSlots assignment;
        assignment.destination = stream.readNBitsToUint64Be(30);
        assignment.offset = stream.readNBitsToUint64Be(12);
        assignment.increment = stream.readNBitsToUint64Be(10);
        message.setAssignments(i, assignment);
    }
    if (count == 1)
        stream.readNBitsToUint64Be(4);
}

void writeBody(MemoryOutputStream& stream, const AisDataLinkManagement& message)
{
    const auto count = reservationCount(message.getChunkLength());
    if (count == 0 || message.getReservationsArraySize() != size_t(count))
        throw cRuntimeError("Invalid AIS Message 20 length or reservation count");
    stream.writeBitRepeatedly(false, 2);
    for (int i = 0; i < count; ++i) {
        const auto& reservation = message.getReservations(i);
        writeUnsigned(stream, reservation.offset, 12);
        writeUnsigned(stream, reservation.slotCount, 4);
        writeUnsigned(stream, reservation.timeoutMinutes, 3);
        writeUnsigned(stream, reservation.increment, 11);
    }
    stream.writeBitRepeatedly(false, (8 - (40 + 30 * count) % 8) % 8);
}

void readBody(MemoryInputStream& stream, AisDataLinkManagement& message)
{
    const int count = reservationCount(stream.getRemainingLength() + b(38));
    if (count == 0)
        throw cRuntimeError("Invalid AIS Message 20 length");
    stream.readNBitsToUint64Be(2);
    message.setReservationsArraySize(count);
    for (int i = 0; i < count; ++i) {
        AisReservation reservation;
        reservation.offset = stream.readNBitsToUint64Be(12);
        reservation.slotCount = stream.readNBitsToUint64Be(4);
        reservation.timeoutMinutes = stream.readNBitsToUint64Be(3);
        reservation.increment = stream.readNBitsToUint64Be(11);
        message.setReservations(i, reservation);
    }
    while (stream.getRemainingLength() > b(0))
        stream.readBit();
}

void writeBody(MemoryOutputStream& stream, const AisClassAPositionReport& message)
{
    writeUnsigned(stream, message.getNavigationStatus(), 4);
    writeSigned(stream, message.getRateOfTurn(), 8);
    writeUnsigned(stream, message.getSpeedOverGround(), 10);
    writeUnsigned(stream, message.getPositionAccuracy(), 1);
    writeSigned(stream, message.getLongitude(), 28);
    writeSigned(stream, message.getLatitude(), 27);
    writeUnsigned(stream, message.getCourseOverGround(), 12);
    writeUnsigned(stream, message.getTrueHeading(), 9);
    writeUnsigned(stream, message.getUtcSecond(), 6);
    writeUnsigned(stream, message.getManeuver(), 2);
    stream.writeBitRepeatedly(false, 2);
    writeUnsigned(stream, message.getLowPower(), 1);
    writeUnsigned(stream, message.getRaim(), 1);
    writeUnsigned(stream, message.getCommunicationState(), 19);
}

void readBody(MemoryInputStream& stream, AisClassAPositionReport& message)
{
    message.setNavigationStatus(stream.readNBitsToUint64Be(4));
    message.setRateOfTurn(readSigned(stream, 8));
    message.setSpeedOverGround(stream.readNBitsToUint64Be(10));
    message.setPositionAccuracy(stream.readNBitsToUint64Be(1));
    message.setLongitude(readSigned(stream, 28));
    message.setLatitude(readSigned(stream, 27));
    message.setCourseOverGround(stream.readNBitsToUint64Be(12));
    message.setTrueHeading(stream.readNBitsToUint64Be(9));
    message.setUtcSecond(stream.readNBitsToUint64Be(6));
    message.setManeuver(stream.readNBitsToUint64Be(2));
    stream.readNBitsToUint64Be(2);
    message.setLowPower(stream.readNBitsToUint64Be(1));
    message.setRaim(stream.readNBitsToUint64Be(1));
    message.setCommunicationState(stream.readNBitsToUint64Be(19));
}

void writeBody(MemoryOutputStream& stream, const AisBaseStationReport& message)
{
    writeUnsigned(stream, message.getUtcYear(), 14);
    writeUnsigned(stream, message.getUtcMonth(), 4);
    writeUnsigned(stream, message.getUtcDay(), 5);
    writeUnsigned(stream, message.getUtcHour(), 5);
    writeUnsigned(stream, message.getUtcMinute(), 6);
    writeUnsigned(stream, message.getUtcSecond(), 6);
    writeUnsigned(stream, message.getPositionAccuracy(), 1);
    writeSigned(stream, message.getLongitude(), 28);
    writeSigned(stream, message.getLatitude(), 27);
    writeUnsigned(stream, message.getPositionFixingDevice(), 4);
    writeUnsigned(stream, message.getSatelliteTransmissionControl(), 1);
    stream.writeBitRepeatedly(false, 9);
    writeUnsigned(stream, message.getRaim(), 1);
    writeUnsigned(stream, message.getCommunicationState(), 19);
}

void readBody(MemoryInputStream& stream, AisBaseStationReport& message)
{
    message.setUtcYear(stream.readNBitsToUint64Be(14));
    message.setUtcMonth(stream.readNBitsToUint64Be(4));
    message.setUtcDay(stream.readNBitsToUint64Be(5));
    message.setUtcHour(stream.readNBitsToUint64Be(5));
    message.setUtcMinute(stream.readNBitsToUint64Be(6));
    message.setUtcSecond(stream.readNBitsToUint64Be(6));
    message.setPositionAccuracy(stream.readNBitsToUint64Be(1));
    message.setLongitude(readSigned(stream, 28));
    message.setLatitude(readSigned(stream, 27));
    message.setPositionFixingDevice(stream.readNBitsToUint64Be(4));
    message.setSatelliteTransmissionControl(stream.readNBitsToUint64Be(1));
    stream.readNBitsToUint64Be(9);
    message.setRaim(stream.readNBitsToUint64Be(1));
    message.setCommunicationState(stream.readNBitsToUint64Be(19));
}

void writeBody(MemoryOutputStream& stream, const AisStaticVoyageReport& message)
{
    writeUnsigned(stream, message.getAisVersion(), 2);
    writeUnsigned(stream, message.getImoNumber(), 30);
    writeText(stream, message.getCallSign(), 7);
    writeText(stream, message.getVesselName(), 20);
    writeUnsigned(stream, message.getShipType(), 8);
    writeUnsigned(stream, message.getDimensions(), 30);
    writeUnsigned(stream, message.getPositionFixingDevice(), 4);
    writeUnsigned(stream, message.getEstimatedTimeOfArrival(), 20);
    writeUnsigned(stream, message.getDraught(), 8);
    writeText(stream, message.getDestination(), 20);
    writeUnsigned(stream, message.getDteUnavailable(), 1);
    stream.writeBitRepeatedly(false, 1);
}

void readBody(MemoryInputStream& stream, AisStaticVoyageReport& message)
{
    message.setAisVersion(stream.readNBitsToUint64Be(2));
    message.setImoNumber(stream.readNBitsToUint64Be(30));
    message.setCallSign(readText(stream, 7).c_str());
    message.setVesselName(readText(stream, 20).c_str());
    message.setShipType(stream.readNBitsToUint64Be(8));
    message.setDimensions(stream.readNBitsToUint64Be(30));
    message.setPositionFixingDevice(stream.readNBitsToUint64Be(4));
    message.setEstimatedTimeOfArrival(stream.readNBitsToUint64Be(20));
    message.setDraught(stream.readNBitsToUint64Be(8));
    message.setDestination(readText(stream, 20).c_str());
    message.setDteUnavailable(stream.readNBitsToUint64Be(1));
    stream.readNBitsToUint64Be(1);
}

void writeBody(MemoryOutputStream& stream, const AisClassBPositionReport& message)
{
    stream.writeBitRepeatedly(false, 8);
    writeUnsigned(stream, message.getSpeedOverGround(), 10);
    writeUnsigned(stream, message.getPositionAccuracy(), 1);
    writeSigned(stream, message.getLongitude(), 28);
    writeSigned(stream, message.getLatitude(), 27);
    writeUnsigned(stream, message.getCourseOverGround(), 12);
    writeUnsigned(stream, message.getTrueHeading(), 9);
    writeUnsigned(stream, message.getUtcSecond(), 6);
    writeUnsigned(stream, message.getLowPower(), 1);
    stream.writeBitRepeatedly(false, 1);
    writeUnsigned(stream, message.getCarrierSense(), 1);
    writeUnsigned(stream, message.getDisplay(), 1);
    writeUnsigned(stream, message.getDsc(), 1);
    writeUnsigned(stream, message.getWholeMarineBand(), 1);
    writeUnsigned(stream, message.getChannelManagement(), 1);
    writeUnsigned(stream, message.getAssigned(), 1);
    writeUnsigned(stream, message.getRaim(), 1);
    writeUnsigned(stream, message.getItdma(), 1);
    writeUnsigned(stream, message.getCommunicationState(), 19);
}

void readBody(MemoryInputStream& stream, AisClassBPositionReport& message)
{
    stream.readNBitsToUint64Be(8);
    message.setSpeedOverGround(stream.readNBitsToUint64Be(10));
    message.setPositionAccuracy(stream.readNBitsToUint64Be(1));
    message.setLongitude(readSigned(stream, 28));
    message.setLatitude(readSigned(stream, 27));
    message.setCourseOverGround(stream.readNBitsToUint64Be(12));
    message.setTrueHeading(stream.readNBitsToUint64Be(9));
    message.setUtcSecond(stream.readNBitsToUint64Be(6));
    message.setLowPower(stream.readNBitsToUint64Be(1));
    stream.readNBitsToUint64Be(1);
    message.setCarrierSense(stream.readNBitsToUint64Be(1));
    message.setDisplay(stream.readNBitsToUint64Be(1));
    message.setDsc(stream.readNBitsToUint64Be(1));
    message.setWholeMarineBand(stream.readNBitsToUint64Be(1));
    message.setChannelManagement(stream.readNBitsToUint64Be(1));
    message.setAssigned(stream.readNBitsToUint64Be(1));
    message.setRaim(stream.readNBitsToUint64Be(1));
    message.setItdma(stream.readNBitsToUint64Be(1));
    message.setCommunicationState(stream.readNBitsToUint64Be(19));
}

void writeBody(MemoryOutputStream& stream, const AisRegionalChannelManagement& message)
{
    stream.writeBitRepeatedly(false, 2);
    writeUnsigned(stream, message.getChannelA(), 12);
    writeUnsigned(stream, message.getChannelB(), 12);
    writeUnsigned(stream, message.getMode(), 4);
    writeUnsigned(stream, message.getLowPower(), 1);
    writeSigned(stream, message.getNorthEastLongitude(), 18);
    writeSigned(stream, message.getNorthEastLatitude(), 17);
    writeSigned(stream, message.getSouthWestLongitude(), 18);
    writeSigned(stream, message.getSouthWestLatitude(), 17);
    writeUnsigned(stream, 0, 1);
    stream.writeBitRepeatedly(false, 28);
}

void readBody(MemoryInputStream& stream, AisRegionalChannelManagement& message)
{
    stream.readNBitsToUint64Be(2);
    message.setChannelA(stream.readNBitsToUint64Be(12));
    message.setChannelB(stream.readNBitsToUint64Be(12));
    message.setMode(stream.readNBitsToUint64Be(4));
    message.setLowPower(stream.readNBitsToUint64Be(1));
    message.setNorthEastLongitude(readSigned(stream, 18));
    message.setNorthEastLatitude(readSigned(stream, 17));
    message.setSouthWestLongitude(readSigned(stream, 18));
    message.setSouthWestLatitude(readSigned(stream, 17));
    if (stream.readNBitsToUint64Be(1) != 0)
        throw cRuntimeError("Unexpected AIS payload variant");
    stream.readNBitsToUint64Be(28);
}

void writeBody(MemoryOutputStream& stream, const AisAddressedChannelManagement& message)
{
    stream.writeBitRepeatedly(false, 2);
    writeUnsigned(stream, message.getChannelA(), 12);
    writeUnsigned(stream, message.getChannelB(), 12);
    writeUnsigned(stream, message.getMode(), 4);
    writeUnsigned(stream, message.getLowPower(), 1);
    writeUnsigned(stream, message.getDestination1(), 30);
    stream.writeBitRepeatedly(false, 5);
    writeUnsigned(stream, message.getDestination2(), 30);
    stream.writeBitRepeatedly(false, 5);
    writeUnsigned(stream, 1, 1);
    stream.writeBitRepeatedly(false, 28);
}

void readBody(MemoryInputStream& stream, AisAddressedChannelManagement& message)
{
    stream.readNBitsToUint64Be(2);
    message.setChannelA(stream.readNBitsToUint64Be(12));
    message.setChannelB(stream.readNBitsToUint64Be(12));
    message.setMode(stream.readNBitsToUint64Be(4));
    message.setLowPower(stream.readNBitsToUint64Be(1));
    message.setDestination1(stream.readNBitsToUint64Be(30));
    stream.readNBitsToUint64Be(5);
    message.setDestination2(stream.readNBitsToUint64Be(30));
    stream.readNBitsToUint64Be(5);
    if (stream.readNBitsToUint64Be(1) != 1)
        throw cRuntimeError("Unexpected AIS payload variant");
    stream.readNBitsToUint64Be(28);
}

void writeBody(MemoryOutputStream& stream, const AisGroupAssignment& message)
{
    stream.writeBitRepeatedly(false, 2);
    writeSigned(stream, message.getNorthEastLongitude(), 18);
    writeSigned(stream, message.getNorthEastLatitude(), 17);
    writeSigned(stream, message.getSouthWestLongitude(), 18);
    writeSigned(stream, message.getSouthWestLatitude(), 17);
    writeUnsigned(stream, message.getStationType(), 4);
    writeUnsigned(stream, message.getShipType(), 8);
    stream.writeBitRepeatedly(false, 22);
    writeUnsigned(stream, message.getMode(), 2);
    writeUnsigned(stream, message.getReportingInterval(), 4);
    writeUnsigned(stream, message.getQuietTime(), 4);
    stream.writeBitRepeatedly(false, 6);
}

void readBody(MemoryInputStream& stream, AisGroupAssignment& message)
{
    stream.readNBitsToUint64Be(2);
    message.setNorthEastLongitude(readSigned(stream, 18));
    message.setNorthEastLatitude(readSigned(stream, 17));
    message.setSouthWestLongitude(readSigned(stream, 18));
    message.setSouthWestLatitude(readSigned(stream, 17));
    message.setStationType(stream.readNBitsToUint64Be(4));
    message.setShipType(stream.readNBitsToUint64Be(8));
    stream.readNBitsToUint64Be(22);
    message.setMode(stream.readNBitsToUint64Be(2));
    message.setReportingInterval(stream.readNBitsToUint64Be(4));
    message.setQuietTime(stream.readNBitsToUint64Be(4));
    stream.readNBitsToUint64Be(6);
}

void writeBody(MemoryOutputStream& stream, const AisStaticDataReportA& message)
{
    writeUnsigned(stream, 0, 2);
    writeText(stream, message.getVesselName(), 20);
}

void readBody(MemoryInputStream& stream, AisStaticDataReportA& message)
{
    if (stream.readNBitsToUint64Be(2) != 0)
        throw cRuntimeError("Unexpected AIS payload variant");
    message.setVesselName(readText(stream, 20).c_str());
}

void writeBody(MemoryOutputStream& stream, const AisStaticDataReportB& message)
{
    writeUnsigned(stream, 1, 2);
    writeUnsigned(stream, message.getShipType(), 8);
    writeUnsigned(stream, message.getManufacturerId(), 42);
    writeText(stream, message.getCallSign(), 7);
    writeUnsigned(stream, message.getDimensions(), 30);
    writeUnsigned(stream, message.getPositionFixingDevice(), 4);
    writeUnsigned(stream, message.getVdesCapabilities(), 2);
}

void readBody(MemoryInputStream& stream, AisStaticDataReportB& message)
{
    if (stream.readNBitsToUint64Be(2) != 1)
        throw cRuntimeError("Unexpected AIS payload variant");
    message.setShipType(stream.readNBitsToUint64Be(8));
    message.setManufacturerId(stream.readNBitsToUint64Be(42));
    message.setCallSign(readText(stream, 7).c_str());
    message.setDimensions(stream.readNBitsToUint64Be(30));
    message.setPositionFixingDevice(stream.readNBitsToUint64Be(4));
    message.setVdesCapabilities(stream.readNBitsToUint64Be(2));
}

template<typename T>
Ptr<Chunk> readMessage(MemoryInputStream& stream, int expectedId, int expectedLength)
{
    const auto length = stream.getRemainingLength();
    if (expectedLength != 0 && length != b(expectedLength))
        throw cRuntimeError("Invalid AIS payload length");
    auto message = makeShared<T>();
    const auto id = stream.readNBitsToUint64Be(6);
    if (expectedId == 1 ? id < 1 || id > 3 : id != expectedId)
        throw cRuntimeError("Unexpected AIS message identifier");
    message->setMessageId(id);
    message->setRepeatIndicator(stream.readNBitsToUint64Be(2));
    message->setMmsi(stream.readNBitsToUint64Be(30));
    readBody(stream, *message);
    if (stream.isReadBeyondEnd() || stream.getRemainingLength() != b(0))
        throw cRuntimeError("Invalid AIS payload length");
    return message;
}

} // namespace

void AisMessageSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    const auto& message = *staticPtrCast<const AisMessage>(chunk);
    const auto id = message.getMessageId();
    writeUnsigned(stream, id, 6);
    writeUnsigned(stream, message.getRepeatIndicator(), 2);
    writeUnsigned(stream, message.getMmsi(), 30);
    if (const auto *typed = dynamic_cast<const AisClassAPositionReport *>(&message)) {
        if (id < 1 || id > 3 || message.getChunkLength() != b(168))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisBaseStationReport *>(&message)) {
        if (id != 4 || message.getChunkLength() != b(168))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisStaticVoyageReport *>(&message)) {
        if (id != 5 || message.getChunkLength() != b(424))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisBinaryBroadcast *>(&message)) {
        if (id != 8)
            throw cRuntimeError("Invalid AIS payload type");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisAssignment *>(&message)) {
        if (id != 16)
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisClassBPositionReport *>(&message)) {
        if (id != 18 || message.getChunkLength() != b(168))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisDataLinkManagement *>(&message)) {
        if (id != 20)
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisRegionalChannelManagement *>(&message)) {
        if (id != 22 || message.getChunkLength() != b(168))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisAddressedChannelManagement *>(&message)) {
        if (id != 22 || message.getChunkLength() != b(168))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisGroupAssignment *>(&message)) {
        if (id != 23 || message.getChunkLength() != b(160))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisStaticDataReportA *>(&message)) {
        if (id != 24 || message.getChunkLength() != b(160))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    if (const auto *typed = dynamic_cast<const AisStaticDataReportB *>(&message)) {
        if (id != 24 || message.getChunkLength() != b(168))
            throw cRuntimeError("Invalid AIS payload type or length");
        writeBody(stream, *typed);
        return;
    }
    throw cRuntimeError("Unsupported AIS payload type");
}

const Ptr<Chunk> AisMessageSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const
{
    if (typeInfo == typeid(AisClassAPositionReport))
        return readMessage<AisClassAPositionReport>(stream, 1, 168);
    if (typeInfo == typeid(AisBaseStationReport))
        return readMessage<AisBaseStationReport>(stream, 4, 168);
    if (typeInfo == typeid(AisStaticVoyageReport))
        return readMessage<AisStaticVoyageReport>(stream, 5, 424);
    if (typeInfo == typeid(AisBinaryBroadcast))
        return readMessage<AisBinaryBroadcast>(stream, 8, 0);
    if (typeInfo == typeid(AisAssignment))
        return readMessage<AisAssignment>(stream, 16, 0);
    if (typeInfo == typeid(AisClassBPositionReport))
        return readMessage<AisClassBPositionReport>(stream, 18, 168);
    if (typeInfo == typeid(AisDataLinkManagement))
        return readMessage<AisDataLinkManagement>(stream, 20, 0);
    if (typeInfo == typeid(AisRegionalChannelManagement))
        return readMessage<AisRegionalChannelManagement>(stream, 22, 168);
    if (typeInfo == typeid(AisAddressedChannelManagement))
        return readMessage<AisAddressedChannelManagement>(stream, 22, 168);
    if (typeInfo == typeid(AisGroupAssignment))
        return readMessage<AisGroupAssignment>(stream, 23, 160);
    if (typeInfo == typeid(AisStaticDataReportA))
        return readMessage<AisStaticDataReportA>(stream, 24, 160);
    if (typeInfo == typeid(AisStaticDataReportB))
        return readMessage<AisStaticDataReportB>(stream, 24, 168);
    throw cRuntimeError("Unsupported AIS payload type");
}

Ptr<const AisMessage> decodeAisPayload(const Packet& packet)
{
    if (packet.getDataLength() < b(40) || packet.getDataLength().get<b>() % 8 != 0)
        return nullptr;
    auto bytes = packet.peekDataAsBytes();
    MemoryInputStream stream(bytes->getBytes());
    const auto id = stream.readNBitsToUint64Be(6);
    try {
        switch (id) {
            case 2:
            case 3:
            case 1: return packet.peekAtFront<AisClassAPositionReport>();
            case 4: return packet.peekAtFront<AisBaseStationReport>();
            case 5: return packet.peekAtFront<AisStaticVoyageReport>();
            case 8: return packet.peekAtFront<AisBinaryBroadcast>();
            case 16: return packet.peekAtFront<AisAssignment>();
            case 18: return packet.peekAtFront<AisClassBPositionReport>();
            case 20: return packet.peekAtFront<AisDataLinkManagement>();
            case 23: return packet.peekAtFront<AisGroupAssignment>();
            case 22: {
                if (packet.getDataLength() != b(168))
                    return nullptr;
                MemoryInputStream variant(bytes->getBytes(), b(168), b(139));
                if (variant.readBit())
                    return packet.peekAtFront<AisAddressedChannelManagement>();
                return packet.peekAtFront<AisRegionalChannelManagement>();
            }
            case 24: {
                MemoryInputStream variant(bytes->getBytes(), packet.getDataLength(), b(38));
                const auto part = variant.readNBitsToUint64Be(2);
                if (part == 0 && packet.getDataLength() == b(160))
                    return packet.peekAtFront<AisStaticDataReportA>();
                if (part == 1 && packet.getDataLength() == b(168))
                    return packet.peekAtFront<AisStaticDataReportB>();
                return nullptr;
            }
            default: return nullptr;
        }
    }
    catch (const cRuntimeError&) {
        return nullptr;
    }
}

} // namespace inet::ais
