//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.environment.ground;

import inet.common.Module;
import inet.environment.contract.IGround;

//
// A ground model that takes the terrain from elevation data files. It needs no
// external library, and it works under any user interface.
//
// Two file formats are supported, and the extension of the file name selects
// the format:
//
// - `.hgt`: a tile of the SRTM HGT format. The file name gives the position of
//   the tile, e.g. `N47E019.hgt`, and the size of the file gives its resolution
//   (1 or 3 arc-seconds). Tiles in this format are available for most of the
//   world.
// - `.asc`: an ESRI ASCII grid whose coordinates and cell size are in degrees of
//   longitude and latitude. Other elevation data can be converted to this
//   format, for example with the `gdal_translate` tool of the GDAL library
//   (`-of AAIGrid`).
//
// Several files can be given, for example neighboring tiles. All files are
// loaded during initialization. The data of each file is kept in its own grid
// and at its own resolution; the elevation between the samples of a grid is
// the bilinear interpolation of the four surrounding samples. Asking for the
// ground at a position that no file covers, or where the data has a missing
// sample, is an error.
//
// The module needs a geographic coordinate system module, which converts
// between scene positions and geographic coordinates. The elevations of the
// files are used as altitudes in that coordinate system without any change.
// Note that SRTM elevations are heights above the EGM96 geoid, which differs
// from the WGS84 ellipsoid by a nearly constant offset over a scene. This does
// not matter for the terrain itself, but it matters when the terrain is used
// together with altitudes from another source, such as GNSS tracks.
//
// The terrain profile between two positions follows the straight line between
// them in the scene. It has a sample wherever the path crosses a line of the
// grid, in latitude or in longitude, so a ridge that the samples of the file
// describe has its full height in the profile. It also has a sample for each
// kilometer of the path. A path that crosses the 180 degree meridian is not
// supported.
//
// @see ~FlatGround
//
module ElevationMapGround extends Module like IGround
{
    parameters:
        string coordinateSystemModule = default("coordinateSystem"); // Module path of the geographic coordinate system module
        object elevationFiles = default([]); // The names of the elevation data files (.hgt and .asc), e.g. ["N47E018.hgt", "N47E019.hgt"]; at least one is required
        @class(ElevationMapGround);
}
