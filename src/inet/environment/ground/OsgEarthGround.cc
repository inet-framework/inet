//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/environment/ground/OsgEarthGround.h"

#if defined(WITH_OSGEARTH) && defined(INET_WITH_VISUALIZATIONOSG)
// TODO the visualizers needed only for get the map from SceneOsgEarthVisualizer

#include "inet/common/ModuleAccess.h"
#include "inet/common/geometry/common/GeographicCoordinateSystem.h"
#include "inet/visualizer/osg/scene/SceneOsgEarthVisualizer.h"

namespace inet {

using namespace visualizer;

namespace physicalenvironment {

Define_Module(OsgEarthGround);

void OsgEarthGround::initialize()
{
    auto sceneVisualizer = getModuleFromPar<SceneOsgEarthVisualizer>(par("osgEarthSceneVisualizerModule"), this);
    map = sceneVisualizer->getMapNode()->getMap();
    elevationQuery = new osgEarth::ElevationQuery(map);
    coordinateSystem.reference(this, "coordinateSystemModule", true);
}

Coord OsgEarthGround::computeGroundProjection(const Coord& position) const
{
    double elevation = 0;
    auto geoCoord = coordinateSystem->computeGeographicCoordinate(position);
    bool success = elevationQuery->getElevation(osgEarth::GeoPoint(map->getSRS(), geoCoord.longitude.get<deg>(), geoCoord.latitude.get<deg>()), elevation);
    if (!success)
        return Coord::NIL; // the map has no elevation data there
    geoCoord.altitude = m(elevation);
    return coordinateSystem->computeSceneCoordinate(geoCoord);
}

Coord OsgEarthGround::computeGroundNormal(const Coord& position) const
{
    // we take 3 samples, one at position, and 2 at a distance from it in different directions
    // then compute a cross product to get the normal

    // ??? Make this configurable somehow?
    double distance = 1; // how far the other samples are from the center one, in meters.

    Coord A = computeGroundProjection(position);
    Coord B = computeGroundProjection(position + Coord(distance, 0, 0));
    Coord C = computeGroundProjection(position + Coord(0, distance, 0));

    Coord V1 = B - A;
    Coord V2 = C - A;

    Coord normal = V1 % V2;
    normal.normalize();

    return normal;
}

TerrainProfile OsgEarthGround::computeTerrainProfile(const Coord& start, const Coord& end) const
{
    throw cRuntimeError("OsgEarthGround cannot supply terrain profiles");
}

} // namespace physicalenvironment

} // namespace inet

#endif // defined(WITH_OSGEARTH) && defined(INET_WITH_VISUALIZATIONOSG)

