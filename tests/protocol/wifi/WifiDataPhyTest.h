// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFIDATAPHYTEST_H
#define __INET_PROTOCOLTEST_WIFI_WIFIDATAPHYTEST_H

#include "WifiTestSupport.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/INarrowbandSignalAnalogModel.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Transmission.h"

namespace inet::protocoltest {

inline ProtocolTest testDataPhy(const char *testName, const char *description,
        std::function<bool(const Ieee80211Transmission&)> check)
{
    return ProtocolTest(testName)
        .once(on("sta1.wlan[0].mac").signal("packetSentToLower")
            .filterPacket("(ieee80211mac.type == 32 || ieee80211mac.type == 40) && udp.destPort == 5000")
            .capture("dataTree", [](const PacketEvent& e) { return cValue(e.treeId); })
            .describe("the station submits the uplink UDP DATA").within(2.5))
        .once(on("sta1.wlan[0].radio").signal("transmissionStateChanged")
            .filterValue(IRadio::TRANSMISSION_STATE_TRANSMITTING)
            .assertEvent([check](const MatchContext& c) {
                auto radio = check_and_cast<const IRadio *>(c.event.module);
                auto transmission = dynamic_cast<const Ieee80211Transmission *>(radio->getTransmissionInProgress());
                if (!transmission || transmission->getPacket()->getTreeId() != c.get("dataTree").intValue())
                    return false;
                auto mode = transmission->getMode();
                auto analog = check_and_cast<const INarrowbandSignalAnalogModel *>(transmission->getAnalogModel());
                if (!check(*transmission) || analog->getBandwidth() != mode->getDataMode()->getBandwidth())
                    throw cRuntimeError("Unexpected DATA PPDU at %s and %s (HT MCS %d, VHT MCS %d, %d streams, DATA symbol interval %s)",
                            analog->getBandwidth().str().c_str(), mode->getDataMode()->getNetBitrate().str().c_str(),
                            mode->getHtMcsIndex(), mode->getVhtMcsIndex(), mode->getDataMode()->getNumberOfSpatialStreams(),
                            mode->getDataMode()->getSymbolInterval().str().c_str());
                return true;
            }).describe(description).within(0.001));
}

inline EventPattern dataPhyReception(bps expected)
{
    return on("ap.wlan[0].mac").signal("packetReceivedFromLower")
        .filterEvent([](const MatchContext& c) { return c.event.treeId == c.get("dataTree").intValue(); })
        .assertEvent([expected](const MatchContext& c) {
            const auto reception = c.event.packet->findTag<Ieee80211ModeInd>();
            return !c.event.packet->hasBitError() && reception && reception->getMode()->getDataMode()->getNetBitrate() == expected;
        }).describe("the AP receives the same DATA at the selected rate").within(0.002);
}

} // namespace inet::protocoltest

#endif
