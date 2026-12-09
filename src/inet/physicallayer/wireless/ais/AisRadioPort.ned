// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.ais;

import inet.physicallayer.wireless.common.radio.packetlevel.Radio;
import inet.physicallayer.wireless.common.contract.packetlevel.IRadio;

module AisRadioPort
{
    parameters:
        string radioMediumModule;
        string mobilityModule;
        string receiverRadioType = default("AisTunableRadio");
        bool carrierSense = default(false);
        string receptionModel @enum("threshold","gmsk") = default("threshold");
        *.radioMediumModule = this.radioMediumModule;
        *.signalAnalogRepresentation = "scalar";
        *.antenna.mobilityModule = this.mobilityModule;
        *.receiver.energyDetection = -110dBm;
    gates:
        input transmitIn;
        output receiveOut[2];
    submodules:
        transmitter: Radio {
            parameters:
                @statistic[rfTransmissions](source=transmissionStarted; record=count?);
                initialRadioMode = "transmitter";
                transmitter.typename = "AisTransmitter";
                transmitter.rampUpBits = parent.carrierSense ? 3 : 8;
                receiver.typename = "GenericReceiver";
                receiver.analogModel.defaultCenterFrequency = 161.975MHz;
                receiver.analogModel.defaultBandwidth = 25kHz;
        }
        receiver[2]: <receiverRadioType> like IRadio {
            parameters:
                initialRadioMode = "receiver";
                allowConcurrentReceptions = true;
                receiver.typename = default("AisReceiver");
                transmitter.typename = "GenericTransmitter";
                transmitter.bitrate = 9600bps;
                receiver.centerFrequency = index == 0 ? 161.975MHz : 162.025MHz;
                receiver.receptionModel = default(parent.receptionModel);
        }
    connections allowunconnected:
        transmitIn --> transmitter.upperLayerIn;
        for i=0..1 {
            receiver[i].upperLayerOut --> receiveOut[i];
        }
}
