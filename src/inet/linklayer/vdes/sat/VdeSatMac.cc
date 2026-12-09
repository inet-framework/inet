// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatMac.h"

#include <algorithm>
#include <charconv>
#include <cstring>

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesModeReq_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::sat {

using units::values::Hz;
using units::values::W;

Define_Module(VdeSatMac);

namespace {

using Function = VdeSatSlotFunction;
constexpr auto downlinkMode = 32;
constexpr auto sbbSlots = 90;
constexpr auto slotsPerFragment = 15;
const simsignal_t transmissionEnded = cComponent::registerSignal("transmissionEnded");

const VdeSatSlotMap& defaultMap()
{
    static const auto map = *VdeSatSlotMap::expand(VdeSatChannelPair::defaultPair(0));
    return map;
}

template<typename T>
VdeSatMac::BoardKey keyOf(const T& message)
{
    return {message.getSatelliteId(), message.getPrimaryNetworkId(), message.getRoamingNetworkId(), message.getVersion()};
}

uint32_t attribute(const cXMLElement& element, const char *name, uint32_t minimum, uint32_t maximum)
{
    const auto text = element.getAttribute(name);
    uint32_t value = 0;
    if (text == nullptr)
        throw cRuntimeError("Satellite bulletin is missing %s", name);
    const auto end = text + std::strlen(text);
    const auto result = std::from_chars(text, end, value);
    if (result.ec != std::errc{} || result.ptr != end || value < minimum || value > maximum)
        throw cRuntimeError("Invalid satellite bulletin %s", name);
    return value;
}

} // namespace

VdeSatMac::~VdeSatMac()
{
    cancelAndDelete(bulletinTimer);
    cancelAndDelete(boardTimer);
    cancelAndDelete(serviceTimer);
}

simtime_t VdeSatMac::downlinkLead()
{
    return SimTime(2, SIMTIME_MS);
}

simtime_t VdeSatMac::maximumArrivalDelay()
{
    return SimTime(3000000. / 299792458.);
}

bool VdeSatMac::isInitializeStage(int stage) const
{
    return stage == INITSTAGE_LINK_LAYER;
}

bool VdeSatMac::isModuleStartStage(int stage) const
{
    return stage == ModuleStartOperation::STAGE_LINK_LAYER;
}

bool VdeSatMac::isModuleStopStage(int stage) const
{
    return stage == ModuleStopOperation::STAGE_LINK_LAYER;
}

void VdeSatMac::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        satellite = par("satellite");
        enableBulletin = par("enableBulletin");
        enableSharing = par("enableSharing");
        preferSharedUplink = par("preferSharedUplink");
        preferSharedDownlink = par("preferSharedDownlink");
        epochSeconds = par("utcEpochSeconds").intValue();
        clock = VdesSlotClock(epochSeconds);
        const auto id = par("stationId").intValue();
        if (id <= 0 || static_cast<uint64_t>(id) > UINT32_MAX)
            throw cRuntimeError("VDE-SAT stationId must fit the nonzero 32-bit wire identifier");
        stationId = static_cast<uint32_t>(id);
        const auto coordinatorPath = par("transmissionCoordinatorModule").stdstringValue();
        if (!coordinatorPath.empty())
            coordinator = check_and_cast<VdesTransmissionCoordinator *>(getModuleByPath(coordinatorPath.c_str()));
        bulletinTimer = new cMessage("VDE-SAT bulletin transmit");
        boardTimer = new cMessage("VDE-SAT bulletin activation or expiry");
        serviceTimer = new cMessage("VDE-SAT resource access");
        bulletinTimer->setSchedulingPriority(30);
        boardTimer->setSchedulingPriority(30);
        serviceTimer->setSchedulingPriority(40);
        defaults = makeShared<VdeSatMacControl>();
        auto port = getModuleByPath(par("radioPortModule"));
        if (port == nullptr)
            throw cRuntimeError("VDE-SAT requires a radio port");
        receiver = check_and_cast<physicallayer::IRadio *>(port->getSubmodule("receiver"));
        if (enableSharing)
            sharedReceiver = check_and_cast<physicallayer::IRadio *>(port->getSubmodule("sharedReceiver"));
        detectionWatts = std::pow(10, (port->par("sensitivity").doubleValueInUnit("dBm") - 30) / 10);
        port->getSubmodule("transmitter")->subscribe(transmissionEnded, this);
    }
    if (stage == INITSTAGE_LINK_LAYER && satellite) {
        auto medium = check_and_cast<cComponent *>(const_cast<physicallayer::IRadioMedium *>(receiver->getMedium()));
        medium->subscribe(physicallayer::IRadioMedium::signalArrivalStartedSignal, this);
    }
    OperationalBase::initialize(stage);
}

void VdeSatMac::handleStartOperation(LifecycleOperation *)
{
    start();
}

void VdeSatMac::handleStopOperation(LifecycleOperation *)
{
    stop();
}

void VdeSatMac::handleCrashOperation(LifecycleOperation *)
{
    stop();
}

void VdeSatMac::start()
{
    rxBusyUntil = txBusyUntil = simTime();
    rfCompleted = true;
    if (satellite)
        setSatelliteReceivers(true);
    if (satellite && enableBulletin) {
        configureSatellite();
        configureAccessControl();
        scheduleBulletin(clock.slotAt(simTime() + downlinkLead()));
    }
}

void VdeSatMac::stop()
{
    cancelEvent(bulletinTimer);
    cancelEvent(boardTimer);
    cancelEvent(serviceTimer);
    resetService();
    configuredControls.clear();
    partial.reset();
    advertised.reset();
    boards.clear();
    settings.clear();
    advertisements.clear();
}

simtime_t VdeSatMac::utcTime(int64_t secondsSince2000) const
{
    const auto seconds = VdeSatBulletin::EPOCH + secondsSince2000 - epochSeconds;
    const auto limit = SimTime::getMaxTime().inUnit(SIMTIME_S);
    return SimTime(std::clamp(seconds, -limit, limit), SIMTIME_S);
}

void VdeSatMac::configureSatellite()
{
    const auto field = [this](const char *name, int64_t maximum) {
        const auto value = par(name).intValue();
        if (value < 0 || value > maximum)
            throw cRuntimeError("VDE-SAT parameter %s is outside its wire field", name);
        return value;
    };
    for (const auto element : par("bulletins").xmlValue()->getChildrenByTagName("board")) {
        auto start = makeShared<VdeSatSbbStart>();
        start->setSatelliteId(field("satelliteId", 255));
        start->setPrimaryNetworkId(field("primaryNetworkId", 255));
        start->setRoamingNetworkId(field("roamingNetworkId", 255));
        start->setVersion(attribute(*element, "version", 0, UINT16_MAX));
        start->setStartSeconds(attribute(*element, "start", 0, UINT32_MAX));
        start->setLifetimeMinutes(attribute(*element, "lifetime", 1, 45 * 24 * 60));
        start->setMaximumUplinkKilobytes(field("maximumUplinkKilobytes", UINT16_MAX));
        start->setBackupFrequency(2226);
        start->setTotalBytes(VdeSatBulletin::WIRE_BYTES);
        auto value = VdeSatBulletin::makeDefault(start);
        for (const auto plan : element->getChildrenByTagName("pair")) {
            auto& pair = value.pairs[attribute(*plan, "index", 0, value.pairs.size() - 1)];
            const auto sizes = plan->getAttribute("sizes");
            const auto functions = plan->getAttribute("functions");
            if (!sizes || !functions || std::strlen(sizes) != pair.lengths.size() || std::strlen(functions) != pair.functions.size())
                throw cRuntimeError("A VDE-SAT pair needs twelve size and function nibbles");
            for (size_t i = 0; i < pair.lengths.size(); i++) {
                unsigned length = 0;
                unsigned function = 0;
                if (std::from_chars(sizes + i, sizes + i + 1, length, 16).ec != std::errc{} ||
                    std::from_chars(functions + i, functions + i + 1, function, 16).ec != std::errc{} ||
                    function >= static_cast<unsigned>(Function::GUARD))
                    throw cRuntimeError("Invalid VDE-SAT pair size or function");
                pair.lengths[i] = length;
                pair.functions[i] = static_cast<Function>(function);
            }
        }
        if (value.pairs[0].lengths.front() * slotsPerFragment != sbbSlots || value.pairs[0].functions.front() != Function::BBSC)
            throw cRuntimeError("VDE-SAT pair A requires a 90-slot bulletin resource");
        const auto fragments = value.encode();
        const auto begin = utcTime(start->getStartSeconds());
        const auto end = utcTime(int64_t(start->getStartSeconds()) + 60 * start->getLifetimeMinutes());
        const auto advertiseAt = utcTime(attribute(*element, "advertiseAt", 0, UINT32_MAX));
        advertisements.push_back({{value, *VdeSatSlotMap::expand(value.pairs[0]), begin, end,
            VdeSatSlotMap::expand(value.pairs[2])}, fragments, advertiseAt});
    }
    std::stable_sort(advertisements.begin(), advertisements.end(), [](const AdvertisedBoard& left, const AdvertisedBoard& right) {
        return left.advertiseAt < right.advertiseAt;
    });
}

void VdeSatMac::scheduleBulletin(int64_t first)
{
    auto opportunity = defaultMap().next(Function::BBSC, first);
    while (opportunity && clock.atSlot(opportunity->first) - downlinkLead() < simTime())
        opportunity = defaultMap().next(Function::BBSC, opportunity->first + opportunity->length);
    if (opportunity) {
        broadcastSlot = opportunity->first;
        fragmentIndex = 0;
        advertised.reset();
        scheduleAt(clock.atSlot(broadcastSlot) - downlinkLead(), bulletinTimer);
    }
}

void VdeSatMac::transmitBulletin()
{
    if (fragmentIndex == 0) {
        for (size_t i = 0; i < advertisements.size(); i++)
            if (advertisements[i].advertiseAt <= simTime() && advertisements[i].board.expiry > simTime())
                advertised = i;
    }
    if (advertised && transmitFrame(advertisements[*advertised].fragments[fragmentIndex], downlinkMode, "VDE-SAT bulletin")) {
        fragmentIndex++;
        if (fragmentIndex < VdeSatBulletin::FRAGMENTS) {
            scheduleAt(clock.atSlot(broadcastSlot + fragmentIndex * slotsPerFragment) - downlinkLead(), bulletinTimer);
            return;
        }
        advertisements[*advertised].transmitted = true;
        scheduleBoardCheck();
        serviceChanged();
    }
    scheduleBulletin(broadcastSlot + sbbSlots);
}

void VdeSatMac::setSatelliteReceivers(bool listening)
{
    const auto mode = listening ? physicallayer::IRadio::RADIO_MODE_RECEIVER : physicallayer::IRadio::RADIO_MODE_SLEEP;
    receiver->setRadioMode(mode);
    if (sharedReceiver)
        sharedReceiver->setRadioMode(mode);
}

bool VdeSatMac::transmitFrame(const Ptr<const VdeSatMessage>& message, uint8_t linkId, const char *name, bool shared)
{
    if (satellite && (simTime() < rxBusyUntil || simTime() < txBusyUntil))
        return false;
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    if (shared && !satellite && coordinator && !coordinator->canUseSharedSatelliteUplink(simTime(),
            clock.atSlot(clock.slotAt(simTime()) + mode.slots)))
        return false;
    if (!satellite && coordinator && !coordinator->admit(physicallayer::IVdesOwnTransmissionState::Service::SAT,
            simTime(), simTime() + mode.getDuration()))
        return false;
    auto packet = new Packet(name, encodeVdeSatFrame(linkId, message));
    packet->addTag<PacketProtocolTag>()->setProtocol(&vdeSatProtocol);
    packet->addTag<physicallayer::VdesModeReq>()->setLinkId(linkId);
    const auto band = packet->addTag<SignalBandReq>();
    band->setCenterFrequency(Hz(shared ? (satellite ? 161837500 : 157262500) : (satellite ? 161912500 : 157312500)));
    band->setBandwidth(mode.bandwidth);
    packet->addTag<SignalPowerReq>()->setPower(W(par("transmitPower").doubleValueInUnit("W")));
    txBusyUntil = simTime() + mode.getDuration();
    rfCompleted = false;
    EV_INFO << "VDE-SAT RF message " << unsigned(message->getMessageType()) << " on pair " << (shared ? 'C' : 'A')
            << " Link ID " << unsigned(linkId) << " until " << txBusyUntil << endl;
    if (satellite)
        setSatelliteReceivers(false);
    send(packet, "radioOut");
    return true;
}

void VdeSatMac::handleMessageWhenUp(cMessage *message)
{
    if (message == bulletinTimer)
        transmitBulletin();
    else if (message == boardTimer)
        updateBoard();
    else if (message == serviceTimer)
        runService();
    else if (message->arrivedOn("appIn"))
        handleApplication(check_and_cast<ter::VdeServiceRequest *>(message));
    else if (message->arrivedOn("scriptedIn"))
        send(message, "radioOut");
    else
        receivePacket(check_and_cast<Packet *>(message));
}

void VdeSatMac::receivePacket(Packet *packet)
{
    const std::unique_ptr<Packet> owned(packet);
    const auto output = gate("rawOut");
    if (output->isConnected() && output->getPathEndGate()->getOwnerModule()->isSimple())
        send(packet->dup(), output);
    const auto band = packet->findTag<SignalBandInd>();
    const auto shared = packet->arrivedOn("sharedRadioIn");
    const auto map = mapForBand(shared);
    if (!map || !band || band->getCenterFrequency() != Hz(shared ? (satellite ? 157262500 : 161837500) :
            (satellite ? 157312500 : 161912500)) || band->getBandwidth() != Hz(shared && !satellite ? 100000 : 50000))
        return;
    const auto time = packet->getTag<SignalTimeInd>()->getStartTime();
    const auto lead = satellite ? SIMTIME_ZERO : downlinkLead();
    const auto span = satellite ? 5 : slotsPerFragment;
    const auto slot = clock.slotAt(time + lead);
    const auto lower = clock.atSlot(slot) - lead;
    if (time < lower || time > lower + maximumArrivalDelay())
        return;
    auto opportunity = map->at(slot);
    if (shared && opportunity.logicalChannel >= 0)
        opportunity.logicalChannel += 24;
    if (opportunity.function == Function::DC) {
        handleDataBurst(*packet, opportunity, slot);
        return;
    }
    const auto message = decodeVdeSatFrame(satellite ? 20 : downlinkMode, *packet);
    if (!message)
        return;
    if ((slot - opportunity.first) % span != 0 || slot + span > opportunity.first + opportunity.length)
        return;
    if (satellite) {
        if ((opportunity.function == Function::RAC || opportunity.function == Function::DSCH) &&
            handleDataControl(message, opportunity, slot))
            return;
        if (opportunity.function == Function::RAC)
            processServiceMessage(message, opportunity);
        return;
    }
    if (opportunity.function == Function::BBSC)
        processBulletin(message, opportunity, slot);
    if (opportunity.function == Function::ASC) {
        if (const auto control = dynamicPtrCast<const VdeSatMacControl>(message)) {
            const auto key = keyOf(*control);
            if (boards.count(key)) {
                settings.insert_or_assign(key, control);
                serviceChanged();
            }
        }
        else if (!handleDataControl(message, opportunity, slot))
            processServiceMessage(message, opportunity);
    }
}

void VdeSatMac::processBulletin(const Ptr<const VdeSatMessage>& message, const VdeSatOpportunity& opportunity, int64_t slot)
{
    const auto relative = slot - opportunity.first;
    if (relative % slotsPerFragment != 0 || relative / slotsPerFragment >= VdeSatBulletin::FRAGMENTS)
        return;
    const auto index = relative / slotsPerFragment;
    if (message->getMessageType() != index + 1)
        return;
    if (index == 0)
        partial = PartialBoard{opportunity.first, 0, {}};
    if (!partial || partial->window != opportunity.first || partial->nextIndex != index)
        return;
    partial->fragments[index] = message;
    partial->nextIndex++;
    if (partial->nextIndex == VdeSatBulletin::FRAGMENTS) {
        if (const auto value = VdeSatBulletin::decode(partial->fragments)) {
            const auto& start = *value->start;
            const auto expiry = utcTime(int64_t(start.getStartSeconds()) + 60 * start.getLifetimeMinutes());
            if (expiry > simTime()) {
                const auto& pair = value->pairs[0];
                if (pair.downlinkChannel == 2226 && pair.uplinkChannel == 1226 &&
                    pair.downlinkBandwidth == 1 && pair.uplinkBandwidth == 1 &&
                    pair.functions.front() == Function::BBSC && pair.lengths.front() * slotsPerFragment == sbbSlots)
                    boards.insert_or_assign(keyOf(start), Board{*value, *VdeSatSlotMap::expand(pair), utcTime(start.getStartSeconds()), expiry,
                        VdeSatSlotMap::expand(value->pairs[2])});
            }
        }
        partial.reset();
        updateBoard();
    }
    else
        scheduleBoardCheck();
}

void VdeSatMac::updateBoard()
{
    if (partial && clock.atSlot(partial->window + sbbSlots) - downlinkLead() + maximumArrivalDelay() <= simTime())
        partial.reset();
    for (auto it = boards.begin(); it != boards.end();) {
        if (it->second.expiry <= simTime()) {
            settings.erase(it->first);
            it = boards.erase(it);
        }
        else
            ++it;
    }
    scheduleBoardCheck();
    serviceChanged();
}

void VdeSatMac::scheduleBoardCheck()
{
    auto next = SimTime::getMaxTime();
    if (partial)
        next = clock.atSlot(partial->window + sbbSlots) - downlinkLead() + maximumArrivalDelay();
    for (const auto& entry : boards) {
        const auto& board = entry.second;
        next = std::min(next, board.expiry);
        if (board.start > simTime())
            next = std::min(next, board.start);
    }
    for (const auto& entry : advertisements) {
        if (entry.transmitted && entry.board.expiry > simTime()) {
            next = std::min(next, entry.board.expiry);
            if (entry.board.start > simTime())
                next = std::min(next, entry.board.start);
        }
    }
    if (next == SimTime::getMaxTime())
        cancelEvent(boardTimer);
    else
        rescheduleAt(std::max(next, simTime()), boardTimer);
}

const VdeSatMac::Board *VdeSatMac::getActiveBoard() const
{
    if (satellite) {
        const Board *selected = nullptr;
        for (const auto& entry : advertisements) {
            const auto& board = entry.board;
            if (entry.transmitted && board.start <= simTime() && board.expiry > simTime() &&
                (!selected || std::make_tuple(board.start, keyOf(*board.value.start)) >
                              std::make_tuple(selected->start, keyOf(*selected->value.start))))
                selected = &board;
        }
        return selected;
    }
    const Board *selected = nullptr;
    for (const auto& entry : boards) {
        const auto& board = entry.second;
        if (board.start <= simTime() && board.expiry > simTime() &&
            (!selected || std::make_tuple(board.start, entry.first) >
                          std::make_tuple(selected->start, keyOf(*selected->value.start))))
            selected = &board;
    }
    return selected;
}

const VdeSatSlotMap& VdeSatMac::getSlotMap() const
{
    const auto board = getActiveBoard();
    return board ? board->slotMap : defaultMap();
}

const VdeSatSlotMap *VdeSatMac::mapForBand(bool shared) const
{
    if (!shared)
        return &getSlotMap();
    const auto board = getActiveBoard();
    if (!enableSharing || !board || !board->sharedMap)
        return nullptr;
    const auto& pair = board->value.pairs[2];
    return pair.downlinkChannel == 2284 && pair.uplinkChannel == 1225 && pair.downlinkBandwidth == 2 &&
        pair.uplinkBandwidth == 1 ? &*board->sharedMap : nullptr;
}

std::optional<VdeSatOpportunity> VdeSatMac::dataResource(int64_t subframe, int logicalChannel) const
{
    if (logicalChannel < 0 || logicalChannel >= 48)
        return std::nullopt;
    const auto shared = isSharedChannel(logicalChannel);
    const auto map = mapForBand(shared);
    auto resource = map ? map->dataChannel(subframe, baseChannel(logicalChannel)) : std::nullopt;
    if (resource && shared)
        resource->logicalChannel += 24;
    return resource;
}

const VdeSatMacControl& VdeSatMac::getAccessSettings() const
{
    if (const auto board = getActiveBoard()) {
        const auto entry = settings.find(keyOf(*board->value.start));
        if (entry != settings.end())
            return *entry->second;
    }
    return *defaults;
}

void VdeSatMac::configureAccessControl()
{
    for (const auto element : par("accessControls").xmlValue()->getChildrenByTagName("control")) {
        const auto version = attribute(*element, "version", 0, UINT16_MAX);
        const auto board = std::find_if(advertisements.begin(), advertisements.end(), [&](const auto& entry) {
            return entry.board.value.start->getVersion() == version;
        });
        if (board == advertisements.end())
            throw cRuntimeError("VDE-SAT MAC control references an unconfigured bulletin version");
        const auto start = board->board.value.start;
        auto value = makeShared<VdeSatMacControl>();
        value->setSatelliteId(start->getSatelliteId());
        value->setPrimaryNetworkId(start->getPrimaryNetworkId());
        value->setRoamingNetworkId(start->getRoamingNetworkId());
        value->setVersion(version);
        value->setAccessClass(attribute(*element, "accessClass", 0, 255));
        if (value->getAccessClass() > 2 && value->getAccessClass() != 255)
            throw cRuntimeError("Unsupported VDE-SAT access class");
        value->setSelectionInterval(attribute(*element, "selectionInterval", 0, 255));
        value->setRacLimit(attribute(*element, "racLimit", 0, 255));
        value->setFragmentRetries(attribute(*element, "fragmentRetries", 0, 15));
        configuredControls.push_back({value, utcTime(attribute(*element, "due", 0, UINT32_MAX))});
    }
    std::stable_sort(configuredControls.begin(), configuredControls.end(), [](const auto& left, const auto& right) {
        return left.due < right.due;
    });
}

bool VdeSatMac::protectsBulletin(simtime_t start, simtime_t end) const
{
    if (satellite || !isUp() || start >= end)
        return false;
    const auto& map = getSlotMap();
    const auto window = map.next(Function::BBSC, clock.slotAt(start + downlinkLead() - maximumArrivalDelay()));
    return window && clock.atSlot(window->first) - downlinkLead() < end &&
        clock.atSlot(window->first + window->length) - downlinkLead() + maximumArrivalDelay() > start;
}

void VdeSatMac::receiveSignal(cComponent *, simsignal_t signal, cObject *value, cObject *)
{
    Enter_Method_Silent();
    if (signal == transmissionEnded && isUp() && simTime() >= txBusyUntil) {
        rfCompleted = true;
        if (satellite)
            setSatelliteReceivers(true);
        if (completion)
            serviceChanged();
    }
    else if (signal == physicallayer::IRadioMedium::signalArrivalStartedSignal && isUp()) {
        const auto reception = check_and_cast<const physicallayer::IReception *>(value);
        const auto radio = reception->getReceiverRadio();
        if (radio == receiver || radio == sharedReceiver) {
            const auto analog = dynamic_cast<const physicallayer::ScalarReceptionAnalogModel *>(reception->getAnalogModel());
            if (analog && analog->getCenterFrequency() == Hz(radio == receiver ? 157312500 : 157262500) &&
                analog->getPower() >= W(detectionWatts))
                rxBusyUntil = std::max(rxBusyUntil, reception->getEndTime());
        }
    }
}

} // namespace inet::vdes::sat
