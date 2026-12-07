// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.applications.janus;

import inet.common.SimpleModule;

// Generates and receives logical baseline messages on the JANUS MAC.
simple JanusApplication extends SimpleModule
{
    parameters:
        int classUserId = default(1);
        int applicationType = default(0);
        int applicationData = default(0);
        bool mobilityFlag = default(false);
        double startTime @unit(s) = default(0s);
        double sendInterval @unit(s) = default(5s);
        @class(::inet::janus::JanusApplication);
        @display("i=block/source");
        @signal[baselineReceived](type=inet::Packet);
        @statistic[baselineReceived](source=baselineReceived; record=count);
    gates:
        input in;
        output out @labels(push);
}
