//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (Block Ack action dispatch and reordered QoS data delivery)
//


#include "inet/linklayer/ieee80211/mac/recipient/RecipientQosMacDataService.h"

#include "inet/common/Simsignals.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MpduDeaggregation.h"
#include "inet/linklayer/ieee80211/mac/aggregation/MsduDeaggregation.h"
#include "inet/linklayer/ieee80211/mac/blockack/RecipientBlockAckAgreementHandler.h"
#include "inet/linklayer/ieee80211/mac/duplicateremoval/QosDuplicateRemoval.h"
#include "inet/linklayer/ieee80211/mac/fragmentation/BasicReassembly.h"
#include "inet/linklayer/ieee80211/mac/fragmentation/Defragmentation.h"

namespace inet {
namespace ieee80211 {

Define_Module(RecipientQosMacDataService);

// TODO refactor to avoid code duplication
void RecipientQosMacDataService::initialize()
{
    duplicateRemoval = new QoSDuplicateRemoval();
    basicReassembly = new BasicReassembly();
    aMsduDeaggregation = new MsduDeaggregation();
    aMpduDeaggregation = new MpduDeaggregation();
    blockAckReordering = new BlockAckReordering();
}

Packet *RecipientQosMacDataService::defragment(std::vector<Packet *> completeFragments)
{
    for (auto fragment : completeFragments) {
        auto packet = basicReassembly->addFragment(fragment);
        if (packet != nullptr) {
            emit(packetDefragmentedSignal, packet);
            return packet;
        }
    }
    return nullptr;
}

Packet *RecipientQosMacDataService::defragment(Packet *mgmtFragment)
{
    auto packet = basicReassembly->addFragment(mgmtFragment);
    if (packet && packet->hasAtFront<Ieee80211DataOrMgmtHeader>()) {
        emit(packetDefragmentedSignal, packet);
        return packet;
    }
    else
        return nullptr;
}

std::vector<Packet *> RecipientQosMacDataService::dataFrameReceived(Packet *dataPacket, const Ptr<const Ieee80211DataHeader>& dataHeader, IRecipientBlockAckAgreementHandler *blockAckAgreementHandler, bool interframe)
{
    Enter_Method("dataFrameReceived");
    take(dataPacket);
    // IEEE Std 802.11-2024, Table 10-5: group QoS DATA uses a different sequence space from unicast QoS DATA.
    auto agreement = blockAckAgreementHandler && dataHeader->getType() == ST_DATA_WITH_QOS &&
        !dataHeader->getReceiverAddress().isMulticast() ?
        blockAckAgreementHandler->getAgreement(dataHeader->getTid(), dataHeader->getTransmitterAddress()) : nullptr;
    bool hadCompressedReceipt = false;
    if (agreement) {
        agreement->recordReceived(dataHeader);
        if (agreement->getVariant() == BlockAckVariant::COMPRESSED &&
            dataHeader->getFragmentNumber() == 0 && !dataHeader->getMoreFragments()) {
            auto record = agreement->getBlockAckRecord();
            // A first arrival can still be inside the receipt window after reordering skipped its sequence.
            hadCompressedReceipt = dataHeader->getRetry() && record->hasCompleteReceipt(dataHeader->getSequenceNumber());
            record->compressedFrameReceived(dataHeader);
        }
    }
    // TODO A-MPDU Deaggregation, MPDU Header+FCS Validation, Address1 Filtering, Duplicate Removal, MPDU Decryption
    auto reportDuplicate = [this](Packet *packet) {
        EV_WARN << "Dropping duplicate packet " << *packet << ".\n";
        PacketDropDetails details;
        details.setReason(DUPLICATE_DETECTED);
        emit(packetDroppedSignal, packet, &details);
    };
    // IEEE Std 802.11-2024, Table 10-6, RC9/RR4: the receive window handles duplicates under an agreement.
    if (!agreement && duplicateRemoval && duplicateRemoval->isDuplicate(dataHeader)) {
        reportDuplicate(dataPacket);
        delete dataPacket;
        return std::vector<Packet *>();
    }
    BlockAckReordering::ReleasedFrames frames = {{dataHeader->getSequenceNumber().get(), {dataPacket}}};
    if (blockAckReordering && agreement)
        frames = blockAckReordering->processReceivedQoSFrame(agreement, dataPacket, dataHeader, interframe, hadCompressedReceipt, reportDuplicate);
    std::vector<Packet *> defragmentedFrames;
    if (basicReassembly) { // FIXME defragmentation
        for (auto it : frames) {
            auto fragments = it.second;
            Packet *frame = defragment(fragments);
            // TODO revise
            if (frame)
                defragmentedFrames.push_back(frame);
        }
    }
    else {
        for (auto it : frames) {
            auto fragments = it.second;
            if (fragments.size() == 1)
                defragmentedFrames.push_back(fragments.at(0));
            else ; // TODO drop?
        }
    }
    std::vector<Packet *> deaggregatedFrames;
    if (aMsduDeaggregation) {
        for (auto defragmentedFrame : defragmentedFrames) {
            auto defragmentedHeader = defragmentedFrame->peekAtFront<Ieee80211DataHeader>();
            if (defragmentedHeader->getAMsduPresent()) {
                emit(packetDeaggregatedSignal, defragmentedFrame);
                auto subframes = aMsduDeaggregation->deaggregateFrame(defragmentedFrame);
                for (auto subframe : *subframes)
                    deaggregatedFrames.push_back(subframe);
                delete subframes;
            }
            else
                deaggregatedFrames.push_back(defragmentedFrame);
        }
    }
    // TODO MSDU Integrity, Replay Detection, RX MSDU Rate Limiting
    return deaggregatedFrames;
}

std::vector<Packet *> RecipientQosMacDataService::managementFrameReceived(Packet *mgmtPacket, const Ptr<const Ieee80211MgmtHeader>& mgmtHeader)
{
    Enter_Method("managementFrameReceived");
    take(mgmtPacket);
    // TODO MPDU Header+FCS Validation, Address1 Filtering, Duplicate Removal, MPDU Decryption
    if (duplicateRemoval && duplicateRemoval->isDuplicate(mgmtHeader)) {
        delete mgmtPacket;
        return std::vector<Packet *>();
    }
    if (basicReassembly) { // FIXME defragmentation
        mgmtPacket = defragment(mgmtPacket);
    }
    // TODO Defrag, MSDU Integrity, Replay Detection, RX MSDU Rate Limiting
    if (mgmtPacket == nullptr)
        return std::vector<Packet *>();
    return std::vector<Packet *>({ mgmtPacket });
}

std::vector<Packet *> RecipientQosMacDataService::controlFrameReceived(Packet *controlPacket, const Ptr<const Ieee80211MacHeader>& controlHeader, IRecipientBlockAckAgreementHandler *blockAckAgreementHandler)
{
    Enter_Method("controlFrameReceived");
    if (auto blockAckReq = dynamicPtrCast<const Ieee80211BlockAckReq>(controlHeader)) {
        BlockAckReordering::ReleasedFrames frames;
        if (blockAckReordering && blockAckAgreementHandler) {
            auto basic = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq);
            auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(blockAckReq);
            if (!basic && !compressed)
                return {};
            Tid tid = basic ? basic->getTidInfo() : compressed->getTidInfo();
            MacAddress originatorAddr = blockAckReq->getTransmitterAddress();
            RecipientBlockAckAgreement *agreement = blockAckAgreementHandler->getAgreement(tid, originatorAddr);
            if (agreement) {
                frames = blockAckReordering->processReceivedBlockAckReq(agreement, blockAckReq);
            }
            else
                return std::vector<Packet *>();
        }
        std::vector<Packet *> defragmentedFrames;
        if (basicReassembly) { // FIXME defragmentation
            for (auto it : frames) {
                auto fragments = it.second;
                defragmentedFrames.push_back(defragment(fragments));
            }
        }
        else {
            for (auto it : frames) {
                auto fragments = it.second;
                if (fragments.size() == 1) {
                    defragmentedFrames.push_back(fragments.at(0));
                }
                else {
                    // TODO drop?
                }
            }
        }
        std::vector<Packet *> deaggregatedFrames;
        if (aMsduDeaggregation) {
            for (auto frame : defragmentedFrames) {
                if (frame->peekAtFront<Ieee80211DataHeader>()->getAMsduPresent()) {
                    emit(packetDeaggregatedSignal, frame);
                    auto subframes = aMsduDeaggregation->deaggregateFrame(frame);
                    for (auto subframe : *subframes)
                        deaggregatedFrames.push_back(subframe);
                    delete subframes;
                }
                else
                    deaggregatedFrames.push_back(frame);
            }
        }
        // TODO MSDU Integrity, Replay Detection, RX MSDU Rate Limiting
        return deaggregatedFrames;
    }
    return std::vector<Packet *>();
}

RecipientQosMacDataService::~RecipientQosMacDataService()
{
    delete duplicateRemoval;
    delete basicReassembly;
    delete aMsduDeaggregation;
    delete aMpduDeaggregation;
    delete blockAckReordering;
}

std::vector<Packet *> RecipientQosMacDataService::retireAgreement(RecipientBlockAckAgreement *agreement, bool associationReset)
{
    Enter_Method("retireAgreement");
    auto peer = agreement->getBlockAckRecord()->getOriginatorAddress();
    auto tid = agreement->getBlockAckRecord()->getTid();
    auto duplicate = check_and_cast<QoSDuplicateRemoval *>(duplicateRemoval);
    // IEEE Std 802.11-2024, 11.5.3.5: ordinary teardown retains the highest received sequence number.
    if (!associationReset)
        duplicate->setLastReceived(peer, tid, agreement->getHighestReceivedSequence(), agreement->getHighestReceivedFragment());
    std::vector<Packet *> discarded;
    auto released = blockAckReordering->detachAgreement(peer, tid, !associationReset, discarded);
    for (auto packet : discarded) {
        PacketDropDetails details;
        details.setReason(OTHER_PACKET_DROP);
        emit(packetDroppedSignal, packet, &details);
        delete packet;
    }
    std::vector<Packet *> complete;
    for (const auto& unit : released) {
        auto frame = defragment(unit.second);
        if (!frame)
            continue;
        if (frame->peekAtFront<Ieee80211DataHeader>()->getAMsduPresent()) {
            emit(packetDeaggregatedSignal, frame);
            auto subframes = aMsduDeaggregation->deaggregateFrame(frame);
            complete.insert(complete.end(), subframes->begin(), subframes->end());
            delete subframes;
        }
        else
            complete.push_back(frame);
    }
    return complete;
}

void RecipientQosMacDataService::clearPeer(MacAddress peer)
{
    Enter_Method("clearPeer");
    blockAckReordering->clearPeer(peer);
    check_and_cast<QoSDuplicateRemoval *>(duplicateRemoval)->clearPeer(peer);
    for (int tid = -1; tid < 16; tid++)
        basicReassembly->purge(peer, tid, 0, 4095);
}

} /* namespace ieee80211 */
} /* namespace inet */

