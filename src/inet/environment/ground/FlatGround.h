//
// Copyright (C) 2014 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_FLATGROUND_H
#define __INET_FLATGROUND_H

#include "inet/common/Module.h"
#include "inet/environment/contract/IGround.h"

namespace inet {

namespace physicalenvironment {

class INET_API FlatGround : public IGround, public Module
{
  protected:
    double elevation = NaN;
    // the whole plane
    std::vector<Polygon> coverage = { Polygon({ Coord(-INFINITY, -INFINITY, 0), Coord(INFINITY, -INFINITY, 0), Coord(INFINITY, INFINITY, 0), Coord(-INFINITY, INFINITY, 0) }) };

  protected:
    virtual void initialize(int stage) override;

  public:
    virtual Coord computeGroundProjection(const Coord& position) const override;
    virtual Coord computeGroundNormal(const Coord& position) const override;
    virtual TerrainProfile computeTerrainProfile(const Coord& start, const Coord& end) const override;
    virtual const std::vector<Polygon>& getCoverage() const override { return coverage; }
};

} // namespace physicalenvironment

} // namespace inet

#endif

