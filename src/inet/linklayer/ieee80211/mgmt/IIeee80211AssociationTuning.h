//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_IIEEE80211ASSOCIATIONTUNING_H
#define __INET_IIEEE80211ASSOCIATIONTUNING_H

#include "inet/common/INETDefs.h"
#include "inet/common/Units.h"

namespace inet {
namespace ieee80211 {

/**
 * The operating channel committed by station association management.
 *
 * A station returns false when its current association does not request
 * bonded tuning. The channel number is an index in the radio's current band.
 */
class INET_API IIeee80211AssociationTuning
{
  public:
    virtual ~IIeee80211AssociationTuning() {}
    virtual bool getAssociatedOperatingChannel(int& channel, Hz& width) const = 0;
};

} // namespace ieee80211
} // namespace inet

#endif
