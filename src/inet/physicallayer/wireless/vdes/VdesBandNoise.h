// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESBANDNOISE_H
#define __INET_VDESBANDNOISE_H

#include "inet/physicallayer/wireless/common/backgroundnoise/IsotropicScalarBackgroundNoise.h"

namespace inet::physicallayer {

class INET_API VdesBandNoise : public IsotropicScalarBackgroundNoise
{
  public:
    virtual const INoise *computeNoise(const IListening *listening) const override;
};

} // namespace inet::physicallayer

#endif
