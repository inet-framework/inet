// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.showcases.ais.vesselmobility;

import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;
import inet.visualizer.canvas.mobility.MobilityCanvasVisualizer;
import inet.visualizer.canvas.scene.SceneCanvasVisualizer;

network AisVesselMobilityShowcase
{
    parameters:
        int fleetSize = default(1);
        @display("bgb=840,460,#3e7891");
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            parameters:
                sceneLatitude = 52deg;
                sceneLongitude = 4.5deg;
                @display("p=350,30");
        }
        radioMedium: AisRadioMedium {
            parameters:
                @display("p=100,30");
        }
        shore: AisBaseStation {
            parameters:
                mmsi = 1234500;
                @display("i=maritime/coaststation");
        }
        ship[fleetSize]: AisVessel {
            parameters:
                mmsi = 244001001 + index;
                @display("i=maritime/cargo");
        }
        sceneVisualizer: SceneCanvasVisualizer {
            parameters:
                viewScale = default("0.38 0.38");
                viewTranslation = default("40 75");
                @display("p=550,30");
        }
        mobilityVisualizer: MobilityCanvasVisualizer {
            parameters:
                @display("p=720,30");
        }
}
