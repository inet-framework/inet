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
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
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

  public:
    std::vector<std::tuple<uint64_t, VdeServiceResult, simtime_t>> results;
    std::vector<std::tuple<uint32_t, uint32_t, std::vector<uint8_t>>> delivered;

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
};

Define_Module(VdeSatSocketProbe);

class VdeSatBulletinProbe : public cSimpleModule, public cListener, public LifecycleController
{
  private:
    struct Transmission {
        simtime_t start;
        int type;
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
    VdeSatSocketProbe *shipApp = nullptr;
    VdeSatSocketProbe *satApp = nullptr;
    std::string scenario;
    int variant = 0;
    int intercepted = 0;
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
        band->setCenterFrequency(Hz(mode == 20 ? 157312500 : 161912500));
        band->setBandwidth(Hz(50000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, path ? path : mode == 20 ? "uplink" : "downlink");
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
    }

    void intercept(const ITransmission& tx, const Ptr<const VdeSatMessage>& message, bool ship)
    {
        if (variant == 0)
            return;
        const auto type = message->getMessageType();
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
        requireBulletin(band->getBandwidth() == Hz(50000), "Satellite pair A occupied the wrong bandwidth");
        const auto scripted = std::string(packet->getName()) == "Scripted satellite fixture burst";
        if (const auto downlink = decodeVdeSatFrame(32, *packet)) {
            requireBulletin(band->getCenterFrequency() == Hz(161912500), "Satellite bulletin used the wrong signaling band");
            if (!scripted || !satApp) {
                downlinks.push_back({tx->getStartTime(), downlink->getMessageType()});
                if (satApp)
                    intercept(*tx, downlink, false);
            }
        }
        else {
            requireBulletin(band->getCenterFrequency() == Hz(157312500), "Satellite uplink used the wrong signaling band");
            if (!scripted && shipApp) {
                const auto decoded = decodeVdeSatFrame(20, *packet);
                requireBulletin(decoded != nullptr, "Invalid VDE-SAT mode-20 frame was transmitted");
                uplinks.push_back({tx->getStartTime(), decoded->getMessageType()});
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
