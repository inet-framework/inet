// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.ais;

import inet.applications.contract.IApp;
import inet.common.SimpleModule;

simple AisBinaryBroadcastApp extends SimpleModule like IApp
{
    parameters:
        double sendTime @unit(s) = default(-1s); // Absolute simulation time. A negative value selects reception only.
        string applicationData = default("");
        @class(ais::AisBinaryBroadcastApp);
    gates:
        input socketIn;
        output socketOut;
}
