// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.common.contract.packetlevel.IRadio;

module AsmRadioPort
{
    parameters:
        string mobilityModule;
        string radioMediumModule;
        string receiverRadioType = default("VdesRadio");
        double sensitivity @unit(dBm) = default(-109dBm);
        *.radioMediumModule = this.radioMediumModule;
        *.antenna.mobilityModule = this.mobilityModule;
        *.receiver.energyDetection = this.sensitivity;
        *.receiver.analogModel.defaultSensitivity = this.sensitivity;
        *.receiver.analogModel.defaultBandwidth = 16kHz;
    gates:
        input transmitIn;
        output receiveOut[2];
    submodules:
        transmitter: VdesRadio {
            initialRadioMode = "transmitter";
            receiver.analogModel.defaultCenterFrequency = 161.950MHz;
        }
        receiver[2]: <receiverRadioType> like IRadio {
            initialRadioMode = "receiver";
            transmitter.typename = "VdesTransmitter";
            receiver.typename = "VdesReceiver";
            receiver.analogModel.defaultCenterFrequency = index == 0 ? 161.950MHz : 162.000MHz;
        }
    connections allowunconnected:
        transmitIn --> transmitter.upperLayerIn;
        for i=0..1 {
            receiver[i].upperLayerOut --> receiveOut[i];
        }
}
