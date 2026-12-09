import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.mobility.static.StationaryMobility;
import inet.node.vdes.VdesBaseStation;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdesRadio;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

channel VdeTerModeControlLoss extends ned.IdealChannel
{
    @class(::inet::vdes::test::VdeTerModeControlChannel);
}

simple VdeTerAutonomousProbe
{
    parameters:
        string scenario;
        int variant = default(0);
        @class(::inet::vdes::test::VdeTerAutonomousProbe);
    gates:
        output scriptedOut[2];
        input decodedIn;
}

network VdeTerAutonomousFixture
{
    parameters:
        bool controlled = default(false);
        bool duplex = default(false);
        int bulletinMinutes = default(1);
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            sceneLatitude = 52deg;
            sceneLongitude = 4.5deg;
        }
        radioMedium: VdesRadioMedium;
        shore: VdesBaseStation {
            mmsi = 244000001;
            utcEpochSeconds = 946684800;
            enableTer = parent.controlled;
            hasTerApp = parent.controlled;
            terApp.typename = "VdeTerSocketProbe";
            terMac.bulletinLifetimeMinutes = parent.duplex ? 5 : parent.bulletinMinutes;
            terMac.duplex = parent.duplex;
        }
        ship[3]: VdesVessel {
            mmsi = 244001001 + index;
            utcEpochSeconds = 946684800;
            enableTer = true;
            hasTerApp = true;
            terApp.typename = "VdeTerSocketProbe";
        }
        scriptedMobility: StationaryMobility {
            subjectModule = "";
        }
        scriptedRadio[2]: VdesRadio {
            initialRadioMode = "transmitter";
            antenna.mobilityModule = "^.^.scriptedMobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = 161.8375MHz;
            receiver.analogModel.defaultBandwidth = 100kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
        probe: VdeTerAutonomousProbe;
    connections allowunconnected:
        for i=0..1 {
            probe.scriptedOut[i] --> scriptedRadio[i].upperLayerIn;
        }
}
