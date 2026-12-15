//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.physicallayer.wireless.common.pathloss;

//
// A path loss model that computes the diffraction over the terrain as the
// diffraction over a single knife edge: one obstacle that is thin along the
// path and wide across it. The loss is the free-space path loss and the
// knife-edge loss of the dominant point of the terrain.
//
// The dominant point is the point of the terrain profile with the largest
// Fresnel diffraction parameter, v = h * sqrt(2 (d1 + d2) / (lambda d1 d2)),
// where h is the height of the point above the straight line between the two
// antennas (negative below it), d1 and d2 are its distances from the two
// antennas, and lambda is the wavelength. This parameter measures the height
// in units of the width of the first Fresnel zone at that point, so a point
// near an antenna counts more than an equally high point in the middle of
// the path. The loss of the edge is the J(v) of Recommendation ITU-R P.526:
// about 6 dB when the terrain just touches the line between the antennas,
// growing as the terrain rises above it, and falling to zero as the terrain
// drops to more than about 0.55 of the first Fresnel zone below the line
// (v < -0.78). So the model also gives the loss of a path that has a line of
// sight which the terrain comes close to.
//
// The model is accurate for a path with one sharp obstacle. It ignores all
// other obstacles, so it underestimates the loss of a path over several
// hills, for which ~BullingtonPathLoss is a better choice;
// ~TerrainLineOfSightPathLoss is the simpler model.
//
// @see ~TerrainPathLossBase, ~ElevationMapGround
//
module SingleKnifeEdgePathLoss extends TerrainPathLossBase
{
    parameters:
        @class(SingleKnifeEdgePathLoss);
}
