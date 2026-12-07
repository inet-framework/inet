// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisProtocolDissector.h"

#include "inet/common/packet/dissector/ProtocolDissectorRegistry.h"
#include "inet/linklayer/ais/AisFrameCodec.h"

namespace inet::ais {

Register_Protocol_Dissector(&aisProtocol, AisProtocolDissector);
Register_Protocol_Dissector(&aisFrameProtocol, AisProtocolDissector);

void AisProtocolDissector::dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const
{
    if (protocol == &aisFrameProtocol) {
        callback.startProtocolDataUnit(protocol);
        auto frame = packet->peekData(Chunk::PF_ALLOW_ALL & ~Chunk::PF_ALLOW_NULLPTR);
        const auto bits = dynamicPtrCast<const BitsChunk>(frame);
        if (bits && bits->isComplete() && bits->isCorrect() && bits->isProperlyRepresented() && decodeAisFrame(*packet))
            frame = makeShared<AisVhfFrame>(*bits);
        else {
            callback.markIncorrect();
            if (frame->isCorrect()) {
                auto corrupted = makeExclusivelyOwnedMutableChunk(frame);
                corrupted->markIncorrect();
                corrupted->markImmutable();
                frame = corrupted;
            }
        }
        packet->setFrontOffset(packet->getBackOffset());
        callback.visitChunk(frame, protocol);
        callback.endProtocolDataUnit(protocol);
        return;
    }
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
