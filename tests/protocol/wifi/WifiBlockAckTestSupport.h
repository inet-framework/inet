// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFIBLOCKACKTESTSUPPORT_H
#define __INET_PROTOCOLTEST_WIFI_WIFIBLOCKACKTESTSUPPORT_H

#include "WifiTestSupport.h"
#include "inet/common/Simsignals.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::protocoltest {

using namespace ieee80211;

inline bool isIntactBlockAckTestFrame(const Packet *packet)
{
    return !packet->hasBitError() && packet->peekData()->isCorrect() &&
           packet->peekAtBack<Ieee80211MacTrailer>(B(4))->getFcsMode() == FCS_DECLARED_CORRECT;
}

inline bool matchesBlockAckTestPeers(const MatchContext& c, const Ieee80211TwoAddressHeader& frame, bool response)
{
    auto transmitter = static_cast<uint64_t>(c.get(response ? "recipient" : "originator").intValue());
    auto receiver = static_cast<uint64_t>(c.get(response ? "originator" : "recipient").intValue());
    return frame.getTransmitterAddress().getInt() == transmitter && frame.getReceiverAddress().getInt() == receiver;
}

inline void expectImmediateAddba(ProtocolTest& test, double requestWindow, const char *profile,
        MatchPredicate checkResponse = {}, bool downlink = false)
{
    const char *originator = downlink ? "ap.wlan[0].mac" : "sta1.wlan[0].mac";
    const char *recipient = downlink ? "sta1.wlan[0].mac" : "ap.wlan[0].mac";
    test.once(on(recipient).signal("packetReceivedFromLower").filterPacket("has(Ieee80211AddbaRequest)")
                  .assertEvent([profile](const MatchContext& c) {
                      auto request = c.event.packet->peekAtFront<Ieee80211AddbaRequest>();
                      auto network = c.event.node->getParentModule();
                      auto requester = network->getModuleByPath("sta1.wlan[0].mac.hcf");
                      auto responder = network->getModuleByPath("ap.wlan[0].mac.hcf");
                      return isIntactBlockAckTestFrame(c.event.packet) && request->getBlockAckPolicy() &&
                          request->getDialogToken() != 0 &&
                          requester->par("blockAckVariant").stdstringValue() == profile &&
                          responder->par("blockAckVariant").stdstringValue() == profile;
                  })
                  .capture("originator", [](const PacketEvent& e) {
                      return cValue(static_cast<intval_t>(e.packet->peekAtFront<Ieee80211AddbaRequest>()->getTransmitterAddress().getInt()));
                  })
                  .capture("recipient", [](const PacketEvent& e) {
                      return cValue(static_cast<intval_t>(e.packet->peekAtFront<Ieee80211AddbaRequest>()->getReceiverAddress().getInt()));
                  })
                  .capture("dialog", [](const PacketEvent& e) {
                      return cValue(e.packet->peekAtFront<Ieee80211AddbaRequest>()->getDialogToken());
                  })
                  .capture("tid", [](const PacketEvent& e) {
                      return cValue(e.packet->peekAtFront<Ieee80211AddbaRequest>()->getTid());
                  }).describe("the recipient receives an immediate ADDBA request for the configured Block Ack variant").within(requestWindow))
        .once(on(originator).signal("packetReceivedFromLower").filterPacket("has(Ieee80211AddbaResponse)")
                  .assertEvent([checkResponse](const MatchContext& c) {
                      auto response = c.event.packet->peekAtFront<Ieee80211AddbaResponse>();
                      return isIntactBlockAckTestFrame(c.event.packet) && matchesBlockAckTestPeers(c, *response, true) &&
                          response->getDialogToken() == c.get("dialog").intValue() &&
                          response->getTid() == c.get("tid").intValue() && response->getBlockAckPolicy() &&
                          response->getStatusCode() == SC_SUCCESSFUL && (!checkResponse || checkResponse(c));
                  }).describe("the configured accepting peer replies to the selected ADDBA request").within(0.1));
}

} // namespace inet::protocoltest

#endif
