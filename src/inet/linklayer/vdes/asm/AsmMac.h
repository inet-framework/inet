// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMMAC_H
#define __INET_ASMMAC_H

#include <array>
#include <deque>
#include <map>
#include <optional>
#include <set>

#include "inet/common/lifecycle/OperationalBase.h"
#include "inet/common/packet/Packet.h"
#include "inet/linklayer/vdes/VdesSlotClock.h"
#include "inet/linklayer/vdes/asm/AsmServiceRequest_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"

namespace inet::vdes {
class VdesTransmissionCoordinator;
}

namespace inet::vdes::asm_ {

class INET_API AsmMac : public OperationalBase, public cListener
{
  private:
    struct Submission
    {
        int socketId;
        uint64_t id;
        uint8_t priority;
        simtime_t expiry;
        Ptr<const BytesChunk> frame;
    };

    static constexpr int WINDOW_SLOTS = VdesSlotClock::SLOTS_PER_MINUTE;
    static constexpr int SELECTION_SLOTS = 235;
    static constexpr int MIN_CANDIDATES = 8;
    static constexpr int MAX_ORDINARY_SLOTS = 50;

    VdesSlotClock clock;
    cMessage *scheduler = nullptr;
    VdesTransmissionCoordinator *coordinator = nullptr;
    const physicallayer::IRadio *transmitter = nullptr;
    std::array<const physicallayer::IRadio *, 2> receivers{};
    std::array<bool, 2> channelEnabled{};
    std::array<std::set<int64_t>, 2> observedSlots;
    std::array<std::map<uint32_t, int64_t>, 2> observedPeers;
    std::array<std::deque<int64_t>, 2> transmittedSlots;
    std::deque<Submission> queue;
    std::optional<Submission> transmitting;
    int socketId = -1;
    uint32_t sourceId = 0;
    uint8_t nextSessionId = 0;
    int lastSentChannel = 1;
    int attemptChannel = 0;
    int occupiedChannel = -1;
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
    void receiveFrame(Packet *packet);
    void indicate(int socket, AsmServiceOperation operation, AsmServiceResult result, uint64_t requestId = 0);
    void interruptSocket(int socket, bool notify);
    void scheduleNext(simtime_t earliest);
    void handleAccessTimer();
    void startInterval(uint64_t requestId, int64_t first, int channel);
    void replenish(int64_t first);
    int getCandidateTier(int64_t slot) const;
    void resetAttempt();
    bool transmit(std::deque<Submission>::iterator request, int64_t slot);
    void completeTransmission();
    void applyQuietTime(int channel, simtime_t end);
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

    virtual double drawAccessProbability();
    virtual bool isCandidateFree(int channel, int64_t slot) const;

  public:
    virtual ~AsmMac();
};

} // namespace inet::vdes::asm_

#endif
