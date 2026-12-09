// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERALLOCATIONTESTSUPPORT_H
#define __INET_VDETERALLOCATIONTESTSUPPORT_H

#include <functional>

#include "VdeTerShortTestSupport.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"

namespace inet::vdes::test {

class VdeTerAllocationProbe : public cSimpleModule, public cListener
{
  private:
    struct Grant
    {
        uint32_t vessel;
        int64_t frame;
        int64_t activation;
        uint8_t tx;
        uint8_t rx;
    };

    static constexpr uint32_t shoreId = 244000001;
    static constexpr uint32_t firstVessel = 244001001;
    VdesSlotClock relative;
    VdesSlotClock utc{VdeTerBulletin::EPOCH};
    IRadioMedium *medium = nullptr;
    std::array<VdeTerSocketProbe *, 2> apps{};
    std::array<VdeTerMac *, 2> macs{};
    cMessage *step = nullptr;
    std::multimap<simtime_t, std::function<void()>> actions;
    std::vector<Grant> grants;
    std::array<int, 2> requests{};
    std::string scenario;
    int variant = 0;
    int gateChecks = 0;

    static void require(bool test, const char *description)
    {
        if (!test)
            throw cRuntimeError("%s", description);
    }

    void add(simtime_t time, std::function<void()> callback)
    {
        actions.emplace(time, std::move(callback));
        if (!step->isScheduled() || step->getArrivalTime() > time)
            rescheduleAt(time, step);
    }

    void sendScripted(const Ptr<const VdeTerMessage>& message, const char *name, double watts)
    {
        auto packet = new Packet(name, encodeVdeTerFrame(17, message));
        packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
        const auto band = packet->addTag<SignalBandReq>();
        band->setCenterFrequency(getVdeTerDataFrequency(VdeTerLeg::LOWER));
        band->setBandwidth(Hz(100000));
        packet->addTag<SignalPowerReq>()->setPower(W(watts));
        send(packet, "scriptedOut");
    }

    void checkAssignment(const Grant& grant)
    {
        const auto index = grant.vessel - firstVessel;
        const auto dc = [grant](int64_t frame) {
            return VdeTerSlot::toAbsoluteSlot(frame, (grant.tx - 3) / 2 + 1, 0);
        };
        require(!macs[index]->permitsAssignedData(dc(grant.frame)), "Grant became usable in its own frame");
        require(!macs[index]->permitsAssignedData(dc(grant.activation - 1)), "Pending grant supplied early permission");
        require(macs[index]->permitsAssignedData(dc(grant.activation)), "Decoded grant did not enable the first assigned frame");
        require(!macs[index]->permitsAssignedData(dc(grant.activation + 2)), "The observation hold incorrectly authorized data");
        require(!macs[index]->permitsAssignedData(dc(grant.activation + 3)), "Grant survived its hold");
        const auto observer = macs[1 - index];
        require(!observer->observesUplinkAssignment(grant.tx, grant.activation - 1) &&
            observer->observesUplinkAssignment(grant.tx, grant.activation) &&
            observer->observesUplinkAssignment(grant.tx, grant.activation + 2) &&
            !observer->observesUplinkAssignment(grant.tx, grant.activation + 3), "Observer aged a pending grant early");
        gateChecks++;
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
            const auto node = network->getSubmodule("ship", i);
            apps[i] = check_and_cast<VdeTerSocketProbe *>(node->getSubmodule("terApp"));
            macs[i] = check_and_cast<VdeTerMac *>(node->getSubmodule("terMac"));
        }
        auto radioMedium = network->getSubmodule("radioMedium");
        medium = check_and_cast<IRadioMedium *>(radioMedium);
        radioMedium->subscribe(IRadioMedium::signalAddedSignal, this);
        step = new cMessage("VDE-TER allocation fixture action");
        if (scenario == "request")
            add(SimTime(55), [this]() { apps[0]->requestUplink(shoreId); });
        else if (scenario == "loss") {
            add(relative.atSlot(234), [this]() {
                auto grant = makeShared<VdeTerResourceAllocation>();
                grant->setSourceId(shoreId);
                grant->setDestinationId(firstVessel);
                grant->setTransmitChannel(3);
                grant->setReceiveChannel(4);
                sendScripted(grant, "Out-of-window VDE-TER grant", 12.5);
            });
            add(SimTime(6.5), [this]() {
                const auto frame = VdeTerSlot::fromAbsoluteSlot(utc.slotAt(simTime())).frame;
                require(!macs[0]->permitsAssignedData(VdeTerSlot::toAbsoluteSlot(frame + 1, 1, 0)),
                    "Unsolicited resource grant supplied local permission");
                apps[0]->requestUplink(shoreId);
            });
            add(SimTime(70), [this]() { apps[0]->requestUplink(shoreId); });
        }
        else if (scenario == "release") {
            add(SimTime(5), [this]() { apps[0]->requestUplink(shoreId); });
            add(SimTime(40), [this]() { apps[1]->requestUplink(shoreId); });
        }
        else {
            add(SimTime(5), [this]() { apps[variant]->requestUplink(shoreId); });
            add(SimTime(5.1), [this]() { apps[1 - variant]->requestUplink(shoreId); });
        }
    }

    virtual void handleMessage(cMessage *) override
    {
        auto action = actions.extract(actions.begin());
        action.mapped()();
        if (!actions.empty() && (!step->isScheduled() || step->getArrivalTime() > actions.begin()->first))
            rescheduleAt(actions.begin()->first, step);
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        Enter_Method_Silent();
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto packet = tx->getPacket();
        const auto decoded = decodeVdeTerFrame(*packet);
        const auto slot = utc.slotAt(tx->getStartTime());
        const auto opportunity = getVdeTerOpportunity(VdeTerMap::CONTROLLED_SIMPLEX, slot);
        if (const auto request = dynamicPtrCast<const VdeTerResourceRequest>(decoded)) {
            const auto id = request->getSourceId();
            require(id >= firstVessel && id < firstVessel + 2 && request->getOriginalSourceId() == id &&
                request->getDestinationId() == shoreId && request->getOriginalDestinationId() == shoreId &&
                opportunity.function == VdeTerSlotFunction::RAC, "Incorrect Message 90 identity or resource");
            requests.at(id - firstVessel)++;
            const auto bytes = packet->peekDataAsBytes()->getBytes();
            require(bytes[1] == 90 && bytes[2] == 0 && bytes[3] == 24 && bytes[20] == 0 &&
                bytes[21] == 0 && bytes[22] == 0 && bytes[23] == 0 && bytes[24] == 2,
                "Message 90 length, priority or capabilities disagrees with Table 39");
        }
        else if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(decoded)) {
            if (strcmp(packet->getName(), "VDE-TER Message 4") != 0)
                return;
            require(opportunity.function == VdeTerSlotFunction::ASC &&
                grant->getReceiveChannel() == grant->getTransmitChannel() + 1,
                "Incorrect grant resource pair");
            const auto bytes = packet->peekDataAsBytes()->getBytes();
            require(bytes[1] == 4 && bytes[2] == 0 && bytes[3] == 17 && bytes[16] == 0,
                "Message 4 length or reserved session disagrees with Table 37");
            const auto frame = opportunity.slot.frame;
            const Grant observed{grant->getDestinationId(), frame, frame + grant->getFrameDelay(),
                grant->getTransmitChannel(), grant->getReceiveChannel()};
            grants.push_back(observed);
            if (scenario == "loss" && simTime() < SimTime(70)) {
                add(simTime() + SimTime::fromRaw(1), [this]() {
                    auto interferer = makeShared<VdeTerShortData>();
                    interferer->setSourceId(244001900);
                    sendScripted(interferer, "Grant interferer", 50);
                });
            }
            else if (scenario != "exhaustion")
                add(tx->getEndTime() + SimTime(1, SIMTIME_MS), [this, observed]() { checkAssignment(observed); });
        }
    }

    virtual void finish() override
    {
        if (scenario == "request") {
            require(grants.size() == 1 && requests[0] == 1 && gateChecks == 1 &&
                apps[0]->outcomes.at(1).first == VDE_SUCCESS, "Resource request did not produce one decoded grant");
            require(grants.front().activation - grants.front().frame == (variant == 0 ? 1 : variant == 1 ? 2 : 4),
                "Allocation frame delay changed in flight");
        }
        else if (scenario == "loss") {
            require(requests[0] == 5 && grants.size() == 5 && gateChecks == 1 &&
                apps[0]->outcomes.at(1).first == VDE_NO_ALLOCATION && apps[0]->outcomes.at(2).first == VDE_SUCCESS,
                "Allocation retry, exhaustion or fresh recovery failed");
        }
        else if (scenario == "release") {
            require(grants.size() == 2 && gateChecks == 2 && grants[0].tx == grants[1].tx &&
                grants[0].vessel != grants[1].vessel && grants[0].activation + 3 <= grants[1].activation,
                "Expired physical resource was not safely reused");
        }
        else {
            require(grants.size() == 2 && requests[0] > 0 && requests[1] > 0 && grants[0].vessel != grants[1].vessel,
                "Two requests did not share the sole lane over time");
            require(grants[0].tx == grants[1].tx && grants[0].activation + 3 <= grants[1].activation,
                "Control station advertised overlapping exclusive grants");
        }
        EV << "VDE-TER allocation observations passed\n";
    }

  public:
    virtual ~VdeTerAllocationProbe() { cancelAndDelete(step); }
};

Define_Module(VdeTerAllocationProbe);

} // namespace inet::vdes::test

#endif
