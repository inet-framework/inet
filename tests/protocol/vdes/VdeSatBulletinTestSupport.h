// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATBULLETINTESTSUPPORT_H
#define __INET_VDESATBULLETINTESTSUPPORT_H

#include <functional>

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
#include "inet/linklayer/vdes/sat/VdeSatMac.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesModeReq_m.h"

namespace inet::vdes::test {

using namespace sat;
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

class VdeSatBulletinProbe : public cSimpleModule, public cListener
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
    std::vector<simtime_t> terrestrial;
    int observedGuards = 0;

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

    void transmit(const Ptr<const VdeSatMessage>& message, int mode)
    {
        auto packet = new Packet("Scripted satellite fixture burst", encodeVdeSatFrame(mode, message));
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeSatProtocol);
        packet->addTag<VdesModeReq>()->setLinkId(mode);
        const auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(Hz(mode == 20 ? 157312500 : 161912500));
        band->setBandwidth(Hz(50000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, mode == 20 ? "uplink" : "downlink");
    }

    void expectSettings(int version, int accessClass, int interval = 13, int quota = 4) const
    {
        const auto board = vessel->getActiveBoard();
        requireBulletin((board ? board->value.start->getVersion() : 0) == version, "Incorrect active satellite bulletin version");
        const auto& control = vessel->getAccessSettings();
        requireBulletin(control.getAccessClass() == accessClass && control.getSelectionInterval() == interval &&
            control.getRacLimit() == quota, "Incorrect satellite MAC control scope or fallback");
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
        const auto scenario = par("scenario").stdstringValue();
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
        if (const auto downlink = decodeVdeSatFrame(32, *packet)) {
            requireBulletin(band->getCenterFrequency() == Hz(161912500), "Satellite bulletin used the wrong signaling band");
            downlinks.push_back({tx->getStartTime(), downlink->getMessageType()});
        }
        else {
            requireBulletin(band->getCenterFrequency() == Hz(157312500), "Satellite uplink used the wrong signaling band");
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
