//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.transportlayer.tcp;

//
// The ~Tcp module with the old values of the defaults that ~Tcp changed when it
// took the defaults of the RFCs: no SACK, no timestamps, no window scaling, no
// delayed ACK, an MSS of 536, one segment as the initial window, TcpReno, and
// the others below. Select it to keep these values in an older simulation:
//
//   **.tcp.typename = "LegacyTcp"
//
// A change of a default of a parameter of ~Tcp adds the old value here. A
// behavior that ~Tcp has by default and that no changed default selects, such
// as a repair of INET or a deliberate deviation from an RFC, ~LegacyTcp has
// too. So it is no copy of an older release of INET, such as 4.7, and the
// results of an older simulation can still differ. The TCP module tests select
// it, because their packet dumps were written for these values.
//
// @see ~Tcp, ~LinuxTcp
//
simple LegacyTcp extends Tcp
{
    parameters:
        @class(Tcp);
        sackSupport = default(false);
        timestampSupport = default(false);
        windowScalingSupport = default(false);
        delayedAcksEnabled = default(false);
        limitedTransmitEnabled = default(false);
        advertisedWindow = default(14 * this.mss);
        mss = default(536);
        initialWindow = default("rfc2001");
        tcpAlgorithmClass = default("TcpReno");
        // the congestion avoidance of TcpReno, TcpNewReno, DcTcp, TcpTahoe, TcpWestwood and TcpVegas grows cwnd at each ACK, as RFC 5681 says
        cwndLimitedCongestionAvoidance = default(false);
        // the count of the bytes in flight of Linux tcp_packets_in_flight(), which TcpReno, TcpNewReno, DcTcp and TcpCubic had before
        bytesInFlightRule = default("linux");
        conn*.algorithm.hystartEnabled = default(true);
        initialRto = default(3s);
        lossDetectionMode = default("dupthresh");
        // the minimum RTT of RACK is the minimum of all samples, as before the windowed filter
        rackMinRttWindow = default(-1s);
        prrEnabled = default(false);
        tlpEnabled = default(false);
        pushLastBufferedSegment = default(false);
        tcpEcnMode = default("off");
        pmtudEnabled = default(false);
}
