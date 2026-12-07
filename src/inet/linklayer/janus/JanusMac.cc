// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/janus/JanusMac.h"

#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/Simsignals.h"
#include "inet/linklayer/janus/JanusAccess.h"
#include "inet/linklayer/janus/JanusHeaderSerializer.h"
#include "inet/linklayer/janus/JanusIntervals.h"
#include "inet/linklayer/janus/JanusEmergencyReq_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/janus/JanusChannelObservation.h"
#include "inet/physicallayer/wireless/janus/JanusPhyProfile.h"

namespace inet::janus {

using namespace physicallayer;
using namespace units::values;

Define_Module(JanusMac);

simsignal_t JanusMac::channelPowerSignal = registerSignal("channelPower");
simsignal_t JanusMac::energyBusySignal = registerSignal("energyBusy");
simsignal_t JanusMac::accessBusySignal = registerSignal("accessBusy");

JanusMac::~JanusMac()
{
    unsubscribeAll();
    cancelAndDelete(observationTimer);
    delete pendingPacket;
}

void JanusMac::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        provider.reference(gate("packetIn"), true);
        auto module = getModuleFromPar<cModule>(par("radioModule"), this);
        radio = check_and_cast<IRadio *>(module);
        Hz bandwidth(module->par("bandwidth"));
        double backgroundPower = par("backgroundPower");
        if (!std::isfinite(backgroundPower) || backgroundPower <= 0)
            throw cRuntimeError("JANUS backgroundPower must be finite and positive");
        busyThreshold = backgroundPower * std::pow(10, 0.3);
        windowDuration = janusChipDuration(bandwidth, observationChips);
        baselineDuration = janusChipDuration(bandwidth, baselineChips);
        if (windowDuration <= SIMTIME_ZERO || 11 * windowDuration != baselineDuration)
            throw cRuntimeError("Simulation time resolution cannot represent the JANUS slot as 11 observation windows");
        observationTimer = new cMessage("JANUS channel observation");
        // Give same-time receive completion and its gate delivery priority.
        observationTimer->setSchedulingPriority(1);
        module->subscribe(transmissionEndedSignal, this);
    }
}

void JanusMac::handleMessage(cMessage *message)
{
    if (message == observationTimer)
        completeObservation();
    else
        handleReceivedPacket(check_and_cast<Packet *>(message));
}

queueing::IPassivePacketSource *JanusMac::getProvider(const cGate *gate)
{
    return gate == this->gate("packetIn") ? provider.getNullable() : nullptr;
}

void JanusMac::handleCanPullPacketChanged(const cGate *gate)
{
    Enter_Method("handleCanPullPacketChanged");
    if (gate == this->gate("packetIn"))
        acquirePacket();
}

void JanusMac::handlePullPacketProcessed(Packet *, const cGate *, bool)
{
    throw cRuntimeError("JANUS needs whole-packet pulling");
}

void JanusMac::acquirePacket()
{
    if (phase != IDLE || !provider.canPullSomePacket())
        return;
    phase = INITIAL_OBSERVATION;
    pendingPacket = provider.pullPacket();
    take(pendingPacket);
    if (pendingPacket->findTag<JanusEmergencyReq>() != nullptr) {
        transmitPendingPacket();
        return;
    }
    removeExpiredOccupancy();
    observedWindows = 0;
    contentionCount = 1;
    lastBusyEnd.reset();
    scheduleAfter(windowDuration, observationTimer);
}

void JanusMac::completeObservation()
{
    ASSERT(phase == INITIAL_OBSERVATION || phase == WAITING_FOR_IDLE || phase == CONTENTION);
    simtime_t end = simTime();
    simtime_t start = end - windowDuration;
    W power = measureJanusChannelPower(*radio, start, end);
    bool energyBusy = power.get() > busyThreshold;
    bool accessBusy = energyBusy || overlapsOccupancy(start, end);
    emit(channelPowerSignal, power.get());
    emit(energyBusySignal, energyBusy);
    emit(accessBusySignal, accessBusy);
    if (accessBusy)
        lastBusyEnd = end;
    removeExpiredOccupancy();

    if (phase == INITIAL_OBSERVATION && ++observedWindows == initialObservationChips / observationChips) {
        if (accessBusy)
            phase = WAITING_FOR_IDLE;
        else if (canTransmit()) {
            transmitPendingPacket();
            return;
        }
        else
            enterContention();
    }
    else if (phase == WAITING_FOR_IDLE && !accessBusy)
        enterContention();
    else if (phase == CONTENTION) {
        if (accessBusy && !slotBusy) {
            slotBusy = true;
            if (++contentionCount == contentionLimit) {
                discardPacket(pendingPacket, CONGESTION);
                pendingPacket = nullptr;
                phase = IDLE;
                acquirePacket();
                return;
            }
        }
        if (++observedWindows == baselineChips / observationChips) {
            if (!slotBusy && canTransmit() && getRNG(0)->doubleRand() < janusAccessProbability(contentionCount)) {
                transmitPendingPacket();
                return;
            }
            observedWindows = 0;
            slotBusy = false;
        }
    }
    scheduleAfter(windowDuration, observationTimer);
}

void JanusMac::enterContention()
{
    phase = CONTENTION;
    observedWindows = 0;
    slotBusy = false;
}

bool JanusMac::canTransmit() const
{
    if (baselineDuration > SimTime::getMaxTime() - simTime())
        throw cRuntimeError("JANUS transmission end exceeds the simulation time range");
    return (!lastBusyEnd || simTime() - *lastBusyEnd >= baselineDuration) &&
           !overlapsOccupancy(simTime(), simTime() + baselineDuration);
}

void JanusMac::transmitPendingPacket()
{
    phase = TRANSMITTING;
    radio->setRadioMode(IRadio::RADIO_MODE_TRANSMITTER);
    if (radio->getRadioMode() != IRadio::RADIO_MODE_TRANSMITTER)
        throw cRuntimeError("JANUS requires zero radio switching delays");
    auto packet = pendingPacket;
    pendingPacket = nullptr;
    send(packet, "radioOut");
}

void JanusMac::receiveSignal(cComponent *, simsignal_t signal, cObject *, cObject *)
{
    Enter_Method("receiveSignal");
    if (signal == transmissionEndedSignal && phase == TRANSMITTING) {
        radio->setRadioMode(IRadio::RADIO_MODE_RECEIVER);
        if (radio->getRadioMode() != IRadio::RADIO_MODE_RECEIVER)
            throw cRuntimeError("JANUS requires zero radio switching delays");
        phase = IDLE;
        acquirePacket();
    }
}

void JanusMac::handleReceivedPacket(Packet *packet)
{
    if (packet->hasBitError()) {
        discardPacket(packet, INCORRECTLY_RECEIVED);
        return;
    }
    auto protocol = packet->findTag<PacketProtocolTag>();
    if (protocol == nullptr || protocol->getProtocol() != &janusProtocol) {
        discardPacket(packet, NO_PROTOCOL_FOUND);
        return;
    }
    auto header = decodeJanusHeader(*packet);
    if (header == nullptr || header->getVersion() != 3 || computeJanusCrc(*header) != header->getCrc()) {
        discardPacket(packet, INCORRECTLY_RECEIVED);
        return;
    }
    recordOccupancy(*packet, *header);
    send(packet, "packetOut");
}

void JanusMac::discardPacket(Packet *packet, PacketDropReason reason)
{
    PacketDropDetails details;
    details.setReason(reason);
    emit(packetDroppedSignal, packet, &details);
    delete packet;
}

bool JanusMac::overlapsOccupancy(simtime_t begin, simtime_t end) const
{
    return std::any_of(occupiedIntervals.begin(), occupiedIntervals.end(), [=](const auto& interval) {
        return interval.begin < end && begin < interval.end;
    });
}

void JanusMac::removeExpiredOccupancy()
{
    auto expired = std::remove_if(occupiedIntervals.begin(), occupiedIntervals.end(), [](const auto& interval) {
        return interval.end <= simTime();
    });
    occupiedIntervals.erase(expired, occupiedIntervals.end());
}

void JanusMac::recordOccupancy(const Packet& packet, const JanusHeader& header)
{
    auto schedule = decodeJanusSchedule(header);
    if (!schedule || (schedule->repeat && schedule->interval < baselineDuration))
        return;
    auto timing = packet.findTag<SignalTimeInd>();
    if (timing == nullptr)
        throw cRuntimeError("A JANUS schedule requires receive timestamps");
    if (phase == IDLE || phase == TRANSMITTING)
        removeExpiredOccupancy();
    const simtime_t maxTime = SimTime::getMaxTime();
    simtime_t begin = schedule->repeat ? timing->getStartTime() : timing->getEndTime();
    if (schedule->interval > maxTime - begin)
        throw cRuntimeError("JANUS schedule exceeds the simulation time range");
    if (schedule->repeat)
        begin += schedule->interval;
    simtime_t duration = schedule->repeat ? baselineDuration : schedule->interval;
    if (duration > maxTime - begin)
        throw cRuntimeError("JANUS schedule exceeds the simulation time range");
    occupiedIntervals.push_back({begin, begin + duration});
}

} // namespace inet::janus
