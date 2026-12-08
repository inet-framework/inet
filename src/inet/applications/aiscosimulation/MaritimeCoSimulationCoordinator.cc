// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/applications/aiscosimulation/MaritimeCoSimulationCoordinator.h"

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstring>
#include <iomanip>
#include <limits>
#include <locale>
#include <regex>
#include <set>
#include <sstream>
#include <time.h>

#include <arpa/inet.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include "inet/common/ModuleAccess.h"
#include "inet/common/geometry/common/GeographicCoordinateSystem.h"
#include "inet/common/packet/Packet.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet {

Define_Module(MaritimeCoSimulationCoordinator);

static std::vector<std::string> splitFields(const std::string& line)
{
    std::vector<std::string> fields;
    size_t start = 0;
    for (;;) {
        size_t end = line.find('\t', start);
        fields.push_back(line.substr(start, end - start));
        if (end == std::string::npos)
            break;
        start = end + 1;
    }
    return fields;
}

static int64_t parseInteger(const std::string& text)
{
    static const std::regex syntax("0|-?[1-9][0-9]*");
    if (!std::regex_match(text, syntax))
        throw cRuntimeError("Invalid protocol integer");
    try {
        return std::stoll(text);
    }
    catch (const std::exception&) {
        throw cRuntimeError("Protocol integer out of range");
    }
}

static double parseNumber(const std::string& text)
{
    static const std::regex syntax("[+-]?[0-9]+(\\.[0-9]+)?([eE][+-]?[0-9]+)?");
    if (!std::regex_match(text, syntax))
        throw cRuntimeError("Invalid protocol number");
    std::istringstream stream(text);
    stream.imbue(std::locale::classic());
    double value;
    stream >> value;
    if (!stream || !stream.eof() || !std::isfinite(value))
        throw cRuntimeError("Protocol number out of range");
    if (value == 0) {
        auto exponent = text.find_first_of("eE");
        auto mantissa = text.substr(0, exponent);
        if (mantissa.find_first_of("123456789") != std::string::npos)
            throw cRuntimeError("Protocol number underflows");
    }
    return value;
}

MaritimeCoSimulationCoordinator::~MaritimeCoSimulationCoordinator()
{
    cancelAndDelete(barrier);
    if (socketFd >= 0)
        ::close(socketFd);
}

int64_t MaritimeCoSimulationCoordinator::deadline() const
{
    timespec now;
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
        throw cRuntimeError("Cannot read monotonic clock");
    int64_t current = int64_t(now.tv_sec) * 1000000000 + now.tv_nsec;
    if (timeout > (std::numeric_limits<int64_t>::max() - current) / 1e9)
        throw cRuntimeError("Deadline exceeds monotonic clock range");
    return current + int64_t(timeout * 1e9);
}

static void awaitSocket(int fd, short events, int64_t end)
{
    for (;;) {
        timespec now;
        if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
            throw cRuntimeError("Cannot read monotonic clock");
        int64_t remaining = end - int64_t(now.tv_sec) * 1000000000 - now.tv_nsec;
        if (remaining <= 0)
            throw cRuntimeError("Maritime controller deadline exceeded");
        int wait = int(std::min<int64_t>((remaining - 1) / 1000000 + 1, INT_MAX));
        pollfd descriptor = {fd, events, 0};
        int result = poll(&descriptor, 1, wait);
        if (result > 0) {
            if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
                throw cRuntimeError("Cannot read monotonic clock");
            if (end - int64_t(now.tv_sec) * 1000000000 - now.tv_nsec <= 0)
                throw cRuntimeError("Maritime controller deadline exceeded");
            if (descriptor.revents & events)
                return;
            throw cRuntimeError("Maritime controller socket closed");
        }
        if (result < 0 && errno != EINTR)
            throw cRuntimeError("Controller poll failed: %s", strerror(errno));
    }
}

void MaritimeCoSimulationCoordinator::writeAll(const std::string& data, int64_t end)
{
    size_t offset = 0;
    while (offset < data.size()) {
        awaitSocket(socketFd, POLLOUT, end);
        ssize_t count = ::send(socketFd, data.data() + offset, data.size() - offset, MSG_NOSIGNAL);
        if (count > 0)
            offset += count;
        else if (count == 0 || (errno != EINTR && errno != EAGAIN && errno != EWOULDBLOCK))
            throw cRuntimeError("Controller write failed");
    }
}

std::string MaritimeCoSimulationCoordinator::readLine(int64_t end)
{
    for (;;) {
        auto newline = pending.find('\n');
        if (newline != std::string::npos) {
            if (newline >= 4096)
                throw cRuntimeError("Controller line too long");
            auto result = pending.substr(0, newline);
            pending.erase(0, newline + 1);
            return result;
        }
        if (pending.size() >= 4096)
            throw cRuntimeError("Controller line too long");
        awaitSocket(socketFd, POLLIN, end);
        char buffer[4096];
        ssize_t count = recv(socketFd, buffer, sizeof(buffer), 0);
        if (count > 0)
            pending.append(buffer, count);
        else if (count == 0 || (errno != EINTR && errno != EAGAIN && errno != EWOULDBLOCK))
            throw cRuntimeError("Controller connection closed");
    }
}

std::string MaritimeCoSimulationCoordinator::stateLines() const
{
    std::ostringstream result;
    result.imbue(std::locale::classic());
    result << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (const auto& vessel : vessels) {
        auto state = vessel.mobility->getBoundaryState();
        double heading = std::fmod(state.yawDeg + 90, 360);
        if (heading < 0)
            heading += 360;
        if (heading >= 360)
            heading = 0;
        result << "STATE\t" << vessel.id << '\t' << vessel.mmsi << '\t' << state.position.x << '\t' << state.position.y
               << '\t' << state.velocity.x << '\t' << state.velocity.y << '\t' << heading << '\n';
    }
    return result.str();
}

void MaritimeCoSimulationCoordinator::initialize(int stage)
{
    SimpleModule::initialize(stage);
    if (stage != INITSTAGE_LAST)
        return;
    auto scheduler = getSimulation()->getScheduler();
    if (typeid(*scheduler) != typeid(cSequentialScheduler))
        throw cRuntimeError("Co-simulation requires cSequentialScheduler");
    auto system = findModuleFromPar<Wgs84AnchoredGeographicCoordinateSystem>(par("coordinateSystemModule"), this);
    if (!system)
        throw cRuntimeError("Expected anchored WGS84 coordinate system");
    double latitude = system->par("sceneLatitude").doubleValueInUnit("deg");
    double longitude = system->par("sceneLongitude").doubleValueInUnit("deg");
    if (!std::isfinite(latitude) || !std::isfinite(longitude) || latitude <= -90 || latitude >= 90 ||
        longitude < -180 || longitude > 180 || system->par("sceneAltitude").doubleValueInUnit("m") != 0 ||
        system->par("sceneHeading").doubleValueInUnit("deg") != 90 ||
        system->par("sceneElevation").doubleValueInUnit("deg") != 0 || system->par("sceneBank").doubleValueInUnit("deg") != 0)
        throw cRuntimeError("Unsupported coordinate system geometry");
    step = par("stepTicks").intValue();
    steps = par("steps").intValue();
    int64_t port = par("peerPort").intValue();
    timeout = par("deadline").doubleValueInUnit("s");
    if (step <= 0 || steps <= 0 || steps > INT64_MAX / step || port < 1 || port > 65535 ||
        !std::isfinite(timeout) || timeout <= 0)
        throw cRuntimeError("Invalid controller configuration");
    std::istringstream mappings(par("mobilityModules").stdstringValue());
    std::set<std::string> ids;
    std::set<ExternalSegmentMobility *> modules;
    std::string mapping;
    static const std::regex idSyntax("[A-Za-z0-9_-]{1,32}");
    while (mappings >> mapping) {
        auto equal = mapping.find('=');
        auto id = mapping.substr(0, equal);
        if (equal == std::string::npos || !std::regex_match(id, idSyntax) || !ids.insert(id).second)
            throw cRuntimeError("Invalid controller mobility mapping");
        auto mobility = dynamic_cast<ExternalSegmentMobility *>(getModuleByPath(mapping.substr(equal + 1).c_str()));
        if (!mobility || !modules.insert(mobility).second)
            throw cRuntimeError("Invalid or duplicate controller mobility module");
        if (mobility->par("initialDurationTicks").intValue() != step)
            throw cRuntimeError("Initial segment duration does not match step");
        auto state = mobility->getBoundaryState();
        Coord endpoint = state.position + state.velocity * SimTime::fromRaw(step).dbl();
        if (state.position.z != 0 || state.velocity.z != 0 || state.position.length() > 5000 || endpoint.length() > 5000)
            throw cRuntimeError("Initial segment exceeds local geometry");
        auto interval = SimTime(mobility->par("updateInterval")).raw();
        if (interval > 0 && (step * steps - 1) / interval + 1 > INT64_MAX / interval)
            throw cRuntimeError("Periodic mobility update overflows");
        cModule *reporting = nullptr;
        int64_t mmsi = 0;
        if (par("forwardAisReports").boolValue()) {
            auto station = mobility->getParentModule();
            reporting = station->getSubmodule("reporting");
            if (station->getSubmodule("mobility") != mobility || !reporting || !station->hasPar("mmsi"))
                throw cRuntimeError("Controlled mobility is not an AIS vessel");
            mmsi = station->par("mmsi").intValue();
            if (mmsi <= 0 || mmsi > 999999999)
                throw cRuntimeError("Invalid controlled MMSI");
            auto reportingSystem = findModuleFromPar<Wgs84AnchoredGeographicCoordinateSystem>(
                reporting->par("geographicCoordinateSystemModule"), reporting);
            if (reportingSystem != system)
                throw cRuntimeError("Reporting coordinate system differs from coordinator");
            for (const auto& vessel : vessels)
                if (vessel.mmsi == mmsi)
                    throw cRuntimeError("Duplicate controlled MMSI");
        }
        vessels.push_back({id, mobility, mmsi, reporting});
    }
    if (vessels.empty() || vessels.size() > 128)
        throw cRuntimeError("Expected 1 to 128 controlled vessels");
    std::sort(vessels.begin(), vessels.end(), [](const Vessel& a, const Vessel& b) { return a.id < b.id; });
    for (const auto& vessel : vessels)
        if (vessel.reporting)
            vessel.reporting->subscribe("reportReceived", this);
    socketFd = socket(AF_INET, SOCK_STREAM, 0);
    if (socketFd < 0 || fcntl(socketFd, F_SETFL, O_NONBLOCK) < 0)
        throw cRuntimeError("Cannot create controller socket");
    sockaddr_in address = {};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    int64_t end = deadline();
    if (connect(socketFd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) < 0) {
        if (errno != EINPROGRESS)
            throw cRuntimeError("Cannot connect to controller");
        awaitSocket(socketFd, POLLOUT, end);
        int error = 0;
        socklen_t length = sizeof(error);
        if (getsockopt(socketFd, SOL_SOCKET, SO_ERROR, &error, &length) < 0 || error != 0)
            throw cRuntimeError("Cannot connect to controller");
    }
    std::ostringstream hello;
    hello.imbue(std::locale::classic());
    hello << std::setprecision(std::numeric_limits<double>::max_digits10)
          << "HELLO\t1\t" << SimTime::getScaleExp() << '\t' << step << '\t' << steps << '\t'
          << latitude << '\t' << longitude << '\t' << vessels.size() << '\n' << stateLines();
    end = deadline();
    writeAll(hello.str(), end);
    if (readLine(end) != "READY\t1")
        throw cRuntimeError("Invalid controller READY");
    barrier = new cMessage("maritime barrier");
    barrier->setSchedulingPriority(std::numeric_limits<short>::min());
    scheduleAt(SimTime::fromRaw(step), barrier);
}

void MaritimeCoSimulationCoordinator::handleMessage(cMessage *message)
{
    if (message != barrier)
        throw cRuntimeError("Unexpected co-simulation message");
    ++currentStep;
    exchange(currentStep == steps);
    if (currentStep != steps)
        scheduleAt(SimTime::fromRaw((currentStep + 1) * step), barrier);
}

void MaritimeCoSimulationCoordinator::exchange(bool final)
{
    int64_t tick = currentStep * step;
    int64_t end = deadline();
    std::ostringstream request;
    request << (final ? "FINISH" : "STEP") << '\t' << currentStep << '\t' << tick << '\t'
            << vessels.size() << '\t' << reports.size() << '\n' << stateLines();
    for (const auto& report : reports)
        request << report;
    if (request.str().size() > 1048576)
        throw cRuntimeError("Controller request too large");
    reports.clear();
    writeAll(request.str(), end);
    auto header = splitFields(readLine(end));
    if (final) {
        if (header.size() != 3 || header[0] != "FINISHED" ||
            parseInteger(header[1]) != currentStep || parseInteger(header[2]) != tick || !pending.empty())
            throw cRuntimeError("Invalid controller FINISHED");
        std::cout << "MARITIME_COSIM_COMPLETE k=" << currentStep << " tick=" << tick << std::endl;
        endSimulation();
    }
    if (header.size() != 4 || header[0] != "MOTION" || parseInteger(header[1]) != currentStep ||
        parseInteger(header[2]) != tick || parseInteger(header[3]) != int64_t(vessels.size()))
        throw cRuntimeError("Invalid controller MOTION");
    std::vector<ExternalSegmentMobility::Segment> prepared;
    for (const auto& vessel : vessels) {
        auto fields = splitFields(readLine(end));
        if (fields.size() != 5 || fields[0] != "MOVE" || fields[1] != vessel.id)
            throw cRuntimeError("Invalid controller MOVE");
        double vx = parseNumber(fields[2]);
        double vy = parseNumber(fields[3]);
        double heading = parseNumber(fields[4]);
        if (heading < 0 || heading >= 360)
            throw cRuntimeError("Invalid controller heading");
        auto segment = vessel.mobility->prepareSegment(Coord(vx, vy, 0), heading - 90, SimTime::fromRaw(step));
        auto endpoint = segment.state.position + segment.state.velocity * SimTime::fromRaw(step).dbl();
        if (endpoint.z != 0 || endpoint.length() > 5000)
            throw cRuntimeError("Controller move exceeds local geometry");
        prepared.push_back(segment);
    }
    for (size_t i = 0; i < vessels.size(); ++i)
        vessels[i].mobility->installSegment(prepared[i]);
    for (const auto& vessel : vessels)
        vessel.mobility->publishSegment();
}

void MaritimeCoSimulationCoordinator::receiveSignal(cComponent *source, simsignal_t, cObject *value, cObject *)
{
    Enter_Method_Silent();
    auto packet = check_and_cast<Packet *>(value);
    auto band = packet->findTag<SignalBandInd>();
    if (!band || !std::isfinite(band->getCenterFrequency().get()) ||
        !std::isfinite(band->getBandwidth().get()) || band->getCenterFrequency().get() <= 0 ||
        band->getBandwidth().get() <= 0)
        return;
    auto timing = packet->getTag<SignalTimeInd>();
    int64_t start = timing->getStartTime().raw();
    int64_t end = timing->getEndTime().raw();
    if (start < 0 || end <= start || end > simTime().raw())
        throw cRuntimeError("Invalid AIS report timing");
    const auto data = packet->peekDataAsBits();
    const auto& bits = data->getBits();
    if (bits.empty() || bits.size() > 2048 || reports.size() >= 4096)
        throw cRuntimeError("AIS report exceeds controller limits");
    auto vessel = std::find_if(vessels.begin(), vessels.end(),
        [source](const Vessel& entry) { return entry.reporting == source; });
    if (vessel == vessels.end())
        throw cRuntimeError("Unselected AIS reporting source");
    std::ostringstream line;
    line.imbue(std::locale::classic());
    line << std::setprecision(std::numeric_limits<double>::max_digits10)
         << "REPORT\t" << vessel->id << '\t' << simTime().raw() << '\t' << start << '\t' << end
         << '\t' << band->getCenterFrequency().get() << '\t';
    for (bool bit : bits)
        line << (bit ? '1' : '0');
    line << '\n';
    reports.push_back(line.str());
}

} // namespace inet
