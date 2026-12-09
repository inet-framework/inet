// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.vdes;

import inet.applications.ais.AisReporting;
import inet.applications.ais.AisVesselTracker;
import inet.applications.contract.IApp;
import inet.common.lifecycle.NodeStatus;
import inet.linklayer.ais.AisMac;
import inet.linklayer.vdes.VdesTransmissionCoordinator;
import inet.linklayer.vdes.asm.AsmMac;
import inet.linklayer.vdes.sat.VdeSatMac;
import inet.linklayer.vdes.ter.VdeTerMac;
import inet.mobility.contract.IMobility;
import inet.physicallayer.wireless.ais.AisRadioPort;
import inet.physicallayer.wireless.vdes.AsmRadioPort;
import inet.physicallayer.wireless.vdes.VdeSatRadioPort;
import inet.physicallayer.wireless.vdes.VdeTerRadioPort;

module VdesVessel
{
    parameters:
        int mmsi;
        int utcEpochSeconds = default(enableSat ? 946684800 : 0);
        bool vdesEquipment = true;
        bool hasAisApp = default(false);
        bool hasAsmApp = default(false);
        bool enableTer = default(false);
        bool enableSat = default(false);
        bool enableSatSharing = default(false);
        bool hasTerApp = default(false);
        bool hasSatApp = default(false);
        bool enableTracker = default(false);
        string aisProfile @enum("scripted","classA","shore") = default("classA");
        string aisReceptionModel @enum("threshold","gmsk") = default("threshold");
        string radioMediumModule = default("^.^.^.radioMedium");
        string geographicCoordinateSystemModule = default("^.^.geographicCoordinateSystem");
        @networkNode;
        @display("i=misc/containership");
    submodules:
        status: NodeStatus;
        mobility: <default("StationaryMobility")> like IMobility;
        coordinator: VdesTransmissionCoordinator {
            asmMacModule = default("^.asmMac");
            terMacModule = parent.enableTer ? "^.terMac" : "";
            satMacModule = parent.enableSat ? "^.satMac" : "";
            historyRetention = default(parent.enableSat ? 2400ms : 134ms);
        }
        reporting: AisReporting {
            mobilityModule = "^.mobility";
            geographicCoordinateSystemModule = parent.geographicCoordinateSystemModule;
            mmsi = parent.mmsi;
            utcEpoch = parent.utcEpochSeconds * 1s;
        }
        tracker: AisVesselTracker if enableTracker;
        aisApp: <default("")> like IApp if hasAisApp;
        asmApp: <default("")> like IApp if hasAsmApp;
        terApp: <default("")> like IApp if enableTer && hasTerApp;
        satApp: <default("")> like IApp if enableSat && hasSatApp;
        aisMac: AisMac {
            profile = parent.aisProfile;
            utcEpoch = parent.utcEpochSeconds * 1s;
            transmissionCoordinatorModule = default("^.coordinator");
        }
        asmMac: AsmMac {
            sourceId = parent.mmsi;
            shore = parent.aisProfile == "shore";
            utcEpochSeconds = parent.utcEpochSeconds;
            radioPortModule = "^.asmRadio";
            reportingModule = "^.reporting";
            transmissionCoordinatorModule = "^.coordinator";
        }
        terMac: VdeTerMac if enableTer {
            role = parent.aisProfile == "shore" ? "shore" : "ship";
            stationId = parent.mmsi;
            utcEpochSeconds = parent.utcEpochSeconds;
            reportingModule = "^.reporting";
            transmissionCoordinatorModule = "^.coordinator";
            radioPortModule = "^.terRadio";
            monitorForSatelliteSharing = parent.enableSatSharing;
        }
        radio: AisRadioPort {
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = parent.radioMediumModule;
            receptionModel = parent.aisReceptionModel;
            receiverRadioType = "VdesCoSiteRadio";
            receiver[*].transmissionCoordinatorModule = "^.^.coordinator";
            receiver[*].vdesService = 0;
        }
        satMac: VdeSatMac if enableSat {
            utcEpochSeconds = parent.utcEpochSeconds;
            stationId = parent.mmsi;
            radioPortModule = "^.satRadio";
            transmissionCoordinatorModule = "^.coordinator";
            enableSharing = parent.enableSatSharing;
        }
        satRadio: VdeSatRadioPort if enableSat {
            satellite = false;
            enableSharing = parent.enableSatSharing;
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = parent.radioMediumModule;
            receiverRadioType = "VdesCoSiteRadio";
            receiver.transmissionCoordinatorModule = "^.^.coordinator";
            receiver.vdesService = 3;
            sharedReceiver.transmissionCoordinatorModule = "^.^.coordinator";
            sharedReceiver.vdesService = 3;
        }
        asmRadio: AsmRadioPort {
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = parent.radioMediumModule;
            receiverRadioType = "VdesCoSiteRadio";
            receiver[*].transmissionCoordinatorModule = "^.^.coordinator";
            receiver[*].vdesService = 1;
        }
        terRadio: VdeTerRadioPort if enableTer {
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = parent.radioMediumModule;
            transmissionCoordinatorModule = "^.^.coordinator";
        }
    connections allowunconnected:
        aisApp.socketOut --> aisMac.appIn if hasAisApp;
        aisMac.appOut --> aisApp.socketIn if hasAisApp;
        asmApp.socketOut --> asmMac.appIn if hasAsmApp;
        asmMac.appOut --> asmApp.socketIn if hasAsmApp;
        terApp.socketOut --> terMac.appIn if enableTer && hasTerApp;
        terMac.appOut --> terApp.socketIn if enableTer && hasTerApp;
        satApp.socketOut --> satMac.appIn if enableSat && hasSatApp;
        satMac.appOut --> satApp.socketIn if enableSat && hasSatApp;
        aisMac.radioOut --> radio.transmitIn;
        aisMac.reportOut --> reporting.receiveIn;
        asmMac.transmitOut --> asmRadio.transmitIn;
        terMac.radioOut --> terRadio.transmitIn if enableTer;
        satMac.radioOut --> satRadio.transmitIn if enableSat;
        satRadio.receiveOut --> satMac.radioIn if enableSat;
        satRadio.sharedReceiveOut --> satMac.sharedRadioIn if enableSat && enableSatSharing;
        terRadio.receiveOut[2] --> terMac.radioIn++ if enableTer;
        terRadio.receiveOut[3] --> terMac.radioIn++ if enableTer;
        for i=0..1 {
            radio.receiveOut[i] --> aisMac.receiveIn[i];
            asmRadio.receiveOut[i] --> asmMac.receiveIn[i];
            terRadio.receiveOut[i] --> terMac.radioIn++ if enableTer;
        }
}
