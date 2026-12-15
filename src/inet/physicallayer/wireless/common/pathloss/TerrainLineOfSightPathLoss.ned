//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.physicallayer.wireless.common.pathloss;

//
// A path loss model where the terrain either blocks a signal completely or
// does not affect it at all. If no point of the terrain rises above the
// straight line between the two antennas, the loss is the free-space path
// loss. Otherwise the received power is zero.
//
// This is the simplest terrain model. It ignores diffraction, by which a
// signal reaches behind an obstacle with a loss, and by which terrain that
// is close below the line of sight already weakens a signal. So it is too
// pessimistic behind a hill and too optimistic near its top; the knife-edge
// models, such as ~SingleKnifeEdgePathLoss, compute both effects.
//
// The line between the antennas is a straight line over an Earth of the
// effective radius, so over georeferenced terrain the curvature of the Earth
// can block a long path by itself.
//
// @see ~TerrainPathLossBase, ~ElevationMapGround
//
module TerrainLineOfSightPathLoss extends TerrainPathLossBase
{
    parameters:
        @class(TerrainLineOfSightPathLoss);
}
