//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.linklayer.ieee80211.mac.rateselection;

import inet.common.SimpleModule;
import inet.linklayer.ieee80211.mac.contract.IRateSelection;

//
// Implements the default rate selection algorithm. Rate selection decides what bit rate
// (or MCS) should be used for control frames, management frames and data frames.
//
simple RateSelection extends SimpleModule like IRateSelection
{
    parameters:
        @class(RateSelection);
        string rateControlModule;
        string mibModule = default("^.^.^.mib");

        double multicastFrameBitrate @unit(bps) = default(-1bps);

        double responseAckFrameBitrate @unit(bps) = default(-1bps);
        double responseCtsFrameBitrate @unit(bps) = default(-1bps);
        bool useFixedResponseModes = default(false); // For generic and deliberately non-compliant PHY models.

        // Bitrate of data frames. With -1bps (the default), a unicast data frame is sent at the
        // rate that the rate control module selects; without a rate control module it is sent
        // at the fastest mandatory rate of the mode set: in IEEE 802.11g that is 24 Mbps, not the
        // 54 Mbps maximum. With multicastFrameBitrate also at -1bps, a group-addressed
        // data frame is sent at the fastest mandatory rate; a set multicastFrameBitrate takes
        // precedence over dataFrameBitrate for it.
        double dataFrameBitrate @unit(bps) = default(-1bps);
        double dataFrameBandwidth @unit(Hz) = default(nan Hz); // Unspecified by default
        int dataFrameNumSpatialStreams = default(-1); // Unspecified by default

        // Per-receiver unicast data-frame rate. Keys are peer interface module paths (e.g.
        // "host1.wlan[0]"), resolved to MAC addresses at run time; values are bitrates (bps).
        // A unicast data frame whose receiver matches a key is transmitted at that rate;
        // unmatched receivers fall back to dataFrameBitrate / the rate-control module. The
        // bandwidth and spatial-stream count are taken from dataFrameBandwidth /
        // dataFrameNumSpatialStreams. Empty by default (capability inert).
        object dataFrameBitratePerReceiver = default({});

        // Bitrate of management frames. With -1bps (the default), the rate is selected by the same
        // rules as for a data frame with dataFrameBitrate = -1bps and no dataFrameBitratePerReceiver
        // entry; neither of these two parameters applies to management frames.
        double mgmtFrameBitrate @unit(bps) = default(-1bps);
        double controlFrameBitrate @unit(bps) = default(-1bps);
        @display("i=block/cogwheel");
}
