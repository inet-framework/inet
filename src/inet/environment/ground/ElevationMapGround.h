//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_ELEVATIONMAPGROUND_H
#define __INET_ELEVATIONMAPGROUND_H

#include "inet/common/Module.h"
#include "inet/common/ModuleRefByPar.h"
#include "inet/common/geometry/common/GeographicCoordinateSystem.h"
#include "inet/environment/contract/IGround.h"
#include "inet/environment/ground/ElevationGrid.h"

namespace inet {

namespace physicalenvironment {

/**
 * A ground whose surface comes from elevation data files. Each file is kept as an
 * ElevationGrid in its own latitude/longitude layout, and a geographic coordinate
 * system converts between scene positions and the coordinates of the grids.
 *
 * See the corresponding NED file for more details.
 */
class INET_API ElevationMapGround : public IGround, public Module
{
  protected:
    ModuleRefByPar<IGeographicCoordinateSystem> coordinateSystem;
    std::vector<ElevationGrid> grids;
    std::vector<Polygon> coverage; // one region for each grid

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;

    void loadElevationFile(const std::string& fileName);
    void computeCoverage();
    const ElevationGrid *findGrid(deg latitude, deg longitude) const;
    const ElevationGrid& getGrid(deg latitude, deg longitude) const;
    m getElevation(deg latitude, deg longitude) const { return getGrid(latitude, longitude).getElevation(latitude, longitude); }

  public:
    virtual Coord computeGroundProjection(const Coord& position) const override;
    virtual Coord computeGroundNormal(const Coord& position) const override;
    virtual TerrainProfile computeTerrainProfile(const Coord& start, const Coord& end) const override;
    virtual const std::vector<Polygon>& getCoverage() const override;
};

} // namespace physicalenvironment

} // namespace inet

#endif

