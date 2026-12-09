// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/base/ApplicationBase.h"
#include "inet/linklayer/vdes/ter/VdeSocket.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"

namespace inet::vdes::ter {

class VdeTrafficApp : public ApplicationBase, public VdeSocket::Callback
{
  private:
    VdeSocket socket;
    cMessage *sendTimer = nullptr;

  protected:
    virtual void initialize(int stage) override
    {
        ApplicationBase::initialize(stage);
        if (stage == INITSTAGE_LOCAL) {
            socket.setOutputGate(gate("socketOut"));
            socket.setCallback(this);
            sendTimer = new cMessage("Send VDE data");
        }
    }

    virtual void handleMessageWhenUp(cMessage *message) override
    {
        if (message != sendTimer) {
            socket.processMessage(message);
            return;
        }
        const auto text = par("payload").stdstringValue();
        const auto destination = par("destinationId").intValue();
        if (destination < 0 || static_cast<uint64_t>(destination) > UINT32_MAX)
            throw cRuntimeError("VDE destinationId must fit the 32-bit wire identifier");
        const auto mode = par("acknowledgment").boolValue() ? VDE_SHORT_ACKNOWLEDGED : VDE_SHORT_UNACKNOWLEDGED;
        const std::vector<uint8_t> payload(text.begin(), text.end());
        const auto request = par("allocated").boolValue() ?
            socket.sendSegment(destination, payload, par("expiry")) : socket.sendShortData(destination, payload, mode, par("expiry"));
        EV_INFO << "Submitted VDE request " << request << endl;
    }

    virtual void handleStartOperation(LifecycleOperation *) override { socket.bind(); }

    virtual void handleStopOperation(LifecycleOperation *) override
    {
        cancelEvent(sendTimer);
        socket.destroy();
    }

    virtual void handleCrashOperation(LifecycleOperation *operation) override { handleStopOperation(operation); }

    virtual void socketBound(VdeServiceResult result) override
    {
        if (result != VDE_SUCCESS)
            throw cRuntimeError("Could not bind VDE application");
        const simtime_t sendTime = par("sendTime");
        if (sendTime >= simTime())
            scheduleAt(sendTime, sendTimer);
    }

    virtual void socketClosed() override {}
    virtual void sendCompleted(uint64_t id, VdeServiceResult result) override
    {
        EV_INFO << "VDE request " << id << " completed with result " << result << endl;
    }

    virtual void shortDataReceived(const VdeTerShortData& data) override
    {
        EV_INFO << "Received VDE short data from " << data.getSourceId() << ", " << data.getPayloadArraySize() << " bytes" << endl;
    }

    virtual void segmentReceived(const VdeTerSegmentData& data) override
    {
        EV_INFO << "Received VDE segment from " << data.getSourceId() << ", " << data.getPayloadArraySize() << " bytes" << endl;
    }

  public:
    virtual ~VdeTrafficApp() { cancelAndDelete(sendTimer); }
};

Define_Module(VdeTrafficApp);

} // namespace inet::vdes::ter
