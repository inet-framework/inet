//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// TCP without congestion control: the congestion window stays very large.
// For tests and teaching. It makes no cut and sends no CWR at an ECN-Echo (RFC 3168 section 6.1.2), so it declines ECN, as the host that requests it and as the host that answers, whatever tcpEcnMode of ~Tcp says, with a warning in the log when tcpEcnMode requests ECN ("rfc3168", "accecn"): an ECN-setup SYN or SYN-ACK promises that reaction (section 6.1.1).
//
simple TcpNoCongestionControl extends TcpAlgorithm
{
    parameters:
        @class(TcpNoCongestionControl);
}
