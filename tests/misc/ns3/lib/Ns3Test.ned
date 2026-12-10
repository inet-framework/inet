//
// Copyright (C) 2015 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


import inet.common.packet.recorder.PcapRecorder;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.AdhocHost;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;


network Ns3Test
{
    parameters:
        int numClients;
        int numApps;
        double serverYPos @unit(m);
        bool withQos;
        double sendInterval @unit(s) = default(withQos && numApps == 4 ? 20ms : 100us);
        double appStartTime @unit(s);
        double appStartDelta @unit(s);
        @display("b=297,203");
        **.constraintAreaMinX = 0m;
        **.constraintAreaMinY = 0m;
        **.constraintAreaMinZ = 0m;
        **.constraintAreaMaxX = 20m + numClients*10m;
        **.constraintAreaMaxY = 10m + serverYPos;
        **.constraintAreaMaxZ = 0m;
        **.mobility.initFromDisplayString = false;

    submodules:
        configurator: Ipv4NetworkConfigurator {
            @display("p=61,164");
        }
        srvHost: AdhocHost {
            parameters:
                numApps = parent.numApps;
                mobility.initFromDisplayString = false;
                mobility.initialX = 15m;
                mobility.initialY = parent.serverYPos;
                mobility.initialZ = 0m;
                wlan[*].mac.qosStation = parent.withQos;
                @display("r=,,#707070");
        }
        cliHost[numClients]: AdhocHost {
            parameters:
                numApps = parent.numApps;
                app[*].sendInterval = parent.sendInterval;
                mobility.initialX = 10m + 10m * index;
                mobility.initialY = 10m;
                mobility.initialZ = 0m;
                wlan[*].classifier.typename = parent.withQos ? "QosClassifier" : "OmittedIeee8021dQosClassifier";
                wlan[*].mac.qosStation = parent.withQos;
                app[*].startTime = parent.appStartTime + parent.appStartDelta * index;
                @display("r=,,#707070");
        }
        radioMedium: Ieee80211ScalarRadioMedium {
            parameters:
                @display("p=61,46");
        }
        recorder[3]: PcapRecorder;
}

