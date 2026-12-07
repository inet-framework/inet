// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/ais/measurement/AisMeasurementObserver.h"

#include <filesystem>
#include <iomanip>
#include <locale>

#include "inet/applications/ais/AisReporting.h"
#include "inet/applications/ais/AisVesselTracker.h"
#include "inet/linklayer/ais/AisMac.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarTransmissionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet::ais {

using namespace physicallayer;

Define_Module(AisMeasurementObserver);

namespace {

// Quote every string and escape embedded CSV quotes.
std::string csv(const std::string& value)
{
    std::string result = "\"";
    for (char character : value) {
        if (character == '"')
            result += '"';
        result += character;
    }
    return result + '"';
}

int64_t frequencyInHz(const ITransmission *transmission)
{
    const auto analog = check_and_cast<const ScalarTransmissionAnalogModel *>(transmission->getAnalogModel());
    return std::llround(analog->getCenterFrequency().get());
}

template<typename T>
void writePosition(std::ostream& output, const T& report)
{
    output << report.getLatitude() << ',' << report.getLongitude() << ','
           << report.getSpeedOverGround() << ',' << report.getCourseOverGround();
}

} // namespace

AisMeasurementObserver::~AisMeasurementObserver()
{
    unsubscribeAll();
    cancelAndDelete(sampleTimer);
}

void AisMeasurementObserver::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage != INITSTAGE_LAST)
        return;

    const auto outputFile = par("outputFile").stdstringValue();
    const auto directory = std::filesystem::path(outputFile).parent_path();
    if (!directory.empty())
        std::filesystem::create_directories(directory);
    output.exceptions(std::ios::failbit | std::ios::badbit);
    output.open(outputFile);
    output.imbue(std::locale::classic());
    output << std::setprecision(std::numeric_limits<double>::max_digits10);
    sampleInterval = par("trackerSampleInterval");
    if (sampleInterval < SIMTIME_ZERO)
        throw cRuntimeError("trackerSampleInterval must be nonnegative");
    output << "RUN,1," << csv(getEnvir()->getConfigEx()->getVariable(CFGVAR_RUNID)) << ','
           << SimTime::getScaleExp() << ',' << simTime().raw() << ','
           << csv(par("sources").stdstringValue()) << ',' << csv(par("receivers").stdstringValue())
           << ',' << par("recordArrivals").boolValue() << ',' << sampleInterval.raw() << ','
           << csv(par("trackingSources").stdstringValue()) << '\n';

    const cPatternMatcher sourcePattern(par("sources").stringValue(), false, true, true);
    const cMatchExpression receiverPattern(par("receivers").stringValue(), false, true, true);
    const cPatternMatcher trackingPattern(par("trackingSources").stringValue(), false, true, true);
    std::set<cModule *> media;
    for (cModule::SubmoduleIterator iter(getParentModule()); !iter.end(); ++iter) {
        auto station = *iter;
        auto mac = dynamic_cast<AisMac *>(station->getSubmodule("mac"));
        auto reporting = dynamic_cast<AisReporting *>(station->getSubmodule("reporting"));
        if (!mac || !reporting)
            continue;
        const bool source = sourcePattern.matches(station->getFullName());
        const cMatchableString stationName(station->getFullName());
        const bool receiver = receiverPattern.matches(&stationName);
        if (!source && !receiver)
            continue;
        output << "STATION," << station->getId() << ',' << csv(station->getFullPath()) << ','
               << station->par("mmsi").intValue() << ',' << csv(mac->par("profile").stdstringValue())
               << ',' << source << ',' << receiver << '\n';
        auto port = station->getSubmodule("radio");
        if (source) {
            mac->subscribe("reportTransmitted", this);
            auto transmitter = port->getSubmodule("transmitter");
            transmitter->subscribe("transmissionStarted", this);
            transmitterIds.insert(check_and_cast<IRadio *>(transmitter)->getId());
            if (sampleInterval > SIMTIME_ZERO && trackingPattern.matches(station->getFullName()))
                trackingSources.emplace_back(station->getId(), station->par("mmsi").intValue());
        }
        if (receiver) {
            reporting->subscribe("reportReceived", this);
            if (sampleInterval > SIMTIME_ZERO) {
                if (auto tracker = dynamic_cast<const AisVesselTracker *>(station->getSubmodule("tracker")))
                    trackers.emplace_back(station->getId(), tracker);
            }
            for (int channel = 0; channel < 2; ++channel)
                port->getSubmodule("receiver", channel)->subscribe("receptionEnded", this);
            if (par("recordArrivals").boolValue()) {
                // Both receive chains share the same antenna mobility and medium.
                const auto radio = check_and_cast<const IRadio *>(port->getSubmodule("receiver", 0));
                arrivalRadios.push_back(radio);
                media.insert(check_and_cast<cModule *>(const_cast<IRadioMedium *>(radio->getMedium())));
            }
        }
    }
    for (auto medium : media)
        medium->subscribe(IRadioMedium::signalAddedSignal, this);
    if (sampleInterval > SIMTIME_ZERO) {
        if (trackers.empty() || trackingSources.empty())
            throw cRuntimeError("Tracker sampling requires at least one selected tracker and source");
        sampleTimer = new cMessage("sample AIS trackers");
        sampleTimer->setSchedulingPriority(std::numeric_limits<short>::max());
        scheduleAt(simTime(), sampleTimer);
    }
}

void AisMeasurementObserver::finish()
{
    output.flush();
    const auto limit = getEnvir()->getConfig()->getConfigValue("sim-time-limit");
    if (!limit || simTime() >= SimTime::parse(limit))
        output << "COMPLETE," << simTime().raw() << '\n';
    output.close();
}

void AisMeasurementObserver::handleMessage(cMessage *message)
{
    for (const auto& [receiver, tracker] : trackers) {
        for (const auto& [source, mmsi] : trackingSources) {
            if (receiver == source)
                continue;
            const auto vessel = tracker->getVessel(mmsi);
            const auto status = vessel ? tracker->getFreshness(*vessel) : AisVesselTracker::Freshness::UNAVAILABLE;
            output << "TRACK," << receiver << ',' << source << ',' << simTime().raw() << ',' << static_cast<int>(status) << ',';
            if (vessel && vessel->lastPosition) {
                output << (simTime() - vessel->lastPosition->received).raw();
                if (status != AisVesselTracker::Freshness::EXPIRED) {
                    const auto position = vessel->lastPosition->getPosition();
                    output << ',' << position.latitude.get() << ',' << position.longitude.get() << ',';
                }
                else
                    output << ",,,";
                if (const auto prediction = tracker->predictPosition(*vessel))
                    output << prediction->latitude.get() << ',' << prediction->longitude.get();
                else
                    output << ',';
            }
            else
                output << ",,,,";
            output << '\n';
        }
    }
    scheduleAt(simTime() + sampleInterval, message);
}

void AisMeasurementObserver::receiveSignal(cComponent *source, simsignal_t signal, cObject *value, cObject *details)
{
    Enter_Method_Silent();
    const std::string_view name = getSignalName(signal);
    auto module = check_and_cast<cModule *>(source);
    if (name == "reportTransmitted" || name == "reportReceived") {
        const auto packet = check_and_cast<const Packet *>(value);
        const auto report = packet->peekAtFront<AisMessage>();
        const auto frequency = std::llround(packet->getTag<SignalBandInd>()->getCenterFrequency().get());
        const auto station = module->getParentModule()->getId();
        if (name == "reportTransmitted")
            output << "ADMISSION," << station << ',' << report->getMmsi() << ','
                   << report->getMessageId() << ',' << frequency << ',' << simTime().raw() << '\n';
        else {
            const auto time = packet->getTag<SignalTimeInd>();
            output << "DELIVERY," << station << ',' << report->getMmsi() << ','
                   << report->getMessageId() << ',' << frequency << ','
                   << time->getStartTime().raw() << ',' << time->getEndTime().raw() << ',' << simTime().raw() << ',';
            const int messageId = report->getMessageId();
            if (messageId >= 1 && messageId <= 3)
                writePosition(output, *check_and_cast<const AisClassAPositionReport *>(report.get()));
            else if (messageId == 18)
                writePosition(output, *check_and_cast<const AisClassBPositionReport *>(report.get()));
            else
                output << ",,,";
            output << '\n';
        }
    }
    else if (name == "transmissionStarted") {
        const auto transmission = check_and_cast<const ITransmission *>(value);
        output << "TX," << transmission->getId() << ',' << module->getParentModule()->getParentModule()->getId()
               << ',' << transmission->getTransmitterRadioId() << ',' << frequencyInHz(transmission) << ','
               << transmission->getStartTime().raw() << ',' << transmission->getEndTime().raw() << '\n';
    }
    else if (name == "receptionEnded") {
        const auto reception = check_and_cast<const IReception *>(value);
        const auto packet = check_and_cast<const Packet *>(details);
        const auto analog = check_and_cast<const ScalarReceptionAnalogModel *>(reception->getAnalogModel());
        output << "RX," << reception->getTransmission()->getId() << ',' << module->getParentModule()->getParentModule()->getId()
               << ',' << check_and_cast<const IRadio *>(module)->getId() << ','
               << reception->getStartTime().raw() << ',' << reception->getEndTime().raw() << ','
               << !packet->hasBitError() << ',' << analog->getPower().get() << '\n';
    }
    else if (signal == IRadioMedium::signalAddedSignal) {
        const auto transmission = check_and_cast<const ITransmission *>(value);
        if (!transmitterIds.count(transmission->getTransmitterRadioId()))
            return;
        const auto medium = transmission->getMedium();
        for (auto radio : arrivalRadios) {
            if (radio->getMedium() != medium)
                continue;
            const auto receiver = check_and_cast<const cModule *>(radio)->getParentModule()->getParentModule()->getId();
            output << "ARRIVAL," << transmission->getId() << ',' << receiver << ',' << frequencyInHz(transmission) << ',';
            const auto arrival = medium->getArrival(radio, transmission);
            if (arrival)
                output << arrival->getStartTime().raw() << ',' << arrival->getEndTime().raw();
            else
                output << ',';
            output << '\n';
        }
    }
}

} // namespace inet::ais
