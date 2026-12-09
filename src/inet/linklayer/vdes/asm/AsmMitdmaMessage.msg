// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet::vdes::asm_;

struct AsmMitdmaReservation
{
    uint8_t increment;
    uint8_t slots;
}

class AsmMitdmaMessage extends FieldsChunk
{
    uint8_t messageId = 1;
    bool retransmit;
    uint8_t repeatIndicator;
    uint8_t sessionId;
    uint32_t sourceId;
    uint32_t destinationId;
    uint8_t blockCounter;
    uint8_t blockId;
    AsmMitdmaReservation reservations[3];
    bool applicationBits[];
}

class AsmScheduledBroadcastData extends FieldsChunk
{
    uint32_t sourceId;
    uint8_t sessionId;
    uint16_t applicationId;
    bool payloadBits[];
}

class AsmScheduledAddressedData extends AsmScheduledBroadcastData
{
    uint32_t destinationId;
    bool retransmit;
}
