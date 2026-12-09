// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.vdes;

import inet.common.SimpleModule;

simple VdesTransmissionCoordinator extends SimpleModule
{
    parameters:
        string aisMacModule = default("^.aisMac");
        string asmMacModule = default("");
        string terMacModule = default("");
        string satMacModule = default("");
        double historyRetention @unit(s) = default(134ms);
        bool idealCrossServiceIsolation = default(false);
        @class(vdes::VdesTransmissionCoordinator);
        @signal[latePriorityConflict];
        @statistic[latePriorityConflicts](source=latePriorityConflict; record=count);
}
