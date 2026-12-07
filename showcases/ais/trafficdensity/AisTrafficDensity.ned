// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.showcases.ais.trafficdensity;

import inet.applications.ais.measurement.AisMeasurementObserver;
import inet.common.geometry.common.IGeographicCoordinateSystem;
import inet.mobility.contract.IMobility;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;

module TrafficVessel extends AisVessel
{
    parameters:
        bool independentAntenna = default(false);
        string horizontalTrajectory = default("");
    submodules:
        antennaMobility: <default("StationaryMobility")> like IMobility if independentAntenna;
}

module TrafficShore extends AisBaseStation
{
    parameters:
        bool independentAntenna = default(false);
    submodules:
        antennaMobility: <default("StationaryMobility")> like IMobility if independentAntenna;
}

network AisTrafficDensity
{
    parameters:
        int fleetSize;
        bool detailed = default(false);
    submodules:
        geographicCoordinateSystem: <default("Wgs84AnchoredGeographicCoordinateSystem")> like IGeographicCoordinateSystem;
        radioMedium: AisRadioMedium;
        shore: TrafficShore {
            parameters:
                mmsi = 1234500;
        }
        ship[fleetSize]: TrafficVessel {
            parameters:
                mmsi = 244001001 + index;
        }
        measurement: AisMeasurementObserver if detailed;
}
