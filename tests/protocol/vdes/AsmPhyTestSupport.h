// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMPHYTESTSUPPORT_H
#define __INET_ASMPHYTESTSUPPORT_H

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::vdes::test {

using namespace units::values;
using namespace physicallayer;
using namespace asm_;

class AsmPhyProbe : public cSimpleModule, public cListener
{
  private:
    struct Reception
    {
        int port;
        std::string name;
        bool decoded;
        bool bitError;
    };

    struct Transmission
    {
        simtime_t start;
        simtime_t end;
        Hz frequency;
        Hz bandwidth;
    };

    std::vector<Reception> receptions;
    std::vector<Transmission> transmissions;
    cMessage *step = nullptr;
    int stepIndex = 0;
    bool timing = false;

    void submit(const char *name, int sender, int channel)
    {
        auto msg = makeShared<AsmBroadcastMessage>();
        msg->setSourceId(244001001 + sender);
        msg->setApplicationId(0x0123);
        auto packet = new Packet(name, encodeAsmFrame(msg));
        packet->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
        auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(Hz(channel == 0 ? 161950000 : 162000000));
        band->setBandwidth(Hz(16000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, "sendOut", sender);
    }

    int count(int port, const char *name, bool decoded, bool bitError = false) const
    {
        return std::count_if(receptions.begin(), receptions.end(), [&](const auto& reception) {
            return reception.port == port && reception.name == name &&
                   reception.decoded == decoded && reception.bitError == bitError;
        });
    }

  protected:
    using cListener::finish;

    virtual void initialize() override
    {
        timing = par("timing");
        getParentModule()->getSubmodule("radioMedium")->subscribe(IRadioMedium::signalAddedSignal, this);
        step = new cMessage("scripted burst");
        scheduleAt(SimTime(80, SIMTIME_MS), step);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message != step) {
            auto packet = check_and_cast<Packet *>(message);
            receptions.push_back({packet->getArrivalGate()->getIndex(), packet->getName(),
                decodeAsmFrame(*packet) != nullptr, packet->hasBitError()});
            delete packet;
        }
        else if (timing)
            submit("timing", 0, 0);
        else {
            switch (stepIndex++) {
                case 0:
                    submit("lower", 0, 0);
                    submit("upper", 1, 1);
                    scheduleAt(SimTime(160, SIMTIME_MS), step);
                    break;
                case 1:
                    submit("wanted", 0, 0);
                    // The wanted burst gets the first receive decision. One clean tick
                    // keeps its mean SNIR below threshold under equal-power overlap.
                    scheduleAt(simTime() + SimTime::fromRaw(1), step);
                    break;
                case 2:
                    submit("interferer", 1, 0);
                    scheduleAt(SimTime(240, SIMTIME_MS), step);
                    break;
                case 3:
                    submit("recovery", 0, 0);
                    break;
                default:
                    throw cRuntimeError("Unexpected ASM fixture event");
            }
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *object, cObject *) override
    {
        const auto tx = check_and_cast<const ITransmission *>(object);
        const auto analog = check_and_cast<const ScalarTransmissionAnalogModel *>(tx->getAnalogModel());
        transmissions.push_back({tx->getStartTime(), tx->getEndTime(), analog->getCenterFrequency(), analog->getBandwidth()});
    }

    virtual void finish() override
    {
        if (timing) {
            ASSERT(transmissions.size() == 1);
            const auto& burst = transmissions.front();
            ASSERT(burst.start == SimTime(80, SIMTIME_MS));
            ASSERT(burst.end - burst.start == SimTime(248) / 9600);
            ASSERT(burst.end < SimTime(4 * 60) / 2250);
            ASSERT(burst.frequency == Hz(161950000) && burst.bandwidth == Hz(16000));
            ASSERT(count(0, "timing", true) == 1);
            auto oversized = makeShared<AsmBroadcastMessage>();
            oversized->setPayloadBitsArraySize(281);
            oversized->setChunkLength(b(56 + 16 + 281));
            bool rejected = false;
            try {
                encodeAsmFrame(oversized);
            }
            catch (const cRuntimeError&) {
                rejected = true;
            }
            ASSERT(rejected);
        }
        else {
            ASSERT(transmissions.size() == 5);
            ASSERT(count(0, "lower", true) == 1 && count(1, "upper", true) == 1);
            ASSERT(count(0, "upper", true) == 0 && count(1, "lower", true) == 0);
            ASSERT(count(2, "lower", true) == 0 && count(2, "lower", false, true) == 0);
            ASSERT(count(0, "wanted", false, true) == 1 && count(0, "wanted", true) == 0);
            ASSERT(count(0, "recovery", true) == 1);
        }
        EV << "ASM PHY observations passed\n";
    }

  public:
    virtual ~AsmPhyProbe() { cancelAndDelete(step); }
};

} // namespace inet::vdes::test

#endif
