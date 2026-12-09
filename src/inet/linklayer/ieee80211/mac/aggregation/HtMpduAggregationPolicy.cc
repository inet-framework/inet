// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/ieee80211/mac/aggregation/HtMpduAggregationPolicy.h"

#include "inet/linklayer/ieee80211/mac/aggregation/MpduAggregation.h"
#include "inet/linklayer/ieee80211/mac/blockack/OriginatorBlockAckAgreement.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211HtMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211VhtMode.h"

namespace inet {
namespace ieee80211 {

Define_Module(HtMpduAggregationPolicy);

std::vector<Packet *> HtMpduAggregationPolicy::selectFrames(const std::vector<Packet *>& candidates,
        const MpduAggregationLimits& limits) const
{
    auto htMode = dynamic_cast<const physicallayer::Ieee80211HtMode *>(limits.mode);
    auto vhtMode = dynamic_cast<const physicallayer::Ieee80211VhtMode *>(limits.mode);
    bool htSupported = htMode && !htMode->isHtShortGuardInterval() &&
            htMode->getPreambleMode()->getPreambleFormat() == physicallayer::Ieee80211HtPreambleMode::HT_PREAMBLE_MIXED;
    bool vhtSupported = vhtMode && !vhtMode->isVhtShortGuardInterval() &&
            vhtMode->getDataMode()->getNumberOfSpatialStreams() == 1 && vhtMode->getDataMode()->getBandwidth() <= MHz(80);
    if (!htSupported && !vhtSupported)
        return {};
    std::vector<Packet *> selected;
    MpduAggregation builder;
    std::set<int> sequences;
    for (auto packet : candidates) {
        auto header = dynamicPtrCast<const Ieee80211DataHeader>(packet->peekAtFront<Ieee80211MacHeader>());
        if (!header || packet->getDataLength() > limits.maxMemberLength ||
                header->getType() != ST_DATA_WITH_QOS || header->getReceiverAddress().isMulticast() ||
                header->getReceiverAddress() != limits.receiver || header->getTransmitterAddress() != limits.transmitter ||
                header->getTid() != limits.tid || header->getAMsduPresent() || header->getMoreFragments() ||
                header->getFragmentNumber() != 0 || !header->getSequenceNumber().isSpecified())
            break;
        int distance = OriginatorBlockAckAgreement::computeSequenceDistance(limits.windowStart, header->getSequenceNumber());
        if (distance >= limits.windowSize || !sequences.insert(header->getSequenceNumber().get()).second ||
                selected.size() >= size_t(std::min(64, limits.windowSize)))
            break;
        selected.push_back(packet);
        B length = builder.computeAggregateLength(selected, limits.mode, limits.minimumMpduStartSpacing);
        if (length == B(0) || length > limits.maxLength || !MpduAggregation::isPpduDurationValid(limits.mode, length)) {
            selected.pop_back();
            break;
        }
    }
    return selected;
}

} // namespace ieee80211
} // namespace inet
