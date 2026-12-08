// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

cplusplus {{
#include "inet/linklayer/ais/AisVhfFrame.h"
}}

namespace inet::ais;

struct AisAssignedSlots
{
    uint32_t destination;
    uint32_t offset;
    uint32_t increment;
}

struct AisReservation
{
    uint32_t offset;
    uint32_t slotCount;
    uint32_t timeoutMinutes;
    uint32_t increment;
}

class AisMessage extends FieldsChunk
{
    uint32_t messageId;
    uint32_t repeatIndicator;
    uint32_t mmsi;
}

class AisVhfFrame extends BitsChunk
{
    @existingClass;
    @descriptor(readonly);
    ChunkTemporarySharedPtr *decodedMessage @packetData @label("decoded AIS message");
}

class AisClassAPositionReport extends AisMessage
{
    chunkLength = b(168);
    messageId = 1;
    uint32_t navigationStatus = 15;
    int32_t rateOfTurn = -128;
    uint32_t speedOverGround = 1023;
    bool positionAccuracy = false;
    int32_t longitude = 108600000;
    int32_t latitude = 54600000;
    uint32_t courseOverGround = 3600;
    uint32_t trueHeading = 511;
    uint32_t utcSecond = 60;
    uint32_t maneuver = 0;
    bool lowPower = false;
    bool raim = false;
    uint32_t communicationState = 0;
}

class AisBaseStationReport extends AisMessage
{
    chunkLength = b(168);
    messageId = 4;
    uint32_t utcYear = 0;
    uint32_t utcMonth = 0;
    uint32_t utcDay = 0;
    uint32_t utcHour = 24;
    uint32_t utcMinute = 60;
    uint32_t utcSecond = 60;
    bool positionAccuracy = false;
    int32_t longitude = 108600000;
    int32_t latitude = 54600000;
    uint32_t positionFixingDevice = 0;
    bool satelliteTransmissionControl = false;
    bool raim = false;
    uint32_t communicationState = 0;
}

class AisStaticVoyageReport extends AisMessage
{
    chunkLength = b(424);
    messageId = 5;
    uint32_t aisVersion = 3;
    uint32_t imoNumber = 0;
    string callSign = "";
    string vesselName = "";
    uint32_t shipType = 0;
    uint32_t dimensions = 0;
    uint32_t positionFixingDevice = 0;
    uint32_t estimatedTimeOfArrival = 1596;
    uint32_t draught = 0;
    string destination = "";
    bool dteUnavailable = true;
}

class AisBinaryBroadcast extends AisMessage
{
    chunkLength = b(56);
    messageId = 8;
    uint32_t dac;
    uint32_t fi;
    uint8_t applicationData[];
}

class AisAssignment extends AisMessage
{
    chunkLength = b(96);
    messageId = 16;
    AisAssignedSlots assignments[];
}

class AisClassBPositionReport extends AisMessage
{
    chunkLength = b(168);
    messageId = 18;
    uint32_t speedOverGround = 1023;
    bool positionAccuracy = false;
    int32_t longitude = 108600000;
    int32_t latitude = 54600000;
    uint32_t courseOverGround = 3600;
    uint32_t trueHeading = 511;
    uint32_t utcSecond = 60;
    bool lowPower = false;
    bool carrierSense = false;
    bool display = false;
    bool dsc = false;
    bool wholeMarineBand = false;
    bool channelManagement = true;
    bool assigned = false;
    bool raim = false;
    bool itdma = false;
    uint32_t communicationState = 0;
}

class AisDataLinkManagement extends AisMessage
{
    chunkLength = b(72);
    messageId = 20;
    AisReservation reservations[];
}

class AisRegionalChannelManagement extends AisMessage
{
    chunkLength = b(168);
    messageId = 22;
    uint32_t channelA = 2087;
    uint32_t channelB = 2088;
    uint32_t mode = 0;
    bool lowPower = false;
    int32_t northEastLongitude = 108600;
    int32_t northEastLatitude = 54600;
    int32_t southWestLongitude = 108600;
    int32_t southWestLatitude = 54600;
}

class AisAddressedChannelManagement extends AisMessage
{
    chunkLength = b(168);
    messageId = 22;
    uint32_t channelA = 2087;
    uint32_t channelB = 2088;
    uint32_t mode = 0;
    bool lowPower = false;
    uint32_t destination1 = 0;
    uint32_t destination2 = 0;
}

class AisGroupAssignment extends AisMessage
{
    chunkLength = b(160);
    messageId = 23;
    int32_t northEastLongitude = 108600;
    int32_t northEastLatitude = 54600;
    int32_t southWestLongitude = 108600;
    int32_t southWestLatitude = 54600;
    uint32_t stationType = 0;
    uint32_t shipType = 0;
    uint32_t mode = 0;
    uint32_t reportingInterval = 0;
    uint32_t quietTime = 0;
}

class AisStaticDataReportA extends AisMessage
{
    chunkLength = b(160);
    messageId = 24;
    string vesselName = "";
}

class AisStaticDataReportB extends AisMessage
{
    chunkLength = b(168);
    messageId = 24;
    uint32_t shipType = 0;
    uint64_t manufacturerId = 0;
    string callSign = "";
    uint32_t dimensions = 0;
    uint32_t positionFixingDevice = 0;
    uint32_t vdesCapabilities = 0;
}
