import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.mobility.static.StationaryMobility;
import inet.node.vdes.VdesBaseStation;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdesRadio;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

simple VdeTerBulletinProbe
{
    parameters:
        string scenario;
        int variant = default(0);
        @class(::inet::vdes::test::VdeTerBulletinProbe);
    gates:
        output scriptedOut;
}

network VdeTerBulletinFixture
{
    parameters:
        bool shoreBroadcast = default(false);
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            sceneLatitude = 52deg;
            sceneLongitude = 4.5deg;
        }
        radioMedium: VdesRadioMedium;
        shore: VdesBaseStation {
            mmsi = 244000001;
            utcEpochSeconds = 946684800;
            enableTer = parent.shoreBroadcast;
        }
        ship: VdesVessel {
            mmsi = 244001001;
            utcEpochSeconds = 946684800;
            enableTer = true;
        }
        scriptedMobility: StationaryMobility {
            subjectModule = "";
        }
        scriptedRadio: VdesRadio {
            initialRadioMode = "transmitter";
            antenna.mobilityModule = "^.^.scriptedMobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = 157.200MHz;
            receiver.analogModel.defaultBandwidth = 25kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
        probe: VdeTerBulletinProbe;
    connections allowunconnected:
        probe.scriptedOut --> scriptedRadio.upperLayerIn;
}
