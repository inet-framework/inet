// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_ACOUSTICPATHLOSS_H
#define __INET_ACOUSTICPATHLOSS_H

#include "inet/physicallayer/wireless/common/base/packetlevel/PathLossBase.h"

namespace inet {
namespace physicallayer {

class INET_API AcousticPathLoss : public PathLossBase
{
  protected:
    m referenceDistance = m(1);
    double spreadingFactor = 1.5;

    virtual void initialize(int stage) override;
    double computeAbsorptionPerMeter(Hz frequency) const;
    double computeTransmissionLoss(m distance, double absorptionPerMeter) const;

  public:
    virtual double computeDistancePathLoss(mps propagationSpeed, Hz frequency, m distance) const override;
    virtual m computeRange(mps propagationSpeed, Hz frequency, double loss) const override;
};

} // namespace physicallayer
} // namespace inet

#endif
