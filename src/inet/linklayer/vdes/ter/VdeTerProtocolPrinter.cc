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
        const auto messages = decodeVdeTerFrames(frame);
        if (messages.empty()) {
            context.infoColumn << "Invalid VDE-TER frame";
            return;
        }
        bool first = true;
        for (const auto& message : messages) {
            if (!first) {
                context.typeColumn << " + ";
                context.infoColumn << ", ";
            }
            first = false;
            switch (message->getMessageType()) {
                case 0: context.typeColumn << "MAC control"; break;
                case 4: context.typeColumn << "Resource allocation"; break;
                case 13: context.typeColumn << "Acknowledgment"; break;
                case 20: context.typeColumn << "TBB start"; break;
                case 21: context.typeColumn << "TBB continuation"; break;
                case 22: context.typeColumn << "TBB end"; break;
                case 74: context.typeColumn << "First data fragment"; break;
                case 75: context.typeColumn << "Intermediate data fragment"; break;
                case 76: context.typeColumn << "Final data fragment"; break;
                case 90: context.typeColumn << "Resource request"; break;
                case 92: context.typeColumn << "Acknowledged short data"; break;
                case 93: context.typeColumn << "Unacknowledged short data"; break;
            }
            context.infoColumn << "Source " << message->getSourceId();
        }
    }
};

Register_Protocol_Printer(&vdeTerProtocol, VdeTerProtocolPrinter);

} // namespace inet::vdes::ter
