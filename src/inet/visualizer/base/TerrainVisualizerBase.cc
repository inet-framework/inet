//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/visualizer/base/TerrainVisualizerBase.h"

#include <algorithm>
#include <cmath>

#include "inet/common/ModuleAccess.h"

namespace inet {

namespace visualizer {

using namespace inet::physicalenvironment;

void TerrainVisualizerBase::initialize(int stage)
{
    VisualizerBase::initialize(stage);
    if (!hasGUI()) return;
    if (stage == INITSTAGE_LOCAL) {
        displayTerrain = par("displayTerrain");
        displayHillshading = par("displayHillshading");
        displayContourLines = par("displayContourLines");
        displayCoverage = par("displayCoverage");
        displayLegend = par("displayLegend");
        imageSize = par("imageSize");
        maxImageSize = par("maxImageSize");
        opacity = par("opacity");
        contourLineColor = cFigure::Color(par("contourLineColor"));
        physicalEnvironment = dynamic_cast<IPhysicalEnvironment *>(findModuleByPath(par("physicalEnvironmentModule")));
        if (physicalEnvironment == nullptr)
            throw cRuntimeError("No physical environment module at '%s'", par("physicalEnvironmentModule").stringValue());
        coordinateSystem = findModuleFromPar<IGeographicCoordinateSystem>(par("coordinateSystemModule"), this);
    }
    else if (stage == INITSTAGE_LAST) {
        if (!displayTerrain && !displayContourLines && !displayCoverage)
            return;
        auto ground = physicalEnvironment->getGround();
        if (ground == nullptr)
            throw cRuntimeError("The physical environment has no ground model, so there is no terrain to display");
        Coord areaMin, areaMax;
        computeArea(areaMin, areaMax);
        raster = createTerrainRaster(areaMin, areaMax, computeImageResolution(areaMin, areaMax));
        if (raster.numColumns > maxImageSize || raster.numRows > maxImageSize) {
            if (std::isnan(par("imageResolution").doubleValueInUnit("m")))
                throw cRuntimeError("The image of the terrain would have %d x %d samples, more than maxImageSize = %d along a side: reduce imageSize, or raise maxImageSize", raster.numColumns, raster.numRows, maxImageSize);
            else
                throw cRuntimeError("The image of the terrain would have %d x %d samples at the imageResolution of %g m, more than maxImageSize = %d along a side: increase imageResolution, draw a smaller area (areaMinX, areaMinY, areaMaxX, areaMaxY), or raise maxImageSize",
                        raster.numColumns, raster.numRows, par("imageResolution").doubleValueInUnit("m"), maxImageSize);
        }
        sampleTerrainRaster(raster, ground, coordinateSystem);
        double lowestElevation = NaN;
        double highestElevation = NaN;
        for (size_t i = 0; i < raster.elevations.size(); i++) {
            if (!std::isnan(raster.elevations[i])) {
                lowestElevation = std::isnan(lowestElevation) ? raster.elevations[i] : std::min(lowestElevation, raster.elevations[i]);
                highestElevation = std::isnan(highestElevation) ? raster.elevations[i] : std::max(highestElevation, raster.elevations[i]);
                lowestSceneZ = std::isnan(lowestSceneZ) ? raster.sceneZs[i] : std::min(lowestSceneZ, raster.sceneZs[i]);
            }
        }
        if (std::isnan(lowestElevation))
            throw cRuntimeError("The ground has no data in the area from %s to %s", areaMin.str().c_str(), areaMax.str().c_str());
        double minElevation = par("minElevation").doubleValueInUnit("m");
        double maxElevation = par("maxElevation").doubleValueInUnit("m");
        colorMinElevation = std::isnan(minElevation) ? lowestElevation : minElevation;
        colorMaxElevation = std::isnan(maxElevation) ? highestElevation : maxElevation;
        if (displayContourLines)
            computeContourLevels();
    }
}

void TerrainVisualizerBase::computeArea(Coord& areaMin, Coord& areaMax) const
{
    double sides[4] = { par("areaMinX").doubleValueInUnit("m"), par("areaMinY").doubleValueInUnit("m"), par("areaMaxX").doubleValueInUnit("m"), par("areaMaxY").doubleValueInUnit("m") };
    Coord automaticMin, automaticMax;
    if (std::isnan(sides[0]) || std::isnan(sides[1]) || std::isnan(sides[2]) || std::isnan(sides[3]))
        computeAutomaticArea(automaticMin, automaticMax);
    areaMin = Coord(std::isnan(sides[0]) ? automaticMin.x : sides[0], std::isnan(sides[1]) ? automaticMin.y : sides[1], 0);
    areaMax = Coord(std::isnan(sides[2]) ? automaticMax.x : sides[2], std::isnan(sides[3]) ? automaticMax.y : sides[3], 0);
    if (!(areaMin.x < areaMax.x && areaMin.y < areaMax.y && std::isfinite(areaMin.x) && std::isfinite(areaMin.y) && std::isfinite(areaMax.x) && std::isfinite(areaMax.y)))
        throw cRuntimeError("The area of the terrain to display, from %s to %s, is empty or unbounded: check the areaMinX, areaMinY, areaMaxX and areaMaxY parameters", areaMin.str().c_str(), areaMax.str().c_str());
}

double TerrainVisualizerBase::computeImageResolution(const Coord& areaMin, const Coord& areaMax) const
{
    double resolution = par("imageResolution").doubleValueInUnit("m");
    if (std::isnan(resolution)) {
        if (imageSize < 1)
            throw cRuntimeError("The imageSize parameter must be positive, but it is %d", imageSize);
        return std::max(areaMax.x - areaMin.x, areaMax.y - areaMin.y) / imageSize;
    }
    if (!(resolution > 0))
        throw cRuntimeError("The imageResolution parameter must be positive, but it is %g m", resolution);
    return resolution;
}

void TerrainVisualizerBase::computeAutomaticArea(Coord& areaMin, Coord& areaMax) const
{
    areaMin = Coord(INFINITY, INFINITY, 0);
    areaMax = Coord(-INFINITY, -INFINITY, 0);
    for (auto& region : physicalEnvironment->getGround()->getCoverage()) {
        for (auto& point : region.getPoints()) {
            areaMin.x = std::min(areaMin.x, point.x);
            areaMin.y = std::min(areaMin.y, point.y);
            areaMax.x = std::max(areaMax.x, point.x);
            areaMax.y = std::max(areaMax.y, point.y);
        }
    }
    if (std::isfinite(areaMin.x) && std::isfinite(areaMin.y) && std::isfinite(areaMax.x) && std::isfinite(areaMax.y))
        return;
    // a ground without bounds: draw the space of the physical environment
    const Coord& spaceMin = physicalEnvironment->getSpaceMin();
    const Coord& spaceMax = physicalEnvironment->getSpaceMax();
    if (!(std::isfinite(spaceMin.x) && std::isfinite(spaceMin.y) && std::isfinite(spaceMax.x) && std::isfinite(spaceMax.y) && spaceMin.x < spaceMax.x && spaceMin.y < spaceMax.y))
        throw cRuntimeError("The ground has no bounds, and the space of the physical environment is not bounded either, so the area of the terrain to display is unknown: set the spaceMinX, spaceMinY, spaceMaxX and spaceMaxY parameters of the physical environment, or the areaMinX, areaMinY, areaMaxX and areaMaxY parameters of the visualizer");
    areaMin = Coord(spaceMin.x, spaceMin.y, 0);
    areaMax = Coord(spaceMax.x, spaceMax.y, 0);
}

void TerrainVisualizerBase::computeContourLevels()
{
    double interval = par("contourInterval").doubleValueInUnit("m");
    double lowestElevation = INFINITY;
    double highestElevation = -INFINITY;
    for (double elevation : raster.elevations) {
        if (!std::isnan(elevation)) {
            lowestElevation = std::min(lowestElevation, elevation);
            highestElevation = std::max(highestElevation, elevation);
        }
    }
    if (std::isnan(interval))
        interval = computeContourInterval(lowestElevation, highestElevation);
    else if (!(interval > 0))
        throw cRuntimeError("The contour interval must be positive, but it is %g m", interval);
    if (std::isnan(interval))
        return; // the terrain is level
    for (double k = std::ceil(lowestElevation / interval); k * interval <= highestElevation; k++) {
        ContourLevel level;
        level.elevation = k * interval;
        level.isIndex = std::fmod(std::fabs(k), 5) == 0;
        level.lines = computeContourLines(raster, level.elevation);
        contourLevels.push_back(level);
    }
}

} // namespace visualizer

} // namespace inet
