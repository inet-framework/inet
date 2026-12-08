// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/ais/AisReceiver.h"

#include <algorithm>
#include <iterator>

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/math/Functions.h"
#include "inet/physicallayer/wireless/ais/AisGmskData.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarMediumAnalogModel.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarNoise.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceiverAnalogModel.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/generic/GenericTransmission.h"

namespace inet::physicallayer {

Define_Module(AisReceiver);

namespace {

constexpr int TRAINING_BITS = 24; // M.1371-6 A2-2.5 and A6-4.2.1.4

template<size_t N>
double interpolate(const aisgmsk::Knot (&table)[N], double snirDb)
{
    auto upper = std::lower_bound(std::begin(table), std::end(table), snirDb,
        [](const auto& knot, double value) { return knot.snirDb < value; });
    if (upper == std::begin(table))
        return upper->value;
    if (upper == std::end(table))
        return table[N - 1].value;
    const auto& lower = *(upper - 1);
    const double position = (snirDb - lower.snirDb) / (upper->snirDb - lower.snirDb);
    return lower.value + position * (upper->value - lower.value);
}

} // namespace

void AisReceiver::initialize(int stage)
{
    GenericReceiver::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        frequency = Hz(par("centerFrequency").doubleValue());
        const auto mode = par("receptionModel").stdstringValue();
        useGmsk = mode == "gmsk";
        if (!useGmsk && mode != "threshold")
            throw cRuntimeError("Unknown AIS receptionModel '%s'", mode.c_str());
        if (useGmsk) {
            frameProtocol = Protocol::getProtocol("aisFrame");
            if (ignoreInterference)
                throw cRuntimeError("AIS GMSK reception requires ignoreInterference = false");
            if (getParentModule()->par("separateReceptionParts").boolValue())
                throw cRuntimeError("AIS GMSK reception requires separateReceptionParts = false");
        }
    }
    else if (stage == INITSTAGE_PHYSICAL_ENVIRONMENT && useGmsk) {
        const auto radio = check_and_cast<const IRadio *>(getParentModule());
        if (!dynamic_cast<const ScalarReceiverAnalogModel *>(getAnalogModel()) ||
            !dynamic_cast<const ScalarMediumAnalogModel *>(radio->getMedium()->getAnalogModel()))
            throw cRuntimeError("AIS GMSK reception requires scalar receiver and medium analog models");
    }
}

Packet *AisReceiver::computeReceivedPacket(const ISnir *snir, bool isReceptionSuccessful) const
{
    auto packet = GenericReceiver::computeReceivedPacket(snir, isReceptionSuccessful);
    auto analog = dynamic_cast<const ScalarReceptionAnalogModel *>(snir->getReception()->getAnalogModel());
    if (analog) {
        auto band = packet->addTagIfAbsent<SignalBandInd>();
        band->setCenterFrequency(analog->getCenterFrequency());
        band->setBandwidth(analog->getBandwidth());
    }
    return packet;
}

bool AisReceiver::computeIsReceptionPossible(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part) const
{
    const auto transmission = dynamic_cast<const GenericTransmission *>(reception->getTransmission());
    if (transmission == nullptr)
        return false;
    if (useGmsk) {
        const auto packet = transmission->getPacket();
        const auto protocol = packet == nullptr ? nullptr : packet->findTag<PacketProtocolTag>();
        return protocol && protocol->getProtocol() == frameProtocol && packet->getDataLength() > b(TRAINING_BITS) &&
            getAnalogModel()->computeIsReceptionPossible(listening, reception, W(0));
    }
    return getAnalogModel()->computeIsReceptionPossible(listening, reception, mW(math::dBmW2mW(par("sensitivity").doubleValue())));
}

bool AisReceiver::computeIsReceptionAttempted(const IListening *listening, const IReception *reception,
    IRadioSignal::SignalPart part, const IInterference *interference) const
{
    // Both reception models evaluate overlapping bursts at completion.
    return computeIsReceptionPossible(listening, reception, part);
}

AisReceiver::GmskProbability AisReceiver::computeGmskProbability(const IReception *reception, const ISnir *snir) const
{
    const auto encodedBits = reception->getTransmission()->getPacket()->getDataLength().get<b>();
    const auto trainingStart = reception->getDataStartTime();
    const auto dataEnd = reception->getDataEndTime();
    const auto trainingEnd = trainingStart + (dataEnd - trainingStart) * (double(TRAINING_BITS) / encodedBits);
    if (trainingEnd <= trainingStart || trainingEnd >= dataEnd)
        throw cRuntimeError("AIS GMSK reception requires positive training and post-training durations");
    const auto analog = check_and_cast<const ScalarReceptionAnalogModel *>(reception->getAnalogModel());
    const double wantedPower = analog->getPower().get();
    if (!std::isfinite(wantedPower) || wantedPower < 0)
        throw cRuntimeError("Invalid AIS GMSK received power: %g W", wantedPower);
    if (wantedPower == 0)
        return {trainingStart, 0, 1};

    using namespace math;
    const auto power = check_and_cast<const ScalarNoise *>(snir->getNoise())->getPower();
    const Interval<simtime_t> encoded{Point<simtime_t>(trainingStart), Point<simtime_t>(dataEnd), 0b1, 0b0, 0b0};
    double minimumTrainingSnirDb = INFINITY;
    double loss = 0;
    power->partition(encoded, [&](const auto& interval, const auto *function) {
        const auto start = std::max(std::get<0>(interval.getLower()), trainingStart);
        const auto end = std::min(std::get<0>(interval.getUpper()), dataEnd);
        if (start >= end)
            return;
        const double noise = check_and_cast<const ConstantFunction<W, Domain<simtime_t>> *>(function)->getConstantValue().get();
        if (!std::isfinite(noise))
            throw cRuntimeError("Invalid AIS GMSK noise power: %g W", noise);
        // The scalar medium may leave a negative roundoff residue after removing energy.
        const double impairment = std::max(0.0, noise) + aisgmsk::receiverNoiseWatts;
        const double snirDb = impairment == 0 ? INFINITY : 10 * (std::log10(wantedPower) - std::log10(impairment));
        if (start < trainingEnd)
            minimumTrainingSnirDb = std::min(minimumTrainingSnirDb, snirDb);
        if (end > trainingEnd) {
            const double bitExposure = (encodedBits - TRAINING_BITS) * ((end - std::max(start, trainingEnd)) / (dataEnd - trainingEnd));
            loss += bitExposure * interpolate(aisgmsk::lossPerBit, snirDb);
        }
    });
    const double acquisition = minimumTrainingSnirDb < aisgmsk::acquisition[0].snirDb ? 0 :
        interpolate(aisgmsk::acquisition, minimumTrainingSnirDb);
    return {trainingStart, acquisition, 1 - acquisition * std::exp(-loss)};
}

bool AisReceiver::computeIsReceptionSuccessful(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir) const
{
    if (!useGmsk)
        return GenericReceiver::computeIsReceptionSuccessful(listening, reception, part, interference, snir);

    const auto probability = computeGmskProbability(reception, snir);
    const double per = probability.packetErrorRate;
    const bool success = per == 0 || (per < 1 && getRNG(0)->doubleRand() >= per);
    const auto analog = check_and_cast<const ScalarReceptionAnalogModel *>(reception->getAnalogModel());
    EV_DEBUG << "AIS GMSK decision receiver=" << getFullPath() << " transmission=" << reception->getTransmission()->getId()
             << " frequency=" << analog->getCenterFrequency() << " wantedPower=" << analog->getPower()
             << " trainingStart=" << probability.trainingStart << " acquisition=" << probability.acquisition
             << " PER=" << per << " successful=" << success << '\n';
    return success;
}

const IListening *AisReceiver::createListening(const IRadio *radio, simtime_t startTime, simtime_t endTime,
    const Coord& startPosition, const Coord& endPosition) const
{
    return getAnalogModel()->createListening(radio, startTime, endTime, startPosition, endPosition, frequency, Hz(25000));
}

} // namespace inet::physicallayer
