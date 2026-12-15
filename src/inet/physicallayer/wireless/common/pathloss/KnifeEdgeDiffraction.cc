//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/common/pathloss/KnifeEdgeDiffraction.h"

#include <algorithm>
#include <cmath>

#include "inet/common/INETDefs.h"

namespace inet {

namespace physicallayer {

using namespace inet::physicalenvironment;

// the longest gap between two points of a diffraction profile is this fraction of the path
static const int NUM_PATH_SECTIONS = 100;

double computeFresnelParameter(const KnifeEdge& knifeEdge, m wavelength)
{
    double distance1 = knifeEdge.distance1.get<m>();
    double distance2 = knifeEdge.distance2.get<m>();
    return knifeEdge.height.get<m>() * std::sqrt(2 * (distance1 + distance2) / (wavelength.get<m>() * distance1 * distance2));
}

double computeKnifeEdgeLoss(double fresnelParameter)
{
    if (fresnelParameter <= -0.78)
        return 0;
    double v = fresnelParameter - 0.1;
    return 6.9 + 20 * std::log10(std::sqrt(v * v + 1) + v);
}

m computeEarthBulge(m distance1, m distance2, m effectiveEarthRadius)
{
    return m(distance1.get<m>() * distance2.get<m>() / (2 * effectiveEarthRadius.get<m>()));
}

DiffractionProfile computeDiffractionProfile(const TerrainProfile& terrainProfile, double effectiveEarthRadiusFactor)
{
    auto& samples = terrainProfile.samples;
    if (samples.size() < 2)
        throw cRuntimeError("A terrain profile needs at least 2 samples, but it has %d", (int)samples.size());
    double length = samples.back().distance.get<m>();
    double maxGap = length / NUM_PATH_SECTIONS;
    m effectiveEarthRadius = terrainProfile.referenceSurfaceRadius * effectiveEarthRadiusFactor;
    DiffractionProfile profile;
    auto& points = profile.points;
    points.push_back({ m(0), samples.front().elevation + terrainProfile.startHeight });
    auto addTerrainPoint = [&] (double distance, double elevation) {
        // the terrain under the antennas is not a terrain point
        if (0 < distance && distance < length) {
            m height = m(elevation) + computeEarthBulge(m(distance), m(length - distance), effectiveEarthRadius);
            // of two terrain points at the same distance (a vertical step), the higher one is the obstacle
            if (points.size() > 1 && points.back().distance == m(distance))
                points.back().height = std::max(points.back().height, height);
            else
                points.push_back({ m(distance), height });
        }
    };
    for (size_t i = 0; i + 1 < samples.size(); i++) {
        double distance = samples[i].distance.get<m>();
        double elevation = samples[i].elevation.get<m>();
        double gap = samples[i + 1].distance.get<m>() - distance;
        double rise = samples[i + 1].elevation.get<m>() - elevation;
        if (gap < 0)
            throw cRuntimeError("The distances of the samples of a terrain profile must not decrease, but sample %d is at %g m and sample %d is at %g m", (int)i, distance, (int)i + 1, distance + gap);
        addTerrainPoint(distance, elevation);
        // the small term keeps a gap that is a whole number of sections from getting one more
        int numSections = gap > maxGap ? (int)std::ceil(gap / maxGap - 1e-9) : 1;
        for (int j = 1; j < numSections; j++)
            addTerrainPoint(distance + gap * j / numSections, elevation + rise * j / numSections);
    }
    points.push_back({ m(length), samples.back().elevation + terrainProfile.endHeight });
    return profile;
}

KnifeEdge computeKnifeEdge(const DiffractionProfile& profile, int firstReferenceIndex, int index, int secondReferenceIndex)
{
    ASSERT(0 <= firstReferenceIndex && firstReferenceIndex < index && index < secondReferenceIndex && secondReferenceIndex < (int)profile.points.size());
    auto& first = profile.points[firstReferenceIndex];
    auto& point = profile.points[index];
    auto& second = profile.points[secondReferenceIndex];
    KnifeEdge knifeEdge;
    knifeEdge.distance1 = point.distance - first.distance;
    knifeEdge.distance2 = second.distance - point.distance;
    double fraction = knifeEdge.distance1.get<m>() / (second.distance - first.distance).get<m>();
    knifeEdge.height = point.height - (first.height + (second.height - first.height) * fraction);
    return knifeEdge;
}

// The Fresnel parameter of an edge without the factor sqrt(2 / wavelength), which is common to all edges.
static double computeFresnelParameterFactor(const KnifeEdge& knifeEdge)
{
    double distance1 = knifeEdge.distance1.get<m>();
    double distance2 = knifeEdge.distance2.get<m>();
    return knifeEdge.height.get<m>() * std::sqrt((distance1 + distance2) / (distance1 * distance2));
}

int findDominantKnifeEdge(const DiffractionProfile& profile, int firstReferenceIndex, int secondReferenceIndex)
{
    int dominantIndex = -1;
    double dominantFactor = NaN;
    for (int i = firstReferenceIndex + 1; i < secondReferenceIndex; i++) {
        double factor = computeFresnelParameterFactor(computeKnifeEdge(profile, firstReferenceIndex, i, secondReferenceIndex));
        if (dominantIndex == -1 || factor > dominantFactor) {
            dominantIndex = i;
            dominantFactor = factor;
        }
    }
    return dominantIndex;
}

KnifeEdge computeBullingtonKnifeEdge(const DiffractionProfile& profile)
{
    auto& points = profile.points;
    int last = points.size() - 1;
    ASSERT(last >= 2);
    double length = points[last].distance.get<m>();
    double firstHeight = points[0].height.get<m>();
    double lastHeight = points[last].height.get<m>();
    // the steepest lines from the two antennas to a terrain point (equations 49 and 53)
    double firstSlope = -INFINITY;
    double lastSlope = -INFINITY;
    for (int i = 1; i < last; i++) {
        double distance = points[i].distance.get<m>();
        double height = points[i].height.get<m>();
        firstSlope = std::max(firstSlope, (height - firstHeight) / distance);
        lastSlope = std::max(lastSlope, (height - lastHeight) / (length - distance));
    }
    // the line from the first antenna to the second one (equation 50)
    double lineSlope = (lastHeight - firstHeight) / length;
    if (firstSlope >= lineSlope) {
        // the two steepest lines meet at the Bullington point (equation 54)
        double bullingtonDistance = (lastHeight - firstHeight + lastSlope * length) / (firstSlope + lastSlope);
        // Terrain that only touches the line between the antennas makes the two lines one, and they
        // meet nowhere. The loss is then that of the touching point, which the other case gives.
        if (0 < bullingtonDistance && bullingtonDistance < length) {
            KnifeEdge knifeEdge;
            knifeEdge.distance1 = m(bullingtonDistance);
            knifeEdge.distance2 = m(length - bullingtonDistance);
            knifeEdge.height = m(firstHeight + firstSlope * bullingtonDistance - (firstHeight + lineSlope * bullingtonDistance));
            return knifeEdge;
        }
    }
    // no terrain is above the line: the terrain point with the largest Fresnel parameter (equation 51)
    return computeKnifeEdge(profile, 0, findDominantKnifeEdge(profile, 0, last), last);
}

double computeBullingtonLoss(double knifeEdgeLoss, m pathLength)
{
    return knifeEdgeLoss + (1 - std::exp(-knifeEdgeLoss / 6)) * (10 + 0.02 * pathLength.get<km>());
}

// a terrain point that is less than this below the stretched string touches it
static const double STRING_TOUCH_TOLERANCE = 1e-3; // in meters

// Returns how much point b is above the straight line from point a to point c, multiplied by
// the positive distance of a and c; the sign is exact where the height itself would be rounded.
static double computeTurn(const DiffractionProfile::Point& a, const DiffractionProfile::Point& b, const DiffractionProfile::Point& c)
{
    return ((b.height - a.height).get<m>() * (c.distance - a.distance).get<m>()) - ((c.height - a.height).get<m>() * (b.distance - a.distance).get<m>());
}

std::vector<DiffractionProfile::Point> computeObstructions(const DiffractionProfile& profile)
{
    auto& points = profile.points;
    int numPoints = points.size();
    // the stretched string is the upper convex hull of the points: its corners
    std::vector<int> corners;
    for (int i = 0; i < numPoints; i++) {
        while (corners.size() >= 2 && computeTurn(points[corners[corners.size() - 2]], points[corners.back()], points[i]) <= 0)
            corners.pop_back();
        corners.push_back(i);
    }
    // the points that the string touches: its corners, and the points that are on a straight part of it
    std::vector<int> stringPoints;
    for (size_t k = 0; k + 1 < corners.size(); k++) {
        auto& first = points[corners[k]];
        auto& second = points[corners[k + 1]];
        if (k > 0)
            stringPoints.push_back(corners[k]);
        for (int i = corners[k] + 1; i < corners[k + 1]; i++)
            if (computeTurn(first, points[i], second) > -STRING_TOUCH_TOLERANCE * (second.distance - first.distance).get<m>())
                stringPoints.push_back(i);
    }
    // a run of consecutive points is one obstruction (section 4.4)
    std::vector<DiffractionProfile::Point> obstructions;
    for (size_t runStart = 0; runStart < stringPoints.size(); ) {
        size_t runEnd = runStart;
        while (runEnd + 1 < stringPoints.size() && stringPoints[runEnd + 1] == stringPoints[runEnd] + 1)
            runEnd++;
        auto& first = points[stringPoints[runStart]];
        auto& last = points[stringPoints[runEnd]];
        if (runStart == runEnd)
            obstructions.push_back(first);
        else {
            // the string arrives from the point that it touches before the run, and leaves to the one after it
            auto& before = points[runStart == 0 ? 0 : stringPoints[runStart - 1]];
            auto& after = points[runEnd + 1 == stringPoints.size() ? numPoints - 1 : stringPoints[runEnd + 1]];
            double arrivingSlope = (first.height - before.height).get<m>() / (first.distance - before.distance).get<m>();
            double leavingSlope = (after.height - last.height).get<m>() / (after.distance - last.distance).get<m>();
            if (arrivingSlope > leavingSlope) {
                // first.height + arrivingSlope * (d - first.distance) = last.height + leavingSlope * (d - last.distance);
                // the solution is between the two ends of the run, where rounding errors may put it just outside
                double distance = ((last.height - first.height).get<m>() + arrivingSlope * first.distance.get<m>() - leavingSlope * last.distance.get<m>()) / (arrivingSlope - leavingSlope);
                distance = std::min(std::max(distance, first.distance.get<m>()), last.distance.get<m>());
                obstructions.push_back({ m(distance), first.height + m(arrivingSlope * (distance - first.distance.get<m>())) });
            }
            else
                // the string does not bend over the run (it is straight to within the tolerance): any point of the run will do
                obstructions.push_back({ (first.distance + last.distance) / 2, (first.height + last.height) / 2 });
        }
        runStart = runEnd + 1;
    }
    return obstructions;
}

std::vector<KnifeEdge> computeEpsteinPetersonKnifeEdges(const DiffractionProfile& profile)
{
    std::vector<KnifeEdge> knifeEdges;
    int last = profile.points.size() - 1;
    auto obstructions = computeObstructions(profile);
    if (obstructions.empty()) {
        int index = findDominantKnifeEdge(profile, 0, last);
        if (index != -1)
            knifeEdges.push_back(computeKnifeEdge(profile, 0, index, last));
    }
    else {
        // the path from antenna to antenna over the vertices of the obstructions
        DiffractionProfile path;
        path.points.push_back(profile.points[0]);
        path.points.insert(path.points.end(), obstructions.begin(), obstructions.end());
        path.points.push_back(profile.points[last]);
        for (int i = 1; i + 1 < (int)path.points.size(); i++)
            knifeEdges.push_back(computeKnifeEdge(path, i - 1, i, i + 1));
    }
    return knifeEdges;
}

std::vector<KnifeEdge> computeDeygoutKnifeEdges(const DiffractionProfile& profile)
{
    std::vector<KnifeEdge> knifeEdges;
    int last = profile.points.size() - 1;
    auto obstructions = computeObstructions(profile);
    if (obstructions.empty()) {
        int index = findDominantKnifeEdge(profile, 0, last);
        if (index != -1)
            knifeEdges.push_back(computeKnifeEdge(profile, 0, index, last));
    }
    else {
        // the path from antenna to antenna over the vertices of the obstructions
        DiffractionProfile path;
        path.points.push_back(profile.points[0]);
        path.points.insert(path.points.end(), obstructions.begin(), obstructions.end());
        path.points.push_back(profile.points[last]);
        int pathLast = path.points.size() - 1;
        int mainIndex = findDominantKnifeEdge(path, 0, pathLast);
        knifeEdges.push_back(computeKnifeEdge(path, 0, mainIndex, pathLast));
        int beforeIndex = findDominantKnifeEdge(path, 0, mainIndex);
        if (beforeIndex != -1)
            knifeEdges.push_back(computeKnifeEdge(path, 0, beforeIndex, mainIndex));
        int afterIndex = findDominantKnifeEdge(path, mainIndex, pathLast);
        if (afterIndex != -1)
            knifeEdges.push_back(computeKnifeEdge(path, mainIndex, afterIndex, pathLast));
    }
    return knifeEdges;
}

} // namespace physicallayer

} // namespace inet

