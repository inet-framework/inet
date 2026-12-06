//
// Copyright (C) 2020 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/transportlayer/tcp/flavours/Rfc5681Recovery.h"

#include <algorithm> // min,max

#include "inet/transportlayer/tcp/Tcp.h"
#include "inet/transportlayer/tcp/TcpSackRexmitQueue.h"
#include "inet/transportlayer/tcp/TcpSendQueue.h"
#include "inet/transportlayer/tcp/TcpSimsignals.h"
#include "inet/transportlayer/tcp/flavours/TcpAlgorithmBase.h"

namespace inet {
namespace tcp {

Rfc5681Recovery::Rfc5681Recovery(TcpStateVariables *state, TcpConnection *conn, bool recoverAfterTimeout) :
    state(check_and_cast<TcpClassicAlgorithmBaseStateVariables *>(state)), conn(conn), recoverAfterTimeout(recoverAfterTimeout)
{
    // the guard of RFC 6582 section 4 after a timeout (onRexmitTimeout()): recover starts
    // one below the ISS, as in Rfc6582Recovery, so the first fast retransmit is free
    if (recoverAfterTimeout)
        this->state->recover = this->state->iss - 1;
}

void Rfc5681Recovery::onRexmitTimeout()
{
    // RFC 6582 section 4: after a timeout, the go-back sends again segments that the
    // receiver can already have, and their duplicate ACKs must not start a fast
    // retransmit, whose ssthresh would come from the FlightSize of before the timeout. At
    // a timeout (step 4 of section 3.2) "record the highest sequence number transmitted in
    // the variable recover"; the fast retransmit of Reno itself stays as RFC 5681 defines it.
    if (recoverAfterTimeout)
        state->recover = state->snd_max - 1;
}

bool Rfc5681Recovery::isDuplicateAck(const TcpHeader *tcpHeader, uint32_t payloadLength)
{
    //"
    // DUPLICATE ACKNOWLEDGMENT: An acknowledgment is considered a
    // "duplicate" in the following algorithms when
    //   (a) the receiver of the ACK has outstanding data,
    //"
    bool a = state->snd_una != state->snd_max;
    //"
    //   (b) the incoming acknowledgment carries no data,
    //"
    bool b = payloadLength == 0;
    //"
    //   (c) the SYN and FIN bits are both off,
    //"
    bool c = !tcpHeader->getSynBit() && !tcpHeader->getFinBit();
    //"
    //   (d) the acknowledgment number is equal to the greatest acknowledgment
    //       received on the given connection (TCP.UNA from [RFC 793]) and
    //"
    bool d = tcpHeader->getAckNo() == state->snd_una;
    //"
    //   (e) the advertised window in the incoming acknowledgment equals the
    //       advertised window in the last incoming acknowledgment.
    //"
    // The connection has already written the window of this ACK into snd_wnd, so it keeps
    // whether the ACK is a window update (duplicateAckWindowRule).
    bool e = !state->snd_wnd_updated;
    return a && b && c && d && e;
}

void Rfc5681Recovery::receivedAckForUnackedData(uint32_t numBytesAcked)
{
    //"
    // 6. When the next ACK arrives that acknowledges previously
    //    unacknowledged data, a TCP MUST set cwnd to ssthresh (the value
    //    set in step 2).  This is termed "deflating" the window.
    //"
    EV_INFO << "Fast Recovery: setting cwnd to ssthresh=" << state->ssthresh << "\n";
    state->snd_cwnd = state->ssthresh;
    conn->emit(cwndSignal, state->snd_cwnd);
    state->cwndInflation = 0;
    state->lossRecovery = false;
}

void Rfc5681Recovery::receivedDuplicateAck()
{
    TcpAlgorithmBase *algorithm = check_and_cast<TcpAlgorithmBase *>(conn->getTcpAlgorithmForUpdate());

    // This recovery runs only without SACK. cwnd stays at ssthresh and is not
    // inflated. The count of the bytes in flight gives the room to send instead
    // (TcpClassicAlgorithmBase::getBytesInFlight()): with bytesInFlightRule "rfc",
    // the inflation of steps 3 and 4 (cwndInflation) leaves the count; with
    // "linux", every duplicate ACK takes one segment out of the count, as Linux
    // tcp_add_reno_sack() does. Both give the room of the RFC's inflated cwnd
    // minus FlightSize while each segment is full-sized.

    //"
    // 2. When the third duplicate ACK is received, a TCP MUST set ssthresh
    //    to no more than the value given in equation (4).
    //"
    // RFC 6582 section 4: no fast retransmit before the cumulative ACK covers more than
    // recover, the highest sequence number sent before the last timeout
    if (recoverAfterTimeout && state->dupacks == state->dupthresh && !state->lossRecovery && !seqGreater(state->snd_una - 1, state->recover))
        EV_INFO << "Reno on dupAcks == DUPTHRESH(=" << state->dupthresh << "): the cumulative ACK does not cover more than recover=" << state->recover << ", no Fast Retransmit\n";
    else if (state->dupacks == state->dupthresh && !state->lossRecovery) {
        EV_INFO << "Reno on dupAcks == DUPTHRESH(=" << state->dupthresh << ": perform Fast Retransmit, and enter Fast Recovery:";

        //"
        //   ssthresh = max (FlightSize / 2, 2*SMSS)            (4)
        //
        // When [RFC3042] is in use, additional data sent in limited transmit
        // MUST NOT be included in this calculation.
        //"
        state->ssthresh = algorithm->calculateSsthresh(conn->getFlightSize());
        conn->emitSsthresh(state->ssthresh);

        //"
        // 3. The lost segment starting at SND.UNA MUST be retransmitted and
        //    cwnd set to ssthresh plus 3*SMSS.  This artificially "inflates"
        //    the congestion window by the number of segments (three) that have
        //    left the network and which the receiver has buffered.
        //"
        // cwnd is not inflated: the inflation leaves the count of the bytes in
        // flight instead ("rfc"), or the three duplicate ACKs took three segments
        // out of it ("linux").
        state->snd_cwnd = state->ssthresh;
        conn->emit(cwndSignal, state->snd_cwnd);
        state->cwndInflation = state->dupacks * state->snd_effmss;

        EV_DETAIL << " set cwnd=" << state->snd_cwnd << ", ssthresh=" << state->ssthresh << "\n";

        // The retransmission takes the place of the lost head in the bytes in
        // flight (Linux marks it lost), so the head does not count two times.
        conn->getRexmitQueueForUpdate()->markHeadLost();
        conn->retransmitOneSegment(false);

        // the fast recovery lasts until an ACK of new data (step 6) or a timeout
        state->lossRecovery = true;

        // try to transmit new segments (RFC 2581)
        algorithm->sendData(false);
    }
    //"
    // 4. For each additional duplicate ACK received (after the third),
    //    cwnd MUST be incremented by SMSS.  This artificially inflates the
    //    congestion window in order to reflect the additional segment that
    //    has left the network.
    //"
    // Not done on cwnd: the inflation leaves the count of the bytes in flight
    // ("rfc"), or the duplicate ACK already took the segment out of the count
    // ("linux"), and an increment of cwnd would count it a second time.
    else if (state->lossRecovery) {
        state->cwndInflation += state->snd_effmss;
        //"
        // 5.  When previously unsent data is available and the new value of
        //     cwnd and the receiver's advertised window allow, a TCP SHOULD
        //     send 1*SMSS bytes of previously unsent data.
        //"
        algorithm->sendData(false);
    }
}

} // namespace tcp
} // namespace inet

