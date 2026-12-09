// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.physicallayer.wireless.vdes;

import inet.physicallayer.wireless.ais.AisTunableRadio;

module VdesCoSiteRadio extends AisTunableRadio
{
    parameters:
        string transmissionCoordinatorModule;
        int vdesService;
        @class(VdesCoSiteRadio);
        @signal[coSiteDrop](type=long);
}
