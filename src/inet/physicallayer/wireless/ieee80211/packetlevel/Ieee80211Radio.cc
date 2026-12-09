//
// Copyright (C) 2013 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (radio channel reporting and 2.4 GHz HT signal extension)
//


#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Radio.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211RadioChannelChangedDetails.h"

#include <algorithm>

#include "inet/common/packet/chunk/BitCountChunk.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalSignalAnalogModel.h"
#include "inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalNoise.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IBackgroundNoise.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/INarrowbandSignalAnalogModel.h"
#include "inet/physicallayer/wireless/common/radio/packetlevel/BandListening.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Transmission.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211DsssMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211DsssOfdmMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211ErpOfdmMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211FhssMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211HrDsssMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211HtMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211IrMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211OfdmMode.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211VhtMode.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211ControlInfo_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211OfdmSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211HtSignalField.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211PhyHeader_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Receiver.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Transmitter.h"

namespace inet {

namespace physicallayer {

Define_Module(Ieee80211Radio);

simsignal_t Ieee80211Radio::radioChannelChangedSignal = cComponent::registerSignal("radioChannelChanged");
simsignal_t Ieee80211Radio::channelCcaChangedSignal = cComponent::registerSignal("channelCcaChanged");

Ieee80211Radio::Ieee80211Radio() :
    FlatRadioBase()
{
}

const Ieee80211Channel *Ieee80211Radio::getOperatingChannel() const
{
    auto ieeeTransmitter = dynamic_cast<const Ieee80211Transmitter *>(transmitter);
    return ieeeTransmitter ? ieeeTransmitter->getChannel() : nullptr;
}

bool Ieee80211Radio::hasSecondaryChannelsBeenIdle(Hz width, simtime_t interval) const
{
    if (width <= MHz(20))
        return true;
    if (!groupedCcaEnabled || secondary20CcaBusy || secondary20IdleSince < SIMTIME_ZERO ||
            simTime() - secondary20IdleSince < interval)
        return false;
    return width <= MHz(40) || (!secondary40CcaBusy && secondary40IdleSince >= SIMTIME_ZERO &&
            simTime() - secondary40IdleSince >= interval);
}

void Ieee80211Radio::updateTransceiverState()
{
    updateGroupedCca();
    FlatRadioBase::updateTransceiverState();
}

void Ieee80211Radio::startReception(cMessage *timer, IRadioSignal::SignalPart part)
{
    if (hasBondedChannel() && ccaModeSet) {
        auto signal = check_and_cast<const WirelessSignal *>(timer->getControlInfo());
        auto transmission = dynamic_cast<const Ieee80211Transmission *>(signal->getTransmission());
        if (transmission && transmission->getPacket()) {
            auto packet = transmission->getPacket();
            auto protocol = packet->findTag<PacketProtocolTag>();
            if (protocol && (protocol->getProtocol() == &Protocol::ieee80211OfdmPhy ||
                             protocol->getProtocol() == &Protocol::ieee80211ErpOfdmPhy) &&
                decodeIeee80211StaticBandwidthService(packet->peekAtFront<Ieee80211OfdmPhyHeader>()->getService()) >= 0) {
                auto analog = check_and_cast<const INarrowbandSignalAnalogModel *>(transmission->getAnalogModel());
                auto pifs = ccaModeSet->getSifsTime() + ccaModeSet->getSlotTime();
                timer->addPar("secondaryIdleBeforeReception") = hasSecondaryChannelsBeenIdle(analog->getBandwidth(), pifs);
            }
        }
    }
    FlatRadioBase::startReception(timer, part);
}

bool Ieee80211Radio::wasSecondaryIdleBeforeReception(const ITransmission *transmission) const
{
    for (auto timer : allReceptionTimers) {
        auto signal = check_and_cast<const WirelessSignal *>(timer->getControlInfo());
        int index = timer->findPar("secondaryIdleBeforeReception");
        if (signal->getTransmission() == transmission && index >= 0)
            return timer->par(index).boolValue();
    }
    return false;
}

void Ieee80211Radio::updateGroupedCca(bool reset)
{
    if (!hasPar("bondedChannel") || !par("bondedChannel").boolValue() || transmitter == nullptr)
        return;
    const auto *ieeeTransmitter = dynamic_cast<const Ieee80211Transmitter *>(transmitter);
    const auto *channel = ieeeTransmitter ? ieeeTransmitter->getChannel() : nullptr;
    bool enabled = channel && isReceiverMode(radioMode);
    bool primaryBusy = false;
    bool secondary20Busy = true;
    bool secondary40Busy = true;
    if (enabled) {
        Hz primary = channel->getCenterFrequency();
        Hz primary40 = channel->getOperatingWidth() >= MHz(40) ?
                channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), MHz(40)) : primary;
        Hz whole = channel->getOperatingWidth() >= MHz(80) ?
                channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), MHz(80)) : primary40;
        Hz centers[] = {primary, primary40 * 2 - primary, whole * 2 - primary40};
        Hz widths[] = {MHz(20), MHz(20), MHz(40)};
        double energy[] = {0, 0, 0};
        bool recognized[] = {false, false, false};
        bool receivingOnPrimary = false;
        if (medium && antenna && medium->getBackgroundNoise()) {
            auto position = antenna->getMobility()->getCurrentPosition();
            std::unique_ptr<const IListening> listening(receiver->createListening(this, simTime(),
                    simTime() + SimTime(1, SIMTIME_US), position, position));
            std::unique_ptr<const INoise> noise(medium->getBackgroundNoise()->computeNoise(listening.get()));
            auto dimensional = dynamic_cast<const DimensionalNoise *>(noise.get());
            if (!dimensional)
                throw cRuntimeError("Bonded CCA requires dimensional background noise");
            for (int group = 0; group < 3; group++) {
                if (group > 0 && channel->getOperatingWidth() < widths[group] * 2)
                    continue;
                using namespace inet::math;
                auto low = centers[group] - widths[group] / 2;
                auto high = centers[group] + widths[group] / 2;
                Interval<simsec, Hz> region({simsec(simTime()), low}, {simsec(simTime()), high}, 0b11, 0b10, 0b10);
                energy[group] = (dimensional->getPower()->getMean(region) * (high - low)).get();
            }
        }
        for (auto timer : allReceptionTimers) {
            auto signal = dynamic_cast<WirelessSignal *>(timer->getControlInfo());
            auto reception = signal ? signal->getReception() : nullptr;
            if (!reception || reception->getStartTime() > simTime() || reception->getEndTime() <= simTime())
                continue;
            auto analog = dynamic_cast<const DimensionalSignalAnalogModel *>(reception->getAnalogModel());
            if (!analog)
                throw cRuntimeError("Bonded CCA requires dimensional reception models");
            auto transmission = dynamic_cast<const Ieee80211Transmission *>(reception->getTransmission());
            auto mode = transmission ? transmission->getMode() : nullptr;
            bool recognizable = mode && (mode->getModulationClass() == IIeee80211Mode::ModulationClass::OFDM ||
                    mode->getModulationClass() == IIeee80211Mode::ModulationClass::ERP_OFDM ||
                    mode->getModulationClass() == IIeee80211Mode::ModulationClass::HT ||
                    mode->getModulationClass() == IIeee80211Mode::ModulationClass::VHT);
            bool vhtCca = ccaModeSet && ccaModeSet->getPhyType() == Ieee80211ModeSet::PhyType::VHT;
            // IEEE Std 802.11-2024, 19.3.19.6.5: HT40 preamble detection.
            bool ht40Recognized = false;
            if (mode && mode->getModulationClass() == IIeee80211Mode::ModulationClass::HT &&
                    analog->getBandwidth() == MHz(40) && analog->getCenterFrequency() == primary40 &&
                    channel->getOperatingWidth() >= MHz(40)) {
                using namespace inet::math;
                auto low = primary40 - MHz(20);
                auto high = primary40 + MHz(20);
                Interval<simsec, Hz> region({simsec(simTime()), low}, {simsec(simTime()), high}, 0b11, 0b10, 0b10);
                ht40Recognized = (analog->getPower()->getMean(region) * (high - low)).get() >= 1.25892541179417e-11; // -79 dBm
            }
            for (int group = 0; group < 3; group++) {
                if (group > 0 && channel->getOperatingWidth() < widths[group] * 2)
                    continue;
                auto low = std::max(centers[group] - widths[group] / 2, analog->getCenterFrequency() - analog->getBandwidth() / 2);
                auto high = std::min(centers[group] + widths[group] / 2, analog->getCenterFrequency() + analog->getBandwidth() / 2);
                if (low >= high)
                    continue;
                // A receiver can acquire a primary signal below the CCA recognition threshold.
                if (group == 0 && timer->isScheduled() &&
                    std::find(attemptedReceptionTimers.begin(), attemptedReceptionTimers.end(), timer) != attemptedReceptionTimers.end())
                    receivingOnPrimary = true;
                using namespace inet::math;
                Interval<simsec, Hz> region({simsec(simTime()), low}, {simsec(simTime()), high}, 0b11, 0b10, 0b10);
                W power = analog->getPower()->getMean(region) * (high - low);
                energy[group] += power.get();
                auto signalWidth = analog->getBandwidth();
                auto signalLow = analog->getCenterFrequency() - signalWidth / 2;
                auto groupLow = centers[group] - widths[group] / 2;
                bool aligned = (signalWidth == MHz(20) && (signalLow == groupLow ||
                        (group == 2 && signalLow == groupLow + MHz(20)))) ||
                        (group == 2 && signalWidth == MHz(40) && signalLow == groupLow);
                bool widePrimary = group == 0 && vhtCca && signalWidth > MHz(20) &&
                        signalLow <= groupLow && signalLow + signalWidth >= groupLow + MHz(20) && mode &&
                        (mode->getModulationClass() == IIeee80211Mode::ModulationClass::VHT ||
                         mode->getModulationClass() == IIeee80211Mode::ModulationClass::OFDM);
                aligned |= widePrimary;
                // IEEE Std 802.11-2024, 21.3.18.5.3 and 21.3.18.5.4: VHT CCA thresholds.
                if ((ht40Recognized && group < 2) || (recognizable && aligned && (group == 0 || vhtCca) &&
                        power.get() >= (group == 0 ? 6.30957344480193e-12 : 6.30957344480193e-11)))
                    recognized[group] = true; // primary -82 dBm, secondary -72 dBm
            }
        }
        primaryBusy = receivingOnPrimary || energy[0] >= 6.30957344480193e-10 || recognized[0]; // -62 dBm
        secondary20Busy = channel->getOperatingWidth() < MHz(40) || energy[1] >= 6.30957344480193e-10 || recognized[1];
        secondary40Busy = channel->getOperatingWidth() < MHz(80) || energy[2] >= 1.25892541179417e-9 || recognized[2]; // -59 dBm
    }
    bool changed = reset || groupedCcaEnabled != enabled || primaryCcaBusy != primaryBusy ||
            secondary20CcaBusy != secondary20Busy || secondary40CcaBusy != secondary40Busy;
    if (!enabled || reset || secondary20Busy)
        secondary20IdleSince = -1;
    if (!enabled || reset || secondary40Busy)
        secondary40IdleSince = -1;
    if (enabled && !secondary20Busy && secondary20IdleSince < SIMTIME_ZERO)
        secondary20IdleSince = simTime();
    if (enabled && !secondary40Busy && secondary40IdleSince < SIMTIME_ZERO)
        secondary40IdleSince = simTime();
    groupedCcaEnabled = enabled;
    primaryCcaBusy = primaryBusy;
    secondary20CcaBusy = secondary20Busy;
    secondary40CcaBusy = secondary40Busy;
    if (changed)
        emit(channelCcaChangedSignal, 1L);
}

void Ieee80211Radio::initialize(int stage)
{
    FlatRadioBase::initialize(stage);

    if (stage == INITSTAGE_LOCAL) {
        const char *fcsModeString = par("fcsMode");
        fcsMode = parseFcsMode(fcsModeString, true);
        ccaModeSet = Ieee80211ModeSet::getModeSet(par("opMode"));
    }
    if (stage == INITSTAGE_PHYSICAL_LAYER) {
        bool bondedChannel = par("bondedChannel");
        if (par("negotiatedVht").boolValue()) {
            auto ieeeReceiver = dynamic_cast<const Ieee80211Receiver *>(getReceiver());
            if (!bondedChannel || strcmp(par("opMode").stringValue(), "ac") ||
                    strcmp(par("signalAnalogRepresentation").stringValue(), "dimensional") ||
                    !ieeeReceiver || !(ieeeReceiver->getMaximumBandwidth() >= MHz(80)) ||
                    !dynamic_cast<const Ieee80211Transmitter *>(getTransmitter()))
                throw cRuntimeError("negotiatedVht requires a dimensional IEEE 802.11 radio supporting HT40 and VHT80");
        }
        if (bondedChannel) {
            auto mediumModule = dynamic_cast<const cModule *>(medium.get());
            if (!mediumModule || (mediumModule->hasPar("listeningFilter") && mediumModule->par("listeningFilter").boolValue()) ||
                    (mediumModule->hasPar("radioModeFilter") && mediumModule->par("radioModeFilter").boolValue()) ||
                    (mediumModule->hasPar("macAddressFilter") && mediumModule->par("macAddressFilter").boolValue()) ||
                    (mediumModule->hasPar("rangeFilter") && *mediumModule->par("rangeFilter").stringValue()))
                throw cRuntimeError("Bonded CCA requires radio medium delivery filters to be disabled");
            const_cast<Ieee80211Transmitter *>(check_and_cast<const Ieee80211Transmitter *>(transmitter))->setBondedWidthSupport(true);
            const_cast<Ieee80211Receiver *>(check_and_cast<const Ieee80211Receiver *>(receiver))->setBondedWidthSupport(true);
            if (!strcmp(par("opMode").stringValue(), "ac"))
                setModeSet(Ieee80211ModeSet::getNegotiatedVhtModeSet());
        }
        int channelNumber = par("channelNumber");
        if (channelNumber != -1) {
            if (bondedChannel) {
                const auto *band = Ieee80211CompliantBands::getBand(par("bandName"));
                const char *widthString = par("channelWidth");
                Hz width = !strcmp(widthString, "80MHz") ? MHz(80) : !strcmp(widthString, "40MHz") ? MHz(40) : MHz(20);
                setChannel(new Ieee80211Channel(band, channelNumber, width));
            }
            else
                setChannelNumber(channelNumber);
        }
        else {
            // Publish a channel configured directly on the transmitter as well.
            const auto *channel = check_and_cast<const Ieee80211Transmitter *>(transmitter)->getChannel();
            if (channel != nullptr) {
                Ieee80211RadioChannelChangedDetails details(channel->getBand());
                emit(radioChannelChangedSignal, channel->getChannelNumber(), &details);
            }
        }
    }
}

void Ieee80211Radio::handleUpperCommand(cMessage *message)
{
    if (message->getKind() == RADIO_C_CONFIGURE) {
        Ieee80211ConfigureRadioCommand *configureCommand = dynamic_cast<Ieee80211ConfigureRadioCommand *>(message->getControlInfo());
        if (configureCommand != nullptr) {
            const char *opMode = configureCommand->getOpMode();
            if (*opMode)
                setModeSet(Ieee80211ModeSet::getModeSet(opMode));
            const Ieee80211ModeSet *modeSet = configureCommand->getModeSet();
            if (modeSet != nullptr)
                setModeSet(modeSet);
            const IIeee80211Mode *mode = configureCommand->getMode();
            if (mode != nullptr)
                setMode(mode);
            const IIeee80211Band *band = configureCommand->getBand();
            if (band != nullptr)
                setBand(band);
            const Ieee80211Channel *channel = configureCommand->getChannel();
            if (channel != nullptr)
                setChannel(channel);
            int newChannelNumber = configureCommand->getChannelNumber();
            if (newChannelNumber != -1) {
                if (par("bondedChannel").boolValue() && configureCommand->getOperatingWidth() != Hz(0)) {
                    const auto *current = check_and_cast<const Ieee80211Transmitter *>(transmitter)->getChannel();
                    const auto *activeBand = current ? current->getBand() : Ieee80211CompliantBands::getBand(par("bandName"));
                    setChannel(new Ieee80211Channel(activeBand, newChannelNumber, configureCommand->getOperatingWidth()));
                }
                else
                    setChannelNumber(newChannelNumber);
            }
        }
    }
    FlatRadioBase::handleUpperCommand(message);
}

void Ieee80211Radio::startTransmission(Packet *macFrame, IRadioSignal::SignalPart part)
{
    if (radioMode == RADIO_MODE_TRANSCEIVER)
        abandonAttemptedReceptions();
    FlatRadioBase::startTransmission(macFrame, part);
}

bool Ieee80211Radio::isReceiverMode(IRadio::RadioMode radioMode) const
{
    // Grouped CCA runs before the base radio publishes the new transmission state.
    return FlatRadioBase::isReceiverMode(radioMode) &&
           (radioMode != RADIO_MODE_TRANSCEIVER || std::none_of(transmissionTimers.begin(), transmissionTimers.end(),
                [](const cMessage *timer) { return timer->isScheduled(); }));
}

void Ieee80211Radio::setModeSet(const Ieee80211ModeSet *modeSet)
{
    if (ccaModeSet == modeSet && hasBondedChannel())
        return;
    ccaModeSet = modeSet;
    Ieee80211Transmitter *ieee80211Transmitter = const_cast<Ieee80211Transmitter *>(check_and_cast<const Ieee80211Transmitter *>(transmitter));
    Ieee80211Receiver *ieee80211Receiver = const_cast<Ieee80211Receiver *>(check_and_cast<const Ieee80211Receiver *>(receiver));
    ieee80211Transmitter->setModeSet(modeSet);
    ieee80211Receiver->setModeSet(modeSet);
    updateGroupedCca(true);
    EV << "Changing radio mode set to " << modeSet << endl;
    abandonAttemptedReceptions();
    emit(listeningChangedSignal, 0);
}

void Ieee80211Radio::setMode(const IIeee80211Mode *mode)
{
    Ieee80211Transmitter *ieee80211Transmitter = const_cast<Ieee80211Transmitter *>(check_and_cast<const Ieee80211Transmitter *>(transmitter));
    ieee80211Transmitter->setMode(mode);
    EV << "Changing radio mode to " << mode << endl;
    abandonAttemptedReceptions();
    emit(listeningChangedSignal, 0);
}

void Ieee80211Radio::setBand(const IIeee80211Band *band)
{
    Ieee80211Transmitter *ieee80211Transmitter = const_cast<Ieee80211Transmitter *>(check_and_cast<const Ieee80211Transmitter *>(transmitter));
    Ieee80211Receiver *ieee80211Receiver = const_cast<Ieee80211Receiver *>(check_and_cast<const Ieee80211Receiver *>(receiver));
    ieee80211Transmitter->setBand(band);
    ieee80211Receiver->setBand(band);
    updateGroupedCca(true);
    EV << "Changing radio band to " << band << endl;
    abandonAttemptedReceptions();
    const auto *channel = ieee80211Transmitter->getChannel();
    if (channel != nullptr) {
        Ieee80211RadioChannelChangedDetails details(channel->getBand());
        emit(radioChannelChangedSignal, channel->getChannelNumber(), &details);
    }
    emit(listeningChangedSignal, 0);
}

void Ieee80211Radio::setChannel(const Ieee80211Channel *channel)
{
    ASSERT(channel != nullptr);
    ASSERT(channel->getBand() != nullptr);
    std::unique_ptr<const Ieee80211Channel> ownedChannel(channel);
    channel->getCenterFrequencyForBandwidth(channel->getOperatingWidth(), channel->getOperatingWidth());
    auto receiverChannel = std::make_unique<Ieee80211Channel>(channel->getBand(), channel->getChannelNumber(), channel->getOperatingWidth());
    Ieee80211Transmitter *ieee80211Transmitter = const_cast<Ieee80211Transmitter *>(check_and_cast<const Ieee80211Transmitter *>(transmitter));
    Ieee80211Receiver *ieee80211Receiver = const_cast<Ieee80211Receiver *>(check_and_cast<const Ieee80211Receiver *>(receiver));
    auto previousChannel = ieee80211Transmitter->getChannel();
    bool channelChanged = !previousChannel || previousChannel->getBand() != channel->getBand() ||
            previousChannel->getChannelNumber() != channel->getChannelNumber() ||
            previousChannel->getOperatingWidth() != channel->getOperatingWidth();
    ieee80211Transmitter->setChannel(ownedChannel.release());
    ieee80211Receiver->setChannel(receiverChannel.release());
    updateGroupedCca(true);
    EV << "Changing radio channel to " << channel->getChannelNumber() << endl;
    abandonAttemptedReceptions();
    Ieee80211RadioChannelChangedDetails details(channel->getBand(),
            par("bondedChannel").boolValue() ? channel->getOperatingWidth() : Hz(0), channelChanged);
    emit(radioChannelChangedSignal, channel->getChannelNumber(), &details);
    emit(listeningChangedSignal, 0);
}

void Ieee80211Radio::setChannelNumber(int newChannelNumber)
{
    Ieee80211Transmitter *ieee80211Transmitter = const_cast<Ieee80211Transmitter *>(check_and_cast<const Ieee80211Transmitter *>(transmitter));
    if (par("bondedChannel").boolValue()) {
        const auto *current = ieee80211Transmitter->getChannel();
        const auto *band = current ? current->getBand() : Ieee80211CompliantBands::getBand(par("bandName"));
        setChannel(new Ieee80211Channel(band, newChannelNumber, MHz(20)));
        return;
    }
    Ieee80211Receiver *ieee80211Receiver = const_cast<Ieee80211Receiver *>(check_and_cast<const Ieee80211Receiver *>(receiver));
    ieee80211Transmitter->setChannelNumber(newChannelNumber);
    ieee80211Receiver->setChannelNumber(newChannelNumber);
    EV << "Changing radio channel to " << newChannelNumber << ".\n";
    abandonAttemptedReceptions();
    Ieee80211RadioChannelChangedDetails details(ieee80211Transmitter->getChannel()->getBand());
    emit(radioChannelChangedSignal, newChannelNumber, &details);
    emit(listeningChangedSignal, 0);
}

void Ieee80211Radio::insertFcs(const Ptr<Ieee80211PhyHeader>& phyHeader) const
{
    if (auto header = dynamic_cast<Ieee80211FhssPhyHeader *>(phyHeader.get())) {
        header->setFcsMode(fcsMode);
        switch (fcsMode) {
            case FCS_COMPUTED:
                header->setFcs(0); // TODO calculate FCS
                break;
            case FCS_DECLARED_CORRECT:
                header->setFcs(0xC00D);
                break;
            case FCS_DECLARED_INCORRECT:
                header->setFcs(0xBAAD);
                break;
            default:
                throw cRuntimeError("Invalid FCS mode: %i", (int)fcsMode);
        }
    }
    else if (auto header = dynamic_cast<Ieee80211IrPhyHeader *>(phyHeader.get())) {
        header->setFcsMode(fcsMode);
        switch (fcsMode) {
            case FCS_COMPUTED:
                header->setFcs(0); // TODO calculate FCS
                break;
            case FCS_DECLARED_CORRECT:
                header->setFcs(0xC00D);
                break;
            case FCS_DECLARED_INCORRECT:
                header->setFcs(0xBAAD);
                break;
            default:
                throw cRuntimeError("Invalid FCS mode: %i", (int)fcsMode);
        }
    }
    else if (auto header = dynamic_cast<Ieee80211DsssPhyHeader *>(phyHeader.get())) {
        header->setFcsMode(fcsMode);
        switch (fcsMode) {
            case FCS_COMPUTED:
                header->setFcs(0); // TODO calculate FCS
                break;
            case FCS_DECLARED_CORRECT:
                header->setFcs(0xC00D);
                break;
            case FCS_DECLARED_INCORRECT:
                header->setFcs(0xBAAD);
                break;
            default:
                throw cRuntimeError("Invalid FCS mode: %i", (int)fcsMode);
        }
    }
}

bool Ieee80211Radio::verifyFcs(const Ptr<const Ieee80211PhyHeader>& phyHeader) const
{
    if (auto header = dynamicPtrCast<const Ieee80211FhssPhyHeader>(phyHeader)) {
        switch (header->getFcsMode()) {
            case FCS_COMPUTED:
                return true; // TODO calculate and check FCS
            case FCS_DECLARED_CORRECT:
                return true;
            case FCS_DECLARED_INCORRECT:
                return false;
            default:
                throw cRuntimeError("Invalid FCS mode: %i", (int)fcsMode);
        }
    }
    else if (auto header = dynamicPtrCast<const Ieee80211IrPhyHeader>(phyHeader)) {
        switch (header->getFcsMode()) {
            case FCS_COMPUTED:
                return true; // TODO calculate and check FCS
            case FCS_DECLARED_CORRECT:
                return true;
            case FCS_DECLARED_INCORRECT:
                return false;
            default:
                throw cRuntimeError("Invalid FCS mode: %i", (int)fcsMode);
        }
    }
    else if (auto header = dynamicPtrCast<const Ieee80211DsssPhyHeader>(phyHeader)) {
        switch (header->getFcsMode()) {
            case FCS_COMPUTED:
                return true; // TODO calculate and check FCS
            case FCS_DECLARED_CORRECT:
                return true;
            case FCS_DECLARED_INCORRECT:
                return false;
            default:
                throw cRuntimeError("Invalid FCS mode: %i", (int)fcsMode);
        }
    }
    else
        return true;
}

void Ieee80211Radio::encapsulate(Packet *packet) const
{
    auto ieee80211Transmitter = check_and_cast<const Ieee80211Transmitter *>(transmitter);
    auto mode = ieee80211Transmitter->computeTransmissionMode(packet);
    // keep the values that the transmitter uses on the packet: recorders read them;
    // compute all values before a new empty tag can hide the default of the transmitter
    auto transmissionChannel = ieee80211Transmitter->computeTransmissionChannel(packet);
    auto transmissionPower = ieee80211Transmitter->computeTransmissionPower(packet);
    packet->addTagIfAbsent<Ieee80211ModeReq>()->setMode(mode);
    packet->addTagIfAbsent<Ieee80211ChannelReq>()->setChannel(transmissionChannel);
    packet->addTagIfAbsent<SignalPowerReq>()->setPower(transmissionPower);
    // ERP reuses OFDM's SIGNAL mode objects, whose factory creates a base
    // OFDM header. Preserve the selected PHY family when constructing the PPDU.
    auto phyHeader = dynamic_cast<const Ieee80211ErpOfdmMode *>(mode) != nullptr ?
            staticPtrCast<Ieee80211PhyHeader>(makeShared<Ieee80211ErpOfdmPhyHeader>()) : mode->getHeaderMode()->createHeader();
    phyHeader->setChunkLength(b(mode->getHeaderMode()->getLength()));
    phyHeader->setLengthField(B(packet->getDataLength()));
    if (auto htHeader = dynamicPtrCast<Ieee80211HtPhyHeader>(phyHeader)) {
        htHeader->setMcs(mode->getHtMcsIndex());
        htHeader->setChannelWidth40(mode->getDataMode()->getBandwidth() == MHz(40));
        htHeader->setShortGi(mode->isHtShortGuardInterval());
        htHeader->setAggregation(dynamicPtrCast<const ieee80211::Ieee80211MpduSubframeHeader>(packet->peekAtFront<Chunk>()) != nullptr);
        htHeader->setCrc(computeIeee80211HtSignalCrc(*htHeader));
    }
    if (auto vhtHeader = dynamicPtrCast<Ieee80211VhtPhyHeader>(phyHeader)) {
        if (auto psdu = packet->findTag<Ieee80211VhtPsduReq>()) {
            auto vhtMode = check_and_cast<const Ieee80211VhtMode *>(mode);
            auto dataMode = vhtMode->getDataMode();
            auto width = dataMode->getBandwidth();
            if (width != MHz(20) && width != MHz(40) && width != MHz(80) && width != MHz(160))
                throw cRuntimeError("Unsupported VHT SIG-A bandwidth");
            vhtHeader->setChannelWidth(width == MHz(20) ? 0 : width == MHz(40) ? 1 : width == MHz(80) ? 2 : 3);
            vhtHeader->setNumSpaceTimeStreams(dataMode->getNumberOfSpatialStreams());
            vhtHeader->setMcs(vhtMode->getVhtMcsIndex());
            vhtHeader->setGroupId(psdu->getGroupId());
            vhtHeader->setPartialAid(psdu->getPartialAid());
            vhtHeader->setShortGi(vhtMode->isVhtShortGuardInterval());
            vhtHeader->setShortGiDisambiguation(vhtHeader->getShortGi() &&
                    dataMode->getNumberOfDataSymbols(packet->getDataLength()) % 10 == 9);
        }
    }
    if (auto ofdmHeader = dynamicPtrCast<Ieee80211OfdmPhyHeader>(phyHeader)) {
        auto ofdmMode = check_and_cast<const Ieee80211OfdmMode *>(mode);
        ofdmHeader->setRate(ofdmMode->getSignalMode()->getRate());
        ofdmHeader->setParity(computeIeee80211OfdmSignalParity(ofdmHeader->getRate(), false, ofdmHeader->getLengthField().get<B>()));
        if (auto bandwidth = packet->findTag<Ieee80211BandwidthSignalingReq>()) {
            auto width = bandwidth->getBandwidth();
            if (width != MHz(20) && width != MHz(40) && width != MHz(80))
                throw cRuntimeError("Unsupported static non-HT bandwidth signaling width");
            unsigned int code = width == MHz(20) ? 0 : width == MHz(40) ? 1 : 2;
            ofdmHeader->setService(encodeIeee80211StaticBandwidthService(code));
        }
    }
    insertFcs(phyHeader);
    packet->insertAtFront(phyHeader);

    auto tailLength = dynamic_cast<const Ieee80211OfdmMode *>(mode) ? b(6) : b(0);
    auto paddingLength = mode->getDataMode()->getPaddingLength(B(phyHeader->getLengthField()));
    if (tailLength + paddingLength != b(0)) {
        const auto& phyTrailer = makeShared<BitCountChunk>(tailLength + paddingLength);
        packet->insertAtBack(phyTrailer);
    }
    const Protocol *protocol = nullptr;
    if (dynamic_cast<Ieee80211FhssPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211FhssPhy;
    else if (dynamic_cast<Ieee80211IrPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211IrPhy;
    else if (dynamic_cast<Ieee80211HrDsssPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211HrDsssPhy;
    else if (dynamic_cast<Ieee80211DsssPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211DsssPhy;
    else if (dynamic_cast<Ieee80211ErpOfdmPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211ErpOfdmPhy;
    else if (dynamic_cast<Ieee80211OfdmPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211OfdmPhy;
    else if (dynamic_cast<Ieee80211HtPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211HtPhy;
    else if (dynamic_cast<Ieee80211VhtPhyHeader *>(phyHeader.get()))
        protocol = &Protocol::ieee80211VhtPhy;
    else
        throw cRuntimeError("Invalid IEEE 802.11 PHY header type.");
    packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(protocol);
}

void Ieee80211Radio::decapsulate(Packet *packet) const
{
    auto mode = packet->getTag<Ieee80211ModeInd>()->getMode();
    const auto& phyHeader = popIeee80211PhyHeaderAtFront(packet, b(-1), Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_INCOMPLETE | Chunk::PF_ALLOW_IMPROPERLY_REPRESENTED);
    if (auto htHeader = dynamicPtrCast<const Ieee80211HtPhyHeader>(phyHeader)) {
        bool valid = isIeee80211HtSignalValid(*htHeader, mode);
        if (!valid || htHeader->getLengthField() > packet->getDataLength()) {
            packet->setBitError(true);
            packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::ieee80211Mac);
            return;
        }
    }
    if (phyHeader->isIncorrect() || phyHeader->isIncomplete() || phyHeader->isImproperlyRepresented() || !verifyFcs(phyHeader))
        packet->setBitError(true);
    auto indication = packet->getTagForUpdate<Ieee80211ModeInd>();
    indication->setSignalExtensionDuration(-1);
    auto time = packet->findTag<SignalTimeInd>();
    if (time && time->getEndTime() > time->getStartTime() && phyHeader->isCorrect() &&
            !phyHeader->isIncomplete() && !phyHeader->isImproperlyRepresented() && verifyFcs(phyHeader)) {
        auto nominalExtension = mode->getSignalExtensionTime();
        auto receivedDuration = time->getEndTime() - time->getStartTime();
        auto actualExtension = receivedDuration - mode->getDuration(B(phyHeader->getLengthField())) + nominalExtension;
        // The packet-level representation supports zero or the nominal signal extension.
        if (actualExtension == SIMTIME_ZERO || actualExtension == nominalExtension)
            indication->setSignalExtensionDuration(actualExtension);
    }
    if (auto ofdmHeader = dynamicPtrCast<const Ieee80211OfdmPhyHeader>(phyHeader)) {
        auto signal = unpackIeee80211OfdmSignalField(packIeee80211OfdmSignalField(ofdmHeader->getRate(),
                ofdmHeader->getReserved(), ofdmHeader->getLengthField().get<B>(), ofdmHeader->getParity(), ofdmHeader->getTail()));
        if (!isIeee80211OfdmSignalValid(signal))
            packet->setBitError(true);
    }
    auto tailLength = dynamic_cast<const Ieee80211OfdmMode *>(mode) ? b(6) : b(0);
    auto paddingLength = mode->getDataMode()->getPaddingLength(B(phyHeader->getLengthField()));
    if (tailLength + paddingLength != b(0))
        packet->popAtBack(tailLength + paddingLength, Chunk::PF_ALLOW_INCORRECT);
    packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::ieee80211Mac);
}

const Ptr<const Ieee80211PhyHeader> Ieee80211Radio::popIeee80211PhyHeaderAtFront(Packet *packet, b length, int flags)
{
    int id = packet->getTag<PacketProtocolTag>()->getProtocol()->getId();
    if (id == Protocol::ieee80211FhssPhy.getId())
        return packet->popAtFront<Ieee80211FhssPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211IrPhy.getId())
        return packet->popAtFront<Ieee80211IrPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211DsssPhy.getId())
        return packet->popAtFront<Ieee80211DsssPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211HrDsssPhy.getId())
        return packet->popAtFront<Ieee80211HrDsssPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211OfdmPhy.getId())
        return packet->popAtFront<Ieee80211OfdmPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211ErpOfdmPhy.getId())
        return packet->popAtFront<Ieee80211ErpOfdmPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211HtPhy.getId())
        return packet->popAtFront<Ieee80211HtPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211VhtPhy.getId())
        return packet->popAtFront<Ieee80211VhtPhyHeader>(length, flags);
    else
        throw cRuntimeError("Invalid IEEE 802.11 PHY protocol.");
}

const Ptr<const Ieee80211PhyHeader> Ieee80211Radio::peekIeee80211PhyHeaderAtFront(const Packet *packet, b length, int flags)
{
    int id = packet->getTag<PacketProtocolTag>()->getProtocol()->getId();
    if (id == Protocol::ieee80211FhssPhy.getId())
        return packet->peekAtFront<Ieee80211FhssPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211IrPhy.getId())
        return packet->peekAtFront<Ieee80211IrPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211DsssPhy.getId())
        return packet->peekAtFront<Ieee80211DsssPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211HrDsssPhy.getId())
        return packet->peekAtFront<Ieee80211HrDsssPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211OfdmPhy.getId())
        return packet->peekAtFront<Ieee80211OfdmPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211ErpOfdmPhy.getId())
        return packet->peekAtFront<Ieee80211ErpOfdmPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211HtPhy.getId())
        return packet->peekAtFront<Ieee80211HtPhyHeader>(length, flags);
    else if (id == Protocol::ieee80211VhtPhy.getId())
        return packet->peekAtFront<Ieee80211VhtPhyHeader>(length, flags);
    else
        throw cRuntimeError("Invalid IEEE 802.11 PHY protocol.");
}

} // namespace physicallayer

} // namespace inet
