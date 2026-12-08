//
// Copyright (C) 2013 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Receiver.h"
#include "inet/common/math/Functions.h"

#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211HtMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211VhtMode.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211HtSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211OfdmSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211ControlInfo_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Radio.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Transmission.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/INarrowbandSignalAnalogModel.h"
#include "inet/physicallayer/wireless/common/radio/packetlevel/BandListening.h"
#include "inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalSnir.h"

namespace inet {

namespace physicallayer {

Define_Module(Ieee80211Receiver);

class DuplicateCopySnir : public DimensionalSnir
{
  protected:
    Hz copyCenter;

    virtual Interval<simsec, Hz> computeInterval(simtime_t startTime, simtime_t endTime) const override {
        bool isPoint = startTime == endTime;
        return Interval<simsec, Hz>(Point<simsec, Hz>(simsec(startTime), copyCenter - MHz(10)),
                Point<simsec, Hz>(simsec(endTime), copyCenter + MHz(10)),
                0b11, isPoint ? 0b10 : 0b00, isPoint ? 0b10 : 0b00);
    }

  public:
    DuplicateCopySnir(const IReception *reception, const INoise *noise, Hz copyCenter) :
        DimensionalSnir(reception, noise), copyCenter(copyCenter) {}
};

bool Ieee80211Receiver::isDuplicateCopy(const ITransmission *transmission) const
{
    auto ieee = dynamic_cast<const Ieee80211Transmission *>(transmission);
    auto analog = dynamic_cast<const INarrowbandSignalAnalogModel *>(transmission->getAnalogModel());
    if (!channel || !ieee || !analog || ieee->getMode()->getHtMcsIndex() >= 0 ||
            ieee->getMode()->getVhtMcsIndex() >= 0 || ieee->getMode()->getDataMode()->getBandwidth() != MHz(20) ||
            (analog->getBandwidth() != MHz(40) && analog->getBandwidth() != MHz(80)))
        return false;
    Hz first = analog->getCenterFrequency() - analog->getBandwidth() / 2 + MHz(10);
    double index = (channel->getCenterFrequency() - first).get() / MHz(20).get();
    return index >= 0 && index < analog->getBandwidth().get() / MHz(20).get() && index == std::floor(index);
}

const IReceptionDecision *Ieee80211Receiver::computeReceptionDecision(const IListening *listening,
        const IReception *reception, IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir) const
{
    if (isDuplicateCopy(reception->getTransmission()) && dynamic_cast<const DimensionalSnir *>(snir)) {
        DuplicateCopySnir copySnir(reception, snir->getNoise(), channel->getCenterFrequency());
        return FlatReceiverBase::computeReceptionDecision(listening, reception, part, interference, &copySnir);
    }
    return FlatReceiverBase::computeReceptionDecision(listening, reception, part, interference, snir);
}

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
    if (isDuplicateCopy(transmission))
        return modeSet->containsMode(ieee80211Transmission->getMode());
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
    if (isDuplicateCopy(reception->getTransmission())) {
        auto analog = dynamic_cast<const DimensionalReceptionAnalogModel *>(reception->getAnalogModel());
        if (!analog || !modeSet->containsMode(ieee80211Transmission->getMode()))
            return false;
        auto filter = makeShared<Boxcar2DFunction<double, simsec, Hz>>(simsec(reception->getStartTime()),
                simsec(reception->getEndTime()), channel->getCenterFrequency() - MHz(10),
                channel->getCenterFrequency() + MHz(10), 1);
        auto power = integrate<WpHz, Domain<simsec, Hz>, 0b10, W, Domain<simsec>>(analog->getPower()->multiply(filter));
        Point<simsec> start{simsec(reception->getStartTime())};
        Point<simsec> end{simsec(reception->getEndTime())};
        return power->getMin(Interval<simsec>(start, end, 0b1, 0b1, 0b0)) >= sensitivity;
    }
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

static std::optional<simtime_t> getMixedSignalOffset(const IReception *reception)
{
    auto transmission = check_and_cast<const Ieee80211Transmission *>(reception->getTransmission());
    if (auto ht = dynamic_cast<const Ieee80211HtMode *>(transmission->getMode())) {
        auto preamble = ht->getPreambleMode();
        if (preamble->getPreambleFormat() == Ieee80211HtPreambleMode::HT_PREAMBLE_MIXED)
            return preamble->getNonHTShortTrainingSequenceDuration() + preamble->getNonHTLongTrainingFieldDuration() +
                    ht->getLegacySignalMode()->getDuration();
    }
    auto vht = dynamic_cast<const Ieee80211VhtMode *>(transmission->getMode());
    if (vht && transmission->getVhtPsduLength() > B(0)) {
        auto preamble = vht->getPreambleMode();
        return preamble->getNonHTShortTrainingSequenceDuration() + preamble->getNonHTLongTrainingFieldDuration() + preamble->getLSIGDuration();
    }
    return std::nullopt;
}

std::pair<simtime_t, simtime_t> Ieee80211Receiver::computeRegionInterval(const IReception *reception,
        IRadioSignal::SignalPart part, b offset, b length, b partLength) const
{
    if (part == IRadioSignal::SIGNAL_PART_HEADER) {
        if (auto signalOffset = getMixedSignalOffset(reception)) {
            // IEEE Std 802.11-2024, Figures 19-1 and 21-4 place SIG before training.
            auto start = reception->getStartTime() + *signalOffset;
            auto duration = reception->getEndTime(part) - reception->getStartTime(part);
            return {start + duration * (offset.get<b>() / double(partLength.get<b>())),
                    start + duration * ((offset + length).get<b>() / double(partLength.get<b>()))};
        }
    }
    return FlatReceiverBase::computeRegionInterval(reception, part, offset, length, partLength);
}

bool Ieee80211Receiver::computeIsReceptionSuccessful(const IListening *listening, const IReception *reception,
        IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir,
        simtime_t startTime, simtime_t endTime) const
{
    if (part == IRadioSignal::SIGNAL_PART_PREAMBLE || part == IRadioSignal::SIGNAL_PART_HEADER) {
        if (auto signalOffset = getMixedSignalOffset(reception)) {
            auto signalStart = reception->getStartTime() + *signalOffset;
            if (part == IRadioSignal::SIGNAL_PART_PREAMBLE)
                endTime = signalStart;
            else {
                auto dataStart = reception->getStartTime(IRadioSignal::SIGNAL_PART_DATA);
                auto signalDuration = reception->getEndTime(part) - reception->getStartTime(part);
                auto trainingStart = signalStart + signalDuration;
                if (trainingStart < dataStart &&
                        !FlatReceiverBase::computeIsReceptionSuccessful(listening, reception, part, interference, snir, trainingStart, dataStart))
                    return false;
            }
        }
    }
    return FlatReceiverBase::computeIsReceptionSuccessful(listening, reception, part, interference, snir, startTime, endTime);
}

std::optional<FlatReceiverBase::PartRange> Ieee80211Receiver::computePartRange(const ITransmission *transmission, IRadioSignal::SignalPart part) const
{
    auto ieeeTransmission = check_and_cast<const Ieee80211Transmission *>(transmission);
    auto packet = transmission->getPacket();
    const auto& phyHeader = Ieee80211Radio::peekIeee80211PhyHeaderAtFront(packet, b(-1), Chunk::PF_ALLOW_INCOMPLETE | Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_IMPROPERLY_REPRESENTED);
    PartRange range;
    range.isInPacket = true;
    if (part == IRadioSignal::SIGNAL_PART_HEADER) {
        auto ht = dynamicPtrCast<const Ieee80211HtPhyHeader>(phyHeader);
        if (ht && !isIeee80211HtSignalValid(*ht, ieeeTransmission->getMode()))
            return std::nullopt;
        if (dynamicPtrCast<const Ieee80211VhtPhyHeader>(phyHeader) && !phyHeader->isCorrect())
            return std::nullopt;
        range.offset = b(0);
        range.length = phyHeader->getChunkLength();
    }
    else if (part == IRadioSignal::SIGNAL_PART_DATA) {
        // the PSDU follows the PHY header; the regions of the PSDU share the tail and pad bits after it
        range.offset = phyHeader->getChunkLength();
        B vhtPsduLength = ieeeTransmission->getVhtPsduLength();
        range.length = vhtPsduLength > B(0) ? vhtPsduLength : B(phyHeader->getLengthField());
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
    else if (transmission->getVhtPsduLength() > B(0)) {
        auto radio = reception->getReceiverRadio();
        bool decoded = radio->getMedium()->getReceptionDecision(radio, listening, transmission,
                IRadioSignal::SIGNAL_PART_HEADER)->isReceptionSuccessful();
        auto indication = packet->addTag<Ieee80211AmpduInd>();
        indication->setHeaderSuccessful(decoded);
        indication->setAggregation(decoded);
        if (decoded) {
            auto vht = check_and_cast<const Ieee80211VhtPhyHeader *>(phyHeader.get());
            auto signal = packet->addTagIfAbsent<Ieee80211VhtSignalInd>();
            signal->setGroupId(vht->getGroupId());
            signal->setPartialAid(vht->getPartialAid());
        }
        indication->setContentComplete(decoded &&
                phyHeader->getChunkLength() + transmission->getVhtPsduLength() == packet->getDataLength());
        if (!indication->getContentComplete())
            packet->setBitError(true);
    }
    packet->addTagIfAbsent<Ieee80211ModeInd>()->setMode(transmission->getMode());
    packet->addTagIfAbsent<Ieee80211ChannelInd>()->setChannel(transmission->getChannel());
    auto signal = dynamic_cast<const INarrowbandSignalAnalogModel *>(reception->getAnalogModel());
    if (bondedWidthSupport && signal) {
        auto band = packet->addTagIfAbsent<SignalBandInd>();
        band->setCenterFrequency(signal->getCenterFrequency());
        band->setBandwidth(signal->getBandwidth());
    }
    auto receivedPhyHeader = Ieee80211Radio::peekIeee80211PhyHeaderAtFront(packet, b(-1),
            Chunk::PF_ALLOW_INCOMPLETE | Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_IMPROPERLY_REPRESENTED);
    auto ofdm = dynamicPtrCast<const Ieee80211OfdmPhyHeader>(receivedPhyHeader);
    int bandwidthCode = ofdm && ofdm->isCorrect() ? decodeIeee80211StaticBandwidthService(ofdm->getService()) : -1;
    // The pre-reception CCA snapshot covers the received waveform width.
    if (bandwidthCode >= 0 && signal && signal->getBandwidth() == MHz(20 * (1 << bandwidthCode))) {
        const auto *radio = dynamic_cast<const Ieee80211Radio *>(reception->getReceiverRadio());
        auto bandwidth = packet->addTagIfAbsent<Ieee80211BandwidthSignalingInd>();
        bandwidth->setBandwidth(signal->getBandwidth());
        bandwidth->setSecondaryIdleBeforeReception(radio && radio->wasSecondaryIdleBeforeReception(transmission));
    }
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

