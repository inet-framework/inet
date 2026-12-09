// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATMAC_H
#define __INET_VDESATMAC_H

#include <map>
#include <tuple>

#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/sat/VdeSatBulletin.h"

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

    bool satellite = false;
    bool enableBulletin = true;
    int64_t epochSeconds = 0;
    VdesSlotClock clock;
    physicallayer::IRadio *receiver = nullptr;
    cMessage *bulletinTimer = nullptr;
    cMessage *boardTimer = nullptr;
    simtime_t rxBusyUntil;
    simtime_t txBusyUntil;
    double detectionWatts = 0;
    std::vector<AdvertisedBoard> advertisements;
    std::optional<size_t> advertised;
    std::optional<PartialBoard> partial;
    std::map<BoardKey, Board> boards;
    std::map<BoardKey, Ptr<const VdeSatMacControl>> settings;
    Ptr<const VdeSatMacControl> defaults;
    std::optional<BoardKey> active;
    int64_t broadcastSlot = 0;
    int fragmentIndex = 0;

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
    bool transmitFrame(const Ptr<const VdeSatMessage>& message, uint8_t linkId, const char *name);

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
