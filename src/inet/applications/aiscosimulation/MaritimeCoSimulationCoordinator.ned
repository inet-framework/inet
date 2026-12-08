package inet.applications.aiscosimulation;

import inet.common.SimpleModule;

simple MaritimeCoSimulationCoordinator extends SimpleModule
{
    parameters:
        string coordinateSystemModule = default("^.geographicCoordinateSystem");
        string mobilityModules = default("");
        int peerPort = default(-1);
        int stepTicks = default(-1);
        int steps = default(-1);
        double deadline @unit(s) = default(5s);
        bool forwardAisReports = default(false);
        @class(MaritimeCoSimulationCoordinator);
        @display("i=block/control");
}
