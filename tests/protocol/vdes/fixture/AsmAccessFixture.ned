import inet.common.lifecycle.NodeStatus;
import inet.common.scenario.ScenarioManager;
import inet.linklayer.vdes.asm.AsmMac;
import inet.mobility.static.StationaryMobility;
import inet.physicallayer.wireless.vdes.AsmRadioPort;
import inet.physicallayer.wireless.vdes.VdesRadio;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

simple AccessProbe
{
    parameters:
        string scenario;
        int loadSlots = default(0);
        int accessPattern = default(0);
        @class(::inet::vdes::test::AsmAccessProbe);
    gates:
        output appOut[2];
        input appIn[2];
        output scriptedOut;
}

simple FixtureAsmMac extends AsmMac
{
    parameters:
        string scenario;
        int accessPattern = default(0);
        @class(::inet::vdes::test::FixtureAsmMac);
}

module AsmAccessStation
{
    parameters:
        @networkNode;
        bool vdesEquipment = true;
        int sourceId;
        string scenario = default("");
    gates:
        input appIn;
        output appOut;
    submodules:
        status: NodeStatus;
        mobility: StationaryMobility;
        mac: FixtureAsmMac {
            sourceId = parent.sourceId;
            scenario = parent.scenario;
            radioPortModule = "^.radioPort";
        }
        radioPort: AsmRadioPort {
            mobilityModule = "^.^.^.mobility";
            radioMediumModule = "^.^.^.radioMedium";
        }
    connections:
        appIn --> mac.appIn;
        mac.appOut --> appOut;
        mac.transmitOut --> radioPort.transmitIn;
        for i=0..1 {
            radioPort.receiveOut[i] --> mac.receiveIn[i];
        }
}

network AsmAccessFixture
{
    submodules:
        radioMedium: VdesRadioMedium;
        station[2]: AsmAccessStation {
            sourceId = 244001001 + index;
        }
        scriptedMobility: StationaryMobility {
            subjectModule = "";
        }
        scripted: VdesRadio {
            initialRadioMode = "transmitter";
            antenna.mobilityModule = "^.^.scriptedMobility";
            receiver.energyDetection = -109dBm;
            receiver.analogModel.defaultCenterFrequency = 161.950MHz;
            receiver.analogModel.defaultBandwidth = 16kHz;
            receiver.analogModel.defaultSensitivity = -109dBm;
        }
        probe: AccessProbe;
        scenarioManager: ScenarioManager;
    connections allowunconnected:
        for i=0..1 {
            probe.appOut[i] --> station[i].appIn;
            station[i].appOut --> probe.appIn[i];
        }
        probe.scriptedOut --> scripted.upperLayerIn;
}
