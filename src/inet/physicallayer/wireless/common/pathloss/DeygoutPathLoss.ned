//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.physicallayer.wireless.common.pathloss;

//
// A path loss model that computes the diffraction over the terrain with the
// Deygout method, limited to three knife edges: the main obstruction of the
// path and one secondary obstruction on each side of it. The loss is the
// free-space path loss and the sum of the knife-edge losses.
//
// The main edge is the obstruction with the largest Fresnel diffraction
// parameter relative to the two antennas, and its loss is computed as if it
// were alone on the path. It divides the path into two parts. In each part,
// the obstruction with the largest parameter relative to the antenna of that
// part and the main edge is a secondary edge, with its height measured from
// the straight line between those two. The loss of the path is the sum of
// the J(v) of Recommendation ITU-R P.526 of the main edge and of the
// secondary edges, in dB. If no terrain reaches the line between the
// antennas, the loss is that of the terrain point with the largest
// parameter, as in ~SingleKnifeEdgePathLoss.
//
// The obstructions are those of ~EpsteinPetersonPathLoss: what a string
// would rest on that is stretched over the terrain from one antenna to the
// other, where a run of consecutive samples that the string touches, such as
// a rounded hilltop, is one obstruction. So the secondary edges are other
// hills, and not the samples next to the top of the main one.
//
// The Deygout method is usually the most accurate of the simple methods
// when one obstruction dominates. It overestimates the loss of a path with
// several obstructions of similar size, and more so with more edges, which
// is why this model stops at three. It applies no empirical correction:
// the recommendation in force gives one for two edges only (section 4.3).
// Other tools implement other variants of the method, so compare results
// with care.
//
// @see ~TerrainPathLossBase, ~ElevationMapGround
//
module DeygoutPathLoss extends TerrainPathLossBase
{
    parameters:
        @class(DeygoutPathLoss);
}
