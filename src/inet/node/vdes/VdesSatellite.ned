// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.vdes;

import inet.common.lifecycle.NodeStatus;
import inet.linklayer.vdes.sat.VdeSatMac;
import inet.mobility.contract.IMobility;
import inet.physicallayer.wireless.vdes.VdeSatRadioPort;

module VdesSatellite
{
    parameters:
        string radioMediumModule = default("^.^.^.radioMedium");
        int utcEpochSeconds = default(946684800);
        bool enableBulletin = default(true);
        @networkNode;
        @vdesSatellite;
        @display("i=device/satellite");
    gates:
        input satIn;
        output satOut;
    submodules:
        status: NodeStatus;
        mobility: <default("StationaryMobility")> like IMobility;
        satMac: VdeSatMac {
            satellite = true;
            enableBulletin = parent.enableBulletin;
            utcEpochSeconds = parent.utcEpochSeconds;
            radioPortModule = "^.satRadio";
        }
        satRadio: VdeSatRadioPort {
            satellite = true;
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = parent.radioMediumModule;
        }
    connections allowunconnected:
        satIn --> satMac.scriptedIn;
        satMac.radioOut --> satRadio.transmitIn;
        satRadio.receiveOut --> satMac.radioIn;
        satMac.rawOut --> satOut;
}
