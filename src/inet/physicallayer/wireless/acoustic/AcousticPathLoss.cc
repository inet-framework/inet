// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/acoustic/AcousticPathLoss.h"

#include <limits>

namespace inet {
namespace physicallayer {

Define_Module(AcousticPathLoss);

void AcousticPathLoss::initialize(int stage)
{
    PathLossBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        referenceDistance = m(par("referenceDistance"));
        spreadingFactor = par("spreadingFactor");
        if (!std::isfinite(referenceDistance.get()) || referenceDistance <= m(0))
            throw cRuntimeError("referenceDistance must be finite and positive");
        if (!std::isfinite(spreadingFactor) || spreadingFactor <= 0)
            throw cRuntimeError("spreadingFactor must be finite and positive");
    }
}

double AcousticPathLoss::computeAbsorptionPerMeter(Hz frequency) const
{
    double kilohertz = frequency.get<kHz>();
    if (!std::isfinite(kilohertz) || kilohertz <= 0)
        throw cRuntimeError("Acoustic frequency must be finite and positive");
    // Thorp's empirical coefficient is in dB/km for frequency in kHz.
    double squaredFrequency = kilohertz * kilohertz;
    double absorptionPerKilometer = 0.11 / (1 + 1 / squaredFrequency) + 44 / (1 + 4100 / squaredFrequency) + 0.000275 * squaredFrequency + 0.003;
    if (!std::isfinite(absorptionPerKilometer))
        throw cRuntimeError("Acoustic absorption is unrepresentable at the given frequency");
    return absorptionPerKilometer / 1000;
}

double AcousticPathLoss::computeTransmissionLoss(m distance, double absorptionPerMeter) const
{
    if (distance <= referenceDistance)
        return 0;
    double spreadingLoss = 10 * spreadingFactor * (std::log10(distance.get()) - std::log10(referenceDistance.get()));
    return spreadingLoss + absorptionPerMeter * (distance - referenceDistance).get();
}

double AcousticPathLoss::computeDistancePathLoss(mps propagationSpeed, Hz frequency, m distance) const
{
    if (!std::isfinite(distance.get()) || distance < m(0))
        throw cRuntimeError("Acoustic path distance must be finite and nonnegative");
    return std::pow(10, -computeTransmissionLoss(distance, computeAbsorptionPerMeter(frequency)) / 10);
}

m AcousticPathLoss::computeRange(mps propagationSpeed, Hz frequency, double loss) const
{
    if (std::isnan(frequency.get()) || std::isnan(loss))
        return m(NaN);
    double absorptionPerMeter = computeAbsorptionPerMeter(frequency);
    if (loss < 0 || loss > 1)
        throw cRuntimeError("Acoustic gain must be in [0,1]");
    if (loss == 0)
        return m(std::numeric_limits<double>::infinity());
    if (loss == 1)
        return referenceDistance;

    double targetLoss = -10 * std::log10(loss);
    m lower = referenceDistance;
    m upper = lower;
    const m maxDistance(std::numeric_limits<double>::max());
    // Spreading and absorption both increase with distance. Bracket the root
    // first so bisection does not depend on the scale of the scenario.
    while (computeTransmissionLoss(upper, absorptionPerMeter) < targetLoss) {
        if (upper == maxDistance)
            throw cRuntimeError("Acoustic range exceeds representable distance");
        lower = upper;
        upper = upper < maxDistance / 2 ? upper * 2 : maxDistance;
    }
    for (int iteration = 0; iteration < 32; iteration++) {
        m middle = lower + (upper - lower) / 2;
        if (computeTransmissionLoss(middle, absorptionPerMeter) < targetLoss)
            lower = middle;
        else
            upper = middle;
    }
    return lower + (upper - lower) / 2;
}

} // namespace physicallayer
} // namespace inet
