//
// Copyright (C) 2020 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/transportlayer/tcp/flavours/Rfc5681CongestionControl.h"

#include <algorithm>
#include "inet/transportlayer/tcp/TcpSimsignals.h"

namespace inet {
namespace tcp {

void Rfc5681CongestionControl::receivedAckForUnackedData(uint32_t numBytesAcked)
{
    //"
    // 3.1. Slow Start and Congestion Avoidance
    // ...
    // The slow start algorithm is used when cwnd < ssthresh, while the
    // congestion avoidance algorithm is used when cwnd > ssthresh.  When
    // cwnd and ssthresh are equal, the sender may use either slow start or
    // congestion avoidance.
    //"
    if (state->snd_cwnd < state->ssthresh)
        slowStart(numBytesAcked);
    else
        congestionAvoidance(numBytesAcked);
}

void Rfc5681CongestionControl::slowStart(uint32_t numBytesAcked)
{
    //"
    // During slow start, a TCP increments cwnd by at most SMSS bytes for
    // each ACK received that cumulatively acknowledges new data.  Slow
    // start ends when cwnd exceeds ssthresh (or, optionally, when it
    // reaches it, as noted above) or when congestion is observed.  While
    // traditionally TCP implementations have increased cwnd by precisely
    // SMSS bytes upon receipt of an ACK covering new data, we RECOMMEND
    // that TCP implementations increase cwnd, per:
    //
    //   cwnd += min (N, SMSS)                      (2)
    //
    // where N is the number of previously unacknowledged bytes acknowledged
    // in the incoming ACK.  This adjustment is part of Appropriate Byte
    // Counting [RFC3465] and provides robustness against misbehaving
    // receivers that may attempt to induce a sender to artificially inflate
    // cwnd using a mechanism known as "ACK Division" [SCWA99].  ACK
    // Division consists of a receiver sending multiple ACKs for a single
    // TCP data segment, each acknowledging only a portion of its data.  A
    // TCP that increments cwnd by SMSS for each such ACK will
    // inappropriately inflate the amount of data injected into the network.
    //"
    // cwndLimitedSlowStart, as Linux tcp_is_cwnd_limited(): in slow start, cwnd grows
    // only while it is below twice the peak segments in flight of the current window
    // of data. An application-limited flow that does not fill cwnd does not grow it.
    // RFC 5681 has no such limit. RFC 7661 (Experimental) forbids the growth only in its
    // non-validated phase, when less than half of cwnd is in use (section 4.4).
    if (state->cwndLimitedSlowStart && !conn->isCwndLimited(state->snd_cwnd, state->ssthresh)) {
        EV_DETAIL << "Not growing cwnd in slow start: not cwnd-limited\n";
        return;
    }
    // Equation (2): an ACK that acknowledges less than SMSS grows cwnd by less.
    uint32_t increment = std::min(numBytesAcked, state->snd_effmss);
    EV_INFO << "cwnd <= ssthresh: Slow Start: increasing cwnd by " << increment << " bytes to ";
    state->snd_cwnd += increment;
    conn->emit(cwndSignal, state->snd_cwnd);
    EV_INFO << "cwnd=" << state->snd_cwnd << "\n";
}

void Rfc5681CongestionControl::congestionAvoidance(uint32_t numBytesAcked)
{
    //"
    // The RECOMMENDED way to increase cwnd during congestion avoidance is
    // to count the number of bytes that have been acknowledged by ACKs for
    // new data.  (A drawback of this implementation is that it requires
    // maintaining an additional state variable.)  When the number of bytes
    // acknowledged reaches cwnd, then cwnd can be incremented by up to SMSS
    // bytes.  Note that during congestion avoidance, cwnd MUST NOT be
    // increased by more than SMSS bytes per RTT.  This method both allows
    // TCPs to increase cwnd by one segment per RTT in the face of delayed
    // ACKs and provides robustness against ACK Division attacks.
    //
    // Another common formula that a TCP MAY use to update cwnd during
    // congestion avoidance is given in equation (3):
    //
    //   cwnd += SMSS*SMSS/cwnd                     (3)
    //
    // This adjustment is executed on every incoming ACK that acknowledges
    // new data.  Equation (3) provides an acceptable approximation to the
    // underlying principle of increasing cwnd by 1 full-sized segment per
    // RTT.  (Note that for a connection in which the receiver is
    // acknowledging every-other packet, (3) is less aggressive than allowed
    // -- roughly increasing cwnd every second RTT.)
    //
    // Implementation Note: Since integer arithmetic is usually used in TCP
    // implementations, the formula given in equation (3) can fail to
    // increase cwnd when the congestion window is larger than SMSS*SMSS.
    // If the above formula yields 0, the result SHOULD be rounded up to 1
    // byte.
    //"
    // cwndLimitedCongestionAvoidance, as Linux tcp_reno_cong_avoid(): in congestion avoidance,
    // cwnd grows only while the peak segments in flight of the current window of data reaches it
    // (TcpConnection::isCwndLimited()). RFC 5681 has no such limit. RFC 7661 (Experimental)
    // section 4.4 forbids the growth only in its non-validated phase, when less than half of
    // cwnd is in use (pipeACK < (1/2)*cwnd), so this check is stricter than RFC 7661.
    if (state->cwndLimitedCongestionAvoidance && !conn->isCwndLimited(state->snd_cwnd, state->ssthresh)) {
        EV_DETAIL << "Not growing cwnd in congestion avoidance: not cwnd-limited\n";
        return;
    }
    // cwnd can be 1 SMSS here: a timeout sets it to 1 SMSS (RFC 5681 section 3.1), and
    // the reaction to an ECN-Echo can leave it at 1 SMSS. Guard the division anyway:
    // a zero cwnd here would be a hard crash rather than a misprediction.
    uint32_t i = state->snd_cwnd > 0 ? state->snd_effmss * state->snd_effmss / state->snd_cwnd : state->snd_effmss;
    if (i == 0) i = 1;
    state->snd_cwnd += i;
    conn->emit(cwndSignal, state->snd_cwnd);
    EV_INFO << "cwnd > ssthresh: Congestion Avoidance: increasing cwnd linearly, to " << state->snd_cwnd << "\n";
}

} // namespace tcp
} // namespace inet

