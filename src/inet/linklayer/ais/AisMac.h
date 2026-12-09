// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISMAC_H
#define __INET_AISMAC_H

#include <array>
#include <deque>
#include <map>
#include <optional>
#include <set>
#include <vector>

#include "inet/applications/ais/AisReporting.h"
#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/linklayer/ais/AisFrameCodec.h"
#include "inet/linklayer/ais/AisRatdmaState.h"
#include "inet/linklayer/ais/AisServiceRequest_m.h"
#include "inet/linklayer/ais/AisSlotMap.h"
#include "inet/linklayer/ais/IAisTransmissionCoordinator.h"
#include "inet/physicallayer/wireless/ais/AisTunableRadio.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarNoise.h"

namespace inet::ais {

class INET_API AisMac : public OperationalBase, public cListener
{
  public:
    enum class EquipmentSlotState { FREE, AVAILABLE, UNAVAILABLE };
    enum class SelectionPurpose { CURRENT_REPORT = 0, RANDOM_ACCESS = 1, STATIC_ANNOUNCEMENT = 2, FUTURE_RESERVATION = 3 };

    // Borrowed by listeners for the duration of candidateSetEvaluated.
    class INET_API CandidateSetObservation : public cObject {
      public:
        const SelectionPurpose purpose;
        const int frequency;
        const int64_t first;
        const int64_t last;
        const int span;
        const std::map<int64_t, int> priorities;
        const std::optional<int64_t> selectedSlot;

        CandidateSetObservation(SelectionPurpose purpose, int frequency, int64_t first, int64_t last, int span,
                                std::map<int64_t, int> priorities, std::optional<int64_t> selectedSlot) :
            purpose(purpose), frequency(frequency), first(first), last(last), span(span),
            priorities(std::move(priorities)), selectedSlot(selectedSlot) {}
    };

  private:
    enum Profile { SCRIPTED, CLASS_A, CLASS_B_SO, CLASS_B_CS, SHORE };
    enum Event { PLAN, SENSE, TRANSMIT, RANDOM_ACCESS, RESERVED_BROADCAST };
    enum BroadcastAccess { NO_BROADCAST, BROADCAST_RATDMA, BROADCAST_FATDMA, BROADCAST_ITDMA };
    enum class SynchronizationSource { UTC_DIRECT, BASE_STATION, BASE_RELAY, MOBILE_SEMAPHORE, NONE };

    struct Peer {
        int longitude = 108600000;
        int latitude = 54600000;
        int frequency = 0;
        int synchronization = 3;
        int heardCount = 0;
        simtime_t lastHeard;
        simtime_t last;
        simtime_t previous;
        bool base = false;
        int baseLongitude = 108600000;
        int baseLatitude = 54600000;
        bool classB = false;
        bool carrierSense = false;
    };

    struct Region {
        int west, south, east, north;
        std::array<int, 2> frequencies;
        bool lowPower;
        simtime_t received;
    };

    struct Command {
        simtime_t due;
        int channel;
        Ptr<const AisMessage> payload;
    };

    struct PowerSample {
        simtime_t end;
        W power;
    };

    struct PositionAllocation {
        int countdown;
        int64_t nominal;
        bool migrated = false;
    };

    struct CommunicationUpdate
    {
        std::optional<int64_t> announcedSlot;
        std::optional<int64_t> announcedStatic;
        std::optional<int64_t> removedSlot;
        std::optional<std::pair<int64_t, PositionAllocation>> allocation;
    };

    struct ObservedEquipmentBlock
    {
        uint32_t mmsi;
        int frequency;
        int64_t first;
        int64_t expiry;
        int step;
        int span;
    };

    IAisTransmissionCoordinator *transmissionCoordinator = nullptr;
    std::set<std::pair<int, int64_t>> baseTimeoutZeroTargets;
    std::vector<ObservedEquipmentBlock> observedEquipmentBlocks;

    struct MigrationSlot {
        int64_t nominal = -1;
        int64_t slot = -1;
    };

    struct PositionMigration {
        int64_t increment;
        std::array<int64_t, 2> start;
        std::array<MigrationSlot, 2> next;
    };

    struct ReportPlan {
        Ptr<const AisMessage> command;
        simtime_t due;
        simtime_t offset;
        simtime_t positionDue;
        int64_t retiring = -1;
        int64_t positionSlot = -1;
        int64_t positionNominal = -1;
        int channel = 0;
        int message = 0;
        int part = 0;
        bool update = false;
        bool retirement = false;
        simtime_t planningTime() const { return due - offset - aisBitTime(AIS_BITS_PER_SLOT); }
    };

    struct BroadcastRequest {
        uint64_t id;
        simtime_t due;
        Ptr<const AisBinaryBroadcast> payload;
        b encodedLength;
        int span;
        bool ratdmaOnly = false;

        simtime_t duration() const { return aisBitTime(8) + aisBitTime(encodedLength.get<b>()); }
    };

    struct AdvertisedBlock {
        int frequency;
        int64_t start;
        int64_t last;
        int period;
        int span;
        bool configured;
        bool eligibleForFatdma;

        bool startsAt(int64_t slot) const;
        bool overlaps(int64_t first, int64_t end, std::optional<int64_t> exempt = std::nullopt) const;
    };

    struct BroadcastReservation {
        int frequency;
        int64_t slot;
        int span;
        std::optional<int> socket;
        uint64_t requestId;
    };

    struct Candidate;

    Profile profile = SCRIPTED;
    AisReporting *reporting = nullptr;
    std::array<physicallayer::AisTunableRadio *, 2> receivers{};
    cMessage *scheduler = nullptr;
    cMessage *radioRelease = nullptr;
    cMessage *sensing = nullptr;
    AisSlotMap slots;
    std::map<uint32_t, Peer> peers;
    std::map<uint32_t, int64_t> reusedUntil;
    std::array<int, 2> frequencies{161975000, 162025000};
    std::array<int64_t, 2> announcedSlots{-1, -1};
    std::array<std::map<int64_t, PositionAllocation>, 2> ownSlots;
    std::array<std::set<int64_t>, 2> retiringSlots;
    std::optional<PositionMigration> positionMigration;
    bool positionMigrationRequested = false;
    bool useMigratedReservations = false;
    bool drainingPositionReservations = false;
    std::array<std::deque<PowerSample>, 2> noiseSamples;
    std::deque<std::pair<simtime_t, double>> phaseSamples;
    std::deque<std::pair<simtime_t, double>> headingSamples;
    std::deque<std::pair<simtime_t, double>> courseSamples;
    std::vector<Region> regions;
    std::deque<Command> commands;
    std::array<std::vector<AisReservation>, 2> shoreReservations;
    std::vector<int64_t> candidates;
    Ptr<const AisMessage> pendingCommand;

    simtime_t clockAnchor;
    simtime_t internalClockAnchor;
    simtime_t readyTime;
    simtime_t entryUntil;
    simtime_t nominalPosition;
    simtime_t nominalStatic;
    simtime_t nominalManufacturer;
    simtime_t supplementalPosition;
    simtime_t nextReservation;
    simtime_t partBDue;
    simtime_t partBDeadline;
    simtime_t busyUntil;
    simtime_t lastPowerSample;
    simtime_t quieterSince;
    simtime_t slowerSince;
    simtime_t lastQualification;
    simtime_t assignmentExpiry;
    simtime_t quietUntil;
    simtime_t lastPhaseSource;
    simtime_t assignedInterval;
    simtime_t positionInterval;
    simtime_t classBSoNominalInterval;
    simtime_t anchorDraggingSince;
    simtime_t congestionChangedAt;
    int64_t lastOwnSlot = -10;
    int64_t pendingSlot = -1;
    int64_t pendingNominalSlot = -1;
    int64_t announcedStaticSlot = -1;
    int64_t lastCongestionFrame = -1;
    AisRatdmaState ratdma;
    int assignedSlotIncrement = 0;
    int64_t firstAssignedSlot = -1;
    int assignedSlotFrames = 0;
    size_t candidateIndex = 0;
    int positionChannel = 0;
    int staticChannel = 0;
    int announcedStaticChannel = 0;
    int pendingChannel = 0;
    int pendingMessage = 0;
    int pendingPart = 0;
    int pendingSpan = 1;
    int supplementalRemaining = 0;
    int lastOwnChannel = 0;
    int txMode = 0;
    int synchronization = 0;
    int quietFrames = 0;
    int busyFrames = 0;
    bool lowPower = false;
    bool directUtc = true;
    bool changingCourse = false;
    bool positionCourseRate = false;
    bool congested = false;
    bool assigned = false;
    bool partBPending = false;
    bool partBUpdatePending = false;
    bool pendingUpdate = false;
    bool pendingRetirement = false;
    bool pendingAssignedSlot = false;
    bool sentFirstPosition = false;
    bool peerAdjustedClock = false;
    uint32_t synchronizationPeer = 0;
    SynchronizationSource synchronizationSource = SynchronizationSource::NONE;
    std::optional<int> applicationSocket;
    std::deque<BroadcastRequest> applicationRequests;
    std::optional<BroadcastReservation> broadcastReservation;
    BroadcastAccess applicationAccess = NO_BROADCAST;
    bool preferReservedBroadcastAccess = false;
    simtime_t applicationBoundary;
    int broadcastChannel = 0;
    int64_t allowanceFrame = -1;
    unsigned int allowanceUsed = 0;
    std::vector<AdvertisedBlock> advertisedBlocks;
    simsignal_t reportTransmittedSignal;
    simsignal_t frameRejectedSignal;
    simsignal_t carrierBusySignal;

    simtime_t atSlot(int64_t slot) const;
    int64_t slotAt(simtime_t time) const;
    bool isMobile() const { return profile == CLASS_A || profile == CLASS_B_SO || profile == CLASS_B_CS; }
    bool isCarrierSense() const { return profile == CLASS_B_CS; }
    void start();
    void stop();
    void schedulePlan(simtime_t time);
    void scheduleReport();
    ReportPlan getReportPlan(simtime_t now, std::optional<simtime_t> position = std::nullopt,
                             std::optional<simtime_t> supplemental = std::nullopt) const;
    void scheduleCandidate();
    void attemptRandomAccess();
    bool refreshRandomAccess(bool reception = false);
    void scheduleRandomAccess();
    void deferReport(simtime_t time);
    bool tryTransmit(const Ptr<const AisMessage>& payload, int channel, int span, bool exactRfEnd = false,
        const CommunicationUpdate *update = nullptr);
    void transmitReport(const std::vector<std::pair<uint32_t, int64_t>>& reusedPeers = {});
    void receiveFrame(Packet *packet);
    void handleApplicationRequest(AisServiceRequest *request);
    void submitBroadcast(const AisServiceRequest& request);
    AisServiceResult checkBroadcastAccess() const;
    void expireApplicationRequests();
    bool tryPlanApplication(simtime_t boundary);
    int getBroadcastChannel() const { return txMode == 0 ? broadcastChannel : txMode - 1; }
    bool tryPlanFatdma(int channel, simtime_t boundary);
    Ptr<const AisMessage> prepareItdmaBroadcast(int message, simtime_t boundary, int64_t& reservedSlot);
    bool conflictsWithBroadcastReservation(int channel, int64_t slot, int span) const;
    bool ownsBroadcastReservation(int channel, int64_t slot, int span) const;
    bool isFatdmaCandidate(int channel, int64_t slot, simtime_t boundary) const;
    bool isReservedBroadcastCandidate(int channel, int64_t slot, simtime_t boundary) const;
    bool isApplicationCandidate(int channel, int64_t slot, simtime_t boundary) const;
    bool hasBroadcastAllowance(int64_t slot, int span) const;
    bool hasOwnReservation(int channel, int64_t slot, int span, bool useOwnBroadcast = false) const;
    bool hasShoreReservation(int channel, int64_t slot, int span) const;
    void finishBroadcast(AisServiceResult result);
    void resumeAfterBroadcast(AisServiceResult result);
    void reconsiderApplicationAccess();
    void transmitBroadcast(const Candidate& candidate);
    void rememberShoreAdvertisement(const AisDataLinkManagement& advertisement, int channel, int64_t slot);
    void indicate(int socketId, AisServiceOperation operation, AisServiceResult result, uint64_t requestId = 0);
    void observe(const Ptr<const AisMessage>& message, int channel, simtime_t arrival);
    void updateSynchronization(const Peer& peer, uint32_t mmsi, int timeout, int submessage, simtime_t arrival);
    void clearSynchronizationSource();
    void updateTiming();
    void clearPositionMigration();
    MigrationSlot selectMigrationSlot(int channel, int64_t nominal, int64_t increment, int64_t first);
    std::optional<PositionMigration> preparePositionMigration(bool& itdma, uint32_t& state);
    void commitPositionMigration(PositionMigration migration, bool itdma);
    int getReceivedStationCount() const;
    simtime_t getReportingInterval(bool assignmentExpired = false, simtime_t *unturnedClassBSoInterval = nullptr);
    int64_t getFixedShoreSlot(int message, int channel, simtime_t now, simtime_t due) const;
    void updateCongestion(int64_t slot);
    int64_t selectSlot(SelectionPurpose purpose, int channel, int64_t first, int64_t last, int span,
                       std::vector<int64_t> *candidateSlots = nullptr, bool protectOwn = false);
    struct Candidate {
        int64_t slot;
        int priority = -1;
        double distance = INFINITY;
        std::vector<std::pair<uint32_t, int64_t>> peers;
    };
    Candidate classifyCandidate(int channel, int64_t slot, int span, const AisReporting::Motion& own, bool randomAccess,
                                bool useOwnBroadcast = false) const;
    void commitReuse(const std::vector<std::pair<uint32_t, int64_t>>& reusedPeers);
    bool isFree(int channel, int64_t slot, int span) const;
    uint32_t makeCommunicationState(int64_t slot, int channel, bool itdma, CommunicationUpdate& update);
    uint32_t encodeSotdmaState(int64_t slot, int countdown) const;
    Ptr<AisDataLinkManagement> makeShoreReservation(int channel, int64_t slot) const;
    void loadCommands();
    int getCommandChannel(const Command& command) const;
    void loadShoreReservations();
    void applyAssignment(const AisAssignment& assignment, int channel, int64_t slot);
    void applyGroupAssignment(const AisGroupAssignment& assignment);
    const Region *findRegion(int longitude, int latitude) const;
    void rememberRegion(int west, int south, int east, int north, int channelA, int channelB, bool power);
    void updateRegion();
    std::unique_ptr<const physicallayer::ScalarNoise> computePower(int channel, simtime_t start, simtime_t end) const;
    void samplePower(simtime_t now);

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessageWhenUp(cMessage *message) override;
    virtual bool isInitializeStage(int stage) const override { return stage == INITSTAGE_LAST; }
    virtual bool isModuleStartStage(int stage) const override;
    virtual bool isModuleStopStage(int stage) const override;
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, intval_t value, cObject *details) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;

  public:
    bool hasEquipmentCommitment(simtime_t start, simtime_t end) const;
    bool hasNearbyEquipmentBase(uint32_t mmsi) const;
    EquipmentSlotState getEquipmentSlotState(int channel, simtime_t start, simtime_t end) const;
    virtual ~AisMac();
};

} // namespace inet::ais

#endif
