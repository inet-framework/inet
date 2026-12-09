// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.vdes.sat;

import inet.common.SimpleModule;

simple VdeSatMac extends SimpleModule
{
    parameters:
        bool satellite = default(false);
        bool enableBulletin = default(true);
        bool enableSharing = default(false);
        bool preferSharedUplink = default(false);
        bool preferSharedDownlink = default(enableSharing);
        int utcEpochSeconds = default(946684800);
        int satelliteId = default(1);
        int stationId = default(1);
        int primaryNetworkId = default(1);
        int roamingNetworkId = default(0);
        int maximumUplinkKilobytes = default(64);
        string radioPortModule;
        string transmissionCoordinatorModule = default("");
        xml bulletins = default(xml("<bulletins><board version='1' start='0' lifetime='10' advertiseAt='0'/></bulletins>"));
        xml accessControls = default(xml("<controls/>"));
        double transmitPower @unit(W) = default(12.5W);
        @class(vdes::sat::VdeSatMac);
        @signal[serviceInterrupted](type=long);
        @statistic[interruptedRequests](source=serviceInterrupted; record=sum);
    gates:
        input appIn;
        output appOut;
        input scriptedIn;
        input radioIn;
        input sharedRadioIn;
        output radioOut;
        output rawOut;
}
