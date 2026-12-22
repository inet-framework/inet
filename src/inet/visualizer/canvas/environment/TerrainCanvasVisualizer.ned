//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.visualizer.canvas.environment;

import inet.visualizer.base.TerrainVisualizerBase;
import inet.visualizer.contract.ITerrainVisualizer;

//
// This module draws the terrain on the 2D canvas, under the network. See the base module
// for what it draws.
//
// The image, the contour lines and the outlines of the coverage are drawn like a map: in
// one horizontal plane, at the height of the lowest sample. In the default top view the
// height does not show. In a tilted view (see the `viewAngle` parameter of
// ~SceneCanvasVisualizer) the map tilts as a whole, so its parts stay in register, while
// the network nodes are drawn at their own heights: a node on a hill appears above the map
// and shifted from its place on it. The figures follow a change of the view during the
// simulation.
//
// @see ~TerrainVisualizerBase, ~IntegratedCanvasVisualizer
//
simple TerrainCanvasVisualizer extends TerrainVisualizerBase like ITerrainVisualizer
{
    parameters:
        double zIndex = default(-8); // Determines the drawing order of figures relative to other visualizers; above the map of GeoMapCanvasVisualizer, below the physical objects
        @class(TerrainCanvasVisualizer);
}
