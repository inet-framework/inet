//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_IIEEE80211CHANNELACCESS_H
#define __INET_IIEEE80211CHANNELACCESS_H

#include "inet/common/INETDefs.h"
#include "inet/common/Units.h"

namespace inet {
namespace physicallayer {

class Ieee80211Channel;

/**
 * Channel-access status supplied by an IEEE 802.11 radio.
 *
 * A radio without grouped CCA leaves primary carrier sensing to its ordinary
 * reception state. A radio without a bonded channel needs no secondary check.
 * The operating channel is owned by the radio and may be absent before tuning.
 */
class INET_API IIeee80211ChannelAccess
{
  public:
    virtual ~IIeee80211ChannelAccess() {}
    virtual bool hasGroupedCca() const = 0;
    virtual bool hasBondedChannel() const = 0;
    virtual bool isPrimaryCcaBusy() const = 0;
    virtual bool hasSecondaryChannelsBeenIdle(Hz width, simtime_t interval) const = 0;
    virtual const Ieee80211Channel *getOperatingChannel() const = 0;
};

} // namespace physicallayer
} // namespace inet

#endif
