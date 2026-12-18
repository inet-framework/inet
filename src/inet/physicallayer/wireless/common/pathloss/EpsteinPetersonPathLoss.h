//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_EPSTEINPETERSONPATHLOSS_H
#define __INET_EPSTEINPETERSONPATHLOSS_H

#include "inet/physicallayer/wireless/common/pathloss/TerrainPathLossBase.h"

namespace inet {

namespace physicallayer {

/**
 * A path loss model that adds the knife-edge losses of all obstructions of the terrain,
 * each measured between its two neighbors, to the free-space path loss.
 *
 * See the corresponding NED file for more details.
 */
class INET_API EpsteinPetersonPathLoss : public TerrainPathLossBase
{
  protected:
    virtual std::vector<KnifeEdge> computeKnifeEdges(const DiffractionProfile& profile) const override { return computeEpsteinPetersonKnifeEdges(profile); }
};

} // namespace physicallayer

} // namespace inet

#endif

