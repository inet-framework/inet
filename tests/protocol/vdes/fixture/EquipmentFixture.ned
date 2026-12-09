import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.common.scenario.ScenarioManager;
import inet.mobility.static.StationaryMobility;
import inet.node.vdes.VdesVessel;
import inet.node.vdes.VdesSatellite;
import inet.physicallayer.wireless.vdes.VdesRadio;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

simple EquipmentProbe
{
    parameters:
        string scenario;
        int localService = default(0);
        int peerService = default(1);
        bool ideal = default(false);
        @class(::inet::vdes::test::EquipmentProbe);
    gates:
        output externalAsmOut;
}

network VdesEquipmentFixture
{
    parameters:
        bool satellitePresent = default(false);
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            sceneLatitude = 52deg;
            sceneLongitude = 4.5deg;
        }
        radioMedium: VdesRadioMedium;
        first: VdesVessel {
            mmsi = 244001001;
        }
        peer: VdesVessel {
            mmsi = 244001002;
        }
        satellite: VdesSatellite if satellitePresent {
            mobility.initialX = 600000m;
            mobility.initialY = 0m;
            mobility.initialZ = 0m;
        }
        scriptedMobility: StationaryMobility {
            subjectModule = "";
        }
        externalAsm: VdesRadio {
            initialRadioMode = "transmitter";
            antenna.mobilityModule = "^.^.scriptedMobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = 161.950MHz;
            receiver.analogModel.defaultBandwidth = 16kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
        probe: EquipmentProbe;
        scenarioManager: ScenarioManager;
    connections allowunconnected:
        probe.externalAsmOut --> externalAsm.upperLayerIn;
}
