import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.mobility.static.StationaryMobility;
import inet.node.vdes.VdesBaseStation;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdesRadio;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

channel VdeTerSelectiveResponseLoss extends ned.IdealChannel
{
    @class(::inet::vdes::test::VdeTerSessionResponseChannel);
}

simple VdeTerSessionProbe
{
    parameters:
        string scenario;
        int variant = default(0);
        @class(::inet::vdes::test::VdeTerSessionProbe);
    gates:
        output scriptedOut;
}

network VdeTerSessionFixture
{
    parameters:
        **.terMac.reuseFreeDataForRac = false;
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            sceneLatitude = 52deg;
            sceneLongitude = 4.5deg;
        }
        radioMedium: VdesRadioMedium;
        shore: VdesBaseStation {
            mmsi = 244000001;
            utcEpochSeconds = 946684800;
            enableTer = true;
            hasTerApp = true;
            terApp.typename = "VdeTerSocketProbe";
        }
        ship[2]: VdesVessel {
            mmsi = 244001001 + index;
            utcEpochSeconds = 946684800;
            enableTer = true;
            hasTerApp = true;
            terApp.typename = "VdeTerSocketProbe";
        }
        scriptedMobility: StationaryMobility {
            subjectModule = "";
        }
        scriptedRadio: VdesRadio {
            initialRadioMode = "transmitter";
            antenna.mobilityModule = "^.^.scriptedMobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = 157.2375MHz;
            receiver.analogModel.defaultBandwidth = 100kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
        probe: VdeTerSessionProbe;
    connections allowunconnected:
        probe.scriptedOut --> scriptedRadio.upperLayerIn;
}
