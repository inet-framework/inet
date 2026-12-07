// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.examples.ais;

import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;
import inet.visualizer.canvas.scene.SceneCanvasVisualizer;

network AisHarbor
{
    parameters:
        int fleetSize = default(3);
        @display("bgb=900,480,#3e7891");
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            parameters:
                sceneLatitude = 52deg;
                sceneLongitude = 4.5deg;
                @display("p=400,30");
        }
        radioMedium: AisRadioMedium {
            parameters:
                @display("p=150,30");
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
        // Keep the radio nodes' RNG group creation order.
        sceneVisualizer: SceneCanvasVisualizer {
            parameters:
                viewScale = default("0.25 0.25");
                viewTranslation = default("450 115");
                @display("p=680,30");
        }
}
