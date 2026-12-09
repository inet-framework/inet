// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_EQUIPMENTTESTSUPPORT_H
#define __INET_EQUIPMENTTESTSUPPORT_H

#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/ais/AisMac.h"
#include "inet/linklayer/vdes/VdesSlotClock.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarNoise.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IBackgroundNoise.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesModeReq_m.h"

namespace inet::vdes::test {

using namespace units::values;
using namespace physicallayer;
using namespace asm_;

class EquipmentProbe : public cSimpleModule, public cListener, public ais::IAisTransmissionCoordinator
{
  private:
    struct Burst
    {
        std::string node;
        std::string name;
        simtime_t start;
        simtime_t end;
    };

    VdesTransmissionCoordinator *coordinator = nullptr;
    ais::AisMac *firstMac = nullptr;
    ais::AisMac *peerMac = nullptr;
    IRadioMedium *medium = nullptr;
    std::string scenario;
    std::vector<Burst> bursts;
    cMessage *step = nullptr;
    int stepIndex = 0;
    int lateConflicts = 0;
    int coSiteDrops = 0;
    int aisDenials = 0;
    int aisAdmissions = 0;
    simtime_t deniedAt;
    simtime_t lateStart;
    simtime_t recoveryStart;
    simtime_t localStart;
    int localService = 0;
    int peerService = 1;
    bool ideal = false;

    void submitAis(ais::AisMac *mac, bool announce = false)
    {
        auto msg = makeShared<ais::AisBaseStationReport>();
        msg->setMmsi(mac == firstMac ? 244001001 : 244001002);
        msg->setLongitude(2700000);
        msg->setLatitude(31200000);
        msg->setCommunicationState(announce ? 8 : 0);
        auto packet = new Packet("Scripted AIS observation", msg);
        sendDirect(packet, mac->gate("scriptedIn"));
    }

    void submitExternalAsm()
    {
        auto msg = makeShared<AsmBroadcastMessage>();
        msg->setSourceId(244001003);
        auto packet = new Packet("Scripted external ASM", encodeAsmFrame(msg));
        packet->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
        auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(Hz(161950000));
        band->setBandwidth(Hz(16000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, "externalAsmOut");
    }

    void submitWanted()
    {
        if (peerService == 0)
            submitAis(peerMac);
        else if (peerService == 1)
            submitExternalAsm();
        else if (peerService == 2) {
            const auto body = makeShared<ter::VdeTerTbbStart>();
            body->setSourceId(244001003);
            body->setPayloadArraySize(1);
            body->setChunkLength(B(13));
            auto packet = new Packet("Scripted external TER", ter::encodeVdeTerFrame(11, body));
            packet->addTag<PacketProtocolTag>()->setProtocol(&ter::vdeTerProtocol);
            auto band = packet->addTag<SignalBandReq>();
            band->setCenterFrequency(Hz(157200000));
            band->setBandwidth(Hz(25000));
            packet->addTag<SignalPowerReq>()->setPower(W(12.5));
            send(packet, "externalAsmOut");
        }
        else {
            const auto body = makeShared<sat::VdeSatShortDownlink>();
            body->setSourceId(244001003);
            body->setShipId(244001001);
            body->setPayloadArraySize(1);
            body->setChunkLength(B(13));
            auto packet = new Packet("Scripted external SAT", sat::encodeVdeSatFrame(32, body));
            packet->addTag<PacketProtocolTag>()->setProtocol(&sat::vdeSatProtocol);
            packet->addTag<VdesModeReq>()->setLinkId(32);
            auto band = packet->addTag<SignalBandReq>();
            band->setCenterFrequency(Hz(161912500));
            band->setBandwidth(Hz(50000));
            packet->addTag<SignalPowerReq>()->setPower(W(12.5));
            send(packet, "externalAsmOut");
        }
    }

    bool hasBurst(const char *node, simtime_t first, simtime_t last, const char *name = "AIS VHF burst") const
    {
        return std::any_of(bursts.begin(), bursts.end(), [&](const Burst& burst) {
            return burst.node == node && burst.name == name && first <= burst.start && burst.start < last;
        });
    }

    void verifyNoise(const char *port, double expected) const
    {
        const auto node = getParentModule()->getSubmodule("first");
        const auto radio = check_and_cast<const IRadio *>(node->getSubmodule(port)->getSubmodule("receiver", 0));
        const auto position = Coord::ZERO;
        std::unique_ptr<const IListening> listening(radio->getReceiver()->createListening(radio,
            simTime(), simTime() + SimTime(1), position, position));
        std::unique_ptr<const INoise> noise(medium->getBackgroundNoise()->computeNoise(listening.get()));
        auto scalar = check_and_cast<const ScalarNoise *>(noise.get());
        const auto power = scalar->computeMaxPower(simTime(), simTime() + SimTime(1));
        ASSERT(std::abs(10 * std::log10(power.get() * 1000) - expected) < 0.02);
    }

  protected:
    using cListener::finish;
    using cListener::receiveSignal;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }

    virtual void initialize(int stage) override
    {
        if (stage != INITSTAGE_LAST)
            return;
        auto parent = getParentModule();
        scenario = par("scenario").stdstringValue();
        coordinator = check_and_cast<VdesTransmissionCoordinator *>(parent->getSubmodule("first")->getSubmodule("coordinator"));
        firstMac = check_and_cast<ais::AisMac *>(parent->getSubmodule("first")->getSubmodule("aisMac"));
        peerMac = check_and_cast<ais::AisMac *>(parent->getSubmodule("peer")->getSubmodule("aisMac"));
        auto radioMedium = parent->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        coordinator->subscribe("latePriorityConflict", this);
        parent->getSubmodule("first")->subscribe("coSiteDrop", this);
        step = new cMessage("equipment fixture");
        if (scenario == "cositeMatrix") {
            localService = par("localService");
            peerService = par("peerService");
            ideal = par("ideal");
            if (localService != 3) {
                localStart = VdesSlotClock().atSlot(localService == 1 ? 20 : 12);
                scheduleAt(localStart + SimTime(localService == 0 ? 0 : 1, SIMTIME_MS), step);
            }
        }
        else if (scenario != "lateMitdma")
            scheduleAt(SimTime(1.6), step);
    }

    virtual void handleMessage(cMessage *) override
    {
        const auto index = stepIndex++;
        if (scenario == "candidate") {
            if (index == 0) {
                submitAis(peerMac, true);
                scheduleAt(SimTime(1.68), step);
            }
            else {
                const VdesSlotClock clock;
                ASSERT(firstMac->getEquipmentSlotState(0, clock.atSlot(68), clock.atSlot(69)) ==
                    ais::AisMac::EquipmentSlotState::UNAVAILABLE);
                ASSERT(coordinator->getAsmCandidateTier(clock.atSlot(69), clock.atSlot(70), true) == 1);
                ASSERT(coordinator->getAsmCandidateTier(clock.atSlot(69), clock.atSlot(70), false) == 3);
            }
        }
        else if (scenario == "priority" || scenario == "late") {
            if (index == 0) {
                if (scenario == "late")
                    ASSERT(coordinator->admit(VdesTransmissionCoordinator::Service::ASM, simTime(), simTime() + SimTime(0.06)));
                submitAis(firstMac);
                scheduleAt(SimTime(1.61), step);
            }
            else if (index == 1) {
                ASSERT(!coordinator->admit(VdesTransmissionCoordinator::Service::ASM, simTime(), simTime() + SimTime(0.01)));
                scheduleAt(SimTime(1.71), step);
            }
            else
                ASSERT(coordinator->admit(VdesTransmissionCoordinator::Service::ASM, simTime(), simTime() + SimTime(0.01)));
        }
        else if (scenario == "cosite") {
            if (index == 0) {
                submitAis(firstMac);
                scheduleAt(SimTime(1.601), step);
            }
            else if (index == 1) {
                submitExternalAsm();
                scheduleAt(SimTime(1.7), step);
            }
            else
                submitExternalAsm();
        }
        else if (scenario == "cositeMatrix") {
            if (simTime() == localStart) {
                submitAis(firstMac);
                scheduleAt(localStart + SimTime(1, SIMTIME_MS), step);
            }
            else {
                submitWanted();
                const auto recovery = localStart + SimTime(localService == 3 || peerService == 3 ? 0.5 : 0.1);
                if (simTime() < recovery)
                    scheduleAt(recovery, step);
            }
        }
        else if (scenario == "noise") {
            if (index == 0) {
                verifyNoise("asmRadio", -118.938);
                verifyNoise("radio", -117);
                submitExternalAsm();
                scheduleAt(SimTime(1.7), step);
            }
            else {
                verifyNoise("radio", -117);
                verifyNoise("asmRadio", -118.938);
                submitAis(peerMac);
            }
        }
        else if (scenario == "restart") {
            if (index == 0) {
                submitAis(firstMac);
                scheduleAt(SimTime(1.612), step);
            }
            else if (index == 1) {
                ASSERT(!coordinator->admit(VdesTransmissionCoordinator::Service::ASM, simTime(), simTime() + SimTime(0.005)));
                scheduleAt(SimTime(1.75), step);
            }
            else
                ASSERT(coordinator->admit(VdesTransmissionCoordinator::Service::ASM, simTime(), simTime() + SimTime(0.005)));
        }
        else if (scenario == "lateMitdma") {
            submitAis(firstMac);
            if (index == 0)
                scheduleAt(recoveryStart, step);
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t signal, cObject *value, cObject *) override
    {
        Enter_Method_Silent();
        if (signal == IRadioMedium::signalAddedSignal) {
            const auto tx = check_and_cast<const ITransmission *>(value);
            const auto radio = medium->getRadio(tx->getTransmitterRadioId());
            const auto node = findContainingNode(dynamic_cast<const cModule *>(radio));
            const auto packet = tx->getPacket();
            bursts.push_back({node == nullptr ? "" : node->getName(), packet->getName(),
                tx->getStartTime(), tx->getEndTime()});
            if (scenario == "cositeMatrix" && localService == 3 && localStart == SIMTIME_ZERO &&
                node && strcmp(node->getName(), "first") == 0 && strcmp(packet->getName(), "VDE-SAT RAC") == 0) {
                localStart = tx->getStartTime();
                scheduleAt(localStart + SimTime(1, SIMTIME_MS), step);
            }
            if (scenario == "lateMitdma" && node && strcmp(node->getName(), "first") == 0 &&
                strcmp(packet->getName(), "ASM Message 1") == 0 && lateStart == SIMTIME_ZERO &&
                tx->getEndTime() - tx->getStartTime() > SimTime(50, SIMTIME_MS)) {
                const VdesSlotClock clock;
                const auto slot = clock.slotAt(tx->getStartTime());
                lateStart = clock.atSlot(slot + 1);
                recoveryStart = clock.atSlot(clock.slotAt(tx->getEndTime()) + 1);
                ASSERT(lateStart < tx->getEndTime());
                scheduleAt(lateStart, step);
            }
        }
        else {
            const auto conflict = check_and_cast<const VdesTransmissionCoordinator::Conflict *>(value);
            ASSERT(conflict->requested.service == VdesTransmissionCoordinator::Service::AIS &&
                conflict->active.service == VdesTransmissionCoordinator::Service::ASM);
            lateConflicts++;
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t, intval_t value, cObject *) override
    {
        coSiteDrops += value;
    }

    virtual void finish() override
    {
        if (scenario == "priority")
            ASSERT(hasBurst("first", SimTime(1.6), SimTime(1.601)) && lateConflicts == 0);
        else if (scenario == "late")
            ASSERT(!hasBurst("first", SimTime(1.6), SimTime(1.66)) && lateConflicts == 1);
        else if (scenario == "lateMitdma") {
            ASSERT(lateStart > SimTime(60) && lateConflicts == 1);
            ASSERT(!hasBurst("first", lateStart, recoveryStart));
            ASSERT(hasBurst("first", recoveryStart, recoveryStart + SimTime::fromRaw(1)));
        }
        else if (scenario == "cosite")
            ASSERT(coSiteDrops == 1 && hasBurst("first", SimTime(1.6), SimTime(1.601)));
        else if (scenario == "cositeMatrix") {
            static const char *names[] = {"AIS VHF burst", "ASM broadcast", "VDE-TER bulletin", "VDE-SAT RAC"};
            const auto expected = ideal && localService != peerService ? 0 : 1;
            if (coSiteDrops != expected ||
                !hasBurst("first", localStart, localStart + SimTime::fromRaw(1), names[localService]))
                throw cRuntimeError("Equipment overlap %d -> %d emitted %d drops, expected %d",
                    localService, peerService, coSiteDrops, expected);
        }
        else if (scenario == "noise")
            ASSERT(hasBurst("peer", SimTime(1.7), SimTime(1.701)) && hasBurst("", SimTime(1.6), SimTime(1.601), "Scripted external ASM"));
        else if (scenario == "restart")
            ASSERT(hasBurst("first", SimTime(1.6), SimTime(1.601)));
        else if (scenario == "aisAdmission") {
            ASSERT(aisDenials == 1 && aisAdmissions > 0);
            ASSERT(!hasBurst("first", deniedAt, deniedAt + SimTime::fromRaw(1)));
        }
        EV << "VDES equipment observations passed\n";
    }

  public:
    virtual bool admitAis(simtime_t start, simtime_t end) override
    {
        Enter_Method_Silent();
        if (aisDenials == 0) {
            aisDenials++;
            deniedAt = start;
            return false;
        }
        aisAdmissions++;
        return coordinator->admitAis(start, end);
    }

    virtual ~EquipmentProbe() { cancelAndDelete(step); }
};

Define_Module(EquipmentProbe);

} // namespace inet::vdes::test

#endif
