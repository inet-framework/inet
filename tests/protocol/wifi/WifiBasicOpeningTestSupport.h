// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFIBASICOPENINGTESTSUPPORT_H
#define __INET_PROTOCOLTEST_WIFI_WIFIBASICOPENINGTESTSUPPORT_H

#include "BlockAckLifecycleTestSupport.h"
#include "WifiBlockAckTestSupport.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"

namespace inet::protocoltest {

inline std::shared_ptr<RadioTransmissionStarts> observeOpeningApTransmissions(ProtocolTest& test)
{
    auto transmissions = std::make_shared<RadioTransmissionStarts>();
    test.act(action().run("ap.wlan[0].radio", [transmissions](cModule *radio) {
        radio->subscribe(transmissionStartedSignal, transmissions.get());
    }));
    return transmissions;
}

inline cValue captureOpeningRequest(const PacketEvent& e)
{
    return cValue(e.treeId);
}

inline const ITransmission *openingTransmission(const MatchContext& c)
{
    return check_and_cast<const IRadio *>(c.event.module)->getTransmissionInProgress();
}

inline EventPattern openingTransmissionStarted()
{
    return on("sta1.wlan[0].radio").signal("transmissionStateChanged")
        .filterValue(IRadio::TRANSMISSION_STATE_TRANSMITTING)
        .assertEvent([](const MatchContext& c) {
            auto transmission = openingTransmission(c);
            return transmission && transmission->getPacket()->getTreeId() == c.get("openingRequestTree").intValue();
        }).within(0.001);
}

inline bool startsAfterOpeningCts(const MatchContext& c)
{
    return openingTransmission(c)->getStartTime().raw() == c.get("openingResponseEnd").intValue() + c.get("openingResponseSifs").intValue();
}

inline EventPattern selectedOpeningRequestAtAp()
{
    return on("ap.wlan[0].mac").signal("packetReceivedFromLower")
        .filterEvent([](const MatchContext& c) { return c.event.treeId == c.get("openingRequestTree").intValue(); })
        .assertEvent([](const MatchContext& c) {
            return isIntactBlockAckTestFrame(c.event.packet) && c.event.packet->findTag<SignalTimeInd>() &&
                c.event.packet->findTag<Ieee80211ModeInd>();
        });
}

// The caller captures the outbound request tree. Select the corresponding AP
// reception before checking the AP's SIFS response and its copy at the station.
inline void expectOpeningResponse(ProtocolTest& test, EventPattern request, const char *responseFilter,
        const std::shared_ptr<RadioTransmissionStarts>& apTransmissions, const char *description,
        MatchPredicate checkResponse = {})
{
    test.once(request.capture("openingResponseStart", [](const PacketEvent& e) {
            auto end = e.packet->getTag<SignalTimeInd>()->getEndTime();
            auto sifs = e.packet->getTag<Ieee80211ModeInd>()->getMode()->getSifsTime();
            return cValue((end + sifs).raw());
        }).within(0.002))
        .once(on("ap.wlan[0].mac").signal("packetSentToLower").filterPacket(responseFilter)
            .capture("openingResponseTree", captureOpeningRequest)
            .describe("the AP sends a response to the selected request").within(0.001))
        .once(on("sta1.wlan[0].mac").signal("packetReceivedFromLower").filterPacket(responseFilter)
            .assertEvent([apTransmissions](const MatchContext& c) {
                auto start = apTransmissions->starts.find(c.event.treeId);
                auto header = c.event.packet->peekAtFront<Ieee80211MacHeader>();
                return c.event.treeId == c.get("openingResponseTree").intValue() &&
                    start != apTransmissions->starts.end() && start->second.raw() == c.get("openingResponseStart").intValue() &&
                    header->getReceiverAddress().getInt() == static_cast<uint64_t>(c.get("originator").intValue()) &&
                    isIntactBlockAckTestFrame(c.event.packet);
            })
            .assertEvent([checkResponse](const MatchContext& c) { return !checkResponse || checkResponse(c); })
            .capture("openingResponseEnd", [](const PacketEvent& e) {
                return cValue(e.packet->getTag<SignalTimeInd>()->getEndTime().raw());
            })
            .capture("openingResponseSifs", [](const PacketEvent& e) {
                return cValue(e.packet->getTag<Ieee80211ModeInd>()->getMode()->getSifsTime().raw());
            })
            .capture("openingReservationEnd", [](const PacketEvent& e) {
                auto end = e.packet->getTag<SignalTimeInd>()->getEndTime();
                return cValue((end + e.packet->peekAtFront<Ieee80211MacHeader>()->getDurationField()).raw());
            })
            .describe(description).within(0.001));
}

inline void expectOpeningCts(ProtocolTest& test, const std::shared_ptr<RadioTransmissionStarts>& apTransmissions)
{
    auto request = selectedOpeningRequestAtAp().assertEvent([](const MatchContext& c) {
        auto rts = c.event.packet->peekAtFront<Ieee80211RtsFrame>();
        return matchesBlockAckTestPeers(c, *rts, false);
    }).describe("the AP receives the selected opening RTS");
    expectOpeningResponse(test, request, "has(Ieee80211CtsFrame)", apTransmissions,
        "the station receives the CTS sent by the AP one SIFS after the selected RTS");
}

inline bool matchesOpeningData(const MatchContext& c, const Ieee80211DataHeader& data, AckPolicy policy)
{
    return matchesBlockAckTestPeers(c, data, false) && data.getTid() == c.get("tid").intValue() &&
        data.getAckPolicy() == policy;
}

inline EventPattern openingDataAtAp(AckPolicy policy)
{
    return selectedOpeningRequestAtAp().assertEvent([policy](const MatchContext& c) {
        return matchesOpeningData(c, *c.event.packet->peekAtFront<Ieee80211DataHeader>(), policy);
    }).capture("dataSequence", [](const PacketEvent& e) {
        return cValue(e.packet->peekAtFront<Ieee80211DataHeader>()->getSequenceNumber().get());
    }).capture("dataFragment", [](const PacketEvent& e) {
        return cValue(e.packet->peekAtFront<Ieee80211DataHeader>()->getFragmentNumber());
    }).describe("the AP receives the selected opening DATA");
}

inline bool matchesOpeningBar(const MatchContext& c, const Ieee80211BasicBlockAckReq& bar)
{
    return matchesBlockAckTestPeers(c, bar, false) && bar.getTidInfo() == c.get("tid").intValue() &&
        bar.getStartingSequenceNumber().get() == c.get("dataSequence").intValue() &&
        bar.getFragmentNumber() == c.get("dataFragment").intValue();
}

inline void expectOpeningBasicBlockAck(ProtocolTest& test, const std::shared_ptr<RadioTransmissionStarts>& apTransmissions,
        MatchPredicate checkReservation = {})
{
    auto request = selectedOpeningRequestAtAp().assertEvent([](const MatchContext& c) {
        return matchesOpeningBar(c, *c.event.packet->peekAtFront<Ieee80211BasicBlockAckReq>());
    }).describe("the AP receives the selected Basic BAR for the opening DATA");
    expectOpeningResponse(test, request, "has(Ieee80211BasicBlockAck)", apTransmissions,
        "the station receives the AP's Basic Block Ack for the selected BAR and DATA", [checkReservation](const MatchContext& c) {
            auto reply = c.event.packet->peekAtFront<Ieee80211BasicBlockAck>();
            auto fragment = c.get("dataFragment").intValue();
            return matchesBlockAckTestPeers(c, *reply, true) && reply->getTidInfo() == c.get("tid").intValue() &&
                reply->getStartingSequenceNumber().get() == c.get("dataSequence").intValue() &&
                reply->getFragmentNumber() == fragment && reply->getBlockAckBitmap(0).getBit(fragment) &&
                (!checkReservation || checkReservation(c));
        });
}

} // namespace inet::protocoltest

#endif
