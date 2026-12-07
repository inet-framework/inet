// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.showcases.ais.vesselmobility;

import inet.visualizer.canvas.integrated.IntegratedCanvasVisualizer;

network ChartedAisVesselMobilityShowcase extends AisVesselMobilityShowcase
{
    parameters:
        @figure[mapCredit](type=label; text="Chart © OpenSeaMap (CC BY-SA 2.0) · Map data © OpenStreetMap contributors (ODbL, openstreetmap.org/copyright)"; pos=8,8; anchor=nw; halo=true; zIndex=1);
    submodules:
        visualizer: IntegratedCanvasVisualizer {
            parameters:
                sceneVisualizer.typename = "";
                mobilityVisualizer.typename = "";
                @display("p=2050,300");
        }
}
