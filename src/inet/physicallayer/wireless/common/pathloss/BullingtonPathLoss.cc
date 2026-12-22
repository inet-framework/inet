//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/common/pathloss/BullingtonPathLoss.h"

namespace inet {

namespace physicallayer {

Define_Module(BullingtonPathLoss);

std::vector<KnifeEdge> BullingtonPathLoss::computeKnifeEdges(const DiffractionProfile& profile) const
{
    std::vector<KnifeEdge> knifeEdges;
    if (profile.points.size() > 2)
        knifeEdges.push_back(computeBullingtonKnifeEdge(profile));
    return knifeEdges;
}

double BullingtonPathLoss::computeDiffractionLoss(const std::vector<KnifeEdge>& knifeEdges, m wavelength) const
{
    if (knifeEdges.empty())
        return 0;
    auto& knifeEdge = knifeEdges[0];
    double knifeEdgeLoss = computeKnifeEdgeLoss(computeFresnelParameter(knifeEdge, wavelength));
    return computeBullingtonLoss(knifeEdgeLoss, knifeEdge.distance1 + knifeEdge.distance2);
}

} // namespace physicallayer

} // namespace inet

