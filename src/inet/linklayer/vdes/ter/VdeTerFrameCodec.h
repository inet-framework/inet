// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERFRAMECODEC_H
#define __INET_VDETERFRAMECODEC_H

#include "inet/common/Protocol.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/ter/VdeTerMessage_m.h"

namespace inet::vdes::ter {

extern INET_API const Protocol vdeTerProtocol;

INET_API Ptr<BytesChunk> encodeVdeTerFrame(uint8_t linkId, const Ptr<const VdeTerMessage>& message);
INET_API Ptr<const VdeTerMessage> decodeVdeTerFrame(const Packet& packet);
INET_API Ptr<BytesChunk> encodeVdeTerFrames(uint8_t linkId, const std::vector<Ptr<const VdeTerMessage>>& messages);
INET_API std::vector<Ptr<const VdeTerMessage>> decodeVdeTerFrames(const Packet& packet);

} // namespace inet::vdes::ter

#endif
