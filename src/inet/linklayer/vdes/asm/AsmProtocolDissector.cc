// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmProtocolDissector.h"

#include "inet/common/packet/dissector/ProtocolDissectorRegistry.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"

namespace inet::vdes::asm_ {

Register_Protocol_Dissector(&asmProtocol, AsmProtocolDissector);

void AsmProtocolDissector::dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const
{
    callback.startProtocolDataUnit(protocol);
    if (!decodeAsmFrame(*packet) && !decodeAsmFatdmaFrame(*packet) &&
        !decodeAsmMitdmaFrame(*packet) && !decodeAsmDeliveryFrame(*packet))
        callback.markIncorrect();
    if (packet->getDataLength() != b(0))
        callback.visitChunk(packet->popAtFront(packet->getDataLength()), protocol);
    callback.endProtocolDataUnit(protocol);
}

} // namespace inet::vdes::asm_
