// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.common.backgroundnoise.IsotropicScalarBackgroundNoise;

module VdesBandNoise extends IsotropicScalarBackgroundNoise
{
    parameters:
        power = default(-117dBm);
        bandwidth = default(25kHz);
        @class(VdesBandNoise);
}
