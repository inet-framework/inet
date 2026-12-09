// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.linklayer.vdes.ter.VdeTerMessage;

namespace inet::vdes::ter;

class VdeTerDataFragment extends VdeTerMessage
{
    chunkLength = B(15);
    messageType = 74;
    uint32_t destinationId;
    uint8_t fragmentCount;
    uint8_t framePosition;
    uint8_t fragmentNumber;
    bool continueResource;
    uint8_t payload[];
}

class VdeTerSegmentData extends FieldsChunk
{
    uint32_t sourceId;
    uint32_t destinationId;
    uint16_t transactionSequence;
    uint8_t payload[];
}
