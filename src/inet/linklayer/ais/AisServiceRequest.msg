// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.packet.Message;

namespace inet::ais;

enum AisServiceOperation
{
    AIS_BIND = 0;
    AIS_CLOSE = 1;
    AIS_BROADCAST = 2;
}

enum AisServiceResult
{
    AIS_SUCCESS = 0;
    AIS_UNSUPPORTED = 1;
    AIS_NOT_READY = 2;
    AIS_INVALID_DATA = 3;
    AIS_FRAME_TOO_LONG = 4;
    AIS_ALLOWANCE_EXHAUSTED = 5;
    AIS_EXPIRED = 6;
    AIS_NO_ACCESS = 7;
    AIS_INTERRUPTED = 8;
    AIS_ALREADY_BOUND = 9;
}

class AisServiceRequest extends Request
{
    AisServiceOperation operation = AIS_BIND;
    uint64_t requestId;
    uint32_t dac;
    uint32_t fi;
    uint8_t applicationData[];
}

class AisServiceIndication extends Indication
{
    AisServiceOperation operation = AIS_BIND;
    AisServiceResult result = AIS_SUCCESS;
    uint64_t requestId;
}
