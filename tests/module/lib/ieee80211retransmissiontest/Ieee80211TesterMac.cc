//
// Copyright (C) 2015 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "Ieee80211TesterMac.h"
#include <map>
#include <set>
#include "inet/common/Simsignals.h"
#include "inet/linklayer/ieee80211/mac/contract/IRx.h"
#include "inet/linklayer/ieee80211/mac/coordinationfunction/Dcf.h"
#include "inet/queueing/contract/IPacketQueue.h"

namespace inet {

Define_Module(Ieee80211TesterMac);

void Ieee80211TesterMac::handleLowerPacket(Packet *packet)
{
    actions = par("actions");
    int len = strlen(actions);
    if (msgCounter >= len)
        throw cRuntimeError("No action is defined for this msg %s", packet->getName());
    if (actions[msgCounter] == 'A') {
        if (rx->lowerFrameReceived(packet)) {
            auto header = packet->peekAtFront<Ieee80211MacHeader>();
            processLowerFrame(packet, header);
        }
        else { // corrupted frame received
            if (mib->qos)
                hcf->corruptedFrameReceived();
            else
                dcf->corruptedFrameReceived();
        }
    }
    else if (actions[msgCounter] == 'B')
        delete packet; // block
    else
        throw cRuntimeError("Unknown action = %c", actions[msgCounter]);
    msgCounter++;
}

class RetransmissionAuditDcf : public Dcf
{
  private:
    std::string actions;
    std::map<int64_t, Ptr<const ieee80211::Ieee80211DataOrMgmtHeader>> attemptedData;
    std::set<int64_t> transmittedData;
    std::set<int64_t> completedData;
    std::set<std::string> acknowledged;
    std::set<std::string> delivered;
    size_t attempt = 0;
    int64_t requestTree = -1;
    int64_t protectedTree = -1;
    bool waitingForResponse = false;
    bool protectingWithRts = false;

    void completeAttempt(bool received, int64_t tree)
    {
        if (!waitingForResponse || attempt >= actions.size() || received != (actions[attempt] == 'A') ||
                tree != (received ? requestTree : protectedTree))
            throw cRuntimeError("Unexpected response outcome for retransmission attempt %zu", attempt + 1);
        waitingForResponse = false;
        attempt++;
    }

  protected:
    void initialize(int stage) override
    {
        Dcf::initialize(stage);
        if (stage == INITSTAGE_LAST) {
            actions = getSystemModule()->getModuleByPath("receiver.wlan[0].mac")->par("actions").stdstringValue();
            getSystemModule()->getModuleByPath("receiver.app[0]")->subscribe(packetReceivedSignal, this);
            subscribe(packetDroppedSignal, this);
        }
    }

    void receiveSignal(cComponent *source, simsignal_t id, cObject *object, cObject *details) override
    {
        if (id == packetReceivedSignal) {
            auto packet = check_and_cast<const Packet *>(object);
            if (!delivered.insert(packet->getName()).second)
                throw cRuntimeError("Duplicate payload delivered in the retransmission script");
        }
        else if (source == this && id == packetDroppedSignal) {
            auto packet = check_and_cast<const Packet *>(object);
            auto drop = check_and_cast<const PacketDropDetails *>(details);
            if (drop->getReason() != RETRY_LIMIT_REACHED || waitingForResponse ||
                    packet->getTreeId() != protectedTree || !attemptedData.count(protectedTree) ||
                    !completedData.insert(protectedTree).second)
                throw cRuntimeError("A retry-limit discard did not retire the selected DATA exactly once");
        }
        else
            Dcf::receiveSignal(source, id, object, details);
    }

    void originatorProcessTransmittedFrame(Packet *packet) override
    {
        auto header = packet->peekAtFront<Ieee80211MacHeader>();
        if (header->getType() != ST_RTS && header->getType() != ST_DATA)
            throw cRuntimeError("Unexpected sender transmission in the retransmission script");
        if (waitingForResponse || attempt >= actions.size() || completedData.count(packet->getTreeId()))
            throw cRuntimeError("Unexpected additional retransmission attempt");
        protectingWithRts = header->getType() == ST_RTS;
        waitingForResponse = true;
        requestTree = packet->getTreeId();
        auto protectedPacket = protectingWithRts ? channelAccess->getInProgressFrames()->getFrameToTransmit() : packet;
        protectedTree = protectedPacket->getTreeId();
        if (completedData.count(protectedTree))
            throw cRuntimeError("The sender attempted a frame whose exchange had already ended");
        auto data = protectedPacket->peekAtFront<Ieee80211DataOrMgmtHeader>();
        auto previous = attemptedData.emplace(protectedTree, data).first;
        if (previous->second->getSequenceNumber() != data->getSequenceNumber() ||
                previous->second->getFragmentNumber() != data->getFragmentNumber() ||
                (!protectingWithRts && data->getRetry() == transmittedData.insert(protectedTree).second))
            throw cRuntimeError("Wrong sequence control or Retry flag for %s", packet->getName());
        EV_INFO << "Observed retry state: CW = " << channelAccess->getCw()
                << " SRC = " << recoveryProcedure->getShortRetryCount(protectedPacket, data)
                << " LRC = " << recoveryProcedure->getLongRetryCount(protectedPacket, data)
                << " SSRC = " << stationRetryCounters->getStationShortRetryCount()
                << " and SLRC = " << stationRetryCounters->getStationLongRetryCount() << "\n";
        Dcf::originatorProcessTransmittedFrame(packet);
    }

    void originatorProcessReceivedFrame(Packet *packet, Packet *request) override
    {
        auto header = packet->peekAtFront<Ieee80211MacHeader>();
        if (header->getReceiverAddress() != mac->getAddress() ||
                header->getType() != (protectingWithRts ? ST_CTS : ST_ACK))
            throw cRuntimeError("Expected addressed CTS for RTS or ACK for DATA");
        completeAttempt(true, request->getTreeId());
        if (!protectingWithRts && (!acknowledged.insert(request->getName()).second ||
                !completedData.insert(protectedTree).second))
            throw cRuntimeError("A DATA payload was retired by acknowledgement twice");
        Dcf::originatorProcessReceivedFrame(packet, request);
    }

    void originatorProcessRtsProtectionFailed(Packet *packet) override
    {
        if (!protectingWithRts)
            throw cRuntimeError("RTS timeout without an outstanding RTS");
        completeAttempt(false, packet->getTreeId());
        Dcf::originatorProcessRtsProtectionFailed(packet);
    }

    void originatorProcessFailedFrame(Packet *packet) override
    {
        if (protectingWithRts)
            throw cRuntimeError("DATA timeout for an outstanding RTS");
        completeAttempt(false, packet->getTreeId());
        Dcf::originatorProcessFailedFrame(packet);
    }

    void finish() override
    {
        auto expected = cStringTokenizer(par("expectedDelivered").stringValue()).asVector();
        const std::set<std::string> expectedPayloads(expected.begin(), expected.end());
        if (waitingForResponse || attempt != actions.size() || delivered != expectedPayloads || acknowledged != expectedPayloads)
            throw cRuntimeError("Incomplete retransmission script or unexpected application deliveries");
        if (channelAccess->getCw() != 15 || stationRetryCounters->getStationShortRetryCount() != 0 ||
                stationRetryCounters->getStationLongRetryCount() != 0)
            throw cRuntimeError("Final successful exchange did not clear the contention window and station retry counters");
        if (channelAccess->getPendingQueue()->getNumPackets() || channelAccess->getInProgressFrames()->getLength() ||
                tx->hasTransmission())
            throw cRuntimeError("The sender retained queued, in-progress or transmitting packets after the script completed");
        if (completedData.size() != attemptedData.size())
            throw cRuntimeError("Expected one terminal acknowledgement or retry-limit discard per attempted DATA");
        for (const auto& entry : attemptedData) {
            if (ackHandler->getAckStatus(entry.second) != ieee80211::AckHandler::Status::FRAME_NOT_YET_TRANSMITTED ||
                    recoveryProcedure->getShortRetryCount(nullptr, entry.second) != 0 ||
                    recoveryProcedure->getLongRetryCount(nullptr, entry.second) != 0)
                throw cRuntimeError("The sender retained ACK or retry state for a completed or discarded DATA frame");
        }
        unsubscribe(packetDroppedSignal, this);
        getSystemModule()->getModuleByPath("receiver.app[0]")->unsubscribe(packetReceivedSignal, this);
        EV_INFO << "All scripted exchange outcomes and application payloads verified.\n";
        cSimpleModule::finish();
    }
};

Define_Module(RetransmissionAuditDcf);

} // namespace inet
