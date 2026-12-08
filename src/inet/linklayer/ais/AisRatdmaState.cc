// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ais/AisRatdmaState.h"

#include <algorithm>

namespace inet::ais {

void AisRatdmaState::start(std::vector<int64_t> slots, int64_t endSlot)
{
    candidates = std::move(slots);
    end = endSlot;
    rejected = 0;
    probability = candidates.empty() ? 0 : 1.0 / candidates.size();
}

void AisRatdmaState::clear()
{
    start({}, -1);
}

void AisRatdmaState::remove(int64_t slot)
{
    const auto position = std::lower_bound(candidates.begin(), candidates.end(), slot);
    if (position != candidates.end() && *position == slot)
        candidates.erase(position);
}

void AisRatdmaState::rejectFirst()
{
    candidates.erase(candidates.begin());
    ++rejected;
    if (!candidates.empty())
        probability += (1 - probability) / candidates.size();
}

void AisRatdmaState::insert(int64_t slot)
{
    const auto position = std::lower_bound(candidates.begin(), candidates.end(), slot);
    if (slot <= end && (position == candidates.end() || *position != slot))
        candidates.insert(position, slot);
}

size_t AisRatdmaState::getDeficit() const
{
    const auto count = candidates.size() + rejected;
    return count < 4 ? 4 - count : 0;
}

} // namespace inet::ais
