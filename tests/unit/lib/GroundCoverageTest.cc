//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include <cmath>
#include <cstdio>
#include <string>

#include "inet/common/SimpleModule.h"
#include "inet/common/geometry/common/Coord.h"
#include "inet/environment/contract/IPhysicalEnvironment.h"

namespace inet {

using namespace physicalenvironment;

/**
 * Prints the coverage of the ground of the physical environment, and its projection and
 * its normal at a list of scene positions.
 */
class GroundCoverageTest : public SimpleModule
{
  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
};

Define_Module(GroundCoverageTest);

// Formats a number with the given number of decimals, without a negative zero, and with
// "nan", "inf" and "-inf" spelled the same on every platform.
static std::string format(double value, int decimals)
{
    if (std::isnan(value))
        return "nan";
    if (std::isinf(value))
        return value > 0 ? "inf" : "-inf";
    double unit = std::pow(10.0, -decimals);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%.*f", decimals, std::round(value / unit) * unit + 0.0);
    return buffer;
}

static std::string format(const Coord& coord, int decimals)
{
    return "(" + format(coord.x, decimals) + ", " + format(coord.y, decimals) + ", " + format(coord.z, decimals) + ")";
}

void GroundCoverageTest::initialize(int stage)
{
    if (stage != INITSTAGE_LAST)
        return;
    auto physicalEnvironment = check_and_cast<IPhysicalEnvironment *>(getModuleByPath(par("physicalEnvironmentModule")));
    auto ground = physicalEnvironment->getGround();
    if (ground == nullptr)
        throw cRuntimeError("The physical environment has no ground");
    auto& coverage = ground->getCoverage();
    EV << "ground coverage: " << coverage.size() << " regions" << endl;
    for (size_t i = 0; i < coverage.size(); i++) {
        auto& points = coverage[i].getPoints();
        EV << "ground region " << i << ": " << points.size() << " points" << endl;
        for (size_t j = 0; j < points.size(); j++)
            EV << "ground region " << i << " point " << j << ": " << format(points[j], 3) << endl;
    }
    auto positions = check_and_cast<cValueArray *>(par("positions").objectValue());
    for (int i = 0; i < positions->size(); i++) {
        auto coordinates = check_and_cast<cValueArray *>(positions->get(i).objectValue());
        if (coordinates->size() != 3)
            throw cRuntimeError("Position %d does not have three coordinates", i);
        Coord position(coordinates->get(0).doubleValueInUnit("m"), coordinates->get(1).doubleValueInUnit("m"), coordinates->get(2).doubleValueInUnit("m"));
        EV << "ground projection at " << format(position, 3) << ": " << format(ground->computeGroundProjection(position), 3) << endl;
        EV << "ground normal at " << format(position, 3) << ": " << format(ground->computeGroundNormal(position), 5) << endl;
    }
}

} // namespace inet
