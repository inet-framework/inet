//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/visualizer/util/TerrainMap.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <unordered_map>

namespace inet {

namespace visualizer {

using namespace inet::physicalenvironment;

TerrainRaster createTerrainRaster(const Coord& areaMin, const Coord& areaMax, double step)
{
    double width = areaMax.x - areaMin.x;
    double height = areaMax.y - areaMin.y;
    if (!(width > 0 && height > 0 && std::isfinite(width) && std::isfinite(height)))
        throw cRuntimeError("Cannot sample the terrain in the area from %s to %s: it is empty or unbounded", areaMin.str().c_str(), areaMax.str().c_str());
    if (!(step > 0 && std::isfinite(step)))
        throw cRuntimeError("Cannot sample the terrain with samples %g m apart", step);
    TerrainRaster raster;
    double numColumns = std::max(1.0, std::round(width / step));
    double numRows = std::max(1.0, std::round(height / step));
    if (numColumns > INT_MAX || numRows > INT_MAX)
        throw cRuntimeError("Cannot sample the terrain in the area from %s to %s with samples %g m apart: too many samples", areaMin.str().c_str(), areaMax.str().c_str(), step);
    raster.numColumns = (int)numColumns;
    raster.numRows = (int)numRows;
    raster.areaMin = Coord(areaMin.x, areaMin.y, 0);
    raster.stepX = width / raster.numColumns;
    raster.stepY = height / raster.numRows;
    return raster;
}

void sampleTerrainRaster(TerrainRaster& raster, const IGround *ground, const IGeographicCoordinateSystem *coordinateSystem)
{
    size_t numSamples = (size_t)raster.numColumns * raster.numRows;
    raster.elevations.clear();
    raster.sceneZs.clear();
    raster.elevations.reserve(numSamples);
    raster.sceneZs.reserve(numSamples);
    for (int row = 0; row < raster.numRows; row++) {
        for (int column = 0; column < raster.numColumns; column++) {
            Coord groundPosition = ground->computeGroundProjection(Coord(raster.getX(column), raster.getY(row), 0));
            if (std::isnan(groundPosition.z)) {
                raster.elevations.push_back(NaN);
                raster.sceneZs.push_back(NaN);
            }
            else {
                raster.elevations.push_back(coordinateSystem != nullptr ? coordinateSystem->computeGeographicCoordinate(groundPosition).altitude.get<m>() : groundPosition.z);
                raster.sceneZs.push_back(groundPosition.z);
            }
        }
    }
}

/**
 * Clips the segment from p to q to the rectangle (Liang-Barsky). Returns false if no part
 * of it is in the rectangle; otherwise the part is from p + t0 * (q - p) to p + t1 * (q - p).
 */
static bool clipSegment(const Coord& p, const Coord& q, const Coord& areaMin, const Coord& areaMax, double& t0, double& t1)
{
    t0 = 0;
    t1 = 1;
    double dx = q.x - p.x;
    double dy = q.y - p.y;
    double ps[4] = { -dx, dx, -dy, dy };
    double qs[4] = { p.x - areaMin.x, areaMax.x - p.x, p.y - areaMin.y, areaMax.y - p.y };
    for (int i = 0; i < 4; i++) {
        if (ps[i] == 0) {
            if (qs[i] < 0)
                return false; // parallel to this edge, and outside of it
        }
        else {
            double t = qs[i] / ps[i];
            if (ps[i] < 0)
                t0 = std::max(t0, t);
            else
                t1 = std::min(t1, t);
        }
    }
    return t0 < t1; // a single point is not a part of the segment worth drawing
}

std::vector<std::vector<Coord>> clipOutline(const std::vector<Coord>& polygon, const Coord& areaMin, const Coord& areaMax)
{
    std::vector<std::vector<Coord>> polylines;
    size_t numPoints = polygon.size();
    if (numPoints < 2)
        return polylines;
    // the end points themselves for t = 0 and t = 1, so that a closed outline ends exactly at its start
    auto toPlane = [] (const Coord& p, const Coord& q, double t) {
        return t == 0 ? Coord(p.x, p.y, 0) : t == 1 ? Coord(q.x, q.y, 0) : Coord(p.x + t * (q.x - p.x), p.y + t * (q.y - p.y), 0);
    };
    std::vector<Coord> current; // the polyline that the last clipped edge continues
    for (size_t i = 0; i < numPoints; i++) {
        const Coord& p = polygon[i];
        const Coord& q = polygon[(i + 1) % numPoints];
        double t0, t1;
        if (!clipSegment(p, q, areaMin, areaMax, t0, t1)) {
            if (!current.empty())
                polylines.push_back(current);
            current.clear();
            continue;
        }
        Coord start = toPlane(p, q, t0);
        Coord end = toPlane(p, q, t1);
        if (current.empty() || t0 > 0) {
            // the edge enters the rectangle, or nothing is continued
            if (!current.empty())
                polylines.push_back(current);
            current = { start };
        }
        current.push_back(end);
        if (t1 < 1) {
            // the edge leaves the rectangle
            polylines.push_back(current);
            current.clear();
        }
    }
    if (!current.empty()) {
        // the last polyline continues into the first one if the first edge started inside
        if (!polylines.empty() && polylines.front().front() == current.back()) {
            current.insert(current.end(), polylines.front().begin() + 1, polylines.front().end());
            polylines.front() = current;
        }
        else
            polylines.push_back(current);
    }
    return polylines;
}

std::vector<std::vector<Coord>> computeContourLines(const TerrainRaster& raster, double level)
{
    // A crossing of the level is on an edge between two neighboring samples. An edge is
    // identified by its first sample and its direction: 2 * index for the edge to the next
    // column, 2 * index + 1 for the edge to the next row.
    auto horizontalEdge = [&] (int column, int row) { return 2 * (row * raster.numColumns + column); };
    auto verticalEdge = [&] (int column, int row) { return 2 * (row * raster.numColumns + column) + 1; };
    std::unordered_map<int, Coord> crossings;
    auto addCrossing = [&] (int edge, int column1, int row1, int column2, int row2) {
        if (crossings.find(edge) != crossings.end())
            return;
        double elevation1 = raster.getElevation(column1, row1);
        double elevation2 = raster.getElevation(column2, row2);
        double fraction = (level - elevation1) / (elevation2 - elevation1);
        double z1 = raster.getSceneZ(column1, row1);
        double z2 = raster.getSceneZ(column2, row2);
        crossings[edge] = Coord(raster.getX(column1 + (column2 - column1) * fraction), raster.getY(row1 + (row2 - row1) * fraction), z1 + (z2 - z1) * fraction);
    };
    // marching squares: each cell gives zero, one or two segments between crossings
    std::vector<std::pair<int, int>> segments;
    for (int row = 0; row + 1 < raster.numRows; row++) {
        for (int column = 0; column + 1 < raster.numColumns; column++) {
            // the corners clockwise from the one with the smallest x and y
            double elevations[4] = { raster.getElevation(column, row), raster.getElevation(column + 1, row), raster.getElevation(column + 1, row + 1), raster.getElevation(column, row + 1) };
            if (std::isnan(elevations[0]) || std::isnan(elevations[1]) || std::isnan(elevations[2]) || std::isnan(elevations[3]))
                continue;
            bool above[4];
            for (int i = 0; i < 4; i++)
                above[i] = elevations[i] >= level;
            // the edges clockwise from the one between corners 0 and 1; edge i is between
            // corners i and i + 1
            int edges[4] = { horizontalEdge(column, row), verticalEdge(column + 1, row), horizontalEdge(column, row + 1), verticalEdge(column, row) };
            int corners[4][2] = { { column, row }, { column + 1, row }, { column + 1, row + 1 }, { column, row + 1 } };
            std::vector<int> crossed;
            for (int i = 0; i < 4; i++) {
                int j = (i + 1) % 4;
                if (above[i] != above[j]) {
                    // the two cells of an edge share the crossing that the first one computes
                    addCrossing(edges[i], corners[i][0], corners[i][1], corners[j][0], corners[j][1]);
                    crossed.push_back(i);
                }
            }
            if (crossed.size() == 2)
                segments.push_back({ edges[crossed[0]], edges[crossed[1]] });
            else if (crossed.size() == 4) {
                // a saddle: the mean of the corners decides which diagonal is connected
                bool centerAbove = (elevations[0] + elevations[1] + elevations[2] + elevations[3]) / 4 >= level;
                if (centerAbove == above[0]) {
                    // corners 0 and 2 are connected: the lines cut off corners 1 and 3
                    segments.push_back({ edges[0], edges[1] });
                    segments.push_back({ edges[2], edges[3] });
                }
                else {
                    // corners 1 and 3 are connected: the lines cut off corners 0 and 2
                    segments.push_back({ edges[3], edges[0] });
                    segments.push_back({ edges[1], edges[2] });
                }
            }
        }
    }
    // join the segments at their common crossings into polylines
    std::unordered_map<int, std::vector<int>> segmentsOfEdge;
    for (int i = 0; i < (int)segments.size(); i++) {
        segmentsOfEdge[segments[i].first].push_back(i);
        segmentsOfEdge[segments[i].second].push_back(i);
    }
    std::vector<bool> used(segments.size(), false);
    std::vector<std::vector<Coord>> lines;
    auto follow = [&] (int segment, int edge) {
        std::vector<Coord> line;
        line.push_back(crossings[edge]);
        while (segment != -1) {
            used[segment] = true;
            edge = segments[segment].first == edge ? segments[segment].second : segments[segment].first;
            line.push_back(crossings[edge]);
            segment = -1;
            for (int next : segmentsOfEdge[edge])
                if (!used[next])
                    segment = next;
        }
        lines.push_back(line);
    };
    // open lines start at an end, which is a crossing of one segment only; the rest are closed
    for (int i = 0; i < (int)segments.size(); i++) {
        for (int edge : { segments[i].first, segments[i].second })
            if (!used[i] && segmentsOfEdge[edge].size() == 1)
                follow(i, edge);
    }
    for (int i = 0; i < (int)segments.size(); i++)
        if (!used[i])
            follow(i, segments[i].first);
    return lines;
}

double computeContourInterval(double minElevation, double maxElevation)
{
    double range = maxElevation - minElevation;
    if (!(range > 0))
        return NaN;
    double raw = range / 10;
    double power = std::pow(10.0, std::floor(std::log10(raw)));
    double mantissa = raw / power;
    if (mantissa < 1.5)
        return power;
    else if (mantissa < 3.5)
        return 2 * power;
    else if (mantissa < 7.5)
        return 5 * power;
    else
        return 10 * power;
}

cFigure::Color computeTerrainColor(double elevation, double minElevation, double maxElevation)
{
    // hypsometric tints at equal steps of the range
    static const int NUM_STOPS = 5;
    static const uint8_t stops[NUM_STOPS][3] = {
        { 0x5b, 0x8f, 0x4a }, // green
        { 0xa7, 0xc0, 0x6b }, // light green
        { 0xe6, 0xd5, 0x8f }, // tan
        { 0xb9, 0x8a, 0x5e }, // brown
        { 0xf2, 0xee, 0xe9 }, // white
    };
    double position = maxElevation > minElevation ? (elevation - minElevation) / (maxElevation - minElevation) : 0.5;
    position = std::min(std::max(position, 0.0), 1.0) * (NUM_STOPS - 1);
    int index = std::min((int)position, NUM_STOPS - 2);
    double fraction = position - index;
    uint8_t channels[3];
    for (int i = 0; i < 3; i++)
        channels[i] = (uint8_t)std::lround(stops[index][i] + (stops[index + 1][i] - stops[index][i]) * fraction);
    return cFigure::Color(channels[0], channels[1], channels[2]);
}

double computeHillshade(const TerrainRaster& raster, int column, int row)
{
    double elevation = raster.getElevation(column, row);
    if (std::isnan(elevation))
        return 1;
    // the slope in one direction, from the two neighbors if both have data, else from one
    auto computeSlope = [&] (int dc, int dr, double step) {
        auto neighbor = [&] (int sign) {
            int c = column + sign * dc;
            int r = row + sign * dr;
            return 0 <= c && c < raster.numColumns && 0 <= r && r < raster.numRows ? raster.getElevation(c, r) : NaN;
        };
        double forward = neighbor(1);
        double backward = neighbor(-1);
        if (!std::isnan(forward) && !std::isnan(backward))
            return (forward - backward) / (2 * step);
        else if (!std::isnan(forward))
            return (forward - elevation) / step;
        else if (!std::isnan(backward))
            return (elevation - backward) / step;
        else
            return 0.0;
    };
    double slopeX = computeSlope(1, 0, raster.stepX);
    double slopeY = computeSlope(0, 1, raster.stepY);
    Coord normal(-slopeX, -slopeY, 1);
    normal.normalize();
    // the direction towards the light: negative x and negative y, 45 degrees up
    Coord light(-0.5, -0.5, std::sqrt(0.5));
    double illumination = std::max(0.0, normal * light) / std::sqrt(0.5); // 1 for level ground
    return 0.3 + 0.7 * illumination;
}

} // namespace visualizer

} // namespace inet
