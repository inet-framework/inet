// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISRECEIVER_H
#define __INET_AISRECEIVER_H

#include "inet/physicallayer/wireless/generic/GenericReceiver.h"

namespace inet::physicallayer {

class INET_API AisReceiver : public GenericReceiver
{
  private:
    Hz frequency = Hz(NaN);

  protected:
    virtual void initialize(int stage) override;
    virtual bool computeIsReceptionPossible(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part) const override;

  public:
    void setFrequency(Hz value) { frequency = value; }
    virtual bool computeIsReceptionAttempted(const IListening *listening, const IReception *reception,
        IRadioSignal::SignalPart part, const IInterference *interference) const override;
    virtual const IListening *createListening(const IRadio *radio, simtime_t startTime, simtime_t endTime,
        const Coord& startPosition, const Coord& endPosition) const override;
};

} // namespace inet::physicallayer

#endif
