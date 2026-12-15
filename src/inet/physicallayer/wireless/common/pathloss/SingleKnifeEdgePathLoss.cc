//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/common/pathloss/SingleKnifeEdgePathLoss.h"

namespace inet {

namespace physicallayer {

Define_Module(SingleKnifeEdgePathLoss);

std::vector<KnifeEdge> SingleKnifeEdgePathLoss::computeKnifeEdges(const DiffractionProfile& profile) const
{
    std::vector<KnifeEdge> knifeEdges;
    int last = profile.points.size() - 1;
    int index = findDominantKnifeEdge(profile, 0, last);
    if (index != -1)
        knifeEdges.push_back(computeKnifeEdge(profile, 0, index, last));
    return knifeEdges;
}

} // namespace physicallayer

} // namespace inet

