package inet.showcases.wireless.aggregation;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.ethernet.Eth1G;
import inet.node.inet.AdhocHost;
import inet.node.inet.StandardHost;
import inet.node.inet.WirelessHost;
import inet.node.wireless.AccessPoint;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211RadioMedium;
import inet.visualizer.canvas.integrated.IntegratedCanvasVisualizer;


network AggregationShowcase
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
            @display("p=288,110;i=misc/smartphone");
        }
        ap: AccessPoint {
            @display("p=385,184");
        }
        host2: StandardHost {
            @display("p=480,258");
        }
    connections:
        ap.ethg++ <--> Eth1G <--> host2.ethg++;
}

network AdhocAggregationShowcase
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
        host1: AdhocHost {
            @display("p=288,110;i=misc/smartphone");
        }
        host2: AdhocHost {
            @display("p=480,258;i=misc/smartphone");
        }
}
