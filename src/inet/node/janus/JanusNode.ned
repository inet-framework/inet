// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.janus;

import inet.applications.janus.JanusApplication;
import inet.linklayer.janus.JanusMac;
import inet.mobility.contract.IMobility;
import inet.physicallayer.wireless.janus.JanusRadio;
import inet.queueing.queue.PacketQueue;

// Reusable half-duplex JANUS node with an unbounded FIFO and replaceable mobility.
module JanusNode
{
    parameters:
        string radioMediumModule = default("radioMedium");
        @networkNode;
        @display("i=misc/sensor");
    submodules:
        mobility: <default("StationaryMobility")> like IMobility;
        app: JanusApplication;
        queue: PacketQueue {
            parameters:
                packetCapacity = -1;
                dataCapacity = -1b;
        }
        mac: JanusMac;
        radio: JanusRadio {
            parameters:
                radioMediumModule = parent.radioMediumModule;
                antenna.mobilityModule = "^.^.mobility";
        }
    connections allowunconnected:
        app.out --> queue.in;
        queue.out --> mac.packetIn;
        mac.packetOut --> app.in;
        mac.radioOut --> radio.upperLayerIn;
        radio.upperLayerOut --> mac.radioIn;
}
