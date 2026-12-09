// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERRESOURCEMESSAGESERIALIZER_H
#define __INET_VDETERRESOURCEMESSAGESERIALIZER_H

#include "inet/common/packet/serializer/FieldsChunkSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"

namespace inet::vdes::ter {

class INET_API VdeTerResourceMessageSerializer : public FieldsChunkSerializer
{
  public:
    virtual void serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const override;
    virtual const Ptr<Chunk> deserializeFields(MemoryInputStream& stream, const std::type_info& typeInfo) const override;
};

} // namespace inet::vdes::ter

#endif
