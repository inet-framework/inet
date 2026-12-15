//
// Copyright (C) 2006 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/linklayer/ieee80211/mgmt/Ieee80211MgmtAdhoc.h"

#include "inet/linklayer/common/MacAddressTag_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211SubtypeTag_m.h"
#include "inet/linklayer/ieee80211/mgmt/Ieee80211BeaconInterval.h"
#include "inet/linklayer/ieee80211/mgmt/Ieee80211HtMgmtElements.h"
#include "inet/networklayer/common/NetworkInterface.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211RadioChannelChangedDetails.h"

namespace inet {

namespace ieee80211 {

Define_Module(Ieee80211MgmtAdhoc);

static const simsignal_t radioChannelChangedSignal = cComponent::registerSignal("radioChannelChanged");
static constexpr uint16_t IBSS_CAPABILITY = 1 << 1; // IEEE Std 802.11-2024, 9.4.1.4

Ieee80211MgmtAdhoc::~Ieee80211MgmtAdhoc()
{
    cancelAndDelete(beaconTimer);
}

void Ieee80211MgmtAdhoc::initialize(int stage)
{
    Ieee80211MgmtBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        mib->mode = Ieee80211Mib::INDEPENDENT;
        const char *bssid = par("ibssBssid").stringValue();
        if (*bssid) {
            ibssBssid.setAddress(bssid);
            if (ibssBssid.isMulticast() || !ibssBssid.isLocal())
                throw cRuntimeError("ibssBssid must be a locally administered individual address");
            ssid = par("ssid").stdstringValue();
            if (ssid.empty() || ssid.size() > 32)
                throw cRuntimeError("The IBSS SSID must contain 1 to 32 octets");
            beaconInterval = normalizeIeee80211BeaconInterval(par("beaconInterval"));
            beaconTimer = new cMessage("ibssBeacon");
            getContainingNicModule(this)->subscribe(radioChannelChangedSignal, this);
        }
    }
}

void Ieee80211MgmtAdhoc::start()
{
    Ieee80211MgmtBase::start();
    if (beaconTimer != nullptr) {
        mib->bssData.bssid = ibssBssid;
        scheduleAfter(uniform(0, beaconInterval), beaconTimer);
    }
}

void Ieee80211MgmtAdhoc::stop()
{
    if (beaconTimer != nullptr)
        cancelEvent(beaconTimer);
    peerBeaconExpiry.clear();
    Ieee80211MgmtBase::stop();
}

void Ieee80211MgmtAdhoc::receiveSignal(cComponent *source, simsignal_t signalID, intval_t value, cObject *details)
{
    Enter_Method("%s", cComponent::getSignalName(signalID));
    ASSERT(signalID == radioChannelChangedSignal);
    auto channel = check_and_cast<const physicallayer::Ieee80211RadioChannelChangedDetails *>(details);
    if (radioBand != channel->getBand() || !mib->hasPrimaryChannel() || mib->requirePrimaryChannel() != value ||
            mib->getHtOperation().secondaryChannelOffset != channel->getSecondaryChannelOffset()) {
        peerBeaconExpiry.clear();
        mib->clearPeerHtCapabilities();
    }
    radioBand = channel->getBand();
    mib->setPrimaryChannel(value, radioBand, channel->getOperatingWidth(), channel->getSecondaryChannelOffset());
}

void Ieee80211MgmtAdhoc::handleTimer(cMessage *msg)
{
    ASSERT(msg == beaconTimer);
    for (auto it = peerBeaconExpiry.begin(); it != peerBeaconExpiry.end();) {
        if (it->second <= simTime()) {
            auto peer = it->first;
            it = peerBeaconExpiry.erase(it);
            mib->removePeerHtCapabilities(peer);
        }
        else
            ++it;
    }
    if (radioBand && mib->qos && mib->isHtOperationSupported() && mib->getHtOperation().operatingChannelWidth == MHz(20))
        sendBeacon();
    scheduleAfter(beaconInterval, beaconTimer);
}

void Ieee80211MgmtAdhoc::sendBeacon()
{
    const auto& body = makeShared<Ieee80211BeaconFrame>();
    body->setCapabilityInformation(IBSS_CAPABILITY);
    body->setSSID(ssid.c_str());
    body->setBeaconInterval(beaconInterval);
    setSupportedRateElements(body);
    auto operation = mib->getHtOperation();
    auto frequency = radioBand->getCenterFrequency(operation.primaryChannel);
    if (frequency >= GHz(2.4) && frequency < GHz(2.5))
        body->setChannelNumber(radioBand->getStandardChannelNumber(operation.primaryChannel));
    // IEEE Std 802.11-2024, 9.4.2.6: IBSS Parameter Set with a zero ATIM window.
    const uint8_t ibssParameterSet[] = {6, 2, 0, 0};
    body->setUnmodelledElementsArraySize(sizeof(ibssParameterSet));
    for (size_t i = 0; i < sizeof(ibssParameterSet); ++i)
        body->setUnmodelledElements(i, ibssParameterSet[i]);
    body->setUnmodelledElementPositionsArraySize(1);
    body->setUnmodelledElementPositions(0, body->getChannelNumber() == -1 ? 2 : 3);
    addHtCapabilities(body);
    // The IBSS HT Protection and RIFS Mode fields are reserved (10.27.3.2 and 10.27.3.3).
    operation.protectionMode = Ieee80211HtProtectionMode::NO_PROTECTION;
    operation.rifsMode = false;
    setHtOperation(body, radioBand, operation);
    body->setChunkLength(B(12 + 2 + ssid.length() + (body->getChannelNumber() == -1 ? 0 : 3) + sizeof(ibssParameterSet)) +
            getSupportedRateElementsLength(body) + getHtMgmtElementsLength(body));
    auto packet = new Packet("IBSS Beacon");
    packet->addTag<MacAddressReq>()->setDestAddress(MacAddress::BROADCAST_ADDRESS);
    packet->addTag<Ieee80211SubtypeReq>()->setSubtype(ST_BEACON);
    packet->insertAtBack(body);
    sendDown(packet);
}

void Ieee80211MgmtAdhoc::handleCommand(int msgkind, cObject *ctrl)
{
    throw cRuntimeError("handleCommand(): no commands supported");
}

void Ieee80211MgmtAdhoc::handleAuthenticationFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleDeauthenticationFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleAssociationRequestFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleAssociationResponseFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleReassociationRequestFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleReassociationResponseFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleDisassociationFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleBeaconFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    const auto& peer = header->getTransmitterAddress();
    if (beaconTimer == nullptr || !radioBand || !mib->qos || !mib->isHtOperationSupported() ||
            header->getAddress3() != ibssBssid || peer == mib->address || peer.isMulticast() || peer.isUnspecified()) {
        dropManagementFrame(packet);
        return;
    }
    const auto& body = packet->peekData<Ieee80211BeaconFrame>();
    if ((body->getCapabilityInformation() & 3) != IBSS_CAPABILITY || body->getSSID() != ssid ||
            !body->getHtCapabilitiesPresent() || !body->getHtOperationPresent() ||
            body->getHtOperation().primaryChannel != radioBand->getStandardChannelNumber(mib->requirePrimaryChannel()) ||
            body->getHtOperation().secondaryChannelOffset != 0 || body->getHtOperation().staChannelWidth40Mhz ||
            mib->getHtOperation().operatingChannelWidth != MHz(20)) {
        dropManagementFrame(packet);
        return;
    }
    Ieee80211HtCapabilities capabilities;
    std::string reason;
    if (!decodeHtCapabilities(body->getHtCapabilities(), capabilities, reason)) {
        EV_WARN << "Ignoring IBSS beacon from " << peer << ": " << reason << endl;
        dropManagementFrame(packet);
        return;
    }
    peerBeaconExpiry[peer] = simTime() + 3 * beaconInterval;
    auto state = mib->findPeerHtState(peer);
    const auto& operation = mib->getHtOperation();
    if (state == nullptr || !(state->advertisedCapabilities == capabilities) ||
            !(state->negotiatedCapabilities.operation == operation))
        mib->setPeerHtCapabilities(peer, capabilities, operation);
    delete packet;
}

void Ieee80211MgmtAdhoc::handleProbeRequestFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

void Ieee80211MgmtAdhoc::handleProbeResponseFrame(Packet *packet, const Ptr<const Ieee80211MgmtHeader>& header)
{
    dropManagementFrame(packet);
}

} // namespace ieee80211

} // namespace inet

