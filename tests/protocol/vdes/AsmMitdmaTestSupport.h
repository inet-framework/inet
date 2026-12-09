// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMMITDMATESTSUPPORT_H
#define __INET_ASMMITDMATESTSUPPORT_H

#include "AsmAccessTestSupport.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::test {

class AsmMitdmaProbe : public cSimpleModule, public cListener
{
  private:
    struct Endpoint : AsmSocket::Callback
    {
        AsmSocket socket;
        std::vector<std::pair<uint64_t, AsmServiceResult>> outcomes;
        std::vector<Ptr<const AsmScheduledBroadcastData>> deliveries;

        virtual void socketBound(AsmServiceResult result) override { ASSERT(result == ASM_SUCCESS); }
        virtual void socketClosed() override {}
        virtual void broadcastCompleted(uint64_t id, AsmServiceResult result) override { outcomes.emplace_back(id, result); }
        virtual void broadcastReceived(const Packet& packet) override
        {
            if (const auto data = dynamicPtrCast<const AsmScheduledBroadcastData>(packet.peekData()))
                deliveries.push_back(data);
        }
    };

    struct Burst
    {
        int64_t slot;
        int linkId;
        Hz frequency;
        simtime_t end;
        Ptr<const AsmMitdmaMessage> message;
    };

    std::array<Endpoint, 2> endpoints;
    std::vector<Burst> bursts;
    std::string scenario;
    cMessage *action = nullptr;
    cMessage *followup = nullptr;
    int step = 0;
    IRadioMedium *medium = nullptr;
    VdesSlotClock clock;
    std::vector<uint8_t> payload;
    simtime_t ordinaryStart = SIMTIME_ZERO;

    AsmMac *mac(int index) const
    {
        return check_and_cast<AsmMac *>(getParentModule()->getSubmodule("station", index)->getSubmodule("mac"));
    }

    void submitScripted(const Ptr<const Chunk>& chunk, Hz frequency)
    {
        auto packet = new Packet("Scripted MITDMA observation", chunk);
        packet->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
        auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(frequency);
        band->setBandwidth(Hz(16000));
        packet->addTag<SignalPowerReq>()->setPower(W(12.5));
        send(packet, "scriptedOut");
    }

    void injectChainBlock(uint8_t counter, uint8_t block, bool corrupt = false)
    {
        const auto message = makeShared<AsmMitdmaMessage>();
        message->setSessionId(7);
        message->setSourceId(244001003);
        message->setBlockCounter(counter);
        message->setBlockId(block);
        message->setApplicationBitsArraySize(block == 0 ? 24 : 8);
        for (size_t i = 0; i < message->getApplicationBitsArraySize(); i++)
            message->setApplicationBits(i, counter == 1);
        if (counter > 1) {
            AsmMitdmaReservation next;
            next.increment = 30;
            next.slots = 3;
            message->setReservations(0, next);
        }
        auto chunk = encodeAsmMitdmaFrame(block == 0 ? 1 : 3, message);
        if (corrupt) {
            auto bytes = chunk->getBytes();
            bytes.back() ^= 1;
            chunk = makeShared<BytesChunk>(bytes);
        }
        submitScripted(chunk, Hz(162000000));
    }

    static void verifyPayload(const AsmScheduledBroadcastData& received, uint16_t identifier, const std::vector<uint8_t>& data)
    {
        ASSERT(received.getApplicationId() == identifier);
        ASSERT(received.getPayloadBitsArraySize() == data.size() * 8);
        for (size_t i = 0; i < received.getPayloadBitsArraySize(); i++)
            ASSERT(received.getPayloadBits(i) == bool(data[i / 8] & (0x80 >> (i % 8))));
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
        auto radioMedium = getParentModule()->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        for (size_t i = 0; i < endpoints.size(); i++) {
            auto& endpoint = endpoints[i];
            endpoint.socket.setOutputGate(gate("appOut", i));
            endpoint.socket.setCallback(&endpoint);
            endpoint.socket.bind();
        }
        action = new cMessage("submit MITDMA");
        followup = new cMessage("observe MITDMA");
        scheduleAt(scenario == "periodic" ? SimTime(119) : scenario == "expiry" ? SimTime(60) : SimTime(59), action);
    }

    virtual void handleMessage(cMessage *message) override
    {
        auto& socket = endpoints[0].socket;
        if (message == followup) {
            if (scenario == "interrupt") {
                const auto ordinary = makeShared<AsmBroadcastMessage>();
                ordinary->setSourceId(244001004);
                submitScripted(encodeAsmFrame(ordinary), bursts.front().frequency);
            }
            else {
                const auto next = bursts.front().slot + 300;
                ASSERT(mac(1)->isMitdmaExcluded(next));
                ASSERT(!mac(1)->isMitdmaExcluded(next - 1) && !mac(1)->isMitdmaExcluded(next + 1));
            }
            return;
        }
        if (message != action) {
            endpoints.at(message->getArrivalGate()->getIndex()).socket.processMessage(message);
            return;
        }
        const auto index = step++;
        if (scenario == "periodic") {
            socket.scheduledBroadcast(0x7476, {uint8_t(index)}, 0, SIMTIME_ZERO, false, true);
            if (index == 0)
                scheduleAt(SimTime(123), action);
        }
        else if (scenario == "expiry") {
            if (index == 0) {
                injectChainBlock(2, 0);
                scheduleAt(SimTime(60.2), action);
            }
            else if (index == 1) {
                ASSERT(!mac(1)->isMitdmaExcluded(2279));
                for (int i = 2280; i < 2283; i++)
                    ASSERT(mac(1)->isMitdmaExcluded(i));
                ASSERT(!mac(1)->isMitdmaExcluded(2283));
                scheduleAt(clock.atSlot(2280), action);
            }
            else if (index == 2) {
                injectChainBlock(1, 1, true);
                scheduleAt(SimTime(121), action);
            }
            else {
                ASSERT(endpoints[1].deliveries.empty());
                injectChainBlock(1, 0);
            }
        }
        else {
            const auto size = scenario == "interrupt" ? 65 : 520;
            payload.resize(size);
            for (int i = 0; i < size; i++)
                payload[i] = i % 251;
            socket.scheduledBroadcast(0x3c7d, payload, 1, SIMTIME_ZERO, par("coded").boolValue());
            if (scenario == "interrupt")
                socket.broadcast(0x2718, {0xaa});
            else
                socket.scheduledBroadcast(0, std::vector<uint8_t>(3000));
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        Enter_Method_Silent();
        const auto tx = check_and_cast<const ITransmission *>(value);
        if (strcmp(tx->getPacket()->getName(), "ASM broadcast") == 0) {
            ordinaryStart = tx->getStartTime();
            return;
        }
        if (strcmp(tx->getPacket()->getName(), "ASM Message 1") != 0)
            return;
        const auto packet = tx->getPacket();
        const auto analog = check_and_cast<const ScalarTransmissionAnalogModel *>(tx->getAnalogModel());
        const auto linkId = packet->peekAtFront<BytesChunk>(B(1))->getByte(0);
        const auto frame = decodeAsmMitdmaFrame(*packet);
        ASSERT(frame);
        const auto slot = clock.slotAt(tx->getStartTime());
        ASSERT(clock.atSlot(slot) == tx->getStartTime());
        ASSERT(tx->getEndTime() - tx->getStartTime() == getVdesPhyMode(linkId).getDuration());
        if (!bursts.empty()) {
            const auto& prior = bursts.back();
            const auto& next = prior.message->getReservations(0);
            const auto increment = scenario == "periodic" ?
                ((next.increment << 8) | prior.message->getReservations(1).increment) : next.increment;
            ASSERT(prior.slot + increment == slot && prior.frequency == analog->getCenterFrequency());
            if (scenario == "chain")
                ASSERT(next.slots == getVdesPhyMode(linkId).slots && prior.message->getSessionId() == frame->getSessionId());
        }
        else if (scenario == "interrupt")
            scheduleAt(clock.atSlot(slot + frame->getReservations(0).increment) - SimTime(0.001), followup);
        else if (scenario == "periodic")
            scheduleAt(tx->getEndTime() + SimTime(0.001), followup);
        bursts.push_back({slot, linkId, analog->getCenterFrequency(), tx->getEndTime(), frame});
    }

    virtual void finish() override
    {
        const auto& deliveries = endpoints[1].deliveries;
        const auto& outcomes = endpoints[0].outcomes;
        if (scenario == "chain") {
            ASSERT(deliveries.size() == 1 && bursts.size() >= 5 && outcomes.size() == 2);
            ASSERT(outcomes[0].first == 2 && outcomes[0].second == ASM_FRAME_TOO_LONG);
            ASSERT(outcomes[1].first == 1 && outcomes[1].second == ASM_SUCCESS);
            ASSERT(bursts.front().slot / 2250 == bursts.back().slot / 2250);
            ASSERT(bursts.front().message->getBlockCounter() == bursts.size());
            ASSERT(bursts.back().message->getBlockCounter() == 1 && bursts.back().message->getBlockId() + 1 == bursts.size());
            ASSERT(bursts.front().linkId == (par("coded").boolValue() ? 5 : 1));
            ASSERT(bursts[1].linkId == (par("coded").boolValue() ? 7 : 3));
            verifyPayload(*deliveries[0], 0x3c7d, payload);
        }
        else if (scenario == "periodic") {
            ASSERT(deliveries.size() == 2 && bursts.size() == 2 && outcomes.size() == 2);
            ASSERT(bursts.front().slot / 2250 + 1 == bursts.back().slot / 2250);
            ASSERT(bursts[0].message->getBlockCounter() == 0 && bursts[1].message->getBlockCounter() == 0);
            verifyPayload(*deliveries[0], 0x7476, {0});
            verifyPayload(*deliveries[1], 0x7476, {1});
        }
        else if (scenario == "expiry") {
            ASSERT(deliveries.size() == 1 && deliveries.front()->getSessionId() == 7);
            verifyPayload(*deliveries[0], 0xffff, {0xff});
        }
        else {
            ASSERT(bursts.size() == 1 && deliveries.empty() && outcomes.size() == 2);
            ASSERT(outcomes[0].first == 1 && outcomes[0].second == ASM_INTERRUPTED);
            ASSERT(outcomes[1].first == 2 && outcomes[1].second == ASM_SUCCESS);
            ASSERT(ordinaryStart >= bursts.front().end + SimTime(1));
        }
        EV << "ASM MITDMA observations passed\n";
    }

  public:
    virtual ~AsmMitdmaProbe()
    {
        cancelAndDelete(action);
        cancelAndDelete(followup);
    }
};

Define_Module(AsmMitdmaProbe);

} // namespace inet::vdes::test

#endif
