//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_RATESELECTION_H
#define __INET_RATESELECTION_H

#include "inet/common/ModuleRefByPar.h"
#include "inet/common/SimpleModule.h"
#include "inet/linklayer/ieee80211/mac/contract/IRateControl.h"
#include "inet/linklayer/ieee80211/mac/contract/IRateSelection.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211ModeSet.h"
#include "inet/linklayer/ieee80211/mib/Ieee80211Mib.h"

namespace inet {
namespace ieee80211 {

/*
 * This class implements the following subclauses:
 *
 * 9.7.5 Rate selection for data and management frames
 *      9.7.5.3 Rate selection for other group addressed data and management frames
 *      9.7.5.6 Rate selection for other data and management frames
 *
 * 9.7.6 Rate selection for control frames
 *      TODO Control frames carried in an A-MPDU shall be sent at a rate selected from the rules defined in 9.7.5.6.
 *      9.7.6.2 Rate selection for control frames that initiate a TXOP
 *      9.7.6.4 Rate selection for control frames that are not control response frames
 *      9.7.6.5 Rate selection for control response frames
 */
class INET_API RateSelection : public IRateSelection, public SimpleModule, public cListener // FIXME
{
  protected:
    IRateControl *dataOrMgmtRateControl = nullptr;
    ModuleRefByPar<Ieee80211Mib> mib;
    const physicallayer::IIeee80211Mode *fastestMandatoryMode = nullptr;

    const physicallayer::Ieee80211ModeSet *modeSet = nullptr;
    std::map<MacAddress, const physicallayer::IIeee80211Mode *> lastTransmittedFrameMode;

    // originator frame modes
    const physicallayer::IIeee80211Mode *multicastFrameMode = nullptr;

    const physicallayer::IIeee80211Mode *dataFrameMode = nullptr;
    const physicallayer::IIeee80211Mode *mgmtFrameMode = nullptr;
    const physicallayer::IIeee80211Mode *controlFrameMode = nullptr;

    const physicallayer::IIeee80211Mode *responseAckFrameMode = nullptr;
    const physicallayer::IIeee80211Mode *responseCtsFrameMode = nullptr;

    // per-receiver unicast data-frame modes, resolved lazily from dataFrameBitratePerReceiver
    std::map<MacAddress, const physicallayer::IIeee80211Mode *> perReceiverDataFrameMode;
    bool perReceiverResolved = false;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details) override;

    // Builds perReceiverDataFrameMode on first use. Deferred out of initialize() because peer
    // MAC addresses are assigned during INITSTAGE_LINK_LAYER with undefined intra-stage module
    // ordering; the first transmitted data frame occurs after all init stages, so this is race-free.
    virtual void ensurePerReceiverModesResolved();

    virtual const physicallayer::IIeee80211Mode *getMode(Packet *packet, const Ptr<const Ieee80211MacHeader>& header);
    const physicallayer::IIeee80211Mode *computeAckCtsResponseMode(Packet *packet,
            const Ptr<const Ieee80211TwoAddressHeader>& header, const physicallayer::IIeee80211Mode *configuredMode,
            bool cts, ResponseQueryRole role);
    virtual const physicallayer::IIeee80211Mode *computeControlFrameMode(const Ptr<const Ieee80211MacHeader>& header);
    virtual const physicallayer::IIeee80211Mode *computeDataOrMgmtFrameMode(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader);
    virtual const physicallayer::IIeee80211Mode *getPeerCompatibleMode(const MacAddress& peerAddress,
            const physicallayer::IIeee80211Mode *mode) const;
    const physicallayer::IIeee80211Mode *getPeerCompatibleResponseMode(const Ptr<const Ieee80211TwoAddressHeader>& header,
            const physicallayer::IIeee80211Mode *mode, ResponseQueryRole role) const;

  public:
    static void setFrameMode(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, const physicallayer::IIeee80211Mode *mode);

    // Emits datarateSelected on behalf of a coordination function. Unicast data frames are tagged
    // with the name of the receiving station as a named details object, so that a
    // demux(datarateSelected) result filter or a statistic visualizer can key a separate
    // per-station series on it; this mirrors the condition under which a per-receiver configured
    // rate applies, so the details always name the station whose rate is reported. Control,
    // management and group-addressed frames carry no per-station data rate and are emitted without
    // details: the aggregate datarateSelected statistic still records them, a bar chart ignores them.
    static void emitDatarateSelected(cComponent *emitter, const Ptr<const Ieee80211MacHeader>& header, const physicallayer::IIeee80211Mode *mode);

    // A control response frame is a control frame that is transmitted as a response to the reception of a frame a SIFS
    // time after the PPDU containing the frame that elicited the response, e.g. a CTS in response to an RTS
    // reception, an ACK in response to a DATA reception, a BlockAck in response to a BlockAckReq reception. In
    // some situations, the transmission of a control frame is not a control response transmission, such as when a CTS
    // is used to initiate a TXOP.
    virtual const physicallayer::IIeee80211Mode *computeResponseCtsFrameMode(Packet *packet, const Ptr<const Ieee80211RtsFrame>& rtsFrame, ResponseQueryRole role) override;
    virtual const physicallayer::IIeee80211Mode *computeResponseAckFrameMode(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader, ResponseQueryRole role) override;

    virtual const physicallayer::IIeee80211Mode *computeMode(Packet *packet, const Ptr<const Ieee80211MacHeader>& header) override;

    virtual void frameTransmitted(Packet *packet, const Ptr<const Ieee80211MacHeader>& header);
};

} // namespace ieee80211
} // namespace inet

#endif
