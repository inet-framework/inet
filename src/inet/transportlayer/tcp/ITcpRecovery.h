//
// Copyright (C) 2023 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_ITCPRECOVERY_H
#define __INET_ITCPRECOVERY_H

#include "inet/transportlayer/tcp_common/TcpHeader.h"

namespace inet {
namespace tcp {

class INET_API ITcpRecovery : public cObject
{
  public:
    virtual bool isDuplicateAck(const TcpHeader *tcpHeader, uint32_t payloadLength) = 0;

    virtual void receivedAckForUnackedData(uint32_t numBytesAcked) = 0;

    virtual void receivedDuplicateAck() = 0;

    /**
     * Called when snd_una is about to advance, BEFORE the acked range
     * [fromSeq, toSeq) is discarded from the send/rexmit queues, while the
     * scoreboard entry for that range (transmit count, SACK state) is still
     * valid. Lets a recovery algorithm tell reordering apart from loss.
     */
    virtual void segmentsAcked(uint32_t fromSeq, uint32_t toSeq) = 0;

    /**
     * Called after data was sent; the argument is the seqno of the first byte.
     * Used by rate-limited recovery (RFC 6937 PRR) to account transmitted
     * bytes, and by loss probes to (re)arm their timer.
     */
    virtual void dataSent(uint32_t fromSeq) = 0;

    /**
     * Called after a segment was retransmitted, over [fromSeq, toSeq).
     */
    virtual void segmentRetransmitted(uint32_t fromSeq, uint32_t toSeq) = 0;

    /**
     * Called when the retransmission timer expired, after the algorithm's own
     * RTO handling. Lets a recovery algorithm capture undo state or start a
     * spurious-RTO detection episode (RFC 5682 F-RTO).
     */
    virtual void onRexmitTimeout() = 0;

    /**
     * Called when the RACK reordering timer expired (RFC 8985 / Linux
     * ICSK_TIME_REO_TIMEOUT) and loss detection has just marked further bytes
     * lost, so the newly lost data can be retransmitted.
     */
    virtual void reoTimeout() = 0;

    /**
     * Called for an ACK of new data outside a recovery, after SND.UNA advanced and
     * before the window grows and new data goes out. A recovery that marks a loss
     * while it processes the ACK (RACK, RFC 8985) starts the recovery here when this
     * ACK showed a loss, and returns true; then this ACK neither grows the window nor
     * goes through receivedAckForUnackedData().
     */
    virtual bool startRecoveryOnLoss() { return false; }

    /**
     * Called for an ACK of new data outside a recovery, when it started no recovery,
     * after the window grew and before the sending by the window. RFC 6675 section 2
     * counts an ACK with new SACK information as a duplicate ACK also when it moves
     * SND.UNA, and step (3) of its section 5 may send new data by the pipe; with the loss
     * detection of DupThresh, as RFC 8985 section 9.2 excludes RFC 6675 with RACK.
     */
    virtual void receivedAckForUnackedDataOutsideRecovery() {}
};

} // namespace tcp
} // namespace inet

#endif

