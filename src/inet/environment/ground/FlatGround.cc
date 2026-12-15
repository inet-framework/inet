//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/environment/ground/FlatGround.h"

namespace inet {

namespace physicalenvironment {

Define_Module(FlatGround);

void FlatGround::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL)
        elevation = par("elevation");
}

Coord FlatGround::computeGroundProjection(const Coord& position) const
{
    return Coord(position.x, position.y, elevation);
}

Coord FlatGround::computeGroundNormal(const Coord& position) const
{
    return Coord(0, 0, 1);
}

TerrainProfile FlatGround::computeTerrainProfile(const Coord& start, const Coord& end) const
{
    // a plane is described by its two end points, and it is its own reference surface
    TerrainProfile profile;
    double distance = Coord(end.x - start.x, end.y - start.y, 0).length();
    profile.samples.push_back({ m(0), m(elevation) });
    profile.samples.push_back({ m(distance), m(elevation) });
    profile.startHeight = m(start.z - elevation);
    profile.endHeight = m(end.z - elevation);
    profile.referenceSurfaceRadius = m(INFINITY);
    return profile;
}

} // namespace physicalenvironment

} // namespace inet

