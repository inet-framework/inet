//
// Copyright (C) 2013 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Receiver.h"
#include "inet/common/math/Functions.h"

#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211ControlInfo_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Transmission.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/INarrowbandSignalAnalogModel.h"
#include "inet/physicallayer/wireless/common/radio/packetlevel/BandListening.h"
#include "inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalSnir.h"

namespace inet {

namespace physicallayer {

Define_Module(Ieee80211Receiver);

class SubchannelSnir : public DimensionalSnir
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
    SubchannelSnir(const IReception *reception, const INoise *noise, Hz copyCenter) :
        DimensionalSnir(reception, noise), copyCenter(copyCenter) {}
};

bool Ieee80211Receiver::isNonHtDuplicateOnReceiverChannel(const ITransmission *transmission) const
{
    auto ieee = dynamic_cast<const Ieee80211Transmission *>(transmission);
    auto analog = dynamic_cast<const INarrowbandSignalAnalogModel *>(transmission->getAnalogModel());
    if (!channel || !ieee || !analog || ieee->getMode()->getHtMcsIndex() >= 0 ||
            ieee->getMode()->getVhtMcsIndex() >= 0 || ieee->getMode()->getDataMode()->getBandwidth() != MHz(20) ||
            analog->getBandwidth() != MHz(40))
        return false;
    // IEEE Std 802.11-2024, 19.3.11.12: a copy occupies each 20 MHz half of the 40 MHz channel.
    Hz center = analog->getCenterFrequency();
    Hz receiverCenter = channel->getCenterFrequency();
    return receiverCenter == center - MHz(10) || receiverCenter == center + MHz(10);
}

const IReceptionDecision *Ieee80211Receiver::computeReceptionDecision(const IListening *listening,
        const IReception *reception, IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir) const
{
    if (isNonHtDuplicateOnReceiverChannel(reception->getTransmission()) && dynamic_cast<const DimensionalSnir *>(snir)) {
        SubchannelSnir copySnir(reception, snir->getNoise(), channel->getCenterFrequency());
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
    if (isNonHtDuplicateOnReceiverChannel(transmission))
        return modeSet->containsMode(ieee80211Transmission->getMode());
    if (channel && channel->getOperatingWidth() > MHz(20) && ieee80211Transmission) {
        auto analog = check_and_cast<const INarrowbandSignalAnalogModel *>(transmission->getAnalogModel());
        auto width = analog->getBandwidth();
        return modeSet->containsMode(ieee80211Transmission->getMode()) &&
                (width == MHz(20) || width == MHz(40)) && width <= channel->getOperatingWidth() &&
                analog->getCenterFrequency() == channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), width);
    }
    return ieee80211Transmission && modeSet->containsMode(ieee80211Transmission->getMode()) && NarrowbandReceiverBase::computeIsReceptionPossible(listening, transmission);
}

bool Ieee80211Receiver::computeIsReceptionPossible(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part) const
{
    auto ieee80211Transmission = dynamic_cast<const Ieee80211Transmission *>(reception->getTransmission());
    if (isNonHtDuplicateOnReceiverChannel(reception->getTransmission())) {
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
                (width != MHz(20) && width != MHz(40)) || width > channel->getOperatingWidth() ||
                analog->getCenterFrequency() != channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), width))
            return false;
        BandListening receptionBand(listening->getReceiverRadio(), listening->getStartTime(), listening->getEndTime(),
                listening->getStartPosition(), listening->getEndPosition(), analog->getCenterFrequency(), width);
        return getAnalogModel()->computeIsReceptionPossible(&receptionBand, reception, sensitivity);
    }
    return ieee80211Transmission && modeSet->containsMode(ieee80211Transmission->getMode()) && getAnalogModel()->computeIsReceptionPossible(listening, reception, sensitivity);
}

const IReceptionResult *Ieee80211Receiver::computeReceptionResult(const IListening *listening, const IReception *reception, const IInterference *interference, const ISnir *snir, const std::vector<const IReceptionDecision *> *decisions) const
{
    auto transmission = check_and_cast<const Ieee80211Transmission *>(reception->getTransmission());
    auto receptionResult = FlatReceiverBase::computeReceptionResult(listening, reception, interference, snir, decisions);
    auto packet = const_cast<Packet *>(receptionResult->getPacket());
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
        bool bonded = bondedWidthSupport || channel->getOperatingWidth() > MHz(20) ||
                (this->channel && this->channel->getOperatingWidth() > MHz(20));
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

bool Ieee80211Receiver::isHtChannelWidthSupported(Hz channelWidth) const
{
    return (channelWidth == MHz(20) || (bondedWidthSupport && channelWidth == MHz(40))) && channelWidth <= maximumBandwidth && modeSet != nullptr &&
            modeSet->getHtSupportedChannelWidths().count(channelWidth) != 0;
}

} // namespace physicallayer

} // namespace inet

