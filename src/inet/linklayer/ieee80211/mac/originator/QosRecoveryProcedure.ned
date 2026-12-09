//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.linklayer.ieee80211.mac.originator;

import inet.common.SimpleModule;

//
// Implements frame retransmission and recovery procedures for QoS frames in IEEE
// 802.11 networks. Manages retry counters for failed transmissions, adjusts
// contention window size, and enforces the EDCA frame retry limit per receiver,
// TID, and sequence control value.
//
// @see IRtsPolicy, Dcaf, Edcaf
//
simple QosRecoveryProcedure extends SimpleModule
{
    parameters:
        @class(QosRecoveryProcedure);
        string cwCalculatorModule;
        string rtsPolicyModule;

        int shortRetryLimit = default(7);
        int longRetryLimit = default(4); // Retained for configuration compatibility.
        @display("i=block/cogwheel");
        @signal[retryLimitReached](type=inet::Packet);
        @statistic[retryLimitReached](title="retry limit reached"; record=count);
}

