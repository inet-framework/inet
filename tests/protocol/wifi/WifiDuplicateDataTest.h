// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFIDUPLICATEDATATEST_H
#define __INET_PROTOCOLTEST_WIFI_WIFIDUPLICATEDATATEST_H

#include "WifiTestSupport.h"
#include "inet/applications/base/ApplicationPacket_m.h"
#include "inet/common/Simsignals.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

namespace inet {
namespace protocoltest {
using namespace ieee80211;

static cValue sequenceOf(const PacketEvent& e) { return cValue(e.packet->peekAtFront<Ieee80211DataHeader>()->getSequenceNumber().get()); }
static cValue transmitterOf(const PacketEvent& e) { return cValue((intval_t)e.packet->peekAtFront<Ieee80211DataHeader>()->getTransmitterAddress().getInt()); }
static bool hasRetry(const PacketEvent& e) { return e.packet->peekAtFront<Ieee80211DataHeader>()->getRetry(); }

inline ProtocolTest testDuplicateData(const char *testName, bool retry)
{
    auto apTransmissions = std::make_shared<RadioTransmissionStarts>();
    auto captureAckStart = [](const PacketEvent& e) {
        auto end = e.packet->getTag<SignalTimeInd>()->getEndTime();
        auto sifs = e.packet->getTag<Ieee80211ModeInd>()->getMode()->getSifsTime();
        return cValue((end + sifs).raw());
    };
    auto apAck = [] {
        return on("ap.wlan[0].mac").signal("packetSentToLower")
            .filterPacket("ieee80211mac.type == 29 && ieee80211mac.receiverAddress.getInt() == {sta1}")
            .capture("ackTree", [](const PacketEvent& e) { return cValue(e.treeId); }).within(0.0001);
    };
    auto stationAck = [apTransmissions] {
        return on("sta1.wlan[0].mac").signal("packetReceivedFromLower")
            .filterPacket("ieee80211mac.type == 29 && ieee80211mac.receiverAddress.getInt() == {sta1}")
            .assertEvent([apTransmissions](const MatchContext& c) {
                auto start = apTransmissions->starts.find(c.event.treeId);
                return c.event.treeId == c.get("ackTree").intValue() && !c.event.packet->hasBitError() &&
                    start != apTransmissions->starts.end() && start->second.raw() == c.get("ackStart").intValue();
            }).within(0.0001);
    };
    auto test = ProtocolTest(testName)
        .act(action().run("ap.wlan[0].radio", [apTransmissions](cModule *radio) {
            radio->subscribe(transmissionStartedSignal, apTransmissions.get());
        }))
        .intercept(tap("radioMedium").from("sta1").filterPacket("ieee80211mac.type == 32").nth(1).duplicate(0.001)
                     .describe("the first DATA frame of sta1, and one copy 1 ms later"));
    if (retry)
        test.intercept(tap("radioMedium").copiesOnly().mutate(setRetryBit).describe("set Retry on the copy"));
    return test.once(on("sta1.udp").signal("packetSentToLower")
                  .capture("dataTree", [](const PacketEvent& e) { return cValue(e.treeId); })
                  .capture("payloadId", [](const PacketEvent& e) {
                      auto offset = e.packet->peekAtFront<UdpHeader>()->getChunkLength();
                      return cValue(e.packet->peekDataAt<ApplicationPacket>(offset)->getChunkId());
                  }).describe("sta1 submits the test datagram").within(2))
        .meanwhile(exactlyTimes(retry ? 1 : 2, on("sta2.udp").signal("packetSentToUpper")
                  .filterEvent([](const MatchContext& c) {
                      return c.event.packet->peekData<ApplicationPacket>()->getChunkId() == c.get("payloadId").intValue();
                  }).describe("delivery of the selected datagram").within(1.5)))
        .once(on("ap.wlan[0].mac").signal("packetReceivedFromLower").filterPacket("ieee80211mac.type == 32")
                  .assertEvent([](const MatchContext& c) {
                      return c.event.treeId == c.get("dataTree").intValue() && !hasRetry(c.event) && !c.event.packet->hasBitError();
                  })
                  .capture("sequence", sequenceOf)
                  .capture("sta1", transmitterOf)
                  .capture("dataArrival", [](const PacketEvent& e) { return cValue(e.time.raw()); })
                  .capture("ackStart", captureAckStart)
                  .describe("the original DATA frame at the AP").within(0.1))
        .meanwhile(exactlyTimes(2, on("ap.wlan[0].mac").signal("packetSentToLower")
                                    .filterPacket("ieee80211mac.type == 29 && ieee80211mac.receiverAddress.getInt() == {sta1}")
                                    .describe("an ACK from the AP").within(0.002)))
        .once(apAck().describe("the AP submits an ACK for the original DATA"))
        .once(stationAck().describe("sta1 receives the original DATA's SIFS ACK"))
        .once(on("ap.wlan[0].mac").signal("packetReceivedFromLower").filterPacket("ieee80211mac.type == 32")
                  .assertEvent([retry](const MatchContext& c) {
                      return c.event.treeId == c.get("dataTree").intValue() && hasRetry(c.event) == retry &&
                          sequenceOf(c.event).intValue() == c.get("sequence").intValue() &&
                          transmitterOf(c.event).intValue() == c.get("sta1").intValue() &&
                          c.event.time.raw() - c.get("dataArrival").intValue() == SimTime(1, SIMTIME_MS).raw() &&
                          !c.event.packet->hasBitError();
                  })
                  .capture("ackStart", captureAckStart)
                  .describe("the copy at the AP, exactly 1 ms after the original, with the configured Retry bit and the same sequence number").within(0.0011))
        .once(apAck().describe("the AP submits an ACK for the copied DATA"))
        .once(stationAck().describe("sta1 receives the copied DATA's SIFS ACK"));
}
} // namespace protocoltest
} // namespace inet

#endif
