package inet.examples.aiscosimulation;

import inet.applications.aiscosimulation.MaritimeCoSimulationCoordinator;
import inet.common.geometry.common.Wgs84AnchoredGeographicCoordinateSystem;
import inet.mobility.single.ExternalSegmentMobility;

simple ObservedExternalSegmentMobility extends ExternalSegmentMobility
{
    parameters:
        @statistic[mobilityUpdates](source=count(mobilityStateChanged); record=vector);
}

network MaritimeMotionTest
{
    parameters:
        int fleetSize = default(1);
    submodules:
        geographicCoordinateSystem: Wgs84AnchoredGeographicCoordinateSystem;
        mobility[fleetSize]: ObservedExternalSegmentMobility;
        coordinator: MaritimeCoSimulationCoordinator;
}
