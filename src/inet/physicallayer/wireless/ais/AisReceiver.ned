// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.ais;

import inet.physicallayer.wireless.common.base.packetlevel.SnirReceiverBase;
import inet.physicallayer.wireless.common.contract.packetlevel.IReceiver;

module AisReceiver extends SnirReceiverBase like IReceiver
{
    parameters:
        double centerFrequency @unit(Hz);
        double sensitivity @unit(dBm) = default(-107dBm);
        double energyDetection @unit(dBm) = default(-110dBm);
        string receptionModel @enum("threshold","gmsk") = default("threshold");
        snirThreshold = default(6dB);
        snirThresholdMode = "min";
        @class(AisReceiver);
}
