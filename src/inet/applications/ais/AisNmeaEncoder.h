// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISNMEAENCODER_H
#define __INET_AISNMEAENCODER_H

#include <string>
#include <vector>

#include "inet/common/INETDefs.h"

namespace inet::ais {

class INET_API AisNmeaEncoder
{
  public:
    static std::vector<std::string> encode(const std::vector<bool>& bits, bool own, char channel, int sequenceId);
};

} // namespace inet::ais

#endif
