package inet.applications.aisnmealive;

import inet.common.SimpleModule;

simple AisNmeaUdpApp extends SimpleModule
{
    parameters:
        string recorderModule = default("");
        int localPort = default(0);
        int destinationPort = default(0);
        double stopTime @unit(s) = default(0s);
        @class(AisNmeaUdpApp);
        @display("i=block/app");
    gates:
        input socketIn;
        output socketOut;
}
