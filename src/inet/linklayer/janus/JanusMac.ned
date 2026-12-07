// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.linklayer.janus;

import inet.common.SimpleModule;

// Half-duplex JANUS access with a fixed in-band background value.
simple JanusMac extends SimpleModule
{
    parameters:
        string radioModule = default("^.radio");
        double backgroundPower @unit(W);
        @class(::inet::janus::JanusMac);
        @signal[channelPower](type=double);
        @signal[energyBusy](type=bool);
        @signal[accessBusy](type=bool);
        @signal[packetDropped](type=inet::Packet);
        @statistic[channelPower](source=channelPower; unit=W; record=vector,mean);
        @statistic[energyBusy](source=energyBusy; record=vector,sum);
        @statistic[accessBusy](source=accessBusy; record=vector,sum);
        @statistic[packetDropped](source=packetDropped; record=count);
    gates:
        input packetIn @labels(pull);
        output packetOut;
        input radioIn;
        output radioOut;
}
