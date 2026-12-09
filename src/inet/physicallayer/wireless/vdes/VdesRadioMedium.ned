// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;

module VdesRadioMedium extends ScalarRadioMedium
{
    parameters:
        @class(VdesRadioMedium);
        listeningFilter = true;
        radioModeFilter = true;
        sameTransmissionStartTimeCheck = "ignore";
        analogModel.ignorePartialInterference = true;
        backgroundNoise.typename = default("VdesBandNoise");
        mediumLimitCache.maxTransmissionDuration = default(134ms);
        mediumLimitCache.minInterferenceTime = 0s;
}
