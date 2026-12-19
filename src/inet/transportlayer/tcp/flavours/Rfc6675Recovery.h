//
// Copyright (C) 2020 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_RFC6675RECOVERY_H
#define __INET_RFC6675RECOVERY_H

#include "inet/transportlayer/tcp/ITcpRecovery.h"
#include "inet/transportlayer/tcp/TcpConnection.h"
#include "inet/transportlayer/tcp/flavours/TcpClassicAlgorithmBase.h"

namespace inet {
namespace tcp {

/**
 * Implements RFC 6675: A Conservative Loss Recovery Algorithm Based on Selective Acknowledgment (SACK) for TCP.
 */
class INET_API Rfc6675Recovery : public ITcpRecovery
{
  protected:
    TcpClassicAlgorithmBaseStateVariables *state = nullptr;
    TcpConnection *conn = nullptr;

    // RACK marked a loss while it processed the SACK option of the ACK in hand, so that
    // startRecoveryOnLoss() or receivedDuplicateAck() starts the recovery in that ACK
    bool rackLossMarkedByAck = false;
    // a loss was marked since the last step (C): the reordering timer sends for it (BD-86)
    bool lossMarkedSinceStepC = false;

    // a segment that only the cumulative ACK in hand acknowledges advanced the reference
    // of RACK (Linux tp->rack.advanced), so the detection runs again after SND.UNA moved
    bool rackAdvancedByCumulativeAck = false;
    // the SACK option of the ACK in hand advanced the reference of RACK, so the reference is
    // the most recently sent segment that this ACK SACKs (RFC 8985 section 6.2 step 2)
    bool rackAdvancedBySackOption = false;

    virtual void stepA();
    virtual void stepB();
    virtual void stepC();

    virtual void step4(bool sndUnaAdvanced = false, bool retransmitSndUna = true);
    /** A new recovery at the ACK that ended one by step (A), for a loss in the next window (BD-82). */
    virtual bool startRecoveryAfterRecoveryEnded();

    /** Steps (3.1) to (3.3) of RFC 6675 section 5: Limited Transmit by the pipe. */
    virtual void limitedTransmitByPipe();

  public:
    Rfc6675Recovery(TcpStateVariables *state, TcpConnection *conn) : state(check_and_cast<TcpClassicAlgorithmBaseStateVariables *>(state)), conn(conn) { }

    virtual bool isDuplicateAck(const TcpHeader *tcpHeader, uint32_t payloadLength) override;

    virtual void receivedAckForUnackedData(uint32_t numBytesAcked) override;

    virtual void receivedDuplicateAck() override;

    virtual bool processSACKOption(const Ptr<const TcpHeader>& tcpHeader, const TcpOptionSack& option);
    /**
     * For SACK TCP. RFC 6675, page 5: "This routine returns whether the given
     * sequence number is considered to be lost.  The routine returns true when
     * either DupThresh discontiguous SACKed sequences have arrived above
     * 'SeqNum' or (DupThresh - 1) * SMSS bytes with sequence numbers greater
     * than 'SeqNum' have been SACKed.  Otherwise, the routine returns
     * false."
     */
    virtual bool isLost(uint32_t seqNum);

    /**
     * RFC 6675 section 5.1: whether an RTO during a loss recovery still blocks a new
     * recovery, which it does until snd_una reaches the RecoveryPoint of the RTO.
     */
    virtual bool isRecoveryBlockedAfterRto();

    /**
     * RFC 8985 RACK: advance the RACK reference to the most recently sent
     * delivered segment and mark earlier-sent, still-unacked segments as lost
     * once RACK.rtt + reo_wnd has elapsed. Returns the number of newly lost bytes.
     */
    virtual uint32_t rackDetectAndMarkLost(bool fromReoTimer = false);

    /**
     * RFC 8985 section 6.2 step 2 for the segments in [fromSeq, toSeq) that the
     * cumulative ACK acknowledges and that no SACK acknowledged before (Linux
     * tcp_clean_rtx_queue() -> tcp_rack_advance()). Called while the scoreboard of the
     * range is intact.
     */
    virtual void rackAdvanceOnCumulativeAck(uint32_t fromSeq, uint32_t toSeq);

    /**
     * RFC 8985 section 6.2 step 2, second condition: whether the RTT of a retransmitted
     * segment is ambiguous, below the minimum RTT, or no minimum RTT is known yet.
     */
    virtual bool isRackRttAmbiguous(simtime_t rtt) const;

    /**
     * RFC 8985 RACK_sent_after(): whether a send at (t1, e1) of the segment that ends at
     * seq1 came after a send at (t2, e2) of the one that ends at seq2. The event of the
     * send orders the sends of one simulation time; the sequence order breaks the tie only
     * within one event.
     */
    static bool isSentAfter(simtime_t t1, eventnumber_t e1, uint32_t seq1, simtime_t t2, eventnumber_t e2, uint32_t seq2);

    /**
     * RFC 8985 section 6.2 step 5 after SND.UNA moved, when the cumulative ACK advanced
     * the reference of RACK (Linux tcp_fastretrans_alert() -> tcp_rack_mark_lost()).
     */
    virtual void rackDetectAfterCumulativeAck();

    /**
     * Linux tcp_check_sack_reordering(): reordering is proven when data at lowSeq
     * was delivered while a higher sequence number (the SACK fack) had already been
     * SACKed. Grows the learned reordering degree, bounded by maxReordering.
     */
    virtual void checkSackReordering(uint32_t lowSeq);

    /** @name Loss undo (RFC 2883 D-SACK, RFC 3522 Eifel), Linux tcp_undo_cwnd_reduction() */
    //@{
    /** Capture the undo context (marker, priorCwnd/priorSsthresh) at recovery entry. */
    virtual void undoInit();
    /** At a retransmission timeout: true if the timeout starts a new loss episode (Linux tcp_enter_loss()). */
    virtual bool isNewLossEpisode() const;
    /** A retransmission of [fromSeq, toSeq) went out: stamp the first one (Eifel) and count it. */
    virtual void countUndoRetransmission(uint32_t fromSeq, uint32_t toSeq);
    /** A D-SACK for [fromSeq, toSeq) arrived: confirm that many retransmissions as spurious. */
    virtual void noteDsack(uint32_t fromSeq, uint32_t toSeq);
    /** Eifel (RFC 3522): the last ACK's TSecr predates our first retransmission. */
    virtual bool packetDelayed() const;
    /** True if the cwnd reduction of the current episode may be undone. */
    virtual bool mayUndo() const;
    /** Restore cwnd/ssthresh reduced by a now-known-spurious recovery. */
    virtual void undoCwndReduction();
    /** RFC 5682 F-RTO: decide/close a spurious-RTO episode. */
    virtual void processFrtoEpisode();
    //@}

    /** @name Proportional Rate Reduction (RFC 9937, which obsoletes RFC 6937), Linux tcp_cwnd_reduction() */
    //@{
    /** Newly acked+sacked bytes carried by the ACK currently being processed. */
    virtual uint32_t prrNewlyDelivered() const;
    /** Bytes that the loss detection marked lost at the ACK currently being processed. */
    virtual uint32_t prrNewlyLost() const;
    /** Per-ACK cwnd sizing: snd_cwnd = pipe + sndcnt. */
    virtual void prrCwndReduction(int newlyAckedSacked, int newlyLost, bool sndUnaAdvanced);
    /** Recovery exit: snd_cwnd = ssthresh. */
    virtual void prrEndCwndReduction();
    //@}

    virtual void onRexmitTimeout() override;
    virtual void reoTimeout() override;
    virtual bool startRecoveryOnLoss() override;

    virtual void receivedAckForUnackedDataOutsideRecovery() override;
    virtual void segmentsAcked(uint32_t fromSeq, uint32_t toSeq) override;
    virtual void dataSent(uint32_t fromSeq) override;
    virtual void segmentRetransmitted(uint32_t fromSeq, uint32_t toSeq) override;

    /**
     * For SACK TCP. RFC 6675, page 5: "This routine traverses the sequence
     * space from HighACK to HighData and MUST set the "pipe" variable to an
     * estimate of the number of octets that are currently in transit between
     * the TCP sender and the TCP receiver."
     */
    virtual void setPipe();

    /**
     * The value that setPipe() gives the "pipe" variable, without setting it and
     * without its signal: the count of the bytes in flight of a SACK recovery for
     * bytesInFlightRule "rfc".
     */
    virtual uint32_t computePipe();

    /**
     * For SACK TCP. RFC 6675, page 6: "This routine uses the scoreboard data
     * structure maintained by the Update() function to determine what to transmit
     * based on the SACK information that has arrived from the data receiver
     * (and hence been marked in the scoreboard).  NextSeg () MUST return the
     * sequence number range of the next segment that is to be
     * transmitted..."
     * Returns true if a valid sequence number (for the next segment) is found and
     * returns false if no segment should be send.
     */
    virtual bool nextSeg(uint32_t& seqNum);
};

} // namespace tcp
} // namespace inet

#endif

