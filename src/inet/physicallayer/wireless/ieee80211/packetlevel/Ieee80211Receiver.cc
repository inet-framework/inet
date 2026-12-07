//
// Copyright (C) 2013 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Receiver.h"

#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211HtSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211ControlInfo_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Radio.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Transmission.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/INarrowbandSignalAnalogModel.h"
#include "inet/physicallayer/wireless/common/radio/packetlevel/BandListening.h"

namespace inet {

namespace physicallayer {

Define_Module(Ieee80211Receiver);

Ieee80211Receiver::~Ieee80211Receiver()
{
    delete channel;
}

void Ieee80211Receiver::initialize(int stage)
{
    FlatReceiverBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        maximumBandwidth = getBandwidth();
        const char *opMode = par("opMode");
        setModeSet(*opMode ? Ieee80211ModeSet::getModeSet(opMode) : nullptr);
        const char *bandName = par("bandName");
        setBand(*bandName != '\0' ? Ieee80211CompliantBands::getBand(bandName) : nullptr);
        int channelNumber = par("channelNumber");
        if (channelNumber != -1)
            setChannelNumber(channelNumber);
    }
}

std::ostream& Ieee80211Receiver::printToStream(std::ostream& stream, int level, int evFlags) const
{
    stream << "Ieee80211Receiver";
    if (level <= PRINT_LEVEL_TRACE)
        stream << EV_FIELD(modeSet, printFieldToString(modeSet, level + 1, evFlags))
               << EV_FIELD(band, printFieldToString(band, level + 1, evFlags));
    if (level <= PRINT_LEVEL_INFO)
        stream << EV_FIELD(channel, printFieldToString(channel, level + 1, evFlags));
    return FlatReceiverBase::printToStream(stream, level);
}

bool Ieee80211Receiver::computeIsReceptionPossible(const IListening *listening, const ITransmission *transmission) const
{
    auto ieee80211Transmission = dynamic_cast<const Ieee80211Transmission *>(transmission);
    if (channel && channel->getOperatingWidth() > MHz(20) && ieee80211Transmission) {
        auto analog = check_and_cast<const INarrowbandSignalAnalogModel *>(transmission->getAnalogModel());
        auto width = analog->getBandwidth();
        return modeSet->containsMode(ieee80211Transmission->getMode()) &&
                (width == MHz(20) || width == MHz(40) || width == MHz(80)) && width <= channel->getOperatingWidth() &&
                analog->getCenterFrequency() == channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), width);
    }
    return ieee80211Transmission && modeSet->containsMode(ieee80211Transmission->getMode()) && NarrowbandReceiverBase::computeIsReceptionPossible(listening, transmission);
}

bool Ieee80211Receiver::computeIsReceptionPossible(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part) const
{
    auto ieee80211Transmission = dynamic_cast<const Ieee80211Transmission *>(reception->getTransmission());
    if (channel && channel->getOperatingWidth() > MHz(20) && ieee80211Transmission) {
        auto analog = check_and_cast<const INarrowbandSignalAnalogModel *>(reception->getAnalogModel());
        auto width = analog->getBandwidth();
        if (!modeSet->containsMode(ieee80211Transmission->getMode()) ||
                (width != MHz(20) && width != MHz(40) && width != MHz(80)) || width > channel->getOperatingWidth() ||
                analog->getCenterFrequency() != channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), width))
            return false;
        BandListening receptionBand(listening->getReceiverRadio(), listening->getStartTime(), listening->getEndTime(),
                listening->getStartPosition(), listening->getEndPosition(), analog->getCenterFrequency(), width);
        return getAnalogModel()->computeIsReceptionPossible(&receptionBand, reception, sensitivity);
    }
    return ieee80211Transmission && modeSet->containsMode(ieee80211Transmission->getMode()) && getAnalogModel()->computeIsReceptionPossible(listening, reception, sensitivity);
}

std::optional<FlatReceiverBase::PartRange> Ieee80211Receiver::computePartRange(const ITransmission *transmission, IRadioSignal::SignalPart part) const
{
    auto packet = transmission->getPacket();
    const auto& phyHeader = Ieee80211Radio::peekIeee80211PhyHeaderAtFront(packet, b(-1), Chunk::PF_ALLOW_INCOMPLETE | Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_IMPROPERLY_REPRESENTED);
    PartRange range;
    range.isInPacket = true;
    if (part == IRadioSignal::SIGNAL_PART_HEADER) {
        auto ht = dynamicPtrCast<const Ieee80211HtPhyHeader>(phyHeader);
        if (ht && !isIeee80211HtSignalValid(*ht, check_and_cast<const Ieee80211Transmission *>(transmission)->getMode()))
            return std::nullopt;
        range.offset = b(0);
        range.length = phyHeader->getChunkLength();
    }
    else if (part == IRadioSignal::SIGNAL_PART_DATA) {
        // the PSDU follows the PHY header; the regions of the PSDU share the tail and pad bits after it
        range.offset = phyHeader->getChunkLength();
        range.length = B(phyHeader->getLengthField());
        if (range.offset + range.length > packet->getTotalLength())
            return std::nullopt;
    }
    else
        throw cRuntimeError("Only the header part and the data part have regions, not the %s part", IRadioSignal::getSignalPartName(part));
    return range;
}

const IReceptionResult *Ieee80211Receiver::computeReceptionResult(const IListening *listening, const IReception *reception, const IInterference *interference, const ISnir *snir, const std::vector<const IReceptionDecision *> *decisions) const
{
    auto transmission = check_and_cast<const Ieee80211Transmission *>(reception->getTransmission());
    auto receptionResult = FlatReceiverBase::computeReceptionResult(listening, reception, interference, snir, decisions);
    auto packet = const_cast<Packet *>(receptionResult->getPacket());
    const auto& phyHeader = Ieee80211Radio::peekIeee80211PhyHeaderAtFront(transmission->getPacket(), b(-1),
            Chunk::PF_ALLOW_INCOMPLETE | Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_IMPROPERLY_REPRESENTED);
    if (auto ht = dynamicPtrCast<const Ieee80211HtPhyHeader>(phyHeader)) {
        bool valid = isIeee80211HtSignalValid(*ht, transmission->getMode());
        if (ht->getAggregation() || !valid) {
            auto radio = reception->getReceiverRadio();
            bool decoded = valid && radio->getMedium()->getReceptionDecision(radio, listening, transmission, IRadioSignal::SIGNAL_PART_HEADER)->isReceptionSuccessful();
            auto indication = packet->addTag<Ieee80211AmpduInd>();
            indication->setHeaderSuccessful(decoded);
            indication->setAggregation(decoded && ht->getAggregation());
            indication->setContentComplete(decoded && ht->getChunkLength() + ht->getLengthField() <= packet->getDataLength());
            if (!indication->getContentComplete())
                packet->setBitError(true);
        }
    }
    packet->addTagIfAbsent<Ieee80211ModeInd>()->setMode(transmission->getMode());
    packet->addTagIfAbsent<Ieee80211ChannelInd>()->setChannel(transmission->getChannel());
    return receptionResult;
}

void Ieee80211Receiver::setModeSet(const Ieee80211ModeSet *modeSet)
{
    this->modeSet = modeSet;
}

void Ieee80211Receiver::setBand(const IIeee80211Band *band)
{
    if (this->band != band) {
        this->band = band;
        if (channel != nullptr)
            setChannel(new Ieee80211Channel(band, channel->getChannelNumber()));
    }
}

void Ieee80211Receiver::setChannel(const Ieee80211Channel *channel)
{
    if (this->channel != channel) {
        bool bonded = channel->getOperatingWidth() > MHz(20) || (this->channel && this->channel->getOperatingWidth() > MHz(20));
        delete this->channel;
        this->channel = channel;
        this->band = channel->getBand();
        setCenterFrequency(bonded ? channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), channel->getOperatingWidth()) : channel->getCenterFrequency());
        if (bonded)
            setBandwidth(channel->getOperatingWidth());
    }
}

void Ieee80211Receiver::setChannelNumber(int channelNumber)
{
    if (channel == nullptr || channelNumber != channel->getChannelNumber())
        setChannel(new Ieee80211Channel(band, channelNumber));
}

bool Ieee80211Receiver::isHtShortGuardIntervalSupported(Hz channelWidth) const
{
    return isHtChannelWidthSupported(channelWidth) && modeSet->isHtShortGuardIntervalSupported(channelWidth);
}

bool Ieee80211Receiver::isHtChannelWidthSupported(Hz channelWidth) const
{
    // The receiver listens around the primary-channel center and cannot yet
    // represent simultaneous primary-only and primary/secondary reception.
    return (channelWidth == MHz(20) || (bondedWidthSupport && channelWidth == MHz(40))) && channelWidth <= maximumBandwidth && modeSet != nullptr &&
            modeSet->getHtSupportedChannelWidths().count(channelWidth) != 0;
}

} // namespace physicallayer

} // namespace inet

