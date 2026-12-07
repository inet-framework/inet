// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.examples.ais;

import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;

network AisHarbor
{
    parameters:
        int fleetSize = default(3);
        @display("bgb=800,450");
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem {
            parameters:
                sceneLatitude = 52deg;
                sceneLongitude = 4.5deg;
                @display("p=400,30");
        }
        radioMedium: AisRadioMedium {
            parameters:
                @display("p=150,30");
        }
        shore: AisBaseStation {
            parameters:
                mmsi = 1234500;
                @display("p=400,110");
        }
        ship[fleetSize]: AisVessel {
            parameters:
                mmsi = 244001001 + index;
                @display("p=250,300,row,130");
        }
}
