//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TERRAINPROFILE_H
#define __INET_TERRAINPROFILE_H

#include <vector>

#include "inet/common/INETMath.h"
#include "inet/common/Units.h"

namespace inet {

namespace physicalenvironment {

using namespace units::values;

/**
 * The terrain along the path between two positions, as IGround::computeTerrainProfile()
 * returns it. It is the input of the path loss models that account for the terrain
 * between a transmitter and a receiver.
 *
 * The profile describes the terrain relative to the reference surface of the ground
 * (for a georeferenced ground, the surface of zero altitude), not in scene coordinates.
 * The curvature of the reference surface is therefore not in the elevations: a user of
 * the profile that compares the terrain with a straight line between the two positions
 * applies the curvature itself, from referenceSurfaceRadius.
 */
struct INET_API TerrainProfile
{
    /**
     * One point of the terrain under the path.
     */
    struct INET_API Sample
    {
        /** The distance from the start of the path, measured along the reference surface. */
        m distance = m(NaN);

        /** The height of the terrain above the reference surface. */
        m elevation = m(NaN);
    };

    /**
     * The terrain under the path, in the order of the distance from the start. There are at
     * least two samples: the first one is under the start position at distance 0, the last
     * one is under the end position, and the distances do not decrease. The ground chooses
     * the spacing. The terrain is linear between two consecutive samples.
     */
    std::vector<Sample> samples;

    /**
     * The height of the start position above the terrain under it. A negative value means
     * that the position is below the terrain.
     */
    m startHeight = m(NaN);

    /**
     * The height of the end position above the terrain under it. A negative value means
     * that the position is below the terrain.
     */
    m endHeight = m(NaN);

    /**
     * The radius of the reference surface that the elevations are measured from: the radius
     * of the Earth for a georeferenced ground, and infinity when the reference surface is a plane.
     */
    m referenceSurfaceRadius = m(NaN);
};

} // namespace physicalenvironment

} // namespace inet

#endif

