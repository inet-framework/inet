//
// Copyright (C) 2013 Maria Fernandez, Carlos Calafate, Juan-Carlos Cano and Pietro Manzoni
// Copyright (C) 2022 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

import inet.common.INETDefs;
import inet.transportlayer.tcp.flavours.TcpAlgorithmBaseState;

namespace inet::tcp;

///
/// State variables for TcpWestwood.
///
struct TcpWestwoodStateVariables extends TcpAlgorithmBaseStateVariables
{
    @descriptor(readonly);

    uint32_t ssthresh = 65535; ///< slow start threshold
    bool fastRecovery = false; ///< in the fast recovery that a fast retransmit started: each further duplicate ACK inflates cwnd (RFC 5681 section 3.2 step 4), and a partial ACK retransmits the first unacknowledged segment (RFC 6582 section 3.2 step 3); the ACK of all data up to recover (step 3) and a timeout (step 4) end it

    simtime_t w_RTTmin = SIMTIME_MAX; // min RTT
    double w_a = 1.0; // threshold reduction factor for ssthresh calculation

    simtime_t w_lastAckTime = SIMTIME_ZERO; // last received ack time

    double w_bwe = 0.0;
    double w_sample_bwe = 0.0;
};

cplusplus(TcpWestwoodStateVariables) {{
  public:
    virtual std::string str() const override;
    virtual std::string detailedInfo() const override;
}}

