//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_IGROUND_H
#define __INET_IGROUND_H

#include <vector>

#include "inet/common/geometry/common/Coord.h"
#include "inet/common/geometry/object/Polygon.h"
#include "inet/environment/contract/TerrainProfile.h"

namespace inet {

namespace physicalenvironment {

class INET_API IGround
{
  public:
    /**
     * Returns a point on the ground "underneath" (or above) the given position.
     * The projection might alter only the Z coordinate in simple cases, or it might
     * alter all coordinates in case of a large scene on a globe model, or a scene
     * placed at an angle above the ground (using a IGeographicCoordinateSystem).
     * Where the ground has no data (see getCoverage()), all components of the result
     * are NaN.
     */
    virtual Coord computeGroundProjection(const Coord& position) const = 0;

    /**
     * Returns a unit length vector that is locally perpendicular to the ground at "position",
     * pointing up. Where the ground has no data (see getCoverage()), or if such vector
     * cannot be determined, all components of the result are NaN.
     * The point given by "position" does not have to be on the ground. If necessary, it is
     * first projected to the ground internally by the implementation.
     */
    virtual Coord computeGroundNormal(const Coord& position) const = 0;

    /**
     * Returns the terrain under the straight line from "start" to "end": samples of the
     * distance along the ground and of the terrain elevation, the heights of the two
     * positions above the terrain, and the radius of the surface that the elevations are
     * measured from. See TerrainProfile for the exact meaning of each of them. Neither
     * position has to be on the ground; a position below the terrain is reported with a
     * negative height. A ground that cannot supply the terrain between two positions
     * throws an error.
     */
    virtual TerrainProfile computeTerrainProfile(const Coord& start, const Coord& end) const = 0;

    /**
     * Returns the regions where the ground may have data, as polygons in the x-y plane of
     * the scene; the z coordinates of their points are 0. Outside all regions, the ground
     * has no data. Inside a region, it may still lack data at some points, such as the
     * missing samples of an elevation file. A ground without bounds returns one rectangle
     * whose corners have infinite x and y coordinates. The edges of the regions are subject
     * to rounding errors, so a position near an edge may fall on either side of it; a caller
     * that samples the ground there checks for the NaN results of computeGroundProjection()
     * and computeGroundNormal(), which tell exactly where the ground has data.
     */
    virtual const std::vector<Polygon>& getCoverage() const = 0;
};

} // namespace physicalenvironment

} // namespace inet

#endif

