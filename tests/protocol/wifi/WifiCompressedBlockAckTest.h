// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFICOMPRESSEDBLOCKACKTEST_H
#define __INET_PROTOCOLTEST_WIFI_WIFICOMPRESSEDBLOCKACKTEST_H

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

inline bool usesLegacyOfdmInBlockAckTest(const Packet *packet)
{
    auto indication = packet->findTag<Ieee80211ModeInd>();
    // Both legacy OFDM and ERP-OFDM use a non-HT PPDU in these fixtures.
    return indication && dynamic_cast<const Ieee80211OfdmMode *>(indication->getMode()) != nullptr;
}

inline bool matchesBlockAckTestPeers(const MatchContext& c, const Ieee80211TwoAddressHeader& frame, bool response)
{
    auto transmitter = static_cast<uint64_t>(c.get(response ? "recipient" : "originator").intValue());
    auto receiver = static_cast<uint64_t>(c.get(response ? "originator" : "recipient").intValue());
    return frame.getTransmitterAddress().getInt() == transmitter && frame.getReceiverAddress().getInt() == receiver;
}

// The caller captures "originator", "recipient", "tid", and "dataSequence".
inline ProtocolTest expectSolicitedCompressedBlockAck(ProtocolTest test, const std::shared_ptr<RadioTransmissionStarts>& apTransmissions);

inline void expectImmediateCompressedAddba(ProtocolTest& test, double requestWindow)
{
    const char *sta = "sta1.wlan[0].mac";
    const char *ap = "ap.wlan[0].mac";
    test.once(on(ap).signal("packetReceivedFromLower").filterPacket("has(Ieee80211AddbaRequest)")
                  .assertEvent([](const MatchContext& c) {
                      auto request = c.event.packet->peekAtFront<Ieee80211AddbaRequest>();
                      auto network = c.event.node->getParentModule();
                      auto requester = network->getModuleByPath("sta1.wlan[0].mac.hcf");
                      auto responder = network->getModuleByPath("ap.wlan[0].mac.hcf");
                      return isIntactBlockAckTestFrame(c.event.packet) && request->getBlockAckPolicy() &&
                          request->getDialogToken() != 0 &&
                          requester->par("blockAckVariant").stdstringValue() == "compressed" &&
                          responder->par("blockAckVariant").stdstringValue() == "compressed";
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
                  }).describe("the Compressed-profile AP receives the immediate ADDBA request").within(requestWindow))
        .once(on(sta).signal("packetReceivedFromLower").filterPacket("has(Ieee80211AddbaResponse)")
                  .assertEvent([](const MatchContext& c) {
                      auto response = c.event.packet->peekAtFront<Ieee80211AddbaResponse>();
                      return isIntactBlockAckTestFrame(c.event.packet) && matchesBlockAckTestPeers(c, *response, true) &&
                          response->getDialogToken() == c.get("dialog").intValue() &&
                          response->getTid() == c.get("tid").intValue() && response->getBlockAckPolicy() &&
                          response->getStatusCode() == SC_SUCCESSFUL;
                  }).describe("the configured accepting peer replies to the selected ADDBA request").within(0.1));
}

inline ProtocolTest testCompressedBlockAck(const char *testName)
{
    auto apTransmissions = std::make_shared<RadioTransmissionStarts>();
    auto test = ProtocolTest(testName)
        .act(action().run("ap.wlan[0].radio", [apTransmissions](cModule *radio) {
            radio->subscribe(transmissionStartedSignal, apTransmissions.get());
        }));
    expectImmediateCompressedAddba(test, 2.5);
    test.once(on("ap.wlan[0].mac").signal("packetReceivedFromLower")
                  .filterPacket("ieee80211mac.type == 40 && udp.destPort == 5000 && ieee80211mac.ackPolicy == 3")
                  .assertEvent([](const MatchContext& c) {
                      auto data = c.event.packet->peekAtFront<Ieee80211DataHeader>();
                      return isIntactBlockAckTestFrame(c.event.packet) && matchesBlockAckTestPeers(c, *data, false) &&
                          data->getTid() == c.get("tid").intValue();
                  })
                  .capture("dataSequence", [](const PacketEvent& e) {
                      return cValue(e.packet->peekAtFront<Ieee80211DataHeader>()->getSequenceNumber().get());
                  }).describe("the AP receives uplink DATA under that agreement").within(1.0));
    return expectSolicitedCompressedBlockAck(std::move(test), apTransmissions);
}

inline ProtocolTest expectSolicitedCompressedBlockAck(ProtocolTest test, const std::shared_ptr<RadioTransmissionStarts>& apTransmissions)
{
    const char *sta = "sta1.wlan[0].mac";
    const char *ap = "ap.wlan[0].mac";
    return test.once(on(ap).signal("packetReceivedFromLower").filterPacket("ieee80211mac.type == 24")
                  .assertEvent([](const MatchContext& c) {
                      auto bar = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(c.event.packet->peekAtFront<Ieee80211MacHeader>());
                      return bar && isIntactBlockAckTestFrame(c.event.packet) && matchesBlockAckTestPeers(c, *bar, false) &&
                          bar->getTidInfo() == c.get("tid").intValue() && bar->getFragmentNumber() == 0 &&
                          c.event.packet->getDataLength() == LENGTH_BLOCKACKREQ && usesLegacyOfdmInBlockAckTest(c.event.packet) &&
                          c.event.packet->findTag<SignalTimeInd>() != nullptr;
                  })
                  .capture("responseStart", [](const PacketEvent& e) {
                      auto barEnd = e.packet->getTag<SignalTimeInd>()->getEndTime();
                      auto sifs = e.packet->getTag<Ieee80211ModeInd>()->getMode()->getSifsTime();
                      return cValue((barEnd + sifs).raw());
                  })
                  .capture("barSequence", [](const PacketEvent& e) {
                      return cValue(e.packet->peekAtFront<Ieee80211CompressedBlockAckReq>()->getStartingSequenceNumber().get());
                  }).describe("the AP receives the Compressed BAR for that TID").within(1.0))
        .once(on(ap).signal("packetSentToLower").filterPacket("ieee80211mac.type == 25")
                  .capture("baTree", [](const PacketEvent& e) { return cValue(e.treeId); })
                  .describe("the AP sends a Block Ack in response to the selected BAR").within(0.02))
        .once(on(sta).signal("packetReceivedFromLower")
                  .filterEvent([](const MatchContext& c) { return c.event.treeId == c.get("baTree").intValue(); })
                  .assertEvent([apTransmissions](const MatchContext& c) {
                      auto start = apTransmissions->starts.find(c.event.treeId);
                      if (start == apTransmissions->starts.end() || start->second.raw() != c.get("responseStart").intValue())
                          return false;
                      auto ba = dynamicPtrCast<const Ieee80211CompressedBlockAck>(c.event.packet->peekAtFront<Ieee80211MacHeader>());
                      if (!ba || !usesLegacyOfdmInBlockAckTest(c.event.packet) ||
                          !isIntactBlockAckTestFrame(c.event.packet) || !matchesBlockAckTestPeers(c, *ba, true) ||
                          !ba->getCompressedBitmap() || ba->getMultiTid() || ba->getTidInfo() != c.get("tid").intValue() ||
                          ba->getStartingSequenceNumber().get() != c.get("barSequence").intValue() ||
                          c.event.packet->getDataLength() != LENGTH_COMPRESSED_BLOCKACK)
                          return false;
                      const auto& bitmap = ba->getBlockAckBitmap();
                      auto dataSequence = SequenceNumberCyclic(c.get("dataSequence").intValue());
                      auto offset = dataSequence.forwardDistanceFrom(ba->getStartingSequenceNumber());
                      return bitmap.getSize() == 64 && offset < 64 && bitmap.getBit(offset);
                  }).describe("sta1 receives the Compressed Block Ack sent one SIFS after the selected BAR, with the selected DATA receipt bit").within(0.02));
}

} // namespace inet::protocoltest

#endif
