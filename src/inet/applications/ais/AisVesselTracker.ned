// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.ais;

import inet.common.SimpleModule;

// Retains the last observations decoded by the reporting module of this node.
simple AisVesselTracker extends SimpleModule
{
    parameters:
        string reportingModule = default("^.reporting");
        double staleAfter @unit(s) = default(30s);
        double expireAfter @unit(s) = default(180s);
        double retentionTime @unit(s) = default(1800s);
        string predictionMode @enum("none","constantVelocity") = default("none");
        double predictionHorizon @unit(s) = default(60s);
        @class(ais::AisVesselTracker);
        @display("i=block/table");
}
