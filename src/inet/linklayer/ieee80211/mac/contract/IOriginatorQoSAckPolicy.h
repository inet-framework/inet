//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_IORIGINATORQOSACKPOLICY_H
#define __INET_IORIGINATORQOSACKPOLICY_H

#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"
#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckAgreement.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/originator/TxopProcedure.h"
#include "inet/linklayer/ieee80211/mac/queue/InProgressFrames.h"

namespace inet {
namespace ieee80211 {

class INET_API IOriginatorQoSAckPolicy
{
  public:
    virtual ~IOriginatorQoSAckPolicy() {}
    virtual void setProbeEligibility(std::function<bool(InProgressFrames *, Tid)> predicate) = 0;
    virtual simtime_t getImplicitBlockAckTimeout(const physicallayer::IIeee80211Mode *responseMode) const = 0;

    virtual bool isAckNeeded(const Ptr<const Ieee80211MgmtHeader>& header) const = 0;
    virtual AckPolicy computeAckPolicy(Packet *packet, const Ptr<const Ieee80211DataHeader>& header, OriginatorBlockAckAgreement *agreement) const = 0;
    virtual bool isBlockAckReqNeeded(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure, IOriginatorBlockAckAgreementHandler *agreements) const = 0;
    virtual bool isBlockAckPolicyEligibleFrame(Packet *packet, const Ptr<const Ieee80211DataHeader>& header) const = 0;
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParameters(InProgressFrames *inProgressFrames, TxopProcedure *txopProcedure, IOriginatorBlockAckAgreementHandler *agreements) const = 0;
    // Predict the request at DATA completion in the active TXOP, without changing state.
    // At DATA completion, exclude that MPDU from candidates and count it as outstanding only under Block Ack.
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParametersAfterData(InProgressFrames *inProgressFrames,
            const TxopProcedure *txopProcedure, IOriginatorBlockAckAgreementHandler *agreements, Packet *data, simtime_t dataEnd) const = 0;
    virtual simtime_t getAckTimeout(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader) const = 0;
    virtual simtime_t getBlockAckTimeout(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& blockAckReq) const = 0;
};

// Optional ACK policy for sizing Basic DATA and reserving feedback before extraction.
class INET_API IBasicBlockAckDataPreview
{
  public:
    virtual ~IBasicBlockAckDataPreview() = default;

    // True when the length check on the first source header agrees with the
    // packet eligibility method for every aggregate formed from that source.
    virtual bool supportsBlockAckPolicyLengthPreview() const = 0;
    virtual bool isBlockAckPolicyEligibleFrame(b length, const Ptr<const Ieee80211DataHeader>& header) const = 0;
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParametersForPreview(InProgressFrames *frames,
            IOriginatorBlockAckAgreementHandler *agreements, Packet *candidate, Packet *precedingData, simtime_t completion) const = 0;
};

// Optional forecast for ACK policies that plan Basic feedback within a reserved burst.
class INET_API IBasicBlockAckReqForecast
{
  public:
    virtual ~IBasicBlockAckReqForecast() = default;

    virtual int getBlockAckReqThreshold() const = 0;

    // DATA earlier in the reservation is still pending when HCF forecasts an entire burst.
    virtual std::tuple<MacAddress, SequenceNumberCyclic, Tid> computeBlockAckReqParametersAfterBurst(InProgressFrames *frames,
            IOriginatorBlockAckAgreementHandler *agreements, Packet *lastData, simtime_t dataEnd,
            const std::vector<Packet *>& precedingData) const = 0;
};

// Optional wake-up policy for a positive Basic Block Ack batching delay.
class INET_API IBasicBlockAckReqDeadlinePolicy
{
  public:
    virtual ~IBasicBlockAckReqDeadlinePolicy() = default;

    // Return a future absolute simulation time, or SIMTIME_MAX if no wake-up is needed.
    virtual simtime_t getNextBlockAckReqDeadline(InProgressFrames *frames, IOriginatorBlockAckAgreementHandler *agreements) const = 0;
};

} // namespace ieee80211
} // namespace inet

#endif
