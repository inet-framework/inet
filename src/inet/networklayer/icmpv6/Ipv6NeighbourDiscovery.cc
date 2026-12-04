//
// Copyright (C) 2005 OpenSim Ltd.
// Copyright (C) 2005 Wei Yang, Ng
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/networklayer/icmpv6/Ipv6NeighbourDiscovery.h"

#include <algorithm>

#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/Simsignals.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/HopLimitTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/contract/IInterfaceTable.h"
#include "inet/networklayer/icmpv6/Icmpv6.h"
#include "inet/networklayer/ipv6/Ipv6Header.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/networklayer/ipv6/Mipv6InterfaceData.h"
#include "inet/networklayer/ipv6/Ipv6RoutingTable.h"

#ifdef INET_WITH_MIPV6
#include "inet/networklayer/mipv6/Mipv6.h"
#endif

namespace inet {

#define MK_ASSIGN_LINKLOCAL_ADDRESS    0
#define MK_SEND_PERIODIC_RTRADV        1
#define MK_SEND_SOL_RTRADV             2
#define MK_INITIATE_RTRDIS             3
#define MK_DAD_TIMEOUT                 4
#define MK_RD_TIMEOUT                  5
#define MK_NUD_TIMEOUT                 6
#define MK_AR_TIMEOUT                  7
#define MK_ADDRESS_EXPIRY              8
#define MK_ADDRESS_PROBE_TIMEOUT       9

Define_Module(Ipv6NeighbourDiscovery);

simsignal_t Ipv6NeighbourDiscovery::startDadSignal = registerSignal("startDad");
simsignal_t Ipv6NeighbourDiscovery::dadCompletedSignal = registerSignal("dadCompleted");
simsignal_t Ipv6NeighbourDiscovery::dadFailedSignal = registerSignal("dadFailed");

Ipv6NeighbourDiscovery::Ipv6NeighbourDiscovery()
    : neighbourCache(*this)
{
}

Ipv6NeighbourDiscovery::~Ipv6NeighbourDiscovery()
{
    cancelAndDelete(assignLinkLocalAddrTimer);
    cancelAndDelete(addressExpiryTimer);

    for (auto *msg : raTimerList)
        cancelAndDelete(msg);

    for (auto *entry : dadList) {
        cancelAndDelete(entry->timeoutMsg);
        delete entry;
    }

    for (auto *entry : addressProbeList) {
        cancelAndDelete(entry->timeoutMsg);
        delete entry;
    }

    for (auto *entry : rdList) {
        cancelAndDelete(entry->timeoutMsg);
        delete entry;
    }

    for (auto *entry : advIfList) {
        cancelAndDelete(entry->raTimeoutMsg);
        delete entry;
    }

    while (!pendingQueue.isEmpty())
        delete pendingQueue.pop();
}

void Ipv6NeighbourDiscovery::initialize(int stage)
{
    OperationalBase::initialize(stage);

    if (stage == INITSTAGE_LOCAL) {
        const char *checksumModeString = par("checksumMode");
        checksumMode = parseChecksumMode(checksumModeString, false);
        WATCH(numSent);
        WATCH(numReceived);
        WATCH_EXPR("numNeighbors", neighbourCache.getNumNeighbours());
        WATCH_EXPR("numPending", pendingQueue.getLength());

        ift.reference(this, "interfaceTableModule", true);
        rt6.reference(this, "routingTableModule", true);
        icmpv6.reference(this, "icmpv6Module", true);

        detectL2Movement = par("detectL2Movement");
        if (detectL2Movement)
            getContainingNode(this)->subscribe(l2AssociatedSignal, this);

        sendGratuitousNa = par("sendGratuitousNa");

        pendingQueue.setName("pendingQueue");
    }
    else if (stage == INITSTAGE_NETWORK_CONFIGURATION) {
        // Apply NDP parameters from NED to all interfaces as defaults.
        // This runs BEFORE the Ipv6NodeConfigurator applies per-interface
        // XML overrides at INITSTAGE_NETWORK_ADDRESS_ASSIGNMENT.
        int dupAddrDetectTransmits = par("dupAddrDetectTransmits");
        bool optimisticDad = par("optimisticDad");
        simtime_t retransTimer = par("retransTimer");
        simtime_t baseReachableTime = par("baseReachableTime");
        simtime_t advReachableTime = par("advReachableTime");
        simtime_t minRAInterval = par("minIntervalBetweenRAs");
        simtime_t maxRAInterval = par("maxIntervalBetweenRAs");
        for (int i = 0; i < ift->getNumInterfaces(); i++) {
            NetworkInterface *ie = ift->getInterface(i);
            if (ie->isLoopback())
                continue;

            auto ipv6Data = ie->getProtocolDataForUpdate<Ipv6InterfaceData>();
            ipv6Data->setDupAddrDetectTransmits(dupAddrDetectTransmits);
            ipv6Data->setOptimisticDad(optimisticDad);
            ipv6Data->setRetransTimer(retransTimer);
            ipv6Data->setBaseReachableTime((uint)baseReachableTime.dbl());

            if (ipv6Data->getAdvSendAdvertisements()) {
                ipv6Data->setMinRtrAdvInterval(minRAInterval.dbl());
                ipv6Data->setMaxRtrAdvInterval(maxRAInterval.dbl());
                ipv6Data->setAdvReachableTime((int)advReachableTime.dbl());
            }
        }
    }
    else if (stage == INITSTAGE_NETWORK_LAYER) {
        if (rt6->isMobileNode())
#ifdef INET_WITH_MIPV6
            mipv6.reference(this, "mipv6Module", true);
#else
            throw cRuntimeError("Node is configured as a mobile node, but INET was compiled without Mobile IPv6 (MIPv6) support");
#endif
    }
}

void Ipv6NeighbourDiscovery::handleMessageWhenUp(cMessage *msg)
{
    if (msg->isSelfMessage()) {
        EV_TRACE << "Self message received!\n";

        if (msg->getKind() == MK_SEND_PERIODIC_RTRADV) {
            EV_INFO << "Sending periodic RA\n";
            sendPeriodicRa(msg);
        }
        else if (msg->getKind() == MK_SEND_SOL_RTRADV) {
            EV_INFO << "Sending solicited RA\n";
            sendSolicitedRa(msg);
        }
        else if (msg->getKind() == MK_ASSIGN_LINKLOCAL_ADDRESS) {
            EV_INFO << "Assigning Link Local Address\n";
            assignLinkLocalAddress(msg);
        }
        else if (msg->getKind() == MK_ADDRESS_EXPIRY) {
            EV_INFO << "Removing expired addresses\n";
            processAddressExpiry();
        }
        else if (msg->getKind() == MK_DAD_TIMEOUT) {
            EV_INFO << "DAD Timeout message received\n";
            processDadTimeout(msg);
        }
        else if (msg->getKind() == MK_ADDRESS_PROBE_TIMEOUT) {
            EV_INFO << "Address probe timeout message received\n";
            processAddressProbeTimeout(msg);
        }
        else if (msg->getKind() == MK_RD_TIMEOUT) {
            EV_INFO << "Router Discovery message received\n";
            processRdTimeout(msg);
        }
        else if (msg->getKind() == MK_INITIATE_RTRDIS) {
            EV_INFO << "initiate router discovery.\n";
            initiateRouterDiscovery(msg);
        }
        else if (msg->getKind() == MK_NUD_TIMEOUT) {
            EV_INFO << "NUD Timeout message received\n";
            processNudTimeout(msg);
        }
        else if (msg->getKind() == MK_AR_TIMEOUT) {
            EV_INFO << "Address Resolution Timeout message received\n";
            processArTimeout(msg);
        }
        else
            throw cRuntimeError("Unrecognized self-message kind %d (%s)", msg->getKind(), msg->getName());
    }
    else if (auto packet = dynamic_cast<Packet *>(msg)) {
        auto protocol = packet->getTag<PacketProtocolTag>()->getProtocol();
        if (protocol == &Protocol::icmpv6) {
            numReceived++;
            // This information will serve as input parameters to various processors.
            const auto& ndMsg = packet->peekAtFront<Icmpv6Header>();
            processNDMessage(packet, ndMsg.get()); // KLUDGE remove get()
        }
        else { // not ND message
            processIpv6Datagram(packet);
        }
    }
    else
        throw cRuntimeError("Received message '%s' (%s) with unexpected type", msg->getName(), msg->getClassName());
}

void Ipv6NeighbourDiscovery::processNDMessage(Packet *packet, const Icmpv6Header *icmpv6Header)
{
    switch(icmpv6Header->getType()) {
        case ICMPv6_ROUTER_SOL:
            processRsPacket(packet, check_and_cast<const Ipv6RouterSolicitation *>(icmpv6Header));
            break;

        case ICMPv6_ROUTER_AD:
            processRaPacket(packet, check_and_cast<const Ipv6RouterAdvertisement *>(icmpv6Header));
            break;

        case ICMPv6_NEIGHBOUR_SOL:
            processNsPacket(packet, check_and_cast<const Ipv6NeighbourSolicitation *>(icmpv6Header));
            break;

        case ICMPv6_NEIGHBOUR_AD:
            processNaPacket(packet, check_and_cast<const Ipv6NeighbourAdvertisement *>(icmpv6Header));
            break;

        case ICMPv6_REDIRECT:
            processRedirectPacket(packet, check_and_cast<const Ipv6Redirect *>(icmpv6Header));
            break;

        default:
            throw cRuntimeError("Unrecognized ND message type %d", (int)icmpv6Header->getType());
    }
}

void Ipv6NeighbourDiscovery::finish()
{
}

void Ipv6NeighbourDiscovery::processIpv6Datagram(Packet *packet)
{
    const auto& msg = packet->peekAtFront<Ipv6Header>();
    EV_INFO << "Packet " << packet << " arrived from Ipv6 module.\n";

    Ipv6NdControlInfo *ctrl = check_and_cast<Ipv6NdControlInfo *>(packet->getControlInfo());
    int nextHopIfID = ctrl->getInterfaceId();
    Ipv6Address nextHopAddr = ctrl->getNextHop();

    if (nextHopIfID == -1 || nextHopAddr.isUnspecified()) {
        EV_INFO << "Determining Next Hop" << endl;
        nextHopAddr = determineNextHop(msg->getDestAddress(), nextHopIfID);
        ctrl->setInterfaceId(nextHopIfID);
        ctrl->setNextHop(nextHopAddr);
    }

    if (nextHopIfID == -1) {
        // draft-ietf-ipv6-2461bis-04 has omitted on-link assumption.
        // draft-ietf-v6ops-onlinkassumption-03 explains why.
        delete packet->removeControlInfo();
        icmpv6->sendErrorMessage(packet, ICMPv6_DESTINATION_UNREACHABLE, NO_ROUTE_TO_DEST);
        delete packet;
        return;
    }

    EV_INFO << "Next Hop Address is: " << nextHopAddr << " on interface: " << nextHopIfID << endl;

    // RFC2461: Section 5.2 Conceptual Sending Algorithm
    // Once the IP address of the next-hop node is known, the sender examines the
    // Neighbor Cache for link-layer information about that neighbor.
    Neighbour *nce = neighbourCache.lookup(nextHopAddr, nextHopIfID);

    if (nce == nullptr) {
        EV_INFO << "No Entry exists in the Neighbour Cache.\n";
        NetworkInterface *ie = ift->getInterfaceById(nextHopIfID);
        if (ie->isPointToPoint()) {
            // the sender creates one, sets its state to STALE,
            EV_DETAIL << "Creating an STALE entry in the neighbour cache.\n";
            nce = neighbourCache.addNeighbour(nextHopAddr, nextHopIfID, MacAddress::UNSPECIFIED_ADDRESS);
        }
        else {
            // the sender creates one, sets its state to INCOMPLETE,
            EV_DETAIL << "Creating an INCOMPLETE entry in the neighbour cache.\n";
            nce = neighbourCache.addNeighbour(nextHopAddr, nextHopIfID);

            // initiates Address Resolution,
            EV_DETAIL << "Initiating Address Resolution for:" << nextHopAddr
                      << " on Interface:" << nextHopIfID << endl;
            initiateAddressResolution(msg->getSrcAddress(), nce);
        }
    }

    /*
     * A host is capable of sending packets to a destination in all states except INCOMPLETE
     * or when there is no corresponding NC entry. In INCOMPLETE state the data packets are
     * queued pending completion of address resolution.
     */
    switch (nce->reachabilityState) {
        case Ipv6NeighbourCache::INCOMPLETE:
            EV_INFO << "Reachability State is INCOMPLETE. Address Resolution already initiated.\n";
            EV_INFO << "Add packet to entry's queue until Address Resolution is complete.\n";
            bubble("Packet added to queue until Address Resolution is complete.");
            nce->pendingPackets.push_back(packet);
            pendingQueue.insert(packet);
            break;
        case Ipv6NeighbourCache::STALE:
            EV_INFO << "Reachability State is STALE.\n";
            send(packet, "ipv6Out");
            initiateNeighbourUnreachabilityDetection(nce);
            break;
        case Ipv6NeighbourCache::REACHABLE:
            EV_INFO << "Next hop is REACHABLE, sending packet to next-hop address.";
            send(packet, "ipv6Out");
            break;
        case Ipv6NeighbourCache::DELAY:
            if (nce->macAddress.isUnspecified()) {
                EV_INFO << "Next hop is in DELAY state but has no MAC address. Queuing packet.\n";
                nce->pendingPackets.push_back(packet);
                pendingQueue.insert(packet);
            }
            else {
                EV_INFO << "Next hop is in DELAY state, sending packet to next-hop address.";
                send(packet, "ipv6Out");
            }
            break;
        case Ipv6NeighbourCache::PROBE:
            if (nce->macAddress.isUnspecified()) {
                EV_INFO << "Next hop is in PROBE state but has no MAC address. Queuing packet.\n";
                nce->pendingPackets.push_back(packet);
                pendingQueue.insert(packet);
            }
            else {
                EV_INFO << "Next hop is in PROBE state, sending packet to next-hop address.";
                send(packet, "ipv6Out");
            }
            break;
        default:
            throw cRuntimeError("Unknown neighbour cache entry state %d", (int)nce->reachabilityState);
            break;
    }
}

Ipv6NeighbourDiscovery::AdvIfEntry *Ipv6NeighbourDiscovery::fetchAdvIfEntry(NetworkInterface *ie)
{
    for (auto advIfEntry : advIfList) {
        if (advIfEntry->interfaceId == ie->getInterfaceId()) {
            return advIfEntry;
        }
    }
    return nullptr;
}

Ipv6NeighbourDiscovery::RdEntry *Ipv6NeighbourDiscovery::fetchRdEntry(NetworkInterface *ie)
{
    for (auto rdEntry : rdList) {
        if (rdEntry->interfaceId == ie->getInterfaceId()) {
            return rdEntry;
        }
    }
    return nullptr;
}

const MacAddress& Ipv6NeighbourDiscovery::resolveNeighbour(const Ipv6Address& nextHop, int interfaceId)
{
    Enter_Method("resolveNeighbor(%s,if=%d)", nextHop.str().c_str(), interfaceId);

    Neighbour *nce = neighbourCache.lookup(nextHop, interfaceId);

    if (!nce || nce->reachabilityState == Ipv6NeighbourCache::INCOMPLETE)
        return MacAddress::UNSPECIFIED_ADDRESS;

    if (nce->reachabilityState == Ipv6NeighbourCache::STALE) {
        initiateNeighbourUnreachabilityDetection(nce);
    }
    else if (nce->reachabilityState == Ipv6NeighbourCache::REACHABLE &&
             simTime() > nce->reachabilityExpires)
    {
        nce->reachabilityState = Ipv6NeighbourCache::STALE;
        initiateNeighbourUnreachabilityDetection(nce);
    }
    else if (nce->reachabilityState != Ipv6NeighbourCache::REACHABLE) {
        // reachability state must be either in DELAY or PROBE
        ASSERT(nce->reachabilityState == Ipv6NeighbourCache::DELAY ||
                nce->reachabilityState == Ipv6NeighbourCache::PROBE);
        EV_INFO << "NUD in progress.\n";
    }

    // else the entry is REACHABLE and no further action is required here.
    return nce->macAddress;
}

void Ipv6NeighbourDiscovery::reachabilityConfirmed(const Ipv6Address& neighbour, int interfaceId)
{
    Enter_Method("reachabilityConfirmed(%s,if=%d)", neighbour.str().c_str(), interfaceId);
    // hmmm... this should only be invoked if a TCP ACK was received and NUD is
    // currently being performed on the neighbour where the TCP ACK was received from.

    Neighbour *nce = neighbourCache.lookup(neighbour, interfaceId);
    if (!nce)
        throw cRuntimeError("Model error: neighbour %s (if=%d) not found in cache", neighbour.str().c_str(), interfaceId);

    cMessage *msg = nce->nudTimeoutEvent;
    if (msg != nullptr) {
        EV_INFO << "NUD in progress. Cancelling NUD Timer\n";
        bubble("Reachability Confirmed via NUD.");
        cancelAndDelete(msg);
        nce->nudTimeoutEvent = nullptr;
    }

    // TODO (see header file for description)
    /*A neighbor is considered reachable if the node has recently received
       a confirmation that packets sent recently to the neighbor were
       received by its IP layer.  Positive confirmation can be gathered in
       two ways: hints from upper layer protocols that indicate a connection
       is making "forward progress", or receipt of a Neighbor Advertisement
       message that is a response to a Neighbor Solicitation message.

       A connection makes "forward progress" if the packets received from a
       remote peer can only be arriving if recent packets sent to that peer
       are actually reaching it.  In TCP, for example, receipt of a (new)
       acknowledgement indicates that previously sent data reached the peer.
       Likewise, the arrival of new (non-duplicate) data indicates that

       earlier acknowledgements are being delivered to the remote peer.  If
       packets are reaching the peer, they must also be reaching the
       sender's next-hop neighbor; thus "forward progress" is a confirmation
       that the next-hop neighbor is reachable.  For off-link destinations,
       forward progress implies that the first-hop router is reachable.
       When available, this upper-layer information SHOULD be used.

       In some cases (e.g., UDP-based protocols and routers forwarding
       packets to hosts) such reachability information may not be readily
       available from upper-layer protocols.  When no hints are available
       and a node is sending packets to a neighbor, the node actively probes
       the neighbor using unicast Neighbor Solicitation messages to verify
       that the forward path is still working.

       The receipt of a solicited Neighbor Advertisement serves as
       reachability confirmation, since advertisements with the Solicited
       flag set to one are sent only in response to a Neighbor Solicitation.
       Receipt of other Neighbor Discovery messages such as Router
       Advertisements and Neighbor Advertisement with the Solicited flag set
       to zero MUST NOT be treated as a reachability confirmation.  Receipt
       of unsolicited messages only confirm the one-way path from the sender
       to the recipient node.  In contrast, Neighbor Unreachability
       Detection requires that a node keep track of the reachability of the
       forward path to a neighbor from the its perspective, not the
       neighbor's perspective.  Note that receipt of a solicited
       advertisement indicates that a path is working in both directions.
       The solicitation must have reached the neighbor, prompting it to
       generate an advertisement.  Likewise, receipt of an advertisement
       indicates that the path from the sender to the recipient is working.
       However, the latter fact is known only to the recipient; the
       advertisement's sender has no direct way of knowing that the
       advertisement it sent actually reached a neighbor.  From the
       perspective of Neighbor Unreachability Detection, only the
       reachability of the forward path is of interest.*/
}

Ipv6Address Ipv6NeighbourDiscovery::determineNextHop(const Ipv6Address& destAddr, int& outIfID)
{
    Ipv6Address nextHopAddr;
    simtime_t expiryTime;

    // RFC 2461 Section 5.2
    // Next-hop determination for a given unicast destination operates as follows.

    // The sender performs a longest prefix match against the Prefix List to
    // determine whether the packet's destination is on- or off-link.
    EV_INFO << "Find out if supplied dest addr is on-link or off-link.\n";
    const Ipv6Route *route = rt6->doLongestPrefixMatch(destAddr);

    if (route != nullptr) {
        expiryTime = route->getExpiryTime();
        outIfID = route->getInterface() ? route->getInterface()->getInterfaceId() : -1;

        // If the destination is on-link, the next-hop address is the same as the
        // packet's destination address.
        if (route->getNextHop().isUnspecified()) {
            EV_INFO << "Dest is on-link, next-hop addr is same as dest addr.\n";
            nextHopAddr = destAddr;
        }
        else {
            EV_INFO << "A next-hop address was found with the route, dest is off-link\n";
            EV_INFO << "Assume next-hop address as the selected default router.\n";
            nextHopAddr = route->getNextHop();
        }
    }
    else {
        // Otherwise, the sender selects a router from the Default Router List
        // (following the rules described in Section 6.3.6).

        EV_INFO << "No routes were found, Dest addr is off-link.\n";
        nextHopAddr = selectDefaultRouter(outIfID);
        expiryTime = 0;

        if (outIfID == -1)
            EV_INFO << "No Default Routers were found.";
        else
            EV_INFO << "Default router found.\n";
    }

    /*the results of next-hop determination computations are saved in the Destination
       Cache (which also contains updates learned from Redirect messages).*/
    rt6->updateDestCache(destAddr, nextHopAddr, outIfID, expiryTime);
    return nextHopAddr;
}

void Ipv6NeighbourDiscovery::initiateNeighbourUnreachabilityDetection(Neighbour *nce)
{
    ASSERT(nce->reachabilityState == Ipv6NeighbourCache::STALE);
    ASSERT(nce->nudTimeoutEvent == nullptr);
    const Key *nceKey = nce->nceKey;
    EV_INFO << "Initiating Neighbour Unreachability Detection";
    NetworkInterface *ie = ift->getInterfaceById(nceKey->interfaceID);
    EV_INFO << "Setting NCE state to DELAY.\n";
    /*The first time a node sends a packet to a neighbor whose entry is
       STALE, the sender changes the state to DELAY*/
    nce->reachabilityState = Ipv6NeighbourCache::DELAY;

    /*and sets a timer to expire in DELAY_FIRST_PROBE_TIME seconds.*/
    cMessage *msg = new cMessage("NUDTimeout", MK_NUD_TIMEOUT);
    msg->setContextPointer(nce);
    nce->nudTimeoutEvent = msg;
    scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->_getDelayFirstProbeTime(), msg);
}

void Ipv6NeighbourDiscovery::processNudTimeout(cMessage *timeoutMsg)
{
    EV_INFO << "NUD has timed out\n";
    Neighbour *nce = (Neighbour *)timeoutMsg->getContextPointer();

    const Key *nceKey = nce->nceKey;
    if (nceKey == nullptr)
        throw cRuntimeError("The nceKey is nullptr at nce->MAC=%s, isRouter=%d",
                nce->macAddress.str().c_str(), nce->isRouter);

    NetworkInterface *ie = ift->getInterfaceById(nceKey->interfaceID);

    if (nce->reachabilityState == Ipv6NeighbourCache::DELAY) {
        /*If the entry is still in the DELAY state when the timer expires, the
           entry's state changes to PROBE. If reachability confirmation is received,
           the entry's state changes to REACHABLE.*/
        EV_DETAIL << "Neighbour Entry is still in DELAY state.\n";
        EV_DETAIL << "Entering PROBE state. Sending NS probe.\n";
        nce->reachabilityState = Ipv6NeighbourCache::PROBE;
        nce->numProbesSent = 0;
    }

    /*If no response is received after waiting RetransTimer milliseconds
       after sending the MAX_UNICAST_SOLICIT solicitations, retransmissions cease
       and the entry SHOULD be deleted. Subsequent traffic to that neighbor will
       recreate the entry and performs address resolution again.*/
    if (nce->numProbesSent == (int)ie->getProtocolData<Ipv6InterfaceData>()->_getMaxUnicastSolicit()) {
        EV_DETAIL << "Max number of probes have been sent." << endl;
        EV_DETAIL << "Neighbour is Unreachable, removing NCE." << endl;
        neighbourCache.remove(nceKey->address, nceKey->interfaceID);
        return;
    }

    /*Upon entering the PROBE state, a node sends a unicast Neighbor Solicitation
       message to the neighbor using the cached link-layer address.*/
    createAndSendNsPacket(nceKey->address, nceKey->address,
            ie->getProtocolData<Ipv6InterfaceData>()->getPreferredAddress(), ie);
    nce->numProbesSent++;
    /*While in the PROBE state, a node retransmits Neighbor Solicitation messages
       every RetransTimer milliseconds until reachability confirmation is obtained.
       Probes are retransmitted even if no additional packets are sent to the
       neighbor.*/
    scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->getRetransTimer(), timeoutMsg);
}

Ipv6Address Ipv6NeighbourDiscovery::selectDefaultRouter(int& outIfID)
{
    EV_INFO << "Selecting default router...\n";
    // draft-ietf-ipv6-2461bis-04.txt Section 6.3.6
    /*The algorithm for selecting a router depends in part on whether or not a
       router is known to be reachable. The exact details of how a node keeps track
       of a neighbor's reachability state are covered in Section 7.3.  The algorithm
       for selecting a default router is invoked during next-hop determination when
       no Destination Cache entry exists for an off-link destination or when
       communication through an existing router appears to be failing.  Under normal
       conditions, a router would be selected the first time traffic is sent to a
       destination, with subsequent traffic for that destination using the same router
       as indicated in the Destination Cache modulo any changes to the Destination
       Cache caused by Redirect messages.

       The policy for selecting routers from the Default Router List is as
       follows:*/

    /*1) Routers that are reachable or probably reachable (i.e., in any state
       other than INCOMPLETE) SHOULD be preferred over routers whose reachability
       is unknown or suspect (i.e., in the INCOMPLETE state, or for which no Neighbor
       Cache entry exists). An implementation may choose to always return the same
       router or cycle through the router list in a round-robin fashion as long as
       it always returns a reachable or a probably reachable router when one is
       available.*/
    DefaultRouterList& defaultRouters = neighbourCache.getDefaultRouterList();
    for (auto it = defaultRouters.begin(); it != defaultRouters.end();) {
        Neighbour& nce = *it;
        if (simTime() > nce.routerExpiryTime) {
            EV_INFO << "Found an expired default router. Deleting entry...\n";
            ++it;
            neighbourCache.remove(nce.nceKey->address, nce.nceKey->interfaceID);
            continue;
        }
        if (nce.reachabilityState != Ipv6NeighbourCache::INCOMPLETE) {
            EV_INFO << "Found a probably reachable router in the default router list.\n";
            defaultRouters.setHead(*nce.nextDefaultRouter);
            outIfID = nce.nceKey->interfaceID;
            return nce.nceKey->address;
        }
        ++it;
    }

    /*2) When no routers on the list are known to be reachable or probably
       reachable, routers SHOULD be selected in a round-robin fashion, so that
       subsequent requests for a default router do not return the same router until
       all other routers have been selected.

       Cycling through the router list in this case ensures that all available
       routers are actively probed by the Neighbor Unreachability Detection algorithm.
       A request for a default router is made in conjunction with the sending of a
       packet to a router, and the selected router will be probed for reachability
       as a side effect.*/
    Neighbour *defaultRouter = defaultRouters.getHead();
    if (defaultRouter != nullptr) {
        EV_INFO << "Found a router in the neighbour cache (default router list).\n";
        defaultRouters.setHead(*defaultRouter->nextDefaultRouter);
        outIfID = defaultRouter->nceKey->interfaceID;
        return defaultRouter->nceKey->address;
    }

    EV_INFO << "No suitable routers found.\n";
    outIfID = -1;
    return Ipv6Address::UNSPECIFIED_ADDRESS;
}

// timeoutPrefixEntry() removed: prefix invalidation is handled inline in
// processRaPrefixInfo() (validLifetime == 0 case) which also removes the
// autoconfigured address.

void Ipv6NeighbourDiscovery::timeoutDefaultRouter(const Ipv6Address& addr,
        int interfaceID)
{
    // RFC 2461: Section 6.3.5
    /*Whenever the Lifetime of an entry in the Default Router List expires,
       that entry is discarded.*/
    neighbourCache.remove(addr, interfaceID);

    /*When removing a router from the Default Router list, the node MUST update
       the Destination Cache in such a way that all entries using the router perform
       next-hop determination again rather than continue sending traffic to the
       (deleted) router.*/
    rt6->purgeDestCacheEntriesToNeighbour(addr, interfaceID);
}

void Ipv6NeighbourDiscovery::initiateAddressResolution(const Ipv6Address& dgSrcAddr,
        Neighbour *nce)
{
    const Key *nceKey = nce->nceKey;
    NetworkInterface *ie = ift->getInterfaceById(nceKey->interfaceID);
    Ipv6Address neighbourAddr = nceKey->address;
    int ifID = nceKey->interfaceID;

    // RFC2461: Section 7.2.2
    // When a node has a unicast packet to send to a neighbor, but does not
    // know the neighbor's link-layer address, it performs address
    // resolution.  For multicast-capable interfaces this entails creating a
    // Neighbor Cache entry in the INCOMPLETE state(already created if not done yet)
    // WEI-If entry already exists, we still have to ensure that its state is INCOMPLETE.
    nce->reachabilityState = Ipv6NeighbourCache::INCOMPLETE;

    // and transmitting a Neighbor Solicitation message targeted at the
    // neighbor.  The solicitation is sent to the solicited-node multicast
    // address "corresponding to"(or "derived from") the target address.
    // (in this case, the target address is the address we are trying to resolve)
    EV_INFO << "Preparing to send NS to solicited-node multicast group\n";
    EV_INFO << "on the next hop interface\n";
    Ipv6Address nsDestAddr = neighbourAddr.formSolicitedNodeMulticastAddress(); // for NS datagram
    Ipv6Address nsTargetAddr = neighbourAddr; // for the field within the NS
    Ipv6Address nsSrcAddr;

    /*If the source address of the packet prompting the solicitation is the
       same as one of the addresses assigned to the outgoing interface,*/
    if (ie->getProtocolData<Ipv6InterfaceData>()->hasAddress(dgSrcAddr))
        /*that address SHOULD be placed in the IP Source Address of the outgoing
           solicitation.*/
        nsSrcAddr = dgSrcAddr;
    else
        /*Otherwise, any one of the addresses assigned to the interface
           should be used.*/
        nsSrcAddr = ie->getProtocolData<Ipv6InterfaceData>()->getPreferredAddress();
    ASSERT(ifID != -1);
    // Sending NS on specified interface.
    createAndSendNsPacket(nsTargetAddr, nsDestAddr, nsSrcAddr, ie);
    nce->numOfARNSSent = 1;
    nce->nsSrcAddr = nsSrcAddr;

    /*While awaiting a response, the sender SHOULD retransmit Neighbor Solicitation
       messages approximately every RetransTimer milliseconds, even in the absence
       of additional traffic to the neighbor. Retransmissions MUST be rate-limited
       to at most one solicitation per neighbor every RetransTimer milliseconds.*/
    cMessage *msg = new cMessage("arTimeout", MK_AR_TIMEOUT); // AR msg timer
    nce->arTimer = msg;
    msg->setContextPointer(nce);
    scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->getRetransTimer(), msg);
}

void Ipv6NeighbourDiscovery::processArTimeout(cMessage *arTimeoutMsg)
{
    // AR timeouts are cancelled when a valid solicited NA is received.
    Neighbour *nce = (Neighbour *)arTimeoutMsg->getContextPointer();
    const Key *nceKey = nce->nceKey;
    Ipv6Address nsTargetAddr = nceKey->address;
    NetworkInterface *ie = ift->getInterfaceById(nceKey->interfaceID);
    EV_INFO << "Num Of NS Sent:" << nce->numOfARNSSent << endl;
    EV_INFO << "Max Multicast Solicitation:" << ie->getProtocolData<Ipv6InterfaceData>()->_getMaxMulticastSolicit() << endl;

    if (nce->numOfARNSSent < ie->getProtocolData<Ipv6InterfaceData>()->_getMaxMulticastSolicit()) {
        EV_INFO << "Sending another Address Resolution NS message" << endl;
        Ipv6Address nsDestAddr = nsTargetAddr.formSolicitedNodeMulticastAddress();
        createAndSendNsPacket(nsTargetAddr, nsDestAddr, nce->nsSrcAddr, ie);
        nce->numOfARNSSent++;
        scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->getRetransTimer(), arTimeoutMsg);
        return;
    }

    EV_WARN << "Address Resolution has failed." << endl;
    dropQueuedPacketsAwaitingAr(nce);
    EV_INFO << "Deleting AR timeout msg\n";
    delete arTimeoutMsg;
}

void Ipv6NeighbourDiscovery::dropQueuedPacketsAwaitingAr(Neighbour *nce)
{
    const Key *nceKey = nce->nceKey;
    // RFC 2461: Section 7.2.2
    /*If no Neighbor Advertisement is received after MAX_MULTICAST_SOLICIT
       solicitations, address resolution has failed. The sender MUST return ICMP
       destination unreachable indications with code 3 (Address Unreachable) for
       each packet queued awaiting address resolution.*/
    MsgPtrVector& pendingPackets = nce->pendingPackets;
    EV_INFO << "Pending Packets empty:" << pendingPackets.empty() << endl;

    while (!pendingPackets.empty()) {
        auto i = pendingPackets.begin();
        Packet *msg = (*i);
        // Assume msg is the packet itself. I need the datagram's source addr.
        // The datagram's src addr will be the destination of the unreachable msg.
        EV_INFO << "Sending ICMP unreachable destination." << endl;
        pendingPackets.erase(i);
        pendingQueue.remove(msg);
        icmpv6->sendErrorMessage(msg, ICMPv6_DESTINATION_UNREACHABLE, ADDRESS_UNREACHABLE);
        delete msg;
    }

    // RFC 2461: Section 7.3.3
    /*If address resolution fails, the entry SHOULD be deleted, so that subsequent
       traffic to that neighbor invokes the next-hop determination procedure again.*/
    EV_INFO << "Removing neighbour cache entry" << endl;
    neighbourCache.remove(nceKey->address, nceKey->interfaceID);
}

void Ipv6NeighbourDiscovery::sendPacketToIpv6Module(Packet *msg, const Ipv6Address& destAddr,
        const Ipv6Address& srcAddr, int interfaceId)
{
    msg->removeTagIfPresent<DispatchProtocolReq>();
    msg->addTagIfAbsent<InterfaceReq>()->setInterfaceId(interfaceId);
    msg->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::icmpv6);
    auto addressReq = msg->addTagIfAbsent<L3AddressReq>();
    addressReq->setSrcAddress(srcAddr);
    addressReq->setDestAddress(destAddr);
    msg->addTagIfAbsent<HopLimitReq>()->setHopLimit(255);

    numSent++;
    send(msg, "ipv6Out");
}

/**Not used yet-unsure if we really need it. --DELETED, Andras*/

void Ipv6NeighbourDiscovery::sendQueuedPacketsToIpv6Module(Neighbour *nce)
{
    MsgPtrVector& pendingPackets = nce->pendingPackets;

    while (!pendingPackets.empty()) {
        auto i = pendingPackets.begin();
        cMessage *msg = (*i);
        pendingPackets.erase(i);
        pendingQueue.remove(msg);
        EV_INFO << "Sending queued packet " << msg << endl;
        send(msg, "ipv6Out");
    }
}

void Ipv6NeighbourDiscovery::assignLinkLocalAddress(cMessage *timerMsg)
{
    // Node has booted up. An interface becomes an advertising interface now: create
    // its RA timer, so that routers that start together advertise with the random
    // phases of their bootup times, not in step (the first intervals are capped at
    // MAX_INITIAL_RTR_ADVERT_INTERVAL, RFC 4861 section 6.2.4).
    // NED defaults were applied at INITSTAGE_NETWORK_CONFIGURATION;
    // per-interface XML overrides were applied by Ipv6NodeConfigurator.
    // On restart, Ipv6NodeConfigurator re-applies XML config.
    for (int i = 0; i < ift->getNumInterfaces(); i++) {
        NetworkInterface *ie = ift->getInterface(i);

        auto *ipv6Data = ie->findProtocolData<Ipv6InterfaceData>();
        if (ipv6Data && ipv6Data->getAdvSendAdvertisements() && !(ie->isLoopback())) {
            createRaTimer(ie);
        }
    }

    // Start assigning a link-local address for each interface in this node.
    for (int i = 0; i < ift->getNumInterfaces(); i++) {
        NetworkInterface *ie = ift->getInterface(i);

        // Skip the loopback interface.
        if (ie->isLoopback())
            continue;

        Ipv6Address linkLocalAddr = ie->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();
        if (linkLocalAddr.isUnspecified()) {
            // if no link local address exists for this interface, we assign one to it.
            EV_INFO << "No link local address exists. Forming one" << endl;
            linkLocalAddr = Ipv6Address().formLinkLocalAddress(ie->getInterfaceToken());
            ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->assignAddress(linkLocalAddr, true, SIMTIME_ZERO, SIMTIME_ZERO);
        }

        // Before we can use this address, we MUST initiate DAD first.
        // initiateDad() makes the address permanent directly if DAD is disabled.
        if (ie->getProtocolData<Ipv6InterfaceData>()->isTentativeAddress(linkLocalAddr))
            initiateDad(linkLocalAddr, ie);

        // the other tentative addresses of the interface, for example the ones that a network
        // configurator assigned, are tested too (RFC 4862 section 5.4)
        std::vector<Ipv6Address> tentativeAddresses;
        auto ipv6Data = ie->getProtocolData<Ipv6InterfaceData>();
        for (int j = 0; j < ipv6Data->getNumAddresses(); j++) {
            const Ipv6Address& address = ipv6Data->getAddress(j);
            if (address != linkLocalAddr && ipv6Data->isTentativeAddress(address))
                tentativeAddresses.push_back(address);
        }
        for (const auto& address : tentativeAddresses)
            initiateDad(address, ie);
    }
    assignLinkLocalAddrTimer = nullptr;
    delete timerMsg;
}

void Ipv6NeighbourDiscovery::initiateDad(const Ipv6Address& tentativeAddr, NetworkInterface *ie)
{
    Enter_Method("initiateDad");
    // RFC 4862 Section 5.4: if DupAddrDetectTransmits is zero, Duplicate Address
    // Detection is not performed on this interface -- make the address permanent
    // right away without sending any Neighbor Solicitation probe.
    if (ie->getProtocolData<Ipv6InterfaceData>()->getDupAddrDetectTransmits() == 0) {
        makeTentativeAddressPermanent(tentativeAddr, ie);
        return;
    }

    EV_INFO << "----------INITIATING DUPLICATE ADDRESS DISCOVERY----------" << endl;
    ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setDadInProgress(true);

    DadEntry *dadEntry = new DadEntry();
    dadEntry->interfaceId = ie->getInterfaceId();
    dadEntry->address = tentativeAddr;
    dadEntry->numNSSent = 0;
    dadList.push_back(dadEntry);
    /*
       RFC2462: Section 5.4.2
       To check an address, a node sends DupAddrDetectTransmits Neighbor
       Solicitations, each separated by RetransTimer milliseconds. The
       solicitation's Target Address is set to the address being checked,
       the IP source is set to the unspecified address and the IP
       destination is set to the solicited-node multicast address of the
       target address.*/
    Ipv6Address destAddr = tentativeAddr.formSolicitedNodeMulticastAddress();
    // Send a NS
    createAndSendNsPacket(tentativeAddr, destAddr,
            Ipv6Address::UNSPECIFIED_ADDRESS, ie);
    dadEntry->numNSSent++;

    cMessage *msg = new cMessage("dadTimeout", MK_DAD_TIMEOUT);
    msg->setContextPointer(dadEntry);
    dadEntry->timeoutMsg = msg;

    // added uniform(0, IPv6_MAX_RTR_SOLICITATION_DELAY) to account for joining the solicited-node multicast
    // group which is delay up to one 1 second (RFC 4862, 5.4.2)
    scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->getRetransTimer() + uniform(0, IPv6_MAX_RTR_SOLICITATION_DELAY), msg);

    emit(startDadSignal, 1);
}

void Ipv6NeighbourDiscovery::processDadTimeout(cMessage *msg)
{
    DadEntry *dadEntry = (DadEntry *)msg->getContextPointer();
    NetworkInterface *ie = ift->getInterfaceById(dadEntry->interfaceId);
    Ipv6Address tentativeAddr = dadEntry->address;
    // Here, we need to check how many DAD messages for the interface entry were
    // sent vs. DupAddrDetectTransmits
    EV_DETAIL << "numOfDADMessagesSent is: " << dadEntry->numNSSent << endl;
    EV_DETAIL << "dupAddrDetectTrans is: " << ie->getProtocolData<Ipv6InterfaceData>()->getDupAddrDetectTransmits() << endl;

    if (dadEntry->numNSSent < ie->getProtocolData<Ipv6InterfaceData>()->getDupAddrDetectTransmits()) {
        bubble("Sending another DAD NS message.");
        Ipv6Address destAddr = tentativeAddr.formSolicitedNodeMulticastAddress();
        createAndSendNsPacket(dadEntry->address, destAddr, Ipv6Address::UNSPECIFIED_ADDRESS, ie);
        dadEntry->numNSSent++;
        // Reuse the received msg
        scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->getRetransTimer(), msg);
    }
    else {
        bubble("Max number of DAD messages for interface sent. Address is unique.");
        dadList.erase(std::find(dadList.begin(), dadList.end(), dadEntry));
        EV_DETAIL << "delete dadEntry and msg\n";
        delete dadEntry;
        delete msg;

        makeTentativeAddressPermanent(tentativeAddr, ie);
    }
}

void Ipv6NeighbourDiscovery::makeTentativeAddressPermanent(const Ipv6Address& tentativeAddr, NetworkInterface *ie)
{
    EV_INFO << "DAD completed for address " << tentativeAddr << " on " << ie->getInterfaceName() << ", address is unique\n";
    ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->permanentlyAssign(tentativeAddr);

    emit(dadCompletedSignal, 1);

    // Optionally announce the newly-configured address with a gratuitous (unsolicited)
    // Neighbor Advertisement so neighbors update their caches without waiting for NUD.
    if (sendGratuitousNa)
        sendUnsolicitedNa(ie, tentativeAddr);

    rescheduleAddressExpiryTimer();

    // another detection may still run on the interface
    ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setDadInProgress(std::any_of(dadList.begin(), dadList.end(),
            [ie](const DadEntry *entry) { return entry->interfaceId == ie->getInterfaceId(); }));

    if (!tentativeAddr.isLinkLocal()) {
        // DAD completed for a global address -- nothing else to do
        return;
    }

    // --- Link-local DAD completed: perform post-DAD setup ---

    // Process dadGlobalList (MIPv6 handover: assign global address, remove old CoA)
    auto it = dadGlobalList.find(ie->getInterfaceId());
    if (it != dadGlobalList.end()) {
        DadGlobalEntry& entry = it->second;

        ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->assignAddress(entry.addr, false, simTime() + entry.validLifetime,
                simTime() + entry.preferredLifetime, entry.hFlag);

        // moved from processRAPrefixInfoForAddrAutoConf()
        // we can remove the old CoA now
        if (!entry.CoA.isUnspecified()) {
            cancelDad(entry.CoA, ie);
            ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->removeAddress(entry.CoA);
        }

        // set addresses on this interface to tentative=false
        for (int i = 0; i < ie->getProtocolData<Ipv6InterfaceData>()->getNumAddresses(); i++) {
            // TODO improve this code so that only addresses are permanently assigned
            // which are formed based on the new prefix from the RA
            Ipv6Address addr = ie->getProtocolData<Ipv6InterfaceData>()->getAddress(i);
            ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->permanentlyAssign(addr);
        }

#ifdef INET_WITH_MIPV6
        // if we have MIPv6 protocols on this node we will eventually have to
        // call some appropriate methods
        if (rt6->isMobileNode()) {
            if (entry.hFlag == false) // if we are not in the home network, send BUs
                mipv6->initiateMipv6Protocol(ie, tentativeAddr);
        }
#endif

        dadGlobalList.erase(it->first);
    }

    // Assign global scope addresses to routers. The Ipv6FlatNetworkConfigurator assigns
    // a 64 bit prefix to the routers but for Mipv6 operation, we need full 128bit global
    // scope address for routers. Ipv6NetworkConfigurator assigns the same address itself,
    // so assign only an address the interface does not hold yet: assigning it a second time
    // left the interface with two entries for the one address.
    if (rt6->isRouter() && !(ie->isLoopback())) {
        auto ipv6Data = ie->getProtocolDataForUpdate<Ipv6InterfaceData>();
        for (int i = 0; i < ipv6Data->getNumAdvPrefixes(); i++) {
            Ipv6Address globalAddress = ipv6Data->autoConfRouterGlobalScopeAddress(i);
            if (!ipv6Data->hasAddress(globalAddress))
                ipv6Data->assignAddress(globalAddress, false, 0, 0);
        }
    }

    /*RFC 2461: Section 6.3.7 2nd Paragraph
       Before a host sends an initial solicitation, it SHOULD delay the
       transmission for a random amount of time between 0 and
       MAX_RTR_SOLICITATION_DELAY.  This serves to alleviate congestion when
       many hosts start up on a link at the same time, such as might happen
       after recovery from a power failure.*/
    // Router solicitation starts after DAD completes.  RFC 4861 says the
    // initial random delay [0, MAX_RTR_SOLICITATION_DELAY] can be skipped
    // if DAD already provided one -- we still apply it for safety.
    if (ie->getProtocolData<Ipv6InterfaceData>()->getAdvSendAdvertisements() == false) {
        EV_INFO << "creating router discovery message timer\n";
        cMessage *rtrDisMsg = new cMessage("initiateRTRDIS", MK_INITIATE_RTRDIS);
        rtrDisMsg->setContextPointer(ie);
        simtime_t interval = uniform(0, ie->getProtocolData<Ipv6InterfaceData>()->_getMaxRtrSolicitationDelay()); // random delay
        scheduleAfter(interval, rtrDisMsg);
    }

    // RFC 4862: If a global address was assigned tentative while link-local DAD
    // was in progress, start DAD for it now.
    for (int i = 0; i < ie->getProtocolData<Ipv6InterfaceData>()->getNumAddresses(); i++) {
        Ipv6Address addr = ie->getProtocolData<Ipv6InterfaceData>()->getAddress(i);
        if (ie->getProtocolData<Ipv6InterfaceData>()->isTentativeAddress(addr)) {
            EV_INFO << "Starting DAD for tentative global address " << addr << "\n";
            initiateDad(addr, ie);
            return;
        }
    }
}

void Ipv6NeighbourDiscovery::dadHasFailed(const Ipv6Address& duplicateAddr, NetworkInterface *ie)
{
    EV_WARN << "DAD failed for address " << duplicateAddr << " on " << ie->getInterfaceName()
            << " -- Loss of DAD, address will not be assigned\n";

    cancelDad(duplicateAddr, ie);
    ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->removeAddress(duplicateAddr);

    auto git = dadGlobalList.find(ie->getInterfaceId());
    if (git != dadGlobalList.end())
        dadGlobalList.erase(git);

    // another detection may still run on the interface
    ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setDadInProgress(std::any_of(dadList.begin(), dadList.end(),
            [ie](const DadEntry *entry) { return entry->interfaceId == ie->getInterfaceId(); }));

    emit(dadFailedSignal, 1);
}

void Ipv6NeighbourDiscovery::cancelDad(const Ipv6Address& addr, NetworkInterface *ie)
{
    for (auto it = dadList.begin(); it != dadList.end(); ++it) {
        DadEntry *dadEntry = *it;
        if (dadEntry->interfaceId == ie->getInterfaceId() && dadEntry->address == addr) {
            cancelAndDelete(dadEntry->timeoutMsg);
            dadList.erase(it);
            delete dadEntry;
            break;
        }
    }
}

Ipv6NeighbourDiscovery::AddressProbeEntry *Ipv6NeighbourDiscovery::findAddressProbe(
        const Ipv6Address& addr, int interfaceId)
{
    for (auto *entry : addressProbeList)
        if (entry->interfaceId == interfaceId && entry->address == addr)
            return entry;

    return nullptr;
}

void Ipv6NeighbourDiscovery::startAddressProbe(const Ipv6Address& addr, NetworkInterface *ie,
        IAddressProbeHandler *handler)
{
    Enter_Method("startAddressProbe");

    ASSERT(handler != nullptr);

    if (findAddressProbe(addr, ie->getInterfaceId()) != nullptr)
        throw cRuntimeError("A probe of %s on %s is already running",
                addr.str().c_str(), ie->getInterfaceName());

    // If this node holds the address itself -- as a home agent proxying it does, RFC 6275
    // Section 10.4.1 -- then it is in use on this link, which is what the probe asks. Answer
    // that rather than aborting; hasAddress() covers tentative addresses too.
    if (ie->getProtocolData<Ipv6InterfaceData>()->hasAddress(addr)) {
        EV_INFO << addr << " is already held on " << ie->getInterfaceName()
                << ", reporting it in use without probing\n";
        handler->addressProbeCompleted(addr, ie, false);
        return;
    }

    // RFC 4862 Section 5.4: a DupAddrDetectTransmits of zero turns Duplicate Address Detection
    // off on this interface, so there is nothing to send -- report the address unique.
    if (ie->getProtocolData<Ipv6InterfaceData>()->getDupAddrDetectTransmits() == 0) {
        EV_INFO << "Duplicate Address Detection is disabled on " << ie->getInterfaceName()
                << ", reporting " << addr << " unique without probing\n";
        handler->addressProbeCompleted(addr, ie, true);
        return;
    }

    EV_INFO << "Probing " << addr << " on " << ie->getInterfaceName() << "\n";

    // the entry is fully built before it is published, so that findAddressProbe() can never
    // hand out one whose timeout message is not set yet
    AddressProbeEntry *entry = new AddressProbeEntry();
    entry->interfaceId = ie->getInterfaceId();
    entry->address = addr;
    entry->handler = handler;
    entry->timeoutMsg = new cMessage("addressProbeTimeout", MK_ADDRESS_PROBE_TIMEOUT);
    entry->timeoutMsg->setContextPointer(entry);
    addressProbeList.push_back(entry);

    /*RFC 4862 Section 5.4.2
       If the Neighbor Solicitation is going to be the first message sent from an interface
       after interface (re)initialization, the node SHOULD delay joining the solicited-node
       multicast address by a random delay between 0 and MAX_RTR_SOLICITATION_DELAY [...]
       Even if the Neighbor Solicitation is not going to be the first message sent, the node
       SHOULD delay joining the solicited-node multicast address by a random delay between 0
       and MAX_RTR_SOLICITATION_DELAY if the address being checked is configured by a router
       advertisement message sent to a multicast address.*/
    // Neither case covers a probe: it runs on an interface that is already up, for an address
    // another node asked about in a unicast message, not one configured from a multicast
    // Router Advertisement. So the first solicitation leaves now, and the probe takes
    // DupAddrDetectTransmits x RetransTimer -- the duration RFC 6275 Section 13 sizes a mobile
    // node's InitialBindackTimeoutFirstReg on. processAddressProbeTimeout() sends it and
    // schedules the next one RetransTimer later.
    processAddressProbeTimeout(entry->timeoutMsg);
}

bool Ipv6NeighbourDiscovery::isAddressProbeRunning(const Ipv6Address& addr, NetworkInterface *ie)
{
    Enter_Method("isAddressProbeRunning");
    return findAddressProbe(addr, ie->getInterfaceId()) != nullptr;
}

void Ipv6NeighbourDiscovery::processAddressProbeTimeout(cMessage *msg)
{
    AddressProbeEntry *entry = (AddressProbeEntry *)msg->getContextPointer();
    NetworkInterface *ie = ift->getInterfaceById(entry->interfaceId);

    if (entry->numNSSent < ie->getProtocolData<Ipv6InterfaceData>()->getDupAddrDetectTransmits()) {
        /*RFC 4862 Section 5.4.2: the solicitation's Target Address is set to the address being
           checked, the IP source is set to the unspecified address and the IP destination is
           set to the solicited-node multicast address of the target address.*/
        EV_DETAIL << "Sending probe solicitation " << entry->numNSSent + 1 << " for "
                  << entry->address << "\n";
        createAndSendNsPacket(entry->address, entry->address.formSolicitedNodeMulticastAddress(),
                Ipv6Address::UNSPECIFIED_ADDRESS, ie);
        entry->numNSSent++;
        // reuse the received msg
        scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->getRetransTimer(), msg);
        return;
    }

    EV_INFO << "No node answered for " << entry->address << " on " << ie->getInterfaceName()
            << ", address is unique\n";

    Ipv6Address addr = entry->address;
    IAddressProbeHandler *handler = entry->handler;
    addressProbeList.erase(std::find(addressProbeList.begin(), addressProbeList.end(), entry));
    delete entry;
    delete msg;

    handler->addressProbeCompleted(addr, ie, true);
}

void Ipv6NeighbourDiscovery::addressProbeHasFailed(const Ipv6Address& addr, NetworkInterface *ie)
{
    AddressProbeEntry *entry = findAddressProbe(addr, ie->getInterfaceId());
    ASSERT(entry != nullptr);

    EV_WARN << "Another node defended " << addr << " on " << ie->getInterfaceName()
            << ", the address is already in use on this link\n";

    IAddressProbeHandler *handler = entry->handler;
    cancelAndDelete(entry->timeoutMsg);
    addressProbeList.erase(std::find(addressProbeList.begin(), addressProbeList.end(), entry));
    delete entry;

    handler->addressProbeCompleted(addr, ie, false);
}

void Ipv6NeighbourDiscovery::cancelAddressProbe(const Ipv6Address& addr, NetworkInterface *ie)
{
    Enter_Method("cancelAddressProbe");

    if (AddressProbeEntry *entry = findAddressProbe(addr, ie->getInterfaceId())) {
        EV_INFO << "Abandoning the probe of " << addr << " on " << ie->getInterfaceName() << "\n";
        cancelAndDelete(entry->timeoutMsg);
        addressProbeList.erase(std::find(addressProbeList.begin(), addressProbeList.end(), entry));
        delete entry;
    }
}

void Ipv6NeighbourDiscovery::createAndSendRsPacket(NetworkInterface *ie)
{
    ASSERT(ie->getProtocolData<Ipv6InterfaceData>()->getAdvSendAdvertisements() == false);
    // RFC 2461: Section 6.3.7 Sending Router Solicitations
    // A host sends Router Solicitations to the All-Routers multicast address. The
    // IP source address is set to either one of the interface's unicast addresses
    // or the unspecified address.
    Ipv6Address myIPv6Address = ie->getProtocolData<Ipv6InterfaceData>()->getPreferredAddress();

    if (myIPv6Address.isUnspecified())
        myIPv6Address = ie->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress(); // so we use the link local address instead

    if (ie->getProtocolData<Ipv6InterfaceData>()->isTentativeAddress(myIPv6Address))
        myIPv6Address = Ipv6Address::UNSPECIFIED_ADDRESS;

    Ipv6Address destAddr = Ipv6Address::ALL_ROUTERS_2; // all_routers multicast
    auto rs = makeShared<Ipv6RouterSolicitation>();

    // The Source Link-Layer Address option SHOULD be set to the host's link-layer
    // address, if the IP source address is not the unspecified address.
    if (!myIPv6Address.isUnspecified()) {
        auto sla = new Ipv6NdSourceLinkLayerAddress();
        sla->setLinkLayerAddress(ie->getMacAddress());
        rs->getOptionsForUpdate().insertUniqueOption(sla);
        rs->setChunkLength(ICMPv6_HEADER_BYTES + IPv6ND_LINK_LAYER_ADDRESS_OPTION_LENGTH);
    }

    // Construct a Router Solicitation message
    auto packet = new Packet("RouterSolicitation");
    Icmpv6::insertChecksum(checksumMode, rs, packet);
    packet->insertAtFront(rs);
    sendPacketToIpv6Module(packet, destAddr, myIPv6Address, ie->getInterfaceId());
}

void Ipv6NeighbourDiscovery::receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details)
{
    Enter_Method("%s", cComponent::getSignalName(signalID));
    if (signalID == l2AssociatedSignal) {
        // The interface (re)associated at the link layer (e.g. a wireless handover
        // to a new access point). Restart Router Discovery so the node solicits a
        // Router Advertisement immediately -- this is how a mobile node detects the
        // move and obtains a new prefix/care-of address without having to wait for
        // the next unsolicited RA.
        NetworkInterface *ie = check_and_cast_nullable<NetworkInterface *>(obj);
        if (ie != nullptr && ie->findProtocolData<Ipv6InterfaceData>() != nullptr) {
            EV_INFO << "Interface " << ie->getInterfaceName()
                    << " (re)associated at the link layer; restarting Router Discovery." << endl;
            cancelRouterDiscovery(ie);
            startRouterDiscovery(ie);
        }
    }
}

void Ipv6NeighbourDiscovery::initiateRouterDiscovery(cMessage *msg)
{
    EV_INFO << "Initiating Router Discovery" << endl;
    NetworkInterface *ie = (NetworkInterface *)msg->getContextPointer();
    delete msg;
    startRouterDiscovery(ie);
}

void Ipv6NeighbourDiscovery::startRouterDiscovery(NetworkInterface *ie)
{
    // RFC 4861 Section 6.3.7: a host SHOULD transmit up to MAX_RTR_SOLICITATIONS
    // Router Solicitation messages, each separated by at least
    // RTR_SOLICITATION_INTERVAL seconds.  This is invoked after DAD completes
    // (from makeTentativeAddressPermanent) with a random initial delay, and on
    // link-layer (re)association when detectL2Movement is set.
    // fetchRdEntry(), cancelRouterDiscovery() and processRdTimeout() find the
    // entry by interface, so a second start restarts the process instead of
    // adding a second entry for the same interface.
    cancelRouterDiscovery(ie);
    RdEntry *rdEntry = new RdEntry();
    rdEntry->interfaceId = ie->getInterfaceId();
    rdEntry->numRSSent = 0;
    createAndSendRsPacket(ie);
    rdEntry->numRSSent++;

    // Create and schedule a message for retransmission to this module
    cMessage *rdTimeoutMsg = new cMessage("processRDTimeout", MK_RD_TIMEOUT);
    rdTimeoutMsg->setContextPointer(ie);
    rdEntry->timeoutMsg = rdTimeoutMsg;
    rdList.push_back(rdEntry);
    /*Before a host sends an initial solicitation, it SHOULD delay the
       transmission for a random amount of time between 0 and
       MAX_RTR_SOLICITATION_DELAY.  This serves to alleviate congestion when
       many hosts start up on a link at the same time, such as might happen
       after recovery from a power failure.  If a host has already performed
       a random delay since the interface became (re)enabled (e.g., as part
       of Duplicate Address Detection [ADDRCONF]) there is no need to delay
       again before sending the first Router Solicitation message.*/
    scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->_getRtrSolicitationInterval(), rdTimeoutMsg);
}

void Ipv6NeighbourDiscovery::cancelRouterDiscovery(NetworkInterface *ie)
{
    // Next we retrieve the rdEntry with the Interface Entry.
    RdEntry *rdEntry = fetchRdEntry(ie);
    if (rdEntry != nullptr) {
        EV_DETAIL << "rdEntry is not nullptr, RD cancelled!" << endl;
        cancelAndDelete(rdEntry->timeoutMsg);
        rdList.erase(std::find(rdList.begin(), rdList.end(), rdEntry));
        delete rdEntry;
    }
    else
        EV_DETAIL << "rdEntry is nullptr, not cancelling RD!" << endl;
}

void Ipv6NeighbourDiscovery::processRdTimeout(cMessage *msg)
{
    NetworkInterface *ie = (NetworkInterface *)msg->getContextPointer();
    RdEntry *rdEntry = fetchRdEntry(ie);

    if (rdEntry->numRSSent < ie->getProtocolData<Ipv6InterfaceData>()->_getMaxRtrSolicitations()) {
        bubble("Sending another RS message.");
        createAndSendRsPacket(ie);
        rdEntry->numRSSent++;

        // Need to find out if this is the last RS we are sending out.
        if (rdEntry->numRSSent == ie->getProtocolData<Ipv6InterfaceData>()->_getMaxRtrSolicitations())
            scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->_getMaxRtrSolicitationDelay(), msg);
        else
            scheduleAfter(ie->getProtocolData<Ipv6InterfaceData>()->_getRtrSolicitationInterval(), msg);
    }
    else {
        // RFC 2461, Section 6.3.7
        /*If a host sends MAX_RTR_SOLICITATIONS solicitations, and receives no Router
           Advertisements after having waited MAX_RTR_SOLICITATION_DELAY seconds after
           sending the last solicitation, the host concludes that there are no routers
           on the link for the purpose of [ADDRCONF]. However, the host continues to
           receive and process Router Advertisements messages in the event that routers
           appear on the link.*/
        bubble("Max number of RS messages sent");
        EV_INFO << "No RA messages were received. Assume no routers are on-link";
        rdList.erase(std::find(rdList.begin(), rdList.end(), rdEntry));
        delete rdEntry;
        delete msg;
    }
}

void Ipv6NeighbourDiscovery::processRsPacket(Packet *packet, const Ipv6RouterSolicitation *rs)
{
    if (validateRsPacket(packet, rs) == false) {
        delete packet;
        return;
    }

    // Find out which interface the RS message arrived on.
    NetworkInterface *ie = ift->getInterfaceById(packet->getTag<InterfaceInd>()->getInterfaceId());
    AdvIfEntry *advIfEntry = fetchAdvIfEntry(ie); // fetch advertising interface entry.

    // RFC 2461: Section 6.2.6
    // A host MUST silently discard any received Router Solicitation messages.
    if (ie->getProtocolData<Ipv6InterfaceData>()->getAdvSendAdvertisements() && advIfEntry == nullptr) {
        EV_INFO << "The router has not booted yet, discarding RS\n";
    }
    else if (ie->getProtocolData<Ipv6InterfaceData>()->getAdvSendAdvertisements()) {
        EV_INFO << "This is an advertising interface, processing RS\n";

        if (validateRsPacket(packet, rs) == false) {
            delete packet;
            return;
        }

        EV_INFO << "RS message validated\n";

        // First we extract RS specific information from the received message
        MacAddress macAddr;
        if (auto sla = check_and_cast_nullable<const Ipv6NdSourceLinkLayerAddress *>(rs->getOptions().findOption(IPv6ND_SOURCE_LINK_LAYER_ADDR_OPTION)))
            macAddr = sla->getLinkLayerAddress();
        EV_INFO << "MAC Address '" << macAddr << "' extracted\n";

        /*A router MAY choose to unicast the response directly to the soliciting
           host's address (if the solicitation's source address is not the unspecified
           address), but the usual case is to multicast the response to the
           all-nodes group. In the latter case, the interface's interval timer is
           reset to a new random value, as if an unsolicited advertisement had just
           been sent(see Section 6.2.4).*/

        /*In all cases, Router Advertisements sent in response to a Router
           Solicitation MUST be delayed by a random time between 0 and
           MAX_RA_DELAY_TIME seconds. (If a single advertisement is sent in
           response to multiple solicitations, the delay is relative to the
           first solicitation.)  In addition, consecutive Router Advertisements
           sent to the all-nodes multicast address MUST be rate limited to no
           more than one advertisement every MIN_DELAY_BETWEEN_RAS seconds.*/

        /*A router might process Router Solicitations as follows:
           - Upon receipt of a Router Solicitation, compute a random delay
           within the range 0 through MAX_RA_DELAY_TIME. If the computed
           value corresponds to a time later than the time the next multicast
           Router Advertisement is scheduled to be sent, ignore the random
           delay and send the advertisement at the already-scheduled time.*/
        cMessage *msg = new cMessage("sendSolicitedRA", MK_SEND_SOL_RTRADV);
        msg->setContextPointer(ie);
        simtime_t delay = uniform(0, ie->getProtocolData<Ipv6InterfaceData>()->_getMaxRaDelayTime());
        simtime_t scheduledTime = simTime() + delay;

        /*- If the router sent a multicast Router Advertisement (solicited or
           unsolicited) within the last MIN_DELAY_BETWEEN_RAS seconds, schedule the
           advertisement to be sent at a time corresponding to MIN_DELAY_BETWEEN_RAS
           plus the random value after the previous advertisement was sent. This
           ensures that the multicast Router Advertisements are rate limited.
           - Otherwise, schedule the sending of a Router Advertisement at the time
           given by the random value.*/
        simtime_t minDelayBetweenRAs = ie->getProtocolData<Ipv6InterfaceData>()->_getMinDelayBetweenRAs();
        if (advIfEntry->lastMulticastRATime >= SIMTIME_ZERO
                && scheduledTime < advIfEntry->lastMulticastRATime + minDelayBetweenRAs)
            scheduledTime = advIfEntry->lastMulticastRATime + minDelayBetweenRAs + delay;

        // If a multicast RA is already scheduled to be sent no later than our
        // computed time, ignore the random delay and let that advertisement serve
        // this solicitation (RFC 4861 Section 6.2.6).
        if (scheduledTime < advIfEntry->nextScheduledRATime) {
            scheduleAt(scheduledTime, msg);
            advIfEntry->nextScheduledRATime = scheduledTime;
        }
        else {
            EV_DETAIL << "A multicast RA is already scheduled at " << advIfEntry->nextScheduledRATime
                      << "; it will serve this solicitation\n";
            delete msg;
        }
    }
    else {
        EV_INFO << "This interface is a host, discarding RA message\n";
    }
    delete packet;
}

bool Ipv6NeighbourDiscovery::validateRsPacket(Packet *packet, const Ipv6RouterSolicitation *rs)
{
    bool result = true;
    /*6.1.1.  Validation of Router Solicitation Messages
       A router MUST silently discard any received Router Solicitation
       messages that do not satisfy all of the following validity checks:

       - The IP Hop Limit field has a value of 255, i.e., the packet
       could not possibly have been forwarded by a router.*/
    if (packet->getTag<HopLimitInd>()->getHopLimit() != 255) {
        EV_WARN << "Hop limit is not 255! RS validation failed!\n";
        result = false;
    }

    // - ICMP Code is 0.
    if (packet->getTag<PacketProtocolTag>()->getProtocol() != &Protocol::icmpv6) {
        EV_WARN << "ICMP Code is not 0! RS validation failed!\n";
        result = false;
    }

    // - If the IP source address is the unspecified address, there is no
    // source link-layer address option in the message.
    if (packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6().isUnspecified()) {
        EV_WARN << "IP source address is unspecified\n";

        MacAddress macAddr;
        if (auto sla = check_and_cast_nullable<const Ipv6NdSourceLinkLayerAddress *>(rs->getOptions().findOption(IPv6ND_SOURCE_LINK_LAYER_ADDR_OPTION)))
            macAddr = sla->getLinkLayerAddress();
        if (macAddr.isUnspecified() == false) {
            EV_WARN << " but source link layer address is provided. RS validation failed!\n";
        }
    }

    return result;
}

void Ipv6NeighbourDiscovery::createAndSendRaPacket(const Ipv6Address& destAddr, NetworkInterface *ie)
{
    EV_INFO << "Create and send RA invoked!\n";
    // Must use link-local addr. See: RFC2461 Section 6.1.2
    Ipv6Address sourceAddr = ie->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();

    // This operation includes all options, regardless whether it is solicited or unsolicited.
    if (ie->getProtocolData<Ipv6InterfaceData>()->getAdvSendAdvertisements()) { // if this is an advertising interface
        // Construct a Router Advertisment message
        auto ra = makeShared<Ipv6RouterAdvertisement>();

        // RFC 2461: Section 6.2.3 Router Advertisment Message Content
        /*A router sends periodic as well as solicited Router Advertisements out
           its advertising interfaces.  Outgoing Router Advertisements are filled
           with the following values consistent with the message format given in
           Section 4.2:*/

        // - In the Router Lifetime field: the interface's configured AdvDefaultLifetime.
        ra->setRouterLifetime(SIMTIME_DBL(ie->getProtocolData<Ipv6InterfaceData>()->getAdvDefaultLifetime()));

        // - In the M and O flags: the interface's configured AdvManagedFlag and
        // AdvOtherConfigFlag, respectively.  See [ADDRCONF].
        ra->setManagedAddrConfFlag(ie->getProtocolData<Ipv6InterfaceData>()->getAdvManagedFlag());
        ra->setOtherStatefulConfFlag(ie->getProtocolData<Ipv6InterfaceData>()->getAdvOtherConfigFlag());

        // Configuring the HomeAgentFlag (H-bit) (RFC 3775): Zarrar 25.02.07
        if (rt6->isHomeAgent())
            ra->setHomeAgentFlag(true); // Set H-bit if the router is a HA
        else
            ra->setHomeAgentFlag(ie->getProtocolData<Ipv6InterfaceData>()->getAdvHomeAgentFlag()); // else unset it, which is default

        // - In the Cur Hop Limit field: the interface's configured CurHopLimit.
        ra->setCurHopLimit(ie->getProtocolData<Ipv6InterfaceData>()->getAdvCurHopLimit());

        // - In the Reachable Time field: the interface's configured AdvReachableTime.
        ra->setReachableTime(ie->getProtocolData<Ipv6InterfaceData>()->getAdvReachableTime());

        // - In the Retrans Timer field: the interface's configured AdvRetransTimer.
        ra->setRetransTimer(ie->getProtocolData<Ipv6InterfaceData>()->getAdvRetransTimer());

        // - In the options:
        /*o Source Link-Layer Address option: link-layer address of the sending
            interface.  (Assumption: We always send this)*/
        auto sla = new Ipv6NdSourceLinkLayerAddress();
        sla->setLinkLayerAddress(ie->getMacAddress());
        ra->getOptionsForUpdate().appendOption(sla);
        ra->addChunkLength(IPv6ND_LINK_LAYER_ADDRESS_OPTION_LENGTH);

        // set MTU option: only for a nonzero AdvLinkMTU (RFC 4861 section 6.2.1)
        if (ie->getProtocolData<Ipv6InterfaceData>()->getAdvLinkMtu() != 0) {
            auto mtu = new Ipv6NdMtu();
            mtu->setMtu(ie->getProtocolData<Ipv6InterfaceData>()->getAdvLinkMtu());
            ra->getOptionsForUpdate().appendOption(mtu);
            ra->addChunkLength(IPv6ND_MTU_OPTION_LENGTH);
        }

        // Add all Advertising Prefixes to the RA
        int numAdvPrefixes = ie->getProtocolData<Ipv6InterfaceData>()->getNumAdvPrefixes();
        EV_DETAIL << "Number of Adv Prefixes: " << numAdvPrefixes << endl;
        for (int i = 0; i < numAdvPrefixes; i++) {
            Ipv6InterfaceData::AdvPrefix advPrefix = ie->getProtocolData<Ipv6InterfaceData>()->getAdvPrefix(i);
            auto prefixInfo = new Ipv6NdPrefixInformation();

            EV_DETAIL << "Appending prefix info option to RA" << endl;
            EV_DETAIL << "Prefix Value: " << advPrefix.prefix << endl;
            EV_DETAIL << "Prefix Length: " << advPrefix.prefixLength << endl;
            EV_DETAIL << "L-Flag: " << advPrefix.advOnLinkFlag << endl;
            EV_DETAIL << "A-Flag: " << advPrefix.advAutonomousFlag << endl;
            EV_DETAIL << "R-Flag: " << advPrefix.advRtrAddr << endl;
            EV_DETAIL << "Global Address from Prefix: " << advPrefix.rtrAddress << endl;

            if (rt6->isHomeAgent() && advPrefix.advRtrAddr == true)
                prefixInfo->setPrefix(advPrefix.rtrAddress); // add the global-scope address of the HA's interface in the prefix option list of the RA message.
            else
                prefixInfo->setPrefix(advPrefix.prefix); // adds the prefix only of the router's interface in the prefix option list of the RA message.

            prefixInfo->setPrefixLength(advPrefix.prefixLength);

            // - In the "on-link" flag: the entry's AdvOnLinkFlag.
            prefixInfo->setOnlinkFlag(advPrefix.advOnLinkFlag);
            // - In the Valid Lifetime field: the entry's AdvValidLifetime.
            prefixInfo->setValidLifetime(SIMTIME_DBL(advPrefix.advValidLifetime));
            // - In the "Autonomous address configuration" flag: the entry's
            // AdvAutonomousFlag.
            prefixInfo->setAutoAddressConfFlag(advPrefix.advAutonomousFlag);

            if (rt6->isHomeAgent())
                prefixInfo->setRouterAddressFlag(true);

            // - In the Preferred Lifetime field: the entry's AdvPreferredLifetime.
            prefixInfo->setPreferredLifetime(SIMTIME_DBL(advPrefix.advPreferredLifetime));
            ra->getOptionsForUpdate().appendOption(prefixInfo);
            ra->addChunkLength(IPv6ND_PREFIX_INFORMATION_OPTION_LENGTH);
        }

        auto packet = new Packet("RouterAdvertisement");
        Icmpv6::insertChecksum(checksumMode, ra, packet);
        packet->insertAtFront(ra);
        sendPacketToIpv6Module(packet, destAddr, sourceAddr, ie->getInterfaceId());

        // Remember when we last sent a multicast RA so that solicited RAs can be
        // rate-limited to at most one per MIN_DELAY_BETWEEN_RAS (RFC 4861 Section 6.2.6).
        if (destAddr.isMulticast()) {
            if (AdvIfEntry *advIfEntry = fetchAdvIfEntry(ie))
                advIfEntry->lastMulticastRATime = simTime();
        }
    }
}

void Ipv6NeighbourDiscovery::processRaPacket(Packet *packet, const Ipv6RouterAdvertisement *ra)
{
    NetworkInterface *ie = ift->getInterfaceById(packet->getTag<InterfaceInd>()->getInterfaceId());
    if (ie->getProtocolData<Ipv6InterfaceData>()->getAdvSendAdvertisements()) {
        EV_INFO << "Interface is an advertising interface, dropping RA message.\n";
        delete packet;
        return;
    }
    else {
        if (validateRaPacket(packet, ra) == false) {
            delete packet;
            return;
        }

        cancelRouterDiscovery(ie); // Cancel router discovery if it is in progress.
        EV_INFO << "Interface is a host, processing RA.\n";

        // the Default Router List and the parameters of the link follow every valid advertisement,
        // also one during Duplicate Address Detection (RFC 4861 section 6.3.4)
        processRaForRouterUpdates(packet, ra); // See RFC2461: Section 6.3.4

        if (ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->isDadInProgress()) {
            // the prefixes wait for an advertisement after the Duplicate Address Detection,
            // because a new address would start a second detection on the interface
            // TODO improve this procedure in order to allow reinitiating DAD
            // (which means cancel current DAD, start new DAD)
            EV_INFO << "Duplicate Address Detection is in progress, ignoring the prefixes of the RA\n";
            delete packet;
            return;
        }

        // Possible options
        for (size_t i = 0; i < ra->getOptions().getOptionArraySize(); i++) {
            auto option = ra->getOptions().getOption(i);
            if (option->getType() != IPv6ND_PREFIX_INFORMATION)
                continue;
            const Ipv6NdPrefixInformation& prefixInfo = *check_and_cast<const Ipv6NdPrefixInformation *>(option);
            if (prefixInfo.getAutoAddressConfFlag() == true) { // If auto addr conf is set
                processRaPrefixInfoForAddrAutoConf(prefixInfo, ie, ra->getHomeAgentFlag()); // The address conf for MN is different from other nodes as it needs to classify the newly formed address as HoA or CoA, depending on the status of the H-Flag. (Zarrar Yousaf 20.07.07)
            }

            // When in foreign network(s), the MN needs info about its HA address and its own Home Address (HoA), when sending BU to HA and CN(s). Therefore while in the home network I intialise struct HomeNetworkInfo{} with HoA and HA address, which will eventually be used by the MN while sending BUs from within visit networks. (Zarrar Yousaf 12.07.07)
            if (ra->getHomeAgentFlag() && (prefixInfo.getRouterAddressFlag() == true)) { // If R-Flag is set and RA is from HA
                // homeNetworkInfo now carries HoA, global unicast HA address and the home network prefix
                // update 4.9.07 - CB
                Ipv6Address HoA = ie->getProtocolData<Ipv6InterfaceData>()->getGlobalAddress(); // MN's home address
                Ipv6Address HA = packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6().setPrefix(prefixInfo.getPrefix(), prefixInfo.getPrefixLength());
                EV_DETAIL << "The HoA of MN is: " << HoA << ", MN's HA Address is: " << HA
                          << " and the home prefix is " << prefixInfo.getPrefix() << endl;
                ie->getProtocolDataForUpdate<Mipv6InterfaceData>()->updateHomeNetworkInfo(HoA, HA, prefixInfo.getPrefix(), prefixInfo.getPrefixLength()); // populate the HoA of MN, the HA global scope address and the home network prefix
            }
        }
        // the prefixes may have added addresses or changed their lifetimes
        rescheduleAddressExpiryTimer();
    }
    delete packet;
}

void Ipv6NeighbourDiscovery::rescheduleAddressExpiryTimer()
{
    simtime_t next = SIMTIME_MAX;
    for (int i = 0; i < ift->getNumInterfaces(); i++) {
        auto ipv6Data = ift->getInterface(i)->findProtocolData<Ipv6InterfaceData>();
        if (ipv6Data == nullptr)
            continue;
        for (int j = 0; j < ipv6Data->getNumAddresses(); j++) {
            simtime_t expiryTime = ipv6Data->getAddressExpiryTime(j);
            if (expiryTime != SIMTIME_ZERO && expiryTime < next)
                next = expiryTime;
        }
    }
    if (next == SIMTIME_MAX) {
        if (addressExpiryTimer != nullptr)
            cancelEvent(addressExpiryTimer);
        return;
    }
    if (addressExpiryTimer == nullptr)
        addressExpiryTimer = new cMessage("addressExpiry", MK_ADDRESS_EXPIRY);
    rescheduleAt(std::max(next, simTime()), addressExpiryTimer);
}

void Ipv6NeighbourDiscovery::processAddressExpiry()
{
    // RFC 4862 section 5.5.4: an address whose valid lifetime ended is invalid; it is neither a
    // source nor a destination any more, so the interface loses it
    for (int i = 0; i < ift->getNumInterfaces(); i++) {
        NetworkInterface *ie = ift->getInterface(i);
        auto ipv6Data = ie->findProtocolData<Ipv6InterfaceData>();
        if (ipv6Data == nullptr)
            continue;
        std::vector<Ipv6Address> expiredAddresses;
        for (int j = 0; j < ipv6Data->getNumAddresses(); j++) {
            simtime_t expiryTime = ipv6Data->getAddressExpiryTime(j);
            if (expiryTime != SIMTIME_ZERO && expiryTime <= simTime())
                expiredAddresses.push_back(ipv6Data->getAddress(j));
        }
        for (const auto& address : expiredAddresses) {
            EV_INFO << "The valid lifetime of address " << address << " on " << ie->getInterfaceName() << " ended, removing it\n";
            if (ie->getProtocolData<Ipv6InterfaceData>()->hasAddress(address))
                ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->removeAddress(address);
        }
    }
    rescheduleAddressExpiryTimer();
}

void Ipv6NeighbourDiscovery::processRaForRouterUpdates(Packet *packet, const Ipv6RouterAdvertisement *ra)
{
    EV_INFO << "Processing RA for Router Updates\n";
    // RFC2461: Section 6.3.4
    // Paragraphs 1 and 2 omitted.

    // On receipt of a valid Router Advertisement, a host extracts the source
    // address of the packet and does the following:
    Ipv6Address raSrcAddr = packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6();
    NetworkInterface *ie = ift->getInterfaceById(packet->getTag<InterfaceInd>()->getInterfaceId());
    int ifID = ie->getInterfaceId();

    MacAddress sourceLinkLayerAddress;
    if (auto sla = check_and_cast_nullable<const Ipv6NdSourceLinkLayerAddress *>(ra->getOptions().findOption(IPv6ND_SOURCE_LINK_LAYER_ADDR_OPTION)))
        sourceLinkLayerAddress = sla->getLinkLayerAddress();

    /*- If the address is not already present in the host's Default Router List,
       and the advertisement's Router Lifetime is non-zero, create a new entry in
       the list, and initialize its invalidation timer value from the advertisement's
       Router Lifetime field.*/
    Neighbour *neighbour = neighbourCache.lookup(raSrcAddr, ifID);

    if (neighbour == nullptr) {
        EV_INFO << "Neighbour Cache Entry does not contain RA's source address\n";
        if (ra->getRouterLifetime() != 0) {
            EV_INFO << "RA's router lifetime is non-zero, creating an entry in the "
                    << "Host's default router list with lifetime=" << ra->getRouterLifetime() << "\n";

            // initiate neighbour unreachability detection for existing routers and remove default route(r), 3.9.07 - CB
            // TODO improve this code
            routersUnreachabilityDetection(ie);

            // If a Neighbor Cache entry is created for the router its reachability
            // state MUST be set to STALE as specified in Section 7.3.3.
            neighbour = neighbourCache.addRouter(raSrcAddr, ifID,
                        sourceLinkLayerAddress, simTime() + ra->getRouterLifetime(),
                        ra->getHomeAgentFlag());
            // According to Greg, we should add a default route for hosts as well!
            rt6->addDefaultRoute(raSrcAddr, ifID, simTime() + ra->getRouterLifetime());
        }
        else {
            EV_INFO << "Router Lifetime is 0, adding NON-default router.\n";
            // WEI-The router is advertising itself, BUT not as a default router.
            if (sourceLinkLayerAddress.isUnspecified())
                neighbour = neighbourCache.addNeighbour(raSrcAddr, ifID);
            else
                neighbour = neighbourCache.addNeighbour(raSrcAddr, ifID,
                            sourceLinkLayerAddress);
            neighbour->isRouter = true;
        }
    }
    else {
        // If no Source Link-Layer Address is included, but a corresponding Neighbor
        // Cache entry exists, its IsRouter flag MUST be set to TRUE.
        neighbour->isRouter = true;

        // If a cache entry already exists and is updated with a different link-
        // layer address the reachability state MUST also be set to STALE.
        if (sourceLinkLayerAddress.isUnspecified() == false &&
            neighbour->macAddress.equals(sourceLinkLayerAddress) == false)
            neighbour->macAddress = sourceLinkLayerAddress;

        /*- If the address is already present in the host's Default Router List
           as a result of a previously-received advertisement, reset its invalidation
           timer to the Router Lifetime value in the newly-received advertisement.*/
        neighbour->routerExpiryTime = simTime() + ra->getRouterLifetime();

        /*- If the address is already present in the host's Default Router List
           and the received Router Lifetime value is zero, immediately time-out the
           entry as specified in Section 6.3.5.*/
        if (ra->getRouterLifetime() == 0) {
            EV_INFO << "RA's router lifetime is ZERO. Timing-out entry.\n";
            timeoutDefaultRouter(raSrcAddr, ifID);
        }
    }

    // Paragraph Omitted.

    // If the received Cur Hop Limit value is non-zero the host SHOULD set
    // its CurHopLimit variable to the received value.
    if (ra->getCurHopLimit() != 0) {
        EV_INFO << "RA's Cur Hop Limit is non-zero. Setting host's Cur Hop Limit to "
                << "received value.\n";
        ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setCurHopLimit(ra->getCurHopLimit());
    }

    // If the received Reachable Time value is non-zero the host SHOULD set its
    // BaseReachableTime variable to the received value.
    if (ra->getReachableTime() != 0) {
        EV_INFO << "RA's reachable time is non-zero ";

        if (ra->getReachableTime() != SIMTIME_DBL(ie->getProtocolData<Ipv6InterfaceData>()->getReachableTime())) {
            EV_INFO << " and RA's and Host's reachable time differ, \nsetting host's base"
                    << " reachable time to received value.\n";
            ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setBaseReachableTime(ra->getReachableTime());
            // If the new value differs from the previous value, the host SHOULD
            // recompute a new random ReachableTime value.
            ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setReachableTime(ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->generateReachableTime());
        }

        EV_INFO << endl;
    }

    // The RetransTimer variable SHOULD be copied from the Retrans Timer field,
    // if the received value is non-zero.
    if (ra->getRetransTimer() != 0) {
        EV_INFO << "RA's retrans timer is non-zero, copying retrans timer variable.\n";
        ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setRetransTimer(SimTime(ra->getRetransTimer(), SIMTIME_MS));
    }

    /*If the MTU option is present, hosts SHOULD copy the option's value into
       LinkMTU so long as the value is greater than or equal to the minimum link MTU
       [Ipv6] and does not exceed the default LinkMTU value specified in the link
       type specific document (e.g., [Ipv6-ETHER]).*/
    if (auto mtuOption = check_and_cast_nullable<const Ipv6NdMtu *>(ra->getOptions().findOption(IPv6ND_MTU))) {
        uint32_t mtu = mtuOption->getMtu();
        if (mtu >= IPv6_MIN_MTU && mtu <= (uint32_t)ie->getMtu()) {
            EV_INFO << "RA MTU option: setting link MTU to " << mtu << "\n";
            ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->setLinkMtu(mtu);
        }
        else {
            EV_WARN << "RA MTU option value " << mtu << " is below IPv6 minimum MTU (" << IPv6_MIN_MTU << ") or above the MTU of the interface (" << ie->getMtu() << "), ignoring\n";
        }
    }

    processRaPrefixInfo(ra, ie);
}

void Ipv6NeighbourDiscovery::processRaPrefixInfo(const Ipv6RouterAdvertisement *ra, NetworkInterface *ie)
{
    // Continued from section 6.3.4
    /*Prefix Information options that have the "on-link" (L) flag set indicate a
       prefix identifying a range of addresses that should be considered on-link.
       Note, however, that a Prefix Information option with the on-link flag set to
       zero conveys no information concerning on-link determination and MUST NOT be
       interpreted to mean that addresses covered by the prefix are off-link. The
       only way to cancel a previous on-link indication is to advertise that prefix
       with the L-bit set and the Lifetime set to zero. The default behavior (see
       Section 5.2) when sending a packet to an address for which no information is
       known about the on-link status of the address is to forward the packet to a
       default router; the reception of a Prefix Information option with the "on-link "
       (L) flag set to zero does not change this behavior. The reasons for an address
       being treated as on-link is specified in the definition of "on-link" in
       Section 2.1. Prefixes with the on-link flag set to zero would normally have
       the autonomous flag set and be used by [ADDRCONF].*/
    Ipv6NdPrefixInformation prefixInfo;
    // For each Prefix Information option
    for (size_t i = 0; i < ra->getOptions().getOptionArraySize(); i++) {
        auto option = ra->getOptions().getOption(i);
        if (option->getType() != IPv6ND_PREFIX_INFORMATION)
            continue;
        const Ipv6NdPrefixInformation& prefixInfo = *check_and_cast<const Ipv6NdPrefixInformation *>(option);
        if (!prefixInfo.getOnlinkFlag())
            break; // skip to next prefix option

        // with the on-link flag set, a host does the following:
        EV_INFO << "Fetching Prefix Information: option " << i + 1 << " of "
                << ra->getOptions().getOptionArraySize() << endl;
        uint prefixLength = prefixInfo.getPrefixLength();
        simtime_t validLifetime = prefixInfo.getValidLifetime();
        Ipv6Address prefix = prefixInfo.getPrefix();

        // - If the prefix is the link-local prefix, silently ignore the Prefix
        // Information option.
        if (prefix.isLinkLocal()) {
            EV_INFO << "Prefix is link-local, ignoring prefix.\n";
            return;
        }

        // - If the prefix is not already present in the Prefix List,
        if (!rt6->isPrefixPresent(prefix)) {
            // and the Prefix Information option's Valid Lifetime field is non-zero,
            if (validLifetime != 0) {
                /*create a new entry for the prefix and initialize its invalidation
                   timer to the Valid Lifetime value in the Prefix Information option.*/
                rt6->addOrUpdateOnLinkPrefix(prefix, prefixLength, ie->getInterfaceId(),
                        simTime() + validLifetime);
            }
            /*- If the Prefix Information option's Valid Lifetime field is zero,
               and the prefix is not present in the host's Prefix List,
               silently ignore the option.*/
        }
        else {
            /* If the new Lifetime value is zero, time-out the prefix immediately
               (see Section 6.3.5).*/
            if (validLifetime == 0) {
                EV_INFO << "Prefix Info's valid lifetime is 0, time-out prefix\n";
                rt6->deleteOnLinkPrefix(prefix, prefixLength);

                // RFC 4862 Section 5.5.3: also invalidate autoconfigured address(es)
                // derived from this prefix
                auto *ipv6Data = ie->getProtocolDataForUpdate<Ipv6InterfaceData>();
                for (int j = ipv6Data->getNumAddresses() - 1; j >= 0; j--) {
                    if (ipv6Data->getAddress(j).matches(prefix, prefixLength)) {
                        Ipv6Address address = ipv6Data->getAddress(j);
                        EV_INFO << "Removing address " << address << " (prefix invalidated)\n";
                        cancelDad(address, ie);
                        ipv6Data->removeAddress(address);
                    }
                }
                return;
            }

            /*- If the prefix is already present in the host's Prefix List as
               the result of a previously-received advertisement, reset its
               invalidation timer to the Valid Lifetime value in the Prefix
               Information option.*/
            rt6->addOrUpdateOnLinkPrefix(prefix, prefixLength, ie->getInterfaceId(),
                    simTime() + validLifetime);
        }

        /*Stateless address autoconfiguration [ADDRCONF] may in some
           circumstances increase the Valid Lifetime of a prefix or ignore it
           completely in order to prevent a particular denial of service attack.
           However, since the effect of the same denial of service targeted at
           the on-link prefix list is not catastrophic (hosts would send packets
           to a default router and receive a redirect rather than sending
           packets directly to a neighbor) the Neighbor Discovery protocol does
           not impose such a check on the prefix lifetime values.*/
    }
}

void Ipv6NeighbourDiscovery::createRaTimer(NetworkInterface *ie)
{
    cMessage *msg = new cMessage("sendPeriodicRA", MK_SEND_PERIODIC_RTRADV);
    msg->setContextPointer(ie);
    AdvIfEntry *advIfEntry = new AdvIfEntry();
    advIfEntry->interfaceId = ie->getInterfaceId();
    advIfEntry->numRASent = 0;

    simtime_t interval = computeRaInterval(ie, advIfEntry);
    advIfEntry->raTimeoutMsg = msg;

    simtime_t nextScheduledTime = simTime() + interval;
    advIfEntry->nextScheduledRATime = nextScheduledTime;
    advIfList.push_back(advIfEntry);
    EV_DETAIL << "Interval: " << interval << endl;
    EV_DETAIL << "Next scheduled time: " << nextScheduledTime << endl;
    // now we schedule the msg for whatever time that was derived
    scheduleAfter(interval, msg);
}

void Ipv6NeighbourDiscovery::resetRaTimer(NetworkInterface *ie)
{ // Not used yet but could be useful later on.-WEI
  // Iterate through all RA timers within the Neighbour Discovery module.
/*
    for (auto it =raTimerList.begin(); it != raTimerList.end(); it++)
    {
        cMessage *msg = (*it);
        NetworkInterface *msgIE = (NetworkInterface *)msg->getContextPointer();
        //Find the timer that matches the given Interface Entry.
        if (msgIE->outputPort() == ie->outputPort())
        {
            EV << "Resetting RA timer for port: " << ie->outputPort();
            cancelEvent(msg); //Cancel the next scheduled msg.
            simtime_t interval
                = uniform(ie->getProtocolData<Ipv6InterfaceData>()->getMinRtrAdvInterval(),ie->getProtocolData<Ipv6InterfaceData>()->getMaxRtrAdvInterval());
            scheduleAfter(interval, msg);
        }
    }
 */
}

void Ipv6NeighbourDiscovery::sendPeriodicRa(cMessage *msg)
{
    NetworkInterface *ie = (NetworkInterface *)msg->getContextPointer();
    AdvIfEntry *advIfEntry = fetchAdvIfEntry(ie);
    Ipv6Address destAddr = Ipv6Address("FF02::1");
    createAndSendRaPacket(destAddr, ie);
    advIfEntry->numRASent++;

    // RFC 2461, Section 6.2.4
    /*Whenever a multicast advertisement is sent from an interface, the timer is
       reset to a uniformly-distributed random value between the interface's
       configured MinRtrAdvInterval and MaxRtrAdvInterval; expiration of the timer
       causes the next advertisement to be sent and a new random value to be chosen.*/

    EV_DEBUG << "\n+=+=+= MIPv6 Feature: " << rt6->hasMipv6Support() << " +=+=+=\n";

    simtime_t interval = computeRaInterval(ie, advIfEntry);

    simtime_t nextScheduledTime = simTime() + interval;
    EV_DETAIL << "Next scheduled time: " << nextScheduledTime << endl;
    advIfEntry->nextScheduledRATime = nextScheduledTime;
    ASSERT(nextScheduledTime > simTime());
    scheduleAfter(interval, msg);
}

void Ipv6NeighbourDiscovery::sendSolicitedRa(cMessage *msg)
{
    EV_INFO << "Send Solicited RA invoked!\n";
    NetworkInterface *ie = (NetworkInterface *)msg->getContextPointer();
    Ipv6Address destAddr = Ipv6Address("FF02::1");
    EV_DETAIL << "Testing condition!\n";
    createAndSendRaPacket(destAddr, ie);

    /*When this advertisement was scheduled it became the next multicast Router
      Advertisement to be sent, so nextScheduledRATime was set to its send time
      (RFC 4861 Section 6.2.6). It has now been sent, and the next multicast
      advertisement comes a new random interval later: a multicast answer resets the
      timer, as if an unsolicited advertisement had been sent. Point nextScheduledRATime
      at it; left in the past, it would make every later solicitation compare against
      an advertisement that has already gone out, and be ignored for as long as no
      periodic advertisement is sent.*/
    if (AdvIfEntry *advIfEntry = fetchAdvIfEntry(ie)) {
        advIfEntry->numRASent++;
        simtime_t interval = computeRaInterval(ie, advIfEntry);
        advIfEntry->nextScheduledRATime = simTime() + interval;
        rescheduleAfter(interval, advIfEntry->raTimeoutMsg);
    }

    delete msg;
}

simtime_t Ipv6NeighbourDiscovery::computeRaInterval(NetworkInterface *ie, AdvIfEntry *advIfEntry)
{
    auto ipv6Data = ie->getProtocolData<Ipv6InterfaceData>();
    simtime_t interval = uniform(ipv6Data->getMinRtrAdvInterval(), ipv6Data->getMaxRtrAdvInterval());
    EV_DETAIL << "Random advertising interval: " << interval << ", advertisements sent: " << advIfEntry->numRASent << endl;
    // the timers before the first MAX_INITIAL_RTR_ADVERTISEMENTS advertisements are at most
    // MAX_INITIAL_RTR_ADVERT_INTERVAL long
    if (advIfEntry->numRASent < (unsigned int)ipv6Data->_getMaxInitialRtrAdvertisements() && interval > ipv6Data->_getMaxInitialRtrAdvertInterval()) {
        interval = ipv6Data->_getMaxInitialRtrAdvertInterval();
        EV_INFO << "Initial advertisement, interval limited to " << interval << endl;
    }
    return interval;
}

bool Ipv6NeighbourDiscovery::validateRaPacket(Packet *packet, const Ipv6RouterAdvertisement *ra)
{
    bool result = true;

    // RFC 2461: Section 6.1.2 Validation of Router Advertisement Messages
    /*A node MUST silently discard any received Router Advertisement
       messages that do not satisfy all of the following validity checks:*/
    Ipv6Address srcAddr = packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6();

    // - IP Source Address is a link-local address.  Routers must use
    // their link-local address as the source for Router Advertisement
    // and Redirect messages so that hosts can uniquely identify
    // routers.
    if (srcAddr.isLinkLocal() == false) {
        EV_WARN << "RA source address is not link-local. RA validation failed!\n";
        result = false;
    }

    // - The IP Hop Limit field has a value of 255, i.e., the packet
    // could not possibly have been forwarded by a router.
    if (packet->getTag<HopLimitInd>()->getHopLimit() != 255) {
        EV_WARN << "Hop limit is not 255! RA validation failed!\n";
        result = false;
    }

    // - ICMP Code is 0.
    if (packet->getTag<PacketProtocolTag>()->getProtocol() != &Protocol::icmpv6) {
        EV_WARN << "ICMP Code is not 0! RA validation failed!\n";
        result = false;
    }

    // - All included options have a length that is greater than zero.
    // An option object always has a nonzero length, and Icmpv6HeaderSerializer
    // marks a received option of length zero incorrect.

    return result;
}

void Ipv6NeighbourDiscovery::createAndSendNsPacket(const Ipv6Address& nsTargetAddr, const Ipv6Address& dgDestAddr,
        const Ipv6Address& dgSrcAddr, NetworkInterface *ie)
{
    Enter_Method("createAndSendNsPacket");

    MacAddress myMacAddr = ie->getMacAddress();

    // Construct a Neighbour Solicitation message
    auto ns = makeShared<Ipv6NeighbourSolicitation>();

    // Neighbour Solicitation Specific Information
    ns->setTargetAddress(nsTargetAddr);

    /*If the solicitation is being sent to a solicited-node multicast
       address, the sender MUST include its link-layer address (if it has
       one) as a Source Link-Layer Address option.*/
    if (dgDestAddr.matches(Ipv6Address("FF02::1:FF00:0"), 104) && // FIXME what's this? make constant...
        !dgSrcAddr.isUnspecified())
    {
        auto sla = new Ipv6NdSourceLinkLayerAddress();
        sla->setLinkLayerAddress(myMacAddr);
        ns->getOptionsForUpdate().appendOption(sla);
        ns->addChunkLength(IPv6ND_LINK_LAYER_ADDRESS_OPTION_LENGTH);
    }
    auto packet = new Packet("NeighbourSolicitation");
    Icmpv6::insertChecksum(checksumMode, ns, packet);
    packet->insertAtFront(ns);
    sendPacketToIpv6Module(packet, dgDestAddr, dgSrcAddr, ie->getInterfaceId());

}

void Ipv6NeighbourDiscovery::processNsPacket(Packet *packet, const Ipv6NeighbourSolicitation *ns)
{
    // Control Information
    NetworkInterface *ie = ift->getInterfaceById(packet->getTag<InterfaceInd>()->getInterfaceId());

    Ipv6Address nsTargetAddr = ns->getTargetAddress();

    // RFC 2461:Section 7.2.3
    // If target address is not a valid "unicast" or anycast address assigned to the
    // receiving interface, we should silently discard the packet.
    if (validateNsPacket(packet, ns) == false
        || ie->getProtocolData<Ipv6InterfaceData>()->hasAddress(nsTargetAddr) == false)
    {
        bubble("NS validation failed\n");
        delete packet;
        return;
    }

    bubble("NS validation passed.\n");

    if (ie->getProtocolData<Ipv6InterfaceData>()->isTentativeAddress(nsTargetAddr)) {
        // If the Target Address is tentative, the Neighbor Solicitation should
        // be processed as described in [ADDRCONF].
        EV_INFO << "Process NS for Tentative target address.\n";
        processNsForTentativeAddress(packet, ns);
    }
    else {
        // Otherwise, the following description applies.
        EV_INFO << "Process NS for Non-Tentative target address.\n";
        processNsForNonTentativeAddress(packet, ns, ie);
    }
    delete packet;
}

bool Ipv6NeighbourDiscovery::validateNsPacket(Packet *packet, const Ipv6NeighbourSolicitation *ns)
{
    bool result = true;

    /*RFC 2461:7.1.1. Validation of Neighbor Solicitations(some checks are omitted)
       A node MUST silently discard any received Neighbor Solicitation
       messages that do not satisfy all of the following validity checks:*/
    // - The IP Hop Limit field has a value of 255, i.e., the packet
    // could not possibly have been forwarded by a router.
    if (packet->getTag<HopLimitInd>()->getHopLimit() != 255) {
        EV_WARN << "Hop limit is not 255! NS validation failed!\n";
        result = false;
    }

    // - Target Address is not a multicast address.
    if (ns->getTargetAddress().isMulticast() == true) {
        EV_WARN << "Target address is a multicast address! NS validation failed!\n";
        result = false;
    }

    // - If the IP source address is the unspecified address,
    if (packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6().isUnspecified()) {
        EV_WARN << "Source Address is unspecified\n";

        // the IP destination address is a solicited-node multicast address.
        if (packet->getTag<L3AddressInd>()->getDestAddress().toIpv6().matches(Ipv6Address::SOLICITED_NODE_PREFIX, 104) == false) {
            EV_WARN << " but IP dest address is not a solicited-node multicast address! NS validation failed!\n";
            result = false;
        }
        // there is no source link-layer address option in the message.
        else {
            MacAddress sourceLinkLayerAddress;
            if (auto sla = check_and_cast_nullable<const Ipv6NdSourceLinkLayerAddress *>(ns->getOptions().findOption(IPv6ND_SOURCE_LINK_LAYER_ADDR_OPTION)))
                sourceLinkLayerAddress = sla->getLinkLayerAddress();
            if (sourceLinkLayerAddress.isUnspecified() == false) {
                EV_WARN << " but Source link-layer address is not empty! NS validation failed!\n";
                result = false;
            }
        }
    }

    return result;
}

void Ipv6NeighbourDiscovery::processNsForTentativeAddress(Packet *packet, const Ipv6NeighbourSolicitation *ns)
{
    // Control Information
    Ipv6Address nsSrcAddr = packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6();

    ASSERT(nsSrcAddr.isUnicast() || nsSrcAddr.isUnspecified());
    // solicitation is processed as described in RFC2462:section 5.4.3

    if (nsSrcAddr.isUnspecified()) {
        EV_INFO << "Source Address is UNSPECIFIED. Sender is performing DAD\n";

        // RFC 4862 Section 5.4.3: another node is performing DAD for the same
        // address.  In a real stack, looped-back self-generated NS would need to
        // be filtered (e.g. via RFC 7527 Nonce option).  In simulation, the MAC
        // layer never delivers a frame back to the sender, so all DAD NS received
        // here originate from a different node -- treat as duplicate.
        EV_INFO << "NS comes from another node. Address is duplicate!\n";
        NetworkInterface *ie = ift->getInterfaceById(packet->getTag<InterfaceInd>()->getInterfaceId());
        dadHasFailed(ns->getTargetAddress(), ie);
    }
    else if (nsSrcAddr.isUnicast()) {
        // Sender performing address resolution
        EV_INFO << "Sender is performing Address Resolution\n";
        EV_INFO << "Target Address is tentative. Ignoring NS.\n";
    }
}

void Ipv6NeighbourDiscovery::processNsForNonTentativeAddress(Packet *packet, const Ipv6NeighbourSolicitation *ns, NetworkInterface *ie)
{
    // target addr is not tentative addr
    // solicitation processed as described in RFC2461:section 7.2.3
    if (packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6().isUnspecified()) {
        EV_INFO << "Address is duplicate! Inform Sender of duplicate address!\n";
        sendSolicitedNa(packet, ns, ie);
    }
    else {
        processNsWithSpecifiedSrcAddr(packet, ns, ie);
    }
}

void Ipv6NeighbourDiscovery::processNsWithSpecifiedSrcAddr(Packet *packet, const Ipv6NeighbourSolicitation *ns, NetworkInterface *ie)
{
    // RFC 2461, Section 7.2.3
    /*If the Source Address is not the unspecified address and, on link layers
       that have addresses, the solicitation includes a Source Link-Layer Address
       option, then the recipient SHOULD create or update the Neighbor Cache entry
       for the IP Source Address of the solicitation.*/

    // Neighbour Solicitation Information
    MacAddress nsMacAddr;
    if (auto sla = check_and_cast_nullable<const Ipv6NdSourceLinkLayerAddress *>(ns->getOptions().findOption(IPv6ND_SOURCE_LINK_LAYER_ADDR_OPTION)))
        nsMacAddr = sla->getLinkLayerAddress();
    Ipv6Address nsL3SrcAddr = packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6();

    int ifID = ie->getInterfaceId();

    // Look for the Neighbour Cache Entry
    Neighbour *entry = neighbourCache.lookup(nsL3SrcAddr, ifID);

    // RFC 4861 Section 7.2.3: only create or update NCE if SLLAO is present
    if (!nsMacAddr.isUnspecified()) {
        if (entry == nullptr) {
            /*If an entry does not already exist, the node SHOULD create a new one
               and set its reachability state to STALE as specified in Section 7.3.3.*/
            EV_INFO << "Neighbour Entry not found. Create a Neighbour Cache Entry.\n";
            neighbourCache.addNeighbour(nsL3SrcAddr, ifID, nsMacAddr);
        }
        else {
            /*If an entry already exists, and the cached link-layer address differs from
               the one in the received Source Link-Layer option,*/
            if (!(entry->macAddress.equals(nsMacAddr))) {
                // the cached address should be replaced by the received address
                entry->macAddress = nsMacAddr;
                // and the entry's reachability state MUST be set to STALE.
                entry->reachabilityState = Ipv6NeighbourCache::STALE;
            }
        }
    }

    /*After any updates to the Neighbor Cache, the node sends a Neighbor
       Advertisement response as described in the next section.*/
    sendSolicitedNa(packet, ns, ie);
}

void Ipv6NeighbourDiscovery::sendSolicitedNa(Packet *packet, const Ipv6NeighbourSolicitation *ns, NetworkInterface *ie)
{
    auto na = makeShared<Ipv6NeighbourAdvertisement>();

    // RFC 2461: Section 7.2.4
    /*A node sends a Neighbor Advertisement in response to a valid Neighbor
       Solicitation targeting one of the node's assigned addresses.  The
       Target Address of the advertisement is copied from the Target Address
       of the solicitation.*/
    na->setTargetAddress(ns->getTargetAddress());

    /*If the solicitation's IP Destination Address is not a multicast address,
       the Target Link-Layer Address option MAY be omitted; the neighboring node's
       cached value must already be current in order for the solicitation to have
       been received. If the solicitation's IP Destination Address is a multicast
       address, the Target Link-Layer option MUST be included in the advertisement.*/
    auto tla = new Ipv6NdTargetLinkLayerAddress();
    tla->setLinkLayerAddress(ie->getMacAddress());
    na->getOptionsForUpdate().appendOption(tla);
    na->addChunkLength(IPv6ND_LINK_LAYER_ADDRESS_OPTION_LENGTH);

    /*Furthermore, if the node is a router, it MUST set the Router flag to one;
       otherwise it MUST set the flag to zero.*/
    na->setRouterFlag(rt6->isRouter());

    /*If the (NS)Target Address is either an anycast address or a unicast
       address for which the node is providing proxy service, or the Target
       Link-Layer Address option is not included,*/
    // TODO: anycast target address handling is not implemented

    MacAddress sourceLinkLayerAddress;
    if (auto sla = check_and_cast_nullable<const Ipv6NdSourceLinkLayerAddress *>(ns->getOptions().findOption(IPv6ND_SOURCE_LINK_LAYER_ADDR_OPTION)))
        sourceLinkLayerAddress = sla->getLinkLayerAddress();

    if (sourceLinkLayerAddress.isUnspecified())
        // the Override flag SHOULD be set to zero.
        na->setOverrideFlag(false);
    else
        // Otherwise, the Override flag SHOULD be set to one.
        na->setOverrideFlag(true);

    /*Proper setting of the Override flag ensures that nodes give preference to
       non-proxy advertisements, even when received after proxy advertisements, and
       also ensures that the first advertisement for an anycast address "wins".*/

    Ipv6Address naDestAddr;
    // If the source of the solicitation is the unspecified address,
    if (packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6().isUnspecified()) {
        /*the node MUST set the Solicited flag to zero and multicast the advertisement
           to the all-nodes address.*/
        na->setSolicitedFlag(false);
        naDestAddr = Ipv6Address::ALL_NODES_2;
    }
    else {
        /*Otherwise, the node MUST set the Solicited flag to one and unicast
           the advertisement to the Source Address of the solicitation.*/
        na->setSolicitedFlag(true);
        naDestAddr = packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6();
    }

    /*If the Target Address is an anycast address the sender SHOULD delay sending
       a response for a random time between 0 and MAX_ANYCAST_DELAY_TIME seconds.*/
    /*TODO More associated complexity for this one. We will have to delay
       sending off the solicitation. Perhaps the self message could have a context
       pointer pointing to a struct with enough info to create and send a NA packet.*/

    /*Because unicast Neighbor Solicitations are not required to include a
       Source Link-Layer Address, it is possible that a node sending a
       solicited Neighbor Advertisement does not have a corresponding link-
       layer address for its neighbor in its Neighbor Cache.  In such
       situations, a node will first have to use Neighbor Discovery to
       determine the link-layer address of its neighbor (i.e, send out a
       multicast Neighbor Solicitation).*/
    // TODO if above mentioned happens, can addr resolution be performed for ND messages?
    // if no link-layer addr exists for unicast addr when sending solicited NA, we should
    // add the NA to the list of queued packets. What if we have a list of queued
    // packets for different unicast solicitations? each time addr resolution is
    // done we should check the destinations of the list of queued packets and send
    // off the respective ones.
    Ipv6Address myIPv6Addr = ie->getProtocolData<Ipv6InterfaceData>()->getPreferredAddress();

    auto naPacket = new Packet("NeighbourAdvertisement");
    Icmpv6::insertChecksum(checksumMode, na, packet);
    naPacket->insertAtFront(na);
    sendPacketToIpv6Module(naPacket, naDestAddr, myIPv6Addr, ie->getInterfaceId());
}

void Ipv6NeighbourDiscovery::sendUnsolicitedNa(NetworkInterface *ie, const Ipv6Address& forAddress)
{
    // RFC 2461
    // Section 7.2.6: Sending Unsolicited Neighbor Advertisements
    Enter_Method("sendUnsolicitedNa");

    // In some cases a node may be able to determine that its link-layer
    // address has changed (e.g., hot-swap of an interface card) and may
    // wish to inform its neighbors of the new link-layer address quickly.
    // In such cases a node MAY send up to MAX_NEIGHBOR_ADVERTISEMENT
    // unsolicited Neighbor Advertisement messages to the all-nodes
    // multicast address.  These advertisements MUST be separated by at
    // least RetransTimer seconds.
    auto na = makeShared<Ipv6NeighbourAdvertisement>();
    Ipv6Address myIPv6Addr = forAddress.isUnspecified() ? ie->getProtocolData<Ipv6InterfaceData>()->getPreferredAddress() : forAddress;

    // The Target Address field in the unsolicited advertisement is set to
    // an IP address of the interface, and the Target Link-Layer Address
    // option is filled with the new link-layer address.
    na->setTargetAddress(myIPv6Addr);
    auto sla = new Ipv6NdTargetLinkLayerAddress();
    sla->setLinkLayerAddress(ie->getMacAddress());
    na->getOptionsForUpdate().appendOption(sla);
    na->addChunkLength(IPv6ND_LINK_LAYER_ADDRESS_OPTION_LENGTH);

    // The Solicited flag MUST be set to zero, in order to avoid confusing
    // the Neighbor Unreachability Detection algorithm.
    na->setSolicitedFlag(false);

    // If the node is a router, it MUST set the Router flag to one;
    // otherwise it MUST set it to zero.
    na->setRouterFlag(rt6->isRouter());

    // The Override flag MAY be set to either zero or one.  In either case,
    // neighboring nodes will immediately change the state of their Neighbor
    // Cache entries for the Target Address to STALE, prompting them to
    // verify the path for reachability.  If the Override flag is set to
    // one, neighboring nodes will install the new link-layer address in
    // their caches.  Otherwise, they will ignore the new link-layer
    // address, choosing instead to probe the cached address.
    na->setOverrideFlag(true);

    // A node that has multiple IP addresses assigned to an interface MAY
    // multicast a separate Neighbor Advertisement for each address.  In
    // such a case the node SHOULD introduce a small delay between the
    // sending of each advertisement to reduce the probability of the
    // advertisements being lost due to congestion.

    // A proxy MAY multicast Neighbor Advertisements when its link-layer
    // address changes or when it is configured (by system management or
    // other mechanisms) to proxy for an address.  If there are multiple
    // nodes that are providing proxy services for the same set of addresses
    // the proxies SHOULD provide a mechanism that prevents multiple proxies
    // from multicasting advertisements for any one address, in order to
    // reduce the risk of excessive multicast traffic.

    // Also, a node belonging to an anycast address MAY multicast
    // unsolicited Neighbor Advertisements for the anycast address when the
    // node's link-layer address changes.

    // Note that because unsolicited Neighbor Advertisements do not reliably
    // update caches in all nodes (the advertisements might not be received
    // by all nodes), they should only be viewed as a performance
    // optimization to quickly update the caches in most neighbors.  The
    // Neighbor Unreachability Detection algorithm ensures that all nodes
    // obtain a reachable link-layer address, though the delay may be
    // slightly longer.
    auto packet = new Packet("NeighbourAdvertisement");
    Icmpv6::insertChecksum(checksumMode, na, packet);
    packet->insertAtFront(na);
    sendPacketToIpv6Module(packet, Ipv6Address::ALL_NODES_2, myIPv6Addr, ie->getInterfaceId());
}

void Ipv6NeighbourDiscovery::sendUnsolicitedRa(NetworkInterface *ie)
{
    Enter_Method("sendUnsolicitedRa");
    // createAndSendRaPacket() sends only on advertising interfaces and includes
    // the interface's current advertised prefixes.
    createAndSendRaPacket(Ipv6Address::ALL_NODES_2, ie);
}

void Ipv6NeighbourDiscovery::processNaPacket(Packet *packet, const Ipv6NeighbourAdvertisement *na)
{
    if (validateNaPacket(packet, na) == false) {
        delete packet;
        return;
    }

    // Neighbour Advertisement Information
    Ipv6Address naTargetAddr = na->getTargetAddress();

    // First, we check if the target address in NA is found in the interface it
    // was received on is tentative.
    NetworkInterface *ie = ift->getInterfaceById(packet->getTag<InterfaceInd>()->getInterfaceId());
    if (ie->getProtocolData<Ipv6InterfaceData>()->isTentativeAddress(naTargetAddr)) {
        EV_WARN << "Received NA for tentative address " << naTargetAddr << " - Loss of DAD\n";
        dadHasFailed(naTargetAddr, ie);
        delete packet;
        return;
    }

    // A node defending an address we are probing on someone else's behalf ends that probe:
    // the address is in use on this link (RFC 6275 Section 10.3.1, home agent side). Only a
    // defending advertisement can end a probe this way -- see startAddressProbe() on why a
    // competing solicitation never arrives.
    if (findAddressProbe(naTargetAddr, ie->getInterfaceId()) != nullptr) {
        EV_WARN << "Received NA for probed address " << naTargetAddr << " - address is in use\n";
        addressProbeHasFailed(naTargetAddr, ie);
        delete packet;
        return;
    }

    // Logic as defined in Section 7.2.5
    Neighbour *neighbourEntry = neighbourCache.lookup(naTargetAddr, ie->getInterfaceId());

    if (neighbourEntry == nullptr) {
        EV_INFO << "NA received. Target Address not found in Neighbour Cache\n";
        EV_INFO << "Dropping NA packet.\n";
        delete packet;
        return;
    }

    // Target Address has entry in Neighbour Cache
    EV_INFO << "NA received. Target Address found in Neighbour Cache\n";

    if (neighbourEntry->reachabilityState == Ipv6NeighbourCache::INCOMPLETE)
        processNaForIncompleteNceState(na, neighbourEntry);
    else
        processNaForOtherNceStates(na, neighbourEntry);
    delete packet;
}

bool Ipv6NeighbourDiscovery::validateNaPacket(Packet *packet, const Ipv6NeighbourAdvertisement *na)
{
    bool result = true; // adopt optimistic approach

    // RFC 2461:7.1.2 Validation of Neighbor Advertisments(some checks are omitted)
    // A node MUST silently discard any received Neighbor Advertisment messages
    // that do not satisfy all of the following validity checks:

    // - The IP Hop Limit field has a value of 255, i.e., the packet
    // could not possibly have been forwarded by a router.
    if (packet->getTag<HopLimitInd>()->getHopLimit() != 255) {
        EV_WARN << "Hop Limit is not 255! NA validation failed!\n";
        result = false;
    }

    // - Target Address is not a multicast address.
    if (na->getTargetAddress().isMulticast() == true) {
        EV_WARN << "Target Address is a multicast address! NA validation failed!\n";
        result = false;
    }

    // - If the IP Destination Address is a multicast address the Solicited flag
    // is zero.
    if (packet->getTag<L3AddressInd>()->getDestAddress().toIpv6().isMulticast()) {
        if (na->getSolicitedFlag() == true) {
            EV_WARN << "Dest Address is multicast address but solicited flag is 0!\n";
            result = false;
        }
    }

    if (result == true)
        bubble("NA validation passed.");
    else
        bubble("NA validation failed.");

    return result;
}

void Ipv6NeighbourDiscovery::processNaForIncompleteNceState(const Ipv6NeighbourAdvertisement *na, Neighbour *nce)
{
    MacAddress naMacAddr;
    if (auto tla = check_and_cast_nullable<const Ipv6NdTargetLinkLayerAddress *>(na->getOptions().findOption(IPv6ND_TARGET_LINK_LAYER_ADDR_OPTION)))
        naMacAddr = tla->getLinkLayerAddress();
    bool naRouterFlag = na->getRouterFlag();
    bool naSolicitedFlag = na->getSolicitedFlag();
    const Key *nceKey = nce->nceKey;
    NetworkInterface *ie = ift->getInterfaceById(nceKey->interfaceID);

    /*If the target's neighbour Cache entry is in the INCOMPLETE state when the
       advertisement is received, one of two things happens.*/
    if (naMacAddr.isUnspecified()) {
        /*If the link layer has addresses and no Target Link-Layer address option
           is included, the receiving node SHOULD silently discard the received
           advertisement.*/
        EV_INFO << "No MAC Address specified in NA. Ignoring NA\n";
        return;
    }
    else {
        // Otherwise, the receiving node performs the following steps:
        // - It records the link-layer address in the neighbour Cache entry.
        EV_INFO << "ND is updating Neighbour Cache Entry.\n";
        nce->macAddress = naMacAddr;

        // - If the advertisement's Solicited flag is set, the state of the
        // entry is set to REACHABLE, otherwise it is set to STALE.
        if (naSolicitedFlag == true) {
            nce->reachabilityState = Ipv6NeighbourCache::REACHABLE;
            EV_INFO << "Reachability confirmed through successful Addr Resolution.\n";
            nce->reachabilityExpires = simTime() + ie->getProtocolData<Ipv6InterfaceData>()->_getReachableTime();
        }
        else
            nce->reachabilityState = Ipv6NeighbourCache::STALE;

        // - It sets the IsRouter flag in the cache entry based on the Router
        // flag in the received advertisement.
        nce->isRouter = naRouterFlag;
        if (nce->isDefaultRouter() && !nce->isRouter)
            neighbourCache.getDefaultRouterList().remove(*nce);

        // - It sends any packets queued for the neighbour awaiting address
        // resolution.
        sendQueuedPacketsToIpv6Module(nce);
        cancelAndDelete(nce->arTimer);
        nce->arTimer = nullptr;
    }
}

void Ipv6NeighbourDiscovery::processNaForOtherNceStates(const Ipv6NeighbourAdvertisement *na, Neighbour *nce)
{
    bool naRouterFlag = na->getRouterFlag();
    bool naSolicitedFlag = na->getSolicitedFlag();
    bool naOverrideFlag = na->getOverrideFlag();
    MacAddress naMacAddr;
    if (auto tla = check_and_cast_nullable<const Ipv6NdTargetLinkLayerAddress *>(na->getOptions().findOption(IPv6ND_TARGET_LINK_LAYER_ADDR_OPTION)))
        naMacAddr = tla->getLinkLayerAddress();
    const Key *nceKey = nce->nceKey;
    NetworkInterface *ie = ift->getInterfaceById(nceKey->interfaceID);

    /*draft-ietf-ipv6-2461bis-04
       Section 7.2.5: Receipt of Neighbour Advertisements
       If the target's Neighbor Cache entry is in any state other than INCOMPLETE
       when the advertisement is received, the following actions take place:*/

    if (naOverrideFlag == false && !(naMacAddr.equals(nce->macAddress))
        && !(naMacAddr.isUnspecified()))
    {
        EV_INFO << "NA override is FALSE and NA MAC addr is different.\n";

        // I. If the Override flag is clear and the supplied link-layer address
        // differs from that in the cache, then one of two actions takes place:
        // (Note: An unspecified MAC should not be compared with the NCE's mac!)
        // a. If the state of the entry is REACHABLE,
        if (nce->reachabilityState == Ipv6NeighbourCache::REACHABLE) {
            EV_INFO << "NA mac is different. Change NCE state from REACHABLE to STALE\n";
            // set it to STALE, but do not update the entry in any other way.
            nce->reachabilityState = Ipv6NeighbourCache::STALE;
        }
        else
            // b. Otherwise, the received advertisement should be ignored and
            // MUST NOT update the cache.
            EV_INFO << "NCE is not in REACHABLE state. Ignore NA.\n";
    }
    else if (naOverrideFlag == true || naMacAddr.equals(nce->macAddress)
             || naMacAddr.isUnspecified())
    {
        EV_INFO << "NA override flag is TRUE. or Advertised MAC is same as NCE's. or"
                << " NA MAC is not specified.\n";
        /*II. If the Override flag is set, or the supplied link-layer address
           is the same as that in the cache, or no Target Link-layer address
           option was supplied, the received advertisement MUST update the
           Neighbor Cache entry as follows:*/

        /*- The link-layer address in the Target Link-Layer Address option
            MUST be inserted in the cache (if one is supplied and is
            Different than the already recorded address).*/
        if (!(naMacAddr.isUnspecified()) && !(naMacAddr.equals(nce->macAddress))) {
            EV_INFO << "Updating NCE's MAC addr with NA's.\n";
            nce->macAddress = naMacAddr;
        }

        // - If the Solicited flag is set,
        if (naSolicitedFlag == true) {
            EV_INFO << "Solicited Flag is TRUE. Set NCE state to REACHABLE.\n";
            // the state of the entry MUST be set to REACHABLE.
            nce->reachabilityState = Ipv6NeighbourCache::REACHABLE;
            // a solicited NA is a reachability confirmation in every state, so ReachableTime
            // runs from now (RFC 4861 Section 7.3.3), not only after a NUD probe
            nce->reachabilityExpires = simTime() + ie->getProtocolData<Ipv6InterfaceData>()->_getReachableTime();
            // We have to cancel the NUD self timer message if there is one.

            cMessage *msg = nce->nudTimeoutEvent;
            if (msg != nullptr) {
                EV_INFO << "NUD in progress. Cancelling NUD Timer\n";
                bubble("Reachability Confirmed via NUD.");
                cancelAndDelete(msg);
                nce->nudTimeoutEvent = nullptr;
            }
            if (!nce->pendingPackets.empty())
                sendQueuedPacketsToIpv6Module(nce);
        }
        else {
            // If the Solicited flag is zero
            EV_INFO << "Solicited Flag is FALSE.\n";
            // and the link layer address was updated with a different address

            if (!(naMacAddr.equals(nce->macAddress))) {
                EV_INFO << "NA's MAC is different from NCE's.Set NCE state to STALE\n";
                // the state MUST be set to STALE.
                nce->reachabilityState = Ipv6NeighbourCache::STALE;
            }
            else
                // Otherwise, the entry's state remains unchanged.
                EV_INFO << "NA's MAC is the same as NCE's. State remains unchanged.\n";
        }
        // (Next paragraph with explanation is omitted.-WEI)

        /*- The IsRouter flag in the cache entry MUST be set based on the
           Router flag in the received advertisement.*/
        EV_INFO << "Updating NCE's router flag to " << naRouterFlag << endl;
        nce->isRouter = naRouterFlag;

        /*In those cases where the IsRouter flag changes from TRUE to FALSE as a
           result of this update, the node MUST remove that router from the Default
           Router List and update the Destination Cache entries for all destinations
           using that neighbor as a router as specified in Section 7.3.3. This is
           needed to detect when a node that is used as a router stops forwarding
           packets due to being configured as a host.*/
        if (nce->isDefaultRouter() && !nce->isRouter) {
            neighbourCache.getDefaultRouterList().remove(*nce);
            rt6->purgeDestCacheEntriesToNeighbour(nce->nceKey->address, nce->nceKey->interfaceID);
        }
    }
}

void Ipv6NeighbourDiscovery::createAndSendRedirectPacket(NetworkInterface *ie)
{
    // Redirect sending is triggered from Ipv6::routePacket() via sendRedirect().
    // This legacy stub is kept for API compatibility.
}

void Ipv6NeighbourDiscovery::sendRedirect(Packet *redirectedPacket, const Ipv6Address& targetAddr,
        const Ipv6Address& destAddr, NetworkInterface *ie)
{
    Enter_Method("sendRedirect");

    // RFC 4861 Section 8.2: build and send a Redirect message
    auto ipv6Header = redirectedPacket->peekAtFront<Ipv6Header>();
    Ipv6Address pktSrcAddr = ipv6Header->getSrcAddress();
    Ipv6Address srcAddr = ie->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();

    EV_INFO << "Sending ICMPv6 Redirect to " << pktSrcAddr << ": use " << targetAddr
            << " as next hop for " << destAddr << "\n";

    Packet *packet = new Packet("Redirect");
    const auto& redirect = makeShared<Ipv6Redirect>();
    redirect->setTargetAddress(targetAddr);
    redirect->setDestinationAddress(destAddr);
    redirect->setChunkLength(B(40)); // fixed part of Redirect message

    // Target Link-Layer Address option: the link-layer address of the target, if known
    Neighbour *targetEntry = neighbourCache.lookup(targetAddr, ie->getInterfaceId());
    if (targetEntry != nullptr && !targetEntry->macAddress.isUnspecified()) {
        auto tlla = new Ipv6NdTargetLinkLayerAddress();
        tlla->setLinkLayerAddress(targetEntry->macAddress);
        redirect->getOptionsForUpdate().appendOption(tlla);
        redirect->addChunkLength(IPv6ND_LINK_LAYER_ADDRESS_OPTION_LENGTH);
    }

    // Redirected Header option: as much of the invoking packet as fits into a Redirect of at
    // most 1280 octets, the minimum MTU of IPv6 (RFC 4861 sections 4.6.3 and 8.2)
    B maxDataLength = B(IPv6_MIN_MTU) - IPv6_HEADER_BYTES - redirect->getChunkLength() - IPv6ND_REDIRECTED_HEADER_OPTION_LENGTH;
    B dataLength = std::min(B(redirectedPacket->getDataLength()), maxDataLength);
    try {
        std::vector<uint8_t> data = redirectedPacket->peekDataAt<BytesChunk>(b(0), dataLength)->getBytes();
        auto redirectedHeader = new Ipv6NdRedirectedHeader();
        redirectedHeader->setRedirectedDataArraySize(data.size());
        for (size_t i = 0; i < data.size(); i++)
            redirectedHeader->setRedirectedData(i, data[i]);
        size_t paddingLength = (8 - data.size() % 8) % 8;
        redirectedHeader->setPaddingBytesArraySize(paddingLength);
        for (size_t i = 0; i < paddingLength; i++)
            redirectedHeader->setPaddingBytes(i, 0);
        redirectedHeader->setOptionLength(1 + (data.size() + paddingLength) / 8);
        redirect->getOptionsForUpdate().appendOption(redirectedHeader);
        redirect->addChunkLength(B(8 * redirectedHeader->getOptionLength()));
    }
    catch (std::exception& e) {
        EV_WARN << "The invoking packet cannot be serialized, the Redirect carries no Redirected Header option: " << e.what() << "\n";
    }

    Icmpv6::insertChecksum(checksumMode, redirect, packet);
    packet->insertAtFront(redirect);

    sendPacketToIpv6Module(packet, pktSrcAddr, srcAddr, ie->getInterfaceId());
}

void Ipv6NeighbourDiscovery::processRedirectPacket(Packet *packet, const Ipv6Redirect *redirect)
{
    // RFC 4861 Section 8.3: process a received Redirect
    Ipv6Address srcAddr = packet->getTag<L3AddressInd>()->getSrcAddress().toIpv6();
    Ipv6Address targetAddr = redirect->getTargetAddress();
    Ipv6Address destAddr = redirect->getDestinationAddress();
    int interfaceId = packet->getTag<InterfaceInd>()->getInterfaceId();

    EV_INFO << "Received ICMPv6 Redirect from " << srcAddr << ": target=" << targetAddr
            << " destination=" << destAddr << "\n";

    // Validation: source must be link-local (routers use link-local for ND messages)
    if (!srcAddr.isLinkLocal()) {
        EV_WARN << "Redirect source address is not link-local, discarding\n";
        delete packet;
        return;
    }

    // Validation: hop limit must be 255 (checked by processNDMessage already)

    // Validation: ICMP length must be >= 40 (ensured by parser)

    // Validation: target must be link-local or equal to destination
    if (!targetAddr.isLinkLocal() && targetAddr != destAddr) {
        EV_WARN << "Redirect target is neither link-local nor equal to destination, discarding\n";
        delete packet;
        return;
    }

    // Validation: destination must not be multicast
    if (destAddr.isMulticast()) {
        EV_WARN << "Redirect destination is multicast, discarding\n";
        delete packet;
        return;
    }

    // Validation: source must be the current first-hop router for the destination.
    // Check destination cache first, then fall back to routing table.
    int lookupIfId = -1;
    Ipv6Address currentNextHop = rt6->lookupDestCache(destAddr, lookupIfId);
    if (lookupIfId == -1) {
        // No destination cache entry: check routing table
        const Ipv6Route *route = rt6->doLongestPrefixMatch(destAddr);
        if (route)
            currentNextHop = route->getNextHop();
    }
    if (currentNextHop != srcAddr) {
        EV_WARN << "Redirect source " << srcAddr << " is not the current next-hop ("
                << currentNextHop << ") for " << destAddr << ", discarding\n";
        delete packet;
        return;
    }

    // Update Destination Cache: set next-hop for destination to the target
    EV_INFO << "Updating destination cache: " << destAddr << " -> next hop " << targetAddr
            << " on interface " << interfaceId << "\n";
    rt6->updateDestCache(destAddr, targetAddr, interfaceId, SIMTIME_ZERO);
    delete packet;
}

void Ipv6NeighbourDiscovery::processRaPrefixInfoForAddrAutoConf(const Ipv6NdPrefixInformation& prefixInfo, NetworkInterface *ie, bool hFlag)
{
    EV_INFO << "Processing Prefix Info for address auto-configuration.\n";
    Ipv6Address prefix = prefixInfo.getPrefix();
    uint prefixLength = prefixInfo.getPrefixLength();
    simtime_t preferredLifetime = prefixInfo.getPreferredLifetime();
    simtime_t validLifetime = prefixInfo.getValidLifetime();

    // RFC 2461: Section 5.5.3
    // First condition tested, the autonomous flag is already set

    // b) If the prefix is the link-local prefix, silently ignore the Prefix
    // Information option.
    if (prefixInfo.getPrefix().isLinkLocal() == true) {
        EV_INFO << "Prefix is link-local, ignore Prefix Information Option\n";
        return;
    }

    // c) If the preferred lifetime is greater than the valid lifetime, silently
    // ignore the Prefix Information option. A node MAY wish to log a system
    // management error in this case.
    if (preferredLifetime > validLifetime) {
        EV_INFO << "Preferred lifetime is greater than valid lifetime, ignore Prefix Information\n";
        return;
    }

    // changed structure of code below, 12.9.07 - CB
    bool isPrefixAssignedToInterface = false;
    bool returnedHome = false; // 4.9.07 - CB

    for (int i = 0; i < ie->getProtocolData<Ipv6InterfaceData>()->getNumAddresses(); i++) {
        if (ie->getProtocolData<Ipv6InterfaceData>()->getAddress(i).getScope() == Ipv6Address::LINK)
            // skip the link local address - it's not relevant for movement detection
            continue;

        /*RFC 3775, 11.5.4
           A mobile node detects that it has returned to its home link through
           the movement detection algorithm in use (Section 11.5.1), when the
           mobile node detects that its home subnet prefix is again on-link.
         */
        if (ie->getProtocolData<Ipv6InterfaceData>()->getAddress(i).matches(prefix, prefixLength) == true) {
            // A MN can have the following address combinations:
            // * only a link-local address -> at home
            // * link-local plus a HoA -> at home
            // * link-local, HoA plus CoA -> at foreign network
            // The prefix of the home network can only match the HoA
            // address, and if it does (=we received a RA from the HA),
            // and we have a CoA as well (three addresses) then we have
            // returned home
            // TODO the MN can have several global scope addresses configured from
            // different prefixes advertised via a RA -> not supported with this code
            if (rt6->isMobileNode() && ie->getProtocolData<Ipv6InterfaceData>()->getAddressType(i) == Ipv6InterfaceData::HoA && ie->getProtocolData<Ipv6InterfaceData>()->getNumAddresses() > 2)
                returnedHome = true;
            else {
                isPrefixAssignedToInterface = true;
                EV_INFO << "The received Prefix is already assigned to the interface" << endl; // Zarrar Yousaf 19.07.07
                break;
            }
        }
    }
    /*d) If the prefix advertised does not match the prefix of an address already
         in the list, and the Valid Lifetime is not 0, form an address (and add
         it to the list) by combining the advertised prefix with the link's
         interface identifier as follows:
     */
    if ((isPrefixAssignedToInterface == false) && (validLifetime != 0)) {
        EV_INFO << "Prefix not assigned to interface. Possible new router detected. Auto-configuring new address.\n";
        Ipv6Address linkLocalAddress = ie->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();
        if (linkLocalAddress.isUnspecified()) {
            EV_ERROR << "No link-local address on interface (DAD may have failed) -- cannot autoconfigure global address\n";
            return;
        }
        Ipv6Address newAddr = Ipv6Address(linkLocalAddress).setPrefix(prefix, prefixLength);
        Ipv6Address CoA;
        EV_INFO << "Assigning new address to: " << ie->getInterfaceName() << endl;

        // we are for sure either in the home network or in a new foreign network
        // -> remove CoA; moved code from above to processDADTimeout()

        // 27.9.07 - CB
        if (returnedHome) {
            // we have to remove the CoA before we create a new one
            EV_INFO << "Node returning home - removing CoA...\n";
            CoA = ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->removeAddress(Ipv6InterfaceData::CoA);
            cancelDad(CoA, ie);

            // nothing to do more wrt managing addresses, as we are at home and a HoA is
            // already existing at the interface

            // initiate the returning home procedure
            ASSERT(!CoA.isUnspecified());
#ifdef INET_WITH_MIPV6
            mipv6->returningHome(CoA, ie);
#endif
        }
        else { // non-mobile nodes will never have returnedHome == true, so they will always assign a new address
            CoA = ie->getProtocolData<Ipv6InterfaceData>()->getGlobalAddress(Ipv6InterfaceData::CoA);

            // form new address and initiate DAD, as we are in a foreign network

            if (ie->getProtocolData<Ipv6InterfaceData>()->getNumAddresses() == 1) {
                // we only have a link-local and no unicast address of scope > link-local
                // RFC 4862 Section 5.5.3 step (e): assign the global address as tentative
                // and perform DAD before using it
                bool isLinkLocalTentative = ie->getProtocolData<Ipv6InterfaceData>()->isTentativeAddress(linkLocalAddress);
                ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->assignAddress(newAddr, true,
                        simTime() + validLifetime, simTime() + preferredLifetime, hFlag);

                if (!isLinkLocalTentative) {
                    // link-local DAD already completed, start DAD for the global address now
                    initiateDad(newAddr, ie);
                }
                // else: link-local DAD still running; makeTentativeAddressPermanent()
                // will initiate DAD for this global address after link-local DAD completes
            }
            else {
                // set tentative flag for all addresses on this interface
                for (int j = 0; j < ie->getProtocolData<Ipv6InterfaceData>()->getNumAddresses(); j++) {
                    // TODO improve this code so that only addresses are set to tentative which are
                    // formed based on the link-local address from above
                    ie->getProtocolDataForUpdate<Ipv6InterfaceData>()->tentativelyAssign(j);
                    EV_INFO << "Setting address " << ie->getProtocolData<Ipv6InterfaceData>()->getAddress(j) << " to tentative.\n";
                }

                initiateDad(ie->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress(), ie);

                // set MIPv6Init structure that will later on be used for initiating MIPv6 protocol after DAD was performed
                dadGlobalList[ie->getInterfaceId()].hFlag = hFlag;
                dadGlobalList[ie->getInterfaceId()].validLifetime = validLifetime;
                dadGlobalList[ie->getInterfaceId()].preferredLifetime = preferredLifetime;
                dadGlobalList[ie->getInterfaceId()].addr = newAddr;
                dadGlobalList[ie->getInterfaceId()].CoA = CoA;
            }
        }
    }
}

void Ipv6NeighbourDiscovery::routersUnreachabilityDetection(const NetworkInterface *ie)
{
    // remove default routes on this interface
    rt6->deleteDefaultRoutes(ie->getInterfaceId());
    rt6->deletePrefixes(ie->getInterfaceId());

    for (auto it = neighbourCache.begin(); it != neighbourCache.end();) {
        if ((*it).first.interfaceID == ie->getInterfaceId() && it->second.isDefaultRouter()) {
            // update 14.9.07 - CB
            Ipv6Address rtrLnkAddress = (*it).first.address;
            EV_INFO << "Setting router (address=" << rtrLnkAddress << ", ifID="
                    << (*it).first.interfaceID << ") to unreachable" << endl;
            ++it;

            timeoutDefaultRouter(rtrLnkAddress, ie->getInterfaceId());
        }
        else
            ++it;
    }
}

void Ipv6NeighbourDiscovery::invalidateNeigbourCache()
{
    neighbourCache.invalidateAllEntries();
}

// lifecycle management

void Ipv6NeighbourDiscovery::handleStartOperation(LifecycleOperation *operation)
{
    start();
}

void Ipv6NeighbourDiscovery::handleStopOperation(LifecycleOperation *operation)
{
    stop();
}

void Ipv6NeighbourDiscovery::handleCrashOperation(LifecycleOperation *operation)
{
    stop();
}

void Ipv6NeighbourDiscovery::start()
{
    // This simulates random node bootup time. Link local address assignment
    // takes place during this time, and the advertising interfaces start
    // their RA timers at its end (see assignLinkLocalAddress()).
    assignLinkLocalAddrTimer = new cMessage("assignLinkLocalAddr", MK_ASSIGN_LINKLOCAL_ADDRESS);

    // Routers boot up faster than hosts (routerBootupTime/hostBootupTime NED
    // parameters) so that RAs are available by the time hosts solicit.
    simtime_t bootupTime = rt6->isRouter() ? par("routerBootupTime") : par("hostBootupTime");
    scheduleAfter(bootupTime, assignLinkLocalAddrTimer);
}

void Ipv6NeighbourDiscovery::stop()
{
    // cancel and delete the link-local address assignment timer
    cancelAndDelete(assignLinkLocalAddrTimer);
    assignLinkLocalAddrTimer = nullptr;
    cancelAndDelete(addressExpiryTimer);
    addressExpiryTimer = nullptr;

    // cancel and delete all RA timers
    for (auto *msg : raTimerList)
        cancelAndDelete(msg);
    raTimerList.clear();

    // cancel and delete all DAD entries
    for (auto *entry : dadList) {
        cancelAndDelete(entry->timeoutMsg);
        delete entry;
    }
    dadList.clear();

    // cancel and delete all address probe entries
    for (auto *entry : addressProbeList) {
        cancelAndDelete(entry->timeoutMsg);
        delete entry;
    }
    addressProbeList.clear();

    // cancel and delete all RD entries
    for (auto *entry : rdList) {
        cancelAndDelete(entry->timeoutMsg);
        delete entry;
    }
    rdList.clear();

    // cancel and delete all advertising interface entries
    for (auto *entry : advIfList) {
        cancelAndDelete(entry->raTimeoutMsg);
        delete entry;
    }
    advIfList.clear();

    // clear DAD global list
    dadGlobalList.clear();

    // clear pending queue
    while (!pendingQueue.isEmpty())
        delete pendingQueue.pop();

    // clear neighbour cache
    neighbourCache.clear();
}
} // namespace inet

