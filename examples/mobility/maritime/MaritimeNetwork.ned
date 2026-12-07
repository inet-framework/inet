//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.examples.mobility.maritime;

import inet.common.geometry.common.Wgs84EcefGeographicCoordinateSystem;
import inet.node.base.NodeBase;
import inet.visualizer.canvas.integrated.IntegratedCanvasVisualizer;

// Displays vessel tracks and stationary infrastructure on an offline maritime chart.
network MaritimeNetwork
{
    parameters:
        int numVessels;
        @figure[mapCredit](type=label; text="Chart © OpenSeaMap (CC BY-SA 2.0) · Map data © OpenStreetMap contributors (ODbL, openstreetmap.org/copyright)"; pos=8,8; anchor=nw; halo=true; zIndex=1);
    submodules:
        coordinateSystem: Wgs84EcefGeographicCoordinateSystem {
            @display("p=1870,50");
        }
        visualizer: IntegratedCanvasVisualizer {
            @display("p=1870,130");
        }
        vessel[numVessels]: NodeBase;
        coastStation: NodeBase {
            @display("i=maritime/coaststation");
        }
        buoy: NodeBase {
            @display("i=maritime/buoy");
        }
}
