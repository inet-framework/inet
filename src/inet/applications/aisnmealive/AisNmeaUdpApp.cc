#include "inet/applications/aisnmealive/AisNmeaUdpApp.h"

#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/common/scheduler/RealTimeScheduler.h"
#include "inet/networklayer/contract/ipv4/Ipv4Address.h"

namespace inet {

Define_Module(AisNmeaUdpApp);

AisNmeaUdpApp::~AisNmeaUdpApp()
{
    if (recorderId >= 0) {
        auto recorder = getSimulation()->getModule(recorderId);
        if (recorder)
            recorder->unsubscribe(sentenceSignal, this);
    }
    cancelAndDelete(timer);
}

void AisNmeaUdpApp::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        auto localPort = par("localPort").intValue();
        auto remotePort = par("destinationPort").intValue();
        if (localPort < 1 || localPort > 65535 || remotePort < 1 || remotePort > 65535)
            throw cRuntimeError("UDP ports must be between 1 and 65535");
        if (!dynamic_cast<RealTimeScheduler *>(getSimulation()->getScheduler()) || SimTime::getScaleExp() > -9)
            throw cRuntimeError("AisNmeaUdpApp requires RealTimeScheduler and nanosecond or finer resolution");
        destinationPort = remotePort;
        stopTime = par("stopTime");
        if (stopTime <= SIMTIME_ZERO)
            throw cRuntimeError("stopTime must be positive");
        const char *limit = getEnvir()->getConfig()->getConfigValue("sim-time-limit");
        if (limit && *limit && stopTime >= SimTime::parse(limit))
            throw cRuntimeError("stopTime must precede sim-time-limit");
        socket.setOutputGate(gate("socketOut"));
        socket.setCallback(this);
        timer = new cMessage("start NMEA UDP");
        timer->setSchedulingPriority(-100);
        scheduleAt(SIMTIME_ZERO, timer);
    }
    else if (stage == INITSTAGE_LAST) {
        auto recorder = getModuleByPath(par("recorderModule").stringValue());
        if (!recorder)
            throw cRuntimeError("Recorder module not found");
        sentenceSignal = registerSignal("sentenceEncoded");
        recorder->subscribe(sentenceSignal, this);
        recorderId = recorder->getId();
    }
}

void AisNmeaUdpApp::handleMessage(cMessage *message)
{
    if (message == timer) {
        if (simTime() == SIMTIME_ZERO) {
            socket.bind(Ipv4Address::LOOPBACK_ADDRESS, par("localPort").intValue());
            scheduleAt(stopTime, timer);
        }
        else
            socket.close();
    }
    else
        socket.processMessage(message);
}

void AisNmeaUdpApp::receiveSignal(cComponent *, simsignal_t, const char *value, cObject *)
{
    Enter_Method_Silent();
    if (simTime() >= stopTime)
        return;
    std::string sentence(value);
    auto packet = new Packet("NMEA sentence");
    packet->insertAtBack(makeShared<BytesChunk>(std::vector<uint8_t>(sentence.begin(), sentence.end())));
    socket.sendTo(packet, Ipv4Address::LOOPBACK_ADDRESS, destinationPort);
}

void AisNmeaUdpApp::socketDataArrived(UdpSocket *, Packet *packet)
{
    delete packet;
}

void AisNmeaUdpApp::socketErrorArrived(UdpSocket *, Indication *indication)
{
    delete indication;
}

} // namespace inet
