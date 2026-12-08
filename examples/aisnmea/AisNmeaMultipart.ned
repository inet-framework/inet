package inet.examples.aisnmea;

import inet.applications.ais.AisNmeaRecorder;
import inet.applications.ais.measurement.AisMeasurementObserver;
import inet.applications.aisnmealive.AisNmeaUdpApp;
import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.emulation.transportlayer.udp.ExtLowerUdp;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;

network AisNmeaMultipart
{
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem;
        radioMedium: AisRadioMedium;
        shore: AisBaseStation {
            mmsi = 1234500;
        }
        ship[3]: AisVessel {
            mmsi = 244001001 + index;
        }
        recorder: AisNmeaRecorder {
            stationModule = "^.ship[0]";
            recordOwnReports = false;
        }
        measurement: AisMeasurementObserver;
        app: AisNmeaUdpApp {
            recorderModule = "^.recorder";
        }
        udp: ExtLowerUdp;
    connections allowunconnected:
        app.socketOut --> udp.appIn;
        udp.appOut --> app.socketIn;
}
