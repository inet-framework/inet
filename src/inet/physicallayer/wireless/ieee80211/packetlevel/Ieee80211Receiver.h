//
// Copyright (C) 2013 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_IEEE80211RECEIVER_H
#define __INET_IEEE80211RECEIVER_H

#include "inet/physicallayer/wireless/common/base/packetlevel/FlatReceiverBase.h"
#include "inet/physicallayer/wireless/ieee80211/contract/IIeee80211ReceiverCapabilities.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211Channel.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211ModeSet.h"
#include "inet/physicallayer/wireless/ieee80211/mode/IIeee80211Mode.h"

namespace inet {

namespace physicallayer {

class INET_API Ieee80211Receiver : public FlatReceiverBase, public IIeee80211ReceiverCapabilities
{
  protected:
    const Ieee80211ModeSet *modeSet = nullptr;
    const IIeee80211Band *band = nullptr;
    const Ieee80211Channel *channel = nullptr;
    bool bondedWidthSupport = false;
    Hz maximumBandwidth = Hz(NaN);

  protected:
    virtual void initialize(int stage) override;

    virtual bool computeIsReceptionPossible(const IListening *listening, const ITransmission *transmission) const override;
    virtual bool computeIsReceptionPossible(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part) const override;
    bool isDuplicateCopy(const ITransmission *transmission) const;
    virtual const IReceptionDecision *computeReceptionDecision(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir) const override;
    virtual std::optional<PartRange> computePartRange(const ITransmission *transmission, IRadioSignal::SignalPart part) const override;
    virtual std::pair<simtime_t, simtime_t> computeRegionInterval(const IReception *reception, IRadioSignal::SignalPart part,
            b offset, b length, b partLength) const override;
    using FlatReceiverBase::computeIsReceptionSuccessful;
    virtual bool computeIsReceptionSuccessful(const IListening *listening, const IReception *reception,
            IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir,
            simtime_t startTime, simtime_t endTime) const override;

    virtual const IReceptionResult *computeReceptionResult(const IListening *listening, const IReception *reception, const IInterference *interference, const ISnir *snir, const std::vector<const IReceptionDecision *> *decisions) const override;

  public:
    virtual ~Ieee80211Receiver();

    virtual std::ostream& printToStream(std::ostream& stream, int level, int evFlags = 0) const override;

    virtual void setModeSet(const Ieee80211ModeSet *modeSet);
    virtual void setBand(const IIeee80211Band *band);
    virtual void setChannel(const Ieee80211Channel *channel);
    virtual void setChannelNumber(int channelNumber);
    void setBondedWidthSupport(bool enabled) { bondedWidthSupport = enabled; }
    bool isHtChannelWidthSupported(Hz channelWidth) const override;
    bool isHtShortGuardIntervalSupported(Hz channelWidth) const override;
    Hz getMaximumBandwidth() const { return maximumBandwidth; }
};

} // namespace physicallayer

} // namespace inet

#endif

