// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/base/ApplicationBase.h"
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
            if (par("scheduled").boolValue())
                socket.scheduledBroadcast(par("applicationId").intValue(), bytes,
                    par("priority").intValue(), SIMTIME_ZERO, par("coded").boolValue());
            else
                socket.broadcast(par("applicationId").intValue(), bytes, par("priority").intValue(),
                    SIMTIME_ZERO, 2, 8, par("requireDesignatedAccess").boolValue());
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
        EV_INFO << "Received ASM broadcast " << packet.getName() << endl;
    }

  public:
    virtual ~AsmTrafficApp() { cancelAndDelete(transmit); }
};

Define_Module(AsmTrafficApp);

} // namespace inet::vdes::asm_
