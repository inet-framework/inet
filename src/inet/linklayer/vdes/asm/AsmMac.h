// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMMAC_H
#define __INET_ASMMAC_H

#include <array>
#include <deque>
#include <map>
#include <optional>
#include <set>
#include <tuple>

#include "inet/applications/ais/AisReporting.h"
#include "inet/common/Protocol.h"
#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/VdesSlotClock.h"
#include "inet/linklayer/vdes/asm/AsmDeliveryMessage_m.h"
#include "inet/linklayer/vdes/asm/AsmMessage_m.h"
#include "inet/linklayer/vdes/asm/AsmMitdmaMessage_m.h"
#include "inet/linklayer/vdes/asm/AsmServiceRequest_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"

namespace inet::vdes {
class VdesTransmissionCoordinator;
}

namespace inet::vdes::asm_ {

class INET_API AsmMac : public OperationalBase, public cListener
{
  private:
    struct ChainBlock
    {
        int64_t slot = -1;
        uint8_t linkId;
        std::vector<bool> bits;
    };

    struct Exchange
    {
        int channel;
        uint8_t session;
        int64_t firstFrame;
        simtime_t firstStart;
        simtime_t lastAckDeadline;
        unsigned retries = 0;
        uint16_t confirmed = 0;
        bool repeatPass = false;
    };

    struct Submission
    {
        int socketId;
        uint64_t id;
        uint8_t priority;
        simtime_t expiry;
        Ptr<const BytesChunk> frame;
        bool fixed;
        bool recurring = false;
        std::vector<ChainBlock> chain;
        uint8_t type = 2;
        uint32_t destination = 0;
        uint8_t linkId = 1;
        bool repeat = false;
        Ptr<const AsmIndividualMessage> individual;
        std::optional<Exchange> exchange;
        int replyChannel = -1;
    };

    struct ActiveChain
    {
        Submission request;
        std::vector<size_t> blocks;
        size_t current = 0;
        int slotsSent = 0;
        int64_t returnSlot = -1;

        const ChainBlock& block(size_t index) const { return request.chain[blocks[index]]; }
        ChainBlock& block(size_t index) { return request.chain[blocks[index]]; }
    };

    struct PeriodicOpportunity
    {
        int64_t slot;
        int channel;
    };

    struct ReceivedChain
    {
        std::vector<Ptr<const AsmMitdmaMessage>> blocks;
        bool delivered = false;
    };

    struct PendingAcknowledgment
    {
        Submission request;
        simtime_t begin;
        simtime_t end;
        uint16_t attemptMask;
        int64_t slot = -1;
    };

    struct AddressedReception
    {
        ReceivedChain payload;
        int64_t expiryFrame;
        int64_t returnSlot = -1;
        uint16_t previousMissing = 0;
        uint16_t required = 0;
        uint16_t seen = 0;
        bool retry = false;
        bool replied = false;
    };

    struct RepeatedReception
    {
        ReceivedChain payload;
        simtime_t expiry;
    };

    using Address = std::tuple<uint32_t, int, uint8_t>;

    struct MitdmaObservation
    {
        Address source;
        bool acknowledgment;
    };

    struct FixedBlock
    {
        int channel;
        int phase;
        int span;
        int incrementCode;
    };

    struct RemoteBlock
    {
        uint32_t source;
        int channel;
        int64_t first;
        int64_t expiry;
        int span;
        int step;
        bool qualified;
    };

    static constexpr int WINDOW_SLOTS = VdesSlotClock::SLOTS_PER_MINUTE;
    static constexpr int SELECTION_SLOTS = 235;
    static constexpr int MIN_CANDIDATES = 8;
    static constexpr int MAX_ORDINARY_SLOTS = 50;
    static constexpr int MAX_RETRY_SLOTS = 22;
    static constexpr unsigned MAX_RETRIES = 3;

    VdesSlotClock clock;
    cMessage *scheduler = nullptr;
    cMessage *fixedScheduler = nullptr;
    cMessage *mitdmaScheduler = nullptr;
    cMessage *ackScheduler = nullptr;
    VdesTransmissionCoordinator *coordinator = nullptr;
    const ais::AisReporting *reporting = nullptr;
    const physicallayer::IRadio *transmitter = nullptr;
    std::array<const physicallayer::IRadio *, 2> receivers{};
    std::array<bool, 2> channelEnabled{};
    std::array<std::set<int64_t>, 2> observedSlots;
    std::array<std::map<uint32_t, int64_t>, 2> observedPeers;
    std::array<std::deque<int64_t>, 2> transmittedSlots;
    std::array<std::deque<int64_t>, 2> retransmittedSlots;
    std::deque<Submission> queue;
    std::optional<Submission> transmitting;
    std::optional<ActiveChain> activeChain;
    std::optional<PeriodicOpportunity> periodicOpportunity;
    int periodicInterval = 0;
    std::array<uint8_t, 2> nextMitdmaSession{};
    std::array<std::array<int64_t, 64>, 2> sessionFrames;
    std::array<std::array<simtime_t, 64>, 2> repeatHolds;
    std::multimap<int64_t, MitdmaObservation> mitdmaReservations;
    std::map<std::tuple<uint32_t, int, uint8_t, int64_t>, ReceivedChain> receivedChains;
    std::map<Address, RepeatedReception> repeatedChains;
    std::map<Address, AddressedReception> addressedChains;
    std::map<Address, simtime_t> addressedIdHolds;
    std::vector<PendingAcknowledgment> pendingAcknowledgments;
    simtime_t maximumArrivalMargin;
    uint64_t nextReplyId = 0;
    std::vector<FixedBlock> fixedBlocks;
    std::vector<RemoteBlock> remoteBlocks;
    std::optional<FixedBlock> advertisement;
    int advertisementTimeout = 0;
    int64_t fixedStart = 0;
    int64_t fixedEnd = INT64_MAX;
    bool shore = false;
    int socketId = -1;
    uint32_t sourceId = 0;
    uint8_t nextSessionId = 0;
    int lastSentChannel = 1;
    int attemptChannel = 0;
    int attemptSpan = 1;
    int occupiedChannel = -1;
    int occupiedSlots = 0;
    simtime_t readyTime;
    simtime_t quietUntil;
    simtime_t occupiedUntil;
    units::values::W detectionPower;

    std::set<int64_t> candidates;
    std::optional<uint64_t> attemptRequest;
    int64_t selectionEnd = 0;
    unsigned declined = 0;
    double probability = 0;

    void start();
    void stop(bool notify);
    void handleRequest(AsmServiceRequest *request);
    bool prepareMitdma(Submission& submission, const AsmServiceRequest& request) const;
    bool prepareDelivery(Submission& submission, const AsmServiceRequest& request);
    void receiveFrame(Packet *packet);
    void deliverFrame(const char *name, const Ptr<const Chunk>& payload, const Protocol& protocol, int channel);
    void receiveMitdma(const Ptr<const AsmMitdmaMessage>& frame, int channel, int64_t slot, int span);
    void receiveDelivery(const Ptr<const AsmDeliveryMessage>& frame, int channel, simtime_t arrivalStart);
    void receiveAddressedChain(const Ptr<const AsmMitdmaMessage>& frame, const Address& address,
        int64_t slot, int64_t returnSlot);
    void receiveRepeatedChain(const Ptr<const AsmMitdmaMessage>& frame, const Address& address);
    void collectMitdma(const Ptr<const AsmMitdmaMessage>& frame, ReceivedChain& received, int channel);
    void deliverMitdma(const std::vector<Ptr<const AsmMitdmaMessage>>& blocks, int channel);
    void observeFatdma(const AsmFatdmaMessage& frame, int64_t slot);
    void loadFixedSchedule();
    bool hasFixedOpportunity(int64_t slot) const;
    void scheduleFixed(int64_t earliest);
    void handleFixedTimer();
    void indicate(int socket, AsmServiceOperation operation, AsmServiceResult result, uint64_t requestId = 0);
    void interruptSocket(bool notify);
    void scheduleNext(simtime_t earliest);
    void handleAccessTimer();
    void startInterval(const Submission& request, int64_t first, int channel);
    void replenish(int64_t first);
    int getCandidateTier(int64_t slot) const;
    int getCandidateTier(int channel, int64_t first, int span, bool usePeriodic = false, const Address *reply = nullptr) const;
    bool isMitdmaExcluded(int64_t slot, const Address *reply) const;
    void resetAttempt();
    bool transmit(std::deque<Submission>::iterator request, int channel, int64_t slot);
    bool startTransmission(const Ptr<const BytesChunk>& frame, int channel, int64_t slot, bool retry = false);
    bool hasAllowance(int channel, int64_t slot, int span, bool retry) const;
    bool startMitdma(std::deque<Submission>::iterator request, int channel, int64_t slot);
    bool planMitdma(ActiveChain& chain);
    std::optional<int64_t> chooseMitdmaStart(int channel, int64_t first, int64_t last, int span);
    bool sendMitdma(const ActiveChain& chain);
    bool sendRecurring(std::deque<Submission>::iterator request, int channel, int64_t slot);
    void handleMitdmaTimer();
    void scheduleMitdma();
    void finishMitdma(AsmServiceResult result, bool notify);
    std::optional<uint8_t> findMitdmaId(int channel, int64_t frame, uint32_t destination = 0) const;
    bool eligibleForAutonomousAccess(const Submission& request) const;
    bool transmitIndividual(std::deque<Submission>::iterator request, int channel, int64_t slot);
    void completeSubmission(const Submission& request, AsmServiceResult result, bool notify);
    void awaitAcknowledgment(Submission&& request, uint16_t attemptMask, int64_t slot);
    void receiveAcknowledgment(const AsmAcknowledgment& frame, int channel, simtime_t start);
    void queueIndividualReply(const AsmIndividualMessage& message, int channel);
    void handleAckTimer();
    void scheduleAck();
    Ptr<BytesChunk> makeAcknowledgment(const Address& target, uint16_t mask) const;
    void completeTransmission();
    void applyQuietTime(int channel, simtime_t end, int slots);
    void recordArrival(const physicallayer::IReception& reception);
    void ageSlots(int channel, int64_t newest);

  protected:
    using cListener::finish;
    using cListener::receiveSignal;

    virtual void initialize(int stage) override;
    virtual bool isInitializeStage(int stage) const override;
    virtual bool isModuleStartStage(int stage) const override;
    virtual bool isModuleStopStage(int stage) const override;
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;
    virtual void handleMessageWhenUp(cMessage *message) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, intval_t value, cObject *details) override;

    virtual double drawAccessProbability();
    virtual bool isCandidateFree(int channel, int64_t slot) const;

  public:
    enum class EquipmentSlotState { FREE, AVAILABLE, UNAVAILABLE };

    virtual ~AsmMac();
    bool isFatdmaExcluded(int64_t slot) const;
    bool isMitdmaExcluded(int64_t slot) const;
    bool hasEquipmentCommitment(simtime_t start, simtime_t end) const;
    EquipmentSlotState getEquipmentSlotState(int channel, simtime_t start, simtime_t end) const;
};

} // namespace inet::vdes::asm_

#endif
