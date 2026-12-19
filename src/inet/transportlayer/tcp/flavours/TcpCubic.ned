//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// CUBIC (RFC 9438), as Linux tcp_cubic.c, with its slow start (HyStart). At cwnd = ssthresh it is in congestion avoidance, as Linux (tcp_in_slow_start()) and RFC 5681 section 3.1 allow, where RFC 9438 section 4.10 asks for slow start (MUST), although its own reduction leaves cwnd = ssthresh for congestion avoidance (section 4.6).
//
simple TcpCubic extends TcpAlgorithm
{
    parameters:
        @class(TcpCubic);
        double beta = default(0.7); // multiplicative-decrease factor (RFC 9438 section 4.6): at a congestion event, ssthresh = beta * FlightSize (Figure 5), or beta * cwnd in whole segments with ssthreshRule "linux". Note that the TCP-friendliness estimator keeps the kernel's fixed scale (derived from beta=717/1024), so changing this only alters the decrease itself
        double c = default(0.4); // scaling constant C of the cubic window-growth curve (RFC 9438 section 4.2)
        bool fastConvergence = default(true); // on a loss below the previous W_max, release extra window so a newly arrived competing flow can grow (RFC 9438 section 4.7)
        bool tcpFriendliness = default(true); // never grow slower than the Reno-friendly estimate of RFC 9438 section 4.3, which grows by about 0.53 segments per RTT (alpha_cubic for beta = 0.7) until it reaches cwnd_prior, the window before the last reduction or at the end of a slow start without one (section 4.10), and then by 1 segment per RTT (section 4.3, SHOULD; alphaRule); false: no estimate, against the SHOULD of RFC 9438 section 4.3 that cwnd is set to W_est in the Reno-friendly region
        // Linux behaviors (no RFC)
        int cntClamp = default(0); // cap on the per-increment ACK count while no W_max is known: before the first loss, and after each RTO, which clears W_max; 0: no cap, as RFC 9438, which grows cwnd in the convex region by (target - cwnd)/cwnd for each ACK (section 4.5, MUST), with K = 0 and W_max at the window at the start of congestion avoidance after a timeout or while W_max is undefined (sections 4.8 and 4.10); 20 as Linux (tcp_cubic.c:293-294), which ~LinuxTcp sets; a cap below the count of the curve grows cwnd faster than RFC 9438 allows
        double delta @unit(s) = default(1s); // settling time from the start of each epoch of congestion avoidance (its first ACK), during which RTT samples are ignored; samples during a recovery count; 1 s as Linux, which discards them for HZ jiffies (tcp_cubic.c:459-461)
        bool hystartEnabled = default(false); // HyStart: leave slow start when the path appears full, instead of overshooting into loss; ~LinuxTcp and ~LegacyTcp turn it on
        double hystartAckDelta @unit(s) = default(2ms); // largest ACK spacing still counted as part of an ACK train
        double hystartDelayMin @unit(s) = default(4ms); // lower clamp on the HyStart delay-increase threshold (an eighth of the minimum RTT)
        double hystartDelayMax @unit(s) = default(16ms); // upper clamp on the same threshold (Linux HYSTART_DELAY_MAX)
        int hystartDetect = default(3); // HyStart detectors, as a bitmask: 1 = ACK train, 2 = delay increase, 3 = both; 0 to 3, else the run stops with an error, a choice of INET: Linux accepts any int (tcp_cubic.c:77) and reads only these two bits (tcp_cubic.c:396, 428), so 4 turns both detectors off there
        int hystartLowWindow = default(16); // smallest cwnd (in segments) at which HyStart starts looking for the exit point; 0 or more, else the run stops with an error, a choice of INET: Linux accepts any int (tcp_cubic.c:80) and compares it with the unsigned cwnd (tcp_cubic.c:393), so a negative value turns both detectors off there
        string ssthreshRule @enum("rfc","linux") = default("rfc"); // the base of ssthresh at a congestion event (a loss, an ECN-Echo or a timeout). "rfc": beta * FlightSize (RFC 9438 sections 4.6 and 4.8, Figure 5); "linux": beta * cwnd in whole segments, as Linux cubictcp_recalc_ssthresh() (tcp_cubic.c:352), which ~LinuxTcp sets; the slow start of TcpCubic grows cwnd up to twice the flight (tcp_is_cwnd_limited()), so "linux" breaks the MUST of RFC 9438 section 4.6 that an implementation that uses cwnd keeps cwnd from growing while less is in flight
        string alphaRule @enum("rfc","linux") = default("rfc"); // alpha_cubic of the Reno-friendly estimate (tcpFriendliness). "rfc": about 0.53 (3 * (1 - 0.7) / (1 + 0.7)) until W_est reaches cwnd_prior, then 1 (RFC 9438 section 4.3, SHOULD); "linux": the fixed 0.53 of Linux bictcp_update() (tcp_cubic.c:298-311), which ~LinuxTcp sets, against that SHOULD
}
