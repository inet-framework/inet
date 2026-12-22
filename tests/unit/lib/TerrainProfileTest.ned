//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.test.unittest.lib;

//
// Asks the ground of the physical environment for its projection and its normal at
// the start position, and for the terrain profile from the start position to the end
// position, and prints them. The positions are scene positions.
//
simple TerrainProfileTest
{
    parameters:
        string physicalEnvironmentModule = default("physicalEnvironment");
        double startX @unit(m);
        double startY @unit(m);
        double startZ @unit(m);
        double endX @unit(m);
        double endY @unit(m);
        double endZ @unit(m);
        @class(::inet::TerrainProfileTest);
}
