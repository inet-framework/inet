// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.vdes;

import inet.applications.contract.IApp;
import inet.common.SimpleModule;

simple AsmTrafficApp extends SimpleModule like IApp
{
    parameters:
        double sendTime @unit(s) = default(-1s);
        int applicationId = default(0);
        int priority = default(0);
        bool requireDesignatedAccess = default(false);
        bool scheduled = default(false);
        bool coded = default(false);
        string applicationData = default("");
        @class(vdes::asm_::AsmTrafficApp);
    gates:
        input socketIn;
        output socketOut;
}
