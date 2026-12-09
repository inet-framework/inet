// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERMESSAGESERIALIZER_H
#define __INET_VDETERMESSAGESERIALIZER_H

#include "inet/common/packet/serializer/FieldsChunkSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerMessage_m.h"

namespace inet::vdes::ter {

class INET_API VdeTerMessageSerializer : public FieldsChunkSerializer
{
  public:
    static constexpr int TBB_START_HEADER_BYTES = 12;
    static constexpr int TBB_CONTINUATION_HEADER_BYTES = 11;
    static constexpr int SHORT_DATA_HEADER_BYTES = 12;
    static constexpr int ACKNOWLEDGED_SHORT_HEADER_BYTES = 13;
    static constexpr int ACKNOWLEDGMENT_BYTES = 21;
    static constexpr int MAC_CONTROL_BYTES = 12;

    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

} // namespace inet::vdes::ter

#endif
