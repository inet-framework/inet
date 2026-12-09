// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATMAC_H
#define __INET_VDESATMAC_H

#include <deque>
#include <map>
#include <tuple>

#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/sat/VdeSatBulletin.h"
#include "inet/linklayer/vdes/sat/VdeSatDataSession.h"
#include "inet/linklayer/vdes/ter/VdeServiceRequest_m.h"

namespace inet::vdes {
class VdesTransmissionCoordinator;
}

namespace inet::physicallayer {
class IRadio;
}

namespace inet::vdes::sat {

class INET_API VdeSatMac : public OperationalBase, public cListener
{
  public:
    using BoardKey = std::tuple<uint8_t, uint8_t, uint8_t, uint16_t>;

    struct Board
    {
        VdeSatBulletin value;
        VdeSatSlotMap slotMap;
        simtime_t start;
        simtime_t expiry;
        std::optional<VdeSatSlotMap> sharedMap;
    };

  private:
    struct AdvertisedBoard
    {
        Board board;
        VdeSatBulletin::Fragments fragments;
        simtime_t advertiseAt;
        bool transmitted = false;
    };

    struct PartialBoard
    {
        int64_t window;
        int nextIndex;
        VdeSatBulletin::Fragments fragments;
    };

    struct ShortRequest
    {
        uint64_t id;
        int socket;
        uint32_t destination;
        ter::VdeDeliveryMode mode;
        simtime_t expiry;
        Ptr<const VdeSatMessage> message;
    };

    struct ResponseWait
    {
        uint8_t expectedType;
        int64_t firstSubframe;
        int64_t lastSubframe;
        simtime_t deadline;
    };

    struct RacJob
    {
        Ptr<const VdeSatMessage> message;
        int64_t lastSubframe;
        simtime_t expiry;
        bool application;
        unsigned attempts = 0;
        int64_t retryAt = 0;
        std::optional<int64_t> selected;
        bool segment = false;
    };

    struct AscJob
    {
        Ptr<const VdeSatMessage> message;
        int64_t firstSubframe;
        int64_t lastSubframe;
        simtime_t expiry;
        int priority;
        bool application;
    };

    struct ConfiguredControl
    {
        Ptr<const VdeSatMacControl> value;
        simtime_t due;
        bool sent = false;
    };

    bool satellite = false;
    bool enableBulletin = true;
    bool enableSharing = false;
    bool preferSharedUplink = false;
    bool preferSharedDownlink = false;
    int64_t epochSeconds = 0;
    VdesSlotClock clock;
    physicallayer::IRadio *receiver = nullptr;
    physicallayer::IRadio *sharedReceiver = nullptr;
    VdesTransmissionCoordinator *coordinator = nullptr;
    uint32_t stationId = 0;
    cMessage *bulletinTimer = nullptr;
    cMessage *boardTimer = nullptr;
    cMessage *serviceTimer = nullptr;
    simtime_t rxBusyUntil;
    simtime_t txBusyUntil;
    double detectionWatts = 0;
    std::vector<AdvertisedBoard> advertisements;
    std::optional<size_t> advertised;
    std::optional<PartialBoard> partial;
    std::map<BoardKey, Board> boards;
    std::map<BoardKey, Ptr<const VdeSatMacControl>> settings;
    Ptr<const VdeSatMacControl> defaults;
    int64_t broadcastSlot = 0;
    int fragmentIndex = 0;
    int socketId = -1;
    std::deque<ShortRequest> shortQueue;
    std::optional<ShortRequest> shortActive;
    std::optional<ResponseWait> response;
    std::optional<BoardKey> serviceBoard;
    std::optional<ter::VdeServiceResult> completion;
    bool rfCompleted = true;
    int pagesSent = 0;
    int64_t nextAscSlot = 0;
    std::deque<RacJob> racQueue;
    std::deque<AscJob> ascQueue;
    std::vector<ConfiguredControl> configuredControls;
    std::deque<simtime_t> racHistory;
    std::optional<VdeSatPendingUplink> pendingUplink;
    std::map<VdeSatDataSession::Key, VdeSatDataSession> dataSessions;
    std::map<VdeSatDataSession::Key, simtime_t> heldSessionIds;
    uint16_t nextSegmentSequence = 0;
    uint8_t nextSessionId = 0;

    void start();
    void stop();
    void configureSatellite();
    void scheduleBulletin(int64_t first);
    void transmitBulletin();
    void receivePacket(Packet *packet);
    void processBulletin(const Ptr<const VdeSatMessage>& message, const VdeSatOpportunity& opportunity, int64_t slot);
    void updateBoard();
    void scheduleBoardCheck();
    simtime_t utcTime(int64_t secondsSince2000) const;
    bool transmitFrame(const Ptr<const VdeSatMessage>& message, uint8_t linkId, const char *name, bool shared = false);
    void setSatelliteReceivers(bool listening);
    void configureAccessControl();
    void handleApplication(ter::VdeServiceRequest *message);
    void indicate(ter::VdeServiceOperation operation, ter::VdeServiceResult result, int socket, uint64_t id = 0);
    void deliverShort(uint32_t source, uint32_t destination, uint8_t satelliteId, const std::vector<uint8_t>& payload);
    void resetService();
    void runService();
    void serviceChanged();
    void startShortRequest();
    void finishShortRequest(ter::VdeServiceResult result);
    void beginResponse(uint8_t type, VdeSatSlotFunction function, int64_t first, int64_t last);
    bool matchesResponse(uint8_t type, int64_t subframe) const;
    void afterShortTransmission(uint8_t type, int64_t subframe);
    void processServiceMessage(const Ptr<const VdeSatMessage>& message, const VdeSatOpportunity& opportunity);
    void queueShortAck(uint8_t type, uint32_t ship, int64_t subframe);
    void schedulePage();
    simtime_t processRac();
    simtime_t processAsc();
    bool racAllowed(uint8_t type) const;
    simtime_t racQuotaTime() const;
    int64_t firstSlotAtOrAfter(simtime_t time) const;
    std::optional<VdeSatOpportunity> nextAsc(int64_t first) const;
    simtime_t deadline(VdeSatSlotFunction function, int64_t subframe) const;
    void submitSegment(const ter::VdeServiceRequest& message, int socket);
    void interruptData(bool notify, int socket = -1);
    void queueUplinkRequest();
    void finishPendingUplink(ter::VdeServiceResult result);
    void finishData(VdeSatDataSession& session, ter::VdeServiceResult result);
    bool handleDataControl(const Ptr<const VdeSatMessage>& message, const VdeSatOpportunity& opportunity, int64_t slot);
    void handleDataBurst(const Packet& packet, const VdeSatOpportunity& opportunity, int64_t slot);
    void dataControlSent(const VdeSatMessage& message, int64_t subframe);
    simtime_t processData();
    simtime_t dataWake() const;
    std::optional<uint8_t> allocateSessionId(uint32_t ship, bool downlink);
    bool hasAssociation(uint32_t ship) const;
    bool queueAllocation(VdeSatDataSession& session, int64_t subframe);
    void queueDataPage(VdeSatDataSession& session, int64_t first);
    void installDataRow(VdeSatDataSession& session, const VdeSatOpportunity& opportunity, uint8_t mode, bool advertised);
    void queueUplinkAck(VdeSatDataSession& session, int64_t subframe);
    void applyUplinkAck(VdeSatDataSession& session, const VdeSatUplinkAck& ack, int64_t subframe);
    void applyDownlinkAck(VdeSatDataSession& session, const VdeSatDownlinkAck& ack, int64_t subframe);
    void transmitDataPosition(VdeSatDataSession& session, VdeSatDataSession::Row& row, int64_t subframe);
    void receiveFragment(VdeSatDataSession& session, VdeSatDataSession::Row& row, size_t position, const VdeSatFragment& fragment);
    void deliverSegment(VdeSatDataSession& session);
    bool isDataChannelFree(uint32_t ship, const VdeSatOpportunity& opportunity, bool downlink) const;
    static bool isDownlinkMode(int mode) { return mode == 25 || mode == 28; }
    static bool isSharedChannel(int channel) { return channel >= 24; }
    static int baseChannel(int channel) { return channel % 24; }
    const VdeSatSlotMap *mapForBand(bool shared) const;
    std::optional<VdeSatOpportunity> dataResource(int64_t subframe, int logicalChannel) const;
    int64_t downlinkAckSlot(const VdeSatDataSession::Row& row) const;
    simtime_t downstreamDeadline(const VdeSatDataSession::Row& row) const;
    simtime_t retirementDeadline(const VdeSatDataSession& session) const;

  protected:
    using cListener::finish;
    using cListener::receiveSignal;

    virtual bool isInitializeStage(int stage) const override;
    virtual bool isModuleStartStage(int stage) const override;
    virtual bool isModuleStopStage(int stage) const override;
    virtual void initialize(int stage) override;
    virtual void handleStartOperation(LifecycleOperation *) override;
    virtual void handleStopOperation(LifecycleOperation *) override;
    virtual void handleCrashOperation(LifecycleOperation *) override;
    virtual void handleMessageWhenUp(cMessage *message) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;

  public:
    virtual ~VdeSatMac();
    static simtime_t downlinkLead();
    static simtime_t maximumArrivalDelay();
    const Board *getActiveBoard() const;
    const VdeSatSlotMap& getSlotMap() const;
    const VdeSatMacControl& getAccessSettings() const;
    bool protectsBulletin(simtime_t start, simtime_t end) const;
};

} // namespace inet::vdes::sat

#endif
