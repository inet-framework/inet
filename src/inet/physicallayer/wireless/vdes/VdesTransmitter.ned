// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.common.base.packetlevel.TransmitterBase;
import inet.physicallayer.wireless.common.contract.packetlevel.ITransmitter;

module VdesTransmitter extends TransmitterBase like ITransmitter
{
    parameters:
        @class(VdesTransmitter);
}
