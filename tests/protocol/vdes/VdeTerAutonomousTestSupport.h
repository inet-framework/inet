// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERAUTONOMOUSTESTSUPPORT_H
#define __INET_VDETERAUTONOMOUSTESTSUPPORT_H

#include "VdeTerShortTestSupport.h"
#include "inet/linklayer/vdes/ter/VdeTerMessageSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"

namespace inet::vdes::test {

class VdeTerModeControlChannel : public cIdealChannel
{
  private:
    bool changed = false;

  public:
    virtual Result processMessage(cMessage *message, const SendOptions&, simtime_t) override
    {
        Result result;
        if (changed)
            return result;
        auto packet = check_and_cast<Packet *>(message);
        const auto messages = decodeVdeTerFrames(*packet);
        if (messages.size() != 2 || messages.front()->getMessageType() != 13 || messages.back()->getMessageType() != 4)
            return result;
        const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(messages.back());
        if (!grant || grant->getLinkId() != 19)
            return result;
        auto replacement = staticPtrCast<VdeTerResourceAllocation>(grant->dupShared());
        replacement->setLinkId(17);
        const auto block = encodeVdeTerFrames(17, {messages.front(), replacement});
        packet->eraseAtFront(packet->getDataLength());
        packet->insertAtFront(block);
        changed = true;
        return result;
    }
};

Define_Channel(VdeTerModeControlChannel);

class VdeTerAutonomousProbe : public cSimpleModule, public cListener
{
  private:
    static constexpr uint32_t controller = 244000001;
    static constexpr uint32_t first = 244001001;
    static constexpr uint32_t second = 244001002;
    static constexpr uint32_t third = 244001003;
    static constexpr uint32_t absent = 244001999;

    struct Grant
    {
        int lane;
        int64_t frame;
        int channel;
        bool upper;
        simtime_t end;
    };

    VdesSlotClock clock{VdeTerBulletin::EPOCH};
    std::array<VdeTerSocketProbe *, 3> apps{};
    std::array<VdeTerMac *, 3> macs{};
    cMessage *action = nullptr;
    cMessage *script = nullptr;
    cMessage *check = nullptr;
    cMessage *bandProbe = nullptr;
    cMessage *reducePower = nullptr;
    std::string scenario;
    int step = 0;
    int variant = 0;
    int announcements = 0;
    int requests = 0;
    int dataAcks = 0;
    int shortAcks = 0;
    int dataFragments = 0;
    int lowerFragments = 0;
    int wrongBandAcks = 0;
    int bandProbeStep = 0;
    bool oldBandAttempted = false;
    std::set<std::string> switchDecoded;
    bool sawReusedDc = false;
    bool sawAisRf = false;
    bool sawAsmRf = false;
    bool sawDuplexBoard = false;
    bool sawBandOverlap = false;
    bool scriptedWrongBand = false;
    int duplexDownlinkFragments = 0;
    int duplexUplinkAcks = 0;
    int duplexDownlinkAcks = 0;
    int duplexShortReplies = 0;
    simtime_t upperBurstEnd;
    int lostFrame = -1;
    int interferenceCount = 0;
    std::map<int64_t, uint8_t> adaptiveGrants;
    std::map<int64_t, uint8_t> adaptiveData;
    std::map<int64_t, uint8_t> adaptiveReplies;
    std::map<int64_t, uint8_t> adaptiveQuality;
    std::map<int64_t, uint8_t> recommendations;
    std::map<int64_t, int> adaptiveNacks;
    size_t mode17Bytes = 0;
    size_t mode19Bytes = 0;
    std::optional<Grant> firstGrant;
    std::map<std::pair<uint32_t, int64_t>, Grant> grants;
    std::map<uint32_t, std::vector<int64_t>> shortFrames;

    static void require(bool test, const char *description)
    {
        if (!test)
            throw cRuntimeError("%s", description);
    }

    static std::vector<uint8_t> payload(size_t size)
    {
        std::vector<uint8_t> bytes(size);
        for (size_t i = 0; i < bytes.size(); i++)
            bytes[i] = (i * 197 + i / 251) % 256;
        return bytes;
    }

    void submit(size_t app, uint32_t destination, size_t length)
    {
        apps[app]->submitSegment(destination, payload(length));
    }

    void verify(const std::vector<Ptr<const VdeTerSegmentData>>& segments, uint32_t source, uint32_t destination, size_t length) const
    {
        require(segments.size() == 1, "Segment was not delivered exactly once");
        const auto& segment = segments.front();
        const auto expected = payload(length);
        require(segment->getSourceId() == source && segment->getDestinationId() == destination &&
            segment->getPayloadArraySize() == length, "Autonomous segment identities or length changed");
        for (size_t i = 0; i < expected.size(); i++)
            require(segment->getPayload(i) == expected[i], "Autonomous segment changed bytes");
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
        for (size_t i = 0; i < apps.size(); i++) {
            auto node = network->getSubmodule("ship", i);
            apps[i] = check_and_cast<VdeTerSocketProbe *>(node->getSubmodule("terApp"));
            macs[i] = check_and_cast<VdeTerMac *>(node->getSubmodule("terMac"));
        }
        network->getSubmodule("radioMedium")->subscribe(IRadioMedium::signalAddedSignal, this);
        action = new cMessage("Autonomous service request");
        script = new cMessage("Scripted autonomous-band condition");
        check = new cMessage("Check decoded grant observations");
        bandProbe = new cMessage("Check radio switch with in-flight arrivals");
        reducePower = new cMessage("Reduce mode 19 link quality before its first frame");
        if (scenario == "adaptive" && variant == 2) {
            auto source = network->getSubmodule("ship", 0)->getSubmodule("terRadio")->gate("receiveOut", 2);
            auto destination = source->getNextGate();
            source->disconnect();
            source->connectTo(destination, cChannelType::get("VdeTerModeControlLoss")->create("inconsistentRenewal"));
        }
        if (scenario == "transition" && variant == 1) {
            macs[0]->gate("decodedOut")->connectTo(gate("decodedIn"));
            network->getSubmodule("ship", 0)->getSubmodule("terRadio")->getSubmodule("receiver", 2)->subscribe("receptionStateChanged", this);
            scheduleAt(SimTime(60) - SimTime(10, SIMTIME_MS), bandProbe);
        }
        else if (scenario == "modeError") {
            macs[0]->gate("decodedOut")->connectTo(gate("decodedIn"));
            scheduleAt(SimTime(6), bandProbe);
        }
        else
            scheduleAt(scenario == "transition" ? SimTime(35) : SimTime(5), action);
    }

    virtual void handleMessage(cMessage *message) override
    {
        if (message->arrivedOn("decodedIn")) {
            switchDecoded.insert(message->getName());
            delete message;
            return;
        }
        if (message == reducePower) {
            macs[0]->par("transmitPower").setDoubleValue(1.19e-7);
            return;
        }
        if (message == bandProbe) {
            const auto next = bandProbeStep++;
            if (scenario == "modeError") {
                auto ack = makeShared<VdeTerAcknowledgment>();
                ack->setSourceId(controller);
                ack->setDestinationId(first);
                const std::array<const char *, 3> names{"Low-SNIR mode 19", "High-SNIR mode 19", "Low-SNIR mode 17"};
                const auto mode = next == 2 ? 17 : 19;
                auto packet = new Packet(names[next], encodeVdeTerFrame(mode, ack));
                packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
                const auto band = packet->addTag<SignalBandReq>();
                band->setCenterFrequency(getVdeTerDataFrequency(VdeTerLeg::LOWER));
                band->setBandwidth(Hz(100000));
                // The second scripted radio is at shore, 200 m from the receiving ship.
                packet->addTag<SignalPowerReq>()->setPower(W(next == 1 ? 1.75e-7 : 8.76e-8));
                send(packet, "scriptedOut", 1);
                if (next < 2)
                    scheduleAt(simTime() + SimTime(1), bandProbe);
                return;
            }
            Ptr<const VdeTerMessage> content;
            if (next == 2) {
                auto start = makeShared<VdeTerTbbStart>();
                start->setSourceId(controller);
                start->setFragmentCount(4);
                start->setPayloadArraySize(1);
                start->setChunkLength(B(VdeTerMessageSerializer::TBB_START_HEADER_BYTES + 1));
                content = start;
            }
            else {
                auto data = makeShared<VdeTerShortData>();
                data->setSourceId(absent);
                content = data;
            }
            const std::array<const char *, 3> names{"Old-band in-progress burst", "New-band in-flight burst", "BBSC after switching"};
            const auto mode = next == 2 ? 11 : 17;
            auto packet = new Packet(names[next], encodeVdeTerFrame(mode, content));
            packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
            const auto band = packet->addTag<SignalBandReq>();
            band->setCenterFrequency(next == 2 ? getVdeTerBbscFrequency(VdeTerLeg::UPPER) :
                getVdeTerDataFrequency(next == 0 ? VdeTerLeg::LOWER : VdeTerLeg::UPPER));
            band->setBandwidth(next == 2 ? Hz(25000) : Hz(100000));
            packet->addTag<SignalPowerReq>()->setPower(W(50));
            send(packet, "scriptedOut", next == 1 ? 1 : 0);
            if (next < 2)
                scheduleAt(next == 0 ? SimTime(60) - SimTime(500, SIMTIME_NS) : SimTime(60160, SIMTIME_MS), bandProbe);
            return;
        }
        if (message == script) {
            Ptr<const VdeTerMessage> content;
            if (scenario == "short") {
                auto ack = makeShared<VdeTerAcknowledgment>();
                ack->setSourceId(absent);
                ack->setDestinationId(first);
                content = ack;
            }
            else if (scenario == "duplex") {
                if (variant == 1) {
                    auto ack = makeShared<VdeTerAcknowledgment>();
                    ack->setSourceId(first);
                    ack->setDestinationId(controller);
                    content = ack;
                }
                else {
                    auto data = makeShared<VdeTerShortData>();
                    data->setSourceId(controller);
                    data->setDestinationId(second);
                    content = data;
                }
            }
            else {
                auto interferer = makeShared<VdeTerShortData>();
                interferer->setSourceId(absent);
                content = interferer;
            }
            auto packet = new Packet("Scripted autonomous fixture RF", encodeVdeTerFrame(17, content));
            packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
            const auto band = packet->addTag<SignalBandReq>();
            const auto lower = scenario == "short" || scenario == "adaptive" || (scenario == "duplex" && variant == 2);
            band->setCenterFrequency(getVdeTerDataFrequency(lower ? VdeTerLeg::LOWER : VdeTerLeg::UPPER));
            band->setBandwidth(Hz(100000));
            packet->addTag<SignalPowerReq>()->setPower(W(50));
            send(packet, "scriptedOut", scenario == "adaptive" && variant == 1 ? 1 : 0);
            return;
        }
        if (message == check) {
            const auto& grant = *firstGrant;
            require(!macs[2]->observesUplinkAssignment(grant.channel, grant.frame - 1) &&
                macs[2]->observesUplinkAssignment(grant.channel, grant.frame) &&
                macs[2]->observesUplinkAssignment(grant.channel, grant.frame + 2) &&
                !macs[2]->observesUplinkAssignment(grant.channel, grant.frame + 3),
                "A third vessel did not observe the grant's pending and held intervals");
            for (int i = 0; i < 6; i++)
                apps[2]->submit(0, 7, false);
            return;
        }
        if (scenario == "adaptive") {
            if (step++ == 0) {
                if (variant == 4) {
                    auto shoreApp = check_and_cast<VdeTerSocketProbe *>(getParentModule()->getSubmodule("shore")->getSubmodule("terApp"));
                    shoreApp->submitSegment(second, payload(16000));
                }
                else {
                    submit(0, controller, variant == 5 ? 50000 : 16000);
                    if (variant == 1 || variant == 2)
                        scheduleAt(SimTime(75), action);
                }
            }
            else
                submit(0, controller, 500);
        }
        else if (scenario == "duplex") {
            auto shoreApp = check_and_cast<VdeTerSocketProbe *>(getParentModule()->getSubmodule("shore")->getSubmodule("terApp"));
            if (step == 0) {
                const auto board = macs[0]->getActiveBoard();
                sawDuplexBoard = board != nullptr && board->value.duplex && board->value.encode().size() == 145 &&
                    board->value.encode().at(7) == 2;
                submit(0, controller, 5000);
                scheduleAt(SimTime(36), action);
            }
            else if (step == 1) {
                shoreApp->submitSegment(second, payload(4900));
                scheduleAt(SimTime(62), action);
            }
            else if (step == 2) {
                shoreApp->submit(first, 17, true);
                scheduleAt(SimTime(85), action);
            }
            else
                apps[0]->submit(second, 19, true);
            step++;
        }
        else if (scenario == "broadcast") {
            submit(0, 0, 500);
            submit(0, 0, 3007);
        }
        else if (scenario == "addressed" || scenario == "reuse")
            submit(0, scenario == "reuse" && variant == 1 ? controller : second, 5000);
        else if (scenario == "short") {
            if (variant == 0) {
                apps[0]->submit(second, 17, true);
                apps[0]->submit(second, 19, true);
            }
            else
                apps[0]->submit(absent, 17, true);
        }
        else if (step++ == 0) {
            submit(0, controller, 40000);
            scheduleAt(SimTime(67), action);
        }
        else
            submit(0, second, 500);
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        Enter_Method_Silent();
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto packet = tx->getPacket();
        if (strcmp(packet->getName(), "AIS VHF burst") == 0)
            sawAisRf = true;
        if (strstr(packet->getName(), "ASM broadcast") != nullptr)
            sawAsmRf = true;
        if ((scenario == "transition" && variant == 1) || scenario == "modeError")
            return;
        const auto messages = decodeVdeTerFrames(*packet);
        if (messages.empty() || (messages.front()->getMessageType() >= 20 && messages.front()->getMessageType() <= 22))
            return;
        const auto analog = check_and_cast<const ScalarTransmissionAnalogModel *>(tx->getAnalogModel());
        const auto upper = analog->getCenterFrequency() == getVdeTerDataFrequency(VdeTerLeg::UPPER);
        const auto slot = clock.slotAt(tx->getStartTime());
        const auto duplex = scenario == "duplex";
        const auto opportunity = getVdeTerOpportunity(upper ? VdeTerMap::DEFAULT_UPPER :
            duplex ? VdeTerMap::DEFAULT_LOWER : VdeTerMap::CONTROLLED_SIMPLEX, slot);
        const auto frame = opportunity.slot.frame;
        if (scenario == "adaptive") {
            require(!upper, "An adaptive data burst left the selected simplex band");
            const auto mode = packet->peekAtFront<BytesChunk>(B(1))->getByte(0);
            const auto current = adaptiveData.size();
            for (const auto& message : messages) {
                if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(message))
                    adaptiveGrants[frame + grant->getFrameDelay()] = grant->getLinkId();
                if (const auto fragment = dynamicPtrCast<const VdeTerDataFragment>(message)) {
                    require(opportunity.function == VdeTerSlotFunction::DC && adaptiveGrants.at(frame) == mode,
                        "A switched fragment missed its grant or active frame");
                    adaptiveData[frame] = mode;
                    if (mode == 17)
                        mode17Bytes = std::max(mode17Bytes, fragment->getPayloadArraySize());
                    else
                        mode19Bytes = std::max(mode19Bytes, fragment->getPayloadArraySize());
                    if (variant == 3 && current == 0 && interferenceCount == 0) {
                        lostFrame = frame;
                        interferenceCount++;
                        scheduleAt(simTime() + SimTime::fromRaw(1), script);
                    }
                }
                if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message)) {
                    require(opportunity.function == VdeTerSlotFunction::DSCH && adaptiveData.at(frame) == mode,
                        "An adaptive acknowledgment used the wrong response mode");
                    adaptiveReplies[frame] = mode;
                    adaptiveQuality[frame] = ack->getChannelQuality();
                    recommendations[frame] = ack->getAdaptation();
                    adaptiveNacks[frame] = ack->getNackMask(0) | ack->getNackMask(1) | ack->getNackMask(2);
                    if (variant == 1 && interferenceCount == 0 && ack->getAdaptation() == 1) {
                        lostFrame = frame;
                        interferenceCount++;
                        scheduleAt(simTime() + SimTime::fromRaw(1), script);
                    }
                    if (variant == 5 && ack->getAdaptation() == 1)
                        scheduleAt(clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame + 1, 0, 0)), reducePower);
                }
            }
            return;
        }
        if (!upper && scenario == "short") {
            require(messages.front()->getMessageType() == 13 && messages.front()->getSourceId() == absent,
                "An autonomous endpoint used the lower band");
            wrongBandAcks++;
            return;
        }
        if (!upper && !duplex && !(scenario == "reuse" && variant == 1))
            require(scenario == "transition" && simTime() < SimTime(60), "Controlled RF survived the band transition");
        const auto signaling = opportunity.function == VdeTerSlotFunction::RAC || opportunity.function == VdeTerSlotFunction::DC;
        if (duplex && strcmp(packet->getName(), "Scripted autonomous fixture RF") == 0) {
            if (upper)
                wrongBandAcks++;
            else
                sawBandOverlap = tx->getStartTime() < upperBurstEnd;
            return;
        }
        for (const auto& message : messages) {
            if (const auto request = dynamicPtrCast<const VdeTerResourceRequest>(message)) {
                if (duplex && request->getSourceId() == controller)
                    require(upper && opportunity.function == VdeTerSlotFunction::ASC &&
                        messages.size() == 2 && messages[1]->getMessageType() == 4, "Shore announcement must use the upper ASC");
                else
                    require(signaling && (!duplex || !upper), "Resource request did not use its RAC opportunity");
                if (request->getDestinationId() == 0) {
                    require(upper && messages.size() == 2, "Autonomous broadcast needs both control messages in its RAC burst");
                    announcements++;
                }
                else
                    requests++;
            }
            if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(message)) {
                const auto activation = frame + grant->getFrameDelay();
                const auto channel = grant->getTransmitChannel();
                const auto txUpper = duplex ? channel >= 15 : upper;
                const auto lane = (channel - (txUpper ? 15 : duplex ? 2 : 3)) / 2 + 1;
                const Grant observed{lane, activation, channel, txUpper, tx->getEndTime()};
                grants[{grant->getDestinationId(), activation}] = observed;
                if (duplex) {
                    require(upper && (opportunity.function == VdeTerSlotFunction::ASC ||
                        (opportunity.function == VdeTerSlotFunction::DSCH && !txUpper)) &&
                        grant->getReceiveChannel() == (txUpper ? 3 : 16) + 2 * (lane - 1),
                        "Duplex grant advertised the wrong physical and logical channel pair");
                    if (variant == 2 && txUpper && !scriptedWrongBand) {
                        upperBurstEnd = tx->getEndTime();
                        scheduleAt(simTime() + SimTime::fromRaw(1), script);
                        scriptedWrongBand = true;
                    }
                }
                if (scenario == "reuse" && !firstGrant) {
                    firstGrant = observed;
                    scheduleAt(tx->getEndTime() + SimTime(1, SIMTIME_MS), check);
                }
                if (scenario == "addressed" && variant == 1)
                    scheduleAt(simTime() + SimTime::fromRaw(1), script);
            }
            if (const auto fragment = dynamicPtrCast<const VdeTerDataFragment>(message)) {
                const auto key = std::make_pair(duplex && fragment->getSourceId() == controller ? fragment->getDestinationId() :
                    fragment->getDestinationId() == 0 ? 0u : fragment->getSourceId(), frame);
                const auto& assigned = grants.at(key);
                require(opportunity.function == VdeTerSlotFunction::DC &&
                    assigned.channel == opportunity.logicalChannel && assigned.upper == upper,
                    "Data was transmitted outside the decoded autonomous assignment");
                dataFragments++;
                if (!upper)
                    lowerFragments++;
                else if (duplex)
                    duplexDownlinkFragments++;
            }
            if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message)) {
                if (opportunity.function == VdeTerSlotFunction::DSCH) {
                    dataAcks++;
                    if (duplex) {
                        require(upper == (ack->getSourceId() == controller), "DSCH acknowledgment used the data leg");
                        if (upper)
                            duplexUplinkAcks++;
                        else
                            duplexDownlinkAcks++;
                    }
                }
                else {
                    require(signaling && (duplex ? upper == (ack->getSourceId() == second) : upper),
                        "Short ACK used the wrong band or opportunity");
                    shortAcks++;
                    if (duplex)
                        duplexShortReplies++;
                }
            }
            if (const auto data = dynamicPtrCast<const VdeTerShortData>(message)) {
                if (data->getSourceId() == absent)
                    continue;
                if (duplex) {
                    require(upper && (data->getSourceId() == controller ?
                        opportunity.function == VdeTerSlotFunction::ASC : signaling), "Short data used the wrong duplex signaling opportunity");
                    if (variant == 1 && data->getSourceId() == controller && !scriptedWrongBand) {
                        script->setSchedulingPriority(0);
                        scheduleAt(tx->getEndTime() + SimTime(1, SIMTIME_MS), script);
                        scriptedWrongBand = true;
                    }
                }
                else
                    require((upper || (scenario == "reuse" && variant == 1)) && signaling,
                        "Short data used the wrong band or opportunity");
                shortFrames[data->getSourceId()].push_back(frame);
                if (scenario == "reuse" && opportunity.function == VdeTerSlotFunction::DC) {
                    sawReusedDc = true;
                    require(!macs[2]->observesUplinkAssignment(opportunity.logicalChannel, frame),
                        "A decoded assignment did not block RAC reuse");
                }
                if (scenario == "short" && variant == 1 && shortFrames[first].size() == 1) {
                    auto next = slot + 1;
                    while (getVdeTerOpportunity(VdeTerMap::DEFAULT_UPPER, next).function != VdeTerSlotFunction::RAC)
                        next++;
                    scheduleAt(clock.atSlot(next), script);
                }
            }
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t, intval_t state, cObject *) override
    {
        if (state == static_cast<intval_t>(IRadio::RECEPTION_STATE_RECEIVING) &&
            simTime() >= SimTime(60) - SimTime(10, SIMTIME_MS) && simTime() < SimTime(60))
            oldBandAttempted = true;
    }

    virtual void finish() override
    {
        const auto& outcomes = apps[0]->outcomes;
        if (scenario == "modeError") {
            require(!switchDecoded.count("Low-SNIR mode 19") && switchDecoded.count("High-SNIR mode 19") &&
                switchDecoded.count("Low-SNIR mode 17"), "The mode-19 functional threshold disagreed with the reference power cases");
        }
        else if (scenario == "adaptive") {
            const auto shoreApp = check_and_cast<const VdeTerSocketProbe *>(getParentModule()->getSubmodule("shore")->getSubmodule("terApp"));
            const auto firstFrame = adaptiveData.begin()->first;
            if (variant == 1 || variant == 2) {
                require(outcomes.at(1).first == VDE_NO_ACK && outcomes.at(2).first == VDE_SUCCESS &&
                    !adaptiveData.count(firstFrame + 1), "An incomplete or inconsistent mode control activated RF");
                verify(shoreApp->segments, first, controller, 500);
            }
            else {
                require(mode17Bytes == 215 && mode19Bytes == 683 && !recommendations.empty(),
                    "The fixed and adapted information capacities did not reach actual DC");
                auto firstNew = std::find_if(adaptiveData.begin(), adaptiveData.end(), [](const auto& entry) {
                    return entry.second == 19;
                });
                require(firstNew != adaptiveData.end() && adaptiveReplies.at(firstNew->first) == 19,
                    "The mode did not change on both data and DSCH");
                if (variant == 4) {
                    require(shoreApp->outcomes.at(1).first == VDE_SUCCESS && recommendations.at(firstFrame) == 1 &&
                        adaptiveGrants.at(firstFrame + 1) == 17 && !adaptiveData.count(firstFrame + 1) &&
                        firstNew->first == firstFrame + 2, "Downlink adaptation did not defer RF to the replacement assignment");
                    verify(apps[1]->segments, controller, second, 16000);
                }
                else {
                    require(outcomes.at(1).first == VDE_SUCCESS, "Adaptive uplink did not complete");
                    if (variant == 3)
                        require(lostFrame == firstFrame && recommendations.at(firstFrame) == 0 && recommendations.at(firstFrame + 1) == 0 &&
                            firstNew->first > firstFrame + 1, "The allocater switched before clearing the older missing-fragment history");
                    else
                        require(adaptiveQuality.at(firstFrame) == 85 && recommendations.at(firstFrame) == 1 &&
                            firstNew->first == firstFrame + 1, "10 dB scalar SNIR did not produce the reference CQI and timely mode change");
                    if (variant == 5) {
                        const auto downshift = std::find_if(recommendations.begin(), recommendations.end(), [](const auto& entry) {
                            return entry.second == 2;
                        });
                        require(adaptiveQuality.at(firstNew->first) == 82 && downshift != recommendations.end() &&
                            adaptiveNacks.at(downshift->first) == 0 && adaptiveData.at(downshift->first + 1) == 17 &&
                            adaptiveReplies.at(downshift->first + 1) == 17, "The mode-19 link did not downshift after clearing its gaps");
                    }
                    verify(shoreApp->segments, first, controller, variant == 5 ? 50000 : 16000);
                }
            }
        }
        else if (scenario == "duplex") {
            const auto shoreApp = check_and_cast<const VdeTerSocketProbe *>(getParentModule()->getSubmodule("shore")->getSubmodule("terApp"));
            require(sawDuplexBoard && lowerFragments > 14 && duplexDownlinkFragments > 14 &&
                duplexUplinkAcks >= 2 && duplexDownlinkAcks >= 2 && duplexShortReplies == 2,
                "The decoded duplex arrangement did not carry both link directions");
            require(outcomes.at(1).first == VDE_SUCCESS && outcomes.at(2).first == VDE_SUCCESS &&
                shoreApp->outcomes.at(1).first == VDE_SUCCESS && shoreApp->outcomes.at(2).first == VDE_SUCCESS,
                "A duplex sender failed to receive the mapped acknowledgment");
            verify(shoreApp->segments, first, controller, 5000);
            verify(apps[1]->segments, controller, second, 4900);
            require(apps[0]->received.size() == 1 && apps[1]->received.size() == 1 && apps[2]->received.empty(),
                "Duplex short data was delivered outside its intended peer");
            if (variant == 1)
                require(wrongBandAcks == 1, "The fixture did not send the wrong-leg ACK");
            if (variant == 2)
                require(sawAisRf && sawAsmRf && sawBandOverlap, "The coexistence fixture did not produce both services and simultaneous leg use");
        }
        else if (scenario == "broadcast") {
            require(announcements == 1 && dataFragments == 3 && dataAcks == 0 &&
                outcomes.at(1).first == VDE_SUCCESS && outcomes.at(2).first == VDE_FRAME_TOO_LONG,
                "Autonomous broadcast RF, completion or oversize behavior disagreed");
            verify(apps[1]->segments, first, 0, 500);
            verify(apps[2]->segments, first, 0, 500);
        }
        else if (scenario == "addressed" || scenario == "reuse") {
            if (scenario == "addressed" && variant == 1)
                require(requests == 4 && !grants.empty() && dataFragments == 0 &&
                    outcomes.at(1).first == VDE_NO_ALLOCATION && apps[1]->segments.empty(), "A lost peer grant supplied data permission");
            else {
                require(requests >= 1 && requests <= 4 && dataFragments > 14 && dataAcks >= 2 && outcomes.at(1).first == VDE_SUCCESS,
                    "Addressed terrestrial peer session did not complete");
                if (scenario == "reuse" && variant == 1) {
                    const auto shoreApp = check_and_cast<const VdeTerSocketProbe *>(getParentModule()->getSubmodule("shore")->getSubmodule("terApp"));
                    verify(shoreApp->segments, first, controller, 5000);
                }
                else
                    verify(apps[1]->segments, first, second, 5000);
                if (scenario == "reuse")
                    require(sawReusedDc && apps[2]->outcomes.size() == 6, "No actual eligible free-DC reuse was observed");
            }
        }
        else if (scenario == "short") {
            if (variant == 0) {
                const auto& frames = shortFrames.at(first);
                require(outcomes.at(1).first == VDE_SUCCESS && outcomes.at(2).first == VDE_SUCCESS &&
                    apps[1]->received.size() == 2 && shortAcks == 2 && frames.size() == 2 && frames[0] < frames[1],
                    "Autonomous short-data quota or RAC reply disagreed");
            }
            else
                require(wrongBandAcks == 1 && shortAcks == 0 && outcomes.at(1).first == VDE_NO_ACK,
                    "A lower-band response completed an autonomous upper-band request");
        }
        else if (variant == 1) {
            require(oldBandAttempted && !switchDecoded.count("Old-band in-progress burst") &&
                switchDecoded.count("New-band in-flight burst") && switchDecoded.count("BBSC after switching"),
                "The radio switch did not abort, acquire, and preserve the expected receive chains");
        }
        else {
            require(lowerFragments > 0 && outcomes.at(1).first == VDE_INTERRUPTED &&
                outcomes.at(1).second == SimTime(60) && outcomes.at(2).first == VDE_SUCCESS,
                "Board expiry did not interrupt the assigned session and permit fresh autonomous access");
            verify(apps[1]->segments, first, second, 500);
        }
        EV << "VDE-TER autonomous observations passed\n";
    }

  public:
    virtual ~VdeTerAutonomousProbe()
    {
        cancelAndDelete(action);
        cancelAndDelete(script);
        cancelAndDelete(check);
        cancelAndDelete(bandProbe);
        cancelAndDelete(reducePower);
    }
};

Define_Module(VdeTerAutonomousProbe);

} // namespace inet::vdes::test

#endif
