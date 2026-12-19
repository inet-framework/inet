//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// DCTCP (RFC 8257): the window follows the share of the ECN-marked bytes. An observation window ends at the first ACK above DCTCP.WindowEnd (section 3.3, step 4), where Linux ends it at an ACK equal to it (tcp_dctcp.c). Its ECN-setup SYN, and the SYN-ACK and each RST of an ECN connection, carry ECT (section 3.6, SHOULD), against the MUST NOTs of RFC 3168 (see ecnMarkAll of ~Tcp). Known defects: a pending CWR is dropped at each window end (RFC 3168), and the ssthresh after a cut is max(3/4 cwnd, 2 MSS), where Linux takes the cut value.
//
simple DcTcp extends TcpAlgorithm
{
    parameters:
        @class(DcTcp);
        double g = default(0.0625); // the estimation gain g of the fraction of marked bytes, alpha (RFC 8257 section 4.2); more than 0 and at most 1, else the run stops with an error, a choice of INET: RFC 8257 calls g "a real number between 0 and 1", leaves its selection to the implementation (section 3.3) and calls the values 0 and 1 problematic (section 4.2); Linux takes g = 1/2^dctcp_shift_g with a shift of 0 to 10 (tcp_dctcp.c:60-64), so its gains run from 1/1024 to 1
}
