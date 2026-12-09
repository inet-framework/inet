// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERMAC_H
#define __INET_VDETERMAC_H

#include "inet/common/SimpleModule.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/ter/VdeTerMessage_m.h"

namespace inet::vdes::ter {

class INET_API VdeTerMac : public SimpleModule
{
  private:
    void transmitScripted(Packet *packet);
    void receiveFrame(Packet *packet);

  protected:
    virtual void handleMessage(cMessage *message) override;
};

} // namespace inet::vdes::ter

#endif
