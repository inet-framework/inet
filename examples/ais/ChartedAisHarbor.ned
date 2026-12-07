// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.examples.ais;

import inet.visualizer.canvas.integrated.IntegratedCanvasVisualizer;

network ChartedAisHarbor extends AisHarbor
{
    parameters:
        @figure[mapCredit](type=label; text="Chart © OpenSeaMap (CC BY-SA 2.0) · Map data © OpenStreetMap contributors (ODbL, openstreetmap.org/copyright)"; pos=8,8; anchor=nw; halo=true; zIndex=1);
    submodules:
        visualizer: IntegratedCanvasVisualizer {
            parameters:
                sceneVisualizer.typename = "";
                @display("p=2050,300");
        }
}
