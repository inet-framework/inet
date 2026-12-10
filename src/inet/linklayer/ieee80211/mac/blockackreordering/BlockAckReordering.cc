//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (receive-window ordering and Block Ack Request handling)
//


#include "inet/linklayer/ieee80211/mac/blockackreordering/BlockAckReordering.h"

#include "inet/linklayer/ieee80211/mac/blockack/RecipientBlockAckAgreement.h"

namespace inet {
namespace ieee80211 {

static std::vector<SequenceNumberCyclic> orderedSequences(ReceiveBuffer *buffer)
{
    std::vector<SequenceNumberCyclic> sequences;
    for (const auto& entry : buffer->getBuffer())
        sequences.emplace_back(entry.first);
    auto start = buffer->getNextExpectedSequenceNumber();
    std::sort(sequences.begin(), sequences.end(), [start](const auto& a, const auto& b) {
        return a.forwardDistanceFrom(start) < b.forwardDistanceFrom(start);
    });
    return sequences;
}

BlockAckReordering::ReleasedFrames BlockAckReordering::detachAgreement(MacAddress peer, Tid tid,
        bool deliverComplete, std::vector<Packet *>& discarded)
{
    auto it = receiveBuffers.find({tid, peer});
    if (it == receiveBuffers.end())
        return {};
    auto buffer = it->second;
    receiveBuffers.erase(it);
    ReleasedFrames released;
    for (auto sequence : orderedSequences(buffer)) {
        auto position = buffer->getBuffer().find(sequence.get());
        if (position == buffer->getBuffer().end())
            continue;
        auto fragments = position->second;
        if (deliverComplete && isComplete(fragments))
            released.push_back({sequence.get(), fragments});
        else
            discarded.insert(discarded.end(), fragments.begin(), fragments.end());
        buffer->removeFrame(sequence);
    }
    delete buffer;
    return released;
}

void BlockAckReordering::clearPeer(MacAddress peer)
{
    for (auto it = receiveBuffers.begin(); it != receiveBuffers.end();) {
        if (it->first.second == peer) {
            delete it->second;
            it = receiveBuffers.erase(it);
        }
        else
            ++it;
    }
}

BlockAckReordering::ReleasedFrames BlockAckReordering::processReceivedQoSFrame(RecipientBlockAckAgreement *agreement, Packet *dataPacket, const Ptr<const Ieee80211DataHeader>& dataHeader, bool interframe)
{
    return processReceivedQoSFrame(agreement, dataPacket, dataHeader, interframe, false, {});
}

BlockAckReordering::ReleasedFrames BlockAckReordering::processReceivedQoSFrame(RecipientBlockAckAgreement *agreement, Packet *dataPacket, const Ptr<const Ieee80211DataHeader>& dataHeader, bool interframe, bool hadCompressedReceipt, const std::function<void(Packet *)>& onDuplicate)
{
    ReceiveBuffer *receiveBuffer = createReceiveBufferIfNecessary(agreement);
    auto sequenceNumber = dataHeader->getSequenceNumber();
    auto windowStart = receiveBuffer->getNextExpectedSequenceNumber();
    bool insideWindow = windowStart <= sequenceNumber && sequenceNumber < windowStart + receiveBuffer->getBufferSize();
    ReleasedFrames releasedFrames;
    // IEEE Std 802.11-2024, 10.25.6.6.2.1(b,c): advance for newer DATA beyond the window; discard older DATA.
    // The shared reorder service also retains Basic fragment reassembly as an INET compatibility choice.
    if (!(windowStart <= sequenceNumber)) {
        if (onDuplicate && dataHeader->getRetry()) {
            auto record = agreement->getBlockAckRecord();
            bool received = agreement->getVariant() == BlockAckVariant::BASIC ?
                record->hasBasicReceipt(sequenceNumber, dataHeader->getFragmentNumber()) : hadCompressedReceipt;
            if (received)
                onDuplicate(dataPacket);
        }
        delete dataPacket;
        return releasedFrames;
    }
    bool compressed = agreement->getVariant() == BlockAckVariant::COMPRESSED;
    if (compressed && !(sequenceNumber < windowStart + receiveBuffer->getBufferSize()))
        releasedFrames = advanceReceiveBuffer(agreement, receiveBuffer, sequenceNumber - receiveBuffer->getBufferSize() + 1);
    // The reception of QoS data frames using Normal Ack policy shall not be used by the
    // recipient to reset the timer to detect Block Ack timeout (see 10.5.4).
    // This allows the recipient to delete the Block Ack if the originator does not switch
    // back to using Block Ack.
    if (receiveBuffer->insertFrame(dataPacket, dataHeader, compressed)) {
        auto record = agreement->getBlockAckRecord();
        if (compressed && dataHeader->getAckPolicy() == NORMAL_ACK &&
            (dataHeader->getFragmentNumber() != 0 || dataHeader->getMoreFragments())) {
            const auto& fragments = receiveBuffer->getBuffer().at(sequenceNumber.get());
            if (isComplete(fragments)) {
                auto complete = makeShared<Ieee80211DataHeader>(*dataHeader);
                complete->setFragmentNumber(0);
                complete->setMoreFragments(false);
                record->compressedFrameReceived(complete);
            }
        }
        if (agreement->getVariant() == BlockAckVariant::BASIC) {
            if (dataHeader->getAckPolicy() == BLOCK_ACK)
                agreement->blockAckPolicyFrameReceived(dataHeader);
            else if (dataHeader->getAckPolicy() == NORMAL_ACK)
                record->normalAckPolicyFrameReceived(dataHeader);
        }
        // IEEE Std 802.11-2024, 10.25.6.6.2.1(a)(2)(v) and 10.25.6.6.1: release the complete prefix in order.
        if (agreement->getVariant() == BlockAckVariant::COMPRESSED && insideWindow && windowStart < sequenceNumber &&
            interframe && record->hasCompleteReceipt(record->getWindowStart() - 1)) {
            auto preceding = advanceReceiveBuffer(agreement, receiveBuffer, sequenceNumber);
            releasedFrames.insert(releasedFrames.end(), preceding.begin(), preceding.end());
        }
        auto consecutiveFrames = collectConsecutiveCompleteFollowingMpdus(receiveBuffer, receiveBuffer->getNextExpectedSequenceNumber());
        // IEEE Std 802.11-2016, 10.24.4: if a gap keeps the Basic buffer full,
        // release the earliest complete MSDU and drain the prefix that follows it.
        if (!compressed && consecutiveFrames.empty() && receiveBuffer->isFull()) {
            for (auto sequence : orderedSequences(receiveBuffer)) {
                consecutiveFrames = collectConsecutiveCompleteFollowingMpdus(receiveBuffer, sequence);
                if (!consecutiveFrames.empty())
                    break;
            }
        }
        releaseReceiveBuffer(agreement, receiveBuffer, consecutiveFrames);
        releasedFrames.insert(releasedFrames.end(), consecutiveFrames.begin(), consecutiveFrames.end());
    }
    else {
        if (onDuplicate && dataHeader->getRetry()) {
            const auto& buffer = receiveBuffer->getBuffer();
            auto entry = buffer.find(sequenceNumber.get());
            if (entry != buffer.end() && std::any_of(entry->second.begin(), entry->second.end(), [&](Packet *fragment) {
                    return fragment->peekAtFront<Ieee80211DataHeader>()->getFragmentNumber() == dataHeader->getFragmentNumber();
                }))
                onDuplicate(dataPacket);
        }
        delete dataPacket;
    }
    return releasedFrames;
}

BlockAckReordering::ReleasedFrames BlockAckReordering::processReceivedBlockAckReq(RecipientBlockAckAgreement *agreement, const Ptr<const Ieee80211BlockAckReq>& blockAckReq)
{
    SequenceNumberCyclic startingSequenceNumber;
    if (auto basicReq = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq)) {
        // IEEE Std 802.11e-2005, 7.2.1.7: Basic BAR uses a zero Fragment Number.
        // Reject inconsistent model fields before record creation.
        if (basicReq->getFragmentNumber() != 0 || basicReq->getMultiTid() || basicReq->getCompressedBitmap() ||
            basicReq->getTidInfo() < 0 || basicReq->getTidInfo() > 15 || !basicReq->getStartingSequenceNumber().isSpecified())
            return ReleasedFrames();
        startingSequenceNumber = basicReq->getStartingSequenceNumber();
    }
    else if (auto compressedReq = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(blockAckReq)) {
        if (compressedReq->getFragmentNumber() != 0 || compressedReq->getMultiTid() || !compressedReq->getCompressedBitmap() ||
            compressedReq->getTidInfo() < 0 || compressedReq->getTidInfo() > 15 || !compressedReq->getStartingSequenceNumber().isSpecified() ||
            compressedReq->getChunkLength() != LENGTH_BLOCKACKREQ - B(4))
            return ReleasedFrames();
        startingSequenceNumber = compressedReq->getStartingSequenceNumber();
        agreement->getBlockAckRecord()->advanceCompressedWindow(startingSequenceNumber);
    }
    else {
        throw cRuntimeError("Multi-Tid BlockAckReq is currently an unimplemented feature");
    }
    ReceiveBuffer *receiveBuffer = createReceiveBufferIfNecessary(agreement);
    // IEEE Std 802.11-2024, 10.25.6.6.3.1: only a newer BAR advances the window, including an empty window.
    if (!(receiveBuffer->getNextExpectedSequenceNumber() < startingSequenceNumber))
        return ReleasedFrames();
    auto releasedFrames = advanceReceiveBuffer(agreement, receiveBuffer, startingSequenceNumber);
    auto consecutiveFrames = collectConsecutiveCompleteFollowingMpdus(receiveBuffer, startingSequenceNumber);
    releaseReceiveBuffer(agreement, receiveBuffer, consecutiveFrames);
    releasedFrames.insert(releasedFrames.end(), consecutiveFrames.begin(), consecutiveFrames.end());
    return releasedFrames;
}

BlockAckReordering::ReleasedFrames BlockAckReordering::advanceReceiveBuffer(RecipientBlockAckAgreement *agreement, ReceiveBuffer *receiveBuffer, SequenceNumberCyclic startingSequenceNumber)
{
    auto releasedFrames = collectCompletePrecedingMpdus(receiveBuffer, startingSequenceNumber);
    releaseReceiveBuffer(agreement, receiveBuffer, releasedFrames);
    receiveBuffer->dropFramesUntil(startingSequenceNumber);
    receiveBuffer->setNextExpectedSequenceNumber(startingSequenceNumber);
    // IEEE Std 802.11e-2005, 9.10.3: retire Basic receipts before the new window
    // even when advancing the window releases no complete MSDU.
    if (agreement->getVariant() == BlockAckVariant::BASIC)
        agreement->getBlockAckRecord()->removeAckStates(startingSequenceNumber);
    return releasedFrames;
}

BlockAckReordering::ReleasedFrames BlockAckReordering::collectCompletePrecedingMpdus(ReceiveBuffer *receiveBuffer, SequenceNumberCyclic startingSequenceNumber)
{
    ReleasedFrames completePrecedingMpdus;
    auto windowStart = receiveBuffer->getNextExpectedSequenceNumber();
    auto targetDistance = startingSequenceNumber.forwardDistanceFrom(windowStart);
    for (auto sequence : orderedSequences(receiveBuffer)) {
        if (sequence.forwardDistanceFrom(windowStart) < targetDistance)
            addMsduIfComplete(receiveBuffer, completePrecedingMpdus, sequence);
    }
    return completePrecedingMpdus;
}

BlockAckReordering::ReleasedFrames BlockAckReordering::collectConsecutiveCompleteFollowingMpdus(ReceiveBuffer *receiveBuffer, SequenceNumberCyclic startingSequenceNumber)
{
    ReleasedFrames framesToPassUp;
    for (int i = 0; i < receiveBuffer->getBufferSize(); i++) {
        if (!addMsduIfComplete(receiveBuffer, framesToPassUp, startingSequenceNumber + i))
            return framesToPassUp;
    }
    return framesToPassUp;
}

bool BlockAckReordering::addMsduIfComplete(ReceiveBuffer *receiveBuffer, ReleasedFrames& releasedFrames, SequenceNumberCyclic seqNum)
{
    const auto& buffer = receiveBuffer->getBuffer();
    auto it = buffer.find(seqNum.get());
    if (it != buffer.end()) {
        auto fragments = it->second;
        if (isComplete(fragments)) {
            releasedFrames.push_back({seqNum.get(), fragments});
            return true;
        }
    }
    return false;
}

void BlockAckReordering::releaseReceiveBuffer(RecipientBlockAckAgreement *agreement, ReceiveBuffer *receiveBuffer, const ReleasedFrames& releasedFrames)
{
    for (const auto& it : releasedFrames) {
        auto sequenceNumber = it.first;
        passedUp(agreement, receiveBuffer, SequenceNumberCyclic(sequenceNumber));
    }
}

bool BlockAckReordering::isComplete(const std::vector<Packet *>& fragments)
{
    int largestFragmentNumber = -1;
    std::set<FragmentNumber> fragNums; // possible duplicate frames
    for (auto fragment : fragments) {
        const auto& header = fragment->peekAtFront<Ieee80211DataHeader>();
        if (!header->getMoreFragments())
            largestFragmentNumber = header->getFragmentNumber();
        fragNums.insert(header->getFragmentNumber());
    }
    return largestFragmentNumber != -1 && largestFragmentNumber + 1 == (int)fragNums.size();
}

ReceiveBuffer *BlockAckReordering::createReceiveBufferIfNecessary(RecipientBlockAckAgreement *agreement)
{
    SequenceNumberCyclic startingSequenceNumber = agreement->getStartingSequenceNumber();
    int bufferSize = agreement->getBufferSize();
    Tid tid = agreement->getBlockAckRecord()->getTid();
    MacAddress originatorAddr = agreement->getBlockAckRecord()->getOriginatorAddress();
    auto id = std::make_pair(tid, originatorAddr);
    auto it = receiveBuffers.find(id);
    if (it == receiveBuffers.end()) {
        ReceiveBuffer *buffer = new ReceiveBuffer(bufferSize, startingSequenceNumber);
        receiveBuffers[id] = buffer;
        return buffer;
    }
    else
        return it->second;
}

void BlockAckReordering::processReceivedDelba(const Ptr<const Ieee80211Delba>& delba)
{
    Tid tid = delba->getTid();
    MacAddress originatorAddr = delba->getTransmitterAddress();
    auto id = std::make_pair(tid, originatorAddr);
    auto it = receiveBuffers.find(id);
    if (it != receiveBuffers.end()) {
        delete it->second;
        receiveBuffers.erase(it);
    }
    else
        EV_DETAIL << "Receive buffer is not found" << endl;
}

void BlockAckReordering::passedUp(RecipientBlockAckAgreement *agreement, ReceiveBuffer *receiveBuffer, SequenceNumberCyclic sequenceNumber)
{
    // Each time that the recipient passes an MSDU or A-MSDU for a Block Ack agreement up to the next MAC
    // process, the NextExpectedSequenceNumber for that Block Ack agreement is set to the sequence number of the
    // MSDU or A-MSDU that was passed up to the next MAC process plus one.
    receiveBuffer->setNextExpectedSequenceNumber(sequenceNumber + 1);
    receiveBuffer->dropFramesUntil(sequenceNumber);
    receiveBuffer->removeFrame(sequenceNumber);
    if (agreement->getVariant() == BlockAckVariant::BASIC)
        agreement->getBlockAckRecord()->removeAckStates(sequenceNumber);
}

std::vector<Packet *> BlockAckReordering::getEarliestCompleteMsduOrAMsduIfExists(ReceiveBuffer *receiveBuffer)
{
    Fragments earliestFragments = Fragments();
    SequenceNumberCyclic earliestSeqNum = SequenceNumberCyclic(0);
    const auto& buffer = receiveBuffer->getBuffer();
    for (auto it : buffer) {
        if (isComplete(it.second)) {
            earliestFragments = it.second;
            earliestSeqNum = earliestFragments.at(0)->peekAtFront<Ieee80211DataOrMgmtHeader>()->getSequenceNumber();
            break;
        }
    }
    if (earliestFragments.size() > 0) {
        for (auto it : buffer) {
            SequenceNumberCyclic currentSeqNum = it.second.at(0)->peekAtFront<Ieee80211DataOrMgmtHeader>()->getSequenceNumber();
            if (currentSeqNum < earliestSeqNum) {
                if (isComplete(it.second)) {
                    earliestFragments = it.second;
                    earliestSeqNum = currentSeqNum;
                }
            }
        }
    }
    return earliestFragments;
}

BlockAckReordering::~BlockAckReordering()
{
    for (auto receiveBuffer : receiveBuffers)
        delete receiveBuffer.second;
}

} /* namespace ieee80211 */
} /* namespace inet */

