//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#ifndef __INET_TERRAINPATHLOSSBASE_H
#define __INET_TERRAINPATHLOSSBASE_H

#include "inet/common/ModuleRefByPar.h"
#include "inet/environment/contract/IPhysicalEnvironment.h"
#include "inet/physicallayer/wireless/common/pathloss/FreeSpacePathLoss.h"
#include "inet/physicallayer/wireless/common/pathloss/KnifeEdgeDiffraction.h"

namespace inet {

namespace physicallayer {

/**
 * Base class for path loss models that account for the terrain between the transmitter
 * and the receiver. The loss is the free-space path loss and, in addition, the loss of
 * diffraction over the terrain.
 *
 * For each reception, the class takes the terrain profile between the two antennas from
 * the ground of the physical environment and prepares it for diffraction computations.
 * A derived class reduces that profile to knife edges, which do not depend on the
 * frequency, and the reception keeps only those. The loss of the edges is evaluated for
 * each frequency that the reception is asked for.
 *
 * See the corresponding NED file for more details.
 */
class INET_API TerrainPathLossBase : public FreeSpacePathLoss
{
  protected:
    /**
     * The path loss of one reception: the distance of the two antennas and the knife
     * edges of the terrain between them are taken when the reception is computed.
     */
    class INET_API ReceptionPathLoss : public IReceptionPathLoss {
      protected:
        const TerrainPathLossBase *pathLoss;
        mps propagationSpeed;
        m distance;
        std::vector<KnifeEdge> knifeEdges;

      public:
        ReceptionPathLoss(const TerrainPathLossBase *pathLoss, mps propagationSpeed, m distance, const std::vector<KnifeEdge>& knifeEdges) :
            pathLoss(pathLoss), propagationSpeed(propagationSpeed), distance(distance), knifeEdges(knifeEdges) {}
        virtual double computePathLoss(Hz frequency) const override { return pathLoss->computeTerrainPathLoss(propagationSpeed, frequency, distance, knifeEdges); }
        virtual std::ostream& printToStream(std::ostream& stream, int level, int evFlags = 0) const override;
    };

  protected:
    ModuleRefByPar<physicalenvironment::IPhysicalEnvironment> physicalEnvironment;
    double effectiveEarthRadiusFactor = NaN;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;

    /**
     * Returns the path between the two antenna positions, prepared for diffraction
     * computations. Reports an error if an antenna is below the terrain.
     */
    virtual DiffractionProfile computeDiffractionProfile(const Coord& transmitterPosition, const Coord& receiverPosition) const;

    /**
     * Reduces the path to the knife edges that the model computes the loss of.
     */
    virtual std::vector<KnifeEdge> computeKnifeEdges(const DiffractionProfile& profile) const = 0;

    /**
     * Returns the loss that the knife edges cause in addition to the free-space loss, in
     * dB, for the given wavelength. It is not negative; infinity means that no power
     * gets through. This implementation adds up the losses J(v) of the edges.
     */
    virtual double computeDiffractionLoss(const std::vector<KnifeEdge>& knifeEdges, m wavelength) const;

    /**
     * Returns the loss factor of a reception: the free-space factor of the distance
     * multiplied by the factor of the diffraction loss.
     */
    virtual double computeTerrainPathLoss(mps propagationSpeed, Hz frequency, m distance, const std::vector<KnifeEdge>& knifeEdges) const;

  public:
    virtual std::ostream& printToStream(std::ostream& stream, int level, int evFlags = 0) const override;
    virtual Ptr<const IReceptionPathLoss> computeReceptionPathLoss(const IRadio *receiverRadio, const ITransmission *transmission, const IArrival *arrival) const override;
    virtual double computeDistancePathLoss(mps propagationSpeed, Hz frequency, m distance) const override { return NaN; }
};

} // namespace physicallayer

} // namespace inet

#endif

