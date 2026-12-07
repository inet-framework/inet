// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSMAC_H
#define __INET_JANUSMAC_H

#include <optional>
#include <vector>

#include "inet/common/SimpleModule.h"
#include "inet/common/Simsignals_m.h"
#include "inet/linklayer/janus/JanusHeader_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/queueing/common/PassivePacketSourceRef.h"
#include "inet/queueing/contract/IActivePacketSink.h"

namespace inet::janus {

class INET_API JanusMac : public SimpleModule, public queueing::IActivePacketSink, public cListener
{
  protected:
    enum Phase { IDLE, INITIAL_OBSERVATION, WAITING_FOR_IDLE, CONTENTION, TRANSMITTING };
    struct OccupiedInterval {
        simtime_t begin;
        simtime_t end;
    };

    queueing::PassivePacketSourceRef provider;
    physicallayer::IRadio *radio = nullptr;
    cMessage *observationTimer = nullptr;
    Packet *pendingPacket = nullptr;
    Phase phase = IDLE;
    int observedWindows = 0;
    int contentionCount = 1;
    bool slotBusy = false;
    std::optional<simtime_t> lastBusyEnd;
    std::vector<OccupiedInterval> occupiedIntervals;
    simtime_t windowDuration;
    simtime_t baselineDuration;
    double busyThreshold = 0;

    static simsignal_t channelPowerSignal;
    static simsignal_t energyBusySignal;
    static simsignal_t accessBusySignal;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details) override;

    void acquirePacket();
    void completeObservation();
    void enterContention();
    void transmitPendingPacket();
    void handleReceivedPacket(Packet *packet);
    void discardPacket(Packet *packet, PacketDropReason reason);
    bool overlapsOccupancy(simtime_t begin, simtime_t end) const;
    bool canTransmit() const;
    void removeExpiredOccupancy();
    void recordOccupancy(const Packet& packet, const JanusHeader& header);

  public:
    virtual ~JanusMac();
    virtual queueing::IPassivePacketSource *getProvider(const cGate *gate) override;
    virtual void handleCanPullPacketChanged(const cGate *gate) override;
    virtual void handlePullPacketProcessed(Packet *packet, const cGate *gate, bool successful) override;
};

} // namespace inet::janus

#endif
