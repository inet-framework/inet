// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISRECEIVER_H
#define __INET_AISRECEIVER_H

#include "inet/physicallayer/wireless/generic/GenericReceiver.h"

namespace inet { class Protocol; }

namespace inet::physicallayer {

class INET_API AisReceiver : public GenericReceiver
{
  private:
    Hz frequency = Hz(NaN);
    bool useGmsk = false;
    const Protocol *frameProtocol = nullptr;

  protected:
    struct GmskProbability {
        simtime_t trainingStart;
        double acquisition;
        double packetErrorRate;
    };

    virtual void initialize(int stage) override;
    virtual Packet *computeReceivedPacket(const ISnir *snir, bool isReceptionSuccessful) const override;
    virtual bool computeIsReceptionPossible(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part) const override;
    virtual bool computeIsReceptionSuccessful(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir) const override;
    GmskProbability computeGmskProbability(const IReception *reception, const ISnir *snir) const;

  public:
    void setFrequency(Hz value) { frequency = value; }
    virtual bool computeIsReceptionAttempted(const IListening *listening, const IReception *reception,
        IRadioSignal::SignalPart part, const IInterference *interference) const override;
    virtual const IListening *createListening(const IRadio *radio, simtime_t startTime, simtime_t endTime,
        const Coord& startPosition, const Coord& endPosition) const override;
};

} // namespace inet::physicallayer

#endif
