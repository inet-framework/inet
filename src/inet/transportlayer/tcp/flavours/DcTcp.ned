//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// DCTCP (RFC 8257): the window follows the share of the ECN-marked bytes. An observation window ends at the first ACK above DCTCP.WindowEnd (section 3.3, step 4), where Linux ends it at an ACK equal to it (tcp_dctcp.c). Its ECN-setup SYN, and the SYN-ACK and each RST of an ECN connection, carry ECT (section 3.6, SHOULD), against the MUST NOTs of RFC 3168 (see ecnMarkAll of ~Tcp).
//
simple DcTcp extends TcpAlgorithm
{
    parameters:
        @class(DcTcp);
        double g = default(0.0625); // the estimation gain g of the fraction of marked bytes, alpha (RFC 8257 section 4.2)
}
