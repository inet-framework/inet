// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet::vdes::asm_;

class AsmBroadcastMessage extends FieldsChunk
{
    chunkLength = b(72);
    uint8_t messageId = 2;
    uint8_t repeatIndicator;
    uint8_t sessionId;
    uint32_t sourceId;
    uint16_t applicationId;
    bool payloadBits[];
}

struct AsmFatdmaBlock
{
    uint8_t channel = 3;
    uint16_t offset;
    uint8_t span;
    uint8_t timeout;
    uint8_t increment;
}

class AsmFatdmaMessage extends FieldsChunk
{
    chunkLength = b(256);
    uint8_t repeatIndicator;
    uint8_t sessionId;
    uint32_t sourceId;
    AsmFatdmaBlock blocks[8];
}
