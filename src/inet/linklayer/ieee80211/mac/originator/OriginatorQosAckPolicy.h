//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_ORIGINATORQOSACKPOLICY_H
#define __INET_ORIGINATORQOSACKPOLICY_H

#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckAgreement.h"
#include "inet/linklayer/ieee80211/mac/common/ModeSetModuleBase.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorQoSAckPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IQosRateSelection.h"

namespace inet {
namespace ieee80211 {

class INET_API OriginatorQosAckPolicy : public ModeSetModuleBase, public IOriginatorQoSAckPolicy, public IBasicBlockAckDataPreview, public IBasicBlockAckReqForecast, public IBasicBlockAckReqDeadlinePolicy
{
  protected:
    IQosRateSelection *rateSelection = nullptr;
    int maxBlockAckPolicyFrameLength = -1;
    int blockAckReqThreshold = -1;

    simtime_t blockAckTimeout = -1;
    simtime_t ackTimeout = -1;
    std::function<bool(InProgressFrames *, Tid)> probeEligibility;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;

    virtual bool checkAgreementPolicy(const Ptr<const Ieee80211DataHeader>& header, OriginatorBlockAckAgreement *agreement) const;
    std::tuple<MacAddress, SequenceNumberCyclic, Tid> selectBlockAckRequest(InProgressFrames *frames,
            IOriginatorBlockAckAgreementHandler *agreements, Packet *transmittingData, simtime_t selectionTime,
            const std::vector<Packet *>& precedingData = {}, bool honorBufferSize = false, simtime_t *nextDeadline = nullptr,
            bool includeTransmittingData = true) const;

  public:
    void setProbeEligibility(std::function<bool(InProgressFrames *, Tid)> predicate) override { probeEligibility = predicate; }
    simtime_t getImplicitBlockAckTimeout(const physicallayer::IIeee80211Mode *responseMode) const override;
    virtual bool isAckNeeded(const Ptr<const Ieee80211MgmtHeader>& header) const override;
    virtual AckPolicy computeAckPolicy(Packet *packet, const Ptr<const Ieee80211DataHeader>& header, OriginatorBlockAckAgreement *agreement) const override;
    virtual bool isBlockAckPolicyEligibleFrame(Packet *packet, const Ptr<const Ieee80211DataHeader>& header) const override;
    virtual bool supportsBlockAckPolicyLengthPreview() const override;
    virtual bool isBlockAckPolicyEligibleFrame(b length, const Ptr<const Ieee80211DataHeader>& header) const override;
    virtual bool isBlockAckReqNeeded(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure, IOriginatorBlockAckAgreementHandler *agreements) const override;
    virtual int getBlockAckReqThreshold() const override { return blockAckReqThreshold; }
    virtual simtime_t getNextBlockAckReqDeadline(InProgressFrames *frames, IOriginatorBlockAckAgreementHandler *agreements) const override;
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParameters(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure, IOriginatorBlockAckAgreementHandler *agreements) const override;
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParametersAfterData(InProgressFrames *frames,
            const TxopProcedure *txop, IOriginatorBlockAckAgreementHandler *agreements, Packet *data, simtime_t dataEnd) const override;
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParametersAfterBurst(InProgressFrames *frames,
            IOriginatorBlockAckAgreementHandler *agreements, Packet *lastData, simtime_t dataEnd,
            const std::vector<Packet *>& precedingData) const override;
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParametersForPreview(InProgressFrames *frames,
            IOriginatorBlockAckAgreementHandler *agreements, Packet *candidate, Packet *precedingData, simtime_t completion) const override;

    virtual simtime_t getAckTimeout(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader) const override;
    virtual simtime_t getBlockAckTimeout(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& blockAckReq) const override;
};

} /* namespace ieee80211 */
} /* namespace inet */

#endif
