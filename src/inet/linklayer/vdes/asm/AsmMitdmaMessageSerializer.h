// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMMITDMAMESSAGESERIALIZER_H
#define __INET_ASMMITDMAMESSAGESERIALIZER_H

#include "inet/common/packet/serializer/FieldsChunkSerializer.h"
#include "inet/linklayer/vdes/asm/AsmMitdmaMessage_m.h"

namespace inet::vdes::asm_ {

class INET_API AsmMitdmaMessageSerializer : public FieldsChunkSerializer
{
  public:
    static constexpr int HEADER_BITS = 56;
    static constexpr int DESTINATION_BITS = 32;
    static constexpr int TRAILER_BITS = 40;
    static constexpr int MIN_GAP = 20;
    static constexpr int MAX_GAP = 255;
    static constexpr int MAX_BLOCKS = 15;
    static constexpr int MAX_PERIOD = 13500;

    static bool isValidState(const AsmMitdmaMessage& message);

    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

} // namespace inet::vdes::asm_

#endif
