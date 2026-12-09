// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.vdes.ter;

import inet.common.SimpleModule;

simple VdeTerMac extends SimpleModule
{
    parameters:
        string role @enum("fixture", "ship", "shore") = default("fixture");
        int utcEpochSeconds = default(0);
        int stationId = default(0);
        string reportingModule = default("");
        string transmissionCoordinatorModule = default("");
        string radioPortModule = default("");
        double maximumArrivalMargin @unit(s) = default(1ms);
        bool protectBbsc = default(true);
        string bulletinLeg @enum("lower", "upper") = default("lower");
        int bulletinIntervalFrames = default(25);
        int bulletinFrameOffset = default(-1);
        int bulletinFirstPosition = default(2);
        int firstAscPosition = default(3);
        int lastAscPosition = default(14);
        int controllerId = default(1);
        int bulletinVersion = default(1);
        int bulletinStartSeconds = default(-1);
        int bulletinLifetimeMinutes = default(5);
        int bulletinRacInterval = default(0);
        int bulletinShortDataLimit = default(8);
        bool bulletinMobileTransmit = default(true);
        bool duplex = default(false);
        bool sharingSimplex = default(false);
        bool monitorForSatelliteSharing = default(false);
        bool adaptiveMode = default(false);
        int bulletinUpperRacInterval = default(0);
        int bulletinUpperShortDataLimit = default(8);
        bool bulletinUpperMobileTransmit = default(true);
        int bulletinWest = default(-108000);
        int bulletinEast = default(108000);
        int bulletinSouth = default(-54000);
        int bulletinNorth = default(54000);
        int bulletinPriority = default(0);
        int allocationDelay = default(1);
        int uplinkLanes = default(5);
        int firstAllocationLane = default(1);
        bool reuseFreeDataForRac = default(true);
        double transmitPower @unit(W) @mutable = default(12.5W);
        @signal[relayOutcome](type=long);
        @class(vdes::ter::VdeTerMac);
    gates:
        input appIn;
        output appOut;
        input scriptedIn;
        input radioIn[];
        output radioOut;
        output decodedOut;
}
