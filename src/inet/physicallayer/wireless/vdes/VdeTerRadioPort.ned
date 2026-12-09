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
        *.receiver.analogModel.defaultBandwidth = 25kHz;
    gates:
        input transmitIn;
        output receiveOut[2];
    submodules:
        transmitter: VdesRadio {
            initialRadioMode = "transmitter";
            receiver.analogModel.defaultCenterFrequency = 157.200MHz;
        }
        receiver[2]: VdesCoSiteRadio {
            initialRadioMode = "receiver";
            transmissionCoordinatorModule = parent.transmissionCoordinatorModule;
            vdesService = 2;
            transmitter.typename = "VdesTransmitter";
            receiver.typename = "VdesReceiver";
            receiver.analogModel.defaultCenterFrequency = index == 0 ? 157.200MHz : 161.800MHz;
        }
    connections allowunconnected:
        transmitIn --> transmitter.upperLayerIn;
        for i=0..1 {
            receiver[i].upperLayerOut --> receiveOut[i];
        }
}
