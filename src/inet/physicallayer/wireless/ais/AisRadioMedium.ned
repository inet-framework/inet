// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.ais;

import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;

module AisRadioMedium extends ScalarRadioMedium
{
    parameters:
        listeningFilter = true;
        radioModeFilter = true;
        sameTransmissionStartTimeCheck = "ignore";
        analogModel.ignorePartialInterference = true;
        backgroundNoise.power = default(-117dBm);
        mediumLimitCache.maxTransmissionDuration = 54ms;
        mediumLimitCache.minInterferenceTime = 0s;
}
