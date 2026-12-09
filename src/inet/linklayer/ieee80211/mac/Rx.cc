//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (local interframe timing and TXOP reservation state)
//


#include "inet/linklayer/ieee80211/mac/Rx.h"

#include "inet/linklayer/ieee80211/mac/aggregation/MpduDeaggregation.h"

#include "inet/common/ModuleAccess.h"
#include "inet/common/checksum/Checksum.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211InterframeInd_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/IIeee80211ChannelAccess.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Radio.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211RadioChannelChangedDetails.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Mac.h"
#include "inet/linklayer/ieee80211/mac/contract/IContention.h"
#include "inet/linklayer/ieee80211/mac/contract/ITx.h"

namespace inet {
namespace ieee80211 {

using namespace inet::physicallayer;

simsignal_t Rx::navChangedSignal = cComponent::registerSignal("navChanged");

Define_Module(Rx);

Rx::Rx()
{
}

Rx::~Rx()
{
    if (radio) {
        auto radioModule = check_and_cast<cModule *>(radio.get());
        for (auto signal : {receptionStartedSignal, receptionEndedSignal, transmissionStartedSignal,
                transmissionEndedSignal, FlatRadioBase::listeningChangedSignal, IRadio::radioModeChangedSignal,
                Ieee80211Radio::channelCcaChangedSignal, Ieee80211Radio::radioChannelChangedSignal})
            radioModule->unsubscribe(signal, this);
    }
    cancelAndDelete(endNavTimer);
    cancelAndDelete(endTxnavTimer);
}

void Rx::initialize(int stage)
{
    ModeSetModuleBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        mib.reference(this, "mibModule", true);
        recipientAckPolicy.reference(this, "recipientAckPolicyModule", *par("recipientAckPolicyModule").stringValue() != '\0');
        mac = check_and_cast<Ieee80211Mac *>(getParentModule());
        auto radioModule = getConnectedGate<IRadio>(mac->gate("lowerLayerOut"))->getOwnerModule();
        radio = check_and_cast<IRadio *>(radioModule);
        for (auto signal : {receptionStartedSignal, receptionEndedSignal, transmissionStartedSignal,
                transmissionEndedSignal, FlatRadioBase::listeningChangedSignal, IRadio::radioModeChangedSignal,
                Ieee80211Radio::channelCcaChangedSignal, Ieee80211Radio::radioChannelChangedSignal})
            radioModule->subscribe(signal, this);
        endNavTimer = new cMessage("NAV");
        endTxnavTimer = new cMessage("endTxnavTimer");
        WATCH(address);
        WATCH(receptionState);
        WATCH(transmissionState);
        WATCH(receivedPart);
        WATCH(mediumFree);
        WATCH_EXPR("rxStatus", getRxStatusTxt());
    }
    // TODO INITSTAGE
    else if (stage == INITSTAGE_NETWORK_INTERFACE_CONFIGURATION) {
        address = mac->getAddress();
        recomputeMediumFree();
    }
}

std::string Rx::getRxStatusTxt() const
{
    if (contentionFree)
        return "FREE";
    std::string s = "BUSY (";
    bool addSpace = false;
    if (transmissionState != IRadio::TRANSMISSION_STATE_UNDEFINED) {
        switch (transmissionState) {
            case IRadio::TRANSMISSION_STATE_IDLE: s += "Tx-Idle"; break;
            case IRadio::TRANSMISSION_STATE_TRANSMITTING: s += "Tx"; break;
            default: break;
        }
        addSpace = true;
    }
    else {
        switch (receptionState) {
            case IRadio::RECEPTION_STATE_UNDEFINED: s += "Switching"; break;
            case IRadio::RECEPTION_STATE_IDLE: s += "Rx-Idle"; break;
            case IRadio::RECEPTION_STATE_BUSY: s += "Noise"; break;
            case IRadio::RECEPTION_STATE_RECEIVING: s += "Recv"; break;
            default: break;
        }
        addSpace = true;
    }
    if (endNavTimer->isScheduled())
        s += std::string(addSpace ? " " : "") + "NAV";
    if (getTxnavRemaining() > 0)
        s += " TXNAV";
    if (contentionBlocked)
        s += " HCF";
    s += ")";
    return s;
}

void Rx::handleMessage(cMessage *msg)
{
    if (msg == endNavTimer) {
        navHolder = MacAddress::UNSPECIFIED_ADDRESS;
        EV_INFO << "The radio channel has become free according to the NAV" << std::endl;
        emit(navChangedSignal, SimTime::ZERO);
        recomputeMediumFree();
    }
    else if (msg == endTxnavTimer) {
        recomputeMediumFree();
    }
    else
        throw cRuntimeError("Unexpected self message");
}

bool Rx::lowerFrameReceived(Packet *packet)
{
    Enter_Method("lowerFrameReceived(\"%s\")", packet->getName());
    take(packet);

    // A failed HT header supplies no decoded Aggregation property. Refuse its container before MAC peeks.
    // Aggregate containers use the separate member acceptance path.
    auto aggregate = packet->findTag<Ieee80211AmpduInd>();
    bool isFrameOk = !(aggregate && (!aggregate->getHeaderSuccessful() || !aggregate->getContentComplete() ||
            aggregate->getAggregation())) && isFcsOk(packet);
    attachInterframeResult(packet, isFrameOk);
    if (isFrameOk) {
        EV_INFO << "Received frame from PHY: " << packet << endl;
        const auto& header = packet->peekAtFront<Ieee80211MacHeader>();
        if (header->getReceiverAddress() != address && isNavRelevant(packet)) {
            MacAddress holder;
            auto relation = packet->findTag<Ieee80211InterframeInd>();
            if (requiresSecondaryChannelCheck()) {
                if (header->getType() == ST_CTS) {
                    if (relation && relation->getRelated() && navHolder == header->getReceiverAddress() && endNavTimer->isScheduled())
                        holder = navHolder;
                    else if (relation && !relation->getRelated() && !endNavTimer->isScheduled())
                        holder = header->getReceiverAddress();
                }
                else if (auto addressed = dynamicPtrCast<const Ieee80211TwoAddressHeader>(header)) {
                    holder = addressed->getTransmitterAddress();
                    if (header->getType() == ST_RTS && packet->findTag<Ieee80211BandwidthSignalingInd>())
                        holder.setAddressByte(0, holder.getAddressByte(0) & 0xFE);
                }
                if (holder.isMulticast() || !mib->findPeerRateSet(holder))
                    holder = MacAddress::UNSPECIFIED_ADDRESS;
            }
            setOrExtendNav(header->getDurationField(), holder);
        }
        return true;
    }
    else {
        EV_INFO << "Received an erroneous frame from PHY, dropping it." << std::endl;
        PacketDropDetails details;
        details.setReason(INCORRECTLY_RECEIVED);
        emit(packetDroppedSignal, packet, &details);
        delete packet;
        for (auto contention : contentions)
            contention->corruptedFrameReceived();
        return false;
    }
}

AmpduReception Rx::lowerAggregateReceived(Packet *packet)
{
    Enter_Method("lowerAggregateReceived");
    take(packet);
    AmpduReception result;
    auto indication = packet->findTag<Ieee80211AmpduInd>();
    auto mode = packet->findTag<Ieee80211ModeInd>();
    bool vht = mode && mode->getMode()->getVhtMcsIndex() >= 0;
    auto topology = std::make_shared<AmpduTopology>();
    result.topology = topology;
    if (indication && indication->getHeaderSuccessful() && indication->getAggregation() && indication->getContentComplete()) {
        topology->length = B(packet->getDataLength());
        bool first = true;
        B parsedEnd(0);
        bool complete = MpduDeaggregation::visitSubframes(packet, B(0), topology->length,
                [&](const auto&, B offset, bool valid) {
                    topology->delimiters.push_back({offset, valid});
                    parsedEnd = offset + B(4);
                    if (!valid)
                        first = false;
                },
                [&](const Ptr<const Chunk>& mpdu, B offset) {
                    B length(mpdu->getChunkLength());
                    parsedEnd = offset + length;
                    topology->members.push_back({offset, {}, first});
                    first = false;
                    auto member = std::make_unique<Packet>(packet->getName(), mpdu);
                    member->getRegionTags().copyTags(packet->getRegionTags(), packet->getFrontOffset() + offset,
                            member->getFrontOffset(), length);
                    member->copyTags(*packet);
                    member->removeTagIfPresent<Ieee80211AmpduInd>();
                    // Chunk flags retain the cached PHY outcome before every FCS mode.
                    bool correct = length >= B(4) && mpdu->isCorrect() &&
                            member->hasAtBack<Ieee80211MacTrailer>(B(4)) &&
                            isFcsOk(member.get()) && member->hasAtFront<Ieee80211MacHeader>();
                    if (!correct) {
                        PacketDropDetails details;
                        details.setReason(INCORRECTLY_RECEIVED);
                        emit(packetDroppedSignal, member.get(), &details);
                        return;
                    }
                    result.anyCorrect = true;
                    const auto& header = member->peekAtFront<Ieee80211MacHeader>();
                    if (header->getReceiverAddress() != address && isNavRelevant(packet))
                        setOrExtendNav(header->getDurationField());
                    if (auto data = dynamicPtrCast<const Ieee80211DataHeader>(header)) {
                        if (data->getSequenceNumber().isSpecified())
                            topology->members.back().sequence = data->getSequenceNumber();
                    }
                    result.members.push_back({std::move(member), offset});
                }, vht);
        if (!complete && parsedEnd < topology->length)
            topology->delimiters.push_back({parsedEnd, false});
    }
    Ptr<const Ieee80211MacHeader> header;
    if (result.anyCorrect) {
        header = result.members.front().packet->peekAtFront<Ieee80211MacHeader>();
        if (auto data = dynamicPtrCast<const Ieee80211DataHeader>(header)) {
            topology->transmitter = data->getTransmitterAddress();
            topology->receiver = data->getReceiverAddress();
            topology->tid = data->getTid();
        }
    }
    attachInterframeResult(packet, result.anyCorrect, header, topology);
    // IEEE Std 802.11-2024, 10.3.2.3.7: any correct MPDU excludes EIFS for this PPDU.
    if (!result.anyCorrect) {
        for (auto contention : contentions)
            contention->corruptedFrameReceived();
    }
    return result;
}

void Rx::frameTransmitted(simtime_t durationField)
{
    Enter_Method("frameTransmitted");
    // the txIndex that transmitted the frame should already own the TXOP, so
    // it has no need to (and should not) check the NAV.
    setOrExtendNav(durationField);
}

bool Rx::isReceptionInProgress() const
{
    return receptionState == IRadio::RECEPTION_STATE_RECEIVING &&
           (receivedPart == IRadioSignal::SIGNAL_PART_WHOLE || receivedPart == IRadioSignal::SIGNAL_PART_DATA);
}

bool Rx::isFcsOk(Packet *packet) const
{
    if (packet->hasBitError() || !packet->peekData()->isCorrect())
        return false;
    else {
        const auto& trailer = packet->peekAtBack<Ieee80211MacTrailer>(B(4));
        switch (trailer->getFcsMode()) {
            case FCS_DECLARED_INCORRECT:
                return false;
            case FCS_DECLARED_CORRECT:
                return true;
            case FCS_COMPUTED: {
                const auto& fcsBytes = packet->peekDataAt<BytesChunk>(B(0), packet->getDataLength() - trailer->getChunkLength());
                auto bufferLength = fcsBytes->getChunkLength().get<B>();
                auto buffer = new uint8_t[bufferLength];
                fcsBytes->copyToBuffer(buffer, bufferLength);
                auto computedFcs = ethernetFcs(buffer, bufferLength);
                delete[] buffer;
                return computedFcs == trailer->getFcs();
            }
            default:
                throw cRuntimeError("Unknown FCS mode");
        }
    }
}

void Rx::recomputeMediumFree()
{
    bool oldMediumFree = mediumFree;
    bool oldContentionFree = contentionFree;
    auto radioMode = radio->getRadioMode();
    // Mode changes are published before the matching reception and transmission states.
    bool receptive = (radioMode == IRadio::RADIO_MODE_RECEIVER && transmissionState == IRadio::TRANSMISSION_STATE_UNDEFINED) ||
                     (radioMode == IRadio::RADIO_MODE_TRANSCEIVER && transmissionState == IRadio::TRANSMISSION_STATE_IDLE);
    auto channelAccess = dynamic_cast<const IIeee80211ChannelAccess *>(radio.getNullable());
    bool physicalIdle = channelAccess && channelAccess->hasGroupedCca() ? !channelAccess->isPrimaryCcaBusy() :
            receptionState == IRadio::RECEPTION_STATE_IDLE;
    mediumFree = physicalIdle && receptive && !endNavTimer->isScheduled();
    // IEEE Std 802.11-2024, 10.23.2.2: active TXNAV excludes local contention.
    contentionFree = mediumFree && getTxnavRemaining() == 0 && !contentionBlocked;
    if (contentionFree != oldContentionFree) {
        for (auto contention : contentions)
            contention->mediumStateChanged(contentionFree);
    }
    if (mediumFree && !oldMediumFree)
        mac->sendDownPendingRadioConfigMsg();
}

bool Rx::requiresSecondaryChannelCheck() const
{
    auto channelAccess = dynamic_cast<const IIeee80211ChannelAccess *>(radio.getNullable());
    return channelAccess && channelAccess->hasBondedChannel();
}

bool Rx::secondaryChannelsIdle(Hz width, simtime_t interval) const
{
    if (width <= MHz(20))
        return true;
    auto channelAccess = dynamic_cast<const IIeee80211ChannelAccess *>(radio.getNullable());
    return !channelAccess || !channelAccess->hasBondedChannel() || channelAccess->hasSecondaryChannelsBeenIdle(width, interval);
}

void Rx::receptionStateChanged(IRadio::ReceptionState state)
{
    Enter_Method("receptionStateChanged");
    discardExpiredReception();
    if (state == IRadio::RECEPTION_STATE_BUSY)
        invalidateFutureInterframeHistory();
    else if (state == IRadio::RECEPTION_STATE_IDLE && activeReception) {
        activeReception.reset();
        precedingFrame.reset();
    }
    receptionState = state;
    recomputeMediumFree();
}

void Rx::receivedSignalPartChanged(IRadioSignal::SignalPart part)
{
    Enter_Method("receivedSignalPartChanged");
    receivedPart = part;
    recomputeMediumFree();
}

void Rx::transmissionStateChanged(IRadio::TransmissionState state)
{
    Enter_Method("transmissionStateChanged");
    transmissionState = state;
    recomputeMediumFree();
}

void Rx::setOrExtendNav(simtime_t navInterval)
{
    setOrExtendNav(navInterval, MacAddress::UNSPECIFIED_ADDRESS);
}

bool Rx::isNavRelevant(const Packet *packet) const
{
    // IEEE Std 802.11-2024, 11.38.5: primary NAV excludes a PPDU wholly outside the primary channel.
    if (!requiresSecondaryChannelCheck())
        return true;
    auto band = packet->findTag<SignalBandInd>();
    if (!band || !std::isfinite(band->getCenterFrequency().get()) || band->getCenterFrequency() <= Hz(0) ||
            !std::isfinite(band->getBandwidth().get()) || band->getBandwidth() <= Hz(0))
        return true;
    if (!std::isfinite(primaryCenterFrequency.get()))
        return true;
    auto low = band->getCenterFrequency() - band->getBandwidth() / 2;
    auto high = band->getCenterFrequency() + band->getBandwidth() / 2;
    return low < primaryCenterFrequency + MHz(10) && high > primaryCenterFrequency - MHz(10);
}

bool Rx::permitsCtsFor(const MacAddress& holder) const
{
    return !endNavTimer->isScheduled() || (!holder.isUnspecified() && holder == navHolder);
}

void Rx::setOrExtendNav(simtime_t navInterval, const MacAddress& holder)
{
    ASSERT(navInterval >= 0);
    if (navInterval > 0) {
        simtime_t endNav = simTime() + navInterval;
        if (endNavTimer->isScheduled()) {
            simtime_t oldEndNav = endNavTimer->getArrivalTime();
            if (endNav < oldEndNav)
                return; // never decrease NAV
            emit(navChangedSignal, endNavTimer->getArrivalTime() - simTime());
            cancelEvent(endNavTimer);
        }
        else
            emit(navChangedSignal, SimTime::ZERO);
        navHolder = holder;
        EV_INFO << "Setting NAV to " << navInterval << std::endl;
        scheduleAt(endNav, endNavTimer);
        emit(navChangedSignal, endNav - simTime());
        recomputeMediumFree();
    }
}

void Rx::registerContention(IContention *contention)
{
    contention->mediumStateChanged(contentionFree);
    contentions.push_back(contention);
}

simtime_t Rx::getTxnavRemaining() const
{
    return endTxnavTimer && endTxnavTimer->isScheduled() ?
        std::max(SIMTIME_ZERO, endTxnavTimer->getArrivalTime() - simTime()) : SIMTIME_ZERO;
}

void Rx::successfulFrameTransmitted(simtime_t ppduEnd, simtime_t durationField)
{
    Enter_Method("successfulFrameTransmitted");
    ASSERT(durationField >= 0);
    // IEEE Std 802.11-2024, 10.23.2.2: the latest successful holder field replaces TXNAV.
    // The countdown starts at PPDU end, not at response reception.
    cancelEvent(endTxnavTimer);
    auto endpoint = ppduEnd + durationField;
    if (durationField > 0 && endpoint > simTime())
        scheduleAt(endpoint, endTxnavTimer);
    recomputeMediumFree();
}

void Rx::setContentionBlocked(bool blocked)
{
    Enter_Method("setContentionBlocked");
    contentionBlocked = blocked;
    recomputeMediumFree();
}

void Rx::discardExpiredReception()
{
    if (completedReception && completedReception->end < simTime())
        completedReception.reset();
}

void Rx::invalidateFutureInterframeHistory()
{
    precedingFrame.reset();
    activeReception.reset();
    if (completedReception)
        completedReception->mayBecomePredecessor = false;
}

void Rx::invalidateInterframeHistory()
{
    Enter_Method("invalidateInterframeHistory");
    invalidateFutureInterframeHistory();
    completedReception.reset();
    ambiguityEnd = -1;
    transmittedBlockAckAggregate.reset();
}

void Rx::observeReceptionStart(const IReception *reception)
{
    auto start = reception->getStartTime();
    auto end = reception->getEndTime();
    if (completedReception)
        completedReception->mayBecomePredecessor = false;
    if (start < ambiguityEnd || (activeReception && start < activeReception->end)) {
        ambiguityEnd = std::max(ambiguityEnd, end);
        if (activeReception)
            ambiguityEnd = std::max(ambiguityEnd, activeReception->end);
        invalidateFutureInterframeHistory();
        return;
    }
    ambiguityEnd = -1;
    activeReception = ReceptionEvidence{start, end, precedingFrame,
        modeSet ? modeSet->getSifsTime() : SIMTIME_ZERO,
        modeSet ? modeSet->getSlotTime() / 10 : SIMTIME_ZERO, true};
    // IEEE Std 802.11-2024, 10.27.3.1, 10.27.3.3, and 11.38.1: freeze BSS permission at reception start.
    activeReception->rifsPermitted = recipientAckPolicy && modeSet &&
        modeSet->getPhyType() == Ieee80211ModeSet::PhyType::HT &&
        (mib->mode == Ieee80211Mib::INDEPENDENT || mib->mode == Ieee80211Mib::MESH ||
            (mib->hasHtOperation() && mib->getHtOperation().rifsMode));
    if (activeReception->rifsPermitted)
        activeReception->rifs = modeSet->getReferenceMode()->getRifsTime();
    precedingFrame.reset();
}

void Rx::observeReceptionEnd(const IReception *reception)
{
    if (activeReception && activeReception->start == reception->getStartTime() &&
            activeReception->end == reception->getEndTime()) {
        completedReception = std::move(activeReception);
        activeReception.reset();
    }
}

Ptr<const Ieee80211MacHeader> Rx::getTransmittedMacHeader(const ITransmission *transmission) const
{
    auto packet = transmission ? transmission->getPacket() : nullptr;
    if (!packet || !packet->findTag<PacketProtocolTag>() || packet->getDataLength() <= b(0))
        return nullptr;
    auto protocol = packet->getTag<PacketProtocolTag>()->getProtocol();
    if (protocol != &Protocol::ieee80211FhssPhy && protocol != &Protocol::ieee80211IrPhy &&
            protocol != &Protocol::ieee80211DsssPhy && protocol != &Protocol::ieee80211HrDsssPhy &&
            protocol != &Protocol::ieee80211OfdmPhy && protocol != &Protocol::ieee80211ErpOfdmPhy &&
            protocol != &Protocol::ieee80211HtPhy && protocol != &Protocol::ieee80211VhtPhy)
        return nullptr;
    // Optional evidence must not turn an unsupported representation into a MAC error.
    try {
        int flags = Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_INCOMPLETE | Chunk::PF_ALLOW_IMPROPERLY_REPRESENTED;
        auto phy = Ieee80211Radio::peekIeee80211PhyHeaderAtFront(packet, b(-1), flags);
        if (!phy->isCorrect() || phy->isIncomplete() || phy->isImproperlyRepresented() ||
                phy->getChunkLength() <= b(0) || phy->getChunkLength() + LENGTH_ACK > packet->getDataLength())
            return nullptr;
        auto mac = packet->peekAt<Ieee80211MacHeader>(phy->getChunkLength(), b(-1), flags);
        return mac->isCorrect() && !mac->isIncomplete() && !mac->isImproperlyRepresented() ? mac : nullptr;
    }
    catch (const cRuntimeError&) {
        return nullptr;
    }
}

bool Rx::isCompletedAck(const ITransmission *transmission) const
{
    auto header = getTransmittedMacHeader(transmission);
    return header && header->getType() == ST_ACK;
}

void Rx::attachInterframeResult(Packet *packet, bool accepted,
        const Ptr<const Ieee80211MacHeader>& acceptedHeader, std::shared_ptr<const AmpduTopology> topology)
{
    discardExpiredReception();
    auto time = packet->findTag<SignalTimeInd>();
    if (!time || time->getStartTime() < SIMTIME_ZERO || time->getEndTime() <= time->getStartTime()) {
        invalidateFutureInterframeHistory();
        if (accepted) {
            auto interval = packet->addTagIfAbsent<Ieee80211InterframeInd>();
            interval->setRelated(false);
            interval->setBlockAckContext({});
        }
        return;
    }
    bool related = false;
    BlockAckReceiveContext context;
    if (completedReception && completedReception->start == time->getStartTime() &&
            completedReception->end == time->getEndTime()) {
        auto evidence = std::move(*completedReception);
        completedReception.reset();
        if (accepted) {
            auto header = acceptedHeader ? acceptedHeader : packet->peekAtFront<Ieee80211MacHeader>();
            auto twoAddress = dynamicPtrCast<const Ieee80211TwoAddressHeader>(header);
            auto indication = packet->findTag<Ieee80211ModeInd>();
            bool ht = indication && indication->getMode() &&
                indication->getMode()->getModulationClass() == IIeee80211Mode::ModulationClass::HT;
            // Model rule for coverage class zero, based on IEEE Std 802.11-2024, 10.3.2.3.3.
            if (evidence.preceding && evidence.sifs > SIMTIME_ZERO) {
                auto gap = evidence.start - evidence.preceding->end;
                related = gap >= evidence.sifs - evidence.tolerance && gap <= evidence.sifs + evidence.tolerance;
                auto& preceding = *evidence.preceding;
                // IEEE Std 802.11-2024, 10.3.2.3.2: RIFS requires HT, the same TA and RA, and no SIFS response.
                if (evidence.rifsPermitted && preceding.ht && ht && preceding.noSifsResponse &&
                        preceding.extension >= SIMTIME_ZERO && twoAddress && !preceding.transmitter.isUnspecified() &&
                        preceding.transmitter == twoAddress->getTransmitterAddress() &&
                        preceding.receiver == header->getReceiverAddress()) {
                    auto correctedGap = gap + preceding.extension;
                    related |= correctedGap >= evidence.rifs - evidence.rifs / 10 &&
                        correctedGap <= evidence.rifs + evidence.rifs / 10;
                }
            }
            if (related && evidence.preceding) {
                context.previousAggregate = evidence.preceding->aggregate;
                context.followsAggregate = bool(context.previousAggregate);
                context.followsIndividual = !context.followsAggregate;
            }
            if (evidence.mayBecomePredecessor) {
                PrecedingFrame preceding{evidence.end, false};
                preceding.ht = ht;
                preceding.transmitter = twoAddress ? twoAddress->getTransmitterAddress() : MacAddress();
                preceding.receiver = header->getReceiverAddress();
                preceding.extension = indication ? indication->getSignalExtensionDuration() : SimTime(-1);
                auto dataOrMgmt = dynamicPtrCast<const Ieee80211DataOrMgmtHeader>(header);
                preceding.noSifsResponse = recipientAckPolicy && (dataOrMgmt ? !recipientAckPolicy->isAckNeeded(dataOrMgmt) :
                    !dynamicPtrCast<const Ieee80211RtsFrame>(header) && !dynamicPtrCast<const Ieee80211BlockAckReq>(header));
                preceding.aggregate = topology;
                if (topology)
                    preceding.noSifsResponse = false;
                precedingFrame = preceding;
            }
        }
    }
    if (accepted) {
        auto interval = packet->addTagIfAbsent<Ieee80211InterframeInd>();
        interval->setRelated(related);
        interval->setBlockAckContext(context);
    }
}

void Rx::receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details)
{
    Enter_Method_Silent();
    discardExpiredReception();
    if (dynamic_cast<IRadio *>(source) == radio.getNullable()) {
        if (signalID == receptionStartedSignal)
            observeReceptionStart(check_and_cast<const IReception *>(obj));
        else if (signalID == receptionEndedSignal)
            observeReceptionEnd(check_and_cast<const IReception *>(obj));
        else if (signalID == transmissionStartedSignal) {
            auto header = getTransmittedMacHeader(dynamic_cast<const ITransmission *>(obj));
            auto blockAck = dynamicPtrCast<const Ieee80211CompressedBlockAck>(header);
            auto topology = precedingFrame ? precedingFrame->aggregate : transmittedBlockAckAggregate;
            transmittedBlockAckAggregate = blockAck && topology &&
                    blockAck->getReceiverAddress() == topology->transmitter && blockAck->getTidInfo() == topology->tid ?
                    topology : nullptr;
            invalidateFutureInterframeHistory();
        }
        else if (signalID == transmissionEndedSignal) {
            invalidateFutureInterframeHistory();
            if (isCompletedAck(dynamic_cast<const ITransmission *>(obj)))
                precedingFrame = PrecedingFrame{simTime(), true};
            else if (transmittedBlockAckAggregate) {
                precedingFrame = PrecedingFrame{simTime(), false};
                precedingFrame->aggregate = std::move(transmittedBlockAckAggregate);
            }
            transmittedBlockAckAggregate.reset();
        }
    }
}

void Rx::receiveSignal(cComponent *source, simsignal_t signalID, intval_t value, cObject *details)
{
    Enter_Method_Silent();
    discardExpiredReception();
    if (dynamic_cast<IRadio *>(source) != radio.getNullable())
        return;
    if (signalID == Ieee80211Radio::radioChannelChangedSignal) {
        auto channel = dynamic_cast<const Ieee80211RadioChannelChangedDetails *>(details);
        auto band = channel ? channel->getBand() : nullptr;
        primaryCenterFrequency = band && value >= 0 && value < band->getNumChannels() ? band->getCenterFrequency(value) : Hz(NaN);
    }
    else if (signalID == Ieee80211Radio::channelCcaChangedSignal)
        recomputeMediumFree();
    else if (signalID == FlatRadioBase::listeningChangedSignal)
        invalidateFutureInterframeHistory();
    else if (signalID == IRadio::radioModeChangedSignal) {
        if (value == IRadio::RADIO_MODE_OFF)
            invalidateInterframeHistory();
        else if (value == IRadio::RADIO_MODE_TRANSMITTER) {
            // The radio changes mode before it reports the actual response transmission.
            transmittedBlockAckAggregate = precedingFrame ? precedingFrame->aggregate : nullptr;
            invalidateFutureInterframeHistory();
        }
        else if (value == IRadio::RADIO_MODE_SLEEP) {
            transmittedBlockAckAggregate.reset();
            invalidateFutureInterframeHistory();
        }
        recomputeMediumFree();
    }
}

} // namespace ieee80211
} // namespace inet
