// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.common.contract.packetlevel.IRadio;

module VdeSatRadioPort
{
    parameters:
        bool satellite;
        bool listen = default(true);
        bool enableSharing = default(false);
        string receiverRadioType = default("VdesRadio");
        string mobilityModule;
        string radioMediumModule;
        double sensitivity @unit(dBm) = default(-109dBm);
        *.radioMediumModule = this.radioMediumModule;
        *.antenna.mobilityModule = this.mobilityModule;
        *.receiver.energyDetection = this.sensitivity;
        *.receiver.analogModel.defaultSensitivity = this.sensitivity;
    gates:
        input transmitIn;
        output receiveOut;
        output sharedReceiveOut;
    submodules:
        transmitter: VdesRadio {
            initialRadioMode = "transmitter";
            receiver.analogModel.defaultCenterFrequency = parent.satellite ? 161.9125MHz : 157.3125MHz;
            receiver.analogModel.defaultBandwidth = 50kHz;
        }
        receiver: <receiverRadioType> like IRadio {
            initialRadioMode = parent.listen ? "receiver" : "sleep";
            transmitter.typename = "VdesTransmitter";
            receiver.typename = "VdesReceiver";
            receiver.analogModel.defaultCenterFrequency = parent.satellite ? 157.3125MHz : 161.9125MHz;
            receiver.analogModel.defaultBandwidth = 50kHz;
        }
        sharedReceiver: <receiverRadioType> like IRadio if enableSharing {
            initialRadioMode = parent.listen ? "receiver" : "sleep";
            transmitter.typename = "VdesTransmitter";
            receiver.typename = "VdesReceiver";
            receiver.analogModel.defaultCenterFrequency = parent.satellite ? 157.2625MHz : 161.8375MHz;
            receiver.analogModel.defaultBandwidth = parent.satellite ? 50kHz : 100kHz;
        }
    connections allowunconnected:
        transmitIn --> transmitter.upperLayerIn;
        receiver.upperLayerOut --> receiveOut;
        sharedReceiver.upperLayerOut --> sharedReceiveOut if enableSharing;
}
