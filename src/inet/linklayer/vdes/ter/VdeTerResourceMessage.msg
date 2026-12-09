// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.linklayer.vdes.ter.VdeTerMessage;

namespace inet::vdes::ter;

class VdeTerResourceRequest extends VdeTerMessage
{
    chunkLength = B(24);
    messageType = 90;
    uint32_t originalSourceId;
    uint32_t destinationId;
    uint32_t originalDestinationId;
}

class VdeTerResourceAllocation extends VdeTerMessage
{
    chunkLength = B(17);
    messageType = 4;
    uint32_t destinationId;
    uint8_t transmitChannel;
    uint8_t receiveChannel;
    uint8_t linkId = 17;
    uint8_t frameDelay = 1;
    uint8_t channelQuality;
}
