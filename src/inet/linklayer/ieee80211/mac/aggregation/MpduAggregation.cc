//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/linklayer/ieee80211/mac/aggregation/MpduAggregation.h"

#include "inet/common/packet/chunk/ByteCountChunk.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211HtMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211VhtMode.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"

namespace inet {
namespace ieee80211 {

Register_Class(MpduAggregation);

static void padVhtPsdu(Packet *envelope, B psduLength)
{
    B apepLength(envelope->getDataLength());
    B remaining = psduLength - apepLength;
    // IEEE Std 802.11-2024, 10.12.6 and 10.12.7: align before writing EOF delimiters.
    B alignment = std::min(remaining, B((4 - apepLength.get<B>() % 4) % 4));
    if (alignment > B(0))
        envelope->insertAtBack(makeShared<ByteCountChunk>(alignment, 0));
    remaining -= alignment;
    auto eofDelimiter = makeShared<Ieee80211MpduSubframeHeader>();
    eofDelimiter->setEofTag(true);
    while (remaining >= B(4)) {
        envelope->insertAtBack(eofDelimiter);
        remaining -= B(4);
    }
    if (remaining > B(0))
        envelope->insertAtBack(makeShared<ByteCountChunk>(remaining, 0));
    envelope->addTag<physicallayer::Ieee80211VhtPsduReq>()->setPsduLength(B(envelope->getDataLength()));
}

B MpduAggregation::getVhtSingleMpduPsduLength(B mpduLength, const physicallayer::Ieee80211VhtDataMode& mode)
{
    return mode.getPsduLength(B(4) + mpduLength);
}

Packet *MpduAggregation::buildVhtSingleMpdu(const Packet *mpdu, const physicallayer::Ieee80211VhtDataMode& mode)
{
    auto length = mpdu->getDataLength();
    if (length <= b(0) || length.get<b>() % 8 != 0 || length > B(3895))
        throw cRuntimeError("Invalid MPDU length for the VHT single MPDU profile");
    auto envelope = std::make_unique<Packet>(mpdu->getName());
    auto delimiter = makeShared<Ieee80211MpduSubframeHeader>();
    delimiter->setLength(length.get<B>());
    delimiter->setEofTag(true);
    envelope->insertAtBack(delimiter);
    envelope->insertAtBack(mpdu->peekData());
    envelope->copyRegionTags(*mpdu, mpdu->getFrontOffset(), B(4), length);
    padVhtPsdu(envelope.get(), getVhtSingleMpduPsduLength(B(length), mode));
    return envelope.release();
}

static B computeMinimumStartDistance(const physicallayer::IIeee80211Mode *mode, int spacing)
{
    if (auto ht = dynamic_cast<const physicallayer::Ieee80211HtMode *>(mode))
        return ht->getMinimumMpduStartDistance(spacing);
    return check_and_cast<const physicallayer::Ieee80211VhtMode *>(mode)->getMinimumMpduStartDistance(spacing);
}

bool MpduAggregation::isPpduDurationValid(const physicallayer::IIeee80211Mode *mode, B length)
{
    if (auto ht = dynamic_cast<const physicallayer::Ieee80211HtMode *>(mode))
        return ht->isPpduDurationValid(length);
    auto vht = dynamic_cast<const physicallayer::Ieee80211VhtMode *>(mode);
    return vht && vht->isPpduDurationValid(length);
}

Packet *MpduAggregation::aggregateFrames(std::vector<Packet *> *frames)
{
    auto aggregate = buildAggregate(*frames, B(0));
    for (auto frame : *frames)
        delete frame;
    return aggregate;
}

B MpduAggregation::computeAggregateLength(const std::vector<Packet *>& frames, const physicallayer::IIeee80211Mode *mode,
        int minimumMpduStartSpacing) const
{
    bool vht = dynamic_cast<const physicallayer::Ieee80211VhtMode *>(mode) != nullptr;
    if (!vht && !dynamic_cast<const physicallayer::Ieee80211HtMode *>(mode))
        return B(0);
    B minimumDistance = computeMinimumStartDistance(mode, minimumMpduStartSpacing);
    B maxMemberLength(vht ? 11454 : 4095);
    B maxAggregateLength(vht ? 1048575 : 65535);
    B length(0);
    for (size_t i = 0; i < frames.size(); i++) {
        auto bits = frames[i]->getDataLength();
        if (bits <= b(0) || bits.get<b>() % 8 != 0 || bits > maxMemberLength)
            return B(0);
        B subframeLength = B(4) + B(bits);
        if (i + 1 != frames.size())
            subframeLength = B((std::max(subframeLength, minimumDistance).get<B>() + 3) / 4 * 4);
        length += subframeLength;
        if (length > maxAggregateLength)
            return B(0);
    }
    return length;
}

Packet *MpduAggregation::aggregateFrames(const std::vector<Packet *>& frames, const physicallayer::IIeee80211Mode *mode,
        int minimumMpduStartSpacing, B maxAggregateLength)
{
    if (maxAggregateLength < B(0))
        throw cRuntimeError("Maximum aggregate length must be nonnegative");
    B length = computeAggregateLength(frames, mode, minimumMpduStartSpacing);
    if (length == B(0) || length > maxAggregateLength || !isPpduDurationValid(mode, length))
        return nullptr;
    auto vht = dynamic_cast<const physicallayer::Ieee80211VhtMode *>(mode);
    std::unique_ptr<Packet> aggregate(buildAggregate(frames, computeMinimumStartDistance(mode, minimumMpduStartSpacing), vht != nullptr));
    if (vht)
        padVhtPsdu(aggregate.get(), vht->getDataMode()->getPsduLength(B(aggregate->getDataLength())));
    return aggregate.release();
}

Packet *MpduAggregation::buildAggregate(const std::vector<Packet *>& frames, B minimumStartDistance, bool vht) const
{
    EV_DEBUG << "Aggregating " << frames.size() << " packets into A-MPDU.\n";
    auto aggregatedFrame = std::make_unique<Packet>();
    std::string aggregatedName;
    for (size_t i = 0; i < frames.size(); i++) {
        auto mpduSubframeHeader = makeShared<Ieee80211MpduSubframeHeader>();
        auto frame = frames.at(i);
        auto mpdu = frame->peekData();
        auto mpduLength = mpdu->getChunkLength().get<B>();
        mpduSubframeHeader->setLength(vht ? mpduLength & 4095 : mpduLength);
        if (vht)
            mpduSubframeHeader->setLengthHigh(mpduLength >> 12);
        aggregatedFrame->insertAtBack(mpduSubframeHeader);
        aggregatedFrame->insertAtBack(mpdu);
        aggregatedFrame->getRegionTags().copyTags(frame->getRegionTags(), frame->getFrontOffset(),
                aggregatedFrame->getBackOffset() - frame->getDataLength(), frame->getDataLength());
        if (i + 1 != frames.size()) {
            // IEEE Std 802.11-2024, 9.7.1 and 10.12.3: alignment precedes zero-length delimiters.
            B subframeLength = B(4) + B(mpdu->getChunkLength());
            B alignedLength((subframeLength.get<B>() + 3) / 4 * 4);
            B paddingLength = alignedLength - subframeLength;
            if (paddingLength != B(0))
                aggregatedFrame->insertAtBack(makeShared<ByteCountChunk>(paddingLength, 0));
            while (alignedLength < minimumStartDistance) {
                aggregatedFrame->insertAtBack(makeShared<Ieee80211MpduSubframeHeader>());
                alignedLength += B(4);
            }
        }
        if (i != 0)
            aggregatedName.append("+");
        aggregatedName.append(frame->getName());
    }
    aggregatedFrame->setName(aggregatedName.c_str());
    EV_TRACE << "Created A-MPDU " << *aggregatedFrame << ".\n";
    return aggregatedFrame.release();
}

} /* namespace ieee80211 */
} /* namespace inet */

