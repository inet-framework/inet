// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.packet.Message;

namespace inet::vdes::ter;

enum VdeServiceOperation
{
    VDE_BIND = 0;
    VDE_CLOSE = 1;
    VDE_SEND = 2;
}

enum VdeDeliveryMode
{
    VDE_SHORT_UNACKNOWLEDGED = 0;
    VDE_SHORT_ACKNOWLEDGED = 1;
    VDE_ALLOCATE_UPLINK = 2;
    VDE_ALLOCATED_SEGMENT = 3;
    VDE_SATELLITE_PAGE = 4;
}

enum VdeServiceResult
{
    VDE_SUCCESS = 0;
    VDE_INVALID_DATA = 1;
    VDE_FRAME_TOO_LONG = 2;
    VDE_EXPIRED = 3;
    VDE_INTERRUPTED = 4;
    VDE_ALREADY_BOUND = 5;
    VDE_NOT_BOUND = 6;
    VDE_NO_ACCESS = 7;
    VDE_NO_ACK = 8;
    VDE_NO_ALLOCATION = 9;
    VDE_UNSUPPORTED = 10;
}

class VdeServiceRequest extends Request
{
    VdeServiceOperation operation = VDE_BIND;
    VdeDeliveryMode mode = VDE_SHORT_UNACKNOWLEDGED;
    uint64_t requestId;
    uint32_t destinationId;
    uint32_t sourceId;
    uint8_t payload[];
    simtime_t expiry;
}

class VdeServiceIndication extends Indication
{
    VdeServiceOperation operation = VDE_BIND;
    VdeServiceResult result = VDE_SUCCESS;
    uint64_t requestId;
}
