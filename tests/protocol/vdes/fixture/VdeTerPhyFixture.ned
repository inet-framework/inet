import inet.linklayer.vdes.ter.VdeTerMac;
import inet.mobility.static.StationaryMobility;
import inet.physicallayer.wireless.vdes.VdesRadio;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

simple VdeTerPhyProbe
{
    parameters:
        bool timing;
        @class(::inet::vdes::test::VdeTerPhyProbe);
    gates:
        output sendOut[2];
        output rawOut;
        input decodedIn;
}

module VdeTerTestStation
{
    parameters:
        bool listening = default(false);
        @networkNode;
        bool vdesEquipment = true;
    gates:
        input scriptedIn;
        output decodedOut;
    submodules:
        mobility: StationaryMobility;
        mac: VdeTerMac;
        tx: VdesRadio {
            initialRadioMode = "transmitter";
            antenna.mobilityModule = "^.^.mobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = 157.2MHz;
            receiver.analogModel.defaultBandwidth = 25kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
        rx[4]: VdesRadio if listening {
            initialRadioMode = "receiver";
            antenna.mobilityModule = "^.^.mobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = index == 0 ? 157.2MHz : index == 1 ? 161.8MHz : index == 2 ? 157.2375MHz : 157.25MHz;
            receiver.analogModel.defaultBandwidth = index == 2 ? 100kHz : 25kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
    connections allowunconnected:
        scriptedIn --> mac.scriptedIn;
        mac.radioOut --> tx.upperLayerIn;
        mac.decodedOut --> decodedOut;
        for i=0..3 {
            rx[i].upperLayerOut --> mac.radioIn++ if listening;
        }
}

network VdeTerPhyFixture
{
    submodules:
        radioMedium: VdesRadioMedium;
        sender[2]: VdeTerTestStation;
        receiver: VdeTerTestStation {
            listening = true;
        }
        rawMobility: StationaryMobility {
            subjectModule = "";
        }
        rawRadio: VdesRadio {
            initialRadioMode = "transmitter";
            antenna.mobilityModule = "^.^.rawMobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = 157.25MHz;
            receiver.analogModel.defaultBandwidth = 25kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
        probe: VdeTerPhyProbe;
    connections allowunconnected:
        for i=0..1 {
            probe.sendOut[i] --> sender[i].scriptedIn;
        }
        probe.rawOut --> rawRadio.upperLayerIn;
        receiver.decodedOut --> probe.decodedIn;
}
