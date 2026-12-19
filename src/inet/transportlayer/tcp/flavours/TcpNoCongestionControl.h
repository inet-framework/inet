//
// Copyright (C) 2004 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TCPNOCONGESTIONCONTROL_H
#define __INET_TCPNOCONGESTIONCONTROL_H

#include "inet/transportlayer/tcp/flavours/TcpAlgorithmBase.h"

namespace inet {
namespace tcp {

/**
 * State variables for TcpNoCongestionControl.
 */
typedef TcpAlgorithmBaseStateVariables TcpNoCongestionControlStateVariables;

/**
 * TCP with no congestion control (i.e. congestion window kept very large).
 * Can be used to demonstrate effect of lack of congestion control.
 */
class INET_API TcpNoCongestionControl : public TcpAlgorithmBase
{
  protected:
    TcpNoCongestionControlStateVariables *& state; // alias to TcpAlgorithm's 'state'

    /** Create and return a TcpNoCongestionControlStateVariables object. */
    virtual TcpStateVariables *createStateVariables() override
    {
        return new TcpNoCongestionControlStateVariables();
    }

    /** Redefine what should happen on retransmission */
    virtual void processRexmitTimer(TcpEventCode& event) override;

  public:
    /** Ctor */
    TcpNoCongestionControl();

    /** Initialize state vars */
    virtual void initializeAlgorithm() override;

    /** Redefine what should happen when data got acked, to add congestion window management */
    virtual void receivedAckForUnackedData(uint32_t firstSeqAcked) override;

    virtual void established(bool active) override;

    virtual bool sendData(bool sendCommandInvoked) override;

    /** No cut and no CWR at an ECN-Echo, so no ECN (RFC 3168 section 6.1.1) */
    virtual bool supportsEcn() const override { return false; }
};

} // namespace tcp
} // namespace inet

#endif

