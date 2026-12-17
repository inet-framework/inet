//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_ELEVATIONGRID_H
#define __INET_ELEVATIONGRID_H

#include <iostream>
#include <string>
#include <vector>

#include "inet/common/INETDefs.h"
#include "inet/common/Units.h"

namespace inet {

namespace physicalenvironment {

using namespace units::values;

/**
 * A rectangular grid of terrain elevation samples at regular steps of latitude and
 * longitude, as elevation data files store them. The rows run from north to south and
 * the columns from west to east. Each sample is the elevation of one point; between the
 * samples the elevation is the bilinear interpolation of the four surrounding samples.
 * A sample may be missing, which is represented by NaN.
 *
 * The grid keeps the layout of its file: it is not resampled, so a lookup returns the
 * data of the file at its own resolution.
 */
class INET_API ElevationGrid
{
  protected:
    int numRows = 0;
    int numColumns = 0;
    double northLatitude = NaN; // latitude of the first row, in degrees
    double westLongitude = NaN; // longitude of the first column, in degrees
    double latitudeStep = NaN; // distance of two rows, in degrees
    double longitudeStep = NaN; // distance of two columns, in degrees
    std::vector<float> elevations; // in meters, row by row; NaN for a missing sample

  public:
    /**
     * Creates a grid from its samples, which are given row by row, from north to south
     * and from west to east. A missing sample is NaN.
     */
    ElevationGrid(int numRows, int numColumns, deg northLatitude, deg westLongitude, deg latitudeStep, deg longitudeStep, const std::vector<float>& elevations);

    int getNumRows() const { return numRows; }
    int getNumColumns() const { return numColumns; }
    deg getNorthLatitude() const { return deg(northLatitude); }
    deg getSouthLatitude() const { return deg(northLatitude - (numRows - 1) * latitudeStep); }
    deg getWestLongitude() const { return deg(westLongitude); }
    deg getEastLongitude() const { return deg(westLongitude + (numColumns - 1) * longitudeStep); }
    deg getLatitudeStep() const { return deg(latitudeStep); }
    deg getLongitudeStep() const { return deg(longitudeStep); }

    /**
     * Returns true if the point is inside the rectangle of the samples, borders included.
     * A point that a rounding error puts just outside a border counts as being on it.
     */
    bool covers(deg latitude, deg longitude) const;

    /**
     * Returns the elevation at the given point, interpolated between the four surrounding
     * samples. Throws an error if the grid does not cover the point, or if a sample that
     * the interpolation needs is missing.
     */
    m getElevation(deg latitude, deg longitude) const;

    /**
     * Returns the elevation at the given point, interpolated between the four surrounding
     * samples, or NaN if the grid does not cover the point, or if a sample that the
     * interpolation needs is missing.
     */
    m findElevation(deg latitude, deg longitude) const;
};

/**
 * Reads one tile of the SRTM HGT format: 16-bit big-endian signed elevations in meters,
 * row by row from north to south, for a square of one degree by one degree. The tile name
 * gives the south-west corner of the square (e.g. "N47E019", or "S01W002" for latitude -1
 * and longitude -2), and the size of the data gives the resolution: 3601 x 3601 samples
 * (1 arc-second) or 1201 x 1201 samples (3 arc-second). The value -32768 marks a missing
 * sample.
 */
INET_API ElevationGrid readSrtmHgtElevationGrid(std::istream& stream, const std::string& tileName);

/**
 * Reads an ESRI ASCII grid: a header of "ncols", "nrows", "xllcorner" or "xllcenter",
 * "yllcorner" or "yllcenter", "cellsize" and the optional "NODATA_value" (-9999 if
 * absent), followed by the values row by row from north to south. The coordinates and
 * the cell size are in degrees of longitude and latitude. A value belongs to the center
 * of its cell, so with "xllcorner" and "yllcorner" the samples of the grid are half a cell
 * inside the stated corner.
 */
INET_API ElevationGrid readEsriAsciiElevationGrid(std::istream& stream);

} // namespace physicalenvironment

} // namespace inet

#endif

