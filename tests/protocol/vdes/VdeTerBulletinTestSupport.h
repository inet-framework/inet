// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERBULLETINTESTSUPPORT_H
#define __INET_VDETERBULLETINTESTSUPPORT_H

#include <functional>

#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/ais/AisMac.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerMac.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::vdes::test {

using namespace units::values;
using namespace physicallayer;
using namespace ter;

class VdeTerBulletinProbe : public cSimpleModule, public cListener
{
  private:
    struct Burst
    {
        std::string node;
        std::string packet;
        simtime_t start;
    };

    VdeTerMac *ship = nullptr;
    IRadioMedium *medium = nullptr;
    cMessage *action = nullptr;
    std::map<simtime_t, std::function<void()>> actions;
    std::vector<Burst> bursts;
    std::string scenario;
    int variant = 0;
    int checks = 0;
    VdesSlotClock relative;

    void submitFragment(uint16_t version, int index, const std::vector<uint8_t>& bytes, int fault)
    {
        Ptr<const VdeTerMessage> message;
        if (index == 0) {
            auto first = makeShared<VdeTerTbbStart>();
            first->setSourceId(244000003);
            first->setControllerId(7);
            first->setVersion(version);
            first->setFragmentCount(fault == 3 ? 3 : 4);
            first->setPayloadArraySize(38);
            for (int i = 0; i < 38; i++)
                first->setPayload(i, bytes[i]);
            first->setChunkLength(B(50));
            message = first;
        }
        else {
            const auto size = index == 3 ? 1 : index == 1 && fault == 4 ? 38 : 39;
            auto continuation = makeShared<VdeTerTbbContinuation>();
            continuation->setMessageType(index == 3 ? 22 : 21);
            continuation->setSourceId(244000003);
            continuation->setControllerId(7);
            continuation->setVersion(version);
            continuation->setFragmentNumber(index);
            continuation->setPayloadArraySize(size);
            for (int i = 0; i < size; i++)
                continuation->setPayload(i, bytes[38 + (index - 1) * 39 + i]);
            continuation->setChunkLength(B(11 + size));
            message = continuation;
        }
        auto packet = new Packet("Scripted VDE-TER bulletin", encodeVdeTerFrame(11, message));
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
        auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(getVdeTerBbscFrequency(VdeTerLeg::UPPER));
        band->setBandwidth(Hz(25000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, "scriptedOut");
    }

    void addBoard(int frame, uint16_t version, const VdeTerBulletin& board, int fault)
    {
        auto bytes = board.encode();
        if (fault == 5)
            bytes[6] = 5;
        // The first fragment uses k=2, with the remaining positions in the next frame.
        const std::array<int, 4> starts{12, 90, 96, 102};
        for (size_t i = 0; i < starts.size(); i++)
            if (fault == 0 || fault > 2 || static_cast<int>(i) != fault)
                actions.emplace(relative.atSlot(frame * 90 + starts[i]),
                    [this, version, i, bytes, fault]() { submitFragment(version, i, bytes, fault); });
    }

    void expect(double time, int version, bool tx)
    {
        actions.emplace(SimTime(time), [this, version, tx]() {
            const auto board = ship->getActiveBoard();
            if (version == -1 ? board != nullptr : board == nullptr || std::get<2>(board->identity) != version)
                throw cRuntimeError("Unexpected active bulletin at %s, expected version %d",
                    simTime().str().c_str(), version);
            if (ship->permitsMobileTransmission() != tx)
                throw cRuntimeError("Unexpected bulletin mobile Tx permission");
            checks++;
        });
    }

    void submitAis()
    {
        auto ais = check_and_cast<ais::AisMac *>(getParentModule()->getSubmodule("shore")->getSubmodule("aisMac"));
        auto message = makeShared<ais::AisBaseStationReport>();
        message->setMmsi(244000001);
        message->setLatitude(31200000);
        message->setLongitude(2700000);
        sendDirect(new Packet("Competing AIS report", message), ais->gate("scriptedIn"));
    }

  protected:
    using cListener::finish;
    using cListener::receiveSignal;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }

    virtual void initialize(int stage) override
    {
        if (stage != INITSTAGE_LAST)
            return;
        scenario = par("scenario").stdstringValue();
        variant = par("variant");
        auto network = getParentModule();
        ship = check_and_cast<VdeTerMac *>(network->getSubmodule("ship")->getSubmodule("terMac"));
        auto radioMedium = network->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        if (scenario == "reception") {
            VdeTerBulletin board;
            board.lifetimeMinutes = 3;
            board.priority = 2;
            addBoard(0, 1, board, variant);
            expect(3, -1, false);
            expect(5, variant == 0 ? 1 : -1, variant == 0);
            addBoard(3, 1, board, 0);
            expect(12.1, 1, true);
            board.startSeconds = 20;
            board.priority = 1;
            addBoard(6, 2, board, 0);
            expect(20.5, 1, true);
            expect(22, 2, true);
            board.startSeconds = 30;
            board.lifetimeMinutes = 1;
            board.priority = 0;
            board.mobileTransmit = false;
            addBoard(9, 3, board, 0);
            expect(30.5, 2, true);
            expect(32, 3, false);
            expect(90.5, -1, false);
            expect(91.5, 2, true);
        }
        else if (scenario == "area") {
            expect(4.9, 1, true);
            expect(5.5, -1, false);
        }
        else {
            if (variant == 1)
                actions.emplace(relative.atSlot(12), [this]() { submitAis(); });
            expect(4.9, variant == 0 ? 1 : -1, variant == 0);
        }
        action = new cMessage("VDE-TER fixture action");
        scheduleAt(actions.begin()->first, action);
    }

    virtual void handleMessage(cMessage *) override
    {
        auto next = actions.extract(actions.begin());
        next.mapped()();
        if (!actions.empty())
            scheduleAt(actions.begin()->first, action);
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto radio = dynamic_cast<const cModule *>(medium->getRadio(tx->getTransmitterRadioId()));
        auto node = findContainingNode(radio);
        bursts.push_back({node == nullptr ? "" : node->getName(), tx->getPacket()->getName(), tx->getStartTime()});
    }

    virtual void finish() override
    {
        if (scenario == "equipment") {
            const auto count = [&](const char *node, const char *packet) {
                return std::count_if(bursts.begin(), bursts.end(), [&](const Burst& burst) {
                    return burst.node == node && burst.packet == packet && burst.start < SimTime(4);
                });
            };
            const auto asmBurst = std::find_if(bursts.begin(), bursts.end(), [](const Burst& burst) {
                return burst.node == "ship" && burst.packet == "ASM broadcast";
            });
            if (count("shore", "VDE-TER bulletin") != 4 - variant ||
                count("shore", "AIS VHF burst") != variant ||
                asmBurst == bursts.end() || asmBurst->start != relative.atSlot(20))
                throw cRuntimeError("Equipment RF did not respect the bulletin and AIS intervals");
        }
        const auto expected = scenario == "reception" ? 9 : scenario == "area" ? 2 : 1;
        if (checks != expected || !actions.empty())
            throw cRuntimeError("A VDE-TER fixture check did not run");
        EV << "VDE-TER bulletin observations passed\n";
    }

  public:
    virtual ~VdeTerBulletinProbe() { cancelAndDelete(action); }
};

Define_Module(VdeTerBulletinProbe);

} // namespace inet::vdes::test

#endif
