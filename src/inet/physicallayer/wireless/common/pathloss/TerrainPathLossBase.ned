//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


package inet.physicallayer.wireless.common.pathloss;

//
// Base module for path loss models that account for the terrain between the
// transmitter and the receiver. The loss is the free-space path loss of the
// distance, with the parameters of ~FreeSpacePathLoss, and the loss that the
// terrain causes in addition, which is what the derived models differ in.
//
// The terrain comes from the ground model of the physical environment: for
// each reception, the model asks the ground for the terrain profile along the
// path between the two antennas (see ~IGround). A ground with real terrain is
// ~ElevationMapGround. The physical environment must have a ground model,
// and an antenna that is below the terrain at its own position is an error.
// Note that network nodes are not placed on the terrain automatically: the
// altitude of an antenna is the one that the mobility model of its node
// gives it.
//
// Radio rays bend towards the ground in the atmosphere, so a ray reaches
// farther behind an obstacle than a straight line does. The usual way to
// account for this is to compute with straight rays over an Earth of a larger
// radius. The `effectiveEarthRadiusFactor` parameter is the factor of that
// radius; 4/3 describes the standard atmosphere. It only has an effect when
// the ground has a curved reference surface, that is, with georeferenced
// terrain: the terrain of a path of 20 km rises by 5.9 m in the middle with
// the factor 4/3, and by 7.8 m with the factor 1. ~FlatGround is a plane, and
// stays one.
//
// The terrain loss does not depend on the distance alone, so the model cannot
// tell the loss for a distance. The range that it reports for a given loss is
// the free-space range, which is an upper bound: the terrain never increases
// the received power.
//
// The loss caused by the terrain is independent of the loss caused by
// physical objects (see ~IObstacleLoss): the two are computed separately, and
// both apply.
//
module TerrainPathLossBase extends FreeSpacePathLoss
{
    parameters:
        string physicalEnvironmentModule = default("physicalEnvironment"); // Module path of the physical environment model, whose ground model supplies the terrain
        double effectiveEarthRadiusFactor = default(4/3); // Ratio of the Earth radius used for the path geometry to the real one, which accounts for atmospheric refraction; inf means a flat Earth
        @class(TerrainPathLossBase);
}
