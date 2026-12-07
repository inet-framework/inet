// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.examples.janus;

import inet.node.janus.JanusNode;
import inet.physicallayer.wireless.acoustic.AcousticRadioMedium;
import inet.visualizer.contract.IIntegratedVisualizer;

network JanusNetwork
{
    parameters:
        int numNodes = default(2);
        @display("bgb=680,420");
    submodules:
        radioMedium: AcousticRadioMedium {
            @display("p=80,60");
        }
        visualizer: <default(firstAvailableOrEmpty("IntegratedCanvasVisualizer"))> like IIntegratedVisualizer if typename != "" {
            @display("p=200,60");
        }
        node[numNodes]: JanusNode;
}
