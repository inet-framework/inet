//
// Copyright (C) 2013 Maria Fernandez, Carlos Calafate, Juan-Carlos Cano and Pietro Manzoni
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_TCPVEGAS_H
#define __INET_TCPVEGAS_H

#include "inet/transportlayer/tcp/flavours/TcpAlgorithmBase.h"
#include "inet/transportlayer/tcp/flavours/TcpVegasState_m.h"

namespace inet {
namespace tcp {

class INET_API TcpVegas : public TcpAlgorithmBase
{
  protected:
    TcpVegasStateVariables *& state; // alias to TcpAlgorithm's 'state'

    /** Create and return a TCPvegasStateVariables object. */
    virtual TcpStateVariables *createStateVariables() override
    {
        return new TcpVegasStateVariables();
    }

    /** Utility function to recalculate ssthresh */
    virtual void recalculateSlowStartThreshold();

    /** Redefine what should happen on retransmission */
    virtual void processRexmitTimer(TcpEventCode& event) override;

  public:
    /** Ctor */
    TcpVegas();

    /** Reads the thresholds of Vegas */
    virtual void initializeAlgorithm() override;

    /** Records the initial ssthresh */
    virtual void established(bool active) override;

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

