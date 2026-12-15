//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.examples.wireless.terrain;

import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.environment.common.PhysicalEnvironment;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.WirelessHost;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;

//
// Three stationary radios in the Buda hills, on real terrain: one in the
// valley on each side of a hill of 517 m, and one on a tower on its top.
// The terrain comes from an elevation data file, and the path loss model
// of the radio medium decides how the hill affects the links.
//
network TerrainExample
{
    parameters:
        @display("bgb=9100,10100");
    submodules:
        coordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            @display("p=500,500");
        }
        physicalEnvironment: PhysicalEnvironment {
            @display("p=500,1200");
        }
        radioMedium: ScalarRadioMedium {
            @display("p=500,1900");
        }
        configurator: Ipv4NetworkConfigurator {
            @display("p=500,2600");
        }
        west: WirelessHost;
        hilltop: WirelessHost;
        east: WirelessHost;
}
