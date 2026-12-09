// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERMAC_H
#define __INET_VDETERMAC_H

#include <deque>
#include <map>
#include <set>
#include <tuple>

#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/VdesSlotClock.h"
#include "inet/linklayer/vdes/ter/VdeTerBulletin.h"
#include "inet/linklayer/vdes/ter/VdeTerAssignment.h"
#include "inet/linklayer/vdes/ter/VdeTerDataSession.h"
#include "inet/linklayer/vdes/ter/VdeServiceRequest_m.h"
#include "inet/linklayer/vdes/ter/VdeTerMessage_m.h"
#include "inet/linklayer/vdes/ter/VdeTerSlotMap.h"

namespace inet::ais {
class AisReporting;
}

namespace inet::physicallayer {
class IRadio;
class IReception;
}

namespace inet::vdes {
class VdesTransmissionCoordinator;
}

namespace inet::vdes::ter {

class VdeTerResourceRequest;
class VdeTerResourceAllocation;
class VdeTerDataFragment;
class VdeTerSegmentData;

class INET_API VdeTerMac : public OperationalBase, public cListener
{
  public:
    using BoardKey = std::tuple<uint32_t, uint8_t, uint16_t>;

    struct Board
    {
        BoardKey identity;
        VdeTerBulletin value;
        int64_t eligibleFrame;
        simtime_t expiry;
        simtime_t received;
    };

  private:
    enum class Role { FIXTURE, SHIP, SHORE };

    struct PartialBoard
    {
        VdeTerLeg leg;
        int64_t nextSlot;
        int nextFragment;
        simtime_t expiry;
        std::vector<uint8_t> bytes;
    };

    struct ShortRequest
    {
        uint64_t id;
        int socket;
        simtime_t expiry;
        uint32_t destination;
        bool acknowledged;
        std::vector<uint8_t> payload;
        bool resource = false;
        bool transfer = false;
        unsigned accessRetries = 0;
        unsigned dataRetries = 0;
        uint32_t originalSource = 0;
        std::optional<uint16_t> segmentSequence;
        int64_t earliestSlot = 0;
    };

    struct RacAttempt
    {
        uint64_t requestId;
        BoardKey board;
        int64_t first;
        int64_t end;
        int64_t selected;
    };

    struct MacOverride
    {
        uint32_t controller;
        int selectionHexslots;
        int shortDataLimit;
        simtime_t expiry;
    };

    struct AckWait
    {
        ShortRequest request;
        uint32_t responder;
        int64_t first;
        int64_t end;
        simtime_t deadline;
        VdeTerSlotFunction responseFunction;
        VdeTerMap responseMap;
    };

    struct AckReply
    {
        uint32_t destination;
        int64_t first;
        int64_t end;
        int64_t target;
        VdeTerMap map;
    };

    struct ResourceReply
    {
        uint32_t vessel;
        uint32_t originalSource;
        uint32_t originalDestination;
        simtime_t arrived;
        uint64_t sequence;
        int64_t next;
        int64_t end;
    };

    struct BroadcastRequest
    {
        uint32_t controller;
        int64_t first;
        int64_t end;
    };

    Role role = Role::FIXTURE;
    const ais::AisReporting *reporting = nullptr;
    VdesTransmissionCoordinator *coordinator = nullptr;
    VdesSlotClock clock;
    int64_t epochSeconds = 0;
    simtime_t arrivalMargin;
    cMessage *transmission = nullptr;
    cMessage *boardCheck = nullptr;
    cMessage *shortAccess = nullptr;
    cMessage *dataSession = nullptr;
    uint32_t stationId = 0;
    std::array<physicallayer::IRadio *, 2> dataReceivers{};
    bool reuseFreeDataForRac = true;
    bool dataAccessInitialized = false;
    bool shoreDuplex = false;
    bool shoreSharingSimplex = false;
    bool monitorForSatelliteSharing = false;
    bool activeDuplex = false;
    bool adaptiveMode = false;
    std::optional<uint32_t> accessController;
    units::values::W detectionPower;
    int socketId = -1;
    std::deque<ShortRequest> shortQueue;
    std::optional<ShortRequest> unacknowledgedOnAir;
    std::optional<RacAttempt> racAttempt;
    std::optional<MacOverride> macOverride;
    std::map<uint32_t, AckWait> awaitingAck;
    std::optional<AckWait> awaitingGrant;
    std::deque<AckReply> ackReplies;
    std::deque<ResourceReply> resourceReplies;
    std::map<uint32_t, BroadcastRequest> broadcastRequests;
    std::vector<VdeTerAssignment> assignments;
    std::optional<VdeTerAssignment> uplink;
    std::map<uint32_t, VdeTerTransmitSession> transmitSessions;
    std::map<uint32_t, VdeTerReceiveSession> receiveSessions;
    uint16_t nextSegmentSequence = 0;
    uint64_t resourceArrivalSequence = 0;
    unsigned allocationDelay = 1;
    int uplinkLanes = 5;
    int firstAllocationLane = 1;
    int firstAscPosition = 3;
    int lastAscPosition = 14;
    std::array<std::set<int64_t>, 2> observedDataSlots;
    std::array<std::map<int64_t, unsigned>, 2> racTxCount;
    int64_t nextSearchSlot = 0;
    int64_t nextDownlinkSlot = 0;
    int64_t nextShoreShortSlot = 0;
    std::map<BoardKey, PartialBoard> partialBoards;
    std::map<BoardKey, Board> boards;
    std::optional<BoardKey> active;
    struct OverlappingShore
    {
        std::pair<uint32_t, uint8_t> shore;
        std::vector<std::pair<VdeTerBulletin, VdeTerBulletin>> coverage;
    };
    std::optional<OverlappingShore> overlap;
    std::vector<std::pair<BoardKey, VdeTerAssignment>> sharingAssignments;
    std::optional<Board> localBoard;
    std::vector<Ptr<const VdeTerMessage>> advertisedFragments;
    VdeTerLeg broadcastLeg = VdeTerLeg::LOWER;
    int broadcastIntervalFrames = 0;
    int broadcastFrameOffset = -1;
    int broadcastFrameSlot = 0;
    int fragmentIndex = 0;
    int64_t broadcastFrame = 0;
    bool protectBbsc = true;

    void transmitScripted(Packet *packet);
    void receiveFrame(Packet *packet);
    void start();
    void stop();
    void configureShore();
    void transmitBulletin();
    void processBulletin(const VdeTerMessage& message, VdeTerLeg leg, int64_t slot);
    void checkBoards();
    void scheduleBoardCheck();
    bool isApplicable(const Board& board) const;
    bool isShoreAsc(int64_t slot) const;
    void updateOverlap(int64_t frame);
    void observeSharedAllocation(const VdeTerResourceAllocation& grant, int64_t slot, bool incomingUpper, bool downlinkAnnouncement);
    const Board *getSelectedBoard() const;
    simtime_t toSimulationTime(int64_t utcSeconds) const;
    bool sendFrame(const Ptr<const VdeTerMessage>& message, uint8_t linkId, units::values::Hz frequency, const char *name);
    bool sendFrames(const std::vector<Ptr<const VdeTerMessage>>& messages, uint8_t linkId, units::values::Hz frequency, const char *name);
    void applicationRequest(VdeServiceRequest *message);
    void indicate(VdeServiceOperation operation, VdeServiceResult result, int socket, uint64_t id = 0);
    void closeService(bool notify);
    void processServiceFrame(const Ptr<const VdeTerMessage>& message, const Packet& packet, VdeTerMap map);
    void processShortData(const Ptr<const VdeTerShortData>& message, const Packet& packet, int64_t slot);
    void processAck(const VdeTerAcknowledgment& message, int64_t slot, VdeTerMap map);
    void processOverride(const VdeTerMacControl& message);
    void processShortAccess();
    void scheduleShortAccess();
    void updateMacOverride();
    void processShortRac(int64_t slot);
    Ptr<VdeTerShortData> makeShortData(const ShortRequest& request) const;
    void completeShortTransmission(std::deque<ShortRequest>::iterator it, int64_t slot, uint32_t responder, VdeTerSlotFunction responseFunction, VdeTerMap responseMap);
    void processShoreShort(int64_t slot);
    simtime_t shoreShortWake() const;
    int64_t selectRacReply(int64_t first, int64_t end, VdeTerMap map);
    void processAckReply(int64_t slot);
    void completeRacAttempt(ShortRequest& request, int64_t next);
    int getRacCandidateTier(int64_t slot, bool requireShortDataQuota, VdeTerMap map) const;
    int getRacInterval(VdeTerMap map) const;
    int getShortDataLimit(VdeTerMap map) const;
    bool hasRacAllowance(int64_t slot, VdeTerMap map) const;
    int64_t nextSlot() const;
    void observeTerArrival(const physicallayer::IReception& reception);
    bool canSearch(const ShortRequest& request) const;
    void processResourceRequest(const VdeTerResourceRequest& request, int64_t slot, simtime_t arrived);
    void processAllocation(const VdeTerResourceAllocation& grant, int64_t slot, VdeTerMap map);
    void processResourceReply(int64_t slot);
    std::optional<VdeTerAssignment> decodeAssignment(const VdeTerResourceAllocation& grant, int64_t slot, bool downlink) const;
    void observeAssignment(const VdeTerAssignment& assignment, int64_t frame);
    bool hasActiveReceiveSession() const;
    simtime_t downlinkAccessWake() const;
    void processDownlinkAccess(int64_t slot);
    bool processDownlinkGrant(const VdeTerResourceRequest *announcement, const VdeTerResourceAllocation& grant, int64_t slot);
    bool usesAutonomousAccess() const;
    bool usesDuplexAccess() const;
    bool canUseDataAccess() const;
    bool canUseDataAccess(VdeTerMap map) const;
    VdeTerMap dataMap() const;
    VdeTerMap ascMap() const;
    VdeTerMap racMap(uint32_t peer) const;
    VdeTerMap sessionDataMap(bool downlink) const;
    VdeTerMap sessionReplyMap(bool downlink) const;
    static int bandIndex(VdeTerMap map) { return map == VdeTerMap::DEFAULT_UPPER ? 1 : 0; }
    static units::values::Hz frequencyOf(VdeTerMap map);
    units::values::Hz dataFrequency() const;
    void updateDataAccess();
    bool isRacOpportunity(int64_t slot, VdeTerMap map) const;
    bool matchesReplyResource(int64_t slot, VdeTerSlotFunction function, VdeTerMap map) const;
    bool observesAssignment(int logicalChannel, int64_t frame, VdeTerMap map) const;
    std::optional<VdeTerAssignment> selectAutonomousAssignment(uint32_t peer, int64_t slot, bool broadcast);
    Ptr<VdeTerResourceAllocation> makeAutonomousGrant(const VdeTerAssignment& assignment) const;
    void processAutonomousRequest(const VdeTerResourceRequest& request, int64_t slot, simtime_t arrived);
    void processAutonomousGrantReply(int64_t slot);
    void processAutonomousBroadcast(const VdeTerResourceRequest& announcement, const VdeTerResourceAllocation& grant, int64_t slot);
    void observeBroadcastRequest(const VdeTerResourceRequest& request, int64_t slot);
    bool observeBroadcastGrant(const VdeTerResourceAllocation& grant, int64_t slot);
    void startTransmitSession(ShortRequest&& request, const VdeTerAssignment& assignment);
    void finishTransmitSession(uint32_t peer, VdeServiceResult result, bool notify);
    bool prepareDataFrame(VdeTerTransmitSession& session, int64_t frame);
    void sendDataPosition(VdeTerTransmitSession& session, VdeTerTransmitSession::Frame& frame);
    simtime_t sessionResponseEnd(int64_t frame, int lane) const;
    simtime_t transmitSessionWake(const VdeTerTransmitSession& session) const;
    void stepTransmitSession(VdeTerTransmitSession& session);
    void processSessionResponse(const VdeTerAcknowledgment *ack, const VdeTerResourceAllocation *renewal,
        int64_t slot, VdeTerMap map, uint8_t linkId);
    bool canChangeLinkId(const VdeTerTransmitSession& session) const;
    void fragmentRemainingSegment(VdeTerTransmitSession& session, uint8_t linkId);
    void holdUsedAssignment(const VdeTerAssignment& assignment, int64_t frame);
    void startReceiveSession(uint32_t peer, uint32_t originalSource, uint32_t originalDestination, int64_t frame);
    void processFragment(const VdeTerDataFragment& fragment, int64_t slot, VdeTerMap map, uint8_t linkId, double meanSnir);
    void tryDeliverSegment(VdeTerReceiveSession& session, int64_t replySlot);
    void queueRelay(const VdeTerSegmentData& segment, int64_t replySlot);
    void reportRelayOutcome(uint32_t source, uint32_t destination, VdeServiceResult result);
    void sendDataAcknowledgment(uint32_t peer, VdeTerReceiveSession& session, int64_t frame, VdeTerReceiveSession::Frame& received);
    void processDataSession();
    void scheduleDataSession();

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

  public:
    virtual ~VdeTerMac();
    bool protectsBbsc(simtime_t start, simtime_t end) const;
    bool protectsReply(simtime_t start, simtime_t end) const;
    const Board *getActiveBoard() const;
    bool permitsMobileTransmission() const;
    bool observesDataOccupancy(simtime_t start, simtime_t end) const;
    bool hasEquipmentCommitment(simtime_t start, simtime_t end) const;
    bool protectsSharedSatelliteUplink(simtime_t start, simtime_t end) const;
    const VdeTerAssignment *getUplinkAssignment(int64_t slot) const;
    bool observesUplinkAssignment(int logicalChannel, int64_t frame) const;
    bool permitsAssignedData(int64_t slot) const;
};

} // namespace inet::vdes::ter

#endif
