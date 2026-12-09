//
// Copyright (C) 2026 INET Framework contributors
//
// SPDX-License-Identifier: LGPL-3.0-or-later
// Author: Miguel González-López
//


#include <cmath>
#include <cstring>

#include "inet/linklayer/ieee80211/mac/rateselection/Ieee80211PeerModeSelection.h"

namespace inet {
namespace ieee80211 {

using namespace inet::physicallayer;

namespace {

static const IIeee80211Mode *getLegacyFallback(const Ieee80211ModeSet *modeSet,
        const IIeee80211Mode *upperBoundMode, const MacAddress& peerAddress)
{
    auto upperBoundBitrate = upperBoundMode->getDataMode()->getNetBitrate();
    const IIeee80211Mode *legacyMode = nullptr;
    for (const auto *candidate : modeSet->getLegacyOperationalModes()) {
        if (!modeSet->getIsMandatory(candidate) || candidate->getDataMode()->getNetBitrate() > upperBoundBitrate)
            continue;
        if (legacyMode == nullptr ||
                candidate->getDataMode()->getNetBitrate() > legacyMode->getDataMode()->getNetBitrate())
            legacyMode = candidate;
    }
    // Preserve mode sets whose legacy operational set contains no mandatory
    // entry, while keeping the caller's rate as an upper bound.
    if (legacyMode == nullptr) {
        for (const auto *candidate : modeSet->getLegacyOperationalModes()) {
            if (candidate->getDataMode()->getNetBitrate() > upperBoundBitrate)
                continue;
            if (legacyMode == nullptr ||
                    candidate->getDataMode()->getNetBitrate() > legacyMode->getDataMode()->getNetBitrate())
                legacyMode = candidate;
        }
    }
    if (legacyMode == nullptr)
        throw cRuntimeError("No legacy operational mode at or below '%s' is available for peer %s",
                upperBoundMode->getName(), peerAddress.str().c_str());
    return legacyMode;
}

// IEEE Std 802.11-2024, 10.6.5.8: an individually addressed frame shall use
// a receiver-supported MCS/rate and CH_BANDWIDTH permitted by the BSS HT
// Operation. The directional negotiated state is the model's source of the
// receiver's capability advertisement.
static bool isCompatibleHtMode(const IIeee80211Mode *mode,
        const Ieee80211HtDirectionalCapabilities& receiverCapabilities, const Ieee80211HtOperation& operation)
{
    if (!receiverCapabilities.valid)
        return false;

    int mcsIndex = mode->getHtMcsIndex();
    if (mcsIndex < 0 || mcsIndex >= 77 || !receiverCapabilities.supportedMcs[mcsIndex])
        return false;

    auto bandwidth = mode->getDataMode()->getBandwidth();
    if (receiverCapabilities.supportedChannelWidths.count(bandwidth) == 0 ||
            bandwidth > operation.operatingChannelWidth)
        return false;

    // IEEE Std 802.11-2024, 10.17 and Table 9-224: a short guard interval
    // is usable only when the receiver advertised it for this channel width.
    if (mode->isHtShortGuardInterval()) {
        if (bandwidth == MHz(20))
            return receiverCapabilities.receiverShortGi20;
        if (bandwidth == MHz(40))
            return receiverCapabilities.receiverShortGi40;
        return false;
    }
    return true;
}

static bool isBetterHtMode(const IIeee80211Mode *candidate, const IIeee80211Mode *current)
{
    auto candidateBitrate = candidate->getDataMode()->getNetBitrate();
    auto currentBitrate = current->getDataMode()->getNetBitrate();
    if (candidateBitrate != currentBitrate)
        return candidateBitrate > currentBitrate;

    // The remaining tie-breaks are deliberately based only on the mode
    // contract, never on pointer identity or allocation order.
    if (candidate->isHtShortGuardInterval() != current->isHtShortGuardInterval())
        return !candidate->isHtShortGuardInterval();
    auto candidateBandwidth = candidate->getDataMode()->getBandwidth();
    auto currentBandwidth = current->getDataMode()->getBandwidth();
    if (candidateBandwidth != currentBandwidth)
        return candidateBandwidth < currentBandwidth;
    if (candidate->getHtMcsIndex() != current->getHtMcsIndex())
        return candidate->getHtMcsIndex() < current->getHtMcsIndex();
    // A mode set normally contains unique MCS/width/GI entries, but keeping a
    // final value-based key makes the choice total even for custom mode sets.
    return std::strcmp(candidate->getName(), current->getName()) < 0;
}

static const IIeee80211Mode *selectCompatibleMode(const Ieee80211ModeSet *modeSet,
        const IIeee80211Mode *mode, const MacAddress& peerAddress,
        const Ieee80211HtDirectionalCapabilities *receiverCapabilities, const Ieee80211HtOperation *operation,
        bool vhtFallback = false)
{
    if (mode == nullptr || (!vhtFallback && mode->getHtMcsIndex() < 0))
        return mode;
    if (modeSet == nullptr)
        throw cRuntimeError("Cannot select a peer-compatible HT mode without an IEEE 802.11 mode set");
    if (!modeSet->containsMode(mode))
        throw cRuntimeError("HT mode '%s' is not contained in IEEE 802.11 mode set '%s'",
                mode->getName(), modeSet->getName());

    if (receiverCapabilities == nullptr || !receiverCapabilities->valid)
        return getLegacyFallback(modeSet, mode, peerAddress);
    if (isCompatibleHtMode(mode, *receiverCapabilities, *operation))
        return mode;

    auto candidateBitrate = mode->getDataMode()->getNetBitrate();
    const IIeee80211Mode *bestMode = nullptr;
    for (int i = 0; i < modeSet->getNumModes(); i++) {
        const auto *candidate = modeSet->getMode(i);
        if (candidate->getHtMcsIndex() < 0 ||
                (vhtFallback && candidate->getDataMode()->getBandwidth() > mode->getDataMode()->getBandwidth()) ||
                candidate->getDataMode()->getNetBitrate() > candidateBitrate ||
                !isCompatibleHtMode(candidate, *receiverCapabilities, *operation))
            continue;
        if (bestMode == nullptr || isBetterHtMode(candidate, bestMode))
            bestMode = candidate;
    }
    return bestMode != nullptr ? bestMode : getLegacyFallback(modeSet, mode, peerAddress);
}

} // namespace

bool isPeerCompatibleMode(const Ieee80211ModeSet *modeSet,
        const Ieee80211Mib::PeerHtState *peerHtState, const IIeee80211Mode *mode,
        const Ieee80211HtOperation *operation, bool htEligible)
{
    if (!modeSet || !mode || !modeSet->containsMode(mode))
        return false;
    if (mode->getHtMcsIndex() < 0)
        return true;
    return htEligible && operation && peerHtState && peerHtState->valid && peerHtState->negotiatedCapabilities &&
        isCompatibleHtMode(mode, peerHtState->negotiatedCapabilities->localTxPeerRx, *operation);
}

const IIeee80211Mode *selectPeerCompatibleMode(const Ieee80211ModeSet *modeSet,
        const Ieee80211Mib::PeerHtState *peerHtState, const IIeee80211Mode *mode, const MacAddress& peerAddress,
        const Ieee80211HtOperation *operation, bool htEligible)
{
    const auto *negotiated = htEligible && operation && peerHtState && peerHtState->valid ? peerHtState->negotiatedCapabilities.get() : nullptr;
    return selectCompatibleMode(modeSet, mode, peerAddress,
            negotiated != nullptr ? &negotiated->localTxPeerRx : nullptr,
            operation);
}

const IIeee80211Mode *selectPeerCompatibleResponseMode(const Ieee80211ModeSet *modeSet,
        const Ieee80211Mib::PeerHtState *peerHtState, const IIeee80211Mode *mode,
        const MacAddress& peerAddress, ResponseQueryRole role,
        const Ieee80211HtOperation *operation, bool htEligible)
{
    const auto *negotiated = htEligible && operation && peerHtState && peerHtState->valid ? peerHtState->negotiatedCapabilities.get() : nullptr;
    const auto *direction = negotiated == nullptr ? nullptr :
            role == ResponseQueryRole::PREDICT ? &negotiated->localRxPeerTx : &negotiated->localTxPeerRx;
    return selectCompatibleMode(modeSet, mode, peerAddress, direction,
            operation);
}

const IIeee80211Mode *selectPeerCompatibleVhtMode(const Ieee80211ModeSet *modeSet,
        const Ieee80211VhtCapabilities& local, const Ieee80211VhtOperation& localOperation,
        const Ieee80211Mib::PeerVhtState *peer, const IIeee80211Mode *requested,
        const Ieee80211Mib::PeerHtState *peerHtState, const MacAddress& peerAddress, const Ieee80211HtOperation *htOperation)
{
    // IEEE Std 802.11-2024, 10.6.13.1 and 10.6.13.2 define directional
    // VHT MCS/NSS and long-GI rate support. Width capability and BSS width
    // are described in 9.4.2.156.2 (Table 9-313) and 11.38.1.
    // The requested-rate ceiling, highest-rate choice and legacy fallback
    // are model policy, not a prescribed IEEE rate-control algorithm.
    if (requested == nullptr || requested->getVhtMcsIndex() < 0)
        return requested;
    if (modeSet == nullptr)
        throw cRuntimeError("Cannot select a VHT mode without a mode set");
    const IIeee80211Mode *best = nullptr;
    auto ceiling = requested->getDataMode()->getNetBitrate();
    if (peer != nullptr) {
        const auto& remote = peer->advertisedCapabilities;
        auto compatible = [&](const IIeee80211Mode *mode) {
            int mcs = mode->getVhtMcsIndex();
            auto data = mode->getDataMode();
            int nss = data->getNumberOfSpatialStreams();
            auto width = data->getBandwidth();
            if (mcs < 0 || nss < 1 || nss > 8 || local.txMaxMcs[nss - 1] < mcs || remote.rxMaxMcs[nss - 1] < mcs ||
                    width > requested->getDataMode()->getBandwidth() || width > localOperation.channelWidth || width > peer->operation.channelWidth ||
                    (width > MHz(80) && (!local.supported160Mhz || !remote.supported160Mhz)))
                return false;
            // IEEE Std 802.11-2024, 10.17: receiver-advertised short GI for
            // the selected width and local activation are both required.
            // This model uses local capability flags as its activation limits.
            bool shortGi = mode->isVhtShortGuardInterval();
            bool giSupported = width == MHz(20) ? local.shortGi20 && remote.shortGi20 :
                    width == MHz(40) ? local.shortGi40 && remote.shortGi40 :
                    width == MHz(80) ? local.shortGi80 && remote.shortGi80 : local.shortGi160 && remote.shortGi160;
            if (shortGi && !giSupported)
                return false;
            // Highest Supported Long GI Data Rate limits refer to long-GI rate,
            // including when selecting a corresponding short-GI transmission.
            auto longGiRate = data->getNetBitrate();
            if (shortGi) {
                bool found = false;
                for (int i = 0; i < modeSet->getNumModes(); i++) {
                    auto counterpart = modeSet->getMode(i);
                    auto counterpartData = counterpart->getDataMode();
                    if (counterpart->getVhtMcsIndex() == mcs && counterpartData->getBandwidth() == width &&
                            counterpartData->getNumberOfSpatialStreams() == nss &&
                            !counterpart->isVhtShortGuardInterval()) {
                        longGiRate = counterpartData->getNetBitrate();
                        found = true;
                        break;
                    }
                }
                if (!found)
                    return false;
            }
            // IEEE Std 802.11-2024, 10.6.13.1/.2 and Table 9-315:
            // compare floor(long-GI rate in Mb/s), also for short-GI modes.
            int encodedRate = std::floor(longGiRate.get<Mbps>());
            return (nss == 1 && mcs <= 7) || ((local.txHighestLongGiRateMbps == 0 || encodedRate <= local.txHighestLongGiRateMbps) &&
                    (remote.rxHighestLongGiRateMbps == 0 || encodedRate <= remote.rxHighestLongGiRateMbps));
        };
        if (modeSet->containsMode(requested) && compatible(requested))
            return requested;
        for (int i = 0; i < modeSet->getNumModes(); i++) {
            auto mode = modeSet->getMode(i);
            if (mode->getDataMode()->getNetBitrate() <= ceiling && compatible(mode) &&
                    (best == nullptr || mode->getDataMode()->getNetBitrate() > best->getDataMode()->getNetBitrate()))
                best = mode;
        }
    }
    if (best != nullptr)
        return best;
    const auto *negotiated = htOperation && peerHtState && peerHtState->valid ? peerHtState->negotiatedCapabilities.get() : nullptr;
    return selectCompatibleMode(modeSet, requested, peerAddress,
            negotiated ? &negotiated->localTxPeerRx : nullptr,
            htOperation, true);
}

} // namespace ieee80211
} // namespace inet
