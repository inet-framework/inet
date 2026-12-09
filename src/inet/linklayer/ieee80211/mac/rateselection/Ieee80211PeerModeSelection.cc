//
// Copyright (C) 2026 INET Framework contributors
//
// SPDX-License-Identifier: LGPL-3.0-or-later
// Author: Miguel González-López
//


#include <cstring>

#include "inet/linklayer/ieee80211/mac/rateselection/Ieee80211PeerModeSelection.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211HtMode.h"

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
        const Ieee80211HtDirectionalCapabilities *receiverCapabilities, const Ieee80211HtOperation *operation)
{
    if (mode == nullptr || mode->getHtMcsIndex() < 0)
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
        const Ieee80211Mib::PeerHtState *peerHtState, const IIeee80211Mode *mode)
{
    if (!modeSet || !mode || !modeSet->containsMode(mode))
        return false;
    if (mode->getHtMcsIndex() < 0)
        return true;
    return peerHtState && peerHtState->valid &&
        isCompatibleHtMode(mode, peerHtState->negotiatedCapabilities.localTxPeerRx, peerHtState->negotiatedCapabilities.operation);
}

const IIeee80211Mode *selectPeerCompatibleMode(const Ieee80211ModeSet *modeSet,
        const Ieee80211Mib::PeerHtState *peerHtState, const IIeee80211Mode *mode, const MacAddress& peerAddress)
{
    const auto *negotiated = peerHtState != nullptr && peerHtState->valid ? &peerHtState->negotiatedCapabilities : nullptr;
    return selectCompatibleMode(modeSet, mode, peerAddress,
            negotiated != nullptr ? &negotiated->localTxPeerRx : nullptr,
            negotiated != nullptr ? &negotiated->operation : nullptr);
}

const IIeee80211Mode *selectPeerCompatibleResponseMode(const Ieee80211ModeSet *modeSet,
        const Ieee80211Mib::PeerHtState *peerHtState, const IIeee80211Mode *mode,
        const MacAddress& peerAddress, ResponseQueryRole role)
{
    const auto *negotiated = peerHtState != nullptr && peerHtState->valid ? &peerHtState->negotiatedCapabilities : nullptr;
    const auto *direction = negotiated == nullptr ? nullptr :
            role == ResponseQueryRole::PREDICT ? &negotiated->localRxPeerTx : &negotiated->localTxPeerRx;
    return selectCompatibleMode(modeSet, mode, peerAddress, direction,
            negotiated != nullptr ? &negotiated->operation : nullptr);
}

const IIeee80211Mode *selectPeerLegacyMode(const Ieee80211ModeSet *modeSet, const Ieee80211Mib *mib,
        const IIeee80211Mode *mode, const MacAddress& peerAddress)
{
    auto peer = mib->findPeerRateSet(peerAddress);
    if (!peer || !peer->operational.known)
        return mode;
    const IIeee80211Mode *selected = nullptr;
    const IIeee80211Mode *higher = nullptr;
    const auto& local = mib->getLocalRateSet().operational;
    for (auto candidate : modeSet->getLegacyOperationalModes()) {
        auto rate = candidate->getDataMode()->getNetBitrate();
        if (!peer->operational.legacyRates.count(rate) || (local.known && !local.legacyRates.count(rate)))
            continue;
        if (rate <= mode->getDataMode()->getNetBitrate()) {
            if (!selected || rate > selected->getDataMode()->getNetBitrate())
                selected = candidate;
        }
        else if (!higher || rate < higher->getDataMode()->getNetBitrate())
            higher = candidate;
    }
    if (!selected)
        selected = higher;
    if (!selected)
        throw cRuntimeError("No compatible legacy operational mode for peer %s", peerAddress.str().c_str());
    return selected;
}

const IIeee80211Mode *selectAckCtsResponseMode(const Ieee80211ModeSet *modeSet, const Ieee80211Mib *mib,
        const IIeee80211Mode *elicitingMode, const IIeee80211Mode *configuredMode,
        bool cts, const MacAddress& peerAddress, ResponseQueryRole role, b responseLength)
{
    using Class = IIeee80211Mode::ModulationClass;
    auto receivedClass = elicitingMode->getModulationClass();
    // IEEE Std 802.11-2024, 10.6.6.1(a)(2): CTS to an HT RTS uses an HT PPDU.
    if (cts && receivedClass == Class::HT) {
        auto peer = mib ? mib->findPeerHtState(peerAddress) : nullptr;
        const auto *negotiated = peer && peer->valid ? &peer->negotiatedCapabilities : nullptr;
        const auto *basic = negotiated ? &negotiated->operation.basicMcsSupported : nullptr;
        bool haveBasic = basic && std::any_of(basic->begin(), basic->end(), [](bool value) { return value; });
        auto received = dynamic_cast<const Ieee80211HtMode *>(elicitingMode);
        const IIeee80211Mode *primary = nullptr;
        for (int i = 0; i < modeSet->getNumModes(); i++) {
            auto candidate = dynamic_cast<const Ieee80211HtMode *>(modeSet->getMode(i));
            if (!candidate)
                continue;
            auto mcs = candidate->getHtMcsIndex();
            auto data = candidate->getDataMode();
            auto receivedData = received->getDataMode();
            if (mcs < 0 || mcs >= 32 || mcs > elicitingMode->getHtMcsIndex() ||
                    (haveBasic ? !(*basic)[mcs] : mcs > 7) ||
                    data->getBandwidth() != receivedData->getBandwidth() ||
                    data->getNumberOfSpatialStreams() > receivedData->getNumberOfSpatialStreams() ||
                    candidate->isHtShortGuardInterval() ||
                    data->getModulation()->getSubcarrierModulation()->getConstellationSize() >
                        receivedData->getModulation()->getSubcarrierModulation()->getConstellationSize() ||
                    data->getCode()->getForwardErrorCorrection()->getCodeRate() >
                        receivedData->getCode()->getForwardErrorCorrection()->getCodeRate())
                continue;
            if (negotiated) {
                const auto& receiver = role == ResponseQueryRole::RESPOND ?
                    negotiated->peerAdvertisement : negotiated->localAdvertisement;
                if (!receiver.rxMcsSupported[mcs])
                    continue;
            }
            if (!primary || data->getNumberOfSpatialStreams() > primary->getDataMode()->getNumberOfSpatialStreams() ||
                    (data->getNumberOfSpatialStreams() == primary->getDataMode()->getNumberOfSpatialStreams() &&
                     mcs > primary->getHtMcsIndex()))
                primary = candidate;
        }
        if (!primary)
            throw cRuntimeError("No compatible HT CTS response mode for '%s'", elicitingMode->getName());
        if (configuredMode && elicitingMode->isHtShortGuardInterval() &&
                configuredMode->getModulationClass() == Class::HT &&
                configuredMode->getHtMcsIndex() == primary->getHtMcsIndex() &&
                configuredMode->getDataMode()->getBandwidth() == primary->getDataMode()->getBandwidth() &&
                configuredMode->getDuration(responseLength) == primary->getDuration(responseLength)) {
            if (!negotiated || isCompatibleHtMode(configuredMode,
                    role == ResponseQueryRole::RESPOND ? negotiated->localTxPeerRx : negotiated->localRxPeerTx,
                    negotiated->operation))
                return configuredMode;
        }
        return primary;
    }

    // IEEE Std 802.11-2024, 10.6.6.5.2 and 10.6.6.5.4: select the
    // highest qualifying basic rate, then mandatory rate, and allow an
    // alternate only when the response airtime and modulation class match.
    auto referenceRate = elicitingMode->getNonHtReferenceRate();
    bool highThroughput = receivedClass == Class::HT || receivedClass == Class::VHT;
    auto matchesClass = [&](const IIeee80211Mode *candidate) {
        auto modulation = candidate->getModulationClass();
        if (highThroughput)
            return modulation == Class::OFDM || modulation == Class::ERP_OFDM;
        return modulation == receivedClass && candidate->getLegacyPreambleType() == elicitingMode->getLegacyPreambleType();
    };
    auto basic = mib ? &mib->getBssRateSet().basic : nullptr;
    const IIeee80211Mode *primary = nullptr;
    for (bool useBasic : {true, false}) {
        if (useBasic && (!basic || !basic->known))
            continue;
        for (auto candidate : modeSet->getLegacyOperationalModes()) {
            auto rate = candidate->getDataMode()->getNetBitrate();
            bool eligible = useBasic ? basic->legacyRates.count(rate) != 0 : modeSet->getIsMandatory(candidate);
            if (eligible && matchesClass(candidate) && rate <= referenceRate &&
                    (!primary || rate > primary->getDataMode()->getNetBitrate()))
                primary = candidate;
        }
        if (primary)
            break;
    }
    if (!primary)
        throw cRuntimeError("No legal ACK or CTS response mode for '%s'", elicitingMode->getName());
    if (configuredMode && modeSet->containsMode(configuredMode) && matchesClass(configuredMode) &&
            configuredMode->getModulationClass() == primary->getModulationClass() &&
            ((basic && basic->known && basic->legacyRates.count(configuredMode->getDataMode()->getNetBitrate())) ||
                    modeSet->getIsMandatory(configuredMode)) &&
            configuredMode->getDuration(responseLength) == primary->getDuration(responseLength))
        return configuredMode;
    return primary;
}

} // namespace ieee80211
} // namespace inet
