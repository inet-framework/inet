// SPDX-License-Identifier: LGPL-3.0-or-later

#include <sstream>

#include "inet/applications/base/ApplicationBase.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/linklayer/vdes/asm/AsmSocket.h"

namespace inet::vdes::asm_ {

class AsmTrafficApp : public ApplicationBase, public AsmSocket::Callback
{
  private:
    AsmSocket socket;
    cMessage *transmit = nullptr;

  protected:
    virtual void initialize(int stage) override
    {
        ApplicationBase::initialize(stage);
        if (stage == INITSTAGE_LOCAL) {
            socket.setOutputGate(gate("socketOut"));
            socket.setCallback(this);
            transmit = new cMessage("ASM broadcast");
        }
    }

    virtual void handleMessageWhenUp(cMessage *message) override
    {
        if (message == transmit) {
            const std::string payload = par("applicationData").stdstringValue();
            const std::vector<uint8_t> bytes(payload.begin(), payload.end());
            const auto identifier = par("applicationId").intValue();
            const auto priority = par("priority").intValue();
            const auto id = par("scheduled").boolValue() ?
                socket.scheduledBroadcast(identifier, bytes, priority, SIMTIME_ZERO, par("coded").boolValue()) :
                socket.broadcast(identifier, bytes, priority, SIMTIME_ZERO, 2, 8, par("requireDesignatedAccess").boolValue());
            EV_INFO << "Submitted ASM request " << id << endl;
        }
        else
            socket.processMessage(message);
    }

    virtual void handleStartOperation(LifecycleOperation *) override
    {
        socket.bind();
    }

    virtual void handleStopOperation(LifecycleOperation *) override
    {
        cancelEvent(transmit);
        socket.destroy();
    }

    virtual void handleCrashOperation(LifecycleOperation *operation) override
    {
        handleStopOperation(operation);
    }

    virtual void socketBound(AsmServiceResult result) override
    {
        const simtime_t sendTime = par("sendTime");
        if (result == ASM_SUCCESS && sendTime >= simTime())
            scheduleAt(sendTime, transmit);
    }

    virtual void socketClosed() override {}

    virtual void broadcastCompleted(uint64_t requestId, AsmServiceResult result) override
    {
        EV_INFO << "ASM request " << requestId << " completed with result " << result << endl;
    }

    virtual void broadcastReceived(const Packet& packet) override
    {
        const auto payload = packet.peekData();
        if (const auto broadcast = dynamicPtrCast<const AsmBroadcastMessage>(payload))
            logBroadcast(packet.getName(), *broadcast);
        else if (const auto scheduled = dynamicPtrCast<const AsmScheduledBroadcastData>(payload))
            logBroadcast(packet.getName(), *scheduled);
        else
            EV_INFO << "Received ASM " << packet.getName() << endl;
    }

    template<typename Message>
    void logBroadcast(const char *name, const Message& message) const
    {
        std::ostringstream data;
        data << std::hex;
        for (size_t i = 0; i < message.getPayloadBitsArraySize(); i += 4) {
            unsigned nibble = 0;
            for (size_t j = 0; j < 4; j++)
                nibble = (nibble << 1) | (i + j < message.getPayloadBitsArraySize() && message.getPayloadBits(i + j));
            data << nibble;
        }
        EV_INFO << "Received " << name << " from " << message.getSourceId() << ", application "
                << message.getApplicationId() << ", data " << data.str() << endl;
    }

  public:
    virtual ~AsmTrafficApp() { cancelAndDelete(transmit); }
};

Define_Module(AsmTrafficApp);

} // namespace inet::vdes::asm_
