// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATFRAMECODEC_H
#define __INET_VDESATFRAMECODEC_H

#include "inet/common/Protocol.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/sat/VdeSatMessage_m.h"

namespace inet::vdes::sat {

extern INET_API const Protocol vdeSatProtocol;

INET_API Ptr<BytesChunk> encodeVdeSatFrame(uint8_t linkId, const Ptr<const VdeSatMessage>& message);
INET_API Ptr<const VdeSatMessage> decodeVdeSatFrame(uint8_t linkId, const Packet& packet);

} // namespace inet::vdes::sat

#endif
