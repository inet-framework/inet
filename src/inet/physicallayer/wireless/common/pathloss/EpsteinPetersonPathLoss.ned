//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.physicallayer.wireless.common.pathloss;

//
// A path loss model that computes the diffraction over the terrain with the
// Epstein-Peterson method: every obstruction of the path is a knife edge,
// and the losses of the edges add up. The loss is the free-space path loss
// and the sum of the knife-edge losses.
//
// The obstructions are what a string would rest on that is stretched over
// the terrain from one antenna to the other. Each one is a knife edge
// between its two neighbors: its height is measured from the straight line
// between the obstruction before it and the one after it (or an antenna, at
// the ends of the path), and its distances are the distances to those two.
// The loss of an edge is the J(v) of Recommendation ITU-R P.526 for its
// Fresnel diffraction parameter, and the loss of the path is the sum of
// them in dB. If the string touches no terrain, the loss is that of the
// terrain point with the largest parameter, as in ~SingleKnifeEdgePathLoss,
// so the loss changes continuously where an obstruction appears.
//
// A hilltop in elevation data is rarely one sample: the string usually
// rests on several neighboring samples of it. Such a run of consecutive
// samples is one obstruction, as section 4.4 of the recommendation
// prescribes, and not one knife edge for each sample. Its edge is at the
// point where the two straight parts of the string on its two sides would
// meet, which is above the terrain.
//
// The method accounts for all obstructions, in contrast to
// ~BullingtonPathLoss, and it treats them alike, in contrast to
// ~DeygoutPathLoss. It is known to underestimate the loss when two
// obstructions are close to each other, and it has no correction for that
// here. Each obstruction adds at least 6 dB, so the loss is not continuous
// in the terrain: a point that rises until it touches the string becomes a
// new edge.
//
// @see ~TerrainPathLossBase, ~ElevationMapGround
//
module EpsteinPetersonPathLoss extends TerrainPathLossBase
{
    parameters:
        @class(EpsteinPetersonPathLoss);
}
