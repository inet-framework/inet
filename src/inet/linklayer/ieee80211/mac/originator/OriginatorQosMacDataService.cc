//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (QoS data preparation and selective extraction)
//


#include "inet/linklayer/ieee80211/mac/originator/OriginatorQosMacDataService.h"

#include <algorithm>
#include <utility>

#include "inet/linklayer/ieee80211/mac/Ieee80211DataSequenceTag_m.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MpduAggregation.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MsduAggregation.h"
#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckAgreement.h"
#include "inet/linklayer/ieee80211/mac/channelaccess/Edca.h"
#include "inet/linklayer/ieee80211/mac/fragmentation/Fragmentation.h"
#include "inet/linklayer/ieee80211/mac/sequencenumberassignment/QoSSequenceNumberAssignment.h"
#include "inet/queueing/function/PacketFilterFunction.h"

namespace inet {
namespace ieee80211 {

Define_Module(OriginatorQosMacDataService);

namespace {

class ScopedPreparationFit
{
  private:
    const std::function<bool(b)> *&slot;

  public:
    const std::function<bool(b)> *const previous;

    ScopedPreparationFit(const std::function<bool(b)> *&slot, const std::function<bool(b)> *fit) :
        slot(slot), previous(std::exchange(slot, fit)) {}
    ~ScopedPreparationFit() { slot = previous; }
};

} // namespace

PreparedQosData::~PreparedQosData()
{
    if (packet)
        drop(packet.get());
}

void PreparedQosData::setPacket(Packet *value)
{
    if (packet)
        drop(packet.get());
    packet.reset(value);
    if (packet)
        take(packet.get());
}

Packet *PreparedQosData::releasePacket()
{
    drop(packet.get());
    return packet.release();
}

void OriginatorQosMacDataService::initialize()
{
    aMsduAggregationPolicy = dynamic_cast<IMsduAggregationPolicy *>(getSubmodule("msduAggregationPolicy"));
    if (aMsduAggregationPolicy)
        aMsduAggregation = new MsduAggregation();
    aMpduAggregationPolicy = dynamic_cast<IMpduAggregationPolicy *>(getSubmodule("mpduAggregationPolicy"));
    if (aMpduAggregationPolicy)
        aMpduAggregation = new MpduAggregation();
    sequenceNumberAssignment = new QoSSequenceNumberAssignment();
    fragmentationPolicy = dynamic_cast<IFragmentationPolicy *>(getSubmodule("fragmentationPolicy"));
    fragmentation = new Fragmentation();
}

std::unique_ptr<PreparedQosData> OriginatorQosMacDataService::prepareFrame(queueing::IPacketQueue *queue, bool allowAggregation, const std::function<bool(b)>& fitsMpdu)
{
    ScopedPreparationFit budget(preparationFit, fitsMpdu ? &fitsMpdu : nullptr);
    return prepareFrame(queue, allowAggregation);
}

std::unique_ptr<PreparedQosData> OriginatorQosMacDataService::prepareFrame(queueing::IPacketQueue *queue, bool allowAggregation)
{
    Enter_Method("prepareFrame");
    // A preparation re-entered by an expiration or policy callback has its own budget.
    ScopedPreparationFit budget(preparationFit, nullptr);
    if (expireFrames)
        expireFrames();
    auto selected = peekEligibleFrame(queue);
    if (!selected)
        return nullptr;
    auto selectedHeader = dynamicPtrCast<const Ieee80211DataHeader>(selected->peekAtFront<Ieee80211MacHeader>());
    if (!selectedHeader || selectedHeader->getType() != ST_DATA_WITH_QOS)
        return nullptr;
    auto result = std::make_unique<PreparedQosData>();
    result->queue = queue;
    std::vector<Packet *> sources{selected};
    auto module = dynamic_cast<cModule *>(queue);
    auto head = queue->canPullPacket(module ? module->gate("out") : nullptr);
    if (allowAggregation && selected == head && aMsduAggregationPolicy && (!aMsduPermitted || aMsduPermitted(selected))) {
        std::unique_ptr<std::vector<Packet *>> proposed;
        if (!budget.previous)
            proposed.reset(aMsduAggregationPolicy->computeAggregateFrames(queue));
        else if (auto sizedPolicy = dynamic_cast<ISizedMsduAggregationPolicy *>(aMsduAggregationPolicy))
            proposed.reset(sizedPolicy->computeAggregateFrames(queue, *budget.previous));
        bool valid = proposed && !proposed->empty() && proposed->front() == selected;
        std::set<Packet *> unique;
        if (proposed) {
            for (auto frame : *proposed) {
                bool present = false;
                for (int i = 0; !present && i < queue->getNumPackets(); i++)
                    present = queue->getPacket(i) == frame;
                valid &= present && unique.insert(frame).second &&
                    (!extractionEligible || extractionEligible(frame)) && (!aMsduPermitted || aMsduPermitted(frame));
            }
        }
        if (valid) {
            sources = *proposed;
            result->aggregate = true;
        }
    }
    for (auto source : sources)
        result->sourceIds.push_back(source->getId());
    if (result->aggregate) {
        std::vector<Packet *> duplicates;
        for (auto source : sources)
            duplicates.push_back(source->dup());
        result->setPacket(aMsduAggregation->aggregateFrames(&duplicates));
    }
    else
        result->setPacket(selected->dup());
    // The preview carries the next value without consuming the sequence counter.
    auto header = result->packet->removeAtFront<Ieee80211DataHeader>();
    header->setSequenceNumber(getNextSequenceNumber(header->getReceiverAddress(), header->getTid()));
    result->packet->insertAtFront(header);
    return result;
}

std::unique_ptr<Packet> OriginatorQosMacDataService::previewBasicFirstMpdu(Packet *packet)
{
    Enter_Method("previewBasicFirstMpdu");
    if (fragmentationPolicy && (!fragmentationPermitted || fragmentationPermitted(packet))) {
        auto sizes = fragmentationPolicy->computeFragmentSizes(packet);
        if (!sizes.empty()) {
            std::unique_ptr<std::vector<Packet *>> fragments(fragmentation->fragmentFrame(packet->dup(), sizes));
            auto first = std::unique_ptr<Packet>(fragments->front());
            for (size_t i = 1; i < fragments->size(); ++i)
                delete (*fragments)[i];
            return first;
        }
    }
    return nullptr;
}

std::unique_ptr<std::vector<Packet *>> OriginatorQosMacDataService::commitBasicFrames(PreparedQosData& preparation)
{
    Enter_Method("commitBasicFrames");
    auto packet = commitPreparedFrame(preparation);
    if (!packet)
        return nullptr;
    if (fragmentationPolicy && (!fragmentationPermitted || fragmentationPermitted(packet))) {
        if (auto fragments = fragmentIfNeeded(packet))
            return std::unique_ptr<std::vector<Packet *>>(fragments);
    }
    return std::make_unique<std::vector<Packet *>>(1, packet);
}

bool OriginatorQosMacDataService::isPreparationValid(const PreparedQosData& preparation, simtime_t start) const
{
    if (!preparation.packet)
        return false;
    auto header = preparation.packet->peekAtFront<Ieee80211DataHeader>();
    return isPreparationValidForSequence(preparation, start, getNextSequenceNumber(header->getReceiverAddress(), header->getTid()));
}

bool OriginatorQosMacDataService::isPreparationValidForSequence(const PreparedQosData& preparation,
        simtime_t start, SequenceNumberCyclic sequence) const
{
    if (!preparation.packet || !preparation.queue || preparation.sourceIds.empty())
        return false;
    auto header = preparation.packet->peekAtFront<Ieee80211DataHeader>();
    if (header->getSequenceNumber() != sequence)
        return false;
    for (auto id : preparation.sourceIds) {
        Packet *source = nullptr;
        for (int i = 0; i < preparation.queue->getNumPackets(); i++) {
            auto candidate = preparation.queue->getPacket(i);
            if (candidate->getId() == id) {
                source = candidate;
                break;
            }
        }
        if (!source || (lifetimeHandler && lifetimeHandler->isExpired(source, start)) ||
            (extractionEligible && !extractionEligible(source)) ||
            (preparation.aggregate && aMsduPermitted && !aMsduPermitted(source)))
            return false;
    }
    return true;
}

Packet *OriginatorQosMacDataService::commitPreparedFrame(PreparedQosData& preparation)
{
    Enter_Method("commitPreparedFrame");
    if (!isPreparationValid(preparation, simTime()))
        return nullptr;
    return commitValidatedFrame(preparation);
}

Packet *OriginatorQosMacDataService::commitValidatedFrame(PreparedQosData& preparation)
{
    std::vector<Packet *> sources;
    std::vector<int64_t> trackedIds;
    simtime_t deadline = SIMTIME_MAX;
    for (auto id : preparation.sourceIds) {
        for (int i = 0; i < preparation.queue->getNumPackets(); i++) {
            auto source = preparation.queue->getPacket(i);
            if (source->getId() == id) {
                sources.push_back(source);
                if (lifetimeHandler && lifetimeHandler->getDeadline(source) != SIMTIME_MAX) {
                    trackedIds.push_back(id);
                    deadline = lifetimeHandler->getDeadline(source);
                }
                break;
            }
        }
    }
    for (auto source : sources) {
        if (preparation.aggregate)
            preparation.queue->removePacket(source);
        else {
            auto module = dynamic_cast<cModule *>(preparation.queue);
            auto next = preparation.queue->canPullPacket(module ? module->gate("out") : nullptr);
            queueing::CPacketFilterFunction filter([source](const Packet *candidate) { return candidate == source; });
            auto extracted = source == next ? preparation.queue->dequeuePacket() :
                preparation.queue->pullPacket(module ? module->gate("out") : nullptr, &filter);
            ASSERT(extracted == source);
            // The preview predates extraction. Preserve the queue's completed service metadata.
            preparation.packet->copyRegionTags(*source, source->getFrontOffset(),
                    preparation.packet->getFrontOffset(), source->getDataLength());
        }
        take(source);
    }
    if (lifetimeHandler)
        lifetimeHandler->prepareFrameReplacement(trackedIds);
    for (auto source : sources)
        delete source;
    auto packet = preparation.releasePacket();
    take(packet);
    if (lifetimeHandler) {
        if (preparation.aggregate) {
            auto edca = check_and_cast<Edca *>(getParentModule()->getSubmodule("edca"));
            lifetimeHandler->registerFrame(packet, edca->classifyFrame(packet->peekAtFront<Ieee80211DataHeader>()));
        }
        else if (deadline != SIMTIME_MAX)
            lifetimeHandler->registerFragments({packet}, deadline);
    }
    auto header = packet->removeAtFront<Ieee80211DataHeader>();
    assignSequenceNumber(header);
    packet->insertAtFront(header);
    packet->addTagIfAbsent<Ieee80211DataSequenceTag>()->setAllocationIndex(nextDataAllocationIndex++);
    if (preparation.aggregate)
        emit(packetAggregatedSignal, packet);
    return packet;
}

std::unique_ptr<PreparedQosBatch> OriginatorQosMacDataService::prepareBatch(queueing::IPacketQueue *queue,
        const std::vector<Packet *>& retained, const MpduAggregationLimits& limits)
{
    Enter_Method("prepareBatch");
    if (!hasAMpduAggregation())
        return nullptr;
    auto batch = std::make_unique<PreparedQosBatch>();
    std::vector<Packet *> candidates = retained;
    auto sequence = getNextSequenceNumber(limits.receiver, limits.tid);
    for (int i = 0; i < queue->getNumPackets() && candidates.size() < size_t(std::min(64, limits.windowSize)); i++) {
        auto source = queue->getPacket(i);
        auto header = dynamicPtrCast<const Ieee80211DataHeader>(source->peekAtFront<Ieee80211MacHeader>());
        if (!header || header->getType() != ST_DATA_WITH_QOS || header->getReceiverAddress() != limits.receiver ||
                header->getTid() != limits.tid ||
                header->getAMsduPresent() || header->getMoreFragments() || header->getFragmentNumber() != 0 ||
                source->getDataLength() > B(4095) ||
                (lifetimeHandler && lifetimeHandler->isExpired(source)) || (extractionEligible && !extractionEligible(source)))
            continue;
        int distance = OriginatorBlockAckAgreement::computeSequenceDistance(limits.windowStart, sequence);
        if (distance >= limits.windowSize)
            break;
        auto preview = std::make_unique<PreparedQosData>();
        preview->queue = queue;
        preview->sourceIds.push_back(source->getId());
        preview->setPacket(source->dup());
        auto updated = preview->packet->removeAtFront<Ieee80211DataHeader>();
        // IEEE Std 802.11-2024, 9.3.2.1.2: preview the local TA that Tx assigns before its FCS calculation.
        updated->setTransmitterAddress(limits.transmitter);
        updated->setSequenceNumber(sequence);
        updated->setRetry(false);
        updated->setAckPolicy(NORMAL_ACK);
        preview->packet->insertAtFront(updated);
        candidates.push_back(preview->packet.get());
        batch->queued.push_back(std::move(preview));
        sequence = sequence + 1;
    }
    batch->members = aMpduAggregationPolicy->selectFrames(candidates, limits);
    batch->queued.erase(std::remove_if(batch->queued.begin(), batch->queued.end(), [&batch](const auto& preview) {
        return std::find(batch->members.begin(), batch->members.end(), preview->packet.get()) == batch->members.end();
    }), batch->queued.end());
    return batch->members.empty() ? nullptr : std::move(batch);
}

bool OriginatorQosMacDataService::isBatchValid(const PreparedQosBatch& batch, simtime_t start) const
{
    if (batch.members.empty())
        return false;
    if (batch.queued.empty())
        return true;
    auto first = batch.queued.front()->packet->peekAtFront<Ieee80211DataHeader>();
    auto sequence = getNextSequenceNumber(first->getReceiverAddress(), first->getTid());
    for (const auto& preview : batch.queued) {
        if (!preview->packet || std::find(batch.members.begin(), batch.members.end(), preview->packet.get()) == batch.members.end() ||
                !isPreparationValidForSequence(*preview, start, sequence))
            return false;
        sequence = sequence + 1;
    }
    return true;
}

bool OriginatorQosMacDataService::commitPreparedBatch(PreparedQosBatch& batch, std::vector<Packet *>& committed)
{
    Enter_Method("commitPreparedBatch");
    if (!isBatchValid(batch, simTime()))
        return false;
    // One synchronous validation precedes all extraction. Each member retains its own lifetime entry.
    for (auto& preview : batch.queued)
        committed.push_back(commitValidatedFrame(*preview));
    batch.queued.clear();
    return true;
}

Packet *OriginatorQosMacDataService::buildAggregate(const PreparedQosBatch& batch, const MpduAggregationLimits& limits) const
{
    return aMpduAggregation ? aMpduAggregation->aggregateFrames(batch.members, limits.mode,
            limits.minimumMpduStartSpacing, limits.maxLength) : nullptr;
}

std::unique_ptr<std::vector<Packet *>> OriginatorQosMacDataService::selectAggregate(queueing::IPacketQueue *pendingQueue,
        Packet *selected)
{
    std::unique_ptr<std::vector<Packet *>> subframes(aMsduAggregationPolicy->computeAggregateFrames(pendingQueue));
    if (subframes) {
        bool valid = !subframes->empty() && subframes->front() == selected;
        std::set<Packet *> unique;
        for (auto frame : *subframes) {
            bool present = false;
            for (int i = 0; i < pendingQueue->getNumPackets(); i++) {
                if (pendingQueue->getPacket(i) == frame) {
                    present = true;
                    break;
                }
            }
            valid &= present && unique.insert(frame).second &&
                (!extractionEligible || extractionEligible(frame)) &&
                (!aMsduPermitted || aMsduPermitted(frame));
        }
        if (!valid)
            subframes.reset();
    }
    return subframes;
}

std::unique_ptr<Packet> OriginatorQosMacDataService::previewAggregate(queueing::IPacketQueue *queue, Packet *selected, simtime_t start)
{
    Enter_Method("previewAggregate");
    auto module = dynamic_cast<cModule *>(queue);
    if (!aMsduAggregationPolicy || selected != queue->canPullPacket(module ? module->gate("out") : nullptr) ||
        (aMsduPermitted && !aMsduPermitted(selected)))
        return nullptr;
    auto sources = selectAggregate(queue, selected);
    if (!sources)
        return nullptr;
    if (lifetimeHandler && std::any_of(sources->begin(), sources->end(), [&](auto source) { return lifetimeHandler->isExpired(source, start); }))
        return nullptr;
    std::vector<Packet *> duplicates;
    for (auto source : *sources)
        duplicates.push_back(source->dup());
    return std::unique_ptr<Packet>(aMsduAggregation->aggregateFrames(&duplicates));
}

Packet *OriginatorQosMacDataService::aMsduAggregateIfNeeded(queueing::IPacketQueue *pendingQueue, Packet *selected)
{
    auto subframes = selectAggregate(pendingQueue, selected);
    if (subframes) {
        std::vector<int64_t> sourceIds;
        AccessCategory ac = AC_BE;
        if (lifetimeHandler) {
            auto header = subframes->front()->peekAtFront<Ieee80211DataHeader>();
            ac = check_and_cast<Edca *>(getParentModule()->getSubmodule("edca"))->classifyFrame(header);
        }
        for (auto subframe : *subframes) {
            pendingQueue->removePacket(subframe);
            take(subframe);
            // qOsCheck can permit non-QoS sources that have no lifetime entry.
            if (lifetimeHandler && lifetimeHandler->getDeadline(subframe) != SIMTIME_MAX)
                sourceIds.push_back(subframe->getId());
        }
        if (lifetimeHandler)
            lifetimeHandler->prepareFrameReplacement(sourceIds);
        auto aggregatedFrame = aMsduAggregation->aggregateFrames(subframes.get());
        if (lifetimeHandler) {
            // IEEE Std 802.11-2024, 10.23.2.12.1: each addition restarts the A-MSDU timer.
            // This builder adds all constituents at the current simulation time.
            lifetimeHandler->registerFrame(aggregatedFrame, ac);
        }
        emit(packetAggregatedSignal, aggregatedFrame);
        return aggregatedFrame;
    }
    return nullptr;
}

Packet *OriginatorQosMacDataService::aMpduAggregateIfNeeded(std::vector<Packet *> *fragments)
{
    auto subframes = aMpduAggregationPolicy->computeAggregateFrames(fragments);
    if (subframes) {
        for (auto f : *subframes)
            fragments->erase(std::remove(fragments->begin(), fragments->end(), f), fragments->end());
        auto aggregatedFrame = aMpduAggregation->aggregateFrames(subframes);
        emit(packetAggregatedSignal, aggregatedFrame);
        delete subframes;
        return aggregatedFrame;
    }
    return nullptr;
}

void OriginatorQosMacDataService::assignSequenceNumber(const Ptr<Ieee80211DataOrMgmtHeader>& header)
{
    sequenceNumberAssignment->assignSequenceNumber(header);
}

std::vector<Packet *> *OriginatorQosMacDataService::fragmentIfNeeded(Packet *frame)
{
    auto fragmentSizes = fragmentationPolicy->computeFragmentSizes(frame);
    return fragmentSizes.empty() ? nullptr : fragmentFrame(frame, fragmentSizes);
}

std::vector<Packet *> *OriginatorQosMacDataService::fragmentFrame(Packet *frame, const std::vector<int>& fragmentSizes)
{
    auto deadline = lifetimeHandler ? lifetimeHandler->getDeadline(frame) : SIMTIME_MAX;
    if (deadline != SIMTIME_MAX)
        lifetimeHandler->prepareFrameReplacement({frame->getId()});
    emit(packetFragmentedSignal, frame);
    auto fragmentFrames = fragmentation->fragmentFrame(frame, fragmentSizes);
    if (deadline != SIMTIME_MAX)
        lifetimeHandler->registerFragments(*fragmentFrames, deadline);
    return fragmentFrames;
}

std::vector<int> OriginatorQosMacDataService::computeTxopFragmentSizes(Packet *frame)
{
    auto header = dynamicPtrCast<const Ieee80211DataHeader>(frame->peekAtFront<Ieee80211MacHeader>());
    if (!fragmentationFit || !header || header->getReceiverAddress().isMulticast() || header->getAMsduPresent())
        return {};
    auto configured = fragmentationPolicy->computeFragmentSizes(frame);
    int payloadBytes = (frame->getDataLength() - header->getChunkLength() - B(4)).get<B>();
    if (payloadBytes <= 2 || fragmentationFit(frame))
        return {};
    int maxPayload = configured.empty() ? payloadBytes - 1 : configured.front();
    maxPayload = std::min(maxPayload, payloadBytes - 1) & ~1;
    int low = 1;
    int high = maxPayload / 2;
    int fitPayload = 0;
    while (low <= high) {
        int size = 2 * ((low + high) / 2);
        std::unique_ptr<std::vector<Packet *>> preview(fragmentation->fragmentFrame(frame->dup(), {size, payloadBytes - size}));
        bool fits = fragmentationFit(preview->front());
        for (auto fragment : *preview)
            delete fragment;
        if (fits) {
            fitPayload = size;
            low = size / 2 + 1;
        }
        else
            high = size / 2 - 1;
    }
    if (fitPayload == 0 || (payloadBytes + fitPayload - 1) / fitPayload > MAX_NUM_FRAGMENTS) {
        // A non-dynamic MSDU split into exactly 16 fragments may exceed the TXOP limit.
        int size = ((payloadBytes + MAX_NUM_FRAGMENTS - 1) / MAX_NUM_FRAGMENTS + 1) & ~1;
        if (size > maxPayload || (payloadBytes + size - 1) / size != MAX_NUM_FRAGMENTS)
            return {};
        fitPayload = size;
    }
    std::vector<int> sizes;
    while (payloadBytes > fitPayload) {
        sizes.push_back(fitPayload);
        payloadBytes -= fitPayload;
    }
    sizes.push_back(payloadBytes);
    return sizes;
}

std::vector<Packet *> *OriginatorQosMacDataService::extractFramesToTransmit(queueing::IPacketQueue *pendingQueue)
{
    Enter_Method("extractFramesToTransmit");
    if (expireFrames)
        expireFrames();
    auto selected = peekEligibleFrame(pendingQueue);
    if (selected == nullptr)
        return nullptr;
    else {
//        if (msduRateLimiting)
//            txRateLimitingIfNeeded();
        Packet *packet = nullptr;
        auto module = dynamic_cast<cModule *>(pendingQueue);
        auto next = pendingQueue->canPullPacket(module ? module->gate("out") : nullptr);
        if (selected == next && aMsduAggregationPolicy && (!aMsduPermitted || aMsduPermitted(selected)))
            packet = aMsduAggregateIfNeeded(pendingQueue, selected);
        if (!packet) {
            queueing::CPacketFilterFunction filter([selected](const Packet *candidate) { return candidate == selected; });
            packet = selected == next ? pendingQueue->dequeuePacket() :
                pendingQueue->pullPacket(module ? module->gate("out") : nullptr, &filter);
            take(packet);
        }
        // PS Defer Queueing
        if (sequenceNumberAssignment) {
            auto header = packet->removeAtFront<Ieee80211DataOrMgmtHeader>();
            assignSequenceNumber(header);
            packet->insertAtFront(header);
        }
        if (dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211DataOrMgmtHeader>()))
            packet->addTagIfAbsent<Ieee80211DataSequenceTag>()->setAllocationIndex(nextDataAllocationIndex++);
//        if (msduIntegrityAndProtection)
//            frame = protectMsduIfNeeded(frame);
        std::vector<Packet *> *fragments = nullptr;
        if (fragmentationPolicy && (!fragmentationPermitted || fragmentationPermitted(packet))) {
            auto txopSizes = computeTxopFragmentSizes(packet);
            fragments = txopSizes.empty() ? fragmentIfNeeded(packet) : fragmentFrame(packet, txopSizes);
        }
        if (!fragments)
            fragments = new std::vector<Packet *>({ packet });
//        if (mpduEncryptionAndIntegrity)
//            fragments = encryptMpduIfNeeded(fragments);
//        if (mpduHeaderPlusFcs)
//            fragments = mpduFcsFooBarIfNeeded(fragments);
//        const Ptr<const Ieee80211DataOrMgmtHeader>& aMpdu = nullptr;
//        if (aMpduAggregation)
//            aMpdu = aMpduAggregateIfNeeded(fragments);
//        if (aMpdu)
//            fragments = new Fragments({aMpdu});
        return fragments;
    }
}

Packet *OriginatorQosMacDataService::peekEligibleFrame(queueing::IPacketQueue *queue) const
{
    if (queue->isEmpty())
        return nullptr;
    queueing::CPacketFilterFunction filter([this](const Packet *packet) { return !extractionEligible || extractionEligible(packet); });
    auto module = dynamic_cast<cModule *>(queue);
    auto packet = queue->canPullPacket(module ? module->gate("out") : nullptr);
    if (packet && filter.matchesPacket(packet))
        return packet;
    return queue->canPullPacket(module ? module->gate("out") : nullptr, &filter);
}

SequenceNumberCyclic OriginatorQosMacDataService::getNextSequenceNumber(MacAddress peer, Tid tid) const
{
    return check_and_cast<QoSSequenceNumberAssignment *>(sequenceNumberAssignment)->getNextSequenceNumber(peer, tid);
}

OriginatorQosMacDataService::~OriginatorQosMacDataService()
{
    delete aMsduAggregation;
    delete aMpduAggregation;
    delete sequenceNumberAssignment;
    delete fragmentation;
}

} /* namespace ieee80211 */
} /* namespace inet */

