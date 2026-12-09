// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDESRADIOMEDIUM_H
#define __INET_VDESRADIOMEDIUM_H

#include "inet/physicallayer/wireless/common/medium/RadioMedium.h"

namespace inet::physicallayer {

class INET_API VdesRadioMedium : public RadioMedium
{
  protected:
    bool usesSameEquipment(const IRadio *receiver, const ITransmission *transmission) const;
    virtual bool isPotentialReceiver(const IRadio *receiver, const ITransmission *transmission) const override;
    virtual bool isInterferingTransmission(const ITransmission *transmission, const IListening *listening) const override;
    virtual bool isInterferingTransmission(const ITransmission *transmission, const IReception *reception) const override;
};

} // namespace inet::physicallayer

#endif
