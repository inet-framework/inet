// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatMac.h"

#include <algorithm>

#include "inet/linklayer/vdes/ter/VdeTerUnsignedSegment.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::sat {

using namespace ter;

namespace {

using Function = VdeSatSlotFunction;
constexpr int firstDataChannel = 2;
constexpr int lastDataChannel = 7;
constexpr int uplinkMode = 21;
constexpr int downlinkMode = 25;

} // namespace

void VdeSatMac::submitSegment(const VdeServiceRequest& message, int socket)
{
    const auto id = message.getRequestId();
    const auto expiry = message.getExpiry();
    const auto size = message.getPayloadArraySize();
    const auto board = getActiveBoard();
    const auto source = message.getSourceId();
    const auto destination = message.getDestinationId();
    const auto reject = [=](VdeServiceResult result) { indicate(VDE_SEND, result, socket, id); };
    if (expiry < SIMTIME_ZERO || (!satellite && (destination == stationId || (source != 0 && source != stationId)))) {
        reject(VDE_INVALID_DATA);
        return;
    }
    if (expiry != SIMTIME_ZERO && expiry <= simTime()) {
        reject(VDE_EXPIRED);
        return;
    }
    if (!board || (!satellite && !racAllowed(20))) {
        reject(VDE_NO_ACCESS);
        return;
    }
    if (size > VdeTerUnsignedSegment::MAX_PAYLOAD_BYTES || (!satellite &&
            size + VdeTerUnsignedSegment::HEADER_BYTES > 1000u * board->value.start->getMaximumUplinkKilobytes())) {
        reject(VDE_FRAME_TOO_LONG);
        return;
    }
    if ((!satellite && pendingUplink) || hasAssociation(satellite ? destination : stationId)) {
        reject(VDE_NO_ALLOCATION);
        return;
    }
    std::vector<uint8_t> payload;
    payload.reserve(size);
    for (size_t i = 0; i < size; i++)
        payload.push_back(message.getPayload(i));
    auto encoded = VdeTerUnsignedSegment::encode(nextSegmentSequence, payload);
    nextSegmentSequence = (nextSegmentSequence + 1) % VdeTerUnsignedSegment::SEQUENCE_SPACE;
    VdeSatSegmentRequest request{id, socket, source == 0 ? stationId : source, destination,
        expiry == SIMTIME_ZERO ? SimTime::getMaxTime() : expiry, std::move(encoded)};
    if (!satellite) {
        pendingUplink = VdeSatPendingUplink{std::move(request)};
        queueUplinkRequest();
    }
    else {
        const auto sessionId = allocateSessionId(destination, true);
        if (!sessionId) {
            reject(VDE_NO_ALLOCATION);
            return;
        }
        VdeSatDataSession session{};
        session.key = {destination, *sessionId, true};
        session.request = std::move(request);
        session.retries = getAccessSettings().getFragmentRetries();
        session.downlinkMode = preferSharedDownlink && mapForBand(true) ? 28 : downlinkMode;
        const auto capacity = physicallayer::getVdesPhyMode(session.downlinkMode).informationBytes - 19;
        session.fragments.resize((session.request->segment.size() + capacity - 1) / capacity);
        auto& current = dataSessions.emplace(session.key, std::move(session)).first->second;
        const auto next = nextAsc(firstSlotAtOrAfter(simTime() + downlinkLead()));
        if (!next)
            finishData(current, VDE_NO_ALLOCATION);
        else if (destination != 0)
            queueDataPage(current, next->subframe);
        else if (!queueAllocation(current, next->subframe))
            finishData(current, VDE_NO_ALLOCATION);
    }
    serviceChanged();
}

void VdeSatMac::interruptData(bool notify, int socket)
{
    if (pendingUplink && (socket < 0 || pendingUplink->request.socket == socket)) {
        const auto& request = pendingUplink->request;
        if (notify)
            indicate(VDE_SEND, VDE_INTERRUPTED, request.socket, request.id);
        pendingUplink.reset();
        racQueue.erase(std::remove_if(racQueue.begin(), racQueue.end(), [](const auto& job) { return job.segment; }), racQueue.end());
    }
    for (auto it = dataSessions.begin(); it != dataSessions.end();) {
        const auto& session = it->second;
        if (socket < 0 || (session.request && session.request->socket == socket)) {
            if (session.request && notify)
                indicate(VDE_SEND, VDE_INTERRUPTED, session.request->socket, session.request->id);
            it = dataSessions.erase(it);
        }
        else
            ++it;
    }
    if (socket < 0)
        heldSessionIds.clear();
}

void VdeSatMac::queueUplinkRequest()
{
    const auto board = getActiveBoard();
    const auto maximum = board ? 1000u * board->value.start->getMaximumUplinkKilobytes() : 0;
    if (maximum == 0 || !racAllowed(20) || pendingUplink->solicitations >= 4 ||
        (pendingUplink->solicitations != 0 && racQuotaTime() > simTime())) {
        finishPendingUplink(VDE_NO_ALLOCATION);
        return;
    }
    const auto size = pendingUplink->request.segment.size();
    auto access = makeShared<VdeSatResourceRequest>();
    access->setShipId(stationId);
    access->setSatelliteId(board->value.start->getSatelliteId());
    access->setSizeBin((15 * size + maximum - 1) / maximum);
    RacJob job{access, std::numeric_limits<int64_t>::max(), pendingUplink->request.expiry, false};
    job.segment = true;
    racQueue.push_back(std::move(job));
}

void VdeSatMac::finishPendingUplink(VdeServiceResult result)
{
    if (!pendingUplink)
        return;
    const auto& request = pendingUplink->request;
    indicate(VDE_SEND, result, request.socket, request.id);
    pendingUplink.reset();
    racQueue.erase(std::remove_if(racQueue.begin(), racQueue.end(), [](const auto& job) { return job.segment; }), racQueue.end());
}

bool VdeSatMac::hasAssociation(uint32_t ship) const
{
    return std::any_of(dataSessions.begin(), dataSessions.end(), [ship](const auto& entry) {
        const auto& session = entry.second;
        return session.ship() == ship && !session.retired && !(session.delivered && !session.request);
    });
}

std::optional<uint8_t> VdeSatMac::allocateSessionId(uint32_t ship, bool downlink)
{
    for (int i = 0; i < 255; i++) {
        nextSessionId = nextSessionId % 255 + 1;
        const VdeSatDataSession::Key key{ship, nextSessionId, downlink};
        const auto held = heldSessionIds.find(key);
        if (!dataSessions.count(key) && (held == heldSessionIds.end() || held->second <= simTime()))
            return nextSessionId;
    }
    return std::nullopt;
}

bool VdeSatMac::isDataChannelFree(uint32_t ship, const VdeSatOpportunity& opportunity, bool downlink) const
{
    for (const auto& entry : dataSessions) {
        const auto& session = entry.second;
        const auto row = session.rows.find(opportunity.subframe);
        if (row == session.rows.end())
            continue;
        const auto& assigned = row->second.resource;
        const auto overlaps = opportunity.first < assigned.first + assigned.length &&
            assigned.first < opportunity.first + opportunity.length;
        if (session.ship() != ship && (overlaps ||
                (session.downlink() != downlink && (downlink ? opportunity.first >= assigned.first : opportunity.first <= assigned.first))))
            return false;
        if (session.ship() == ship && session.downlink() != downlink)
            return false;
    }
    return true;
}

bool VdeSatMac::queueAllocation(VdeSatDataSession& session, int64_t subframe)
{
    const auto& map = getSlotMap();
    const auto mode = session.downlink() ? session.downlinkMode : uplinkMode;
    const auto slots = physicallayer::getVdesPhyMode(mode).slots;
    if (!map.inSubframe(Function::ASC, subframe))
        return false;
    const auto existing = session.rows.find(subframe);
    const auto shared = session.downlink() ? mode == 28 : preferSharedUplink && mapForBand(true) != nullptr;
    for (auto index = firstDataChannel; index <= lastDataChannel; index++) {
        const auto channel = (session.downlink() ? index : lastDataChannel + firstDataChannel - index) + (shared ? 24 : 0);
        if (existing != session.rows.end() && existing->second.resource.logicalChannel != channel)
            continue;
        const auto block = dataResource(subframe, channel);
        if (!block || block->length < slots || !isDataChannelFree(session.ship(), *block, session.downlink()))
            continue;
        auto grant = makeShared<VdeSatAllocation>();
        grant->setShips(0, session.ship());
        grant->setChannels(0, channel);
        grant->setLinkIds(0, mode);
        grant->setSessions(0, session.id());
        for (size_t i = 1; i < grant->getChannelsArraySize(); i++)
            grant->setChannels(i, 255);
        ascQueue.push_back({grant, subframe, subframe, deadline(Function::ASC, subframe), 1, false});
        installDataRow(session, *block, mode, false);
        return true;
    }
    return false;
}

void VdeSatMac::queueDataPage(VdeSatDataSession& session, int64_t first)
{
    auto page = makeShared<VdeSatPage>();
    page->setShips(0, session.ship());
    ascQueue.push_back({page, first, std::numeric_limits<int64_t>::max(), session.request->expiry, 2, false});
}

void VdeSatMac::installDataRow(VdeSatDataSession& session, const VdeSatOpportunity& opportunity, uint8_t mode, bool advertised)
{
    const auto count = opportunity.length / physicallayer::getVdesPhyMode(mode).slots;
    VdeSatDataSession::Row row{opportunity, mode, advertised, false, false, 0,
        std::vector<int>(count, -1), std::vector<bool>(count)};
    auto insertion = session.rows.try_emplace(opportunity.subframe, std::move(row));
    if (advertised && insertion.first->second.resource.logicalChannel == opportunity.logicalChannel)
        insertion.first->second.advertised = true;
    if (satellite && advertised)
        heldSessionIds.insert_or_assign(session.key, retirementDeadline(session));
}

void VdeSatMac::dataControlSent(const VdeSatMessage& message, int64_t subframe)
{
    if (message.getMessageType() == 20) {
        if (pendingUplink) {
            pendingUplink->solicitations++;
            pendingUplink->grantSubframe = subframe + 1;
            pendingUplink->deadline = deadline(Function::ASC, subframe + 1);
        }
    }
    else if (const auto allocation = dynamic_cast<const VdeSatAllocation *>(&message)) {
        const VdeSatDataSession::Key key{allocation->getShips(0), allocation->getSessions(0), isDownlinkMode(allocation->getLinkIds(0))};
        const auto session = dataSessions.find(key);
        const auto block = dataResource(subframe, allocation->getChannels(0));
        if (session != dataSessions.end() && block)
            installDataRow(session->second, *block, allocation->getLinkIds(0), true);
    }
    else if (const auto page = dynamic_cast<const VdeSatPage *>(&message)) {
        const auto ship = page->getShips(0);
        for (auto& entry : dataSessions) {
            auto& session = entry.second;
            if (session.ship() == ship && session.downlink() && session.request && session.rows.empty()) {
                session.pagesSent++;
                session.pagedSubframe = subframe;
                session.pageDeadline = deadline(Function::RAC, subframe + 1);
                break;
            }
        }
    }
    else if (const auto ack = dynamic_cast<const VdeSatUplinkAck *>(&message)) {
        const auto found = dataSessions.find({ack->getShipId(), ack->getSessionId(), false});
        if (found == dataSessions.end())
            return;
        auto& session = found->second;
        const auto previous = session.rows.find(subframe - 1);
        if (previous == session.rows.end())
            return;
        if (ack->getRenewal() == 0) {
            session.rows.erase(session.rows.lower_bound(subframe), session.rows.end());
            session.retired = true;
            session.retireAt = retirementDeadline(session);
        }
        else {
            for (int i = 0; i < ack->getRenewal(); i++) {
                const auto block = dataResource(subframe + i, previous->second.resource.logicalChannel);
                if (block)
                    installDataRow(session, *block, uplinkMode, true);
            }
        }
    }
}

bool VdeSatMac::handleDataControl(const Ptr<const VdeSatMessage>& message, const VdeSatOpportunity& opportunity, int64_t slot)
{
    const auto board = getActiveBoard();
    const auto frame = opportunity.subframe;
    const auto type = message->getMessageType();
    if (type != 12 && type != 13 && type != 20 && type != 21 && type != 29)
        return false;
    if (!board)
        return type != 21;
    const auto satelliteId = board->value.start->getSatelliteId();
    if (const auto request = dynamicPtrCast<const VdeSatResourceRequest>(message)) {
        if (opportunity.function != Function::RAC || !racAllowed(20) || request->getSatelliteId() != satelliteId)
            return true;
        const auto ship = request->getShipId();
        if (hasAssociation(ship)) {
            for (auto& entry : dataSessions) {
                auto& session = entry.second;
                if (session.ship() == ship && !session.downlink() && !session.retired && !session.endpoints) {
                    queueAllocation(session, frame + 1);
                    serviceChanged();
                    break;
                }
            }
            return true;
        }
        const auto id = allocateSessionId(ship, false);
        if (id) {
            const auto maximum = 1000u * board->value.start->getMaximumUplinkKilobytes();
            VdeSatDataSession session{};
            session.key = {ship, *id, false};
            session.estimatedBytes = (std::max(1, int(request->getSizeBin())) * maximum + 14) / 15;
            session.retries = getAccessSettings().getFragmentRetries();
            const auto it = dataSessions.emplace(session.key, std::move(session)).first;
            if (!queueAllocation(it->second, frame + 1))
                dataSessions.erase(it);
        }
    }
    else if (const auto reply = dynamicPtrCast<const VdeSatPageResponse>(message)) {
        if (opportunity.function != Function::RAC || !racAllowed(21))
            return false;
        auto matched = false;
        for (auto& entry : dataSessions) {
            auto& session = entry.second;
            if (session.ship() == reply->getShipId() && session.downlink() && session.pagedSubframe &&
                *session.pagedSubframe <= frame && frame <= *session.pagedSubframe + 1 && simTime() <= session.pageDeadline) {
                matched = true;
                session.pagedSubframe.reset();
                if (!queueAllocation(session, frame + 1))
                    finishData(session, VDE_NO_ALLOCATION);
                break;
            }
        }
        if (!matched)
            return false;
    }
    else if (const auto grant = dynamicPtrCast<const VdeSatAllocation>(message)) {
        for (size_t i = 0; i < grant->getShipsArraySize(); i++) {
            const auto mode = grant->getLinkIds(i);
            const auto id = grant->getSessions(i);
            const auto ship = grant->getShips(i);
            const auto channel = grant->getChannels(i);
            if (id == 0 || (mode != uplinkMode && !isDownlinkMode(mode)) ||
                (isDownlinkMode(mode) && (mode == 28) != isSharedChannel(channel)))
                continue;
            const auto downlink = isDownlinkMode(mode);
            const auto block = dataResource(frame, channel);
            if (!block || block->length < physicallayer::getVdesPhyMode(mode).slots)
                continue;
            const VdeSatDataSession::Key key{ship, id, downlink};
            for (auto& entry : dataSessions) {
                auto& old = entry.second;
                const auto row = old.rows.find(frame);
                if (row != old.rows.end() && row->second.resource.logicalChannel == channel && old.key != key) {
                    old.rows.erase(old.rows.lower_bound(frame), old.rows.end());
                    finishData(old, VDE_NO_ALLOCATION);
                }
            }
            if (ship != stationId && (ship != 0 || !downlink))
                continue;
            auto current = dataSessions.find(key);
            if (current == dataSessions.end()) {
                if (hasAssociation(stationId) || hasAssociation(0) || (!downlink &&
                    (!pendingUplink || pendingUplink->grantSubframe != frame || simTime() > pendingUplink->deadline)))
                    continue;
                VdeSatDataSession session{};
                session.key = key;
                session.retries = getAccessSettings().getFragmentRetries();
                if (downlink)
                    session.downlinkMode = mode;
                if (!downlink) {
                    session.request = std::move(pendingUplink->request);
                    pendingUplink.reset();
                    const auto capacity = physicallayer::getVdesPhyMode(mode).informationBytes - 19;
                    session.fragments.resize((session.request->segment.size() + capacity - 1) / capacity);
                }
                current = dataSessions.emplace(key, std::move(session)).first;
            }
            auto& session = current->second;
            if ((!downlink && session.retired) || (downlink && session.downlinkMode != mode))
                continue;
            if (const auto old = session.rows.find(frame); old != session.rows.end() && old->second.resource.logicalChannel != channel)
                session.rows.erase(old);
            installDataRow(session, *block, mode, true);
        }
    }
    else if (const auto ack = dynamicPtrCast<const VdeSatUplinkAck>(message)) {
        const auto session = dataSessions.find({ack->getShipId(), ack->getSessionId(), false});
        if (ack->getSatelliteId() == satelliteId && ack->getShipId() == stationId && session != dataSessions.end())
            applyUplinkAck(session->second, *ack, frame);
    }
    else if (const auto ack = dynamicPtrCast<const VdeSatDownlinkAck>(message)) {
        if (opportunity.function != Function::DSCH || ack->getSatelliteId() != satelliteId)
            return true;
        for (auto& entry : dataSessions) {
            auto& session = entry.second;
            const auto row = session.rows.find(frame);
            if (session.ship() == ack->getShipId() && session.downlink() && session.request &&
                row != session.rows.end() && row->second.advertised && slot == downlinkAckSlot(row->second) &&
                isSharedChannel(row->second.resource.logicalChannel) == isSharedChannel(opportunity.logicalChannel)) {
                applyDownlinkAck(session, *ack, frame);
                break;
            }
        }
    }
    serviceChanged();
    return true;
}

} // namespace inet::vdes::sat
