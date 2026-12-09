//
// Copyright (C) 2006 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_IEEE80211MGMTAPBASE_H
#define __INET_IEEE80211MGMTAPBASE_H

#include "inet/common/packet/Packet.h"
#include "inet/linklayer/ieee80211/mgmt/Ieee80211MgmtBase.h"
#include "inet/linklayer/ieee80211/mgmt/contract/IIeee80211BssProvider.h"

namespace inet {

class EtherFrame;

namespace physicallayer {
class IIeee80211Band;
}

namespace ieee80211 {

/**
 * Used in 802.11 infrastructure mode: abstract base class for management frame
 * handling for access points (APs). This class extends Ieee80211MgmtBase
 * with utility functions that are useful for implementing AP functionality.
 *
 */
class INET_API Ieee80211MgmtApBase : public Ieee80211MgmtBase, public IIeee80211BssProvider
{
  public:
    bool isAcceptingSimplifiedPeers() const override;
    void prepareBss() override;
    void installSimplifiedPeer(const MacAddress& address, const Ieee80211HtCapabilities *capabilities, const Ieee80211RateSetState& rates) override;
    void removeSimplifiedPeer(const MacAddress& address) override;

  protected:
    cModule *radio = nullptr;
    int radioChannel = -1;
    const physicallayer::IIeee80211Band *radioBand = nullptr; // Immutable band observed via radioChannelChanged
    Hz radioOperatingWidth = Hz(0);

    const physicallayer::IIeee80211Band *getHtOperationBand() const;
    int getDsssParameterSetChannel() const;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int) override;
    void prepareLocalOperation() override;
    void handleStartOperation(LifecycleOperation *operation) override;
    void stop() override;
    using Ieee80211MgmtBase::receiveSignal;
    virtual void receiveSignal(cComponent *source, simsignal_t signalID, intval_t value, cObject *details) override;
};

} // namespace ieee80211

} // namespace inet

#endif
