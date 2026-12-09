// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.common.radio.packetlevel.Radio;

module VdesRadio extends Radio
{
    parameters:
        transmitter.typename = default("VdesTransmitter");
        receiver.typename = default("VdesReceiver");
}
