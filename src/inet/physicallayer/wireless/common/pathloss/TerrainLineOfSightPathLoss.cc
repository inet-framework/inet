//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/common/pathloss/TerrainLineOfSightPathLoss.h"

namespace inet {

namespace physicallayer {

Define_Module(TerrainLineOfSightPathLoss);

std::vector<KnifeEdge> TerrainLineOfSightPathLoss::computeKnifeEdges(const DiffractionProfile& profile) const
{
    std::vector<KnifeEdge> knifeEdges;
    int last = profile.points.size() - 1;
    for (int i = 1; i < last; i++) {
        auto knifeEdge = computeKnifeEdge(profile, 0, i, last);
        if (knifeEdges.empty())
            knifeEdges.push_back(knifeEdge);
        else if (knifeEdge.height > knifeEdges[0].height)
            knifeEdges[0] = knifeEdge;
    }
    return knifeEdges;
}

double TerrainLineOfSightPathLoss::computeDiffractionLoss(const std::vector<KnifeEdge>& knifeEdges, m wavelength) const
{
    return !knifeEdges.empty() && knifeEdges[0].height > m(0) ? INFINITY : 0;
}

} // namespace physicallayer

} // namespace inet

