// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_JANUSAPPLICATION_H
#define __INET_JANUSAPPLICATION_H

#include "inet/common/SimpleModule.h"
#include "inet/linklayer/janus/JanusHeader_m.h"
#include "inet/queueing/common/PassivePacketSinkRef.h"
#include "inet/queueing/contract/IActivePacketSource.h"

namespace inet::janus {

class INET_API JanusApplication : public SimpleModule, public queueing::IActivePacketSource
{
  protected:
    queueing::PassivePacketSinkRef consumer;
    cMessage *sendTimer = nullptr;
    Ptr<const JanusHeader> baselineHeader;
    simtime_t sendInterval;
    static simsignal_t baselineReceivedSignal;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;

  public:
    virtual ~JanusApplication();
    virtual queueing::IPassivePacketSink *getConsumer(const cGate *gate) override;
    virtual void handleCanPushPacketChanged(const cGate *gate) override;
    virtual void handlePushPacketProcessed(Packet *packet, const cGate *gate, bool successful) override;
};

} // namespace inet::janus

#endif
