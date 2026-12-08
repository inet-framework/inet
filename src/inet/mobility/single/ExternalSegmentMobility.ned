// SPDX-License-Identifier: LGPL-3.0-or-later

package inet.mobility.single;

import inet.mobility.base.MovingMobilityBase;

// Piecewise linear scene motion with externally supplied segment boundaries.
simple ExternalSegmentMobility extends MovingMobilityBase
{
    parameters:
        double initialX @unit(m) = default(nan m);
        double initialY @unit(m) = default(nan m);
        double initialZ @unit(m) = default(nan m);
        double initialVelocityX @unit(mps) = default(nan mps);
        double initialVelocityY @unit(mps) = default(nan mps);
        double initialYaw @unit(deg) = default(nan deg);
        int initialDurationTicks = default(0);
        double maxSpeed @unit(mps) = default(nan mps);
        faceForward = false;
        @class(ExternalSegmentMobility);
        @display("i=block/rightarrow");
}
