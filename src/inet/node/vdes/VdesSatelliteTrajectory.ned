// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.node.vdes;

import inet.mobility.base.MovingMobilityBase;
import inet.mobility.contract.IMobility;

simple VdesSatelliteTrajectory extends MovingMobilityBase like IMobility
{
    parameters:
        xml trajectory;  // Ordered sample elements with time in seconds and x, y, z in ECEF meters.
        faceForward = default(false);
        @class(vdes::sat::VdesSatelliteTrajectory);
}
