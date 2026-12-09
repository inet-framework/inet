// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERSESSIONTESTSUPPORT_H
#define __INET_VDETERSESSIONTESTSUPPORT_H

#include "VdeTerShortTestSupport.h"
#include "inet/common/lifecycle/LifecycleController.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"

namespace inet::vdes::test {

class VdeTerSessionResponseChannel : public cIdealChannel
{
  private:
    uint32_t vessel = 0;
    int omit = 0;
    int remaining = 0;

  public:
    void configure(uint32_t vessel, int omit, int remaining)
    {
        this->vessel = vessel;
        this->omit = omit;
        this->remaining = remaining;
    }

    virtual Result processMessage(cMessage *message, const SendOptions&, simtime_t) override
    {
        Result result;
        if (remaining == 0)
            return result;
        auto packet = check_and_cast<Packet *>(message);
        const auto messages = decodeVdeTerFrames(*packet);
        if (messages.size() != 2 || messages[0]->getMessageType() != 13 ||
            messages[1]->getMessageType() != 4 ||
            check_and_cast<const VdeTerAcknowledgment *>(messages[0].get())->getDestinationId() != vessel)
            return result;
        remaining--;
        packet->eraseAtFront(packet->getDataLength());
        packet->insertAtFront(encodeVdeTerFrame(17, messages[1 - omit]));
        return result;
    }
};

Define_Channel(VdeTerSessionResponseChannel);

class VdeTerSessionProbe : public cSimpleModule, public cListener, public LifecycleController
{
  private:
    static constexpr uint32_t controller = 244000001;
    static constexpr uint32_t firstVessel = 244001001;
    static constexpr int fragmentCapacity = 215;
    static constexpr int segmentHeader = 4;

    VdesSlotClock clock{VdeTerBulletin::EPOCH};
    VdeTerSocketProbe *shore = nullptr;
    std::array<VdeTerSocketProbe *, 2> ships{};
    cMessage *action = nullptr;
    cMessage *interference = nullptr;
    cMessage *aisConflict = nullptr;
    cMessage *stop = nullptr;
    cMessage *restart = nullptr;
    std::string scenario;
    int variant = 0;
    std::map<std::pair<uint32_t, int64_t>, int> grants;
    std::map<std::pair<uint32_t, int64_t>, int> counts;
    std::map<uint32_t, std::vector<unsigned>> ordinals;
    std::map<std::pair<uint32_t, int64_t>, uint16_t> feedback;
    std::map<std::pair<uint32_t, int64_t>, uint16_t> previousFeedback;
    std::map<std::pair<uint32_t, int64_t>, int64_t> feedbackSlot;
    std::map<std::pair<uint32_t, int64_t>, uint8_t> adaptations;
    int64_t lostFrame = -1;
    int interferenceCount = 0;
    size_t initialLength = 0;
    int actionIndex = 0;
    bool stopped = false;

    static void require(bool test, const char *description)
    {
        if (!test)
            throw cRuntimeError("%s", description);
    }

    static std::vector<uint8_t> payload(size_t size, unsigned seed)
    {
        std::vector<uint8_t> bytes(size);
        for (size_t i = 0; i < bytes.size(); i++)
            bytes[i] = (i * 193 + i / 251 + seed) % 256;
        return bytes;
    }

    void submit(size_t vessel, size_t size, unsigned seed)
    {
        ships[vessel]->submitSegment(controller, payload(size, seed));
    }

    void jam(int64_t frame)
    {
        if (lostFrame < 0)
            lostFrame = frame;
        interferenceCount++;
        scheduleAt(simTime() + SimTime::fromRaw(1), interference);
    }

    void verifyDelivery(uint32_t source, size_t size, unsigned seed) const
    {
        const auto expected = payload(size, seed);
        int matching = 0;
        for (const auto& segment : shore->segments) {
            if (segment->getSourceId() != source || segment->getPayloadArraySize() != size)
                continue;
            require(segment->getDestinationId() == controller, "Wrong original destination");
            for (size_t i = 0; i < expected.size(); i++)
                require(segment->getPayload(i) == expected[i], "Segment changed during reassembly");
            matching++;
        }
        require(matching == 1, "Segment delivery must occur once");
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
        shore = check_and_cast<VdeTerSocketProbe *>(network->getSubmodule("shore")->getSubmodule("terApp"));
        for (size_t i = 0; i < ships.size(); i++)
            ships[i] = check_and_cast<VdeTerSocketProbe *>(network->getSubmodule("ship", i)->getSubmodule("terApp"));
        if (scenario == "ack" && variant >= 2) {
            auto source = network->getSubmodule("ship", 0)->getSubmodule("terRadio")->gate("receiveOut", 2);
            auto destination = source->getNextGate();
            source->disconnect();
            auto channel = check_and_cast<VdeTerSessionResponseChannel *>(cChannelType::get("VdeTerSelectiveResponseLoss")->create("responseLoss"));
            channel->configure(firstVessel, variant == 4 ? 1 : 0, variant == 3 ? 3 : 1);
            source->connectTo(destination, channel);
        }
        network->getSubmodule("radioMedium")->subscribe(IRadioMedium::signalAddedSignal, this);
        action = new cMessage("Submit VDE-TER segment");
        interference = new cMessage("Interfere with VDE-TER burst");
        aisConflict = new cMessage("Submit AIS after the announced fragment count");
        stop = new cMessage("Stop vessel after first data burst");
        restart = new cMessage("Restart vessel before fresh access");
        initialLength = scenario == "fragmentation" ? std::array<size_t, 4>{211, 212, 500, 65535}.at(variant) :
            scenario == "ack" ? 500 : 1200;
        if (scenario == "ack" && variant > 0)
            initialLength = variant == 3 ? 24000 : 5000;
        else if (scenario == "loss" && variant == 3)
            initialLength = 8000;
        scheduleAt(SimTime(5), action);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message == aisConflict) {
            auto report = makeShared<ais::AisClassAPositionReport>();
            report->setMmsi(firstVessel);
            report->setLatitude(31200000);
            report->setLongitude(2700000);
            sendDirect(new Packet("Competing ship AIS", report), getParentModule()->getSubmodule("ship", 0)->getSubmodule("aisMac")->gate("scriptedIn"));
            return;
        }
        if (message == stop || message == restart) {
            std::map<std::string, std::string> parameters;
            LifecycleOperation *operation;
            if (message == restart)
                operation = new ModuleStartOperation();
            else {
                operation = variant == 0 ? static_cast<LifecycleOperation *>(new ModuleStopOperation()) : new ModuleCrashOperation();
                stopped = true;
                scheduleAt(SimTime(61), restart);
            }
            operation->initialize(getParentModule()->getSubmodule("ship", 0), parameters);
            initiateOperation(operation);
            return;
        }
        if (message == interference) {
            auto value = makeShared<VdeTerShortData>();
            value->setSourceId(244001900);
            auto packet = new Packet("Session interferer", encodeVdeTerFrame(17, value));
            packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
            const auto band = packet->addTag<SignalBandReq>();
            band->setCenterFrequency(getVdeTerDataFrequency(VdeTerLeg::LOWER));
            band->setBandwidth(Hz(100000));
            packet->addTag<SignalPowerReq>()->setPower(W(50));
            send(packet, "scriptedOut");
            return;
        }
        if (actionIndex++ == 0) {
            submit(0, initialLength, 17);
            if (scenario == "fragmentation" && variant == 3)
                submit(0, 65536, 31);
            if (scenario == "concurrency")
                submit(1, initialLength + 1, 23);
            if (scenario == "ack" || scenario == "lifecycle")
                scheduleAt(SimTime(75), action);
        }
        else
            submit(0, 700, 41);
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        Enter_Method_Silent();
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto packet = tx->getPacket();
        const auto messages = decodeVdeTerFrames(*packet);
        if (messages.empty())
            return;
        const auto opportunity = getVdeTerOpportunity(VdeTerMap::CONTROLLED_SIMPLEX, clock.slotAt(tx->getStartTime()));
        const auto frame = opportunity.slot.frame;
        for (const auto& message : messages) {
            if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(message))
                grants[{grant->getDestinationId(), frame + grant->getFrameDelay()}] = grant->getTransmitChannel();
            if (const auto fragment = dynamicPtrCast<const VdeTerDataFragment>(message)) {
                const auto key = std::make_pair(fragment->getSourceId(), frame);
                require(opportunity.function == VdeTerSlotFunction::DC && grants.at(key) == opportunity.logicalChannel,
                    "Data was sent outside decoded frame and logical channel");
                const auto position = fragment->getFramePosition();
                const auto count = fragment->getFragmentCount();
                const auto entry = counts.try_emplace(key, count);
                require(count == entry.first->second &&
                    fragment->getMessageType() == (position == 1 ? 74 : position == count ? 76 : 75),
                    "Invalid frame-local fragment envelope");
                const auto length = fragment->getPayloadArraySize();
                const auto bytes = packet->peekDataAsBytes()->getBytes();
                require(length <= fragmentCapacity && bytes[14] == (fragment->getMessageType() == 75 ?
                    position : fragment->getFragmentNumber()), "Wrong fragment wire fields");
                for (size_t i = 1 + 15 + length; i < bytes.size() - 4; i++)
                    require(bytes[i] == 81, "Wrong data padding");
                ordinals[key.first].push_back(fragment->getFragmentNumber());
                if (scenario == "lifecycle" && !stopped && !stop->isScheduled())
                    scheduleAt(tx->getEndTime() + SimTime(1, SIMTIME_US), stop);
                if (scenario == "lifecycle" && stopped)
                    require(simTime() > SimTime(75), "A stopped session sent stale fragments");
                if (scenario == "fragmentation" && variant == 3 && fragment->getFragmentNumber() == 255 && !interferenceCount)
                    jam(frame);
                if (scenario == "ack" && variant == 2 && !interferenceCount)
                    jam(frame);
                if (scenario == "loss" && ((variant == 4 && (lostFrame < 0 || frame == lostFrame)) ||
                    (variant == 3 && fragment->getFragmentNumber() == 0) ||
                    (variant < 3 && !interferenceCount && (variant == 0 ? position == 1 : variant == 1 ? position == count : position == 2))))
                    jam(frame);
                if (scenario == "loss" && variant == 5 && lostFrame < 0) {
                    lostFrame = frame;
                    scheduleAt(clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame, opportunity.slot.tdmaChannel,
                        opportunity.slot.frameSlot + 1)), aisConflict);
                }
            }
            if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message)) {
                require(opportunity.function == VdeTerSlotFunction::DSCH, "Data ACK was sent outside DSCH");
                feedback[{ack->getDestinationId(), frame}] = ack->getNackMask(2);
                previousFeedback[{ack->getDestinationId(), frame}] = ack->getNackMask(1);
                feedbackSlot[{ack->getDestinationId(), frame}] = clock.slotAt(tx->getStartTime());
                adaptations[{ack->getDestinationId(), frame}] = ack->getAdaptation();
                if (scenario == "ack") {
                    if (variant < 2 && !interferenceCount)
                        jam(frame);
                    if (lostFrame < 0)
                        lostFrame = frame;
                }
                if (scenario == "loss" && variant < 3 && frame == lostFrame)
                    require(messages.size() == 2 && dynamicPtrCast<const VdeTerResourceAllocation>(messages[1]),
                        "A selective retry requires a renewal in the same DSCH");
            }
        }
    }

    virtual void finish() override
    {
        const auto& results = ships[0]->outcomes;
        if (scenario == "fragmentation") {
            require(results.at(1).first == VDE_SUCCESS, "Allocated transfer did not complete");
            verifyDelivery(firstVessel, initialLength, 17);
            if (variant == 3) {
                require(results.at(2).first == VDE_FRAME_TOO_LONG, "Oversize segment was not rejected");
                const auto& wire = ordinals.at(firstVessel);
                const auto gap = std::find(wire.begin(), wire.end(), 255);
                require(gap != wire.end() && std::distance(gap, wire.end()) > 3 && gap[1] == 0 && gap[2] == 1 &&
                    std::find(gap + 1, wire.end(), 255) != wire.end(), "Missing ordinal 255 did not span the wire wrap");
            }
        }
        else if (scenario == "loss") {
            const auto key = std::make_pair(firstVessel, lostFrame);
            if (variant < 3 || variant == 5) {
                const auto bit = variant == 0 ? 1u : variant == 1 ? (1u << (counts.at(key) - 1)) : 2u;
                require(feedback.at(key) == bit && results.at(1).first == VDE_SUCCESS, "Selective retry did not recover");
                verifyDelivery(firstVessel, initialLength, 17);
            }
            else {
                require(results.at(1).first == VDE_NO_ACK && shore->segments.empty(), "Incomplete transfer was not discarded");
                if (variant == 4)
                    require(feedback.count(key) == 0 && counts.size() == 1, "An entirely lost row authorized another row");
                else
                    require(adaptations.rbegin()->second == 3, "Retry exhaustion did not end the transfer");
            }
        }
        else if (scenario == "ack") {
            const simtime_t margin = getParentModule()->getSubmodule("ship", 0)->getSubmodule("terMac")->par("maximumArrivalMargin");
            const auto exact = clock.atSlot(VdeTerSlot::toAbsoluteSlot(lostFrame + 3, 0, 0)) + margin;
            require(results.at(2).first == VDE_SUCCESS, "A fresh request did not recover after the first transfer");
            if (variant == 2) {
                require(results.at(1).first == VDE_SUCCESS && previousFeedback.at({firstVessel, lostFrame + 1}) == 1,
                    "The next actual ACK did not recover position zero from the older row");
                verifyDelivery(firstVessel, initialLength, 17);
            }
            else if (variant == 4) {
                const auto deadline = clock.atSlot(feedbackSlot.at({firstVessel, lostFrame}) + 1) + margin;
                require(results.at(1).first == VDE_NO_ACK && results.at(1).second == deadline && counts.size() == 2 &&
                    shore->segments.size() == 1, "An ACK without its required grant did not terminate after DSCH");
            }
            else {
                require(results.at(1).first == VDE_NO_ACK && results.at(1).second == exact &&
                    counts.size() == (variant == 3 ? 4 : 2), "Missing ACK deadline or grant authorization was violated");
                if (variant == 0)
                    verifyDelivery(firstVessel, initialLength, 17);
                else
                    require(shore->segments.size() == 1, "A truncated transfer reached the receiving application");
            }
            verifyDelivery(firstVessel, 700, 41);
        }
        else if (scenario == "concurrency") {
            require(results.at(1).first == VDE_SUCCESS && ships[1]->outcomes.at(1).first == VDE_SUCCESS,
                "Concurrent transfers did not complete");
            bool overlapped = false;
            for (const auto& entry : counts)
                if (entry.first.first == firstVessel && counts.count({firstVessel + 1, entry.first.second})) {
                    require(grants.at(entry.first) != grants.at({firstVessel + 1, entry.first.second}),
                        "Concurrent vessels share an exclusive lane");
                    overlapped = true;
                }
            require(overlapped, "Fixture did not exercise overlapping associations");
            verifyDelivery(firstVessel, initialLength, 17);
            verifyDelivery(firstVessel + 1, initialLength + 1, 23);
        }
        else if (scenario == "lifecycle") {
            require(stopped && results.count(1) == 0 && results.at(2).first == VDE_SUCCESS &&
                shore->segments.size() == 1, "Interrupted transfer survived shutdown or blocked fresh access");
            verifyDelivery(firstVessel, 700, 41);
        }
        EV << "VDE-TER session observations passed\n";
    }

  public:
    virtual ~VdeTerSessionProbe()
    {
        cancelAndDelete(action);
        cancelAndDelete(interference);
        cancelAndDelete(aisConflict);
        cancelAndDelete(stop);
        cancelAndDelete(restart);
    }
};

Define_Module(VdeTerSessionProbe);

} // namespace inet::vdes::test

#endif
