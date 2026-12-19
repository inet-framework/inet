//
// Copyright (C) 2004 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TCPTAHOE_H
#define __INET_TCPTAHOE_H

#include "inet/transportlayer/tcp/flavours/TcpAlgorithmBase.h"
#include "inet/transportlayer/tcp/flavours/TcpClassicAlgorithmBaseState_m.h"

namespace inet {
namespace tcp {

/**
 * State variables for TcpTahoe.
 */
typedef TcpClassicAlgorithmBaseStateVariables TcpTahoeStateVariables;

/**
 * Implements Tahoe.
 */
class INET_API TcpTahoe : public TcpAlgorithmBase
{
  protected:
    TcpTahoeStateVariables *& state; // alias to TCLAlgorithm's 'state'

  protected:
    /** Create and return a TcpTahoeStateVariables object. */
    virtual TcpStateVariables *createStateVariables() override
    {
        return new TcpTahoeStateVariables();
    }

    virtual void initializeAlgorithm() override;

    /** Sets ssthresh from the FlightSize (RFC 5681 equation (4)) and restarts slow start from the first unacknowledged segment */
    virtual void resetToSlowStart(uint32_t flightSize);

    /** Records the initial ssthresh, and starts recover of RFC 6582 below the first data octet */
    virtual void established(bool active) override;

    /** Redefine what should happen on retransmission */
    virtual void processRexmitTimer(TcpEventCode& event) override;

  public:
    /** Ctor */
    TcpTahoe();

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

