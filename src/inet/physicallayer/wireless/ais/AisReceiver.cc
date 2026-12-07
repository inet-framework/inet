// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/ais/AisReceiver.h"

#include "inet/physicallayer/wireless/generic/GenericTransmission.h"

namespace inet::physicallayer {

Define_Module(AisReceiver);

void AisReceiver::initialize(int stage)
{
    GenericReceiver::initialize(stage);
    if (stage == INITSTAGE_LOCAL)
        frequency = Hz(par("centerFrequency").doubleValue());
}

bool AisReceiver::computeIsReceptionPossible(const IListening *listening, const IReception *reception, IRadioSignal::SignalPart part) const
{
    return dynamic_cast<const GenericTransmission *>(reception->getTransmission()) &&
        getAnalogModel()->computeIsReceptionPossible(listening, reception, mW(math::dBmW2mW(par("sensitivity").doubleValue())));
}

bool AisReceiver::computeIsReceptionAttempted(const IListening *listening, const IReception *reception,
    IRadioSignal::SignalPart part, const IInterference *interference) const
{
    // Let the scalar SNIR check decide the result of an overlapping reception.
    return computeIsReceptionPossible(listening, reception, part);
}

const IListening *AisReceiver::createListening(const IRadio *radio, simtime_t startTime, simtime_t endTime,
    const Coord& startPosition, const Coord& endPosition) const
{
    return getAnalogModel()->createListening(radio, startTime, endTime, startPosition, endPosition, frequency, Hz(25000));
}

} // namespace inet::physicallayer
