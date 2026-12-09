//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (Block Ack, TXOP protection, and QoS data lifetime interfaces)
//


#ifndef __INET_HCF_H
#define __INET_HCF_H

#include <optional>

#include "inet/linklayer/ieee80211/mac/channelaccess/Edca.h"
#include "inet/linklayer/ieee80211/mac/channelaccess/Hcca.h"
#include "inet/linklayer/ieee80211/mac/common/ModeSetModuleBase.h"
#include "inet/linklayer/ieee80211/mac/contract/IAckHandler.h"
#include "inet/linklayer/ieee80211/mac/contract/BlockAckVariant.h"
#include "inet/linklayer/ieee80211/mac/contract/IBlockAckAgreementHandlerCallback.h"
#include "inet/linklayer/ieee80211/mac/contract/ICoordinationFunction.h"
#include "inet/linklayer/ieee80211/mac/contract/ICtsPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorBlockAckAgreementPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IOriginatorBlockAckProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/IProcedureCallback.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientAckProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientBlockAckAgreementPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientBlockAckProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientQosAckPolicy.h"
#include "inet/linklayer/ieee80211/mac/contract/IRecipientQosMacDataService.h"
#include "inet/linklayer/ieee80211/mac/contract/IRtsProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/ITx.h"
#include "inet/linklayer/ieee80211/mac/framesequence/FrameSequenceContext.h"
#include "inet/linklayer/ieee80211/mac/framesequence/FrameSequenceHandler.h"
#include "inet/linklayer/ieee80211/mac/originator/OriginatorQosMacDataService.h"
#include "inet/linklayer/ieee80211/mac/originator/QosAckHandler.h"
#include "inet/linklayer/ieee80211/mac/originator/QosRecoveryProcedure.h"
#include "inet/linklayer/ieee80211/mac/originator/TxopProcedure.h"
#include "inet/linklayer/ieee80211/mac/protectionmechanism/SingleProtectionMechanism.h"
#include "inet/linklayer/ieee80211/mac/queue/InProgressFrames.h"
#include "inet/linklayer/ieee80211/mac/recipient/CtsProcedure.h"
#include "inet/linklayer/ieee80211/mac/contract/AmpduReception.h"

namespace inet {
namespace ieee80211 {

class Ieee80211Mac;
class Ieee80211Mib;
class TransmitStep;

/**
 * Implements IEEE 802.11 Hybrid Coordination Function.
 */
class INET_API Hcf : public ICoordinationFunction, public IFrameSequenceHandler::ICallback, public IChannelAccess::ICallback, public ITx::IAggregateCallback, public IProcedureCallback, public IBlockAckAgreementHandlerCallback, public ModeSetModuleBase, public cListener
{
  private:
    struct DataExchangeTiming {
        simtime_t ackAirtime;
        simtime_t completeDuration;
    };

    struct ExchangeTiming {
        simtime_t completeDuration;
        simtime_t protectedPpduEndOffset;
    };

    BlockAckVariant blockAckVariant = BlockAckVariant::BASIC;
    simtime_t zeroLimitBasicBlockAckAirtimeBound;
    simtime_t zeroLimitFragmentRoundTripTime;
    simtime_t computeReservedBlockAckExchangeDuration(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& header,
            simtime_t ppduDuration, const TxopProcedure *txop);
    bool validateBlockAckRequest(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& bar) const;
    DataExchangeTiming estimateDataExchange(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header,
            simtime_t ppduDuration, std::optional<simtime_t> responseAirtimeBound, simtime_t responseRoundTripTime);
    simtime_t estimateCtsAirtime(Packet *packet, const Ptr<const Ieee80211RtsFrame>& header,
            std::optional<simtime_t> responseAirtimeBound);
    ExchangeTiming computeProtectedExchangeTiming(simtime_t rtsDuration, simtime_t ctsDuration, simtime_t ctsRoundTripTime,
            simtime_t dataDuration, simtime_t dataExchangeDuration) const;
    simtime_t getMultipleProtectionResponseRoundTripTimeBound(bool zeroLimitProtectedAggregate = false) const;

  public:
    Packet *prepareAggregateTransmission() override;
    void aggregateTransmissionCancelled() override;
    static simsignal_t edcaCollisionDetectedSignal;
    static simsignal_t blockAckAgreementAddedSignal;
    static simsignal_t blockAckAgreementDeletedSignal;

  protected:
    Hz openingBondedExchangeWidth = Hz(NaN);
    Ieee80211Mac *mac = nullptr;
    Ieee80211Mib *mib = nullptr;
    IRateControl *dataAndMgmtRateControl = nullptr;

    cMessage *startRxTimer = nullptr;
    cMessage *inactivityTimer = nullptr;
    cMessage *dataLifetimeTimer = nullptr;
    cMessage *addbaResponseTimer = nullptr;
    cMessage *blockAckReqTimer = nullptr;
    cMessage *basicBlockAckIdleTimer = nullptr;
    simtime_t basicBlockAckIdleGrace;
    std::map<std::pair<MacAddress, Tid>, simtime_t> basicBlockAckIdleDeadlines;
    struct AggregateCtsTiming {
        const physicallayer::Ieee80211ModeSet *modeSet;
        simtime_t airtime;
        simtime_t roundTrip;
    };
    std::map<MacAddress, AggregateCtsTiming> aggregateCtsTimings;
    int64_t basicBlockAckReqRetryLimit = 0;
    struct OwnedAction {
        MacAddress peer;
        Tid tid = -1;
        bool originator = false;
        enum Kind { REQUEST, RESPONSE, DELBA } kind = REQUEST;
        bool attempted = false;
        bool rtsRecoveryOwned = false;
    };
    std::map<int64_t, OwnedAction> ownedActions;
    std::set<int64_t> obsoleteActions;
    bool handlingAgreementAction = false;
    bool finishingSequence = false;
    int64_t originatorTxRequestId = -1;
    bool submittingOriginatorFrame = false;
    bool updatingProcedures = false;

    // Transmission and Reception
    IRx *rx = nullptr;
    ITx *tx = nullptr;

    IQosRateSelection *rateSelection = nullptr;

    // Channel Access Methods
    Edca *edca = nullptr;
    Hcca *hcca = nullptr;

    // MAC Data Service
    IOriginatorMacDataService *originatorDataService = nullptr;
    IRecipientQosMacDataService *recipientDataService = nullptr;

    // MAC Procedures
    IRecipientAckProcedure *recipientAckProcedure = nullptr;
    IOriginatorQoSAckPolicy *originatorAckPolicy = nullptr;
    IRecipientQosAckPolicy *recipientAckPolicy = nullptr;
    IRtsProcedure *rtsProcedure = nullptr;
    IRtsPolicy *rtsPolicy = nullptr;
    ICtsProcedure *ctsProcedure = nullptr;
    ICtsPolicy *ctsPolicy = nullptr;
    IOriginatorBlockAckProcedure *originatorBlockAckProcedure = nullptr;
    IRecipientBlockAckProcedure *recipientBlockAckProcedure = nullptr;

    // Block Ack Agreement Handlers
    IOriginatorBlockAckAgreementHandler *originatorBlockAckAgreementHandler = nullptr;
    IOriginatorBlockAckAgreementPolicy *originatorBlockAckAgreementPolicy = nullptr;
    IRecipientBlockAckAgreementHandler *recipientBlockAckAgreementHandler = nullptr;
    IRecipientBlockAckAgreementPolicy *recipientBlockAckAgreementPolicy = nullptr;

    // Tx Opportunity
    TxopProcedure *hccaTxop = nullptr;

    // Queues
    InProgressFrames *hccaInProgressFrame = nullptr;

    // Frame sequence handler
    IFrameSequenceHandler *frameSequenceHandler = nullptr;

    // Protection mechanisms
    SingleProtectionMechanism *singleProtectionMechanism = nullptr;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void forEachChild(cVisitor *v) override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signalID, bool value, cObject *details) override;
    virtual void refreshDisplay() const override;

    void startFrameSequence(AccessCategory ac);
    void handleInternalCollision(std::vector<Edcaf *> internallyCollidedEdcafs);

    // Tests can consume received frames here without an upper protocol stack.
    virtual void sendUp(const std::vector<Packet *>& completeFrames);
    FrameSequenceContext *buildContext(AccessCategory ac);
    static simtime_t encodeDuration(simtime_t duration, bool holder);
    static simtime_t computeEncodedReservationEnd(simtime_t ppduEnd, simtime_t requiredEnd, bool holder);
    simtime_t computeImmediateResponseDuration(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header);
    simtime_t computeMpduDuration(const physicallayer::IIeee80211Mode *mode, b length) const;
    bool usesMultipleProtectionResponseBounds(const TxopProcedure *txop, const Ptr<const Ieee80211DataOrMgmtHeader>& header) const;
    simtime_t computeBlockAckExchangeDuration(Packet *packet, const Ptr<const Ieee80211BlockAckReq>& header, simtime_t ppduDuration);
    DataPreparationResult prepareDataTransmission(FrameSequenceContext *context);
    bool prepareAggregateData(FrameSequenceContext *context, const PreparedDataTransmission& selected);
    void processAggregateOutcome(const Ptr<const Ieee80211CompressedBlockAck>& response);
    bool validatePreparedData(const PreparedDataTransmission& prepared, simtime_t start) const;
    std::optional<b> getHtAmsduMpduLengthLimit(const Ptr<const Ieee80211DataHeader>& header, const physicallayer::IIeee80211Mode *mode) const;
    ExchangeTiming computePreparedDataTiming(const PreparedDataTransmission& prepared, const TxopProcedure *txop, bool protect) const;
    bool canAdmitPreparedData(const FrameSequenceContext *context, const PreparedDataTransmission& prepared,
            simtime_t ifs, bool protect, bool completingOpeningRts = false, simtime_t elapsedIfs = SIMTIME_ZERO) const;
    bool isInitialDataException(const FrameSequenceContext *context, const PreparedDataTransmission& prepared) const;
    simtime_t forecastSingleProtectionSuccessor(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header,
            TxopProcedure *txop, InProgressFrames *frames, simtime_t completionTime);
    struct PendingExchangeTiming {
        simtime_t firstPpduDuration;
        simtime_t firstFrameExchangeDuration;
        simtime_t completeDuration;
        simtime_t protectedPpduEndOffset;
    };
    PendingExchangeTiming estimatePendingExchange(std::unique_ptr<Packet> forecast, TxopProcedure *txop,
            OriginatorBlockAckAgreement *agreement);
    simtime_t forecastMultipleProtectionSuccessor(const FrameSequenceContext *context, Packet *current,
            simtime_t ppduEnd, simtime_t protectedPpduEnd, simtime_t completionTime);
    simtime_t computePositiveProtectionDuration(const FrameSequenceContext *context, Packet *current,
            simtime_t start, simtime_t ppdu, simtime_t cost, simtime_t protectedPpduEndOffset, bool completingOpeningRts);
    simtime_t reserveBasicDataContinuation(const FrameSequenceContext *context, Packet *candidate,
            const MacAddress& peer, Tid tid, simtime_t budget, simtime_t start, Packet *precedingData);
    void commitPostBarData(const FrameSequenceContext *context, const Ptr<const Ieee80211BasicBlockAck>& response);
    Hz getBondedRtsWidthLimit(Hz dataWidth) const;
    simtime_t computeBasicOpeningDataBudget(const FrameSequenceContext *context, const Ptr<const Ieee80211DataHeader>& data, Hz dataWidth);
    std::unique_ptr<PreparedQosData> prepareBasicSizedData(queueing::IPacketQueue *queue, bool allowAggregation,
            const Ptr<const Ieee80211DataHeader>& header, const std::function<bool(b)>& fits,
            const std::function<bool(Packet *)>& eligible);
    void prepareBasicOpeningData(const FrameSequenceContext *context);
    Packet *commitBasicOpeningData(const FrameSequenceContext *context, bool receivedCts);
    simtime_t leaveBasicFeedbackAirtime(const FrameSequenceContext *context, Packet *candidate,
            simtime_t budget, simtime_t minimumDataAirtime, simtime_t completion, Packet *precedingData);
    static simtime_t computeMultipleProtectionDuration(simtime_t limit, simtime_t remaining,
            simtime_t reservation, simtime_t ppduDuration, simtime_t exchangeDuration, bool reservationEstablished);
    ExchangeTiming estimateCurrentExchange(Packet *packet, const Ptr<const Ieee80211MacHeader>& header,
            TxopProcedure *txop, simtime_t ppduDuration);
    simtime_t forecastZeroLimitFragments(const Packet *packet, simtime_t completionTime, simtime_t budget, bool wholeBurst);
    simtime_t forecastBasicFragments(const FrameSequenceContext *context, Packet *packet, simtime_t completionTime,
            simtime_t budget, std::vector<Packet *> *continuations = nullptr);
    simtime_t forecastZeroLimitBasicBar(const FrameSequenceContext *context, Packet *data, simtime_t dataEnd,
            simtime_t budget, const std::vector<Packet *>& precedingData = {});
    virtual bool hasFrameToTransmit();
    virtual bool hasFrameToTransmit(AccessCategory ac);
    bool hasEligibleFrameToTransmit(AccessCategory ac) const;
    virtual bool isReceptionInProgress();
    void scheduleDataLifetimeTimer();
    void expireDataFrames(bool preserveSequence = true);
    std::set<const Packet *> getReferencedDataFrames() const;
    bool isFrameEligible(const Packet *packet, bool numbered) const;
    bool isAMsduPermitted(Packet *packet) const;
    bool hasQueuedData(MacAddress peer, Tid tid) const;
    bool hasNumberedData(MacAddress peer, Tid tid) const;
    bool hasObsoleteActionInFlight(MacAddress peer, Tid tid, bool originator) const;
    void updateAgreementProcedures();
    void advanceOriginatorWindows();
    void prunePendingBasicBarRetries();
    void completeTransfers();
    void scheduleBasicBlockAckIdleTimer();
    void updateContention();
    void scheduleAddbaResponseTimer();
    void scheduleBlockAckReqTimer();
    bool canSendBasicFragmentBeforeFeedback(Edcaf *edcaf, Packet *candidate, simtime_t completion, simtime_t expiry);
    void actionTerminated(Packet *packet, bool acknowledged);
    void invalidateActions(MacAddress peer, Tid tid, bool originator);
    TransmitStep *getOriginatorTransmitStep() const;
    bool withdrawOriginatorTransmission();
    void retireAgreement(MacAddress peer, Tid tid, bool originator, bool associationReset = false);
    void beginTeardown(MacAddress peer, Tid tid, bool originator, int reasonCode);
    void discardAgreementData(MacAddress peer, Tid tid, bool all, int64_t highestTransmittedDataIndex = -1);
    void firstDataDiscarded(const Ptr<const Ieee80211DataHeader>& header);
    bool dispatchAgreementAction(const Ptr<const Ieee80211MgmtHeader>& header);
    bool isProfileAllowed(MacAddress peer, bool originator) const;

    // Recipient
    virtual void recipientProcessReceivedFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, bool interframe = false,
            const BlockAckReceiveContext *context = nullptr);
    void sendImplicitBlockAck(Packet *envelope, const Ptr<const Ieee80211DataHeader>& header,
            RecipientBlockAckAgreement *agreement);
    virtual void recipientProcessReceivedControlFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header);
    virtual void recipientProcessReceivedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& header);
    virtual void recipientProcessTransmittedControlResponseFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header);

    // Originator
    virtual void originatorProcessTransmittedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& mgmtHeader, AccessCategory ac);
    virtual void originatorProcessTransmittedControlFrame(const Ptr<const Ieee80211MacHeader>& controlHeader, AccessCategory ac);
    virtual void originatorProcessTransmittedDataFrame(Packet *packet, const Ptr<const Ieee80211DataHeader>& dataHeader, AccessCategory ac);
    virtual void originatorProcessReceivedManagementFrame(const Ptr<const Ieee80211MgmtHeader>& header, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac);
    virtual void originatorProcessReceivedControlFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, Packet *lastTransmittedPacket, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac);
    virtual void originatorProcessReceivedDataFrame(const Ptr<const Ieee80211DataHeader>& header, const Ptr<const Ieee80211MacHeader>& lastTransmittedHeader, AccessCategory ac);

    virtual void setFrameMode(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, const physicallayer::IIeee80211Mode *mode) const;
    virtual bool isSentByUs(const Ptr<const Ieee80211MacHeader>& header) const;
    virtual bool isForUs(const Ptr<const Ieee80211MacHeader>& header) const;

  protected:
    // IFrameSequenceHandler::ICallback
    virtual void originatorProcessRtsProtectionFailed(Packet *packet) override;
    virtual void originatorProcessTransmittedFrame(Packet *packet) override;
    virtual void originatorProcessReceivedFrame(Packet *packet, Packet *lastTransmittedPacket) override;
    virtual void originatorProcessFailedFrame(Packet *packet) override;
    virtual void frameSequenceStarted() override;
    virtual void frameSequenceFinished() override;
    virtual bool transmitFrame(Packet *packet, simtime_t ifs) override;
    virtual void scheduleStartRxTimer(simtime_t timeout) override;

    // IChannelAccess::ICallback
    virtual void channelGranted(IChannelAccess *channelAccess) override;

    // ITx::ICallback
    virtual void transmissionStarted(const Packet& packet) override;
    virtual void transmissionComplete(Packet *packet, const Ptr<const Ieee80211MacHeader>& header) override;
    virtual void transmissionStartFailed() override;

    // IProcedureCallback
    virtual void transmitControlResponseFrame(Packet *responsePacket, const Ptr<const Ieee80211MacHeader>& responseHeader, Packet *receivedPacket, const Ptr<const Ieee80211MacHeader>& receivedHeader) override;
    virtual void processMgmtFrame(Packet *mgmtPacket, const Ptr<const Ieee80211MgmtHeader>& mgmtHeader) override;

    // IProcedureCallback
    virtual void scheduleInactivityTimer() override;

    std::string getFrameSequenceInfo() const;

  public:
    virtual ~Hcf();
    bool isOwningChannel() const { return edca->getChannelOwner() != nullptr || hcca->isOwning(); }
    void resetPeer(MacAddress peer);

    // ICoordinationFunction
    virtual void processUpperFrame(Packet *packet, const Ptr<const Ieee80211DataOrMgmtHeader>& header) override;
    virtual void processLowerFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header) override;
    virtual void processLowerAggregate(Packet *packet, AmpduReception reception);
    virtual void corruptedFrameReceived() override;
};

} /* namespace ieee80211 */
} /* namespace inet */

#endif
