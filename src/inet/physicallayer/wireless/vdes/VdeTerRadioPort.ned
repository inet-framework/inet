// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

module VdeTerRadioPort
{
    parameters:
        string mobilityModule;
        string radioMediumModule;
        string transmissionCoordinatorModule;
        double sensitivity @unit(dBm) = default(-109dBm);
        *.radioMediumModule = this.radioMediumModule;
        *.antenna.mobilityModule = this.mobilityModule;
        *.receiver.energyDetection = this.sensitivity;
        *.receiver.analogModel.defaultSensitivity = this.sensitivity;
    gates:
        input transmitIn;
        output receiveOut[4];
    submodules:
        transmitter: VdesRadio {
            initialRadioMode = "transmitter";
            receiver.analogModel.defaultCenterFrequency = 157.200MHz;
            receiver.analogModel.defaultBandwidth = 25kHz;
        }
        receiver[4]: VdesCoSiteRadio {
            initialRadioMode = index == 3 ? "sleep" : "receiver";
            transmissionCoordinatorModule = parent.transmissionCoordinatorModule;
            vdesService = 2;
            transmitter.typename = "VdesTransmitter";
            receiver.typename = "VdesReceiver";
            receiver.analogModel.defaultCenterFrequency = index == 0 ? 157.200MHz : index == 1 ? 161.800MHz :
                index == 2 ? 157.2375MHz : 161.8375MHz;
            receiver.analogModel.defaultBandwidth = index >= 2 ? 100kHz : 25kHz;
        }
    connections allowunconnected:
        transmitIn --> transmitter.upperLayerIn;
        for i=0..3 {
            receiver[i].upperLayerOut --> receiveOut[i];
        }
}
