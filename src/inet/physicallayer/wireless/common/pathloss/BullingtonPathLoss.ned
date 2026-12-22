//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.physicallayer.wireless.common.pathloss;

//
// A path loss model that computes the diffraction over the terrain with the
// Bullington method, in the form of Recommendation ITU-R P.526-16 (section
// 4.5.1). The loss is the free-space path loss and the Bullington
// diffraction loss.
//
// The method replaces all the terrain of a path by one equivalent knife
// edge. From each antenna, it takes the steepest ray to a point of the
// terrain, which is the ray to the horizon of that antenna. The equivalent
// edge is where the two rays meet. On a path over one hill, this is the top
// of the hill. On a path over several hills, it is a point above the
// terrain between the two horizons. If no terrain reaches the straight line
// between the antennas, the edge is the terrain point with the largest
// Fresnel diffraction parameter, as in ~SingleKnifeEdgePathLoss.
//
// The loss is the knife-edge loss Luc = J(v) of the equivalent edge and the
// correction of equation 57: L = Luc + (1 - exp(-Luc / 6)) * (10 + 0.02 d)
// dB, where d is the length of the path in km. The recommendation describes
// it as a tapered correction that gives a smooth transition between
// line-of-sight and trans-horizon paths: the factor 1 - exp(-Luc / 6) makes
// it vanish as the path clears. It gives no derivation for the size of the
// term. Note that it is not small, and that it applies to every path that
// has a knife-edge loss: on a path of 10 km, it adds 6.4 dB to a loss of
// 6 dB (terrain that just touches the line of sight), and 10.2 dB to a
// large loss. So this model reports a higher loss than
// ~SingleKnifeEdgePathLoss even on a path over a single sharp ridge. The
// original method of Bullington has no such term.
//
// The loss of this model is the first term of the general method of the
// recommendation for terrestrial paths (section 4.5.2, equation 66):
// L = Lba + max(Lsph - Lbs, 0), where Lba is the loss of this model. This
// model does not compute the second term: the amount by which the
// diffraction loss over the smooth spherical Earth (section 3.2) exceeds
// the Bullington loss Lbs of a smooth surface fitted to the path. The
// recommendation combines the two terms so that the result for a completely
// smooth path is that of the spherical Earth model. To compare this model
// with another tool, compare it with the Bullington loss of that tool, not
// with its result of the general method.
//
// The method is simple and robust, and it does not add up the losses of
// many small obstacles. Its known weakness is that the equivalent edge
// ignores the obstacles between the two horizons.
//
// @see ~TerrainPathLossBase, ~ElevationMapGround
//
module BullingtonPathLoss extends TerrainPathLossBase
{
    parameters:
        @class(BullingtonPathLoss);
}
