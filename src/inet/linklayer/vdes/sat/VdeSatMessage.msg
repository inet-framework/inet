// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet::vdes::sat;

class VdeSatMessage extends FieldsChunk
{
    uint8_t messageType;
}

class VdeSatSbbStart extends VdeSatMessage
{
    chunkLength = B(26);
    messageType = 1;
    uint8_t satelliteId;
    uint8_t primaryNetworkId;
    uint8_t roamingNetworkId;
    uint16_t version;
    uint32_t startSeconds;
    uint16_t lifetimeMinutes;
    uint16_t backupFrequency;
    uint16_t maximumUplinkKilobytes;
    uint16_t totalBytes;
    uint8_t certificate[6];
}

class VdeSatShortUplink extends VdeSatMessage
{
    chunkLength = B(10);
    messageType = 23;
    uint32_t sourceId;
    uint32_t destinationId;
    uint8_t data;
}

class VdeSatSbbChannels extends VdeSatMessage
{
    chunkLength = B(35);
    uint8_t fields[34];
}

class VdeSatSbbSignature extends VdeSatMessage
{
    chunkLength = B(33);
    uint8_t signature[32];
}

class VdeSatMacControl extends VdeSatMessage
{
    messageType = 10;
    chunkLength = B(14);
    uint8_t satelliteId;
    uint8_t primaryNetworkId;
    uint8_t roamingNetworkId;
    uint8_t accessClass;
    uint8_t selectionInterval = 12;
    uint8_t racLimit = 3;
    uint8_t networkStatus;
    uint8_t fragmentRetries = 3;
    uint16_t version;
    uint8_t additionalRacModes;
}

class VdeSatPage extends VdeSatMessage
{
    messageType = 11;
    chunkLength = B(35);
    uint32_t ships[8];
}

class VdeSatPageResponse extends VdeSatMessage
{
    messageType = 21;
    chunkLength = B(7);
    uint32_t shipId;
    uint8_t capabilities = 0x20;
    uint8_t downlinkCqi;
}

class VdeSatShortDownlink extends VdeSatMessage
{
    messageType = 16;
    chunkLength = B(12);
    uint8_t satelliteId;
    uint32_t sourceId;
    uint32_t shipId;
    uint8_t payload[];
}

class VdeSatShortAck extends VdeSatMessage
{
    uint8_t satelliteId;
    uint32_t ships[6];
    bool nack[6];
}

// Local application indication. These fields are extracted from logical messages.
class VdeSatShortDelivery extends FieldsChunk
{
    uint32_t sourceId;
    uint32_t destinationId;
    uint8_t satelliteId;
    uint8_t payload[];
}

class VdeSatResourceRequest extends VdeSatMessage
{
    messageType = 20;
    chunkLength = B(10);
    uint32_t shipId;
    uint8_t satelliteId;
    uint8_t priority;
    uint8_t sizeBin;
    uint8_t capabilities = 0x20;
    uint8_t downlinkCqi;
}

class VdeSatAllocation extends VdeSatMessage
{
    messageType = 12;
    chunkLength = B(35);
    uint32_t ships[4];
    uint8_t channels[4];
    uint8_t linkIds[4];
    uint8_t sessions[4];
    uint8_t uplinkCqi[4];
}

class VdeSatUplinkAck extends VdeSatMessage
{
    messageType = 13;
    chunkLength = B(35);
    uint8_t satelliteId;
    uint32_t shipId;
    uint8_t sessionId;
    uint8_t renewal;
    uint8_t uplinkCqi;
    uint8_t linkControl;
    uint8_t loss[25];
}

class VdeSatDownlinkAck extends VdeSatMessage
{
    messageType = 29;
    chunkLength = B(10);
    uint8_t satelliteId;
    uint32_t shipId;
    uint8_t downlinkCqi;
    uint8_t loss[3];
}

class VdeSatFragment extends VdeSatMessage
{
    chunkLength = B(15);
    uint32_t sourceId;
    uint8_t satelliteId;
    uint8_t sessionId;
    uint32_t destinationId;
    uint16_t index;
    uint8_t payload[];
}
