// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisProtocolPrinter.h"

#include "inet/common/packet/printer/ProtocolPrinterRegistry.h"
#include "inet/linklayer/ais/AisFrameCodec.h"

namespace inet::ais {

Register_Protocol_Printer(&aisProtocol, AisProtocolPrinter);
Register_Protocol_Printer(&aisFrameProtocol, AisProtocolPrinter);

void AisProtocolPrinter::print(const Ptr<const Chunk>& chunk, const Protocol *protocol, const cMessagePrinter::Options *options, Context& context) const
{
    auto message = dynamicPtrCast<const AisMessage>(chunk);
    if (protocol == &aisFrameProtocol) {
        if (dynamicPtrCast<const BitsChunk>(chunk) && chunk->isComplete() && chunk->isCorrect() &&
            chunk->isProperlyRepresented()) {
            const Packet frame("AIS VHF frame", chunk);
            message = decodeAisFrame(frame);
        }
        if (!message) {
            context.infoColumn << "Invalid AIS VHF frame";
            return;
        }
    }
    if (message) {
        context.typeColumn << "Message " << message->getMessageId();
        context.infoColumn << "MMSI " << message->getMmsi();
    }
    else
        context.infoColumn << "Malformed AIS payload";
}

} // namespace inet::ais
