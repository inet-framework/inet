package inet.showcases.wireless.txop;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.WirelessHost;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211RadioMedium;
import inet.visualizer.canvas.integrated.IntegratedCanvasVisualizer;


network TxopShowcase
{
    @display("bgb=675,400");
    submodules:
        configurator: Ipv4NetworkConfigurator {
            @display("p=50,50");
        }
        radioMedium: Ieee80211RadioMedium {
            @display("p=50,100");
        }
        visualizer: IntegratedCanvasVisualizer {
            @display("p=50,150");
        }
        host1: WirelessHost {
            wlan[0].agent.channelsToScan = default("0");
            wlan[0].agent.startingTime = default(0s);
            @display("p=288,110;i=misc/smartphone");
        }
        host2: WirelessHost {
            wlan[0].mgmt.typename = default("Ieee80211MgmtAp");
            wlan[0].agent.typename = "";
            @display("p=480,258;i=device/accesspoint");
        }
}
