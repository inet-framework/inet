//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// TCP without congestion control: the congestion window stays very large.
// For tests and teaching. Known defect: it negotiates ECN but ignores ECE, so it makes no cut and sends no CWR (RFC 3168 section 6.1.2); with the default tcpEcnMode "passive" of ~Tcp, a peer that requests ECN gets this behavior.
//
simple TcpNoCongestionControl extends TcpAlgorithm
{
    parameters:
        @class(TcpNoCongestionControl);
}
