// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFIRTSCTSTEST_H
#define __INET_PROTOCOLTEST_WIFI_WIFIRTSCTSTEST_H

#include "WifiTestSupport.h"
#include "inet/common/Simsignals.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Mac.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::protocoltest {

using namespace ieee80211;

class RtsCtsNavObservation : public cListener
{
  public:
    simtime_t end = SIMTIME_ZERO;

    void receiveSignal(cComponent *, simsignal_t, const SimTime& remaining, cObject *) override
    {
        end = simTime() + remaining;
    }
};

inline ProtocolTest testRtsCts(const char *testName, bool qos, int datagrams = 1)
{
    const simtime_t sifs = SimTime(10, SIMTIME_US); // DSSS, ERP and HT in the 2.4 GHz band.
    auto apTx = std::make_shared<RadioTransmissionStarts>();
    auto staTx = std::make_shared<RadioTransmissionStarts>();
    auto apNav = std::make_shared<RtsCtsNavObservation>();
    auto tree = [](const PacketEvent& e) { return cValue(e.treeId); };
    auto receptionEnd = [](const PacketEvent& e) {
        return cValue(e.packet->getTag<SignalTimeInd>()->getEndTime().raw());
    };
    auto startedAfterSifs = [sifs](const RadioTransmissionStarts& transmissions, const MatchContext& c, const char *reception) {
        auto start = transmissions.starts.find(c.event.treeId);
        return start != transmissions.starts.end() && start->second.raw() == c.get(reception).intValue() + sifs.raw();
    };
    auto selectedData = [](const MatchContext& c) { return c.event.treeId == c.get("dataTree").intValue(); };

    auto test = ProtocolTest(testName);
    test.act(action().run("ap.wlan[0].radio", [apTx](cModule *radio) {
            radio->subscribe(transmissionStartedSignal, apTx.get());
        }))
        .act(action().run("sta1.wlan[0].radio", [staTx](cModule *radio) {
            radio->subscribe(transmissionStartedSignal, staTx.get());
        }))
        .act(action().run("ap.wlan[0].mac.rx", [apNav](cModule *rx) {
            rx->subscribe("navChanged", apNav.get());
        }));
    for (int datagram = 0; datagram < datagrams; ++datagram)
        test.once(on("sta1.udp").signal("packetSentToLower").filterPacket("udp.destPort == 5000")
            .capture("dataTree", tree).describe("the station submits the test datagram").within(2.5))
        .once(on("sta1.wlan[0].mac").signal("packetSentToLower").filterPacket("has(Ieee80211RtsFrame)")
            .assertEvent([](const MatchContext& c) {
                auto mac = check_and_cast<const Ieee80211Mac *>(c.event.module);
                return c.event.packet->peekAtFront<Ieee80211RtsFrame>()->getTransmitterAddress() == mac->getAddress();
            })
            .capture("rtsTree", tree)
            .capture("station", [](const PacketEvent& e) {
                return cValue(static_cast<intval_t>(e.packet->peekAtFront<Ieee80211RtsFrame>()->getTransmitterAddress().getInt()));
            })
            .capture("ap", [](const PacketEvent& e) {
                return cValue(static_cast<intval_t>(e.packet->peekAtFront<Ieee80211RtsFrame>()->getReceiverAddress().getInt()));
            })
            .describe("the station submits an RTS for the queued datagram").within(0.02))
        .once(on("ap.wlan[0].mac").signal("packetReceivedFromLower")
            .filterEvent([](const MatchContext& c) { return c.event.treeId == c.get("rtsTree").intValue(); })
            .assertEvent([apNav, staTx](const MatchContext& c) {
                auto mac = check_and_cast<const Ieee80211Mac *>(c.event.module);
                auto rts = c.event.packet->peekAtFront<Ieee80211RtsFrame>();
                return !c.event.packet->hasBitError() && staTx->starts.count(c.event.treeId) &&
                    rts->getReceiverAddress() == mac->getAddress() && apNav->end <= c.event.time;
            })
            .capture("rtsEnd", receptionEnd).describe("the AP receives that RTS with NAV idle").within(0.02))
        .once(on("sta1.wlan[0].mac").signal("packetReceivedFromLower").filterPacket("has(Ieee80211CtsFrame)")
            .assertPacket("ieee80211mac.receiverAddress.getInt() == {station}")
            .assertEvent([apTx, startedAfterSifs](const MatchContext& c) {
                return !c.event.packet->hasBitError() && startedAfterSifs(*apTx, c, "rtsEnd");
            })
            .capture("ctsEnd", receptionEnd).describe("the station receives the AP's SIFS CTS").within(0.02))
        .once(on("ap.wlan[0].mac").signal("packetReceivedFromLower").filterEvent(selectedData)
            .assertPacket("ieee80211mac.transmitterAddress.getInt() == {station} && ieee80211mac.receiverAddress.getInt() == {ap}")
            .assertEvent([qos, staTx, startedAfterSifs](const MatchContext& c) {
                auto data = c.event.packet->peekAtFront<Ieee80211DataHeader>();
                return !c.event.packet->hasBitError() && data->getToDS() &&
                    data->getType() == (qos ? ST_DATA_WITH_QOS : ST_DATA) &&
                    (!qos || data->getAckPolicy() == NORMAL_ACK) && startedAfterSifs(*staTx, c, "ctsEnd");
            })
            .capture("dataEnd", receptionEnd).describe("the AP receives the selected DATA sent after SIFS").within(0.02))
        .once(on("sta1.wlan[0].mac").signal("packetReceivedFromLower").filterPacket("has(Ieee80211AckFrame)")
            .assertPacket("ieee80211mac.receiverAddress.getInt() == {station}")
            .assertEvent([apTx, startedAfterSifs](const MatchContext& c) {
                return !c.event.packet->hasBitError() && startedAfterSifs(*apTx, c, "dataEnd");
            }).describe("the station receives the AP's SIFS ACK for that DATA").within(0.02));
    return test;
}

} // namespace inet::protocoltest

#endif
