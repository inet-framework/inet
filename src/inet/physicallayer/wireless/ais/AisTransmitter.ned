// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.ais;

import inet.physicallayer.wireless.common.base.packetlevel.TransmitterBase;
import inet.physicallayer.wireless.common.contract.packetlevel.ITransmitter;

module AisTransmitter extends TransmitterBase like ITransmitter
{
    parameters:
        int rampUpBits = default(8);
        @class(AisTransmitter);
}
