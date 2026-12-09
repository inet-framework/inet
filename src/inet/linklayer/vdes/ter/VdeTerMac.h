// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERMAC_H
#define __INET_VDETERMAC_H

#include <map>
#include <tuple>

#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/VdesSlotClock.h"
#include "inet/linklayer/vdes/ter/VdeTerBulletin.h"
#include "inet/linklayer/vdes/ter/VdeTerMessage_m.h"
#include "inet/linklayer/vdes/ter/VdeTerSlotMap.h"

namespace inet::ais {
class AisReporting;
}

namespace inet::vdes {
class VdesTransmissionCoordinator;
}

namespace inet::vdes::ter {

class INET_API VdeTerMac : public OperationalBase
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

    Role role = Role::FIXTURE;
    const ais::AisReporting *reporting = nullptr;
    VdesTransmissionCoordinator *coordinator = nullptr;
    VdesSlotClock clock;
    int64_t epochSeconds = 0;
    simtime_t arrivalMargin;
    cMessage *transmission = nullptr;
    cMessage *boardCheck = nullptr;
    std::map<BoardKey, PartialBoard> partialBoards;
    std::map<BoardKey, Board> boards;
    std::optional<BoardKey> active;
    std::optional<Board> localBoard;
    std::vector<Ptr<const VdeTerMessage>> advertisedFragments;
    VdeTerLeg broadcastLeg = VdeTerLeg::LOWER;
    int broadcastIntervalFrames = 0;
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
    simtime_t toSimulationTime(int64_t utcSeconds) const;

  protected:
    virtual void initialize(int stage) override;
    virtual bool isInitializeStage(int stage) const override;
    virtual bool isModuleStartStage(int stage) const override;
    virtual bool isModuleStopStage(int stage) const override;
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;
    virtual void handleMessageWhenUp(cMessage *message) override;

  public:
    virtual ~VdeTerMac();
    bool protectsBbsc(simtime_t start, simtime_t end) const;
    const Board *getActiveBoard() const;
    bool permitsMobileTransmission() const;
};

} // namespace inet::vdes::ter

#endif
