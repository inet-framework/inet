//
// Copyright (C) 2004 OpenSim Ltd.
// Copyright (C) 2009-2010 Thomas Reschka
// Copyright (C) 2010 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp;

import inet.common.SimpleModule;
import inet.transportlayer.contract.ITcp;

//
// Implements the TCP protocol. For other implementations, see ~ITcp.
//
// This module is compatible with both ~Ipv4 and ~Ipv6.
//
// A TCP header is represented by the class ~TcpHeader.
//
// <b>Usage</b>
//
// To allow arbitrary modules send and receive data over TCP, you can use the
// ~TcpClientSocketIo and ~TcpServerSocketIo modules. Two module types,
// ~TcpClientApp and ~TcpServerApp, are extensible compound modules that build
// on top of the above two `SocketIo` modules and allow assembling TCP
// applications from pre-existing queuing components. There are also ready-made
// application models that use TCP, such as ~TcpSessionApp, ~TcpEchoApp, and
// ~TcpBasicClientApp/~TcpGenericServerApp.
//
// From C++, use the `TcpSocket` class, or see the Tcp class documentation for
// details on how to use the Tcp without the `TcpSocket` utility class.
//
// <b>Configuration Hints</b>
//
// TCP can be configured via module parameters. The following notes provide
// additional information compared to the module parameter documentation.
//
//   -# The defaults follow the RFCs (see Standards below). ~LinuxTcp and
//      ~LegacyTcp extend this module and change only defaults: ~LinuxTcp sets
//      the defaults of Linux, and ~LegacyTcp the defaults that this module had
//      before it took those of the RFCs. Select one with `**.tcp.typename`. The known defects of the model and its differences from the RFCs and from Linux are listed in doc/project/evidence/model/tcp/state.md.
//
//   -# The parameters come in groups, one for each part of the protocol: the
//      module, connection setup and header options, the receive window and
//      buffer, acknowledgments, sending data, congestion control, loss
//      detection and recovery, the retransmission timeout,
//      ECN, the path MTU, keepalive, TCP Fast Open, and the connection close
//      with the checks of arriving segments. In a group, the parameters of
//      the RFCs come first; the behaviors of Linux that no RFC defines follow
//      under "Linux behaviors (no RFC)". ~LinuxTcp sets most of them.
//
//   -# The `tcpAlgorithmClass` module parameter can be used to set the TCP flavor
//      to be used (`TcpNewReno`, `TcpReno`, `TcpTahoe`, etc.). Note that this setting
//      can be programmatically overridden on a per-connection basis. Also note
//      that the `TcpNoCongestionControl` and `DumbTcp` flavors are intentionally
//      simplified code that are only provided for testing/educational purposes,
//      and do not support many TCP features the more advanced ones do. Each
//      connection creates its algorithm as its submodule `algorithm`, of the
//      NED type of that name (see ~TcpAlgorithm). The parameters of an
//      algorithm, for example those of CUBIC in ~TcpCubic, are parameters of
//      its type: set them with a key such as `**.tcp.conn-*.algorithm.beta`.
//
//   -# The `limitedTransmitEnabled` parameter can be used to enable/disable the
//      Limited Transmit algorithm (RFC 3042).
//
//   -# The `initialWindow` parameter selects the initial congestion window: one
//      segment (`rfc2001`), the upper bound of RFC 5681 section 3.1, which is
//      that of RFC 3390 (`rfc3390`, min(4*SMSS, max(2*SMSS, 4380 bytes))), or the
//      ten segments of RFC 6928 (`rfc6928`, min(10*SMSS, max(2*SMSS, 14600
//      bytes))), which Linux uses. The `initialCwnd` parameter gives a number of
//      segments instead, as the `initcwnd` of a Linux route.
//
//   -# The `advertisedWindow` parameter defines the amount of data TCP can
//      receive without the socket being read by the local user. Note that
//      connections can be opened programmatically in one of two modes,
//      "autoread" and "explicit-read", and that in "autoread" mode the
//      advertised window never decreases so there is effectively no flow
//      control. Links with large bandwidth*delay product require large
//      advertised windows to operate efficiently. If the window size is larger
//      than 64K, window scaling support needs to be turned on (on both
//      endpoints) using the `windowScalingSupport` parameter, and the
//      `windowScalingFactor` set to the appropriate shift count.
//      windowScalingFactor=-1 sets the shift count automatically to a value
//      suitable for the `advertisedWindow` setting.
//
//   -# The `sackSupport` parameter enables SACK (RFC 2018). SACK is only
//      used on a connection if both endpoints have it enabled.
//
//   -# The `timestampSupport` parameter enables the Timestamps option
//      (RFC 7323). Like SACK, it is only used if both endpoints support it.
//
//   -# The `tcpEcnMode` parameter enables Explicit Congestion Notification
//      (RFC 3168). ECN is negotiated during the three-way handshake and is
//      only active if one endpoint requests it ("rfc3168") and the other one
//      answers ("rfc3168" or "passive"). The modes "accecn" and
//      "accecn-passive" add Accurate ECN (RFC 9768), which feeds back the
//      number of CE marks instead of one bit for each round trip. The AccECN
//      option (`accEcnOptionEnabled`, `accEcnOptionPolicy`) gives the bytes of
//      each ECN codepoint. `ecnMarkAll` sets ECT also on the control segments
//      of an AccECN or DCTCP connection, as Linux does. With the `DcTcp`
//      algorithm, the `g` parameter of ~DcTcp controls the EWMA gain for
//      estimating the congestion level (RFC 8257).
//
//   -# The `pmtudEnabled` parameter enables Path MTU Discovery (RFC 1191,
//      RFC 8201). When enabled, IPv4 segments are sent with the DF bit set.
//      The `pmtudTimeout` parameter controls how long the reduced MSS is
//      kept before probing with the original MSS again.
//
// Notes:
//  - if you do active OPEN, then send data and close before the connection
//    has reached ESTABLISHED, the connection will go from SYN_SENT to CLOSED
//    without actually sending the buffered data. This is consistent with
//    RFC 9293 but may not be what you'd expect.
//  - handling segments with SYN+FIN bits set (esp. with data too) is
//    inconsistent across TCPs, so check this one if it's of importance
//
// <b>Standards</b>
//
// The documents below are grouped by area, and ordered within each area by how
// central they are to a working connection. Unless an entry lists deviations, the
// feature follows its RFC; a listed deviation is deliberate, not a known defect.
//
// The defaults of ~Tcp follow the RFCs: a value that an RFC sets, a mechanism that
// an RFC recommends (SHOULD, RECOMMENDED), and no mechanism that an RFC only allows
// (MAY) or that only Linux has. Where Linux departs from an RFC, a parameter selects
// the behavior of Linux; such entries say "Linux, by parameter". ~LinuxTcp sets all
// of them, and the other defaults of Linux; ~LegacyTcp keeps the defaults that ~Tcp
// had before it took those of the RFCs.
//
// <b>1. Core protocol</b>
//
//  - RFC 9293 - Transmission Control Protocol (TCP)
//    The base specification: every state and transition, connection setup and
//    teardown, segment acceptability, sequence-number arithmetic, the
//    SYN-REXMIT, 2MSL and FIN-WAIT-2 timers, keepalive (`keepAliveEnabled`, off by
//    default, as MUST-25 asks), the delayed ACK (`delayedAckTimeout`,
//    `delayedAckFrameCount`), the Nagle algorithm, silly-window-syndrome avoidance
//    on both sides, and the socket command set. A SEND has no PUSH flag, so PSH is
//    set on the last buffered segment (MUST-61, `pushLastBufferedSegment`).
//    Deviations:
//     - Urgent data is not supported: a sender sets no URG, and a receiver treats
//       URG-marked bytes as ordinary data, unless `urgentOutOfBand` is set.
//     - PSH is ignored on arrival: the receiver delivers data as early as it can,
//       as if PSH were set on each segment.
//     - Checksums are declared correct rather than computed, unless `checksumMode`
//       is "computed" (MUST-2 asks for computed checksums; gap 2 of the TCP
//       evidence).
//     - Timers are exact: the 200 ms and 500 ms ticks of BSD-derived stacks are not
//       simulated.
//     - Initial sequence numbers come from the simulation clock, or from
//       `initialSendSequenceNumber`. The hashed generator of RFC 6528 is not
//       implemented.
//    A SYN that arrives again in SYN_RCVD of a passive open (its SYN-ACK was
//    lost) is an unacceptable segment, which gets the plain ACK of section
//    3.10.7.4; the SYN-ACK goes again at its timer, or at once for a SYN that
//    requests AccECN (RFC 9768 section 3.2.3.2.2). The peer in SYN-SENT drops
//    the ACK (section 3.10.7.3), so Linux (tcp_check_req()) sends the SYN-ACK
//    again at once; ~LinuxTcp does so by `resendSynAckForRepeatedSyn`. A
//    simultaneous open always gets the plain ACK.
//    Linux, by parameter: the PSH of Linux (`pushSegmentsOnWriteBoundary`), the
//    adaptive delayed ACK with its quickack mode (`adaptiveDelayedAcks`), the Nagle
//    algorithm of Minshall (`minshallNagle`), the zero-window probe of Linux
//    (`zeroWindowProbe`), the override timeout of the sender silly-window-syndrome
//    avoidance of Linux, one RTO (`swsOverrideAfterRto`), the reset of Linux at an
//    abort (`abortRstWithAck`), the close() of Linux (`abortOnDataAfterClose`), the
//    checks of a received segment of Linux (`dropBeyondWindowEdge`,
//    `acceptBeyondBufferAtEmptyQueue`), the receive window of Linux
//    (`windowAutoTuning`, `windowUpdateAfterRead`), and the out-of-band byte of
//    received urgent data (`urgentOutOfBand`).
//    The MSS that this host announces is that of the address family for an MTU of
//    1500 bytes, 1460 for IPv4 and 1440 for IPv6 (`mss = -1`); 536 and 1220 are
//    what a missing MSS option of the peer implies (MUST-15).
//
//  - RFC 6298 - Computing TCP's Retransmission Timer
//    Jacobson's and Karn's algorithms, the first measurement of section 2.2,
//    exponential backoff, an initial RTO of 1 s (`initialRto`), a minimum of 1 s
//    (`minRexmitTimeout`), and 3 s again after a SYN timeout (section 5.7). Without the timestamp option no retransmitted segment gives an RTT sample, also in the go-back after a retransmission timeout; with it the TSecr of an ACK gives one (RFC 7323 section 4).
//    Linux, by parameter: the RTO of Linux, in which the minimum bounds the
//    variance term (`rtoVarianceFloor`, with `minRexmitTimeout` = 200 ms), and an
//    estimator that starts from the round trip of the handshake
//    (`seedRttFromHandshake`). The maximum RTO is 240 s (`maxRexmitTimeout`);
//    section 2.5 asks for at least 60 s, and Linux uses 120 s.
//
//  - RFC 5961 - Improving TCP's Robustness to Blind In-Window Attacks
//    Section 5.2 only, by parameter (`rfc5961AckCheck`, as RFC 9293 MAY-12 allows
//    and Linux does): an ACK below SND.UNA - MAX.SND.WND is discarded and answered
//    with an ACK. The blind RST (section 3) and blind SYN (section 4) mitigations,
//    and the rate limit of the challenge ACKs, are not implemented.
//
//  - RFC 5461 - TCP's Reaction to Soft Errors
//    A soft ICMP error never aborts a connection (RFC 9293 MUST-56); a hard error
//    aborts a connection in setup, also in SYN_RCVD. Linux, by parameter
//    (`softIcmpErrorsAbortSetup`): a soft error (a net or host unreachable, a time
//    exceeded, a parameter problem) aborts a connection in setup too, the
//    widespread behavior of section 4.
//
//  - RFC 5927 - ICMP Attacks against TCP
//    Linux, by parameter (`icmpSequenceCheck`): an ICMP error whose quoted segment
//    has a sequence number outside SND.UNA to SND.NXT is ignored (section 4.1).
//    By default each ICMP error of a connection acts, as RFC 9293 section 3.9.2.2
//    says.
//
//  - RFC 2525 - Known TCP Implementation Problems
//    Section 2.5, "failure to retain above-sequence data": out-of-order segments
//    are buffered rather than discarded.
//
//  - RFC 793 - Transmission Control Protocol (obsoleted by RFC 9293)
//    The comments cite RFC 9293 where the two texts agree.
//
// <b>2. Header options and high-performance extensions</b>
//
//  - RFC 7323 - TCP Extensions for High Performance (obsoletes RFC 1323)
//    Window Scale and Timestamps, negotiated on the SYN exchange and on by default
//    (`windowScalingSupport`, `timestampSupport`), and PAWS with the idle limit of
//    24 days. The timestamps give a round-trip sample on each ACK.
//    Deviations: the timestamp clock is the simulation clock in milliseconds;
//    `windowScalingFactor` may pin the shift count instead of deriving it from
//    `advertisedWindow`.
//    Linux, by parameter: TS.Recent after the ACK check (`tsRecentAfterAckCheck`),
//    and an RST for a SYN-ACK with a foreign TSecr (`synAckTsecrCheck`).
//
//  - RFC 2018 - TCP Selective Acknowledgment Options
//    SACK-Permitted and SACK, on by default (`sackSupport`) and used when both ends
//    offer them. After a retransmission timeout the SACK marks are cleared
//    (section 5.1, a MUST). Linux, by parameter: the marks stay (`retainSackAfterRto`),
//    against that MUST, which RFC 6675 section 5.1 discusses but does not change.
//
//  - RFC 2883 - An Extension to the Selective Acknowledgement (SACK) Option for
//    TCP (D-SACK)
//    Reported on duplicate arrivals (`dsackEnabled`), and read by the undo below.
//    Linux, by parameter: a D-SACK of a repeated SYN (`dsackForRepeatedSyn`).
//
//    Options recognized on the wire: EOL, NOP, MSS, Window Scale, SACK-Permitted,
//    SACK, Timestamps, the AccECN options (kinds 172 and 174), and the Fast Open
//    option in its assigned (kind 34) and experimental (kind 254) forms.
//
// <b>3. Congestion control</b>
//
//  - RFC 5681 - TCP Congestion Control (obsoletes RFC 2581 and RFC 2001)
//    Slow start, congestion avoidance, fast retransmit and fast recovery, under
//    each algorithm class; the initial window counts the SMSS without the TCP
//    options. `TcpTahoe` implements fast retransmit only, `TcpReno` and
//    `TcpNewReno` add fast recovery. The classic classes grow the window by at
//    most one SMSS for each ACK.
//    Deviation: the congestion window is kept in bytes rather than in segments,
//    so a rule that counts segments divides the window by the effective MSS
//    first.
//    Deviation: in slow start, `TcpReno`, `TcpNewReno`, `DcTcp`, `TcpTahoe`,
//    `TcpWestwood` and `TcpVegas` grow the window only while the sender uses
//    more than half of it, as Linux (tcp_is_cwnd_limited()); RFC 7661 (experimental)
//    agrees below half (section 4.4) and grows at exactly half (section 4.3). The
//    text of RFC 5681 grows the window at each ACK that acknowledges new data, also
//    when the application or the receive window limits the sender, so the window can
//    grow without a bound that the path ever carried, and the sender can later send a
//    burst of that size; its section 3 allows the more conservative hold.
//    `cwndLimitedSlowStart = false` gives the text of RFC 5681, as INET 4.7 had it.
//    Deviation: in congestion avoidance, `TcpReno`, `TcpNewReno`, `DcTcp`,
//    `TcpTahoe`, `TcpWestwood` and `TcpVegas` grow the window only while the
//    peak segments in flight of the current window of data reaches the window,
//    as Linux (tcp_is_cwnd_limited()) does, for the same reason. RFC 7661
//    (experimental) section 4.4 says "A sender that is not cwnd-limited MUST
//    NOT increase the cwnd when ACK packets are received in this phase", where
//    this phase is its non-validated phase, in which less than half of the
//    window is in use (pipeACK < (1/2)*cwnd). So the check of slow start (cwnd
//    below twice the peak, that is, more than half of the window in use) matches
//    RFC 7661 except at exactly half, where RFC 7661 grows (section 4.3), and the
//    check of congestion avoidance is stricter and follows Linux. Linux Westwood
//    uses tcp_reno_cong_avoid(), which has the check. `TcpVegas` goes past
//    Linux: Linux Vegas has no check on the path of its own algorithm, but the
//    once-per-RTT increase of `TcpVegas` would grow the window of a sender that
//    the application limits by one segment per round trip with no bound, so
//    `TcpVegas` holds back its increases in slow start and in congestion
//    avoidance, and keeps its decrease and its once-per-RTT decision.
//    `cwndLimitedCongestionAvoidance = false` gives the text of RFC 5681 in
//    congestion avoidance, as INET 4.7 had it.
//    The room to send of `TcpReno`, `TcpNewReno`, `DcTcp` and `TcpCubic` is
//    cwnd less snd_nxt - snd_una: RFC 5681 limits the highest sequence number
//    sent to SND.UNA plus cwnd (section 2). In a fast recovery without SACK, the
//    inflation of steps 3 and 4 and the deflation of RFC 6582 leave this count
//    instead of changing cwnd, so the recorded cwnd stays at ssthresh; in a
//    SACK recovery, the count is the pipe of RFC 6675.
//    Linux, by parameter: the count of the bytes in flight of Linux
//    (tcp_packets_in_flight(), `bytesInFlightRule = "linux"`): the outstanding
//    data less the SACKed and the lost data, plus the retransmitted data, at
//    all times. Without SACK, each duplicate ACK counts as the SACK of one
//    segment; the two counts then give the same room in a fast recovery when
//    each segment is full-sized and no duplicate ACK is lost.
//    Linux, by parameter: the window update of Linux, which keeps an ACK with a
//    smaller window a duplicate ACK (`duplicateAckWindowRule`).
//
//  - RFC 3390 - Increasing TCP's Initial Window
//    The default initial window (`initialWindow = "rfc3390"`): min(4*SMSS, max(2*SMSS, 4380 bytes)). Known defect: for an SMSS from 1095 to 1460 bytes it is above the
//    upper bound 3*SMSS of RFC 5681 section 3.1 (4380 against 4344 bytes for an SMSS of 1448). `initialWindow = "rfc2001"` gives one segment.
//
//  - RFC 6928 - Increasing TCP's Initial Window (experimental)
//    IW10, which Linux uses (`initialWindow = "rfc6928"`). A route value can
//    replace the initial window (`initialCwnd`), as `initcwnd` does on Linux.
//
//  - RFC 6582 - The NewReno Modification to TCP's Fast Recovery Algorithm
//    The default algorithm (`tcpAlgorithmClass = "TcpNewReno"`): RFC 5681 section
//    4.3 recommends a recovery that copes with more than one loss in a window.
//    `TcpNewReno` and `TcpCubic` recover by RFC 6582 when SACK was not negotiated;
//    `TcpReno` recovers by RFC 5681 then.
//
//  - RFC 9438 - CUBIC for Fast and Long-Distance Networks (obsoletes RFC 8312)
//    `TcpCubic`, the algorithm of Linux. It grows by the number of segments that an
//    ACK acknowledges in slow start (RFC 3465, experimental). It grows cwnd, in slow start and in
//    congestion avoidance, only while the sender uses it (section 5.8), as Linux does, with any value
//    of `cwndLimitedSlowStart` and `cwndLimitedCongestionAvoidance`. The elapsed time t of its curve does not include a period in
//    which the sender does not use cwnd (sections 4.2 and 5.8): the start of the epoch moves forward by an idle period,
//    as Linux does when it sends with nothing in flight, and by the time from the first ACK that the check
//    stops to the first later ACK that passes it. The hybrid slow start
//    of Linux (`hystartEnabled` of ~TcpCubic) is off by default: RFC 9438 section 4.10 asks for
//    HyStart++ (RFC 9406), which is not implemented, and calls the hybrid slow
//    start experimental.
//    Deviation: the TCP-friendliness estimator keeps the fixed scale of Linux,
//    from beta = 717/1024, so a change of `beta` of ~TcpCubic does not rescale it.
//
//  - RFC 8257 - Data Center TCP (DCTCP): TCP Congestion Control for Data Centers
//    ECN-driven congestion control, in the `DcTcp` algorithm class.
//
//  - RFC 3042 - Enhancing TCP's Loss Recovery Using Limited Transmit
//    On by default (`limitedTransmitEnabled`), as RFC 5681 recommends; in every
//    algorithm class except `DumbTcp`.
//
//    Also available, and not specified by an RFC: `TcpVegas` and `TcpWestwood`,
//    from the research literature, and `TcpNoCongestionControl` and `DumbTcp`,
//    which are simplified on purpose, for teaching and for tests.
//
// <b>4. Loss detection and recovery</b>
//
//  - RFC 8985 - The RACK-TLP Loss Detection Algorithm for TCP
//    The default (`lossDetectionMode = "rack"`, `tlpEnabled`): time-based loss
//    detection and tail loss probes. It needs SACK. The minimum RTT of RACK is
//    windowed, as section 6.2 recommends, with the window of Linux, 300 s
//    (`rackMinRttWindow`). Linux, by parameter: the probe of Linux (`tlpRule`),
//    the order of Linux for RACK.rtt (`rackRttOrder`), and the ticks of the
//    reordering timer of a kernel (`rackReoTimerGranularity`).
//
//  - RFC 6675 - A Conservative Loss Recovery Algorithm Based on Selective
//    Acknowledgment (SACK) for TCP (obsoletes RFC 3517)
//    The SACK recovery of `TcpCubic`, `TcpReno` and `TcpNewReno` when SACK was
//    negotiated (`TcpTahoe`, `TcpVegas`, `TcpWestwood`, `TcpNoCongestionControl`
//    and `DumbTcp` have none), and the loss detection of
//    `lossDetectionMode = "dupthresh"`, with a DupThresh of three (`dupthresh`).
//
//  - RFC 9937 - Proportional Rate Reduction (PRR) (obsoletes RFC 6937)
//    On by default (`prrEnabled`), as RFC 8985 recommends: the window comes down
//    over the recovery instead of at once. It needs SACK. The proportional quota
//    and the delivered data of the reduction bound count in whole segments, as
//    Linux counts packets and as section 13 of the RFC allows (section 6.2 writes
//    bytes): a part of a segment sends one whole segment.
//
//  - RFC 5682 - Forward RTO-Recovery (F-RTO): An Algorithm for Detecting
//    Spurious Retransmission Timeouts with TCP
//    The SACK variant, by parameter (`frtoEnabled`), as RFC 9438 section 4.9.1
//    allows and Linux does (`tcp_frto = 2`).
//
//  - RFC 3522 - The Eifel Detection Algorithm for TCP (experimental)
//    By parameter (`lossUndoEnabled`), as Linux does: the timestamps and D-SACK
//    detect a spurious retransmission, and the window and threshold come back
//    (RFC 4015).
//
//  - RFC 4653 - Improving the Robustness of TCP to Non-Congestion Events
//    (experimental)
//    The adaptive reordering degree of Linux, by parameter
//    (`adaptiveReorderingEnabled`, `maxReordering`), not the full NCR algorithm:
//    the reordering degree grows when SACK shows reordering.
//
// <b>5. Explicit Congestion Notification</b>
//
//  - RFC 3168 - The Addition of Explicit Congestion Notification (ECN) to IP
//    ECN negotiation on the handshake, ECE and CWR, and CE processing. By default
//    a host answers an ECN request and requests nothing (`tcpEcnMode =
//    "passive"`, as Linux `tcp_ecn = 2`), as RFC 9293 SHLD-8 asks for an
//    implementation; "rfc3168" also requests ECN. ~TcpTahoe, ~TcpVegas, ~TcpWestwood and ~TcpNoCongestionControl make no cut at an ECN-Echo (section 6.1.2), so they decline ECN in each mode, with a warning in the modes that request it.
//    Linux, by parameter: no wait for the retransmission timer after an ECN-Echo
//    at a congestion window of one segment (`eceAtOneSegment`).
//
//  - RFC 9768 - More Accurate ECN Feedback in TCP (AccECN)
//    The AccECN handshake, the ACE counter, and the AccECN option
//    (`tcpEcnMode = "accecn"` or "accecn-passive", `accEcnOptionEnabled`, which
//    section 3.2.3 recommends). Linux, by parameter: the option as Linux sends it
//    (`accEcnOptionPolicy = "linux"`, `accEcnBareTimeWaitAck`), and ECT on each
//    segment of an AccECN or DCTCP connection (`ecnMarkAll`).
//
//  - RFC 8311 - Relaxing Restrictions on Explicit Congestion Notification (ECN)
//    Experimentation
//    What lets AccECN use the reserved bit.
//
//  - RFC 3540 - Robust Explicit Congestion Notification (ECN) Signaling with
//    Nonces (historic, obsoleted by RFC 8311)
//    Not implemented: the bit of the nonce sum is the AE bit of AccECN.
//
// <b>6. Path MTU discovery</b>
//
//  - RFC 1191 - Path MTU Discovery
//  - RFC 8201 - Path MTU Discovery for IP version 6 (obsoletes RFC 1981)
//    On by default (`pmtudEnabled`), as RFC 9293 section 3.7.2 strongly
//    recommends: TCP sets DF in each IPv4 segment, and an ICMPv4 Fragmentation
//    Needed or an ICMPv6 Packet Too Big lowers the MSS and sends the segment again;
//    the MSS option keeps its value (Linux, by parameter: `mssOptionFollowsPathMtu`).
//    After `pmtudTimeout` the original MSS comes back, to probe for a larger path MTU.
//
//  - RFC 4821 - Packetization Layer Path MTU Discovery
//    By parameter (`mtuProbing = 2`, off by default as in Linux): a search between
//    `baseMss` and the MSS of the peer, with one probe segment from queued data,
//    under the preconditions of Linux `tcp_mtu_probe()`. The route MTU bounds the
//    search (`pathMtu`, `TcpSocket::setPathMtu()`).
//    Deviations:
//     - The search goes upward only. No black-hole detector exists, so
//       `mtuProbing = 1` is the same as off.
//     - A retransmission into the range of a probe ends it as lost, with the
//       congestion response of the algorithm, a SHOULD NOT of section 7.6.2.
//     - After a lost probe, the next probe waits for no probe timeout: it goes
//       as soon as the preconditions of Linux hold again. Sections 7.4 and
//       7.6.2 forbid a probe before that timeout, at the simplest as many
//       round trips as the congestion window has packets.
//     - The search does not run again after a probe interval.
//
// <b>7. Connection setup acceleration</b>
//
//  - RFC 7413 - TCP Fast Open (experimental)
//    Client and server, by parameter (`fastopenClientEnabled`,
//    `fastopenServerEnabled`): the cookie request and validation, data on the SYN,
//    the fallback paths, and the experimental option of section 9 and RFC 6994
//    (`fastopenExpOptionEnabled`). RFC 7413 leaves the cookie to the server: with
//    `fastopenKey` set, the cookie is that of Linux (SipHash-2-4 over the address
//    pair); with it empty, the default, the same hash with a key from the RNG.
//
// <b>8. Recognized on the wire but not implemented</b>
//
// The option kinds of these documents are listed, commented out, in the header
// definitions (`TcpHeader.msg`), as a record of the numbers that are taken. Nothing
// generates them, and an arriving option of one of these kinds is decoded as an
// unknown option.
//
//  - RFC 2385 - Protection of BGP Sessions via the TCP MD5 Signature Option
//    (obsoleted by RFC 5925)
//  - RFC 5925 - The TCP Authentication Option
//  - RFC 5482 - TCP User Timeout Option
//  - RFC 4782 - Quick-Start for TCP and IP
//  - RFC 4727 - Experimental Values in IPv4, IPv6, ICMPv4, ICMPv6, UDP, and TCP
//    Headers, and RFC 3692 - Assigning Experimental and Testing Numbers
//    Considered Useful. These reserve the option kinds 253 and 254 for
//    experiments; kind 254 carries the experimental Fast Open option of section 7.
//  - RFC 1072 - TCP Extensions for Long-Delay Paths (Echo and Echo Reply)
//  - RFC 1146 - TCP Alternate Checksum Options
//  - RFC 1644 - T/TCP -- TCP Extensions for Transactions Functional Specification
//    (the CC, CC.NEW and CC.ECHO options)
//  - RFC 1693 - An Extension to TCP: Partial Order Service
//  - RFC 6247 - Moving the Undeployed TCP Extensions RFC 1072, RFC 1106, RFC 1110,
//    RFC 1145, RFC 1146, RFC 1379, RFC 1644, and RFC 1693 to Historic Status
//  - RFC 7805 - Moving Outdated TCP Extensions and TCP-Related Documents to
//    Historic or Informational Status
//
// <b>Remaining gaps</b>
//
//  - Urgent data, as described under RFC 9293 above.
//  - Flow control between TCP and the application is opt-in: a connection opened
//    in "autoread" mode delivers the received data to the application at once, so
//    its advertised window never closes. A connection opened in explicit-read mode
//    (`autoRead = false`, then READ commands) has a receive buffer that fills up.
//    The `tcpRcvQueueDrops` statistic counts a segment dropped because the buffer
//    was full.
//  - The receive buffer is counted at the granularity of the skb truesize of
//    Linux; it bounds the window only with `windowShrinkAllowed`,
//    `windowAutoTuning`, or a size that an application locks (as SO_RCVBUF,
//    `TcpSocket::setReceiveBufferSize()`); else the window follows unread bytes.
//  - HyStart++ (RFC 9406) is not implemented.
//
simple Tcp extends SimpleModule like ITcp
{
    parameters:
        @class(Tcp);

        // the module
        string checksumMode @enum("declared", "computed") = default("declared");
        double stopOperationTimeout @unit(s) = default(2s);    // the stop of the node: the longest wait for the connections; each connection that its application left open gets the CLOSE call of RFC 9293 (a FIN), and the stage of TCP ends when each connection has its data and FIN acknowledged (FIN_WAIT_2, TIME_WAIT or CLOSED), or at this timeout; then it deletes the connections. While it waits, TCP ignores the commands of the applications and sends them nothing, because they are down already. 0s: the connections end at once, without a segment
        double stopOperationExtraTime @unit(s) = default(0s);    // the stop of the node: the time after the wait for the connections during which the layers below TCP stay up, while TCP is down already; 0s or a negative value: no extra time

        // connection setup and header options
        volatile int initialSendSequenceNumber = default(-1); // the initial send sequence number (ISS) of each connection; volatile, so a distribution gives each connection its own value; -1: from the clock, one tick in 4 microseconds (RFC 9293 section 3.4.1); the clock has no keyed function F of SHLD-1 (ISN = M + F), which is not implemented; a fixed value or a distribution departs from MUST-8, which asks for a clock-driven ISS, as a simulation choice
        int mss = default(-1); // Maximum Segment Size (header option): the largest segment text that this host sends and announces. -1: the MSS of the address family for an MTU of 1500 bytes, 1460 for IPv4 and 1440 for IPv6, when the peer is known; else at least 88 (Linux TCP_MIN_MSS)
        bool sendMssOption = default(true); // send the MSS option in the SYN and the SYN-ACK; false: leave it out, as some peers do (the other side then assumes the default send MSS of RFC 9293 MUST-15); false departs from RFC 9293 SHLD-5, which asks for the option in every SYN when the receive MSS differs from the default 536 for IPv4 or 1220 for IPv6
        bool alignOptions = default(true); // align each TCP option with NOP options before it, as before; false: no NOPs, and End of Option List bytes pad the option area (for peers that compare the exact option layout)
        bool windowScalingSupport = default(true); // Window Scale (RFC 7323) support (header option) (WS will be enabled for a connection if both endpoints support it)
        int windowScalingFactor = default(-1); // Window Scaling Factor given as a shift count. Valid values are 0..14, and -1 for automatic selection, as Linux tcp_select_initial_window(): ilog2 of the largest window that the connection can offer, advertisedWindow, or with windowAutoTuning and a receive buffer that SO_RCVBUF does not lock, receiveBufferMax (Linux takes tcp_rmem[2]), less 15, from 0 to 14; RFC 7323 leaves the value free, and a window in the 2^s - 1 bytes below 2^(16+s) gets s, one less than the smallest shift count that represents it, so the connection offers at most 65535 << s; an advertisedWindow above 65535 << the factor (with -1: << 14) stops the run with an error at the open
        bool timestampSupport @mutable = default(true); // Timestamps (RFC 7323) support (header option) (TS will be enabled for a connection if both endpoints support it). Each connection reads it at its open, so a run can change it as the host-wide sysctl net.ipv4.tcp_timestamps
        bool sackSupport = default(true); // Selective Acknowledgment (RFC 2018, 2883, 6675) support (header option): SACK is in use on a connection when both ends support it; an algorithm without SACK recovery (TcpTahoe, TcpVegas, TcpWestwood, TcpNoCongestionControl, DumbTcp) turns it off in both directions, so such a host offers no SACK-Permitted and sends no SACK blocks
        int synRetries = default(12); // the retransmissions of a SYN or of a SYN-ACK, after which the open fails (Linux net.ipv4.tcp_syn_retries, its default: 6; Linux has tcp_synack_retries for the SYN-ACK); they alone limit the setup, by count, the linear timeouts of synLinearTimeouts included, where Linux ends the open of a SYN at the expiry after tcp_syn_retries plus tcp_syn_linear_timeouts retransmissions or at the time of tcp_syn_retries doubled timeouts from the initial RTO, whichever comes first (tcp_write_timeout()), so without linear timeouts at the same expiry as here: with the defaults, an open fails after about 24 minutes, and RFC 9293 section 3.8.3 asks for at least 3 minutes (MUST-23); a value with which an open fails before 3 minutes, such as 2 with an initial RTO of 1 s (after 7 s), departs from MUST-23
        bool sendDataWithFirstAck = default(true); // an active open sends data that waits at the end of the handshake with the ACK of the SYN-ACK; false: a bare ACK first, and then the data
        bool resendSynAckForRepeatedSyn = default(false); // a SYN that arrives again in SYN_RCVD of a passive open (its SYN-ACK was lost) gets the SYN-ACK again at once, as Linux (tcp_check_req()); true departs from the text of RFC 9293 section 3.10.7.4 (see RFC 9293 in the documentation above), which answers this unacceptable segment with the plain ACK, which the peer in SYN-SENT drops (section 3.10.7.3). false: it gets the plain ACK <SEQ=SND.NXT><ACK=RCV.NXT> of that text, as INET 4.7 did, and the SYN-ACK goes out again when its retransmission timer expires, or at once for a SYN that requests AccECN of a server in AccECN mode (RFC 9768 section 3.2.3.2.2, SHOULD). A simultaneous open always gets the plain ACK
        // Linux behaviors (no RFC)
        int synLinearTimeouts = default(0); // the first retransmissions of a SYN that keep the initial timeout before it doubles, as Linux net.ipv4.tcp_syn_linear_timeouts (its default: 4): with 4 and an initial RTO of 1 s, the SYN timeouts are 1, 1, 1, 1, 1, 2, 4 s; 0: the timeout doubles at each expiry (RFC 6298 section 5.5). synRetries counts these retransmissions too, so the linear timeouts shorten the setup: with 6 retries and 4 linear timeouts, the open fails after about 11 s, where Linux, which adds tcp_syn_linear_timeouts to the count of a SYN (tcp_write_timeout()), sends 10 retransmissions and gives up after about 131 s. A value above 0 departs from the MUST of RFC 6298 (5.5), which doubles the timeout at each expiry
        bool syncookiesAlways = default(false); // model Linux tcp_syncookies=2 (a SYN cookie on every passive open): the cookie quantizes the MSS of the peer down to the IPv4 msstab {536, 1300, 1440, 1460} of net/ipv4/syncookies.c; the other options stay exact
        bool dropSynData = default(false); // the data of a SYN that Fast Open does not accept is dropped, so the SYN-ACK acknowledges only the SYN and the client sends the data again, as Linux (tcp_conn_request() keeps no data of such a SYN); false: the data waits in the receive queue until the handshake ends (RFC 9293 section 3.10.7.2); true departs from that section, which queues the text of a SYN for processing later (a lowercase "should")

        // receive window and buffer
        int advertisedWindow = default(65535); // the receive window that this host offers, in bytes; receiveBufferSize, when set, limits it too; above 65535 it needs window scaling, and a SYN or a SYN-ACK offers at most 65535, because its window is not scaled (RFC 7323 section 2.2); at most 65535 << windowScalingFactor bytes (with -1: 65535 << 14 = 1073725440), else an error at the open
        double receiveBufferSize @unit(B) = default(-1B); // the receive buffer, apart from the advertised window (Linux sk_rcvbuf): the unread data and the out-of-order data use it, and the offered window is the smaller of its free space and the advertised window less the unread data; -1B: the buffer is the advertised window, as before
        bool windowShrinkAllowed = default(false); // the offered window follows the free receive buffer and may move its right edge back, as Linux with tcp_shrink_window=1, only while a non-zero receive window scale is in effect (without one, the right edge does not move back and moves by whole segments of the peer, as for a buffer that SO_RCVBUF locks): the buffer is charged with the truesize of the skb of each segment, and the free buffer counts at the measured ratio of payload to truesize; the first offer is half the buffer. RFC 9293 says that a receiver SHOULD NOT shrink the window (SHLD-14), and after a shrink the right edge moves forward by a few bytes at a time, as Linux, where RFC 9293 asks to avoid small increments of the right edge (MUST-39); after a shrink, a segment without data that starts beyond the window but not beyond the highest edge offered stays acceptable, as Linux tcp_sequence(), where Table 6 of RFC 9293 section 3.10.7.4 rejects it and asks for an ACK
        // Linux behaviors (no RFC)
        bool windowAutoTuning = default(false); // receive window auto-tuning, as Linux (tcp_grow_window()): the offered window starts at advertisedWindow and grows with each received data segment toward a clamp and only into the free buffer at the measured ratio of payload to truesize (tcp_space()); the clamp starts at half the receive buffer and moves to the buffer at that ratio at the first full-sized segment (tcp_measure_rcv_mss()); needs receiveBufferSize, else an error; a received data segment costs the truesize of the skb of a Linux tun device, as packetdrill uses, with 232 bytes for struct sk_buff: 2280 bytes for 1000 bytes of data, where Linux aligns struct sk_buff to the cache line of 64 bytes (SKB_TRUESIZE()) and counts 2304; the clamp is at most 65535 << the shift count in effect, as Linux sets it at the SYN (tcp_select_initial_window()), where Linux does not bound the clamp that the ratio moves, and then keeps a receive window above the largest window that its window field carries; the offer is at most the free buffer at the measured ratio (tcp_space()), with the receiver SWS avoidance of Linux (__tcp_select_window()); an out-of-order segment grows the offer only with SACK, before its charge (tcp_data_queue_ofo())
        double receiveBufferLowRtt @unit(s) = default(1ms); // windowAutoTuning: below this receive RTT, Dynamic Right-Sizing grows the receive buffer in proportion to the RTT; above it, the buffer may double each RTT, as for slow start (Linux net.ipv4.tcp_rcvbuf_low_rtt)
        double receiveBufferMax @unit(B) = default(32MiB); // windowAutoTuning: the largest receive buffer that auto-tuning reaches, by Dynamic Right-Sizing, out-of-order data or the overflow of its memory (Linux net.ipv4.tcp_rmem[2], 32 MiB on a usual host)
        bool windowUpdateAfterRead = default(false); // true: as Linux (__tcp_cleanup_rbuf()), a READ after which the receiver can offer at least twice the window that is still open sends that window at once in an ACK; false: the new window goes with the next ACK, as the receiver SWS avoidance and the delayed ACK of RFC 9293 (section 3.8.6.2.2) decide
        bool acceptBeyondBufferAtEmptyQueue = default(false); // accept a whole in-order segment that reaches beyond the receive buffer when the receive queue is empty, as Linux does (tcp_data_queue()); the window is then zero until the application reads. false: drop such a segment; true can take data beyond the offered window, a departure from RFC 9293 section 3.10.7.4, which processes a segment only up to the right edge of the window (the idealized segment that does not exceed the window)
        bool urgentOutOfBand = default(false); // true: as Linux without SO_OOBINLINE, the last byte of received urgent data leaves the stream, and a read stops before it (tcp_check_urg(), tcp_recvmsg()); INET does not deliver that byte, which Linux gives to recv(MSG_OOB); true departs from RFC 9293 section 3.8.5, whose urgent pointer marks a point in the data stream, so the urgent data stay in the stream
        bool dropBeyondWindowEdge = default(false); // true: as Linux (tcp_sequence()), a segment whose data ends beyond the highest window edge offered is dropped whole, unless it starts within that edge and the in-order receive queue is empty; false: the window test of RFC 9293 section 3.10.7.4, after which only the receive buffer limits the data

        // acknowledgments
        bool delayedAcksEnabled = default(true); // Delayed ACK algorithm (RFC 1122) enabled/disabled
        double delayedAckTimeout @unit(s) = default(200ms); // with delayedAcksEnabled, the longest delay of an ACK (RFC 9293 MUST-40: less than 0.5 s); 0 or more, 0s: no delay
        int delayedAckFrameCount = default(2); // with delayedAcksEnabled, the ACK goes at once when this number of full-sized segments waits for it, or when the unacknowledged data reach this number times RMSS, the MSS that this host announced (RFC 9293 SHLD-19: an ACK for at least each second full-sized segment or 2*RMSS bytes of new data); at least 1
        bool dsackEnabled = default(this.sackSupport); // report duplicate segments by D-SACK blocks (RFC 2883), when SACK is in use
        // Linux behaviors (no RFC)
        bool adaptiveDelayedAcks = default(false); // with delayedAcksEnabled, the delayed ACK of Linux: a quickack budget (ACKs at once at the start of a connection, after out-of-order data and after a long pause), an adaptive delay (ATO: from 40 ms, after the gaps between arrivals, at most the SRTT and 200 ms) in place of delayedAckTimeout, and a pingpong mode, which delays the ACKs of interactive traffic; outside that mode, a READ that empties the receive queue sends the delayed ACK of a short or pushed segment at once (__tcp_cleanup_rbuf()); false: the delayed ACK of RFC 9293 section 3.8.6.3 (delayedAckTimeout, delayedAckFrameCount)

        // sending data
        bool nagleEnabled = default(true); // Nagle's algorithm (RFC 896) enabled/disabled; TcpSocket::setNoDelay() (TCP_NODELAY) sets it for one connection
        bool pushLastBufferedSegment = default(true); // set PSH on the last buffered segment, after which no queued data waits (RFC 9293 section 3.9.1.2, MUST-61), because the SEND of INET has no PUSH flag; pushSegmentsOnWriteBoundary replaces this rule with that of Linux; false: no PSH by this rule, a departure from MUST-61, as LegacyTcp has it
        string zeroWindowProbe @enum("rfc","linux") = default("rfc"); // the probe of a zero window. "rfc": the first unacknowledged octet, as RFC 9293 section 3.8.6.1 says ("at least one octet of new data (if available), or retransmit"); "linux": a segment without data with SEG.SEQ = SND.UNA - 1, which the receiver answers with an ACK, as Linux (tcp_xmit_probe_skb()); "linux" departs from that text of section 3.8.6.1 (a lowercase "must"), because its probe carries no octet; the ACK of an "rfc" probe counts as no duplicate ACK, although the conditions of RFC 5681 section 2 hold for it, because the probe octet lies beyond a zero window, so its ACK shows no lost or reordered segment, the event that a duplicate ACK reports (rfc5681.txt:421-424)
        double maxPersistTimeout @unit(s) = default(60s); // the upper limit of the interval of the zero-window probes, which starts at the RTO and doubles at each probe (RFC 9293 SHLD-29, SHLD-30); it limits the first interval too; more than 0; a value below the RTO sends the first probe before one RTO, a departure from SHLD-29
        // Linux behaviors (no RFC)
        bool swsOverrideAfterRto = default(false); // the interval of the override timeout of the sender silly-window-syndrome avoidance, which sends held data when the window is open but too small to use and nothing is in flight (RFC 9293 section 3.8.6.2.1, rule (4)). true: one RTO, at most maxPersistTimeout, as Linux, which sends such data from its probe timer (tcp_probe_timer(), tcp_write_wakeup()); false: the RTO held in the range 0.1 s to 1.0 s of the RFC, at most maxPersistTimeout; true with an RTO above 1 s departs from that range (a lowercase "should")
        bool minshallNagle = default(false); // with nagleEnabled, the variant of Minshall, as Linux (tcp_minshall_check()): a small segment waits only while an earlier small segment is not acknowledged, so a flight of full-sized segments does not hold the end of a write; false: the Nagle algorithm of RFC 9293 section 3.7.4, where a small segment waits while any data is not acknowledged
        bool pushSegmentsOnWriteBoundary = default(false); // set PSH as Linux: on the segment that ends a write without MSG_MORE (tcp_mark_push()), on the last segment of a GSO burst of new data (tcp_transmit_skb()), in a write longer than half the largest window (forced_push()), and on the segment that ends the data of a Fast Open SYN; false: the PSH of pushLastBufferedSegment, and PSH on a partial segment that TCP_CORK or MSG_MORE held
        int notsentLowat @unit(B) = default(-1B); // TCP_NOTSENT_LOWAT (a Linux socket option, no RFC): a low-water mark on the unsent bytes: when they reach it, TCP sends no TCP_I_SEND_MSG until twice of them are below it, which it checks when it sends a segment and when the mark changes, and then it sends one, as Linux stops a write at the mark and wakes the writer at half of it (tcp_stream_memory_free(), also from the setsockopt); TcpSocket::setNotsentLowat() sets it for one connection; -1B: off

        // congestion control
        string tcpAlgorithmClass @examples("TcpCubic", "TcpVegas", "TcpWestwood", "DcTcp", "TcpNewReno", "TcpReno", "TcpTahoe", "TcpNoCongestionControl") = default("TcpNewReno"); // the NED type of the algorithm of each connection, its submodule algorithm: a type of the package inet.transportlayer.tcp.flavours, or a qualified NED type name; the open command of a socket can choose another one. An algorithm without SACK recovery turns sackSupport off
        string initialWindow @enum("rfc2001","rfc3390","rfc6928") = default("rfc3390"); // the initial congestion window: "rfc2001" = 1 SMSS; "rfc3390" = min(4*SMSS, max(2*SMSS, 4380 bytes)), the upper bound of RFC 5681 section 3.1; "rfc6928" = min(10*SMSS, max(2*SMSS, 14600 bytes)), as Linux; "rfc6928" departs from two MUSTs of RFC 5681 section 3.1 (RFC 6928 is experimental): the window is above the upper bound, and it falls to one segment only after the second SYN or SYN-ACK retransmission (RFC 6928 section 2), where RFC 5681 asks for one segment after the first; "rfc3390" falls at the first
        int initialCwnd = default(0); // the initial congestion window in segments, in place of initialWindow, as the initcwnd of a Linux route (dst_metric(RTAX_INITCWND)); 0: initialWindow
        int initialSsthresh = default(0xFFFFFFFF); // the first slow-start threshold of each algorithm with slow start, in bytes; RFC 5681 section 3.1: it "SHOULD be set arbitrarily high"; 1 to 4294967295. The default, 4294967295, is no threshold: the signal ssthresh records it as inf
        bool limitedTransmitEnabled = default(true); // Limited Transmit algorithm (RFC 3042) enabled/disabled, for each algorithm class but DumbTcp
        bool cwndLimitedSlowStart = default(true); // the slow start of TcpReno, TcpNewReno, DcTcp, TcpTahoe, TcpWestwood and TcpVegas grows cwnd only while cwnd is below twice the peak segments in flight of the current window of data, as Linux (tcp_is_cwnd_limited()), so a window that the sender does not use does not grow; RFC 7661 (experimental) agrees while less than half of cwnd is in use (section 4.4), and grows at exactly half (its validated phase, section 4.3); a deliberate deviation from the text of RFC 5681, whose section 3 allows a sender to be more conservative (see RFC 5681 in the documentation above). false: each ACK that acknowledges new data grows cwnd by at most one SMSS, as RFC 5681 section 3.1 says and INET 4.7 did, also for a sender that the application or the receive window limits. TcpCubic has the limit with either value (RFC 9438 section 5.8)
        bool cwndLimitedCongestionAvoidance = default(true); // the congestion avoidance of TcpReno, TcpNewReno, DcTcp, TcpTahoe, TcpWestwood and TcpVegas grows cwnd only while the peak segments in flight of the current window of data reaches cwnd, as Linux (tcp_is_cwnd_limited()) does, so a window that the sender does not use does not grow; a deliberate deviation from the text of RFC 5681, whose section 3 allows a sender to be more conservative (see RFC 5681 in the documentation above). RFC 7661 (experimental) section 4.4 says "A sender that is not cwnd-limited MUST NOT increase the cwnd when ACK packets are received in this phase", where this phase is its non-validated phase, in which less than half of cwnd is in use (pipeACK < (1/2)*cwnd), and from half of cwnd in use it grows cwnd by the standard methods (its validated phase, section 4.3), so this check is stricter than RFC 7661 and follows Linux. false: each ACK that acknowledges new data grows cwnd by about SMSS*SMSS/cwnd, as RFC 5681 section 3.1 says and INET 4.7 did, also for a sender that the application or the receive window limits. TcpCubic has the limit with either value (RFC 9438 section 5.8)
        string bytesInFlightRule @enum("rfc","linux") = default("rfc"); // the count of the bytes in flight that cwnd limits, in TcpReno, TcpNewReno, DcTcp and TcpCubic: the room to send is cwnd less this count (TcpTahoe, TcpWestwood and TcpVegas always count snd_nxt - snd_una). "linux": as Linux tcp_packets_in_flight(), the outstanding bytes less the SACKed and the lost bytes, plus the retransmitted bytes, at all times; without SACK, each duplicate ACK counts as the SACK of one segment (tcp_add_reno_sack()), and a timeout marks all outstanding data lost; a fast recovery without SACK keeps cwnd at ssthresh and does not inflate it. "rfc": snd_nxt - snd_una, the sequence rule of RFC 5681 section 2; in a fast recovery without SACK less the window inflation of RFC 5681 section 3.2 steps 3 and 4 and RFC 6582 section 3.2 step 3, by which cwnd is not inflated but the room to send is the same; in a SACK recovery the pipe of RFC 6675 section 4 (SetPipe()). Limited Transmit keeps its own rules in both (RFC 3042; RFC 6675 section 5 step (3)); "linux" breaks the MUST NOT of RFC 5681 section 2 (no data above SND.UNA plus the smaller of cwnd and rwnd) when SACKed or lost data drop out of its count outside a recovery, and at a partial ACK it sends more than the deflated window of RFC 6582 section 3.2 step 3 allows

        // loss detection and recovery
        string lossDetectionMode @enum("dupthresh","rack") = default("rack"); // SACK loss detection: classic DupThresh (RFC 6675) or RACK time-based (RFC 8985). RACK requires sackSupport.
        int dupthresh = default(3); // the duplicate ACK threshold of the fast retransmit (RFC 5681, RFC 6675) of each algorithm class but DumbTcp; with RACK, the number of SACKed segments at which the reordering window becomes 0; the start of the learned reordering degree; at least 1
        string duplicateAckWindowRule @enum("rfc","linux") = default("rfc"); // which window of an ACK that acknowledges no new data is a window update, and so no duplicate ACK (RFC 5681 section 2, condition (e)), for each algorithm class but DumbTcp. "rfc": any change of the window, as condition (e) says ("the advertised window in the incoming acknowledgment equals the advertised window in the last incoming acknowledgment"); "linux": a larger window or a zero window, as Linux (tcp_may_update_window(), FLAG_WIN_UPDATE), so a smaller window, which a receiver can offer when out-of-order data takes its buffer (windowShrinkAllowed), keeps the duplicate ACK
        bool tlpEnabled = default(true); // Tail Loss Probe (RFC 8985 section 7): about two SRTTs after the last transmission or ACK of new data, send one probe, so that its ACK starts the repair of a lost tail before the RTO. Requires sackSupport and lossDetectionMode "rack": "TLP requires RACK" (RFC 8985 section 4), so lossDetectionMode "dupthresh" sends no probe.
        string tlpRule @enum("rfc","linux") = default("rfc"); // the probe of tlpEnabled. "rfc": RFC 8985 section 7: no probe without an RTT sample since the last probe or the start of the connection (section 7.3, condition 2), the RTO re-armed to now + RTO after each attempt, a sent or a skipped probe (section 7.3), PTO = 2*SRTT when more than one segment is in flight (section 7.2), and an ACK that leaves a SACKed segment outstanding cancels a pending PTO (sections 7.2 and 8); "linux": as Linux tcp_schedule_loss_probe() and tcp_send_loss_probe(): no condition 2, the RTO keeps its time when no probe goes out (tcp_rearm_rto()), 2 ms more when more than one segment is in flight (TCP_TIMEOUT_MIN_US), and a pending PTO stays at an ACK that SACKs data (tcp_set_xmit_timer()); "linux" departs from two MUSTs of section 7.3: condition 2, and the re-arm of the RTO after a skipped probe. With both values no PTO starts while a segment is SACKed (section 7.2), and a segment is SACKed only when it is SACKed whole, as RACK.segs_sacked counts segments (rfc8985.txt:554-556) and Linux tags a segment only when a SACK block covers it whole (tcp_match_skb_to_sack())
        bool prrEnabled = default(true); // Proportional Rate Reduction (RFC 9937) in a SACK recovery: at each ACK cwnd is pipe + sndcnt, so the window approaches ssthresh over the ACKs of the recovery, and its end sets cwnd = ssthresh; false: the recovery of RFC 6675 alone, which sets cwnd = ssthresh at its start (step (4.2)) and keeps it, while the pipe limits what it sends; neither inflates cwnd. Requires sackSupport: a fast recovery without SACK keeps the recorded cwnd at ssthresh in both (see the documentation above)
        bool frtoEnabled = default(false); // F-RTO spurious-RTO detection (RFC 5682, SACK-enhanced; Linux tcp_frto=2). Requires sackSupport. F-RTO decides at the first ACK after the timeout: the steps 2.b and 3 of RFC 5682 (new data, then the decision at the second ACK) are not modeled, so a delay spike with an ACK for each segment is not detected. As Linux (tcp_process_loss()), that ACK shows a spurious timeout when it acknowledges or SACKs data that was sent only once, also when it covers all the data sent (RecoveryPoint), where step 2a of RFC 5682 section 3.1 reverts to the conventional RTO recovery
        double rackMinRttWindow @unit(s) = default(300s); // the window of the minimum RTT of RACK (RFC 8985 section 6.2 step 1: the sender "SHOULD track a windowed min-filtered estimate of recent RTT measurements", without a length): the minimum of the RTT samples of the last window, by the filter of Linux tcp_update_rtt_min() (win_minmax); 300 s as the default of Linux tcp_min_rtt_wlen; -1s: no window, the minimum of all samples of the connection, as INET 4.7. Another value that is not positive stops the run with an error
        string rackRttOrder @enum("rfc","linux") = default("rfc"); // which of the segments that one ACK delivers gives RACK.rtt (RFC 8985 section 6.2 step 2), with lossDetectionMode "rack". "rfc": the most recently sent one, as RACK_update() takes them "in ascending order of Segment.xmit_ts" (rfc8985.txt:565-569, 694-704); "linux": the cumulatively acknowledged one with the highest sequence number, also when the ACK SACKs a segment that was sent later, as Linux tags the SACKed segments first, then calls tcp_rack_advance() for the cumulatively acknowledged ones in sequence order and keeps the RTT of the last one (tcp_input.c:1603, 3665), so an older segment whose ACK the receiver delayed gives a longer RACK.rtt, and RACK marks a lost segment later; "linux" departs from that order of RACK_update()
        bool lossUndoEnabled = default(false); // Undo a spurious cwnd/ssthresh reduction when D-SACK (RFC 2883) or timestamps (RFC 3522 Eifel) reveal the retransmission was unnecessary. Requires sackSupport.
        // Linux behaviors (no RFC)
        double rackReoTimerGranularity @unit(s) = default(0s); // model the kernel's jiffy-quantized REO timeout arming (Linux usecs_to_jiffies(timeout + TCP_TIMEOUT_MIN_US), tcp_recovery.c:107: the delay plus 2 ms, rounded UP to this granularity, e.g. 4ms for an HZ=250 kernel); a sub-tick RACK deadline then fires whole ticks later, letting a dupthresh-timed SACK enter recovery first, as real kernels do. 0 = exact (default INET behavior)
        bool adaptiveReorderingEnabled = default(false); // Grow the reordering degree (dynamic DupThresh) when SACK reveals reordering, so persistent reordering stops causing spurious fast retransmits. Requires sackSupport.
        int maxReordering = default(300); // Upper bound on the learned reordering degree in segments (Linux tcp_max_reordering); at least dupthresh.
        bool retainSackAfterRto = default(false); // false: a retransmission timeout clears the SACKed marks of the scoreboard (RFC 2018 section 5, a SHOULD, and section 5.1, a MUST, because the receiver may renege, section 8; RFC 5682 step 1); true: the marks survive the timeout, as Linux keeps them, a departure from that MUST, which RFC 6675 section 5.1 calls too strong in the view of some but does not change

        // retransmission timeout
        double initialRto @unit(s) = default(1s); // the retransmission timeout before the first RTT measurement, also the first timeout of a SYN and of a SYN-ACK (RFC 6298 section 2.1: 1 s; 3 s is the value of RFC 1122)
        double minRexmitTimeout @unit(s) = default(1s); // the lower limit of the retransmission timeout (RFC 6298 section 2.4: 1 s; Linux: 200 ms)
        double maxRexmitTimeout @unit(s) = default(240s); // the upper limit of the retransmission timeout (RFC 6298 section 2.5: at least 60 s)
        int maxRexmitCount = default(12); // the retransmissions of one segment, after which the connection aborts (R2 of RFC 9293 section 3.8.3, as a count); with the doubled timeouts the count gives the time of R2, which SHLD-11 asks to be at least 100 s, so a small count, such as 2 with an RTO of 1 s (an abort 7 s after the first transmission), departs from SHLD-11 as a simulation choice; 0: the connection aborts at the first timeout, without a retransmission
        // Linux behaviors (no RFC)
        bool rtoVarianceFloor = default(false); // false: RTO = SRTT + 4*RTTVAR, rounded up to minRexmitTimeout (RFC 6298 sections 2.3 and 2.4); true: RTO = SRTT + max(4*RTTVAR, minRexmitTimeout), as Linux (tcp_set_rto()), whose minimum limits the variance term; true departs from the MUST of RFC 6298 (2.2) and (2.3), RTO <- SRTT + max(G, K*RTTVAR), in which the clock granularity G, not the minimum, limits the variance term
        bool seedRttFromHandshake = default(false); // Seed the RTT estimator (srtt/rttvar/RTO) from the SYN<->SYN-ACK exchange, as Linux does. The first-flight RTO becomes RTT-scaled instead of the initial RTO.

        // Explicit Congestion Notification (ECN, AccECN)
        string tcpEcnMode @mutable @enum("off","passive","rfc3168","accecn","accecn-passive") = default("passive"); // ECN: "off": no ECN; "passive": answer an ECN-setup SYN (RFC 3168), but request no ECN in an active open (Linux tcp_ecn=2, its default); "rfc3168": request and answer ECN; "accecn": request Accurate ECN (RFC 9768), and answer it and ECN; "accecn-passive": answer Accurate ECN and ECN, but request nothing. Each connection reads it at its open. A tcpAlgorithmClass that makes no cut at an ECN-Echo (TcpTahoe, TcpVegas, TcpWestwood, TcpNoCongestionControl) declines ECN in each mode, with a warning in "rfc3168" and "accecn"
        string eceAtOneSegment @enum("rfc","linux") = default("rfc"); // the response of the classic algorithm classes to an ECN-Echo at a congestion window of one segment, which cannot halve. "rfc": reset the retransmission timer and send no new data until it expires, as RFC 3168 section 6.1.2 says ("The sending TCP will then be able to send a new packet only when the retransmit timer expires"); "linux": neither, as Linux, which enters CWR and sends new data as the ACKs arrive (tcp_enter_cwr(), tcp_cwnd_reduction())
        bool accEcnOptionEnabled @mutable = default(true); // AccECN: send the AccECN option, which gives the byte counts of each ECN codepoint (RFC 9768 section 3.2.3: RECOMMENDED); false: only the ACE field (Linux tcp_ecn_option=0). Each connection reads it at its open
        // Linux behaviors (no RFC)
        string accEcnOptionPolicy @enum("rfc","linux") = default("rfc"); // AccECN: when the option goes out and which fields it has. "rfc": the recommended scheme of RFC 9768 section 3.2.3.3: after a byte count changed, with each field that ever changed, in the order that needs fewer fields, and in order 0 (kind 172) when both orders need the same number, which RFC 9768 leaves free (section 3.2.3: "whichever order is more efficient"), and with each field, in order 0, on the SYN-ACK and on the first segments of the client (section 3.2.3.2.1); "linux": as Linux tcp_ecn_option=2: on each segment but the bare ACKs of accEcnBareTimeWaitAck, kind 174 with each field that fits, but only after the peer sent an option (section 3.2.3.2.3 asks to send it also then); "linux" also counts a duplicate segment that ends at RCV.NXT in the ACE field and the byte counts, as Linux, where RFC 9768 section 3.2 counts only Acceptable packets (MUST), and such a segment is not acceptable by the test of RFC 9293 section 3.10.7.4
        bool accEcnBareTimeWaitAck = default(false); // AccECN: the ACKs of TIME_WAIT carry no ACE field, as in Linux, whose time-wait socket sends them (tcp_v4_send_ack(), which sets only the ACK bit), and no AccECN option either; after a CLOSE without halfClose, Linux keeps only a time-wait socket from FIN_WAIT_2 on (tcp_time_wait()), so the ACKs of FIN_WAIT_2 are bare too, also the ACK of the FIN of the peer; false: they carry it, as each ACK after the handshake (RFC 9768 section 3.2.2.2: MUST); true departs from that MUST
        bool ecnMarkAll = default(false); // ECN: ECT also on the pure ACKs, FINs, retransmissions and window probes of an AccECN connection (RFC 9768) and of a DCTCP connection, as Linux does (tcp_ecn_send()), against the MUST NOTs of RFC 3168 sections 6.1.4 to 6.1.6; RFC 8257 section 4.1 recommends such a knob for DCTCP. false: ECT only on new data, as RFC 3168 sections 6.1.4 to 6.1.6 ask, which RFC 9768 section 4 keeps. With either value, DcTcp sets ECT on an ECN-setup SYN, and on the SYN-ACK and each RST of an ECN connection (RFC 8257 section 3.6, SHOULD; Linux does it for the SYN, the SYN-ACK and the RST of an abort, not for the RST that answers a segment), against RFC 3168 sections 5.2 and 6.1.1 (MUST NOT), which RFC 8311 section 4.3 lifts only for an Experimental RFC

        // path MTU
        bool pmtudEnabled = default(true); // Path MTU Discovery (RFC 1191, RFC 8201) enabled/disabled
        double pmtudTimeout @unit(s) = default(600s); // Time after which the original MSS is restored to probe for increased path MTU (RFC 1191, Section 6.3); 600 s is the 10 minutes that RFC 1191 section 3 and RFC 8201 section 4 recommend; a value below 5 minutes departs from their rule, a MUST NOT in RFC 1191 and a "must not" in RFC 8201 (no attempt to detect an increase less than 5 minutes after a Datagram Too Big or Packet Too Big message), as a simulation choice
        int mtuProbing = default(0); // the path MTU search of RFC 4821, as Linux tcp_mtu_probing: 2 = from the start of each connection, the sender sends single segments larger than its MSS and raises the MSS when the peer acknowledges them; 0 and 1 = no search (1, the search after a black hole, needs a detector that INET does not have); the probes need DF, so on IPv4 the search needs pmtudEnabled
        int baseMss = default(1024); // with mtuProbing: the lower end of the path MTU search, the payload of a segment that the path surely carries (Linux tcp_base_mss); an active opener starts at it, as Linux; at least 88; search_low rises only at the ACK of a probe, as Linux: an acknowledged segment larger than search_low is no implicit probe, where RFC 4821 section 7.1 asks to raise search_low to it (SHOULD); the MSS is not capped at search_low during the search (a passive opener keeps the negotiated MSS, and an ICMP error caps it at the MSS of the reported MTU), where Linux caps it at search_low at each tcp_sync_mss()
        int pathMtu = default(0); // with mtuProbing: the MTU of the route, the largest MTU that the search can give the connection (Linux dst_mtu()); 0 = the MTU of the negotiated MSS

        // keepalive
        bool keepAliveEnabled = default(false); // keepalive (RFC 9293 section 3.8.4): after keepAliveIdleTime without a received segment and without data in flight, send a probe without data (SEG.SEQ = SND.UNA - 1), again each keepAliveInterval, and abort the connection after keepAliveProbeCount probes without an answer; off by default (MUST-25); TcpSocket::setKeepAlive() turns it on or off for one connection (MUST-24)
        double keepAliveIdleTime @unit(s) = default(7200s); // the idle time before the first keepalive probe (RFC 9293 MUST-28: at least two hours; Linux tcp_keepalive_time); 0 or more
        double keepAliveInterval @unit(s) = default(75s); // the time between two keepalive probes (Linux tcp_keepalive_intvl); 0 or more
        int keepAliveProbeCount = default(9); // the keepalive probes without an answer, after which the connection aborts (Linux tcp_keepalive_probes; RFC 9293 MUST-29: one probe without an answer is not a dead connection); 1 departs from MUST-29 as a simulation choice, and so does 0, at which the connection aborts at the idle time without a probe (Linux does not allow 0: TCP_KEEPCNT is at least 1)

        // TCP Fast Open
        bool fastopenServerEnabled @mutable = default(false); // TCP Fast Open (RFC 7413), server: give cookies, and deliver the data of a SYN with a valid cookie to the application before the handshake completes (~ Linux tcp_fastopen bit 0x2)
        bool fastopenClientEnabled @mutable = default(false); // TCP Fast Open (RFC 7413), client: a connect() with fastOpen requests a cookie from the server, and with a cached cookie it sends its first data on the SYN (~ Linux tcp_fastopen bit 0x1): the SYN waits for the first SEND, and if none comes within 75 s of the open, it goes out without data, with the cookie, where Linux waits for the first write() with no time limit (tcp_fastopen_defer_connect()); as Linux, a cookie request without an answer does not hold back the request of the next connect(), where RFC 7413 section 4.2.1 RECOMMENDs another request only after a certain period
        bool fastopenAcceptWithoutCookie @mutable = default(false); // TCP Fast Open, server: accept the data of a SYN without a valid cookie, if the SYN has data or a Fast Open option, and give no cookie (Linux tcp_fastopen bit 0x200); RFC 7413 requires a valid cookie
        bool fastopenClientNoCookieRequired @mutable = default(false); // TCP Fast Open, client: send the data on the SYN without a cookie and without a Fast Open option (Linux tcp_fastopen bit 0x4), for a server that accepts it; RFC 7413 requires a cookie
        bool fastopenLenientCookieValidation = default(false); // TCP Fast Open, server: accept each cookie of a valid length without a check; false: accept only the cookie that this server gives the address of the client (RFC 7413 section 4.2.2)
        int fastopenCookieBytes = default(8); // TCP Fast Open, server: the length of the cookies that this server gives (RFC 7413: an even number from 4 to 16)
        int fastopenCookieCacheSize = default(1024); // TCP Fast Open, client: the number of servers whose Fast Open state is kept (the cookie, the MSS, a request without an answer); a new server then replaces an arbitrary entry; at least 1
        string fastopenKey @mutable = default(""); // TCP Fast Open, server: the key of the cookies, in the format of Linux net.ipv4.tcp_fastopen_key ("xxxxxxxx-xxxxxxxx-xxxxxxxx-xxxxxxxx", the primary key); a cookie of 8 bytes is then the cookie of Linux with this key; empty: a key from the RNG
        int fastopenMaxPendingRequests = default(16); // TCP Fast Open, server: the largest number of Fast Open connections of a listener in SYN_RCVD (PendingFastOpenRequests, RFC 7413 section 4.2; Linux takes it from the TCP_FASTOPEN socket option of the listener); above it, a SYN gets no Fast Open: no cookie, and its data is not acknowledged; RFC 7413 section 4.2 disables Fast Open when the count is "over the system limit", and its Appendix A.2 calls the value "the maximum length of pending SYNs with data payload": this follows the second reading, as Linux (tcp_fastopen_queue_check()), so 0 gives no Fast Open
        // Linux behaviors (no RFC)
        double fastopenBlackholeTimeout @unit(s) = default(3600s); // TCP Fast Open, client: when a SYN with a Fast Open option or data times out, so that it goes the second time (a negative response, RFC 7413 section 4.1.3.1), no connection uses Fast Open for this time, which doubles at each further black hole, up to 64 times; Linux detects the black hole two timeouts later, at the third timeout; 0s: no detection, the default of Linux (tcp_fastopen_blackhole_timeout_sec), against RFC 7413 section 4.1.3.1 (SHOULD)
        bool fastopenExpOptionEnabled @mutable = default(false); // TCP Fast Open: also use the experimental option (kind 254 with the magic number 0xF989, RFC 7413 section 9 and RFC 6994), as Linux: the server answers it in the same option, and the client tries it once when a cookie request had no answer; false: only kind 34, which RFC 7413 section 9 says implementations SHOULD use

        // connection close and the checks of arriving segments and ICMP errors
        int msl @unit(s) = default(120s);   // Maximum Segment Lifetime
        bool abortOnDataAfterClose = default(false); // model the full close of Linux close(): a CLOSE without halfClose also shuts the receive side down, and new data after it resets the connection (RFC 1122 section 4.2.2.13); false: RFC 9293 CLOSE, after which the application may still receive; the RST covers new data in FIN_WAIT_1 and FIN_WAIT_2 only, which a CLOSE in ESTABLISHED enters at once, also behind unsent data (RFC 9293 section 3.10.4): a CLOSE in SYN_RCVD that waits behind unsent data accepts data until its FIN goes out, and a CLOSE with unread data sends a FIN, where Linux sends a RST
        bool rfc5961AckCheck = default(false); // the ACK check of RFC 5961 section 5.2, which RFC 9293 allows (MAY-12) and Linux uses: a segment whose ACK lies below SND.UNA - MAX.SND.WND is dropped, and an ACK goes in reply; false: such an ACK counts as an old duplicate ACK
        bool icmpSequenceCheck = default(false); // true: an ICMP error whose quoted TCP segment has a sequence number outside SND.UNA to SND.MAX is ignored as stale or forged, as Linux (tcp_v4_err(), tcp_v6_err()) and the BSDs do and RFC 5927 section 4.1 describes; false: each ICMP error of the connection counts, as RFC 9293 section 3.9.2.2 says
        bool softIcmpErrorsAbortSetup = default(false); // true: a soft ICMP error (a Destination Unreachable with the IPv4 codes 0, 1 and 5 or the IPv6 codes 0 and 3, a Time Exceeded, a Parameter Problem) aborts a connection in SYN_SENT or SYN_RCVD, as Linux (tcp_v4_err(), tcp_v6_err()) and RFC 5461 section 4 describe; false: RFC 9293 MUST-56, a soft error never aborts a connection; true departs from MUST-56 (RFC 5461 section 4: the behavior "violates section 4.2.3.9 of [RFC1122]")
        // Linux behaviors (no RFC)
        bool abortRstWithAck = default(false); // true: the RST of an abort carries the ACK bit and RCV.NXT, as Linux (tcp_send_active_reset()); false: <SEQ=SND.NXT><CTL=RST> of RFC 9293; true departs from that reset of the ABORT call (RFC 9293 section 3.10.5), although section 3.1 says that an established connection always sends the acknowledgment number
        bool tsRecentAfterAckCheck = default(false); // false: TS.Recent takes the TSval of each segment that passes PAWS with SEG.SEQ <= Last.ACK.sent before its ACK is processed (RFC 7323 section 5.3, R3), also of a copy that the window test rejects (appendix D); true: not from a segment whose ACK fails the check, an ACK of data that was not sent or, with rfc5961AckCheck, an ACK below SND.UNA - MAX.SND.WND, as Linux, which updates TS.Recent only after the ACK passes its check (tcp_replace_ts_recent() in tcp_ack()), and of the copies that the window test rejects only from one that ends at RCV.NXT, which tcp_sequence() of Linux lets pass; true departs from R3, which RFC 7323 section 5.3 says MUST be performed on all incoming segments, before the ACK test, and from appendix D for the other rejected copies
        bool dsackForRepeatedSyn = default(false); // with dsackEnabled, the immediate ACK of a SYN-ACK that completes a simultaneous open reports the SYN that it repeats by a D-SACK block, as Linux (tcp_data_queue()); true departs from RFC 2883 section 4, whose D-SACK block reports only "a duplicate contiguous sequence of data", and a SYN is no data; false: that ACK has no D-SACK block
        bool synAckTsecrCheck = default(false); // true: in SYN_SENT, a SYN-ACK whose TSecr is not a timestamp that this connection sent since its first SYN gets an RST <SEQ=SEG.ACK><CTL=RST>, and the connection stays in SYN_SENT, as Linux (tcp_rcv_synsent_state_process(), PAWSACTIVEREJECTED); true departs from RFC 9293 section 3.10.7.3, which enters ESTABLISHED at an acceptable SYN-ACK, and RFC 7323 checks no TSecr of a SYN-ACK; false: an acceptable SYN-ACK enters ESTABLISHED whatever its TSecr
        bool mssOptionFollowsPathMtu = default(false); // with pmtudEnabled, an ICMP error in SYN_SENT that lowers the MSS lowers the MSS option of the next SYN too, as Linux (tcp_advertise_mss(), the advmss of the route); true departs from RFC 1191 section 6.4 and RFC 8201 section 5.4: "PMTU Discovery does not affect the value sent in the TCP MSS option"; false: the MSS option keeps its value
        bool firstProbeFromDataWait = default(false); // true: the first zero-window probe goes one RTO after data begins to wait for the window, also when the window has been zero for longer, as Linux arms its probe timer (tcp_check_probe_timer()); true departs from RFC 9293 section 3.8.6.1, whose first probe goes "when a zero window has existed for the retransmission timeout period" (SHLD-29); false: one RTO after the window closed, so data that comes later gets the first probe at once
        string accEcnChangeTriggeredAck @enum("rfc","linux") = default("rfc"); // AccECN receiver: which change of the IP ECN codepoint of the arriving packets makes the receiver ACK at once. "rfc": a CE-marked data packet after a packet that was not CE (RFC 9768 section 3.2.2.5.1, SHOULD); the previous packet of the first one after the handshake is the SYN or the SYN-ACK, and the other changes keep the delayed ACK; "linux": each change of the codepoint of an acceptable packet, also of a pure ACK, after which the next ACK goes at once (ICSK_ACK_NOW waits for it), and the active opener compares its first packet with Not-ECT, as Linux (tcp_ecn_received_counters()); "linux" departs from the rule of RFC 9768 section 3.2.2.5.1, which asks for an ACK at once only "whenever a data packet marked CE arrives after the previous packet was not CE"

        @display("i=block/wheelbarrow");
        @signal[tcpConnectionAdded];
        @signal[tcpConnectionRemoved];
        @signal[packetReceivedFromUpper](type=cPacket);
        @signal[packetReceivedFromLower](type=cPacket);
        @signal[packetSentToLower](type=cPacket);
        @signal[packetDropped](type=inet::Packet);
    gates:
        input appIn @labels(TcpCommand/down) @messageKinds(inet::TcpCommandCode);
        input ipIn @labels(TcpHeader,Ipv4ControlInfo/up,Ipv6ControlInfo/up);
        output appOut @labels(TcpCommand/up) @messageKinds(inet::TcpStatusInd);
        output ipOut @labels(TcpHeader,Ipv4ControlInfo/down,Ipv6ControlInfo/down);
}

