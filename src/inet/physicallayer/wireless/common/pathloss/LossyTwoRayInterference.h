// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_LOSSYTWORAYINTERFERENCE_H
#define __INET_LOSSYTWORAYINTERFERENCE_H

#include "inet/common/Module.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IPathLoss.h"

namespace inet::physicallayer {

class INET_API LossyTwoRayInterference : public Module, public IPathLoss
{
  protected:
    class INET_API ReceptionPathLoss : public IReceptionPathLoss
    {
      protected:
        mps propagationSpeed;
        double horizontalDistance;
        double transmitterHeight;
        double receiverHeight;
        double relativePermittivity;
        double conductivity;
        bool vertical;

      public:
        ReceptionPathLoss(mps propagationSpeed, double horizontalDistance, double transmitterHeight, double receiverHeight,
                          double relativePermittivity, double conductivity, bool vertical);
        double computePathLoss(Hz frequency) const override;
        std::ostream& printToStream(std::ostream& stream, int level, int evFlags = 0) const override;
    };

    double relativePermittivity = NaN;
    double conductivity = NaN;
    bool vertical = true;

    void initialize(int stage) override;

  public:
    Ptr<const IReceptionPathLoss> computeReceptionPathLoss(const IRadio *receiverRadio, const ITransmission *transmission,
                                                          const IArrival *arrival) const override;
    double computeDistancePathLoss(mps propagationSpeed, Hz frequency, m distance) const override { return NaN; }
    m computeRange(mps propagationSpeed, Hz frequency, double loss) const override { return m(NaN); }
    std::ostream& printToStream(std::ostream& stream, int level, int evFlags = 0) const override;
};

} // namespace inet::physicallayer

#endif
