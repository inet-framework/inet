// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmMac.h"

#include <algorithm>

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/common/socket/SocketTag_m.h"
#include "inet/linklayer/ais/AisMessageSerializer.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/linklayer/vdes/asm/AsmMessageSerializer.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::asm_ {

using namespace physicallayer;
using namespace units::values;

Define_Module(AsmMac);

namespace {

const std::array<Hz, 2> frequencies{Hz(161950000), Hz(162000000)};
const simsignal_t transmissionEndedSignal = cComponent::registerSignal("transmissionEnded");

} // namespace

AsmMac::~AsmMac()
{
    cancelAndDelete(scheduler);
}

void AsmMac::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        clock = VdesSlotClock(par("utcEpochSeconds").intValue());
        const auto id = par("sourceId").intValue();
        if (id <= 0 || static_cast<uint64_t>(id) > UINT32_MAX)
            throw cRuntimeError("ASM sourceId must fit the nonzero 32-bit wire identifier");
        sourceId = id;
        channelEnabled = {par("asm1Enabled").boolValue(), par("asm2Enabled").boolValue()};
        if (!channelEnabled[0] && !channelEnabled[1])
            throw cRuntimeError("At least one ASM channel must be enabled");
        auto port = getModuleByPath(par("radioPortModule"));
        if (port == nullptr)
            throw cRuntimeError("Missing ASM radio port");
        const auto coordinatorPath = par("transmissionCoordinatorModule").stdstringValue();
        if (!coordinatorPath.empty())
            coordinator = check_and_cast<VdesTransmissionCoordinator *>(getModuleByPath(coordinatorPath.c_str()));
        auto tx = port->getSubmodule("transmitter");
        transmitter = check_and_cast<IRadio *>(tx);
        tx->subscribe(transmissionEndedSignal, this);
        for (int channel = 0; channel < 2; channel++)
            receivers[channel] = check_and_cast<IRadio *>(port->getSubmodule("receiver", channel));
        detectionPower = W(std::pow(10, (port->par("sensitivity").doubleValueInUnit("dBm") - 30) / 10));
        scheduler = new cMessage("ASM access");
        scheduler->setSchedulingPriority(20);
    }
    else if (stage == INITSTAGE_LINK_LAYER)
        check_and_cast<cComponent *>(const_cast<IRadioMedium *>(transmitter->getMedium()))->subscribe(IRadioMedium::signalArrivalStartedSignal, this);
    OperationalBase::initialize(stage);
}

bool AsmMac::isInitializeStage(int stage) const
{
    return stage == INITSTAGE_LINK_LAYER;
}

bool AsmMac::isModuleStartStage(int stage) const
{
    return stage == ModuleStartOperation::STAGE_LINK_LAYER;
}

bool AsmMac::isModuleStopStage(int stage) const
{
    return stage == ModuleStopOperation::STAGE_LINK_LAYER;
}

void AsmMac::handleStartOperation(LifecycleOperation *)
{
    start();
}

void AsmMac::handleStopOperation(LifecycleOperation *)
{
    stop(true);
}

void AsmMac::handleCrashOperation(LifecycleOperation *)
{
    stop(false);
}

void AsmMac::start()
{
    // M.2092-2 A3-4.5.7.6. Listen for a full minute before autonomous access.
    readyTime = simTime() + SimTime(60);
    resetAttempt();
    for (auto& slots : observedSlots)
        slots.clear();
    for (auto& peers : observedPeers)
        peers.clear();
}

void AsmMac::stop(bool notify)
{
    cancelEvent(scheduler);
    interruptSocket(socketId, notify);
    socketId = -1;
    if (occupiedChannel != -1) {
        applyQuietTime(occupiedChannel, occupiedUntil);
        occupiedChannel = -1;
    }
    resetAttempt();
}

void AsmMac::handleMessageWhenUp(cMessage *message)
{
    if (message == scheduler)
        handleAccessTimer();
    else if (message->arrivedOn("appIn"))
        handleRequest(check_and_cast<AsmServiceRequest *>(message));
    else
        receiveFrame(check_and_cast<Packet *>(message));
}

void AsmMac::indicate(int socket, AsmServiceOperation operation, AsmServiceResult result, uint64_t requestId)
{
    if (!gate("appOut")->isConnected())
        return;
    auto indication = new AsmServiceIndication("ASM service outcome");
    indication->addTag<SocketInd>()->setSocketId(socket);
    indication->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
    indication->setOperation(operation);
    indication->setResult(result);
    indication->setRequestId(requestId);
    send(indication, "appOut");
}

void AsmMac::interruptSocket(int socket, bool notify)
{
    if (transmitting) {
        if (notify)
            indicate(socket, ASM_BROADCAST, ASM_INTERRUPTED, transmitting->id);
        transmitting.reset();
    }
    if (notify)
        for (const auto& submission : queue)
            indicate(socket, ASM_BROADCAST, ASM_INTERRUPTED, submission.id);
    queue.clear();
}

void AsmMac::handleRequest(AsmServiceRequest *message)
{
    const std::unique_ptr<AsmServiceRequest> owned(message);
    const auto socket = message->getTag<SocketReq>()->getSocketId();
    if (message->getOperation() == ASM_BIND) {
        const auto result = socketId == -1 ? ASM_SUCCESS : ASM_ALREADY_BOUND;
        if (result == ASM_SUCCESS)
            socketId = socket;
        indicate(socket, ASM_BIND, result);
        return;
    }
    if (socket != socketId) {
        indicate(socket, message->getOperation(), ASM_NOT_BOUND, message->getRequestId());
        return;
    }
    if (message->getOperation() == ASM_CLOSE) {
        interruptSocket(socket, true);
        resetAttempt();
        socketId = -1;
        cancelEvent(scheduler);
        indicate(socket, ASM_CLOSE, ASM_SUCCESS);
        return;
    }

    const auto requestId = message->getRequestId();
    const auto expiry = message->getExpiry();
    const auto type = message->getMessageId();
    if (expiry < SIMTIME_ZERO || (type != 0 && type != 2) ||
        (type == 0 && message->getEncapsulatedMessageId() != 8)) {
        indicate(socket, ASM_BROADCAST, ASM_INVALID_DATA, requestId);
        return;
    }
    if (expiry != SIMTIME_ZERO && expiry <= simTime()) {
        indicate(socket, ASM_BROADCAST, ASM_EXPIRED, requestId);
        return;
    }

    const auto size = message->getApplicationDataArraySize();
    const auto overhead = type == 2 ? AsmMessageSerializer::APPLICATION_ID_BITS : 56;
    if (size > static_cast<size_t>((AsmMessageSerializer::MAX_APPLICATION_BITS - overhead) / 8)) {
        indicate(socket, ASM_BROADCAST, ASM_FRAME_TOO_LONG, requestId);
        return;
    }
    auto frame = makeShared<AsmBroadcastMessage>();
    frame->setMessageId(type);
    frame->setSourceId(sourceId);
    frame->setSessionId(nextSessionId++ % 64);
    frame->setChunkLength(b(AsmMessageSerializer::HEADER_BITS + overhead + size * 8));
    if (type == 2) {
        frame->setApplicationId(message->getApplicationId());
        frame->setPayloadBitsArraySize(size * 8);
        for (size_t i = 0; i < size * 8; i++)
            frame->setPayloadBits(i, message->getApplicationData(i / 8) & (0x80 >> (i % 8)));
    }
    else {
        // M.2092-2 Table 26 carries the AIS payload without the AIS PHY framing.
        auto inner = makeShared<ais::AisBinaryBroadcast>();
        inner->setMmsi(sourceId);
        inner->setDac(message->getApplicationId() >> 6);
        inner->setFi(message->getApplicationId() & 63);
        inner->setApplicationDataArraySize(size);
        inner->setChunkLength(b(overhead + size * 8));
        for (size_t i = 0; i < size; i++)
            inner->setApplicationData(i, message->getApplicationData(i));
        MemoryOutputStream stream;
        Chunk::serialize(stream, inner);
        std::vector<bool> bits;
        stream.copyData(bits);
        frame->setPayloadBitsArraySize(bits.size());
        for (size_t i = 0; i < bits.size(); i++)
            frame->setPayloadBits(i, bits[i]);
    }
    queue.push_back({socket, requestId, message->getPriority(), expiry, encodeAsmFrame(frame)});
    scheduleNext(simTime());
}

void AsmMac::receiveFrame(Packet *packet)
{
    const std::unique_ptr<Packet> owned(packet);
    const auto frame = decodeAsmFrame(*packet);
    if (!frame || frame->getSourceId() == sourceId)
        return;
    const auto channel = packet->getArrivalGate()->getIndex();
    const auto nowSlot = clock.slotAt(simTime());
    observedPeers[channel][frame->getSourceId()] = nowSlot;
    if (socketId == -1 || !gate("appOut")->isConnected())
        return;

    Ptr<const Chunk> payload = frame;
    const Protocol *protocol = &asmProtocol;
    if (frame->getMessageId() == 0) {
        std::vector<bool> bits(frame->getPayloadBitsArraySize());
        for (size_t i = 0; i < bits.size(); i++)
            bits[i] = frame->getPayloadBits(i);
        const Packet inner("ASM encapsulated payload", makeShared<BitsChunk>(bits));
        payload = dynamicPtrCast<const ais::AisBinaryBroadcast>(ais::decodeAisPayload(inner));
        if (!payload)
            return;
        protocol = &ais::aisProtocol;
    }
    auto indication = new Packet(frame->getMessageId() == 0 ? "ASM Message 0" : "ASM Message 2", payload);
    indication->addTag<SocketInd>()->setSocketId(socketId);
    indication->addTag<PacketProtocolTag>()->setProtocol(protocol);
    const auto band = indication->addTag<SignalBandInd>();
    band->setCenterFrequency(frequencies[channel]);
    band->setBandwidth(getVdesPhyMode(1).bandwidth);
    send(indication, "appOut");
}

void AsmMac::scheduleNext(simtime_t earliest)
{
    if (queue.empty())
        return;
    auto wake = std::max({simTime(), earliest, readyTime, quietUntil, occupiedUntil});
    for (const auto& request : queue)
        if (request.expiry != SIMTIME_ZERO)
            wake = std::min(wake, request.expiry);
    wake = std::max(simTime(), wake);
    if (!scheduler->isScheduled() || scheduler->getArrivalTime() > wake)
        rescheduleAt(wake, scheduler);
}

void AsmMac::resetAttempt()
{
    attemptRequest.reset();
    candidates.clear();
    declined = 0;
    probability = 0;
}

void AsmMac::startInterval(uint64_t requestId, int64_t first, int channel)
{
    resetAttempt();
    attemptRequest = requestId;
    attemptChannel = channelEnabled[channel] ? channel : 1 - channel;
    selectionEnd = first + SELECTION_SLOTS;
    replenish(first);
    if (!candidates.empty())
        probability = 100.0 / candidates.size();
}

void AsmMac::replenish(int64_t first)
{
    std::array<std::vector<int64_t>, 6> tiers;
    for (auto slot = first; slot < selectionEnd; slot++)
        if (!candidates.count(slot))
            tiers[getCandidateTier(slot)].push_back(slot);
    for (size_t tier = 1; tier < tiers.size() && candidates.size() + declined < MIN_CANDIDATES; tier++)
        candidates.insert(tiers[tier].begin(), tiers[tier].end());
    if (candidates.size() + declined < MIN_CANDIDATES)
        candidates.clear();
}

int AsmMac::getCandidateTier(int64_t slot) const
{
    if (!isCandidateFree(attemptChannel, slot))
        return 0;
    const bool otherFree = !channelEnabled[1 - attemptChannel] || isCandidateFree(1 - attemptChannel, slot);
    return coordinator == nullptr ? (otherFree ? 1 : 3) :
        coordinator->getAsmCandidateTier(clock.atSlot(slot), clock.atSlot(slot + 1), otherFree);
}

void AsmMac::handleAccessTimer()
{
    for (auto it = queue.begin(); it != queue.end();) {
        if (it->expiry != SIMTIME_ZERO && it->expiry <= simTime()) {
            indicate(it->socketId, ASM_BROADCAST, ASM_EXPIRED, it->id);
            it = queue.erase(it);
        }
        else
            ++it;
    }
    if (queue.empty()) {
        resetAttempt();
        return;
    }
    if (simTime() < std::max({readyTime, quietUntil, occupiedUntil})) {
        scheduleNext(simTime());
        return;
    }
    auto request = std::max_element(queue.begin(), queue.end(),
        [](const Submission& a, const Submission& b) { return a.priority < b.priority; });
    auto slot = clock.slotAt(simTime());
    if (clock.atSlot(slot) < simTime())
        slot++;
    if (attemptRequest != request->id)
        startInterval(request->id, slot, 1 - lastSentChannel);
    else if (slot >= selectionEnd)
        startInterval(request->id, slot, 1 - attemptChannel);

    if (!candidates.empty() && *candidates.begin() == slot && clock.atSlot(slot) == simTime()) {
        ageSlots(attemptChannel, slot);
        if (getCandidateTier(slot) == 0) {
            candidates.erase(slot);
            if (candidates.size() + declined < MIN_CANDIDATES)
                replenish(slot + 1);
        }
        else if (transmittedSlots[attemptChannel].size() >= MAX_ORDINARY_SLOTS)
            candidates.erase(slot);
        else if (drawAccessProbability() <= probability) {
            if (transmit(request, slot))
                return;
            candidates.erase(slot);
            if (candidates.size() + declined < MIN_CANDIDATES)
                replenish(slot + 1);
        }
        else {
            // M.2092-2 Fig. 17. The denominator still includes the declined candidate.
            probability += (100 - probability) / candidates.size();
            candidates.erase(slot);
            declined++;
        }
    }
    scheduleNext(clock.atSlot(candidates.empty() ? selectionEnd : *candidates.begin()));
}

bool AsmMac::transmit(std::deque<Submission>::iterator request, int64_t slot)
{
    const auto rfEnd = simTime() + getVdesPhyMode(1).getDuration();
    if (coordinator != nullptr && !coordinator->admit(VdesTransmissionCoordinator::Service::ASM, simTime(), rfEnd))
        return false;
    auto packet = new Packet("ASM broadcast", request->frame);
    packet->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
    const auto band = packet->addTag<SignalBandReq>();
    band->setCenterFrequency(frequencies[attemptChannel]);
    band->setBandwidth(getVdesPhyMode(1).bandwidth);
    packet->addTag<SignalPowerReq>()->setPower(W(par("transmitPower").doubleValueInUnit("W")));
    transmitting = *request;
    queue.erase(request);
    occupiedChannel = attemptChannel;
    occupiedUntil = rfEnd;
    transmittedSlots[occupiedChannel].push_back(slot);
    resetAttempt();
    send(packet, "transmitOut");
    scheduleNext(occupiedUntil);
    return true;
}

void AsmMac::completeTransmission()
{
    if (occupiedChannel == -1)
        return;
    lastSentChannel = occupiedChannel;
    applyQuietTime(occupiedChannel, simTime());
    occupiedChannel = -1;
    if (transmitting) {
        indicate(transmitting->socketId, ASM_BROADCAST, ASM_SUCCESS, transmitting->id);
        transmitting.reset();
    }
    scheduleNext(quietUntil);
}

void AsmMac::applyQuietTime(int channel, simtime_t end)
{
    const auto slot = clock.slotAt(end);
    ageSlots(channel, slot);
    const auto& slots = observedSlots[channel];
    const auto load = std::distance(slots.begin(), slots.upper_bound(slot)) * 100;
    // M.2092-2 Table 21. Exact bounds 10% and 30% share multiplier two.
    const auto multiplier = load < 10 * WINDOW_SLOTS ? 1 : load <= 30 * WINDOW_SLOTS ? 2 : 3;
    quietUntil = end + SimTime(multiplier);
}

void AsmMac::ageSlots(int channel, int64_t newest)
{
    const auto cutoff = newest - WINDOW_SLOTS + 1;
    auto& sent = transmittedSlots[channel];
    while (!sent.empty() && sent.front() < cutoff)
        sent.pop_front();
    auto& observed = observedSlots[channel];
    observed.erase(observed.begin(), observed.lower_bound(cutoff));
    auto& peers = observedPeers[channel];
    for (auto it = peers.begin(); it != peers.end();)
        it = it->second < cutoff ? peers.erase(it) : std::next(it);
}

void AsmMac::recordArrival(const IReception& reception)
{
    const auto radio = reception.getReceiverRadio();
    const auto it = std::find(receivers.begin(), receivers.end(), radio);
    if (it == receivers.end() || radio->getRadioMode() != IRadio::RADIO_MODE_RECEIVER)
        return;
    const int channel = std::distance(receivers.begin(), it);
    const auto analog = dynamic_cast<const ScalarReceptionAnalogModel *>(reception.getAnalogModel());
    if (analog == nullptr || analog->getCenterFrequency() != frequencies[channel] ||
        analog->getBandwidth() != getVdesPhyMode(1).bandwidth || analog->getPower() < detectionPower)
        return;
    const auto first = clock.slotAt(reception.getStartTime());
    const auto last = clock.slotAt(reception.getEndTime() - SimTime::fromRaw(1));
    ageSlots(channel, first);
    for (auto slot = first; slot <= last; slot++)
        observedSlots[channel].insert(slot);
}

void AsmMac::receiveSignal(cComponent *, simsignal_t signal, cObject *value, cObject *)
{
    Enter_Method_Silent();
    if (!isUp())
        return;
    if (signal == transmissionEndedSignal)
        completeTransmission();
    else if (signal == IRadioMedium::signalArrivalStartedSignal)
        recordArrival(*check_and_cast<const IReception *>(value));
}

double AsmMac::drawAccessProbability()
{
    return uniform(0, 100);
}

bool AsmMac::isCandidateFree(int channel, int64_t slot) const
{
    return !observedSlots[channel].count(slot);
}

} // namespace inet::vdes::asm_
