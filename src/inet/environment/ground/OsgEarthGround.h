//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_OSGEARTHGROUND_H
#define __INET_OSGEARTHGROUND_H

#include "inet/environment/contract/IGround.h"

#if defined(WITH_OSGEARTH) && defined(INET_WITH_VISUALIZATIONOSG)
// TODO the visualizers needed only for get the map from SceneOsgEarthVisualizer

#include <osgEarth/ElevationQuery>
#include <osgEarth/MapNode>

#include "inet/common/ModuleRefByPar.h"
#include "inet/common/geometry/common/GeographicCoordinateSystem.h"

namespace inet {

namespace physicalenvironment {

class INET_API OsgEarthGround : public IGround, public Module
{
  protected:
    osgEarth::Map *map = nullptr;
    osgEarth::ElevationQuery *elevationQuery = nullptr;
    ModuleRefByPar<IGeographicCoordinateSystem> coordinateSystem;
    // the extent of the data of the map is not queried, so the coverage is the whole plane
    std::vector<Polygon> coverage = { Polygon({ Coord(-INFINITY, -INFINITY, 0), Coord(INFINITY, -INFINITY, 0), Coord(INFINITY, INFINITY, 0), Coord(-INFINITY, INFINITY, 0) }) };

    virtual void initialize() override;

  public:
    virtual Coord computeGroundProjection(const Coord& position) const override;
    virtual Coord computeGroundNormal(const Coord& position) const override;
    virtual TerrainProfile computeTerrainProfile(const Coord& start, const Coord& end) const override;
    virtual const std::vector<Polygon>& getCoverage() const override { return coverage; }
};

} // namespace physicalenvironment

} // namespace inet

#endif // defined(WITH_OSGEARTH) && defined(INET_WITH_VISUALIZATIONOSG)

#endif

