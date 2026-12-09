// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMDELIVERYMESSAGESERIALIZER_H
#define __INET_ASMDELIVERYMESSAGESERIALIZER_H

#include "inet/common/packet/serializer/FieldsChunkSerializer.h"
#include "inet/linklayer/vdes/asm/AsmDeliveryMessage_m.h"

namespace inet::vdes::asm_ {

class INET_API AsmDeliveryMessageSerializer : public FieldsChunkSerializer
{
  public:
    static constexpr int INDIVIDUAL_HEADER_BITS = 88;
    static constexpr int GEOGRAPHIC_HEADER_BITS = 128;
    static constexpr int ACKNOWLEDGMENT_BITS = 103;

    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

INET_API bool isAsmGeographicAreaValid(const AsmGeographicArea& area);

} // namespace inet::vdes::asm_

#endif
