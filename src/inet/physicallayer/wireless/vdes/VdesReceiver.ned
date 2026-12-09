// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.common.base.packetlevel.SnirReceiverBase;
import inet.physicallayer.wireless.common.contract.packetlevel.IReceiver;

module VdesReceiver extends SnirReceiverBase like IReceiver
{
    parameters:
        double energyDetection @unit(dBm);
        snirThresholdMode = "mean";
        snirThreshold = default(6dB);
        *.ignoreInterference = default(this.ignoreInterference);
        @class(GenericReceiver);
}
