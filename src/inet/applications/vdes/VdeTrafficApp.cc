// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/base/ApplicationBase.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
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
            if (par("satellite").boolValue())
                socket.setServiceProtocol(sat::vdeSatProtocol);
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
        const auto size = par("payloadBytes").intValue();
        if (size < -1 || size > UINT16_MAX)
            throw cRuntimeError("VDE payloadBytes must be -1 or a 16-bit byte count");
        std::vector<uint8_t> payload;
        if (size < 0)
            payload.assign(text.begin(), text.end());
        else {
            payload.resize(size);
            if (!text.empty())
                for (size_t i = 0; i < payload.size(); i++)
                    payload[i] = text[i % text.size()];
        }
        const auto source = par("sourceId").intValue();
        if (source < 0 || static_cast<uint64_t>(source) > UINT32_MAX)
            throw cRuntimeError("VDE sourceId must fit the 32-bit wire identifier");
        const auto request = par("paging").boolValue() ? socket.page(destination, par("expiry")) :
            par("allocated").boolValue() ? socket.sendSegment(destination, payload, par("expiry"), source) :
            socket.sendShortData(destination, payload, mode, par("expiry"), source);
        EV_INFO << "Submitted VDE request " << request << " to " << destination << ", " << payload.size() << " bytes" << endl;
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

    virtual void satelliteShortDataReceived(const sat::VdeSatShortDelivery& data) override
    {
        EV_INFO << "Received VDE-SAT short data from " << data.getSourceId() << ", " << data.getPayloadArraySize() << " bytes" << endl;
    }

  public:
    virtual ~VdeTrafficApp() { cancelAndDelete(sendTimer); }
};

Define_Module(VdeTrafficApp);

} // namespace inet::vdes::ter
