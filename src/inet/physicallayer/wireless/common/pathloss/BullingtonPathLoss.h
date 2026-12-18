//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_BULLINGTONPATHLOSS_H
#define __INET_BULLINGTONPATHLOSS_H

#include "inet/physicallayer/wireless/common/pathloss/TerrainPathLossBase.h"

namespace inet {

namespace physicallayer {

/**
 * A path loss model that adds the Bullington diffraction loss of Recommendation ITU-R
 * P.526-16 (section 4.5.1) to the free-space path loss.
 *
 * See the corresponding NED file for more details.
 */
class INET_API BullingtonPathLoss : public TerrainPathLossBase
{
  protected:
    /**
     * Returns the equivalent knife edge of the Bullington construction.
     */
    virtual std::vector<KnifeEdge> computeKnifeEdges(const DiffractionProfile& profile) const override;

    /**
     * Returns the knife-edge loss of the equivalent edge with the correction term of the
     * method.
     */
    virtual double computeDiffractionLoss(const std::vector<KnifeEdge>& knifeEdges, m wavelength) const override;
};

} // namespace physicallayer

} // namespace inet

#endif

