package inet.examples.aiscosimulation;

import inet.applications.ais.measurement.AisMeasurementObserver;
import inet.applications.aiscosimulation.MaritimeCoSimulationCoordinator;
import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.node.ais.AisBaseStation;
import inet.node.ais.AisVessel;
import inet.physicallayer.wireless.ais.AisRadioMedium;

network AisClosedLoop
{
    parameters:
        bool hasSource = default(false);
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem;
        radioMedium: AisRadioMedium;
        shore: AisBaseStation {
            parameters:
                mmsi = 1234500;
        }
        ship[2]: AisVessel {
            parameters:
                mmsi = 244001001 + index;
        }
        source: AisVessel if hasSource {
            parameters:
                mmsi = 244001003;
        }
        measurement: AisMeasurementObserver;
        coordinator: MaritimeCoSimulationCoordinator;
}
