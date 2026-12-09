// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_IAISTRANSMISSIONCOORDINATOR_H
#define __INET_IAISTRANSMISSIONCOORDINATOR_H

#include "inet/common/INETDefs.h"

namespace inet::ais {

/**
 * Optional equipment-level admission for an AIS transmission.
 * The interval covers actual RF and is claimed immediately on success.
 */
class INET_API IAisTransmissionCoordinator
{
  public:
    virtual ~IAisTransmissionCoordinator() = default;
    virtual bool admitAis(simtime_t start, simtime_t end) = 0;
};

} // namespace inet::ais

#endif
