// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerLinkQuality.h"

#include <algorithm>
#include <cmath>

#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

void VdeTerLinkQuality::add(double meanSnir, uint8_t linkId)
{
    if (!(meanSnir > 0) || std::isnan(meanSnir))
        return;
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    const auto symbolSinr = 10 * std::log10(meanSnir * mode.bandwidth.get() / mode.symbolRate);
    sum += std::lround(std::clamp(40 + 4 * symbolSinr, 0., 255.));
    samples++;
}

uint8_t VdeTerLinkQuality::mean() const
{
    return samples == 0 ? 0 : (sum + samples / 2) / samples;
}

uint8_t VdeTerLinkQuality::recommendedLinkId(uint8_t currentLinkId) const
{
    // A fixed threshold is sufficient for the functional signaling profile.
    constexpr int mode19MinimumCqi = 83;
    return samples == 0 ? currentLinkId : mean() >= mode19MinimumCqi ? 19 : 17;
}

} // namespace inet::vdes::ter
