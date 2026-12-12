// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_PROTOCOLTEST_WIFI_WIFIUDPPAYLOADTESTSUPPORT_H
#define __INET_PROTOCOLTEST_WIFI_WIFIUDPPAYLOADTESTSUPPORT_H

#include "ProtocolTest.h"
#include "inet/applications/base/ApplicationPacket_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

namespace inet::protocoltest {

inline cValue captureUdpPayload(const PacketEvent& e)
{
    auto header = e.packet->peekAtFront<UdpHeader>();
    return cValue(e.packet->peekDataAt<ApplicationPacket>(header->getChunkLength())->getChunkId());
}

inline bool isSelectedUdpPayload(const MatchContext& c)
{
    auto payload = dynamicPtrCast<const ApplicationPacket>(c.event.packet->peekData());
    return payload && payload->getChunkId() == c.get("payloadId").intValue();
}

} // namespace inet::protocoltest

#endif
