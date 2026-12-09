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
    int firstType = 13;
    bool discardAnnouncement = false;

  public:
    void configure(uint32_t vessel, int omit, int remaining, int firstType = 13)
    {
        this->vessel = vessel;
        this->omit = omit;
        this->remaining = remaining;
        this->firstType = firstType;
    }

    void discardBroadcastAnnouncement(uint32_t source)
    {
        vessel = source;
        discardAnnouncement = true;
        remaining = 1;
    }

    virtual Result processMessage(cMessage *message, const SendOptions&, simtime_t) override
    {
        Result result;
        if (remaining == 0)
            return result;
        auto packet = check_and_cast<Packet *>(message);
        const auto messages = decodeVdeTerFrames(*packet);
        if (discardAnnouncement && messages.size() == 1 && messages.front()->getMessageType() == 90 &&
            messages.front()->getSourceId() == vessel) {
            remaining--;
            result.discard = true;
            return result;
        }
        if (messages.size() != 2 || messages[0]->getMessageType() != firstType ||
            messages[1]->getMessageType() != 4 ||
            check_and_cast<const VdeTerResourceAllocation *>(messages[1].get())->getDestinationId() != vessel)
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
    std::map<int64_t, int64_t> downlinkGrantSlots;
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
    int announcements = 0;
    int broadcastRequests = 0;
    int relayRequests = 0;
    simtime_t lastDataEnd;
    simtime_t lastInitialUplinkEnd;
    std::vector<std::pair<VdeServiceResult, simtime_t>> relayOutcomes;
    std::set<int64_t> blockedSlots;
    struct ShortBurst
    {
        int type;
        uint32_t source;
        uint32_t destination;
        int64_t slot;
    };
    std::vector<ShortBurst> shortBursts;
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

    void setReplyInterval(int interval)
    {
        auto value = makeShared<VdeTerMacControl>();
        value->setSourceId(controller);
        value->setRacInterval(interval);
        value->setShortDataLimit(8);
        auto packet = new Packet("VDE-TER reply interval", encodeVdeTerFrame(17, value));
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
        const auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(getVdeTerDataFrequency(VdeTerLeg::LOWER));
        band->setBandwidth(Hz(100000));
        packet->addTag<SignalPowerReq>()->setPower(W(50));
        send(packet, "scriptedOut");
    }

    void verifyDelivery(uint32_t source, size_t size, unsigned seed) const
    {
        verifyDeliveryAt(shore, controller, source, size, seed);
    }

    void verifyDeliveryAt(const VdeTerSocketProbe *recipient, uint32_t destination, uint32_t source, size_t size, unsigned seed) const
    {
        const auto expected = payload(size, seed);
        int matching = 0;
        for (const auto& segment : recipient->segments) {
            if (segment->getSourceId() != source || segment->getPayloadArraySize() != size)
                continue;
            require(segment->getDestinationId() == destination, "Wrong original destination");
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
        if ((scenario == "ack" && variant >= 2) || (scenario == "downlink" && variant == 4)) {
            auto source = network->getSubmodule("ship", 0)->getSubmodule("terRadio")->gate("receiveOut", 2);
            auto destination = source->getNextGate();
            source->disconnect();
            auto channel = check_and_cast<VdeTerSessionResponseChannel *>(cChannelType::get("VdeTerSelectiveResponseLoss")->create("responseLoss"));
            if (scenario == "downlink")
                channel->configure(firstVessel, 0, 1, 90);
            else
                channel->configure(firstVessel, variant == 4 ? 1 : 0, variant == 3 ? 3 : 1);
            source->connectTo(destination, channel);
        }
        if (scenario == "shipBroadcast" && variant == 1) {
            auto source = network->getSubmodule("ship", 1)->getSubmodule("terRadio")->gate("receiveOut", 2);
            auto destination = source->getNextGate();
            source->disconnect();
            auto channel = check_and_cast<VdeTerSessionResponseChannel *>(cChannelType::get("VdeTerSelectiveResponseLoss")->create("announcementLoss"));
            channel->discardBroadcastAnnouncement(firstVessel);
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
        else if (scenario == "downlink")
            initialLength = variant == 0 ? 5000 : 800;
        else if (scenario == "shoreBroadcast" || scenario == "shipBroadcast")
            initialLength = scenario == "shoreBroadcast" ? (variant == 0 ? 3006 : 0) : (variant == 3 ? 3006 : 500);
        else if (scenario == "relay") {
            initialLength = 500;
            network->getSubmodule("shore")->getSubmodule("terMac")->subscribe("relayOutcome", this);
        }
        else if (scenario == "loss" && variant == 3)
            initialLength = 8000;
        if (scenario == "shortDirections" && variant == 1)
            scheduleAt(SimTime(6240, SIMTIME_MS), action);
        else
            scheduleAt(SimTime(5), action);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message == aisConflict) {
            const auto blockRelay = scenario == "relay";
            auto report = makeShared<ais::AisClassAPositionReport>();
            report->setMmsi(blockRelay ? controller : firstVessel);
            report->setLatitude(31200000);
            report->setLongitude(2700000);
            auto node = blockRelay ? getParentModule()->getSubmodule("shore") : getParentModule()->getSubmodule("ship", 0);
            sendDirect(new Packet("Competing AIS", report), node->getSubmodule("aisMac")->gate("scriptedIn"));
            if (blockRelay || scenario == "shortDirections") {
                blockedSlots.erase(blockedSlots.begin());
                if (!blockedSlots.empty())
                    scheduleAt(clock.atSlot(*blockedSlots.begin()), aisConflict);
            }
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
        if (scenario == "shortDirections") {
            const auto step = actionIndex++;
            if (variant == 0) {
                if (step == 0) {
                    shore->submit(firstVessel, 13, true);
                    scheduleAt(SimTime(35), action);
                }
                else if (step == 1) {
                    ships[0]->submit(firstVessel + 1, 17, true);
                    scheduleAt(SimTime(75), action);
                }
                else
                    shore->submit(0, 19, false);
            }
            else if (step == 0) {
                setReplyInterval(200);
                scheduleAt(SimTime(6350, SIMTIME_MS), action);
            }
            else if (step == 1) {
                shore->submit(firstVessel, 13, true);
                scheduleAt(SimTime(61440, SIMTIME_MS), action);
            }
            else if (step == 2) {
                setReplyInterval(10);
                scheduleAt(SimTime(75), action);
            }
            else
                shore->submit(firstVessel, 17, true);
            return;
        }
        if (actionIndex++ == 0) {
            if (scenario == "relay") {
                ships[0]->submitSegment(firstVessel + 1, payload(initialLength, 17));
                if (variant != 0)
                    scheduleAt(SimTime(75), action);
                return;
            }
            if (scenario == "shoreBroadcast" || scenario == "shipBroadcast") {
                auto sender = scenario == "shoreBroadcast" ? shore : ships[0];
                sender->submitSegment(0, payload(initialLength, 17));
                sender->submitSegment(0, payload(3007, 31));
                return;
            }
            if (scenario == "downlink") {
                shore->submitSegment(firstVessel, payload(initialLength, 17));
                if (variant >= 3)
                    scheduleAt(SimTime(75), action);
                return;
            }
            submit(0, initialLength, 17);
            if (scenario == "fragmentation" && variant == 3)
                submit(0, 65536, 31);
            if (scenario == "concurrency")
                submit(1, initialLength + 1, 23);
            if (scenario == "ack" || scenario == "lifecycle")
                scheduleAt(SimTime(scenario == "lifecycle" ? 126 : 75), action);
        }
        else if (scenario == "downlink")
            shore->submitSegment(firstVessel, payload(700, 41));
        else if (scenario == "relay")
            ships[0]->submitSegment(firstVessel + 1, payload(700, 41));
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
        if (scenario == "shortDirections") {
            for (const auto& message : messages) {
                if (const auto data = dynamicPtrCast<const VdeTerShortData>(message)) {
                    require(opportunity.function == (data->getSourceId() == controller ? VdeTerSlotFunction::ASC : VdeTerSlotFunction::RAC),
                        "A short-data burst used the wrong signaling function");
                    const auto slot = clock.slotAt(tx->getStartTime());
                    shortBursts.push_back({data->getMessageType(), data->getSourceId(), data->getDestinationId(), slot});
                    if (variant == 1 && data->getSourceId() == controller && simTime() < SimTime(60)) {
                        for (auto candidate = slot + 1; candidate < slot + 61; candidate++)
                            if (getVdeTerOpportunity(VdeTerMap::CONTROLLED_SIMPLEX, candidate).function == VdeTerSlotFunction::RAC)
                                blockedSlots.insert(candidate);
                        if (!blockedSlots.empty())
                            rescheduleAt(clock.atSlot(*blockedSlots.begin()), aisConflict);
                    }
                }
                if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message)) {
                    require(opportunity.function == VdeTerSlotFunction::RAC, "A receiving ship sent a short ACK outside RAC");
                    shortBursts.push_back({13, ack->getSourceId(), ack->getDestinationId(), clock.slotAt(tx->getStartTime())});
                }
            }
            return;
        }
        const auto downlink = scenario == "downlink" || scenario == "shoreBroadcast";
        for (const auto& message : messages) {
            if (scenario == "relay") {
                if (const auto announcement = dynamicPtrCast<const VdeTerResourceRequest>(message)) {
                    if (opportunity.function == VdeTerSlotFunction::RAC) {
                        require(announcement->getSourceId() == firstVessel && announcement->getDestinationId() == controller &&
                            announcement->getOriginalSourceId() == firstVessel && announcement->getOriginalDestinationId() == firstVessel + 1,
                            "Wrong immediate or original identity on relay solicitation");
                        relayRequests++;
                    }
                    else {
                        require(opportunity.function == VdeTerSlotFunction::ASC && messages.size() == 2 &&
                            announcement->getSourceId() == controller && announcement->getDestinationId() == firstVessel + 1 &&
                            announcement->getOriginalSourceId() == firstVessel && announcement->getOriginalDestinationId() == firstVessel + 1,
                            "Wrong immediate or original identities on relay downlink");
                        announcements++;
                        if (variant == 2 && announcements == 1)
                            jam(frame);
                    }
                }
            }
            if (scenario == "shipBroadcast") {
                if (const auto announcement = dynamicPtrCast<const VdeTerResourceRequest>(message)) {
                    require(opportunity.function == VdeTerSlotFunction::RAC &&
                        announcement->getSourceId() == firstVessel && announcement->getOriginalSourceId() == firstVessel &&
                        announcement->getDestinationId() == controller && announcement->getOriginalDestinationId() == 0,
                        "A ship broadcast requires its original announcement on RAC");
                    broadcastRequests++;
                }
            }
            if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(message)) {
                grants[{grant->getDestinationId(), frame + grant->getFrameDelay()}] = grant->getTransmitChannel();
                if (downlink) {
                    require(opportunity.function == VdeTerSlotFunction::ASC, "Downlink grants require ASC");
                    downlinkGrantSlots[frame + grant->getFrameDelay()] = clock.slotAt(tx->getStartTime());
                    if (const auto announcement = dynamicPtrCast<const VdeTerResourceRequest>(messages.front())) {
                        announcements++;
                        const auto destination = scenario == "shoreBroadcast" ? 0 : firstVessel;
                        require(announcement->getSourceId() == controller && announcement->getOriginalSourceId() == controller &&
                            announcement->getDestinationId() == destination && announcement->getOriginalDestinationId() == destination &&
                            grant->getDestinationId() == destination,
                            "Initial announcement addresses disagree with the addressed downlink");
                    }
                }
            }
            if (const auto fragment = dynamicPtrCast<const VdeTerDataFragment>(message)) {
                lastDataEnd = tx->getEndTime();
                const auto relayed = scenario == "relay" && fragment->getSourceId() == controller;
                const auto key = std::make_pair(downlink || relayed ? fragment->getDestinationId() : fragment->getSourceId(), frame);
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
                if (scenario == "relay" && !relayed && simTime() < SimTime(75))
                    lastInitialUplinkEnd = tx->getEndTime();
                if (scenario == "lifecycle" && !stopped && !stop->isScheduled())
                    scheduleAt(tx->getEndTime() + SimTime(1, SIMTIME_US), stop);
                if (scenario == "lifecycle" && stopped)
                    require(simTime() > SimTime(126), "A stopped session sent stale fragments");
                if (scenario == "fragmentation" && variant == 3 && fragment->getFragmentNumber() == 255 && !interferenceCount)
                    jam(frame);
                if (scenario == "downlink" && variant <= 1 && !interferenceCount &&
                    (variant == 0 ? position == 2 : position == count))
                    jam(frame);
                if (scenario == "shipBroadcast" && variant == 2 && !interferenceCount)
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
                const auto peer = (downlink || (scenario == "relay" && ack->getDestinationId() == controller)) ?
                    ack->getSourceId() : ack->getDestinationId();
                feedback[{peer, frame}] = ack->getNackMask(2);
                previousFeedback[{peer, frame}] = ack->getNackMask(1);
                feedbackSlot[{peer, frame}] = clock.slotAt(tx->getStartTime());
                adaptations[{peer, frame}] = ack->getAdaptation();
                if (scenario == "relay" && variant == 1 && feedback.size() == 1) {
                    for (auto block = frame + 1; block <= frame + 3; block++)
                        for (auto position = 9; position < VdeTerSlot::FRAME_SLOTS_PER_CHANNEL; position++)
                            blockedSlots.insert(VdeTerSlot::toAbsoluteSlot(block, 0, position));
                    scheduleAt(clock.atSlot(*blockedSlots.begin()), aisConflict);
                }
                if (scenario == "downlink" && (variant == 2 || variant == 3) && interferenceCount < variant - 1)
                    jam(frame);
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

    virtual void receiveSignal(cComponent *, simsignal_t, intval_t result, cObject *) override
    {
        relayOutcomes.emplace_back(static_cast<VdeServiceResult>(result), simTime());
    }

    virtual void finish() override
    {
        const auto& results = ships[0]->outcomes;
        if (scenario == "shortDirections") {
            const auto& outcomes = shore->outcomes;
            require(shore->received.empty() && outcomes.at(2).first == VDE_SUCCESS,
                "Shore did not complete its second request or accepted traffic for another vessel");
            if (variant == 0) {
                require(shortBursts.size() == 5 && outcomes.at(1).first == VDE_SUCCESS && results.at(1).first == VDE_SUCCESS &&
                    ships[0]->received.size() == 2 && ships[1]->received.size() == 2, "Controlled short data delivery or ACK count disagreed");
                require(shortBursts[0].type == 92 && shortBursts[0].destination == firstVessel &&
                    shortBursts[1].type == 13 && shortBursts[1].source == firstVessel && shortBursts[1].destination == controller &&
                    shortBursts[2].type == 92 && shortBursts[2].destination == firstVessel + 1 &&
                    shortBursts[3].type == 13 && shortBursts[3].source == firstVessel + 1 && shortBursts[3].destination == firstVessel &&
                    shortBursts[4].type == 93 && shortBursts[4].destination == 0,
                    "Short-data directions or ACK identities were wrong");
            }
            else {
                require(outcomes.at(1).first == VDE_NO_ACK && ships[1]->received.empty(), "Shore accepted a reply outside its own window");
                require(std::any_of(shortBursts.begin(), shortBursts.end(), [&](const ShortBurst& burst) {
                    return burst.type == 13 && burst.slot >= shortBursts.front().slot + 61 &&
                        clock.atSlot(burst.slot) < SimTime(60);
                }), "No actual late RAC acknowledgment was observed");
                const auto& reply = shortBursts.back();
                require(reply.type == 13 && shortBursts[shortBursts.size() - 2].type == 92 &&
                    reply.slot < shortBursts[shortBursts.size() - 2].slot + 61, "Fresh reply did not arrive within both SI windows");
            }
        }
        else if (scenario == "relay") {
            require(results.at(1).first == VDE_SUCCESS && shore->segments.empty() && ships[0]->segments.empty(),
                "The first hop failed or reached the wrong application");
            if (variant == 0) {
                require(announcements == 1 && relayRequests == 1 && feedback.size() == 2 && relayOutcomes.size() == 1 &&
                    relayOutcomes.front().first == VDE_SUCCESS, "The relay did not complete both independent exchanges");
                verifyDeliveryAt(ships[1], firstVessel + 1, firstVessel, initialLength, 17);
            }
            else {
                require(announcements == variant && relayRequests == 2 && relayOutcomes.size() == 2 && results.at(2).first == VDE_SUCCESS &&
                    relayOutcomes.front().first == (variant == 1 ? VDE_EXPIRED : VDE_NO_ACK) &&
                    relayOutcomes.back().first == VDE_SUCCESS && ships[1]->segments.size() == 1,
                    "The first buffered relay did not expire or the fresh relay could not complete");
                if (variant == 1)
                    require(relayOutcomes.front().second >= lastInitialUplinkEnd + SimTime(7200, SIMTIME_MS) &&
                        relayOutcomes.front().second < lastInitialUplinkEnd + SimTime(7201, SIMTIME_MS),
                        "A buffered relay expired outside the first reassembly timer");
                verifyDeliveryAt(ships[1], firstVessel + 1, firstVessel, 700, 41);
            }
        }
        else if (scenario == "shoreBroadcast" || scenario == "shipBroadcast") {
            const auto fromShore = scenario == "shoreBroadcast";
            const auto& outcomes = fromShore ? shore->outcomes : results;
            if (!fromShore && variant == 3) {
                require(outcomes.at(1).first == VDE_NO_ACCESS && outcomes.at(2).first == VDE_FRAME_TOO_LONG &&
                    grants.size() == 1 && counts.empty() && feedback.empty() && shore->segments.empty() && ships[1]->segments.empty(),
                    "Broadcast transmitted partial data after a known equipment exclusion");
                EV << "VDE-TER session observations passed\n";
                return;
            }
            require(outcomes.at(1).first == VDE_SUCCESS && outcomes.at(1).second >= lastDataEnd &&
                outcomes.at(2).first == VDE_FRAME_TOO_LONG && grants.size() == 1 && counts.size() == 1 &&
                feedback.empty() && counts.begin()->second == static_cast<int>((initialLength + segmentHeader + fragmentCapacity - 1) / fragmentCapacity),
                "Broadcast size, single-frame allocation, RF completion or absence of ACK disagreed with the profile");
            if (fromShore) {
                require(announcements == 1, "Shore did not announce the broadcast in the resource burst");
                verifyDeliveryAt(ships[0], 0, controller, initialLength, 17);
                verifyDeliveryAt(ships[1], 0, controller, initialLength, 17);
            }
            else {
                require(broadcastRequests == 1 && ships[0]->segments.empty(), "Ship broadcast request or loopback disagreed with the profile");
                if (variant == 0)
                    verifyDeliveryAt(ships[1], 0, firstVessel, initialLength, 17);
                else
                    require(ships[1]->segments.empty(), "Observer delivered with missing signaling or incomplete data");
                if (variant < 2)
                    verifyDeliveryAt(shore, 0, firstVessel, initialLength, 17);
                else
                    require(shore->segments.empty(), "Shore delivered incomplete broadcast");
            }
        }
        else if (scenario == "downlink") {
            const auto& outcomes = shore->outcomes;
            const auto frame = counts.begin()->first.second;
            const auto key = std::make_pair(firstVessel, frame);
            require(ships[1]->segments.empty(), "The other receiving vessel delivered an addressed segment");
            if (variant <= 2) {
                require(announcements == 1 && outcomes.at(1).first == VDE_SUCCESS, "Allocated downlink did not complete");
                verifyDeliveryAt(ships[0], firstVessel, controller, initialLength, 17);
                if (variant == 0)
                    require(feedback.at(key) == 2 && counts.count({firstVessel, frame + 1}) &&
                        downlinkGrantSlots.at(frame + 1) < feedbackSlot.at(key),
                        "Advance ASC renewal did not precede the selective DSCH ACK and next data frame");
                else {
                    const auto next = std::make_pair(firstVessel, frame + 2);
                    require(!counts.count({firstVessel, frame + 1}) && counts.count(next) &&
                        downlinkGrantSlots.at(next.second) > feedbackSlot.at(key) &&
                        feedback.at(key) == (variant == 1 ? 1u << (counts.at(key) - 1) : 0u) && feedback.at(next) == 0,
                        "Final-row retry did not wait for a later grant and acknowledgment");
                }
            }
            else {
                const simtime_t margin = getParentModule()->getSubmodule("shore")->getSubmodule("terMac")->par("maximumArrivalMargin");
                require(outcomes.at(1).first == VDE_NO_ACK &&
                    outcomes.at(1).second == clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame + 3, 0, 0)) + margin &&
                    outcomes.at(2).first == VDE_SUCCESS && announcements == 2, "Unconfirmed downlink did not expire and release");
                verifyDeliveryAt(ships[0], firstVessel, controller, 700, 41);
                if (variant == 3)
                    verifyDeliveryAt(ships[0], firstVessel, controller, initialLength, 17);
                else
                    require(ships[0]->segments.size() == 1 && feedback.count(key) == 0, "A partial initial grant opened a receive association");
            }
        }
        else if (scenario == "fragmentation") {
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
