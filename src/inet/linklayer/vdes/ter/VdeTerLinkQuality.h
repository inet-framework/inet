// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_VDETERLINKQUALITY_H
#define __INET_VDETERLINKQUALITY_H

#include "inet/common/INETDefs.h"

namespace inet::vdes::ter {

struct INET_API VdeTerLinkQuality
{
    unsigned sum = 0;
    unsigned samples = 0;

    void add(double meanSnir, uint8_t linkId);
    uint8_t mean() const;
    uint8_t recommendedLinkId(uint8_t currentLinkId) const;
};

} // namespace inet::vdes::ter

#endif
