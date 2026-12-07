// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.ais;

import inet.physicallayer.wireless.common.radio.packetlevel.Radio;

module AisTunableRadio extends Radio
{
    parameters:
        receiver.typename = default("AisReceiver");
        @class(AisTunableRadio);
}
