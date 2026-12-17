//
// Copyright (C) 2004 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/transportlayer/tcp/flavours/TcpClassicAlgorithmBase.h"

#include "inet/transportlayer/tcp/Tcp.h"
#include "inet/transportlayer/tcp/TcpSackRexmitQueue.h"
#include "inet/transportlayer/tcp/flavours/Rfc6675Recovery.h"

namespace inet {
namespace tcp {

void TcpClassicAlgorithmBaseStateVariables::setSendQueueLimit(uint32_t newLimit)
{
    // The initial value of ssthresh SHOULD be set arbitrarily high (e.g.,
    // to the size of the largest possible advertised window) -> defined by sendQueueLimit
    sendQueueLimit = newLimit;
    ssthresh = sendQueueLimit;
}

std::string TcpClassicAlgorithmBaseStateVariables::str() const
{
    std::stringstream out;
    out << TcpAlgorithmBaseStateVariables::str();
    out << " ssthresh=" << ssthresh;
    return out.str();
}

std::string TcpClassicAlgorithmBaseStateVariables::detailedInfo() const
{
    std::stringstream out;
    out << TcpAlgorithmBaseStateVariables::detailedInfo();
    out << "ssthresh=" << ssthresh << "\n";
    return out.str();
}

// ---

TcpClassicAlgorithmBase::TcpClassicAlgorithmBase() : TcpAlgorithmBase(),
    state((TcpClassicAlgorithmBaseStateVariables *&)TcpAlgorithm::state)
{
}

void TcpClassicAlgorithmBase::initializeAlgorithm()
{
    TcpAlgorithmBase::initializeAlgorithm();
    state->ssthresh = conn->getTcpMain()->par("initialSsthresh");
}

TcpClassicAlgorithmBase::~TcpClassicAlgorithmBase()
{
    delete congestionControl;
    delete recovery;
}

void TcpClassicAlgorithmBase::established(bool active)
{
    TcpAlgorithmBase::established(active);

    // the record of ssthresh starts with the initial threshold, at the time of the establishment
    conn->emitSsthresh(state->ssthresh);

    recovery = createRecovery();
    congestionControl = createCongestionControl();
}

void TcpClassicAlgorithmBase::processRexmitTimer(TcpEventCode& event)
{
    TcpAlgorithmBase::processRexmitTimer(event);

    if (event == TCP_E_ABORT)
        return;

    if (recovery != nullptr)
        recovery->onRexmitTimeout();

    // a timeout ends the fast recovery, and the inflation of its window
    state->lossRecovery = false;
    state->cwndInflation = 0;

    // RFC 5681, page 8:
    // "Furthermore, upon a timeout cwnd MUST be set to no more than the loss
    // window, LW, which equals 1 full-sized segment (regardless of the
    // value of IW).  Therefore, after retransmitting the dropped segment
    // the TCP sender uses the slow start algorithm to increase the window
    // from 1 full-sized segment to the new value of ssthresh, at which
    // point congestion avoidance again takes over."
    //
    // RFC 5681, page 7:
    // "When a TCP sender detects segment loss using the retransmission
    // timer and the given segment has not yet been resent by way of the
    // retransmission timer, the value of ssthresh MUST be set to no more
    // than the value given in equation (4):
    //
    //   ssthresh = max (FlightSize / 2, 2*SMSS)            (4)
    //
    // where, as discussed above, FlightSize is the amount of outstanding
    // data in the network."
    //
    // A later timeout of the same segment keeps ssthresh: "the given segment has
    // not yet been resent" is false, and the window is then 1 segment (Linux
    // tcp_enter_loss() also sets ssthresh only at the first timeout).
    if (state->rexmit_count == 1) {
        state->ssthresh = calculateSsthreshForRto();
        conn->emitSsthresh(state->ssthresh);
    }

    state->snd_cwnd = calculateCwndForRto();
    conn->emit(cwndSignal, state->snd_cwnd);

    EV_INFO << "Begin Slow Start: resetting cwnd to " << state->snd_cwnd
            << ", ssthresh=" << state->ssthresh << "\n";

    state->afterRto = true;

    conn->markOutstandingLostOnRto();
    conn->retransmitOneSegment(true);
}

void TcpClassicAlgorithmBase::tlpLossResponse()
{
    // RFC 8985 section 7.4.2: "invoke a congestion control response equivalent to a
    // fast recovery". Linux runs tcp_init_cwnd_reduction() and
    // tcp_end_cwnd_reduction() at once: the ssthresh of the flavour, and cwnd = ssthresh.
    state->ssthresh = calculateSsthreshForFastRecovery();
    state->snd_cwnd = state->ssthresh;
    conn->emitSsthresh(state->ssthresh);
    conn->emit(cwndSignal, state->snd_cwnd);
    EV_INFO << "TLP: the probe repaired a lost tail, cwnd reduced to ssthresh=" << state->ssthresh << "\n";
}

void TcpClassicAlgorithmBase::receivedAckForUnackedData(uint32_t firstSeqAcked)
{
    TcpAlgorithmBase::receivedAckForUnackedData(firstSeqAcked);

    uint32_t numBytesAcked = state->snd_una - firstSeqAcked;
    // An ACK that shows a loss starts the recovery before the window grows and before
    // new data goes out (BD-71); the start (RFC 6675 step (4), PRR) has processed this
    // ACK, so the recovery does not take it a second time.
    bool recoveryStarted = !isInFastRecovery() && recovery->startRecoveryOnLoss();
    bool inFastRecovery = isInFastRecovery();
    if (recoveryStarted)
        ackedInFastRecovery(numBytesAcked);
    else if (inFastRecovery) {
        recovery->receivedAckForUnackedData(numBytesAcked);
        ackedInFastRecovery(numBytesAcked);
    }
    else if (!processEce(numBytesAcked))
        congestionControl->receivedAckForUnackedData(numBytesAcked);
    // RFC 6675 section 5 step (3) for an ACK of new data that counts as a duplicate ACK
    // (section 2), after the window grew (BD-74)
    if (!recoveryStarted && !inFastRecovery)
        recovery->receivedAckForUnackedDataOutsideRecovery();

    ackProcessed(inFastRecovery);

    // Outside a fast recovery, an ACK of new data ends the guesses that the
    // duplicate ACKs before it made (Linux tcp_reset_reno_sack()).
    if (!state->sack_enabled && !state->lossRecovery)
        conn->getRexmitQueueForUpdate()->resetSackedBit();

    sendData(false);
    ensureRexmitTimerArmed();

    // RFC 8985 section 7.2: an ACK of new data arms the probe timeout, except in a fast
    // recovery. TcpAlgorithmBase::receivedAckForUnackedData() did not arm it, because the
    // recovery was still running; when this ACK ended the recovery, it arms it now, as
    // Linux tcp_ack() calls tcp_set_xmit_timer() after tcp_fastretrans_alert() has left
    // the recovery. Step (C) sends without dataSent(), so a segment that it sent at this
    // ACK armed nothing either (BD-85).
    if (inFastRecovery && !state->lossRecovery)
        schedulePto();
}

void TcpClassicAlgorithmBase::dataSent(uint32_t fromseq)
{
    TcpAlgorithmBase::dataSent(fromseq);
    if (recovery != nullptr)
        recovery->dataSent(fromseq);
}

void TcpClassicAlgorithmBase::segmentRetransmitted(uint32_t fromseq, uint32_t toseq)
{
    TcpAlgorithmBase::segmentRetransmitted(fromseq, toseq);
    if (recovery != nullptr)
        recovery->segmentRetransmitted(fromseq, toseq);
}

void TcpClassicAlgorithmBase::segmentsAcked(uint32_t fromSeq, uint32_t toSeq)
{
    if (recovery != nullptr)
        recovery->segmentsAcked(fromSeq, toSeq);
}

bool TcpClassicAlgorithmBase::processEce(uint32_t numBytesAcked)
{
    if (state->ect && state->gotEce) {
        // RFC 3168, page 18
        // "If the sender receives an ECN-Echo (ECE) ACK
        // packet (that is, an ACK packet with the ECN-Echo flag set in the TCP
        // header), then the sender knows that congestion was encountered in the
        // network on the path from the sender to the receiver.  The indication
        // of congestion should be treated just as a congestion loss in non-
        // ECN-Capable TCP. That is, the TCP source halves the congestion window
        // "cwnd" and reduces the slow start threshold "ssthresh".  The sending
        // TCP SHOULD NOT increase the congestion window in response to the
        // receipt of an ECN-Echo ACK packet.
        // ...
        //   The value of the congestion window is bounded below by a value of one MSS.
        // ...
        //   TCP should not react to congestion indications more than once every
        // window of data (or more loosely, more than once every round-trip
        // time). That is, the TCP sender's congestion window should be reduced
        // only once in response to a series of dropped and/or CE packets from a
        // single window of data.  In addition, the TCP source should not decrease
        // the slow-start threshold, ssthresh, if it has been decreased
        // within the last round trip time."
        if (simTime() - state->eceReactionTime > state->srtt) {
            // the window is bounded below by one segment, so at one segment it cannot halve
            bool atOneSegment = state->snd_cwnd <= state->snd_mss;
            state->snd_cwnd = calculateSsthreshForEce();
            conn->emit(cwndSignal, state->snd_cwnd);
            EV_INFO << "cwnd = cwnd / 2: received ECN-Echo ACK... new cwnd = " << state->snd_cwnd << "\n";

            state->ssthresh = state->snd_cwnd;
            conn->emitSsthresh(state->ssthresh);
            EV_INFO << "ssthresh = cwnd: received ECN-Echo ACK... new ssthresh = " << state->ssthresh << "\n";

            state->sndCwr = true;

            // RFC 3168, page 18
            // "The sending TCP MUST reset the retransmit timer on receiving
            // the ECN-Echo packet when the congestion window is one.  The
            // sending TCP will then be able to send a new packet only when
            // the retransmit timer expires."
            // The window is one at the ECN-Echo, before the halving; a halving from up to two
            // segments to one is a decrease and needs no wait. Linux does neither
            // (eceAtOneSegment).
            if (atOneSegment && !linuxEceAtOneSegment) {
                restartRexmitTimer();
                state->eceHold = true;
                EV_INFO << "cwnd = 1 MSS... reset retransmit timer, no new data until it expires.\n";
            }
            state->eceReactionTime = simTime();
        }
        else
            EV_INFO << "multiple ECN-Echo ACKs in less than rtt... no ECN reaction and no window growth\n";
        state->gotEce = false;
        // "The sending TCP SHOULD NOT increase the congestion window in response to the
        // receipt of an ECN-Echo ACK packet" (rfc3168.txt:970-972), also after the
        // reduction; Linux grows no cwnd in its CWR state (tcp_cong_control())
        return true;
    }
    return false;
}

bool TcpClassicAlgorithmBase::isDuplicateAck(const TcpHeader *tcpHeader, uint32_t payloadLength)
{
    return recovery->isDuplicateAck(tcpHeader, payloadLength);
}

void TcpClassicAlgorithmBase::receivedAckForAlreadyAckedData(const TcpHeader *tcpHeader, uint32_t payloadLength)
{
    TcpAlgorithmBase::receivedAckForAlreadyAckedData(tcpHeader, payloadLength);

    // Outside a fast recovery, an old ACK that is no duplicate (for example data
    // of the peer) resets the duplicate-ACK counter. The inferred SACKs of the
    // duplicate ACKs before it go with it, so that before the fast retransmit
    // they give the room of at most two segments, as Limited Transmit does
    // (RFC 3042).
    if (!state->sack_enabled && !state->lossRecovery && state->dupacks == 0)
        conn->getRexmitQueueForUpdate()->resetSackedBit();
}

void TcpClassicAlgorithmBase::receivedDuplicateAck()
{
    // Without SACK, TcpAlgorithmBase sends the Limited Transmit data; with SACK,
    // the recovery sends it itself, by NextSeg()
    if (!state->sack_enabled) {
        // the duplicate ACK tells that one more segment has left the network
        // (Linux tcp_add_reno_sack())
        conn->getRexmitQueueForUpdate()->addInferredSack();
        TcpAlgorithmBase::receivedDuplicateAck();
    }

    recovery->receivedDuplicateAck();
}

uint32_t TcpClassicAlgorithmBase::getBytesInFlight() const
{
    return state->linuxBytesInFlight ? getLinuxBytesInFlight() : getRfcBytesInFlight();
}

uint32_t TcpClassicAlgorithmBase::getLinuxBytesInFlight() const
{
    // Linux tcp_packets_in_flight(): packets_out - (sacked_out + lost_out) + retrans_out.
    // Without SACK, the duplicate ACKs set the SACKed marks (addInferredSack()).
    auto rexmitQueue = conn->getRexmitQueue();
    int64_t inFlight = (int64_t)(state->snd_max - conn->getDataSndUna()) - rexmitQueue->getSacked() - rexmitQueue->getLost() + rexmitQueue->getRetrans();
    return inFlight < 0 ? 0 : inFlight;
}

uint32_t TcpClassicAlgorithmBase::getRfcBytesInFlight() const
{
    // RFC 6675 section 5: "Once a TCP is in the loss recovery phase, the following
    // procedure MUST be used for each arriving ACK", and its step (C) sends while
    // "cwnd - pipe >= 1 SMSS"; so a send in a SACK recovery counts the pipe.
    if (state->sack_enabled && state->lossRecovery) {
        if (auto sackRecovery = dynamic_cast<Rfc6675Recovery *>(recovery))
            return sackRecovery->computePipe();
    }
    // RFC 5681 section 2: "At any given time, a TCP MUST NOT send data with a
    // sequence number higher than the sum of the highest acknowledged sequence
    // number and the minimum of cwnd and rwnd." The next byte is snd_nxt, also in
    // the go-back after a timeout. In a fast recovery without SACK, RFC 5681 steps
    // 3 and 4 and RFC 6582 step 3 inflate cwnd; cwnd stays at ssthresh here, and
    // the inflation leaves the count instead, which gives the same room. A count
    // below zero is zero: the room is then at most cwnd, so the inflation counts
    // at most the outstanding data, as the note of step 4 allows ("A TCP MAY
    // therefore limit the number of times cwnd is artificially inflated during
    // loss recovery to the number of outstanding segments").
    int64_t inFlight = (int64_t)(state->snd_nxt - conn->getDataSndUna()) - state->cwndInflation;
    return inFlight < 0 ? 0 : inFlight;
}

} // namespace tcp
} // namespace inet

