//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/environment/ground/ElevationMapGround.h"

#include <algorithm>
#include <cmath>
#include <fstream>

#include "inet/common/geometry/common/Wgs84.h"

namespace inet {

namespace physicalenvironment {

Define_Module(ElevationMapGround);

// The profile follows the straight scene line. Points of that line are converted to
// geographic coordinates at this spacing, and the profile is a straight line in latitude
// and longitude between them. The deviation from the exact track grows with the square
// of the spacing; at 1 km it is a few centimeters in the middle latitudes.
static const double WAYPOINT_SPACING = 1000; // in meters

// Two samples of a profile are at least this far apart, as a fraction of the distance of
// two waypoints (so about 1 mm). Where a path goes through a node of the grid, or touches
// a grid line without crossing it, rounding errors would otherwise give several samples
// for one point.
static const double MIN_SAMPLE_STEP = 1e-6;

static bool endsWith(const std::string& text, const char *suffix)
{
    std::string s(suffix);
    return text.size() >= s.size() && text.compare(text.size() - s.size(), s.size(), s) == 0;
}

void ElevationMapGround::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        coordinateSystem.reference(this, "coordinateSystemModule", true);
        auto elevationFiles = check_and_cast<cValueArray *>(par("elevationFiles").objectValue());
        if (elevationFiles->size() == 0)
            throw cRuntimeError("No elevation data files are given in the elevationFiles parameter");
        for (int i = 0; i < elevationFiles->size(); i++)
            loadElevationFile(elevationFiles->get(i).stdstringValue());
    }
    else if (stage == INITSTAGE_PHYSICAL_ENVIRONMENT)
        // the coordinate system is initialized in the local stage
        computeCoverage();
}

void ElevationMapGround::computeCoverage()
{
    for (auto& grid : grids) {
        // the corners in the order north-west, north-east, south-east, south-west
        GeoCoord corners[4] = {
            GeoCoord(grid.getNorthLatitude(), grid.getWestLongitude(), m(0)),
            GeoCoord(grid.getNorthLatitude(), grid.getEastLongitude(), m(0)),
            GeoCoord(grid.getSouthLatitude(), grid.getEastLongitude(), m(0)),
            GeoCoord(grid.getSouthLatitude(), grid.getWestLongitude(), m(0)),
        };
        // the points of an edge are at most one waypoint spacing apart, so that the polygon
        // follows an edge that the coordinate system curves
        std::vector<Coord> points;
        for (int i = 0; i < 4; i++) {
            const GeoCoord& from = corners[i];
            const GeoCoord& to = corners[(i + 1) % 4];
            double length = coordinateSystem->computeSceneCoordinate(from).distance(coordinateSystem->computeSceneCoordinate(to));
            int numSteps = std::max(1, (int)std::ceil(length / WAYPOINT_SPACING));
            for (int k = 0; k < numSteps; k++) {
                double fraction = (double)k / numSteps;
                GeoCoord point(from.latitude + (to.latitude - from.latitude) * fraction, from.longitude + (to.longitude - from.longitude) * fraction, m(0));
                Coord scenePoint = coordinateSystem->computeSceneCoordinate(point);
                points.push_back(Coord(scenePoint.x, scenePoint.y, 0));
            }
        }
        coverage.push_back(Polygon(points));
    }
}

const std::vector<Polygon>& ElevationMapGround::getCoverage() const
{
    if (coverage.empty())
        throw cRuntimeError("The coverage of the ground is not known before the initialization stage of the physical environment");
    return coverage;
}

void ElevationMapGround::loadElevationFile(const std::string& fileName)
{
    if (endsWith(fileName, ".hgt")) {
        size_t nameStart = fileName.find_last_of("/\\");
        nameStart = nameStart == std::string::npos ? 0 : nameStart + 1;
        std::string tileName = fileName.substr(nameStart, fileName.size() - nameStart - 4);
        std::ifstream stream(fileName, std::ios::binary);
        if (!stream)
            throw cRuntimeError("Cannot open elevation data file '%s'", fileName.c_str());
        grids.push_back(readSrtmHgtElevationGrid(stream, tileName));
    }
    else if (endsWith(fileName, ".asc")) {
        std::ifstream stream(fileName);
        if (!stream)
            throw cRuntimeError("Cannot open elevation data file '%s'", fileName.c_str());
        grids.push_back(readEsriAsciiElevationGrid(stream));
    }
    else
        throw cRuntimeError("Unknown format of elevation data file '%s': the supported extensions are .hgt (SRTM HGT) and .asc (ESRI ASCII grid)", fileName.c_str());
}

const ElevationGrid *ElevationMapGround::findGrid(deg latitude, deg longitude) const
{
    for (auto& grid : grids)
        if (grid.covers(latitude, longitude))
            return &grid;
    return nullptr;
}

const ElevationGrid& ElevationMapGround::getGrid(deg latitude, deg longitude) const
{
    if (auto grid = findGrid(latitude, longitude))
        return *grid;
    throw cRuntimeError("No elevation data file covers latitude %.9g deg, longitude %.9g deg", latitude.get<deg>(), longitude.get<deg>());
}

m ElevationMapGround::findElevation(deg latitude, deg longitude) const
{
    // a point on the border of two grids may have data in the second one only, if the first
    // one has a missing sample there
    for (auto& grid : grids) {
        m elevation = grid.findElevation(latitude, longitude);
        if (!std::isnan(elevation.get<m>()))
            return elevation;
    }
    return m(NaN);
}

Coord ElevationMapGround::computeGroundProjection(const Coord& position) const
{
    auto geographicPosition = coordinateSystem->computeGeographicCoordinate(position);
    geographicPosition.altitude = findElevation(geographicPosition.latitude, geographicPosition.longitude);
    if (std::isnan(geographicPosition.altitude.get<m>()))
        return Coord::NIL;
    return coordinateSystem->computeSceneCoordinate(geographicPosition);
}

Coord ElevationMapGround::computeGroundNormal(const Coord& position) const
{
    // The normal is perpendicular to the lines from the ground point to two neighbors, one
    // cell to the east (or west) and one cell to the north (or south) of it.
    auto center = coordinateSystem->computeGeographicCoordinate(position);
    center.altitude = findElevation(center.latitude, center.longitude);
    if (std::isnan(center.altitude.get<m>()))
        return Coord::NIL;
    auto& grid = *findGrid(center.latitude, center.longitude);
    auto getNeighbor = [&] (deg latitudeStep, deg longitudeStep) {
        bool forward = false;
        for (auto& g : grids)
            if (g.covers(center.latitude + latitudeStep, center.longitude + longitudeStep))
                forward = true;
        deg latitude = forward ? center.latitude + latitudeStep : center.latitude - latitudeStep;
        deg longitude = forward ? center.longitude + longitudeStep : center.longitude - longitudeStep;
        return coordinateSystem->computeSceneCoordinate(GeoCoord(latitude, longitude, findElevation(latitude, longitude)));
    };
    Coord a = coordinateSystem->computeSceneCoordinate(center);
    Coord b = getNeighbor(deg(0), grid.getLongitudeStep());
    Coord c = getNeighbor(grid.getLatitudeStep(), deg(0));
    // a neighbor without data leaves the slope in its direction unknown
    if (b.isUnspecified() || c.isUnspecified())
        return Coord::NIL;
    Coord normal = (b - a) % (c - a);
    normal.normalize();
    // The cross product points up or down, depending on which neighbors were used and on
    // the handedness of the scene; "up" is the direction of increasing altitude.
    Coord up = coordinateSystem->computeSceneCoordinate(GeoCoord(center.latitude, center.longitude, center.altitude + m(1))) - a;
    return normal * up < 0 ? normal * -1 : normal;
}

// Adds the fractions of the way from 'start' to 'end' at which a coordinate that changes
// linearly between the two is on a grid line, where the grid lines are at origin + k * step.
static void addGridLineCrossings(std::vector<double>& fractions, double start, double end, double origin, double step)
{
    if (start == end)
        return;
    double low = std::min(start, end);
    double high = std::max(start, end);
    for (double k = std::floor((low - origin) / step) + 1; origin + k * step < high; k++)
        fractions.push_back((origin + k * step - start) / (end - start));
}

// Returns the fraction of the way from 'start' to 'end' at which a coordinate that changes
// linearly between the two leaves the interval from 'low' to 'high'; infinity if it does
// not change.
static double computeExitFraction(double start, double end, double low, double high)
{
    if (end > start)
        return (high - start) / (end - start);
    else if (end < start)
        return (low - start) / (end - start);
    else
        return INFINITY;
}

TerrainProfile ElevationMapGround::computeTerrainProfile(const Coord& start, const Coord& end) const
{
    auto geographicStart = coordinateSystem->computeGeographicCoordinate(start);
    auto geographicEnd = coordinateSystem->computeGeographicCoordinate(end);
    const ElevationGrid *grid = &getGrid(geographicStart.latitude, geographicStart.longitude);
    TerrainProfile profile;
    int numSegments = std::max(1, (int)std::ceil(start.distance(end) / WAYPOINT_SPACING));
    double distance = 0;
    std::vector<double> fractions;
    GeoCoord segmentStart = geographicStart;
    for (int i = 1; i <= numSegments; i++) {
        GeoCoord segmentEnd = i == numSegments ? geographicEnd : coordinateSystem->computeGeographicCoordinate(start + (end - start) * ((double)i / numSegments));
        double segmentLength = wgs84::greatCircleDistance(segmentStart, segmentEnd);
        double startLatitude = segmentStart.latitude.get<deg>();
        double startLongitude = segmentStart.longitude.get<deg>();
        double endLatitude = segmentEnd.latitude.get<deg>();
        double endLongitude = segmentEnd.longitude.get<deg>();
        auto getLatitude = [&] (double fraction) { return deg(startLatitude + (endLatitude - startLatitude) * fraction); };
        auto getLongitude = [&] (double fraction) { return deg(startLongitude + (endLongitude - startLongitude) * fraction); };
        if (!grid->covers(segmentStart.latitude, segmentStart.longitude))
            grid = &getGrid(segmentStart.latitude, segmentStart.longitude);
        // The interpolated surface of a grid has a break only at the lines of the grid. So
        // the samples of a segment are its start and the points where it crosses a line of
        // the grid that it is in; between two of them the surface is the bilinear patch of
        // one cell, which is close to a straight line. Where the segment leaves a grid, it
        // continues with the lines of the grid that it enters, which may have another cell
        // size or offset.
        double previousFraction = -1;
        for (double from = 0; ; ) {
            double exit = std::min(computeExitFraction(startLongitude, endLongitude, grid->getWestLongitude().get<deg>(), grid->getEastLongitude().get<deg>()),
                                   computeExitFraction(startLatitude, endLatitude, grid->getSouthLatitude().get<deg>(), grid->getNorthLatitude().get<deg>()));
            // a start on the border, which the grid covers within its tolerance, can give an
            // exit just before it
            exit = std::max(exit, from);
            const ElevationGrid *nextGrid = nullptr;
            if (exit < 1) {
                double beyond = exit + MIN_SAMPLE_STEP;
                nextGrid = findGrid(getLatitude(beyond), getLongitude(beyond));
                // where no file continues, the samples keep the lines of this grid, and the
                // lookup of the first one that no file covers reports the error
                if (nextGrid == nullptr || nextGrid == grid)
                    exit = INFINITY;
            }
            fractions.clear();
            fractions.push_back(from);
            addGridLineCrossings(fractions, startLongitude, endLongitude, grid->getWestLongitude().get<deg>(), grid->getLongitudeStep().get<deg>());
            addGridLineCrossings(fractions, startLatitude, endLatitude, grid->getNorthLatitude().get<deg>(), grid->getLatitudeStep().get<deg>());
            std::sort(fractions.begin(), fractions.end());
            for (double fraction : fractions) {
                // the samples beyond the exit come from the lines of the next grid; the end
                // of the segment is the start of the next one, or the end of the path
                if (fraction < from || fraction >= exit || fraction - previousFraction < MIN_SAMPLE_STEP || fraction > 1 - MIN_SAMPLE_STEP)
                    continue;
                previousFraction = fraction;
                deg latitude = getLatitude(fraction);
                deg longitude = getLongitude(fraction);
                auto& sampleGrid = grid->covers(latitude, longitude) ? *grid : getGrid(latitude, longitude);
                profile.samples.push_back({ m(distance + segmentLength * fraction), sampleGrid.getElevation(latitude, longitude) });
            }
            if (exit >= 1)
                break;
            grid = nextGrid;
            from = exit;
        }
        distance += segmentLength;
        segmentStart = segmentEnd;
    }
    auto& endGrid = grid->covers(geographicEnd.latitude, geographicEnd.longitude) ? *grid : getGrid(geographicEnd.latitude, geographicEnd.longitude);
    profile.samples.push_back({ m(distance), endGrid.getElevation(geographicEnd.latitude, geographicEnd.longitude) });
    profile.startHeight = geographicStart.altitude - profile.samples.front().elevation;
    profile.endHeight = geographicEnd.altitude - profile.samples.back().elevation;
    profile.referenceSurfaceRadius = m(wgs84::MEAN_RADIUS);
    return profile;
}

} // namespace physicalenvironment

} // namespace inet

