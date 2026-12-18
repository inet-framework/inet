//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.visualizer.contract;

//
// This module interface is implemented by visualizers that draw the terrain: the ground
// of the physical environment.
//
moduleinterface ITerrainVisualizer extends IVisualizer
{
    parameters:
        @display("i=block/app");
}
