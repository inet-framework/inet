//
// Copyright (C) 2013 Maria Fernandez, Carlos Calafate, Juan-Carlos Cano and Pietro Manzoni
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_TCPWESTWOOD_H
#define __INET_TCPWESTWOOD_H

#include "inet/transportlayer/tcp/flavours/TcpAlgorithmBase.h"
#include "inet/transportlayer/tcp/flavours/TcpWestwoodState_m.h"

namespace inet {
namespace tcp {

class INET_API TcpWestwood : public TcpAlgorithmBase
{
  protected:
    TcpWestwoodStateVariables *& state; // alias to TCLAlgorithm's 'state'

    /** Create and return a TCPvegasStateVariables object. */
    virtual TcpStateVariables *createStateVariables() override
    {
        return new TcpWestwoodStateVariables();
    }

    /** Utility function to recalculate ssthresh */
    virtual void recalculateSlowStartThreshold();

    /** Redefine what should happen on retransmission */
    virtual void processRexmitTimer(TcpEventCode& event) override;

    /** Recalculate BWE */
    virtual void recalculateBWE(uint32_t cumul_ack);

    /** Records the initial ssthresh, and starts recover of RFC 6582 below the first data octet */
    virtual void established(bool active) override;

  public:
    /** Ctor */
    TcpWestwood();

    virtual void initializeAlgorithm() override;

    /** Redefine what should happen when data got acked, to add congestion window management */
    virtual void receivedAckForUnackedData(uint32_t firstSeqAcked) override;

    /** Redefine what should happen when dupAck was received, to add congestion window management */
    virtual void receivedDuplicateAck() override;

    /** No cut and no CWR at an ECN-Echo, so no ECN (RFC 3168 section 6.1.1) */
    virtual bool supportsEcn() const override { return false; }
};

} // namespace tcp
} // namespace inet

#endif

