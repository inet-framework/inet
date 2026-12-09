// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ASMDELIVERYTESTSUPPORT_H
#define __INET_ASMDELIVERYTESTSUPPORT_H

#include "inet/common/ModuleAccess.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/linklayer/vdes/asm/AsmMac.h"
#include "inet/linklayer/vdes/asm/AsmSocket.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet::vdes::test {

using namespace units::values;
using namespace physicallayer;
using namespace asm_;

class DeliveryFixtureMac : public AsmMac
{
  private:
    int blockZeroCount = 0;
    bool firstAckDropped = false;
    bool firstRetryDropped = false;

  protected:
    virtual double drawAccessProbability() override { return 0; }

    virtual void handleMessageWhenUp(cMessage *message) override
    {
        const auto packet = dynamic_cast<Packet *>(message);
        if (packet == nullptr || !message->arrivedOn("receiveIn")) {
            AsmMac::handleMessageWhenUp(message);
            return;
        }
        const auto scenario = par("drop").stdstringValue();
        const auto variant = par("variant").intValue();
        bool drop = false;
        if (const auto ack = dynamicPtrCast<const AsmAcknowledgment>(decodeAsmDeliveryFrame(*packet))) {
            if (scenario == "individual" && ack->getSessionId() == 0 && !firstAckDropped) {
                drop = true;
                firstAckDropped = true;
            }
            else if (scenario == "scheduledAck")
                drop = true;
        }
        else if (const auto frame = decodeAsmMitdmaFrame(*packet)) {
            const auto block = frame->getBlockId();
            if (scenario == "selective" && frame->getMessageId() == 3) {
                if (!frame->getRetransmit())
                    drop = block == 0 || (variant == 1 && block == 2);
                else if (variant == 1 && block == 2 && !firstRetryDropped) {
                    drop = true;
                    firstRetryDropped = true;
                }
            }
            else if (scenario == "repeat" && frame->getMessageId() == 1) {
                if (block == 0)
                    blockZeroCount++;
                drop = blockZeroCount == 1 && (variant == 1 || block == 0);
            }
            else if (scenario == "allowance" && frame->getMessageId() == 3)
                drop = block != 7;
        }
        if (drop)
            delete message;
        else
            AsmMac::handleMessageWhenUp(message);
    }
};

Define_Module(DeliveryFixtureMac);

class AsmDeliveryProbe : public cSimpleModule, public cListener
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

    struct AirFrame
    {
        int64_t slot;
        Hz frequency;
        simtime_t start;
        simtime_t end;
        Ptr<const AsmMitdmaMessage> scheduled;
        Ptr<const AsmDeliveryMessage> delivery;
    };

    std::array<Endpoint, 4> endpoints;
    std::vector<AirFrame> addressedBursts;
    std::vector<AirFrame> acknowledgments;
    std::vector<AirFrame> otherBursts;
    std::string scenario;
    int variant = 0;
    cMessage *action = nullptr;
    IRadioMedium *medium = nullptr;
    VdesSlotClock clock;
    std::vector<uint8_t> payload;
    static constexpr uint32_t sender = 244001001;
    static constexpr uint32_t receiver = 244001002;

    template<typename Message>
    static void verifyPayload(const Message& received, uint16_t identifier, const std::vector<uint8_t>& data)
    {
        ASSERT(received.getApplicationId() == identifier);
        ASSERT(received.getPayloadBitsArraySize() == data.size() * 8);
        for (size_t i = 0; i < received.getPayloadBitsArraySize(); i++)
            ASSERT(received.getPayloadBits(i) == bool(data[i / 8] & (0x80 >> (i % 8))));
    }

    void verifyScheduledReplies() const
    {
        for (const auto& data : addressedBursts) {
            const auto frame = data.scheduled;
            if (frame->getMessageId() != 3 || frame->getBlockCounter() > 3)
                continue;
            auto returnSlot = data.slot;
            for (size_t i = 0; i < frame->getBlockCounter(); i++)
                returnSlot += frame->getReservations(i).increment;
            const auto reply = std::find_if(acknowledgments.begin(), acknowledgments.end(), [&](const AirFrame& ack) {
                return ack.slot == returnSlot && ack.frequency == data.frequency &&
                       ack.delivery->getSessionId() == frame->getSessionId();
            });
            ASSERT(reply != acknowledgments.end());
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
        scenario = par("scenario").stdstringValue();
        variant = par("variant").intValue();
        auto radioMedium = getParentModule()->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        for (size_t i = 0; i < endpoints.size(); i++) {
            auto& endpoint = endpoints[i];
            endpoint.socket.setOutputGate(gate("appOut", i));
            endpoint.socket.setCallback(&endpoint);
            endpoint.socket.bind();
        }
        action = new cMessage("submit ASM delivery");
        scheduleAt(SimTime(59), action);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message != action) {
            endpoints.at(message->getArrivalGate()->getIndex()).socket.processMessage(message);
            return;
        }
        auto& socket = endpoints[0].socket;
        const size_t size = scenario == "allowance" ? 1400 : (scenario == "retries" ? 330 : 65);
        payload.resize(size);
        for (size_t i = 0; i < size; i++)
            payload[i] = i % 251;
        if (scenario == "individual") {
            socket.sendAddressed(receiver, 0x5bc0, {0xaa, 0x55});
            socket.sendAddressed(receiver, 0x31c8, payload, true);
        }
        else if (scenario == "geographic") {
            AsmGeographicArea area;
            area.west = variant == 0 ? 2640 : 107999;
            area.east = variant == 0 ? 2700 : -107999;
            area.south = 31140;
            area.north = 31260;
            socket.sendGeographic(area, 0x2700, {0xa5});
        }
        else if (scenario == "repeat")
            socket.scheduledBroadcast(0x1082, payload, 0, SIMTIME_ZERO, false, false, true);
        else
            socket.sendAddressed(receiver, 0x31c8, payload, true);
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto packet = tx->getPacket();
        const auto analog = check_and_cast<const ScalarTransmissionAnalogModel *>(tx->getAnalogModel());
        AirFrame air{clock.slotAt(tx->getStartTime()), analog->getCenterFrequency(), tx->getStartTime(),
            tx->getEndTime(), decodeAsmMitdmaFrame(*packet), decodeAsmDeliveryFrame(*packet)};
        if (air.scheduled)
            addressedBursts.push_back(air);
        else if (air.delivery && air.delivery->getMessageId() == 5) {
            ASSERT(packet->peekAtFront<BytesChunk>(B(1))->getByte(0) == 5);
            acknowledgments.push_back(air);
        }
        else if (air.delivery)
            otherBursts.push_back(air);
    }

    virtual void finish() override
    {
        const auto& deliveries = endpoints[1].deliveries;
        const auto& outcomes = endpoints[0].outcomes;
        if (scenario == "geographic") {
            ASSERT(otherBursts.size() == 1 && acknowledgments.empty());
            ASSERT(outcomes.size() == 1 && outcomes.front().second == ASM_SUCCESS);
            ASSERT(deliveries.size() == 1 && endpoints[2].deliveries.size() == 1 && endpoints[3].deliveries.empty());
            const auto delivered = dynamicPtrCast<const AsmGeographicMessage>(deliveries.front());
            ASSERT(delivered);
            verifyPayload(*delivered, 0x2700, {0xa5});
            EV << "ASM delivery observations passed\n";
            return;
        }
        if (scenario == "repeat") {
            ASSERT(deliveries.size() == 1 && outcomes.size() == 1 && outcomes.front().second == ASM_SUCCESS);
            ASSERT(otherBursts.empty() && acknowledgments.empty() && addressedBursts.size() == 4);
            const auto& first = addressedBursts.front();
            ASSERT(addressedBursts[2].start <= first.start + SimTime(180));
            for (const auto& air : addressedBursts)
                ASSERT(air.scheduled->getRetransmit() && air.scheduled->getSessionId() == first.scheduled->getSessionId() &&
                       air.frequency == first.frequency);
            verifyPayload(*dynamicPtrCast<const AsmScheduledBroadcastData>(deliveries.front()), 0x1082, payload);
            EV << "ASM delivery observations passed\n";
            return;
        }
        ASSERT(endpoints[2].deliveries.empty() && endpoints[3].deliveries.empty());
        if (scenario == "individual") {
            ASSERT(otherBursts.size() == 2 && acknowledgments.size() == 3 && deliveries.size() == 3);
            ASSERT(outcomes.size() == 2 && outcomes[0].first == 2 && outcomes[0].second == ASM_SUCCESS);
            ASSERT(outcomes[1].first == 1 && outcomes[1].second == ASM_SUCCESS);
            const auto first = dynamicPtrCast<const AsmIndividualMessage>(otherBursts[0].delivery);
            const auto retry = dynamicPtrCast<const AsmIndividualMessage>(otherBursts[1].delivery);
            ASSERT(first && retry && !first->getRetransmit() && retry->getRetransmit());
            ASSERT(first->getSessionId() == retry->getSessionId());
            ASSERT(first->getSessionId() != addressedBursts.front().scheduled->getSessionId());
            ASSERT(otherBursts[1].start >= otherBursts[0].end + SimTime(16));
            ASSERT(otherBursts[0].frequency == otherBursts[1].frequency);
            verifyPayload(*first, 0x5bc0, {0xaa, 0x55});
            verifyScheduledReplies();
        }
        else if (scenario == "allowance") {
            ASSERT(outcomes.size() == 1 && outcomes.front().second == ASM_NO_ACK);
            ASSERT(acknowledgments.size() == 1 && deliveries.empty());
            ASSERT(std::none_of(addressedBursts.begin(), addressedBursts.end(), [](const auto& burst) {
                return burst.scheduled->getRetransmit();
            }));
        }
        else if (variant == 2) {
            ASSERT(acknowledgments.size() == 1 && outcomes.size() == 1 && outcomes.front().second == ASM_NO_ACK);
            ASSERT(deliveries.size() == 1 && addressedBursts.size() == 3);
        }
        else {
            ASSERT(deliveries.size() == 1 && outcomes.size() == 1 && outcomes.front().second == ASM_SUCCESS);
            ASSERT(acknowledgments.size() == (variant == 0 ? 2 : 3));
            const auto firstMask = dynamicPtrCast<const AsmAcknowledgment>(acknowledgments[0].delivery)->getNackMask();
            ASSERT(firstMask == (variant == 0 ? 1 : 5));
            if (variant == 1)
                ASSERT(dynamicPtrCast<const AsmAcknowledgment>(acknowledgments[1].delivery)->getNackMask() == 4);
            ASSERT(dynamicPtrCast<const AsmAcknowledgment>(acknowledgments.back().delivery)->getNackMask() == 0);
            ASSERT(addressedBursts.size() == (variant == 0 ? 4 : 7));
            ASSERT(addressedBursts[3].scheduled->getBlockId() == 0 && addressedBursts[3].scheduled->getRetransmit());
            const auto received = dynamicPtrCast<const AsmScheduledAddressedData>(deliveries.front());
            ASSERT(received && received->getDestinationId() == receiver && received->getRetransmit());
            verifyPayload(*received, 0x31c8, payload);
            verifyScheduledReplies();
        }
        EV << "ASM delivery observations passed\n";
    }

  public:
    virtual ~AsmDeliveryProbe() { cancelAndDelete(action); }
};

Define_Module(AsmDeliveryProbe);

} // namespace inet::vdes::test

#endif
