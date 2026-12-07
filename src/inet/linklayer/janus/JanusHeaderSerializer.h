// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSHEADERSERIALIZER_H
#define __INET_JANUSHEADERSERIALIZER_H

#include "inet/common/Protocol.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/serializer/FieldsChunkSerializer.h"
#include "inet/linklayer/janus/JanusHeader_m.h"

namespace inet::janus {

extern INET_API const Protocol janusProtocol;
INET_API uint8_t computeJanusCrc(const JanusHeader& header);
INET_API Ptr<const JanusHeader> decodeJanusHeader(const Packet& packet);

class INET_API JanusHeaderSerializer : public FieldsChunkSerializer
{
  protected:
    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

} // namespace inet::janus

#endif
