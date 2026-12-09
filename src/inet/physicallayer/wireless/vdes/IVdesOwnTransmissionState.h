// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_IVDESOWNTRANSMISSIONSTATE_H
#define __INET_IVDESOWNTRANSMISSIONSTATE_H

#include "inet/common/INETDefs.h"

namespace inet::physicallayer {

class INET_API IVdesOwnTransmissionState
{
  public:
    enum class Service { AIS, ASM, TER, SAT };

    virtual ~IVdesOwnTransmissionState() = default;
    virtual bool impairsReception(Service service, simtime_t start, simtime_t end) const = 0;
};

} // namespace inet::physicallayer

#endif
