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
