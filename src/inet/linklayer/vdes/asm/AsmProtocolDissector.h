// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMPROTOCOLDISSECTOR_H
#define __INET_ASMPROTOCOLDISSECTOR_H

#include "inet/common/packet/dissector/ProtocolDissector.h"

namespace inet::vdes::asm_ {

class INET_API AsmProtocolDissector : public ProtocolDissector
{
  public:
    virtual void dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const override;
};

} // namespace inet::vdes::asm_

#endif
