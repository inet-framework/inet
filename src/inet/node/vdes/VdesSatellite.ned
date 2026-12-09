// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.vdes;

import inet.common.lifecycle.NodeStatus;
import inet.mobility.contract.IMobility;
import inet.physicallayer.wireless.vdes.VdeSatRadioPort;

module VdesSatellite
{
    parameters:
        string radioMediumModule = default("^.^.^.radioMedium");
        @networkNode;
        @vdesSatellite;
        @display("i=device/satellite");
    gates:
        input satIn;
        output satOut;
    submodules:
        status: NodeStatus;
        mobility: <default("StationaryMobility")> like IMobility;
        satRadio: VdeSatRadioPort {
            satellite = true;
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = parent.radioMediumModule;
        }
    connections allowunconnected:
        satIn --> satRadio.transmitIn;
        satRadio.receiveOut --> satOut;
}
