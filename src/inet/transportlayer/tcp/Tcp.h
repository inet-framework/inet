//
// Copyright (C) 2004 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TCP_H
#define __INET_TCP_H

#include <map>
#include <set>

#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/common/packet/Message.h"
#include "inet/common/packet/Packet.h"
#include "inet/networklayer/common/L3Address.h"
#include "inet/transportlayer/base/TransportProtocolBase.h"
#include "inet/common/checksum/ChecksumMode_m.h"
#include "inet/transportlayer/contract/tcp/TcpCommand_m.h"
#include "inet/transportlayer/tcp_common/TcpChecksumInsertionHook.h"
#include "inet/transportlayer/tcp_common/TcpHeader.h"

namespace inet {
namespace tcp {

// Forward declarations:
class TcpConnection;
class TcpSendQueue;
class TcpReceiveQueue;

/**
 * Implements the TCP protocol. Usage and compliance with various RFCs are
 * discussed in the corresponding NED documentation.
 *
 * **Communication with clients**
 *
 * This section describes the interface between the Tcp module and its clients
 * (applications or higher-layer protocols). However, note that implementors
 * of client modules do not necessarily need to know the details described herein.
 * Instead, they can use the TcpSocket utility class which hides the details
 * of talking to Tcp under an easy-to-use class interface.

 * For communication between client applications and TCP, the TcpCommandCode
 * and TcpStatusInd enums are used as message kinds, and TcpCommand
 * and its subclasses are used as control info.
 *
 * To open a connection from a client app, send a cMessage to TCP with
 * TCP_C_OPEN_ACTIVE as message kind and a TcpOpenCommand object filled in
 * and attached to it as control info. (The peer TCP will have to be LISTENing;
 * the server app can achieve this with a similar cMessage but TCP_C_OPEN_PASSIVE
 * message kind.) With passive open, there's a possibility to cause the connection
 * "fork" on an incoming connection, leaving the original connection LISTENing
 * on the port (see the fork field in TcpOpenCommand). Note that TcpOpenCommand
 * allows tcpAlgorithmClass to be specified, which will override the setting
 * in the TCP module. Also note that TcpOpenCommand allows the client to
 * choose between "autoread" and "explicit-read" modes.
 *
 * The client can send data by assigning the TCP_C_SEND message kind to the data
 * packet and sending it to TCP. Received data will be forwarded by TCP to the
 * client as messages with the TCP_I_DATA message kind. This happens
 * automatically in "autoread" mode. In "explicit-read" mode, the client must
 * issue READ requests to receive data. READ requests are cMessages with the
 * TCP_C_READ message kind and a TcpReadCommand control info attached.
 *
 * To close, the client sends a cMessage to TCP with the TCP_C_CLOSE message kind
 * and TcpCommand control info.
 *
 * Tcp sends notifications to the application whenever there's a significant
 * change in the state of the connection: established, remote TCP closed,
 * closed, timed out, connection refused, connection reset, etc. These
 * notifications are also cMessages with message kind TCP_I_xxx
 * (TCP_I_ESTABLISHED, etc.) and TcpCommand as control info.
 *
 * One TCP module can serve several application modules, and several
 * connections per application. When talking to applications, a
 * connection is identified by the socketId that is assigned by the application in
 * the OPEN call.
 *
 * **Sockets**
 *
 * The TcpSocket C++ class is provided to simplify managing TCP connections
 * from applications. TcpSocket handles the job of assembling and sending
 * command messages (OPEN, CLOSE, etc) to TCP, and it also simplifies
 * the task of dealing with packets and notification messages coming from Tcp.
 *
 *
 * **Communication with the IP layer**
 *
 * The TCP model relies on sending and receiving L3AddressReq/L3AddressInd tags
 * attached to TCP segment packets.
 *
 *
 * **Architecture**
 *
 * This section describes the internal architecture of the TCP model.
 * The implementation is composed of several classes (discussion follows below):
 *  - Tcp: the main module class
 *  - TcpConnection: module class that manages a connection
 *  - TcpSendQueue, TcpReceiveQueue: send and receive queues
 *  - TcpAlgorithm: abstract base class for TCP algorithms: DumbTcp, TcpTahoe,
 *    TcpReno, TcpNewReno, etc.
 *
 * Tcp is subclassed from cSimpleModule. It manages socketpair-to-connection
 * mapping, and dispatches segments and user commands to the appropriate
 * TcpConnection object.
 *
 * TcpConnection manages the connection, with the help of other objects.
 * TcpConnection itself implements the basic Tcp "machinery": takes care
 * of the state machine, stores the state variables (TCB), sends/receives
 * SYN, FIN, RST, ACKs, etc.
 *
 * TcpConnection internally relies on 3 objects: send queue, receive queue,
 * and TCP algorithm. The first two are TcpSendQueue and TcpReceiveQueue.
 * They manage the actual data stream, so TcpConnection need to only concern
 * itself with sequence numbers.

 * The TCP algorithm class is subclassed from TcpAlgorithm. Control over
 * retransmissions, congestion control and ACK sending are "outsourced"
 * from TcpConnection into TcpAlgorithm: delayed acks, slow start, fast rexmit,
 * etc. are all implemented in TcpAlgorithm subclasses. This simplifies the
 * design of TcpConnection and makes it a lot easier to implement new Tcp
 * variations such as NewReno, Vegas or LinuxTcp as TcpAlgorithm subclasses.
 *
 * The concrete TcpAlgorithm class to use can be chosen per connection (in OPEN)
 * or in a module parameter.
 */
class INET_API Tcp : public TransportProtocolBase
{
  public:
    static simsignal_t tcpConnectionAddedSignal;
    static simsignal_t tcpConnectionRemovedSignal;

    enum PortRange {
        EPHEMERAL_PORTRANGE_START = 1024,
        EPHEMERAL_PORTRANGE_END   = 5000
    };

    struct SockPair {
        L3Address localAddr;
        L3Address remoteAddr;
        int localPort; // -1: unspec
        int remotePort; // -1: unspec

        inline bool operator<(const SockPair& b) const
        {
            if (remoteAddr != b.remoteAddr)
                return remoteAddr < b.remoteAddr;
            else if (localAddr != b.localAddr)
                return localAddr < b.localAddr;
            else if (remotePort != b.remotePort)
                return remotePort < b.remotePort;
            else
                return localPort < b.localPort;
        }
    };

  protected:
    typedef std::map<int /*socketId*/, TcpConnection *> TcpAppConnMap;
    typedef std::map<SockPair, TcpConnection *> TcpConnMap;
    TcpAppConnMap tcpAppConnMap;
    TcpConnMap tcpConnMap;

    // TCP Fast Open (RFC 7413): the key of the cookies that this module gives as a
    // server, and the cookies that it keeps as a client (RFC 7413 section 4.1.3),
    // with the MSS that each server announced. The key comes from the RNG at its
    // first use, so a simulation without Fast Open draws no number.
    bool fastOpenKeySet = false;
    uint8_t fastOpenKey[16] = {};
    // exp: the cached cookie came in the experimental option (kind 254). tryExp: the
    // option for a cookie request, while no cookie is cached (Linux tcpm_fastopen
    // try_exp): 0 = kind 34; 1 = a kind 34 request had no answer, so the next
    // request uses kind 254; 2 = that request had no answer too, so kind 34 again.
    // It never goes back, so kind 254 is tried once.
    struct FastOpenCacheEntry { std::vector<uint8_t> cookie; uint32_t peerMss = 0; bool exp = false; uint8_t tryExp = 0; };
    std::map<L3Address, FastOpenCacheEntry> fastOpenCookieCache;
    int fastOpenCookieCacheSize = 0; // from the fastopenCookieCacheSize parameter
    // TCP Fast Open, client: blackhole detection (RFC 7413 section 4.1.3.1). After a
    // suspected blackhole, no connection of the module uses Fast Open for a time
    // (as in Linux).
    int fastOpenBlackholeCount = 0;
    simtime_t fastOpenDisabledUntil = SIMTIME_ZERO;

    ushort lastEphemeralPort = static_cast<ushort>(-1);
    std::multiset<ushort> usedEphemeralPorts;
    long numSegmentsSent = 0;
    long numSegmentsRcvd = 0;

  protected:
    /** Factory method; may be overriden for customizing Tcp */
    virtual TcpConnection *createConnection(int socketId);

    // utility methods
    virtual TcpConnection *findConnForSegment(const Ptr<const TcpHeader>& tcpHeader, L3Address srcAddr, L3Address destAddr);
    virtual TcpConnection *findConnForSockPair(const SockPair& key);
    virtual TcpConnection *findConnForApp(int socketId);
    virtual void segmentArrivalWhileClosed(Packet *tcpSegment, const Ptr<const TcpHeader>& tcpHeader, L3Address src, L3Address dest);
    virtual void processIcmpv4Error(Indication *indication);
    virtual void processIcmpv6Error(Indication *indication);
    virtual std::string getTcpStatusString() const;

  public:
    ChecksumMode checksumMode = CHECKSUM_MODE_UNDEFINED;
    int msl;
    bool alignOptions = true; // from the alignOptions parameter: align the options with NOPs
    bool accEcnBareTimeWaitAck = false; // from the accEcnBareTimeWaitAck parameter
    cMessage *stopCheckTimer = nullptr; // ends the wait of a stop for the connections, in an event of its own
    bool accEcnOptionLinux = false; // from the accEcnOptionPolicy parameter: "linux"
    bool accEcnChangeAckLinux = false; // from the accEcnChangeTriggeredAck parameter: "linux"
    bool sendMssOption = true; // from the sendMssOption parameter: send the MSS option in the SYN and the SYN-ACK
    bool ecnMarkAll = false; // from the ecnMarkAll parameter

  public:
    Tcp() {}
    virtual ~Tcp();

  protected:
    virtual void initialize(int stage) override;
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void finish() override;

    virtual void handleSelfMessage(cMessage *message) override;
    virtual void handleUpperCommand(cMessage *message) override;
    virtual void handleUpperPacket(Packet *packet) override;
    virtual void handleLowerPacket(Packet *packet) override;
    virtual void handleLowerCommand(cMessage *msg) override;
    virtual void handleMessageWhenDown(cMessage *msg) override;

  public:
    /**
     * To be called from TcpConnection when a new connection gets created,
     * during processing of OPEN_ACTIVE or OPEN_PASSIVE.
     */
    virtual void addSockPair(TcpConnection *conn, L3Address localAddr, L3Address remoteAddr, int localPort, int remotePort);

    /**
     * TCP Fast Open (RFC 7413 section 4.1.2): the cookie for a client, a SipHash-2-4
     * MAC of the source and the destination address of its SYN (as Linux makes
     * it) under the key of this module (fastopenKey, or a key from the RNG). The
     * same addresses give the same cookie.
     */
    virtual std::vector<uint8_t> generateFastOpenCookie(const L3Address& localAddr, const L3Address& remoteAddr, int cookieBytes);

    /** TCP Fast Open, client: the cached cookie of the server; false if there is none. */
    virtual bool getFastOpenCookie(const L3Address& remoteAddr, std::vector<uint8_t>& cookie) const;

    /** TCP Fast Open, client: caches the cookie and the MSS that the server sent in a SYN-ACK. */
    virtual void setFastOpenCookie(const L3Address& remoteAddr, const std::vector<uint8_t>& cookie, uint32_t peerMss);

    /** TCP Fast Open, client: caches the MSS of the server, and keeps its cookie. */
    virtual void updateFastOpenCachedMss(const L3Address& remoteAddr, uint32_t peerMss);

    /** TCP Fast Open, client: the cached MSS of the server; 0 if there is none. */
    virtual uint32_t getFastOpenCachedMss(const L3Address& remoteAddr) const;

    /**
     * TCP Fast Open, client: true if the option for remoteAddr is the experimental
     * option (kind 254, RFC 7413 appendix A): the option of the cached cookie, or,
     * without a cookie, the second request (Linux tcp_fastopen_cache_get()).
     */
    virtual bool getFastOpenUseExpOption(const L3Address& remoteAddr) const;

    /** TCP Fast Open, client: records the option in which the cached cookie came. */
    virtual void setFastOpenCookieExpForm(const L3Address& remoteAddr, bool exp);

    /** TCP Fast Open, client: a cookie request in the given option had no answer; the next request uses the other option once. */
    virtual void noteFastOpenCookieRequestUnanswered(const L3Address& remoteAddr, bool usedExpOption);

    /** TCP Fast Open, client: removes all cached cookies, as `ip tcp_metrics flush` does on Linux. */
    virtual void clearFastOpenCookieCache();

    /** TCP Fast Open, server: the number of Fast Open connections of the local port in SYN_RCVD (PendingFastOpenRequests of RFC 7413). */
    virtual int getNumPendingFastOpenRequests(const L3Address& localAddr, int localPort) const;

    /** TCP Fast Open, client: true while blackhole detection stops Fast Open. */
    virtual bool isActiveFastOpenDisabled() const;

    /**
     * TCP Fast Open, client: a suspected blackhole stops Fast Open for the time of
     * fastopenBlackholeTimeout, which doubles at each further blackhole, up to 64
     * times (Linux tcp_fastopen_active_should_disable()).
     */
    virtual void recordFastOpenBlackhole();

    /** TCP Fast Open, client: a Fast Open SYN got through, so the next blackhole stops Fast Open for the first time again. */
    virtual void resetFastOpenBlackhole();

    virtual void removeConnection(TcpConnection *conn);
    /** To be called from TcpConnection at each change of its state; a stop that waits checks its connections. */
    virtual void connectionStateChanged();
    virtual void sendToIp(Packet *segment);
    virtual void sendToApp(cMessage *msg);

    /**
     * To be called from TcpConnection when socket pair (key for TcpConnMap) changes
     * (e.g. becomes fully qualified).
     */
    virtual void updateSockPair(TcpConnection *conn, L3Address localAddr, L3Address remoteAddr, int localPort, int remotePort);

    /**
     * Update conn's socket pair, and register newConn (which'll keep LISTENing).
     * Also, conn will get a new socketId (and newConn will live on with its old socketId).
     */
    virtual void addForkedConnection(TcpConnection *conn, TcpConnection *newConn, L3Address localAddr, L3Address remoteAddr, int localPort, int remotePort);

    /**
     * To be called from TcpConnection: reserves an ephemeral port for the connection.
     */
    virtual ushort getEphemeralPort();

    /**
     * To be called from TcpConnection: create a new send queue.
     */
    virtual TcpSendQueue *createSendQueue();

    /**
     * To be called from TcpConnection: create a new receive queue.
     */
    virtual TcpReceiveQueue *createReceiveQueue();

    // ILifeCycle:
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;

    // called at shutdown/crash
    virtual void reset();

    // the stop of the node: close the connections that the applications left open, and wait for them
    virtual void closeConnectionsForStop();
    virtual bool hasConnectionsWaitingForStop() const;
    virtual void finishStop();

    bool checkChecksum(Packet *pk);
    int getMsl() { return msl; }
};

} // namespace tcp
} // namespace inet

#endif

