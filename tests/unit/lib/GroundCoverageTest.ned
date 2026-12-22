//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package inet.test.unittest.lib;

//
// Prints the coverage of the ground of the physical environment, and its projection and
// its normal at the given scene positions, at the last initialization stage.
//
simple GroundCoverageTest
{
    parameters:
        string physicalEnvironmentModule = default("physicalEnvironment");
        object positions = default([]); // array of [x, y, z] positions with units, such as [[10m, 20m, 0m]]
        @class(::inet::GroundCoverageTest);
}
