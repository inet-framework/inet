// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/janus/JanusProtocolPrinter.h"

#include "inet/common/packet/printer/ProtocolPrinterRegistry.h"
#include "inet/linklayer/janus/JanusHeaderSerializer.h"

namespace inet::janus {

Register_Protocol_Printer(&janusProtocol, JanusProtocolPrinter);

void JanusProtocolPrinter::print(const Ptr<const Chunk>& chunk, const Protocol *, const cMessagePrinter::Options *, Context& context) const
{
    auto header = dynamicPtrCast<const JanusHeader>(chunk);
    if (header != nullptr) {
        context.typeColumn << "Baseline";
        context.infoColumn << "Version " << unsigned(header->getVersion())
                           << ", class " << unsigned(header->getClassUserId())
                           << ", application " << unsigned(header->getApplicationType());
    }
    else
        context.infoColumn << "Malformed JANUS baseline packet";
}

} // namespace inet::janus
