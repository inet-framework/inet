// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet::vdes::ter;

class VdeTerMessage extends FieldsChunk
{
    uint8_t messageType;
    uint32_t sourceId;
}

class VdeTerTbbStart extends VdeTerMessage
{
    chunkLength = B(12);
    messageType = 20;
    uint8_t controllerId;
    uint8_t serviceCapability = 2;
    uint16_t version;
    uint8_t fragmentCount = 1;
    uint8_t payload[];
}

class VdeTerTbbContinuation extends VdeTerMessage
{
    chunkLength = B(11);
    messageType = 21;
    uint8_t controllerId;
    uint16_t version;
    uint8_t fragmentNumber;
    uint8_t payload[];
}

class VdeTerShortData extends VdeTerMessage
{
    chunkLength = B(12);
    messageType = 93;
    uint32_t destinationId;
    uint8_t retransmissionNumber;
    uint8_t payload[];
}

class VdeTerAcknowledgment extends VdeTerMessage
{
    chunkLength = B(21);
    messageType = 13;
    uint32_t destinationId;
    uint16_t nackMask[3];
    uint8_t channelQuality;
    uint8_t adaptation;
    uint8_t powerSetting;
}

class VdeTerMacControl extends VdeTerMessage
{
    chunkLength = B(12);
    messageType = 0;
    uint16_t racInterval;
    uint8_t shortDataLimit;
    uint8_t systemStatus;
}
