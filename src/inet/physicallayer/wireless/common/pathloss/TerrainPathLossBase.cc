//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/common/pathloss/TerrainPathLossBase.h"

#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet {

namespace physicallayer {

using namespace inet::physicalenvironment;

void TerrainPathLossBase::initialize(int stage)
{
    FreeSpacePathLoss::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        effectiveEarthRadiusFactor = par("effectiveEarthRadiusFactor");
        if (!(effectiveEarthRadiusFactor > 0))
            throw cRuntimeError("The effectiveEarthRadiusFactor parameter must be positive, but it is %g", effectiveEarthRadiusFactor);
        physicalEnvironment.reference(this, "physicalEnvironmentModule", true);
    }
    else if (stage == INITSTAGE_PHYSICAL_ENVIRONMENT) {
        if (physicalEnvironment->getGround() == nullptr)
            throw cRuntimeError("The physical environment has no ground model, but this path loss model takes the terrain from it: set the type of the 'ground' submodule of the physical environment");
    }
}

std::ostream& TerrainPathLossBase::printToStream(std::ostream& stream, int level, int evFlags) const
{
    stream << getComponentType()->getName();
    if (level <= PRINT_LEVEL_TRACE)
        stream << EV_FIELD(alpha)
               << EV_FIELD(systemLoss)
               << EV_FIELD(effectiveEarthRadiusFactor);
    return stream;
}

std::ostream& TerrainPathLossBase::ReceptionPathLoss::printToStream(std::ostream& stream, int level, int evFlags) const
{
    stream << "TerrainPathLossBase::ReceptionPathLoss";
    if (level <= PRINT_LEVEL_DEBUG) {
        stream << EV_FIELD(distance) << ", knifeEdges = [";
        for (size_t i = 0; i < knifeEdges.size(); i++)
            stream << (i == 0 ? "" : ", ") << "{ height = " << knifeEdges[i].height << ", distance1 = " << knifeEdges[i].distance1 << ", distance2 = " << knifeEdges[i].distance2 << " }";
        stream << "]";
    }
    return stream;
}

DiffractionProfile TerrainPathLossBase::computeDiffractionProfile(const Coord& transmitterPosition, const Coord& receiverPosition) const
{
    auto terrainProfile = physicalEnvironment->getGround()->computeTerrainProfile(transmitterPosition, receiverPosition);
    // a node that keeps a default altitude while the terrain under it is higher is a likely mistake, and the result would be meaningless
    if (terrainProfile.startHeight < m(0))
        throw cRuntimeError("The transmitter antenna at (%g, %g, %g) m is %g m below the terrain: place the node above the ground", transmitterPosition.x, transmitterPosition.y, transmitterPosition.z, -terrainProfile.startHeight.get<m>());
    if (terrainProfile.endHeight < m(0))
        throw cRuntimeError("The receiver antenna at (%g, %g, %g) m is %g m below the terrain: place the node above the ground", receiverPosition.x, receiverPosition.y, receiverPosition.z, -terrainProfile.endHeight.get<m>());
    return inet::physicallayer::computeDiffractionProfile(terrainProfile, effectiveEarthRadiusFactor);
}

double TerrainPathLossBase::computeDiffractionLoss(const std::vector<KnifeEdge>& knifeEdges, m wavelength) const
{
    double loss = 0;
    for (auto& knifeEdge : knifeEdges)
        loss += computeKnifeEdgeLoss(computeFresnelParameter(knifeEdge, wavelength));
    return loss;
}

double TerrainPathLossBase::computeTerrainPathLoss(mps propagationSpeed, Hz frequency, m distance, const std::vector<KnifeEdge>& knifeEdges) const
{
    m wavelength = propagationSpeed / frequency;
    double freeSpacePathLoss = computeFreeSpacePathLoss(wavelength, distance, alpha, systemLoss);
    return freeSpacePathLoss * math::dB2fraction(-computeDiffractionLoss(knifeEdges, wavelength));
}

Ptr<const IReceptionPathLoss> TerrainPathLossBase::computeReceptionPathLoss(const IRadio *receiverRadio, const ITransmission *transmission, const IArrival *arrival) const
{
    auto transmitterPosition = transmission->getStartPosition();
    auto receiverPosition = arrival->getStartPosition();
    mps propagationSpeed = transmission->getMedium()->getPropagation()->getPropagationSpeed();
    m distance = m(receiverPosition.distance(transmitterPosition));
    auto profile = computeDiffractionProfile(transmitterPosition, receiverPosition);
    return makeShared<ReceptionPathLoss>(this, propagationSpeed, distance, computeKnifeEdges(profile));
}

} // namespace physicallayer

} // namespace inet

