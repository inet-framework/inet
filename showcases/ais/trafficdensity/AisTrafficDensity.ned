// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.showcases.ais.trafficdensity;

import inet.applications.ais.measurement.AisMeasurementObserver;
import inet.common.geometry.common.IGeographicCoordinateSystem;
import inet.mobility.contract.IMobility;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;
import inet.visualizer.canvas.scene.SceneCanvasVisualizer;

module TrafficVessel extends AisVessel
{
    parameters:
        bool independentAntenna = default(false);
        string horizontalTrajectory = default("");
        @display("i=-;b=12,6,rect,#327da8,#174865");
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
        geographicCoordinateSystem: <default("Wgs84AnchoredGeographicCoordinateSystem")> like IGeographicCoordinateSystem {
            @display("p=60,35");
        }
        radioMedium: AisRadioMedium {
            @display("p=180,35");
        }
        shore: TrafficShore {
            parameters:
                mmsi = 1234500;
                @display("i=maritime/coaststation");
        }
        ship[fleetSize]: TrafficVessel {
            parameters:
                mmsi = 244001001 + index;
        }
        measurement: AisMeasurementObserver if detailed {
            @display("p=300,35");
        }
}

network AisTrafficDensityView extends AisTrafficDensity
{
    parameters:
        @display("bgb=1000,680,#d9eaf4");
    submodules:
        sceneVisualizer: SceneCanvasVisualizer {
            parameters:
                viewScale = default("0.7 0.7");
                viewTranslation = "55 100";
                @display("p=800,35");
        }
}
