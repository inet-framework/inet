import inet.common.geometry.common.Wgs84EcefGeographicCoordinateSystem;
import inet.node.vdes.VdesSatellite;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdeSatRadioPort;
import inet.physicallayer.wireless.vdes.VdesSatelliteRadioMedium;

simple VdeSatBulletinProbe
{
    parameters:
        string scenario;
        int variant = default(0);
        bool disrupt = default(false);
        @class(::inet::vdes::test::VdeSatBulletinProbe);
    gates:
        output uplink;
        output downlink;
        output interfering;
}

network VdeSatBulletinFixture
{
    parameters:
        bool scripted = default(false);
        bool terrestrial = default(false);
        int extraVessels = default(0);
        double altitude @unit(m) = default(600000m);
    submodules:
        geographicCoordinateSystem: Wgs84EcefGeographicCoordinateSystem;
        radioMedium: VdesSatelliteRadioMedium;
        satellite: VdesSatellite {
            enableBulletin = !parent.scripted;
            mobility.initialX = 6378137m + parent.altitude;
            mobility.initialY = 0m;
            mobility.initialZ = 0m;
        }
        vessel: VdesVessel {
            mmsi = 244001001;
            utcEpochSeconds = 946684800;
            enableSat = true;
            aisProfile = default("scripted");
            enableTer = parent.terrestrial;
            hasTerApp = parent.terrestrial;
            terApp.typename = "VdeTrafficApp";
            mobility.initialX = 6378137m;
            mobility.initialY = 0m;
            mobility.initialZ = 0m;
        }
        extra[extraVessels]: VdesVessel {
            mmsi = 244001002 + index;
            utcEpochSeconds = 946684800;
            enableSat = true;
            hasSatApp = true;
            satApp.typename = "VdeSatSocketProbe";
            aisProfile = "scripted";
            mobility.initialX = 6378137m;
            mobility.initialY = 10m * (index + 1);
            mobility.initialZ = 0m;
        }
        uplink: VdeSatRadioPort {
            satellite = false;
            listen = false;
            radioMediumModule = "^.^.radioMedium";
            mobilityModule = "^.^.^.vessel.mobility";
        }
        downlink: VdeSatRadioPort {
            satellite = true;
            listen = false;
            radioMediumModule = "^.^.radioMedium";
            mobilityModule = "^.^.^.satellite.mobility";
        }
        probe: VdeSatBulletinProbe;
    connections allowunconnected:
        probe.uplink --> uplink.transmitIn;
        probe.downlink --> satellite.satIn;
        probe.interfering --> downlink.transmitIn;
}
