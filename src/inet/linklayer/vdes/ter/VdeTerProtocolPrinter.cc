// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/common/packet/printer/ProtocolPrinter.h"
#include "inet/common/packet/printer/ProtocolPrinterRegistry.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"

namespace inet::vdes::ter {

class VdeTerProtocolPrinter : public ProtocolPrinter
{
  public:
    virtual void print(const Ptr<const Chunk>& chunk, const Protocol *, const cMessagePrinter::Options *, Context& context) const override
    {
        const Packet frame("VDE-TER frame", chunk);
        if (const auto message = decodeVdeTerFrame(frame)) {
            context.typeColumn << (message->getMessageType() == 20 ? "TBB start" : "Unacknowledged short data");
            context.infoColumn << "Source " << message->getSourceId();
        }
        else
            context.infoColumn << "Invalid VDE-TER frame";
    }
};

Register_Protocol_Printer(&vdeTerProtocol, VdeTerProtocolPrinter);

} // namespace inet::vdes::ter
