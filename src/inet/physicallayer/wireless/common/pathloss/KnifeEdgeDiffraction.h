//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_KNIFEEDGEDIFFRACTION_H
#define __INET_KNIFEEDGEDIFFRACTION_H

#include <vector>

#include "inet/common/Units.h"
#include "inet/environment/contract/TerrainProfile.h"

namespace inet {

namespace physicallayer {

using namespace inet::units::values;

/**
 * @file
 *
 * The computations of knife-edge diffraction over a terrain profile, as plain functions.
 * The formulas are those of Recommendation ITU-R P.526-16, "Propagation by diffraction";
 * the comments cite its equations and sections by number.
 *
 * The geometry of a path does not depend on the frequency, and the frequency enters only
 * through the wavelength of the Fresnel parameter. So a path is first reduced to a few
 * knife edges, and the loss of the edges is then evaluated for each frequency.
 */

/**
 * A knife edge: an obstacle that is thin along the path and wide across it. It is
 * described relative to two reference points, one on each side of it, which are the two
 * antennas or other knife edges.
 */
struct INET_API KnifeEdge
{
    /** The height of the top of the edge above the straight line between the two reference points; negative if the top is below the line. */
    m height = m(NaN);
    /** The distance of the edge from the first reference point, along the ground. */
    m distance1 = m(NaN);
    /** The distance of the edge from the second reference point, along the ground. */
    m distance2 = m(NaN);
};

/**
 * A path between two antennas, prepared for diffraction computations: a sequence of points
 * in a vertical plane where a radio ray is a straight line. The first and the last point
 * are the two antennas. The points between them are terrain points, in the order of their
 * distance from the first antenna, and all of them are strictly between the two antennas.
 */
struct INET_API DiffractionProfile
{
    struct INET_API Point
    {
        /** The distance of the point from the first antenna, along the ground. */
        m distance = m(NaN);
        /** The height of the point; for a terrain point, the terrain elevation plus the Earth bulge. */
        m height = m(NaN);
    };

    std::vector<Point> points;
};

/**
 * Returns the Fresnel diffraction parameter of a knife edge (equation 26):
 * v = h * sqrt(2 * (d1 + d2) / (wavelength * d1 * d2)). It is negative for an edge whose
 * top is below the line between the reference points. Both distances must be positive.
 */
INET_API double computeFresnelParameter(const KnifeEdge& knifeEdge, m wavelength);

/**
 * Returns the diffraction loss of a single knife edge in dB, for its Fresnel parameter.
 * This is the approximation J(v) = 6.9 + 20 * log10(sqrt((v - 0.1)^2 + 1) + v - 0.1) of
 * equation 31, which holds for v > -0.78; the loss is 0 for other values, as section
 * 4.5.1 prescribes. The loss is about 6 dB for an edge that just touches the line
 * (v = 0), and it is never negative.
 */
INET_API double computeKnifeEdgeLoss(double fresnelParameter);

/**
 * Returns how much the curved surface of the Earth rises above the chord between two of
 * its points, at a point that is at the given distances from them: d1 * d2 / (2 * Re).
 * The effective Earth radius Re is the radius of the Earth multiplied by a factor that
 * accounts for the bending of radio rays in the atmosphere (section 4.5.1, where the
 * same term appears as 500 * Ce * d1 * d2 for distances in km). The result is 0 for an
 * infinite radius.
 */
INET_API m computeEarthBulge(m distance1, m distance2, m effectiveEarthRadius);

/**
 * Prepares the terrain profile of a ground for diffraction computations.
 *
 * The antennas become the first and the last point, at their heights above the reference
 * surface. The terrain samples between them become the points in between, each raised by
 * the Earth bulge for the radius of the reference surface multiplied by the given factor.
 * With that, the reference surface is flat and a ray is a straight line. The terrain
 * under the antennas is not a point of the result.
 *
 * The terrain is linear between two samples, and a diffraction model can only take a point
 * of the profile as an edge. So where two samples are farther apart than 1/100 of the
 * path, interpolated points are inserted between them at equal steps, so that no gap is
 * longer than that. Section 4.5 of the recommendation warns of the same effect. No
 * sample is removed.
 */
INET_API DiffractionProfile computeDiffractionProfile(const physicalenvironment::TerrainProfile& terrainProfile, double effectiveEarthRadiusFactor);

/**
 * Returns the knife edge at one point of a profile, relative to two other points of it
 * as the reference points, which must be on the two sides of it.
 */
INET_API KnifeEdge computeKnifeEdge(const DiffractionProfile& profile, int firstReferenceIndex, int index, int secondReferenceIndex);

/**
 * Returns the index of the dominant knife edge between two points of a profile: the point
 * between them with the largest Fresnel parameter relative to them. The Fresnel parameters
 * of all points have the wavelength as a common factor, so the result is the same at every
 * frequency. If no point is above the line between the two reference points, this is the
 * point that comes the closest to the line in terms of the Fresnel zones. Of several points
 * with the same parameter, it is the first one. Returns -1 if there is no point between
 * the two reference points.
 */
INET_API int findDominantKnifeEdge(const DiffractionProfile& profile, int firstReferenceIndex, int secondReferenceIndex);

/**
 * Returns the single knife edge that stands for all the terrain of a path in the
 * Bullington construction (section 4.5.1, equations 49 to 55). The profile must have at
 * least one terrain point.
 *
 * If terrain is on or above the line between the antennas, the edge is the point where
 * two rays meet: the steepest ray from the first antenna to a terrain point, and the
 * steepest ray from the second antenna to a terrain point. This point is above the
 * terrain, and it is usually not a point of the profile. Otherwise the edge is the
 * terrain point with the largest Fresnel parameter, as findDominantKnifeEdge() returns it.
 */
INET_API KnifeEdge computeBullingtonKnifeEdge(const DiffractionProfile& profile);

/**
 * Returns the Bullington diffraction loss in dB (equation 57) for the knife-edge loss of
 * the Bullington edge in dB and the length of the path:
 * L = Luc + (1 - exp(-Luc / 6)) * (10 + 0.02 * d), with d in km. The recommendation calls
 * the second term a tapered correction that gives a smooth transition between
 * line-of-sight and trans-horizon paths. It is 0 for a path without knife-edge loss and
 * approaches 10 + 0.02 * d dB for a large loss.
 */
INET_API double computeBullingtonLoss(double knifeEdgeLoss, m pathLength);

/**
 * Returns the obstructions of a path: what a string that is stretched over the terrain
 * from one antenna to the other rests on. Each obstruction is returned as one point, its
 * vertex, in the order of the distance from the first antenna. The result is empty if the
 * string touches no terrain, that is, if the terrain is below the line between the antennas.
 *
 * A run of consecutive points of the profile that the string touches is one obstruction,
 * as section 4.4 of the recommendation prescribes. Its vertex is where the straight part
 * of the string that arrives at the run and the straight part that leaves it would meet;
 * for a run of one point, that is the point. So a rounded hilltop, or a plateau, is one
 * obstruction whose vertex is above the terrain, and not one obstruction for each of its
 * samples. A point counts as touching the string if it is less than a millimeter below it.
 */
INET_API std::vector<DiffractionProfile::Point> computeObstructions(const DiffractionProfile& profile);

/**
 * Returns the knife edges of the Epstein-Peterson method: one for each obstruction of the
 * path, where the reference points of an edge are the vertices of the obstructions before
 * and after it, or an antenna at the two ends. If the path has no obstruction, the result
 * is the dominant terrain point relative to the antennas (see findDominantKnifeEdge()),
 * or nothing for a profile without terrain points.
 */
INET_API std::vector<KnifeEdge> computeEpsteinPetersonKnifeEdges(const DiffractionProfile& profile);

/**
 * Returns the knife edges of the Deygout method, limited to three edges. The first one is
 * the main edge: the obstruction of the path (see computeObstructions()) with the largest
 * Fresnel parameter relative to the two antennas. It divides the path into two parts. In
 * each part, the obstruction with the largest Fresnel parameter relative to the antenna
 * of that part and the main edge is a secondary edge; a part without an obstruction has
 * none. The result lists the main edge, then the secondary edge before it, then the one
 * after it. If the path has no obstruction, the result is the dominant terrain point
 * relative to the antennas (see findDominantKnifeEdge()), or nothing for a profile
 * without terrain points.
 */
INET_API std::vector<KnifeEdge> computeDeygoutKnifeEdges(const DiffractionProfile& profile);

} // namespace physicallayer

} // namespace inet

#endif

