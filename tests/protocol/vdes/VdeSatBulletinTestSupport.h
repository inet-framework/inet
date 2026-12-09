// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATBULLETINTESTSUPPORT_H
#define __INET_VDESATBULLETINTESTSUPPORT_H

#include <functional>

#include "inet/applications/base/ApplicationBase.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/lifecycle/LifecycleController.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
#include "inet/linklayer/vdes/sat/VdeSatMac.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerMac.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/linklayer/vdes/ter/VdeTerUnsignedSegment.h"
#include "inet/linklayer/vdes/ter/VdeSocket.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesModeReq_m.h"

namespace inet::vdes::test {

using namespace sat;
using namespace ter;
using namespace physicallayer;
using namespace units::values;

inline void requireBulletin(bool condition, const char *description)
{
    if (!condition)
        throw cRuntimeError("%s", description);
}

inline VdeSatBulletin makeBulletin(int version, int start, int lifetime)
{
    auto value = makeShared<VdeSatSbbStart>();
    value->setSatelliteId(1);
    value->setPrimaryNetworkId(2);
    value->setRoamingNetworkId(3);
    value->setVersion(version);
    value->setStartSeconds(start);
    value->setLifetimeMinutes(lifetime);
    value->setBackupFrequency(2226);
    value->setTotalBytes(197);
    auto board = VdeSatBulletin::makeDefault(value);
    for (size_t i = 0; i < board.signature.size(); i++)
        board.signature[i] = i + 1;
    return board;
}

inline Ptr<VdeSatMacControl> makeMacControl(int version, int accessClass, int network = 2)
{
    auto control = makeShared<VdeSatMacControl>();
    control->setSatelliteId(1);
    control->setPrimaryNetworkId(network);
    control->setRoamingNetworkId(3);
    control->setVersion(version);
    control->setAccessClass(accessClass);
    control->setSelectionInterval(13);
    control->setRacLimit(4);
    return control;
}

class VdeSatSocketProbe : public ApplicationBase, public VdeSocket::Callback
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
            socket.setServiceProtocol(vdeSatProtocol);
        }
    }

    virtual void handleMessageWhenUp(cMessage *message) override { socket.processMessage(message); }
    virtual void handleStartOperation(LifecycleOperation *) override { socket.bind(); }
    virtual void handleStopOperation(LifecycleOperation *) override { socket.destroy(); }
    virtual void handleCrashOperation(LifecycleOperation *) override { socket.destroy(); }
    virtual void socketBound(VdeServiceResult result) override { requireBulletin(result == VDE_SUCCESS, "Socket binding failed"); }
    virtual void socketClosed() override {}
    virtual void sendCompleted(uint64_t id, VdeServiceResult result) override { results.emplace_back(id, result, simTime()); }
    virtual void shortDataReceived(const VdeTerShortData&) override { throw cRuntimeError("Unexpected terrestrial delivery"); }
    virtual void satelliteShortDataReceived(const VdeSatShortDelivery& data) override
    {
        std::vector<uint8_t> bytes;
        for (size_t i = 0; i < data.getPayloadArraySize(); i++)
            bytes.push_back(data.getPayload(i));
        delivered.emplace_back(data.getSourceId(), data.getDestinationId(), std::move(bytes));
    }
    virtual void segmentReceived(const VdeTerSegmentData& data) override
    {
        std::vector<uint8_t> bytes;
        for (size_t i = 0; i < data.getPayloadArraySize(); i++)
            bytes.push_back(data.getPayload(i));
        segments.emplace_back(data.getSourceId(), data.getDestinationId(), std::move(bytes));
    }

  public:
    std::vector<std::tuple<uint64_t, VdeServiceResult, simtime_t>> results;
    std::vector<std::tuple<uint32_t, uint32_t, std::vector<uint8_t>>> delivered;
    std::vector<std::tuple<uint32_t, uint32_t, std::vector<uint8_t>>> segments;

    void submit(uint32_t destination, int bytes, bool acknowledge = false)
    {
        Enter_Method_Silent();
        socket.sendShortData(destination, std::vector<uint8_t>(bytes, 0x5a),
            acknowledge ? VDE_SHORT_ACKNOWLEDGED : VDE_SHORT_UNACKNOWLEDGED);
    }

    void page(uint32_t ship)
    {
        Enter_Method_Silent();
        socket.page(ship);
    }

    void submitSegment(uint32_t destination, unsigned bytes)
    {
        Enter_Method_Silent();
        std::vector<uint8_t> payload(bytes);
        for (size_t i = 0; i < payload.size(); i++)
            payload[i] = i % 251;
        socket.sendSegment(destination, payload);
    }
};

Define_Module(VdeSatSocketProbe);

class VdeSatBulletinProbe : public cSimpleModule, public cListener, public LifecycleController
{
  private:
    struct Transmission {
        simtime_t start;
        int type;
        Ptr<const VdeSatMessage> message;
    };
    VdeSatMac *vessel = nullptr;
    VdesTransmissionCoordinator *coordinator = nullptr;
    IRadioMedium *medium = nullptr;
    const IRadio *satelliteReceiver = nullptr;
    std::map<cMessage *, std::function<void()>> actions;
    std::vector<Transmission> downlinks;
    std::vector<Transmission> uplinks;
    std::vector<simtime_t> terrestrial;
    int observedGuards = 0;
    std::vector<simtime_t> sharedAcks;
    std::vector<simtime_t> sharedData;
    VdeSatSocketProbe *shipApp = nullptr;
    VdeSatSocketProbe *satApp = nullptr;
    std::string scenario;
    int variant = 0;
    int intercepted = 0;
    int lostControls = 0;
    static constexpr uint32_t shipId = 244001001;

    void operateVessel(LifecycleOperation *operation)
    {
        std::map<std::string, std::string> parameters;
        operation->initialize(getParentModule()->getSubmodule("vessel"), parameters);
        initiateOperation(operation);
    }

    void transmitShort()
    {
        auto data = makeShared<VdeSatShortUplink>();
        data->setSourceId(244001001);
        data->setDestinationId(1);
        transmit(data, 20);
    }

    void at(simtime_t time, const std::function<void()>& action)
    {
        auto timer = new cMessage("Bulletin observation");
        actions.emplace(timer, action);
        scheduleAt(time, timer);
    }

    void transmit(const Ptr<const VdeSatMessage>& message, int mode, const char *path = nullptr)
    {
        auto packet = new Packet("Scripted satellite fixture burst", encodeVdeSatFrame(mode, message));
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeSatProtocol);
        packet->addTag<VdesModeReq>()->setLinkId(mode);
        const auto band = packet->addTag<SignalBandReq>();
        const auto uplink = mode == 20 || mode == 21;
        band->setCenterFrequency(Hz(uplink ? 157312500 : 161912500));
        band->setBandwidth(Hz(50000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, path ? path : uplink ? "uplink" : "downlink");
    }

    void transmitTer(const Ptr<const VdeTerMessage>& message, int frequency, const Ptr<const VdeTerMessage>& preceding = nullptr)
    {
        auto packet = new Packet("Scripted TER shared-band burst", preceding ?
            encodeVdeTerFrames(17, {preceding, message}) : encodeVdeTerFrame(17, message));
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
        const auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(Hz(frequency));
        band->setBandwidth(Hz(100000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, "terrestrialOut");
    }

    void expectSettings(int version, int accessClass, int interval = 13, int quota = 4) const
    {
        const auto board = vessel->getActiveBoard();
        requireBulletin((board ? board->value.start->getVersion() : 0) == version, "Incorrect active satellite bulletin version");
        const auto& control = vessel->getAccessSettings();
        requireBulletin(control.getAccessClass() == accessClass && control.getSelectionInterval() == interval &&
            control.getRacLimit() == quota, "Incorrect satellite MAC control scope or fallback");
    }

    void expectResults(const VdeSatSocketProbe& app, const std::vector<VdeServiceResult>& expected) const
    {
        requireBulletin(app.results.size() == expected.size(), "Unexpected number of satellite application outcomes");
        for (size_t i = 0; i < expected.size(); i++)
            if (std::get<1>(app.results[i]) != expected[i])
                throw cRuntimeError("Satellite result %zu was %d, expected %d", i, std::get<1>(app.results[i]), expected[i]);
    }

    int count(const std::vector<Transmission>& records, int type) const
    {
        return std::count_if(records.begin(), records.end(), [type](const auto& tx) { return tx.type == type; });
    }

    void expectSegment(const VdeSatSocketProbe& recipient, uint32_t expectedSource, uint32_t expectedTarget, int size) const
    {
        requireBulletin(recipient.segments.size() == 1, "Satellite segment was not delivered exactly once");
        const auto& [source, target, bytes] = recipient.segments.front();
        requireBulletin(source == expectedSource && target == expectedTarget && bytes.size() == static_cast<size_t>(size),
            "Satellite segment endpoints or length differed");
        for (int i = 0; i < size; i++)
            requireBulletin(bytes[i] == i % 251, "Satellite segment payload differed");
    }

    void setupAccess()
    {
        auto network = getParentModule();
        shipApp = check_and_cast<VdeSatSocketProbe *>(network->getSubmodule("vessel")->getSubmodule("satApp"));
        satApp = check_and_cast<VdeSatSocketProbe *>(network->getSubmodule("satellite")->getSubmodule("satApp"));
        if (scenario == "uplink") {
            at(SimTime(64), [this] {
                shipApp->submit(7, 1, true);
                shipApp->submit(7, 1);
                shipApp->submit(7, 2);
            });
            at(SimTime(118), [this] {
                expectResults(*shipApp, {VDE_FRAME_TOO_LONG, variant >= 1 && variant <= 3 ? VDE_NO_ACK : VDE_SUCCESS, VDE_SUCCESS});
                requireBulletin(count(uplinks, 33) == 1 && count(uplinks, 23) == 1 && satApp->delivered.size() == 2 &&
                    std::get<2>(satApp->delivered.front()) == std::vector<uint8_t>{0x5a}, "Short uplink bytes or RF differed");
                requireBulletin(uplinks.back().start >= std::get<2>(shipApp->results[1]), "Second short uplink started during the wait");
                EV_INFO << "Satellite access passed\n";
            });
        }
        else if (scenario == "downlink") {
            at(SimTime(64), [this] {
                satApp->submit(shipId, 23, true);
                satApp->submit(shipId, 23);
                satApp->submit(shipId, 24);
            });
            at(SimTime(120), [this] {
                expectResults(*satApp, {VDE_FRAME_TOO_LONG, variant >= 1 && variant <= 3 ? VDE_NO_ACK : VDE_SUCCESS, VDE_SUCCESS});
                requireBulletin(count(downlinks, 14) == 1 && count(downlinks, 16) == 1 && shipApp->delivered.size() == 2 &&
                    std::get<2>(shipApp->delivered.front()) == std::vector<uint8_t>(23, 0x5a), "Short downlink bytes or RF differed");
                EV_INFO << "Satellite access passed\n";
            });
        }
        else if (scenario == "paging") {
            at(SimTime(64), [this] { satApp->page(shipId); });
            if (variant == 2)
                at(SimTime(160), [this] { satApp->submit(shipId, 1, true); });
            at(SimTime(198), [this] {
                expectResults(*satApp, variant == 2 ? std::vector<VdeServiceResult>{VDE_NO_ACK, VDE_SUCCESS} :
                    std::vector<VdeServiceResult>{VDE_SUCCESS});
                requireBulletin(count(downlinks, 11) == (variant == 0 ? 1 : 2) &&
                    count(uplinks, 21) == (variant == 0 ? 1 : variant == 1 ? 2 : 0) &&
                    count(uplinks, 36) == (variant == 2 ? 1 : 0), "Paging RF or retry count differed");
                EV_INFO << "Satellite access passed\n";
            });
        }
        else if (scenario == "quota") {
            at(SimTime(64), [this] {
                for (int i = 0; i < (variant == 0 ? 4 : 3); i++)
                    shipApp->submit(7, 1);
            });
            if (variant != 0)
                at(SimTime(123), [this] { shipApp->submit(7, 1); });
            at(SimTime(965), [this] {
                requireBulletin(count(uplinks, 23) == 3, "A fourth RAC transmission escaped the rolling quota");
            });
            at(SimTime(1020), [this] {
                requireBulletin(count(uplinks, 23) == 4 && uplinks.back().start >= uplinks.front().start + SimTime(900),
                    "RAC quota did not survive until the oldest burst aged out");
                EV_INFO << "Satellite access passed\n";
            });
        }
        else if (scenario == "version") {
            at(SimTime(123198, SIMTIME_MS), [this] { transmit(makeMacControl(1, 255, 4), 32); });
            at(SimTime(124), [this] { shipApp->submit(7, 1); });
            at(SimTime(157), [this] { shipApp->submit(7, 1); });
            at(SimTime(212), [this] { shipApp->submit(7, 1); });
            at(SimTime(255), [this] {
                expectResults(*shipApp, {VDE_SUCCESS, VDE_NO_ACCESS, VDE_SUCCESS});
                requireBulletin(count(uplinks, 23) == 2 && uplinks.front().start < SimTime(150) && uplinks.back().start >= SimTime(210),
                    "RAC did not follow future board activation and fallback");
                EV_INFO << "Satellite access passed\n";
            });
        }
        else if (scenario == "rac" || scenario == "priority") {
            using Service = IVdesOwnTransmissionState::Service;
            const auto limited = scenario == "rac";
            const VdesSlotClock clock;
            at(SimTime(64), [this] {
                const auto starts = vessel->getSlotMap().racStarts(630, 12);
                requireBulletin(starts.size() == 37 && starts[34] == 800 && starts[35] == 1350 && starts[36] == 1355 &&
                    vessel->getSlotMap().racStarts(631, 1) == std::vector<int64_t>({635, 640, 645, 650}),
                    "RAC selection did not enumerate whole bursts across guarded blocks");
                shipApp->submit(7, 1);
            });
            const std::array<Service, 4> blockers{Service::AIS, Service::ASM, Service::TER, Service::AIS};
            for (int i = 0; i < (limited ? 4 : 3); i++) {
                at(clock.atSlot(2880 + 5 * i), [this, service = blockers[i]] {
                    requireBulletin(coordinator->admit(service, simTime(), simTime() + SimTime(1, SIMTIME_MS)),
                        "Could not establish the higher-priority equipment commitment");
                });
            }
            if (limited)
                at(SimTime(77.3), [this] { shipApp->submit(7, 1); });
            at(SimTime(78), [this, limited, clock] {
                expectResults(*shipApp, limited ? std::vector<VdeServiceResult>{VDE_NO_ACCESS, VDE_SUCCESS} :
                    std::vector<VdeServiceResult>{VDE_SUCCESS});
                requireBulletin(count(uplinks, 23) == 1 && uplinks.front().start == clock.atSlot(limited ? 2900 : 2895),
                    "RAC transmitted despite a higher-priority commitment or counted a denied initiation toward quota");
                EV_INFO << "Satellite access passed\n";
            });
        }
        else if (scenario == "segmentUplink" || scenario == "segmentDownlink" || scenario == "segmentBroadcast" ||
            scenario == "allocation" || scenario == "retry" || scenario == "rollover") {
            const auto broadcast = scenario == "segmentBroadcast";
            const auto rollover = scenario == "rollover";
            const auto allocation = scenario == "allocation";
            const auto retry = scenario == "retry";
            const auto finalAckLoss = scenario == "segmentDownlink" && variant >= 4;
            const auto up = scenario != "segmentDownlink" && !broadcast && !(retry && variant == 1);
            const int size = finalAckLoss ? 400 : rollover ? 15000 : !retry && variant == 1 ? 3000 : up ? 170 : 1900;
            auto sender = up ? shipApp : satApp;
            auto recipient = up ? satApp : shipApp;
            auto secondReceiver = broadcast ? check_and_cast<VdeSatSocketProbe *>(network->getSubmodule("extra", 0)->getSubmodule("satApp")) : nullptr;
            const auto destination = up ? 0x10203040u : broadcast ? 0u : shipId;
            at(SimTime(64), [=] { sender->submitSegment(destination, size); });
            if (allocation)
                at(SimTime(150), [=] { sender->submitSegment(destination, size); });
            at(SimTime(rollover ? 325 : 235), [=] {
                expectResults(*sender, allocation ? std::vector<VdeServiceResult>{VDE_NO_ALLOCATION, VDE_SUCCESS} :
                    std::vector<VdeServiceResult>{retry ? VDE_NO_ACK : VDE_SUCCESS});
                if (broadcast)
                    expectSegment(*secondReceiver, 1, 0, size);
                if (retry || (broadcast && variant >= 2)) {
                    requireBulletin(recipient->segments.empty(), "Satellite receiver delivered an incomplete segment");
                    if (retry) {
                        const auto& dataTransmissions = up ? uplinks : downlinks;
                        requireBulletin(lostControls == 1 && count(dataTransmissions, 30) == 1,
                            "Satellite sender did not transmit exactly one first fragment under the zero-retry policy");
                    }
                    else
                        requireBulletin(lostControls == 1 && count(downlinks, 12) == 4 &&
                            count(downlinks, 32) == 1 && count(uplinks, 29) == 0,
                            "Satellite broadcast did not emit all grants and the final fragment without acknowledgments");
                    EV_INFO << "Satellite segment passed\n";
                    return;
                }
                if (!finalAckLoss || variant == 4)
                    expectSegment(*recipient, up ? shipId : 1, destination, size);
                if (finalAckLoss) {
                    requireBulletin(lostControls == 1 && count(downlinks, 12) == 2 &&
                        count(downlinks, 30) == 1 && count(uplinks, 29) == (variant == 4 ? 2 : 3),
                        "A lost final ACK did not cause exactly one renewal without retransmitting the payload");
                    const auto firstAck = std::find_if(uplinks.begin(), uplinks.end(), [](const auto& tx) { return tx.type == 29; });
                    const auto repeatedAck = std::find_if(std::next(firstAck), uplinks.end(), [](const auto& tx) { return tx.type == 29; });
                    requireBulletin((staticPtrCast<const VdeSatDownlinkAck>(firstAck->message)->getLoss(2) & 1) == 0 &&
                        (staticPtrCast<const VdeSatDownlinkAck>(repeatedAck->message)->getLoss(1) & 1) == 0 &&
                        std::get<2>(sender->results.front()) > repeatedAck->start,
                        "The renewal ACK did not confirm the retained fragment at the sender");
                    if (variant == 5) {
                        requireBulletin((staticPtrCast<const VdeSatDownlinkAck>(repeatedAck->message)->getLoss(2) & 1) == 0,
                            "The receiver did not ACK the duplicate on the continuing grant");
                        std::vector<uint8_t> original(size);
                        for (int i = 0; i < size; i++)
                            original[i] = i % 251;
                        auto fresh = original;
                        fresh[0] = 0x5a;
                        requireBulletin(recipient->segments.size() == 2 &&
                            recipient->segments[0] == std::make_tuple(1u, destination, original) &&
                            recipient->segments[1] == std::make_tuple(1u, destination, fresh),
                            "The retained ID did not admit exactly one fresh delivery after expiry");
                    }
                    EV_INFO << "Satellite segment passed\n";
                    return;
                }
                requireBulletin(count(uplinks, 20) == (allocation ? 5 : up ? 1 : 0) &&
                    count(downlinks, 12) >= 1 && count(up ? uplinks : downlinks, 30) == (variant >= 2 ? 2 : 1) &&
                    count(up ? uplinks : downlinks, 32) >= 1 &&
                    count(uplinks, 29) == (up || broadcast ? 0 : count(downlinks, 12) - (variant == 2 ? 1 : 0)),
                    "Satellite allocated service used the wrong signaling or fragment RF");
                if (rollover) {
                    const auto request = std::find_if(uplinks.begin(), uplinks.end(), [](const auto& tx) { return tx.type == 20; });
                    const auto ack = std::find_if(downlinks.begin(), downlinks.end(), [](const auto& tx) { return tx.type == 13; });
                    requireBulletin(staticPtrCast<const VdeSatResourceRequest>(request->message)->getSizeBin() == 12 &&
                        staticPtrCast<const VdeSatUplinkAck>(ack->message)->getRenewal() == 7,
                        "The 16 kB uplink estimate did not renew exactly seven subframes");
                    std::vector<unsigned> positions;
                    for (const auto& tx : uplinks)
                        if (const auto frag = dynamicPtrCast<const VdeSatFragment>(tx.message))
                            positions.push_back(frag->getMessageType() == 30 ? 0 : frag->getIndex());
                    requireBulletin(positions.size() == 216 && positions[205] == 205 && positions[206] == 30 && positions.back() == 39,
                        "The uplink did not retry the oldest ten positions after 200 allocated bursts");
                }
                EV_INFO << "Satellite segment passed\n";
            });
        }
        else if (scenario == "transition" || scenario == "visibility") {
            const auto transition = scenario == "transition";
            at(SimTime(64), [this, transition] { shipApp->submitSegment(7, transition ? 15000 : 3000); });
            at(SimTime(184), [this] { shipApp->submitSegment(7, 300); });
            at(SimTime(265), [this, transition] {
                expectResults(*shipApp, {transition ? VDE_INTERRUPTED : VDE_NO_ACK, VDE_SUCCESS});
                requireBulletin(satApp->segments.size() == 1 && std::get<2>(satApp->segments.front()).size() == 300 &&
                    count(uplinks, 20) == 2, "Satellite segment did not reacquire its association after interruption");
                if (transition)
                    for (const auto& tx : uplinks)
                        requireBulletin(tx.type < 30 || tx.start < SimTime(125) || tx.start >= SimTime(184), "An old grant survived bulletin activation");
                EV_INFO << "Satellite segment passed\n";
            });
        }
        else if (scenario == "allocationClass") {
            at(SimTime(64), [this] {
                shipApp->submit(7, 1);
                shipApp->submitSegment(7, 170);
            });
            at(SimTime(135), [this] {
                expectResults(*shipApp, {VDE_NO_ACCESS, VDE_SUCCESS});
                requireBulletin(count(uplinks, 20) == (variant == 1) && count(uplinks, 23) == (variant == 2),
                    "Access class did not distinguish resource requests from short data");
                EV_INFO << "Satellite segment passed\n";
            });
        }
        else if (scenario == "ascContention") {
            const VdesSlotClock clock;
            std::vector<VdeSatSocketProbe *> peers;
            for (int i = 0; i < 6; i++) {
                const auto peer = check_and_cast<VdeSatSocketProbe *>(network->getSubmodule("extra", i)->getSubmodule("satApp"));
                peers.push_back(peer);
                at(clock.atSlot(2880 + 5 * i) - SimTime(1, SIMTIME_MS), [peer] { peer->submitSegment(7, 10); });
            }
            at(clock.atSlot(2910) - SimTime(1, SIMTIME_MS), [this] { shipApp->submit(7, 1, true); });
            at(SimTime(84.2), [this] {
                std::vector<Transmission> window;
                std::copy_if(downlinks.begin(), downlinks.end(), std::back_inserter(window), [](const auto& tx) {
                    return SimTime(81598, SIMTIME_MS) <= tx.start && tx.start < SimTime(84);
                });
                requireBulletin(window.size() == 6 && window.front().type == 34, "Due short acknowledgment did not precede the new allocations");
                for (int i = 1; i < 6; i++) {
                    const auto grant = dynamicPtrCast<const VdeSatAllocation>(window[i].message);
                    requireBulletin(grant && grant->getChannels(0) == 8 - i && grant->getChannels(1) == 255,
                        "ASC contention produced an overlapping or compound allocation");
                }
            });
            at(SimTime(155), [this, peers] {
                requireBulletin(count(uplinks, 20) == 7 && satApp->segments.size() == 6, "The sixth vessel did not retry after its grant expired");
                for (const auto app : peers)
                    expectResults(*app, {VDE_SUCCESS});
                EV_INFO << "Satellite segment passed\n";
            });
        }
        else if (scenario == "shared" || scenario == "sharedInterference" || scenario == "sharedOutside") {
            const auto outside = scenario == "sharedOutside";
            const auto interference = scenario == "sharedInterference";
            const auto destination = outside ? 10 : shipId;
            const auto blocked = variant == 1 || variant == 2 || variant == 3;
            auto sender = outside ? shipApp : satApp;
            auto recipient = outside ? satApp : shipApp;
            at(SimTime(100), [=] { sender->submitSegment(destination, 500); });
            if (!outside && !interference && variant != 0) {
                const auto announce = [this](bool renewal) {
                    auto grant = makeShared<VdeTerResourceAllocation>();
                    grant->setSourceId(244000002);
                    grant->setDestinationId(244001010);
                    grant->setLinkId(17);
                    grant->setFrameDelay(1);
                    grant->setTransmitChannel(13);
                    grant->setReceiveChannel(14);
                    auto acknowledgment = Ptr<VdeTerAcknowledgment>();
                    if (renewal) {
                        acknowledgment = makeShared<VdeTerAcknowledgment>();
                        acknowledgment->setSourceId(grant->getSourceId());
                        acknowledgment->setDestinationId(grant->getDestinationId());
                    }
                    transmitTer(grant, 157237500, acknowledgment);
                };
                at(SimTime(variant >= 3 ? 126240 : 133440, SIMTIME_MS), [announce] { announce(false); });
                if (variant == 3)
                    at(VdesSlotClock().atSlot(5039), [announce] { announce(true); });
                if (variant == 2) {
                    at(VdesSlotClock().atSlot(5105), [this] {
                        auto ack = makeShared<VdeSatDownlinkAck>();
                        ack->setSatelliteId(1);
                        ack->setShipId(shipId);
                        transmit(ack, 20);
                    });
                }
            }
            if (!outside && !interference) {
                at(SimTime(136), [this, blocked] {
                    const auto ter = check_and_cast<const VdeTerMac *>(getParentModule()->getSubmodule("vessel")->getSubmodule("terMac"));
                    const auto board = ter->getActiveBoard();
                    requireBulletin(board && board->value.sharingSimplex && std::get<0>(board->identity) == 244000001,
                        "Shared-band fixture did not decode the selected shoreline map");
                    const VdesSlotClock clock;
                    requireBulletin(ter->protectsSharedSatelliteUplink(clock.atSlot(5105), clock.atSlot(5110)) == blocked,
                        "Unselected-shore grant did not control protection of the shared acknowledgment");
                    requireBulletin(ter->protectsSharedSatelliteUplink(clock.atSlot(5094), clock.atSlot(5095)),
                        "The lower-only map did not protect advertised ASC");
                });
            }
            at(SimTime(215), [=] {
                expectResults(*sender, {VDE_SUCCESS});
                requireBulletin(recipient->segments.size() == 1 && std::get<2>(recipient->segments.front()).size() == 500 &&
                    !sharedData.empty(), "Shared pair C did not transfer a complete segment");
                if (!outside) {
                    requireBulletin(!sharedAcks.empty() && (!blocked ? sharedAcks.front() < SimTime(137) :
                        sharedAcks.front() > SimTime(137)), "The shared DSCH admission did not match the terrestrial grant");
                    if (interference) {
                        const auto ack = std::find_if(uplinks.begin(), uplinks.end(), [](const auto& tx) { return tx.type == 29; });
                        requireBulletin(sharedData.size() == 2 && count(uplinks, 29) == 2 &&
                            staticPtrCast<const VdeSatDownlinkAck>(ack->message)->getLoss(2) == 255,
                            "Exact-band terrestrial RF did not cause one missing fragment and one retry");
                    }
                }
                else
                    requireBulletin(!terrestrial.empty(), "Outside-coverage fixture omitted autonomous terrestrial RF");
                EV_INFO << "Satellite sharing passed\n";
            });
        }
    }

    void continueAndReuseDownlink(const Ptr<const VdeSatAllocation>& grant, simtime_t start)
    {
        const auto first = std::find_if(downlinks.begin(), downlinks.end(), [](const auto& tx) { return tx.type == 30; });
        requireBulletin(first != downlinks.end(), "Missing original downlink fragment");
        const auto original = staticPtrCast<const VdeSatFragment>(first->message);
        requireBulletin(grant->getSessions(0) == original->getSessionId(), "Continuing grant changed the session ID");
        auto fresh = makeShared<VdeSatFragment>(*original);
        fresh->setPayload(VdeTerUnsignedSegment::HEADER_BYTES, 0x5a);
        const VdesSlotClock clock(946684800);
        const auto& map = vessel->getSlotMap();
        const auto lead = VdeSatMac::downlinkLead();
        const auto frame = map.subframeAt(clock.slotAt(start + lead));
        const auto continuing = map.dataChannel(frame, grant->getChannels(0));
        const auto reassigned = map.dataChannel(frame + 4, grant->getChannels(0));
        const auto nextAsc = map.inSubframe(VdeSatSlotFunction::ASC, frame + 4);
        requireBulletin(continuing && reassigned && nextAsc, "Missing mapped retention or reuse opportunities");
        at(clock.atSlot(continuing->first) - lead, [this, original] { transmit(original, 25, "interfering"); });
        at(clock.atSlot(nextAsc->first) - lead, [this, grant] {
            requireBulletin(shipApp->segments.size() == 1, "The duplicate produced a second application delivery");
            transmit(grant, 32, "interfering");
        });
        at(clock.atSlot(reassigned->first) - lead, [this, fresh] { transmit(fresh, 25, "interfering"); });
    }

    void intercept(const ITransmission& tx, const Ptr<const VdeSatMessage>& message, bool ship)
    {
        const auto type = message->getMessageType();
        if (scenario == "sharedInterference" && type == 30 && lostControls++ == 0) {
            auto data = makeShared<VdeTerAcknowledgment>();
            data->setSourceId(244000005);
            data->setDestinationId(244001009);
            const auto arrivalOffset = SimTime(3, SIMTIME_MS);
            for (int i = 0; i < 89; i++)
                at(simTime() + arrivalOffset + SimTime(i * 2) / 75, [this, data] { transmitTer(data, 161837500); });
            return;
        }
        if (scenario == "rollover") {
            if (type == 13 && intercepted++ == 0) {
                const VdesSlotClock clock(946684800);
                const auto& map = vessel->getSlotMap();
                const auto frame = map.subframeAt(clock.slotAt(simTime() + VdeSatMac::downlinkLead()));
                for (int i = 1; i < 7; i++) {
                    const auto asc = map.inSubframe(VdeSatSlotFunction::ASC, frame + i);
                    for (int j = 0; j < 6; j++)
                        at(clock.atSlot(asc->first + 15 * j) - SimTime(5, SIMTIME_MS), [this] { transmitShort(); });
                }
            }
            return;
        }
        const auto allocatedCase = scenario == "segmentUplink" || scenario == "segmentDownlink" ||
            scenario == "segmentBroadcast" || scenario == "allocation" || scenario == "retry";
        if (allocatedCase) {
            if (scenario == "segmentDownlink" && variant == 5 && type == 12 && count(downlinks, 12) == 2)
                continueAndReuseDownlink(staticPtrCast<const VdeSatAllocation>(message), tx.getStartTime());
            const auto lostType = scenario == "allocation" ? 12 : scenario == "retry" ? 30 :
                scenario == "segmentBroadcast" && variant == 2 ? 32 :
                scenario == "segmentBroadcast" && variant == 3 && count(downlinks, 12) == 4 ? 12 :
                scenario == "segmentDownlink" && variant == 2 ? 12 :
                scenario == "segmentDownlink" && variant >= 4 ? 29 :
                (scenario == "segmentUplink" && variant == 2) || (scenario == "segmentDownlink" && variant == 3) ? 30 : -1;
            const auto budget = scenario == "allocation" ? 4 : 1;
            if (type == lostType && lostControls < budget) {
                lostControls++;
                if (scenario == "segmentBroadcast") {
                    auto receiver = check_and_cast<IRadio *>(getParentModule()->getSubmodule("vessel")->
                        getSubmodule("satRadio")->getSubmodule("receiver"));
                    const auto arrival = medium->getArrival(receiver, &tx);
                    at(arrival->getStartTime() - SimTime::fromRaw(1), [receiver] { receiver->setRadioMode(IRadio::RADIO_MODE_OFF); });
                    at(arrival->getEndTime() + SimTime::fromRaw(1), [receiver] { receiver->setRadioMode(IRadio::RADIO_MODE_RECEIVER); });
                    return;
                }
                const auto mode = type == 12 ? 32 : type == 29 ? 20 : ship ? 21 : 25;
                at(simTime() + SimTime::fromRaw(1), [this, message, mode, ship] {
                    transmit(message, mode, ship ? "uplink" : "interfering");
                });
            }
            return;
        }
        if (variant == 0)
            return;
        if (scenario == "quota" && type == 23 && count(uplinks, 23) == 3) {
            const auto time = variant == 2 ? tx.getStartTime() + SimTime(1, SIMTIME_MS) : tx.getEndTime() + SimTime(1, SIMTIME_MS);
            at(time, [this] { operateVessel(variant == 2 ? static_cast<LifecycleOperation *>(new ModuleCrashOperation()) :
                                                               static_cast<LifecycleOperation *>(new ModuleStopOperation())); });
            at(time + SimTime(1), [this] { operateVessel(new ModuleStartOperation()); });
            return;
        }
        const auto target = scenario == "uplink" ? 34 : scenario == "downlink" ? 36 : scenario == "paging" && variant == 1 ? 21 : -1;
        if (type != target || intercepted != 0)
            return;
        intercepted++;
        const auto mode = ship ? 20 : 32;
        at(simTime() + SimTime::fromRaw(1), [this, message, mode] { transmit(message, mode, mode == 20 ? "uplink" : "interfering"); });
        if (target != 21 && variant != 1) {
            const VdesSlotClock clock(946684800);
            const auto& map = vessel->getSlotMap();
            const auto slot = clock.slotAt(simTime() + (ship ? SIMTIME_ZERO : VdeSatMac::downlinkLead()));
            const auto offset = scenario == "uplink" ? (variant == 2 ? 1 : 0) : (variant == 2 ? 2 : 1);
            const auto block = map.inSubframe(ship ? VdeSatSlotFunction::RAC : VdeSatSlotFunction::ASC, map.subframeAt(slot) + offset);
            const auto stride = ship ? 5 : 15;
            const auto final = block->first + (block->length / stride - 1) * stride;
            auto ack = makeShared<VdeSatShortAck>(*staticPtrCast<const VdeSatShortAck>(message));
            ack->setNack(0, variant == 3);
            at(clock.atSlot(final) - (ship ? SIMTIME_ZERO : VdeSatMac::downlinkLead()), [this, ack, mode] { transmit(ack, mode); });
        }
    }

  protected:
    using cListener::finish;
    using cListener::receiveSignal;
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }

    virtual void initialize(int stage) override
    {
        if (stage != INITSTAGE_LAST)
            return;
        auto network = getParentModule();
        auto ship = network->getSubmodule("vessel");
        vessel = check_and_cast<VdeSatMac *>(ship->getSubmodule("satMac"));
        coordinator = check_and_cast<VdesTransmissionCoordinator *>(ship->getSubmodule("coordinator"));
        const auto radioMedium = network->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        satelliteReceiver = check_and_cast<const IRadio *>(network->getSubmodule("satellite")->getSubmodule("satRadio")->getSubmodule("receiver"));
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        scenario = par("scenario").stdstringValue();
        variant = par("variant");
        if (scenario != "guard" && scenario != "broadcast" && scenario != "reception") {
            setupAccess();
            return;
        }
        if (scenario == "guard") {
            const VdesSlotClock clock;
            at(clock.atSlot(800), [this] { transmitShort(); });
            at(clock.atSlot(805), [this] { transmitShort(); });
            at(SimTime(22), [this] {
                requireBulletin(observedGuards == 2, "Fixture did not observe both guard-boundary transmissions");
                EV_INFO << "Satellite guard arrival passed\n";
            });
            return;
        }
        if (scenario == "broadcast") {
            const auto disrupted = par("disrupt").boolValue();
            if (disrupted)
                at(SimTime(60394, SIMTIME_MS), [this] { transmitShort(); });
            at(SimTime(63), [this, disrupted] {
                expectSettings(disrupted ? 0 : 1, 0, 12, 3);
                requireBulletin(downlinks.size() == (disrupted ? 1 : 6), "A denied fragment did not abandon its bulletin window");
            });
            at(SimTime(123), [this, disrupted] {
                expectSettings(1, 0, 12, 3);
                const auto prefix = disrupted ? 1 : 6;
                requireBulletin(downlinks.size() == static_cast<size_t>(prefix + 6), "Next BBSC did not send a complete bulletin");
                for (int i = 0; i < 6; i++) {
                    const auto& tx = downlinks[prefix + i];
                    requireBulletin(tx.type == i + 1 && tx.start == SimTime(119998 + i * 400, SIMTIME_MS), "Wrong bulletin fragment or RF opportunity");
                }
                EV_INFO << "Satellite bulletin broadcast passed\n";
            });
            return;
        }
        const auto announce = [this](int nominal, int version, int start, int lifetime, int omitted) {
            const auto fragments = makeBulletin(version, start, lifetime).encode();
            for (int i = 0; i < 6; i++)
                if (i != omitted)
                    at(SimTime(nominal * 1000 - 2 + i * 400, SIMTIME_MS), [this, fragment = fragments[i]] { transmit(fragment, 32); });
        };
        announce(60, 1, 0, 5, -1);
        announce(120, 2, 150, 1, -1);
        announce(180, 3, 180, 4, 3);
        at(SimTime(59), [this] {
            expectSettings(0, 0, 12, 3);
            using Service = IVdesOwnTransmissionState::Service;
            const auto start = SimTime(59998, SIMTIME_MS);
            requireBulletin(!coordinator->canAccess(Service::TER, start, start + SimTime(1, SIMTIME_MS)) &&
                !coordinator->canAccess(Service::ASM, start, start + SimTime(1, SIMTIME_MS)) &&
                coordinator->canAccess(Service::TER, SimTime(63), SimTime(64)), "Discovery BBSC did not exclude local candidates");
        });
        at(SimTime(62398, SIMTIME_MS), [this] { transmit(makeMacControl(1, 2), 32); });
        at(SimTime(122398, SIMTIME_MS), [this] { transmit(makeMacControl(2, 255), 32); });
        at(SimTime(122798, SIMTIME_MS), [this] { transmit(makeMacControl(1, 1, 4), 32); });
        at(SimTime(63), [this] { expectSettings(1, 2); });
        at(SimTime(149), [this] { expectSettings(1, 2); });
        at(SimTime(151), [this] { expectSettings(2, 255); });
        at(SimTime(183), [this] { expectSettings(2, 255); });
        at(SimTime(211), [this] { expectSettings(1, 2); });
        at(SimTime(301), [this] {
            expectSettings(0, 0, 12, 3);
            requireBulletin(terrestrial.size() == 1 && terrestrial.front() >= SimTime(62409, SIMTIME_MS) &&
                terrestrial.front() < SimTime(70), "TER did not defer beyond acquisition and then reach RF");
            EV_INFO << "Satellite bulletin activation and fallback passed\n";
        });
    }

    virtual void handleMessage(cMessage *message) override
    {
        auto action = actions.extract(message);
        delete message;
        action.mapped()();
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        Enter_Method_Silent();
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto packet = tx->getPacket();
        const auto protocol = packet->findTag<PacketProtocolTag>();
        if (protocol && protocol->getProtocol() == &ter::vdeTerProtocol)
            terrestrial.push_back(tx->getStartTime());
        if (!protocol || protocol->getProtocol() != &vdeSatProtocol)
            return;
        const auto band = check_and_cast<const ScalarTransmissionAnalogModel *>(tx->getAnalogModel());
        const auto scripted = std::string(packet->getName()) == "Scripted satellite fixture burst";
        const auto downlinkMode = packet->getDataLength() == B(2640) ? 28 : packet->getDataLength() == B(597) ? 25 : 32;
        const auto uplinkMode = packet->getDataLength() == B(92) ? 21 : 20;
        if (const auto downlink = decodeVdeSatFrame(downlinkMode, *packet)) {
            requireBulletin(band->getCenterFrequency() == Hz(downlinkMode == 28 ? 161837500 : 161912500) &&
                band->getBandwidth() == Hz(downlinkMode == 28 ? 100000 : 50000), "Satellite downlink used the wrong signaling band");
            if (downlinkMode == 28) {
                requireBulletin(tx->getEndTime() - tx->getStartTime() == SimTime(2392, SIMTIME_MS), "Mode 28 RF duration differed");
                sharedData.push_back(tx->getStartTime());
            }
            if (!scripted || !satApp) {
                downlinks.push_back({tx->getStartTime(), downlink->getMessageType(), downlink});
                if (satApp)
                    intercept(*tx, downlink, false);
            }
        }
        else {
            const auto shared = band->getCenterFrequency() == Hz(157262500);
            requireBulletin((shared || band->getCenterFrequency() == Hz(157312500)) && band->getBandwidth() == Hz(50000),
                "Satellite uplink used the wrong signaling band");
            if (!scripted && shipApp) {
                const auto decoded = decodeVdeSatFrame(uplinkMode, *packet);
                requireBulletin(decoded != nullptr, "Invalid VDE-SAT mode-20 frame was transmitted");
                uplinks.push_back({tx->getStartTime(), decoded->getMessageType(), decoded});
                if (shared && uplinkMode == 21)
                    sharedData.push_back(tx->getStartTime());
                if (shared && decoded->getMessageType() == 29) {
                    const auto satellite = getParentModule()->getSubmodule("satellite");
                    const auto receiver = check_and_cast<const IRadio *>(satellite->getSubmodule("satRadio")->getSubmodule("sharedReceiver"));
                    const auto arrival = medium->getArrival(receiver, tx);
                    const auto range = arrival->getStartPosition().distance(tx->getStartPosition());
                    requireBulletin(std::abs((arrival->getStartTime() - tx->getStartTime()).dbl() - range / 299792458) < 1e-10,
                        "Pair-C acknowledgment arrival did not follow one-way propagation");
                    sharedAcks.push_back(tx->getStartTime());
                }
                intercept(*tx, decoded, true);
            }
            if (par("scenario").stdstringValue() == "guard") {
                const VdesSlotClock clock;
                const auto start = clock.slotAt(tx->getStartTime());
                const auto arrival = medium->getArrival(satelliteReceiver, tx);
                const auto legal = start == 800;
                const auto& map = vessel->getSlotMap();
                requireBulletin((legal || start == 805) && std::abs((arrival->getStartTime() - tx->getStartTime()).dbl() - 0.010006922856) < 1e-10 &&
                    map.fits(start, 5, VdeSatSlotFunction::RAC) == legal && map.at(809).function == VdeSatSlotFunction::GUARD &&
                    (arrival->getEndTime() <= clock.atSlot(810) - SimTime(2, SIMTIME_MS)) == legal,
                    "RAC guard or slant-range arrival bound was incorrect");
                observedGuards++;
            }
        }
    }

  public:
    virtual ~VdeSatBulletinProbe()
    {
        for (auto& pending : actions)
            cancelAndDelete(pending.first);
    }
};

Define_Module(VdeSatBulletinProbe);

} // namespace inet::vdes::test

#endif
