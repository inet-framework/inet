// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERSHORESHARINGTESTSUPPORT_H
#define __INET_VDETERSHORESHARINGTESTSUPPORT_H

#include "VdeTerShortTestSupport.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"

namespace inet::vdes::test {

class VdeTerShoreSharingProbe : public cSimpleModule, public cListener
{
  private:
    std::array<VdeTerMac *, 2> macs{};
    std::array<VdeTerSocketProbe *, 2> apps{};
    std::array<VdeTerSocketProbe *, 2> shoreApps{};
    std::array<int, 2> allocations{};
    std::array<int, 2> firstFragments{};
    std::array<int, 2> acknowledgments{};
    bool expire = false;
    int step = 0;
    int suspendedTransmissions = 0;
    unsigned request = 0;
    cMessage *action = nullptr;

    void expectShore(int vessel, uint32_t expected) const
    {
        const auto board = macs[vessel]->getActiveBoard();
        const auto actual = board ? std::get<0>(board->identity) : 0;
        if (actual != expected)
            throw cRuntimeError("Vessel %d selected shore %u instead of %u", vessel, actual, expected);
    }

  protected:
    using cListener::finish;
    using cListener::receiveSignal;
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override
    {
        if (stage != INITSTAGE_LAST)
            return;
        const auto network = getParentModule();
        for (int i = 0; i < 2; i++) {
            const auto vessel = network->getSubmodule("vessel", i);
            macs[i] = check_and_cast<VdeTerMac *>(vessel->getSubmodule("terMac"));
            apps[i] = check_and_cast<VdeTerSocketProbe *>(vessel->getSubmodule("terApp"));
            shoreApps[i] = check_and_cast<VdeTerSocketProbe *>(network->getSubmodule("shore", i)->getSubmodule("terApp"));
        }
        expire = par("expire");
        network->getSubmodule("radioMedium")->subscribe(IRadioMedium::signalAddedSignal, this);
        action = new cMessage("Shore selection checkpoint");
        scheduleAt(SimTime(24), action);
    }

    virtual void handleMessage(cMessage *) override
    {
        switch (step++) {
            case 0:
                expectShore(0, 244000001);
                expectShore(1, 244000002);
                for (int i = 0; i < 2; i++)
                    apps[i]->submitSegment(244000001 + i, std::vector<uint8_t>(300, 17 + i));
                scheduleAt(SimTime(55), action);
                break;
            case 1:
                for (int i = 0; i < 2; i++) {
                    if (shoreApps[i]->segments.size() != 1 || allocations[i] == 0 || firstFragments[i] == 0 || acknowledgments[i] == 0)
                        throw cRuntimeError("Shore %d did not use its disjoint allocation", i);
                    expectShore(i, 244000001 + i);
                }
                if (expire)
                    scheduleAt(SimTime(65), action);
                else
                    EV << "Terrestrial shore sharing passed\n";
                break;
            case 2:
                expectShore(0, 0);
                request = apps[0]->submit(244000001, 1, false, SimTime(75));
                scheduleAt(SimTime(95), action);
                break;
            case 3:
                expectShore(0, 244000002);
                if (suspendedTransmissions != 0 || apps[0]->outcomes.at(request).first != VDE_EXPIRED)
                    throw cRuntimeError("Vessel transmitted while its locked shore had no usable bulletin");
                apps[0]->submit(244000002, 1, false, SimTime(105));
                scheduleAt(SimTime(108), action);
                break;
            case 4:
                if (shoreApps[1]->received.size() != 1)
                    throw cRuntimeError("Vessel did not access the new shore after leaving the overlap");
                EV << "Terrestrial shore sharing passed\n";
                break;
        }
    }

    virtual void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        const auto tx = check_and_cast<const ITransmission *>(value);
        const auto node = findContainingNode(dynamic_cast<const cModule *>(tx->getTransmitterRadio()));
        if (!node)
            return;
        const auto packet = tx->getPacket();
        const auto protocol = packet->findTag<PacketProtocolTag>();
        if (!protocol || protocol->getProtocol() != &vdeTerProtocol)
            return;
        const auto index = node->getIndex();
        const VdesSlotClock clock(946684800);
        const auto slot = VdeTerSlot::fromAbsoluteSlot(clock.slotAt(tx->getStartTime()));
        if (std::string(node->getName()) == "vessel" && index == 0 && expire && SimTime(60) <= tx->getStartTime() && tx->getStartTime() < SimTime(80))
            suspendedTransmissions++;
        if (std::string(node->getName()) == "shore" && std::string(packet->getName()) == "VDE-TER bulletin" &&
            (slot.cyclicFrame != index * 3 && slot.cyclicFrame != index * 3 + 1))
            throw cRuntimeError("Shore bulletin did not follow its configured frame offset");
        for (const auto& message : decodeVdeTerFrames(*packet)) {
            if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(message)) {
                if (std::string(node->getName()) == "shore" && slot.tdmaChannel == 0) {
                    if ((index == 0 ? slot.frameSlot > 11 : slot.frameSlot < 12) ||
                        (index == 0 ? grant->getTransmitChannel() > 5 : grant->getTransmitChannel() < 7))
                        throw cRuntimeError("Shore advertised a grant outside its configured ASC or DC");
                    allocations[index]++;
                }
            }
            if (message->getMessageType() == 74 && std::string(node->getName()) == "vessel") {
                if (index == 0 ? slot.tdmaChannel > 2 : slot.tdmaChannel < 3)
                    throw cRuntimeError("Vessel used a different shore's assigned DC");
                firstFragments[index]++;
            }
            if (message->getMessageType() == 13 && std::string(node->getName()) == "shore" && slot.tdmaChannel != 0)
                acknowledgments[index]++;
        }
    }

  public:
    virtual ~VdeTerShoreSharingProbe() { cancelAndDelete(action); }
};

Define_Module(VdeTerShoreSharingProbe);

} // namespace inet::vdes::test

#endif
