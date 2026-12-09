import inet.common.geometry.common.Wgs84EcefGeographicCoordinateSystem;
import inet.node.vdes.VdesSatellite;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdeSatRadioPort;
import inet.physicallayer.wireless.vdes.VdesSatelliteRadioMedium;

simple VdeSatBulletinProbe
{
    parameters:
        string scenario;
        bool disrupt = default(false);
        @class(::inet::vdes::test::VdeSatBulletinProbe);
    gates:
        output uplink;
        output downlink;
}

network VdeSatBulletinFixture
{
    parameters:
        bool scripted = default(false);
        bool terrestrial = default(false);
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
            enableTer = parent.terrestrial;
            hasTerApp = parent.terrestrial;
            terApp.typename = "VdeTrafficApp";
            mobility.initialX = 6378137m;
            mobility.initialY = 0m;
            mobility.initialZ = 0m;
        }
        uplink: VdeSatRadioPort {
            satellite = false;
            listen = false;
            radioMediumModule = "^.^.radioMedium";
            mobilityModule = "^.^.^.vessel.mobility";
        }
        probe: VdeSatBulletinProbe;
    connections allowunconnected:
        probe.uplink --> uplink.transmitIn;
        probe.downlink --> satellite.satIn;
}
