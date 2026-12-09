// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/applications/ais/AisReporting.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"
#include "inet/linklayer/vdes/ter/VdeTerMessageSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/linklayer/vdes/ter/VdeTerSlotMap.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

using units::values::Hz;
using units::values::W;

Define_Module(VdeTerMac);

namespace {

constexpr int startCapacity = 38;
constexpr int continuationCapacity = 39;
constexpr int fragmentCount = 4;

bool validBand(uint8_t linkId, Hz frequency, Hz bandwidth)
{
    const auto bulletin = linkId == 11;
    const auto lower = bulletin ? getVdeTerBbscFrequency(VdeTerLeg::LOWER) : getVdeTerDataFrequency(VdeTerLeg::LOWER);
    const auto upper = bulletin ? getVdeTerBbscFrequency(VdeTerLeg::UPPER) : getVdeTerDataFrequency(VdeTerLeg::UPPER);
    return (frequency == lower || frequency == upper) && bandwidth == physicallayer::getVdesPhyMode(linkId).bandwidth;
}

int64_t nextBbscSlot(int64_t slot)
{
    const auto position = VdeTerSlot::fromAbsoluteSlot(slot);
    if (position.frameSlot < 2)
        return VdeTerSlot::toAbsoluteSlot(position.frame, 0, position.frameSlot + 1);
    return VdeTerSlot::toAbsoluteSlot(position.frame + 1, 0, 0);
}

template<typename Fragment>
void writeFragment(Fragment& fragment, const std::vector<uint8_t>& bytes, size_t offset, size_t length, int headerBytes)
{
    fragment.setPayloadArraySize(length);
    for (size_t i = 0; i < length; i++)
        fragment.setPayload(i, bytes[offset + i]);
    fragment.setChunkLength(B(headerBytes + length));
}

template<typename Fragment>
void appendFragment(std::vector<uint8_t>& bytes, const Fragment& fragment)
{
    for (size_t i = 0; i < fragment.getPayloadArraySize(); i++)
        bytes.push_back(fragment.getPayload(i));
}

} // namespace

VdeTerMac::~VdeTerMac()
{
    cancelAndDelete(transmission);
    cancelAndDelete(boardCheck);
    cancelAndDelete(shortAccess);
    cancelAndDelete(dataSession);
}

void VdeTerMac::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        const auto configuredRole = par("role").stdstringValue();
        role = configuredRole == "shore" ? Role::SHORE : configuredRole == "ship" ? Role::SHIP : Role::FIXTURE;
        epochSeconds = par("utcEpochSeconds").intValue();
        clock = VdesSlotClock(epochSeconds);
        arrivalMargin = par("maximumArrivalMargin");
        protectBbsc = par("protectBbsc");
        reuseFreeDataForRac = par("reuseFreeDataForRac");
        shoreDuplex = par("duplex");
        shoreSharingSimplex = par("sharingSimplex");
        monitorForSatelliteSharing = par("monitorForSatelliteSharing");
        adaptiveMode = par("adaptiveMode");
        const auto delay = par("allocationDelay").intValue();
        const auto lanes = par("uplinkLanes").intValue();
        if (delay < 1 || delay > UINT8_MAX || lanes < 0 || lanes >= VdeTerSlot::TDMA_CHANNELS)
            throw cRuntimeError("Invalid VDE-TER allocation delay or uplink lane count");
        allocationDelay = delay;
        uplinkLanes = lanes;
        if (arrivalMargin < SIMTIME_ZERO)
            throw cRuntimeError("VDE-TER maximumArrivalMargin cannot be negative");
        if (role != Role::FIXTURE) {
            coordinator = check_and_cast<VdesTransmissionCoordinator *>(getModuleByPath(par("transmissionCoordinatorModule")));
            reporting = check_and_cast<ais::AisReporting *>(getModuleByPath(par("reportingModule")));
            const auto id = par("stationId").intValue();
            if (id <= 0 || static_cast<uint64_t>(id) > UINT32_MAX)
                throw cRuntimeError("VDE-TER stationId must fit the nonzero 32-bit wire identifier");
            stationId = static_cast<uint32_t>(id);
            auto port = getModuleByPath(par("radioPortModule"));
            if (port == nullptr)
                throw cRuntimeError("VDE-TER requires a radio port");
            port->getSubmodule("transmitter")->subscribe("transmissionEnded", this);
            for (size_t i = 0; i < dataReceivers.size(); i++)
                dataReceivers[i] = check_and_cast<physicallayer::IRadio *>(port->getSubmodule("receiver", 2 + i));
            detectionPower = W(std::pow(10, (port->par("sensitivity").doubleValueInUnit("dBm") - 30) / 10));
        }
        transmission = new cMessage("VDE-TER bulletin transmission");
        transmission->setSchedulingPriority(30);
        boardCheck = new cMessage("VDE-TER bulletin update");
        boardCheck->setSchedulingPriority(30);
        shortAccess = new cMessage("VDE-TER short access");
        shortAccess->setSchedulingPriority(30);
        dataSession = new cMessage("VDE-TER data session");
        dataSession->setSchedulingPriority(30);
    }
    else if (stage == INITSTAGE_LINK_LAYER && dataReceivers[0] != nullptr) {
        auto medium = check_and_cast<cComponent *>(const_cast<physicallayer::IRadioMedium *>(dataReceivers[0]->getMedium()));
        medium->subscribe(physicallayer::IRadioMedium::signalArrivalStartedSignal, this);
    }
    OperationalBase::initialize(stage);
}

bool VdeTerMac::isInitializeStage(int stage) const
{
    return stage == INITSTAGE_LINK_LAYER;
}

bool VdeTerMac::isModuleStartStage(int stage) const
{
    return stage == ModuleStartOperation::STAGE_LINK_LAYER;
}

bool VdeTerMac::isModuleStopStage(int stage) const
{
    return stage == ModuleStopOperation::STAGE_LINK_LAYER;
}

void VdeTerMac::handleStartOperation(LifecycleOperation *)
{
    start();
}

void VdeTerMac::handleStopOperation(LifecycleOperation *)
{
    stop();
}

void VdeTerMac::handleCrashOperation(LifecycleOperation *)
{
    stop();
}

void VdeTerMac::start()
{
    nextSearchSlot = nextSlot();
    nextDownlinkSlot = nextSearchSlot;
    nextShoreShortSlot = nextSearchSlot;
    if (role == Role::SHIP) {
        updateDataAccess();
        return;
    }
    if (role != Role::SHORE)
        return;
    configureShore();
    const auto slot = clock.slotAt(simTime());
    broadcastFrame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    auto opportunity = VdeTerSlot::toAbsoluteSlot(broadcastFrame, 0, broadcastFrameSlot);
    if (clock.atSlot(opportunity) < simTime())
        opportunity = VdeTerSlot::toAbsoluteSlot(++broadcastFrame, 0, broadcastFrameSlot);
    if (broadcastFrameOffset >= 0) {
        const auto offset = (broadcastFrame % broadcastIntervalFrames + broadcastIntervalFrames) % broadcastIntervalFrames;
        broadcastFrame += (broadcastFrameOffset - offset + broadcastIntervalFrames) % broadcastIntervalFrames;
        opportunity = VdeTerSlot::toAbsoluteSlot(broadcastFrame, 0, broadcastFrameSlot);
    }
    fragmentIndex = 0;
    if (clock.atSlot(opportunity) < localBoard->expiry)
        scheduleAt(clock.atSlot(opportunity), transmission);
}

void VdeTerMac::stop()
{
    cancelEvent(transmission);
    cancelEvent(boardCheck);
    partialBoards.clear();
    boards.clear();
    active.reset();
    overlap.reset();
    sharingAssignments.clear();
    dataAccessInitialized = false;
    localBoard.reset();
    advertisedFragments.clear();
    closeService(false);
    ackReplies.clear();
    resourceReplies.clear();
    broadcastRequests.clear();
    assignments.clear();
    uplink.reset();
    macOverride.reset();
    for (auto& slots : observedDataSlots)
        slots.clear();
    cancelEvent(shortAccess);
    receiveSessions.clear();
    cancelEvent(dataSession);
}

void VdeTerMac::handleMessageWhenUp(cMessage *message)
{
    if (message == transmission) {
        transmitBulletin();
        return;
    }
    if (message == boardCheck) {
        checkBoards();
        return;
    }
    if (message == shortAccess) {
        processShortAccess();
        return;
    }
    if (message == dataSession) {
        processDataSession();
        return;
    }
    if (message->arrivedOn("appIn")) {
        applicationRequest(check_and_cast<VdeServiceRequest *>(message));
        return;
    }
    auto packet = check_and_cast<Packet *>(message);
    if (packet->arrivedOn("scriptedIn"))
        transmitScripted(packet);
    else
        receiveFrame(packet);
}

void VdeTerMac::transmitScripted(Packet *packet)
{
    const std::unique_ptr<Packet> owned(packet);
    if (role != Role::FIXTURE)
        throw cRuntimeError("VDE-TER scripted transmission requires the PHY fixture role");
    const auto message = packet->peekAtFront<VdeTerMessage>();
    const auto type = message->getMessageType();
    const auto id = type >= 20 && type <= 22 ? 11 : 17;
    const auto& mode = physicallayer::getVdesPhyMode(id);
    const auto band = packet->getTag<SignalBandReq>();
    if (!validBand(id, band->getCenterFrequency(), band->getBandwidth()))
        throw cRuntimeError("Invalid VDE-TER band for Link ID %d", id);

    auto wire = new Packet(packet->getName(), encodeVdeTerFrame(mode.linkId, message));
    wire->copyTags(*packet);
    wire->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
    send(wire, "radioOut");
}

void VdeTerMac::receiveFrame(Packet *packet)
{
    const std::unique_ptr<Packet> owned(packet);
    const auto messages = decodeVdeTerFrames(*packet);
    if (messages.empty())
        return;
    const auto band = packet->findTag<SignalBandInd>();
    const auto mode = packet->peekAtFront<BytesChunk>(B(1))->getByte(0);
    if (!band || !validBand(mode, band->getCenterFrequency(), band->getBandwidth()))
        return;
    const auto& first = messages.front();
    if (mode == 11 && role == Role::SHIP) {
        const auto leg = band->getCenterFrequency() == getVdeTerBbscFrequency(VdeTerLeg::LOWER) ?
            VdeTerLeg::LOWER : VdeTerLeg::UPPER;
        const auto timing = packet->getTag<SignalTimeInd>();
        processBulletin(*first, leg, clock.slotAt(timing->getStartTime()));
    }
    const auto incomingUpper = band->getCenterFrequency() == getVdeTerDataFrequency(VdeTerLeg::UPPER);
    if (monitorForSatelliteSharing && role == Role::SHIP && (mode == 17 || mode == 19)) {
        const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(messages.back());
        if (grant)
            observeSharedAllocation(*grant, clock.slotAt(packet->getTag<SignalTimeInd>()->getStartTime()), incomingUpper,
                dynamicPtrCast<const VdeTerResourceRequest>(first) != nullptr);
    }
    const auto map = usesDuplexAccess() ? (incomingUpper ? VdeTerMap::DEFAULT_UPPER : VdeTerMap::DEFAULT_LOWER) : dataMap();
    if ((mode == 17 || (mode == 19 && adaptiveMode)) && role != Role::FIXTURE &&
        (usesDuplexAccess() ? (role == Role::SHIP || !incomingUpper) : band->getCenterFrequency() == dataFrequency())) {
        const auto timing = packet->getTag<SignalTimeInd>();
        const auto slot = clock.slotAt(timing->getStartTime());
        const auto opportunity = getVdeTerOpportunity(map, slot);
        if (opportunity.function == VdeTerSlotFunction::DSCH) {
            const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(first);
            const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(messages.back());
            if (grant && role == Role::SHIP)
                processAllocation(*grant, slot, map);
            processSessionResponse(ack.get(), grant.get(), slot, map, mode);
        }
        else if (opportunity.function == VdeTerSlotFunction::DC && dynamicPtrCast<const VdeTerDataFragment>(first)) {
            const auto snir = packet->findTag<SnirInd>();
            processFragment(*staticPtrCast<const VdeTerDataFragment>(first), slot, map, mode,
                snir ? snir->getAverageSnir() : NaN);
        }
        else if (role == Role::SHIP && messages.size() == 2) {
            const auto announcement = dynamicPtrCast<const VdeTerResourceRequest>(first);
            const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(messages.back());
            if (announcement && grant) {
                if (usesAutonomousAccess() && isRacOpportunity(slot, map))
                    processAutonomousBroadcast(*announcement, *grant, slot);
                else if (!usesAutonomousAccess() && map == ascMap() && opportunity.function == VdeTerSlotFunction::ASC)
                    processDownlinkGrant(announcement.get(), *grant, slot);
            }
        }
        else if (messages.size() == 1)
            processServiceFrame(first, *packet, map);
    }
    if (gate("decodedOut")->isConnected()) {
        for (const auto& message : messages) {
            auto indication = new Packet(packet->getName(), message);
            indication->copyTags(*packet);
            send(indication, "decodedOut");
        }
    }
}

simtime_t VdeTerMac::toSimulationTime(int64_t utcSeconds) const
{
    const auto seconds = utcSeconds - epochSeconds;
    const auto limit = SimTime::getMaxTime().inUnit(SIMTIME_S);
    if (seconds > limit)
        return SimTime::getMaxTime();
    return SimTime(std::max(seconds, -limit), SIMTIME_S);
}

void VdeTerMac::configureShore()
{
    const auto field = [this](const char *name, int64_t minimum, int64_t maximum) {
        const auto value = par(name).intValue();
        if (value < minimum || value > maximum)
            throw cRuntimeError("Invalid VDE-TER parameter %s", name);
        return value;
    };
    const auto id = field("stationId", 1, UINT32_MAX);
    const auto controller = field("controllerId", 0, UINT8_MAX);
    const auto version = field("bulletinVersion", 0, UINT16_MAX);
    broadcastIntervalFrames = field("bulletinIntervalFrames", 2, INT_MAX);
    broadcastFrameOffset = field("bulletinFrameOffset", -1, broadcastIntervalFrames - 1);
    broadcastFrameSlot = field("bulletinFirstPosition", 0, 2);
    broadcastLeg = par("bulletinLeg").stdstringValue() == "lower" ? VdeTerLeg::LOWER : VdeTerLeg::UPPER;
    firstAllocationLane = field("firstAllocationLane", 1, uplinkLanes);
    firstAscPosition = field("firstAscPosition", 3, 14);
    lastAscPosition = field("lastAscPosition", firstAscPosition, 14);
    bool hasAsc = false;
    for (int position = firstAscPosition; position <= lastAscPosition; position++)
        hasAsc |= isShoreAsc(VdeTerSlot::toAbsoluteSlot(0, 0, position));
    if (!hasAsc)
        throw cRuntimeError("VDE-TER shore ASC limits exclude all announced opportunities");
    auto startSeconds = field("bulletinStartSeconds", -1, UINT32_MAX);
    if (startSeconds == -1)
        startSeconds = epochSeconds + simTime().inUnit(SIMTIME_S) - VdeTerBulletin::EPOCH;
    if (startSeconds < 0 || startSeconds > UINT32_MAX)
        throw cRuntimeError("VDE-TER bulletin start time must be representable as a UTC second since 2000");
    VdeTerBulletin bulletin;
    bulletin.startSeconds = startSeconds;
    bulletin.lifetimeMinutes = field("bulletinLifetimeMinutes", 1, UINT16_MAX);
    bulletin.racInterval = field("bulletinRacInterval", 0, 511);
    bulletin.shortDataLimit = field("bulletinShortDataLimit", 0, 127);
    bulletin.mobileTransmit = par("bulletinMobileTransmit");
    bulletin.duplex = shoreDuplex;
    bulletin.sharingSimplex = shoreSharingSimplex;
    bulletin.upperMobileTransmit = par("bulletinUpperMobileTransmit");
    bulletin.upperRacInterval = field("bulletinUpperRacInterval", 0, 511);
    bulletin.upperShortDataLimit = field("bulletinUpperShortDataLimit", 0, 127);
    bulletin.west = field("bulletinWest", -108000, 108000);
    bulletin.east = field("bulletinEast", -108000, 108000);
    bulletin.south = field("bulletinSouth", -54000, 54000);
    bulletin.north = field("bulletinNorth", -54000, 54000);
    bulletin.priority = field("bulletinPriority", 0, 3);
    const auto expiry = toSimulationTime(VdeTerBulletin::EPOCH + startSeconds + 60 * bulletin.lifetimeMinutes);
    localBoard = Board{{id, controller, version}, bulletin, VdeTerSlot::fromAbsoluteSlot(bulletin.getStartSlot()).frame, expiry, simTime()};

    const auto bytes = bulletin.encode();
    advertisedFragments.clear();
    auto first = makeShared<VdeTerTbbStart>();
    first->setSourceId(id);
    first->setControllerId(controller);
    first->setVersion(version);
    first->setFragmentCount(fragmentCount);
    writeFragment(*first, bytes, 0, startCapacity, VdeTerMessageSerializer::TBB_START_HEADER_BYTES);
    advertisedFragments.push_back(first);
    for (int i = 1; i < fragmentCount; i++) {
        auto fragment = makeShared<VdeTerTbbContinuation>();
        fragment->setMessageType(i == fragmentCount - 1 ? 22 : 21);
        fragment->setSourceId(id);
        fragment->setControllerId(controller);
        fragment->setVersion(version);
        fragment->setFragmentNumber(i);
        const size_t offset = startCapacity + (i - 1) * continuationCapacity;
        writeFragment(*fragment, bytes, offset, std::min<size_t>(continuationCapacity, bytes.size() - offset),
            VdeTerMessageSerializer::TBB_CONTINUATION_HEADER_BYTES);
        advertisedFragments.push_back(fragment);
    }
}

void VdeTerMac::transmitBulletin()
{
    const auto slot = clock.slotAt(simTime());
    sendFrame(advertisedFragments.at(fragmentIndex), 11, getVdeTerBbscFrequency(broadcastLeg), "VDE-TER bulletin");
    auto next = nextBbscSlot(slot);
    if (++fragmentIndex == fragmentCount) {
        fragmentIndex = 0;
        broadcastFrame += broadcastIntervalFrames;
        next = VdeTerSlot::toAbsoluteSlot(broadcastFrame, 0, broadcastFrameSlot);
    }
    if (clock.atSlot(next) < localBoard->expiry)
        scheduleAt(clock.atSlot(next), transmission);
}

bool VdeTerMac::sendFrame(const Ptr<const VdeTerMessage>& message, uint8_t linkId, Hz frequency, const char *name)
{
    return sendFrames({message}, linkId, frequency, name);
}

bool VdeTerMac::sendFrames(const std::vector<Ptr<const VdeTerMessage>>& messages, uint8_t linkId, Hz frequency, const char *name)
{
    const auto& mode = physicallayer::getVdesPhyMode(linkId);
    const auto wire = encodeVdeTerFrames(linkId, messages);
    if (!coordinator->admit(VdesTransmissionCoordinator::Service::TER, simTime(), simTime() + mode.getDuration()))
        return false;
    auto packet = new Packet(name, wire);
    packet->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
    const auto band = packet->addTag<SignalBandReq>();
    band->setCenterFrequency(frequency);
    band->setBandwidth(mode.bandwidth);
    packet->addTag<SignalPowerReq>()->setPower(W(par("transmitPower").doubleValueInUnit("W")));
    send(packet, "radioOut");
    return true;
}

bool VdeTerMac::protectsBbsc(simtime_t start, simtime_t end) const
{
    if (!isUp() || role != Role::SHIP || !protectBbsc || start >= end)
        return false;
    const auto duration = physicallayer::getVdesPhyMode(11).getDuration() + arrivalMargin;
    for (auto slot = clock.slotAt(start - duration); clock.atSlot(slot) < end; slot++) {
        const auto position = VdeTerSlot::fromAbsoluteSlot(slot);
        if (position.tdmaChannel == 0 && position.frameSlot < 3 && clock.atSlot(slot) + duration > start)
            return true;
    }
    return false;
}

void VdeTerMac::processBulletin(const VdeTerMessage& message, VdeTerLeg leg, int64_t slot)
{
    const auto position = VdeTerSlot::fromAbsoluteSlot(slot);
    if (position.tdmaChannel != 0 || position.frameSlot > 2)
        return;
    if (const auto first = dynamic_cast<const VdeTerTbbStart *>(&message)) {
        if (first->getFragmentCount() != fragmentCount || first->getPayloadArraySize() != startCapacity)
            return;
        std::vector<uint8_t> bytes;
        appendFragment(bytes, *first);
        MemoryInputStream fields(bytes);
        const auto start = fields.readUint32Be();
        const auto lifetime = fields.readUint16Be();
        const auto expires = toSimulationTime(VdeTerBulletin::EPOCH + start + 60 * lifetime);
        if (lifetime != 0 && expires > simTime()) {
            const BoardKey key{message.getSourceId(), first->getControllerId(), first->getVersion()};
            partialBoards[key] = {leg, nextBbscSlot(slot), 1, expires, std::move(bytes)};
        }
    }
    else if (const auto follow = dynamic_cast<const VdeTerTbbContinuation *>(&message)) {
        const BoardKey key{message.getSourceId(), follow->getControllerId(), follow->getVersion()};
        const auto entry = partialBoards.find(key);
        if (entry == partialBoards.end())
            return;
        auto& current = entry->second;
        if (current.leg != leg || current.nextSlot != slot || current.nextFragment != follow->getFragmentNumber() ||
            current.expiry <= simTime())
            return;
        const auto final = current.nextFragment == fragmentCount - 1;
        auto wireBytes = current.bytes[7] == 2 ? VdeTerBulletin::DUPLEX_WIRE_BYTES : VdeTerBulletin::WIRE_BYTES;
        if (final && current.bytes[7] == 1 && current.bytes.size() + follow->getPayloadArraySize() == VdeTerBulletin::SHARING_WIRE_BYTES)
            wireBytes = VdeTerBulletin::SHARING_WIRE_BYTES;
        const auto size = final ? wireBytes - startCapacity - (fragmentCount - 2) * continuationCapacity :
            continuationCapacity;
        if (message.getMessageType() != (final ? 22 : 21) || follow->getPayloadArraySize() != static_cast<size_t>(size))
            return;
        appendFragment(current.bytes, *follow);
        if (final) {
            if (const auto value = VdeTerBulletin::decode(current.bytes)) {
                const auto startFrame = (VdeTerBulletin::EPOCH + value->startSeconds) * 75 / (2 * VdeTerSlot::FRAME_SLOTS);
                const auto eligible = 1 + std::max(position.frame, startFrame);
                const auto existing = boards.find(key);
                if (existing == boards.end() || existing->second.expiry <= simTime())
                    boards[key] = {key, *value, eligible, current.expiry, simTime()};
            }
            partialBoards.erase(entry);
        }
        else {
            current.nextFragment++;
            current.nextSlot = nextBbscSlot(slot);
        }
    }
    scheduleBoardCheck();
    updateMacOverride();
    scheduleShortAccess();
    scheduleDataSession();
}

bool VdeTerMac::isApplicable(const Board& board) const
{
    const auto motion = reporting->getMotion();
    return board.value.contains(motion.longitude, motion.latitude);
}

bool VdeTerMac::isShoreAsc(int64_t slot) const
{
    const auto opportunity = getVdeTerOpportunity(ascMap(), slot);
    return opportunity.function == VdeTerSlotFunction::ASC &&
        (role != Role::SHORE || (firstAscPosition <= opportunity.slot.frameSlot && opportunity.slot.frameSlot <= lastAscPosition));
}

void VdeTerMac::updateOverlap(int64_t frame)
{
    const auto motion = reporting->getMotion();
    const auto contains = [&](const VdeTerBulletin& value) { return value.contains(motion.longitude, motion.latitude); };
    if (overlap && std::none_of(overlap->coverage.begin(), overlap->coverage.end(), [&](const auto& pair) {
            return contains(pair.first) && contains(pair.second);
        }))
        overlap.reset();
    const auto identity = [](const Board& board) { return std::make_pair(std::get<0>(board.identity), std::get<1>(board.identity)); };
    const auto selected = getActiveBoard();
    if (!selected || (overlap && overlap->shore != identity(*selected)))
        return;
    std::vector<std::pair<VdeTerBulletin, VdeTerBulletin>> covering;
    for (const auto& entry : boards) {
        const auto& board = entry.second;
        if (board.eligibleFrame <= frame && board.expiry > simTime() && identity(board) != identity(*selected) && contains(board.value))
            covering.emplace_back(selected->value, board.value);
    }
    if (!covering.empty())
        overlap = OverlappingShore{identity(*selected), std::move(covering)};
}

const VdeTerMac::Board *VdeTerMac::getSelectedBoard() const
{
    if (!isUp())
        return nullptr;
    if (localBoard)
        return localBoard->expiry > simTime() ? &*localBoard : nullptr;
    if (!active)
        return nullptr;
    const auto found = boards.find(*active);
    return found != boards.end() && found->second.expiry > simTime() ?
        &found->second : nullptr;
}

const VdeTerMac::Board *VdeTerMac::getActiveBoard() const
{
    const auto board = getSelectedBoard();
    return board != nullptr && (role == Role::SHORE || isApplicable(*board)) ? board : nullptr;
}

bool VdeTerMac::permitsMobileTransmission() const
{
    const auto board = getActiveBoard();
    return role == Role::SHIP && board != nullptr && board->value.mobileTransmit;
}

void VdeTerMac::checkBoards()
{
    const auto now = simTime();
    for (auto it = partialBoards.begin(); it != partialBoards.end();) {
        const auto& value = it->second;
        const auto boundary = clock.atSlot(value.nextSlot + 1) + arrivalMargin;
        it = std::min(value.expiry, boundary) <= now ? partialBoards.erase(it) : std::next(it);
    }
    for (auto it = boards.begin(); it != boards.end();)
        it = it->second.expiry <= now ? boards.erase(it) : std::next(it);

    const auto frame = VdeTerSlot::fromAbsoluteSlot(clock.slotAt(now)).frame;
    sharingAssignments.erase(std::remove_if(sharingAssignments.begin(), sharingAssignments.end(), [&](const auto& entry) {
        return entry.second.expiry <= frame || !boards.count(entry.first);
    }), sharingAssignments.end());
    if (now == clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame, 0, 0))) {
        if (role == Role::SHIP)
            updateOverlap(frame);
        const Board *choice = nullptr;
        for (const auto& entry : boards) {
            const auto& board = entry.second;
            if (board.eligibleFrame > frame || !isApplicable(board))
                continue;
            if (overlap && overlap->shore != std::make_pair(std::get<0>(board.identity), std::get<1>(board.identity)))
                continue;
            if (choice == nullptr || board.value.priority < choice->value.priority ||
                (board.value.priority == choice->value.priority &&
                    std::tie(board.value.startSeconds, board.received) >
                    std::tie(choice->value.startSeconds, choice->received)))
                choice = &board;
        }
        active = choice == nullptr ? std::nullopt : std::optional<BoardKey>(choice->identity);
        if (role == Role::SHIP)
            updateOverlap(frame);
    }
    scheduleBoardCheck();
    updateMacOverride();
    updateDataAccess();
    scheduleShortAccess();
}

void VdeTerMac::scheduleBoardCheck()
{
    auto next = SimTime::getMaxTime();
    for (const auto& entry : partialBoards) {
        const auto& value = entry.second;
        next = std::min({next, value.expiry, clock.atSlot(value.nextSlot + 1) + arrivalMargin});
    }
    if (!boards.empty() || overlap) {
        const auto frame = VdeTerSlot::fromAbsoluteSlot(clock.slotAt(simTime())).frame;
        next = std::min(next, clock.atSlot(VdeTerSlot::toAbsoluteSlot(frame + 1, 0, 0)));
        for (const auto& entry : boards)
            next = std::min(next, entry.second.expiry);
    }
    if (next == SimTime::getMaxTime())
        cancelEvent(boardCheck);
    else
        rescheduleAt(std::max(simTime(), next), boardCheck);
}

} // namespace inet::vdes::ter
