// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/janus/JanusApplication.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/janus/JanusHeaderSerializer.h"

namespace inet::janus {

Define_Module(JanusApplication);

simsignal_t JanusApplication::baselineReceivedSignal = registerSignal("baselineReceived");

JanusApplication::~JanusApplication()
{
    cancelAndDelete(sendTimer);
}

void JanusApplication::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        consumer.reference(gate("out"), true);
        const auto classUserId = par("classUserId").intValue();
        const auto applicationType = par("applicationType").intValue();
        const auto applicationData = par("applicationData").intValue();
        if (classUserId < 0 || classUserId > 255 || applicationType < 0 || applicationType > 63 ||
            applicationData < 0 || uint64_t(applicationData) >= (1ULL << 34))
            throw cRuntimeError("JANUS application parameters do not fit their baseline fields");
        auto header = makeShared<JanusHeader>();
        header->setClassUserId(classUserId);
        header->setApplicationType(applicationType);
        header->setApplicationData(applicationData);
        header->setMobilityFlag(par("mobilityFlag").boolValue());
        header->setCrc(computeJanusCrc(*header));
        header->markImmutable();
        baselineHeader = header;

        sendInterval = par("sendInterval");
        if (sendInterval <= SIMTIME_ZERO)
            throw cRuntimeError("JANUS sendInterval must be positive");
        sendTimer = new cMessage("Generate JANUS baseline message");
    }
    else if (stage == INITSTAGE_APPLICATION_LAYER) {
        simtime_t startTime = par("startTime");
        if (startTime < SIMTIME_ZERO)
            throw cRuntimeError("JANUS startTime must be nonnegative");
        scheduleAt(startTime, sendTimer);
    }
}

void JanusApplication::handleMessage(cMessage *message)
{
    if (message == sendTimer) {
        auto packet = std::make_unique<Packet>("JANUS baseline", baselineHeader);
        packet->addTag<PacketProtocolTag>()->setProtocol(&janusProtocol);
        if (!consumer.canPushPacket(packet.get()))
            throw cRuntimeError("JANUS application requires an accepting packet queue");
        consumer.pushPacket(packet.release());
        scheduleAfter(sendInterval, sendTimer);
    }
    else {
        auto packet = check_and_cast<Packet *>(message);
        emit(baselineReceivedSignal, packet);
        delete packet;
    }
}

queueing::IPassivePacketSink *JanusApplication::getConsumer(const cGate *gate)
{
    return gate == this->gate("out") ? consumer.getNullable() : nullptr;
}

void JanusApplication::handleCanPushPacketChanged(const cGate *)
{
}

void JanusApplication::handlePushPacketProcessed(Packet *, const cGate *, bool)
{
}

} // namespace inet::janus
