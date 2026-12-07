// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.ais.measurement;

import inet.common.SimpleModule;

// Records borrowed AIS and radio signal data for offline experiment analysis.
// Place beside the AIS stations and use patterns matching their module names.
simple AisMeasurementObserver extends SimpleModule
{
    parameters:
        string outputFile;
        string sources = default("*");
        string receivers; // Match expression over sibling station names, e.g. "shore OR ship[100]".
        bool recordArrivals = default(false);
        @class(ais::AisMeasurementObserver);
        @display("i=block/table");
}
