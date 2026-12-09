// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERAUTONOMOUSTESTSUPPORT_H
#define __INET_VDETERAUTONOMOUSTESTSUPPORT_H

#include "VdeTerShortTestSupport.h"
#include "inet/linklayer/vdes/ter/VdeTerMessageSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"

namespace inet::vdes::test {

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
        if (scenario == "transition" && variant == 1) {
            macs[0]->gate("decodedOut")->connectTo(gate("decodedIn"));
            network->getSubmodule("ship", 0)->getSubmodule("terRadio")->getSubmodule("receiver", 2)->subscribe("receptionStateChanged", this);
            scheduleAt(SimTime(60) - SimTime(10, SIMTIME_MS), bandProbe);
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
        if (message == bandProbe) {
            const auto next = bandProbeStep++;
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
            else {
                auto interferer = makeShared<VdeTerShortData>();
                interferer->setSourceId(absent);
                content = interferer;
            }
            auto packet = new Packet("Scripted autonomous fixture RF", encodeVdeTerFrame(17, content));
            packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
            const auto band = packet->addTag<SignalBandReq>();
            band->setCenterFrequency(getVdeTerDataFrequency(scenario == "short" ? VdeTerLeg::LOWER : VdeTerLeg::UPPER));
            band->setBandwidth(Hz(100000));
            packet->addTag<SignalPowerReq>()->setPower(W(50));
            send(packet, "scriptedOut", 0);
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
        if (scenario == "broadcast") {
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
        if (scenario == "transition" && variant == 1)
            return;
        const auto messages = decodeVdeTerFrames(*packet);
        if (messages.empty() || (messages.front()->getMessageType() >= 20 && messages.front()->getMessageType() <= 22))
            return;
        const auto analog = check_and_cast<const ScalarTransmissionAnalogModel *>(tx->getAnalogModel());
        const auto upper = analog->getCenterFrequency() == getVdeTerDataFrequency(VdeTerLeg::UPPER);
        const auto slot = clock.slotAt(tx->getStartTime());
        const auto opportunity = getVdeTerOpportunity(upper ? VdeTerMap::DEFAULT_UPPER : VdeTerMap::CONTROLLED_SIMPLEX, slot);
        const auto frame = opportunity.slot.frame;
        if (!upper && scenario == "short") {
            require(messages.front()->getMessageType() == 13 && messages.front()->getSourceId() == absent,
                "An autonomous endpoint used the lower band");
            wrongBandAcks++;
            return;
        }
        if (!upper && !(scenario == "reuse" && variant == 1))
            require(scenario == "transition" && simTime() < SimTime(60), "Controlled RF survived the band transition");
        const auto signaling = opportunity.function == VdeTerSlotFunction::RAC || opportunity.function == VdeTerSlotFunction::DC;
        for (const auto& message : messages) {
            if (const auto request = dynamicPtrCast<const VdeTerResourceRequest>(message)) {
                require(signaling, "Peer request did not use a RAC opportunity");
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
                const auto lane = (channel - (upper ? 15 : 3)) / 2 + 1;
                const Grant observed{lane, activation, channel, upper, tx->getEndTime()};
                grants[{grant->getDestinationId(), activation}] = observed;
                if (scenario == "reuse" && !firstGrant) {
                    firstGrant = observed;
                    scheduleAt(tx->getEndTime() + SimTime(1, SIMTIME_MS), check);
                }
                if (scenario == "addressed" && variant == 1)
                    scheduleAt(simTime() + SimTime::fromRaw(1), script);
            }
            if (const auto fragment = dynamicPtrCast<const VdeTerDataFragment>(message)) {
                const auto key = std::make_pair(fragment->getDestinationId() == 0 ? 0u : fragment->getSourceId(), frame);
                const auto& assigned = grants.at(key);
                require(opportunity.function == VdeTerSlotFunction::DC &&
                    assigned.channel == opportunity.logicalChannel && assigned.upper == upper,
                    "Data was transmitted outside the decoded autonomous assignment");
                dataFragments++;
                if (!upper)
                    lowerFragments++;
            }
            if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message)) {
                if (opportunity.function == VdeTerSlotFunction::DSCH)
                    dataAcks++;
                else {
                    require(upper && signaling, "Short ACK used the wrong band or opportunity");
                    shortAcks++;
                }
            }
            if (const auto data = dynamicPtrCast<const VdeTerShortData>(message)) {
                if (data->getSourceId() == absent)
                    continue;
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
        if (scenario == "broadcast") {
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
    }
};

Define_Module(VdeTerAutonomousProbe);

} // namespace inet::vdes::test

#endif
