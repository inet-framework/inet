// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatMac.h"

#include <algorithm>

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/socket/SocketTag_m.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::sat {

using namespace ter;

namespace {

using Function = VdeSatSlotFunction;
using Service = physicallayer::IVdesOwnTransmissionState::Service;
constexpr int racSlots = 5;
constexpr int ascSlots = 15;
constexpr int maximumRacAttempts = 4;
constexpr int maximumPages = 2;
constexpr int quotaSeconds = 15 * 60;

template<typename T>
VdeSatMac::BoardKey boardKey(const T& message)
{
    return {message.getSatelliteId(), message.getPrimaryNetworkId(), message.getRoamingNetworkId(), message.getVersion()};
}

} // namespace

void VdeSatMac::indicate(VdeServiceOperation operation, VdeServiceResult result, int socket, uint64_t id)
{
    if (socket < 0 || !gate("appOut")->isConnected())
        return;
    auto indication = new VdeServiceIndication("VDE-SAT service outcome");
    indication->setOperation(operation);
    indication->setResult(result);
    indication->setRequestId(id);
    indication->addTag<SocketInd>()->setSocketId(socket);
    indication->addTag<PacketProtocolTag>()->setProtocol(&vdeSatProtocol);
    send(indication, "appOut");
}

void VdeSatMac::handleApplication(VdeServiceRequest *message)
{
    const std::unique_ptr<VdeServiceRequest> owned(message);
    const auto socket = message->getTag<SocketReq>()->getSocketId();
    const auto operation = message->getOperation();
    const auto id = message->getRequestId();
    if (operation == VDE_BIND) {
        const auto result = socketId < 0 ? VDE_SUCCESS : VDE_ALREADY_BOUND;
        if (result == VDE_SUCCESS)
            socketId = socket;
        indicate(operation, result, socket);
        return;
    }
    if (socket != socketId) {
        indicate(operation, VDE_NOT_BOUND, socket, id);
        return;
    }
    if (operation == VDE_CLOSE) {
        interruptData(true, socket);
        if (shortActive)
            finishShortRequest(VDE_INTERRUPTED);
        for (const auto& request : shortQueue)
            indicate(VDE_SEND, VDE_INTERRUPTED, request.socket, request.id);
        shortQueue.clear();
        socketId = -1;
        indicate(VDE_CLOSE, VDE_SUCCESS, socket);
        serviceChanged();
        return;
    }
    if (operation == VDE_SEND && message->getMode() == VDE_ALLOCATED_SEGMENT) {
        submitSegment(*message, socket);
        return;
    }
    const auto destination = message->getDestinationId();
    const auto source = message->getSourceId();
    const auto mode = message->getMode();
    const auto paging = mode == VDE_SATELLITE_PAGE;
    const auto acknowledged = mode == VDE_SHORT_ACKNOWLEDGED;
    const auto size = message->getPayloadArraySize();
    const auto expiry = message->getExpiry();
    const auto duplicate = (shortActive && shortActive->id == id) ||
        std::any_of(shortQueue.begin(), shortQueue.end(), [id](const auto& request) { return request.id == id; });
    const auto reject = [=](VdeServiceResult result) { indicate(VDE_SEND, result, socket, id); };
    if (operation != VDE_SEND || duplicate || expiry < SIMTIME_ZERO ||
        (paging ? !satellite || size != 0 : !acknowledged && mode != VDE_SHORT_UNACKNOWLEDGED) ||
        (satellite ? destination == 0 : destination == stationId || (source != 0 && source != stationId) || size == 0)) {
        reject(VDE_INVALID_DATA);
        return;
    }
    if (size > (satellite ? 23u : 1u)) {
        reject(VDE_FRAME_TOO_LONG);
        return;
    }
    if (expiry != SIMTIME_ZERO && expiry <= simTime()) {
        reject(VDE_EXPIRED);
        return;
    }
    const auto board = getActiveBoard();
    if (!board) {
        reject(VDE_NO_ACCESS);
        return;
    }
    auto value = Ptr<const VdeSatMessage>();
    if (paging) {
        auto page = makeShared<VdeSatPage>();
        page->setShips(0, destination);
        value = page;
    }
    else if (satellite) {
        auto data = makeShared<VdeSatShortDownlink>();
        data->setMessageType(acknowledged ? 14 : 16);
        data->setSatelliteId(board->value.start->getSatelliteId());
        data->setSourceId(source == 0 ? stationId : source);
        data->setShipId(destination);
        data->setPayloadArraySize(size);
        data->setChunkLength(B(12 + size));
        for (size_t i = 0; i < size; i++)
            data->setPayload(i, message->getPayload(i));
        value = data;
    }
    else {
        auto data = makeShared<VdeSatShortUplink>();
        data->setMessageType(acknowledged ? 33 : 23);
        data->setSourceId(stationId);
        data->setDestinationId(destination);
        data->setData(message->getPayload(0));
        value = data;
    }
    shortQueue.push_back({id, socket, destination, mode, expiry == SIMTIME_ZERO ? SimTime::getMaxTime() : expiry, value});
    serviceChanged();
}

void VdeSatMac::deliverShort(uint32_t source, uint32_t destination, uint8_t satelliteId, const std::vector<uint8_t>& payload)
{
    if (socketId < 0 || !gate("appOut")->isConnected())
        return;
    auto value = makeShared<VdeSatShortDelivery>();
    value->setSourceId(source);
    value->setDestinationId(destination);
    value->setSatelliteId(satelliteId);
    value->setChunkLength(B(payload.size() + 9));
    value->setPayloadArraySize(payload.size());
    for (size_t i = 0; i < payload.size(); i++)
        value->setPayload(i, payload[i]);
    auto packet = new Packet("VDE-SAT short data indication", value);
    packet->addTag<SocketInd>()->setSocketId(socketId);
    packet->addTag<PacketProtocolTag>()->setProtocol(&vdeSatProtocol);
    send(packet, "appOut");
}

void VdeSatMac::resetService()
{
    const auto interrupted = shortQueue.size() + (shortActive ? 1 : 0);
    if (interrupted)
        emit(registerSignal("serviceInterrupted"), static_cast<intval_t>(interrupted));
    interruptData(false);
    shortQueue.clear();
    shortActive.reset();
    response.reset();
    completion.reset();
    serviceBoard.reset();
    ascQueue.clear();
    racQueue.clear();
    socketId = -1;
    nextAscSlot = 0;
}

void VdeSatMac::serviceChanged()
{
    rescheduleAt(simTime(), serviceTimer);
}

void VdeSatMac::runService()
{
    const auto board = getActiveBoard();
    const auto key = board ? std::optional<BoardKey>(boardKey(*board->value.start)) : std::nullopt;
    if (key != serviceBoard) {
        if (serviceBoard) {
            racQueue.clear();
            ascQueue.clear();
            response.reset();
            interruptData(true);
            if (shortActive && !completion)
                completion = VDE_INTERRUPTED;
        }
        serviceBoard = key;
    }
    if (shortActive && completion && rfCompleted)
        finishShortRequest(*completion);
    if (shortActive && !completion && shortActive->expiry <= simTime())
        finishShortRequest(VDE_EXPIRED);
    if (response && response->deadline <= simTime()) {
        response.reset();
        if (shortActive->mode == VDE_SATELLITE_PAGE && pagesSent < maximumPages)
            schedulePage();
        else
            finishShortRequest(VDE_NO_ACK);
    }
    for (auto it = shortQueue.begin(); it != shortQueue.end();) {
        if (it->expiry <= simTime() || !board) {
            indicate(VDE_SEND, it->expiry <= simTime() ? VDE_EXPIRED : VDE_NO_ACCESS, it->socket, it->id);
            it = shortQueue.erase(it);
        }
        else
            ++it;
    }
    if (board)
        while (!shortActive && !shortQueue.empty())
            startShortRequest();

    auto wake = processData();
    if (board)
        wake = std::min(wake, satellite ? processAsc() : processRac());
    wake = std::min(wake, dataWake());
    if (shortActive && !completion)
        wake = std::min(wake, shortActive->expiry);
    if (!shortActive && !shortQueue.empty())
        wake = simTime();
    if (response)
        wake = std::min(wake, response->deadline);
    for (const auto& request : shortQueue)
        wake = std::min(wake, request.expiry);
    if (wake == SimTime::getMaxTime())
        cancelEvent(serviceTimer);
    else
        rescheduleAt(std::max(wake, simTime()), serviceTimer);
}

void VdeSatMac::startShortRequest()
{
    shortActive = std::move(shortQueue.front());
    shortQueue.pop_front();
    const auto type = shortActive->message->getMessageType();
    const auto unbounded = std::numeric_limits<int64_t>::max();
    if (!satellite) {
        if (!racAllowed(type)) {
            finishShortRequest(VDE_NO_ACCESS);
            return;
        }
        racQueue.push_back({shortActive->message, unbounded, shortActive->expiry, true});
    }
    else if (type == 11) {
        pagesSent = 0;
        schedulePage();
    }
    else {
        if (type == 14 && !racAllowed(36)) {
            finishShortRequest(VDE_NO_ACCESS);
            return;
        }
        ascQueue.push_back({shortActive->message, 0, unbounded, shortActive->expiry, 3, true});
    }
}

void VdeSatMac::finishShortRequest(VdeServiceResult result)
{
    indicate(VDE_SEND, result, shortActive->socket, shortActive->id);
    shortActive.reset();
    response.reset();
    completion.reset();
    racQueue.erase(std::remove_if(racQueue.begin(), racQueue.end(), [](const auto& job) { return job.application; }), racQueue.end());
    ascQueue.erase(std::remove_if(ascQueue.begin(), ascQueue.end(), [](const auto& job) { return job.application; }), ascQueue.end());
}

void VdeSatMac::beginResponse(uint8_t type, Function function, int64_t first, int64_t last)
{
    auto end = deadline(function, last);
    if (end == SIMTIME_ZERO && first != last)
        end = deadline(function, first);
    response = ResponseWait{type, first, last, std::max(end, simTime())};
}

bool VdeSatMac::matchesResponse(uint8_t type, int64_t subframe) const
{
    const auto board = getActiveBoard();
    return board && serviceBoard == boardKey(*board->value.start) && response && response->expectedType == type &&
        response->firstSubframe <= subframe && subframe <= response->lastSubframe && simTime() <= response->deadline;
}

void VdeSatMac::afterShortTransmission(uint8_t type, int64_t subframe)
{
    switch (type) {
        case 11:
            pagesSent++;
            beginResponse(21, Function::RAC, subframe, subframe + 1);
            break;
        case 14:
            beginResponse(36, Function::RAC, subframe, subframe + 1);
            break;
        case 33:
            beginResponse(34, Function::ASC, subframe + 1, subframe + 1);
            break;
        default:
            completion = VDE_SUCCESS;
            break;
    }
}

void VdeSatMac::processServiceMessage(const Ptr<const VdeSatMessage>& message, const VdeSatOpportunity& opportunity)
{
    const auto board = getActiveBoard();
    if (!board)
        return;
    const auto satelliteId = board->value.start->getSatelliteId();
    const auto type = message->getMessageType();
    const auto subframe = opportunity.subframe;
    if (const auto ack = dynamicPtrCast<const VdeSatShortAck>(message)) {
        if (ack->getSatelliteId() != satelliteId || !matchesResponse(type, subframe))
            return;
        const auto ship = satellite ? shortActive->destination : stationId;
        for (int i = 0; i < (type == 34 ? 6 : 1); i++) {
            if (ack->getShips(i) == ship) {
                finishShortRequest(ack->getNack(i) ? VDE_NO_ACK : VDE_SUCCESS);
                serviceChanged();
                return;
            }
        }
    }
    else if (const auto data = dynamicPtrCast<const VdeSatShortUplink>(message)) {
        if (!racAllowed(type))
            return;
        deliverShort(data->getSourceId(), data->getDestinationId(), satelliteId, {data->getData()});
        if (type == 33)
            queueShortAck(34, data->getSourceId(), subframe + 1);
    }
    else if (const auto data = dynamicPtrCast<const VdeSatShortDownlink>(message)) {
        if (data->getSatelliteId() != satelliteId || data->getShipId() != stationId)
            return;
        std::vector<uint8_t> payload;
        for (size_t i = 0; i < data->getPayloadArraySize(); i++)
            payload.push_back(data->getPayload(i));
        deliverShort(data->getSourceId(), stationId, satelliteId, payload);
        if (type == 14)
            queueShortAck(36, stationId, subframe);
    }
    else if (const auto page = dynamicPtrCast<const VdeSatPage>(message)) {
        if (!racAllowed(21))
            return;
        for (size_t i = 0; i < page->getShipsArraySize(); i++) {
            if (page->getShips(i) == stationId) {
                auto reply = makeShared<VdeSatPageResponse>();
                reply->setShipId(stationId);
                racQueue.push_back({reply, subframe + 1, deadline(Function::RAC, subframe + 1), false});
                serviceChanged();
                return;
            }
        }
    }
    else if (const auto reply = dynamicPtrCast<const VdeSatPageResponse>(message)) {
        if (racAllowed(21) && matchesResponse(21, subframe) && reply->getShipId() == shortActive->destination) {
            finishShortRequest(VDE_SUCCESS);
            serviceChanged();
        }
    }
}

void VdeSatMac::queueShortAck(uint8_t type, uint32_t ship, int64_t subframe)
{
    if (type == 36 && !racAllowed(type))
        return;
    auto ack = makeShared<VdeSatShortAck>();
    ack->setMessageType(type);
    ack->setChunkLength(B(type == 34 ? 34 : 7));
    ack->setSatelliteId(getActiveBoard()->value.start->getSatelliteId());
    ack->setShips(0, ship);
    if (type == 34)
        ascQueue.push_back({ack, subframe, subframe, deadline(Function::ASC, subframe), 0, false});
    else
        racQueue.push_back({ack, subframe + 1, deadline(Function::RAC, subframe + 1), false});
    serviceChanged();
}

void VdeSatMac::schedulePage()
{
    ascQueue.push_back({shortActive->message, 0, std::numeric_limits<int64_t>::max(), shortActive->expiry, 2, true});
}

bool VdeSatMac::racAllowed(uint8_t type) const
{
    const auto& control = getAccessSettings();
    if (control.getNetworkStatus() == 2)
        return false;
    const auto category = control.getAccessClass();
    const auto shortData = type == 23 || type == 33 || type == 36;
    return category == 0 || (category == 1 && !shortData) || (category == 2 && shortData);
}

simtime_t VdeSatMac::racQuotaTime() const
{
    const auto quota = getAccessSettings().getRacLimit();
    if (quota == 0)
        return SimTime::getMaxTime();
    if (racHistory.size() < quota)
        return simTime();
    return std::max(simTime(), racHistory[racHistory.size() - quota] + SimTime(quotaSeconds));
}

int64_t VdeSatMac::firstSlotAtOrAfter(simtime_t time) const
{
    const auto slot = clock.slotAt(time);
    return slot + (clock.atSlot(slot) < time);
}

simtime_t VdeSatMac::deadline(Function function, int64_t subframe) const
{
    const auto block = getSlotMap().inSubframe(function, subframe);
    const auto stride = function == Function::ASC ? ascSlots : racSlots;
    if (!block || block->length < stride)
        return SIMTIME_ZERO;
    const auto final = block->first + (block->length / stride - 1) * stride;
    const auto& mode = physicallayer::getVdesPhyMode(function == Function::ASC ? 32 : 20);
    return clock.atSlot(final) + mode.getDuration() + maximumArrivalDelay() -
        (function == Function::ASC ? downlinkLead() : SIMTIME_ZERO);
}

simtime_t VdeSatMac::processRac()
{
    const auto none = SimTime::getMaxTime();
    const auto now = simTime();
    while (!racHistory.empty() && racHistory.front() + SimTime(quotaSeconds) <= now)
        racHistory.pop_front();
    while (!racQueue.empty()) {
        auto& job = racQueue.front();
        const auto type = job.message->getMessageType();
        const auto quotaTime = racQuotaTime();
        if (job.expiry <= now || !racAllowed(type) || quotaTime >= job.expiry || job.attempts >= maximumRacAttempts) {
            const auto application = job.application;
            const auto segment = job.segment;
            racQueue.pop_front();
            if (application)
                finishShortRequest(VDE_NO_ACCESS);
            if (segment)
                finishPendingUplink(VDE_NO_ACCESS);
            continue;
        }
        const auto& map = getSlotMap();
        const auto first = std::max(job.retryAt, firstSlotAtOrAfter(std::max(quotaTime, txBusyUntil)));
        const auto expiry = std::min(job.expiry, getActiveBoard()->expiry);
        const auto eligible = [&](int64_t slot) {
            const auto begin = clock.atSlot(slot);
            const auto end = clock.atSlot(slot + racSlots);
            return map.fits(slot, racSlots, Function::RAC) && map.subframeAt(slot) <= job.lastSubframe &&
                begin < expiry && (!coordinator || coordinator->canAccess(Service::SAT, begin, end));
        };
        if (!job.selected) {
            const auto window = map.racStarts(first, getAccessSettings().getSelectionInterval());
            if (window.empty() || clock.atSlot(window.front()) >= expiry || map.subframeAt(window.front()) > job.lastSubframe) {
                job.attempts = maximumRacAttempts;
                continue;
            }
            std::vector<int64_t> candidates;
            std::copy_if(window.begin(), window.end(), std::back_inserter(candidates), eligible);
            job.retryAt = window.back() + 1;
            if (candidates.empty()) {
                job.attempts++;
                if (job.attempts < maximumRacAttempts)
                    return clock.atSlot(job.retryAt);
                continue;
            }
            job.selected = candidates[intuniform(0, static_cast<int>(candidates.size()) - 1)];
        }
        const auto slot = *job.selected;
        if (clock.atSlot(slot) > now)
            return std::min(job.expiry, clock.atSlot(slot));
        if (clock.atSlot(slot) != now || quotaTime > now || now < txBusyUntil || !eligible(slot) ||
            !transmitFrame(job.message, 20, "VDE-SAT RAC")) {
            job.selected.reset();
            job.attempts++;
            if (job.attempts < maximumRacAttempts)
                return std::max(clock.atSlot(job.retryAt), now);
            continue;
        }
        const auto application = job.application;
        const auto segment = job.segment;
        const auto message = job.message;
        racHistory.push_back(now);
        racQueue.pop_front();
        if (application)
            afterShortTransmission(type, map.subframeAt(slot));
        if (segment)
            dataControlSent(*message, map.subframeAt(slot));
    }
    return none;
}

std::optional<VdeSatOpportunity> VdeSatMac::nextAsc(int64_t first) const
{
    const auto& map = getSlotMap();
    const auto searchLimit = first + VdesSlotClock::SLOTS_PER_MINUTE;
    auto block = map.next(Function::ASC, first);
    while (block && block->first < searchLimit) {
        const auto offset = std::max(int64_t(0), first - block->first);
        const auto slot = block->first + ((offset + ascSlots - 1) / ascSlots) * ascSlots;
        if (slot + ascSlots <= block->first + block->length)
            return VdeSatOpportunity{slot, ascSlots, block->logicalChannel, block->subframe, block->function};
        block = map.next(Function::ASC, block->first + block->length);
    }
    return std::nullopt;
}

simtime_t VdeSatMac::processAsc()
{
    const auto none = SimTime::getMaxTime();
    const auto now = simTime();
    const auto opportunity = nextAsc(std::max(nextAscSlot, firstSlotAtOrAfter(now + downlinkLead())));
    const auto controlEligible = [&](const ConfiguredControl& control) {
        return !control.sent && std::any_of(advertisements.begin(), advertisements.end(), [&](const auto& entry) {
            return entry.transmitted && entry.board.expiry > now && boardKey(*entry.board.value.start) == boardKey(*control.value);
        });
    };
    auto update = std::find_if(configuredControls.begin(), configuredControls.end(), controlEligible);
    if (!opportunity)
        return none;
    const auto subframe = opportunity->subframe;
    const auto missed = [=](const AscJob& job) { return job.lastSubframe < subframe || job.expiry <= now; };
    const auto appMissed = std::any_of(ascQueue.begin(), ascQueue.end(), [&](const auto& job) { return job.application && missed(job); });
    ascQueue.erase(std::remove_if(ascQueue.begin(), ascQueue.end(), missed), ascQueue.end());
    if (appMissed) {
        finishShortRequest(VDE_NO_ACCESS);
        return now;
    }
    if (ascQueue.empty() && update == configuredControls.end())
        return none;
    const auto start = clock.atSlot(opportunity->first) - downlinkLead();
    if (update != configuredControls.end() && ascQueue.empty() && update->due > start)
        return update->due;
    if (start > now)
        return start;
    auto selected = ascQueue.end();
    for (auto it = ascQueue.begin(); it != ascQueue.end(); it++)
        if (it->firstSubframe <= subframe &&
            (selected == ascQueue.end() || std::tie(it->lastSubframe, it->priority) < std::tie(selected->lastSubframe, selected->priority)))
            selected = it;
    nextAscSlot = opportunity->first + ascSlots;
    if (update != configuredControls.end() && update->due <= now) {
        if (transmitFrame(update->value, 32, "VDE-SAT MAC control")) {
            update->sent = true;
            settings.insert_or_assign(boardKey(*update->value), update->value);
        }
    }
    else if (selected != ascQueue.end()) {
        const auto type = selected->message->getMessageType();
        const auto application = selected->application;
        if (type == 14 && !racAllowed(36)) {
            finishShortRequest(VDE_NO_ACCESS);
            return now;
        }
        if (transmitFrame(selected->message, 32, "VDE-SAT ASC")) {
            const auto message = selected->message;
            ascQueue.erase(selected);
            if (application)
                afterShortTransmission(type, subframe);
            else
                dataControlSent(*message, subframe);
        }
    }
    return ascQueue.empty() && std::none_of(configuredControls.begin(), configuredControls.end(), controlEligible) ?
        none : std::max(now, clock.atSlot(nextAscSlot) - downlinkLead());
}

} // namespace inet::vdes::sat
