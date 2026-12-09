// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESRECEIVER_H
#define __INET_VDESRECEIVER_H

#include "inet/physicallayer/wireless/generic/GenericReceiver.h"

namespace inet::physicallayer {

class INET_API VdesReceiver : public GenericReceiver
{
  public:
    virtual bool computeIsReceptionSuccessful(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part,
        const IInterference *interference, const ISnir *snir) const override;
    virtual const IReceptionResult *computeReceptionResult(const IListening *listening, const IReception *reception,
        const IInterference *interference, const ISnir *snir,
        const std::vector<const IReceptionDecision *> *decisions) const override;
};

} // namespace inet::physicallayer

#endif
