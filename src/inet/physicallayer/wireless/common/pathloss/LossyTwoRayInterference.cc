// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/common/pathloss/LossyTwoRayInterference.h"

#include <complex>

#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet::physicallayer {

Define_Module(LossyTwoRayInterference);

void LossyTwoRayInterference::initialize(int stage)
{
    Module::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        relativePermittivity = par("relativePermittivity");
        conductivity = par("conductivity");
        const auto polarization = par("polarization").stdstringValue();
        if (!std::isfinite(relativePermittivity) || relativePermittivity < 1 ||
            !std::isfinite(conductivity) || conductivity < 0 ||
            (polarization != "horizontal" && polarization != "vertical"))
            throw cRuntimeError("Invalid reflecting surface permittivity, conductivity, or polarization");
        vertical = polarization == "vertical";
    }
}

LossyTwoRayInterference::ReceptionPathLoss::ReceptionPathLoss(mps propagationSpeed, double horizontalDistance,
        double transmitterHeight, double receiverHeight, double relativePermittivity, double conductivity, bool vertical) :
    propagationSpeed(propagationSpeed), horizontalDistance(horizontalDistance), transmitterHeight(transmitterHeight),
    receiverHeight(receiverHeight), relativePermittivity(relativePermittivity), conductivity(conductivity), vertical(vertical)
{
}

double LossyTwoRayInterference::ReceptionPathLoss::computePathLoss(Hz frequency) const
{
    const double speed = propagationSpeed.get();
    const double carrier = frequency.get();
    if (!std::isfinite(speed) || speed <= 0 || !std::isfinite(carrier) || carrier <= 0)
        throw cRuntimeError("Two-ray calculation requires finite positive frequency and propagation speed");
    const double direct = std::hypot(horizontalDistance, transmitterHeight - receiverHeight);
    if (direct == 0)
        return 1;
    if (!(transmitterHeight > 0) || !(receiverHeight > 0) || !std::isfinite(direct))
        throw cRuntimeError("Two-ray antennas must be at finite positions above the Cartesian reflecting plane");
    const double reflected = std::hypot(horizontalDistance, transmitterHeight + receiverHeight);
    const double sine = (transmitterHeight + receiverHeight) / reflected;
    const double cosine = horizontalDistance / reflected;
    const double wavelength = speed / carrier;

    // ITU-R Handbook on Earth-Space Propagation (1996), section 8.2.1.1.
    // Fresnel coefficient for a plane surface, using exp(j omega t).
    constexpr double vacuumPermittivity = 8.8541878128e-12;
    const std::complex<double> permittivity(relativePermittivity, -conductivity / (2 * M_PI * carrier * vacuumPermittivity));
    const auto normal = std::sqrt(permittivity - cosine * cosine);
    const auto tangential = vertical ? permittivity * sine : std::complex<double>(sine);
    const auto reflection = (tangential - normal) / (tangential + normal);
    // Rationalize the difference of the path lengths for long, grazing paths.
    const double excess = 4 * transmitterHeight * receiverHeight / (reflected + direct);
    const double phase = 2 * M_PI * excess / wavelength;
    // ITU-R P.525-5 Annex 1 section 2.3, equation (5).
    const double spreading = wavelength / (4 * M_PI * direct);
    const double gain = spreading * spreading * std::norm(1.0 + reflection * std::polar(1.0, -phase));
    if (std::isnan(gain))
        throw cRuntimeError("Invalid coherent two-ray attenuation");
    return std::min(1.0, gain);
}

Ptr<const IReceptionPathLoss> LossyTwoRayInterference::computeReceptionPathLoss(const IRadio *receiverRadio,
        const ITransmission *transmission, const IArrival *arrival) const
{
    const auto& transmitter = transmission->getStartPosition();
    const auto& receiver = arrival->getStartPosition();
    if (!std::isfinite(transmitter.z) || !std::isfinite(receiver.z))
        throw cRuntimeError("Two-ray antennas must have finite Cartesian heights");
    return makeShared<ReceptionPathLoss>(transmission->getMedium()->getPropagation()->getPropagationSpeed(),
                                         std::hypot(transmitter.x - receiver.x, transmitter.y - receiver.y),
                                         transmitter.z, receiver.z, relativePermittivity, conductivity, vertical);
}

std::ostream& LossyTwoRayInterference::printToStream(std::ostream& stream, int level, int evFlags) const
{
    return stream << "LossyTwoRayInterference";
}

std::ostream& LossyTwoRayInterference::ReceptionPathLoss::printToStream(std::ostream& stream, int level, int evFlags) const
{
    return stream << "LossyTwoRayInterference::ReceptionPathLoss";
}

} // namespace inet::physicallayer
