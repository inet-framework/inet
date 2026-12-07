// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.showcases.ais.phy;

import inet.applications.ais.AisReporting;
import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.linklayer.ais.AisMac;
import inet.mobility.static.StationaryMobility;
import inet.node.ais.AisBaseStation;
import inet.physicallayer.wireless.ais.AisRadioMedium;
import inet.physicallayer.wireless.ais.AisRadioPort;
import inet.visualizer.canvas.common.StatisticCanvasVisualizer;
import inet.visualizer.canvas.physicallayer.MediumCanvasVisualizer;
import inet.visualizer.canvas.scene.NetworkNodeCanvasVisualizer;
import inet.visualizer.canvas.scene.SceneCanvasVisualizer;

// A shore receiver which listens on both AIS channels without scheduling transmissions.
module AisPhyMonitor
{
    parameters:
        @networkNode;
        @display("i=maritime/coaststation");
    submodules:
        mobility: StationaryMobility;
        reporting: AisReporting {
            parameters:
                mmsi = 1234502;
                mobilityModule = "^.mobility";
                geographicCoordinateSystemModule = "";
        }
        mac: AisMac {
            parameters:
                profile = "scripted";
        }
        radio: AisRadioPort {
            parameters:
                mobilityModule = "^.^.^.mobility";
                radioMediumModule = "^.^.^.radioMedium";
        }
    connections allowunconnected:
        mac.radioOut --> radio.transmitIn;
        mac.reportOut --> reporting.receiveIn;
        for i=0..1 {
            radio.receiveOut[i] --> mac.receiveIn[i];
        }
}

module AisPhyVisualization
{
    parameters:
        *.visualizationSubjectModule = "^.^";
        *.visualizationTargetModule = "^.^";
    submodules:
        sceneVisualizer: SceneCanvasVisualizer {
            parameters:
                descriptionFigure = "description";
                viewScale = default("0.165 0.165");
                viewTranslation = default("307 117");
                @display("p=80,60");
        }
        networkNodeVisualizer: NetworkNodeCanvasVisualizer {
            parameters:
                @display("p=240,60");
        }
        mediumVisualizer: MediumCanvasVisualizer {
            parameters:
                mediumModule = "^.^.radioMedium";
                displaySignalDepartures = true;
                displaySignals = true;
                displaySignalArrivals = true;
                signalColor = "#8ae0fc";
                @display("p=80,140");
        }
        reportCountVisualizer: StatisticCanvasVisualizer {
            parameters:
                displayStatistics = true;
                signalName = "reportReceived";
                sourceFilter = "**.monitor.reporting";
                statisticExpression = "count";
                format = "Decoded reports (%v)";
                placementHint = "bottom";
                @display("p=240,140");
        }
}

network AisPhyShowcase
{
    parameters:
        bool hasInterferer = default(true);
        @display("bgb=600,247,#254b61");
        @figure[description](type=text; pos=18,47; font=,10,bold; color=#edf8fc);
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            parameters:
                sceneLatitude = 52deg;
                sceneLongitude = 4.5deg;
                @display("p=300,215;is=vs");
        }
        radioMedium: AisRadioMedium {
            parameters:
                @display("p=107,215;is=vs");
        }
        source: AisBaseStation {
            parameters:
                mmsi = 1234500;
                @display("i=maritime/coaststation,#8ae0fc,85");
        }
        interferer: AisBaseStation if hasInterferer {
            parameters:
                mmsi = 1234501;
                @display("i=maritime/coaststation,#ffb362,85");
        }
        monitor: AisPhyMonitor;
        visualizer: AisPhyVisualization {
            parameters:
                @display("p=505,215;i=block/app;is=vs");
        }
}
