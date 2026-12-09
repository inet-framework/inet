// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.packet.Message;
import inet.linklayer.vdes.asm.AsmDeliveryMessage;

namespace inet::vdes::asm_;

enum AsmServiceOperation
{
    ASM_BIND = 0;
    ASM_CLOSE = 1;
    ASM_BROADCAST = 2;
}

enum AsmServiceResult
{
    ASM_SUCCESS = 0;
    ASM_INVALID_DATA = 1;
    ASM_FRAME_TOO_LONG = 2;
    ASM_EXPIRED = 3;
    ASM_INTERRUPTED = 4;
    ASM_ALREADY_BOUND = 5;
    ASM_NOT_BOUND = 6;
    ASM_NO_ACK = 7;
}

class AsmServiceRequest extends Request
{
    AsmServiceOperation operation = ASM_BIND;
    uint64_t requestId;
    uint8_t priority;
    uint8_t messageId = 2;
    uint8_t encapsulatedMessageId = 8;
    bool requireDesignatedAccess;
    bool coded;
    bool recurring;
    bool repeatScheduledBroadcast;
    uint32_t destinationId;
    AsmGeographicArea geographicArea;
    uint16_t applicationId;
    uint8_t applicationData[];
    simtime_t expiry;
}

class AsmServiceIndication extends Indication
{
    AsmServiceOperation operation = ASM_BIND;
    AsmServiceResult result = ASM_SUCCESS;
    uint64_t requestId;
}
