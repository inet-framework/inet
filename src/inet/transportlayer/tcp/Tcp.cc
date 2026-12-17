//
// Copyright (C) 2004 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/common/IProtocolRegistrationListener.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/checksum/Checksum.h"
#include "inet/common/lifecycle/LifecycleOperation.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/common/lifecycle/NodeStatus.h"
#include "inet/common/packet/Message.h"
#include "inet/common/socket/SocketTag_m.h"
#include "inet/networklayer/common/EcnTag_m.h"
#include "inet/networklayer/common/IpProtocolId_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"

#include "inet/networklayer/common/Icmpv4ErrorTag_m.h"
#include "inet/networklayer/common/Icmpv6ErrorTag_m.h"
#include "inet/transportlayer/common/TransportPseudoHeader_m.h"
#include "inet/transportlayer/contract/tcp/TcpCommand_m.h"
#include "inet/transportlayer/tcp/Tcp.h"
#include "inet/transportlayer/tcp/TcpConnection.h"
#include "inet/transportlayer/tcp/TcpReceiveQueue.h"
#include "inet/transportlayer/tcp/TcpSendQueue.h"
#include "inet/transportlayer/tcp_common/TcpHeader.h"

namespace inet {
namespace tcp {

Define_Module(Tcp);

simsignal_t Tcp::tcpConnectionAddedSignal = registerSignal("tcpConnectionAdded");
simsignal_t Tcp::tcpConnectionRemovedSignal = registerSignal("tcpConnectionRemoved");

Tcp::~Tcp()
{
    cancelAndDelete(stopCheckTimer);
}

void Tcp::initialize(int stage)
{
    OperationalBase::initialize(stage);

    if (stage == INITSTAGE_LOCAL) {
        const char *checksumModeString = par("checksumMode");
        checksumMode = parseChecksumMode(checksumModeString, false);

        lastEphemeralPort = EPHEMERAL_PORTRANGE_START;

        msl = par("msl");
        alignOptions = par("alignOptions");
        accEcnBareTimeWaitAck = par("accEcnBareTimeWaitAck");
        accEcnOptionLinux = !strcmp(par("accEcnOptionPolicy").stringValue(), "linux");
        accEcnChangeAckLinux = !strcmp(par("accEcnChangeTriggeredAck").stringValue(), "linux");
        sendMssOption = par("sendMssOption");
        ecnMarkAll = par("ecnMarkAll");
        fastOpenCookieCacheSize = par("fastopenCookieCacheSize");
        stopCheckTimer = new cMessage("stopCheck");
        if (fastOpenCookieCacheSize < 1)
            throw cRuntimeError("fastopenCookieCacheSize must be 1 or more, but it is %d", fastOpenCookieCacheSize);

        WATCH(checksumMode);
        WATCH(lastEphemeralPort);
        WATCH(usedEphemeralPorts);
        WATCH(tcpConnMap);
        WATCH(tcpAppConnMap);
        WATCH_EXPR("tcpStatus", getTcpStatusString());
        WATCH(numSegmentsSent);
        WATCH(numSegmentsRcvd);
    }
    else if (stage == INITSTAGE_TRANSPORT_LAYER) {
        registerService(Protocol::tcp, gate("appIn"), gate("appOut"));
        registerProtocol(Protocol::tcp, gate("ipOut"), gate("ipIn"));
        if (checksumMode == CHECKSUM_COMPUTED) {
            cModuleType *moduleType = cModuleType::get("inet.transportlayer.tcp_common.TcpChecksumInsertionHook");
            auto checksumInsertion = check_and_cast<TcpChecksumInsertionHook *>(moduleType->create("checksumInsertion", this));
            checksumInsertion->finalizeParameters();
            checksumInsertion->callInitialize();

#ifdef INET_WITH_IPv4
            auto ipv4 = dynamic_cast<INetfilter *>(findModuleByPath("^.ipv4.ip"));
            if (ipv4 != nullptr)
                ipv4->registerHook(0, checksumInsertion);
#endif
#ifdef INET_WITH_IPv6
            auto ipv6 = dynamic_cast<INetfilter *>(findModuleByPath("^.ipv6.ipv6"));
            if (ipv6 != nullptr)
                ipv6->registerHook(0, checksumInsertion);
#endif
        }
    }
}

void Tcp::finish()
{
    EV_INFO << getFullPath() << ": finishing with " << tcpConnMap.size() << " connections open.\n";
}

void Tcp::handleSelfMessage(cMessage *msg)
{
    if (msg != stopCheckTimer)
        throw cRuntimeError("model error: should schedule timers on connection");
    if (!hasConnectionsWaitingForStop())
        finishStop();
}

void Tcp::handleUpperCommand(cMessage *msg)
{
    // during the stop the applications are down already: a command that one of them sent before
    // it went down arrives after the stage of TCP has closed its connections, so it is ignored
    if (operationalState == STOPPING_OPERATION) {
        EV_DETAIL << "Stopping: ignoring the command " << msg->getName() << " of an application\n";
        delete msg;
        return;
    }
    int socketId = check_and_cast<ITaggedObject *>(msg)->getTags().getTag<SocketReq>()->getSocketId();
    TcpConnection *conn = findConnForApp(socketId);

    if (!conn) {
        conn = createConnection(socketId);

        // add into appConnMap here; it'll be added to connMap during processing
        // the OPEN command in TcpConnection's processAppCommand().
        tcpAppConnMap[socketId] = conn;

        EV_INFO << "Tcp connection created for " << msg << "\n";
    }

    // TODO replace bool return convention with void + conn->getFsmState() == TCP_S_CLOSED check
    // (applies to processAppCommand, processTCPSegment, processIcmpv4Error, processIcmpv6Error)
    if (!conn->processAppCommand(msg))
        removeConnection(conn);
}

void Tcp::sendToIp(Packet *segment)
{
    Enter_Method("sendToIp");
    take(segment);
    numSegmentsSent++;
    emit(packetSentToLowerSignal, segment);
    send(segment, "ipOut");
}

void Tcp::sendToApp(cMessage *msg)
{
    Enter_Method("sendToApp");
    take(msg);
    // during the stop the applications are down already, and a message to them would stop the run
    if (operationalState == STOPPING_OPERATION) {
        EV_DETAIL << "Stopping: the application is down, dropping " << msg->getName() << "\n";
        delete msg;
        return;
    }
    send(msg, "appOut");
}

void Tcp::handleUpperPacket(Packet *packet)
{
    handleUpperCommand(packet);
}

TcpConnection *Tcp::findConnForApp(int socketId)
{
    auto i = tcpAppConnMap.find(socketId);
    return i == tcpAppConnMap.end() ? nullptr : i->second;
}

void Tcp::handleMessageWhenDown(cMessage *msg)
{
    // A stopped Tcp takes no part: in the extra time of a stop the network layer is still up and
    // gives it the segments and ICMP errors that arrive, and they get no answer.
    if (isLowerMessage(msg)) {
        EV_WARN << "Tcp is down, dropping " << msg->getName() << "\n";
        if (auto packet = dynamic_cast<Packet *>(msg)) {
            PacketDropDetails details;
            details.setReason(OTHER_PACKET_DROP);
            emit(packetDroppedSignal, packet, &details);
        }
        delete msg;
    }
    else
        TransportProtocolBase::handleMessageWhenDown(msg);
}

void Tcp::handleLowerPacket(Packet *packet)
{
    auto protocol = packet->getTag<PacketProtocolTag>()->getProtocol();
    if (protocol == &Protocol::tcp) {
        if (!checkChecksum(packet)) {
            EV_WARN << "Tcp segment has wrong checksum, dropped\n";
            PacketDropDetails details;
            details.setReason(INCORRECTLY_RECEIVED);
            emit(packetDroppedSignal, packet, &details);
            delete packet;
            return;
        }

        numSegmentsRcvd++;
        // must be a TcpHeader
        auto tcpHeader = packet->peekAtFront<TcpHeader>();

        // get src/dest addresses
        L3Address srcAddr, destAddr;
        srcAddr = packet->getTag<L3AddressInd>()->getSrcAddress();
        destAddr = packet->getTag<L3AddressInd>()->getDestAddress();
        int ecn = 0;
        if (auto ecnTag = packet->findTag<EcnInd>())
            ecn = ecnTag->getExplicitCongestionNotification();
        ASSERT(ecn != -1);

        // process segment
        TcpConnection *conn = findConnForSegment(tcpHeader, srcAddr, destAddr);
        if (conn) {
            TcpStateVariables *state = conn->getStateForUpdate();
            if (state && state->ect) {
                // This may be true only in receiver side. According to RFC 3168, page 20:
                // pure acknowledgement packets (e.g., packets that do not contain
                // any accompanying data) MUST be sent with the not-ECT codepoint.
                state->gotCeIndication = (ecn == 3);
            }

            bool ret = conn->processTCPSegment(packet, tcpHeader, srcAddr, destAddr);
            if (!ret)
                removeConnection(conn);
        }
        else {
            segmentArrivalWhileClosed(packet, tcpHeader, srcAddr, destAddr);
        }
    }
    else
        throw cRuntimeError("Unknown protocol: '%s'", (protocol != nullptr ? protocol->getName() : "<nullptr>"));
}

void Tcp::handleLowerCommand(cMessage *msg)
{
    if (auto indication = dynamic_cast<Indication *>(msg)) {
        if (indication->findTag<Icmpv4ErrorInd>())
            processIcmpv4Error(indication);
        else if (indication->findTag<Icmpv6ErrorInd>())
            processIcmpv6Error(indication);
        else
            throw cRuntimeError("Unknown Indication arrived from network layer: %s", indication->getName());
    }
    else
        LayeredProtocolBase::handleLowerCommand(msg);
}

TcpConnection *Tcp::createConnection(int socketId)
{
    auto moduleType = cModuleType::get("inet.transportlayer.tcp.TcpConnection");
    char submoduleName[24];
    snprintf(submoduleName, sizeof(submoduleName), "conn-%d", socketId);
    auto module = check_and_cast<TcpConnection *>(moduleType->createScheduleInit(submoduleName, this));
    module->initConnection(this, socketId);
    return module;
}

void Tcp::removeConnection(TcpConnection *conn)
{
    EV_INFO << "Deleting Tcp connection\n";

    tcpAppConnMap.erase(conn->socketId);

    SockPair key2;
    key2.localAddr = conn->localAddr;
    key2.remoteAddr = conn->remoteAddr;
    key2.localPort = conn->localPort;
    key2.remotePort = conn->remotePort;
    tcpConnMap.erase(key2);

    // IMPORTANT: usedEphemeralPorts.erase(conn->localPort) is NOT GOOD because it
    // deletes ALL occurrences of the port from the multiset.
    auto it = usedEphemeralPorts.find(conn->localPort);

    if (it != usedEphemeralPorts.end())
        usedEphemeralPorts.erase(it);

    emit(tcpConnectionRemovedSignal, conn);
    conn->deleteModule();
}

TcpConnection *Tcp::findConnForSegment(const Ptr<const TcpHeader>& tcpHeader, L3Address srcAddr, L3Address destAddr)
{
    SockPair key;
    key.localAddr = destAddr;
    key.remoteAddr = srcAddr;
    key.localPort = tcpHeader->getDestPort();
    key.remotePort = tcpHeader->getSrcPort();
    return findConnForSockPair(key);
}

TcpConnection *Tcp::findConnForSockPair(const SockPair& keyPar)
{
    SockPair key = keyPar;

    // try with fully qualified SockPair
    auto i = tcpConnMap.find(key);
    if (i != tcpConnMap.end())
        return i->second;

    // try with localAddr missing (only localPort specified in passive/active open)
    key.localAddr = L3Address();
    i = tcpConnMap.find(key);

    if (i != tcpConnMap.end())
        return i->second;

    // try fully qualified local socket + blank remote socket (for incoming SYN)
    key = keyPar;
    key.remoteAddr = L3Address();
    key.remotePort = -1;
    i = tcpConnMap.find(key);

    if (i != tcpConnMap.end())
        return i->second;

    // try with blank remote socket, and localAddr missing (for incoming SYN)
    key.localAddr = L3Address();
    i = tcpConnMap.find(key);

    if (i != tcpConnMap.end())
        return i->second;

    // given up
    return nullptr;
}

void Tcp::processIcmpv4Error(Indication *indication)
{
    auto& errorInd = indication->getTagForUpdate<Icmpv4ErrorInd>();
    Packet *originalPacket = errorInd->getOriginalPacketForUpdate();

    // The originalPacket contains the quoted IP packet that triggered the ICMP
    // error. IP headers have already been popped; it now starts with the TCP header.
    // The L3AddressInd on the originalPacket reflects the original (outgoing) packet:
    //   srcAddress = our local address, destAddress = remote address.
    auto l3Ind = originalPacket->getTag<L3AddressInd>();
    L3Address localAddr = l3Ind->getSrcAddress();
    L3Address remoteAddr = l3Ind->getDestAddress();

    const auto& tcpHeader = originalPacket->peekAtFront<TcpHeader>(b(-1), Chunk::PF_ALLOW_INCOMPLETE);
    int localPort = tcpHeader->getSrcPort();
    int remotePort = tcpHeader->getDestPort();

    EV_WARN << "ICMPv4 error received: type=" << errorInd->getType()
            << " code=" << errorInd->getCode()
            << " about packet " << localAddr << ":" << localPort << " > "
            << remoteAddr << ":" << remotePort << "\n";

    SockPair key;
    key.localAddr = localAddr;
    key.remoteAddr = remoteAddr;
    key.localPort = localPort;
    key.remotePort = remotePort;

    TcpConnection *conn = findConnForSockPair(key);
    if (conn) {
        if (!conn->processIcmpv4Error(indication))
            removeConnection(conn);
    }
    else {
        EV_WARN << "No matching connection, ignoring ICMPv4 error\n";
        delete indication;
    }
}

void Tcp::processIcmpv6Error(Indication *indication)
{
    auto& errorInd = indication->getTagForUpdate<Icmpv6ErrorInd>();
    Packet *originalPacket = errorInd->getOriginalPacketForUpdate();

    auto l3Ind = originalPacket->getTag<L3AddressInd>();
    L3Address localAddr = l3Ind->getSrcAddress();
    L3Address remoteAddr = l3Ind->getDestAddress();

    const auto& tcpHeader = originalPacket->peekAtFront<TcpHeader>(b(-1), Chunk::PF_ALLOW_INCOMPLETE);
    int localPort = tcpHeader->getSrcPort();
    int remotePort = tcpHeader->getDestPort();

    EV_WARN << "ICMPv6 error received: type=" << errorInd->getType()
            << " code=" << errorInd->getCode()
            << " about packet " << localAddr << ":" << localPort << " > "
            << remoteAddr << ":" << remotePort << "\n";

    SockPair key;
    key.localAddr = localAddr;
    key.remoteAddr = remoteAddr;
    key.localPort = localPort;
    key.remotePort = remotePort;

    TcpConnection *conn = findConnForSockPair(key);
    if (conn) {
        if (!conn->processIcmpv6Error(indication))
            removeConnection(conn);
    }
    else {
        EV_WARN << "No matching connection, ignoring ICMPv6 error\n";
        delete indication;
    }
}

void Tcp::segmentArrivalWhileClosed(Packet *tcpSegment, const Ptr<const TcpHeader>& tcpHeader, L3Address srcAddr, L3Address destAddr)
{
    auto moduleType = cModuleType::get("inet.transportlayer.tcp.TcpConnection");
    const char *submoduleName = "conn-temp";
    auto module = check_and_cast<TcpConnection *>(moduleType->createScheduleInit(submoduleName, this));
    module->initConnection(this, -1);
    module->segmentArrivalWhileClosed(tcpSegment, tcpHeader, srcAddr, destAddr);
    module->deleteModule();
    delete tcpSegment;
}

ushort Tcp::getEphemeralPort()
{
    // start at the last allocated port number + 1, and search for an unused one
    ushort searchUntil = lastEphemeralPort++;
    if (lastEphemeralPort == EPHEMERAL_PORTRANGE_END) // wrap
        lastEphemeralPort = EPHEMERAL_PORTRANGE_START;

    while (usedEphemeralPorts.find(lastEphemeralPort) != usedEphemeralPorts.end()) {
        if (lastEphemeralPort == searchUntil) // got back to starting point?
            throw cRuntimeError("Ephemeral port range %d..%d exhausted, all ports occupied", EPHEMERAL_PORTRANGE_START, EPHEMERAL_PORTRANGE_END);

        lastEphemeralPort++;

        if (lastEphemeralPort == EPHEMERAL_PORTRANGE_END) // wrap
            lastEphemeralPort = EPHEMERAL_PORTRANGE_START;
    }

    // found a free one, return it
    return lastEphemeralPort;
}

void Tcp::addForkedConnection(TcpConnection *conn, TcpConnection *newConn, L3Address localAddr, L3Address remoteAddr, int localPort, int remotePort)
{
    // update conn's socket pair, and register newConn
    addSockPair(newConn, localAddr, remoteAddr, localPort, remotePort);

    // newConn will live on with the new socketId
    tcpAppConnMap[newConn->socketId] = newConn;
}

// SipHash-2-4 (Aumasson and Bernstein, "SipHash: a fast short-input PRF"): two
// compression rounds for each 8-byte word, four finalization rounds, words in
// little-endian order, and the length of the input in the top byte of the last word
static uint64_t sipHash24(const uint8_t key[16], const uint8_t *data, size_t length)
{
    auto le64 = [] (const uint8_t *p) {
        uint64_t v = 0;
        for (int i = 7; i >= 0; i--)
            v = (v << 8) | p[i];
        return v;
    };
    auto rotl = [] (uint64_t x, int b) { return (x << b) | (x >> (64 - b)); };
    uint64_t k0 = le64(key), k1 = le64(key + 8);
    uint64_t v0 = 0x736f6d6570736575ULL ^ k0;
    uint64_t v1 = 0x646f72616e646f6dULL ^ k1;
    uint64_t v2 = 0x6c7967656e657261ULL ^ k0;
    uint64_t v3 = 0x7465646279746573ULL ^ k1;
    auto round = [&] () {
        v0 += v1; v1 = rotl(v1, 13); v1 ^= v0; v0 = rotl(v0, 32);
        v2 += v3; v3 = rotl(v3, 16); v3 ^= v2;
        v0 += v3; v3 = rotl(v3, 21); v3 ^= v0;
        v2 += v1; v1 = rotl(v1, 17); v1 ^= v2; v2 = rotl(v2, 32);
    };
    size_t words = length / 8;
    for (size_t w = 0; w < words; w++) {
        uint64_t m = le64(data + w * 8);
        v3 ^= m; round(); round(); v0 ^= m;
    }
    uint8_t last[8] = {};
    for (size_t i = words * 8; i < length; i++)
        last[i % 8] = data[i];
    last[7] = (uint8_t)(length & 0xff);
    uint64_t m = le64(last);
    v3 ^= m; round(); round(); v0 ^= m;
    v2 ^= 0xff;
    round(); round(); round(); round();
    return v0 ^ v1 ^ v2 ^ v3;
}

static void appendAddressBytes(std::vector<uint8_t>& bytes, const L3Address& address)
{
    if (address.getType() == L3Address::IPv4) {
        uint32_t a = address.toIpv4().getInt();
        for (int b = 3; b >= 0; b--)
            bytes.push_back((uint8_t)(a >> (8 * b))); // network byte order
    }
    else if (address.getType() == L3Address::IPv6) {
        Ipv6Address ipv6Address = address.toIpv6();
        const uint32_t *words = ipv6Address.words();
        for (int w = 0; w < 4; w++)
            for (int b = 3; b >= 0; b--)
                bytes.push_back((uint8_t)(words[w] >> (8 * b)));
    }
    else {
        for (char c : address.str())
            bytes.push_back((uint8_t)c);
    }
}

std::vector<uint8_t> Tcp::generateFastOpenCookie(const L3Address& localAddr, const L3Address& remoteAddr, int cookieBytes)
{
    // the key: from fastopenKey, in the format of Linux net.ipv4.tcp_fastopen_key
    // (four 32-bit words in hexadecimal, each in little-endian byte order), or
    // else from the RNG
    uint8_t key[16];
    const char *keyString = par("fastopenKey");
    if (*keyString != '\0') {
        unsigned int words[4];
        if (sscanf(keyString, "%8x-%8x-%8x-%8x", &words[0], &words[1], &words[2], &words[3]) != 4)
            throw cRuntimeError("fastopenKey must have the format xxxxxxxx-xxxxxxxx-xxxxxxxx-xxxxxxxx, but it is '%s'", keyString);
        for (int i = 0; i < 4; i++)
            for (int b = 0; b < 4; b++)
                key[i * 4 + b] = (uint8_t)(words[i] >> (8 * b));
    }
    else {
        if (!fastOpenKeySet) {
            for (int i = 0; i < 4; i++) {
                uint32_t r = getRNG(0)->intRand();
                for (int b = 0; b < 4; b++)
                    fastOpenKey[i * 4 + b] = (uint8_t)(r >> (8 * b));
            }
            fastOpenKeySet = true;
        }
        memcpy(key, fastOpenKey, sizeof(key));
    }

    // the input is the source address of the SYN (the client) and then its
    // destination address (this server), as Linux makes it; the result is
    // little-endian. A cookie longer than 8 bytes continues with the MAC of the
    // same input and one more byte.
    std::vector<uint8_t> input;
    appendAddressBytes(input, remoteAddr);
    appendAddressBytes(input, localAddr);
    std::vector<uint8_t> cookie;
    for (uint8_t block = 0; (int)cookie.size() < cookieBytes; block++) {
        std::vector<uint8_t> blockInput = input;
        if (block > 0)
            blockInput.push_back(block);
        uint64_t h = sipHash24(key, blockInput.data(), blockInput.size());
        for (int b = 0; b < 8 && (int)cookie.size() < cookieBytes; b++)
            cookie.push_back((uint8_t)(h >> (8 * b)));
    }
    return cookie;
}

bool Tcp::getFastOpenCookie(const L3Address& remoteAddr, std::vector<uint8_t>& cookie) const
{
    auto it = fastOpenCookieCache.find(remoteAddr);
    // an entry can hold only an MSS (see updateFastOpenCachedMss())
    if (it == fastOpenCookieCache.end() || it->second.cookie.empty())
        return false;
    cookie = it->second.cookie;
    return true;
}

void Tcp::setFastOpenCookie(const L3Address& remoteAddr, const std::vector<uint8_t>& cookie, uint32_t peerMss)
{
    if (fastOpenCookieCache.find(remoteAddr) == fastOpenCookieCache.end()
        && (int)fastOpenCookieCache.size() >= fastOpenCookieCacheSize)
    {
        // the cache is full: remove an arbitrary entry (the first of the map), not
        // the least recently used one
        fastOpenCookieCache.erase(fastOpenCookieCache.begin());
    }
    auto& entry = fastOpenCookieCache[remoteAddr];
    entry.cookie = cookie;
    entry.peerMss = peerMss;
}

void Tcp::updateFastOpenCachedMss(const L3Address& remoteAddr, uint32_t peerMss)
{
    if (peerMss == 0)
        return;
    auto it = fastOpenCookieCache.find(remoteAddr);
    if (it != fastOpenCookieCache.end())
        it->second.peerMss = peerMss;
    else
        setFastOpenCookie(remoteAddr, std::vector<uint8_t>(), peerMss); // an entry without a cookie, as Linux tcp_metrics keeps the MSS of each peer
}

uint32_t Tcp::getFastOpenCachedMss(const L3Address& remoteAddr) const
{
    auto it = fastOpenCookieCache.find(remoteAddr);
    return it == fastOpenCookieCache.end() ? 0 : it->second.peerMss;
}

bool Tcp::getFastOpenUseExpOption(const L3Address& remoteAddr) const
{
    auto it = fastOpenCookieCache.find(remoteAddr);
    if (it == fastOpenCookieCache.end())
        return false;
    return it->second.cookie.empty() ? it->second.tryExp == 1 : it->second.exp;
}

void Tcp::setFastOpenCookieExpForm(const L3Address& remoteAddr, bool exp)
{
    auto it = fastOpenCookieCache.find(remoteAddr);
    if (it != fastOpenCookieCache.end())
        it->second.exp = exp;
}

void Tcp::noteFastOpenCookieRequestUnanswered(const L3Address& remoteAddr, bool usedExpOption)
{
    if (fastOpenCookieCache.find(remoteAddr) == fastOpenCookieCache.end())
        setFastOpenCookie(remoteAddr, std::vector<uint8_t>(), 0);
    auto& entry = fastOpenCookieCache[remoteAddr];
    // a cached cookie decides the option; the count never goes back
    // (Linux tcp_fastopen_cache_set())
    if (!entry.cookie.empty())
        return;
    uint8_t tryExp = usedExpOption ? 2 : 1;
    if (tryExp > entry.tryExp)
        entry.tryExp = tryExp;
}

void Tcp::clearFastOpenCookieCache()
{
    EV_INFO << "Fast Open: removing " << fastOpenCookieCache.size() << " cached cookies\n";
    fastOpenCookieCache.clear();
}

int Tcp::getNumPendingFastOpenRequests(const L3Address& localAddr, int localPort) const
{
    int count = 0;
    for (const auto& entry : tcpAppConnMap) {
        const TcpConnection *conn = entry.second;
        if (conn->getState() != nullptr && conn->getState()->fastopenAccelerated && conn->getFsmState() == TCP_S_SYN_RCVD
            && conn->getLocalPort() == localPort && (localAddr.isUnspecified() || conn->getLocalAddress() == localAddr))
            count++;
    }
    return count;
}

bool Tcp::isActiveFastOpenDisabled() const
{
    return simTime() < fastOpenDisabledUntil;
}

void Tcp::recordFastOpenBlackhole()
{
    simtime_t timeout = par("fastopenBlackholeTimeout");
    if (timeout == SIMTIME_ZERO)
        return;
    fastOpenBlackholeCount++;
    fastOpenDisabledUntil = simTime() + timeout * (1 << std::min(fastOpenBlackholeCount - 1, 6));
    EV_INFO << "Fast Open: suspected blackhole " << fastOpenBlackholeCount << ", no Fast Open until t=" << fastOpenDisabledUntil << "\n";
}

void Tcp::resetFastOpenBlackhole()
{
    fastOpenBlackholeCount = 0;
}

void Tcp::addSockPair(TcpConnection *conn, L3Address localAddr, L3Address remoteAddr, int localPort, int remotePort)
{
    // update addresses/ports in TcpConnection
    SockPair key;
    key.localAddr = conn->localAddr = localAddr;
    key.remoteAddr = conn->remoteAddr = remoteAddr;
    key.localPort = conn->localPort = localPort;
    key.remotePort = conn->remotePort = remotePort;

    // make sure connection is unique
    auto it = tcpConnMap.find(key);
    if (it != tcpConnMap.end()) {
        // throw "address already in use" error
        if (remoteAddr.isUnspecified() && remotePort == -1)
            throw cRuntimeError("Address already in use: there is already a connection listening on %s:%d",
                    localAddr.str().c_str(), localPort);
        else
            throw cRuntimeError("Address already in use: there is already a connection %s:%d to %s:%d",
                    localAddr.str().c_str(), localPort, remoteAddr.str().c_str(), remotePort);
    }

    // then insert it into tcpConnMap
    tcpConnMap[key] = conn;

    // mark port as used
    if (localPort >= EPHEMERAL_PORTRANGE_START && localPort < EPHEMERAL_PORTRANGE_END)
        usedEphemeralPorts.insert(localPort);
}

void Tcp::updateSockPair(TcpConnection *conn, L3Address localAddr, L3Address remoteAddr, int localPort, int remotePort)
{
    // find with existing address/port pair...
    SockPair key;
    key.localAddr = conn->localAddr;
    key.remoteAddr = conn->remoteAddr;
    key.localPort = conn->localPort;
    key.remotePort = conn->remotePort;
    auto it = tcpConnMap.find(key);

    ASSERT(it != tcpConnMap.end() && it->second == conn);

    // ...and remove from the old place in tcpConnMap
    tcpConnMap.erase(it);

    // then update addresses/ports, and re-insert it with new key into tcpConnMap
    key.localAddr = conn->localAddr = localAddr;
    key.remoteAddr = conn->remoteAddr = remoteAddr;
    ASSERT(conn->getLocalPort() == localPort);
    key.remotePort = conn->remotePort = remotePort;
    tcpConnMap[key] = conn;

    // localPort doesn't change (see ASSERT above), so there's no need to update usedEphemeralPorts[].
}

TcpSendQueue *Tcp::createSendQueue()
{
    return new TcpSendQueue();
}

TcpReceiveQueue *Tcp::createReceiveQueue()
{
    return new TcpReceiveQueue();
}

void Tcp::handleStartOperation(LifecycleOperation *operation)
{
    // FIXME implementation
}

void Tcp::handleStopOperation(LifecycleOperation *operation)
{
    // The applications are down when this stage starts. Each connection that an application
    // left open gets the CLOSE call of RFC 9293 section 3.10.4, and the stage waits until each
    // connection has its data and its FIN acknowledged, at most stopOperationTimeout; 0s deletes
    // the connections at once, without a segment.
    simtime_t timeout = par("stopOperationTimeout");
    if (timeout > SIMTIME_ZERO) {
        closeConnectionsForStop();
        if (hasConnectionsWaitingForStop()) {
            delayActiveOperationFinish(timeout);
            return;
        }
    }
    finishStop();
}

void Tcp::closeConnectionsForStop()
{
    std::vector<TcpConnection *> connections;
    for (auto& elem : tcpAppConnMap)
        connections.push_back(elem.second);
    for (auto conn : connections) {
        int fsmState = conn->getFsmState();
        if (fsmState == TCP_S_LISTEN || fsmState == TCP_S_SYN_SENT || fsmState == TCP_S_SYN_RCVD
            || fsmState == TCP_S_ESTABLISHED || fsmState == TCP_S_CLOSE_WAIT)
        {
            auto request = new Request("CLOSE", TCP_C_CLOSE);
            request->setControlInfo(new TcpCommand());
            if (!conn->processAppCommand(request))
                removeConnection(conn);
        }
    }
}

bool Tcp::hasConnectionsWaitingForStop() const
{
    // a connection in FIN_WAIT_2 or TIME_WAIT has its FIN acknowledged and needs nothing more
    for (auto& elem : tcpAppConnMap) {
        int fsmState = elem.second->getFsmState();
        if (fsmState == TCP_S_SYN_RCVD || fsmState == TCP_S_ESTABLISHED || fsmState == TCP_S_CLOSE_WAIT
            || fsmState == TCP_S_FIN_WAIT_1 || fsmState == TCP_S_CLOSING || fsmState == TCP_S_LAST_ACK)
            return true;
    }
    return false;
}

void Tcp::connectionStateChanged()
{
    if (operationalState == STOPPING_OPERATION && !stopCheckTimer->isScheduled())
        scheduleAt(simTime(), stopCheckTimer);
}

void Tcp::finishStop()
{
    // the timeout bounds only the wait for the connections; the extra time follows in full
    cancelEvent(activeOperationTimeout);
    reset();
    startActiveOperationExtraTimeOrFinish(par("stopOperationExtraTime"));
}

void Tcp::handleCrashOperation(LifecycleOperation *operation)
{
    reset();
}

void Tcp::reset()
{
    cancelEvent(stopCheckTimer);
    for (auto& elem : tcpAppConnMap)
        elem.second->deleteModule();
    tcpAppConnMap.clear();
    tcpConnMap.clear();
    usedEphemeralPorts.clear();
    lastEphemeralPort = EPHEMERAL_PORTRANGE_START;
}

// packet contains the tcpHeader
bool Tcp::checkChecksum(Packet *tcpSegment)
{
    auto tcpHeader = tcpSegment->peekAtFront<TcpHeader>();

    switch (tcpHeader->getChecksumMode()) {
        case CHECKSUM_COMPUTED: {
            // check checksum:
            auto networkProtocol = tcpSegment->getTag<NetworkProtocolInd>()->getProtocol();
            const std::vector<uint8_t> tcpBytes = tcpSegment->peekDataAsBytes()->getBytes();
            auto pseudoHeader = makeShared<TransportPseudoHeader>();
            L3Address srcAddr = tcpSegment->getTag<L3AddressInd>()->getSrcAddress();
            L3Address destAddr = tcpSegment->getTag<L3AddressInd>()->getDestAddress();
            pseudoHeader->setSrcAddress(srcAddr);
            pseudoHeader->setDestAddress(destAddr);
            ASSERT(networkProtocol);
            pseudoHeader->setNetworkProtocolId(networkProtocol->getId());
            pseudoHeader->setProtocolId(IP_PROT_TCP);
            pseudoHeader->setPacketLength(B(tcpBytes.size()));
            // pseudoHeader length: ipv4: 12 bytes, ipv6: 40 bytes, generic: ???
            if (networkProtocol == &Protocol::ipv4)
                pseudoHeader->setChunkLength(B(12));
            else if (networkProtocol == &Protocol::ipv6)
                pseudoHeader->setChunkLength(B(40));
            else
                throw cRuntimeError("Unknown network protocol: %s", networkProtocol->getName());
            MemoryOutputStream stream;
            Chunk::serialize(stream, pseudoHeader);
            Chunk::serialize(stream, tcpSegment->peekData());
            uint16_t checksum = internetChecksum(stream.getData());
            return checksum == 0;
        }
        case CHECKSUM_DECLARED_CORRECT:
            return true;
        case CHECKSUM_DECLARED_INCORRECT:
            return false;
        default:
            break;
    }
    throw cRuntimeError("unknown checksum mode: %d", tcpHeader->getChecksumMode());
}

std::string Tcp::getTcpStatusString() const
{
    if (getEnvir()->isExpressMode())
        return "";

    int numINIT = 0, numCLOSED = 0, numLISTEN = 0, numSYN_SENT = 0, numSYN_RCVD = 0,
            numESTABLISHED = 0, numCLOSE_WAIT = 0, numLAST_ACK = 0, numFIN_WAIT_1 = 0,
            numFIN_WAIT_2 = 0, numCLOSING = 0, numTIME_WAIT = 0;

    for (auto& elem : tcpAppConnMap) {
        int state = (elem).second->getFsmState();

        switch (state) {
            case TCP_S_INIT:
                numINIT++;
                break;

            case TCP_S_CLOSED:
                numCLOSED++;
                break;

            case TCP_S_LISTEN:
                numLISTEN++;
                break;

            case TCP_S_SYN_SENT:
                numSYN_SENT++;
                break;

            case TCP_S_SYN_RCVD:
                numSYN_RCVD++;
                break;

            case TCP_S_ESTABLISHED:
                numESTABLISHED++;
                break;

            case TCP_S_CLOSE_WAIT:
                numCLOSE_WAIT++;
                break;

            case TCP_S_LAST_ACK:
                numLAST_ACK++;
                break;

            case TCP_S_FIN_WAIT_1:
                numFIN_WAIT_1++;
                break;

            case TCP_S_FIN_WAIT_2:
                numFIN_WAIT_2++;
                break;

            case TCP_S_CLOSING:
                numCLOSING++;
                break;

            case TCP_S_TIME_WAIT:
                numTIME_WAIT++;
                break;
        }
    }

    std::ostringstream buf2;
    if (numINIT > 0)
        buf2 << "init:" << numINIT << " ";
    if (numCLOSED > 0)
        buf2 << "closed:" << numCLOSED << " ";
    if (numLISTEN > 0)
        buf2 << "listen:" << numLISTEN << " ";
    if (numSYN_SENT > 0)
        buf2 << "syn_sent:" << numSYN_SENT << " ";
    if (numSYN_RCVD > 0)
        buf2 << "syn_rcvd:" << numSYN_RCVD << " ";
    if (numESTABLISHED > 0)
        buf2 << "estab:" << numESTABLISHED << " ";
    if (numCLOSE_WAIT > 0)
        buf2 << "close_wait:" << numCLOSE_WAIT << " ";
    if (numLAST_ACK > 0)
        buf2 << "last_ack:" << numLAST_ACK << " ";
    if (numFIN_WAIT_1 > 0)
        buf2 << "fin_wait_1:" << numFIN_WAIT_1 << " ";
    if (numFIN_WAIT_2 > 0)
        buf2 << "fin_wait_2:" << numFIN_WAIT_2 << " ";
    if (numCLOSING > 0)
        buf2 << "closing:" << numCLOSING << " ";
    if (numTIME_WAIT > 0)
        buf2 << "time_wait:" << numTIME_WAIT << " ";

    return buf2.str();
}

std::ostream& operator<<(std::ostream& os, const Tcp::SockPair& sp)
{
    os << "locSocket=" << sp.localAddr << ":" << sp.localPort << " "
       << "remSocket=" << sp.remoteAddr << ":" << sp.remotePort;
    return os;
}

std::ostream& operator<<(std::ostream& os, const TcpConnection& conn)
{
    os << "socketId=" << conn.getSocketId() << " ";
    os << "fsmState=" << TcpConnection::stateName(conn.getFsmState()) << " ";
    os << "connection=" << (conn.getState() == nullptr ? "<empty>" : conn.getState()->str()) << " ";
    os << "ttl=" << (conn.getTtl() == -1 ? "<default>" : std::to_string(conn.getTtl())) << " ";
    return os;
}

} // namespace tcp
} // namespace inet

