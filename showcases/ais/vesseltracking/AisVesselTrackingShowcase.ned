// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.showcases.ais.vesseltracking;

import inet.common.scenario.ScenarioManager;
import inet.showcases.ais.trafficdensity.AisTrafficDensity;

network AisVesselTrackingShowcase extends AisTrafficDensity
{
    submodules:
        scenarioManager: ScenarioManager;
}
