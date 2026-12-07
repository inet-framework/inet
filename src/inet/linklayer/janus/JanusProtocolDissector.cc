// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/janus/JanusProtocolDissector.h"

#include "inet/common/packet/dissector/ProtocolDissectorRegistry.h"
#include "inet/linklayer/janus/JanusHeaderSerializer.h"

namespace inet::janus {

Register_Protocol_Dissector(&janusProtocol, JanusProtocolDissector);

void JanusProtocolDissector::dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const
{
    callback.startProtocolDataUnit(protocol);
    auto header = decodeJanusHeader(*packet);
    if (header != nullptr) {
        if (header->getCrc() != computeJanusCrc(*header))
            callback.markIncorrect();
        packet->popAtFront(header->getChunkLength());
        callback.visitChunk(header, protocol);
    }
    else {
        callback.markIncorrect();
        if (packet->getDataLength() != b(0))
            callback.visitChunk(packet->popAtFront(packet->getDataLength()), protocol);
    }
    callback.endProtocolDataUnit(protocol);
}

} // namespace inet::janus
