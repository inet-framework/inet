//
// Copyright (C) 2013 Maria Fernandez, Carlos Calafate, Juan-Carlos Cano and Pietro Manzoni
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/transportlayer/tcp/flavours/TcpVegas.h"

#include <algorithm> // min,max

#include "inet/transportlayer/tcp/Tcp.h"

namespace inet {

namespace tcp {

Define_Module(TcpVegas);

std::string TcpVegasStateVariables::str() const
{
    std::stringstream out;
    out << TcpAlgorithmBaseStateVariables::str();
    out << " ssthresh=" << ssthresh;
    return out.str();
}

std::string TcpVegasStateVariables::detailedInfo() const
{
    std::stringstream out;
    out << TcpAlgorithmBaseStateVariables::detailedInfo();
    out << "ssthresh = " << ssthresh << "\n";
    out << "baseRTT = " << v_baseRTT << "\n";
    out << "alpha = " << v_alpha << ", beta = " << v_beta << ", gamma = " << v_gamma << "\n";
    return out.str();
}

TcpVegas::TcpVegas()
    : TcpAlgorithmBase(), state((TcpVegasStateVariables *&)TcpAlgorithm::state)
{
}

void TcpVegas::initializeAlgorithm()
{
    TcpAlgorithmBase::initializeAlgorithm();
    int alpha = par("alpha");
    int beta = par("beta");
    int gamma = par("gamma");
    if (alpha < 0 || gamma < 0 || beta < alpha)
        throw cRuntimeError("TcpVegas: the thresholds must be 0 <= alpha <= beta and 0 <= gamma, but alpha=%d, beta=%d, gamma=%d", alpha, beta, gamma);
    state->v_alpha = alpha;
    state->v_beta = beta;
    state->v_gamma = gamma;
    state->ssthresh = conn->getTcpMain()->par("initialSsthresh");
}

void TcpVegas::established(bool active)
{
    TcpAlgorithmBase::established(active);

    // the record of ssthresh starts with the initial threshold, at the time of the establishment
    conn->emitSsthresh(state->ssthresh);
}

// Same as TcpReno
void TcpVegas::recalculateSlowStartThreshold()
{
    // RFC 5681, page 7:
    // "When a TCP sender detects segment loss using the retransmission
    // timer and the given segment has not yet been resent by way of the
    // retransmission timer, the value of ssthresh MUST be set to no more
    // than the value given in equation 4:
    //
    //   ssthresh = max (FlightSize / 2, 2*SMSS)            (4)
    //
    // where, as discussed above, FlightSize is the amount of outstanding
    // data in the network."

    // set ssthresh to flight size/2, but at least 2 SMSS
    // (the formula below practically amounts to ssthresh=cwnd/2 most of the time)
    uint32_t flight_size = std::min(state->snd_cwnd, state->snd_wnd); // FIXME - Does this formula computes the amount of outstanding data?
//    uint32_t flight_size = state->snd_max - state->snd_una;
    state->ssthresh = std::max(flight_size / 2, 2 * state->snd_mss);
    conn->emitSsthresh(state->ssthresh);
}

// Process rexmit timer
void TcpVegas::processRexmitTimer(TcpEventCode& event)
{
    TcpAlgorithmBase::processRexmitTimer(event);

    if (event == TCP_E_ABORT)
        return;

    recalculateSlowStartThreshold();
    // The timeout of Reno: "Vegas uses exactly the same coarse-grain mechanism as Reno" (Vegas paper
    // p. 17, also p. 5), and slow start sends "only one segment when starting or restarting after a
    // loss" (p. 10). RFC 5681: "upon a timeout cwnd MUST be set to no more than the loss window, LW,
    // which equals 1 full-sized segment" (rfc5681.txt:403-405).
    state->snd_cwnd = state->snd_mss;

    conn->emit(cwndSignal, state->snd_cwnd);
    EV_DETAIL << "RXT Timeout in Vegas: resetting cwnd to " << state->snd_cwnd << "\n"
              << ", ssthresh=" << state->ssthresh << "\n";

    state->v_cwnd_changed = simTime(); // Save time when cwnd changes due to rtx
    state->recoveryCwnd = 0; // a timeout ends the fast recovery

    state->afterRto = true;

    conn->retransmitOneSegment(true); // retransmit one segment from snd_una
}

void TcpVegas::receivedAckForUnackedData(uint32_t firstSeqAcked)
{
    TcpAlgorithmBase::receivedAckForUnackedData(firstSeqAcked);

    // The end of a fast recovery: "When the next ACK arrives that acknowledges previously
    // unacknowledged data, a TCP MUST set cwnd to ssthresh" (RFC 5681 step 6,
    // rfc5681.txt:525-527); in the Reno of the Vegas paper, "When a nonduplicate ACK is received,
    // the congestion window is reset to half the value it had when losses occurred" (p. 20).
    // After a retransmission without a decrease (p. 5), only the inflation goes.
    if (state->recoveryCwnd != 0) {
        if (state->snd_cwnd > state->recoveryCwnd) {
            state->snd_cwnd = state->recoveryCwnd;
            conn->emit(cwndSignal, state->snd_cwnd);
            EV_DETAIL << "Vegas: end of the fast recovery, cwnd deflated to " << state->snd_cwnd << "\n";
        }
        state->recoveryCwnd = 0;
    }

    const TcpSegmentTransmitInfoList::Item *found = state->sentInfo.get(firstSeqAcked);
    if (found) {
        simtime_t currentTime = simTime();
        simtime_t tSent = found->getFirstSentTime();
        int num_transmits = found->getTransmitCount();

        // TODO When should do it: when received first ACK, or when received ACK of 1st sent packet???
        if (firstSeqAcked == state->iss + 1) { // Initialization
            state->v_baseRTT = currentTime - tSent;
            state->v_sa = state->v_baseRTT * 8;
            state->v_sd = state->v_baseRTT;
            state->v_rtt_timeout = ((state->v_sa / 4.0) + state->v_sd) / 2.0;
            EV_DETAIL << "Vegas: initialization" << "\n";
        }

        // Once per RTT
        if (seqGreater(state->snd_una, state->v_begseq)) {
            simtime_t newRTT;
            // In slow start, Vegas compares the rates of a fixed window (Vegas paper p. 12) by the RTT of
            // the distinguished segment, the first segment sent in the round trip (p. 7): the mean of the
            // ACKs of the round trip would measure the segments of the round trip of growth before it, and
            // the queue that their burst passes.
            const TcpSegmentTransmitInfoList::Item *distinguished = state->snd_cwnd < state->ssthresh ? state->sentInfo.get(state->v_begseq) : nullptr;
            if (distinguished && distinguished->getTransmitCount() == 1) {
                newRTT = currentTime - distinguished->getFirstSentTime();
                // "Diff is positive or zero by definition, since Actual > Expected implies that we need
                // to change BaseRTT to the latest sampled RTT" (p. 7)
                if (newRTT < state->v_baseRTT)
                    state->v_baseRTT = newRTT;
                EV_DETAIL << "Vegas: newRTT of the distinguished segment: " << newRTT << "\n";
            }
            else if (state->v_cntRTT > 0) {
                newRTT = state->v_sumRTT / state->v_cntRTT;
                EV_DETAIL << "Vegas: newRTT (state->v_sumRTT / state->v_cntRTT) calculated: " << state->v_sumRTT / state->v_cntRTT << "\n";
            }
            else {
                newRTT = currentTime - state->v_begtime;
                EV_DETAIL << "Vegas: newRTT calculated: " << newRTT << "\n";
            }
            state->v_sumRTT = 0.0;
            state->v_cntRTT = 0;

            // decide if incr/decr cwnd
            if (newRTT > 0) {
                // rttLen: bytes transmitted since a segment is sent and its ACK is received
                uint32_t rttLen = state->snd_nxt - state->v_begseq;

                // If only one packet in transit: update baseRTT
                if (rttLen <= state->snd_mss)
                    state->v_baseRTT = newRTT;

                // actual = rttLen/(current_rtt)
                uint32_t actual = rttLen / newRTT;

                // expected = (current window size)/baseRTT
                uint32_t expected;
                uint32_t acked = state->snd_una - firstSeqAcked;
                expected = (uint32_t)((state->snd_nxt - firstSeqAcked) + std::min(state->snd_mss - acked, (uint32_t)0)) / state->v_baseRTT;

                // diff = expected - actual
                uint32_t diff = (uint32_t)((expected - actual) * SIMTIME_DBL(state->v_baseRTT) + 0.5);

                EV_DETAIL << "Vegas: expected: " << expected << "\n"
                          << ", actual =" << actual << "\n"
                          << ", diff =" << diff << "\n";

                // Slow start
                state->v_incr_ss = false; // reset
                if (state->snd_cwnd < state->ssthresh) { // Slow start
                    EV_DETAIL << "Vegas: Slow Start: " << "\n";

                    // cwnd modification during slow-start only every 2 rtt
                    state->v_inc_flag = !state->v_inc_flag;
                    if (!state->v_inc_flag) {
                        state->v_incr = 0;
                    }
                    else {
                        if (diff > state->v_gamma * state->snd_mss) { // gamma
                            /* When actual rate falls below expected rate a certain value (gamma threshold)
                               Vegas changes from slow start to linear incr/decr */

                            recalculateSlowStartThreshold(); // to enter again in cong. avoidance
                            state->snd_cwnd -= (state->snd_cwnd / 8);

                            if (state->snd_cwnd < 2 * state->snd_mss)
                                state->snd_cwnd = 2 * state->snd_mss;

                            state->v_incr = 0;

                            conn->emit(cwndSignal, state->snd_cwnd);
                        }
                        else {
                            state->v_incr = state->snd_mss; // incr 1 segment
                            state->v_incr_ss = true;
                        }
                    }
                } // end slow start
                else {
                    // Cong. avoidance
                    EV_DETAIL << "Vegas: Congestion avoidance: " << "\n";

                    if (diff > state->v_beta * state->snd_mss) { // beta
                        state->v_incr = -state->snd_mss;
                    }
                    else if (diff < state->v_alpha * state->snd_mss) { // alpha
                        state->v_incr = state->snd_mss;
                    }
                    else
                        state->v_incr = 0;
                } // end cong. avoidance
            }
            // register beqseq and begtime values for next rtt
            state->v_begtime = currentTime;
            state->v_begseq = state->snd_nxt;
        } // end 'once per rtt' section

        // if cwnd > ssthresh, no incr
        if (state->v_incr_ss && state->snd_cwnd >= state->ssthresh) {
            state->v_incr = 0;
            EV_DETAIL << "Vegas: surpass ssthresh during slow-start: no cwnd incr. " << "\n";
        }

        // incr/decr cwnd. An increase is held back while the sender does not use cwnd, with
        // the parameter of its phase: cwndLimitedSlowStart for the increase in slow start,
        // cwndLimitedCongestionAvoidance for the increase in congestion avoidance. The
        // decrease and the once-per-RTT decision stay. TcpVegas goes past Linux here: the
        // path of tcp_vegas_cong_avoid() that runs the algorithm of Vegas has no such check,
        // but its once-per-RTT increase would grow the window of a sender that the application
        // limits by one segment per round trip with no bound.
        if (state->v_incr > 0
            && (state->v_incr_ss ? state->cwndLimitedSlowStart : state->cwndLimitedCongestionAvoidance)
            && !conn->isCwndLimited(state->snd_cwnd, state->ssthresh)) {
            EV_DETAIL << "Vegas: not cwnd-limited: no cwnd incr. " << "\n";
        }
        else if (state->v_incr > 0) {
            state->snd_cwnd += state->v_incr;

            conn->emit(cwndSignal, state->snd_cwnd);
            EV_DETAIL << "Vegas: incr cwnd linearly, to " << state->snd_cwnd << "\n";
        }
        else if (state->v_incr < 0) {
            state->snd_cwnd += state->v_incr;
            if (state->snd_cwnd < 2 * state->snd_mss)
                state->snd_cwnd = 2 * state->snd_mss;
            // Vegas stays in its linear mode: after slow start it "changes from slow-start mode to linear
            // increase/decrease mode" (Vegas paper p. 12), where it grows only "when Diff < alpha" (p. 7).
            // ssthresh follows the decrease, as Linux (tcp_vegas.c:264-266), so cwnd does not fall below
            // it and take up slow start again.
            if (state->snd_cwnd < state->ssthresh) {
                state->ssthresh = state->snd_cwnd;
                conn->emitSsthresh(state->ssthresh);
            }

            conn->emit(cwndSignal, state->snd_cwnd);
            EV_DETAIL << "Vegas: decr cwnd linearly, to " << state->snd_cwnd << "\n";
        }

        // in congestion avoidance, the step of one segment applies once per RTT, as
        // the decision does (Linux tcp_vegas_cong_avoid()); in slow start, each ACK
        // of the growing RTT grows cwnd
        if (!state->v_incr_ss)
            state->v_incr = 0;

        // update vegas fine-grained timeout value (retransmitted packets do not count)
        if (tSent != 0 && num_transmits == 1) {
            simtime_t newRTT = currentTime - tSent;
            state->v_sumRTT += newRTT;
            ++state->v_cntRTT;

            if (newRTT > 0) {
                if (newRTT < state->v_baseRTT)
                    state->v_baseRTT = newRTT;

                simtime_t n = newRTT - state->v_sa / 8;
                state->v_sa += n;
                n = n < 0 ? -n : n;
                n -= state->v_sd / 4;
                state->v_sd += n;
                state->v_rtt_timeout = ((state->v_sa / 4) + state->v_sd) / 2;
                state->v_rtt_timeout += (state->v_rtt_timeout / 16);
                EV_DETAIL << "Vegas: new v_rtt_timeout = " << state->v_rtt_timeout << "\n";
            }
        }

        // check 1st and 2nd ack after a rtx
        if (state->v_worried > 0) {
            state->v_worried -= state->snd_mss;
            const TcpSegmentTransmitInfoList::Item *unaFound = state->sentInfo.get(state->snd_una);
//            bool expired = unaFound && ((currentTime - unaFound->getLastSentTime()) >= state->v_rtt_timeout);
            bool expired = unaFound && ((currentTime - unaFound->getFirstSentTime()) >= state->v_rtt_timeout);

            // added comprobation to check that received ACK do not acks all outstanding data. If not,
            // TcpConnection::retransmitOneSegment will fail: ASSERT(bytes!=0), line 839), because bytes = snd_max-snd_una
            if (expired && (state->snd_max - state->snd_una > 0)) {
                state->dupacks = state->dupthresh;
                EV_DETAIL << "Vegas: retransmission (v_rtt_timeout) " << "\n";
                conn->retransmitOneSegment(false); // retransmit one segment from snd_una
            }
            else
                state->v_worried = 0;
        }
    } // Closes if v_sendtime != nullptr

    state->sentInfo.clearTo(state->snd_una);

    // Try to send more data
    sendData(false);
}

void TcpVegas::receivedDuplicateAck()
{
    TcpAlgorithmBase::receivedDuplicateAck();

    simtime_t currentTime = simTime();
    simtime_t tSent = 0;
    int num_transmits = 0;
    const TcpSegmentTransmitInfoList::Item *found = state->sentInfo.get(state->snd_una);
    if (found) {
        tSent = found->getFirstSentTime();
        num_transmits = found->getTransmitCount();
    }
    state->sentInfo.clearTo(state->snd_una);

    // check Vegas timeout
    bool expired = found && ((currentTime - tSent) >= state->v_rtt_timeout);

    // rtx if Vegas timeout || 3 dupacks
    if (expired || state->dupacks == state->dupthresh) {
        state->v_worried = std::min((uint32_t)2 * state->snd_mss, state->snd_nxt - state->snd_una);

        if (found) {
            if (num_transmits > 1)
                state->v_rtt_timeout *= 2; // exp. Backoff
            else
                state->v_rtt_timeout += (state->v_rtt_timeout / 8.0);

            // Vegas "only decreases the congestion window if the retransmitted segment was previously
            // sent after the last decrease" (Vegas paper p. 5)
            if (state->v_cwnd_changed < tSent) {
                // The decrease is Reno's: Vegas extends the retransmission of Reno (p. 4) and names no
                // amount of its own; Reno sets the threshold "to half the value that the congestion
                // window had before the losses" (p. 20). RFC 5681: ssthresh = max(FlightSize / 2,
                // 2*SMSS), without the data of Limited Transmit, and cwnd = ssthresh + 3*SMSS
                // (rfc5681.txt:379, 483-489).
                state->ssthresh = calculateSsthreshForFastRecovery();
                conn->emitSsthresh(state->ssthresh);
                state->snd_cwnd = state->ssthresh + 3 * state->snd_mss;
                state->recoveryCwnd = state->ssthresh; // step 6 sets cwnd to it
                state->v_cwnd_changed = currentTime;

                conn->emit(cwndSignal, state->snd_cwnd);

                // reset rtx. timer
                restartRexmitTimer();
            }
        }

        // retransmit one segment from snd_una
        conn->retransmitOneSegment(false);

        if (found && num_transmits == 1)
            state->dupacks = state->dupthresh;
    }
    // else if dupacks > duphtresh, cwnd+1: the inflation of RFC 5681 step 4 (rfc5681.txt:493-496),
    // which the first ACK of new data takes back
    else if (state->dupacks > state->dupthresh) {
        if (state->recoveryCwnd == 0)
            state->recoveryCwnd = state->snd_cwnd;
        state->snd_cwnd += state->snd_mss;
        conn->emit(cwndSignal, state->snd_cwnd);
    }

    // try to send more data
    sendData(false);
}

} // namespace tcp

} // namespace inet

