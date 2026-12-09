// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESATPHYTESTSUPPORT_H
#define __INET_VDESATPHYTESTSUPPORT_H

#include "inet/applications/ais/AisReporting.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/geometry/common/Wgs84.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
#include "inet/mobility/contract/IMobility.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesModeReq_m.h"
#include "inet/physicallayer/wireless/vdes/VdeSatellitePathLoss.h"

namespace inet::vdes::test {

using namespace units::values;
using namespace physicallayer;
using namespace sat;

class VdeSatPhyProbe : public cSimpleModule, public cListener
{
  private:
    static constexpr double c = 299792458;
    IRadioMedium *medium = nullptr;
    const IRadio *ship = nullptr;
    const IRadio *satellite = nullptr;
    cMessage *action = nullptr;
    cMessage *jam = nullptr;
    std::string scenario;
    int variant = 0;
    int step = 0;
    int decodedUplink = 0;
    int decodedDownlink = 0;
    std::vector<std::pair<simtime_t, double>> uplinks;
    std::vector<std::pair<simtime_t, double>> downlinks;

    static void require(bool test, const char *description)
    {
        if (!test)
            throw cRuntimeError("%s", description);
    }

    Ptr<VdeSatShortUplink> shortData() const
    {
        auto value = makeShared<VdeSatShortUplink>();
        value->setSourceId(244001001);
        value->setDestinationId(0x10203040);
        value->setData(0x5a);
        return value;
    }

    Ptr<VdeSatSbbStart> boardStart() const
    {
        auto board = makeShared<VdeSatSbbStart>();
        board->setSatelliteId(7);
        board->setPrimaryNetworkId(29);
        board->setRoamingNetworkId(8);
        board->setVersion(0x0123);
        board->setStartSeconds(0x01020304);
        board->setLifetimeMinutes(12);
        board->setBackupFrequency(2226);
        board->setMaximumUplinkKilobytes(4);
        board->setTotalBytes(170);
        for (size_t i = 0; i < board->getCertificateArraySize(); i++)
            board->setCertificate(i, i + 1);
        return board;
    }

    void transmit(uint8_t mode, const char *gateName, const char *name)
    {
        const auto bytes = mode == 20 ? encodeVdeSatFrame(mode, shortData()) : encodeVdeSatFrame(mode, boardStart());
        auto packet = new Packet(name, bytes);
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeSatProtocol);
        packet->addTag<VdesModeReq>()->setLinkId(mode);
        const auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(Hz(mode == 20 ? 157312500 : 161912500));
        band->setBandwidth(Hz(50000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, gateName);
    }

    void checkVectors() const
    {
        const std::vector<uint8_t> uplink{0x17, 0x0e, 0x8b, 0x28, 0xe9, 0x10, 0x20, 0x30, 0x40, 0x5a, 0xa3, 0x85};
        const std::vector<uint8_t> downlink{0x01, 0x07, 0x1d, 0x08, 0x01, 0x23, 0x01, 0x02, 0x03, 0x04, 0x00, 0x0c,
            0x20, 0x08, 0xb2, 0x00, 0x04, 0x00, 0x00, 0xaa, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
            0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0x23, 0xb0, 0x59, 0xba, 0x85};
        require(encodeVdeSatFrame(20, shortData())->getBytes() == uplink &&
            encodeVdeSatFrame(32, boardStart())->getBytes() == downlink, "Satellite PHY wire or CRC disagreed with the independent vector");
        auto bad = downlink;
        bad.back() ^= 1;
        const Packet corrupt("Bad board CRC", makeShared<BytesChunk>(bad));
        require(!decodeVdeSatFrame(32, corrupt) && !decodeVdeSatFrame(20, corrupt), "An invalid satellite block passed decode");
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
        scenario = par("scenario").stdstringValue();
        variant = par("variant");
        auto radioMedium = network->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        ship = check_and_cast<const IRadio *>(network->getSubmodule("shipRadio")->getSubmodule("receiver"));
        satellite = check_and_cast<const IRadio *>(network->getSubmodule("satellite")->getSubmodule("satRadio")->getSubmodule("receiver"));
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        action = new cMessage("Send satellite PHY fixture burst");
        jam = new cMessage("Interfere with satellite downlink");
        checkVectors();
        if (scenario == "timing" || scenario == "interference")
            scheduleAt(SimTime(scenario == "timing" && variant == 1 ? 60 : 10) - SimTime(2, SIMTIME_MS), action);
        else
            scheduleAt(SimTime(2), action);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message == jam) {
            transmit(32, "interfering", "SAT interferer");
            return;
        }
        if (message != action) {
            const std::unique_ptr<Packet> packet(check_and_cast<Packet *>(message));
            if (packet->hasBitError())
                return;
            const auto uplink = packet->arrivedOn("atSatellite");
            const auto decoded = decodeVdeSatFrame(uplink ? 20 : 32, *packet);
            require(decoded && decoded->getMessageType() == (uplink ? 23 : 1), "Satellite receiver decoded the wrong logical block");
            if (uplink)
                decodedUplink++;
            else
                decodedDownlink++;
            return;
        }
        const auto index = step++;
        if (scenario == "timing") {
            if (index == 0) {
                transmit(32, "downlink", "SAT board");
                scheduleAt(SimTime(variant == 1 ? 60 : 10), action);
            }
            else
                transmit(20, "uplink", "SAT uplink");
        }
        else if (scenario == "interference") {
            transmit(32, "downlink", "SAT board");
            if (index == 0) {
                scheduleAt(simTime() + SimTime::fromRaw(1), jam);
                scheduleAt(SimTime(20) - SimTime(2, SIMTIME_MS), action);
            }
        }
        else {
            if (scenario == "propagation" && variant == 1) {
                const auto reporting = check_and_cast<ais::AisReporting *>(getParentModule()->getSubmodule("vessel")->getSubmodule("reporting"));
                const auto motion = reporting->getMotion();
                require(std::abs(motion.course - 90) < 1e-8 && std::abs(motion.speedKnots - 10. * 3600 / 1852) < 1e-8 &&
                    motion.latitude == 0 && motion.longitude > 0, "AIS reporting did not use the shared ECEF frame");
            }
            transmit(20, "uplink", "SAT uplink");
            if (scenario == "visibility" && variant == 2 && index == 0)
                scheduleAt(SimTime(9), action);
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        Enter_Method_Silent();
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto packet = tx->getPacket();
        const auto protocol = packet->findTag<PacketProtocolTag>();
        if (!protocol || protocol->getProtocol() != &vdeSatProtocol || strcmp(packet->getName(), "SAT interferer") == 0)
            return;
        const auto uplink = strcmp(packet->getName(), "SAT uplink") == 0;
        const auto receiver = uplink ? satellite : ship;
        const auto arrival = medium->getArrival(receiver, tx);
        const auto reception = medium->getReception(receiver, tx);
        const auto analog = check_and_cast<const ScalarReceptionAnalogModel *>(reception->getAnalogModel());
        const auto distance = arrival->getStartPosition().distance(tx->getStartPosition());
        const auto delay = arrival->getStartTime() - tx->getStartTime();
        const auto length = tx->getEndTime() - tx->getStartTime();
        const auto expectedDuration = uplink ? SimTime(263) / 2100 : SimTime(1645) / 4200;
        require(length == expectedDuration && length < (uplink ? SimTime(5) : SimTime(15)) / 37.5 &&
            analog->getBandwidth() == Hz(50000) && analog->getCenterFrequency() == Hz(uplink ? 157312500 : 161912500),
            "RF duration or band disagreed with the satellite PHY tables");
        require(std::abs(delay.dbl() - distance / c) < 1e-10, "Satellite path applied propagation incorrectly");
        const auto power = analog->getPower().get();
        if (power > 0) {
            const auto factor = c / (4 * M_PI * analog->getCenterFrequency().get() * distance);
            require(std::abs(power / (12.5 * factor * factor) - 1) < 1e-9, "Satellite power disagreed with independent Friis loss");
        }
        if (scenario == "timing")
            require(std::abs(arrival->getStartTime().dbl() - ((variant == 1 ? 60 : 10) + (uplink ? 0.002001384571 : 0.000001384571))) < 1e-9,
                "The 600 km timing anchor did not match the nominal lead and actual propagation");
        if (scenario == "visibility" && variant == 2 && simTime() == SimTime(2)) {
            const auto position = arrival->getStartPosition();
            require(std::abs(position.x - (6978137. - 610000. * 2 / 6)) < 1e-8 &&
                std::abs(position.y - 2600000. * 2 / 6) < 1e-8, "Prescribed ECEF samples were not interpolated");
        }
        (uplink ? uplinks : downlinks).emplace_back(delay, power);
    }

    virtual void finish() override
    {
        if (scenario == "timing")
            require(decodedUplink == 1 && decodedDownlink == 1, "Sat PHY timing exchange did not decode at both ends");
        else if (scenario == "propagation")
            require(decodedUplink == 1 && uplinks.size() == 1 && uplinks.front().second > 0, "A clear propagation path did not decode");
        else if (scenario == "interference")
            require(downlinks.size() == 2 && decodedDownlink == 1, "Overlapping satellite RF did not cause one loss and recovery");
        else if (variant == 2)
            require(uplinks.size() == 2 && uplinks.front().second > 0 && uplinks.back().second == 0 && decodedUplink == 1,
                "Visibility did not change across the prescribed trajectory");
        else if (variant == 0)
            require(uplinks.size() == 1 && uplinks.front().second > 0 && decodedUplink == 1, "The inclusive 3000 km range did not decode");
        else
            require(uplinks.size() == 1 && uplinks.front().second == 0 && decodedUplink == 0,
                "An out-of-range or blocked satellite path retained received power");
        EV << "VDE-SAT PHY observations passed\n";
    }

  public:
    virtual ~VdeSatPhyProbe()
    {
        cancelAndDelete(action);
        cancelAndDelete(jam);
    }
};

Define_Module(VdeSatPhyProbe);

} // namespace inet::vdes::test

#endif
