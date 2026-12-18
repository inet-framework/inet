//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TERRAINLINEOFSIGHTPATHLOSS_H
#define __INET_TERRAINLINEOFSIGHTPATHLOSS_H

#include "inet/physicallayer/wireless/common/pathloss/TerrainPathLossBase.h"

namespace inet {

namespace physicallayer {

/**
 * A path loss model where terrain above the line between the two antennas blocks the
 * signal completely, and other terrain has no effect.
 *
 * See the corresponding NED file for more details.
 */
class INET_API TerrainLineOfSightPathLoss : public TerrainPathLossBase
{
  protected:
    /**
     * Returns the terrain point that is the highest relative to the line between the
     * antennas, as an edge between the antennas.
     */
    virtual std::vector<KnifeEdge> computeKnifeEdges(const DiffractionProfile& profile) const override;

    /**
     * Returns infinity if the edge is above the line between the antennas, and 0 otherwise.
     */
    virtual double computeDiffractionLoss(const std::vector<KnifeEdge>& knifeEdges, m wavelength) const override;
};

} // namespace physicallayer

} // namespace inet

#endif

