// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.vdes.sat;

import inet.common.SimpleModule;

simple VdeSatMac extends SimpleModule
{
    parameters:
        bool satellite = default(false);
        bool enableBulletin = default(true);
        int utcEpochSeconds = default(946684800);
        int satelliteId = default(1);
        int primaryNetworkId = default(1);
        int roamingNetworkId = default(0);
        int maximumUplinkKilobytes = default(64);
        string radioPortModule;
        xml bulletins = default(xml("<bulletins><board version='1' start='0' lifetime='10' advertiseAt='0'/></bulletins>"));
        double transmitPower @unit(W) = default(12.5W);
        @class(vdes::sat::VdeSatMac);
    gates:
        input scriptedIn;
        input radioIn;
        output radioOut;
        output rawOut;
}
