//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.visualizer.base;

//
// This is a base module for terrain visualizer simple modules. It draws the ground of the
// physical environment: an image of the terrain in colors by elevation, optionally shaded
// by the slope of the ground, contour lines with their elevations, the outline of each
// region where the ground has data, and a scale of the colors.
//
// The visualizer samples the ground once, at the last initialization stage, on a grid of
// the area that it draws. The area is the bounding box of the coverage of the ground (see
// IGround::getCoverage()). For a ground without bounds, such as FlatGround, it is the space
// of the physical environment, which must then be bounded. The parameters `areaMinX`,
// `areaMinY`, `areaMaxX` and `areaMaxY` replace a side of this area each. A sample where the
// ground has no data is transparent; an area without any data is an error.
//
// The samples are `imageResolution` apart, or, by default, `imageSize` samples fill the
// longer side of the area. An image of more than `maxImageSize` samples along a side is an
// error, because sampling it would take long at the start of every run with a GUI.
//
// The elevation that the colors and the contour lines show is the altitude of the ground,
// if a geographic coordinate system exists, and its scene z coordinate otherwise. Under
// Wgs84AnchoredGeographicCoordinateSystem the two differ by the curvature of the Earth.
//
// The visualizer only reads the ground; it does not change the simulation.
//
// @see ~TerrainCanvasVisualizer, ~ElevationMapGround, ~ITerrainVisualizer
//
simple TerrainVisualizerBase extends VisualizerBase
{
    parameters:
        string physicalEnvironmentModule = default("physicalEnvironment"); // The physical environment module whose ground is displayed, refers to a top-level submodule by default
        string coordinateSystemModule = default("coordinateSystem"); // The geographic coordinate system module; optional, without it the elevations are scene z coordinates

        bool displayTerrain = default(true); // Draw the terrain as an image of colors by elevation
        bool displayHillshading = default(true); // Shade the image by the slope of the ground, lit from the top left of the canvas
        bool displayContourLines = default(true); // Draw contour lines, with every fifth line thicker and labeled with its elevation
        bool displayCoverage = default(true); // Draw the outline of each region where the ground has data
        bool displayLegend = default(true); // Draw the scale of the colors next to the image

        double areaMinX @unit(m) = default(nan m); // The west side of the area to draw, as a scene x coordinate; NaN means the side of the automatic area
        double areaMinY @unit(m) = default(nan m); // The north side of the area to draw, as a scene y coordinate; NaN means the side of the automatic area
        double areaMaxX @unit(m) = default(nan m); // The east side of the area to draw, as a scene x coordinate; NaN means the side of the automatic area
        double areaMaxY @unit(m) = default(nan m); // The south side of the area to draw, as a scene y coordinate; NaN means the side of the automatic area
        double imageResolution @unit(m) = default(nan m); // The distance of two samples; NaN means the distance that gives imageSize samples along the longer side of the area
        int imageSize = default(512); // The number of samples along the longer side of the area, if imageResolution is NaN
        int maxImageSize = default(2048); // The largest number of samples along a side of the image; more is an error
        double minElevation @unit(m) = default(nan m); // The elevation of the first color of the scale; NaN means the lowest sample
        double maxElevation @unit(m) = default(nan m); // The elevation of the last color of the scale; NaN means the highest sample
        double opacity = default(1); // The opacity of the image, between 0 and 1
        double contourInterval @unit(m) = default(nan m); // The elevation between two contour lines; NaN means an interval that gives about ten lines
        string contourLineColor = default("#6b4a2b"); // The color of the contour lines

        @class(-);
}
