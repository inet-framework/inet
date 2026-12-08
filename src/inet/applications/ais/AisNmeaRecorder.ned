// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.ais;

import inet.common.SimpleModule;

// Records a selected station's decoded and submitted AIS reports.
simple AisNmeaRecorder extends SimpleModule
{
    parameters:
        string stationModule = default("");
        string outputFile = default("");
        bool recordOwnReports = default(true);
        @class(ais::AisNmeaRecorder);
        @display("i=block/sink");
        @signal[sentenceEncoded](type=string);
}
