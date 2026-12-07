// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/ais/AisReporting.h"

#include <ctime>
#include <string_view>

namespace inet::ais {

Define_Module(AisReporting);

namespace {

double normalizeDegrees(double angle)
{
    const auto normalized = std::fmod(angle, 360.0);
    return normalized < 0 ? normalized + 360.0 : normalized;
}

template<typename T>
void setPosition(T& report, const AisReporting::Motion& motion, int utcSecond)
{
    report.setLongitude(motion.longitude);
    report.setLatitude(motion.latitude);
    if (std::isfinite(motion.speedKnots))
        report.setSpeedOverGround(std::lround(std::min(motion.speedKnots * 10, 1022.0)));
    if (std::isfinite(motion.course))
        report.setCourseOverGround(std::lround(motion.course * 10) % 3600);
    if (std::isfinite(motion.heading))
        report.setTrueHeading(std::lround(motion.heading) % 360);
    report.setUtcSecond(utcSecond);
}

} // namespace

void AisReporting::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        mobility = check_and_cast<IMobility *>(getModuleByPath(par("mobilityModule")));
        coordinates = dynamic_cast<IGeographicCoordinateSystem *>(findModuleByPath(par("geographicCoordinateSystemModule")));
        reportReceivedSignal = registerSignal("reportReceived");
        staticDataChangedSignal = registerSignal("staticDataChanged");
        const auto mmsi = par("mmsi").intValue();
        if (mmsi <= 0 || mmsi > 999999999)
            throw cRuntimeError("MMSI must be between 1 and 999999999");
    }
}

void AisReporting::handleMessage(cMessage *message)
{
    auto packet = check_and_cast<Packet *>(message);
    emit(reportReceivedSignal, packet);
    delete packet;
}

void AisReporting::handleParameterChange(const char *parameterName)
{
    if (!parameterName || !initialized())
        return;
    const std::string_view name = parameterName;
    if (name == "dimensions" || name == "positionFixingDevice")
        emit(staticDataChangedSignal, intval_t(2));
    else if (name == "vesselName" || name == "callSign" || name == "destination" || name == "shipType")
        emit(staticDataChangedSignal, intval_t(1));
}

AisReporting::Motion AisReporting::getMotion() const
{
    Motion result;
    const auto position = mobility->getCurrentPosition();
    const auto velocity = mobility->getCurrentVelocity();
    if (coordinates && !position.isNil()) {
        const auto geo = coordinates->computeGeographicCoordinate(position);
        if (std::isfinite(geo.latitude.get()) && std::isfinite(geo.longitude.get())) {
            result.longitude = std::lround(geo.longitude.get() * 600000);
            result.latitude = std::lround(geo.latitude.get() * 600000);
            const auto oneSecondAhead = coordinates->computeGeographicCoordinate(position + velocity);
            const auto attitude = mobility->getCurrentAngularPosition().rotate(Coord(1, 0, 0));
            const auto forward = coordinates->computeGeographicCoordinate(position + attitude);
            const auto cosine = std::cos(geo.latitude.get() * M_PI / 180);
            const auto bearing = [&](const GeoCoord& target) {
                const double east = std::remainder(target.longitude.get() - geo.longitude.get(), 360.0) * cosine;
                const double north = target.latitude.get() - geo.latitude.get();
                return normalizeDegrees(std::atan2(east, north) * 180 / M_PI);
            };
            if (!velocity.isNil() && velocity.length() > 0)
                result.course = bearing(oneSecondAhead);
            if (!attitude.isNil())
                result.heading = bearing(forward);
        }
    }
    if (!velocity.isNil())
        result.speedKnots = velocity.length() * 3600 / 1852;
    return result;
}

Ptr<AisMessage> AisReporting::makeReport(int messageId, int part, uint32_t communicationState, bool itdma,
    bool carrierSense, bool assigned, bool lowPower) const
{
    const auto utcTime = time_t(std::floor(par("utcEpoch").doubleValue() + simTime().dbl()));
    const auto utc = *std::gmtime(&utcTime);
    Ptr<AisMessage> message;
    if (messageId >= 1 && messageId <= 3) {
        auto report = makeShared<AisClassAPositionReport>();
        setPosition(*report, getMotion(), utc.tm_sec);
        report->setNavigationStatus(par("navigationStatus").intValue());
        report->setRateOfTurn(par("rateOfTurn").intValue());
        report->setCommunicationState(communicationState);
        report->setLowPower(lowPower);
        message = report;
    }
    else if (messageId == 4) {
        auto report = makeShared<AisBaseStationReport>();
        const auto motion = getMotion();
        report->setLongitude(motion.longitude);
        report->setLatitude(motion.latitude);
        report->setUtcYear(utc.tm_year + 1900);
        report->setUtcMonth(utc.tm_mon + 1);
        report->setUtcDay(utc.tm_mday);
        report->setUtcHour(utc.tm_hour);
        report->setUtcMinute(utc.tm_min);
        report->setUtcSecond(utc.tm_sec);
        report->setPositionFixingDevice(par("positionFixingDevice").intValue());
        report->setCommunicationState(communicationState);
        message = report;
    }
    else if (messageId == 5) {
        auto report = makeShared<AisStaticVoyageReport>();
        report->setVesselName(par("vesselName").stringValue());
        report->setCallSign(par("callSign").stringValue());
        report->setDestination(par("destination").stringValue());
        report->setShipType(par("shipType").intValue());
        report->setDimensions(par("dimensions").intValue());
        report->setPositionFixingDevice(par("positionFixingDevice").intValue());
        message = report;
    }
    else if (messageId == 18) {
        auto report = makeShared<AisClassBPositionReport>();
        setPosition(*report, getMotion(), utc.tm_sec);
        report->setWholeMarineBand(true);
        report->setCarrierSense(carrierSense);
        report->setAssigned(assigned);
        report->setItdma(itdma || carrierSense);
        report->setCommunicationState(carrierSense ? 0x60006 : communicationState);
        report->setLowPower(lowPower);
        message = report;
    }
    else if (messageId == 24 && part == 0) {
        auto report = makeShared<AisStaticDataReportA>();
        report->setVesselName(par("vesselName").stringValue());
        message = report;
    }
    else if (messageId == 24 && part == 1) {
        auto report = makeShared<AisStaticDataReportB>();
        report->setManufacturerId(par("manufacturerId").intValue());
        if (getParentModule()->par("profile").stdstringValue() != "classA") {
            report->setCallSign(par("callSign").stringValue());
            report->setShipType(par("shipType").intValue());
            report->setDimensions(par("dimensions").intValue());
            report->setPositionFixingDevice(par("positionFixingDevice").intValue());
        }
        message = report;
    }
    else
        throw cRuntimeError("Unsupported generated AIS message %d", messageId);
    message->setMessageId(messageId);
    message->setMmsi(par("mmsi").intValue());
    return message;
}

} // namespace inet::ais
