// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisProtocolDissector.h"

#include "inet/common/packet/dissector/ProtocolDissectorRegistry.h"
#include "inet/linklayer/ais/AisMessageSerializer.h"

namespace inet::ais {

Register_Protocol_Dissector(&aisProtocol, AisProtocolDissector);

void AisProtocolDissector::dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const
{
    const auto message = decodeAisPayload(*packet);
    callback.startProtocolDataUnit(protocol);
    if (message) {
        packet->popAtFront(message->getChunkLength());
        callback.visitChunk(message, protocol);
    }
    else {
        callback.markIncorrect();
        if (packet->getDataLength() != b(0))
            callback.visitChunk(packet->popAtFront(packet->getDataLength()), protocol);
    }
    callback.endProtocolDataUnit(protocol);
}

} // namespace inet::ais
