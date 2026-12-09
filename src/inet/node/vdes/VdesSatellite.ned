// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.vdes;

import inet.applications.contract.IApp;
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
        bool enableSharing = default(false);
        bool hasSatApp = default(false);
        @networkNode;
        @vdesSatellite;
        @display("i=device/satellite");
    gates:
        input satIn;
        output satOut;
    submodules:
        status: NodeStatus;
        mobility: <default("StationaryMobility")> like IMobility;
        satApp: <default("")> like IApp if hasSatApp;
        satMac: VdeSatMac {
            satellite = true;
            enableBulletin = parent.enableBulletin;
            enableSharing = parent.enableSharing;
            utcEpochSeconds = parent.utcEpochSeconds;
            radioPortModule = "^.satRadio";
        }
        satRadio: VdeSatRadioPort {
            satellite = true;
            enableSharing = parent.enableSharing;
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = parent.radioMediumModule;
        }
    connections allowunconnected:
        satApp.socketOut --> satMac.appIn if hasSatApp;
        satMac.appOut --> satApp.socketIn if hasSatApp;
        satIn --> satMac.scriptedIn;
        satMac.radioOut --> satRadio.transmitIn;
        satRadio.receiveOut --> satMac.radioIn;
        satRadio.sharedReceiveOut --> satMac.sharedRadioIn if enableSharing;
        satMac.rawOut --> satOut;
}
