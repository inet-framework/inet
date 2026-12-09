//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.linklayer.ieee80211.mac.originator;

import inet.common.SimpleModule;
import inet.linklayer.ieee80211.mac.contract.IRtsPolicy;

//
// Implements the default RTS policy for QoS stations.
//
simple QosRtsPolicy extends SimpleModule like IRtsPolicy
{
    parameters:
        @class(QosRtsPolicy);
        string rateSelectionModule;
        double ctsTimeout @unit(s) = default(-1s);
        int rtsThreshold @unit(B) = default(2346B);
        // Experimental override for the legacy Basic Block Ack model. IEEE Std 802.11-2012, 9.21.3 requires a response and
        // a Duration value that sets the appropriate NAVs for the first frame of an unprotected block. Normative Annex G.3
        // places RTS/CTS or CTS-to-self before individually addressed QoS DATA using Block Ack in the legacy TXOP sequence.
        // Use false only to study deliberately nonconformant openings. It applies the ordinary RTS size threshold and can
        // send Basic Block Ack DATA without prior protection or a response to the opening DATA.
        bool requireRtsCtsForBasicBlockAckOpening = default(true);
        @display("i=block/control");
}

