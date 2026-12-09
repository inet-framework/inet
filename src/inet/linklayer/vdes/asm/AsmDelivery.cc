// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/asm/AsmMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/asm/AsmDeliveryMessageSerializer.h"
#include "inet/linklayer/vdes/asm/AsmFrameCodec.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::asm_ {

namespace {

constexpr int identifierBits = 16;
constexpr int individualReplySeconds = 15;
constexpr int individualAckSeconds = 16;
constexpr int repeatLifetimeSeconds = 1200;

template<typename Message>
void setApplicationData(Message& frame, const AsmServiceRequest& request, int headerBits)
{
    const auto bits = request.getApplicationDataArraySize() * 8;
    frame.setApplicationId(request.getApplicationId());
    frame.setPayloadBitsArraySize(bits);
    frame.setChunkLength(b(headerBits + identifierBits + bits));
    for (size_t i = 0; i < bits; i++)
        frame.setPayloadBits(i, request.getApplicationData(i / 8) & (0x80 >> (i % 8)));
}

bool contains(const AsmGeographicArea& area, const ais::AisReporting::Motion& position)
{
    constexpr int units = 1000;
    constexpr int antimeridian = 108000 * units;
    const auto east = area.east * units;
    const auto west = area.west * units;
    if (position.longitude < -antimeridian || position.longitude > antimeridian ||
        position.latitude < area.south * units || position.latitude > area.north * units)
        return false;
    const auto inLongitude = [east, west](int longitude) {
        return west <= east ? longitude >= west && longitude <= east : longitude >= west || longitude <= east;
    };
    return inLongitude(position.longitude) ||
           (std::abs(position.longitude) == antimeridian && inLongitude(-position.longitude));
}

} // namespace

bool AsmMac::prepareDelivery(Submission& submission, const AsmServiceRequest& request)
{
    const uint8_t one = request.getCoded() ? 5 : 1;
    const auto maxBytes = (getAsmDeliveryCapacity(one + 2, submission.type) - identifierBits) / 8;
    if (request.getApplicationDataArraySize() > static_cast<size_t>(maxBytes))
        return false;
    const auto bits = identifierBits + request.getApplicationDataArraySize() * 8;
    auto linkId = one;
    while (bits > static_cast<size_t>(getAsmDeliveryCapacity(linkId, submission.type)))
        linkId++;
    submission.linkId = linkId;
    if (submission.type == 4) {
        auto frame = makeShared<AsmIndividualMessage>();
        frame->setSourceId(sourceId);
        frame->setDestinationId(submission.destination);
        setApplicationData(*frame, request, AsmDeliveryMessageSerializer::INDIVIDUAL_HEADER_BITS);
        submission.individual = frame;
    }
    else {
        auto frame = makeShared<AsmGeographicMessage>();
        frame->setSourceId(sourceId);
        frame->setSessionId(nextSessionId++ % 64);
        frame->setArea(request.getGeographicArea());
        setApplicationData(*frame, request, AsmDeliveryMessageSerializer::GEOGRAPHIC_HEADER_BITS);
        submission.frame = encodeAsmDeliveryFrame(linkId, frame);
    }
    return true;
}

bool AsmMac::transmitIndividual(std::deque<Submission>::iterator request, int channel, int64_t slot)
{
    const auto utcFrame = slot / WINDOW_SLOTS;
    const auto session = request->exchange ? std::optional<uint8_t>(request->exchange->session) :
        findMitdmaId(channel, utcFrame, request->destination);
    if (!session)
        return false;
    auto message = staticPtrCast<AsmIndividualMessage>(request->individual->dupShared());
    const bool retry = request->exchange && request->exchange->retries > 0;
    message->setSessionId(*session);
    message->setRetransmit(retry);
    if (!startTransmission(encodeAsmDeliveryFrame(request->linkId, message), channel, slot, retry))
        return false;
    transmitting = *request;
    if (!transmitting->exchange)
        transmitting->exchange = Exchange{channel, *session, utcFrame, simTime(), SIMTIME_ZERO};
    transmitting->exchange->lastAckDeadline = occupiedUntil + SimTime(individualAckSeconds);
    addressedIdHolds[{request->destination, channel, *session}] = SimTime::getMaxTime();
    nextMitdmaSession[channel] = (*session + 1) % 64;
    queue.erase(request);
    return true;
}

void AsmMac::receiveDelivery(const Ptr<const AsmDeliveryMessage>& frame, int channel, simtime_t arrivalStart)
{
    if (const auto individual = dynamicPtrCast<const AsmIndividualMessage>(frame)) {
        if (individual->getDestinationId() == sourceId) {
            deliverFrame("ASM Message 4", individual, asmProtocol, channel);
            queueIndividualReply(*individual, channel);
        }
    }
    else if (const auto acknowledgment = dynamicPtrCast<const AsmAcknowledgment>(frame)) {
        if (acknowledgment->getDestinationId() == sourceId)
            receiveAcknowledgment(*acknowledgment, channel, arrivalStart);
    }
    else if (const auto geographic = dynamicPtrCast<const AsmGeographicMessage>(frame)) {
        if (reporting != nullptr && contains(geographic->getArea(), reporting->getMotion()))
            deliverFrame("ASM Message 6", geographic, asmProtocol, channel);
    }
}

Ptr<BytesChunk> AsmMac::makeAcknowledgment(const Address& target, uint16_t mask) const
{
    auto message = makeShared<AsmAcknowledgment>();
    message->setSourceId(sourceId);
    message->setSessionId(std::get<2>(target));
    message->setDestinationId(std::get<0>(target));
    message->setNackMask(mask);
    return encodeAsmDeliveryFrame(5, message);
}

void AsmMac::queueIndividualReply(const AsmIndividualMessage& message, int channel)
{
    const Address target{message.getSourceId(), channel, message.getSessionId()};
    Submission reply{-1, UINT64_MAX - nextReplyId++, 0, simTime() + SimTime(individualReplySeconds),
        makeAcknowledgment(target, 0), false, false, {}};
    reply.type = 5;
    reply.linkId = 5;
    reply.replyChannel = channel;
    queue.push_back(std::move(reply));
    scheduleNext(simTime());
}

void AsmMac::completeSubmission(const Submission& request, AsmServiceResult result, bool notify)
{
    if (request.type == 4 && request.exchange) {
        const auto& exchange = *request.exchange;
        addressedIdHolds[{request.destination, exchange.channel, exchange.session}] = exchange.lastAckDeadline;
    }
    if (notify && request.socketId != -1)
        indicate(request.socketId, ASM_BROADCAST, result, request.id);
}

void AsmMac::awaitAcknowledgment(Submission&& request, uint16_t attemptMask, int64_t slot)
{
    const auto scheduled = slot >= 0;
    const auto begin = scheduled ? clock.atSlot(slot) : occupiedUntil;
    auto end = scheduled ? clock.atSlot(slot + 1) + maximumArrivalMargin : request.exchange->lastAckDeadline;
    if (request.expiry != SIMTIME_ZERO)
        end = std::min(end, request.expiry);
    pendingAcknowledgments.push_back({std::move(request), begin, end, attemptMask, slot});
    scheduleAck();
}

void AsmMac::receiveAcknowledgment(const AsmAcknowledgment& frame, int channel, simtime_t start)
{
    auto pending = std::find_if(pendingAcknowledgments.begin(), pendingAcknowledgments.end(), [&](const auto& entry) {
        const auto& exchange = *entry.request.exchange;
        return entry.request.destination == frame.getSourceId() && exchange.channel == channel &&
               exchange.session == frame.getSessionId() && start >= entry.begin && simTime() <= entry.end &&
               (entry.slot == -1 || clock.slotAt(start) == entry.slot);
    });
    if (pending == pendingAcknowledgments.end())
        return;
    const auto nackMask = frame.getNackMask();
    if (pending->request.type == 4 && (nackMask & 1))
        return;
    if (pending->request.type == 3 && (nackMask & ~pending->attemptMask) != 0)
        return;
    const auto attemptMask = pending->attemptMask;
    auto request = std::move(pending->request);
    pendingAcknowledgments.erase(pending);
    auto& exchange = *request.exchange;
    exchange.confirmed |= attemptMask & ~nackMask;
    const auto all = request.type == 4 ? 1u : (1u << request.chain.size()) - 1;
    if (exchange.confirmed == all)
        completeSubmission(request, ASM_SUCCESS, true);
    else if (exchange.retries < MAX_RETRIES && clock.slotAt(simTime()) < (exchange.firstFrame + 4) * WINDOW_SLOTS) {
        exchange.retries++;
        queue.push_front(std::move(request));
    }
    else
        completeSubmission(request, ASM_NO_ACK, true);
    scheduleAck();
    scheduleNext(simTime());
}

void AsmMac::receiveAddressedChain(const Ptr<const AsmMitdmaMessage>& frame, const Address& address,
    int64_t slot, int64_t returnSlot)
{
    const auto utcFrame = slot / WINDOW_SLOTS;
    for (auto it = addressedChains.begin(); it != addressedChains.end();)
        it = it->second.expiryFrame <= utcFrame ? addressedChains.erase(it) : std::next(it);
    const auto retry = frame->getRetransmit();
    auto found = addressedChains.find(address);
    if (found == addressedChains.end()) {
        if (retry)
            return;
        AddressedReception received;
        received.expiryFrame = utcFrame + 4;
        const auto count = frame->getBlockId() + frame->getBlockCounter();
        received.payload.blocks.resize(count);
        received.required = (1u << count) - 1;
        found = addressedChains.emplace(address, std::move(received)).first;
    }
    auto& received = found->second;
    if (retry && received.replied && slot > received.returnSlot) {
        received.required = received.previousMissing | 1;
        received.seen = 0;
        received.retry = true;
        received.replied = false;
        received.returnSlot = -1;
    }
    if (received.retry != retry || received.replied)
        return;
    const uint16_t bit = 1u << frame->getBlockId();
    if ((received.required & bit) == 0 || (!retry &&
        static_cast<size_t>(frame->getBlockId() + frame->getBlockCounter()) != received.payload.blocks.size()))
        return;
    received.seen |= bit;
    collectMitdma(frame, received.payload, std::get<1>(address));
    if (returnSlot >= 0) {
        if (received.returnSlot == -1)
            received.returnSlot = returnSlot;
        if (received.returnSlot == returnSlot)
            scheduleAck();
    }
}

void AsmMac::receiveRepeatedChain(const Ptr<const AsmMitdmaMessage>& frame, const Address& address)
{
    for (auto it = repeatedChains.begin(); it != repeatedChains.end();)
        it = it->second.expiry <= simTime() ? repeatedChains.erase(it) : std::next(it);
    auto& received = repeatedChains.try_emplace(address, RepeatedReception{{}, simTime() + SimTime(repeatLifetimeSeconds)}).first->second;
    collectMitdma(frame, received.payload, std::get<1>(address));
}

void AsmMac::scheduleAck()
{
    auto wake = SimTime::getMaxTime();
    for (const auto& pending : pendingAcknowledgments)
        wake = std::min(wake, pending.end);
    for (const auto& entry : addressedChains)
        if (entry.second.returnSlot != -1 && !entry.second.replied)
            wake = std::min(wake, clock.atSlot(entry.second.returnSlot));
    if (wake < SimTime::getMaxTime())
        rescheduleAt(std::max(wake, simTime()), ackScheduler);
    else
        cancelEvent(ackScheduler);
}

void AsmMac::handleAckTimer()
{
    const auto slot = clock.slotAt(simTime());
    for (auto& entry : addressedChains) {
        auto& received = entry.second;
        if (received.returnSlot == -1 || received.replied || received.returnSlot > slot)
            continue;
        received.replied = true;
        received.previousMissing = received.required & ~received.seen;
        const auto channel = std::get<1>(entry.first);
        if (clock.atSlot(received.returnSlot) == simTime() && !activeChain &&
            simTime() >= std::max(quietUntil, occupiedUntil) && getCandidateTier(channel, slot, 1, false, &entry.first) != 0)
            startTransmission(makeAcknowledgment(entry.first, received.previousMissing), channel, slot);
    }
    for (auto it = pendingAcknowledgments.begin(); it != pendingAcknowledgments.end();) {
        if (it->end > simTime()) {
            ++it;
            continue;
        }
        auto& request = it->request;
        auto& exchange = *request.exchange;
        if (request.expiry != SIMTIME_ZERO && request.expiry <= simTime())
            completeSubmission(request, ASM_EXPIRED, true);
        else if (request.type == 4 && exchange.retries < MAX_RETRIES) {
            exchange.retries++;
            queue.push_front(std::move(request));
        }
        else
            completeSubmission(request, ASM_NO_ACK, true);
        it = pendingAcknowledgments.erase(it);
    }
    scheduleAck();
    scheduleNext(simTime());
}

} // namespace inet::vdes::asm_
