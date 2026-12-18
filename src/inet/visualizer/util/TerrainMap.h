//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TERRAINMAP_H
#define __INET_TERRAINMAP_H

#include <vector>

#include "inet/common/geometry/common/Coord.h"
#include "inet/common/geometry/common/GeographicCoordinateSystem.h"
#include "inet/environment/contract/IGround.h"

namespace inet {

namespace visualizer {

/**
 * The elevations of a ground, sampled on a regular grid of the x-y plane of the scene.
 * The samples are at the centers of the cells of a rectangular area, so that a sample
 * belongs to one pixel of an image of the area. A sample where the ground has no data
 * is NaN.
 */
class INET_API TerrainRaster
{
  public:
    int numColumns = 0; // along the x axis
    int numRows = 0; // along the y axis
    Coord areaMin; // the corner of the area with the smallest x and y; z is 0
    double stepX = NaN; // the distance of two columns, in meters
    double stepY = NaN; // the distance of two rows, in meters
    std::vector<double> elevations; // the elevation of each sample, in meters, row by row
    std::vector<double> sceneZs; // the scene z coordinate of the ground at each sample, row by row

  public:
    double getElevation(int column, int row) const { return elevations[(size_t)row * numColumns + column]; }
    double getSceneZ(int column, int row) const { return sceneZs[(size_t)row * numColumns + column]; }
    double getX(double column) const { return areaMin.x + (column + 0.5) * stepX; }
    double getY(double row) const { return areaMin.y + (row + 0.5) * stepY; }
    Coord getAreaMax() const { return Coord(areaMin.x + numColumns * stepX, areaMin.y + numRows * stepY, 0); }
};

/**
 * Returns a raster of the given area without samples: the number of columns and rows and
 * their distances. The cells are about 'step' meters wide and high; their size is adjusted
 * so that a whole number of them fills the area. The area must be bounded and not empty.
 */
INET_API TerrainRaster createTerrainRaster(const Coord& areaMin, const Coord& areaMax, double step);

/**
 * Samples the ground at the centers of the cells of the raster. The elevation of a sample
 * is the altitude of the ground if a coordinate system is given, and its scene z coordinate
 * otherwise.
 */
INET_API void sampleTerrainRaster(TerrainRaster& raster, const physicalenvironment::IGround *ground, const IGeographicCoordinateSystem *coordinateSystem);

/**
 * Returns the parts of the outline of a polygon that lie in the given rectangle of the x-y
 * plane, as polylines; the z coordinates are 0. The edges of the rectangle are not added:
 * where the polygon extends beyond the rectangle, its outline is cut, not closed. A polygon
 * that lies entirely in the rectangle gives one closed polyline, which ends at its start.
 */
INET_API std::vector<std::vector<Coord>> clipOutline(const std::vector<Coord>& polygon, const Coord& areaMin, const Coord& areaMax);

/**
 * Returns the contour lines of the elevations of the raster at the given level, as
 * polylines of scene positions. A position is on the straight line between two neighboring
 * samples, at the elevation of the level; its z coordinate is the scene z of the ground
 * there. A cell with a sample without data has no contour line. A closed line starts and
 * ends at the same position.
 */
INET_API std::vector<std::vector<Coord>> computeContourLines(const TerrainRaster& raster, double level);

/**
 * Returns an interval of contour lines that gives about ten lines between the two
 * elevations: 1, 2 or 5 times a power of ten. Returns NaN if the elevations are equal.
 */
INET_API double computeContourInterval(double minElevation, double maxElevation);

/**
 * Returns the color of the given elevation on a scale of hypsometric tints, from green at
 * the minimum through tan and brown to white at the maximum. An elevation outside the
 * range gets the color of the nearer end.
 */
INET_API cFigure::Color computeTerrainColor(double elevation, double minElevation, double maxElevation);

/**
 * Returns the brightness factor of a sample of the raster under a light from the
 * direction of negative x and negative y, 45 degrees above the horizon: 1 for level ground,
 * more than 1 for a slope that faces the light, and less for one that faces away. The slope
 * comes from the neighbors of the sample; it is 1 where the slope is unknown.
 */
INET_API double computeHillshade(const TerrainRaster& raster, int column, int row);

} // namespace visualizer

} // namespace inet

#endif
