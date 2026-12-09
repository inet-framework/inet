// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMFRAMECODEC_H
#define __INET_ASMFRAMECODEC_H

#include "inet/common/Protocol.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/asm/AsmMessage_m.h"
#include "inet/linklayer/vdes/asm/AsmMitdmaMessage_m.h"

namespace inet::vdes::asm_ {

extern INET_API const Protocol asmProtocol;

// The first octet represents the decoded PHY Link ID. The remaining bytes are the information block.
INET_API Ptr<BytesChunk> encodeAsmFrame(const Ptr<const AsmBroadcastMessage>& message);
INET_API Ptr<const AsmBroadcastMessage> decodeAsmFrame(const Packet& packet);
INET_API Ptr<BytesChunk> encodeAsmFatdmaFrame(const Ptr<const AsmFatdmaMessage>& message);
INET_API Ptr<const AsmFatdmaMessage> decodeAsmFatdmaFrame(const Packet& packet);
INET_API int getAsmMitdmaCapacity(uint8_t linkId);
INET_API Ptr<BytesChunk> encodeAsmMitdmaFrame(uint8_t linkId, const Ptr<const AsmMitdmaMessage>& message);
INET_API Ptr<const AsmMitdmaMessage> decodeAsmMitdmaFrame(const Packet& packet);

} // namespace inet::vdes::asm_

#endif
