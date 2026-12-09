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
#include "inet/linklayer/vdes/asm/AsmMitdmaMessageSerializer.h"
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
const simsignal_t baseStationObservedSignal = cComponent::registerSignal("aisBaseStationObserved");
using Mitdma = AsmMitdmaMessageSerializer;

// M.2092-2 Table 33. A zero code means one block per UTC frame.
constexpr std::array<int, 14> fixedSteps{2250, 30, 45, 50, 75, 90, 125, 150, 225, 250, 375, 450, 750, 1125};

int64_t nextFixedSlot(int64_t earliest, int phase, int step, int span)
{
    const auto offset = ((earliest - phase) % step + step) % step;
    return offset < span ? earliest : earliest + step - offset;
}

int readScheduleField(const cXMLElement& element, const char *name, int min, int max, int fallback = -1)
{
    const auto text = element.getAttribute(name);
    if (text == nullptr && fallback >= 0)
        return fallback;
    char *end = nullptr;
    const auto value = text == nullptr ? -1 : strtol(text, &end, 10);
    if (text == nullptr || text == end || *end != '\0' || value < min || value > max)
        throw cRuntimeError("Invalid ASM fixed schedule attribute '%s' at %s", name, element.getSourceLocation());
    return value;
}

} // namespace

AsmMac::~AsmMac()
{
    cancelAndDelete(scheduler);
    cancelAndDelete(fixedScheduler);
    cancelAndDelete(mitdmaScheduler);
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
        shore = par("shore").boolValue();
        const auto period = par("periodicIntervalSlots").intValue();
        if (period < 0 || period > Mitdma::MAX_PERIOD)
            throw cRuntimeError("ASM periodicIntervalSlots must be between 0 and %d", Mitdma::MAX_PERIOD);
        periodicInterval = period;
        for (auto& frames : sessionFrames)
            frames.fill(INT64_MIN);
        loadFixedSchedule();
        auto port = getModuleByPath(par("radioPortModule"));
        if (port == nullptr)
            throw cRuntimeError("Missing ASM radio port");
        const auto coordinatorPath = par("transmissionCoordinatorModule").stdstringValue();
        if (!coordinatorPath.empty()) {
            coordinator = check_and_cast<VdesTransmissionCoordinator *>(getModuleByPath(coordinatorPath.c_str()));
            getParentModule()->subscribe(baseStationObservedSignal, this);
        }
        auto tx = port->getSubmodule("transmitter");
        transmitter = check_and_cast<IRadio *>(tx);
        tx->subscribe(transmissionEndedSignal, this);
        for (int channel = 0; channel < 2; channel++)
            receivers[channel] = check_and_cast<IRadio *>(port->getSubmodule("receiver", channel));
        detectionPower = W(std::pow(10, (port->par("sensitivity").doubleValueInUnit("dBm") - 30) / 10));
        scheduler = new cMessage("ASM access");
        scheduler->setSchedulingPriority(20);
        fixedScheduler = new cMessage("ASM fixed access");
        fixedScheduler->setSchedulingPriority(20);
        mitdmaScheduler = new cMessage("ASM MITDMA access");
        mitdmaScheduler->setSchedulingPriority(20);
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
    remoteBlocks.clear();
    mitdmaReservations.clear();
    receivedChains.clear();
    scheduleFixed(clock.slotAt(simTime()));
}

void AsmMac::stop(bool notify)
{
    cancelEvent(scheduler);
    cancelEvent(fixedScheduler);
    interruptSocket(socketId, notify);
    socketId = -1;
    if (occupiedChannel != -1) {
        applyQuietTime(occupiedChannel, occupiedUntil, occupiedSlots);
        occupiedChannel = -1;
    }
    resetAttempt();
}

void AsmMac::handleMessageWhenUp(cMessage *message)
{
    if (message == fixedScheduler)
        handleFixedTimer();
    else if (message == mitdmaScheduler)
        handleMitdmaTimer();
    else if (message == scheduler)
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
    periodicOpportunity.reset();
    finishMitdma(ASM_INTERRUPTED, notify);
    cancelEvent(mitdmaScheduler);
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
        scheduleFixed(clock.slotAt(simTime()));
        indicate(socket, ASM_CLOSE, ASM_SUCCESS);
        return;
    }

    const auto requestId = message->getRequestId();
    const auto expiry = message->getExpiry();
    const auto type = message->getMessageId();
    const bool duplicated = (transmitting && transmitting->id == requestId) ||
        (activeChain && activeChain->request.id == requestId) ||
        std::any_of(queue.begin(), queue.end(), [requestId](const Submission& request) { return request.id == requestId; });
    if (duplicated || expiry < SIMTIME_ZERO || type > 2 ||
        (type == 0 && message->getEncapsulatedMessageId() != 8) ||
        (type != 1 && (message->getCoded() || message->getRecurring())) ||
        (type == 1 && (message->getRequireDesignatedAccess() || (message->getRecurring() && periodicInterval == 0)))) {
        indicate(socket, ASM_BROADCAST, ASM_INVALID_DATA, requestId);
        return;
    }
    if (expiry != SIMTIME_ZERO && expiry <= simTime()) {
        indicate(socket, ASM_BROADCAST, ASM_EXPIRED, requestId);
        return;
    }
    if (type == 1) {
        Submission submission{socket, requestId, message->getPriority(), expiry, nullptr, false, message->getRecurring(), {}};
        if (!prepareMitdma(submission, *message)) {
            indicate(socket, ASM_BROADCAST, ASM_FRAME_TOO_LONG, requestId);
            return;
        }
        queue.push_back(std::move(submission));
        scheduleNext(simTime());
        return;
    }
    const auto nowSlot = clock.slotAt(simTime());
    const bool fixed = type == 2 && (nowSlot >= fixedStart || message->getRequireDesignatedAccess()) &&
                       hasFixedOpportunity(nowSlot);
    if (message->getRequireDesignatedAccess() && !fixed) {
        indicate(socket, ASM_BROADCAST, ASM_INVALID_DATA, requestId);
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
    queue.push_back({socket, requestId, message->getPriority(), expiry, encodeAsmFrame(frame), fixed, false, {}});
    scheduleNext(simTime());
    if (fixed)
        scheduleFixed(clock.slotAt(simTime()));
}

bool AsmMac::prepareMitdma(Submission& submission, const AsmServiceRequest& request) const
{
    const uint8_t one = request.getCoded() ? 5 : 1;
    const auto firstCapacity = getAsmMitdmaCapacity(one);
    const auto threeCapacity = getAsmMitdmaCapacity(one + 2);
    const auto capacity = firstCapacity + (submission.recurring ? 0 : (Mitdma::MAX_BLOCKS - 1) * threeCapacity);
    const auto size = request.getApplicationDataArraySize();
    if (size > static_cast<size_t>((capacity - AsmMessageSerializer::APPLICATION_ID_BITS) / 8))
        return false;
    std::vector<bool> bits(AsmMessageSerializer::APPLICATION_ID_BITS + size * 8);
    for (int i = 0; i < AsmMessageSerializer::APPLICATION_ID_BITS; i++)
        bits[i] = request.getApplicationId() & (0x8000 >> i);
    for (size_t i = 0; i < size * 8; i++)
        bits[AsmMessageSerializer::APPLICATION_ID_BITS + i] = request.getApplicationData(i / 8) & (0x80 >> (i % 8));

    size_t position = 0;
    while (position < bits.size()) {
        const auto remaining = bits.size() - position;
        auto linkId = one;
        if (position != 0)
            while (linkId < one + 2 && remaining > static_cast<size_t>(getAsmMitdmaCapacity(linkId)))
                linkId++;
        const auto count = std::min(remaining, static_cast<size_t>(getAsmMitdmaCapacity(linkId)));
        submission.chain.push_back({-1, linkId,
            std::vector<bool>(bits.begin() + position, bits.begin() + position + count)});
        position += count;
    }
    return true;
}

void AsmMac::receiveFrame(Packet *packet)
{
    const std::unique_ptr<Packet> owned(packet);
    const auto channel = packet->getArrivalGate()->getIndex();
    if (const auto scheduled = decodeAsmMitdmaFrame(*packet)) {
        if (scheduled->getSourceId() != sourceId) {
            const auto reception = packet->getTag<SignalTimeInd>();
            const auto slot = clock.slotAt(reception->getStartTime());
            const auto span = getVdesPhyMode(packet->peekAtFront<BytesChunk>(B(1))->getByte(0)).slots;
            receiveMitdma(scheduled, channel, slot, span);
        }
        return;
    }
    if (const auto management = decodeAsmFatdmaFrame(*packet)) {
        if (management->getSourceId() != sourceId && coordinator != nullptr)
            observeFatdma(*management, clock.slotAt(packet->getTag<SignalTimeInd>()->getStartTime()));
        return;
    }
    const auto frame = decodeAsmFrame(*packet);
    if (!frame || frame->getSourceId() == sourceId)
        return;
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
    deliverFrame(frame->getMessageId() == 0 ? "ASM Message 0" : "ASM Message 2", payload, *protocol, channel);
}

void AsmMac::deliverFrame(const char *name, const Ptr<const Chunk>& payload, const Protocol& protocol, int channel)
{
    if (socketId == -1 || !gate("appOut")->isConnected())
        return;
    auto indication = new Packet(name, payload);
    indication->addTag<SocketInd>()->setSocketId(socketId);
    indication->addTag<PacketProtocolTag>()->setProtocol(&protocol);
    const auto band = indication->addTag<SignalBandInd>();
    band->setCenterFrequency(frequencies[channel]);
    band->setBandwidth(getVdesPhyMode(1).bandwidth);
    send(indication, "appOut");
}

void AsmMac::receiveMitdma(const Ptr<const AsmMitdmaMessage>& frame, int channel, int64_t slot, int span)
{
    if (frame->getRetransmit())
        return;
    const auto utcFrame = slot / WINDOW_SLOTS;
    const auto end = (utcFrame + 1) * WINDOW_SLOTS;
    mitdmaReservations.erase(mitdmaReservations.begin(), mitdmaReservations.lower_bound(slot));
    for (auto it = receivedChains.begin(); it != receivedChains.end();)
        it = std::get<3>(it->first) < utcFrame ? receivedChains.erase(it) : std::next(it);
    if (frame->getBlockCounter() == 0) {
        const auto period = (frame->getReservations(0).increment << 8) | frame->getReservations(1).increment;
        mitdmaReservations.insert(slot + period);
        deliverMitdma({frame}, channel);
        return;
    }
    if (slot + span > end)
        return;
    auto next = slot;
    for (size_t i = 0; i < frame->getReservationsArraySize(); i++) {
        const auto& reservation = frame->getReservations(i);
        next += reservation.increment;
        if (next + reservation.slots > end)
            return;
    }
    next = slot;
    for (size_t i = 0; i < frame->getReservationsArraySize(); i++) {
        const auto& reservation = frame->getReservations(i);
        next += reservation.increment;
        for (int occupied = 0; occupied < reservation.slots; occupied++)
            mitdmaReservations.insert(next + occupied);
    }
    const auto block = frame->getBlockId();
    const auto total = block + frame->getBlockCounter();
    auto& received = receivedChains[{frame->getSourceId(), channel, frame->getSessionId(), utcFrame}];
    if (received.blocks.empty())
        received.blocks.resize(total);
    if (received.delivered || static_cast<int>(received.blocks.size()) != total || received.blocks[block])
        return;
    received.blocks[block] = frame;
    if (std::all_of(received.blocks.begin(), received.blocks.end(), [](const auto& value) { return value != nullptr; })) {
        deliverMitdma(received.blocks, channel);
        received.delivered = true;
    }
}

void AsmMac::deliverMitdma(const std::vector<Ptr<const AsmMitdmaMessage>>& blocks, int channel)
{
    if (socketId == -1 || !gate("appOut")->isConnected())
        return;
    const auto& first = blocks.front();
    auto data = makeShared<AsmScheduledBroadcastData>();
    data->setSourceId(first->getSourceId());
    data->setSessionId(first->getSessionId());
    uint16_t applicationId = 0;
    for (int i = 0; i < AsmMessageSerializer::APPLICATION_ID_BITS; i++)
        applicationId = (applicationId << 1) | first->getApplicationBits(i);
    data->setApplicationId(applicationId);
    size_t bits = first->getApplicationBitsArraySize() - AsmMessageSerializer::APPLICATION_ID_BITS;
    for (size_t i = 1; i < blocks.size(); i++)
        bits += blocks[i]->getApplicationBitsArraySize();
    data->setChunkLength(b(AsmMessageSerializer::APPLICATION_ID_BITS + bits));
    data->setPayloadBitsArraySize(bits);
    size_t output = 0;
    for (size_t i = 0; i < blocks.size(); i++) {
        const size_t start = i == 0 ? AsmMessageSerializer::APPLICATION_ID_BITS : 0;
        for (size_t j = start; j < blocks[i]->getApplicationBitsArraySize(); j++)
            data->setPayloadBits(output++, blocks[i]->getApplicationBits(j));
    }
    deliverFrame("ASM Message 1", data, asmProtocol, channel);
}

void AsmMac::observeFatdma(const AsmFatdmaMessage& frame, int64_t slot)
{
    const auto source = frame.getSourceId();
    const auto qualified = coordinator->hasNearbyAisBase(source);
    remoteBlocks.erase(std::remove_if(remoteBlocks.begin(), remoteBlocks.end(),
        [slot](const RemoteBlock& block) { return block.expiry + block.span - 1 <= slot; }), remoteBlocks.end());
    for (size_t i = 0; i < frame.getBlocksArraySize(); i++) {
        const auto& wire = frame.getBlocks(i);
        if (wire.channel == 3)
            continue;
        const auto first = slot + wire.offset;
        const auto expiry = slot + wire.timeout * WINDOW_SLOTS;
        const auto step = fixedSteps[wire.increment];
        if (first >= expiry)
            continue;
        remoteBlocks.erase(std::remove_if(remoteBlocks.begin(), remoteBlocks.end(), [&](const RemoteBlock& block) {
            return block.source == source && block.channel == wire.channel && block.step == step &&
                   (first - block.first) % step == 0 && (qualified || !block.qualified);
        }), remoteBlocks.end());
        remoteBlocks.push_back({source, wire.channel, first, expiry, wire.span, step, qualified});
    }
}

bool AsmMac::isFatdmaExcluded(int64_t slot) const
{
    return std::any_of(remoteBlocks.begin(), remoteBlocks.end(), [slot](const RemoteBlock& block) {
        if (!block.qualified || slot < block.first || slot >= block.expiry + block.span - 1)
            return false;
        const auto offset = (slot - block.first) % block.step;
        return offset < block.span && slot - offset < block.expiry;
    });
}

bool AsmMac::isMitdmaExcluded(int64_t slot) const
{
    return mitdmaReservations.count(slot) != 0;
}

void AsmMac::loadFixedSchedule()
{
    const auto schedule = par("fixedSchedule").xmlValue();
    if (strcmp(schedule->getTagName(), "schedule") != 0)
        throw cRuntimeError("Expected <schedule> for ASM fixedSchedule");
    const auto firstFrame = readScheduleField(*schedule, "firstFrame", 0, INT_MAX, 0);
    fixedStart = int64_t(firstFrame) * WINDOW_SLOTS;
    if (schedule->getAttribute("endFrame") != nullptr) {
        const auto endFrame = readScheduleField(*schedule, "endFrame", 1, INT_MAX);
        if (endFrame <= firstFrame)
            throw cRuntimeError("ASM fixed schedule endFrame must follow firstFrame");
        fixedEnd = int64_t(endFrame) * WINDOW_SLOTS;
    }
    for (const auto element : schedule->getChildren()) {
        const auto channel = readScheduleField(*element, "channel", 1, 2) - 1;
        const auto phase = readScheduleField(*element, "slot", 0, WINDOW_SLOTS - 1);
        if (!channelEnabled[channel])
            throw cRuntimeError("ASM fixed schedule uses a disabled channel");
        if (strcmp(element->getTagName(), "block") == 0) {
            const auto span = readScheduleField(*element, "span", 1, 15, 1);
            const auto increment = readScheduleField(*element, "incrementCode", 0, 13, 0);
            if (phase % fixedSteps[increment] + span > fixedSteps[increment])
                throw cRuntimeError("ASM fixed block crosses the end of its configured period");
            fixedBlocks.push_back({channel, phase, span, increment});
        }
        else if (strcmp(element->getTagName(), "advertisement") == 0 && shore && !advertisement) {
            advertisement = FixedBlock{channel, phase, 1, 0};
            advertisementTimeout = readScheduleField(*element, "timeout", 1, 15);
        }
        else
            throw cRuntimeError("ASM fixed schedule expects blocks and at most one shore advertisement");
    }
    if (fixedBlocks.size() > 8 || (advertisement && fixedBlocks.empty()))
        throw cRuntimeError("ASM fixed schedule supports up to eight blocks and advertises at least one");
    for (int slot = 0; slot < WINDOW_SLOTS; slot++) {
        const auto matching = std::count_if(fixedBlocks.begin(), fixedBlocks.end(), [slot](const FixedBlock& block) {
            return nextFixedSlot(slot, block.phase, fixedSteps[block.incrementCode], block.span) == slot;
        });
        if (matching + (advertisement && slot == advertisement->phase) > 1)
            throw cRuntimeError("ASM fixed schedule has overlapping transmit slots");
    }
}

bool AsmMac::hasFixedOpportunity(int64_t slot) const
{
    const auto first = std::max(slot, fixedStart);
    return std::any_of(fixedBlocks.begin(), fixedBlocks.end(), [this, first](const FixedBlock& block) {
        return nextFixedSlot(first, block.phase, fixedSteps[block.incrementCode], block.span) < fixedEnd;
    });
}

void AsmMac::scheduleFixed(int64_t earliest)
{
    if (activeChain) {
        cancelEvent(fixedScheduler);
        return;
    }
    const auto available = std::max({simTime(), quietUntil, occupiedUntil});
    auto first = std::max({earliest, fixedStart, clock.slotAt(available)});
    if (clock.atSlot(first) < available)
        first++;
    auto next = fixedEnd;
    if (advertisement)
        next = std::min(next, nextFixedSlot(first, advertisement->phase, WINDOW_SLOTS, 1));
    if (std::any_of(queue.begin(), queue.end(), [](const Submission& request) { return request.fixed; }))
        for (const auto& block : fixedBlocks)
            next = std::min(next, nextFixedSlot(first, block.phase, fixedSteps[block.incrementCode], block.span));
    if (next < fixedEnd)
        rescheduleAt(clock.atSlot(next), fixedScheduler);
    else
        cancelEvent(fixedScheduler);
}

void AsmMac::handleFixedTimer()
{
    const auto slot = clock.slotAt(simTime());
    const auto access = [&](int channel) {
        ageSlots(channel, slot);
        return simTime() >= std::max(quietUntil, occupiedUntil) && isCandidateFree(channel, slot) &&
               !isFatdmaExcluded(slot) && !isMitdmaExcluded(slot) &&
               (!periodicOpportunity || periodicOpportunity->slot != slot) &&
               (shore || transmittedSlots[channel].size() < MAX_ORDINARY_SLOTS) &&
               (coordinator == nullptr || coordinator->getAsmCandidateTier(simTime(), clock.atSlot(slot + 1), true) != 0);
    };
    if (advertisement && slot % WINDOW_SLOTS == advertisement->phase && access(advertisement->channel)) {
        auto message = makeShared<AsmFatdmaMessage>();
        message->setSourceId(sourceId);
        message->setSessionId(nextSessionId % 64);
        const auto expiry = std::min(fixedEnd, slot + advertisementTimeout * WINDOW_SLOTS);
        // A whole-minute timeout must stay within the local schedule's validity.
        const auto timeout = (expiry - slot) / WINDOW_SLOTS;
        if (timeout > 0) {
            for (size_t i = 0; i < fixedBlocks.size(); i++) {
                const auto& block = fixedBlocks[i];
                const auto first = nextFixedSlot(slot + 1, block.phase, fixedSteps[block.incrementCode], 1);
                AsmFatdmaBlock wire;
                wire.channel = block.channel;
                wire.offset = first - slot;
                wire.span = block.span;
                wire.timeout = timeout;
                wire.increment = block.incrementCode;
                message->setBlocks(i, wire);
            }
            if (startTransmission(encodeAsmFatdmaFrame(message), advertisement->channel, slot))
                nextSessionId++;
        }
    }
    else {
        auto request = queue.end();
        for (auto it = queue.begin(); it != queue.end(); it++)
            if (it->fixed && (it->expiry == SIMTIME_ZERO || it->expiry > simTime()) &&
                (request == queue.end() || it->priority > request->priority))
                request = it;
        if (request != queue.end())
            for (const auto& block : fixedBlocks)
                if (nextFixedSlot(slot, block.phase, fixedSteps[block.incrementCode], block.span) == slot && access(block.channel)) {
                    transmit(request, block.channel, slot);
                    break;
                }
    }
    scheduleFixed(slot + 1);
}

void AsmMac::scheduleNext(simtime_t earliest)
{
    if (queue.empty())
        return;
    const auto hasAutonomous = !activeChain && std::any_of(queue.begin(), queue.end(), [this](const Submission& request) {
        return eligibleForAutonomousAccess(request);
    });
    auto wake = hasAutonomous ?
        std::max({simTime(), earliest, readyTime, quietUntil, occupiedUntil}) : SimTime::getMaxTime();
    for (const auto& request : queue) {
        if (request.expiry != SIMTIME_ZERO)
            wake = std::min(wake, request.expiry);
        if (request.fixed && fixedEnd != INT64_MAX)
            wake = std::min(wake, clock.atSlot(fixedEnd));
    }
    if (wake == SimTime::getMaxTime())
        return;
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
    return getCandidateTier(attemptChannel, slot, 1);
}

int AsmMac::getCandidateTier(int channel, int64_t first, int span, bool usePeriodic) const
{
    int result = 1;
    for (auto slot = first; slot < first + span; slot++) {
        if (!isCandidateFree(channel, slot) || isFatdmaExcluded(slot) || isMitdmaExcluded(slot) ||
            (!usePeriodic && periodicOpportunity && periodicOpportunity->slot == slot))
            return 0;
        const bool otherFree = !channelEnabled[1 - channel] || isCandidateFree(1 - channel, slot);
        const auto tier = coordinator == nullptr ? (otherFree ? 1 : 3) :
            coordinator->getAsmCandidateTier(clock.atSlot(slot), clock.atSlot(slot + 1), otherFree);
        if (tier == 0)
            return 0;
        result = std::max(result, tier);
    }
    return result;
}

bool AsmMac::eligibleForAutonomousAccess(const Submission& request) const
{
    return !request.fixed && (!request.recurring || !periodicOpportunity);
}

void AsmMac::handleAccessTimer()
{
    for (auto it = queue.begin(); it != queue.end();) {
        if ((it->expiry != SIMTIME_ZERO && it->expiry <= simTime()) ||
            (it->fixed && clock.slotAt(simTime()) >= fixedEnd)) {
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
    if (activeChain || simTime() < std::max({readyTime, quietUntil, occupiedUntil})) {
        scheduleNext(simTime());
        return;
    }
    auto request = queue.end();
    for (auto it = queue.begin(); it != queue.end(); it++)
        if (eligibleForAutonomousAccess(*it) && (request == queue.end() || it->priority > request->priority))
            request = it;
    if (request == queue.end()) {
        scheduleNext(simTime());
        return;
    }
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
        else if (!shore && transmittedSlots[attemptChannel].size() >= MAX_ORDINARY_SLOTS)
            candidates.erase(slot);
        else if (drawAccessProbability() <= probability) {
            if (transmit(request, attemptChannel, slot))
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

bool AsmMac::transmit(std::deque<Submission>::iterator request, int channel, int64_t slot)
{
    if (request->recurring)
        return sendRecurring(request, channel, slot);
    if (!request->chain.empty())
        return startMitdma(request, channel, slot);
    if (!startTransmission(request->frame, channel, slot))
        return false;
    transmitting = *request;
    queue.erase(request);
    resetAttempt();
    return true;
}

std::optional<uint8_t> AsmMac::findMitdmaId(int channel, int64_t frame) const
{
    for (int i = 0; i < 64; i++) {
        const auto candidate = (nextMitdmaSession[channel] + i) % 64;
        if (sessionFrames[channel][candidate] != frame)
            return candidate;
    }
    return std::nullopt;
}

bool AsmMac::startMitdma(std::deque<Submission>::iterator request, int channel, int64_t slot)
{
    const auto utcFrame = slot / WINDOW_SLOTS;
    const auto session = findMitdmaId(channel, utcFrame);
    if (!session)
        return false;
    ActiveChain chain{*request, channel, *session};
    chain.request.chain.front().slot = slot;
    if (!planMitdma(chain) || !sendMitdma(chain))
        return false;
    chain.slotsSent = 1;
    sessionFrames[channel][*session] = utcFrame;
    nextMitdmaSession[channel] = (*session + 1) % 64;
    queue.erase(request);
    activeChain = std::move(chain);
    scheduleFixed(slot + 1);
    return true;
}

bool AsmMac::planMitdma(ActiveChain& chain)
{
    auto& blocks = chain.request.chain;
    const auto utcEnd = (blocks.front().slot / WINDOW_SLOTS + 1) * WINDOW_SLOTS;
    const auto lastSpan = getVdesPhyMode(blocks.back().linkId).slots;
    auto last = blocks[chain.current].slot;
    for (size_t i = chain.current + 1; i < blocks.size() && i <= chain.current + 3; i++) {
        auto& current = blocks[i];
        if (current.slot >= 0) {
            last = current.slot;
            continue;
        }
        const auto span = getVdesPhyMode(current.linkId).slots;
        const auto requiredGap = static_cast<int64_t>(blocks.size() - i - 1) * Mitdma::MIN_GAP;
        const auto end = std::min(last + Mitdma::MAX_GAP, utcEnd - requiredGap - lastSpan);
        std::array<std::vector<int64_t>, 6> tiers;
        for (auto slot = last + Mitdma::MIN_GAP; slot <= end; slot++)
            tiers[getCandidateTier(chain.channel, slot, span)].push_back(slot);
        std::vector<int64_t> eligible;
        for (size_t tier = 1; tier < tiers.size() && eligible.size() < MIN_CANDIDATES; tier++)
            eligible.insert(eligible.end(), tiers[tier].begin(), tiers[tier].end());
        if (eligible.size() < MIN_CANDIDATES)
            return false;
        current.slot = last = eligible[intuniform(0, eligible.size() - 1)];
    }
    return true;
}

bool AsmMac::sendMitdma(const ActiveChain& chain)
{
    const auto& blocks = chain.request.chain;
    const auto& current = blocks[chain.current];
    auto message = makeShared<AsmMitdmaMessage>();
    message->setSourceId(sourceId);
    message->setSessionId(chain.session);
    message->setBlockId(chain.current);
    message->setBlockCounter(blocks.size() - chain.current);
    message->setApplicationBitsArraySize(current.bits.size());
    for (size_t i = 0; i < current.bits.size(); i++)
        message->setApplicationBits(i, current.bits[i]);
    auto last = current.slot;
    for (size_t i = chain.current + 1; i < blocks.size() && i <= chain.current + 3; i++) {
        const auto& next = blocks[i];
        AsmMitdmaReservation reservation;
        reservation.increment = next.slot - last;
        reservation.slots = getVdesPhyMode(next.linkId).slots;
        message->setReservations(i - chain.current - 1, reservation);
        last = next.slot;
    }
    return startTransmission(encodeAsmMitdmaFrame(current.linkId, message), chain.channel, current.slot);
}

bool AsmMac::sendRecurring(std::deque<Submission>::iterator request, int channel, int64_t slot)
{
    const auto session = findMitdmaId(channel, slot / WINDOW_SLOTS);
    if (!session || getCandidateTier(channel, slot + periodicInterval, 1, true) == 0)
        return false;
    const auto& block = request->chain.front();
    auto message = makeShared<AsmMitdmaMessage>();
    message->setSourceId(sourceId);
    message->setSessionId(*session);
    message->setApplicationBitsArraySize(block.bits.size());
    for (size_t i = 0; i < block.bits.size(); i++)
        message->setApplicationBits(i, block.bits[i]);
    AsmMitdmaReservation high;
    high.increment = periodicInterval >> 8;
    message->setReservations(0, high);
    AsmMitdmaReservation low;
    low.increment = periodicInterval & 0xFF;
    low.slots = 1;
    message->setReservations(1, low);
    if (!startTransmission(encodeAsmMitdmaFrame(block.linkId, message), channel, slot))
        return false;
    sessionFrames[channel][*session] = slot / WINDOW_SLOTS;
    nextMitdmaSession[channel] = (*session + 1) % 64;
    transmitting = *request;
    queue.erase(request);
    periodicOpportunity = PeriodicOpportunity{slot + periodicInterval, channel};
    scheduleMitdma();
    return true;
}

void AsmMac::scheduleMitdma()
{
    auto wake = SimTime::getMaxTime();
    if (activeChain) {
        const auto& chain = *activeChain;
        if (occupiedChannel == -1)
            wake = clock.atSlot(chain.request.chain[chain.current].slot);
        if (chain.request.expiry != SIMTIME_ZERO)
            wake = std::min(wake, std::max(simTime(), chain.request.expiry));
    }
    if (periodicOpportunity)
        wake = std::min(wake, clock.atSlot(periodicOpportunity->slot));
    if (wake < SimTime::getMaxTime())
        rescheduleAt(wake, mitdmaScheduler);
    else
        cancelEvent(mitdmaScheduler);
}

void AsmMac::handleMitdmaTimer()
{
    const auto slot = clock.slotAt(simTime());
    if (activeChain && activeChain->request.expiry != SIMTIME_ZERO && activeChain->request.expiry <= simTime())
        finishMitdma(ASM_EXPIRED, true);
    if (activeChain && occupiedChannel == -1 && activeChain->request.chain[activeChain->current].slot == slot) {
        auto& chain = *activeChain;
        const auto span = getVdesPhyMode(chain.request.chain[chain.current].linkId).slots;
        if (getCandidateTier(chain.channel, slot, span) == 0 || !planMitdma(chain) || !sendMitdma(chain))
            finishMitdma(ASM_INTERRUPTED, true);
        else
            chain.slotsSent += span;
    }
    if (periodicOpportunity && periodicOpportunity->slot == slot) {
        const auto channel = periodicOpportunity->channel;
        periodicOpportunity.reset();
        if (!activeChain && simTime() >= std::max({readyTime, quietUntil, occupiedUntil}) &&
            getCandidateTier(channel, slot, 1, true) != 0) {
            auto request = queue.end();
            for (auto it = queue.begin(); it != queue.end(); it++)
                if (it->recurring && (it->expiry == SIMTIME_ZERO || it->expiry > simTime()) &&
                    (request == queue.end() || it->priority > request->priority))
                    request = it;
            if (request != queue.end())
                sendRecurring(request, channel, slot);
        }
    }
    scheduleMitdma();
    scheduleNext(simTime());
    scheduleFixed(slot + 1);
}

void AsmMac::finishMitdma(AsmServiceResult result, bool notify)
{
    if (!activeChain)
        return;
    const auto& chain = *activeChain;
    applyQuietTime(chain.channel, occupiedUntil, chain.slotsSent);
    if (notify)
        indicate(chain.request.socketId, ASM_BROADCAST, result, chain.request.id);
    activeChain.reset();
}

bool AsmMac::startTransmission(const Ptr<const BytesChunk>& frame, int channel, int64_t slot)
{
    const auto& mode = getVdesPhyMode(frame->getByte(0));
    ageSlots(channel, slot);
    if (!shore) {
        const auto& history = transmittedSlots[channel];
        for (int i = 0; i < mode.slots; i++) {
            const auto first = std::lower_bound(history.begin(), history.end(), slot + i - WINDOW_SLOTS + 1);
            if (std::distance(first, history.end()) + i + 1 > MAX_ORDINARY_SLOTS)
                return false;
        }
    }
    const auto rfEnd = simTime() + mode.getDuration();
    if (coordinator != nullptr && !coordinator->admit(VdesTransmissionCoordinator::Service::ASM, simTime(), rfEnd))
        return false;
    const auto type = frame->getByte(1) >> 4;
    auto packet = new Packet(type == 7 ? "ASM Message 7" : type == 1 ? "ASM Message 1" : "ASM broadcast", frame);
    packet->addTag<PacketProtocolTag>()->setProtocol(&asmProtocol);
    const auto band = packet->addTag<SignalBandReq>();
    band->setCenterFrequency(frequencies[channel]);
    band->setBandwidth(mode.bandwidth);
    packet->addTag<SignalPowerReq>()->setPower(W(par("transmitPower").doubleValueInUnit("W")));
    occupiedChannel = channel;
    occupiedSlots = mode.slots;
    occupiedUntil = rfEnd;
    if (!shore)
        for (int i = 0; i < mode.slots; i++)
            transmittedSlots[occupiedChannel].push_back(slot + i);
    resetAttempt();
    send(packet, "transmitOut");
    return true;
}

void AsmMac::completeTransmission()
{
    if (occupiedChannel == -1)
        return;
    lastSentChannel = occupiedChannel;
    occupiedChannel = -1;
    if (activeChain) {
        if (activeChain->current + 1 < activeChain->request.chain.size()) {
            activeChain->current++;
            scheduleMitdma();
            return;
        }
        finishMitdma(ASM_SUCCESS, true);
    }
    else
        applyQuietTime(lastSentChannel, simTime(), occupiedSlots);
    if (transmitting) {
        indicate(transmitting->socketId, ASM_BROADCAST, ASM_SUCCESS, transmitting->id);
        transmitting.reset();
    }
    scheduleMitdma();
    scheduleNext(quietUntil);
    scheduleFixed(clock.slotAt(quietUntil));
}

void AsmMac::applyQuietTime(int channel, simtime_t end, int slotsUsed)
{
    const auto slot = clock.slotAt(end);
    ageSlots(channel, slot);
    const auto& slots = observedSlots[channel];
    const auto load = std::distance(slots.begin(), slots.upper_bound(slot)) * 100;
    // M.2092-2 Table 21. Exact bounds 10% and 30% share multiplier two.
    const auto multiplier = load < 10 * WINDOW_SLOTS ? 1 : load <= 30 * WINDOW_SLOTS ? 2 : 3;
    quietUntil = std::max(quietUntil, end + SimTime(multiplier * slotsUsed));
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

void AsmMac::receiveSignal(cComponent *, simsignal_t signal, intval_t value, cObject *)
{
    Enter_Method_Silent();
    if (isUp() && signal == baseStationObservedSignal && coordinator->hasNearbyAisBase(value))
        for (auto& block : remoteBlocks)
            if (block.source == value)
                block.qualified = true;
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
