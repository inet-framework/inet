//
// Copyright (C) 2013 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_IEEE80211RADIO_H
#define __INET_IEEE80211RADIO_H

#include "inet/physicallayer/wireless/common/base/packetlevel/FlatRadioBase.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211Band.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211Channel.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211ModeSet.h"
#include "inet/physicallayer/wireless/ieee80211/mode/IIeee80211Mode.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/IIeee80211ChannelAccess.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Receiver.h"

namespace inet {
namespace physicallayer {

class INET_API Ieee80211Radio : public FlatRadioBase, public IIeee80211ChannelAccess
{
  public:
    /**
     * This signal is emitted during physical-layer initialization when a channel
     * is configured, and every time the radio channel or band changes. The value
     * is the band-local channel index; Ieee80211RadioChannelChangedDetails carries
     * the immutable band reference.
     */
    static simsignal_t radioChannelChangedSignal;
    static simsignal_t channelCcaChangedSignal;
    static const Ptr<const Ieee80211PhyHeader> popIeee80211PhyHeaderAtFront(Packet *packet, b length = b(-1), int flags = 0);
    static const Ptr<const Ieee80211PhyHeader> peekIeee80211PhyHeaderAtFront(const Packet *packet, b length = b(-1), int flags = 0);

  protected:
    FcsMode fcsMode = FCS_MODE_UNDEFINED;
    const Ieee80211ModeSet *ccaModeSet = nullptr;
    bool groupedCcaEnabled = false;
    bool primaryCcaBusy = false;
    bool secondary20CcaBusy = true;
    bool secondary40CcaBusy = true;
    simtime_t secondary20IdleSince = -1;
    simtime_t secondary40IdleSince = -1;

  protected:
    virtual void initialize(int stage) override;
    virtual void updateTransceiverState() override;
    virtual void startReception(cMessage *timer, IRadioSignal::SignalPart part) override;
    void updateGroupedCca(bool reset = false);

    virtual void handleUpperCommand(cMessage *message) override;
    virtual void startTransmission(Packet *macFrame, IRadioSignal::SignalPart part) override;
    virtual bool isReceiverMode(IRadio::RadioMode radioMode) const override;

    virtual void insertFcs(const Ptr<Ieee80211PhyHeader>& phyHeader) const;
    virtual bool verifyFcs(const Ptr<const Ieee80211PhyHeader>& phyHeader) const;

    virtual void encapsulate(Packet *packet) const override;
    virtual void decapsulate(Packet *packet) const override;

  public:
    Ieee80211Radio();
    virtual bool hasGroupedCca() const override { return groupedCcaEnabled; }
    virtual bool hasBondedChannel() const override { return par("bondedChannel").boolValue(); }
    virtual bool isPrimaryCcaBusy() const override { return primaryCcaBusy; }
    virtual bool hasSecondaryChannelsBeenIdle(Hz width, simtime_t interval) const override;
    virtual const Ieee80211Channel *getOperatingChannel() const override;
    bool wasSecondaryIdleBeforeReception(const ITransmission *transmission) const;

    virtual void setModeSet(const Ieee80211ModeSet *modeSet);
    virtual void setMode(const IIeee80211Mode *mode);
    virtual void setBand(const IIeee80211Band *band);
    virtual void setChannel(const Ieee80211Channel *channel);
    virtual void setChannelNumber(int newChannelNumber);
};

} // namespace physicallayer
} // namespace inet

#endif
