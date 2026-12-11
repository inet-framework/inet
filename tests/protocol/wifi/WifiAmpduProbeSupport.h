// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_PROTOCOLTEST_WIFI_WIFIAMPDUPROBESUPPORT_H
#define __INET_PROTOCOLTEST_WIFI_WIFIAMPDUPROBESUPPORT_H

#include "WifiTestSupport.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MpduDeaggregation.h"

namespace inet {
namespace protocoltest {

using namespace ieee80211;

inline bool isSelectedAmpduMpdu(const Packet *mpdu, const MatchContext& c)
{
    auto header = dynamicPtrCast<const Ieee80211DataHeader>(mpdu->peekAtFront());
    if (!header || header->getType() != ST_DATA_WITH_QOS ||
            header->getTransmitterAddress().getInt() != static_cast<uint64_t>(c.get("transmitter").intValue()) ||
            header->getReceiverAddress().getInt() != static_cast<uint64_t>(c.get("receiver").intValue()))
        return false;
    return matchesWithCaptures("udp.srcPort == 4000 && udp.destPort == 5000", c.captures, mpdu);
}

inline int countSelectedAggregateMembers(const MatchContext& c)
{
    const auto *packet = c.event.packet;
    if (!dynamicPtrCast<const Ieee80211MpduSubframeHeader>(packet->peekAtFront()))
        return 0;
    int flowMembers = 0;
    bool complete = MpduDeaggregation::visitSubframes(packet, B(0), B(packet->getDataLength()),
            [](const auto&, B, bool) {},
            [&](const auto& subframe, B) {
                Packet mpdu("observed-mpdu", subframe);
                mpdu.addTag<PacketProtocolTag>()->setProtocol(&Protocol::ieee80211Mac);
                flowMembers += isSelectedAmpduMpdu(&mpdu, c);
            });
    return complete ? flowMembers : 0;
}

template<typename Mode>
ProtocolTest testModeledAmpdu(const char *name)
{
    auto outgoing = on("sta1.wlan[0].mac").signal("packetSentToLower");
    return ProtocolTest(name)
        .once(on("sta1.wlan[0].mac").signal("packetReceivedFromLower")
                  .filterPacket("ieee80211mac.type == 1")
                  .assertEvent([](const MatchContext& c) {
                      auto header = c.event.packet->peekAtFront<Ieee80211MgmtHeader>();
                      auto response = c.event.packet->peekDataAt<Ieee80211AssociationResponseFrame>(header->getChunkLength());
                      return !c.event.packet->hasBitError() && response->getStatusCode() == SC_SUCCESSFUL;
                  })
                  .capture("transmitter", [](const PacketEvent& e) {
                      return cValue(static_cast<intval_t>(e.packet->peekAtFront<Ieee80211MgmtHeader>()->getReceiverAddress().getInt()));
                  })
                  .capture("receiver", [](const PacketEvent& e) {
                      return cValue(static_cast<intval_t>(e.packet->peekAtFront<Ieee80211MgmtHeader>()->getTransmitterAddress().getInt()));
                  })
                  .describe("sta1 receives a successful association response").within(1.0))
        .once(on("sta1.wlan[0].mac").signal("packetReceivedFromUpper")
                  .filterPacket("udp.srcPort == 4000 && udp.destPort == 5000")
                  .describe("the configured UDP flow reaches sta1's MAC").within(2.0))
        .meanwhile(atLeastTimes(1, EventPattern(outgoing)
                  .filterEvent([](const MatchContext& c) {
                      return c.event.packet && dynamic_cast<const Mode *>(txMode(c.event)) != nullptr &&
                          (isSelectedAmpduMpdu(c.event.packet, c) || countSelectedAggregateMembers(c) > 0);
                  })
                  .describe("sta1 submits selected traffic in the configured PHY mode to the radio").within(0.1)))
        .once(outgoing.filterEvent([](const MatchContext& c) {
                      return c.event.packet && dynamic_cast<const Mode *>(txMode(c.event)) != nullptr && countSelectedAggregateMembers(c) >= 2;
                  })
                  .describe("an A-MPDU carrying at least two QoS MPDUs of the UDP flow").within(0.2));
}

} // namespace protocoltest
} // namespace inet

#endif
