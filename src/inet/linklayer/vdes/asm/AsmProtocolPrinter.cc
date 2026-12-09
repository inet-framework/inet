// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmProtocolPrinter.h"

#include "inet/common/packet/printer/ProtocolPrinterRegistry.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"

namespace inet::vdes::asm_ {

Register_Protocol_Printer(&asmProtocol, AsmProtocolPrinter);

void AsmProtocolPrinter::print(const Ptr<const Chunk>& chunk, const Protocol *, const cMessagePrinter::Options *, Context& context) const
{
    const Packet frame("ASM frame", chunk);
    if (const auto message = decodeAsmFrame(frame)) {
        context.typeColumn << (message->getMessageId() == 0 ? "Encapsulated AIS" : "Broadcast");
        context.infoColumn << "Source " << message->getSourceId() << ", session " << static_cast<unsigned>(message->getSessionId());
    }
    else if (const auto message = decodeAsmFatdmaFrame(frame)) {
        context.typeColumn << "FATDMA management";
        context.infoColumn << "Source " << message->getSourceId() << ", session " << static_cast<unsigned>(message->getSessionId());
    }
    else if (const auto message = decodeAsmMitdmaFrame(frame)) {
        context.typeColumn << (message->getMessageId() == 3 ? "Scheduled addressed" : "Scheduled broadcast");
        context.infoColumn << "Source " << message->getSourceId() << ", session " << static_cast<unsigned>(message->getSessionId())
                           << ", block " << static_cast<unsigned>(message->getBlockId());
    }
    else if (const auto message = decodeAsmDeliveryFrame(frame)) {
        static const char *names[] = {"Individual addressed", "Acknowledgment", "Geographical multicast"};
        context.typeColumn << names[message->getMessageId() - 4];
        context.infoColumn << "Source " << message->getSourceId() << ", session " << static_cast<unsigned>(message->getSessionId());
    }
    else
        context.infoColumn << "Invalid ASM frame";
}

} // namespace inet::vdes::asm_
