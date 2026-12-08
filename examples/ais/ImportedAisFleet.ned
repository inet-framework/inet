// SPDX-License-Identifier: LGPL-3.0-or-later
package inet.examples.ais;

import inet.applications.ais.measurement.AisMeasurementObserver;
import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;

network ImportedAisFleet
{
    parameters:
        int fleetSize;
        bool recordObservations = default(false);
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem;
        radioMedium: AisRadioMedium;
        shore: AisBaseStation;
        ship[fleetSize]: AisVessel;
        measurement: AisMeasurementObserver if recordObservations;
}
