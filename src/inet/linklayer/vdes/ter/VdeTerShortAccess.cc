// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/ter/VdeTerMac.h"

#include <algorithm>

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/socket/SocketTag_m.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/ter/VdeTerFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragmentSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerMessageSerializer.h"
#include "inet/linklayer/vdes/ter/VdeTerResourceMessage_m.h"
#include "inet/physicallayer/wireless/common/analogmodel/scalar/ScalarReceptionAnalogModel.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IRadioMedium.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::ter {

namespace {

constexpr int defaultInterval = 235;
constexpr int minCandidates = 8;
constexpr unsigned maxRetries = 3;
constexpr uint8_t shortLinkId = 17;
const simsignal_t transmissionEnded = cComponent::registerSignal("transmissionEnded");

} // namespace

void VdeTerMac::applicationRequest(VdeServiceRequest *message)
{
    const std::unique_ptr<VdeServiceRequest> owned(message);
    const auto socket = message->getTag<SocketReq>()->getSocketId();
    const auto action = message->getOperation();
    if (action == VDE_BIND) {
        const auto result = socketId == -1 ? VDE_SUCCESS : VDE_ALREADY_BOUND;
        if (result == VDE_SUCCESS)
            socketId = socket;
        indicate(action, result, socket);
        return;
    }
    if (socket != socketId) {
        indicate(action, VDE_NOT_BOUND, socket, message->getRequestId());
        return;
    }
    if (action == VDE_CLOSE) {
        closeService(true);
        indicate(VDE_CLOSE, VDE_SUCCESS, socket);
        return;
    }
    const auto id = message->getRequestId();
    const auto mode = message->getMode();
    const bool acknowledged = mode == VDE_SHORT_ACKNOWLEDGED;
    const bool transfer = mode == VDE_ALLOCATED_SEGMENT;
    const bool resource = transfer || mode == VDE_ALLOCATE_UPLINK;
    const auto destination = message->getDestinationId();
    const auto expiry = message->getExpiry();
    const auto duplicate = (unacknowledgedOnAir && unacknowledgedOnAir->id == id) ||
        (awaitingGrant && awaitingGrant->request.id == id) ||
        std::any_of(transmitSessions.begin(), transmitSessions.end(), [id](const auto& entry) { return entry.second.requestId == id; }) ||
        std::any_of(shortQueue.begin(), shortQueue.end(), [id](const ShortRequest& request) { return request.id == id; }) ||
        std::any_of(awaitingAck.begin(), awaitingAck.end(), [id](const auto& entry) { return entry.second.request.id == id; });
    if (role == Role::FIXTURE || (role == Role::SHORE && mode == VDE_ALLOCATE_UPLINK) || duplicate || destination == stationId ||
        (!transfer && ((acknowledged || resource) ? destination == 0 : mode != VDE_SHORT_UNACKNOWLEDGED)) ||
        (mode == VDE_ALLOCATE_UPLINK && message->getPayloadArraySize() != 0) || expiry < SIMTIME_ZERO) {
        indicate(VDE_SEND, VDE_INVALID_DATA, socket, id);
        return;
    }
    if (expiry != SIMTIME_ZERO && expiry <= simTime()) {
        indicate(VDE_SEND, VDE_EXPIRED, socket, id);
        return;
    }
    const auto header = acknowledged ? VdeTerMessageSerializer::ACKNOWLEDGED_SHORT_HEADER_BYTES :
        VdeTerMessageSerializer::SHORT_DATA_HEADER_BYTES;
    const auto informationBytes = physicallayer::getVdesPhyMode(shortLinkId).informationBytes - 4;
    const auto broadcastCapacity = (informationBytes - VdeTerDataFragmentSerializer::HEADER_BYTES) *
        VdeTerDataFragmentSerializer::MAX_FRAME_FRAGMENTS - VdeTerUnsignedSegment::HEADER_BYTES;
    const auto capacity = transfer ? (destination == 0 ? broadcastCapacity : VdeTerUnsignedSegment::MAX_PAYLOAD_BYTES) :
        informationBytes - header;
    if (message->getPayloadArraySize() > static_cast<size_t>(capacity)) {
        indicate(VDE_SEND, VDE_FRAME_TOO_LONG, socket, id);
        return;
    }
    ShortRequest request{id, socket, expiry, destination, acknowledged, {}, resource, transfer};
    request.payload.reserve(message->getPayloadArraySize());
    for (size_t i = 0; i < message->getPayloadArraySize(); i++)
        request.payload.push_back(message->getPayload(i));
    shortQueue.push_back(std::move(request));
    scheduleShortAccess();
}

void VdeTerMac::indicate(VdeServiceOperation operation, VdeServiceResult result, int socket, uint64_t id)
{
    if (socket < 0 || !gate("appOut")->isConnected())
        return;
    auto indication = new VdeServiceIndication("VDE service outcome");
    indication->setOperation(operation);
    indication->setResult(result);
    indication->setRequestId(id);
    indication->addTag<SocketInd>()->setSocketId(socket);
    indication->addTag<PacketProtocolTag>()->setProtocol(&vdeTerProtocol);
    send(indication, "appOut");
}

void VdeTerMac::closeService(bool notify)
{
    if (notify) {
        if (unacknowledgedOnAir)
            indicate(VDE_SEND, VDE_INTERRUPTED, unacknowledgedOnAir->socket, unacknowledgedOnAir->id);
        for (const auto& pending : shortQueue)
            if (pending.socket >= 0)
                indicate(VDE_SEND, VDE_INTERRUPTED, pending.socket, pending.id);
        for (const auto& entry : awaitingAck)
            indicate(VDE_SEND, VDE_INTERRUPTED, entry.second.request.socket, entry.second.request.id);
        if (awaitingGrant)
            indicate(VDE_SEND, VDE_INTERRUPTED, awaitingGrant->request.socket, awaitingGrant->request.id);
    }
    unacknowledgedOnAir.reset();
    shortQueue.erase(std::remove_if(shortQueue.begin(), shortQueue.end(), [notify](const ShortRequest& request) {
        return !notify || request.socket >= 0;
    }), shortQueue.end());
    awaitingAck.clear();
    awaitingGrant.reset();
    racAttempt.reset();
    for (auto it = transmitSessions.begin(); it != transmitSessions.end();) {
        const auto current = it++;
        if (!notify || current->second.socket >= 0)
            finishTransmitSession(current->first, VDE_INTERRUPTED, notify);
    }
    socketId = -1;
    if (notify) {
        scheduleShortAccess();
        scheduleDataSession();
    }
}

int64_t VdeTerMac::nextSlot() const
{
    const auto slot = clock.slotAt(simTime());
    return slot + (clock.atSlot(slot) < simTime());
}

int VdeTerMac::getRacInterval(VdeTerMap map) const
{
    const auto board = getActiveBoard();
    const auto upper = usesDuplexAccess() && map == VdeTerMap::DEFAULT_UPPER;
    const auto configured = board == nullptr ? 0 : upper ? board->value.upperRacInterval : board->value.racInterval;
    const auto override = !upper && macOverride && macOverride->expiry > simTime() ? macOverride->selectionHexslots : 0;
    const auto interval = override == 0 ? configured : override;
    return interval == 0 ? defaultInterval : interval * VdeTerSlot::TDMA_CHANNELS;
}

int VdeTerMac::getShortDataLimit(VdeTerMap map) const
{
    if (usesAutonomousAccess())
        return 1;
    const auto upper = usesDuplexAccess() && map == VdeTerMap::DEFAULT_UPPER;
    if (!upper && macOverride && macOverride->expiry > simTime())
        return macOverride->shortDataLimit;
    const auto board = getActiveBoard();
    return board == nullptr ? 0 : upper ? board->value.upperShortDataLimit : board->value.shortDataLimit;
}

void VdeTerMac::updateMacOverride()
{
    const auto board = getActiveBoard();
    if (macOverride && (board == nullptr || std::get<0>(board->identity) != macOverride->controller ||
        !board->value.mobileTransmit || macOverride->expiry <= simTime()))
        macOverride.reset();
}

bool VdeTerMac::hasRacAllowance(int64_t slot, VdeTerMap map) const
{
    const auto frame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    const auto& count = racTxCount[bandIndex(map)];
    const auto sent = count.find(frame);
    const auto used = sent == count.end() ? 0u : sent->second;
    return used < static_cast<unsigned>(getShortDataLimit(map));
}

int VdeTerMac::getRacCandidateTier(int64_t slot, bool requireShortDataQuota, VdeTerMap map) const
{
    if (!canUseDataAccess(map) || !isRacOpportunity(slot, map) ||
        (requireShortDataQuota && !hasRacAllowance(slot, map)) || observedDataSlots[bandIndex(map)].count(slot))
        return 0;
    return coordinator->getTerCandidateTier(clock.atSlot(slot), clock.atSlot(slot + 1));
}

void VdeTerMac::completeRacAttempt(ShortRequest& request, int64_t next)
{
    racAttempt.reset();
    nextSearchSlot = next;
    if (request.accessRetries++ < maxRetries)
        return;
    const auto id = request.id;
    indicate(VDE_SEND, VDE_NO_ACCESS, request.socket, id);
    const auto found = std::find_if(shortQueue.begin(), shortQueue.end(), [id](const ShortRequest& item) { return item.id == id; });
    shortQueue.erase(found);
}

bool VdeTerMac::canSearch(const ShortRequest& request) const
{
    if (role == Role::SHIP && !canUseDataAccess(request.resource ? dataMap() : racMap(request.destination)))
        return false;
    if (request.resource)
        return !awaitingGrant && transmitSessions.empty() && !hasActiveReceiveSession() &&
            (!uplink || uplink->expiry <= VdeTerSlot::fromAbsoluteSlot(clock.slotAt(simTime())).frame);
    return !request.acknowledged || awaitingAck.count(request.destination) == 0;
}

void VdeTerMac::processShortRac(int64_t slot)
{
    const auto board = getSelectedBoard();
    if (!canUseDataAccess()) {
        racAttempt.reset();
        return;
    }
    auto selected = std::find_if(shortQueue.begin(), shortQueue.end(), [this](const ShortRequest& request) {
        return canSearch(request);
    });
    if (selected == shortQueue.end()) {
        racAttempt.reset();
        return;
    }
    const auto autonomous = usesAutonomousAccess();
    const auto identity = board == nullptr ? BoardKey{} : board->identity;
    const auto controller = std::get<0>(identity);
    const auto map = selected->resource ? dataMap() : racMap(selected->destination);
    if (!autonomous && selected->resource && !selected->transfer && selected->destination != controller) {
        indicate(VDE_SEND, VDE_INVALID_DATA, selected->socket, selected->id);
        shortQueue.erase(selected);
        racAttempt.reset();
        return;
    }
    if (racAttempt && (racAttempt->board != identity || racAttempt->requestId != selected->id))
        racAttempt.reset();
    const auto earliest = std::max(slot, nextSearchSlot);
    if (!racAttempt) {
        const auto end = earliest + getRacInterval(map);
        std::array<std::vector<int64_t>, 6> tiers;
        for (auto possible = earliest; possible < end; possible++)
            if (board == nullptr || clock.atSlot(possible) < board->expiry)
                tiers[getRacCandidateTier(possible, !selected->resource, map)].push_back(possible);
        std::vector<int64_t> candidates;
        for (size_t tier = 1; tier < tiers.size() && candidates.size() < minCandidates; tier++)
            candidates.insert(candidates.end(), tiers[tier].begin(), tiers[tier].end());
        const auto target = candidates.size() < minCandidates ? -1 : candidates[intuniform(0, candidates.size() - 1)];
        racAttempt = RacAttempt{selected->id, identity, earliest, end, target};
    }
    if (racAttempt->selected == -1) {
        if (slot >= racAttempt->end)
            completeRacAttempt(*selected, slot);
        return;
    }
    if (clock.atSlot(racAttempt->selected) > simTime())
        return;
    const auto finish = racAttempt->end;
    if (slot != racAttempt->selected || clock.atSlot(slot) != simTime() || getRacCandidateTier(slot, !selected->resource, map) == 0) {
        completeRacAttempt(*selected, std::max(slot + 1, finish));
        return;
    }
    Ptr<const VdeTerMessage> message;
    const char *name = nullptr;
    if (selected->resource) {
        auto request = makeShared<VdeTerResourceRequest>();
        request->setSourceId(stationId);
        request->setOriginalSourceId(stationId);
        request->setDestinationId(autonomous ? selected->destination : controller);
        request->setOriginalDestinationId(selected->destination);
        if (autonomous && selected->transfer && selected->destination == 0) {
            const auto assignment = selectAutonomousAssignment(0, slot, true);
            if (!assignment || !sendFrames({request, makeAutonomousGrant(*assignment)}, shortLinkId,
                dataFrequency(), "VDE-TER autonomous Message 90 and 4")) {
                completeRacAttempt(*selected, std::max(slot + 1, finish));
                return;
            }
            observeAssignment(*assignment, VdeTerSlot::fromAbsoluteSlot(slot).frame);
            auto pending = std::move(*selected);
            shortQueue.erase(selected);
            racAttempt.reset();
            nextSearchSlot = slot + 1;
            startTransmitSession(std::move(pending), *assignment);
            return;
        }
        message = request;
        name = "VDE-TER Message 90";
    }
    else {
        message = makeShortData(*selected);
        name = selected->acknowledged ? "VDE-TER Message 92" : "VDE-TER Message 93";
    }
    if (!sendFrame(message, shortLinkId, frequencyOf(map), name)) {
        completeRacAttempt(*selected, std::max(slot + 1, finish));
        return;
    }
    if (!selected->resource)
        racTxCount[bandIndex(map)][VdeTerSlot::fromAbsoluteSlot(slot).frame]++;
    const auto responder = selected->resource && !autonomous ? controller : selected->destination;
    const auto viaAsc = !autonomous && responder == controller;
    completeShortTransmission(selected, slot, responder, viaAsc ? VdeTerSlotFunction::ASC : VdeTerSlotFunction::RAC,
        viaAsc ? ascMap() : map);
    racAttempt.reset();
    nextSearchSlot = slot + 1;
}

void VdeTerMac::processAckReply(int64_t slot)
{
    const auto fromShip = role == Role::SHIP;
    for (auto it = ackReplies.begin(); it != ackReplies.end();) {
        if (it->end <= slot) {
            it = ackReplies.erase(it);
            continue;
        }
        if (slot < it->first || !matchesReplyResource(slot, fromShip ? VdeTerSlotFunction::RAC : VdeTerSlotFunction::ASC, it->map) ||
            (fromShip && slot != it->target)) {
            ++it;
            continue;
        }
        it->first = slot + 1;
        if (!observedDataSlots[bandIndex(it->map)].count(slot) && (!fromShip || getRacCandidateTier(slot, false, it->map) != 0)) {
            auto ack = makeShared<VdeTerAcknowledgment>();
            ack->setSourceId(stationId);
            ack->setDestinationId(it->destination);
            if (sendFrame(ack, shortLinkId, frequencyOf(it->map), "VDE-TER Message 13")) {
                ackReplies.erase(it);
                break;
            }
        }
        if (fromShip)
            it->target = selectRacReply(it->first, it->end, it->map);
        ++it;
    }
}

void VdeTerMac::processShortAccess()
{
    const auto now = simTime();
    const auto slot = clock.slotAt(now);
    const auto frame = VdeTerSlot::fromAbsoluteSlot(slot).frame;
    for (auto& count : racTxCount)
        count.erase(count.begin(), count.lower_bound(frame));
    const auto expired = [now](const ShortRequest& request) { return request.expiry != SIMTIME_ZERO && request.expiry <= now; };
    for (auto it = shortQueue.begin(); it != shortQueue.end();) {
        if (expired(*it)) {
            if (it->originalSource != 0)
                reportRelayOutcome(it->originalSource, it->destination, VDE_EXPIRED);
            else
                indicate(VDE_SEND, VDE_EXPIRED, it->socket, it->id);
            if (racAttempt && racAttempt->requestId == it->id)
                racAttempt.reset();
            it = shortQueue.erase(it);
        }
        else
            ++it;
    }
    for (auto it = awaitingAck.begin(); it != awaitingAck.end();) {
        auto& pending = it->second;
        auto& request = pending.request;
        if (expired(request) || pending.deadline <= now) {
            if (!expired(request) && request.dataRetries < maxRetries) {
                request.dataRetries++;
                shortQueue.push_front(std::move(request));
            }
            else
                indicate(VDE_SEND, expired(request) ? VDE_EXPIRED : VDE_NO_ACK, request.socket, request.id);
            it = awaitingAck.erase(it);
        }
        else
            ++it;
    }
    if (awaitingGrant) {
        auto& pending = *awaitingGrant;
        auto& request = pending.request;
        const auto access = canUseDataAccess();
        if (expired(request) || pending.deadline <= now || !access) {
            if (!expired(request) && access && request.dataRetries < maxRetries) {
                request.dataRetries++;
                shortQueue.push_front(std::move(request));
            }
            else
                indicate(VDE_SEND, expired(request) ? VDE_EXPIRED : (access ? VDE_NO_ALLOCATION : VDE_NO_ACCESS),
                    request.socket, request.id);
            awaitingGrant.reset();
        }
    }
    updateMacOverride();
    if (role == Role::SHIP) {
        if (canUseDataAccess() && clock.atSlot(slot) == now) {
            processAckReply(slot);
            if (usesAutonomousAccess())
                processAutonomousGrantReply(slot);
        }
        else if (!canUseDataAccess())
            ackReplies.clear();
        processShortRac(nextSlot());
    }
    else if (role == Role::SHORE && getActiveBoard() != nullptr && clock.atSlot(slot) == now) {
        processAckReply(slot);
        processResourceReply(slot);
        processDownlinkAccess(slot);
        processShoreShort(slot);
    }
    else if (role == Role::SHORE && getActiveBoard() == nullptr) {
        ackReplies.clear();
        resourceReplies.clear();
    }
    scheduleShortAccess();
}

void VdeTerMac::scheduleShortAccess()
{
    auto next = std::min(downlinkAccessWake(), shoreShortWake());
    for (const auto& request : shortQueue)
        if (request.expiry != SIMTIME_ZERO)
            next = std::min(next, request.expiry);
    for (const auto& entry : awaitingAck) {
        next = std::min(next, entry.second.deadline);
        if (entry.second.request.expiry != SIMTIME_ZERO)
            next = std::min(next, entry.second.request.expiry);
    }
    if (awaitingGrant) {
        const auto& pending = *awaitingGrant;
        next = std::min(next, canUseDataAccess() ? pending.deadline : simTime());
        if (pending.request.expiry != SIMTIME_ZERO)
            next = std::min(next, pending.request.expiry);
    }
    if (uplink && std::any_of(shortQueue.begin(), shortQueue.end(), [](const ShortRequest& request) { return request.resource; })) {
        const auto expiry = clock.atSlot(VdeTerSlot::toAbsoluteSlot(uplink->expiry, 0, 0));
        if (expiry > simTime())
            next = std::min(next, expiry);
    }
    if (macOverride)
        next = std::min(next, macOverride->expiry);
    if (role == Role::SHIP && canUseDataAccess() &&
        std::any_of(shortQueue.begin(), shortQueue.end(), [this](const ShortRequest& request) {
            return canSearch(request);
        })) {
        const auto target = racAttempt ? (racAttempt->selected == -1 ? racAttempt->end : racAttempt->selected) :
            std::max(nextSlot(), nextSearchSlot);
        next = std::min(next, clock.atSlot(target));
    }
    if (role == Role::SHORE) {
        for (const auto& reply : ackReplies) {
            auto candidate = std::max(nextSlot(), reply.first);
            while (candidate < reply.end &&
                getVdeTerOpportunity(ascMap(), candidate).function != VdeTerSlotFunction::ASC)
                candidate++;
            next = std::min(next, clock.atSlot(candidate));
        }
    }
    if (role == Role::SHIP)
        for (const auto& reply : ackReplies)
            next = std::min(next, clock.atSlot(reply.target));
    if (usesAutonomousAccess())
        for (const auto& reply : resourceReplies)
            next = std::min(next, clock.atSlot(reply.next));
    if (role == Role::SHORE)
        for (const auto& reply : resourceReplies) {
            auto candidate = std::max(nextSlot(), reply.next);
            while (candidate < reply.end &&
                getVdeTerOpportunity(ascMap(), candidate).function != VdeTerSlotFunction::ASC)
                candidate++;
            next = std::min(next, clock.atSlot(candidate));
        }
    if (next == SimTime::getMaxTime())
        cancelEvent(shortAccess);
    else
        rescheduleAt(std::max(next, simTime()), shortAccess);
}

void VdeTerMac::processServiceFrame(const Ptr<const VdeTerMessage>& message, const Packet& packet, VdeTerMap map)
{
    const auto timing = packet.getTag<SignalTimeInd>();
    const auto slot = clock.slotAt(timing->getStartTime());
    const auto function = getVdeTerOpportunity(map, slot).function;
    if (isRacOpportunity(slot, map) && role == Role::SHORE) {
        if (const auto data = dynamicPtrCast<const VdeTerShortData>(message))
            processShortData(data, packet, slot);
        else if (const auto request = dynamicPtrCast<const VdeTerResourceRequest>(message))
            processResourceRequest(*request, slot, timing->getStartTime());
        else if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message))
            processAck(*ack, slot, map);
    }
    else if (isRacOpportunity(slot, map) && role == Role::SHIP) {
        if (const auto announcement = dynamicPtrCast<const VdeTerResourceRequest>(message)) {
            if (usesAutonomousAccess())
                processAutonomousRequest(*announcement, slot, timing->getStartTime());
            else if (map == dataMap())
                observeBroadcastRequest(*announcement, slot);
        }
        else if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(message)) {
            if (usesAutonomousAccess())
                processAllocation(*grant, slot, map);
        }
        else if (const auto data = dynamicPtrCast<const VdeTerShortData>(message)) {
            if ((usesAutonomousAccess() || data->getSourceId() != accessController) && map == racMap(data->getSourceId()) &&
                (data->getDestinationId() == stationId || (usesAutonomousAccess() && data->getDestinationId() == 0)))
                processShortData(data, packet, slot);
        }
        else if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message))
            processAck(*ack, slot, map);
    }
    else if (function == VdeTerSlotFunction::ASC && role == Role::SHIP && map == ascMap() && !usesAutonomousAccess()) {
        if (const auto ack = dynamicPtrCast<const VdeTerAcknowledgment>(message))
            processAck(*ack, slot, map);
        else if (const auto control = dynamicPtrCast<const VdeTerMacControl>(message))
            processOverride(*control);
        else if (const auto grant = dynamicPtrCast<const VdeTerResourceAllocation>(message)) {
            if (!observeBroadcastGrant(*grant, slot) && !processDownlinkGrant(nullptr, *grant, slot))
                processAllocation(*grant, slot, map);
        }
        else if (const auto data = dynamicPtrCast<const VdeTerShortData>(message)) {
            const auto board = getActiveBoard();
            if (board != nullptr && data->getSourceId() == std::get<0>(board->identity))
                processShortData(data, packet, slot);
        }
    }
}

void VdeTerMac::processShortData(const Ptr<const VdeTerShortData>& message, const Packet& packet, int64_t slot)
{
    if ((getActiveBoard() == nullptr && !usesAutonomousAccess()) ||
        (message->getDestinationId() != stationId && message->getDestinationId() != 0))
        return;
    if (socketId >= 0 && gate("appOut")->isConnected()) {
        auto indication = new Packet(packet.getName(), message);
        indication->copyTags(packet);
        indication->addTagIfAbsent<SocketInd>()->setSocketId(socketId);
        send(indication, "appOut");
    }
    if (message->getMessageType() == 92) {
        const auto first = std::max(nextSlot(), slot + 1);
        const auto fromShip = role == Role::SHIP;
        const auto map = fromShip ? racMap(message->getSourceId()) : ascMap();
        const auto end = slot + 1 + getRacInterval(fromShip ? map : dataMap());
        if (first < end)
            ackReplies.push_back({message->getSourceId(), first, end, fromShip ? selectRacReply(first, end, map) : -1, map});
        scheduleShortAccess();
    }
}

void VdeTerMac::processAck(const VdeTerAcknowledgment& message, int64_t slot, VdeTerMap map)
{
    const auto entry = awaitingAck.find(message.getSourceId());
    if (entry == awaitingAck.end() || message.getDestinationId() != stationId)
        return;
    const auto& pending = entry->second;
    if (map != pending.responseMap || !matchesReplyResource(slot, pending.responseFunction, map) ||
        slot < pending.first || slot >= pending.end || simTime() > pending.deadline ||
        (pending.request.expiry != SIMTIME_ZERO && simTime() > pending.request.expiry))
        return;
    auto request = std::move(entry->second.request);
    awaitingAck.erase(entry);
    if ((message.getNackMask(2) & 1) == 0)
        indicate(VDE_SEND, VDE_SUCCESS, request.socket, request.id);
    else if (request.dataRetries < maxRetries) {
        request.dataRetries++;
        shortQueue.push_front(std::move(request));
    }
    else
        indicate(VDE_SEND, VDE_NO_ACK, request.socket, request.id);
    scheduleShortAccess();
}

void VdeTerMac::processOverride(const VdeTerMacControl& message)
{
    const auto board = getActiveBoard();
    if (board == nullptr || !board->value.mobileTransmit || std::get<0>(board->identity) != message.getSourceId())
        return;
    macOverride = MacOverride{message.getSourceId(), message.getRacInterval(), message.getShortDataLimit(),
        simTime() + SimTime(uniform(240, 480))};
    scheduleShortAccess();
}

void VdeTerMac::observeTerArrival(const physicallayer::IReception& reception)
{
    const auto receiver = reception.getReceiverRadio();
    const auto index = receiver == dataReceivers[0] ? 0 : receiver == dataReceivers[1] ? 1 : -1;
    if (index < 0 || (!usesDuplexAccess() && index != bandIndex(dataMap())))
        return;
    const auto analog = dynamic_cast<const physicallayer::ScalarReceptionAnalogModel *>(reception.getAnalogModel());
    if (analog == nullptr || analog->getCenterFrequency() != getVdeTerDataFrequency(index == 0 ? VdeTerLeg::LOWER : VdeTerLeg::UPPER) ||
        analog->getBandwidth() != units::values::Hz(100000) || analog->getPower() < detectionPower)
        return;
    const auto first = clock.slotAt(reception.getStartTime());
    const auto last = clock.slotAt(reception.getEndTime() - SimTime::fromRaw(1));
    auto& observed = observedDataSlots[index];
    observed.erase(observed.begin(), observed.lower_bound(first - VdeTerSlot::FRAME_SLOTS));
    for (auto slot = first; slot <= last; slot++)
        observed.insert(slot);
}

bool VdeTerMac::observesDataOccupancy(simtime_t start, simtime_t end) const
{
    if (!isUp() || start >= end)
        return false;
    return std::any_of(observedDataSlots.begin(), observedDataSlots.end(), [&](const auto& observed) {
        const auto slot = observed.lower_bound(clock.slotAt(start));
        return slot != observed.end() && *slot <= clock.slotAt(end - SimTime::fromRaw(1));
    });
}

bool VdeTerMac::protectsReply(simtime_t start, simtime_t end) const
{
    if (!isUp() || start >= end)
        return false;
    const auto duration = physicallayer::getVdesPhyMode(shortLinkId).getDuration() + arrivalMargin;
    const auto lower = clock.slotAt(start - duration);
    const auto upper = clock.slotAt(end - SimTime::fromRaw(1));
    for (const auto& session : transmitSessions) {
        if (session.second.grant.broadcast)
            continue;
        for (const auto& item : session.second.frames) {
            const auto reply = VdeTerSlot::toAbsoluteSlot(item.first, session.second.grant.tdmaChannel, 14);
            if (!item.second.checked && reply >= lower && reply <= upper && clock.atSlot(reply) + duration > start)
                return true;
        }
    }
    const auto protectedWindow = [&](const AckWait& pending) {
        for (auto slot = std::max(lower, pending.first); slot < std::min(upper + 1, pending.end); slot++)
            if (clock.atSlot(slot) + duration > start &&
                matchesReplyResource(slot, pending.responseFunction, pending.responseMap))
                return true;
        return false;
    };
    return (awaitingGrant && protectedWindow(*awaitingGrant)) ||
        std::any_of(awaitingAck.begin(), awaitingAck.end(), [&](const auto& entry) { return protectedWindow(entry.second); });
}

void VdeTerMac::receiveSignal(cComponent *, simsignal_t signal, cObject *value, cObject *)
{
    Enter_Method_Silent();
    if (!isUp())
        return;
    if (signal == physicallayer::IRadioMedium::signalArrivalStartedSignal)
        observeTerArrival(*check_and_cast<const physicallayer::IReception *>(value));
    else if (signal == transmissionEnded && unacknowledgedOnAir) {
        const auto& request = *unacknowledgedOnAir;
        indicate(VDE_SEND, VDE_SUCCESS, request.socket, request.id);
        unacknowledgedOnAir.reset();
        scheduleShortAccess();
    }
}

} // namespace inet::vdes::ter
