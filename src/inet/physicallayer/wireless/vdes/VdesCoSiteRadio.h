// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESCOSITERADIO_H
#define __INET_VDESCOSITERADIO_H

#include "inet/physicallayer/wireless/ais/AisTunableRadio.h"
#include "inet/physicallayer/wireless/vdes/IVdesOwnTransmissionState.h"

namespace inet::physicallayer {

class INET_API VdesCoSiteRadio : public AisTunableRadio
{
  private:
    const IVdesOwnTransmissionState *coordinator = nullptr;
    IVdesOwnTransmissionState::Service service;
    simsignal_t coSiteDrop = SIMSIGNAL_NULL;

  protected:
    virtual void initialize(int stage) override;
    virtual void endReception(cMessage *timer) override;
};

} // namespace inet::physicallayer

#endif
