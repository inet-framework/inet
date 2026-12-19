//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// Vegas, after its paper (Brakmo and Peterson, IEEE JSAC 13(8), 1995): the
// window follows the difference of the expected and the actual rate. Known defect: it negotiates ECN but ignores ECE, so it makes no cut and sends no CWR (RFC 3168 section 6.1.2); with the default tcpEcnMode "passive" of ~Tcp, a peer that requests ECN gets this behavior. Known defect: at a timeout the threshold is min(cwnd, send window)/2, where RFC 5681 gives FlightSize/2.
//
simple TcpVegas extends TcpAlgorithm
{
    parameters:
        @class(TcpVegas);
        // the thresholds of Vegas, in segments: the difference of the expected and the actual rate, times the base RTT, is the estimate of the extra segments in the network (Diff of the paper, section 3.2; Linux tcp_vegas.c multiplies the difference by the RTT in place of the base RTT)
        int alpha = default(2); // in congestion avoidance, below this many extra segments, cwnd grows by one segment for each RTT; 0 <= alpha <= beta, else the run stops with an error, a choice of INET: the paper defines two thresholds alpha < beta and wants alpha above zero (section 3.2), and the model also accepts 0 and alpha = beta
        int beta = default(4); // in congestion avoidance, above this many extra segments, cwnd shrinks by one segment for each RTT; at least alpha, else the run stops with an error
        int gamma = default(1); // in slow start, above this many extra segments, Vegas leaves slow start; at the exit, ssthresh becomes half of the smaller of cwnd and the send window, at least two segments, and cwnd falls by one eighth (a choice of INET: the paper names no window); at least 0, else the run stops with an error
}
