// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __INET_AISRATDMASTATE_H
#define __INET_AISRATDMASTATE_H

#include "inet/common/INETDefs.h"

namespace inet::ais {

class INET_API AisRatdmaState
{
  private:
    std::vector<int64_t> candidates;
    int64_t end = -1;
    unsigned int rejected = 0;
    double probability = 0;

  public:
    void start(std::vector<int64_t> slots, int64_t endSlot);
    void clear();
    void remove(int64_t slot);
    void rejectFirst();
    void insert(int64_t slot);
    const std::vector<int64_t>& getCandidates() const { return candidates; }
    int64_t getEnd() const { return end; }
    double getProbability() const { return probability; }
    size_t getDeficit() const;
};

} // namespace inet::ais

#endif
