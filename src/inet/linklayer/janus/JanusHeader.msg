// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet::janus;

class JanusHeader extends FieldsChunk
{
    chunkLength = b(64);
    uint8_t version @bit(4) = 3;
    bool mobilityFlag = false;
    bool scheduleFlag = false;
    bool txRxFlag = true;
    bool forwardingFlag = false;
    uint8_t classUserId = 0;
    uint8_t applicationType @bit(6) = 0;
    uint64_t applicationData @bit(34) = 0;
    uint8_t crc = 0;
}
