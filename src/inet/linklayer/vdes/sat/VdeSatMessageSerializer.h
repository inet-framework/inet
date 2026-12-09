// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATMESSAGESERIALIZER_H
#define __INET_VDESATMESSAGESERIALIZER_H

#include "inet/common/packet/serializer/FieldsChunkSerializer.h"
#include "inet/linklayer/vdes/sat/VdeSatMessage_m.h"

namespace inet::vdes::sat {

class INET_API VdeSatMessageSerializer : public FieldsChunkSerializer
{
  protected:
    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

} // namespace inet::vdes::sat

#endif
