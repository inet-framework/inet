// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMACCESSTESTSUPPORT_H
#define __INET_ASMACCESSTESTSUPPORT_H

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/ais/AisMessage_m.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/linklayer/vdes/asm/AsmMac.h"
#include "inet/linklayer/vdes/asm/AsmSocket.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::vdes::test {

using namespace units::values;
using namespace physicallayer;
using namespace asm_;

class FixtureAsmMac : public AsmMac
{
  private:
    unsigned draws = 0;

  protected:
    virtual double drawAccessProbability() override
    {
        if (par("scenario").stdstringValue() != "ratdma")
            return 0;
        const auto pattern = par("accessPattern").intValue();
        const auto attempt = draws++;
        if (pattern == 1)
            return attempt < 8 ? 99 : 0;
        if (pattern == 2 && attempt == 0)
            return 13;
        if (pattern == 3)
            return 0;
        if (attempt == 0)
            return 99;
        return attempt == 1 ? 23.4375 : 0;
    }

    virtual bool isCandidateFree(int channel, int64_t slot) const override
    {
        if (par("scenario").stdstringValue() == "ratdma") {
            const auto pattern = par("accessPattern").intValue();
            const auto changed = simTime() >= VdesSlotClock().atSlot(2486);
            if (pattern >= 2 && slot == 2486 && changed)
                return false;
            if (pattern == 2 && slot == 2494 && changed)
                return true;
            return (slot >= 2250 && slot < 2257) || (slot >= 2486 && slot < 2494) ||
                   (slot >= 2721 && slot < 2729);
        }
        if (par("scenario").stdstringValue() == "channel" && channel == 0 && slot >= 2325)
            return false;
        return AsmMac::isCandidateFree(channel, slot);
    }
};

Define_Module(FixtureAsmMac);

class AsmAccessProbe : public cSimpleModule, public cListener
{
  private:
    struct Endpoint : AsmSocket::Callback
    {
        AsmSocket socket;
        std::vector<std::pair<uint64_t, AsmServiceResult>> outcomes;
        std::vector<Ptr<const Chunk>> deliveries;

        virtual void socketBound(AsmServiceResult result) override { ASSERT(result == ASM_SUCCESS); }
        virtual void socketClosed() override {}
        virtual void broadcastCompleted(uint64_t id, AsmServiceResult result) override { outcomes.emplace_back(id, result); }
        virtual void broadcastReceived(const Packet& packet) override { deliveries.push_back(packet.peekData()); }
    };

    struct Sent
    {
        simtime_t start;
        simtime_t end;
        Hz frequency;
        Ptr<const AsmBroadcastMessage> frame;
    };

    std::array<Endpoint, 2> endpoints;
    std::vector<Sent> sent;
    std::string scenario;
    cMessage *action = nullptr;
    int loadSlots = 0;
    int loadSent = -2;

    void submitScripted(int channel = 0, W power = W(12.5), bool corrupt = false)
    {
        auto msg = makeShared<AsmBroadcastMessage>();
        msg->setSourceId(244001003);
        msg->setApplicationId(0x0123);
        auto block = encodeAsmFrame(msg);
        if (corrupt) {
            auto bytes = block->getBytes();
            bytes.back() ^= 1;
            block = makeShared<BytesChunk>(bytes);
        }
        auto packet = new Packet("Scripted ASM", block);
        packet->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
        auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(Hz(channel == 0 ? 161950000 : 162000000));
        band->setBandwidth(Hz(16000));
        packet->addTag<SignalPowerReq>()->setPower(power);
        send(packet, "scriptedOut");
    }

  protected:
    using cListener::finish;

    virtual void initialize() override
    {
        scenario = par("scenario").stdstringValue();
        loadSlots = par("loadSlots").intValue();
        getParentModule()->getSubmodule("radioMedium")->subscribe(IRadioMedium::signalAddedSignal, this);
        for (size_t i = 0; i < endpoints.size(); i++) {
            auto& endpoint = endpoints[i];
            endpoint.socket.setOutputGate(gate("appOut", i));
            endpoint.socket.setCallback(&endpoint);
            endpoint.socket.bind();
        }
        action = new cMessage("submit ASM");
        scheduleAt(SimTime(1), action);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message != action) {
            endpoints.at(message->getArrivalGate()->getIndex()).socket.processMessage(message);
            return;
        }
        auto& socket = endpoints[0].socket;
        if (simTime() == SimTime(1)) {
            if (scenario == "delivery") {
                socket.broadcast(0x45ab, {0xaa, 0x55}, 0, SIMTIME_ZERO, 0);
                socket.broadcast(0x1234, {0x87});
                socket.broadcast(0x45ab, {}, 0, SIMTIME_ZERO, 0, 6);
                socket.broadcast(0, std::vector<uint8_t>(36));
            }
            else if (scenario == "queue") {
                socket.broadcast(7, {1});
                socket.broadcast(8, {2});
                socket.broadcast(9, {3}, 1);
                socket.broadcast(10, {4}, 2, SimTime(1.25));
                scheduleAt(SimTime(3.1), action);
            }
            else if (scenario == "entry") {
                socket.broadcast(11, {});
                socket.broadcast(12, {}, 0, SimTime(2));
                scheduleAt(SimTime(3), action);
            }
            else if (scenario == "quiet" && loadSlots == 0) {
                for (int i = 0; i < 51; i++)
                    socket.broadcast(16 + i, {});
            }
            else {
                socket.broadcast(13, {});
                if (scenario == "channel" || scenario == "quiet")
                    socket.broadcast(14, {});
                if (scenario == "channel")
                    socket.broadcast(15, {});
                if (scenario == "quiet")
                    scheduleAt(SimTime(39), action);
            }
        }
        else if (scenario == "quiet") {
            if (loadSent == -2) {
                submitScripted(0, W(1e-12));
                scheduleAt(SimTime(39.1), action);
            }
            else if (loadSent == -1) {
                submitScripted(1);
                scheduleAt(SimTime(40), action);
            }
            else {
                submitScripted(0, W(12.5), loadSent == 0);
                if (loadSent + 1 < loadSlots)
                    scheduleAt(VdesSlotClock().atSlot(1500 + loadSent + 1), action);
            }
            loadSent++;
        }
        else if (scenario == "queue" && simTime() == SimTime(3.1)) {
            socket.destroy();
            socket.bind();
            scheduleAt(SimTime(4), action);
        }
        else if (scenario == "queue") {
            socket.broadcast(7, {1});
            socket.broadcast(8, {2});
            socket.broadcast(9, {3}, 1);
        }
        else
            submitScripted();
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *object, cObject *) override
    {
        const auto tx = check_and_cast<const ITransmission *>(object);
        const auto packet = tx->getPacket();
        if (packet == nullptr || !packet->isName("ASM broadcast"))
            return;
        const auto analog = check_and_cast<const ScalarTransmissionAnalogModel *>(tx->getAnalogModel());
        const auto frame = decodeAsmFrame(*packet);
        ASSERT(frame);
        sent.push_back({tx->getStartTime(), tx->getEndTime(), analog->getCenterFrequency(), frame});
    }

    virtual void finish() override
    {
        ASSERT(!sent.empty() && sent.front().start >= SimTime(60));
        const auto& from = endpoints[0];
        const auto& to = endpoints[1];
        if (scenario == "delivery") {
            ASSERT(sent.size() == 2 && sent[0].frame->getMessageId() == 0 && sent[1].frame->getApplicationId() == 0x1234);
            ASSERT(sent[0].frame->getPayloadBitsArraySize() == 72);
            ASSERT(to.deliveries.size() == 2 && from.outcomes.size() == 4);
            const auto inner = dynamicPtrCast<const ais::AisBinaryBroadcast>(to.deliveries.front());
            ASSERT(inner && inner->getDac() == (0x45ab >> 6) && inner->getFi() == (0x45ab & 63));
            ASSERT(inner->getApplicationData(0) == 0xaa && inner->getApplicationData(1) == 0x55);
            ASSERT(std::count_if(from.outcomes.begin(), from.outcomes.end(), [](const auto& pair) { return pair.second == ASM_SUCCESS; }) == 2);
        }
        else if (scenario == "ratdma") {
            const std::array<int, 4> expected{2487, 2721, 2488, 2721};
            ASSERT(sent.size() == 1 && sent.front().start == VdesSlotClock().atSlot(expected.at(par("accessPattern").intValue())));
        }
        else if (scenario == "channel") {
            ASSERT(sent.size() == 3 && sent[0].frequency == Hz(161950000) && sent[1].frequency == Hz(162000000));
            ASSERT(sent[2].frequency == Hz(162000000) && sent[2].start - sent[1].end >= SimTime(235 * 60) / 2250);
        }
        else if (scenario == "quiet") {
            if (loadSlots == 0) {
                ASSERT(sent.size() == 51 && from.outcomes.size() == 51);
                for (const auto& event : sent)
                    ASSERT(event.frequency == Hz(161950000));
                const auto deadline = sent[0].start + SimTime(60);
                ASSERT(sent[49].start < deadline && sent[50].start >= deadline);
            }
            else {
                const std::map<int, int> expected{{224, 1}, {225, 2}, {675, 2}, {676, 3}};
                ASSERT(sent.size() == 2 && loadSent == loadSlots);
                const auto deadline = sent[0].end + SimTime(expected.at(loadSlots));
                ASSERT(sent[1].start >= deadline && sent[1].start < deadline + SimTime(60) / 2250);
            }
        }
        else if (scenario == "entry") {
            ASSERT(sent.size() == 1 && sent[0].frame->getApplicationId() == 11);
            ASSERT(to.deliveries.size() == 2 && from.outcomes.size() == 2);
            ASSERT(from.outcomes.front().second == ASM_EXPIRED);
        }
        else if (scenario == "queue") {
            ASSERT(sent.size() == 3 && from.outcomes.size() == 7 && sent[0].start >= SimTime(63));
            ASSERT(sent[0].frame->getApplicationId() == 9 && sent[1].frame->getApplicationId() == 7 && sent[2].frame->getApplicationId() == 8);
            ASSERT(from.outcomes.front().second == ASM_EXPIRED);
            for (size_t i = 1; i < 4; i++)
                ASSERT(from.outcomes[i].second == ASM_INTERRUPTED);
            for (size_t i = 4; i < from.outcomes.size(); i++)
                ASSERT(from.outcomes[i].second == ASM_SUCCESS);
        }
        EV << "ASM access observations passed\n";
    }

  public:
    virtual ~AsmAccessProbe() { cancelAndDelete(action); }
};

Define_Module(AsmAccessProbe);

} // namespace inet::vdes::test

#endif
