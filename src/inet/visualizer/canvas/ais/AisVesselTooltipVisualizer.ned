// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.visualizer.canvas.ais;

import inet.common.SimpleModule;

// Shows each vessel's current motion beside its last position report at a receiver.
simple AisVesselTooltipVisualizer extends SimpleModule
{
    parameters:
        string vesselModuleVector;
        string receiverReportingModule;
        string trackerModule = default("");
        @class(AisVesselTooltipVisualizer);
        @display("i=block/app");
}
