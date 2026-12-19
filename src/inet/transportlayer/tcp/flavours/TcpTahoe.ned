//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// Tahoe: slow start, congestion avoidance and fast retransmit, without fast
// recovery. Known defect: it negotiates ECN but ignores ECE, so it makes no cut and sends no CWR (RFC 3168 section 6.1.2); with the default tcpEcnMode "passive" of ~Tcp, a peer that requests ECN gets this behavior.
//
simple TcpTahoe extends TcpAlgorithm
{
    parameters:
        @class(TcpTahoe);
}
