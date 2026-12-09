//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (QoS data preview, preparation, and selective extraction interfaces)
//


#ifndef __INET_ORIGINATORQOSMACDATASERVICE_H
#define __INET_ORIGINATORQOSMACDATASERVICE_H

#include "inet/common/SimpleModule.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"
#include "inet/linklayer/ieee80211/mac/contract/IFragmentation.h"
#include "inet/linklayer/ieee80211/mac/contract/IFragmentationPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IMpduAggregation.h"
#include "inet/linklayer/ieee80211/mac/contract/IMpduAggregationPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IMsduAggregation.h"
#include "inet/linklayer/ieee80211/mac/contract/IMsduAggregationPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorQosMacDataService.h"
#include "inet/linklayer/ieee80211/mac/contract/ISequenceNumberAssignment.h"
#include "inet/linklayer/ieee80211/mac/lifetime/EdcaTransmitLifetimeHandler.h"

namespace inet {
namespace ieee80211 {

class INET_API OriginatorQosMacDataService : public IOriginatorQosMacDataService, public SimpleModule, public IBasicBlockAckDataPreparation
{
  private:
    // Borrowed only while dispatching a bounded request through the ordinary virtual selector.
    const std::function<bool(b)> *preparationFit = nullptr;

  protected:
    // Figure 5-1—MAC data plane architecture
//    MsduRateLimiting *msduRateLimiting = nullptr;
    ISequenceNumberAssignment *sequenceNumberAssignment = nullptr;
//    MsduIntegrityAndProtection *msduIntegrityAndProtection = nullptr;
//    MpduEncryptionAndIntegrity *mpduEncryptionAndIntegrity = nullptr;
//    MpduHeaderPlusFcs *mpduHeaderPlusFcs = nullptr;
    IFragmentationPolicy *fragmentationPolicy = nullptr;
    IFragmentation *fragmentation = nullptr;
    IMsduAggregationPolicy *aMsduAggregationPolicy = nullptr;
    IMsduAggregation *aMsduAggregation = nullptr;
//    PsDeferQueueing *psDeferQueueing = nullptr;
    IMpduAggregationPolicy *aMpduAggregationPolicy = nullptr;
    IMpduAggregation *aMpduAggregation = nullptr;
    EdcaTransmitLifetimeHandler *lifetimeHandler = nullptr; // Borrowed from EDCA.
    std::function<void()> expireFrames;
    std::function<bool(const Packet *)> extractionEligible;
    std::function<bool(Packet *)> aMsduPermitted;
    std::function<B(const Packet *)> mpduLengthLimit;
    std::function<bool(Packet *)> fragmentationPermitted;
    int64_t nextDataAllocationIndex = 0;

  protected:
    virtual void initialize() override;

    virtual void assignSequenceNumber(const Ptr<Ieee80211DataOrMgmtHeader>& header);
    virtual std::vector<Packet *> *fragmentIfNeeded(Packet *frame);
    std::unique_ptr<std::vector<Packet *>> selectAggregate(queueing::IPacketQueue *queue, Packet *selected);
    std::unique_ptr<std::vector<Packet *>> proposeAggregate(queueing::IPacketQueue *queue, Packet *selected,
            const std::function<bool(b)> *fits = nullptr);
    std::unique_ptr<PreparedQosData> prepareFrame(queueing::IPacketQueue *queue, bool allowAggregation, const std::function<bool(b)>& fitsMpdu) override;
    virtual Packet *aMsduAggregateIfNeeded(queueing::IPacketQueue *pendingQueue, Packet *selected);
    virtual Packet *aMpduAggregateIfNeeded(std::vector<Packet *> *fragments);
    bool isPreparationValidForSequence(const PreparedQosData& preparation, simtime_t start, SequenceNumberCyclic sequence) const;
    Packet *commitValidatedFrame(PreparedQosData& preparation);

  public:
    virtual void setFragmentationPermission(std::function<bool(Packet *)> permission) override { fragmentationPermitted = permission; }
    void setEligibility(std::function<bool(const Packet *)> eligible, std::function<bool(Packet *)> permission,
            std::function<B(const Packet *)> lengthLimit = {}) {
        extractionEligible = eligible;
        aMsduPermitted = permission;
        mpduLengthLimit = lengthLimit;
    }
    virtual Packet *peekEligibleFrame(queueing::IPacketQueue *queue) const override;
    virtual std::unique_ptr<Packet> previewAggregate(queueing::IPacketQueue *queue, Packet *selected, simtime_t start) override;
    virtual SequenceNumberCyclic getNextSequenceNumber(MacAddress peer, Tid tid) const override;
    virtual bool hasAMsduAggregation() const override { return aMsduAggregationPolicy != nullptr; }
    virtual std::unique_ptr<Packet> previewBasicFirstMpdu(Packet *packet) override;
    virtual std::unique_ptr<std::vector<Packet *>> commitBasicFrames(PreparedQosData& preparation) override;
    virtual bool hasAMpduAggregation() const override { return aMpduAggregationPolicy && aMpduAggregationPolicy->isEnabled(); }
    virtual bool supportsVhtAggregation() const override { return hasAMpduAggregation() && aMpduAggregationPolicy->supportsVht(); }
    virtual std::unique_ptr<PreparedQosBatch> prepareBatch(queueing::IPacketQueue *queue,
            const std::vector<Packet *>& retained, const MpduAggregationLimits& limits) override;
    virtual bool isBatchValid(const PreparedQosBatch& batch, simtime_t start) const override;
    virtual bool commitPreparedBatch(PreparedQosBatch& batch, std::vector<Packet *>& committed) override;
    virtual Packet *buildAggregate(const PreparedQosBatch& batch, const MpduAggregationLimits& limits) const override;
    virtual std::unique_ptr<PreparedQosData> prepareFrame(queueing::IPacketQueue *queue, bool allowAggregation) override;
    virtual bool isPreparationValid(const PreparedQosData& preparation, simtime_t start) const override;
    virtual Packet *commitPreparedFrame(PreparedQosData& preparation) override;
    virtual ~OriginatorQosMacDataService();
    void setLifetimeHandler(EdcaTransmitLifetimeHandler *handler, std::function<void()> expiration) {
        lifetimeHandler = handler;
        expireFrames = expiration;
    }

    virtual std::vector<Packet *> *extractFramesToTransmit(queueing::IPacketQueue *pendingQueue) override;
};

} /* namespace ieee80211 */
} /* namespace inet */

#endif

