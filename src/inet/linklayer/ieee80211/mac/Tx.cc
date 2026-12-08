//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/linklayer/ieee80211/mac/Tx.h"

#include "inet/common/INETUtils.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/checksum/Checksum.h"
#include "inet/linklayer/common/MacAddressTag_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Frame_m.h"
#include "inet/linklayer/ieee80211/mac/Ieee80211Mac.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MpduAggregation.h"
#include "inet/linklayer/ieee80211/mac/contract/IRx.h"
#include "inet/physicallayer/wireless/ieee80211/mode/Ieee80211VhtMode.h"
#include "inet/physicallayer/wireless/ieee80211/packetlevel/Ieee80211Tag_m.h"

namespace inet {
namespace ieee80211 {

Define_Module(Tx);

Tx::~Tx()
{
    cancelAndDelete(endIfsTimer);
    cancelAndDelete(startDeadlineTimer);
    if (frame)
        delete frame;
}

void Tx::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        mac = check_and_cast<Ieee80211Mac *>(getContainingNicModule(this)->getSubmodule("mac"));
        endIfsTimer = new cMessage("endIFS");
        rx = dynamic_cast<IRx *>(findModuleByPath(par("rxModule")));
        WATCH(transmitting);
        WATCH_EXPR("txState", endIfsTimer != nullptr && endIfsTimer->isScheduled() ? "WAIT_IFS" : transmitting ? "TRANSMIT" : hasTransmission() ? "WAIT_RADIO" : "IDLE");
        WATCH_EXPR("txFramePrefix", frame ? std::string(frame->getName()) + "\n" : "");
    }
}

void Tx::transmitFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, bool updateLocalNav, ITx::ICallback *txCallback, int64_t *requestId)
{
    transmitFrame(packet, header, SIMTIME_ZERO, updateLocalNav, txCallback, requestId);
}

void Tx::transmitFrame(Packet *packet, const Ptr<const Ieee80211MacHeader>& header, simtime_t ifs, bool updateLocalNav, ITx::ICallback *txCallback, int64_t *requestId)
{
    Enter_Method("transmitFrame(\"%s\")", packet->getName());
    ASSERT(!hasTransmission());
    this->txCallback = txCallback;
    this->updateLocalNav = updateLocalNav;
    finalizeMpdu(packet);
    this->frame = packet->dup();
    scheduleTransmissionStart(frame->getId(), ifs, requestId);
}

void Tx::scheduleTransmissionStart(int64_t id, simtime_t ifs, int64_t *requestId)
{
    ASSERT(!endIfsTimer->isScheduled() && !transmitting);
    transmissionRequestId = id;
    if (requestId)
        *requestId = id;
    transmissionStartTime = simTime() + ifs;
    // The MAC may withdraw or replace this request inside the start hook.
    bool deferred = mac->shouldDeferTransmissionStart(id, transmissionStartTime);
    if (transmissionRequestId != id || transmitting)
        return;
    if (deferred) {
        if (!startDeadlineTimer) {
            startDeadlineTimer = new cMessage("startDeadline");
            // Give the MAC readiness event at the admitted start time the first chance.
            startDeadlineTimer->setSchedulingPriority(std::numeric_limits<short>::max());
        }
        scheduleAt(transmissionStartTime, startDeadlineTimer);
    }
    else if (ifs == 0)
        startPendingTransmission(id);
    else
        scheduleAt(transmissionStartTime, endIfsTimer);
}

bool Tx::startPendingTransmission(int64_t requestId)
{
    Enter_Method("startPendingTransmission");
    if (!hasTransmission() || transmissionRequestId != requestId || transmitting || endIfsTimer->isScheduled() || simTime() != transmissionStartTime)
        return false;
    if (startDeadlineTimer)
        cancelEvent(startDeadlineTimer);
    transmitting = true;
    if (aggregateCallback) {
        auto packet = aggregateCallback->prepareAggregateTransmission();
        if (!packet) {
            auto callback = aggregateCallback;
            transmitting = false;
            clearPendingTransmission();
            mac->notifyTransmissionWithdrawn(requestId);
            callback->aggregateTransmissionCancelled();
            return false;
        }
        frame = packet->dup();
    }
    else
        txCallback->transmissionStarted(*frame);
    auto vhtPsdu = frame->findTag<physicallayer::Ieee80211VhtPsduReq>();
    if (vhtPsdu && !aggregateCallback) {
        auto mode = frame->getTag<physicallayer::Ieee80211ModeReq>()->getMode();
        auto dataMode = check_and_cast<const physicallayer::Ieee80211VhtDataMode *>(mode->getDataMode());
        auto envelope = MpduAggregation::buildVhtSingleMpdu(frame, *dataMode);
        envelope->copyTags(*frame);
        ASSERT(envelope->getDataLength() == vhtPsdu->getPsduLength());
        mac->sendDownFrame(envelope);
    }
    else
        mac->sendDownFrame(frame->dup());
    return true;
}

bool Tx::cancelPendingTransmission(int64_t requestId)
{
    Enter_Method("cancelPendingTransmission");
    if (!hasTransmission() || transmissionRequestId != requestId || transmitting)
        return false;
    cancelEvent(endIfsTimer);
    if (startDeadlineTimer)
        cancelEvent(startDeadlineTimer);
    clearPendingTransmission();
    mac->notifyTransmissionWithdrawn(requestId);
    mac->sendDownPendingRadioConfigMsg();
    return true;
}

void Tx::clearPendingTransmission()
{
    delete frame;
    frame = nullptr;
    txCallback = nullptr;
    aggregateCallback = nullptr;
    transmissionRequestId = -1;
    updateLocalNav = false;
}

void Tx::finalizeMpdu(Packet *packet)
{
    Enter_Method("finalizeMpdu");
    auto macAddressInd = packet->addTagIfAbsent<MacAddressInd>();
    const auto& updatedHeader = packet->removeAtFront<Ieee80211MacHeader>();
    if (auto oneAddressHeader = dynamicPtrCast<Ieee80211OneAddressHeader>(updatedHeader)) {
        macAddressInd->setDestAddress(oneAddressHeader->getReceiverAddress());
    }
    if (auto twoAddressHeader = dynamicPtrCast<Ieee80211TwoAddressHeader>(updatedHeader)) {
        auto transmitter = mac->getAddress();
        macAddressInd->setSrcAddress(transmitter);
        if (updatedHeader->getType() == ST_RTS && packet->findTag<physicallayer::Ieee80211BandwidthSignalingReq>())
            transmitter.setAddressByte(0, transmitter.getAddressByte(0) | 0x01);
        twoAddressHeader->setTransmitterAddress(transmitter);
    }
    packet->insertAtFront(updatedHeader);
    const auto& updatedTrailer = packet->removeAtBack<Ieee80211MacTrailer>(B(4));
    updatedTrailer->setFcsMode(mac->getFcsMode());
    if (mac->getFcsMode() == FCS_COMPUTED) {
        const auto& fcsBytes = packet->peekAllAsBytes();
        auto bufferLength = fcsBytes->getChunkLength().get<B>();
        auto buffer = new uint8_t[bufferLength];
        fcsBytes->copyToBuffer(buffer, bufferLength);
        auto fcs = ethernetFcs(buffer, bufferLength);
        updatedTrailer->setFcs(fcs);
        delete[] buffer;
    }
    packet->insertAtBack(updatedTrailer);
}

void Tx::transmitAggregate(simtime_t ifs, IAggregateCallback *callback)
{
    Enter_Method("transmitAggregate");
    ASSERT(!hasTransmission() && !endIfsTimer->isScheduled() && !transmitting && !frame);
    aggregateCallback = callback;
    updateLocalNav = false;
    scheduleTransmissionStart(nextAggregateRequestId--, ifs, nullptr);
}

bool Tx::cancelPendingAggregate(IAggregateCallback *callback)
{
    Enter_Method("cancelPendingAggregate");
    return aggregateCallback && aggregateCallback == callback && cancelPendingTransmission(transmissionRequestId);
}

void Tx::radioTransmissionFinished()
{
    Enter_Method("radioTransmissionFinished");
    if (transmitting) {
        EV_DETAIL << "Tx: radioTransmissionFinished()\n";
        transmitting = false;
        transmissionRequestId = -1;
        if (aggregateCallback) {
            auto completedFrame = frame;
            auto callback = aggregateCallback;
            frame = nullptr;
            aggregateCallback = nullptr;
            callback->transmissionComplete(completedFrame, nullptr);
            delete completedFrame;
            return;
        }
        ASSERT(txCallback != nullptr);
        const auto& header = frame->peekAtFront<Ieee80211MacHeader>();
        auto duration = header->getDurationField();
        auto tmpFrame = frame;
        auto tmpTxCallback = txCallback;
        auto completedUpdateLocalNav = updateLocalNav;
        frame = nullptr;
        txCallback = nullptr;
        updateLocalNav = false;
        tmpTxCallback->transmissionComplete(tmpFrame, tmpFrame->peekAtFront<Ieee80211MacHeader>());
        delete tmpFrame;
        if (completedUpdateLocalNav)
            rx->frameTransmitted(duration);
    }
}

void Tx::handleMessage(cMessage *msg)
{
    if (msg == endIfsTimer) {
        EV_DETAIL << "Tx: endIfsTimer expired\n";
        startPendingTransmission(transmissionRequestId);
    }
    else if (msg == startDeadlineTimer) {
        ICallback *callback = aggregateCallback ? aggregateCallback : txCallback;
        auto requestId = transmissionRequestId;
        clearPendingTransmission();
        mac->notifyTransmissionWithdrawn(requestId);
        mac->sendDownPendingRadioConfigMsg();
        callback->transmissionStartFailed();
    }
    else
        ASSERT(false);
}

} // namespace ieee80211
} // namespace inet
