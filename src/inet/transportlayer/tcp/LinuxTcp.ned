//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp;

//
// The ~Tcp module with the defaults of Linux 7.1 and its stock sysctls; ~Tcp
// has the defaults of the RFCs. Select it with:
//
//   **.tcp.typename = "LinuxTcp"
//
// It sets each parameter that selects a behavior of Linux, and the values of
// Linux where the RFCs give none. The packetdrill suite of inet-gpl compares
// it with Linux 7.1.3. The ticks of the RACK reordering timer are those of a
// kernel with HZ=250. Known differences from Linux 7.1.3: the first window is 65535, where Linux offers 64240 for an MSS of 1460; parts of the receive buffer of Linux (truesize, the clamp, the growth of the window) and of its adaptive delayed ACK are not modeled; an active open fails after about 11 s, where Linux needs about 131 s (see synLinearTimeouts); the full list is in doc/project/evidence/model/tcp/state.md.
//
// @see ~Tcp, ~LegacyTcp
//
simple LinuxTcp extends Tcp
{
    parameters:
        @class(Tcp);
        // congestion control: tcp_congestion_control=cubic, TCP_INIT_CWND
        tcpAlgorithmClass = default("TcpCubic");
        // tcp_is_cwnd_limited(): the slow start of TcpReno, TcpNewReno, DcTcp, TcpTahoe, TcpWestwood and TcpVegas grows cwnd only while the sender uses it
        cwndLimitedSlowStart = default(true);
        // tcp_is_cwnd_limited(): the congestion avoidance of TcpReno, TcpNewReno, DcTcp, TcpTahoe, TcpWestwood and TcpVegas grows cwnd only while the sender uses it
        cwndLimitedCongestionAvoidance = default(true);
        // tcp_packets_in_flight(): the bytes in flight that cwnd limits are the outstanding data less the SACKed and
        // the lost data, plus the retransmitted data; without SACK, tcp_add_reno_sack() counts each duplicate ACK
        bytesInFlightRule = default("linux");
        conn*.algorithm.hystartEnabled = default(true);
        // bictcp_update(): while no W_max is known, CUBIC grows cwnd by at least one segment for each 20 acknowledged
        conn*.algorithm.cntClamp = default(20);
        // cubictcp_recalc_ssthresh(): CUBIC takes ssthresh from cwnd in whole segments
        conn*.algorithm.ssthreshRule = default("linux");
        // bictcp_update(): the Reno-friendly estimate of CUBIC grows by the fixed 0.53 segments per round trip
        conn*.algorithm.alphaRule = default("linux");
        initialWindow = default("rfc6928");
        // loss recovery: tcp_recovery=1, tcp_frto=2, tcp_reordering=3
        adaptiveReorderingEnabled = default(true);
        frtoEnabled = default(true);
        tlpRule = default("linux");
        lossUndoEnabled = default(true);
        retainSackAfterRto = default(true);
        // the duplicate ACK: tcp_may_update_window() takes the window of an ACK at snd_una only
        // when it grows or is zero, and only then sets FLAG_WIN_UPDATE
        duplicateAckWindowRule = default("linux");
        rackReoTimerGranularity = default(4ms);
        rackRttOrder = default("linux");
        // timers: tcp_set_rto(), TCP_RTO_MIN, TCP_RTO_MAX, tcp_retries2, tcp_syn_retries,
        // tcp_syn_linear_timeouts, tcp_probe_timer(), and a TIME_WAIT of 60 s (TCP_TIMEWAIT_LEN)
        seedRttFromHandshake = default(true);
        minRexmitTimeout = default(200ms);
        rtoVarianceFloor = default(true);
        maxRexmitTimeout = default(120s);
        maxRexmitCount = default(15);
        synRetries = default(6); // an open fails before the 3 minutes of MUST-23 (RFC 9293 section 3.8.3), as in Linux: an active open, with the linear timeouts below, after about 11 s (Linux, which adds them to the count: 131 s), a passive open after about 127 s (Linux, by tcp_synack_retries: 63 s)
        synLinearTimeouts = default(4);
        maxPersistTimeout = default(120s);
        zeroWindowProbe = default("linux");
        swsOverrideAfterRto = default(true);
        msl = default(30s);
        // sending and receiving: the delayed ACK, Nagle, PSH, and the receive window and
        // buffer of Linux (tcp_rmem[1] = 131072)
        adaptiveDelayedAcks = default(true);
        minshallNagle = default(true);
        pushSegmentsOnWriteBoundary = default(true);
        receiveBufferSize = default(131072B);
        windowAutoTuning = default(true);
        windowUpdateAfterRead = default(true);
        acceptBeyondBufferAtEmptyQueue = default(true);
        dropBeyondWindowEdge = default(true);
        urgentOutOfBand = default(true);
        // the checks of a segment and of an ICMP error, and the reset at an abort
        softIcmpErrorsAbortSetup = default(true);
        icmpSequenceCheck = default(true);
        tsRecentAfterAckCheck = default(true);
        rfc5961AckCheck = default(true);
        abortRstWithAck = default(true);
        abortOnDataAfterClose = default(true);
        // ECN: tcp_ecn=2, the passive ECN of Tcp, and the option of AccECN as Linux sends it
        accEcnOptionPolicy = default("linux");
        accEcnBareTimeWaitAck = default(true);
        ecnMarkAll = default(true);
        // no reset of the retransmission timer and no wait after an ECN-Echo at a congestion
        // window of one segment: tcp_enter_cwr() and tcp_cwnd_reduction()
        eceAtOneSegment = default("linux");
        // TCP Fast Open: tcp_fastopen=1, tcp_fastopen_blackhole_timeout_sec=0
        fastopenClientEnabled = default(true);
        fastopenBlackholeTimeout = default(0s);
        fastopenExpOptionEnabled = default(true);
        // connection setup: tcp_conn_request() keeps no data of a SYN without Fast Open
        dropSynData = default(true);
        // a SYN that arrives again in SYN_RCVD of a passive open: tcp_check_req() re-sends the SYN-ACK
        resendSynAckForRepeatedSyn = default(true);
        // the ACK of a SYN-ACK that completes a simultaneous open: tcp_data_queue() reports the SYN by a D-SACK block
        dsackForRepeatedSyn = default(true);
        // a SYN-ACK whose TSecr this side did not send: tcp_rcv_synsent_state_process() answers it with an RST (PAWSACTIVEREJECTED)
        synAckTsecrCheck = default(true);
        // an ICMP error in SYN_SENT: tcp_v4_mtu_reduced() lowers the advmss of the route, which the MSS option of the next SYN takes
        mssOptionFollowsPathMtu = default(true);
        // data that waits for a zero window: tcp_check_probe_timer() arms the probe timer one RTO from then
        firstProbeFromDataWait = default(true);
        // AccECN: tcp_ecn_received_counters() demands an ACK at once at each change of the ECN codepoint
        accEcnChangeTriggeredAck = default("linux");
}
