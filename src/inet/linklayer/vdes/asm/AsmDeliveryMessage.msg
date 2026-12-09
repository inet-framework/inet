// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet::vdes::asm_;

struct AsmGeographicArea
{
    int32_t east;
    int32_t north;
    int32_t west;
    int32_t south;
}

class AsmDeliveryMessage extends FieldsChunk
{
    uint8_t messageId;
    bool retransmit;
    uint8_t repeatIndicator;
    uint8_t sessionId;
    uint32_t sourceId;
}

class AsmIndividualMessage extends AsmDeliveryMessage
{
    messageId = 4;
    uint32_t destinationId;
    uint16_t applicationId;
    bool payloadBits[];
}

class AsmAcknowledgment extends AsmDeliveryMessage
{
    messageId = 5;
    chunkLength = b(103);
    uint32_t destinationId;
    uint16_t nackMask;
    uint8_t signalQuality;
}

class AsmGeographicMessage extends AsmDeliveryMessage
{
    messageId = 6;
    AsmGeographicArea area;
    uint16_t applicationId;
    bool payloadBits[];
}
