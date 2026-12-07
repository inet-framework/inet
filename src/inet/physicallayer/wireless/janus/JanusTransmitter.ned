// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.janus;

import inet.physicallayer.wireless.common.base.packetlevel.TransmitterBase;
import inet.physicallayer.wireless.common.contract.packetlevel.ITransmitter;

module JanusTransmitter extends TransmitterBase like ITransmitter
{
    parameters:
        double bandwidth @unit(Hz);
        @class(JanusTransmitter);
}
