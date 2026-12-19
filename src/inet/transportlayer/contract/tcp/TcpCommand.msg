//
// Copyright (C) 2004 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

import inet.common.INETDefs;
import inet.networklayer.common.IpProtocolId;
import inet.networklayer.common.L3Address;

namespace inet;

//
// TCP command codes, sent by the application to TCP. These constants
// should be set as message kind on a message sent to the TCP entity.
//
// @see ~TcpCommand, ~TcpOpenCommand, ~ITcp
//
enum TcpCommandCode
{
    TCP_C_OPEN_ACTIVE = 1;   // active open (must carry ~TcpOpenCommand)
    TCP_C_OPEN_PASSIVE = 2;  // passive open (must carry ~TcpOpenCommand)
    TCP_C_ACCEPT = 3;        // accept connection
    TCP_C_SEND = 4;          // send data (set on data packet)
    TCP_C_CLOSE = 5;         // "I have no more data to send"
    TCP_C_ABORT = 6;         // abort connection
    TCP_C_STATUS = 7;        // request status info (TCP_I_STATUS) from TCP
    TCP_C_QUEUE_BYTES_LIMIT = 8; // set send queue limit (in bytes)
    TCP_C_READ = 9;          // send request to TCP to deliver data
    TCP_C_DESTROY = 10;      // send request to TCP to destroy the socket descriptor
    TCP_C_SETOPTION = 11;    // setting TCP socket options
}

//
// TCP indications, sent by TCP to the application. TCP will set these
// constants as message kind on messages it sends to the application.
//
// @see ~TcpCommand, ~TcpStatusInfo, ~ITcp
//
enum TcpStatusInd
{
    TCP_I_DATA = 1;              // data packet (set on data packet)
    TCP_I_URGENT_DATA = 2;       // urgent data (set on data packet)
    TCP_I_AVAILABLE = 3;         // conncetion available
    TCP_I_ESTABLISHED = 4;       // connection established
    TCP_I_PEER_CLOSED = 5;       // FIN received from remote TCP
    TCP_I_CLOSED = 6;            // connection closed normally (via FIN exchange)
    TCP_I_CONNECTION_REFUSED = 7; // connection refused
    TCP_I_CONNECTION_RESET = 8;  // connection reset
    TCP_I_TIMED_OUT = 9;         // conn-estab timer went off, or max retransm. count reached
    TCP_I_STATUS = 10;           // status info (will carry ~TcpStatusInfo)
    TCP_I_SEND_MSG = 11;         // send queue abated, send more messages
    TCP_I_ICMPv4_ERROR = 12;       // ICMPv4 error received (carries ~Icmpv4ErrorInd tag)
    TCP_I_ICMPv6_ERROR = 13;     // ICMPv6 error received (carries ~Icmpv6ErrorInd tag)
    TCP_I_ZEROCOPY_COMPLETION = 14; // TCP is done with the data of a zerocopy-marked SEND: at the end of the SEND, as Linux on a device that copies the data, or at the ACK of its data on a Fast Open SYN (MSG_ZEROCOPY; carries ~TcpZerocopyCompletionInfo)
}

//
// Currently not in use.
//
enum TcpErrorCode
{
}

//
// Control info for TCP connections. This class is to be set as control info
// (see cMessage::setControlInfo()) on all messages exchanged between TCP and
// application, in both directions. Some commands and indications
// (TCP_C_OPEN_xxx, TCP_I_STATUS) use subclasses.
//
// connId identifies the connection locally within the application (internally,
// TCP uses the (app gate index, connId) pair to identify the socket).
// connId is to be chosen by the application in the open command.
//
//# TODO explain userId
//
// @see ~TcpCommandCode, ~TcpStatusInd, ~TcpOpenCommand, ~TcpStatusInfo, ~ITcp
//
class TcpCommand extends cObject
{
    int userId = -1;   // id than can be freely used by the app
    bool halfClose = false; // only meaningful on TCP_C_CLOSE: true = shutdown(SHUT_WR) semantics
                            // (send FIN but the application keeps reading); false = full close()
                            // (Linux sk_shutdown gets RCV_SHUTDOWN too: new data arriving after a
                            // full close resets the connection, RFC 1122 4.2.2.13)
}

//
// Currently not in use.
//
class TcpErrorInfo extends TcpCommand
{
    TcpErrorCode errorCode;
    string messageText;
}

//
// Control info to be used for active or passive TCP open.
//
// localAddr, remoteAddr, localPort, remotePort should be self-explanatory.
// localAddr is optional because TCP can learn it from IP when a packet
// is received from the peer; localPort is optional because TCP supports
// ephemeral ports.
//
// The fork parameter is used with passive open, and controls what happens
// when an incoming connection is received. With fork=true, it emulates
// the Unix accept(2) syscall semantics: a new connection structure
// is created for the connection (with a new connId, see in ~TcpCommand),
// and the connection structure with the old connId remains listening.
// With fork=false, all the above does not happen: the first connection
// is accepted (with the original connId), and further incoming connections
// will be refused by TCP by sending an RST segment.
//
// The tcpAlgorithmClass field allows per-connection TCP configuration.
// The tcpAlgorithmClass field may contain name of class subclassed from
// TcpAlgorithm, respectively.
// If not set, module parameters with similar names are used.
//
// @see ~TcpCommandCode, ~ITcp
//
class TcpOpenCommand extends TcpCommand
{
    L3Address localAddr;   // may be left empty
    L3Address remoteAddr;  // required for active open
    int localPort = -1;    // required for passive open
    int remotePort = -1;   // required for active open
    bool fork = false;     // used only for passive open
    bool autoRead = true;  // true: TCPs sends up arrived data automatically. false: should use read command
    string tcpAlgorithmClass; // TCP congestion control algorithm; leave empty for default
    bool fastOpen = false; // active open only: attempt TCP Fast Open (RFC 7413) -- attach data to the SYN if a cookie is already cached for remoteAddr, else request one
    int advertisedWindow = -1; // the advertised window of this connection in bytes (TcpSocket::setAdvertisedWindow()), with an automatic window scale; -1: the parameters of the Tcp module
    int receiveBufferSize = -1; // the receive buffer of this connection in bytes (TcpSocket::setReceiveBufferSize()); -1: the receiveBufferSize parameter of the Tcp module
    int synRetries = -1; // the retransmissions of the SYN or the SYN-ACK of this connection (TcpSocket::setSynRetries()); -1: the synRetries parameter of the Tcp module
}

//
// Control info that represents a READ request. ~Tcp only accepts READ requests
// from the user when the connection was opened with autoRead=false.
//
// ~Tcp will respond to the reception of a READ request with data; either
// from previously received and buffered data, or data received from the network.
// Only one READ request may be outstanding, ~Tcp will not accept another READ
// until the previous one has been satisfied.
//
// The maxByteCount field specifies the maximum number of bytes to be read.
// Note that ~Tcp will respond as soon as any data becomes available,
// so the response is often smaller than maxByteCount.
//
// @see ~TcpOpenCommand
//
class TcpReadCommand extends TcpCommand
{
    int32_t maxByteCount; // size limit for the data response
}

//
// Control info to be used to accept an available connection.
//
class TcpAcceptCommand extends TcpCommand
{
}

//
// Base class for TCP socket option control info classes.
//
class TcpSetOptionCommand extends TcpCommand
{
}

//
// SO_RCVBUF on an open connection: the receive buffer, in bytes, locked (Linux SOCK_RCVBUF_LOCK),
// so it no longer grows. A smaller buffer discards no queued data; an arrival that it drops closes
// the window at once (Linux ICSK_ACK_NOMEM): its right edge moves back, against RFC 9293 SHLD-14.
//
// @see ~TcpSocket::setReceiveBufferSize
//
class TcpSetRcvBufCommand extends TcpSetOptionCommand
{
    int value = -1;
}

class TcpSetTimeToLiveCommand extends TcpSetOptionCommand
{
    int ttl;
}

class TcpSetDscpCommand extends TcpSetOptionCommand
{
    short dscp;   // dscp for Ipv4/Ipv6
}

class TcpSetTosCommand extends TcpSetOptionCommand
{
    short tos;   // type of service for Ipv4 / traffic class for Ipv6
}

//
// SO_TIMESTAMPING/SCM_TIMESTAMPING: enables/disables attaching a
// TcpRxTimestampInd tag (see TcpTimestampingTag.msg) to every TCP_I_DATA packet
// delivered to the app on this connection.
//
// @see ~TcpSocket::setTimestamping
//
class TcpSetTimestampingCommand extends TcpSetOptionCommand
{
    bool enabled = true;
}

//
// TCP_NOTSENT_LOWAT as a runtime socket option: sets
// the connection's not-yet-transmitted-bytes low-water mark at runtime, same
// semantics as the notsentLowat module parameter (which supplies the initial
// value at connection setup). -1 disables.
//
// @see ~TcpSocket::setNotsentLowat
//
class TcpSetNotsentLowatCommand extends TcpSetOptionCommand
{
    int value = -1;
}

//
// TCP_MAXSEG (setsockopt SOL_TCP): the application clamps the Maximum Segment
// Size for this connection. Like Linux's rx_opt.user_mss, it caps the MSS this
// host advertises in its SYN/SYN-ACK and the sending MSS of the setup; after the SYN
// of the peer it changes nothing. -1 (default): "not set". May come before connect()/listen().
//
class TcpSetMaxSegCommand extends TcpSetOptionCommand
{
    int value = -1;
}

//
// The MTU of the route of this connection changed (Linux: ip route change, a new
// dst_mtu()). The MSS never exceeds it; with mtuProbing, it is also the largest MTU
// that the path MTU search of RFC 4821 can give. May be sent before connect()/listen().
//
// @see ~TcpSocket::setPathMtu
//
class TcpSetPathMtuCommand extends TcpSetOptionCommand
{
    int value = 0;
}

//
// TCP_NODELAY (setsockopt SOL_TCP): enable/disable Nagle's algorithm at runtime.
// nodelay==true disables Nagle and force-pushes any held partial segment (but does
// NOT clear TCP_CORK, which outranks TCP_NODELAY in Linux).
//
// Marks whether the connection is OWNED by an application socket (Linux
// sk->sk_socket): a listening-side connection is embryonic until the
// application accept()s it, and several kernel behaviors are gated on
// ownership -- e.g. tcp_data_queue_ofo's "do not grow rcvbuf for
// not-yet-accepted or orphaned sockets". Default is owned (active opens,
// forked-and-accepted connections); a harness driving accept() timing
// explicitly clears it at listen and sets it at the script's accept().
class TcpSetOwnedCommand extends TcpSetOptionCommand
{
    bool owned = true;
}

// SO_KEEPALIVE: keepalive on or off for this connection (RFC 9293 MUST-24), before
// or after the open, in place of the keepAliveEnabled parameter of the Tcp module
class TcpSetKeepAliveCommand extends TcpSetOptionCommand
{
    bool enabled = true;
}

// TCP_SYNCNT on an open socket: the retransmissions of the SYN, or of the SYN-ACKs,
// of this connection, from the next timeout on (TcpSocket::setSynRetries()); -1: the
// synRetries parameter of the Tcp module
class TcpSetSynRetriesCommand extends TcpSetOptionCommand
{
    int value = -1;
}

// The application writer's blocked-on-send-buffer state (Linux SOCK_NOSPACE
// while a blocking write waits in sk_stream_wait_memory). As Linux
// tcp_cwnd_validate(), the SNDBUF_LIMITED chrono time (tcpi_sndbuf_limited)
// starts only at a transmission of new data that leaves no unsent data while
// this state is set; it stops when no data is in flight, new data waits, or
// the state ends. INET takes each SEND whole, so its flight can fill cwnd where
// the send buffer of Linux limits it: unlike Linux, it does not check cwnd.
class TcpSetWriterBlockedCommand extends TcpSetOptionCommand
{
    bool blocked = false;
}

class TcpSetNoDelayCommand extends TcpSetOptionCommand
{
    bool nodelay = true;
}

//
// TCP_CORK (setsockopt SOL_TCP): hold sub-MSS partial segments (full segments still
// flow) until the cork is cleared, an incoming ACK opens the window, or the cork
// (RTO) timer fires. Clearing the cork (cork==false) sends a held partial when Nagle allows it.
//
class TcpSetCorkCommand extends TcpSetOptionCommand
{
    bool cork = true;
}

//
// Sent with message kind TCP_I_ZEROCOPY_COMPLETION, in response to a
// zerocopy-marked SEND (MSG_ZEROCOPY -- see ~TcpSendZerocopyReq/~TcpSocket::
// sendZerocopy) at the end of that SEND, also when the congestion window or the
// receive window holds the data back, as Linux on a device that copies the data
// (tcp_sendmsg_locked(): zerocopy = 0 without NETIF_F_SG, net_zcopy_put() at
// the end of the send call). A SEND whose data goes on a Fast Open SYN completes
// when an ACK covers that data (skb_zcopy_set() on the buffer of the SYN data).
//
// @see ~TcpStatusInd, ~TcpCommandCode, ~ITcp
//
class TcpZerocopyCompletionInfo extends TcpCommand
{
    unsigned int zerocopyId;
}

//
// Sent with message kind TCP_I_AVAILABLE, to let the app know
// about the local and remote IP address and port.
//
// @see ~TcpCommandCode, ~ITcp
//
class TcpAvailableInfo extends TcpCommand
{
    L3Address localAddr;
    L3Address remoteAddr;
    int localPort;
    int remotePort;
    int newSocketId;
    bool autoRead;
}

//
// Sent with message kind TCP_I_ESTABLISHED, to let the app know
// about the local and remote IP address and port.
//
// @see ~TcpCommandCode, ~ITcp
//
class TcpConnectInfo extends TcpCommand
{
    L3Address localAddr;
    L3Address remoteAddr;
    int localPort;
    int remotePort;
    bool autoRead;   // true: TCP send up arrived data automatically. false: should use read command.
}

//
// Sent with message kind TCP_I_STATUS, in response to command TCP_C_STATUS, also before the open,
// as Linux TCP_INFO (RFC 9293 section 3.10.6 returns an error). For explanation of variables, see
// RFC 9293 or TcpStateVariables in TcpConnection.h.
//
// @see ~TcpStatusInd, ~TcpCommandCode, ~ITcp
//
class TcpStatusInfo extends TcpCommand
{
    int state;
    string stateName;

    L3Address localAddr;
    L3Address remoteAddr;
    int localPort;
    int remotePort;
    bool autoRead;   // true: TCP send up arrived data automatically. false: should use read command.

    unsigned int snd_mss;
    unsigned int sndEffMss;  // effective send MSS after header options (Linux tcp_current_mss: e.g. 1448 with timestamps on a 1460 path) -- tcpi_snd_mss reports THIS
    unsigned int advmss;   // the MSS this host advertised in its SYN/SYN-ACK (state->advertisedMss); Linux tcp_info tcpi_advmss

    unsigned int snd_una;
    unsigned int snd_nxt;
    unsigned int snd_max;
    unsigned int snd_wnd;
    unsigned int snd_up;
    unsigned int snd_wl1;
    unsigned int snd_wl2;
    unsigned int iss;

    unsigned int rcv_nxt;
    unsigned int rcv_wnd;
    unsigned int rcv_up;
    unsigned int irs;

    bool fin_ack_rcvd;

    // Additional fields below bridge a Linux struct tcp_info-style status query
    // (e.g. for packetdrill's %{ }% assertion blocks) -- not part of RFC 9293,
    // sourced from the congestion-control/loss-recovery state variables where
    // available. Fields with no equivalent for the connection's flavour (e.g.
    // DumbTcp has no congestion window) are set to UINT_MAX/-1 as a sentinel;
    // callers must check for that before using the value.
    unsigned int cwnd;
    unsigned int ssthresh;
    unsigned int reordering;
    double srtt;
    double minRtt;
    double rcvRtt;          // the receive RTT of Linux, in seconds (tcpi_rcv_rtt); 0: no sample yet
    unsigned int rcvSpace;  // the receive space of Linux, in bytes (tcpi_rcv_space)
    unsigned int flightSize;
    unsigned int sackedBytes;
    unsigned int deliveredBytes;
    unsigned int rexmitCount;
    unsigned int numRtos;
    bool tsEnabled;
    bool sackEnabled;
    bool wsEnabled;
    bool ectEnabled;
    bool synDataAccepted;   // server accepted TFO SYN data ahead of the 3WHS (-> TCPI_OPT_SYN_DATA)
    unsigned int sndWndScale;
    simtime_t lastDataRecvTime;

    // Linux tcp_ca_state ordinal (Open=0/Disorder=1/CWR=2/Recovery=3/Loss=4), derived
    // from INET's independent loss-recovery bools -- see
    // TcpConnection::deriveLinuxCaState(). INET never tracks Disorder(1) as a distinct
    // state; see that function's doc comment.
    int caState;
    // Backoff/retransmit counter: same underlying counter as rexmitCount above (INET
    // does not track Linux's tcpi_backoff and tcpi_retransmits as separate concepts).
    unsigned int backoff;
    // The segments marked lost, as Linux tcpi_lost (lost_out): the lost bytes of the
    // retransmission queue (TcpSackRexmitQueue::getLost()) in segments of snd_mss, rounded
    // up. With or without SACK, a timeout marks each outstanding segment lost, and a fast
    // retransmit without SACK the first one. 0 on a fresh socket.
    unsigned int lost;
    // Retransmitted-and-still-outstanding segments (TcpSackRexmitQueue::getRetrans()),
    // the same segment approximation as `lost`; UINT_MAX if SACK is not enabled on this
    // connection (Linux tcpi_retrans / retrans_out).
    unsigned int retrans;
    // Linux SK_MEMINFO_RCVBUF (sk->sk_rcvbuf): the live receive-buffer
    // capacity -- receiveBufferSize as configured, grown by windowAutoTuning
    // (Dynamic Right-Sizing, out-of-order data, tcp_clamp_window) on an
    // application-owned socket. 0 when no buffer size is configured.
    unsigned int skRcvbuf;
    // Zero-window (persist) probes that no ACK answered yet (unansweredProbes), as Linux tcpi_probes;
    // Linux also counts its keepalive probes there, INET not. UINT_MAX for flavours without persist probes.
    unsigned int probes;
    // Total bytes received in-sequence so far (rcv_nxt - irs - 1).
    unsigned int bytesReceived;
    // AccECN sender-side resolved CE-marked packet/byte counts
    // (state->deliveredCePkts/deliveredCeBytes); 0 (not a sentinel) when AccECN was
    // never negotiated on this connection, matching Linux's own tcp_info behavior for
    // an ECN-less connection.
    unsigned int deliveredCePkts;
    unsigned int deliveredCeBytes;
    // AccECN peer-reported ECT0/ECT1 delivered-byte counts (state->deliveredE0Bytes/E1Bytes),
    // reported as tcpi_delivered_e0_bytes / tcpi_delivered_e1_bytes.
    unsigned int deliveredE0Bytes;
    unsigned int deliveredE1Bytes;

    // Cumulative time (seconds) the connection was busy sending data, and time
    // specifically blocked by the peer's advertised window rather than the
    // congestion window -- see TcpConnection::enqueueSendCommandData()/
    // processAckInEstabEtc()/sendData() (INET-native bookkeeping, not a port of
    // Linux's tcpi_busy_time/tcpi_rwnd_limited, which are cumulative microseconds
    // from a kernel-internal chrono state machine this reimplements independently).
    // sndbufLimited follows TCP_CHRONO_SNDBUF_LIMITED of Linux; the application
    // sets the blocked state (TcpSetWriterBlockedCommand).
    double busyTime;
    double rwndLimited;
    double sndbufLimited; // Linux tcpi_sndbuf_limited (TCP_CHRONO_SNDBUF_LIMITED), seconds -- see sndbufLimitedAccumulated
}
