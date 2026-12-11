//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_CHUNKSERIALIZATIONUNAVAILABLE_H
#define __INET_CHUNKSERIALIZATIONUNAVAILABLE_H

#include "inet/common/INETDefs.h"

namespace inet {

// The chunk is valid, but its modeled fields do not define wire bits.
class INET_API ChunkSerializationUnavailable : public cRuntimeError
{
  public:
    using cRuntimeError::cRuntimeError;
};

} // namespace inet

#endif
