// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERSHORTTESTSUPPORT_H
#define __INET_VDETERSHORTTESTSUPPORT_H

#include "inet/applications/base/ApplicationBase.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/SimpleModule.h"
#include "inet/linklayer/ais/AisMac.h"
#include "inet/linklayer/vdes/ter/VdeSocket.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerMac.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::vdes::test {

using namespace units::values;
using namespace physicallayer;
using namespace ter;

class VdeTerSocketProbe : public ApplicationBase, public VdeSocket::Callback
{
  private:
    VdeSocket socket;

  protected:
    virtual void initialize(int stage) override
    {
        ApplicationBase::initialize(stage);
        if (stage == INITSTAGE_LOCAL) {
            socket.setOutputGate(gate("socketOut"));
            socket.setCallback(this);
        }
    }

    virtual void handleMessageWhenUp(cMessage *message) override { socket.processMessage(message); }
    virtual void handleStartOperation(LifecycleOperation *) override { socket.bind(); }
    virtual void handleStopOperation(LifecycleOperation *) override { socket.destroy(); }
    virtual void handleCrashOperation(LifecycleOperation *) override { socket.destroy(); }
    virtual void socketBound(VdeServiceResult result) override
    {
        if (result != VDE_SUCCESS)
            throw cRuntimeError("Could not bind fixture VDE socket");
    }
    virtual void socketClosed() override {}
    virtual void sendCompleted(uint64_t id, VdeServiceResult result) override
    {
        if (!outcomes.emplace(id, std::make_pair(result, simTime())).second)
            throw cRuntimeError("Duplicate terminal VDE request outcome");
    }
    virtual void shortDataReceived(const VdeTerShortData& data) override
    {
        received.push_back(staticPtrCast<const VdeTerShortData>(data.dupShared()));
    }
    virtual void segmentReceived(const VdeTerSegmentData& data) override
    {
        segments.push_back(staticPtrCast<const VdeTerSegmentData>(data.dupShared()));
    }

  public:
    std::map<uint64_t, std::pair<VdeServiceResult, simtime_t>> outcomes;
    std::vector<Ptr<const VdeTerShortData>> received;
    std::vector<Ptr<const VdeTerSegmentData>> segments;

    uint64_t submit(uint32_t destination, size_t length, bool acknowledged, simtime_t expiry = SIMTIME_ZERO)
    {
        Enter_Method_Silent();
        return socket.sendShortData(destination, std::vector<uint8_t>(length, 0x7d),
            acknowledged ? VDE_SHORT_ACKNOWLEDGED : VDE_SHORT_UNACKNOWLEDGED, expiry);
    }

    uint64_t requestUplink(uint32_t destination, simtime_t expiry = SIMTIME_ZERO)
    {
        Enter_Method_Silent();
        return socket.requestUplink(destination, expiry);
    }

    uint64_t submitSegment(uint32_t destination, const std::vector<uint8_t>& payload, simtime_t expiry = SIMTIME_ZERO)
    {
        Enter_Method_Silent();
        return socket.sendSegment(destination, payload, expiry);
    }
};

Define_Module(VdeTerSocketProbe);

class VdeTerShortProbe : public cSimpleModule, public cListener
{
  private:
    struct Burst
    {
        std::string node;
        std::string name;
        int64_t slot;
        simtime_t start;
        simtime_t end;
        Ptr<const VdeTerMessage> frame;
    };

    static constexpr uint32_t controller = 244000001;
    static constexpr uint32_t shipMmsi = 244001001;
    VdeTerSocketProbe *ship = nullptr;
    VdeTerSocketProbe *shore = nullptr;
    IRadioMedium *medium = nullptr;
    std::vector<Burst> bursts;
    cMessage *action = nullptr;
    int step = 0;
    std::string scenario;
    int variant = 0;
    VdesSlotClock clock;

    void submitControl(uint32_t source, int interval, int quota)
    {
        auto value = makeShared<VdeTerMacControl>();
        value->setSourceId(source);
        value->setRacInterval(interval);
        value->setShortDataLimit(quota);
        auto packet = new Packet("Scripted VDE-TER MAC control", encodeVdeTerFrame(17, value));
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
        const auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(getVdeTerDataFrequency(VdeTerLeg::LOWER));
        band->setBandwidth(Hz(100000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, "scriptedOut");
    }

    void submitAis()
    {
        auto mac = check_and_cast<ais::AisMac *>(getParentModule()->getSubmodule("ship")->getSubmodule("aisMac"));
        auto message = makeShared<ais::AisClassAPositionReport>();
        message->setMmsi(shipMmsi);
        message->setLatitude(31200000);
        message->setLongitude(2700000);
        sendDirect(new Packet("Competing ship AIS", message), mac->gate("scriptedIn"));
    }

    static void require(bool condition, const char *description)
    {
        if (!condition)
            throw cRuntimeError("%s", description);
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
        ship = check_and_cast<VdeTerSocketProbe *>(network->getSubmodule("ship")->getSubmodule("terApp"));
        shore = check_and_cast<VdeTerSocketProbe *>(network->getSubmodule("shore")->getSubmodule("terApp"));
        auto radioMedium = network->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        action = new cMessage("VDE-TER short fixture action");
        if (scenario == "selection")
            scheduleAt(clock.atSlot(222 + variant), action);
        else if (scenario == "override")
            scheduleAt(clock.atSlot(234), action);
        else if (scenario == "priority")
            scheduleAt(clock.atSlot(210), action);
        else
            scheduleAt(SimTime(5), action);
    }

    virtual void handleMessage(cMessage *) override
    {
        const auto current = step++;
        if (scenario == "short") {
            ship->submit(controller, 217, true);
            ship->submit(controller, 5, true);
            ship->submit(controller, 218, false);
            ship->submit(controller, 218, true);
            ship->submit(controller, 219, false);
        }
        else if (scenario == "selection")
            ship->submit(controller, 6, false);
        else if (scenario == "retry") {
            if (current == 0) {
                ship->submit(controller, 6, false);
                if (variant == 1)
                    scheduleAt(clock.atSlot(234), action);
            }
            else
                submitControl(controller, 40, 8);
        }
        else if (scenario == "override") {
            if (current == 0) {
                submitControl(controller, 0, 1);
                scheduleAt(clock.atSlot(240), action);
            }
            else if (current == 1) {
                submitControl(controller + 5, 6, 0);
                scheduleAt(clock.atSlot(244), action);
            }
            else
                for (int i = 0; i < 5; i++)
                    ship->submit(controller, 6, false);
        }
        else if (current == 0) {
            submitAis();
            ship->submit(controller, 6, false);
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto module = dynamic_cast<const cModule *>(medium->getRadio(tx->getTransmitterRadioId()));
        const auto node = findContainingNode(module);
        bursts.push_back({node == nullptr ? "" : node->getName(), tx->getPacket()->getName(), clock.slotAt(tx->getStartTime()),
            tx->getStartTime(), tx->getEndTime(), decodeVdeTerFrame(*tx->getPacket())});
    }

    virtual void finish() override
    {
        std::vector<Burst> shortData;
        std::vector<Burst> replies;
        for (const auto& burst : bursts) {
            if (!burst.frame)
                continue;
            const auto type = burst.frame->getMessageType();
            if (type == 92 || type == 93)
                shortData.push_back(burst);
            else if (type == 13)
                replies.push_back(burst);
        }
        for (const auto& data : shortData)
            require(getVdeTerOpportunity(VdeTerMap::CONTROLLED_SIMPLEX, data.slot).function == VdeTerSlotFunction::RAC,
                "VDE-TER short data used a non-RAC resource");
        for (const auto& ack : replies)
            require(getVdeTerOpportunity(VdeTerMap::CONTROLLED_SIMPLEX, ack.slot).function == VdeTerSlotFunction::ASC,
                "VDE-TER acknowledgment used a non-ASC resource");
        if (scenario == "short") {
            require(shortData.size() == 3 && replies.size() == 2 && shore->received.size() == 3,
                "Invalid short data RF counts");
            require(ship->outcomes.size() == 5 && ship->outcomes.at(1).first == VDE_SUCCESS &&
                ship->outcomes.at(2).first == VDE_SUCCESS && ship->outcomes.at(3).first == VDE_SUCCESS &&
                ship->outcomes.at(4).first == VDE_FRAME_TOO_LONG && ship->outcomes.at(5).first == VDE_FRAME_TOO_LONG,
                "Invalid VDE socket outcomes");
            const auto firstAck = replies[0].end;
            const auto secondAcknowledged = std::find_if(shortData.begin(), shortData.end(), [](const Burst& burst) {
                return burst.frame->getMessageType() == 92 &&
                    staticPtrCast<const VdeTerShortData>(burst.frame)->getPayloadArraySize() == 5;
            });
            require(secondAcknowledged != shortData.end() && secondAcknowledged->start >= firstAck,
                "A second acknowledged request started before the first reply");
            for (const auto& data : shore->received)
                require(data->getPayloadArraySize() == 5 || data->getPayloadArraySize() == 217 || data->getPayloadArraySize() == 218,
                    "Short data payload length changed on the air");
        }
        else if (scenario == "selection") {
            if (variant == 0)
                require(shortData.size() == 1 && shortData[0].slot >= 222 && shortData[0].slot < 330,
                    "Eight eligible RAC opportunities did not allow transmission");
            else
                require(shortData.empty() || shortData[0].slot >= 331, "Seven RAC candidates incorrectly allowed transmission");
        }
        else if (scenario == "retry") {
            if (variant == 0)
                require(shortData.empty() && ship->outcomes.at(1).first == VDE_NO_ACCESS &&
                    ship->outcomes.at(1).second == clock.atSlot(188 + 4 * 36), "RAC retry exhaustion did not respect its intervals");
            else
                require(shortData.size() == 1 && ship->outcomes.at(1).first == VDE_SUCCESS && shortData[0].slot >= 260,
                    "RAC did not recover under the updated selection interval");
        }
        else if (scenario == "override") {
            require(shortData.size() == 5 && ship->outcomes.size() == 5, "Matching MAC override did not permit transmissions");
            std::set<int64_t> frames;
            for (const auto& data : shortData)
                frames.insert(data.slot / 90);
            require(frames.size() == shortData.size(), "Actual short data exceeded the override allowance");
        }
        else {
            require(shortData.size() == 1, "Expected eventual VDE-TER RF in the priority case");
            bool sawAis = false;
            bool sawAsm = false;
            for (const auto& burst : bursts) {
                if (burst.node != "ship")
                    continue;
                sawAis |= burst.name == "AIS VHF burst" && burst.slot == 210;
                sawAsm |= burst.name == "ASM broadcast" && burst.slot == 216;
                if (burst.name == "AIS VHF burst" || burst.name == "ASM broadcast")
                    require(burst.end <= shortData.front().start || shortData.front().end <= burst.start,
                        "Overlapping ship equipment transmissions");
            }
            require(sawAis && sawAsm, "Missing AIS or ASM equipment control RF");
        }
        EV << "VDE-TER short access observations passed\n";
    }

  public:
    virtual ~VdeTerShortProbe() { cancelAndDelete(action); }
};

Define_Module(VdeTerShortProbe);

} // namespace inet::vdes::test

#endif
