// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/ais/AisVesselTracker.h"

#include "inet/applications/ais/AisReporting.h"
#include "inet/common/geometry/common/Wgs84.h"

namespace inet::ais {

Define_Module(AisVesselTracker);

namespace {

template<typename Report>
AisVesselTracker::DynamicObservation observeMotion(const Report& report)
{
    return {report.getLatitude(), report.getLongitude(), report.getSpeedOverGround(),
            report.getCourseOverGround(), simTime()};
}

void retainText(std::string& field, const char *value)
{
    const std::string text(value);
    if (text.find_first_not_of(" @") != std::string::npos)
        field = text;
}

template<typename T>
void retainNonzero(T& field, T value)
{
    if (value != 0)
        field = value;
}

} // namespace

bool AisVesselTracker::DynamicObservation::hasValidPosition() const
{
    return latitude >= -54000000 && latitude <= 54000000 &&
           longitude >= -108000000 && longitude <= 108000000;
}

GeoCoord AisVesselTracker::DynamicObservation::getPosition() const
{
    return {deg(latitude / 600000.0), deg(longitude / 600000.0), m(NaN)};
}

simtime_t AisVesselTracker::Vessel::getLastReceived() const
{
    return std::max(lastDynamic ? lastDynamic->received : firstReceived, lastStaticReceived.value_or(firstReceived));
}

AisVesselTracker::~AisVesselTracker()
{
    unsubscribeAll();
}

void AisVesselTracker::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        staleAfter = par("staleAfter");
        expireAfter = par("expireAfter");
        retentionTime = par("retentionTime");
        predictionHorizon = par("predictionHorizon");
        const auto mode = par("predictionMode").stdstringValue();
        if (staleAfter < SIMTIME_ZERO || expireAfter < staleAfter || retentionTime < expireAfter)
            throw cRuntimeError("Expected 0 <= staleAfter <= expireAfter <= retentionTime");
        if (predictionHorizon < SIMTIME_ZERO || (mode != "none" && mode != "constantVelocity"))
            throw cRuntimeError("Invalid prediction mode or horizon");
        predictConstantVelocity = mode == "constantVelocity";
    }
}

void AisVesselTracker::handleStartOperation(LifecycleOperation *operation)
{
    const auto reporting = check_and_cast<AisReporting *>(getModuleByPath(par("reportingModule")));
    reporting->subscribe("reportReceived", this);
    nextCleanup = simTime();
}

void AisVesselTracker::handleStopOperation(LifecycleOperation *operation)
{
    unsubscribeAll();
    vessels.clear();
}

void AisVesselTracker::handleCrashOperation(LifecycleOperation *operation)
{
    handleStopOperation(operation);
}

void AisVesselTracker::handleMessageWhenUp(cMessage *message)
{
    throw cRuntimeError("Unexpected message %s", message->getFullName());
}

void AisVesselTracker::receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details)
{
    Enter_Method_Silent();
    const auto report = check_and_cast<const Packet *>(value)->peekAtFront<AisMessage>();
    const auto classA = dynamic_cast<const AisClassAPositionReport *>(report.get());
    const auto classB = dynamic_cast<const AisClassBPositionReport *>(report.get());
    const auto voyage = dynamic_cast<const AisStaticVoyageReport *>(report.get());
    const auto partA = dynamic_cast<const AisStaticDataReportA *>(report.get());
    const auto partB = dynamic_cast<const AisStaticDataReportB *>(report.get());
    if (!classA && !classB && !voyage && !partA && !partB)
        return;

    const auto now = simTime();
    if (now >= nextCleanup) {
        auto it = vessels.begin();
        while (it != vessels.end()) {
            if (now - it->second.getLastReceived() >= retentionTime)
                it = vessels.erase(it);
            else
                ++it;
        }
        nextCleanup = now + 60;
    }
    const auto mmsi = report->getMmsi();
    auto it = vessels.find(mmsi);
    if (it != vessels.end() && now - it->second.getLastReceived() >= retentionTime) {
        vessels.erase(it);
        it = vessels.end();
    }
    if (it == vessels.end()) {
        it = vessels.try_emplace(mmsi).first;
        it->second.firstReceived = now;
    }
    auto& vessel = it->second;
    if (classA || classB) {
        vessel.vesselClass = classA ? VesselClass::CLASS_A : VesselClass::CLASS_B;
        vessel.lastDynamic = classA ? observeMotion(*classA) : observeMotion(*classB);
        if (vessel.lastDynamic->hasValidPosition())
            vessel.lastPosition = vessel.lastDynamic;
    }
    else {
        vessel.lastStaticReceived = now;
        if (voyage) {
            vessel.vesselClass = VesselClass::CLASS_A;
            retainText(vessel.name, voyage->getVesselName());
            retainText(vessel.callSign, voyage->getCallSign());
            retainText(vessel.destination, voyage->getDestination());
            retainNonzero(vessel.imoNumber, voyage->getImoNumber());
            retainNonzero(vessel.shipType, voyage->getShipType());
            retainNonzero(vessel.dimensions, voyage->getDimensions());
            retainNonzero(vessel.positionFixingDevice, voyage->getPositionFixingDevice());
            retainNonzero(vessel.draught, voyage->getDraught());
            if (voyage->getEstimatedTimeOfArrival() != 1596)
                vessel.estimatedTimeOfArrival = voyage->getEstimatedTimeOfArrival();
        }
        else if (partA)
            retainText(vessel.name, partA->getVesselName());
        else {
            retainNonzero(vessel.manufacturerId, partB->getManufacturerId());
            if (vessel.vesselClass == VesselClass::CLASS_B) {
                retainText(vessel.callSign, partB->getCallSign());
                retainNonzero(vessel.shipType, partB->getShipType());
                retainNonzero(vessel.dimensions, partB->getDimensions());
                retainNonzero(vessel.positionFixingDevice, partB->getPositionFixingDevice());
            }
        }
    }
}

std::optional<AisVesselTracker::Vessel> AisVesselTracker::getVessel(uint32_t mmsi) const
{
    const auto it = vessels.find(mmsi);
    if (it == vessels.end() || simTime() - it->second.getLastReceived() >= retentionTime)
        return {};
    return it->second;
}

AisVesselTracker::Freshness AisVesselTracker::getFreshness(const Vessel& vessel) const
{
    if (!vessel.lastPosition)
        return Freshness::UNAVAILABLE;
    const auto age = simTime() - vessel.lastPosition->received;
    if (age >= expireAfter)
        return Freshness::EXPIRED;
    return age >= staleAfter ? Freshness::STALE : Freshness::FRESH;
}

std::optional<GeoCoord> AisVesselTracker::predictPosition(const Vessel& vessel) const
{
    if (!predictConstantVelocity || !vessel.lastPosition || getFreshness(vessel) == Freshness::EXPIRED)
        return {};
    const auto& observation = *vessel.lastPosition;
    const auto age = simTime() - observation.received;
    if (age > predictionHorizon || observation.speed >= 1022)
        return {};
    const auto position = observation.getPosition();
    if (observation.speed == 0)
        return position;
    if (observation.course >= 3600)
        return {};

    // Spherical direct geodesic using the received position and initial course.
    constexpr double radiansPerDegree = M_PI / 180;
    const auto latitude = position.latitude.get() * radiansPerDegree;
    const auto course = observation.course / 10.0 * radiansPerDegree;
    const auto angularDistance = observation.speed / 10.0 * (1852.0 / 3600) * age.dbl() / wgs84::MEAN_RADIUS;
    const auto predictedLatitude = std::asin(std::clamp(std::sin(latitude) * std::cos(angularDistance) +
                                                       std::cos(latitude) * std::sin(angularDistance) * std::cos(course), -1.0, 1.0));
    const auto longitudeChange = std::atan2(std::sin(course) * std::sin(angularDistance) * std::cos(latitude),
                                           std::cos(angularDistance) - std::sin(latitude) * std::sin(predictedLatitude));
    const auto longitude = std::remainder(position.longitude.get() + longitudeChange / radiansPerDegree, 360.0);
    return GeoCoord(deg(predictedLatitude / radiansPerDegree), deg(longitude), m(NaN));
}

} // namespace inet::ais
