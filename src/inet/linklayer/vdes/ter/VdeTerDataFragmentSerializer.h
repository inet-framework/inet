// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERDATAFRAGMENTSERIALIZER_H
#define __INET_VDETERDATAFRAGMENTSERIALIZER_H

#include "inet/common/packet/serializer/FieldsChunkSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"

namespace inet::vdes::ter {

class INET_API VdeTerDataFragmentSerializer : public FieldsChunkSerializer
{
  public:
    static constexpr int HEADER_BYTES = 15;
    static constexpr int MAX_FRAME_FRAGMENTS = 14;

    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

} // namespace inet::vdes::ter

#endif
