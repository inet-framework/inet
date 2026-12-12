// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_TEST_WIFIMANAGEMENTREQUESTSTATION_H
#define __INET_TEST_WIFIMANAGEMENTREQUESTSTATION_H

#include "inet/linklayer/common/MacAddressTag_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211SubtypeTag_m.h"
#include "inet/linklayer/ieee80211/mgmt/Ieee80211HtMgmtElements.h"
#include "inet/linklayer/ieee80211/mgmt/Ieee80211MgmtAdhoc.h"

namespace inet::ieee80211 {

// Script individual requests while leaving MAC contention, retries and ACKs to INET.
class WifiManagementRequestStation : public Ieee80211MgmtAdhoc
{
  protected:
    msgid_t sendRequest(const char *name, const Ptr<Ieee80211MgmtFrame>& body, int subtype, const MacAddress& ap)
    {
        auto packet = new Packet(name, body);
        packet->addTag<MacAddressReq>()->setDestAddress(ap);
        packet->addTag<Ieee80211SubtypeReq>()->setSubtype(subtype);
        auto treeId = packet->getTreeId();
        sendDown(packet);
        return treeId;
    }

  public:
    msgid_t authenticate(const MacAddress& ap)
    {
        Enter_Method("authenticate");
        auto request = makeShared<Ieee80211AuthenticationFrame>();
        request->setSequenceNumber(1);
        request->setChunkLength(B(6));
        return sendRequest("AuthenticationRequest", request, ST_AUTHENTICATION, ap);
    }

    msgid_t associate(const MacAddress& ap, const char *ssid, bool reassociate = false)
    {
        Enter_Method("associate");
        Ptr<Ieee80211AssociationRequestFrame> request;
        if (reassociate) {
            auto body = makeShared<Ieee80211ReassociationRequestFrame>();
            body->setCurrentAP(ap);
            request = body;
        }
        else
            request = makeShared<Ieee80211AssociationRequestFrame>();
        request->setSSID(ssid);
        setSupportedRateElements(request);
        if (mib->isHtOperationSupported()) {
            request->setHtCapabilitiesPresent(true);
            request->setHtCapabilities(makeHtCapabilitiesElement(mib->localHtCapabilities));
        }
        request->setChunkLength(B(6 + (reassociate ? 6 : 0) + strlen(ssid)) +
                getSupportedRateElementsLength(request) + getHtMgmtElementsLength(request));
        return sendRequest(reassociate ? "ReassociationRequest" : "AssociationRequest", request,
                reassociate ? ST_REASSOCIATIONREQUEST : ST_ASSOCIATIONREQUEST, ap);
    }
};

} // namespace inet::ieee80211

#endif
