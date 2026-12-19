//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// Westwood: the window after a loss follows an estimate of the bandwidth. At the third duplicate ACK and at a timeout, the threshold is BWE*RTTmin/a of the paper (Mascolo, Casetti, Gerla, Lee and Sanadidi, UCLA CSD TR #200017), with its factor a, at least two segments at a timeout; it can exceed equation (4) of RFC 5681, a MUST at both events (sections 3.1 and 3.2). Linux sets the threshold of Reno at a fast retransmit, and BWE*RTTmin with no factor at the end of the recovery and at a timeout. It makes no cut and sends no CWR at an ECN-Echo (RFC 3168 section 6.1.2), so it declines ECN, as the host that requests it and as the host that answers, whatever tcpEcnMode of ~Tcp says, with a warning in the log when tcpEcnMode requests ECN ("rfc3168", "accecn"): an ECN-setup SYN or SYN-ACK promises that reaction (section 6.1.1).
//
simple TcpWestwood extends TcpAlgorithm
{
    parameters:
        @class(TcpWestwood);
}
