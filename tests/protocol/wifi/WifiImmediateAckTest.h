// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFIIMMEDIATEACKTEST_H
#define __INET_PROTOCOLTEST_WIFI_WIFIIMMEDIATEACKTEST_H

#include <map>

#include "ProtocolTest.h"
#include "inet/common/Simsignals.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Mac.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/ITransmission.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet {
namespace protocoltest {

using namespace ieee80211;
using namespace physicallayer;

class ApTransmissionProbe : public cListener
{
  public:
    std::map<long, simtime_t> starts;

    void receiveSignal(cComponent *, simsignal_t, cObject *object, cObject *) override
    {
        auto transmission = check_and_cast<const ITransmission *>(object);
        starts.emplace(transmission->getPacket()->getTreeId(), transmission->getStartTime());
    }
};

inline ProtocolTest testImmediateAck(const char *testName, simtime_t sifs)
{
    auto apTransmissions = std::make_shared<ApTransmissionProbe>();
    return ProtocolTest(testName)
        .act(action().run("ap.wlan[0].radio", [apTransmissions](cModule *radio) {
            radio->subscribe(transmissionStartedSignal, apTransmissions.get());
        }))
        .once(on("sta1.wlan[0].mac").signal("packetSentToLower")
                  .filterPacket("ieee80211mac.type == 32 && udp.destPort == 5000")
                  .capture("dataTree", [](const PacketEvent& e) { return cValue(e.treeId); })
                  .capture("transmitter", [](const PacketEvent& e) {
                      return cValue(static_cast<intval_t>(e.packet->peekAtFront<Ieee80211DataHeader>()->getTransmitterAddress().getInt()));
                  })
                  .describe("STA sends uplink DATA").within(2.5))
        .once(on("ap.wlan[0].mac").signal("packetReceivedFromLower")
                  .filterEvent([](const MatchContext& c) { return c.event.treeId == c.get("dataTree").intValue(); })
                  .assertEvent([](const MatchContext& c) {
                      const auto& header = c.event.packet->peekAtFront<Ieee80211DataHeader>();
                      auto mac = check_and_cast<Ieee80211Mac *>(c.event.module);
                      return !c.event.packet->hasBitError() && header->getToDS() &&
                             !header->getReceiverAddress().isMulticast() && header->getReceiverAddress() == mac->getAddress();
                  })
                  .capture("dataEnd", [](const PacketEvent& e) {
                      return cValue(e.packet->getTag<SignalTimeInd>()->getEndTime().raw());
                  })
                  .describe("AP successfully receives the selected uplink DATA").within(0.01))
        .once(on("sta1.wlan[0].mac").signal("packetReceivedFromLower").filterPacket("ieee80211mac.type == 29")
                  .assertPacket("ieee80211mac.receiverAddress.getInt() == {transmitter}")
                  .assertEvent([apTransmissions, sifs](const MatchContext& c) {
                      auto start = apTransmissions->starts.find(c.event.treeId);
                      auto dataEnd = SimTime::fromRaw(c.get("dataEnd").intValue());
                      return !c.event.packet->hasBitError() &&
                             start != apTransmissions->starts.end() && start->second == dataEnd + sifs;
                  })
                  .describe("STA receives the ACK that the AP started one SIFS after DATA reception").within(0.02));
}

} // namespace protocoltest
} // namespace inet

#endif
