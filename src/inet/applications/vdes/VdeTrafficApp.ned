// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.vdes;

import inet.applications.contract.IApp;
import inet.common.SimpleModule;

simple VdeTrafficApp extends SimpleModule like IApp
{
    parameters:
        double sendTime @unit(s) = default(-1s);
        double expiry @unit(s) = default(0s);
        int destinationId = default(0);
        bool acknowledgment = default(false);
        bool allocated = default(false);
        bool paging = default(false);
        bool satellite = default(false);
        int sourceId = default(0);
        string payload = default("");
        int payloadBytes = default(-1);
        @class(vdes::ter::VdeTrafficApp);
    gates:
        input socketIn;
        output socketOut;
}
