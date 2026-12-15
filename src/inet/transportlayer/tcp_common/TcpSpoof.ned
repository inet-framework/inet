//
// Copyright (C) 2006 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.transportlayer.tcp_common;

import inet.common.SimpleModule;
import inet.transportlayer.contract.ITcp;

//
// Sends fabricated TCP packets. This is a base implementation,
// you'll probably have to customize it in C++ according to
// what you want to send and when you want to send it.
//
// Compatible with both IPv4 (~Ipv4) and IPv6 (~Ipv6).
//
simple TcpSpoof extends SimpleModule like ITcp
{
    parameters:
        @class(TcpSpoof);
        string srcAddress = default("");  // Local address; may be left empty (""); over IPv4, an address that the node does not have stops the run at the time t, when the IPv4 layer refuses the segment, because a host sends no datagram whose source address is not its own (RFC 1122 section 3.2.1.3: MUST)
        string destAddress; // Destination address: the name or the address of a node; an empty value stops the run at the start
        int srcPort; // Local port number
        int destPort; // Destination port number
        int seqNo; // Sequence number (-1 for TCP ISS)
        bool isSYN = default(true); // Whether to set the SYN bit on the packet
        double t @unit(s); // Simulation time to send at
        @display("i=block/square");
        @signal[packetSent](type=cPacket);
        @statistic[packetSent](title="packets sent"; source=packetSent; record=count,"sum(packetBytes)","vector(packetBytes)"; interpolationmode=none);

    gates:
        input appIn @labels(TcpCommand/down); // Not used!
        output appOut @labels(TcpCommand/up); // Not used!
        output ipOut @labels(TcpHeader,Ipv4ControlInfo/down,Ipv6ControlInfo/down);
        input ipIn @labels(TcpHeader,Ipv4ControlInfo/up,Ipv6ControlInfo/up); // Not used!
}

