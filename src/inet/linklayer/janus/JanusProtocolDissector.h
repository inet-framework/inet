// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSPROTOCOLDISSECTOR_H
#define __INET_JANUSPROTOCOLDISSECTOR_H

#include "inet/common/packet/dissector/ProtocolDissector.h"

namespace inet::janus {

class INET_API JanusProtocolDissector : public ProtocolDissector
{
  public:
    virtual void dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const override;
};

} // namespace inet::janus

#endif
