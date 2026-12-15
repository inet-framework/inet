//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_DEYGOUTPATHLOSS_H
#define __INET_DEYGOUTPATHLOSS_H

#include "inet/physicallayer/wireless/common/pathloss/TerrainPathLossBase.h"

namespace inet {

namespace physicallayer {

/**
 * A path loss model that adds the knife-edge losses of the main obstruction of the
 * terrain and of one secondary obstruction on each side of it to the free-space path loss.
 *
 * See the corresponding NED file for more details.
 */
class INET_API DeygoutPathLoss : public TerrainPathLossBase
{
  protected:
    virtual std::vector<KnifeEdge> computeKnifeEdges(const DiffractionProfile& profile) const override { return computeDeygoutKnifeEdges(profile); }
};

} // namespace physicallayer

} // namespace inet

#endif

