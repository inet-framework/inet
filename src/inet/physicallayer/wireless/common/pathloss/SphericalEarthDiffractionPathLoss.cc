// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/physicallayer/wireless/common/pathloss/SphericalEarthDiffractionPathLoss.h"

#include "inet/common/geometry/common/Wgs84.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"

namespace inet::physicallayer {

Define_Module(SphericalEarthDiffractionPathLoss);

void SphericalEarthDiffractionPathLoss::initialize(int stage)
{
    Module::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        coordinateSystem = check_and_cast<Wgs84EcefGeographicCoordinateSystem *>(getModuleByPath(par("coordinateSystemModule")));
        // ITU-R P.834-9 section 2, equation (3): scale the Earth radius for refraction.
        effectiveRadius = par("effectiveEarthRadiusFactor").doubleValue() * wgs84::MEAN_RADIUS;
        seaLevelAltitude = par("seaLevelAltitude");
        relativePermittivity = par("relativePermittivity");
        conductivity = par("conductivity");
        const auto polarization = par("polarization").stdstringValue();
        if (!std::isfinite(effectiveRadius) || effectiveRadius <= 0 || !std::isfinite(seaLevelAltitude) ||
            !std::isfinite(relativePermittivity) || relativePermittivity < 1 ||
            !std::isfinite(conductivity) || conductivity < 0 ||
            (polarization != "horizontal" && polarization != "vertical"))
            throw cRuntimeError("Invalid smooth spherical-Earth surface or polarization");
        vertical = polarization == "vertical";
    }
}

SphericalEarthDiffractionPathLoss::ReceptionPathLoss::ReceptionPathLoss(mps propagationSpeed, double surfaceDistance,
        double slantDistance, double transmitterHeight, double receiverHeight, double effectiveRadius,
        double relativePermittivity, double conductivity, bool vertical) :
    propagationSpeed(propagationSpeed), surfaceDistance(surfaceDistance), slantDistance(slantDistance),
    transmitterHeight(transmitterHeight), receiverHeight(receiverHeight), effectiveRadius(effectiveRadius),
    relativePermittivity(relativePermittivity), conductivity(conductivity), vertical(vertical)
{
}

double SphericalEarthDiffractionPathLoss::ReceptionPathLoss::marginalDiffractionLoss(double wavelength, double radius) const
{
    // ITU-R P.526-16 Annex 1 section 3.1.1, equations (11)-(18b), in metres.
    const double conductiveTerm = 60 * wavelength * conductivity;
    double admittance = std::cbrt(wavelength / (2 * M_PI * radius)) /
        std::sqrt(std::hypot(relativePermittivity - 1, conductiveTerm));
    if (vertical)
        admittance *= std::hypot(relativePermittivity, conductiveTerm);
    if (!std::isfinite(admittance) || admittance > 1)
        throw cRuntimeError("Surface admittance exceeds the domain of the P.526 first-term method (K=%g)", admittance);

    const double admittanceSquared = admittance * admittance;
    const double admittanceFourth = admittanceSquared * admittanceSquared;
    const double beta = (1 + 1.6 * admittanceSquared + 0.67 * admittanceFourth) /
        (1 + 4.5 * admittanceSquared + 1.53 * admittanceFourth);
    const double x = beta * std::cbrt(M_PI / (wavelength * radius * radius)) * surfaceDistance;
    const double distanceTerm = x >= 1.6 ? 11 + 10 * std::log10(x) - 17.6 * x :
        -20 * std::log10(x) - 5.6488 * std::pow(x, 1.425);
    const auto heightGain = [&](double height) {
        const double y = 2 * beta * std::cbrt(M_PI * M_PI / (wavelength * wavelength * radius)) * height;
        const double b = beta * y;
        const double gain = b > 2 ? 17.6 * std::sqrt(b - 1.1) - 5 * std::log10(b - 1.1) - 8 :
            20 * std::log10(b * (1 + 0.1 * b * b));
        return std::max(gain, 2 + 20 * std::log10(admittance));
    };
    return -(distanceTerm + heightGain(transmitterHeight) + heightGain(receiverHeight));
}

double SphericalEarthDiffractionPathLoss::ReceptionPathLoss::additionalDiffractionLoss(double wavelength) const
{
    // ITU-R P.526-16 Annex 1 section 3.2, equations (21)-(25).
    const double sumOfRoots = std::sqrt(transmitterHeight) + std::sqrt(receiverHeight);
    const double horizon = std::sqrt(2 * effectiveRadius) * sumOfRoots;
    if (surfaceDistance >= horizon)
        return marginalDiffractionLoss(wavelength, effectiveRadius);

    const double heightSum = transmitterHeight + receiverHeight;
    const double distanceRatio = surfaceDistance * surfaceDistance / (4 * effectiveRadius * heightSum);
    const double heightAsymmetry = (transmitterHeight - receiverHeight) / heightSum;
    const double onePlusRatio = 1 + distanceRatio;
    const double argument = 1.5 * heightAsymmetry * std::sqrt(3 * distanceRatio / onePlusRatio) / onePlusRatio;
    // cos(pi/3 + acos(argument)/3) equals sin(asin(argument)/3) and avoids cancellation.
    const double b = distanceRatio == 0 ? heightAsymmetry :
        2 * std::sqrt(onePlusRatio / (3 * distanceRatio)) * std::sin(std::asin(std::clamp(argument, -1.0, 1.0)) / 3);
    const double firstSegment = surfaceDistance * (1 + b) / 2;
    const double secondSegment = surfaceDistance - firstSegment;
    const double clearance = ((transmitterHeight - firstSegment * firstSegment / (2 * effectiveRadius)) * secondSegment +
                              (receiverHeight - secondSegment * secondSegment / (2 * effectiveRadius)) * firstSegment) / surfaceDistance;
    const double requiredClearance = 0.552 * std::sqrt(firstSegment * secondSegment * wavelength / surfaceDistance);
    if (clearance >= requiredClearance)
        return 0;
    const double radiusForHorizon = surfaceDistance / sumOfRoots;
    const double loss = marginalDiffractionLoss(wavelength, radiusForHorizon * radiusForHorizon / 2);
    return loss < 0 ? 0 : (1 - clearance / requiredClearance) * loss;
}

double SphericalEarthDiffractionPathLoss::ReceptionPathLoss::computePathLoss(Hz frequency) const
{
    const double wavelength = propagationSpeed.get() / frequency.get();
    if (!std::isfinite(frequency.get()) || frequency.get() < 10e6 || !std::isfinite(wavelength) || wavelength <= 0)
        throw cRuntimeError("Smooth spherical-Earth diffraction requires a finite frequency of at least 10 MHz and positive propagation speed");
    if (slantDistance == 0)
        return 1;
    if (!std::isfinite(slantDistance) || !std::isfinite(surfaceDistance) ||
        !std::isfinite(transmitterHeight) || transmitterHeight <= 0 ||
        !std::isfinite(receiverHeight) || receiverHeight <= 0)
        throw cRuntimeError("Smooth spherical-Earth diffraction requires finite geometry and positive antenna heights");
    const double loss = surfaceDistance == 0 ? 0 : additionalDiffractionLoss(wavelength);
    if (!std::isfinite(loss))
        throw cRuntimeError("Invalid smooth spherical-Earth diffraction loss");
    // ITU-R P.525-5 Annex 1 section 2.3, equation (5), using the actual slant distance.
    const double spreading = wavelength / (4 * M_PI * slantDistance);
    return std::min(1.0, spreading * spreading * std::pow(10.0, -loss / 10));
}

Ptr<const IReceptionPathLoss> SphericalEarthDiffractionPathLoss::computeReceptionPathLoss(const IRadio *receiverRadio,
        const ITransmission *transmission, const IArrival *arrival) const
{
    const auto& transmitter = transmission->getStartPosition();
    const auto& receiver = arrival->getStartPosition();
    const auto transmitterGeo = coordinateSystem->computeGeographicCoordinate(transmitter);
    const auto receiverGeo = coordinateSystem->computeGeographicCoordinate(receiver);
    return makeShared<ReceptionPathLoss>(transmission->getMedium()->getPropagation()->getPropagationSpeed(),
                                         wgs84::greatCircleDistance(transmitterGeo, receiverGeo), transmitter.distance(receiver),
                                         transmitterGeo.altitude.get() - seaLevelAltitude, receiverGeo.altitude.get() - seaLevelAltitude,
                                         effectiveRadius, relativePermittivity, conductivity, vertical);
}

std::ostream& SphericalEarthDiffractionPathLoss::printToStream(std::ostream& stream, int level, int evFlags) const
{
    return stream << "SphericalEarthDiffractionPathLoss";
}

std::ostream& SphericalEarthDiffractionPathLoss::ReceptionPathLoss::printToStream(std::ostream& stream, int level, int evFlags) const
{
    return stream << "SphericalEarthDiffractionPathLoss::ReceptionPathLoss";
}

} // namespace inet::physicallayer
