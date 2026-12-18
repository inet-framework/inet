//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include <cstdio>

#include <cmath>

#include "inet/common/SimpleModule.h"
#include "inet/common/geometry/common/Coord.h"
#include "inet/environment/contract/IPhysicalEnvironment.h"

namespace inet {

using namespace physicalenvironment;

/**
 * Asks the ground of the physical environment for its projection and its normal at a scene
 * position, and for the terrain profile from that position to another one, and prints them.
 */
class TerrainProfileTest : public SimpleModule
{
  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
};

Define_Module(TerrainProfileTest);

// rounds to the printed precision, so that a value that prints as zero has no sign
static double roundTo(double value, double unit)
{
    return std::round(value / unit) * unit + 0.0;
}

void TerrainProfileTest::initialize(int stage)
{
    if (stage != INITSTAGE_LAST)
        return;
    auto physicalEnvironment = check_and_cast<IPhysicalEnvironment *>(getModuleByPath(par("physicalEnvironmentModule")));
    auto ground = physicalEnvironment->getGround();
    if (ground == nullptr)
        throw cRuntimeError("The physical environment has no ground");
    Coord start(par("startX").doubleValueInUnit("m"), par("startY").doubleValueInUnit("m"), par("startZ").doubleValueInUnit("m"));
    Coord end(par("endX").doubleValueInUnit("m"), par("endY").doubleValueInUnit("m"), par("endZ").doubleValueInUnit("m"));
    char buffer[200];
    Coord projection = ground->computeGroundProjection(start);
    snprintf(buffer, sizeof(buffer), "ground projection of the start: (%.3f, %.3f, %.3f)", projection.x, projection.y, projection.z);
    EV << buffer << endl;
    Coord normal = ground->computeGroundNormal(start);
    snprintf(buffer, sizeof(buffer), "ground normal at the start: (%.5f, %.5f, %.5f)", roundTo(normal.x, 1e-5), roundTo(normal.y, 1e-5), roundTo(normal.z, 1e-5));
    EV << buffer << endl;
    auto profile = ground->computeTerrainProfile(start, end);
    snprintf(buffer, sizeof(buffer), "terrain profile: %d samples, startHeight = %.3f m, endHeight = %.3f m, referenceSurfaceRadius = %.0f m",
            (int)profile.samples.size(), profile.startHeight.get<m>(), profile.endHeight.get<m>(), profile.referenceSurfaceRadius.get<m>());
    EV << buffer << endl;
    for (size_t i = 0; i < profile.samples.size(); i++) {
        snprintf(buffer, sizeof(buffer), "terrain sample %d: distance = %.3f m, elevation = %.3f m",
                (int)i, profile.samples[i].distance.get<m>(), profile.samples[i].elevation.get<m>());
        EV << buffer << endl;
    }
}

} // namespace inet
