// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.janus;

import inet.physicallayer.wireless.common.radio.packetlevel.Radio;

// Abstract radio for the original JANUS band and an unextended baseline packet.
module JanusRadio extends Radio
{
    parameters:
        double centerFrequency @unit(Hz) = 11520Hz;
        double bandwidth @unit(Hz) = 4160Hz;
        signalAnalogRepresentation = "dimensional";
        initialRadioMode = default("receiver");
        transmitter.typename = default("JanusTransmitter");
        receiver.typename = default("JanusReceiver");
        transmitter.bandwidth = this.bandwidth;
        transmitter.analogModel.centerFrequency = this.centerFrequency;
        transmitter.analogModel.bandwidth = this.bandwidth;
        receiver.analogModel.defaultCenterFrequency = this.centerFrequency;
        receiver.analogModel.defaultBandwidth = this.bandwidth;
}
