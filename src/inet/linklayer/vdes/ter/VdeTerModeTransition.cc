// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/ter/VdeTerDataFragmentSerializer.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

bool VdeTerMac::canChangeLinkId(const VdeTerTransmitSession& session) const
{
    const auto first = std::find_if(session.fragments.begin(), session.fragments.end(), [](const auto& fragment) {
        return !fragment.confirmed;
    });
    return std::all_of(first, session.fragments.end(), [](const auto& fragment) {
        return fragment.attempts == 0;
    });
}

void VdeTerMac::fragmentRemainingSegment(VdeTerTransmitSession& session, uint8_t linkId)
{
    const auto first = std::find_if(session.fragments.begin(), session.fragments.end(), [](const auto& fragment) {
        return !fragment.confirmed;
    });
    const auto offset = first == session.fragments.end() ?
        (session.fragments.empty() ? size_t(0) : session.segment.size()) : first->offset;
    session.fragments.erase(first, session.fragments.end());
    const auto capacity = size_t(physicallayer::getVdesPhyMode(linkId).informationBytes - 4 -
        VdeTerDataFragmentSerializer::HEADER_BYTES);
    for (auto begin = offset; begin < session.segment.size(); begin += capacity)
        session.fragments.push_back({begin, std::min(capacity, session.segment.size() - begin)});
}

} // namespace inet::vdes::ter
