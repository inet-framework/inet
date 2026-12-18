//
// Copyright (C) 2013 Maria Fernandez, Carlos Calafate, Juan-Carlos Cano and Pietro Manzoni
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/transportlayer/tcp/flavours/TcpWestwood.h"

#include <algorithm> // min,max

#include "inet/transportlayer/tcp/Tcp.h"
#include "inet/transportlayer/tcp/TcpSimsignals.h"

namespace inet {
namespace tcp {

Define_Module(TcpWestwood);

std::string TcpWestwoodStateVariables::str() const
{
    std::stringstream out;
    out << TcpAlgorithmBaseStateVariables::str();
    out << " ssthresh=" << ssthresh;
    return out.str();
}

std::string TcpWestwoodStateVariables::detailedInfo() const
{
    std::stringstream out;
    out << TcpAlgorithmBaseStateVariables::detailedInfo();
    out << "ssthresh = " << ssthresh << "\n";
    out << "w_RTTmin = " << w_RTTmin << "\n";
    return out.str();
}

TcpWestwood::TcpWestwood()
    : TcpAlgorithmBase(), state((TcpWestwoodStateVariables *&)TcpAlgorithm::state)
{
}

void TcpWestwood::initializeAlgorithm()
{
    TcpAlgorithmBase::initializeAlgorithm();
    state->ssthresh = conn->getTcpMain()->par("initialSsthresh");
}

void TcpWestwood::recalculateSlowStartThreshold()
{
    double x = (state->w_bwe * SIMTIME_DBL(state->w_RTTmin)) / (state->w_a);
    state->ssthresh = x <= UINT32_MAX ? (uint32_t)(x) : UINT32_MAX;

    EV_DEBUG << "recalculateSlowStartThreshold(), ssthresh=" << state->ssthresh << "\n";
}

void TcpWestwood::recalculateBWE(uint32_t cumul_ack)
{
    simtime_t currentTime = simTime();
    simtime_t timeAck = currentTime - state->w_lastAckTime;

    // Update BWE
    if (timeAck > 0) {
        double old_sample_bwe = state->w_sample_bwe;
        double old_bwe = state->w_bwe;
        state->w_sample_bwe = (cumul_ack) / timeAck;
        state->w_bwe = (19.0 / 21.0) * old_bwe + (1.0 / 21.0) * (state->w_sample_bwe + old_sample_bwe);
        EV_DEBUG << "recalculateBWE(), new w_bwe=" << state->w_bwe << "\n";
    }
    state->w_lastAckTime = currentTime;
}

void TcpWestwood::established(bool active)
{
    TcpAlgorithmBase::established(active);

    // the record of ssthresh starts with the initial threshold, at the time of the establishment
    conn->emitSsthresh(state->ssthresh);

    // RFC 6582 section 3.2, step 1, starts recover at the ISS; it starts one below, as
    // in Rfc6582Recovery, so that a loss of the first data segment gets a fast retransmit
    state->recover = state->iss - 1;
}

void TcpWestwood::processRexmitTimer(TcpEventCode& event)
{
    TcpAlgorithmBase::processRexmitTimer(event);

    if (event == TCP_E_ABORT)
        return;

    // RFC 6582 section 3.2, "Retransmit timeouts": "record the highest sequence number
    // transmitted in the variable recover, and exit the fast recovery procedure if
    // applicable", so that the duplicates of the go-back start no fast retransmit (section 4)
    state->recover = state->snd_max - 1;
    state->fastRecovery = false;

    // TCP Westwood: congestion control with faster recovery. S. Mascolo, C. Casetti, M. Gerla, S.S. Lee, M. Sanadidi
    // After REXMIT timeout in TCP Westwood: a increases from 1 to 4, in steps of 1 during slow start,
    // and is set to 1 in cong. avoidance.
    // the cong. window is reset to 1 after a timeout, as is done by TCP Reno. Conservative. Reaseon: fairness.

    if (state->snd_cwnd < state->ssthresh) { // Slow start
        state->w_a = state->w_a + 1;
        if (state->w_a > 4)
            state->w_a = 4;
    }
    else { // Cong. avoidance
        state->w_a = 1;
    }

    // The record shows the threshold that the connection uses: one sample, after the floor.
    uint32_t oldSsthresh = state->ssthresh;
    if (state->w_RTTmin != SIMTIME_MAX)
        recalculateSlowStartThreshold();
    if (state->ssthresh < 2 * state->snd_mss)
        state->ssthresh = 2 * state->snd_mss;
    if (state->w_RTTmin != SIMTIME_MAX || state->ssthresh != oldSsthresh)
        conn->emitSsthresh(state->ssthresh);

    state->snd_cwnd = state->snd_mss;

    conn->emit(cwndSignal, state->snd_cwnd);

    state->afterRto = true;
    conn->retransmitOneSegment(true);
}

void TcpWestwood::receivedAckForUnackedData(uint32_t firstSeqAcked)
{
    TcpAlgorithmBase::receivedAckForUnackedData(firstSeqAcked);

    // the first acknowledged segment gives the RTT sample, so the list is cleared after it
    const TcpSegmentTransmitInfoList::Item *found = state->sentInfo.get(firstSeqAcked);

    if (found != nullptr) {
        simtime_t currentTime = simTime();
        simtime_t newRTT = currentTime - found->getFirstSentTime();

        // Update RTTmin
        if (newRTT < state->w_RTTmin && newRTT > 0 && found->getTransmitCount() == 1)
            state->w_RTTmin = newRTT;

        // cumul_ack: cumulative ack's that acks 2 or more pkts count 1,
        // because DUPACKs count them
        uint32_t cumul_ack = state->snd_una - firstSeqAcked; // acked bytes
        if ((state->dupacks * state->snd_mss) >= cumul_ack)
            cumul_ack = state->snd_mss; // cumul_ack = 1:
        else
            cumul_ack -= (state->dupacks * state->snd_mss);

        // security check: if previous steps are right cumul_ack shoudl be > 2:
        if (cumul_ack > (2 * state->snd_mss))
            cumul_ack = 2 * state->snd_mss;

        recalculateBWE(cumul_ack);
    } // Closes if w_sendtime != nullptr
    state->sentInfo.clearTo(state->snd_una);

    // Same behavior of Reno during fast recovery, slow start and cong. avoidance

    if (state->fastRecovery && !seqGE(state->snd_una - 1, state->recover)) {
        // RFC 6582 section 3.2, step 3, "Partial acknowledgments": "retransmit the first
        // unacknowledged segment. Deflate the congestion window by the amount of new data
        // acknowledged ... If the partial ACK acknowledges at least one SMSS of new data, then
        // add back SMSS bytes ... Send a new segment if permitted by the new value of cwnd ...
        // Do not exit the fast recovery procedure"; Linux does so for every congestion control:
        // it stays in its Recovery state until high_seq is acknowledged and marks the head lost
        // at each ACK of new data (tcp_input.c:3351-3390, tcp_recovery.c:137-161). The base
        // class has restarted the retransmission timer at this ACK, as at each partial ACK.
        uint32_t bytesAcked = state->snd_una - firstSeqAcked;
        state->snd_cwnd -= std::min(state->snd_cwnd, bytesAcked);
        if (bytesAcked >= state->snd_mss)
            state->snd_cwnd += state->snd_mss;
        conn->emit(cwndSignal, state->snd_cwnd);
        EV_DETAIL << "Westwood Fast Recovery - Partial ACK: retransmitting the first unacknowledged segment, cwnd=" << state->snd_cwnd << "\n";
        conn->retransmitOneSegment(false);
        sendData(false);
        return;
    }

    if (state->fastRecovery) {
        // RFC 6582 section 3.2, step 3, "Full acknowledgments", and RFC 5681 section 3.2,
        // step 6: the ACK of all data up to recover ends the fast recovery, with cwnd set to
        // ssthresh (option (2) of RFC 6582), the value that the paper of Westwood sets
        state->fastRecovery = false;
        //
        // Perform Fast Recovery: set cwnd to ssthresh (deflating the window).
        //
        EV_DETAIL << "Fast Recovery: setting cwnd to ssthresh=" << state->ssthresh << "\n";
        state->snd_cwnd = state->ssthresh;

        conn->emit(cwndSignal, state->snd_cwnd);
    }
    else {
        //
        // Perform slow start and congestion avoidance.
        //
        // cwndLimitedSlowStart and cwndLimitedCongestionAvoidance, as Linux tcp_reno_cong_avoid(),
        // which Linux Westwood uses: a window that the sender does not use does not grow, with
        // the parameter of the phase.
        if ((state->snd_cwnd < state->ssthresh ? state->cwndLimitedSlowStart : state->cwndLimitedCongestionAvoidance)
            && !conn->isCwndLimited(state->snd_cwnd, state->ssthresh)) {
            EV_DETAIL << "Not growing cwnd: not cwnd-limited\n";
        }
        else if (state->snd_cwnd < state->ssthresh) {
            EV_DETAIL << "cwnd <= ssthresh: Slow Start: increasing cwnd by one SMSS bytes to ";

            // perform Slow Start. RFC 2581: "During slow start, a TCP increments cwnd
            // by at most SMSS bytes for each ACK received that acknowledges new data."
            state->snd_cwnd += state->snd_mss;

            // Note: we could increase cwnd based on the number of bytes being
            // acknowledged by each arriving ACK, rather than by the number of ACKs
            // that arrive. This is called "Appropriate Byte Counting" (ABC) and is
            // described in RFC 3465. This RFC is experimental and probably not
            // implemented in real-life TCPs, hence it's commented out. Also, the ABC
            // RFC would require other modifications as well in addition to the
            // two lines below.
            //
//            int bytesAcked = state->snd_una - firstSeqAcked;
//            state->snd_cwnd += bytesAcked * state->snd_mss;

            conn->emit(cwndSignal, state->snd_cwnd);

            EV_DETAIL << "cwnd=" << state->snd_cwnd << "\n";
        }
        else {
            // perform Congestion Avoidance (RFC 2581)
            uint32_t incr = state->snd_mss * state->snd_mss / state->snd_cwnd;

            if (incr == 0)
                incr = 1;

            state->snd_cwnd += incr;

            conn->emit(cwndSignal, state->snd_cwnd);

            //
            // Note: some implementations use extra additive constant mss / 8 here
            // which is known to be incorrect (RFC 2581 p5)
            //
            // Note 2: RFC 3465 (experimental) "Appropriate Byte Counting" (ABC)
            // would require maintaining a bytes_acked variable here which we don't do
            //

            EV_DETAIL << "cwnd > ssthresh: Congestion Avoidance: increasing cwnd linearly, to " << state->snd_cwnd << "\n";
        }
    }

    sendData(false);
}

void TcpWestwood::receivedDuplicateAck()
{
    TcpAlgorithmBase::receivedDuplicateAck();

    {
        // BWE calculation: dupack counts 1
        uint32_t cumul_ack = state->snd_mss;
        recalculateBWE(cumul_ack);
    } // Closes if w_sendtime != nullptr

    // Behavior like Reno: in the fast recovery, each further duplicate ACK inflates cwnd by
    // SMSS (RFC 5681 section 3.2, step 4), also after a partial ACK (RFC 6582 section 3.2,
    // step 3), and starts no fast retransmit
    if (state->fastRecovery) {
        state->snd_cwnd += state->snd_mss;
        EV_DETAIL << "Westwood in Fast Recovery: inflating cwnd by SMSS, new cwnd=" << state->snd_cwnd << "\n";
        conn->emit(cwndSignal, state->snd_cwnd);
        sendData(false);
        return;
    }

    // RFC 6582 section 3.2, step 2: as in Rfc6582Recovery, the third duplicate ACK starts a
    // fast retransmit and a fast recovery only when the cumulative ACK "covers more than
    // recover", so that the losses of one window start one (section 1), and the duplicates
    // of the go-back after a timeout none (section 4).
    if (state->dupacks == state->dupthresh && !seqGreater(state->snd_una - 1, state->recover)) {
        EV_DETAIL << "Westwood on dupAcks == DUPTHRESH(=" << state->dupthresh << "): the cumulative ACK does not cover more than recover=" << state->recover << ", no Fast Retransmit and no Fast Recovery\n";
        return;
    }

    if (state->dupacks == state->dupthresh) {
        EV_DETAIL << "Westwood on dupAcks == DUPTHRESH(=" << state->dupthresh << ": Faster Retransmit \n";

        // RFC 6582 section 3.2, step 2: "the value of recover is incremented to the value of
        // the highest sequence number transmitted by the TCP so far"; Linux sets high_seq at
        // each entry into recovery, for every congestion control (tcp_init_cwnd_reduction())
        state->recover = state->snd_max - 1;
        state->fastRecovery = true;
        EV_DETAIL << "Westwood: set recover=" << state->recover << "\n";

        // TCP Westwood: congestion control with faster recovery. S. Mascolo, C. Casetti, M. Gerla, S.S. Lee, M. Sanadidi
        // During the cong. avoidance phase we are probing for extra available bandwidth.
        // Therefore, when n DUPACKS are received, it means that we have hit the network
        // capacity. Thus, the slow start threshold is set equal to the available pipe size
        // (BWE*RTTmin), the cong. window is set equal to ssthresh and the cong. avoidance phase
        // is entered again to gently probe for new available bandwitdh.

        // During the slow start phase we are still probing for the available bandwidth.
        // Therefore the BWE we obtain after n duplicate ACKs is used to set the slow start threshold.
        // After ssthresh has been set, the cong. window is set equal to the slow start theshold only
        // if cwin>ssthresh. In other words, during slow start, cwin still features an exponential
        // increase as in the current implementation of TCP Reno.

        // a increases from 1 to 4 in steps of 0.25 every time 3 DUPACKS are received in slow start.
        // while is set to 1 in cong. avoidance. (is initialized as 1).
        // The purpose of the theshold reduction factor a is to dampen a possible overestimation of
        // the available bandwidth. the more frequently a triple DUPACK is received during slow start,
        // the bigger the reduction factor becomes.
        // a is restored to 1 in cong. avoidance: ssthresh was set correctly and there is no need to reduce
        // the impact of BWE

        if (state->snd_cwnd < state->ssthresh) { // Slow start
            state->w_a = state->w_a + 0.25;
            if (state->w_a > 4)
                state->w_a = 4;
        }
        else { // Cong. avoidance
            state->w_a = 1;
        }

        if (state->w_RTTmin != SIMTIME_MAX) {
            recalculateSlowStartThreshold();
            conn->emitSsthresh(state->ssthresh);
        }
        // reset cwnd to ssthresh, if larger
        if (state->snd_cwnd > state->ssthresh)
            state->snd_cwnd = state->ssthresh;

        conn->emit(cwndSignal, state->snd_cwnd);

        EV_DETAIL << " set cwnd=" << state->snd_cwnd << ", ssthresh=" << state->ssthresh << "\n";

        // Fast Retransmission: retransmit missing segment without waiting
        // for the REXMIT timer to expire
        restartRexmitTimer();
        conn->retransmitOneSegment(false);

        sendData(false);
    }
}



} // namespace tcp
} // namespace inet

