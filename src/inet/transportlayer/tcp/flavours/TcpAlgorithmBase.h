//
// Copyright (C) 2004 OpenSim Ltd.
// Copyright (C) 2009-2010 Thomas Reschka
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_TCPBASEALG_H
#define __INET_TCPBASEALG_H

#include "inet/transportlayer/tcp/TcpAlgorithm.h"
#include "inet/transportlayer/tcp/flavours/TcpAlgorithmBaseState_m.h"
#include "inet/transportlayer/tcp/TcpSimsignals.h"

namespace inet {
namespace tcp {

/**
 * Includes basic TCP algorithms: adaptive retransmission, PERSIST timer,
 * keep-alive, delayed acks -- EXCLUDING congestion control. Congestion
 * control is implemented in subclasses such as TCPTahoeAlg or TCPRenoAlg.
 *
 * Implements:
 *   - delayed ACK algorithm (RFC 1122)
 *   - Jacobson's and Karn's algorithms for adaptive retransmission
 *   - Nagle's algorithm (RFC 896) to prevent silly window syndrome
 *   - Increased Initial Window (RFC 3390)
 *   - PERSIST timer
 *
 * To be done:
 *   - KEEP-ALIVE timer
 *
 * Note: currently the timers and time calculations are done in double
 * and NOT in Unix (200ms or 500ms) ticks. It's possible to write another
 * TcpAlgorithm which uses ticks (or rather, factor out timer handling to
 * separate methods, and redefine only those).
 *
 * Congestion window is set to SMSS when the connection is established,
 * and not touched after that. Subclasses may redefine any of the virtual
 * functions here to add their congestion control code.
 */
class INET_API TcpAlgorithmBase : public TcpAlgorithm
{
  protected:
    TcpAlgorithmBaseStateVariables *& state; // alias to TcpAlgorithm's 'state'

    cMessage *rexmitTimer;
    cMessage *persistTimer;
    cMessage *delayedAckTimer;
    cMessage *keepAliveTimer;
    cMessage *corkTimer; // sends a partial that TCP_CORK or MSG_MORE holds, after one RTO
    cMessage *tlpTimer; // probe timeout of the Tail Loss Probe (RFC 8985 section 7.2)

  protected:
    /** @name Process REXMIT, PERSIST, DELAYED-ACK and KEEP-ALIVE timers */
    //@{
    virtual void processRexmitTimer(TcpEventCode& event);
    virtual void processPersistTimer(TcpEventCode& event);
    virtual void processDelayedAckTimer(TcpEventCode& event);
    virtual void processKeepAliveTimer(TcpEventCode& event);
    /** Probe timeout of the Tail Loss Probe (RFC 8985 section 7.3): send a probe. */
    virtual void processPtoTimer(TcpEventCode& event);
    //@}

    /** RFC 8985 section 7.2, Linux tcp_schedule_loss_probe(): arm the probe timeout if the connection can probe. */
    virtual void schedulePto();

    /**
     * RFC 8985 section 7.2: a segment is SACKed (RACK.segs_sacked is not zero), as Linux sacked_out
     * counts: a segment that is SACKed only in part does not count. Then no probe timeout runs.
     */
    virtual bool hasSackedSegment() const;

    /** The congestion response to a loss that a tail loss probe repaired (RFC 8985 section 7.4.2). */
    virtual void tlpLossResponse() {}

    /**
     * Start REXMIT timer and initialize retransmission variables
     */
    virtual void startRexmitTimer();

    /**
     * Re-establish the TCP RTO invariant (Linux tcp_rearm_rto): if any
     * unacknowledged data is outstanding but no retransmission timer is
     * running, arm it. Call after ACK processing has finished sending, to
     * cover data transmitted by RFC 6675 recovery (stepC), which does not
     * arm the timer.
     */
    void ensureRexmitTimerArmed();

    /**
     * Update state vars with new measured RTT value. Passing two simtime_t's
     * will allow rttMeasurementComplete() to do calculations in double or
     * in 200ms/500ms ticks, as needed)
     */
    virtual void rttMeasurementComplete(simtime_t tSent, simtime_t tAcked) override;

    /**
     * Updates srtt, rttvar and the RTO with an RTT sample (RFC 6298), and records them.
     */
    virtual void updateRttEstimate(simtime_t newRTT);

    /**
     * Converting uint32_t echoedTS to simtime_t and calling updateRttEstimate()
     * to update state vars with new measured RTT value.
     */
    virtual void rttMeasurementCompleteUsingTS(uint32_t echoedTS) override;

    /**
     * Called after we received a duplicate ACK (that is: ackNo == snd_una,
     * no data in segment, and also, we have unacked data). The dupack counter
     * got already updated when calling this method (i.e. dupacks == 1 on the
     * first duplicate ACK.)
     */
    virtual void receivedDuplicateAck();

    /** Utility function */
    cMessage *cancelTimer(cMessage *msg) { return conn->cancelEvent(msg); }

  public:
    /**
     * Send data, observing Nagle's algorithm and congestion window. Public,
     * because the recovery strategies of the classic flavours send through it.
     */
    virtual bool sendData(bool sendCommandInvoked);

    /**
     * Ctor.
     */
    TcpAlgorithmBase();

    /**
     * Virtual dtor.
     */
    virtual ~TcpAlgorithmBase();

    /**
     * Create timers, etc.
     */
    virtual void initializeAlgorithm() override;

    virtual void synAckRetransmitted() override;

    virtual void established(bool active) override;

    /** The initial window (initialWindow, initialCwnd), in bytes; the restart window is at most this too (RFC 5681 section 4.1) */
    virtual uint32_t getInitialWindow() const;

    /** Starts the idle time of keepalive at the end of the handshake, when keepalive is on. */
    virtual void startKeepAlive();

    /** RMSS of RFC 9293: the MSS that this side announced, or the default when it announced none. */
    virtual uint32_t getReceiveMss() const;

    /** Whether the increased initial window stays after the SYN and SYN-ACK retransmissions so far. */
    virtual bool isInitialWindowKept() const;

    virtual void connectionClosed() override;

    virtual void setKeepAlive(bool enabled) override;

    virtual void scheduleCorkTimer() override;
    virtual void cancelCorkTimer() override;

    /**
     * Process REXMIT, PERSIST, DELAYED-ACK and KEEP-ALIVE timers.
     */
    virtual void processTimer(cMessage *timer, TcpEventCode& event) override;

    virtual void sendCommandInvoked() override;

    virtual void receivedOutOfOrderSegment() override;

    /** @name The delayed ACK of Linux (adaptiveDelayedAcks) */
    //@{
    /** Raises the quickack budget to enough ACKs for half the window, at most maxQuickacks (tcp_incr_quickack()). */
    virtual void incrQuickack(uint32_t maxQuickacks);
    /** Raises the quickack budget, leaves the pingpong mode and resets the ATO (tcp_enter_quickack_mode()). */
    virtual void enterQuickackMode(uint32_t maxQuickacks);
    /** Whether the next ACK goes at once (tcp_in_quickack_mode()). */
    virtual bool inQuickackMode() const;
    /** Updates the ATO from the gap since the last arrival (tcp_event_data_recv()). */
    virtual void dataArrivedAtoUpdate();
    /** Arms the delayed ACK timer with the ATO, limited by the SRTT and 200 ms (tcp_send_delayed_ack()). */
    virtual void scheduleDelayedAck();
    //@}

    virtual void receiveSeqChanged() override;

    virtual void receivedAckForAlreadyAckedData(const TcpHeader *tcpHeader, uint32_t payloadLength) override;

    /**
     * An ACK that acknowledges no new data but opens the send window ends the persist
     * state and sends the waiting data. receivedAckForAlreadyAckedData() calls it, and
     * such an ACK is no duplicate ACK. Returns whether it was a window update.
     */
    virtual bool processWindowUpdate();

    /** When the window closes while the persist timer times the override of the SWS avoidance, starts it again for the first probe. */
    virtual void restartOverrideTimerAsProbe();

    /** Whether data waits to be sent: the send queue has data from snd_una on. */
    virtual bool isDataWaiting() const;

    /** Starts the persist timer, whose first probe comes after one RTO (RFC 9293 SHLD-29). */
    virtual void startPersistTimer();

    /** The duplicate-ACK test: ackNo == snd_una, no data, and unacked data. */
    virtual bool isDuplicateAck(const TcpHeader *tcpHeader, uint32_t payloadLength);

    /** Maintains state->dupacks and dispatches receivedDuplicateAck(). */
    virtual void countDuplicateAck(const TcpHeader *tcpHeader, uint32_t payloadLength);

    virtual void receivedAckForUnackedData(uint32_t firstSeqAcked) override;

    virtual void processTlpAck(const TcpHeader *tcpHeader, uint32_t payloadLength) override;

    virtual void receivedAckForUnsentData(uint32_t seq) override;

    virtual void ackSent() override;

    virtual void dataReadByApp(bool receiveQueueEmpty) override;

    virtual void dataSent(uint32_t fromseq) override;

    virtual void segmentRetransmitted(uint32_t fromseq, uint32_t toseq) override;

    virtual void cancelRttMeasurement(uint32_t fromseq, uint32_t toseq) override;

    virtual void rearmRexmitTimerOnRetransmission(uint32_t fromseq, uint32_t toseq) override;

    virtual void restartRexmitTimer() override;

    virtual bool shouldMarkAck() override;

    virtual void processEcnInEstablished() override;
    virtual uint32_t getBytesInFlight() const override;
    virtual simtime_t getSrtt() const override { return state->srtt; }
    virtual uint32_t calculateSsthresh(uint32_t bytesInFlight) override;

    virtual uint32_t calculateSsthreshForFastRecovery() override;
};


// Deprecated: TcpBaseAlg was renamed to TcpAlgorithmBase after INET 4.7, because the old name said
// what the class inherits rather than what it is -- it is the base of every TCP algorithm.
// The alias keeps code outside this repository compiling for one release; it goes
// away in the release after that.
using TcpBaseAlg = TcpAlgorithmBase;

} // namespace tcp
} // namespace inet

#endif

