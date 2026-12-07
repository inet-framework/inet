// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.ais;

import inet.common.SimpleModule;

simple AisReporting extends SimpleModule
{
    parameters:
        string mobilityModule;
        string geographicCoordinateSystemModule;
        int mmsi;
        string vesselName @mutable = default("");
        string callSign @mutable = default("");
        string destination @mutable = default("");
        int shipType @mutable = default(0);
        int navigationStatus @mutable = default(15);
        int rateOfTurn @mutable = default(-128); // Encoded Annex 7 rate of turn, -128 means unavailable.
        int dimensions @mutable = default(0); // Packed Annex 7 reference point, Figure 38.
        int positionFixingDevice @mutable = default(0);
        int manufacturerId = default(0); // Packed 42-bit manufacturer identifier from Annex 7 Table 78.
        double utcEpoch @unit(s) = default(0s); // Unix time at simulation time zero.
        @class(ais::AisReporting);
        @display("i=block/source");
        @signal[reportReceived](type=inet::Packet);
        @signal[staticDataChanged](type=long);
        @statistic[reportsReceived](source=reportReceived; record=count);
    gates:
        input receiveIn;
}
