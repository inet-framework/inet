// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

module VdesSatelliteRadioMedium extends VdesRadioMedium
{
    parameters:
        pathLoss.typename = default("VdeSatellitePathLoss");
        mediumLimitCache.maxTransmissionDuration = default(2400ms);
}
