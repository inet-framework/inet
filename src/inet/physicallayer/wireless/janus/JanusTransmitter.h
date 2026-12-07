// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSTRANSMITTER_H
#define __INET_JANUSTRANSMITTER_H

#include "inet/physicallayer/wireless/common/base/packetlevel/TransmitterBase.h"

namespace inet::physicallayer {

class INET_API JanusTransmitter : public TransmitterBase
{
  protected:
    simtime_t preambleDuration;
    simtime_t dataDuration;

    virtual void initialize(int stage) override;

  public:
    virtual const ITransmission *createTransmission(const IRadio *radio, const Packet *packet, simtime_t startTime) const override;
};

} // namespace inet::physicallayer

#endif
