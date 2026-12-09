//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (Block Ack, TXOP protection, and QoS recovery)
//


#include "inet/linklayer/ieee80211/mac/coordinationfunction/Hcf.h"

#include "inet/common/ModuleAccess.h"
#include "inet/common/Simsignals.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Mac.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211DataSequenceTag_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211InterframeInd_m.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MpduAggregation.h"
#include "inet/linklayer/ieee80211/mac/contract/FrameTransmissionDetails_m.h"
#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckProcedure.h"
#include "inet/linklayer/ieee80211/mac/blockack/RecipientBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/framesequence/FrameSequenceStep.h"
#include "inet/linklayer/ieee80211/mac/framesequence/HcfFs.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211HtMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211VhtMode.h"
#include "inet/linklayer/ieee80211/mac/rateselection/RateSelection.h"
#include "inet/linklayer/ieee80211/mac/rateselection/Ieee80211PeerModeSelection.h"
#include "inet/linklayer/ieee80211/mac/recipient/RecipientAckProcedure.h"
#include "inet/linklayer/ieee80211/mgmt/Ieee80211MgmtTransactionTag_m.h"
#include "inet/linklayer/ieee80211/mgmt/Ieee80211MgmtFrame_m.h"
#include "inet/linklayer/ieee80211/mib/Ieee80211Mib.h"
#include "inet/queueing/function/PacketFilterFunction.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"

namespace inet {
namespace ieee80211 {

using namespace inet::physicallayer;

static constexpr int MAX_DURATION_FIELD_MICROSECONDS = 32767;

simsignal_t Hcf::edcaCollisionDetectedSignal = cComponent::registerSignal("edcaCollisionDetected");
simsignal_t Hcf::blockAckAgreementAddedSignal = cComponent::registerSignal("blockAckAgreementAdded");
simsignal_t Hcf::blockAckAgreementDeletedSignal = cComponent::registerSignal("blockAckAgreementDeleted");

Define_Module(Hcf);

void Hcf::initialize(int stage)
{
    ModeSetModuleBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        zeroLimitBasicBlockAckAirtimeBound = par("zeroLimitBasicBlockAckAirtimeBound");
        if (zeroLimitBasicBlockAckAirtimeBound < SIMTIME_ZERO)
            throw cRuntimeError("zeroLimitBasicBlockAckAirtimeBound must be nonnegative");
        zeroLimitFragmentRoundTripTime = par("zeroLimitFragmentRoundTripTime");
        if (zeroLimitFragmentRoundTripTime < SIMTIME_ZERO)
            throw cRuntimeError("zeroLimitFragmentRoundTripTime must be nonnegative");
        const char *configuredVariant = par("blockAckVariant").stringValue();
        if (!strcmp(configuredVariant, "basic"))
            blockAckVariant = BlockAckVariant::BASIC;
        else if (!strcmp(configuredVariant, "compressed"))
            blockAckVariant = BlockAckVariant::COMPRESSED;
        else
            throw cRuntimeError("Unknown blockAckVariant \"%s\": expected \"basic\" or \"compressed\"", configuredVariant);
        mac = check_and_cast<Ieee80211Mac *>(getContainingNicModule(this)->getSubmodule("mac"));
        mib = check_and_cast<Ieee80211Mib *>(mac->getModuleByPath(mac->par("mibModule")));
        startRxTimer = new cMessage("startRxTimeout");
        inactivityTimer = new cMessage("blockAckInactivityTimer");
        dataLifetimeTimer = new cMessage("dataLifetimeTimer");
        addbaResponseTimer = new cMessage("addbaResponseTimer");
        edca = check_and_cast<Edca *>(getSubmodule("edca"));
        hcca = check_and_cast<Hcca *>(getSubmodule("hcca"));
        tx = check_and_cast<ITx *>(getModuleByPath(par("txModule")));
        rx = check_and_cast<IRx *>(getModuleByPath(par("rxModule")));
        dataAndMgmtRateControl = dynamic_cast<IRateControl *>(getSubmodule("rateControl"));
        originatorBlockAckAgreementPolicy = dynamic_cast<IOriginatorBlockAckAgreementPolicy *>(getSubmodule("originatorBlockAckAgreementPolicy"));
        recipientBlockAckAgreementPolicy = dynamic_cast<IRecipientBlockAckAgreementPolicy *>(getSubmodule("recipientBlockAckAgreementPolicy"));
        rateSelection = check_and_cast<IQosRateSelection *>(getSubmodule("rateSelection"));
        frameSequenceHandler = new FrameSequenceHandler();
        WATCH_EXPR("frameSequenceInfo", getFrameSequenceInfo());
        originatorDataService = check_and_cast<IOriginatorMacDataService *>(getSubmodule(("originatorMacDataService")));
        recipientDataService = check_and_cast<IRecipientQosMacDataService *>(getSubmodule("recipientMacDataService"));
        originatorAckPolicy = check_and_cast<IOriginatorQoSAckPolicy *>(getSubmodule("originatorAckPolicy"));
        originatorAckPolicy->setProbeEligibility([this](InProgressFrames *frames, Tid tid) {
            auto header = makeShared<Ieee80211DataHeader>();
            header->setType(ST_DATA_WITH_QOS);
            header->setTid(tid);
            return edca->getEdcaf(edca->classifyFrame(header))->getInProgressFrames() == frames;
        });
        recipientAckPolicy = check_and_cast<IRecipientQosAckPolicy *>(getSubmodule("recipientAckPolicy"));
        singleProtectionMechanism = check_and_cast<SingleProtectionMechanism *>(getSubmodule("singleProtectionMechanism"));
        rtsProcedure = new RtsProcedure();
        rtsPolicy = check_and_cast<IRtsPolicy *>(getSubmodule("rtsPolicy"));
        recipientAckProcedure = new RecipientAckProcedure();
        ctsProcedure = new CtsProcedure();
        ctsPolicy = check_and_cast<ICtsPolicy *>(getSubmodule("ctsPolicy"));
        if (originatorBlockAckAgreementPolicy && recipientBlockAckAgreementPolicy) {
            recipientBlockAckAgreementHandler = new RecipientBlockAckAgreementHandler();
            originatorBlockAckAgreementHandler = new OriginatorBlockAckAgreementHandler();
            originatorBlockAckProcedure = new OriginatorBlockAckProcedure();
            recipientBlockAckProcedure = new RecipientBlockAckProcedure();
        }
    }
    else if (stage == INITSTAGE_LAST) {
        if (zeroLimitBasicBlockAckAirtimeBound > SIMTIME_ZERO) {
            // A standalone BAR's Duration/ID includes the reply PPDU and its SIFS.
            auto maximumReplyAirtime = SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US) - modeSet->getSifsTime();
            if (zeroLimitBasicBlockAckAirtimeBound > maximumReplyAirtime)
                throw cRuntimeError("zeroLimitBasicBlockAckAirtimeBound must be at most %s s (Duration/ID limit minus SIFS)", maximumReplyAirtime.str().c_str());
        }
        basicBlockAckReqRetryLimit = par("basicBlockAckReqRetryLimit").intValue();
        if (basicBlockAckReqRetryLimit < 0)
            throw cRuntimeError("basicBlockAckReqRetryLimit must be nonnegative");
        if (check_and_cast<IOriginatorQosMacDataService *>(originatorDataService)->hasAMpduAggregation() &&
                dataAndMgmtRateControl && !rx->requiresSecondaryChannelCheck())
            throw cRuntimeError("HT A-MPDU transmission requires fixed DATA rates without a rate-control submodule");
        if (par("isBlockAckSupported").boolValue()) {
            EV_INFO << "Block Ack profile: " << (blockAckVariant == BlockAckVariant::BASIC ? "basic" : "compressed") << endl;
            if (blockAckVariant == BlockAckVariant::COMPRESSED) {
                if (originatorBlockAckAgreementPolicy && originatorBlockAckAgreementPolicy->isDelayedAckPolicySupported())
                    throw cRuntimeError("Compressed Block Ack does not support delayedAckPolicySupported in %s.originatorBlockAckAgreementPolicy", getFullPath().c_str());
                if (recipientBlockAckAgreementPolicy && recipientBlockAckAgreementPolicy->delayedBlockAckPolicySupported())
                    throw cRuntimeError("Compressed Block Ack does not support delayedAckPolicySupported in %s.recipientBlockAckAgreementPolicy", getFullPath().c_str());
                if (!mib->isLocalHtCapable())
                    EV_WARN << "Compressed Block Ack has no usable local HT support; DATA uses Normal Ack. Set blockAckVariant = basic for Basic compatibility.\n";
            }
        }
        simtime_t maxDelay = par("basicBlockAckReqMaxDelay");
        if (maxDelay < SIMTIME_ZERO)
            throw cRuntimeError("basicBlockAckReqMaxDelay must be nonnegative");
        if (originatorBlockAckAgreementHandler && blockAckVariant == BlockAckVariant::BASIC && maxDelay > SIMTIME_ZERO) {
            if (!dynamic_cast<const IBasicBlockAckReqDeadlinePolicy *>(originatorAckPolicy))
                throw cRuntimeError("A positive basicBlockAckReqMaxDelay requires an ACK policy that provides Basic feedback deadlines");
            blockAckReqTimer = new cMessage("blockAckReqDeadline");
            bool airtimeUrgency = par("basicBlockAckAirtimeUrgency").boolValue();
            for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
                auto edcaf = edca->getEdcaf(static_cast<AccessCategory>(ac));
                auto frames = edcaf->getInProgressFrames();
                frames->setBlockAckReqMaxDelay(maxDelay);
                frames->setBasicFeedbackAccessDuration([this, edcaf](const MacAddress& peer, Tid tid) {
                    auto bar = originatorBlockAckProcedure->buildBasicBlockAckReqFrame(peer, tid, SequenceNumberCyclic(0));
                    Packet request("forecast-BAR", bar);
                    request.insertAtBack(makeShared<Ieee80211MacTrailer>());
                    auto mode = rateSelection->computeMode(&request, bar, edcaf->getTxopProcedure());
                    setFrameMode(&request, bar, mode);
                    return edcaf->getAifs() + computeBlockAckExchangeDuration(&request, bar, mode->getDuration(request.getDataLength()));
                });
                if (airtimeUrgency)
                    frames->setBasicFeedbackAirtimeCheck([this, edcaf](Packet *candidate, simtime_t completion, simtime_t expiry) {
                        return canSendBasicFragmentBeforeFeedback(edcaf, candidate, completion, expiry);
                    });
            }
        }
        basicBlockAckIdleGrace = par("basicBlockAckIdleGrace");
        if (basicBlockAckIdleGrace < SIMTIME_ZERO)
            throw cRuntimeError("basicBlockAckIdleGrace must be nonnegative");
        if (originatorBlockAckAgreementHandler && blockAckVariant == BlockAckVariant::BASIC && basicBlockAckIdleGrace > SIMTIME_ZERO)
            basicBlockAckIdleTimer = new cMessage("basicBlockAckIdleGrace");
        // Edca resolves its Edcaf array at the link-layer stage. Install the
        // queue signal listeners after all child initialization has completed.
        auto lifetimeHandler = edca->getLifetimeHandler();
        lifetimeHandler->setDeadlineChangedCallback([this]() { scheduleDataLifetimeTimer(); });
        check_and_cast<OriginatorQosMacDataService *>(originatorDataService)->setLifetimeHandler(
            lifetimeHandler, [this]() { expireDataFrames(); });
        check_and_cast<OriginatorQosMacDataService *>(originatorDataService)->setEligibility(
            [this](const Packet *packet) { return isFrameEligible(packet, false); },
            [this](Packet *packet) { return isAMsduPermitted(packet); },
            [this](const Packet *packet) {
                if (!par("vhtSingleMpdu").boolValue())
                    return B(0);
                auto address = packet->peekAtFront<Ieee80211MacHeader>()->getReceiverAddress();
                return mib->findPeerVhtState(address) ? B(3895) : B(0);
            });
        check_and_cast<IOriginatorQosMacDataService *>(originatorDataService)->setFragmentationPermission([this](Packet *packet) {
            auto data = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
            if (blockAckVariant != BlockAckVariant::COMPRESSED || !data || data->getType() != ST_DATA_WITH_QOS || !originatorBlockAckAgreementHandler)
                return true;
            auto agreement = originatorBlockAckAgreementHandler->getAgreement(data->getReceiverAddress(), data->getTid());
            return !agreement || !agreement->getIsAddbaResponseReceived();
        });
        mib->subscribe(Ieee80211Mib::rateStateChangedSignal, this);
        for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
            edca->getEdcaf(static_cast<AccessCategory>(ac))->setFrameEligibility(
                [this, ac]() { return hasEligibleFrameToTransmit(static_cast<AccessCategory>(ac)); });
            check_and_cast<cModule *>(edca->getEdcaf(static_cast<AccessCategory>(ac))->getPendingQueue())->subscribe(packetDroppedSignal, this);
            auto frames = edca->getEdcaf(static_cast<AccessCategory>(ac))->getInProgressFrames();
            frames->setLifetimeHandler(lifetimeHandler);
            frames->setTransmissionEligibility([this](Packet *packet) { return isFrameEligible(packet, true); });
            frames->subscribe(InProgressFrames::packetDequeuedSignal, this);
        }
    }
}

std::string Hcf::getFrameSequenceInfo() const
{
    if (!frameSequenceHandler->isSequenceRunning())
        return "";
    auto history = frameSequenceHandler->getFrameSequence()->getHistory();
    if (history.length() > 32) {
        history.erase(history.begin(), history.end() - 32);
        history = "..." + history;
    }
    return "Fs: " + history;
}

void Hcf::scheduleDataLifetimeTimer()
{
    Enter_Method("scheduleDataLifetimeTimer");
    std::set<int64_t> referenced;
    for (auto packet : getReferencedDataFrames())
        referenced.insert(packet->getId());
    auto deadline = edca->getLifetimeHandler()->getEarliestDeadline(referenced);
    if (deadline != SIMTIME_MAX)
        deadline = std::max(simTime(), deadline);
    if (dataLifetimeTimer->isScheduled() && dataLifetimeTimer->getArrivalTime() == deadline)
        return;
    cancelEvent(dataLifetimeTimer);
    if (deadline != SIMTIME_MAX)
        scheduleAt(deadline, dataLifetimeTimer);
}

std::set<const Packet *> Hcf::getReferencedDataFrames() const
{
    std::set<const Packet *> frames;
    if (frameSequenceHandler->isSequenceRunning()) {
        auto context = frameSequenceHandler->getContext();
        for (int i = 0; i < context->getNumSteps(); i++) {
            auto step = context->getStep(i);
            if (auto aggregate = dynamic_cast<AmpduTransmitStep *>(step)) {
                for (auto member : aggregate->getPreparedData()->batch->members)
                    if (context->getInProgressFrames()->containsFrame(member))
                        frames.insert(member);
            }
            else if (auto transmit = dynamic_cast<ITransmitStep *>(step))
                frames.insert(transmit->getFrameToTransmit());
            if (auto rts = dynamic_cast<RtsTransmitStep *>(step))
                frames.insert(rts->getProtectedFrame());
        }
    }
    return frames;
}

void Hcf::expireDataFrames(bool preserveSequence)
{
    Enter_Method("expireDataFrames");
    auto handler = edca->getLifetimeHandler();
    if (handler->getNumFrames() == 0)
        return;
    if (dataLifetimeTimer->isScheduled() && dataLifetimeTimer->getArrivalTime() > simTime()) {
        if (preserveSequence)
            return;
        bool expiredReference = false;
        for (auto packet : getReferencedDataFrames())
            expiredReference |= handler->isExpired(packet);
        // A safe boundary needs a queue scan only if it resolves expired referenced DATA.
        if (!expiredReference)
            return;
    }
    std::set<int64_t> referenced;
    if (preserveSequence) {
        for (auto packet : getReferencedDataFrames())
            referenced.insert(packet->getId());
    }
    for (auto id : handler->getExpiredFrameIds(referenced)) {
        auto packet = handler->findFrame(id);
        // A drop notification can retire another due frame through its queue owner.
        if (packet == nullptr)
            continue;
        auto header = packet->peekAtFront<Ieee80211DataHeader>();
        auto edcaf = edca->getEdcaf(edca->classifyFrame(header));
        auto frames = edcaf->getInProgressFrames();
        bool inProgress = frames->containsFrame(packet);
        if (inProgress) {
            edcaf->getAckHandler()->dropFrame(header);
            edcaf->getRecoveryProcedure()->dropFrame(header);
            frames->dropFrame(packet);
        }
        else {
            edcaf->getPendingQueue()->removePacket(packet);
            take(packet);
            handler->forgetFrame(packet->getId());
        }
        PacketDropDetails details;
        details.setReason(LIFETIME_EXPIRED);
        emit(packetDroppedSignal, packet, &details);
        if (inProgress)
            firstDataDiscarded(header);
        if (!inProgress)
            delete packet;
    }
    for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
        auto frames = edca->getEdcaf(static_cast<AccessCategory>(ac))->getInProgressFrames();
        if (!frameSequenceHandler->isSequenceRunning() ||
            frameSequenceHandler->getContext()->getInProgressFrames() != frames)
            frames->clearDroppedFrames();
    }
    scheduleDataLifetimeTimer();
    advanceOriginatorWindows();
}

void Hcf::forEachChild(cVisitor *v)
{
    SimpleModule::forEachChild(v);
    if (frameSequenceHandler != nullptr && frameSequenceHandler->getContext() != nullptr)
        v->visit(const_cast<FrameSequenceContext *>(frameSequenceHandler->getContext()));
}

void Hcf::handleMessage(cMessage *msg)
{
    if (msg == addbaResponseTimer) {
        std::vector<std::pair<MacAddress, Tid>> expired;
        for (const auto& entry : originatorBlockAckAgreementHandler->getProcedures()) {
            if (entry.second.responseDeadline <= simTime())
                expired.push_back(entry.first);
        }
        for (const auto& id : expired)
            beginTeardown(id.first, id.second, true, 39);
        scheduleAddbaResponseTimer();
        updateContention();
    }
    else if (msg == dataLifetimeTimer) {
        expireDataFrames();
        if (!frameSequenceHandler->isSequenceRunning())
            completeTransfers();
        updateAgreementProcedures();
        updateContention();
    }
    else if (msg == blockAckReqTimer) {
        updateContention();
        scheduleBlockAckReqTimer();
    }
    else if (msg == basicBlockAckIdleTimer) {
        if (!frameSequenceHandler->isSequenceRunning()) {
            completeTransfers();
            updateContention();
        }
    }
    else if (msg == startRxTimer) {
        if (!isReceptionInProgress()) {
            frameSequenceHandler->handleStartRxTimeout();
        }
    }
    else if (msg == inactivityTimer) {
        if (originatorBlockAckAgreementHandler && recipientBlockAckAgreementHandler) {
            std::vector<std::tuple<MacAddress, Tid, bool>> expired;
            for (const auto& entry : originatorBlockAckAgreementHandler->getAgreements()) {
                if (entry.second->getIsAddbaResponseReceived() && entry.second->getExpirationTime() <= simTime())
                    expired.push_back({entry.first.first, entry.first.second, true});
            }
            for (const auto& entry : recipientBlockAckAgreementHandler->getAgreements()) {
                if (entry.second->getExpirationTime() <= simTime())
                    expired.push_back({entry.first.first, entry.first.second, false});
            }
            for (const auto& entry : expired)
                beginTeardown(std::get<0>(entry), std::get<1>(entry), std::get<2>(entry), 39);
            scheduleInactivityTimer();
            updateContention();
        }
        else
            throw cRuntimeError("Unknown event");
    }
    else
        throw cRuntimeError("Unknown msg type");
}

void Hcf::refreshDisplay() const
{
    ModeSetModuleBase::refreshDisplay();
    if (frameSequenceHandler->isSequenceRunning()) {
        auto history = frameSequenceHandler->getFrameSequence()->getHistory();
        getDisplayString().setTagArg("tt", 0, ("Fs: " + history).c_str());
    }
    else {
        getDisplayString().removeTag("tt");
    }
}

void Hcf::processUpperFrame(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header)
{
    Enter_Method("processUpperFrame(%s)", packet->getName());
    take(packet);
    EV_INFO << "Processing upper frame: " << packet->getName() << endl;
    // TODO
    // A QoS STA should send individually addressed Management frames that are addressed to a non-QoS STA
    // using the access category AC_BE and shall send all other management frames using the access category
    // AC_VO. A QoS STA that does not send individually addressed Management frames that are addressed to a
    // non-QoS STA using the access category AC_BE shall send them using the access category AC_VO.
    // Management frames are exempted from any and all restrictions on transmissions arising from admission
    // control procedures.
    AccessCategory ac = AccessCategory(-1);
    if (dynamicPtrCast<const Ieee80211MgmtHeader>(header)) // TODO + non-QoS frames
        ac = AccessCategory::AC_VO;
    else if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(header))
        ac = edca->classifyFrame(dataHeader);
    else
        throw cRuntimeError("Unknown message type");
    EV_INFO << "The upper frame has been classified as a " << printAccessCategory(ac) << " frame." << endl;
    auto pendingQueue = edca->getEdcaf(ac)->getPendingQueue();
    if (header->getType() == ST_DATA_WITH_QOS)
        edca->getLifetimeHandler()->registerFrame(packet, ac);
    pendingQueue->enqueuePacket(packet);
    if (!basicBlockAckIdleDeadlines.empty() && header->getType() == ST_DATA_WITH_QOS) {
        auto data = staticPtrCast<const Ieee80211DataHeader>(header);
        auto idle = basicBlockAckIdleDeadlines.find({data->getReceiverAddress(), data->getTid()});
        if (idle != basicBlockAckIdleDeadlines.end() && hasQueuedData(idle->first.first, idle->first.second)) {
            basicBlockAckIdleDeadlines.erase(idle);
            scheduleBasicBlockAckIdleTimer();
        }
    }
    updateAgreementProcedures();
    if (!pendingQueue->isEmpty() && !handlingAgreementAction && hasFrameToTransmit(ac)) {
        auto edcaf = edca->getChannelOwner();
        if (edcaf == nullptr || edcaf->getAccessCategory() != ac) {
            EV_DETAIL << "Requesting channel for access category " << printAccessCategory(ac) << endl;
            edca->requestChannelAccess(ac, this);
        }
    }
}

void Hcf::receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details)
{
    Enter_Method_Silent();
    if (signalID == InProgressFrames::packetDequeuedSignal) {
        Enter_Method("packetDequeued");
        edca->getLifetimeHandler()->forgetFrame(check_and_cast<Packet *>(obj)->getId());
    }
    else if (signalID == packetDroppedSignal) {
        Enter_Method("%s", cComponent::getSignalName(signalID));
        auto packet = check_and_cast<Packet *>(obj);
        edca->getLifetimeHandler()->forgetFrame(packet->getId());
        actionTerminated(packet, false);
        if (packet->findTag<Ieee80211MgmtTransactionTag>() != nullptr) {
            FrameTransmissionDetails transmissionDetails;
            transmissionDetails.setStatus(FRAME_TRANSMISSION_STATUS_DROPPED_BEFORE_TRANSMISSION);
            emit(Ieee80211Mac::frameTransmissionOutcomeSignal, packet, &transmissionDetails);
        }
    }
}

void Hcf::scheduleStartRxTimer(simtime_t timeout)
{
    Enter_Method("scheduleStartRxTimer");
    scheduleAfter(timeout, startRxTimer);
}

void Hcf::scheduleInactivityTimer()
{
    Enter_Method("scheduleInactivityTimer");
    // IEEE Std 802.11-2024, 11.5.4 requires inactivity expiration. HCF reads each role's absolute deadline.
    simtime_t deadline = SIMTIME_MAX;
    if (originatorBlockAckAgreementHandler && recipientBlockAckAgreementHandler)
        deadline = std::min(originatorBlockAckAgreementHandler->computeEarliestExpirationTime(),
            recipientBlockAckAgreementHandler->computeEarliestExpirationTime());
    cancelEvent(inactivityTimer);
    if (deadline != SIMTIME_MAX)
        scheduleAt(std::max(simTime(), deadline), inactivityTimer);
}

void Hcf::scheduleAddbaResponseTimer()
{
    simtime_t deadline = SIMTIME_MAX;
    if (originatorBlockAckAgreementHandler) {
        for (const auto& entry : originatorBlockAckAgreementHandler->getProcedures())
            deadline = std::min(deadline, entry.second.responseDeadline);
    }
    cancelEvent(addbaResponseTimer);
    if (deadline != SIMTIME_MAX)
        scheduleAt(std::max(simTime(), deadline), addbaResponseTimer);
}

void Hcf::scheduleBlockAckReqTimer()
{
    if (!blockAckReqTimer || (blockAckReqTimer->isScheduled() && blockAckReqTimer->getArrivalTime() <= simTime()))
        return;
    auto policy = check_and_cast<const IBasicBlockAckReqDeadlinePolicy *>(originatorAckPolicy);
    simtime_t deadline = SIMTIME_MAX;
    for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
        auto frames = edca->getEdcaf(static_cast<AccessCategory>(ac))->getInProgressFrames();
        deadline = std::min(deadline, policy->getNextBlockAckReqDeadline(frames, originatorBlockAckAgreementHandler));
    }
    if (blockAckReqTimer->isScheduled() && blockAckReqTimer->getArrivalTime() == deadline)
        return;
    cancelEvent(blockAckReqTimer);
    if (deadline != SIMTIME_MAX)
        scheduleAt(deadline, blockAckReqTimer);
}

bool Hcf::isProfileAllowed(MacAddress peer, bool originator) const
{
    auto state = mib->findPeerHtState(peer);
    bool peerHt = state && state->valid && state->negotiatedCapabilities && (originator ? state->negotiatedCapabilities->localTxPeerRx.valid :
        state->negotiatedCapabilities->localRxPeerTx.valid);
    return originator ? originatorBlockAckAgreementPolicy->isProfileAllowed(blockAckVariant, mib->isLocalHtCapable(), peerHt) :
        recipientBlockAckAgreementPolicy->isProfileAllowed(blockAckVariant, mib->isLocalHtCapable(), peerHt);
}

bool Hcf::hasObsoleteActionInFlight(MacAddress peer, Tid tid, bool originator) const
{
    if (finishingSequence || !frameSequenceHandler->isSequenceRunning())
        return false;
    auto context = frameSequenceHandler->getContext();
    for (int i = 0; i < context->getNumSteps(); i++) {
        auto step = dynamic_cast<ITransmitStep *>(context->getStep(i));
        if (!step)
            continue;
        auto packet = step->getFrameToTransmit();
        if (!obsoleteActions.count(packet->getId()))
            continue;
        auto header = packet->peekAtFront<Ieee80211MgmtHeader>();
        if (header->getReceiverAddress() != peer)
            continue;
        if (auto request = dynamicPtrCast<const Ieee80211AddbaRequest>(header)) {
            if (originator && request->getTid() == tid)
                return true;
        }
        else if (auto response = dynamicPtrCast<const Ieee80211AddbaResponse>(header)) {
            if (!originator && response->getTid() == tid)
                return true;
        }
        else if (auto delba = dynamicPtrCast<const Ieee80211Delba>(header)) {
            if (delba->getInitiator() == originator && delba->getTid() == tid)
                return true;
        }
    }
    return false;
}

bool Hcf::isFrameEligible(const Packet *packet, bool numbered) const
{
    if (obsoleteActions.count(packet->getId()))
        return false;
    auto data = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
    if (data && !mib->isAssociatedOperatingChannelApplied())
        return false;
    if (!data || data->getType() != ST_DATA_WITH_QOS || !originatorBlockAckAgreementHandler)
        return true;
    auto peer = data->getReceiverAddress();
    auto tid = data->getTid();
    if (hasObsoleteActionInFlight(peer, tid, true))
        return false;
    const auto& procedures = originatorBlockAckAgreementHandler->getProcedures();
    auto it = procedures.find({peer, tid});
    if (it == procedures.end())
        return true;
    if (it->second.state == IOriginatorBlockAckAgreementHandler::ProcedureState::WAITING_FOR_SUCCESSOR)
        return true;
    return numbered && it->second.state == IOriginatorBlockAckAgreementHandler::ProcedureState::SETUP_INTENT;
}

bool Hcf::isAMsduPermitted(Packet *packet) const
{
    auto data = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
    if (!data || !originatorBlockAckAgreementHandler)
        return true;
    auto agreement = originatorBlockAckAgreementHandler->getAgreement(data->getReceiverAddress(), data->getTid());
    return !agreement || !agreement->getIsAddbaResponseReceived() || agreement->isAMsduPermitted();
}

bool Hcf::hasQueuedData(MacAddress peer, Tid tid) const
{
    queueing::CPacketFilterFunction filter([this, peer, tid](const Packet *packet) {
        auto data = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
        return data && data->getType() == ST_DATA_WITH_QOS && data->getReceiverAddress() == peer && data->getTid() == tid &&
            !edca->getLifetimeHandler()->isExpired(packet);
    });
    // Check the TID's category first. Other categories retain support for custom classification.
    int first = edca->mapTidToAc(tid);
    for (int offset = 0; offset < AC_NUMCATEGORIES; offset++) {
        int ac = (first + offset) % AC_NUMCATEGORIES;
        auto queue = edca->getEdcaf(static_cast<AccessCategory>(ac))->getPendingQueue();
        if (queue->isEmpty())
            continue;
        auto module = dynamic_cast<cModule *>(queue);
        if (queue->canPullPacket(module ? module->gate("out") : nullptr, &filter))
            return true;
    }
    return false;
}

bool Hcf::hasNumberedData(MacAddress peer, Tid tid) const
{
    for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
        auto frames = edca->getEdcaf(static_cast<AccessCategory>(ac))->getInProgressFrames();
        for (int i = 0; i < frames->getLength(); i++) {
            auto data = dynamicPtrCast<const Ieee80211DataHeader>(frames->getFrames(i)->peekAtFront<Ieee80211MacHeader>());
            if (data && data->getReceiverAddress() == peer && data->getTid() == tid)
                return true;
        }
    }
    return false;
}

void Hcf::updateAgreementProcedures()
{
    if (!originatorBlockAckAgreementHandler || updatingProcedures)
        return;
    updatingProcedures = true;
    auto procedures = originatorBlockAckAgreementHandler->getProcedures();
    for (const auto& entry : procedures) {
        auto peer = entry.first.first;
        auto tid = entry.first.second;
        auto state = entry.second.state;
        using State = IOriginatorBlockAckAgreementHandler::ProcedureState;
        bool queued = hasQueuedData(peer, tid);
        // INET setup policy waits for a successor after the first eligible DATA transmission.
        if (state == State::WAITING_FOR_SUCCESSOR) {
            if (!queued)
                continue;
            originatorBlockAckAgreementHandler->beginSetupIntent(peer, tid);
            state = State::SETUP_INTENT;
        }
        if (state == State::SETUP_INTENT) {
            if (!queued)
                originatorBlockAckAgreementHandler->finishProcedure(peer, tid);
            else if (!hasNumberedData(peer, tid) && !hasObsoleteActionInFlight(peer, tid, true)) {
                auto service = check_and_cast<OriginatorQosMacDataService *>(originatorDataService);
                originatorBlockAckAgreementHandler->startSetup(peer, tid, service->getNextSequenceNumber(peer, tid),
                    originatorBlockAckAgreementPolicy, this, service->hasAMsduAggregation());
            }
        }
        else if (state == State::REQUEST_PENDING && !queued) {
            if (entry.second.requestAttempted)
                beginTeardown(peer, tid, true, 37);
            else {
                originatorBlockAckAgreementHandler->finishProcedure(peer, tid);
                retireAgreement(peer, tid, true);
            }
        }
        else if (state == State::RECOVERY_NEEDED && queued)
            beginTeardown(peer, tid, true, 37);
    }
    updatingProcedures = false;
    scheduleAddbaResponseTimer();
}

void Hcf::updateContention()
{
    if (handlingAgreementAction)
        return;
    for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
        auto edcaf = edca->getEdcaf(static_cast<AccessCategory>(ac));
        if (edcaf->isOwning())
            continue;
        if (hasFrameToTransmit(static_cast<AccessCategory>(ac)))
            edcaf->requestChannel(this);
    }
}

void Hcf::advanceOriginatorWindows()
{
    if (!originatorBlockAckAgreementHandler)
        return;
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    for (const auto& entry : originatorBlockAckAgreementHandler->getAgreements()) {
        auto agreement = entry.second;
        if (!agreement->getIsAddbaResponseReceived())
            continue;
        auto next = service->getNextSequenceNumber(entry.first.first, entry.first.second);
        std::vector<SequenceNumberCyclic> unresolvedSequences;
        for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
            auto frames = edca->getEdcaf(static_cast<AccessCategory>(ac))->getInProgressFrames();
            for (int i = 0; i < frames->getLength(); i++) {
                auto data = dynamicPtrCast<const Ieee80211DataHeader>(frames->getFrames(i)->peekAtFront<Ieee80211MacHeader>());
                if (data && data->getType() == ST_DATA_WITH_QOS &&
                    data->getReceiverAddress() == entry.first.first && data->getTid() == entry.first.second)
                    unresolvedSequences.push_back(data->getSequenceNumber());
            }
        }
        // IEEE Std 802.11-2024, 10.25.6.7.1: resolved positions permit transmit-window progress.
        agreement->advanceWindow(next, unresolvedSequences);
    }
    prunePendingBasicBarRetries();
}

void Hcf::prunePendingBasicBarRetries()
{
    for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
        auto edcaf = edca->getEdcaf(static_cast<AccessCategory>(ac));
        auto& retry = edcaf->getPendingBasicBarRetry();
        const auto& request = retry.request;
        if (!request)
            continue;
        auto frames = edcaf->getInProgressFrames();
        auto agreement = originatorBlockAckAgreementHandler->getAgreement(request->getReceiverAddress(), request->getTidInfo());
        bool needed = false;
        if (agreement && agreement->getIsAddbaResponseReceived()) {
            for (int i = 0; i < frames->getLength() && !needed; i++) {
                auto data = dynamicPtrCast<const Ieee80211DataHeader>(frames->getFrames(i)->peekAtFront<Ieee80211MacHeader>());
                if (data && data->getType() == ST_DATA_WITH_QOS && data->getReceiverAddress() == request->getReceiverAddress() &&
                    data->getTid() == request->getTidInfo() && agreement->containsSequence(data->getSequenceNumber()) &&
                    OriginatorBlockAckAgreement::isInBitmap(data->getSequenceNumber(), request->getStartingSequenceNumber()))
                    needed = edcaf->getAckHandler()->getQoSDataAckStatus(data) == QosAckHandler::Status::WAITING_FOR_BLOCK_ACK;
            }
        }
        if (!needed) {
            edcaf->getAckHandler()->processFailedBlockAckReq(request);
            retry = {};
        }
    }
}

void Hcf::completeTransfers()
{
    if (!originatorBlockAckAgreementHandler)
        return;
    std::vector<std::pair<MacAddress, Tid>> completed;
    for (const auto& entry : originatorBlockAckAgreementHandler->getAgreements()) {
        auto agreement = entry.second;
        if (agreement->getIsAddbaResponseReceived() && agreement->getFirstDataTransmitted() &&
            !hasNumberedData(entry.first.first, entry.first.second) && !hasQueuedData(entry.first.first, entry.first.second)) {
            if (!basicBlockAckIdleTimer ||
                basicBlockAckIdleDeadlines.try_emplace(entry.first, simTime() + basicBlockAckIdleGrace).first->second <= simTime())
                completed.push_back(entry.first);
        }
        else
            basicBlockAckIdleDeadlines.erase(entry.first);
    }
    // IEEE Std 802.11-2024, 10.25.4; INET uses the accepted queue predicate at an exchange boundary.
    for (const auto& id : completed) {
        basicBlockAckIdleDeadlines.erase(id);
        beginTeardown(id.first, id.second, true, 37);
    }
    scheduleBasicBlockAckIdleTimer();
}

void Hcf::scheduleBasicBlockAckIdleTimer()
{
    if (!basicBlockAckIdleTimer)
        return;
    simtime_t deadline = SIMTIME_MAX;
    for (const auto& entry : basicBlockAckIdleDeadlines)
        deadline = std::min(deadline, entry.second);
    if (basicBlockAckIdleTimer->isScheduled() && basicBlockAckIdleTimer->getArrivalTime() == deadline)
        return;
    cancelEvent(basicBlockAckIdleTimer);
    if (deadline != SIMTIME_MAX)
        scheduleAt(std::max(simTime(), deadline), basicBlockAckIdleTimer);
}

void Hcf::discardAgreementData(MacAddress peer, Tid tid, bool all, int64_t highestTransmittedDataIndex)
{
    bool cancelledAggregate = false;
    if (frameSequenceHandler->isSequenceRunning()) {
        auto prepared = frameSequenceHandler->getContext()->getQoSContext()->preparedData.get();
        if (prepared) {
            auto header = prepared->frame->peekAtFront<Ieee80211DataHeader>();
            if (header->getReceiverAddress() == peer && header->getTid() == tid) {
                prepared->cancelled = true;
                cancelledAggregate = prepared->batch && tx->cancelPendingAggregate(this);
            }
        }
    }
    for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
        auto edcaf = edca->getEdcaf(static_cast<AccessCategory>(ac));
        auto& retry = edcaf->getPendingBasicBarRetry();
        if (retry.request && retry.request->getReceiverAddress() == peer && retry.request->getTidInfo() == tid)
            retry = {};
        auto frames = edcaf->getInProgressFrames();
        std::vector<Packet *> discard;
        for (int i = 0; i < frames->getLength(); i++) {
            auto packet = frames->getFrames(i);
            auto data = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
            bool transmitted = data && edcaf->getAckHandler()->getQoSDataAckStatus(data) != QosAckHandler::Status::FRAME_NOT_YET_TRANSMITTED;
            // IEEE Std 802.11-2024, 11.5.3.4: the next MPDU must follow the highest transmitted sequence.
            // Include unsent fragments even if ACK processing already removed an earlier fragment.
            // Local allocation indices preserve order across gaps and wire sequence wraparound.
            if (data && data->getReceiverAddress() == peer && data->getTid() == tid &&
                (all || transmitted || (highestTransmittedDataIndex >= 0 &&
                    packet->getTag<Ieee80211DataSequenceTag>()->getAllocationIndex() <= highestTransmittedDataIndex)))
                discard.push_back(packet);
        }
        for (auto packet : discard) {
            auto data = packet->peekAtFront<Ieee80211DataHeader>();
            edcaf->getAckHandler()->dropFrame(data);
            edcaf->getRecoveryProcedure()->dropFrame(data);
            frames->dropFrame(packet);
            PacketDropDetails details;
            details.setReason(OTHER_PACKET_DROP);
            emit(packetDroppedSignal, packet, &details);
        }
        if (all) {
            auto queue = edcaf->getPendingQueue();
            discard.clear();
            for (int i = 0; i < queue->getNumPackets(); i++) {
                auto packet = queue->getPacket(i);
                auto data = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
                if (data && data->getReceiverAddress() == peer && data->getTid() == tid)
                    discard.push_back(packet);
            }
            for (auto packet : discard) {
                queue->removePacket(packet);
                take(packet);
                edca->getLifetimeHandler()->forgetFrame(packet->getId());
                PacketDropDetails details;
                details.setReason(OTHER_PACKET_DROP);
                emit(packetDroppedSignal, packet, &details);
                delete packet;
            }
        }
        if (!frameSequenceHandler->isSequenceRunning() || frameSequenceHandler->getContext()->getInProgressFrames() != frames)
            frames->clearDroppedFrames();
    }
    if (cancelledAggregate)
        aggregateTransmissionCancelled();
}

void Hcf::firstDataDiscarded(const Ptr<const Ieee80211DataHeader>& header)
{
    if (!originatorBlockAckAgreementHandler)
        return;
    auto agreement = originatorBlockAckAgreementHandler->getAgreement(header->getReceiverAddress(), header->getTid());
    if (agreement && agreement->getIsAddbaResponseReceived() && !agreement->getFirstDataTransmitted() &&
        agreement->getStartingSequenceNumber() == header->getSequenceNumber())
        beginTeardown(header->getReceiverAddress(), header->getTid(), true, 37);
}

void Hcf::invalidateActions(MacAddress peer, Tid tid, bool originator)
{
    std::set<int64_t> invalid;
    std::set<int64_t> attempted;
    std::set<int64_t> rtsRecoveryOwned;
    for (auto it = ownedActions.begin(); it != ownedActions.end();) {
        if (it->second.peer == peer && it->second.tid == tid && it->second.originator == originator) {
            invalid.insert(it->first);
            if (it->second.attempted)
                attempted.insert(it->first);
            if (it->second.rtsRecoveryOwned)
                rtsRecoveryOwned.insert(it->first);
            obsoleteActions.insert(it->first);
            it = ownedActions.erase(it);
        }
        else
            ++it;
    }
    for (int ac = 0; ac < AC_NUMCATEGORIES; ac++) {
        auto edcaf = edca->getEdcaf(static_cast<AccessCategory>(ac));
        auto queue = edcaf->getPendingQueue();
        std::vector<Packet *> removed;
        for (int i = 0; i < queue->getNumPackets(); i++) {
            if (invalid.count(queue->getPacket(i)->getId()))
                removed.push_back(queue->getPacket(i));
        }
        for (auto packet : removed) {
            queue->removePacket(packet);
            take(packet);
            obsoleteActions.erase(packet->getId());
            delete packet;
        }
        auto frames = edcaf->getInProgressFrames();
        removed.clear();
        for (int i = 0; i < frames->getLength(); i++) {
            if (invalid.count(frames->getFrames(i)->getId()))
                removed.push_back(frames->getFrames(i));
        }
        for (auto packet : removed) {
            auto header = packet->peekAtFront<Ieee80211DataOrMgmtHeader>();
            edcaf->getAckHandler()->dropFrame(header);
            if (attempted.count(packet->getId()))
                edcaf->getMgmtAndNonQoSRecoveryProcedure()->dropFrame(packet, header);
            if (rtsRecoveryOwned.count(packet->getId()))
                edcaf->getMgmtAndNonQoSRecoveryProcedure()->dropRtsProtectedFrame(header);
            frames->dropFrame(packet);
            if (!frameSequenceHandler->isSequenceRunning() || frameSequenceHandler->getContext()->getInProgressFrames() != frames)
                obsoleteActions.erase(packet->getId());
        }
        if (!frameSequenceHandler->isSequenceRunning() || frameSequenceHandler->getContext()->getInProgressFrames() != frames)
            frames->clearDroppedFrames();
    }
}

TransmitStep *Hcf::getOriginatorTransmitStep() const
{
    if (finishingSequence || originatorTxRequestId == -1 || !frameSequenceHandler->isSequenceRunning())
        return nullptr;
    return dynamic_cast<TransmitStep *>(frameSequenceHandler->getContext()->getLastStep());
}

bool Hcf::withdrawOriginatorTransmission()
{
    if (!tx->cancelPendingTransmission(originatorTxRequestId))
        return false;
    originatorTxRequestId = -1;
    // During submission, transmitFrame reports refusal back to the frame-sequence handler.
    if (submittingOriginatorFrame)
        return false;
    frameSequenceHandler->transmissionWithdrawn();
    return true;
}

void Hcf::retireAgreement(MacAddress peer, Tid tid, bool originator, bool associationReset)
{
    bool retiredOriginatorAgreement = false;
    if (!originator)
        rx->invalidateInterframeHistory();
    if (originator) {
        if (basicBlockAckIdleDeadlines.erase({peer, tid}))
            scheduleBasicBlockAckIdleTimer();
        auto agreement = originatorBlockAckAgreementHandler->detachAgreement(peer, tid);
        invalidateActions(peer, tid, originator);
        discardAgreementData(peer, tid, associationReset, agreement ? agreement->getHighestTransmittedDataIndex() : -1);
        if (agreement) {
            retiredOriginatorAgreement = agreement->getIsAddbaResponseReceived();
            if (retiredOriginatorAgreement)
                emit(blockAckAgreementDeletedSignal, agreement);
            delete agreement;
        }
    }
    else {
        auto agreement = recipientBlockAckAgreementHandler->detachAgreement(peer, tid);
        invalidateActions(peer, tid, originator);
        if (agreement) {
            sendUp(recipientDataService->retireAgreement(agreement, associationReset));
            emit(blockAckAgreementDeletedSignal, agreement);
            delete agreement;
        }
    }
    scheduleInactivityTimer();
    if (retiredOriginatorAgreement) {
        if (auto step = getOriginatorTransmitStep()) {
            auto header = dynamicPtrCast<const Ieee80211DataHeader>(step->getFrameToTransmit()->peekAtFront<Ieee80211MacHeader>());
            // Tx retained the old ACK policy. A later exchange selects the policy again.
            if (header && header->getType() == ST_DATA_WITH_QOS && header->getAckPolicy() == BLOCK_ACK &&
                header->getReceiverAddress() == peer && header->getTid() == tid)
                withdrawOriginatorTransmission();
        }
    }
}

void Hcf::beginTeardown(MacAddress peer, Tid tid, bool originator, int reasonCode)
{
    if (!originatorBlockAckAgreementHandler || !recipientBlockAckAgreementHandler)
        return;
    if (originator) {
        const auto& procedures = originatorBlockAckAgreementHandler->getProcedures();
        auto it = procedures.find({peer, tid});
        if (it != procedures.end() && it->second.state == IOriginatorBlockAckAgreementHandler::ProcedureState::TEARDOWN_PENDING)
            return;
        originatorBlockAckAgreementHandler->beginTeardown(peer, tid);
    }
    else {
        if (recipientBlockAckAgreementHandler->isTeardownPending(peer, tid))
            return;
        recipientBlockAckAgreementHandler->beginTeardown(peer, tid);
    }
    retireAgreement(peer, tid, originator);
    auto delba = makeShared<Ieee80211Delba>();
    delba->setReceiverAddress(peer);
    delba->setTid(tid);
    delba->setInitiator(originator);
    delba->setReasonCode(reasonCode);
    processMgmtFrame(new Packet("Delba", delba), delba);
    scheduleAddbaResponseTimer();
}

void Hcf::actionTerminated(Packet *packet, bool acknowledged)
{
    auto it = ownedActions.find(packet->getId());
    if (it == ownedActions.end())
        return;
    auto action = it->second;
    ownedActions.erase(it);
    if (action.rtsRecoveryOwned)
        edca->getEdcaf(AC_VO)->getMgmtAndNonQoSRecoveryProcedure()->dropRtsProtectedFrame(packet->peekAtFront<Ieee80211DataOrMgmtHeader>());
    if (action.kind == OwnedAction::REQUEST) {
        auto agreement = originatorBlockAckAgreementHandler->getAgreement(action.peer, action.tid);
        if (!agreement || agreement->getIsAddbaResponseReceived())
            return;
        if (acknowledged)
            originatorBlockAckAgreementHandler->acknowledgeRequest(action.peer, action.tid,
                originatorBlockAckAgreementPolicy->computeAddbaFailureTimeout());
        else if (action.attempted)
            // INET recovery policy confirms peer teardown before another setup.
            beginTeardown(action.peer, action.tid, true, 37);
        else {
            originatorBlockAckAgreementHandler->finishProcedure(action.peer, action.tid);
            retireAgreement(action.peer, action.tid, true);
        }
    }
    else if (action.kind == OwnedAction::DELBA) {
        if (action.originator) {
            if (acknowledged)
                originatorBlockAckAgreementHandler->finishProcedure(action.peer, action.tid);
            else {
                // INET recovery policy discards this batch after failed DELBA delivery.
                originatorBlockAckAgreementHandler->failTeardown(action.peer, action.tid);
                discardAgreementData(action.peer, action.tid, true);
            }
        }
        else
            recipientBlockAckAgreementHandler->finishTeardown(action.peer, action.tid);
    }
    scheduleAddbaResponseTimer();
    if (action.kind == OwnedAction::DELBA || (action.kind == OwnedAction::REQUEST && !acknowledged)) {
        updateAgreementProcedures();
        updateContention();
    }
}

void Hcf::resetPeer(MacAddress peer)
{
    Enter_Method("resetPeer");
    aggregateCtsTimings.erase(peer);
    rx->invalidateInterframeHistory();
    if (!originatorBlockAckAgreementHandler)
        return;
    bool previous = handlingAgreementAction;
    handlingAgreementAction = true;
    auto originators = originatorBlockAckAgreementHandler->detachPeer(peer);
    auto recipients = recipientBlockAckAgreementHandler->detachPeer(peer);
    for (int tid = 0; tid < 16; tid++) {
        basicBlockAckIdleDeadlines.erase({peer, tid});
        invalidateActions(peer, tid, true);
        invalidateActions(peer, tid, false);
        discardAgreementData(peer, tid, true);
    }
    scheduleBasicBlockAckIdleTimer();
    bool cancelled = false;
    if (auto step = getOriginatorTransmitStep()) {
        auto context = frameSequenceHandler->getContext();
        auto rts = dynamic_cast<RtsTransmitStep *>(step);
        auto original = rts ? rts->getProtectedFrame() : step->getFrameToTransmit();
        auto header = original->peekAtFront<Ieee80211MacHeader>();
        if (dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header) && header->getReceiverAddress() == peer &&
            !context->getInProgressFrames()->containsFrame(original))
            cancelled = withdrawOriginatorTransmission();
    }
    for (auto agreement : recipients)
        sendUp(recipientDataService->retireAgreement(agreement, true));
    recipientDataService->clearPeer(peer);
    for (auto agreement : originators) {
        if (agreement->getIsAddbaResponseReceived())
            emit(blockAckAgreementDeletedSignal, agreement);
        delete agreement;
    }
    for (auto agreement : recipients) {
        emit(blockAckAgreementDeletedSignal, agreement);
        delete agreement;
    }
    handlingAgreementAction = previous;
    scheduleInactivityTimer();
    scheduleAddbaResponseTimer();
    if (cancelled && !previous)
        updateContention();
}

void Hcf::receiveSignal(cComponent *source, simsignal_t signalID, bool value, cObject *details)
{
    if (signalID != Ieee80211Mib::rateStateChangedSignal)
        return;
    Enter_Method("rateStateChanged");
    // This cleanup prepares Compressed support. Basic agreements do not depend on HT admission state.
    if (blockAckVariant == BlockAckVariant::BASIC || !originatorBlockAckAgreementHandler) {
        if (mib->isBondedTuningApplied())
            updateContention();
        return;
    }
    std::vector<std::tuple<MacAddress, Tid, bool>> retired;
    for (const auto& entry : originatorBlockAckAgreementHandler->getAgreements()) {
        if (!isProfileAllowed(entry.first.first, true))
            retired.push_back({entry.first.first, entry.first.second, true});
    }
    for (const auto& entry : recipientBlockAckAgreementHandler->getAgreements()) {
        if (!isProfileAllowed(entry.first.first, false))
            retired.push_back({entry.first.first, entry.first.second, false});
    }
    for (const auto& entry : retired)
        beginTeardown(std::get<0>(entry), std::get<1>(entry), std::get<2>(entry), 37);
    updateContention();
}

void Hcf::processLowerAggregate(Packet *packet, AmpduReception received)
{
    Enter_Method("processLowerAggregate");
    auto reception = std::move(received);
    take(packet);
    std::unique_ptr<Packet> envelope(packet);
    for (auto& member : reception.members)
        take(member.packet.get());
    if (edca->getChannelOwner() && frameSequenceHandler->isSequenceRunning() &&
        dynamic_cast<IReceiveStep *>(frameSequenceHandler->getContext()->getLastStep())) {
        bool addressed = false;
        for (const auto& member : reception.members)
            addressed |= isForUs(member.packet->peekAtFront<Ieee80211MacHeader>());
        // An aggregate cannot satisfy a control-response step. Resolve an elapsed or addressed wait first.
        if (!startRxTimer->isScheduled() || addressed) {
            frameSequenceHandler->handleStartRxTimeout();
            cancelEvent(startRxTimer);
        }
    }
    if (!reception.anyCorrect || reception.members.empty() || !reception.topology) {
        rx->invalidateInterframeHistory();
        return;
    }
    Ptr<const Ieee80211DataHeader> common;
    // IEEE Std 802.11-2024, 9.7.1 and 10.25.6.5: validate the complete supported context before state changes.
    for (const auto& member : reception.members) {
        auto header = dynamicPtrCast<const Ieee80211DataHeader>(member.packet->peekAtFront<Ieee80211MacHeader>());
        if (!header || header->getType() != ST_DATA_WITH_QOS || header->getAckPolicy() != NORMAL_ACK ||
            header->getTid() < 0 || header->getTid() > 15 || !header->getSequenceNumber().isSpecified() ||
            header->getReceiverAddress().isUnspecified() || header->getReceiverAddress().isMulticast() ||
            header->getTransmitterAddress().isUnspecified() || header->getTransmitterAddress().isMulticast() ||
            header->getFragmentNumber() != 0 || header->getMoreFragments() || header->getDurationField() < SIMTIME_ZERO ||
            (common && (common->getReceiverAddress() != header->getReceiverAddress() ||
                common->getTransmitterAddress() != header->getTransmitterAddress() || common->getTid() != header->getTid() ||
                common->getDurationField() != header->getDurationField()))) {
            rx->invalidateInterframeHistory();
            return;
        }
        common = header;
    }
    if (!isForUs(common) || !recipientBlockAckAgreementHandler) {
        rx->invalidateInterframeHistory();
        return;
    }
    auto agreement = recipientBlockAckAgreementHandler->getAgreement(common->getTid(), common->getTransmitterAddress());
    // ADDBA has no variant field. An active Basic agreement cannot accept an implicit Compressed request.
    if (agreement && (blockAckVariant != BlockAckVariant::COMPRESSED || agreement->getVariant() != BlockAckVariant::COMPRESSED))
        throw cRuntimeError("Block Ack profile conflict at %s: peer=%s TID=%d local=basic received=implicit-compressed; ADDBA does not negotiate the profile. Configure matching blockAckVariant values and start a new run",
                getFullPath().c_str(), common->getTransmitterAddress().str().c_str(), common->getTid());
    // INET policy: implicit DATA without an agreement causes silent discard and no receive state.
    if (!agreement || recipientBlockAckAgreementHandler->isTeardownPending(common->getTransmitterAddress(), common->getTid()) ||
        !isProfileAllowed(common->getTransmitterAddress(), false)) {
        rx->invalidateInterframeHistory();
        return;
    }
    auto topology = std::make_shared<AmpduTopology>(*reception.topology);
    topology->transmitter = common->getTransmitterAddress();
    topology->receiver = common->getReceiverAddress();
    topology->tid = common->getTid();
    BlockAckReceiveContext context;
    auto interval = packet->findTag<Ieee80211InterframeInd>();
    if (interval)
        context = interval->getBlockAckContext();
    context.aggregate = topology;
    recipientBlockAckAgreementHandler->implicitBlockAckRequested(common, this);
    for (auto& member : reception.members) {
        auto header = member.packet->peekAtFront<Ieee80211DataHeader>();
        context.memberOffset = member.offset;
        context.firstMember = false;
        for (const auto& position : topology->members) {
            if (position.offset == member.offset) {
                context.firstMember = position.first;
                break;
            }
        }
        take(member.packet.get());
        emit(packetReceivedFromPeerSignal, member.packet.get());
        sendUp(recipientDataService->dataFrameReceived(member.packet.release(), header,
                recipientBlockAckAgreementHandler, false, &context));
    }
    sendImplicitBlockAck(packet, common, agreement);
}

static void setDataResponseBandwidth(Packet *response, const Packet *data)
{
    auto receptionMode = data->findTag<Ieee80211ModeInd>();
    auto channel = data->findTag<Ieee80211ChannelInd>();
    if (receptionMode && channel) {
        Hz width = receptionMode->getMode()->getDataMode()->getBandwidth();
        if (width > MHz(20) && width <= channel->getChannel()->getOperatingWidth())
            response->addTagIfAbsent<SignalBandReq>()->setBandwidth(width);
    }
}

void Hcf::sendImplicitBlockAck(Packet *envelope, const Ptr<const Ieee80211DataHeader>& header,
        RecipientBlockAckAgreement *agreement)
{
    auto mode = rateSelection->computeCompressedBlockAckResponseMode(envelope->getTag<Ieee80211ModeInd>()->getMode());
    auto response = recipientBlockAckProcedure->buildCompressedBlockAck(header->getTransmitterAddress(), header->getTid(), agreement);
    response->setDurationField(encodeDuration(std::max(SIMTIME_ZERO,
        header->getDurationField() - modeSet->getSifsTime() - mode->getDuration(LENGTH_COMPRESSED_BLOCKACK)), false));
    auto packet = new Packet("ImplicitBlockAck", response);
    packet->insertAtBack(makeShared<Ieee80211MacTrailer>());
    setFrameMode(packet, response, mode);
    setDataResponseBandwidth(packet, envelope);
    tx->transmitFrame(packet, response, modeSet->getSifsTime(), false, this);
    delete packet;
}

void Hcf::processLowerFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header)
{
    Enter_Method("processLowerFrame(%s)", packet->getName());
    take(packet);
    if (auto bar = dynamicPtrCast<const Ieee80211BlockAckReq>(header)) {
        if (!validateBlockAckRequest(packet, bar)) {
            rx->invalidateInterframeHistory();
            delete packet;
            return;
        }
    }
    auto interframeInd = packet->findTag<Ieee80211InterframeInd>();
    bool interframe = interframeInd && interframeInd->getRelated();
    BlockAckReceiveContext receiveContext;
    if (interframeInd)
        receiveContext = interframeInd->getBlockAckContext();
    EV_INFO << "Processing lower frame: " << packet->getName() << endl;
    auto edcaf = edca->getChannelOwner();
    auto action = dynamicPtrCast<const Ieee80211ActionFrame>(header);
    bool blockAckAction = dynamicPtrCast<const Ieee80211AddbaRequest>(header) ||
        dynamicPtrCast<const Ieee80211AddbaResponse>(header) || dynamicPtrCast<const Ieee80211Delba>(header);
    if (action && blockAckAction && isForUs(header) && edcaf && frameSequenceHandler->isSequenceRunning() &&
        dynamic_cast<IReceiveStep *>(frameSequenceHandler->getContext()->getLastStep())) {
        handlingAgreementAction = true;
        emit(packetReceivedFromPeerSignal, packet);
        std::unique_ptr<Packet> responseSource(packet->dup());
        auto accepted = recipientDataService->managementFrameReceived(packet, action);
        for (auto frame : accepted) {
            take(frame);
            dispatchAgreementAction(frame->peekAtFront<Ieee80211MgmtHeader>());
        }
        frameSequenceHandler->interruptFrameSequence();
        recipientAckProcedure->processReceivedFrame(responseSource.get(), action, check_and_cast<IRecipientAckPolicy *>(recipientAckPolicy), this);
        for (auto frame : accepted)
            delete frame;
        handlingAgreementAction = false;
        updateAgreementProcedures();
        updateContention();
        return;
    }
    if (edcaf && frameSequenceHandler->isSequenceRunning()) {
        // TODO always call processResponse?
        if ((!isForUs(header) && !startRxTimer->isScheduled()) || isForUs(header)) {
            frameSequenceHandler->processResponse(packet);
            // Only cancel RxTimer when the current running sequence has been handled by frameSequenceHandler->processResponse().
            // If the received frame is not for us, we are still waiting to receive our ACK. In that case, don't cancel the timer.
            // Otherwise, current frame sequence stucks in RX step and runs longer than intendeed, preventing sequence from
            // another access category (AC) to start running (RuntimeError("Channel access granted while a frame sequence is running")).
            cancelEvent(startRxTimer);
        }
        else {
            EV_INFO << "This frame is not for us" << std::endl;
            PacketDropDetails details;
            details.setReason(NOT_ADDRESSED_TO_US);
            emit(packetDroppedSignal, packet, &details);
            delete packet;
        }
    }
    else if (hcca->isOwning())
        throw cRuntimeError("Hcca is unimplemented!");
    else if (isForUs(header))
        recipientProcessReceivedFrame(packet, header, interframe, &receiveContext);
    else {
        EV_INFO << "This frame is not for us" << std::endl;
        PacketDropDetails details;
        details.setReason(NOT_ADDRESSED_TO_US);
        emit(packetDroppedSignal, packet, &details);
        delete packet;
    }
}

bool Hcf::validateBlockAckRequest(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& bar) const
{
    // IEEE Std 802.11-2024, 9.3.1.7.2: the supported Compressed BAR has a zero Fragment Number.
    auto basic = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(bar);
    auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(bar);
    auto tid = basic ? basic->getTidInfo() : compressed ? compressed->getTidInfo() : -1;
    bool valid = basic || compressed;
    if (basic)
        valid &= basic->getFragmentNumber() == 0 && !basic->getMultiTid() && !basic->getCompressedBitmap() &&
            basic->getStartingSequenceNumber().isSpecified() && (basic->getReserved() & 3) == 0;
    if (compressed)
        valid &= compressed->getFragmentNumber() == 0 && !compressed->getMultiTid() && compressed->getCompressedBitmap() &&
            compressed->getStartingSequenceNumber().isSpecified();
    if (!valid || tid < 0 || tid > 15 || bar->getChunkLength() != LENGTH_BLOCKACKREQ - B(4) ||
        packet->getDataLength() != LENGTH_BLOCKACKREQ || bar->getTransmitterAddress().isUnspecified() ||
        bar->getTransmitterAddress().isMulticast() || bar->getReceiverAddress().isUnspecified() || bar->getReceiverAddress().isMulticast())
        return false;
    auto agreement = recipientBlockAckAgreementHandler ?
        recipientBlockAckAgreementHandler->getAgreement(tid, bar->getTransmitterAddress()) : nullptr;
    // ADDBA has no variant field. INET stops before any protocol update for an active conflicting profile.
    if (bar->getReceiverAddress() == mac->getAddress() && agreement && bool(compressed) != (blockAckVariant == BlockAckVariant::COMPRESSED))
        throw cRuntimeError("Block Ack profile conflict at %s: peer=%s TID=%d local=%s received=%s; ADDBA does not negotiate the profile. Configure matching blockAckVariant values and start a new run",
            getFullPath().c_str(), bar->getTransmitterAddress().str().c_str(), tid,
            blockAckVariant == BlockAckVariant::COMPRESSED ? "compressed" : "basic", compressed ? "compressed" : "basic");
    return true;
}

void Hcf::channelGranted(IChannelAccess *channelAccess)
{
    Enter_Method("channelGranted");
    auto edcaf = check_and_cast<Edcaf *>(channelAccess);
    if (edcaf) {
        AccessCategory ac = edcaf->getAccessCategory();
        EV_DETAIL << "Channel access granted to the " << printAccessCategory(ac) << " queue" << std::endl;
        edcaf->getTxopProcedure()->startTxop(ac);
        auto internallyCollidedEdcafs = edca->getInternallyCollidedEdcafs();
        if (internallyCollidedEdcafs.size() > 0) {
            EV_INFO << "Internal collision happened with the following queues:" << std::endl;
            handleInternalCollision(internallyCollidedEdcafs);
            emit(edcaCollisionDetectedSignal, (unsigned long)internallyCollidedEdcafs.size());
        }
        // DATA can expire while the EDCAF waits for its previously requested grant.
        if (!hasFrameToTransmit(ac)) {
            edcaf->releaseChannel(this);
            edcaf->getTxopProcedure()->endTxop();
            mac->sendDownPendingRadioConfigMsg();
            return;
        }
        openingBondedExchangeWidth = Hz(NaN);
        if (rx->requiresSecondaryChannelCheck()) {
            openingBondedExchangeWidth = MHz(20);
            auto frames = edcaf->getInProgressFrames();
            auto txop = edcaf->getTxopProcedure();
            bool barDue = edcaf->getPendingBasicBarRetry().request ||
                    (originatorBlockAckAgreementHandler && originatorAckPolicy->isBlockAckReqNeeded(frames, txop, originatorBlockAckAgreementHandler));
            auto candidate = barDue ? nullptr : frames->peekFrameToTransmit();
            auto header = candidate ? dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(candidate->peekAtFront<Ieee80211MacHeader>()) : nullptr;
            if (header) {
                auto mode = rateSelection->computeMode(candidate, header, txop);
                openingBondedExchangeWidth = mode->getDataMode()->getBandwidth();
                if (!rx->secondaryChannelsIdle(mode->getDataMode()->getBandwidth(), modeSet->getSifsTime() + modeSet->getSlotTime())) {
                    edcaf->releaseChannel(this);
                    txop->endTxop();
                    edcaf->requestChannel(this);
                    return;
                }
            }
        }
        // Preserve same-time collision accounting before the shared contention gate changes.
        rx->setContentionBlocked(true);
        startFrameSequence(ac);
    }
    else
        throw cRuntimeError("Channel access granted but channel owner not found!");
}

FrameSequenceContext *Hcf::buildContext(AccessCategory ac)
{
    auto edcaf = edca->getEdcaf(ac);
    auto qosContext = new QoSContext(originatorAckPolicy, originatorBlockAckProcedure, originatorBlockAckAgreementHandler, edcaf->getTxopProcedure(), blockAckVariant);
    qosContext->prepareData = [this](FrameSequenceContext *context) { return prepareDataTransmission(context); };
    qosContext->exchangeWidth = openingBondedExchangeWidth;
    if (!std::isnan(openingBondedExchangeWidth.get())) {
        auto txop = edcaf->getTxopProcedure();
        auto width = openingBondedExchangeWidth;
        qosContext->continuationWidthAllowed = [this, txop, width](Packet *candidate) {
            auto header = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(candidate->peekAtFront<Ieee80211MacHeader>());
            return header && rateSelection->computeMode(candidate, header, txop)->getDataMode()->getBandwidth() == width;
        };
    }
    return new FrameSequenceContext(mac->getAddress(), modeSet, edcaf->getInProgressFrames(), rtsProcedure, rtsPolicy, nullptr, qosContext);
}

void Hcf::startFrameSequence(AccessCategory ac)
{
    auto context = buildContext(ac);
    auto qos = context->getQoSContext();
    std::swap(qos->openingBasicBarRetry, edca->getEdcaf(ac)->getPendingBasicBarRetry());
    if (originatorBlockAckAgreementHandler && blockAckVariant == BlockAckVariant::BASIC &&
        qos->txopProcedure->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION && qos->txopProcedure->getLimit() > 0 &&
        dynamic_cast<IBasicBlockAckDataPreparation *>(originatorDataService) &&
        dynamic_cast<const IBasicBlockAckDataPreview *>(originatorAckPolicy)) {
        qos->basicOpeningFits = [this, context, txop = qos->txopProcedure](Packet *packet) {
            auto header = packet->peekAtFront<Ieee80211DataHeader>();
            auto mode = rateSelection->computeMode(packet, header, txop);
            return computeMpduDuration(mode, packet->getDataLength()) <=
                computeBasicOpeningDataBudget(context, header, mode->getDataMode()->getBandwidth());
        };
        if (!qos->openingBasicBarRetry.request &&
            !originatorAckPolicy->isBlockAckReqNeeded(context->getInProgressFrames(), qos->txopProcedure, originatorBlockAckAgreementHandler))
            prepareBasicOpeningData(context);
    }
    frameSequenceHandler->startFrameSequence(new HcfFs(), context, this);
}

Hz Hcf::getBondedRtsWidthLimit(Hz dataWidth) const
{
    return rx->requiresSecondaryChannelCheck() ? dataWidth : Hz(NaN);
}

simtime_t Hcf::computeBasicOpeningDataBudget(const FrameSequenceContext *context, const Ptr<const Ieee80211DataHeader>& data, Hz dataWidth)
{
    auto txop = context->getQoSContext()->txopProcedure;
    Packet request("forecast-RTS", rtsProcedure->buildRtsFrame(data));
    request.insertAtBack(makeShared<Ieee80211MacTrailer>());
    auto rts = request.peekAtFront<Ieee80211RtsFrame>();
    auto mode = rateSelection->computeRtsMode(&request, rts, txop, getBondedRtsWidthLimit(dataWidth));
    setFrameMode(&request, rts, mode);
    auto ctsMode = rateSelection->computeResponseCtsFrameMode(&request, rts, ResponseQueryRole::PREDICT);
    auto reservation = std::min(SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US),
        txop->getRemaining() - mode->getDuration(request.getDataLength()));
    return reservation.trunc(SIMTIME_US) -
        singleProtectionMechanism->computeDurationField(rts, ctsMode->getDuration(LENGTH_CTS), SIMTIME_ZERO, false);
}

std::unique_ptr<PreparedQosData> Hcf::prepareBasicSizedData(queueing::IPacketQueue *queue, bool allowAggregation,
        const Ptr<const Ieee80211DataHeader>& header, const std::function<bool(b)>& fits,
        const std::function<bool(Packet *)>& eligible)
{
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    auto preparation = check_and_cast<IBasicBlockAckDataPreparation *>(service);
    auto ackPreview = check_and_cast<const IBasicBlockAckDataPreview *>(originatorAckPolicy);
    if (ackPreview->supportsBlockAckPolicyLengthPreview()) {
        auto fitsByLength = [&](b length) {
            return ackPreview->isBlockAckPolicyEligibleFrame(length, header) && fits(length);
        };
        return preparation->prepareFrame(queue, allowAggregation, fitsByLength);
    }

    // A derived policy may use packet contents in its original eligibility method.
    // Only the materialized candidate can be checked against that virtual method.
    auto candidate = preparation->prepareFrame(queue, allowAggregation, fits);
    while (candidate && candidate->aggregate && !eligible(candidate->packet.get())) {
        auto rejectedLength = candidate->packet->getDataLength();
        auto shorterPrefixFits = [&](b length) { return length < rejectedLength && fits(length); };
        candidate = preparation->prepareFrame(queue, allowAggregation, shorterPrefixFits);
        if (candidate && candidate->aggregate && candidate->packet->getDataLength() >= rejectedLength)
            return service->prepareFrame(queue, false);
    }
    return candidate;
}

void Hcf::prepareBasicOpeningData(const FrameSequenceContext *context)
{
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    auto preparation = check_and_cast<IBasicBlockAckDataPreparation *>(service);
    auto frames = context->getInProgressFrames();
    auto candidate = frames->peekFrameToTransmit();
    if (!service->hasAMsduAggregation() || !candidate || frames->containsFrame(candidate))
        return;
    auto header = dynamicPtrCast<const Ieee80211DataHeader>(candidate->peekAtFront<Ieee80211MacHeader>());
    if (!header || header->getType() != ST_DATA_WITH_QOS || header->getReceiverAddress().isMulticast())
        return;
    auto agreement = originatorBlockAckAgreementHandler->getAgreement(header->getReceiverAddress(), header->getTid());
    if (!agreement || !agreement->getIsAddbaResponseReceived() || !agreement->isAMsduPermitted() ||
        !agreement->containsSequence(frames->getCandidateSequenceNumber(candidate)))
        return;
    auto owner = edca->getChannelOwner();
    auto queue = owner->getPendingQueue();
    auto qos = context->getQoSContext();
    auto sourceId = candidate->getId();
    if (owner->isBasicOpeningDeferred(sourceId)) {
        // Retry this head alone. RTS admission checks its complete corrected reservation.
        auto single = service->prepareFrame(queue, false);
        if (single && single->sourceIds.front() == sourceId &&
            originatorAckPolicy->computeAckPolicy(single->packet.get(), single->packet->peekAtFront<Ieee80211DataHeader>(), agreement) == BLOCK_ACK)
            qos->openingBasicData = std::move(single);
        return;
    }
    auto mode = rateSelection->computeMode(candidate, header, qos->txopProcedure);
    auto budget = computeBasicOpeningDataBudget(context, header, mode->getDataMode()->getBandwidth());
    auto minimum = mode->getDuration(candidate->getDataLength());
    budget = leaveBasicFeedbackAirtime(context, candidate, budget, minimum, simTime() + minimum, nullptr);
    auto fits = [mode, budget](b length) {
        return mode->getDuration(length) <= budget;
    };
    auto eligible = [&](Packet *packet) {
        return originatorAckPolicy->isBlockAckPolicyEligibleFrame(packet, packet->peekAtFront<Ieee80211DataHeader>());
    };
    auto preview = prepareBasicSizedData(queue, true, header, fits, eligible);
    if (!preview)
        return;
    if (preview->aggregate) {
        auto data = preview->packet->peekAtFront<Ieee80211DataHeader>();
        if (originatorAckPolicy->computeAckPolicy(preview->packet.get(), data, agreement) == BLOCK_ACK &&
            qos->basicOpeningFits(preview->packet.get())) {
            qos->openingBasicData = std::move(preview);
            return;
        }
        // The Normal Ack path needs an owned MPDU. Leave the rest of this prefix queued.
        preview = service->prepareFrame(queue, false);
        if (!preview)
            return;
    }
    auto extracted = preparation->commitBasicFrames(*preview);
    if (extracted) {
        for (auto frame : *extracted)
            frames->adoptPreparedFrame(frame);
    }
}

Packet *Hcf::commitBasicOpeningData(const FrameSequenceContext *context, bool receivedCts)
{
    auto qos = context->getQoSContext();
    const auto& opening = qos->openingBasicData;
    auto frames = context->getInProgressFrames();
    auto candidate = frames->peekFrameToTransmit();
    if (!candidate || candidate->getId() != opening->sourceIds.front())
        return nullptr;
    auto candidateId = candidate->getId();
    auto header = candidate->peekAtFront<Ieee80211DataHeader>();
    auto agreement = qos->blockAckAgreementHandler->getAgreement(header->getReceiverAddress(), header->getTid());
    if (!agreement || !agreement->getIsAddbaResponseReceived())
        return nullptr;
    auto mode = rateSelection->computeMode(candidate, header, qos->txopProcedure);
    auto ifs = receivedCts ? modeSet->getSifsTime() : SIMTIME_ZERO;
    // IEEE Std 802.11-2024, 9.2.5.2(a) and 10.23.2.9: the CTS reservation and positive TXOP must cover SIFS and DATA.
    auto budget = qos->txopProcedure->getRemaining() - ifs;
    if (receivedCts) {
        auto cts = check_and_cast<IReceiveStep *>(context->getLastStep())->getReceivedFrame()->peekAtFront<Ieee80211CtsFrame>();
        budget = std::min(budget, cts->getDurationField() - ifs);
    }
    auto fits = [&](b length) {
        return length <= opening->packet->getDataLength() && mode->getDuration(length) <= budget;
    };
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    auto preparation = check_and_cast<IBasicBlockAckDataPreparation *>(service);
    // A failed RTS has no transmitted aggregate. Charge its first MSDU and leave the remaining sources queued.
    auto eligible = [&](Packet *packet) {
        return originatorAckPolicy->isBlockAckPolicyEligibleFrame(packet, packet->peekAtFront<Ieee80211DataHeader>());
    };
    auto selected = prepareBasicSizedData(opening->queue, receivedCts && opening->aggregate, header, fits, eligible);
    if (selected && selected->aggregate && !service->isPreparationValid(*selected, simTime() + ifs))
        selected = service->prepareFrame(opening->queue, false);
    if (!selected || selected->sourceIds.front() != candidateId || !service->isPreparationValid(*selected, simTime() + ifs))
        return nullptr;
    auto data = selected->packet->peekAtFront<Ieee80211DataHeader>();
    if (originatorAckPolicy->computeAckPolicy(selected->packet.get(), data, agreement) != BLOCK_ACK)
        return nullptr;
    if (receivedCts && mode->getDuration(selected->packet->getDataLength()) > budget) {
        auto received = check_and_cast<IReceiveStep *>(context->getLastStep())->getReceivedFrame();
        auto indication = received->findTag<Ieee80211ModeInd>();
        auto rts = check_and_cast<RtsTransmitStep *>(context->getStepBeforeLast());
        auto ctsDuration = indication ? indication->getMode()->getDuration(LENGTH_CTS) : simTime() - rts->getPpduEnd() - ifs;
        edca->getChannelOwner()->deferBasicOpening(candidateId, ctsDuration);
        return nullptr;
    }
    auto extracted = preparation->commitBasicFrames(*selected);
    if (!extracted)
        return nullptr;
    auto packet = extracted->front();
    auto updated = packet->removeAtFront<Ieee80211DataHeader>();
    updated->setAckPolicy(BLOCK_ACK);
    packet->insertAtFront(updated);
    setFrameMode(packet, updated, mode);
    for (auto frame : *extracted)
        frames->adoptPreparedFrame(frame);
    return packet;
}

simtime_t Hcf::leaveBasicFeedbackAirtime(const FrameSequenceContext *context, Packet *candidate,
        simtime_t budget, simtime_t minimumDataAirtime, simtime_t completion, Packet *precedingData)
{
    auto qos = context->getQoSContext();
    auto policy = check_and_cast<const IBasicBlockAckDataPreview *>(originatorAckPolicy);
    auto [peer, sequence, tid] = policy->computeBlockAckReqParametersForPreview(
        context->getInProgressFrames(), qos->blockAckAgreementHandler, candidate, precedingData, completion);
    if (tid == -1)
        return budget;
    auto bar = originatorBlockAckProcedure->buildBasicBlockAckReqFrame(peer, tid, sequence);
    Packet request("forecast-BAR", bar);
    request.insertAtBack(makeShared<Ieee80211MacTrailer>());
    auto mode = rateSelection->computeMode(&request, bar, qos->txopProcedure);
    setFrameMode(&request, bar, mode);
    auto feedback = encodeDuration(modeSet->getSifsTime() +
        computeBlockAckExchangeDuration(&request, bar, mode->getDuration(request.getDataLength())), false);
    return minimumDataAirtime + feedback <= budget ? budget - feedback : budget;
}

void Hcf::frameSequenceStarted()
{
    Enter_Method("frameSequenceStarted");
    emit(IFrameSequenceHandler::frameSequenceStartedSignal, frameSequenceHandler->getContext());
}

void Hcf::handleInternalCollision(std::vector<Edcaf *> internallyCollidedEdcafs)
{
    for (auto edcaf : internallyCollidedEdcafs) {
        AccessCategory ac = edcaf->getAccessCategory();
        auto dataRecoveryProcedure = edcaf->getRecoveryProcedure();
        if (edcaf->getPendingBasicBarRetry().request ||
            originatorAckPolicy->isBlockAckReqNeeded(edcaf->getInProgressFrames(), edcaf->getTxopProcedure(), originatorBlockAckAgreementHandler)) {
            dataRecoveryProcedure->edcaTransmissionFailed();
            edcaf->requestChannel(this);
            continue;
        }
        auto frames = edcaf->getInProgressFrames();
        Packet *internallyCollidedFrame = nullptr;
        bool scopedQueuedData = false;
        if (blockAckVariant == BlockAckVariant::COMPRESSED && originatorBlockAckAgreementHandler) {
            auto candidate = frames->peekFrameToTransmit();
            auto data = candidate ? dynamicPtrCast<const Ieee80211DataHeader>(candidate->peekAtFront<Ieee80211MacHeader>()) : nullptr;
            auto agreement = data ? originatorBlockAckAgreementHandler->getAgreement(data->getReceiverAddress(), data->getTid()) : nullptr;
            if (data && data->getType() == ST_DATA_WITH_QOS && !data->getReceiverAddress().isMulticast() &&
                agreement && agreement->getIsAddbaResponseReceived() && !frames->containsFrame(candidate)) {
                scopedQueuedData = true;
                // Collision recovery needs a numbered frame, but it must not form an unadmitted aggregate.
                auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
                auto prepared = service->prepareFrame(edcaf->getPendingQueue(), false);
                if (prepared) {
                    auto selected = prepared->packet->peekAtFront<Ieee80211DataHeader>();
                    if (selected->getReceiverAddress() == data->getReceiverAddress() && selected->getTid() == data->getTid())
                        internallyCollidedFrame = service->commitPreparedFrame(*prepared);
                }
                if (internallyCollidedFrame)
                    frames->adoptPreparedFrame(internallyCollidedFrame);
            }
        }
        if (!internallyCollidedFrame && !scopedQueuedData)
            internallyCollidedFrame = frames->getFrameToTransmit();
        if (internallyCollidedFrame == nullptr)
            continue;
        auto internallyCollidedHeader = internallyCollidedFrame->peekAtFront<Ieee80211DataOrMgmtHeader>();
        EV_INFO << printAccessCategory(ac) << " (" << internallyCollidedFrame->getName() << ")" << endl;
        bool retryLimitReached = false;
        if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(internallyCollidedHeader)) { // TODO QoSDataFrame
            dataRecoveryProcedure->dataFrameTransmissionFailed(internallyCollidedFrame, dataHeader);
            retryLimitReached = dataRecoveryProcedure->isRetryLimitReached(internallyCollidedFrame, dataHeader);
        }
        else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(internallyCollidedHeader)) {
            edcaf->getMgmtAndNonQoSRecoveryProcedure()->dataOrMgmtFrameTransmissionFailed(internallyCollidedFrame, mgmtHeader, edcaf->getStationRetryCounters());
            retryLimitReached = edcaf->getMgmtAndNonQoSRecoveryProcedure()->isRetryLimitReached(internallyCollidedFrame, mgmtHeader);
        }
        else // TODO + NonQoSDataFrame
            throw cRuntimeError("Unknown frame");
        if (retryLimitReached) {
            EV_DETAIL << "The frame has reached its retry limit. Dropping it" << std::endl;
            if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(internallyCollidedHeader))
                dataRecoveryProcedure->retryLimitReached(internallyCollidedFrame, dataHeader);
            else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(internallyCollidedHeader))
                edcaf->getMgmtAndNonQoSRecoveryProcedure()->retryLimitReached(internallyCollidedFrame, mgmtHeader);
            else ; // TODO + NonQoSDataFrame
            edcaf->getInProgressFrames()->dropFrame(internallyCollidedFrame);
            edcaf->getAckHandler()->dropFrame(internallyCollidedHeader);
            PacketDropDetails details;
            details.setReason(RETRY_LIMIT_REACHED);
            details.setLimit(-1); // TODO
            emit(packetDroppedSignal, internallyCollidedFrame, &details);
            emit(linkBrokenSignal, internallyCollidedFrame);
            if (dynamicPtrCast<const Ieee80211MgmtHeader>(internallyCollidedHeader)) {
                FrameTransmissionDetails transmissionDetails;
                transmissionDetails.setStatus(FRAME_TRANSMISSION_STATUS_RETRY_LIMIT_REACHED);
                emit(Ieee80211Mac::frameTransmissionOutcomeSignal, internallyCollidedFrame, &transmissionDetails);
            }
            else if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(internallyCollidedHeader))
                firstDataDiscarded(dataHeader);
            if (hasFrameToTransmit(ac))
                edcaf->requestChannel(this);
        }
        else
            edcaf->requestChannel(this);
    }
}

/*
 * TODO  If a PHY-RXSTART.indication primitive does not occur during the ACKTimeout interval,
 * the STA concludes that the transmission of the MPDU has failed, and this STA shall invoke its
 * backoff procedure **upon expiration of the ACKTimeout interval**.
 */

void Hcf::frameSequenceFinished()
{
    Enter_Method("frameSequenceFinished");
    cancelEvent(startRxTimer);
    finishingSequence = true;
    emit(IFrameSequenceHandler::frameSequenceFinishedSignal, frameSequenceHandler->getContext());
    auto edcaf = edca->getChannelOwner();
    if (edcaf) {
        auto context = frameSequenceHandler->getContext();
        auto lastStep = context->getLastStep();
        const auto& openingRetry = context->getQoSContext()->openingBasicBarRetry;
        if (!lastStep && openingRetry.request)
            edcaf->getAckHandler()->processFailedBlockAckReq(openingRetry.request);
        if (lastStep && lastStep->getCompletion() == IFrameSequenceStep::Completion::ACCEPTED) {
            auto receiveStep = dynamic_cast<IReceiveStep *>(lastStep);
            auto transmitStep = check_and_cast<ITransmitStep *>(receiveStep ? context->getStepBeforeLast() : lastStep);
            bool aggregateCompleted = dynamic_cast<AmpduTransmitStep *>(transmitStep) != nullptr;
            Ptr<const Ieee80211MacHeader> transmitted;
            if (!aggregateCompleted)
                transmitted = transmitStep->getFrameToTransmit()->peekAtFront<Ieee80211MacHeader>();
            bool rtsCompleted = transmitted && transmitted->getType() == ST_RTS && receiveStep &&
                receiveStep->getReceivedFrame()->peekAtFront<Ieee80211MacHeader>()->getType() == ST_CTS;
            if (aggregateCompleted || dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(transmitted) || dynamicPtrCast<const Ieee80211BlockAckReq>(transmitted) || rtsCompleted)
                // IEEE Std 802.11-2024, 10.23.2.2(b): the final successful PPDU may be RTS when DATA is refused.
                // Select the next backoff at CWmin. RX keeps the countdown frozen until TXNAV expires.
                edcaf->getRecoveryProcedure()->txopCompleted();
        }
        // The context still owns references. dropFrame defers deletion until context disposal.
        expireDataFrames(false);
        advanceOriginatorWindows();
        completeTransfers();
        updateAgreementProcedures();
        bool startContention = !handlingAgreementAction && hasFrameToTransmit();
        edcaf->releaseChannel(this);
        mac->sendDownPendingRadioConfigMsg(); // TODO review
        edcaf->getTxopProcedure()->endTxop();
        rx->setContentionBlocked(false);
        if (startContention)
            edcaf->requestChannel(this);
    }
    else if (hcca->isOwning()) {
        hcca->releaseChannel(this);
        mac->sendDownPendingRadioConfigMsg(); // TODO review
        throw cRuntimeError("Hcca is unimplemented!");
    }
    else
        throw cRuntimeError("Frame sequence finished but channel owner not found!");
    scheduleBlockAckReqTimer();
    obsoleteActions.clear();
    finishingSequence = false;
}

void Hcf::recipientProcessReceivedFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, bool interframe,
        const BlockAckReceiveContext *context)
{
    EV_INFO << "Processing received frame " << packet->getName() << " as recipient.\n";
    emit(packetReceivedFromPeerSignal, packet);
    if (recipientBlockAckAgreementHandler) {
        // IEEE Std 802.11-2024, 11.5.4: valid Block Ack traffic without an agreement requires DELBA.
        // Reject malformed DATA and unsupported BAR fields before this recovery path.
        if (auto data = dynamicPtrCast<const Ieee80211DataHeader>(header); data && !data->getReceiverAddress().isMulticast()) {
            auto agreement = data->getType() == ST_DATA_WITH_QOS ?
                recipientBlockAckAgreementHandler->getAgreement(data->getTid(), data->getTransmitterAddress()) : nullptr;
            if (agreement && (data->getTid() < 0 || data->getTid() > 15 || !data->getSequenceNumber().isSpecified())) {
                delete packet;
                return;
            }
            if (agreement && blockAckVariant == BlockAckVariant::COMPRESSED &&
                (data->getFragmentNumber() != 0 || data->getMoreFragments())) {
                delete packet;
                return;
            }
            if (data->getType() == ST_DATA_WITH_QOS && data->getAckPolicy() == BLOCK_ACK &&
                (data->getTid() < 0 || data->getTid() > 15 || !data->getSequenceNumber().isSpecified() ||
                    data->getTransmitterAddress().isUnspecified() || data->getTransmitterAddress().isMulticast())) {
                delete packet;
                return;
            }
            if (data->getType() == ST_DATA_WITH_QOS && data->getAckPolicy() == BLOCK_ACK &&
                !recipientBlockAckAgreementHandler->getAgreement(data->getTid(), data->getTransmitterAddress())) {
                beginTeardown(data->getTransmitterAddress(), data->getTid(), false, 38);
                PacketDropDetails details;
                details.setReason(OTHER_PACKET_DROP);
                emit(packetDroppedSignal, packet, &details);
                delete packet;
                return;
            }
        }
        else if (auto bar = dynamicPtrCast<const Ieee80211BlockAckReq>(header)) {
            if (!validateBlockAckRequest(packet, bar)) {
                delete packet;
                return;
            }
            auto basic = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(bar);
            auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(bar);
            auto tid = basic ? basic->getTidInfo() : compressed->getTidInfo();
            auto agreement = recipientBlockAckAgreementHandler->getAgreement(tid, bar->getTransmitterAddress());
            if (!agreement) {
                beginTeardown(bar->getTransmitterAddress(), tid, false, 38);
                delete packet;
                return;
            }
            agreement->calculateExpirationTime();
            scheduleInactivityTimer();
        }
    }
    if (auto dataOrMgmtHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header))
        recipientAckProcedure->processReceivedFrame(packet, dataOrMgmtHeader, check_and_cast<IRecipientAckPolicy *>(recipientAckPolicy), this);
    if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(header)) {
        if (dataHeader->getType() == ST_DATA_WITH_QOS && recipientBlockAckAgreementHandler && !dataHeader->getReceiverAddress().isMulticast())
            recipientBlockAckAgreementHandler->qosFrameReceived(dataHeader, this);
        sendUp(recipientDataService->dataFrameReceived(packet, dataHeader, recipientBlockAckAgreementHandler, interframe, context));
    }
    else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(header)) {
        auto accepted = recipientDataService->managementFrameReceived(packet, mgmtHeader);
        for (auto frame : accepted) {
            take(frame);
            auto completeHeader = frame->peekAtFront<Ieee80211MgmtHeader>();
            if (dynamicPtrCast<const Ieee80211ActionFrame>(completeHeader)) {
                recipientProcessReceivedManagementFrame(completeHeader);
                delete frame;
            }
            else
                sendUp({frame});
        }
        updateAgreementProcedures();
        updateContention();
    }
    else { // TODO else if (auto ctrlFrame = dynamic_cast<Ieee80211ControlFrame*>(frame))
        sendUp(recipientDataService->controlFrameReceived(packet, header, recipientBlockAckAgreementHandler));
        recipientProcessReceivedControlFrame(packet, header);
        delete packet;
    }
}

void Hcf::recipientProcessReceivedControlFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header)
{
    if (auto rtsFrame = dynamicPtrCast<const Ieee80211RtsFrame>(header))
        ctsProcedure->processReceivedRts(packet, rtsFrame, ctsPolicy, this);
    else if (auto blockAckRequest = dynamicPtrCast<const Ieee80211BlockAckReq>(header)) {
        if (recipientBlockAckProcedure)
            recipientBlockAckProcedure->processReceivedBlockAckReq(packet, blockAckRequest, recipientAckPolicy, recipientBlockAckAgreementHandler, this);
    }
    else if (dynamicPtrCast<const Ieee80211AckFrame>(header) || dynamicPtrCast<const Ieee80211CtsFrame>(header) ||
             dynamicPtrCast<const Ieee80211BlockAck>(header))
        // no frame exchange waits for this response: it came after its timeout, or its frame
        // was repeated on the air (IEEE 802.11-2024 10.3.2.9, 10.3.2.11)
        EV_WARN << "Response frame received outside a frame exchange, ignoring it.\n";
    else
        throw cRuntimeError("Unknown control frame");
}

void Hcf::recipientProcessReceivedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& header)
{
    dispatchAgreementAction(header);
}

bool Hcf::dispatchAgreementAction(const Ptr<const Ieee80211MgmtHeader>& header)
{
    if (recipientBlockAckAgreementHandler && originatorBlockAckAgreementHandler) {
        if (auto addbaRequest = dynamicPtrCast<const Ieee80211AddbaRequest>(header)) {
            auto peer = addbaRequest->getTransmitterAddress();
            auto tid = addbaRequest->getTid();
            auto previous = recipientBlockAckAgreementHandler->getAgreement(tid, peer);
            if (!isProfileAllowed(peer, false) || hasObsoleteActionInFlight(peer, tid, false)) {
                auto response = makeShared<Ieee80211AddbaResponse>();
                response->setReceiverAddress(peer);
                response->setTid(tid);
                response->setDialogToken(addbaRequest->getDialogToken());
                response->setStatusCode(SC_UNSPECIFIED);
                processMgmtFrame(new Packet("AddbaResponse", response), response);
                return false;
            }
            recipientBlockAckAgreementHandler->processReceivedAddbaRequest(addbaRequest, recipientBlockAckAgreementPolicy, this);
            auto agreement = recipientBlockAckAgreementHandler->getAgreement(addbaRequest->getTid(), addbaRequest->getTransmitterAddress());
            if (!previous && agreement)
                agreement->setVariant(blockAckVariant);
            if (!previous && agreement)
                rx->invalidateInterframeHistory();
            if (!previous && agreement)
                emit(blockAckAgreementAddedSignal, agreement);
            scheduleInactivityTimer();
        }
        else if (auto addbaResp = dynamicPtrCast<const Ieee80211AddbaResponse>(header)) {
            auto peer = addbaResp->getTransmitterAddress();
            auto tid = addbaResp->getTid();
            auto pending = originatorBlockAckAgreementHandler->getAgreement(peer, tid);
            if (!pending || pending->getIsAddbaResponseReceived() || pending->getDialogToken() != addbaResp->getDialogToken())
                return false;
            if (addbaResp->getStatusCode() != SC_SUCCESSFUL) {
                originatorBlockAckAgreementHandler->finishProcedure(peer, tid);
                retireAgreement(peer, tid, true);
                scheduleAddbaResponseTimer();
                return true;
            }
            if (!isProfileAllowed(peer, true) || !originatorBlockAckAgreementPolicy->isAddbaReqAccepted(addbaResp, pending))
                return false;
            originatorBlockAckAgreementHandler->processReceivedAddbaResp(addbaResp, originatorBlockAckAgreementPolicy, this);
            auto agreement = originatorBlockAckAgreementHandler->getAgreement(addbaResp->getTransmitterAddress(), addbaResp->getTid());
            originatorBlockAckAgreementHandler->finishProcedure(peer, tid);
            invalidateActions(peer, tid, true);
            emit(blockAckAgreementAddedSignal, agreement);
            scheduleAddbaResponseTimer();
            if (!hasQueuedData(peer, tid) && !hasNumberedData(peer, tid))
                beginTeardown(peer, tid, true, 37);
            return true;
        }
        else if (auto delba = dynamicPtrCast<const Ieee80211Delba>(header)) {
            auto peer = delba->getTransmitterAddress();
            auto tid = delba->getTid();
            bool originator = !delba->getInitiator();
            if (tid < 0 || tid > 15 || peer.isMulticast() || peer.isUnspecified())
                return false;
            if (originator)
                originatorBlockAckAgreementHandler->finishProcedure(peer, tid);
            else
                recipientBlockAckAgreementHandler->finishTeardown(peer, tid);
            retireAgreement(peer, tid, originator);
            scheduleAddbaResponseTimer();
            return true;
        }
        else
            ; // Beacon, etc
    }
    else
        ; // Optional modules
    return false;
}

void Hcf::transmissionStarted(const Packet& packet)
{
    Enter_Method_Silent();
    if (originatorBlockAckAgreementHandler) {
        if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(packet.peekAtFront<Ieee80211MacHeader>())) {
            auto agreement = originatorBlockAckAgreementHandler->getAgreement(dataHeader->getReceiverAddress(), dataHeader->getTid());
            if (agreement && agreement->getIsAddbaResponseReceived())
                agreement->recordTransmittedData(packet.getTag<Ieee80211DataSequenceTag>()->getAllocationIndex());
        }
        else if (auto bar = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(packet.peekAtFront<Ieee80211MacHeader>())) {
            auto agreement = originatorBlockAckAgreementHandler->getAgreement(bar->getReceiverAddress(), bar->getTidInfo());
            if (agreement)
                agreement->setPendingProbe(false);
        }
    }
}

void Hcf::transmissionComplete(Packet *packet, const Ptr<const Ieee80211MacHeader>& header)
{
    Enter_Method("transmissionComplete");
    if (!header) {
        auto owner = edca->getChannelOwner();
        auto prepared = frameSequenceHandler->getContext()->getQoSContext()->preparedData.get();
        auto step = check_and_cast<AmpduTransmitStep *>(frameSequenceHandler->getContext()->getLastStep());
        step->setPpduEnd(simTime());
        owner->getTxopProcedure()->recordTransmittedDuration(prepared->duration);
        frameSequenceHandler->transmissionComplete();
        return;
    }
    auto edcaf = edca->getChannelOwner();
    if (edcaf) {
        originatorTxRequestId = -1;
        auto step = check_and_cast<TransmitStep *>(frameSequenceHandler->getContext()->getLastStep());
        step->setPpduEnd(simTime());
        edcaf->getTxopProcedure()->recordTransmittedDuration(header->getDurationField());
        frameSequenceHandler->transmissionComplete();
    }
    else if (hcca->isOwning())
        throw cRuntimeError("Hcca is unimplemented!");
    else {
        recipientProcessTransmittedControlResponseFrame(packet, header);
        mac->sendDownPendingRadioConfigMsg();
    }
}

void Hcf::transmissionStartFailed()
{
    Enter_Method_Silent();
    if (frameSequenceHandler->isSequenceRunning()) {
        originatorTxRequestId = -1;
        if (dynamic_cast<AmpduTransmitStep *>(frameSequenceHandler->getContext()->getLastStep()))
            frameSequenceHandler->transmissionCancelled();
        else
            frameSequenceHandler->transmissionWithdrawn();
    }
}

void Hcf::originatorProcessRtsProtectionFailed(Packet *packet)
{
    Enter_Method("originatorProcessRtsProtectionFailed");
    auto protectedHeader = packet->peekAtFront<Ieee80211DataOrMgmtHeader>();
    auto edcaf = edca->getChannelOwner();
    auto context = frameSequenceHandler->getContext();
    auto prepared = context->getQoSContext()->preparedData.get();
    const auto& opening = context->getQoSContext()->openingBasicData;
    if (opening && opening->packet.get() == packet) {
        packet = commitBasicOpeningData(context, false);
        if (!packet) {
            edcaf->getRecoveryProcedure()->edcaTransmissionFailed();
            return;
        }
        protectedHeader = packet->peekAtFront<Ieee80211DataOrMgmtHeader>();
    }
    if (prepared && prepared->frame == packet && (prepared->preparation || prepared->batch)) {
        // IEEE Std 802.11-2024, 10.23.2.2 and 10.23.2.12.1: BA RTS failure updates QSRC/CW.
        // The uncommitted sources retain their lifetimes. No provisional sequence owns an SRC entry.
        if (validatePreparedData(*prepared, simTime()))
            edcaf->getRecoveryProcedure()->edcaTransmissionFailed();
        return;
    }
    if (obsoleteActions.count(packet->getId()) || !edcaf->getInProgressFrames()->containsFrame(packet))
        return;
    if (edcaf) {
        EV_INFO << "RTS frame transmission failed\n";
        bool retryLimitReached = false;
        if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(protectedHeader)) {
            edcaf->getRecoveryProcedure()->rtsFrameTransmissionFailed(dataHeader);
            retryLimitReached = edcaf->getRecoveryProcedure()->isRtsFrameRetryLimitReached(packet, dataHeader);
        }
        else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(protectedHeader)) {
            edcaf->getMgmtAndNonQoSRecoveryProcedure()->rtsFrameTransmissionFailed(mgmtHeader, edcaf->getStationRetryCounters());
            auto action = ownedActions.find(packet->getId());
            if (action != ownedActions.end())
                action->second.rtsRecoveryOwned = true;
            retryLimitReached = edcaf->getMgmtAndNonQoSRecoveryProcedure()->isRtsFrameRetryLimitReached(packet, mgmtHeader);
        }
        else
            throw cRuntimeError("Unknown frame"); // TODO QoSDataFrame, NonQoSDataFrame
        if (retryLimitReached) {
            if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(protectedHeader))
                edcaf->getRecoveryProcedure()->retryLimitReached(packet, dataHeader);
            else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(protectedHeader))
                edcaf->getMgmtAndNonQoSRecoveryProcedure()->retryLimitReached(packet, mgmtHeader);
            else ; // TODO nonqos data
            edcaf->getInProgressFrames()->dropFrame(packet);
            edcaf->getAckHandler()->dropFrame(protectedHeader);
            EV_INFO << "Dropping RTS/CTS protected frame " << packet->getName() << ", because retry limit is reached.\n";
            PacketDropDetails details;
            details.setReason(RETRY_LIMIT_REACHED);
            details.setLimit(-1); // TODO
            emit(packetDroppedSignal, packet, &details);
            emit(linkBrokenSignal, packet);
            if (auto data = dynamicPtrCast<const Ieee80211DataHeader>(protectedHeader))
                firstDataDiscarded(data);
            if (dynamicPtrCast<const Ieee80211MgmtHeader>(protectedHeader)) {
                actionTerminated(packet, false);
                FrameTransmissionDetails transmissionDetails;
                transmissionDetails.setStatus(FRAME_TRANSMISSION_STATUS_RETRY_LIMIT_REACHED);
                emit(Ieee80211Mac::frameTransmissionOutcomeSignal, packet, &transmissionDetails);
            }
        }
    }
    else
        throw cRuntimeError("Hcca is unimplemented!");
}

void Hcf::originatorProcessTransmittedFrame(Packet *packet)
{
    Enter_Method("originatorProcessTransmittedFrame");
    auto edcaf = edca->getChannelOwner();
    auto prepared = frameSequenceHandler->getContext()->getQoSContext()->preparedData.get();
    if (prepared && prepared->batch && prepared->envelope.get() == packet) {
        if (prepared->cancelled)
            return;
        for (auto member : prepared->batch->members) {
            if (!edcaf->getInProgressFrames()->containsFrame(member))
                continue;
            edcaf->emit(packetSentToPeerSignal, member);
            edcaf->getAckHandler()->processTransmittedImplicitBlockAckMember(member->peekAtFront<Ieee80211DataHeader>());
        }
        return;
    }
    if (edcaf)
        edcaf->emit(packetSentToPeerSignal, packet);
    if (obsoleteActions.count(packet->getId()) ||
        (dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(packet->peekAtFront<Ieee80211MacHeader>()) &&
            !edca->getChannelOwner()->getInProgressFrames()->containsFrame(packet)))
        return;
    EV_INFO << "Processing transmitted frame " << packet->getName() << " as originator in frame sequence.\n";
    auto transmittedHeader = packet->peekAtFront<Ieee80211MacHeader>();
    if (auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(transmittedHeader)) {
        if (!recipientAckPolicy->isAckNeeded(dataOrMgmt)) {
            auto step = check_and_cast<TransmitStep *>(frameSequenceHandler->getContext()->getLastStep());
            rx->successfulFrameTransmitted(step->getPpduEnd(), transmittedHeader->getDurationField());
        }
    }
    if (edcaf) {
        AccessCategory ac = edcaf->getAccessCategory();
        if (transmittedHeader->getReceiverAddress().isMulticast()) {
            if (dynamicPtrCast<const Ieee80211MgmtHeader>(transmittedHeader))
                edcaf->getMgmtAndNonQoSRecoveryProcedure()->multicastFrameTransmitted(edcaf->getStationRetryCounters());
            if (auto transmittedDataOrMgmtHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(transmittedHeader))
                edcaf->getInProgressFrames()->dropFrame(packet);
        }
        else if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(transmittedHeader))
            originatorProcessTransmittedDataFrame(packet, dataHeader, ac);
        else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(transmittedHeader))
            originatorProcessTransmittedManagementFrame(mgmtHeader, ac);
        else // TODO Ieee80211ControlFrame
            originatorProcessTransmittedControlFrame(transmittedHeader, ac);
    }
    else if (hcca->isOwning())
        throw cRuntimeError("Hcca is unimplemented");
    else
        throw cRuntimeError("Frame transmitted but channel owner not found");
}

void Hcf::originatorProcessTransmittedDataFrame(Packet *packet, const Ptr<const Ieee80211DataHeader>& dataHeader, AccessCategory ac)
{
    auto edcaf = edca->getEdcaf(ac);
    edcaf->getAckHandler()->processTransmittedDataOrMgmtFrame(dataHeader);
    if (blockAckReqTimer && dataHeader->getType() == ST_DATA_WITH_QOS && dataHeader->getAckPolicy() == BLOCK_ACK)
        edcaf->getInProgressFrames()->markBlockAckOutstanding(packet);
    if (originatorBlockAckAgreementHandler)
        originatorBlockAckAgreementHandler->processTransmittedDataFrame(packet, dataHeader, originatorBlockAckAgreementPolicy, this);
    if (originatorBlockAckAgreementHandler && dataHeader->getType() == ST_DATA_WITH_QOS &&
        !dataHeader->getReceiverAddress().isMulticast() && isProfileAllowed(dataHeader->getReceiverAddress(), true) &&
        originatorBlockAckAgreementPolicy->isAddbaReqNeeded(packet, dataHeader) &&
        !originatorBlockAckAgreementHandler->getAgreement(dataHeader->getReceiverAddress(), dataHeader->getTid())) {
        originatorBlockAckAgreementHandler->noteEligibleDataTransmission(dataHeader->getReceiverAddress(), dataHeader->getTid());
        if (hasQueuedData(dataHeader->getReceiverAddress(), dataHeader->getTid()))
            originatorBlockAckAgreementHandler->beginSetupIntent(dataHeader->getReceiverAddress(), dataHeader->getTid());
    }
    if (dataHeader->getAckPolicy() == NO_ACK)
        edcaf->getInProgressFrames()->dropFrame(packet);
}

void Hcf::originatorProcessTransmittedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& mgmtHeader, AccessCategory ac)
{
    auto edcaf = edca->getEdcaf(ac);
    if (originatorAckPolicy->isAckNeeded(mgmtHeader))
        edcaf->getAckHandler()->processTransmittedDataOrMgmtFrame(mgmtHeader);
    if (auto addbaReq = dynamicPtrCast<const Ieee80211AddbaRequest>(mgmtHeader)) {
        if (originatorBlockAckAgreementHandler)
            originatorBlockAckAgreementHandler->processTransmittedAddbaReq(addbaReq);
    }
    else if (auto addbaResp = dynamicPtrCast<const Ieee80211AddbaResponse>(mgmtHeader))
        recipientBlockAckAgreementHandler->processTransmittedAddbaResp(addbaResp, this);
    else if (auto delba = dynamicPtrCast<const Ieee80211Delba>(mgmtHeader)) {
        if (delba->getInitiator())
            originatorBlockAckAgreementHandler->processTransmittedDelba(delba);
        else
            recipientBlockAckAgreementHandler->processTransmittedDelba(delba);
    }
    else ; // TODO other mgmt frames if needed
}

void Hcf::originatorProcessTransmittedControlFrame(const Ptr<const Ieee80211MacHeader>& controlHeader, AccessCategory ac)
{
    auto edcaf = edca->getEdcaf(ac);
    if (auto blockAckReq = dynamicPtrCast<const Ieee80211BlockAckReq>(controlHeader)) {
        auto basic = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq);
        auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(blockAckReq);
        auto tid = basic ? basic->getTidInfo() : compressed->getTidInfo();
        auto agreement = originatorBlockAckAgreementHandler ?
            originatorBlockAckAgreementHandler->getAgreement(blockAckReq->getReceiverAddress(), tid) : nullptr;
        if (agreement)
            edcaf->getAckHandler()->processTransmittedBlockAckReq(blockAckReq, agreement);
    }
    else if (auto rtsFrame = dynamicPtrCast<const Ieee80211RtsFrame>(controlHeader))
        rtsProcedure->processTransmittedRts(rtsFrame);
    else
        throw cRuntimeError("Unknown control frame");
}

void Hcf::originatorProcessFailedFrame(Packet *failedPacket)
{
    Enter_Method("originatorProcessFailedFrame");
    auto prepared = frameSequenceHandler->getContext()->getQoSContext()->preparedData.get();
    if (prepared && prepared->batch && prepared->envelope.get() == failedPacket) {
        processAggregateOutcome(nullptr);
        return;
    }
    auto failedHeader = failedPacket->peekAtFront<Ieee80211MacHeader>();
    auto edcaf = edca->getChannelOwner();
    if (obsoleteActions.count(failedPacket->getId()) ||
        (dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(failedHeader) && !edcaf->getInProgressFrames()->containsFrame(failedPacket)))
        return;
    if (edcaf) {
        bool retryLimitReached = false;
        if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(failedHeader)) {
            ASSERT(dataHeader->getAckPolicy() == NORMAL_ACK);
            EV_INFO << "Data frame transmission failed\n";
            edcaf->getRecoveryProcedure()->dataFrameTransmissionFailed(failedPacket, dataHeader);
            retryLimitReached = edcaf->getRecoveryProcedure()->isRetryLimitReached(failedPacket, dataHeader);
            if (dataAndMgmtRateControl) {
                int retryCount = edcaf->getRecoveryProcedure()->getRetryCount(failedPacket, dataHeader);
                dataAndMgmtRateControl->frameTransmitted(failedPacket, retryCount, false, retryLimitReached);
            }
            edcaf->getAckHandler()->processFailedFrame(dataHeader);
        }
        else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(failedHeader)) { // TODO + NonQoS frames
            EV_INFO << "Management frame transmission failed\n";
            edcaf->getMgmtAndNonQoSRecoveryProcedure()->dataOrMgmtFrameTransmissionFailed(failedPacket, mgmtHeader, edcaf->getStationRetryCounters());
            retryLimitReached = edcaf->getMgmtAndNonQoSRecoveryProcedure()->isRetryLimitReached(failedPacket, mgmtHeader);
            if (dataAndMgmtRateControl) {
                int retryCount = edcaf->getMgmtAndNonQoSRecoveryProcedure()->getRetryCount(failedPacket, mgmtHeader);
                dataAndMgmtRateControl->frameTransmitted(failedPacket, retryCount, false, retryLimitReached);
            }
            edcaf->getAckHandler()->processFailedFrame(mgmtHeader);
        }
        else if (auto blockAckReq = dynamicPtrCast<const Ieee80211BlockAckReq>(failedHeader)) {
            auto context = frameSequenceHandler->getContext();
            auto opening = dynamic_cast<ITransmitStep *>(context->getStep(0));
            const auto& openingRetry = context->getQoSContext()->openingBasicBarRetry;
            auto retries = openingRetry.request && opening && opening->getFrameToTransmit() == failedPacket ? openingRetry.number : 0;
            auto basic = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq);
            if (basic && retries < basicBlockAckReqRetryLimit)
                edcaf->getPendingBasicBarRetry() = {basic, retries + 1};
            else
                edcaf->getAckHandler()->processFailedBlockAckReq(blockAckReq);
            edcaf->getRecoveryProcedure()->edcaTransmissionFailed();
            return;
        }
        else
            throw cRuntimeError("Unknown frame"); // TODO qos, nonqos
        if (retryLimitReached) {
            if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(failedHeader))
                edcaf->getRecoveryProcedure()->retryLimitReached(failedPacket, dataHeader);
            else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(failedHeader))
                edcaf->getMgmtAndNonQoSRecoveryProcedure()->retryLimitReached(failedPacket, mgmtHeader);
            edcaf->getInProgressFrames()->dropFrame(failedPacket);
            edcaf->getAckHandler()->dropFrame(dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(failedHeader));
            EV_INFO << "Dropping frame " << failedPacket->getName() << ", because retry limit is reached.\n";
            PacketDropDetails details;
            details.setReason(RETRY_LIMIT_REACHED);
            details.setLimit(-1); // TODO
            emit(packetDroppedSignal, failedPacket, &details);
            emit(linkBrokenSignal, failedPacket);
            if (dynamicPtrCast<const Ieee80211MgmtHeader>(failedHeader)) {
                actionTerminated(failedPacket, false);
                FrameTransmissionDetails transmissionDetails;
                transmissionDetails.setStatus(FRAME_TRANSMISSION_STATUS_RETRY_LIMIT_REACHED);
                emit(Ieee80211Mac::frameTransmissionOutcomeSignal, failedPacket, &transmissionDetails);
            }
        }
        else {
            EV_INFO << "Retrying frame " << failedPacket->getName() << ".\n";
            auto h = failedPacket->removeAtFront<Ieee80211DataOrMgmtHeader>();
            h->setRetry(true);
            failedPacket->insertAtFront(h);
        }
    }
    else
        throw cRuntimeError("Hcca is unimplemented!");
}

void Hcf::originatorProcessReceivedFrame(Packet *receivedPacket, Packet *lastTransmittedPacket)
{
    Enter_Method("originatorProcessReceivedFrame");
    emit(packetReceivedFromPeerSignal, receivedPacket);
    auto prepared = frameSequenceHandler->getContext()->getQoSContext()->preparedData.get();
    if (prepared && prepared->batch && prepared->envelope.get() == lastTransmittedPacket) {
        processAggregateOutcome(receivedPacket->peekAtFront<Ieee80211CompressedBlockAck>());
        return;
    }
    if (obsoleteActions.count(lastTransmittedPacket->getId()) ||
        (dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(lastTransmittedPacket->peekAtFront<Ieee80211MacHeader>()) &&
            !edca->getChannelOwner()->getInProgressFrames()->containsFrame(lastTransmittedPacket)))
        return;
    EV_INFO << "Processing received frame " << receivedPacket->getName() << " as originator in frame sequence.\n";
    auto receivedHeader = receivedPacket->peekAtFront<Ieee80211MacHeader>();
    auto lastTransmittedHeader = lastTransmittedPacket->peekAtFront<Ieee80211MacHeader>();
    auto step = check_and_cast<TransmitStep *>(frameSequenceHandler->getContext()->getStepBeforeLast());
    rx->successfulFrameTransmitted(step->getPpduEnd(), lastTransmittedHeader->getDurationField());
    auto edcaf = edca->getChannelOwner();
    if (edcaf) {
        AccessCategory ac = edcaf->getAccessCategory();
        if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(receivedHeader))
            originatorProcessReceivedDataFrame(dataHeader, lastTransmittedHeader, ac);
        else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(receivedHeader))
            originatorProcessReceivedManagementFrame(mgmtHeader, lastTransmittedHeader, ac);
        else
            originatorProcessReceivedControlFrame(receivedPacket, receivedHeader, lastTransmittedPacket, lastTransmittedHeader, ac);
    }
    else
        throw cRuntimeError("Hcca is unimplemented!");
}

void Hcf::originatorProcessReceivedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& header, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac)
{
    throw cRuntimeError("Unknown management frame");
}

void Hcf::originatorProcessReceivedControlFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, Packet *lastTransmittedPacket, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac)
{
    auto edcaf = edca->getEdcaf(ac);
    if (auto ackFrame = dynamicPtrCast<const Ieee80211AckFrame>(header)) {
        if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(lastTransmittedHeader)) {
            if (dataAndMgmtRateControl) {
                int retryCount = dataHeader->getRetry() ?
                    edcaf->getRecoveryProcedure()->getRetryCountOrZero(lastTransmittedPacket, dataHeader) : 0;
                dataAndMgmtRateControl->frameTransmitted(lastTransmittedPacket, retryCount, true, false);
            }
            edcaf->getRecoveryProcedure()->ackFrameReceived(lastTransmittedPacket, dataHeader);
        }
        else if (auto mgmtHeader = dynamicPtrCast<const Ieee80211MgmtHeader>(lastTransmittedHeader)) {
            if (dataAndMgmtRateControl) {
                int retryCount = edcaf->getMgmtAndNonQoSRecoveryProcedure()->getRetryCount(lastTransmittedPacket, mgmtHeader);
                dataAndMgmtRateControl->frameTransmitted(lastTransmittedPacket, retryCount, true, false);
            }
            edcaf->getMgmtAndNonQoSRecoveryProcedure()->ackFrameReceived(lastTransmittedPacket, mgmtHeader, edcaf->getStationRetryCounters());
        }
        else
            throw cRuntimeError("Unknown frame"); // TODO qos, nonqos frame
        auto lastTransmittedDataOrMgmtHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(lastTransmittedHeader);
        edcaf->getAckHandler()->processReceivedAck(ackFrame, lastTransmittedDataOrMgmtHeader);
        edcaf->getInProgressFrames()->dropFrame(lastTransmittedPacket);
        advanceOriginatorWindows();
        edcaf->getAckHandler()->dropFrame(lastTransmittedDataOrMgmtHeader);
        if (dynamicPtrCast<const Ieee80211MgmtHeader>(lastTransmittedHeader)) {
            actionTerminated(lastTransmittedPacket, true);
            FrameTransmissionDetails transmissionDetails;
            transmissionDetails.setStatus(FRAME_TRANSMISSION_STATUS_ACKNOWLEDGED);
            emit(Ieee80211Mac::frameTransmissionOutcomeSignal, lastTransmittedPacket, &transmissionDetails);
        }
        completeTransfers();
    }
    else if (auto blockAck = dynamicPtrCast<const Ieee80211BlockAck>(header)) {
        auto basic = dynamicPtrCast<const Ieee80211BasicBlockAck>(blockAck);
        auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAck>(blockAck);
        auto tid = basic ? basic->getTidInfo() : compressed->getTidInfo();
        auto agreement = originatorBlockAckAgreementHandler ?
            originatorBlockAckAgreementHandler->getAgreement(blockAck->getTransmitterAddress(), tid) : nullptr;
        if (!agreement)
            return;
        EV_INFO << "BlockAck has arrived" << std::endl;
        auto ackedSeqAndFragNums = compressed ? edcaf->getAckHandler()->processReceivedCompressedBlockAck(compressed, agreement) :
            edcaf->getAckHandler()->processReceivedBlockAck(blockAck);
        if (originatorBlockAckAgreementHandler)
            originatorBlockAckAgreementHandler->processReceivedBlockAck(blockAck, this);
        EV_TRACE << "It has acknowledged the following frames:" << std::endl;
        for (auto it : ackedSeqAndFragNums)
            EV_TRACE << "   sequenceNumber = " << it.second.second.getSequenceNumber() << ", fragmentNumber = " << (int)it.second.second.getFragmentNumber() << std::endl;
        for (const auto& id : ackedSeqAndFragNums)
            edcaf->getRecoveryProcedure()->clearRetryCounters(id);
        edcaf->getInProgressFrames()->dropFrames(ackedSeqAndFragNums);
        advanceOriginatorWindows();
        edcaf->getAckHandler()->dropFrames(ackedSeqAndFragNums);
        completeTransfers();
        if (basic)
            commitPostBarData(frameSequenceHandler->getContext(), basic);
    }
    else if (dynamicPtrCast<const Ieee80211RtsFrame>(header))
        ; // void
    else if (auto cts = dynamicPtrCast<const Ieee80211CtsFrame>(header)) {
        // IEEE Std 802.11-2024, 10.3.3: reception of CTS in response to RTS resets the SSRC to 0.
        // Dispatch the reset to the recovery procedure for the protected frame.
        // The preceding RTS step retains the actual protected frame throughout
        // the CTS receive callback; the RTS header itself cannot classify it.
        auto rtsStep = check_and_cast<RtsTransmitStep *>(frameSequenceHandler->getContext()->getStepBeforeLast());
        auto context = frameSequenceHandler->getContext();
        auto qos = context->getQoSContext();
        const auto& opening = qos->openingBasicData;
        auto prepared = qos->preparedData.get();
        auto txop = qos->txopProcedure;
        if (prepared && prepared->batch && prepared->rtsMode && txop->getLimit() == 0 &&
            txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION)
        {
            auto sifs = modeSet->getSifsTime();
            auto elapsed = simTime() - rtsStep->getPpduEnd() - sifs;
            auto peer = lastTransmittedHeader->getReceiverAddress();
            auto& timing = aggregateCtsTimings.try_emplace(peer, AggregateCtsTiming{modeSet, SIMTIME_ZERO, SIMTIME_ZERO}).first->second;
            if (timing.modeSet != modeSet)
                timing = {modeSet, SIMTIME_ZERO, SIMTIME_ZERO};
            auto indication = packet->findTag<Ieee80211ModeInd>();
            auto ctsMode = indication ? indication->getMode() : nullptr;
            auto ctsAirtime = ctsMode ? ctsMode->getDuration(LENGTH_CTS) :
                elapsed - std::max(timing.roundTrip, getMultipleProtectionResponseRoundTripTimeBound(true));
            // Both exchanges traverse the same path. Learn propagation before checking the live reservation.
            if (ctsMode)
                timing.roundTrip = std::max(timing.roundTrip, elapsed - ctsAirtime);
            if (!canAdmitPreparedData(context, *prepared, sifs, false))
                timing.airtime = std::max(timing.airtime, ctsAirtime);
        }
        if (opening && opening->packet.get() == rtsStep->getProtectedFrame()) {
            if (auto selected = commitBasicOpeningData(context, true))
                rtsStep->setProtectedFrame(selected);
        }
        auto protectedHeader = rtsStep->getProtectedFrame()->peekAtFront<Ieee80211DataOrMgmtHeader>();
        if (qos->zeroLimitBasicProtection && context->usesZeroLimitBasicProtection(dynamicPtrCast<const Ieee80211DataHeader>(protectedHeader))) {
            auto rts = rtsStep->getFrameToTransmit();
            auto rtsHeader = rts->peekAtFront<Ieee80211RtsFrame>();
            auto indication = packet->findTag<Ieee80211ModeInd>();
            auto ctsMode = indication ? indication->getMode() :
                rateSelection->computeResponseCtsFrameMode(rts, rtsHeader, ResponseQueryRole::PREDICT);
            auto ctsDuration = ctsMode->getDuration(LENGTH_CTS);
            auto sifs = modeSet->getSifsTime();
            auto rtsBudget = rtsHeader->getDurationField() - sifs - ctsDuration;
            qos->zeroLimitBasicReservationEnd = simTime() + std::min(rtsBudget, cts->getDurationField());
            // A slower CTS can consume the airtime needed for the first DATA.
            // Retain its cost for the next grant of this same numbered MPDU.
            auto data = rtsStep->getProtectedFrame();
            auto dataMode = data->getTag<Ieee80211ModeReq>()->getMode();
            if (rtsBudget < sifs + dataMode->getDuration(data->getDataLength()) &&
                ctsDuration > edcaf->getBasicOpeningCtsDuration(data->getId()))
                edcaf->deferBasicOpening(data->getId(), ctsDuration);
        }
        if (dynamicPtrCast<const Ieee80211MgmtHeader>(protectedHeader))
            edcaf->getMgmtAndNonQoSRecoveryProcedure()->ctsFrameReceived(edcaf->getStationRetryCounters());
    }
    else if (header->getType() == ST_DATA_WITH_QOS)
        ; // void
    else if (dynamicPtrCast<const Ieee80211BlockAckReq>(header))
        ; // void
    else
        throw cRuntimeError("Unknown control frame");
}

void Hcf::originatorProcessReceivedDataFrame(const Ptr<const Ieee80211DataHeader>& header, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac)
{
    throw cRuntimeError("Unknown data frame");
}

bool Hcf::hasFrameToTransmit(AccessCategory ac)
{
    expireDataFrames();
    return hasEligibleFrameToTransmit(ac);
}

bool Hcf::hasEligibleFrameToTransmit(AccessCategory ac) const
{
    auto edcaf = edca->getEdcaf(ac);
    if (edcaf)
        return edcaf->getPendingBasicBarRetry().request || (originatorBlockAckAgreementHandler &&
            originatorAckPolicy->isBlockAckReqNeeded(edcaf->getInProgressFrames(), edcaf->getTxopProcedure(), originatorBlockAckAgreementHandler)) ||
            edcaf->getInProgressFrames()->hasEligibleInProgressFrames() ||
            check_and_cast<OriginatorQosMacDataService *>(originatorDataService)->peekEligibleFrame(edcaf->getPendingQueue()) != nullptr;
    else
        throw cRuntimeError("Hcca is unimplemented");
}

bool Hcf::hasFrameToTransmit()
{
    expireDataFrames();
    auto edcaf = edca->getChannelOwner();
    if (edcaf)
        return hasFrameToTransmit(edcaf->getAccessCategory());
    else
        throw cRuntimeError("Hcca is unimplemented");
}

void Hcf::sendUp(const std::vector<Packet *>& completeFrames)
{
    for (auto frame : completeFrames)
        mac->sendUpFrame(frame);
}

simtime_t Hcf::encodeDuration(simtime_t duration, bool holder)
{
    // IEEE Std 802.11-2024, 9.2.5.1 and Table 9-9: clamp, then ceiling to whole microseconds.
    auto microsecond = SimTime(1, SIMTIME_US).raw();
    auto raw = std::max(SIMTIME_ZERO, duration).raw();
    auto microseconds = raw / microsecond + (raw % microsecond != 0);
    if (holder && microseconds > MAX_DURATION_FIELD_MICROSECONDS)
        throw cRuntimeError("Protection duration exceeds %d microseconds", MAX_DURATION_FIELD_MICROSECONDS);
    return SimTime(microseconds, SIMTIME_US);
}

simtime_t Hcf::computeEncodedReservationEnd(simtime_t ppduEnd, simtime_t requiredEnd, bool holder)
{
    return ppduEnd + encodeDuration(requiredEnd - ppduEnd, holder);
}

simtime_t Hcf::computeMultipleProtectionDuration(simtime_t limit, simtime_t remaining,
        simtime_t reservation, simtime_t ppduDuration, simtime_t exchangeDuration, bool reservationEstablished)
{
    // IEEE Std 802.11-2024, 9.2.5.2(b): preserve the previous NAV and cover the
    // pending exchanges. Selecting the full positive limit can leave idle TXNAV
    // or make a later rounded Duration exceed the deadline.
    simtime_t duration;
    if (limit == 0)
        duration = (reservation == 0 ? exchangeDuration : reservation) - ppduDuration;
    // An expired positive-limit reservation must not select the initial full-limit field again.
    else if (!reservationEstablished)
        duration = std::min(exchangeDuration, limit) - ppduDuration;
    else {
        if (reservation - ppduDuration > remaining - ppduDuration)
            throw cRuntimeError("Multiple protection duration has an empty raw interval");
        duration = std::min(remaining, std::max(reservation, exchangeDuration)) - ppduDuration;
    }
    return encodeDuration(duration, true);
}

Hcf::ExchangeTiming Hcf::estimateCurrentExchange(Packet *packet, const Ptr<const Ieee80211MacHeader>& header,
        TxopProcedure *txop, simtime_t ppduDuration)
{
    auto sifs = modeSet->getSifsTime();
    if (auto rts = dynamicPtrCast<const Ieee80211RtsFrame>(header)) {
        auto step = check_and_cast<RtsTransmitStep *>(frameSequenceHandler->getContext()->getLastStep());
        // The step refers to the selected protected frame. Prediction must not extract another queued unit.
        std::unique_ptr<Packet> predicted(step->getProtectedFrame()->dup());
        auto protectedHeader = predicted->peekAtFront<Ieee80211DataOrMgmtHeader>();
        if (auto data = dynamicPtrCast<const Ieee80211DataHeader>(protectedHeader)) {
            OriginatorBlockAckAgreement *agreement = nullptr;
            if (originatorBlockAckAgreementHandler)
                agreement = originatorBlockAckAgreementHandler->getAgreement(data->getReceiverAddress(), data->getTid());
            auto policy = originatorAckPolicy->computeAckPolicy(predicted.get(), data, agreement);
            auto updated = predicted->removeAtFront<Ieee80211DataHeader>();
            updated->setAckPolicy(policy);
            predicted->insertAtFront(updated);
            protectedHeader = predicted->peekAtFront<Ieee80211DataOrMgmtHeader>();
        }
        // Rate queries retain their existing effects. The local copy isolates only frame changes.
        auto mode = rateSelection->computeMode(predicted.get(), protectedHeader, txop);
        setFrameMode(predicted.get(), protectedHeader, mode);
        auto protectedDuration = computeMpduDuration(mode, predicted->getDataLength());
        auto ctsDuration = rateSelection->computeResponseCtsFrameMode(packet, rts, ResponseQueryRole::PREDICT)->getDuration(LENGTH_CTS);
        auto ctsRoundTrip = txop->getLimit() == 0 && (protectedHeader->getMoreFragments() || protectedHeader->getFragmentNumber() != 0) &&
            recipientAckPolicy->isAckNeeded(protectedHeader) ? zeroLimitFragmentRoundTripTime : SIMTIME_ZERO;
        auto dataTiming = estimateCurrentExchange(predicted.get(), protectedHeader, txop, protectedDuration);
        return computeProtectedExchangeTiming(ppduDuration, ctsDuration, ctsRoundTrip, protectedDuration, dataTiming.completeDuration);
    }
    if (auto bar = dynamicPtrCast<const Ieee80211BlockAckReq>(header))
        return {computeReservedBlockAckExchangeDuration(packet, bar, ppduDuration, txop), SIMTIME_ZERO};
    if (auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header)) {
        if (recipientAckPolicy->isAckNeeded(dataOrMgmt)) {
            auto ackRoundTrip = txop->getLimit() == 0 && (dataOrMgmt->getMoreFragments() || dataOrMgmt->getFragmentNumber() != 0) ?
                zeroLimitFragmentRoundTripTime : SIMTIME_ZERO;
            return {ppduDuration + sifs + computeImmediateResponseDuration(packet, dataOrMgmt) + ackRoundTrip, SIMTIME_ZERO};
        }
        return {ppduDuration, SIMTIME_ZERO};
    }
    throw cRuntimeError("Unsupported multiple protection frame");
}

simtime_t Hcf::computeMpduDuration(const IIeee80211Mode *mode, b length) const
{
    auto vhtMode = dynamic_cast<const Ieee80211VhtMode *>(mode);
    if (vhtMode && par("vhtSingleMpdu").boolValue())
        return mode->getDuration(MpduAggregation::getVhtSingleMpduPsduLength(B(length), *vhtMode->getDataMode()));
    return mode->getDuration(length);
}

simtime_t Hcf::computeImmediateResponseDuration(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header)
{
    return recipientAckPolicy->isAckNeeded(header) ?
        rateSelection->computeResponseAckFrameMode(packet, header, ResponseQueryRole::PREDICT)->getDuration(LENGTH_ACK) : SIMTIME_ZERO;
}

bool Hcf::usesMultipleProtectionResponseBounds(const TxopProcedure *txop, const Ptr<const Ieee80211DataOrMgmtHeader>& header) const
{
    return txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION && txop->getLimit() > 0 &&
        header && (!par("isBlockAckSupported").boolValue() ||
                   (blockAckVariant == BlockAckVariant::COMPRESSED && recipientAckPolicy->isAckNeeded(header)));
}

static bool isOfdmProtectionMode(const IIeee80211Mode *mode)
{
    return mode->getModulationClass() == IIeee80211Mode::ModulationClass::OFDM ||
           mode->getModulationClass() == IIeee80211Mode::ModulationClass::ERP_OFDM;
}

static simtime_t computeMultipleProtectionResponseAirtimeBound(const Ieee80211ModeSet *modeSet, b responseLength,
        simtime_t configuredBound, bool ofdmOnly = false)
{
    if (configuredBound < SIMTIME_ZERO)
        throw cRuntimeError("multipleProtectionResponseAirtimeBound must be nonnegative");
    if (configuredBound > SIMTIME_ZERO)
        return configuredBound;
    // INET modeling simplification: bound the airtime by the longest response the local PHY can decode.
    // The sender's configured response rate controls the responses it transmits.
    simtime_t bound;
    for (int i = 0; i < modeSet->getNumModes(); i++) {
        auto mode = modeSet->getMode(i);
        if (!ofdmOnly || isOfdmProtectionMode(mode))
            bound = std::max(bound, mode->getDuration(responseLength));
    }
    return bound;
}

Hcf::DataExchangeTiming Hcf::estimateDataExchange(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header,
        simtime_t ppduDuration, std::optional<simtime_t> responseAirtimeBound, simtime_t responseRoundTripTime)
{
    if (!recipientAckPolicy->isAckNeeded(header))
        return {SIMTIME_ZERO, ppduDuration};
    auto ackAirtime = responseAirtimeBound ? computeMultipleProtectionResponseAirtimeBound(modeSet, LENGTH_ACK, *responseAirtimeBound) :
        computeImmediateResponseDuration(packet, header);
    return {ackAirtime, ppduDuration + modeSet->getSifsTime() + ackAirtime + responseRoundTripTime};
}

simtime_t Hcf::estimateCtsAirtime(Packet *packet, const Ptr<const Ieee80211RtsFrame>& header,
        std::optional<simtime_t> responseAirtimeBound)
{
    return responseAirtimeBound ? computeMultipleProtectionResponseAirtimeBound(modeSet, LENGTH_CTS, *responseAirtimeBound) :
        rateSelection->computeResponseCtsFrameMode(packet, header, ResponseQueryRole::PREDICT)->getDuration(LENGTH_CTS);
}

Hcf::ExchangeTiming Hcf::computeProtectedExchangeTiming(simtime_t rtsDuration, simtime_t ctsDuration, simtime_t ctsRoundTripTime,
        simtime_t dataDuration, simtime_t dataExchangeDuration) const
{
    auto dataStartOffset = rtsDuration + 2 * modeSet->getSifsTime() + ctsDuration + ctsRoundTripTime;
    return {dataStartOffset + dataExchangeDuration, dataStartOffset + dataDuration};
}

simtime_t Hcf::getMultipleProtectionResponseRoundTripTimeBound(bool zeroLimitProtectedAggregate) const
{
    // INET modeling simplification: use a configured bound on propagation to and from any peer.
    simtime_t roundTrip = par("multipleProtectionResponseRoundTripTimeBound");
    if (roundTrip < SIMTIME_ZERO)
        throw cRuntimeError("multipleProtectionResponseRoundTripTimeBound must be nonnegative");
    // INET modeling simplification: allow a nonzero round trip by default when reusing the RTS reservation.
    return zeroLimitProtectedAggregate && roundTrip == SIMTIME_ZERO ? SimTime(1, SIMTIME_US) : roundTrip;
}

simtime_t Hcf::computeBlockAckExchangeDuration(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& header, simtime_t ppduDuration)
{
    auto responseMode = rateSelection->computeResponseBlockAckFrameMode(packet, header, ResponseQueryRole::PREDICT);
    auto responseLength = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(header) ? LENGTH_COMPRESSED_BLOCKACK : LENGTH_BASIC_BLOCKACK;
    return ppduDuration + modeSet->getSifsTime() + responseMode->getDuration(responseLength);
}

bool Hcf::isInitialDataException(const FrameSequenceContext *context, const PreparedDataTransmission& prepared) const
{
    if (prepared.batch && (prepared.batch->members.size() != 1 || !prepared.batch->queued.empty()))
        return false;
    auto header = prepared.frame->peekAtFront<Ieee80211DataHeader>();
    // IEEE Std 802.11-2024, 10.23.2.9: the same-size single-MPDU retry exception also permits an A-MSDU.
    // Committed Compressed MPDUs retain their payload and length throughout retry; this path forms no A-MPDU.
    bool committedRetry = !prepared.preparation && header->getRetry();
    if (prepared.batch && !committedRetry)
        return false;
    if (!committedRetry && (header->getAMsduPresent() || header->getRetry()))
        return false;
    for (int i = 0; i < context->getNumSteps(); i++) {
        auto step = dynamic_cast<TransmitStep *>(context->getStep(i));
        if (step && step->getPpduEnd() >= SIMTIME_ZERO && (dynamic_cast<AmpduTransmitStep *>(step) ||
            dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(step->getFrameToTransmit()->peekAtFront<Ieee80211MacHeader>())))
            return false;
    }
    return true;
}

Hcf::ExchangeTiming Hcf::computePreparedDataTiming(const PreparedDataTransmission& prepared, const TxopProcedure *txop, bool protect) const
{
    auto sifs = modeSet->getSifsTime();
    bool multipleProtection = txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION;
    bool zeroLimitProtectedAggregate = txop->getLimit() == 0 && multipleProtection && prepared.batch && prepared.rtsMode;
    auto roundTrip = multipleProtection && (txop->getLimit() > 0 || zeroLimitProtectedAggregate) ?
        getMultipleProtectionResponseRoundTripTimeBound(zeroLimitProtectedAggregate) : SIMTIME_ZERO;
    simtime_t observedCtsAirtime;
    if (zeroLimitProtectedAggregate) {
        auto peer = prepared.rtsPrediction->peekAtFront<Ieee80211RtsFrame>()->getReceiverAddress();
        auto observed = aggregateCtsTimings.find(peer);
        if (observed != aggregateCtsTimings.end() && observed->second.modeSet == modeSet) {
            roundTrip = std::max(roundTrip, observed->second.roundTrip);
            observedCtsAirtime = observed->second.airtime;
        }
    }
    auto dataDuration = prepared.batch ? prepared.dataMode->getDuration(prepared.envelope->getDataLength()) :
            computeMpduDuration(prepared.dataMode, prepared.frame->getDataLength());
    auto dataCost = dataDuration + (prepared.ackMode ? sifs + prepared.ackMode->getDuration(prepared.batch ? LENGTH_COMPRESSED_BLOCKACK : LENGTH_ACK) + roundTrip : SIMTIME_ZERO);
    if (!protect)
        return {dataCost, SIMTIME_ZERO};
    auto rtsDuration = prepared.rtsMode->getDuration(prepared.rtsPrediction->getDataLength());
    auto ctsDuration = prepared.ctsMode->getDuration(LENGTH_CTS);
    if (zeroLimitProtectedAggregate) {
        // The peer selects its own CTS rate. Budget for its legal OFDM modes or a configured bound.
        auto bound = computeMultipleProtectionResponseAirtimeBound(modeSet, LENGTH_CTS,
            par("multipleProtectionResponseAirtimeBound").doubleValue(), true);
        ctsDuration = std::max({ctsDuration, bound, observedCtsAirtime});
    }
    return computeProtectedExchangeTiming(rtsDuration, ctsDuration, roundTrip, dataDuration, dataCost);
}

simtime_t Hcf::forecastBasicFragments(const FrameSequenceContext *context, Packet *packet, simtime_t completionTime,
        simtime_t budget, std::vector<Packet *> *continuations)
{
    auto frames = context->getInProgressFrames();
    auto qos = context->getQoSContext();
    auto header = packet->peekAtFront<Ieee80211DataHeader>();
    auto peer = header->getReceiverAddress();
    auto tid = header->getTid();
    auto agreement = qos->blockAckAgreementHandler->getAgreement(peer, tid);
    auto forecast = dynamic_cast<const IBasicBlockAckReqForecast *>(qos->ackPolicy);
    if (!header->getMoreFragments() || !agreement || !agreement->getIsAddbaResponseReceived() || !forecast)
        return SIMTIME_ZERO;
    // IEEE Std 802.11e-2005, 9.10.3: each outstanding MPDU consumes one advertised buffer.
    auto slots = std::min(agreement->getBufferSize(), forecast->getBlockAckReqThreshold()) - 1;
    for (auto outstanding : frames->getOutstandingFrames(simTime())) {
        auto data = outstanding->peekAtFront<Ieee80211DataHeader>();
        if (data->getReceiverAddress() == peer && data->getTid() == tid)
            slots--;
    }
    auto sifs = modeSet->getSifsTime();
    auto first = frames->peekInProgressFrameToTransmitExcluding(packet, completionTime);
    auto previous = packet;
    simtime_t duration;
    for (int i = 0; i < frames->getLength() && slots > 0; i++) {
        auto candidate = frames->getFrames(i);
        if (previous == packet && candidate != first)
            continue;
        if (!FrameSequenceContext::isNextFragment(previous, candidate) ||
            frames->isExpired(candidate, completionTime + duration + sifs) || !isFrameEligible(candidate, true))
            break;
        auto data = candidate->peekAtFront<Ieee80211DataHeader>();
        if (!edca->getChannelOwner()->getAckHandler()->isEligibleToTransmit(data) ||
            qos->ackPolicy->computeAckPolicy(candidate, data, agreement) != BLOCK_ACK)
            break;
        auto mode = rateSelection->computeMode(candidate, data, qos->txopProcedure);
        auto cost = sifs + mode->getDuration(candidate->getDataLength());
        if (duration + cost > budget)
            break;
        duration += cost;
        if (!continuations)
            break;
        continuations->push_back(candidate);
        previous = candidate;
        slots--;
    }
    return duration;
}

simtime_t Hcf::computeReservedBlockAckExchangeDuration(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& header,
        simtime_t ppduDuration, const TxopProcedure *txop)
{
    auto predicted = computeBlockAckExchangeDuration(packet, header, ppduDuration);
    if (txop->getProtectionMechanism() != TxopProcedure::MULTIPLE_PROTECTION ||
        !dynamicPtrCast<const Ieee80211BasicBlockAckReq>(header))
        return predicted;
    // At a positive limit the holder bounds the peer's independent rate choice by its local receive modes.
    auto bound = computeMultipleProtectionResponseAirtimeBound(modeSet, LENGTH_BASIC_BLOCKACK,
        txop->getLimit() == 0 ? zeroLimitBasicBlockAckAirtimeBound : SIMTIME_ZERO);
    return std::max(predicted, ppduDuration + modeSet->getSifsTime() + bound);
}

simtime_t Hcf::forecastZeroLimitBasicBar(const FrameSequenceContext *context, Packet *data, simtime_t dataEnd,
        simtime_t budget, const std::vector<Packet *>& precedingData)
{
    auto qos = context->getQoSContext();
    auto forecast = dynamic_cast<const IBasicBlockAckReqForecast *>(qos->ackPolicy);
    if (!forecast)
        return SIMTIME_ZERO;
    auto header = data->peekAtFront<Ieee80211DataHeader>();
    auto [peer, sequence, tid] = forecast->computeBlockAckReqParametersAfterBurst(
        context->getInProgressFrames(), qos->blockAckAgreementHandler, data, dataEnd, precedingData);
    if (peer != header->getReceiverAddress() || tid != header->getTid())
        return SIMTIME_ZERO;
    auto bar = originatorBlockAckProcedure->buildBasicBlockAckReqFrame(peer, tid, sequence);
    Packet request("forecast-BAR", bar);
    request.insertAtBack(makeShared<Ieee80211MacTrailer>());
    auto mode = rateSelection->computeMode(&request, bar, qos->txopProcedure);
    setFrameMode(&request, bar, mode);
    auto duration = encodeDuration(modeSet->getSifsTime() +
        computeReservedBlockAckExchangeDuration(&request, bar, mode->getDuration(request.getDataLength()), qos->txopProcedure), false);
    return duration <= budget ? duration : SIMTIME_ZERO;
}

simtime_t Hcf::forecastZeroLimitFragments(const Packet *packet, simtime_t completionTime, simtime_t budget, bool wholeBurst)
{
    auto header = packet->peekAtFront<Ieee80211DataOrMgmtHeader>();
    if (!header->getMoreFragments() || !recipientAckPolicy->isAckNeeded(header))
        return SIMTIME_ZERO;
    auto owner = edca->getChannelOwner();
    auto frames = owner->getInProgressFrames();
    auto first = frames->peekFrameToTransmitExcluding(packet);
    auto txop = owner->getTxopProcedure();
    auto sifs = modeSet->getSifsTime();
    simtime_t duration;
    auto previous = packet;
    for (int i = 0; i < frames->getLength(); i++) {
        auto candidate = frames->getFrames(i);
        if (previous == packet && candidate != first)
            continue;
        auto start = completionTime + duration + sifs;
        if (!FrameSequenceContext::isNextFragment(previous, candidate) ||
            edca->getLifetimeHandler()->isExpired(candidate, start) || !isFrameEligible(candidate, true) ||
            !owner->getAckHandler()->isEligibleToTransmit(candidate->peekAtFront<Ieee80211DataOrMgmtHeader>()))
            break;
        std::unique_ptr<Packet> forecast(candidate->dup());
        auto next = forecast->peekAtFront<Ieee80211DataOrMgmtHeader>();
        if (auto data = dynamicPtrCast<const Ieee80211DataHeader>(next)) {
            auto agreement = originatorBlockAckAgreementHandler ?
                originatorBlockAckAgreementHandler->getAgreement(data->getReceiverAddress(), data->getTid()) : nullptr;
            if (originatorAckPolicy->computeAckPolicy(candidate, data, agreement) != NORMAL_ACK)
                break;
            auto updated = forecast->removeAtFront<Ieee80211DataHeader>();
            updated->setAckPolicy(NORMAL_ACK);
            forecast->insertAtFront(updated);
            next = updated;
        }
        if (!recipientAckPolicy->isAckNeeded(next))
            break;
        auto mode = rateSelection->computeMode(forecast.get(), next, txop);
        setFrameMode(forecast.get(), next, mode);
        auto cost = sifs + mode->getDuration(forecast->getDataLength()) + sifs + computeImmediateResponseDuration(forecast.get(), next);
        if (wholeBurst)
            cost += zeroLimitFragmentRoundTripTime;
        if (duration + cost > budget)
            break;
        duration += cost;
        if (!wholeBurst)
            break;
        previous = candidate;
    }
    return duration;
}

bool Hcf::canAdmitPreparedData(const FrameSequenceContext *context, const PreparedDataTransmission& prepared,
        simtime_t ifs, bool protect, bool completingOpeningRts, simtime_t elapsedIfs) const
{
    auto txop = context->getQoSContext()->txopProcedure;
    auto timing = computePreparedDataTiming(prepared, txop, protect);
    auto cost = timing.completeDuration;
    int previousData = 0;
    for (int i = 0; i < context->getNumSteps(); i++) {
        auto step = dynamic_cast<TransmitStep *>(context->getStep(i));
        if (step && step->getPpduEnd() >= SIMTIME_ZERO && (dynamic_cast<AmpduTransmitStep *>(step) ||
            dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(step->getFrameToTransmit()->peekAtFront<Ieee80211MacHeader>())))
            previousData++;
    }
    // IEEE Std 802.11-2024, 10.23.2.9: zero permits one SU DATA PPDU, including an A-MSDU.
    if (txop->getLimit() == 0) {
        if (previousData != 0)
            return false;
        // IEEE Std 802.11-2024, 9.2.5.2(b)(2): DATA following RTS/CTS reuses the established reservation.
        if (prepared.batch && prepared.rtsMode && !protect && txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION &&
            simTime() + ifs + cost > txop->getReservationEnd())
            return false;
    }
    else {
        bool initialOverrun = ifs + cost > txop->getRemaining() && isInitialDataException(context, prepared);
        if (ifs + cost > txop->getRemaining() && !initialOverrun)
            return false;
        if (txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION && !initialOverrun) {
            auto deadline = txop->getStart() + txop->getLimit();
            auto reservationEnd = txop->getReservationEnd();
            // An opening RTS can already reserve past the deadline for one MPDU.
            if (reservationEnd > deadline && (!completingOpeningRts || prepared.batch))
                return false;
            if (prepared.batch) {
                // IEEE Std 802.11-2024, 9.2.5.2(b)(4): each encoded endpoint must fit the grant.
                auto start = simTime() + ifs;
                auto requiredEnd = std::max(reservationEnd, start + cost);
                auto dataEnd = start + timing.protectedPpduEndOffset;
                if (protect) {
                    auto rtsEnd = start + prepared.rtsMode->getDuration(prepared.rtsPrediction->getDataLength());
                    requiredEnd = computeEncodedReservationEnd(rtsEnd, requiredEnd, false);
                    // CTS can arrive before the propagation bound and shift DATA onto another grid.
                    if (getMultipleProtectionResponseRoundTripTimeBound() > SIMTIME_ZERO &&
                        requiredEnd + SimTime(1, SIMTIME_US) > deadline)
                        return false;
                }
                else
                    dataEnd = start + prepared.dataMode->getDuration(prepared.envelope->getDataLength());
                if (computeEncodedReservationEnd(dataEnd, requiredEnd, false) > deadline)
                    return false;
            }
        }
    }
    bool later = context->getNumSteps() > 0;
    // The current TransmitStep is already present at the final submission check.
    if (later) {
        auto last = dynamic_cast<TransmitStep *>(context->getLastStep());
        later = !last || last->getPpduEnd() >= SIMTIME_ZERO || context->getNumSteps() > 1;
    }
    // IEEE Std 802.11-2024, 10.23.2.8 checks TXNAV before starting an additional exchange.
    // The DATA after the opening CTS completes the exchange already admitted under multiple protection.
    if (later && ((txop->getLimit() > 0 && !completingOpeningRts) || txop->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION) &&
        cost >= rx->getTxnavRemaining() + (txop->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION ? elapsedIfs : SIMTIME_ZERO))
        return false;
    if (later && protect && txop->getLimit() > 0 && txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION &&
        !txop->canEncodeRtsReservation(simTime() + ifs))
        return false;
    return true;
}

std::optional<b> Hcf::getHtAmsduMpduLengthLimit(const Ptr<const Ieee80211DataHeader>& header, const IIeee80211Mode *mode) const
{
    if (!header->getAMsduPresent() || !dynamic_cast<const Ieee80211HtMode *>(mode))
        return std::nullopt;
    auto peer = mib->findPeerHtState(header->getReceiverAddress());
    if (!peer || !peer->negotiatedCapabilities)
        return std::nullopt;
    // IEEE Std 802.11-2024, 10.11: the advertised limit applies to the A-MSDU body.
    return header->getChunkLength() + peer->negotiatedCapabilities->peerAdvertisement.maxAmsduLength + B(4);
}

static bool isPreparedModeCompatible(const Ieee80211Mib *mib, const Ieee80211ModeSet *modeSet,
        const MacAddress& address, const IIeee80211Mode *mode)
{
    auto peerHt = mib->findPeerHtState(address);
    const auto *htOperation = mib->hasHtOperation() ? &mib->getHtOperation() : nullptr;
    if (mib->isVhtOperationSupported() && mode->getVhtMcsIndex() >= 0)
        return selectPeerCompatibleVhtMode(modeSet, mib->getLocalVhtCapabilities(), mib->getLocalVhtOperation(),
                mib->findPeerVhtState(address), mode, peerHt, address, htOperation) == mode;
    return isPeerCompatibleMode(modeSet, peerHt, mode, htOperation, peerHt != nullptr);
}

static bool readAggregationLimits(const Ieee80211Mib *mib, MpduAggregationLimits& limits)
{
    auto ht = mib->findPeerHtState(limits.receiver);
    if (!ht || !ht->negotiatedCapabilities->localTxPeerRx.valid)
        return false;
    const auto& htCapabilities = ht->negotiatedCapabilities->localTxPeerRx;
    int exponent = htCapabilities.receiverMaxAmpduLengthExponent;
    limits.maxMemberLength = B(4095);
    if (limits.mode->getVhtMcsIndex() >= 0) {
        auto vht = mib->findPeerVhtState(limits.receiver);
        if (!vht)
            return false;
        const auto& capabilities = vht->advertisedCapabilities;
        const int maxMpduLengths[] = {3895, 7991, 11454};
        limits.maxMemberLength = B(maxMpduLengths[capabilities.maxMpduLengthCode]);
        exponent = capabilities.maxAmpduLengthExponent;
    }
    limits.maxLength = B((1 << (13 + exponent)) - 1);
    limits.minimumMpduStartSpacing = htCapabilities.receiverMinimumMpduStartSpacing;
    return true;
}

bool Hcf::validatePreparedData(const PreparedDataTransmission& prepared, simtime_t start) const
{
    if (prepared.cancelled || prepared.modeSet != modeSet)
        return false;
    auto header = prepared.frame->peekAtFront<Ieee80211DataHeader>();
    auto agreement = originatorBlockAckAgreementHandler ?
        originatorBlockAckAgreementHandler->getAgreement(header->getReceiverAddress(), header->getTid()) : nullptr;
    if (agreement != prepared.agreement || !agreement || !agreement->getIsAddbaResponseReceived() ||
        !isProfileAllowed(header->getReceiverAddress(), true))
        return false;
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    if (prepared.batch) {
        if (!service->isBatchValid(*prepared.batch, start))
            return false;
        auto frames = edca->getChannelOwner()->getInProgressFrames();
        for (auto member : prepared.batch->members) {
            bool queued = false;
            for (const auto& preview : prepared.batch->queued)
                queued |= preview->packet.get() == member;
            if (!queued && (!frames->containsFrame(member) || !isFrameEligible(member, true) ||
                    edca->getLifetimeHandler()->isExpired(member, start)))
                return false;
            if (!agreement->containsSequence(member->peekAtFront<Ieee80211DataHeader>()->getSequenceNumber()))
                return false;
        }
        if (!isPreparedModeCompatible(mib, modeSet, header->getReceiverAddress(), prepared.dataMode) ||
            (prepared.rtsMode && !isPreparedModeCompatible(mib, modeSet, header->getReceiverAddress(), prepared.rtsMode)) ||
            (prepared.ctsMode && rateSelection->computeResponseCtsFrameMode(prepared.rtsPrediction.get(),
                prepared.rtsPrediction->peekAtFront<Ieee80211RtsFrame>(), ResponseQueryRole::PREDICT) != prepared.ctsMode))
            return false;
        auto current = prepared.limits;
        return readAggregationLimits(mib, current) &&
            prepared.limits.maxLength == current.maxLength && prepared.limits.maxMemberLength == current.maxMemberLength &&
            prepared.limits.minimumMpduStartSpacing == current.minimumMpduStartSpacing &&
            rateSelection->computeCompressedBlockAckResponseMode(prepared.dataMode) == prepared.ackMode;
    }
    if (prepared.preparation) {
        if (!service->isPreparationValid(*prepared.preparation, start))
            return false;
    }
    else if (!edca->getChannelOwner()->getInProgressFrames()->containsFrame(prepared.frame) ||
        !isFrameEligible(prepared.frame, true) || edca->getLifetimeHandler()->isExpired(prepared.frame, start))
        return false;
    auto maxMpduLength = getHtAmsduMpduLengthLimit(header, prepared.dataMode);
    if (maxMpduLength && prepared.frame->getDataLength() > *maxMpduLength)
        return false;
    if (!isPreparedModeCompatible(mib, modeSet, header->getReceiverAddress(), prepared.dataMode) ||
        (prepared.rtsMode && !isPreparedModeCompatible(mib, modeSet, header->getReceiverAddress(), prepared.rtsMode)))
        return false;
    if (originatorAckPolicy->computeAckPolicy(prepared.frame, header, agreement) != header->getAckPolicy())
        return false;
    if (prepared.ackMode && (!modeSet->containsMode(prepared.ackMode) ||
        rateSelection->computeResponseAckFrameMode(prepared.frame, header, ResponseQueryRole::PREDICT) != prepared.ackMode))
        return false;
    if (prepared.ctsMode && (!modeSet->containsMode(prepared.ctsMode) ||
        rateSelection->computeResponseCtsFrameMode(prepared.rtsPrediction.get(),
            prepared.rtsPrediction->peekAtFront<Ieee80211RtsFrame>(), ResponseQueryRole::PREDICT) != prepared.ctsMode))
        return false;
    return true;
}

DataPreparationResult Hcf::prepareDataTransmission(FrameSequenceContext *context)
{
    Enter_Method("prepareDataTransmission");
    if (blockAckVariant != BlockAckVariant::COMPRESSED || !originatorBlockAckAgreementHandler)
        return DataPreparationResult::LEGACY;
    auto frames = context->getInProgressFrames();
    auto candidate = frames->peekFrameToTransmit();
    auto header = candidate ? dynamicPtrCast<const Ieee80211DataHeader>(candidate->peekAtFront<Ieee80211MacHeader>()) : nullptr;
    if (!header || header->getType() != ST_DATA_WITH_QOS || header->getReceiverAddress().isMulticast())
        return DataPreparationResult::LEGACY;
    if (context->getQoSContext()->txopProcedure->getLimit() == 0 && (header->getMoreFragments() || header->getFragmentNumber() != 0))
        return DataPreparationResult::LEGACY;
    auto agreement = originatorBlockAckAgreementHandler->getAgreement(header->getReceiverAddress(), header->getTid());
    if (!agreement || !agreement->getIsAddbaResponseReceived())
        return DataPreparationResult::LEGACY;
    auto prepared = std::make_unique<PreparedDataTransmission>();
    prepared->modeSet = modeSet;
    prepared->agreement = agreement;
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    auto queue = edca->getChannelOwner()->getPendingQueue();
    auto prepareQueuedData = [&](bool allowAmsdu, std::optional<b> maxMpduLength = std::nullopt) {
        if (maxMpduLength) {
            if (auto sized = dynamic_cast<IBasicBlockAckDataPreparation *>(service)) {
                auto fits = [limit = *maxMpduLength](b length) { return length <= limit; };
                prepared->preparation = sized->prepareFrame(queue, allowAmsdu, fits);
            }
            if (!prepared->preparation || prepared->preparation->packet->getDataLength() > *maxMpduLength)
                prepared->preparation = service->prepareFrame(queue, false);
        }
        else
            prepared->preparation = service->prepareFrame(queue, allowAmsdu);
        if (!prepared->preparation)
            return false;
        prepared->frame = prepared->preparation->packet.get();
        return true;
    };
    bool tryAmpdu = service->hasAMpduAggregation();
    if (frames->containsFrame(candidate))
        prepared->frame = candidate;
    else if (!prepareQueuedData(!tryAmpdu))
        return DataPreparationResult::DEFERRED;
    auto txop = context->getQoSContext()->txopProcedure;
    for (;;) {
        auto packet = prepared->frame;
        auto selected = packet->peekAtFront<Ieee80211DataHeader>();
        if (selected->getReceiverAddress() != header->getReceiverAddress() || selected->getTid() != header->getTid())
            return DataPreparationResult::DEFERRED;
        prepared->dataMode = rateSelection->computeMode(packet, selected, txop);
        if (tryAmpdu) {
            if (prepareAggregateData(context, *prepared))
                return DataPreparationResult::READY;
            tryAmpdu = false;
            if (prepared->preparation && service->hasAMsduAggregation()) {
                if (!prepareQueuedData(true))
                    return DataPreparationResult::DEFERRED;
                continue;
            }
        }
        auto maxMpduLength = getHtAmsduMpduLengthLimit(selected, prepared->dataMode);
        if (prepared->preparation && maxMpduLength && packet->getDataLength() > *maxMpduLength) {
            if (!prepareQueuedData(true, maxMpduLength))
                return DataPreparationResult::DEFERRED;
            continue;
        }
        auto policy = originatorAckPolicy->computeAckPolicy(packet, selected, agreement);
        selected = nullptr;
        auto updated = packet->removeAtFront<Ieee80211DataHeader>();
        bool retry = false;
        if (!prepared->preparation) {
            auto status = edca->getChannelOwner()->getAckHandler()->getQoSDataAckStatus(updated);
            retry = status == QosAckHandler::Status::NORMAL_ACK_NOT_ARRIVED ||
                status == QosAckHandler::Status::BLOCK_ACK_NOT_ARRIVED || status == QosAckHandler::Status::BLOCK_ACK_ARRIVED_UNACKED;
        }
        // Forwarded MSDUs can carry the preceding hop's Retry bit. Local ACK state owns this hop's retry decision.
        updated->setRetry(retry);
        updated->setAckPolicy(policy);
        packet->insertAtFront(updated);
        setFrameMode(packet, updated, prepared->dataMode);
        prepared->ackMode = recipientAckPolicy->isAckNeeded(updated) ?
            rateSelection->computeResponseAckFrameMode(packet, updated, ResponseQueryRole::PREDICT) : nullptr;
        bool protect = rtsPolicy->isRtsNeeded(packet, updated);
        prepared->setRtsPrediction(nullptr);
        prepared->rtsMode = nullptr;
        prepared->ctsMode = nullptr;
        if (protect) {
            prepared->setRtsPrediction(new Packet("prepared-RTS", rtsProcedure->buildRtsFrame(updated)));
            prepared->rtsPrediction->insertAtBack(makeShared<Ieee80211MacTrailer>());
            auto rts = prepared->rtsPrediction->peekAtFront<Ieee80211RtsFrame>();
            prepared->rtsMode = rateSelection->computeRtsMode(prepared->rtsPrediction.get(), rts, txop,
                getBondedRtsWidthLimit(prepared->dataMode->getDataMode()->getBandwidth()));
            setFrameMode(prepared->rtsPrediction.get(), rts, prepared->rtsMode);
            prepared->ctsMode = rateSelection->computeResponseCtsFrameMode(prepared->rtsPrediction.get(), rts, ResponseQueryRole::PREDICT);
        }
        if (validatePreparedData(*prepared, simTime() + context->getIfs()) &&
            canAdmitPreparedData(context, *prepared, context->getIfs(), protect)) {
            context->getQoSContext()->preparedData = std::move(prepared);
            return DataPreparationResult::READY;
        }
        if (!prepared->preparation || !prepared->preparation->aggregate || !prepareQueuedData(false))
            return DataPreparationResult::DEFERRED;
    }
}

bool Hcf::prepareAggregateData(FrameSequenceContext *context, const PreparedDataTransmission& selected)
{
    auto ht = dynamic_cast<const Ieee80211HtMode *>(selected.dataMode);
    auto vht = dynamic_cast<const Ieee80211VhtMode *>(selected.dataMode);
    bool bonded = par("vhtSingleMpdu").boolValue();
    bool htSupported = ht && (ht->getDataMode()->getBandwidth() == MHz(20) || rx->requiresSecondaryChannelCheck()) && !ht->isHtShortGuardInterval() &&
            ht->getPreambleMode()->getPreambleFormat() == Ieee80211HtPreambleMode::HT_PREAMBLE_MIXED;
    bool vhtSupported = bonded && vht && !vht->isVhtShortGuardInterval() &&
            vht->getDataMode()->getNumberOfSpatialStreams() == 1 && vht->getDataMode()->getBandwidth() <= MHz(80);
    if (!htSupported && !vhtSupported)
        return false;
    auto header = selected.frame->peekAtFront<Ieee80211DataHeader>();
    if (header->getAMsduPresent() || header->getMoreFragments() || header->getFragmentNumber() != 0)
        return false;
    auto prepared = std::make_unique<PreparedDataTransmission>();
    prepared->modeSet = modeSet;
    prepared->agreement = selected.agreement;
    prepared->dataMode = selected.dataMode;
    auto& limits = prepared->limits;
    limits.receiver = header->getReceiverAddress();
    limits.transmitter = mac->getAddress();
    limits.tid = header->getTid();
    limits.windowStart = selected.agreement->getStartingSequenceNumber();
    limits.windowSize = selected.agreement->getWindowSize();
    limits.mode = selected.dataMode;
    if (!readAggregationLimits(mib, limits))
        return false;
    auto owner = edca->getChannelOwner();
    std::vector<Packet *> retained;
    for (auto packet : context->getInProgressFrames()->getEligibleFrames()) {
        auto data = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
        if (data && data->getReceiverAddress() == limits.receiver && data->getTid() == limits.tid &&
            !data->getAMsduPresent() && !data->getMoreFragments() && data->getFragmentNumber() == 0 &&
            selected.agreement->containsSequence(data->getSequenceNumber()))
            retained.push_back(packet);
    }
    auto isRetry = [owner](Packet *packet) {
        return owner->getAckHandler()->getQoSDataAckStatus(packet->peekAtFront<Ieee80211DataHeader>()) !=
            QosAckHandler::Status::FRAME_NOT_YET_TRANSMITTED;
    };
    std::stable_sort(retained.begin(), retained.end(), [&](Packet *left, Packet *right) {
        if (isRetry(left) != isRetry(right))
            return isRetry(left);
        return OriginatorBlockAckAgreement::computeSequenceDistance(limits.windowStart,
            left->peekAtFront<Ieee80211DataHeader>()->getSequenceNumber()) <
            OriginatorBlockAckAgreement::computeSequenceDistance(limits.windowStart,
                right->peekAtFront<Ieee80211DataHeader>()->getSequenceNumber());
    });
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    prepared->batch = service->prepareBatch(owner->getPendingQueue(), retained, limits);
    if (!prepared->batch)
        return false;
    auto& batch = *prepared->batch;
    const IIeee80211Mode *rtsMode = nullptr;
    while (!batch.members.empty()) {
        if (batch.members.size() == 1 && (!batch.queued.empty() || !isRetry(batch.members.front())))
            break;
        prepared->frame = batch.members.front();
        prepared->setEnvelope(service->buildAggregate(batch, limits));
        if (!prepared->envelope)
            break;
        prepared->ackMode = rateSelection->computeCompressedBlockAckResponseMode(prepared->dataMode);
        auto data = prepared->frame->peekAtFront<Ieee80211DataHeader>();
        bool protect = rtsPolicy->isRtsNeeded(prepared->envelope.get(), data);
        prepared->setRtsPrediction(nullptr);
        prepared->rtsMode = prepared->ctsMode = nullptr;
        if (protect) {
            prepared->setRtsPrediction(new Packet("prepared-RTS", rtsProcedure->buildRtsFrame(data)));
            prepared->rtsPrediction->insertAtBack(makeShared<Ieee80211MacTrailer>());
            auto rts = prepared->rtsPrediction->peekAtFront<Ieee80211RtsFrame>();
            if (!rtsMode)
                rtsMode = rateSelection->computeRtsMode(prepared->rtsPrediction.get(), rts,
                    context->getQoSContext()->txopProcedure, getBondedRtsWidthLimit(prepared->dataMode->getDataMode()->getBandwidth()), true);
            prepared->rtsMode = rtsMode;
            setFrameMode(prepared->rtsPrediction.get(), rts, rtsMode);
            prepared->ctsMode = rateSelection->computeResponseCtsFrameMode(prepared->rtsPrediction.get(), rts, ResponseQueryRole::PREDICT);
            if (!isOfdmProtectionMode(rtsMode) || !isOfdmProtectionMode(prepared->ctsMode))
                throw cRuntimeError("HT A-MPDU protection requires non-HT OFDM or ERP-OFDM RTS and CTS modes");
        }
        if (validatePreparedData(*prepared, simTime() + context->getIfs()) &&
            canAdmitPreparedData(context, *prepared, context->getIfs(), protect)) {
            context->getQoSContext()->preparedData = std::move(prepared);
            return true;
        }
        auto removed = batch.members.back();
        batch.members.pop_back();
        batch.queued.erase(std::remove_if(batch.queued.begin(), batch.queued.end(),
            [removed](const std::unique_ptr<PreparedQosData>& preview) { return preview->packet.get() == removed; }), batch.queued.end());
    }
    return false;
}

Packet *Hcf::prepareAggregateTransmission()
{
    Enter_Method("prepareAggregateTransmission");
    auto context = frameSequenceHandler->getContext();
    auto prepared = context->getQoSContext()->preparedData.get();
    bool completingOpeningRts = context->getNumSteps() == 3 &&
        dynamic_cast<RtsTransmitStep *>(context->getStep(0)) != nullptr &&
        context->getStep(1)->getCompletion() == IFrameSequenceStep::Completion::ACCEPTED;
    if (!prepared || !prepared->batch || !validatePreparedData(*prepared, simTime()) ||
        !canAdmitPreparedData(context, *prepared, SIMTIME_ZERO, false, completingOpeningRts,
            check_and_cast<AmpduTransmitStep *>(context->getLastStep())->getIfs()))
        return nullptr;
    auto owner = edca->getChannelOwner();
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    std::vector<Packet *> committed;
    if (!service->commitPreparedBatch(*prepared->batch, committed))
        return nullptr;
    for (auto packet : committed)
        owner->getInProgressFrames()->adoptPreparedFrame(packet);
    auto txop = owner->getTxopProcedure();
    auto response = modeSet->getSifsTime() + prepared->ackMode->getDuration(LENGTH_COMPRESSED_BLOCKACK);
    if (txop->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION)
        prepared->duration = encodeDuration(response, true);
    else {
        auto ppduDuration = prepared->dataMode->getDuration(prepared->envelope->getDataLength());
        auto cost = computePreparedDataTiming(*prepared, txop, false).completeDuration;
        auto reservation = std::max(SIMTIME_ZERO, txop->getReservationEnd() - simTime());
        auto remaining = std::max(SIMTIME_ZERO, txop->getStart() + txop->getLimit() - simTime());
        bool overrun = txop->getLimit() > 0 && cost > txop->getRemaining() &&
            isInitialDataException(context, *prepared);
        prepared->duration = overrun ? computeMultipleProtectionDuration(0, 0, 0, ppduDuration, cost, false) :
            computeMultipleProtectionDuration(txop->getLimit(), remaining, reservation, ppduDuration,
                cost, txop->getReservationEnd() != 0);
    }
    for (auto packet : prepared->batch->members) {
        auto data = packet->removeAtFront<Ieee80211DataHeader>();
        auto status = owner->getAckHandler()->getQoSDataAckStatus(data);
        data->setRetry(status != QosAckHandler::Status::FRAME_NOT_YET_TRANSMITTED);
        data->setAckPolicy(NORMAL_ACK);
        data->setDurationField(prepared->duration);
        packet->insertAtFront(data);
        tx->finalizeMpdu(packet);
    }
    prepared->setEnvelope(service->buildAggregate(*prepared->batch, prepared->limits));
    ASSERT(prepared->envelope);
    prepared->envelope->addTagIfAbsent<Ieee80211ModeReq>()->setMode(prepared->dataMode);
    prepared->submitted = true;
    for (auto packet : prepared->batch->members) {
        prepared->agreement->recordTransmittedData(packet->getTag<Ieee80211DataSequenceTag>()->getAllocationIndex());
        RateSelection::emitDatarateSelected(this, packet->peekAtFront<Ieee80211DataHeader>(), prepared->dataMode);
    }
    return prepared->envelope.get();
}

void Hcf::aggregateTransmissionCancelled()
{
    Enter_Method("aggregateTransmissionCancelled");
    frameSequenceHandler->transmissionCancelled();
    mac->sendDownPendingRadioConfigMsg();
}

void Hcf::processAggregateOutcome(const Ptr<const Ieee80211CompressedBlockAck>& response)
{
    auto context = frameSequenceHandler->getContext();
    auto prepared = context->getQoSContext()->preparedData.get();
    auto owner = edca->getChannelOwner();
    auto agreement = originatorBlockAckAgreementHandler->getAgreement(prepared->limits.receiver, prepared->limits.tid);
    if (prepared->cancelled || !prepared->submitted || !agreement || agreement != prepared->agreement)
        return;
    auto frames = owner->getInProgressFrames();
    std::set<std::pair<MacAddress, std::pair<Tid, SequenceControlField>>> acked;
    if (response) {
        acked = owner->getAckHandler()->processReceivedCompressedBlockAck(response, agreement);
        originatorBlockAckAgreementHandler->processReceivedBlockAck(response, this);
        auto step = check_and_cast<AmpduTransmitStep *>(context->getStepBeforeLast());
        rx->successfulFrameTransmitted(step->getPpduEnd(), prepared->duration);
    }
    else {
        owner->getRecoveryProcedure()->edcaTransmissionFailed();
        agreement->setPendingProbe(true);
    }
    for (auto packet : prepared->batch->members) {
        if (!frames->containsFrame(packet))
            continue;
        auto data = packet->peekAtFront<Ieee80211DataHeader>();
        bool acknowledged = response && owner->getAckHandler()->getQoSDataAckStatus(data) == QosAckHandler::Status::BLOCK_ACK_ARRIVED_ACKED;
        FrameTransmissionDetails details;
        details.setStatus(acknowledged ? FRAME_TRANSMISSION_STATUS_ACKNOWLEDGED : FRAME_TRANSMISSION_STATUS_UNACKNOWLEDGED);
        emit(Ieee80211Mac::frameTransmissionOutcomeSignal, packet, &details);
        if (!acknowledged) {
            owner->getRecoveryProcedure()->implicitBlockAckMemberFailed(packet, data);
            if (!response)
                owner->getAckHandler()->processFailedImplicitBlockAckMember(data);
            auto updated = packet->removeAtFront<Ieee80211DataHeader>();
            updated->setRetry(true);
            packet->insertAtFront(updated);
        }
    }
    for (int i = 0; i < frames->getLength(); i++) {
        auto data = dynamicPtrCast<const Ieee80211DataHeader>(frames->getFrames(i)->peekAtFront<Ieee80211MacHeader>());
        if (data && owner->getAckHandler()->getQoSDataAckStatus(data) == QosAckHandler::Status::BLOCK_ACK_ARRIVED_ACKED)
            owner->getRecoveryProcedure()->dropFrame(data);
    }
    frames->dropFrames(acked);
    owner->getAckHandler()->dropFrames(acked);
    advanceOriginatorWindows();
    completeTransfers();
}

simtime_t Hcf::forecastSingleProtectionSuccessor(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header,
        TxopProcedure *txop, InProgressFrames *frames, simtime_t completionTime)
{
    // The current group sequence cannot continue. Zero-limit fragments use a separate forecast.
    if (header->getReceiverAddress().isMulticast() || txop->getLimit() == 0)
        return SIMTIME_ZERO;
    auto candidate = frames->getPendingFrameFor(packet);
    if (!candidate || candidate->peekAtFront<Ieee80211MacHeader>()->getReceiverAddress().isMulticast())
        return SIMTIME_ZERO;
    auto qos = frameSequenceHandler->getContext()->getQoSContext();
    if (qos->continuationWidthAllowed && !qos->continuationWidthAllowed(candidate))
        return SIMTIME_ZERO;
    auto timing = estimatePendingExchange(std::unique_ptr<Packet>(candidate->dup()), txop, nullptr);
    return completionTime + modeSet->getSifsTime() + timing.completeDuration <= txop->getStart() + txop->getLimit() ?
        timing.firstFrameExchangeDuration : SIMTIME_ZERO;
}

Hcf::PendingExchangeTiming Hcf::estimatePendingExchange(std::unique_ptr<Packet> forecast, TxopProcedure *txop,
        OriginatorBlockAckAgreement *agreement)
{
    auto nextHeader = forecast->peekAtFront<Ieee80211DataOrMgmtHeader>();
    if (auto data = dynamicPtrCast<const Ieee80211DataHeader>(nextHeader)) {
        auto policy = originatorAckPolicy->computeAckPolicy(forecast.get(), data, agreement);
        auto updated = forecast->removeAtFront<Ieee80211DataHeader>();
        updated->setAckPolicy(policy);
        forecast->insertAtFront(updated);
        nextHeader = forecast->peekAtFront<Ieee80211DataOrMgmtHeader>();
    }
    auto dataMode = rateSelection->computeMode(forecast.get(), nextHeader, txop);
    setFrameMode(forecast.get(), nextHeader, dataMode);
    auto sifs = modeSet->getSifsTime();
    auto nextData = dynamicPtrCast<const Ieee80211DataHeader>(nextHeader);
    // Prepared Compressed DATA is sized and admitted with its own response mode.
    bool usesPreparedData = blockAckVariant == BlockAckVariant::COMPRESSED &&
        agreement && agreement->getIsAddbaResponseReceived() && nextData && nextData->getType() == ST_DATA_WITH_QOS;
    bool boundResponses = !usesPreparedData && usesMultipleProtectionResponseBounds(txop, nextHeader);
    auto bound = boundResponses ? std::optional<simtime_t>(par("multipleProtectionResponseAirtimeBound").doubleValue()) : std::nullopt;
    bool budgetPropagation = boundResponses || (usesPreparedData && txop->getLimit() > 0 &&
        txop->getProtectionMechanism() == TxopProcedure::MULTIPLE_PROTECTION);
    auto roundTrip = budgetPropagation ? getMultipleProtectionResponseRoundTripTimeBound() : SIMTIME_ZERO;
    auto dataDuration = computeMpduDuration(dataMode, forecast->getDataLength());
    auto dataTiming = estimateDataExchange(forecast.get(), nextHeader, dataDuration, bound, roundTrip);
    if (rtsPolicy->isRtsNeeded(forecast.get(), nextHeader)) {
        Packet rts("forecast-RTS", rtsProcedure->buildRtsFrame(nextHeader));
        rts.insertAtBack(makeShared<Ieee80211MacTrailer>());
        auto rtsHeader = rts.peekAtFront<Ieee80211RtsFrame>();
        auto rtsMode = rateSelection->computeRtsMode(&rts, rtsHeader, txop,
            getBondedRtsWidthLimit(dataMode->getDataMode()->getBandwidth()));
        setFrameMode(&rts, rtsHeader, rtsMode);
        auto rtsDuration = rtsMode->getDuration(rts.getDataLength());
        auto ctsDuration = estimateCtsAirtime(&rts, rtsHeader, bound);
        // The field estimates the next holder frame and its response, not its whole protected exchange.
        auto protectionCost = rtsDuration + sifs + ctsDuration;
        auto timing = computeProtectedExchangeTiming(rtsDuration, ctsDuration, roundTrip, dataDuration, dataTiming.completeDuration);
        return {rtsDuration, protectionCost, timing.completeDuration, timing.protectedPpduEndOffset};
    }
    return {dataDuration, dataTiming.completeDuration, dataTiming.completeDuration, SIMTIME_ZERO};
}

simtime_t Hcf::forecastMultipleProtectionSuccessor(const FrameSequenceContext *context, Packet *current,
        simtime_t ppduEnd, simtime_t protectedPpduEnd, simtime_t completionTime)
{
    auto qos = context->getQoSContext();
    auto txop = qos->txopProcedure;
    auto sifs = modeSet->getSifsTime();
    auto deadline = txop->getStart() + txop->getLimit();
    auto latestEnd = ppduEnd + (deadline - ppduEnd).trunc(SIMTIME_US);
    auto successorStart = completionTime + sifs;
    auto header = current->peekAtFront<Ieee80211MacHeader>();
    if (successorStart >= latestEnd || header->getReceiverAddress().isMulticast())
        return SIMTIME_ZERO;
    auto reserveIfEncodable = [&](const PendingExchangeTiming& timing) -> simtime_t {
        auto endpoint = std::max(txop->getReservationEnd(), successorStart + timing.completeDuration);
        auto preserveEndpoint = [&](simtime_t frameEnd) {
            endpoint = computeEncodedReservationEnd(frameEnd, endpoint, false);
            return endpoint <= deadline && endpoint - frameEnd <= SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US);
        };
        // IEEE Std 802.11-2024, 9.2.5.1 and 9.2.5.2(b): each holder PPDU must
        // preserve the previously advertised endpoint on its own microsecond grid.
        if (!preserveEndpoint(ppduEnd) ||
            (protectedPpduEnd != SIMTIME_ZERO && !preserveEndpoint(protectedPpduEnd)) ||
            !preserveEndpoint(successorStart + timing.firstPpduDuration) ||
            (timing.protectedPpduEndOffset != SIMTIME_ZERO && !preserveEndpoint(successorStart + timing.protectedPpduEndOffset)))
            return SIMTIME_ZERO;
        return sifs + timing.completeDuration;
    };

    // Schedule one more exchange in this AC. A due BAR has priority over DATA.
    auto data = dynamicPtrCast<const Ieee80211DataHeader>(header);
    auto frames = context->getInProgressFrames();
    if (data && qos->blockAckAgreementHandler) {
        auto [peer, sequence, tid] = qos->ackPolicy->computeBlockAckReqParametersAfterData(frames, txop,
            qos->blockAckAgreementHandler, current, completionTime);
        if (tid != -1) {
            auto bar = qos->blockAckVariant == BlockAckVariant::BASIC ?
                originatorBlockAckProcedure->buildBasicBlockAckReqFrame(peer, tid, sequence) :
                originatorBlockAckProcedure->buildCompressedBlockAckReqFrame(peer, tid, sequence);
            Packet request("forecast-BAR", bar);
            request.insertAtBack(makeShared<Ieee80211MacTrailer>());
            auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(bar);
            auto mode = compressed ? rateSelection->computeCompressedBlockAckReqMode(&request, compressed, false) :
                rateSelection->computeMode(&request, bar, txop);
            setFrameMode(&request, bar, mode);
            auto barDuration = mode->getDuration(request.getDataLength());
            auto cost = computeReservedBlockAckExchangeDuration(&request, bar, barDuration, txop);
            return reserveIfEncodable({barDuration, cost, cost, SIMTIME_ZERO});
        }
    }

    auto next = frames->peekFrameToTransmitExcluding(current);
    auto prepared = qos->preparedData.get();
    if (next && prepared && prepared->preparation) {
        const auto& ids = prepared->preparation->sourceIds;
        if (std::find(ids.begin(), ids.end(), next->getId()) != ids.end()) {
            auto queue = prepared->preparation->queue;
            queueing::CPacketFilterFunction filter([&](const Packet *packet) {
                return std::find(ids.begin(), ids.end(), packet->getId()) == ids.end() && isFrameEligible(packet, false);
            });
            auto module = dynamic_cast<cModule *>(queue);
            next = queue->canPullPacket(module ? module->gate("out") : nullptr, &filter);
        }
    }
    if (!next || frames->isExpired(next, successorStart))
        return SIMTIME_ZERO;
    if (qos->continuationWidthAllowed && !qos->continuationWidthAllowed(next))
        return SIMTIME_ZERO;
    auto nextHeader = next->peekAtFront<Ieee80211DataOrMgmtHeader>();
    if (nextHeader->getReceiverAddress().isMulticast())
        return SIMTIME_ZERO;
    auto nextData = dynamicPtrCast<const Ieee80211DataHeader>(nextHeader);
    auto agreement = nextData && qos->blockAckAgreementHandler ?
        qos->blockAckAgreementHandler->getAgreement(nextHeader->getReceiverAddress(), nextData->getTid()) : nullptr;
    std::unique_ptr<Packet> forecast(next->dup());
    if (!frames->containsFrame(next)) {
        // With Block Ack disabled, TXOP continuation extracts the normal queue-head aggregate.
        if (!qos->blockAckAgreementHandler) {
            if (auto service = dynamic_cast<IOriginatorQosMacDataService *>(originatorDataService)) {
                if (auto aggregate = service->previewAggregate(edca->getChannelOwner()->getPendingQueue(), next, successorStart))
                    forecast = std::move(aggregate);
            }
        }
        // Supply a missing sequence number before checking the agreement window.
        // An uncommitted prepared DATA consumes the first number in the same sequence space.
        if (nextData && nextData->getType() == ST_DATA_WITH_QOS && !nextData->getSequenceNumber().isSpecified()) {
            auto sequence = frames->getCandidateSequenceNumber(next);
            if (prepared && prepared->preparation && prepared->frame == current && data &&
                data->getReceiverAddress() == nextData->getReceiverAddress() && data->getTid() == nextData->getTid())
                sequence = sequence + 1;
            auto updated = forecast->removeAtFront<Ieee80211DataHeader>();
            updated->setSequenceNumber(sequence);
            forecast->insertAtFront(updated);
        }
        // Only the first MPDU of a queued datagram needs to fit this continuation.
        if (auto service = dynamic_cast<IBasicBlockAckDataPreparation *>(originatorDataService)) {
            if (auto fragment = service->previewBasicFirstMpdu(forecast.get()))
                forecast = std::move(fragment);
        }
    }
    if (mib->isVhtOperationSupported() && par("vhtSingleMpdu").boolValue() &&
            rtsPolicy->isRtsNeeded(forecast.get(), forecast->peekAtFront<Ieee80211DataOrMgmtHeader>())) {
        auto candidate = forecast->peekAtFront<Ieee80211DataOrMgmtHeader>();
        auto opener = dynamic_cast<RtsTransmitStep *>(context->getStep(0));
        if (mib->findPeerVhtState(candidate->getReceiverAddress()) ||
                (opener && opener->getFrameToTransmit()->findTag<Ieee80211BandwidthSignalingReq>()))
            return SIMTIME_ZERO;
    }
    return reserveIfEncodable(estimatePendingExchange(std::move(forecast), txop, agreement));
}

simtime_t Hcf::computePositiveProtectionDuration(const FrameSequenceContext *context, Packet *current,
        simtime_t start, simtime_t ppdu, simtime_t cost, simtime_t protectedPpduEndOffset, bool completingOpeningRts)
{
    auto txop = context->getQoSContext()->txopProcedure;
    auto deadline = txop->getStart() + txop->getLimit();
    auto previousEnd = txop->getReservationEnd();
    auto ppduEnd = start + ppdu;
    // The opening RTS can reserve past the deadline because of its exchange allowance or field rounding.
    // Complete its admitted DATA against that reservation without forecasting a successor.
    if (completingOpeningRts && previousEnd > deadline)
        return encodeDuration(previousEnd - ppduEnd, true);
    auto protectedPpduEnd = protectedPpduEndOffset == SIMTIME_ZERO ? SIMTIME_ZERO : start + protectedPpduEndOffset;
    auto pending = cost + forecastMultipleProtectionSuccessor(context, current, ppduEnd, protectedPpduEnd, start + cost);
    return computeMultipleProtectionDuration(txop->getLimit(), std::max(SIMTIME_ZERO, deadline - start),
        std::max(SIMTIME_ZERO, previousEnd - start), ppdu, pending, previousEnd != 0);
}

simtime_t Hcf::reserveBasicDataContinuation(const FrameSequenceContext *context, Packet *candidate,
        const MacAddress& peer, Tid tid, simtime_t budget, simtime_t start, Packet *precedingData)
{
    bool followsBar = !precedingData;
    if (!candidate || budget <= modeSet->getSifsTime())
        return SIMTIME_ZERO;
    auto qos = context->getQoSContext();
    if (qos->continuationWidthAllowed && !qos->continuationWidthAllowed(candidate))
        return SIMTIME_ZERO;
    auto data = dynamicPtrCast<const Ieee80211DataHeader>(candidate->peekAtFront<Ieee80211MacHeader>());
    auto agreement = qos->blockAckAgreementHandler->getAgreement(peer, tid);
    if (!data || data->getType() != ST_DATA_WITH_QOS || data->getReceiverAddress() != peer || data->getTid() != tid ||
        !agreement || !agreement->getIsAddbaResponseReceived())
        return SIMTIME_ZERO;

    auto frames = context->getInProgressFrames();
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    auto preparation = dynamic_cast<IBasicBlockAckDataPreparation *>(service);
    auto numbered = frames->containsFrame(candidate);
    std::unique_ptr<PreparedQosData> preview;
    std::unique_ptr<Packet> firstFragment;
    if (numbered) {
        if (frames->isExpired(candidate, start))
            return SIMTIME_ZERO;
    }
    else {
        auto ackPreview = dynamic_cast<const IBasicBlockAckDataPreview *>(originatorAckPolicy);
        if (!preparation || !ackPreview)
            return SIMTIME_ZERO;
        auto candidateId = candidate->getId();
        auto mode = rateSelection->computeMode(candidate, data, qos->txopProcedure);
        if (precedingData && service->hasAMsduAggregation()) {
            auto airtime = mode->getDuration(candidate->getDataLength());
            auto minimum = encodeDuration(modeSet->getSifsTime() + airtime, false);
            budget = leaveBasicFeedbackAirtime(context, candidate, budget, minimum, start + airtime, precedingData);
        }
        auto fits = [this, mode, budget](b length) {
            return encodeDuration(modeSet->getSifsTime() + mode->getDuration(length), false) <= budget;
        };
        auto eligible = [&](Packet *packet) {
            auto first = preparation->previewBasicFirstMpdu(packet);
            auto candidatePacket = first ? first.get() : packet;
            return originatorAckPolicy->isBlockAckPolicyEligibleFrame(candidatePacket, candidatePacket->peekAtFront<Ieee80211DataHeader>());
        };
        preview = prepareBasicSizedData(edca->getChannelOwner()->getPendingQueue(), true, data, fits, eligible);
        if (!preview || preview->sourceIds.front() != candidateId || !service->isPreparationValid(*preview, start))
            return SIMTIME_ZERO;
        firstFragment = preparation->previewBasicFirstMpdu(preview->packet.get());
        if (firstFragment)
            take(firstFragment.get());
        candidate = firstFragment ? firstFragment.get() : preview->packet.get();
        data = candidate->peekAtFront<Ieee80211DataHeader>();
    }
    if (!originatorAckPolicy->isBlockAckPolicyEligibleFrame(candidate, data) ||
        (data->getAMsduPresent() && !agreement->isAMsduPermitted()) ||
        (!followsBar && !agreement->containsSequence(data->getSequenceNumber())))
        return SIMTIME_ZERO;
    auto mode = rateSelection->computeMode(candidate, data, qos->txopProcedure);
    auto duration = encodeDuration(modeSet->getSifsTime() + mode->getDuration(candidate->getDataLength()), false);
    if (duration > budget)
        return SIMTIME_ZERO;
    if (followsBar) {
        qos->plannedPostBarData = std::move(preview);
        return duration;
    }
    if (preview) {
        auto extracted = preparation->commitBasicFrames(*preview);
        if (!extracted)
            return SIMTIME_ZERO;
        candidate = extracted->front();
        for (auto frame : *extracted)
            frames->adoptPreparedFrame(frame);
    }
    qos->plannedBasicDataId = candidate->getId();
    return duration;
}

bool Hcf::canSendBasicFragmentBeforeFeedback(Edcaf *edcaf, Packet *candidate, simtime_t completion, simtime_t expiry)
{
    auto frames = edcaf->getInProgressFrames();
    if (edca->getChannelOwner() != edcaf || !frameSequenceHandler->isSequenceRunning() || !frames->containsFrame(candidate))
        return false;
    auto txop = edcaf->getTxopProcedure();
    if (txop->getLimit() <= SIMTIME_ZERO || txop->getProtectionMechanism() != TxopProcedure::SINGLE_PROTECTION)
        return false;
    auto header = candidate->peekAtFront<Ieee80211DataHeader>();
    if (header->getFragmentNumber() == 0 && !header->getMoreFragments())
        return false;
    auto qos = frameSequenceHandler->getContext()->getQoSContext();
    if (qos->plannedBasicDataId != candidate->getId() && rtsPolicy->isRtsNeeded(candidate, header))
        return false;
    auto peer = header->getReceiverAddress();
    auto tid = header->getTid();
    auto agreement = originatorBlockAckAgreementHandler->getAgreement(peer, tid);
    if (originatorAckPolicy->computeAckPolicy(candidate, header, agreement) != BLOCK_ACK)
        return false;
    auto dataMode = rateSelection->computeMode(candidate, header, txop);
    auto dataAirtime = dataMode->getDuration(candidate->getDataLength());
    auto sifs = modeSet->getSifsTime();
    if (completion == simTime() && (dataAirtime >= rx->getTxnavRemaining() || sifs + dataAirtime > rx->getTxnavRemaining()))
        return false;
    auto bar = originatorBlockAckProcedure->buildBasicBlockAckReqFrame(peer, tid, agreement->getStartingSequenceNumber());
    Packet request("forecast-BAR", bar);
    request.insertAtBack(makeShared<Ieee80211MacTrailer>());
    auto mode = rateSelection->computeMode(&request, bar, txop);
    setFrameMode(&request, bar, mode);
    auto feedback = encodeDuration(sifs + computeBlockAckExchangeDuration(&request, bar, mode->getDuration(request.getDataLength())), false);
    auto end = completion + sifs + dataAirtime + feedback;
    return end < std::min(expiry, frames->getLifetimeDeadline(candidate)) &&
        end <= txop->getStart() + txop->getLimit();
}

void Hcf::commitPostBarData(const FrameSequenceContext *context, const Ptr<const Ieee80211BasicBlockAck>& response)
{
    auto qos = context->getQoSContext();
    auto preview = std::move(qos->plannedPostBarData);
    auto budget = std::min({qos->plannedPostBarDuration, qos->txopProcedure->getRemaining(), response->getDurationField()});
    auto ifs = modeSet->getSifsTime();
    if (budget <= ifs)
        return;
    auto frames = context->getInProgressFrames();
    auto candidate = frames->peekFrameToTransmit();
    if (!candidate ||
        originatorAckPolicy->isBlockAckReqNeeded(frames, qos->txopProcedure, qos->blockAckAgreementHandler))
        return;
    auto candidateHeader = dynamicPtrCast<const Ieee80211DataHeader>(candidate->peekAtFront<Ieee80211MacHeader>());
    auto peer = response->getTransmitterAddress();
    auto tid = response->getTidInfo();
    if (!candidateHeader || candidateHeader->getType() != ST_DATA_WITH_QOS ||
        candidateHeader->getReceiverAddress() != peer || candidateHeader->getTid() != tid)
        return;
    auto agreement = qos->blockAckAgreementHandler->getAgreement(peer, tid);
    if (!agreement || !agreement->getIsAddbaResponseReceived())
        return;
    auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
    auto preparation = dynamic_cast<IBasicBlockAckDataPreparation *>(service);
    auto start = simTime() + ifs;
    if (frames->containsFrame(candidate)) {
        if (frames->isExpired(candidate, start))
            return;
        preview.reset();
    }
    else if (!preview || preview->sourceIds.front() != candidate->getId() || !service->isPreparationValid(*preview, start)) {
        auto ackPreview = dynamic_cast<const IBasicBlockAckDataPreview *>(originatorAckPolicy);
        if (!preparation || !ackPreview)
            return;
        auto candidateId = candidate->getId();
        auto queue = edca->getChannelOwner()->getPendingQueue();
        auto mode = rateSelection->computeMode(candidate, candidateHeader, qos->txopProcedure);
        auto fits = [this, mode, ifs, budget](b length) {
            return encodeDuration(ifs + mode->getDuration(length), false) <= budget;
        };
        auto eligible = [&](Packet *packet) {
            auto first = preparation->previewBasicFirstMpdu(packet);
            auto candidatePacket = first ? first.get() : packet;
            return originatorAckPolicy->isBlockAckPolicyEligibleFrame(candidatePacket, candidatePacket->peekAtFront<Ieee80211DataHeader>());
        };
        preview = prepareBasicSizedData(queue, true, candidateHeader, fits, eligible);
        if (preview && preview->aggregate && !service->isPreparationValid(*preview, start))
            preview = service->prepareFrame(queue, false);
        if (!preview || preview->sourceIds.front() != candidateId || !service->isPreparationValid(*preview, start))
            return;
    }
    auto firstFragment = preview ? preparation->previewBasicFirstMpdu(preview->packet.get()) : nullptr;
    if (firstFragment)
        take(firstFragment.get());
    auto packet = candidate;
    if (preview)
        packet = firstFragment ? firstFragment.get() : preview->packet.get();
    auto header = packet->peekAtFront<Ieee80211DataHeader>();
    if ((header->getAMsduPresent() && !agreement->isAMsduPermitted()) ||
        qos->ackPolicy->computeAckPolicy(packet, header, agreement) != BLOCK_ACK)
        return;
    auto mode = rateSelection->computeMode(packet, header, qos->txopProcedure);
    auto airtime = computeMpduDuration(mode, packet->getDataLength());
    if (ifs + airtime > budget || airtime >= rx->getTxnavRemaining())
        return;
    if (preview) {
        auto extracted = preparation->commitBasicFrames(*preview);
        if (!extracted)
            return;
        candidate = extracted->front();
        for (auto frame : *extracted)
            frames->adoptPreparedFrame(frame);
    }
    qos->plannedBasicDataId = candidate->getId();
}

bool Hcf::transmitFrame(Packet *packet, simtime_t ifs)
{
    Enter_Method("transmitFrame");
    auto channelOwner = edca->getChannelOwner();
    if (channelOwner) {
        auto context = frameSequenceHandler->getContext();
        auto prepared = context->getQoSContext()->preparedData.get();
        if (dynamic_cast<AmpduTransmitStep *>(context->getLastStep())) {
            if (!prepared || !validatePreparedData(*prepared, simTime() + ifs) ||
                (!std::isnan(context->getQoSContext()->exchangeWidth.get()) &&
                 prepared->dataMode->getDataMode()->getBandwidth() != context->getQoSContext()->exchangeWidth) ||
                !canAdmitPreparedData(context, *prepared, ifs, false))
                return false;
            tx->transmitAggregate(ifs, this);
            return true;
        }
        auto header = packet->peekAtFront<Ieee80211MacHeader>();
        auto rtsStep = dynamic_cast<RtsTransmitStep *>(context->getLastStep());
        bool dataAfterCts = false;
        if (dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header) && context->getNumSteps() >= 3) {
            auto precedingRts = dynamic_cast<RtsTransmitStep *>(context->getStep(context->getNumSteps() - 3));
            auto receiveStep = dynamic_cast<IReceiveStep *>(context->getStepBeforeLast());
            dataAfterCts = precedingRts && precedingRts->getProtectedFrame() == packet && receiveStep &&
                receiveStep->getCompletion() == IFrameSequenceStep::Completion::ACCEPTED &&
                receiveStep->getReceivedFrame()->peekAtFront<Ieee80211MacHeader>()->getType() == ST_CTS;
        }
        bool completingOpeningRts = dataAfterCts && context->getNumSteps() == 3;
        bool preparedStep = prepared && (prepared->frame == packet ||
            (rtsStep && rtsStep->getProtectedFrame() == prepared->frame));
        if (rtsStep && mib->isVhtOperationSupported() && par("vhtSingleMpdu").boolValue()) {
            bool vhtPeer = mib->findPeerVhtState(header->getReceiverAddress()) != nullptr;
            auto opener = dynamic_cast<RtsTransmitStep *>(context->getStep(0));
            if (context->getNumSteps() > 1 && (vhtPeer ||
                    (opener && opener->getFrameToTransmit()->findTag<Ieee80211BandwidthSignalingReq>())))
                return false;
            if (vhtPeer) {
                Hz width = context->getQoSContext()->exchangeWidth;
                if (std::isnan(width.get())) {
                    auto dataPacket = const_cast<Packet *>(rtsStep->getProtectedFrame());
                    auto data = dataPacket->peekAtFront<Ieee80211DataOrMgmtHeader>();
                    auto dataMode = preparedStep ? prepared->dataMode :
                            rateSelection->computeMode(dataPacket, data, context->getQoSContext()->txopProcedure);
                    width = dataMode->getDataMode()->getBandwidth();
                }
                packet->addTagIfAbsent<Ieee80211BandwidthSignalingReq>()->setBandwidth(width);
                packet->addTagIfAbsent<SignalBandReq>()->setBandwidth(width);
            }
        }
        if (preparedStep && (!validatePreparedData(*prepared, simTime() + ifs) ||
            !canAdmitPreparedData(context, *prepared, ifs, rtsStep != nullptr, completingOpeningRts)))
            return false;
        if (dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header) &&
            !(preparedStep && (prepared->preparation || prepared->batch)) &&
            !channelOwner->getInProgressFrames()->containsFrame(packet))
            return false;
        if (!isFrameEligible(packet, true))
            return false;
        if (auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(header)) {
            auto status = channelOwner->getAckHandler()->getQoSDataAckStatus(dataHeader);
            if (dataHeader->getType() == ST_DATA_WITH_QOS &&
                (status == QosAckHandler::Status::BLOCK_ACK_NOT_ARRIVED || status == QosAckHandler::Status::BLOCK_ACK_ARRIVED_UNACKED)) {
                // IEEE Std 802.11-2024, 9.2.4.1.6: DATA after a failed Block Ack exchange is a retransmission.
                auto updated = packet->removeAtFront<Ieee80211DataHeader>();
                updated->setRetry(true);
                packet->insertAtFront(updated);
                header = updated;
            }
        }
        auto lifetimeHandler = edca->getLifetimeHandler();
        auto data = rtsStep ? rtsStep->getProtectedFrame() : packet;
        // IEEE Std 802.11-2024, 10.23.2.12.1: a delayed start cannot exceed DATA lifetime.
        if (lifetimeHandler->isExpired(data, simTime() + ifs))
            return false;
        auto txop = channelOwner->getTxopProcedure();
        auto qos = context->getQoSContext();
        bool singleProtection = txop->getProtectionMechanism() == TxopProcedure::SINGLE_PROTECTION;
        bool zeroLimit = txop->getLimit() == 0;
        bool blockAckDisabled = !par("isBlockAckSupported").boolValue();
        bool scopedSingle = singleProtection && blockAckDisabled;
        // The Basic path and prepared Compressed DATA have their own admission.
        // Also check Normal Ack fallback under the Compressed profile, including DATA behind RTS.
        auto exchangeHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(data->peekAtFront<Ieee80211MacHeader>());
        bool scopedMultiple = !preparedStep && usesMultipleProtectionResponseBounds(txop, exchangeHeader);
        bool basicDataExchange = originatorBlockAckAgreementHandler && blockAckVariant == BlockAckVariant::BASIC &&
            !header->getReceiverAddress().isMulticast() && (rtsStep || dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header));
        auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header);
        if (zeroLimit && rtsStep && !preparedStep && context->getNumSteps() > 1)
            return false;
        auto protectedData = rtsStep ? dynamicPtrCast<const Ieee80211DataHeader>(rtsStep->getProtectedFrame()->peekAtFront<Ieee80211MacHeader>()) :
            dynamicPtrCast<const Ieee80211DataHeader>(header);
        bool zeroLimitBasicProtection = qos->zeroLimitBasicProtection && context->usesZeroLimitBasicProtection(protectedData);
        bool fragmentContinuation = zeroLimit && dataOrMgmt && !preparedStep && context->getNumSteps() > 1 && !dataAfterCts;
        bool basicFragmentContinuation = zeroLimitBasicProtection && fragmentContinuation &&
            context->isProtectedBasicFragmentContinuation(packet, context->getNumSteps() - 1);
        if (fragmentContinuation && !basicFragmentContinuation &&
            (!context->isFragmentContinuation(packet, context->getNumSteps() - 1) ||
            !recipientAckPolicy->isAckNeeded(dataOrMgmt)))
            return false;
        bool zeroLimitFragment = zeroLimit && dataOrMgmt && recipientAckPolicy->isAckNeeded(dataOrMgmt) &&
            (dataOrMgmt->getMoreFragments() || dataOrMgmt->getFragmentNumber() != 0);
        // DATA after the opening RTS/CTS is still part of the opening exchange.
        bool basicContinuation = basicDataExchange && !zeroLimitBasicProtection && context->getNumSteps() > (dataAfterCts ? 3 : 1);
        bool basicOpening = qos->basicOpeningFits && !basicContinuation && protectedData &&
            (protectedData->getAMsduPresent() || qos->openingBasicData) &&
            protectedData->getAckPolicy() == BLOCK_ACK &&
            (rtsStep || dataAfterCts);
        bool positiveDataContinuation = !singleProtection && !zeroLimit && dataOrMgmt &&
            context->getNumSteps() > (dataAfterCts ? 3 : 1);
        auto encodedReservationFits = [&](simtime_t ppduEnd, simtime_t requiredEnd) {
            return computeEncodedReservationEnd(ppduEnd, requiredEnd, true) <= txop->getStart() + txop->getLimit();
        };
        Packet *retainedPacket = packet;
        auto retainedModeTag = scopedSingle || scopedMultiple || basicContinuation || basicOpening ||
            zeroLimitFragment || positiveDataContinuation ?
            retainedPacket->findTag<Ieee80211ModeReq>() : nullptr;
        auto retainedMode = retainedModeTag ? retainedModeTag->getMode() : nullptr;
        auto restoreFrameMode = [&] {
            if (retainedModeTag)
                retainedPacket->addTagIfAbsent<Ieee80211ModeReq>()->setMode(retainedMode);
            else
                retainedPacket->removeTagIfPresent<Ieee80211ModeReq>();
        };
        auto exchangeWidth = qos->exchangeWidth;
        bool bondedGrant = !std::isnan(exchangeWidth.get());
        if (rtsStep && bondedGrant) {
            std::unique_ptr<Packet> forecast;
            if (!preparedStep)
                forecast.reset(data->dup());
            auto protectedMode = preparedStep ? prepared->dataMode : rateSelection->computeMode(forecast.get(), exchangeHeader, txop);
            if (protectedMode->getDataMode()->getBandwidth() != exchangeWidth)
                return false;
        }
        auto compressedBar = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(header);
        auto mode = preparedStep ? (rtsStep ? prepared->rtsMode : prepared->dataMode) :
            compressedBar ? rateSelection->computeCompressedBlockAckReqMode(packet, compressedBar, context->getNumSteps() == 1) :
            rtsStep ? rateSelection->computeRtsMode(packet, staticPtrCast<const Ieee80211RtsFrame>(header), txop, exchangeWidth) :
            dataAfterCts && (scopedSingle || scopedMultiple || basicContinuation || basicOpening || zeroLimitBasicProtection) ? packet->getTag<Ieee80211ModeReq>()->getMode() :
            rateSelection->computeMode(packet, header, txop);
        if (bondedGrant) {
            if (rtsStep) {
                auto band = packet->findTag<SignalBandReq>();
                if (mode->getDataMode()->getBandwidth() > exchangeWidth || (band && band->getBandwidth() > exchangeWidth))
                    return false;
            }
            else if (exchangeHeader && mode->getDataMode()->getBandwidth() != exchangeWidth)
                return false;
        }
        if (!zeroLimitBasicProtection || rtsStep)
            setFrameMode(packet, header, mode);
        if (packet->getId() == qos->plannedBasicDataId) {
            auto data = dynamicPtrCast<const Ieee80211DataHeader>(header);
            if (!data || data->getAckPolicy() != BLOCK_ACK)
                return false;
        }
        if (auto bar = dynamicPtrCast<const Ieee80211BlockAckReq>(header)) {
            auto basic = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(bar);
            auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(bar);
            auto tid = basic ? basic->getTidInfo() : compressed->getTidInfo();
            auto agreement = originatorBlockAckAgreementHandler ?
                originatorBlockAckAgreementHandler->getAgreement(bar->getReceiverAddress(), tid) : nullptr;
            if (!agreement || !agreement->getIsAddbaResponseReceived())
                return false;
            auto ppduDuration = computeMpduDuration(mode, packet->getDataLength());
            auto cost = computeReservedBlockAckExchangeDuration(packet, bar, ppduDuration, txop);
            if (context->getNumSteps() > 1) {
                if (basic && zeroLimit) {
                    // IEEE Std 802.11-2012, 9.19.2.2(f) and 9.19.2.4: use the live reservation from protected DATA.
                    auto preceding = dynamic_cast<ITransmitStep *>(context->getStepBeforeLast());
                    auto previousData = preceding && preceding->getCompletion() == IFrameSequenceStep::Completion::ACCEPTED ?
                        dynamicPtrCast<const Ieee80211DataHeader>(preceding->getFrameToTransmit()->peekAtFront<Ieee80211MacHeader>()) : nullptr;
                    if (!context->usesZeroLimitBasicProtection(previousData) || previousData->getReceiverAddress() != bar->getReceiverAddress() ||
                        previousData->getTid() != tid || simTime() + ifs + cost > qos->zeroLimitBasicReservationEnd)
                        return false;
                    // IEEE Std 802.11-2024, 10.23.2.8: the BAR starts after SIFS and must still fit holder TXNAV.
                    if (!singleProtection && ifs + cost > rx->getTxnavRemaining())
                        return false;
                }
                // Subclause 10.23.2.8 also requires a Basic BAR at zero limit to fit live holder TXNAV.
                if (txop->getLimit() > 0 && ifs + cost > txop->getRemaining())
                    return false;
                if ((basic || singleProtection || !zeroLimit) && (cost >= rx->getTxnavRemaining() || (singleProtection && basic && ifs + cost > rx->getTxnavRemaining())))
                    return false;
                if (!zeroLimit && !singleProtection) {
                    // The preceding response can shift the BAR onto a different Duration/ID grid.
                    auto start = simTime() + ifs;
                    if (!encodedReservationFits(start + ppduDuration, std::max(txop->getReservationEnd(), start + cost)))
                        return false;
                }
            }
        }
        simtime_t responseDuration = SIMTIME_ZERO;
        simtime_t nextFrameDuration = SIMTIME_ZERO;
        simtime_t cost = SIMTIME_ZERO;
        simtime_t protectedPpduEndOffset = SIMTIME_ZERO;
        if (scopedSingle || scopedMultiple || basicContinuation || basicOpening || zeroLimitFragment) {
            cost = computeMpduDuration(mode, packet->getDataLength());
            auto sifs = modeSet->getSifsTime();
            auto responseAirtimeBound = scopedMultiple ? std::optional<simtime_t>(par("multipleProtectionResponseAirtimeBound").doubleValue()) : std::nullopt;
            auto responseRoundTripTime = scopedMultiple ? getMultipleProtectionResponseRoundTripTimeBound() : SIMTIME_ZERO;
            if (auto rts = dynamicPtrCast<const Ieee80211RtsFrame>(header)) {
                retainedPacket = const_cast<Packet *>(rtsStep->getProtectedFrame());
                retainedModeTag = retainedPacket->findTag<Ieee80211ModeReq>();
                retainedMode = retainedModeTag ? retainedModeTag->getMode() : nullptr;
                auto protectedHeader = retainedPacket->peekAtFront<Ieee80211DataOrMgmtHeader>();
                auto dataMode = rateSelection->computeMode(retainedPacket, protectedHeader, txop);
                setFrameMode(retainedPacket, protectedHeader, dataMode);
                responseDuration = estimateCtsAirtime(packet, rts, responseAirtimeBound);
                if (basicOpening && qos->openingBasicData)
                    responseDuration = std::max(responseDuration, channelOwner->getBasicOpeningCtsDuration(qos->openingBasicData->sourceIds.front()));
                auto dataDuration = computeMpduDuration(dataMode, retainedPacket->getDataLength());
                auto dataTiming = estimateDataExchange(retainedPacket, protectedHeader, dataDuration, responseAirtimeBound, responseRoundTripTime);
                nextFrameDuration = dataTiming.completeDuration;
                auto timing = computeProtectedExchangeTiming(cost, responseDuration, responseRoundTripTime, dataDuration, nextFrameDuration);
                protectedPpduEndOffset = timing.protectedPpduEndOffset;
                cost = timing.completeDuration;
            }
            else if (auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header)) {
                auto dataTiming = estimateDataExchange(packet, dataOrMgmt, cost, responseAirtimeBound, responseRoundTripTime);
                responseDuration = dataTiming.ackAirtime;
                cost = dataTiming.completeDuration;
            }
            else
                throw cRuntimeError("Unsupported holder frame for TXOP admission");

            // IEEE Std 802.11-2024, 10.23.2.8 and 10.23.2.9: the exchange must be shorter than
            // TXNAV at the decision, and its preceding IFS also counts against the TXOP limit.
            bool checkContinuation = basicContinuation || (!dataAfterCts && context->getNumSteps() > 1);
            bool insufficientContinuationTime = checkContinuation && (cost >= rx->getTxnavRemaining() ||
                (zeroLimit ? !fragmentContinuation : ifs + cost > txop->getRemaining()));
            // Recheck the remaining part of an admitted continuation after CTS. The time
            // waiting for CTS has already elapsed, so only the DATA and its ACK are budgeted here.
            // The opening exchange retains the existing model's initial-frame allowance.
            bool insufficientTimeAfterCts = scopedMultiple && dataAfterCts && context->getNumSteps() > 3 &&
                ifs + cost > txop->getRemaining();
            // IEEE Std 802.11-2024, 9.2.5.2(b)(2): subtract the leading SIFS and DATA PPDU
            // from the established reservation before checking the advertised ACK coverage.
            bool insufficientAckReservation = fragmentContinuation && !singleProtection &&
                encodeDuration(txop->getReservationEnd() - (simTime() + ifs) - mode->getDuration(packet->getDataLength()), true) <
                    sifs + responseDuration;
            bool oversizedFreshOpening = basicOpening && ifs + cost > txop->getRemaining() &&
                channelOwner->getAckHandler()->getQoSDataAckStatus(protectedData) == QosAckHandler::Status::FRAME_NOT_YET_TRANSMITTED;
            if (insufficientContinuationTime || insufficientTimeAfterCts || insufficientAckReservation || oversizedFreshOpening) {
                restoreFrameMode();
                return false;
            }
        }
        if (positiveDataContinuation) {
            auto ppduDuration = computeMpduDuration(mode, packet->getDataLength());
            if (cost == 0)
                cost = preparedStep ? computePreparedDataTiming(*prepared, txop, false).completeDuration :
                    estimateCurrentExchange(packet, header, txop, ppduDuration).completeDuration;
            auto start = simTime() + ifs;
            // IEEE Std 802.11-2024, 9.2.5.1 and 9.2.5.2(b)(4): the earlier reservation
            // and current exchange must fit on this PPDU's grid before committing DATA.
            if (!encodedReservationFits(start + ppduDuration, std::max(txop->getReservationEnd(), start + cost))) {
                restoreFrameMode();
                return false;
            }
        }
        if (zeroLimitBasicProtection) {
            // IEEE Std 802.11-2012, 9.19.2.2(f), 9.19.2.4 and 9.21.3: an immediate Basic BAR and reply may close this TXOP.
            auto sifs = modeSet->getSifsTime();
            auto maxDuration = SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US);
            auto airtime = computeMpduDuration(mode, packet->getDataLength());
            simtime_t duration;
            if (rtsStep) {
                auto first = const_cast<Packet *>(rtsStep->getProtectedFrame());
                auto dataMode = rateSelection->computeMode(first, protectedData, txop);
                auto ctsMode = rateSelection->computeResponseCtsFrameMode(packet, staticPtrCast<const Ieee80211RtsFrame>(header), ResponseQueryRole::PREDICT);
                auto ctsDuration = std::max(ctsMode->getDuration(LENGTH_CTS), channelOwner->getBasicOpeningCtsDuration(first->getId()));
                auto opening = 2 * sifs + ctsDuration + dataMode->getDuration(first->getDataLength());
                if (opening > maxDuration)
                    return false;
                setFrameMode(first, protectedData, dataMode);
                auto dataEnd = simTime() + ifs + airtime + opening;
                std::vector<Packet *> continuations;
                auto fragments = forecastBasicFragments(context, first, dataEnd, maxDuration - opening, &continuations);
                auto last = first;
                if (!continuations.empty()) {
                    last = continuations.back();
                    continuations.pop_back();
                    continuations.push_back(first);
                }
                duration = opening + fragments + forecastZeroLimitBasicBar(context, last, dataEnd + fragments,
                    maxDuration - opening - fragments, continuations);
            }
            else {
                auto agreement = qos->blockAckAgreementHandler->getAgreement(protectedData->getReceiverAddress(), protectedData->getTid());
                auto remaining = qos->zeroLimitBasicReservationEnd - simTime();
                // The sequence selected the ACK policy before RTS. Recheck the live agreement and reservation.
                if (!agreement || !agreement->getIsAddbaResponseReceived() || !agreement->containsSequence(protectedData->getSequenceNumber()) ||
                    (protectedData->getAMsduPresent() && !agreement->isAMsduPermitted()) ||
                    (!dataAfterCts && !basicFragmentContinuation) || ifs + airtime > remaining ||
                    (basicFragmentContinuation && ifs + airtime > rx->getTxnavRemaining()))
                    return false;
                setFrameMode(packet, header, mode);
                auto completion = simTime() + ifs + airtime;
                if (singleProtection) {
                    auto budget = (remaining - ifs - airtime).trunc(SIMTIME_US);
                    duration = forecastBasicFragments(context, packet, completion, budget);
                    if (duration == 0)
                        duration = forecastZeroLimitBasicBar(context, packet, completion, budget);
                }
                else {
                    // IEEE Std 802.11-2024, 9.2.5.2(b)(2): keep the established multiple-protection NAV.
                    duration = std::max(SIMTIME_ZERO, txop->getReservationEnd() - completion);
                }
            }
            auto updated = packet->removeAtFront<Ieee80211MacHeader>();
            updated->setDurationField(encodeDuration(duration, true));
            packet->insertAtFront(updated);
        }
        else if (preparedStep) {
            // Once admitted for DATA submission the queued sources are consumed. Forecast
            // the next DATA or BAR against that state, including the actual sequence number.
            if (packet == prepared->frame && prepared->preparation) {
                auto service = check_and_cast<IOriginatorQosMacDataService *>(originatorDataService);
                auto committed = service->commitPreparedFrame(*prepared->preparation);
                if (!committed)
                    return false;
                ASSERT(committed == packet);
                prepared->preparation.reset();
                channelOwner->getInProgressFrames()->adoptPreparedFrame(committed);
                header = committed->peekAtFront<Ieee80211MacHeader>();
            }
            simtime_t duration;
            if (singleProtection) {
                // Reserve this exchange only. A later BAR obtains contention through the existing arbitration path.
                auto response = rtsStep ? prepared->ctsMode->getDuration(LENGTH_CTS) :
                    prepared->ackMode ? prepared->ackMode->getDuration(LENGTH_ACK) : SIMTIME_ZERO;
                duration = encodeDuration(singleProtectionMechanism->computeDurationField(header, response,
                    rtsStep ? computePreparedDataTiming(*prepared, txop, false).completeDuration : SIMTIME_ZERO, true), true);
            }
            else {
                auto ppduDuration = computeMpduDuration(mode, packet->getDataLength());
                auto projectedStart = simTime() + ifs;
                auto reservation = std::max(SIMTIME_ZERO, txop->getReservationEnd() - projectedStart);
                auto timing = computePreparedDataTiming(*prepared, txop, rtsStep != nullptr);
                auto cost = timing.completeDuration;
                protectedPpduEndOffset = timing.protectedPpduEndOffset;
                bool singleDataOverrun = txop->getLimit() > 0 && ifs + cost > txop->getRemaining() &&
                    isInitialDataException(context, *prepared);
                // An allowed single-DATA overrun protects its actual exchange beyond the nominal limit.
                if (singleDataOverrun || zeroLimit)
                    duration = computeMultipleProtectionDuration(0, 0, singleDataOverrun ? SIMTIME_ZERO : reservation,
                        ppduDuration, cost, txop->getReservationEnd() != 0);
                else {
                    duration = computePositiveProtectionDuration(context, prepared->frame, projectedStart, ppduDuration,
                        cost, protectedPpduEndOffset, completingOpeningRts);
                    // Keep the headroom checked at aggregate admission if a successor forecast
                    // would extend this RTS reservation too close to the deadline.
                    if (prepared->batch && rtsStep && getMultipleProtectionResponseRoundTripTimeBound() > SIMTIME_ZERO &&
                        projectedStart + ppduDuration + duration + SimTime(1, SIMTIME_US) > txop->getStart() + txop->getLimit())
                        duration = computeMultipleProtectionDuration(txop->getLimit(),
                            std::max(SIMTIME_ZERO, txop->getStart() + txop->getLimit() - projectedStart),
                            reservation, ppduDuration, cost, txop->getReservationEnd() != 0);
                }
            }
            auto updated = packet->removeAtFront<Ieee80211MacHeader>();
            updated->setDurationField(duration);
            packet->insertAtFront(updated);
        }
        else if (scopedSingle || (singleProtection && (zeroLimitFragment || ((basicOpening || basicContinuation) && rtsStep)))) {
            bool finalFrame = true;
            if (auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header)) {
                auto completionTime = simTime() + ifs + cost;
                if (zeroLimit) {
                    auto forecast = forecastZeroLimitFragments(packet, completionTime,
                        SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US) - responseDuration - modeSet->getSifsTime(), false);
                    nextFrameDuration = std::max(SIMTIME_ZERO, forecast - modeSet->getSifsTime());
                }
                else
                    nextFrameDuration = forecastSingleProtectionSuccessor(packet, dataOrMgmt, txop,
                        channelOwner->getInProgressFrames(), completionTime);
                finalFrame = nextFrameDuration == 0;
            }
            auto duration = singleProtectionMechanism->computeDurationField(header, responseDuration, nextFrameDuration, finalFrame);
            auto updated = packet->removeAtFront<Ieee80211MacHeader>();
            updated->setDurationField(encodeDuration(duration, true));
            packet->insertAtFront(updated);
        }
        else if (txop->getProtectionMechanism() == TxopProcedure::ProtectionMechanism::SINGLE_PROTECTION) {
            auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header);
            auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(header);
            auto bar = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(header);
            qos->plannedBasicDataId = -1;
            qos->plannedPostBarData.reset();
            qos->plannedPostBarDuration = SIMTIME_ZERO;
            bool basicBlockAckData = basicDataExchange && dataHeader && dataHeader->getAckPolicy() == BLOCK_ACK && txop->getLimit() > 0;
            auto dataEnd = simTime() + ifs + computeMpduDuration(mode, packet->getDataLength());
            auto [peer, sequence, tid] = basicBlockAckData ?
                originatorAckPolicy->computeBlockAckReqParametersAfterData(context->getInProgressFrames(), txop,
                    originatorBlockAckAgreementHandler, packet, dataEnd) :
                std::make_tuple(MacAddress::UNSPECIFIED_ADDRESS, SequenceNumberCyclic(0), Tid(-1));
            simtime_t duration = SIMTIME_ZERO;
            if (bar) {
                auto airtime = computeMpduDuration(mode, packet->getDataLength());
                auto reply = computeBlockAckExchangeDuration(packet, bar, airtime) - airtime;
                auto budget = std::min(SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US) - reply,
                    txop->getRemaining() - ifs - airtime - reply);
                if (txop->getLimit() > 0)
                    qos->plannedPostBarDuration = reserveBasicDataContinuation(context, context->getInProgressFrames()->peekFrameToTransmit(),
                        bar->getReceiverAddress(), bar->getTidInfo(), budget, dataEnd + reply + modeSet->getSifsTime(), nullptr);
                duration = encodeDuration(reply + qos->plannedPostBarDuration, false);
            }
            else if (tid != -1) {
                // IEEE Std 802.11-2024, 9.2.5.2(a)(9): protect the following request and its immediate response.
                auto requestHeader = originatorBlockAckProcedure->buildBasicBlockAckReqFrame(peer, tid, sequence);
                Packet request("forecast-BAR", requestHeader);
                request.insertAtBack(makeShared<Ieee80211MacTrailer>());
                auto requestMode = rateSelection->computeMode(&request, requestHeader, txop);
                setFrameMode(&request, requestHeader, requestMode);
                auto feedback = computeBlockAckExchangeDuration(&request, requestHeader, requestMode->getDuration(request.getDataLength()));
                auto reservation = encodeDuration(modeSet->getSifsTime() + feedback, false);
                if (reservation <= SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US) &&
                    dataEnd - simTime() + reservation <= txop->getRemaining())
                    duration = reservation;
            }
            else {
                // IEEE Std 802.11-2024, 9.2.5.2(a)(9)(i): the final group frame advertises zero Duration/ID.
                // HcfFs ends the group sequence after this frame. Zero-limit fragment reservations are handled above.
                bool finalDataOrMgmt = dataOrMgmt && (dataOrMgmt->getReceiverAddress().isMulticast() || txop->getLimit() == 0);
                auto frames = channelOwner->getInProgressFrames();
                auto pendingPacket = finalDataOrMgmt || dynamicPtrCast<const Ieee80211BlockAckReq>(header) ? nullptr :
                    frames->getPendingFrameFor(packet, false);
                if (pendingPacket && !frames->containsFrame(pendingPacket) && basicBlockAckData && !frames->isExpired(packet, dataEnd)) {
                    auto budget = std::min(SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US),
                        txop->getRemaining() - (dataEnd - simTime()));
                    duration = reserveBasicDataContinuation(context, pendingPacket, dataHeader->getReceiverAddress(), dataHeader->getTid(),
                        budget, dataEnd + modeSet->getSifsTime(), packet);
                    // Commitment can remove the queued source.
                    pendingPacket = nullptr;
                }
                if (pendingPacket && !frames->containsFrame(pendingPacket)) {
                    // HcfFs ends this TXOP before extraction can change the successor's size or setup state.
                    pendingPacket = nullptr;
                }
                bool replacingExpiredSuccessor = pendingPacket && basicBlockAckData && frames->isExpired(pendingPacket, dataEnd);
                if (pendingPacket && basicBlockAckData) {
                    // Live selection runs at DATA completion. A frame that expires during SIFS
                    // can still be selected there, so check its lifetime again at the scheduled start.
                    if (replacingExpiredSuccessor)
                        pendingPacket = frames->peekInProgressFrameToTransmitExcluding(packet, dataEnd);
                    if (pendingPacket && frames->isExpired(pendingPacket, dataEnd + modeSet->getSifsTime()))
                        pendingPacket = nullptr;
                }
                const auto& pendingHeader = pendingPacket == nullptr ? nullptr : pendingPacket->peekAtFront<Ieee80211DataOrMgmtHeader>();
                if (replacingExpiredSuccessor) {
                    if (pendingHeader && !pendingHeader->getReceiverAddress().isMulticast()) {
                        auto nextData = dynamicPtrCast<const Ieee80211DataHeader>(pendingHeader);
                        auto agreement = nextData ?
                            originatorBlockAckAgreementHandler->getAgreement(nextData->getReceiverAddress(), nextData->getTid()) : nullptr;
                        auto timing = estimatePendingExchange(std::unique_ptr<Packet>(pendingPacket->dup()), txop, agreement);
                        auto sifs = modeSet->getSifsTime();
                        auto reservation = encodeDuration(sifs + timing.firstFrameExchangeDuration, false);
                        // The complete exchange must fit the TXOP and satisfy strict TXNAV admission.
                        if (dataEnd + sifs + timing.completeDuration <= txop->getStart() + txop->getLimit() &&
                            timing.completeDuration < reservation && reservation <= SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US))
                            duration = reservation;
                    }
                }
                else if (duration == SIMTIME_ZERO)
                    duration = singleProtectionMechanism->computeDurationField(packet, header, pendingPacket, pendingHeader, txop, recipientAckPolicy);
            }
            auto header = packet->removeAtFront<Ieee80211MacHeader>();
            header->setDurationField(duration);
            EV_DEBUG << "Duration for " << packet->getName() << " is set to " << duration << " s.\n";
            packet->insertAtFront(header);
        }
        else if (txop->getProtectionMechanism() == TxopProcedure::ProtectionMechanism::MULTIPLE_PROTECTION) {
            header = packet->peekAtFront<Ieee80211MacHeader>();
            auto ppduDuration = computeMpduDuration(mode, packet->getDataLength());
            auto projectedStart = simTime() + ifs;
            simtime_t duration;
            if (!zeroLimit) {
                if (cost <= 0) {
                    auto timing = estimateCurrentExchange(packet, header, txop, ppduDuration);
                    cost = timing.completeDuration;
                    protectedPpduEndOffset = timing.protectedPpduEndOffset;
                }
                auto current = rtsStep ? const_cast<Packet *>(rtsStep->getProtectedFrame()) : packet;
                duration = computePositiveProtectionDuration(context, current, projectedStart, ppduDuration,
                    cost, protectedPpduEndOffset, completingOpeningRts);
            }
            else {
                auto reservation = std::max(SIMTIME_ZERO, txop->getReservationEnd() - projectedStart);
                auto exchangeDuration = reservation == 0 ? estimateCurrentExchange(packet, header, txop, ppduDuration).completeDuration : SIMTIME_ZERO;
                if (exchangeDuration > 0 && (dataOrMgmt || rtsStep)) {
                    auto first = rtsStep ? rtsStep->getProtectedFrame() : packet;
                    exchangeDuration += forecastZeroLimitFragments(first, projectedStart + exchangeDuration,
                        SimTime(MAX_DURATION_FIELD_MICROSECONDS, SIMTIME_US) - (exchangeDuration - ppduDuration), true);
                }
                duration = computeMultipleProtectionDuration(0, 0, reservation, ppduDuration,
                    exchangeDuration, txop->getReservationEnd() != 0);
            }
            auto updated = packet->removeAtFront<Ieee80211MacHeader>();
            updated->setDurationField(duration);
            packet->insertAtFront(updated);
        }
        else
            throw cRuntimeError("Undefined protection mechanism");
        if (rtsStep && !singleProtection && !zeroLimit && context->getNumSteps() > 1) {
            auto start = simTime() + ifs;
            auto rtsDuration = mode->getDuration(packet->getDataLength());
            auto reservationEnd = start + rtsDuration + packet->peekAtFront<Ieee80211MacHeader>()->getDurationField();
            // CTS can shift DATA onto a different Duration/ID grid. Check the
            // predicted grid here and use the actual grid at DATA submission.
            if (reservationEnd > txop->getStart() + txop->getLimit() ||
                (protectedPpduEndOffset != SIMTIME_ZERO && !encodedReservationFits(start + protectedPpduEndOffset, reservationEnd))) {
                if (retainedPacket != packet)
                    restoreFrameMode();
                return false;
            }
        }
        RateSelection::emitDatarateSelected(this, header, mode);
        EV_DEBUG << "Datarate for " << packet->getName() << " is set to " << mode->getDataMode()->getNetBitrate() << ".\n";
        auto vhtMode = dynamic_cast<const Ieee80211VhtMode *>(mode);
        if (vhtMode && dynamicPtrCast<const Ieee80211DataHeader>(header) && par("vhtSingleMpdu").boolValue())
            packet->addTagIfAbsent<Ieee80211VhtPsduReq>()->setPsduLength(
                    MpduAggregation::getVhtSingleMpduPsduLength(B(packet->getDataLength()), *vhtMode->getDataMode()));
        else
            packet->removeTagIfPresent<Ieee80211VhtPsduReq>();
        submittingOriginatorFrame = true;
        tx->transmitFrame(packet, packet->peekAtFront<Ieee80211MacHeader>(), ifs, false, this, &originatorTxRequestId);
        submittingOriginatorFrame = false;
        if (originatorTxRequestId == -1)
            return false;
        auto action = ownedActions.find(packet->getId());
        if (action != ownedActions.end()) {
            action->second.attempted = true;
            if (action->second.kind == OwnedAction::REQUEST)
                originatorBlockAckAgreementHandler->markRequestAttempted(action->second.peer, action->second.tid);
        }
        return true;
    }
    else
        throw cRuntimeError("Hcca is unimplemented");
}

void Hcf::transmitControlResponseFrame(Packet *responsePacket, const Ptr<const Ieee80211MacHeader>& responseHeader, Packet *receivedPacket, const Ptr<const Ieee80211MacHeader>& receivedHeader)
{
    Enter_Method("transmitControlResponseFrame");
    responsePacket->insertAtBack(makeShared<Ieee80211MacTrailer>());
    const IIeee80211Mode *responseMode = nullptr;
    if (auto rtsFrame = dynamicPtrCast<const Ieee80211RtsFrame>(receivedHeader)) {
        responseMode = rateSelection->computeResponseCtsFrameMode(receivedPacket, rtsFrame, ResponseQueryRole::RESPOND);
        auto indication = receivedPacket->findTag<Ieee80211BandwidthSignalingInd>();
        if (indication && rtsFrame->getTransmitterAddress().isMulticast()) {
            responsePacket->addTagIfAbsent<Ieee80211BandwidthSignalingReq>()->setBandwidth(indication->getBandwidth());
            responsePacket->addTagIfAbsent<SignalBandReq>()->setBandwidth(indication->getBandwidth());
        }
    }
    else if (auto blockAckReq = dynamicPtrCast<const Ieee80211BlockAckReq>(receivedHeader))
        responseMode = rateSelection->computeResponseBlockAckFrameMode(receivedPacket, blockAckReq, ResponseQueryRole::RESPOND);
    else if (auto dataOrMgmtHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(receivedHeader))
        responseMode = rateSelection->computeResponseAckFrameMode(receivedPacket, dataOrMgmtHeader, ResponseQueryRole::RESPOND);
    else
        throw cRuntimeError("Unknown received frame type");
    setFrameMode(responsePacket, responseHeader, responseMode);
    if (dynamicPtrCast<const Ieee80211DataHeader>(receivedHeader) &&
            responseMode->getModulationClass() == IIeee80211Mode::ModulationClass::OFDM)
        setDataResponseBandwidth(responsePacket, receivedPacket);
    RateSelection::emitDatarateSelected(this, responseHeader, responseMode);
    EV_DEBUG << "Datarate for " << responsePacket->getName() << " is set to " << responseMode->getDataMode()->getNetBitrate() << ".\n";
    auto updated = responsePacket->removeAtFront<Ieee80211MacHeader>();
    updated->setDurationField(encodeDuration(updated->getDurationField(), false));
    responsePacket->insertAtFront(updated);
    tx->transmitFrame(responsePacket, responsePacket->peekAtFront<Ieee80211MacHeader>(), modeSet->getSifsTime(), false, this);
    delete responsePacket;
}

void Hcf::recipientProcessTransmittedControlResponseFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header)
{
    emit(packetSentToPeerSignal, packet);
    if (auto ctsFrame = dynamicPtrCast<const Ieee80211CtsFrame>(header))
        ctsProcedure->processTransmittedCts(ctsFrame);
    else if (auto blockAck = dynamicPtrCast<const Ieee80211BlockAck>(header)) {
        if (recipientBlockAckProcedure)
            recipientBlockAckProcedure->processTransmittedBlockAck(blockAck);
    }
    else if (auto ackFrame = dynamicPtrCast<const Ieee80211AckFrame>(header))
        recipientAckProcedure->processTransmittedAck(ackFrame);
    else
        throw cRuntimeError("Unknown control response frame");
}

void Hcf::processMgmtFrame(Packet *mgmtPacket, const Ptr<const Ieee80211MgmtHeader>& mgmtHeader)
{
    Enter_Method("processMgmtFrame");
    OwnedAction action;
    action.peer = mgmtHeader->getReceiverAddress();
    bool owned = true;
    if (auto request = dynamicPtrCast<const Ieee80211AddbaRequest>(mgmtHeader)) {
        action.tid = request->getTid();
        action.originator = true;
        action.kind = OwnedAction::REQUEST;
    }
    else if (auto response = dynamicPtrCast<const Ieee80211AddbaResponse>(mgmtHeader)) {
        action.tid = response->getTid();
        action.originator = false;
        action.kind = OwnedAction::RESPONSE;
    }
    else if (auto delba = dynamicPtrCast<const Ieee80211Delba>(mgmtHeader)) {
        action.tid = delba->getTid();
        action.originator = delba->getInitiator();
        action.kind = OwnedAction::DELBA;
        bool pending = action.originator ?
            originatorBlockAckAgreementHandler->getProcedures().count({action.peer, action.tid}) != 0 &&
                originatorBlockAckAgreementHandler->getProcedures().at({action.peer, action.tid}).state == IOriginatorBlockAckAgreementHandler::ProcedureState::TEARDOWN_PENDING :
            recipientBlockAckAgreementHandler->isTeardownPending(action.peer, action.tid);
        if (!pending) {
            beginTeardown(action.peer, action.tid, action.originator, delba->getReasonCode());
            delete mgmtPacket;
            return;
        }
    }
    else
        owned = false;
    if (owned)
        ownedActions.emplace(mgmtPacket->getId(), action);
    mgmtPacket->insertAtBack(makeShared<Ieee80211MacTrailer>());
    processUpperFrame(mgmtPacket, mgmtHeader);
}

void Hcf::setFrameMode(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, const IIeee80211Mode *mode) const
{
    ASSERT(mode != nullptr);
    packet->addTagIfAbsent<Ieee80211ModeReq>()->setMode(mode);
}

bool Hcf::isReceptionInProgress()
{
    return rx->isReceptionInProgress();
}

bool Hcf::isForUs(const Ptr<const Ieee80211MacHeader>& header) const
{
    return header->getReceiverAddress() == mac->getAddress() || (header->getReceiverAddress().isMulticast() && !isSentByUs(header));
}

bool Hcf::isSentByUs(const Ptr<const Ieee80211MacHeader>& header) const
{
    // FIXME
    // Check the roles of the Addr3 field when aggregation is applied
    // Table 8-19—Address field contents
    if (auto dataOrMgmtHeader = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header))
        return dataOrMgmtHeader->getAddress3() == mac->getAddress();
    else
        return false;
}

void Hcf::corruptedFrameReceived()
{
    Enter_Method("corruptedFrameReceived");
    if (frameSequenceHandler->isSequenceRunning() && !startRxTimer->isScheduled()) {
        frameSequenceHandler->handleStartRxTimeout();
    }
    else
        EV_DEBUG << "Ignoring received corrupt frame.\n";
}

Hcf::~Hcf()
{
    cancelAndDelete(blockAckReqTimer);
    cancelAndDelete(basicBlockAckIdleTimer);
    cancelAndDelete(addbaResponseTimer);
    cancelAndDelete(dataLifetimeTimer);
    cancelAndDelete(startRxTimer);
    cancelAndDelete(inactivityTimer);
    delete recipientAckProcedure;
    delete ctsProcedure;
    delete rtsProcedure;
    delete originatorBlockAckAgreementHandler;
    delete recipientBlockAckAgreementHandler;
    delete originatorBlockAckProcedure;
    delete recipientBlockAckProcedure;
    delete frameSequenceHandler;
}

} // namespace ieee80211
} // namespace inet
