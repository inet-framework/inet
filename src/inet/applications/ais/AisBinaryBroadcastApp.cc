// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/ais/AisBinaryBroadcastApp.h"

#include <iomanip>
#include <sstream>

namespace inet::ais {

Define_Module(AisBinaryBroadcastApp);

AisBinaryBroadcastApp::~AisBinaryBroadcastApp()
{
    cancelAndDelete(sendTimer);
}

void AisBinaryBroadcastApp::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        socket.setOutputGate(gate("socketOut"));
        socket.setCallback(this);
        sendTimer = new cMessage("Send Message 8");
    }
}

void AisBinaryBroadcastApp::handleMessageWhenUp(cMessage *message)
{
    if (message == sendTimer) {
        const std::string data = par("applicationData").stdstringValue();
        const auto id = socket.broadcast(0, 1, std::vector<uint8_t>(data.begin(), data.end()));
        EV_INFO << "Submitted Message 8 request " << id << "\n";
    }
    else
        socket.processMessage(message);
}

void AisBinaryBroadcastApp::handleStartOperation(LifecycleOperation *operation)
{
    socket.bind();
}

void AisBinaryBroadcastApp::handleStopOperation(LifecycleOperation *operation)
{
    cancelEvent(sendTimer);
    socket.destroy();
}

void AisBinaryBroadcastApp::handleCrashOperation(LifecycleOperation *operation)
{
    handleStopOperation(operation);
}

void AisBinaryBroadcastApp::socketBound(AisServiceResult result)
{
    if (result != AIS_SUCCESS)
        throw cRuntimeError("Could not bind the Message 8 example application");
    const simtime_t sendTime = par("sendTime");
    if (sendTime >= simTime())
        scheduleAt(sendTime, sendTimer);
}

void AisBinaryBroadcastApp::broadcastCompleted(uint64_t requestId, AisServiceResult result)
{
    EV_INFO << "Message 8 request " << requestId << " result " << int(result) << "\n";
}

void AisBinaryBroadcastApp::broadcastReceived(const AisBinaryBroadcast& message, int frequency)
{
    std::ostringstream data;
    data << std::hex << std::setfill('0');
    for (size_t i = 0; i < message.getApplicationDataArraySize(); ++i)
        data << std::setw(2) << unsigned(message.getApplicationData(i));
    EV_INFO << "Received Message 8 from " << message.getMmsi() << " on " << frequency
            << " Hz, DAC " << message.getDac() << ", FI " << message.getFi() << ", data " << data.str() << "\n";
}

} // namespace inet::ais
