//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp.flavours;

//
// Reno (RFC 5681), with the SACK recovery of RFC 6675 when SACK is on. Without SACK, after a retransmission timeout it starts no fast retransmit until the cumulative ACK covers more than recover, the highest sequence number sent at the timeout (RFC 6582 section 3.2 step 4 and section 4, without its heuristics), as Linux for every congestion control (its Loss state); a choice of INET: RFC 5681 does not specify how to treat the duplicate ACKs that a go-back after a timeout causes (section 3.1), and a fast retransmit still sets no recover.
//
simple TcpReno extends TcpAlgorithm
{
    parameters:
        @class(TcpReno);
}
