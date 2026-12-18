//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_SINGLEKNIFEEDGEPATHLOSS_H
#define __INET_SINGLEKNIFEEDGEPATHLOSS_H

#include "inet/physicallayer/wireless/common/pathloss/TerrainPathLossBase.h"

namespace inet {

namespace physicallayer {

/**
 * A path loss model that adds the diffraction loss of the dominant knife edge of the
 * terrain to the free-space path loss.
 *
 * See the corresponding NED file for more details.
 */
class INET_API SingleKnifeEdgePathLoss : public TerrainPathLossBase
{
  protected:
    /**
     * Returns the terrain point with the largest Fresnel parameter, as an edge between
     * the antennas.
     */
    virtual std::vector<KnifeEdge> computeKnifeEdges(const DiffractionProfile& profile) const override;
};

} // namespace physicallayer

} // namespace inet

#endif

