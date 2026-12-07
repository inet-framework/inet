// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.acoustic;

import inet.physicallayer.wireless.common.medium.RadioMedium;

// Dimensional medium for direct-path underwater acoustic links. Set the
// background noise spectral density and maximum signal duration for the scenario.
module AcousticRadioMedium extends RadioMedium
{
    parameters:
        signalAnalogRepresentation = "dimensional";
        propagation.typename = default("ConstantSpeedPropagation");
        propagation.propagationSpeed = default(1500mps);
        pathLoss.typename = default("AcousticPathLoss");
        backgroundNoise.typename = default("IsotropicDimensionalBackgroundNoise");
        communicationCache.typename = default("VectorCommunicationCache");
        analogModel.attenuateWithCenterFrequency = default(true);
        sameTransmissionStartTimeCheck = default("ignore");
        mediumLimitCache.minInterferenceTime = default(0s);
}
