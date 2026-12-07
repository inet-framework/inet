// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/common/INETDefs.h"

#ifdef INET_WITH_AIS

#include <iomanip>
#include <locale>
#include <map>
#include <optional>
#include <sstream>

#include "inet/applications/ais/AisReporting.h"
#include "inet/applications/ais/AisVesselTracker.h"

namespace inet::visualizer {

namespace {

void appendValue(std::ostream& text, double value, int precision, const char *unit)
{
    if (std::isfinite(value))
        text << std::setprecision(precision) << value << unit;
    else
        text << "unavailable";
}

void appendMotion(std::ostream& text, const ais::AisReporting::Motion& motion)
{
    text << "\nLat: ";
    appendValue(text, std::abs(motion.latitude) <= 54000000 ? motion.latitude / 600000.0 : NaN, 5, "°");
    text << "  Lon: ";
    appendValue(text, std::abs(motion.longitude) <= 108000000 ? motion.longitude / 600000.0 : NaN, 5, "°");
    text << "\nSpeed: ";
    appendValue(text, motion.speedKnots, 1, " kn");
    text << "  Course: ";
    appendValue(text, motion.course, 1, "°");
    text << "  Heading: ";
    appendValue(text, motion.heading, 1, "°");
}

} // namespace

class AisVesselTooltipVisualizer : public SimpleModule, public cListener
{
  private:
    struct ReceivedReport {
        ais::AisReporting::Motion motion;
        simtime_t receptionTime;
        int messageId;
        bool speedAtLeast102Knots;
    };

    struct VesselState {
        ais::AisReporting *reporting;
        std::optional<ReceivedReport> lastReport;
    };

    std::map<int, VesselState> vessels;
    std::string receiverName;
    const ais::AisVesselTracker *tracker = nullptr;

  protected:
    virtual void initialize() override;
    virtual void refreshDisplay() const override;
    virtual void receiveSignal(cComponent *source, simsignal_t signal, cObject *object, cObject *details) override;
};

Define_Module(AisVesselTooltipVisualizer);

void AisVesselTooltipVisualizer::initialize()
{
    SimpleModule::initialize();
    if (!getEnvir()->isGUI())
        return;
    const auto vectorName = par("vesselModuleVector").stringValue();
    const auto network = getParentModule();
    const auto vesselCount = network->getSubmoduleVectorSize(vectorName);
    for (int index = 0; index < vesselCount; index++) {
        auto vessel = network->getSubmodule(vectorName, index);
        auto reporting = check_and_cast<ais::AisReporting *>(vessel->getSubmodule("reporting"));
        const int mmsi = reporting->par("mmsi").intValue();
        if (!vessels.emplace(mmsi, VesselState{reporting, std::nullopt}).second)
            throw cRuntimeError("The vessel tooltip requires a unique MMSI for each vessel (duplicate %d)", mmsi);
    }
    auto receiverReporting = check_and_cast<ais::AisReporting *>(getModuleByPath(par("receiverReportingModule")));
    receiverName = receiverReporting->getParentModule()->getFullName();
    const auto trackerPath = par("trackerModule").stringValue();
    if (*trackerPath) {
        tracker = check_and_cast<ais::AisVesselTracker *>(getModuleByPath(trackerPath));
        receiverName = tracker->getParentModule()->getFullName();
    }
    else
        receiverReporting->subscribe("reportReceived", this);
}

void AisVesselTooltipVisualizer::receiveSignal(cComponent *source, simsignal_t signal, cObject *object, cObject *details)
{
    const auto packet = check_and_cast<Packet *>(object);
    const auto message = packet->peekAtFront<ais::AisMessage>();
    const auto vessel = vessels.find(message->getMmsi());
    if (vessel == vessels.end())
        return;

    const auto storeReport = [&](const auto& report) {
        ais::AisReporting::Motion motion;
        motion.latitude = report.getLatitude();
        motion.longitude = report.getLongitude();
        const auto speed = report.getSpeedOverGround();
        const auto course = report.getCourseOverGround();
        const auto heading = report.getTrueHeading();
        motion.speedKnots = speed < 1023 ? speed / 10.0 : NaN;
        motion.course = course < 3600 ? course / 10.0 : NaN;
        motion.heading = heading < 360 ? heading : NaN;
        vessel->second.lastReport = ReceivedReport{motion, simTime(), static_cast<int>(message->getMessageId()), speed == 1022};
    };
    if (const auto report = dynamicPtrCast<const ais::AisClassAPositionReport>(message))
        storeReport(*report);
    else if (const auto report = dynamicPtrCast<const ais::AisClassBPositionReport>(message))
        storeReport(*report);
}

void AisVesselTooltipVisualizer::refreshDisplay() const
{
    for (const auto& [mmsi, state] : vessels) {
        auto vessel = state.reporting->getParentModule();
        std::ostringstream text;
        text.imbue(std::locale::classic());
        text << std::fixed << "Current info\n" << vessel->getFullName()
             << "  MMSI " << std::setfill('0') << std::setw(9) << mmsi
             << "  (" << vessel->par("profile").stringValue() << ")";
        appendMotion(text, state.reporting->getMotion());
        text << "\n\nLast received report (" << receiverName << ")";
        if (tracker) {
            using Freshness = ais::AisVesselTracker::Freshness;
            const auto tracked = tracker->getVessel(mmsi);
            if (tracked && tracked->lastPosition) {
                const auto& observed = *tracked->lastPosition;
                const auto freshness = tracker->getFreshness(*tracked);
                text << "\nObserved position: " << std::setprecision(5) << observed.latitude / 600000.0 << "°, "
                     << observed.longitude / 600000.0 << "°"
                     << "\nReception age: " << std::setprecision(2) << (simTime() - observed.received).dbl() << " s ("
                     << (freshness == Freshness::EXPIRED ? "expired" : freshness == Freshness::STALE ? "stale" : "fresh") << ')';
                text << "\nPredicted position: ";
                if (const auto prediction = tracker->predictPosition(*tracked))
                    text << std::setprecision(5) << prediction->latitude.get() << "°, " << prediction->longitude.get() << "°";
                else
                    text << "unavailable";
            }
            else
                text << "\nNo valid position observation";
        }
        else if (const auto& lastReport = state.lastReport) {
            text << "\nMessage " << lastReport->messageId << "  received at t="
                 << std::setprecision(2) << lastReport->receptionTime.dbl() << " s"
                 << "  (age " << (simTime() - lastReport->receptionTime).dbl() << " s)";
            appendMotion(text, lastReport->motion);
            if (lastReport->speedAtLeast102Knots)
                text << "\nReported speed is at least 102.2 kn";
        }
        else
            text << "\nNo position report received yet";
        vessel->getDisplayString().setTagArg("tt", 0, text.str().c_str());
    }
}

} // namespace inet::visualizer

#endif // ifdef INET_WITH_AIS
