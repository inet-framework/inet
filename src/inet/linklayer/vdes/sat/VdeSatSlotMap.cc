// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatSlotMap.h"

#include <algorithm>
#include <numeric>

namespace inet::vdes::sat {

namespace {

using Function = VdeSatSlotFunction;
constexpr int slotsPerMinute = VdesSlotClock::SLOTS_PER_MINUTE;
constexpr int lengthUnit = 15;

bool needsGuard(Function previous, Function next)
{
    const auto uplink = previous == Function::RAC || previous == Function::DSCH;
    const auto downlink = next == Function::BBSC || next == Function::ASC;
    return (uplink && (downlink || next == Function::DC)) || (previous == Function::DC && downlink);
}

} // namespace

VdeSatChannelPair VdeSatChannelPair::defaultPair(size_t index)
{
    const std::array<uint16_t, 6> downlink{2226, 1226, 2284, 1284, 2225, 1225};
    const std::array<uint16_t, 6> uplink{1226, 2226, 1225, 2225, 1224, 2224};
    const std::array<uint8_t, 6> width{1, 1, 2, 2, 3, 3};
    VdeSatChannelPair pair{downlink.at(index), uplink.at(index), width.at(index), 1,
        {6, 6, 2, 6, 6, 6, 6, 2, 2, 12, 0, 0},
        {Function::BBSC, Function::ASC, Function::DC, Function::DC, Function::DC, Function::DC,
            Function::DC, Function::DC, Function::DSCH, Function::RAC, Function::EMPTY, Function::EMPTY}};
    if (index >= 2)
        pair.functions[0] = pair.functions[1] = Function::EMPTY;
    return pair;
}

std::optional<VdeSatSlotMap> VdeSatSlotMap::expand(const VdeSatChannelPair& pair)
{
    const auto first = int(pair.lengths.front()) * lengthUnit;
    const auto repeat = std::accumulate(std::next(pair.lengths.begin()), pair.lengths.end(), 0) * lengthUnit;
    if (first < 1 || repeat < 1 || first >= slotsPerMinute || (slotsPerMinute - first) % repeat != 0 ||
        (pair.functions.front() != Function::BBSC && pair.functions.front() != Function::EMPTY))
        return std::nullopt;
    VdeSatSlotMap map;
    map.subframes = (slotsPerMinute - first) / repeat;
    std::vector<VdeSatOpportunity> blocks{{0, first, 0, 0, pair.functions.front()}};
    for (int subframe = 0; subframe < map.subframes; subframe++) {
        for (size_t channel = 1; channel < pair.functions.size(); channel++) {
            const auto function = pair.functions[channel];
            const auto length = pair.lengths[channel];
            if (function > Function::EMPTY || function == Function::BBSC || length > 15 ||
                (length == 0 && function != Function::EMPTY))
                return std::nullopt;
            if (length != 0)
                blocks.push_back({0, length * lengthUnit, static_cast<int>(channel), subframe, function});
        }
    }

    std::vector<bool> guards(blocks.size());
    for (size_t i = 0; i < blocks.size(); i++) {
        const auto previous = (i + blocks.size() - 1) % blocks.size();
        if (!needsGuard(blocks[previous].function, blocks[i].function))
            continue;
        auto rac = previous;
        if (blocks[rac].function != Function::RAC) {
            rac = i;
            while (blocks[rac].function != Function::RAC) {
                rac = (rac + 1) % blocks.size();
                if (rac == i)
                    return std::nullopt;
            }
        }
        if (--blocks[rac].length <= 0)
            return std::nullopt;
        guards[i] = true;
    }

    int64_t firstSlot = 0;
    for (size_t i = 0; i < blocks.size(); i++) {
        // A guard for entry zero belongs to the end of the preceding minute.
        if (i != 0 && guards[i])
            map.opportunities.push_back({firstSlot++, 1, -1, blocks[i - 1].subframe, Function::GUARD});
        auto& block = blocks[i];
        block.first = firstSlot;
        firstSlot += block.length;
        map.opportunities.push_back(block);
    }
    if (guards.front())
        map.opportunities.push_back({firstSlot++, 1, -1, map.subframes - 1, Function::GUARD});
    return firstSlot == slotsPerMinute ? std::optional<VdeSatSlotMap>(std::move(map)) : std::nullopt;
}

int VdeSatSlotMap::slotInMinute(int64_t absoluteSlot)
{
    return (absoluteSlot % slotsPerMinute + slotsPerMinute) % slotsPerMinute;
}

VdeSatOpportunity VdeSatSlotMap::at(int64_t absoluteSlot) const
{
    const auto slot = slotInMinute(absoluteSlot);
    const auto block = std::upper_bound(opportunities.begin(), opportunities.end(), slot, [](int offset, const auto& value) {
        return offset < value.first;
    });
    auto result = *std::prev(block);
    const auto minute = (absoluteSlot - slot) / slotsPerMinute;
    result.first += minute * slotsPerMinute;
    result.subframe += minute * subframes;
    return result;
}

std::optional<VdeSatOpportunity> VdeSatSlotMap::next(VdeSatSlotFunction function, int64_t first) const
{
    const auto slot = slotInMinute(first);
    for (int minute = 0; minute <= 1; minute++)
        for (const auto& candidate : opportunities)
            if (candidate.function == function && (minute != 0 || candidate.first + candidate.length > slot))
                return at(first - slot + minute * slotsPerMinute + candidate.first);
    return std::nullopt;
}

bool VdeSatSlotMap::fits(int64_t first, int slots, VdeSatSlotFunction function) const
{
    const auto opportunity = at(first);
    return opportunity.function == function && slots > 0 && first + slots <= opportunity.first + opportunity.length;
}

std::optional<VdeSatOpportunity> VdeSatSlotMap::inSubframe(VdeSatSlotFunction function, int64_t subframe) const
{
    const auto offset = (subframe % subframes + subframes) % subframes;
    const auto minute = (subframe - offset) / subframes;
    for (const auto& candidate : opportunities)
        if (candidate.function == function && candidate.subframe == offset)
            return at(minute * slotsPerMinute + candidate.first);
    return std::nullopt;
}

std::vector<int64_t> VdeSatSlotMap::racStarts(int64_t first, int intervals) const
{
    constexpr int stride = 5;
    const auto count = 1u + 3u * intervals;
    std::vector<int64_t> starts;
    auto block = next(Function::RAC, first);
    if (!block)
        return starts;
    // At least one RAC block in the map must fit a complete mode-20 burst.
    if (std::none_of(opportunities.begin(), opportunities.end(), [](const auto& opportunity) {
            return opportunity.function == Function::RAC && opportunity.length >= stride;
        }))
        return starts;
    while (starts.size() < count) {
        const auto limit = block->first + block->length;
        const auto offset = std::max(int64_t(0), first - block->first);
        for (auto slot = block->first + ((offset + stride - 1) / stride) * stride;
             slot + stride <= limit && starts.size() < count; slot += stride)
            starts.push_back(slot);
        block = next(Function::RAC, limit);
    }
    return starts;
}

std::optional<VdeSatOpportunity> VdeSatSlotMap::dataChannel(int64_t subframe, int logicalChannel) const
{
    const auto offset = (subframe % subframes + subframes) % subframes;
    const auto minute = (subframe - offset) / subframes;
    for (const auto& candidate : opportunities)
        if (candidate.function == Function::DC && candidate.subframe == offset && candidate.logicalChannel == logicalChannel)
            return at(minute * slotsPerMinute + candidate.first);
    return std::nullopt;
}

} // namespace inet::vdes::sat
