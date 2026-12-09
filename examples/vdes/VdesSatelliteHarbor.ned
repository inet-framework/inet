// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.examples.vdes;

import inet.common.geometry.common.Wgs84EcefGeographicCoordinateSystem;
import inet.common.scenario.ScenarioManager;
import inet.node.vdes.VdesBaseStation;
import inet.node.vdes.VdesSatellite;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdesSatelliteRadioMedium;

network VdesSatelliteHarbor
{
    parameters:
        int fleetSize = default(3);
        bool hasShore = default(false);
        int utcEpochSeconds = default(946684800);
    submodules:
        geographicCoordinateSystem: Wgs84EcefGeographicCoordinateSystem;
        scenarioManager: ScenarioManager;
        radioMedium: VdesSatelliteRadioMedium;
        satellite: VdesSatellite {
            utcEpochSeconds = parent.utcEpochSeconds;
            mobility.typename = default("VdesSatelliteTrajectory");
            mobility.trajectory = default(xml("<trajectory><sample time='0' x='6978137' y='0' z='0'/><sample time='240' x='6978137' y='20000' z='0'/></trajectory>"));
        }
        shore: VdesBaseStation if hasShore {
            mmsi = 244000001;
            utcEpochSeconds = parent.utcEpochSeconds;
            enableTer = true;
            mobility.initialX = 6378137m;
            mobility.initialY = 500m;
        }
        ship[fleetSize]: VdesVessel {
            mmsi = 244001001 + index;
            utcEpochSeconds = parent.utcEpochSeconds;
            enableSat = true;
            mobility.initialX = 6378137m;
            mobility.initialY = index * 120m;
        }
    connections allowunconnected:
}
