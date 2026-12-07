// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.ais;

import inet.applications.ais.AisReporting;
import inet.applications.ais.AisVesselTracker;
import inet.common.lifecycle.NodeStatus;
import inet.linklayer.ais.AisMac;
import inet.mobility.static.StationaryMobility;
import inet.physicallayer.wireless.ais.AisRadioPort;

module AisBaseStation
{
    parameters:
        int mmsi;
        bool enableTracker = default(false);
        string radioMediumModule = default("^.^.^.radioMedium");
        string geographicCoordinateSystemModule = default("^.^.geographicCoordinateSystem");
        double utcEpoch @unit(s) = default(0s);
        @networkNode;
        @display("i=device/antennatower");
    submodules:
        status: NodeStatus;
        mobility: StationaryMobility;
        reporting: AisReporting {
            parameters:
                mobilityModule = "^.mobility";
                geographicCoordinateSystemModule = parent.geographicCoordinateSystemModule;
                mmsi = parent.mmsi;
                utcEpoch = parent.utcEpoch;
        }
        tracker: AisVesselTracker if enableTracker;
        mac: AisMac {
            parameters:
                profile = "shore";
                utcEpoch = parent.utcEpoch;
        }
        radio: AisRadioPort {
            parameters:
                mobilityModule = default("^.^.^.mobility");
                radioMediumModule = parent.radioMediumModule;
        }
    connections allowunconnected:
        mac.radioOut --> radio.transmitIn;
        mac.reportOut --> reporting.receiveIn;
        for i=0..1 {
            radio.receiveOut[i] --> mac.receiveIn[i];
        }
}
