// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.showcases.wireless.maritimepropagation;

import inet.common.geometry.common.IGeographicCoordinateSystem;
import inet.mobility.static.StationaryMobility;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import inet.physicallayer.wireless.generic.GenericRadio;
import inet.queueing.sink.PassivePacketSink;
import inet.queueing.source.ActivePacketSource;

module MaritimeLinkRadio extends GenericRadio
{
    parameters:
        @statistic[desiredSignalPower](source=receptionMinSignalPower(receptionEnded); record=vector; unit=W);
}

network MaritimePropagation
{
    submodules:
        geographicCoordinateSystem: <default("Wgs84AnchoredGeographicCoordinateSystem")> like IGeographicCoordinateSystem;
        radioMedium: ScalarRadioMedium;
        transmitterMobility: StationaryMobility;
        receiverMobility: StationaryMobility;
        source: ActivePacketSource;
        transmitter: MaritimeLinkRadio;
        receiver: MaritimeLinkRadio;
        sink: PassivePacketSink;
    connections allowunconnected:
        source.out --> transmitter.upperLayerIn;
        receiver.upperLayerOut --> sink.in;
}
