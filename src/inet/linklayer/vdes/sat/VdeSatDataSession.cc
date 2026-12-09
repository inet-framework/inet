// SPDX-License-Identifier: LGPL-3.0-or-later

#include "inet/linklayer/vdes/sat/VdeSatMac.h"

#include <algorithm>

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/socket/SocketTag_m.h"
#include "inet/linklayer/vdes/VdesTransmissionCoordinator.h"
#include "inet/linklayer/vdes/sat/VdeSatFrameCodec.h"
#include "inet/linklayer/vdes/ter/VdeTerDataFragment_m.h"
#include "inet/linklayer/vdes/ter/VdeTerUnsignedSegment.h"
#include "inet/physicallayer/wireless/vdes/VdesPhyMode.h"

namespace inet::vdes::sat {

using namespace ter;

namespace {

using Function = VdeSatSlotFunction;
using Service = physicallayer::IVdesOwnTransmissionState::Service;
constexpr int historyPositions = 200;
constexpr int fragmentHeaderBytes = 15;
constexpr int blockCrcBytes = 4;

bool allConfirmed(const VdeSatDataSession& session)
{
    return std::all_of(session.fragments.begin(), session.fragments.end(), [](const auto& fragment) { return fragment.confirmed; });
}

bool fragmentDeadlinePassed(const VdeSatDataSession::Fragment& fragment, int64_t frame, unsigned retries)
{
    return fragment.firstTransmission && *fragment.firstTransmission + retries < frame;
}

} // namespace

void VdeSatMac::finishData(VdeSatDataSession& session, VdeServiceResult result)
{
    if (session.request) {
        indicate(VDE_SEND, result, session.request->socket, session.request->id);
        session.request.reset();
    }
    session.pagedSubframe.reset();
    session.finalBroadcastEnd = SIMTIME_ZERO;
    session.retired = true;
    session.retireAt = retirementDeadline(session);
    if (satellite && !session.rows.empty())
        heldSessionIds.insert_or_assign(session.key, session.retireAt);
}

int64_t VdeSatMac::downlinkAckSlot(const VdeSatDataSession::Row& row) const
{
    const auto map = mapForBand(isSharedChannel(row.resource.logicalChannel));
    const auto block = map ? map->inSubframe(Function::DSCH, row.resource.subframe) : std::nullopt;
    const auto index = baseChannel(row.resource.logicalChannel) - 2;
    return block && index >= 0 && (index + 1) * 5 <= block->length ? block->first + index * 5 : -1;
}

simtime_t VdeSatMac::downstreamDeadline(const VdeSatDataSession::Row& row) const
{
    const auto slot = downlinkAckSlot(row);
    if (slot < 0)
        return clock.atSlot(row.resource.first + row.resource.length) + maximumArrivalDelay();
    return clock.atSlot(slot) + physicallayer::getVdesPhyMode(20).getDuration() + maximumArrivalDelay();
}

simtime_t VdeSatMac::retirementDeadline(const VdeSatDataSession& session) const
{
    if (session.rows.empty())
        return simTime();
    const auto& [frame, row] = *session.rows.rbegin();
    const auto retentionFrame = frame + (session.ship() == 0 ? 1 : session.retries);
    const auto end = deadline(session.downlink() && session.ship() != 0 ? Function::DSCH : Function::ASC, retentionFrame);
    const auto extra = deadline(Function::ASC, frame + 1);
    return std::max({end, extra, downstreamDeadline(row), simTime()});
}

simtime_t VdeSatMac::processData()
{
    const auto now = simTime();
    const auto board = getActiveBoard();
    if (!board)
        return SimTime::getMaxTime();
    if (pendingUplink) {
        if (pendingUplink->request.expiry <= now)
            finishPendingUplink(VDE_EXPIRED);
        else if (pendingUplink->grantSubframe && pendingUplink->deadline <= now) {
            pendingUplink->grantSubframe.reset();
            queueUplinkRequest();
        }
    }
    for (auto it = heldSessionIds.begin(); it != heldSessionIds.end();) {
        if (it->second <= now)
            it = heldSessionIds.erase(it);
        else
            ++it;
    }
    const auto& map = getSlotMap();
    const auto nowFrame = map.subframeAt(clock.slotAt(now));
    for (auto it = dataSessions.begin(); it != dataSessions.end();) {
        auto& session = it->second;
        if (session.retired && session.retireAt <= now) {
            it = dataSessions.erase(it);
            continue;
        }
        ++it;
        if (session.request && session.finalBroadcastEnd != SIMTIME_ZERO && session.finalBroadcastEnd <= now) {
            finishData(session, VDE_SUCCESS);
            continue;
        }
        if (session.request && session.request->expiry <= now) {
            finishData(session, VDE_EXPIRED);
            continue;
        }
        if (session.pagedSubframe && session.pageDeadline <= now) {
            session.pagedSubframe.reset();
            if (session.pagesSent < 2)
                queueDataPage(session, nowFrame);
            else
                finishData(session, VDE_NO_ACK);
        }
        // A tentative grant is usable only after its allocation message reached RF.
        for (auto rowIt = session.rows.begin(); rowIt != session.rows.end();) {
            auto& row = rowIt->second;
            const auto frame = rowIt->first;
            if (!row.advertised && deadline(Function::ASC, frame) <= now) {
                rowIt = session.rows.erase(rowIt);
                if (session.request || session.rows.empty())
                    finishData(session, VDE_NO_ALLOCATION);
                continue;
            }
            ++rowIt;
            if (!row.advertised)
                continue;
            const auto& mode = physicallayer::getVdesPhyMode(row.mode);
            if (session.request && !session.retired) {
                const auto lead = satellite ? downlinkLead() : SIMTIME_ZERO;
                while (row.nextPosition < row.transmitted.size() &&
                    clock.atSlot(row.resource.first + mode.slots * row.nextPosition) - lead <= now) {
                    transmitDataPosition(session, row, frame);
                    if (!session.request)
                        break;
                }
                if (session.request && session.downlink() && !row.processed && row.nextPosition == row.transmitted.size() &&
                    (session.ship() == 0 || downstreamDeadline(row) <= now)) {
                    row.processed = true;
                    if (session.ship() != 0 && !row.acknowledged) {
                        session.missedAcks++;
                        if (session.missedAcks >= std::max(1u, session.retries)) {
                            finishData(session, VDE_NO_ACK);
                            continue;
                        }
                    }
                    if (session.finalBroadcastEnd == SIMTIME_ZERO && !allConfirmed(session) && !queueAllocation(session, frame + 1)) {
                        if (session.ship() == 0)
                            finishData(session, VDE_INTERRUPTED);
                        else {
                            const auto next = nextAsc(firstSlotAtOrAfter(now + downlinkLead()));
                            if (next && next->subframe <= frame + session.retries)
                                queueAllocation(session, next->subframe);
                        }
                    }
                }
            }
            else if (!row.processed && !session.request) {
                if (satellite && !session.downlink() &&
                    clock.atSlot(row.resource.first + row.resource.length) + maximumArrivalDelay() <= now) {
                    row.processed = true;
                    if (std::none_of(row.received.begin(), row.received.end(), [](bool received) { return received; }))
                        session.missedAcks++;
                    else
                        session.missedAcks = 0;
                    queueUplinkAck(session, frame);
                }
                else if (!satellite && session.downlink()) {
                    const auto ackSlot = downlinkAckSlot(row);
                    if (session.ship() == 0 || ackSlot < 0) {
                        row.processed = true;
                    }
                    else if (clock.atSlot(ackSlot) <= now) {
                        row.processed = true;
                        auto ack = makeShared<VdeSatDownlinkAck>();
                        ack->setShipId(stationId);
                        ack->setSatelliteId(board->value.start->getSatelliteId());
                        for (int history = 0; history < 3; history++) {
                            const auto historyRow = session.rows.find(frame - 2 + history);
                            unsigned mask = 255;
                            if (historyRow != session.rows.end()) {
                                const auto& flags = historyRow->second.received;
                                for (size_t position = 0; position < std::min(flags.size(), size_t(8)); position++)
                                    if (flags[position])
                                        mask &= ~(1u << position);
                            }
                            ack->setLoss(history, mask);
                        }
                        if (clock.atSlot(ackSlot) == now)
                            transmitFrame(ack, 20, "VDE-SAT DSCH", isSharedChannel(row.resource.logicalChannel));
                    }
                }
            }
        }
        if (!session.rows.empty() && !session.retired) {
            const auto& [lastFrame, last] = *session.rows.rbegin();
            if (session.request && !session.downlink() && deadline(Function::ASC, lastFrame + 1) <= now)
                finishData(session, VDE_NO_ACK);
            else if (session.request && session.downlink() && last.processed && session.finalBroadcastEnd == SIMTIME_ZERO &&
                std::max(downstreamDeadline(last), deadline(Function::RAC, lastFrame + session.retries)) <= now)
                finishData(session, VDE_NO_ACK);
            else if (!session.request && (session.ship() == 0 || !session.delivered) &&
                deadline(Function::ASC, lastFrame + 1) <= now)
                finishData(session, VDE_NO_ACK);
            else if (!session.request && session.delivered && retirementDeadline(session) <= now)
                finishData(session, VDE_SUCCESS);
        }
    }
    return dataWake();
}

simtime_t VdeSatMac::dataWake() const
{
    auto next = SimTime::getMaxTime();
    if (!getActiveBoard())
        return next;
    const auto add = [&](simtime_t time) {
        if (time != SIMTIME_ZERO)
            next = std::min(next, time);
    };
    if (pendingUplink) {
        add(pendingUplink->request.expiry);
        if (pendingUplink->grantSubframe)
            add(pendingUplink->deadline);
    }
    for (const auto& entry : dataSessions) {
        const auto& session = entry.second;
        if (session.retired)
            add(session.retireAt);
        if (session.request)
            add(session.request->expiry);
        if (session.pagedSubframe)
            add(session.pageDeadline);
        add(session.finalBroadcastEnd);
        for (const auto& [frame, row] : session.rows) {
            if (!row.advertised)
                add(deadline(Function::ASC, frame));
            else if (session.request && !session.retired) {
                if (row.nextPosition < row.transmitted.size()) {
                    const auto stride = physicallayer::getVdesPhyMode(row.mode).slots;
                    add(clock.atSlot(row.resource.first + stride * row.nextPosition) - (satellite ? downlinkLead() : SIMTIME_ZERO));
                }
                else if (session.downlink() && !row.processed)
                    add(downstreamDeadline(row));
            }
            else if (!row.processed && !session.request) {
                if (satellite && !session.downlink())
                    add(clock.atSlot(row.resource.first + row.resource.length) + maximumArrivalDelay());
                else if (!satellite && session.downlink() && session.ship() != 0 && downlinkAckSlot(row) >= 0)
                    add(clock.atSlot(downlinkAckSlot(row)));
            }
        }
        if (!session.rows.empty() && !session.retired) {
            const auto& [lastFrame, last] = *session.rows.rbegin();
            if (session.request && !session.downlink())
                add(deadline(Function::ASC, lastFrame + 1));
            else if (session.request && session.downlink() && last.processed && session.finalBroadcastEnd == SIMTIME_ZERO)
                add(std::max(downstreamDeadline(last), deadline(Function::RAC, lastFrame + session.retries)));
            else if (!session.request)
                add(session.delivered && session.ship() != 0 ? retirementDeadline(session) : deadline(Function::ASC, lastFrame + 1));
        }
    }
    return next;
}

void VdeSatMac::transmitDataPosition(VdeSatDataSession& session, VdeSatDataSession::Row& row, int64_t subframe)
{
    const auto& mode = physicallayer::getVdesPhyMode(row.mode);
    const auto ordinal = row.nextPosition++;
    const auto slot = row.resource.first + ordinal * mode.slots;
    const auto lead = satellite ? downlinkLead() : SIMTIME_ZERO;
    const auto expired = std::any_of(session.fragments.begin(), session.fragments.end(), [&](const auto& fragment) {
        return !fragment.confirmed && fragment.retry && fragmentDeadlinePassed(fragment, subframe, session.retries);
    });
    if (expired) {
        finishData(session, VDE_NO_ACK);
        return;
    }
    auto fragment = std::find_if(session.fragments.begin(), session.fragments.end(), [&](const auto& item) {
        return !item.confirmed && item.retry && item.transmissions <= session.retries;
    });
    if (fragment == session.fragments.end())
        fragment = std::find_if(session.fragments.begin(), session.fragments.end(), [](const auto& item) { return !item.firstTransmission; });
    const auto canSend = clock.atSlot(slot) - lead == simTime() && (!coordinator || coordinator->canAccess(Service::SAT,
        simTime(), clock.atSlot(slot + mode.slots) - lead));
    if (canSend && fragment != session.fragments.end()) {
        const auto index = std::distance(session.fragments.begin(), fragment);
        const auto last = session.fragments.size() - 1;
        const auto& request = *session.request;
        const auto capacity = mode.informationBytes - fragmentHeaderBytes - blockCrcBytes;
        const auto offset = static_cast<size_t>(index) * capacity;
        const auto bytes = std::min(static_cast<size_t>(capacity), request.segment.size() - offset);
        auto value = makeShared<VdeSatFragment>();
        value->setMessageType(index == 0 ? 30 : static_cast<size_t>(index) == last ? 32 : 31);
        value->setIndex(index == 0 ? last : index);
        value->setSourceId(request.source);
        value->setDestinationId(request.destination);
        value->setSatelliteId(getActiveBoard()->value.start->getSatelliteId());
        value->setSessionId(session.id());
        value->setPayloadArraySize(bytes);
        value->setChunkLength(B(fragmentHeaderBytes + bytes));
        for (size_t i = 0; i < bytes; i++)
            value->setPayload(i, request.segment[offset + i]);
        if (transmitFrame(value, row.mode, "VDE-SAT DC", isSharedChannel(row.resource.logicalChannel))) {
            EV_INFO << "VDE-SAT session " << unsigned(session.id()) << " for ship " << session.ship() << " fragment " << index
                    << " on LC " << row.resource.logicalChannel << ", transmission " << fragment->transmissions + 1 << endl;
            row.transmitted[ordinal] = index;
            if (!fragment->firstTransmission)
                fragment->firstTransmission = subframe;
            fragment->retry = false;
            fragment->transmissions++;
            if (session.downlink() && session.ship() == 0) {
                fragment->confirmed = true;
                if (static_cast<size_t>(index) == last)
                    session.finalBroadcastEnd = txBusyUntil;
            }
        }
    }
    if (session.downlink() && session.ship() == 0 && row.transmitted[ordinal] < 0) {
        finishData(session, VDE_INTERRUPTED);
        return;
    }
    if (!session.downlink() && ++session.positionsSinceAck == historyPositions) {
        session.positionsSinceAck = 0;
        for (auto& pending : session.fragments)
            if (!pending.confirmed && pending.firstTransmission)
                pending.retry = true;
    }
}

void VdeSatMac::handleDataBurst(const Packet& packet, const VdeSatOpportunity& opportunity, int64_t slot)
{
    const auto board = getActiveBoard();
    if (!board)
        return;
    for (auto& entry : dataSessions) {
        auto& session = entry.second;
        if (session.downlink() == satellite || session.request)
            continue;
        const auto row = session.rows.find(opportunity.subframe);
        if (row == session.rows.end() || !row->second.advertised || row->second.resource.logicalChannel != opportunity.logicalChannel)
            continue;
        const auto stride = physicallayer::getVdesPhyMode(row->second.mode).slots;
        const auto offset = slot - row->second.resource.first;
        if (offset < 0 || offset % stride != 0 || offset + stride > row->second.resource.length)
            continue;
        const auto message = decodeVdeSatFrame(row->second.mode, packet);
        const auto fragment = dynamicPtrCast<const VdeSatFragment>(message);
        if (fragment && fragment->getSatelliteId() == board->value.start->getSatelliteId() && fragment->getSessionId() == session.id())
            receiveFragment(session, row->second, offset / stride, *fragment);
    }
}

void VdeSatMac::receiveFragment(VdeSatDataSession& session, VdeSatDataSession::Row& row, size_t position,
    const VdeSatFragment& fragment)
{
    const auto endpoints = std::make_pair(fragment.getSourceId(), fragment.getDestinationId());
    if ((session.downlink() ? endpoints.second : endpoints.first) != session.ship() ||
        (session.endpoints && session.endpoints != endpoints))
        return;
    const auto type = fragment.getMessageType();
    const auto index = type == 30 ? 0u : unsigned(fragment.getIndex());
    const auto determinesEnd = type == 30 || type == 32;
    const auto last = determinesEnd ? std::optional<unsigned>(fragment.getIndex()) : session.lastFragment;
    if ((last && (index > *last || (type == 31 && index == *last))) ||
        (type == 31 && index == UINT16_MAX) ||
        (determinesEnd && session.lastFragment && session.lastFragment != last) ||
        (last && !session.receivedFragments.empty() && session.receivedFragments.rbegin()->first > *last))
        return;
    const auto& mode = physicallayer::getVdesPhyMode(row.mode);
    const auto capacity = mode.informationBytes - fragmentHeaderBytes - blockCrcBytes;
    const auto size = fragment.getPayloadArraySize();
    const auto unsignedLimit = VdeTerUnsignedSegment::HEADER_BYTES + VdeTerUnsignedSegment::MAX_PAYLOAD_BYTES;
    const auto segmentLimit = session.downlink() ? unsignedLimit :
        std::min(unsignedLimit, 1000 * getActiveBoard()->value.start->getMaximumUplinkKilobytes());
    if (index * capacity + size > static_cast<size_t>(segmentLimit) ||
        (last && *last * capacity >= static_cast<unsigned>(segmentLimit)))
        return;
    if (size > static_cast<size_t>(capacity) || ((!last || index < *last) && size != static_cast<size_t>(capacity)))
        return;
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < size; i++)
        bytes.push_back(fragment.getPayload(i));
    const auto existing = session.receivedFragments.find(index);
    if (existing != session.receivedFragments.end() && existing->second != bytes)
        return;
    session.endpoints = endpoints;
    session.lastFragment = last;
    if (existing == session.receivedFragments.end())
        session.receivedFragments.emplace(index, std::move(bytes));
    row.received[position] = true;
    deliverSegment(session);
    serviceChanged();
}

void VdeSatMac::deliverSegment(VdeSatDataSession& session)
{
    if (session.delivered || !session.lastFragment || session.receivedFragments.size() != *session.lastFragment + 1)
        return;
    std::vector<uint8_t> bytes;
    for (const auto& entry : session.receivedFragments)
        bytes.insert(bytes.end(), entry.second.begin(), entry.second.end());
    const auto header = VdeTerUnsignedSegment::readHeader(bytes);
    if (!header || bytes.size() != VdeTerUnsignedSegment::HEADER_BYTES + header->payloadBytes)
        return;
    session.delivered = true;
    if (socketId < 0 || !gate("appOut")->isConnected())
        return;
    auto value = makeShared<VdeTerSegmentData>();
    value->setSourceId(session.endpoints->first);
    value->setDestinationId(session.endpoints->second);
    value->setTransactionSequence(header->sequence);
    value->setChunkLength(B(bytes.size()));
    value->setPayloadArraySize(header->payloadBytes);
    for (size_t i = 0; i < header->payloadBytes; i++)
        value->setPayload(i, bytes[VdeTerUnsignedSegment::HEADER_BYTES + i]);
    auto packet = new Packet("VDE-SAT segment indication", value);
    packet->addTag<SocketInd>()->setSocketId(socketId);
    packet->addTag<PacketProtocolTag>()->setProtocol(&vdeSatProtocol);
    send(packet, "appOut");
}

void VdeSatMac::queueUplinkAck(VdeSatDataSession& session, int64_t subframe)
{
    const auto& row = session.rows.at(subframe);
    auto ack = makeShared<VdeSatUplinkAck>();
    ack->setSatelliteId(getActiveBoard()->value.start->getSatelliteId());
    ack->setShipId(session.ship());
    ack->setSessionId(session.id());
    std::array<uint8_t, 25> mask;
    mask.fill(255);
    int bit = historyPositions - 1;
    for (auto history = std::make_reverse_iterator(session.rows.upper_bound(subframe)); history != session.rows.rend() && bit >= 0; history++) {
        if (!history->second.advertised)
            continue;
        for (auto received = history->second.received.rbegin(); received != history->second.received.rend() && bit >= 0; received++, bit--)
            if (*received)
                mask[bit / 8] &= ~(0x80 >> (bit % 8));
    }
    for (size_t i = 0; i < mask.size(); i++)
        ack->setLoss(i, mask[i]);
    if (!session.delivered && session.missedAcks < std::max(1u, session.retries)) {
        const auto capacity = physicallayer::getVdesPhyMode(row.mode).informationBytes - fragmentHeaderBytes - blockCrcBytes;
        const auto estimate = (session.estimatedBytes + capacity - 1) / capacity;
        auto missing = estimate > session.receivedFragments.size() ? estimate - session.receivedFragments.size() : 1;
        for (int count = 0; count < 255; count++) {
            const auto frame = subframe + 1 + count;
            const auto block = dataResource(frame, row.resource.logicalChannel);
            if (!block || !isDataChannelFree(session.ship(), *block, false))
                break;
            ack->setRenewal(count + 1);
            const auto positions = static_cast<size_t>(block->length / physicallayer::getVdesPhyMode(row.mode).slots);
            if (missing <= positions)
                break;
            missing -= positions;
        }
    }
    ascQueue.push_back({ack, subframe + 1, subframe + 1, deadline(Function::ASC, subframe + 1), 0, false});
}

void VdeSatMac::applyUplinkAck(VdeSatDataSession& session, const VdeSatUplinkAck& ack, int64_t subframe)
{
    const auto previous = session.rows.find(subframe - 1);
    if (!session.request || previous == session.rows.end() || !previous->second.advertised ||
        previous->second.acknowledged || simTime() > deadline(Function::ASC, subframe))
        return;
    previous->second.acknowledged = true;
    int bit = historyPositions - 1;
    for (auto row = std::make_reverse_iterator(session.rows.upper_bound(subframe - 1)); row != session.rows.rend() && bit >= 0; row++) {
        if (!row->second.advertised)
            continue;
        for (auto sent = row->second.transmitted.rbegin(); sent != row->second.transmitted.rend() && bit >= 0; sent++, bit--) {
            if (*sent < 0)
                continue;
            auto& fragment = session.fragments.at(*sent);
            if ((ack.getLoss(bit / 8) & (0x80 >> (bit % 8))) == 0) {
                fragment.confirmed = true;
                fragment.retry = false;
            }
            else if (!fragment.confirmed)
                fragment.retry = true;
        }
    }
    session.positionsSinceAck = 0;
    if (ack.getLinkControl() != 0)
        finishData(session, VDE_UNSUPPORTED);
    else if (allConfirmed(session))
        finishData(session, VDE_SUCCESS);
    else if (ack.getRenewal() == 0) {
        session.rows.erase(session.rows.lower_bound(subframe), session.rows.end());
        finishData(session, VDE_NO_ACK);
    }
    else {
        for (int i = 0; i < ack.getRenewal(); i++) {
            const auto block = dataResource(subframe + i, previous->second.resource.logicalChannel);
            if (block)
                installDataRow(session, *block, previous->second.mode, true);
        }
    }
}

void VdeSatMac::applyDownlinkAck(VdeSatDataSession& session, const VdeSatDownlinkAck& ack, int64_t subframe)
{
    auto& current = session.rows.at(subframe);
    if (simTime() > downstreamDeadline(current) || current.acknowledged)
        return;
    current.acknowledged = true;
    session.missedAcks = 0;
    for (int history = 0; history < 3; history++) {
        const auto row = session.rows.find(subframe - 2 + history);
        if (row == session.rows.end() || !row->second.advertised)
            continue;
        for (size_t i = 0; i < std::min(size_t(8), row->second.transmitted.size()); i++) {
            const auto index = row->second.transmitted[i];
            if (index < 0)
                continue;
            auto& fragment = session.fragments.at(index);
            if ((ack.getLoss(history) & (1u << i)) == 0) {
                fragment.confirmed = true;
                fragment.retry = false;
            }
            else if (!fragment.confirmed)
                fragment.retry = true;
        }
    }
    if (allConfirmed(session))
        finishData(session, VDE_SUCCESS);
}

} // namespace inet::vdes::sat
