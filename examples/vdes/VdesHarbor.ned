// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.examples.vdes;

import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.node.ais.AisVessel;
import inet.node.vdes.VdesBaseStation;
import inet.node.vdes.VdesVessel;
import inet.physicallayer.wireless.vdes.VdesRadioMedium;

network VdesHarbor
{
    parameters:
        int fleetSize = default(3);
        bool hasLegacyVessel = default(false);
        @display("bgb=920,480,#3e7891");
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            sceneLatitude = 52deg;
            sceneLongitude = 4.5deg;
            @display("p=335,35");
        }
        radioMedium: VdesRadioMedium {
            @display("p=150,35");
        }
        shore: VdesBaseStation {
            mmsi = 244000001;
            @display("p=240,140");
        }
        ship[fleetSize]: VdesVessel {
            mmsi = 244001001 + index;
            @display("p=300,295,row,65");
        }
        legacy: AisVessel if hasLegacyVessel {
            mmsi = 244001900;
            @display("p=195,345");
        }
}
