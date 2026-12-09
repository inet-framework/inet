// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/common/packet/dissector/ProtocolDissector.h"
#include "inet/common/packet/dissector/ProtocolDissectorRegistry.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"

namespace inet::vdes::ter {

class VdeTerProtocolDissector : public ProtocolDissector
{
  public:
    virtual void dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const override
    {
        callback.startProtocolDataUnit(protocol);
        if (decodeVdeTerFrames(*packet).empty())
            callback.markIncorrect();
        if (packet->getDataLength() != b(0))
            callback.visitChunk(packet->popAtFront(packet->getDataLength()), protocol);
        callback.endProtocolDataUnit(protocol);
    }
};

Register_Protocol_Dissector(&vdeTerProtocol, VdeTerProtocolDissector);

} // namespace inet::vdes::ter
