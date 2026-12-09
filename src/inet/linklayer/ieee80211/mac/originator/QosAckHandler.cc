//
// Copyright (C) 2016 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//
// Contributor: Miguel González-López (Basic and Compressed Block Ack feedback handling)
//


#include "inet/linklayer/ieee80211/mac/originator/QosAckHandler.h"

namespace inet {
namespace ieee80211 {

Define_Module(QosAckHandler);

std::ostream& operator<<(std::ostream& os, const Tid tid) { return os << (int)tid; }

std::ostream& operator<<(std::ostream& os, const QosAckHandler::Status& status) { return os << QosAckHandler::getStatusString(status); }

template<typename K, typename V>
std::ostream& operator<<(std::ostream& os, const std::pair<K, V>& pair) { return os << "(" << pair.first << ", " << pair.second << ")"; }

void QosAckHandler::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        WATCH(ackStatuses);
        WATCH(mgmtAckStatuses);
    }
}

QosAckHandler::Status QosAckHandler::getQoSDataAckStatus(const QoSKey& id)
{
    auto it = ackStatuses.find(id);
    return (it != ackStatuses.end()) ? it->second : Status::FRAME_NOT_YET_TRANSMITTED;
}

QosAckHandler::Status QosAckHandler::getMgmtOrNonQoSAckStatus(const Key& id)
{
    auto it = mgmtAckStatuses.find(id);
    return (it != mgmtAckStatuses.end()) ? it->second : Status::FRAME_NOT_YET_TRANSMITTED;
}

QosAckHandler::Status QosAckHandler::getMgmtOrNonQoSAckStatus(const Ptr<const Ieee80211DataOrMgmtHeader>& header)
{
    auto id = std::make_pair(header->getReceiverAddress(), SequenceControlField(header->getSequenceNumber().get(), header->getFragmentNumber()));
    return getMgmtOrNonQoSAckStatus(id);
}

QosAckHandler::Status QosAckHandler::getQoSDataAckStatus(const Ptr<const Ieee80211DataHeader>& header)
{
    auto id = std::make_pair(header->getReceiverAddress(), std::make_pair(header->getTid(), SequenceControlField(header->getSequenceNumber().get(), header->getFragmentNumber())));
    return getQoSDataAckStatus(id);
}

void QosAckHandler::processReceivedAck(const Ptr<const Ieee80211AckFrame>& ack, const Ptr<const Ieee80211DataOrMgmtHeader>& ackedHeader)
{
    if (ackedHeader->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(ackedHeader);
        auto id = std::make_pair(dataHeader->getReceiverAddress(), std::make_pair(dataHeader->getTid(), SequenceControlField(dataHeader->getSequenceNumber().get(), dataHeader->getFragmentNumber())));
        auto status = getQoSDataAckStatus(id);
        if (status == Status::FRAME_NOT_YET_TRANSMITTED)
            throw cRuntimeError("ackedFrame = %s is not yet transmitted", dataHeader->getName());
        ackStatuses[id] = Status::NORMAL_ACK_ARRIVED;
        compressedRepoll.erase(id);
    }
    else {
        auto id = std::make_pair(ackedHeader->getReceiverAddress(), SequenceControlField(ackedHeader->getSequenceNumber().get(), ackedHeader->getFragmentNumber()));
        auto status = getMgmtOrNonQoSAckStatus(id);
        if (status == Status::FRAME_NOT_YET_TRANSMITTED)
            throw cRuntimeError("ackedFrame = %s is not yet transmitted", ackedHeader->getName());
        mgmtAckStatuses[id] = Status::NORMAL_ACK_ARRIVED;
    }
}

void QosAckHandler::processFailedFrame(const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader)
{
    if (dataOrMgmtHeader->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(dataOrMgmtHeader);
        auto id = std::make_pair(dataHeader->getReceiverAddress(), std::make_pair(dataHeader->getTid(), SequenceControlField(dataHeader->getSequenceNumber().get(), dataHeader->getFragmentNumber())));
        auto status = getQoSDataAckStatus(id);
        if (status == Status::WAITING_FOR_NORMAL_ACK)
            ackStatuses[id] = Status::NORMAL_ACK_NOT_ARRIVED;
        else if (status == Status::WAITING_FOR_BLOCK_ACK)
            ackStatuses[id] = Status::BLOCK_ACK_NOT_ARRIVED;
        else
            throw cRuntimeError("Invalid ACK status");
        compressedRepoll.erase(id);
    }
    else {
        ASSERT(getMgmtOrNonQoSAckStatus(dataOrMgmtHeader) == Status::WAITING_FOR_NORMAL_ACK);
        auto id = std::make_pair(dataOrMgmtHeader->getReceiverAddress(), SequenceControlField(dataOrMgmtHeader->getSequenceNumber().get(), dataOrMgmtHeader->getFragmentNumber()));
        mgmtAckStatuses[id] = Status::NORMAL_ACK_NOT_ARRIVED;
    }
}

void QosAckHandler::dropFrame(const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader)
{
    if (dataOrMgmtHeader->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(dataOrMgmtHeader);
        auto id = std::make_pair(dataHeader->getReceiverAddress(), std::make_pair(dataHeader->getTid(), SequenceControlField(dataHeader->getSequenceNumber().get(), dataHeader->getFragmentNumber())));
        ackStatuses.erase(id);
        compressedRepoll.erase(id);
    }
    else {
        auto id = std::make_pair(dataOrMgmtHeader->getReceiverAddress(), SequenceControlField(dataOrMgmtHeader->getSequenceNumber().get(), dataOrMgmtHeader->getFragmentNumber()));
        mgmtAckStatuses.erase(id);
    }
}

void QosAckHandler::dropFrames(std::set<std::pair<MacAddress, std::pair<Tid, SequenceControlField>>> seqAndFragNums)
{
    for (auto it : seqAndFragNums) {
        ackStatuses.erase(it);
        compressedRepoll.erase(it);
    }
}

std::set<std::pair<MacAddress, std::pair<Tid, SequenceControlField>>> QosAckHandler::processReceivedCompressedBlockAck(
        const Ptr<const Ieee80211CompressedBlockAck>& blockAck, const OriginatorBlockAckAgreement *agreement)
{
    std::set<QoSKey> acked;
    if (!agreement)
        return acked;
    auto start = blockAck->getStartingSequenceNumber();
    const auto& bitmap = blockAck->getBlockAckBitmap();
    // IEEE Std 802.11-2024, 10.25.6.8: positive bits cover transmitted frames throughout the active window.
    for (auto& entry : ackStatuses) {
        if (entry.first.first != blockAck->getTransmitterAddress() || entry.first.second.first != blockAck->getTidInfo())
            continue;
        auto sequence = SequenceNumberCyclic(entry.first.second.second.getSequenceNumber());
        auto& status = entry.second;
        bool transmitted = status != Status::FRAME_NOT_YET_TRANSMITTED && status != Status::NO_ACK_REQUIRED;
        int offset = OriginatorBlockAckAgreement::computeSequenceDistance(start, sequence);
        if (transmitted && agreement->containsSequence(sequence) && entry.first.second.second.getFragmentNumber() == 0 &&
            offset < 64 && bitmap.getBit(offset)) {
            status = Status::BLOCK_ACK_ARRIVED_ACKED;
            compressedRepoll.erase(entry.first);
            acked.insert(entry.first);
        }
        else if (status == Status::WAITING_FOR_BLOCK_ACK && agreement->containsSequence(sequence) &&
                 entry.first.second.second.getFragmentNumber() == 0 && offset < 64) {
            status = Status::BLOCK_ACK_ARRIVED_UNACKED;
            compressedRepoll.erase(entry.first);
        }
        else if (status == Status::WAITING_FOR_BLOCK_ACK && agreement->containsSequence(sequence) &&
                 entry.first.second.second.getFragmentNumber() == 0 &&
                 OriginatorBlockAckAgreement::computeSequenceDistance(sequence, start) < 2048) {
            // IEEE 802.11-2024 10.25.6.8 leaves this prefix's status unchanged.
            // Permit one follow-up BAR without making the DATA eligible for retry.
            compressedRepoll.try_emplace(entry.first, true);
        }
    }
    return acked;
}

std::set<std::pair<MacAddress, std::pair<Tid, SequenceControlField>>> QosAckHandler::processReceivedBlockAck(const Ptr<const Ieee80211BlockAck>& blockAck)
{
    MacAddress receiverAddr = blockAck->getTransmitterAddress();
    std::set<QoSKey> ackedFrames;
    // Table 8-16—BlockAckReq frame variant encoding
    if (auto basicBlockAck = dynamicPtrCast<const Ieee80211BasicBlockAck>(blockAck)) {
        auto startingSeqNum = basicBlockAck->getStartingSequenceNumber();
        for (int seqNum = 0; seqNum < 64; seqNum++) {
            BitVector bitmap = basicBlockAck->getBlockAckBitmap(seqNum);
            for (int fragNum = 0; fragNum < 16; fragNum++) { // TODO declare these const values
                auto id = std::make_pair(receiverAddr, std::make_pair(basicBlockAck->getTidInfo(), SequenceControlField((startingSeqNum + seqNum).get(), fragNum)));
                auto status = getQoSDataAckStatus(id);
                if (status == Status::WAITING_FOR_BLOCK_ACK) {
                    bool acked = bitmap.getBit(fragNum) == 1;
                    if (acked) ackedFrames.insert(id);
                    ackStatuses[id] = acked ? Status::BLOCK_ACK_ARRIVED_ACKED : Status::BLOCK_ACK_ARRIVED_UNACKED;
                }
                else ; // TODO erroneous BlockAck
            }
        }
    }
    else if (auto compressedBlockAck = dynamicPtrCast<const Ieee80211CompressedBlockAck>(blockAck)) {
        auto startingSeqNum = compressedBlockAck->getStartingSequenceNumber();
        BitVector bitmap = compressedBlockAck->getBlockAckBitmap();
        for (int seqNum = 0; seqNum < 64; seqNum++) {
            auto id = std::make_pair(receiverAddr, std::make_pair(compressedBlockAck->getTidInfo(), SequenceControlField((startingSeqNum + seqNum).get(), 0)));
            auto status = getQoSDataAckStatus(id);
            if (status == Status::WAITING_FOR_BLOCK_ACK) {
                bool acked = bitmap.getBit(seqNum) == 1;
                ackStatuses[id] = acked ? Status::BLOCK_ACK_ARRIVED_ACKED : Status::BLOCK_ACK_ARRIVED_UNACKED;
                if (acked) ackedFrames.insert(id);
            }
            else ; // TODO erroneous BlockAck
        }
    }
    else {
        throw cRuntimeError("Multi-TID BlockReq is unimplemented");
    }
    auto basic = dynamicPtrCast<const Ieee80211BasicBlockAck>(blockAck);
    auto compressed = dynamicPtrCast<const Ieee80211CompressedBlockAck>(blockAck);
    auto tid = basic ? basic->getTidInfo() : compressed->getTidInfo();
    for (auto& entry : ackStatuses) {
        if (entry.first.first == receiverAddr && entry.first.second.first == tid && entry.second == Status::WAITING_FOR_BLOCK_ACK)
            entry.second = Status::BLOCK_ACK_ARRIVED_UNACKED;
    }
    return ackedFrames;
}

void QosAckHandler::processFailedBlockAckReq(const Ptr<const Ieee80211BlockAckReq>& blockAckReq)
{
    if (auto basicBlockAckReq = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq)) {
        auto startingSeqNum = basicBlockAckReq->getStartingSequenceNumber();
        for (int seqNum = 0; seqNum < 64; seqNum++) {
            for (int fragNum = 0; fragNum < 16; fragNum++) { // TODO declare these const values
                MacAddress receiverAddr = blockAckReq->getReceiverAddress();
                auto id = std::make_pair(receiverAddr, std::make_pair(basicBlockAckReq->getTidInfo(), SequenceControlField((startingSeqNum + seqNum).get(), fragNum)));
                auto status = getQoSDataAckStatus(id);
                if (status == Status::WAITING_FOR_BLOCK_ACK)
                    ackStatuses[id] = Status::BLOCK_ACK_NOT_ARRIVED;
                compressedRepoll.erase(id);
            }
        }
    }
    else if (auto compressedBlockAckReq = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(blockAckReq)) {
        auto startingSeqNum = compressedBlockAckReq->getStartingSequenceNumber();
        for (int seqNum = 0; seqNum < 64; seqNum++) {
            MacAddress receiverAddr = blockAckReq->getReceiverAddress();
            auto id = std::make_pair(receiverAddr, std::make_pair(compressedBlockAckReq->getTidInfo(), SequenceControlField((startingSeqNum + seqNum).get(), 0)));
            auto status = getQoSDataAckStatus(id);
            if (status == Status::WAITING_FOR_BLOCK_ACK)
                ackStatuses[id] = Status::BLOCK_ACK_NOT_ARRIVED;
            compressedRepoll.erase(id);
        }
    }
    else
        throw cRuntimeError("Unknown block ack request");
}

void QosAckHandler::processTransmittedDataOrMgmtFrame(const Ptr<const Ieee80211DataOrMgmtHeader>& header)
{
    if (header->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(header);
        auto id = std::make_pair(dataHeader->getReceiverAddress(), std::make_pair(dataHeader->getTid(), SequenceControlField(dataHeader->getSequenceNumber().get(), dataHeader->getFragmentNumber())));
        compressedRepoll.erase(id);
        switch (dataHeader->getAckPolicy()) {
            case NORMAL_ACK : ackStatuses[id] = Status::WAITING_FOR_NORMAL_ACK; break;
            case BLOCK_ACK : ackStatuses[id] = Status::BLOCK_ACK_NOT_YET_REQUESTED; break;
            case NO_ACK : ackStatuses[id] = Status::NO_ACK_REQUIRED; break;
            case NO_EXPLICIT_ACK : throw cRuntimeError("Unimplemented"); /* TODO ACKED by default? */ break;
            default: throw cRuntimeError("Unknown Ack Policy = %d", dataHeader->getAckPolicy());
        }
    }
    else
        mgmtAckStatuses[std::make_pair(header->getReceiverAddress(), SequenceControlField(header->getSequenceNumber().get(), header->getFragmentNumber()))] = Status::WAITING_FOR_NORMAL_ACK;
}

void QosAckHandler::processTransmittedBlockAckReq(const Ptr<const Ieee80211BlockAckReq>& blockAckReq, const OriginatorBlockAckAgreement *agreement)
{
    for (auto& ackStatus : ackStatuses) {
        if (ackStatus.first.first != blockAckReq->getReceiverAddress())
            continue;
        auto tid = ackStatus.first.second.first;
        auto seqCtrlField = ackStatus.first.second.second;
        auto sequence = SequenceNumberCyclic(seqCtrlField.getSequenceNumber());
        if (agreement && !agreement->containsSequence(sequence))
            continue;
        auto& status = ackStatus.second;
        if (auto basicBlockAckReq = dynamicPtrCast<const Ieee80211BasicBlockAckReq>(blockAckReq)) {
            if (basicBlockAckReq->getTidInfo() == tid) {
                auto startingSeqNum = basicBlockAckReq->getStartingSequenceNumber();
                if (status == Status::BLOCK_ACK_NOT_YET_REQUESTED && OriginatorBlockAckAgreement::isInBitmap(sequence, startingSeqNum))
                    status = Status::WAITING_FOR_BLOCK_ACK;
            }
        }
        else if (auto compressedBlockAckReq = dynamicPtrCast<const Ieee80211CompressedBlockAckReq>(blockAckReq)) {
            if (compressedBlockAckReq->getTidInfo() == tid) {
                auto startingSeqNum = compressedBlockAckReq->getStartingSequenceNumber();
                if (OriginatorBlockAckAgreement::isInBitmap(sequence, startingSeqNum) && seqCtrlField.getFragmentNumber() == 0) {
                    if (status == Status::BLOCK_ACK_NOT_YET_REQUESTED)
                        status = Status::WAITING_FOR_BLOCK_ACK;
                    auto repoll = compressedRepoll.find(ackStatus.first);
                    if (repoll != compressedRepoll.end())
                        repoll->second = false;
                }
            }
        }
        else
            throw cRuntimeError("Multi-TID BlockReq is unimplemented");
    }
}

bool QosAckHandler::isEligibleToTransmit(const Ptr<const Ieee80211DataOrMgmtHeader>& header)
{
    QosAckHandler::Status status;
    if (header->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(header);
        status = getQoSDataAckStatus(dataHeader);
    }
    else
        status = getMgmtOrNonQoSAckStatus(header);
    return status == QosAckHandler::Status::NO_ACK_REQUIRED ||
           status == QosAckHandler::Status::NORMAL_ACK_NOT_ARRIVED ||
           status == QosAckHandler::Status::BLOCK_ACK_NOT_ARRIVED ||
           status == QosAckHandler::Status::BLOCK_ACK_ARRIVED_UNACKED ||
           status == QosAckHandler::Status::FRAME_NOT_YET_TRANSMITTED;
}

bool QosAckHandler::isOutstandingFrame(const Ptr<const Ieee80211DataOrMgmtHeader>& header)
{
    if (header->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(header);
        auto status = getQoSDataAckStatus(dataHeader);
        auto id = std::make_pair(dataHeader->getReceiverAddress(), std::make_pair(dataHeader->getTid(),
            SequenceControlField(dataHeader->getSequenceNumber().get(), dataHeader->getFragmentNumber())));
        auto repoll = compressedRepoll.find(id);
        return status == QosAckHandler::Status::BLOCK_ACK_NOT_YET_REQUESTED ||
            (status == Status::WAITING_FOR_BLOCK_ACK && repoll != compressedRepoll.end() && repoll->second);
    }
    else
        return false;
}

void QosAckHandler::frameGotInProgress(const Ptr<const Ieee80211DataOrMgmtHeader>& dataOrMgmtHeader)
{
    if (dataOrMgmtHeader->getType() == ST_DATA_WITH_QOS) {
        auto dataHeader = dynamicPtrCast<const Ieee80211DataHeader>(dataOrMgmtHeader);
        auto id = std::make_pair(dataHeader->getReceiverAddress(), std::make_pair(dataHeader->getTid(), SequenceControlField(dataHeader->getSequenceNumber().get(), dataHeader->getFragmentNumber())));
        auto status = getQoSDataAckStatus(id);
        ASSERT(status != Status::WAITING_FOR_NORMAL_ACK && status != Status::BLOCK_ACK_NOT_YET_REQUESTED && status != Status::WAITING_FOR_BLOCK_ACK);
        compressedRepoll.erase(id);
        ackStatuses[id] = Status::FRAME_NOT_YET_TRANSMITTED;
    }
    else {
        auto id = std::make_pair(dataOrMgmtHeader->getReceiverAddress(), SequenceControlField(dataOrMgmtHeader->getSequenceNumber().get(), dataOrMgmtHeader->getFragmentNumber()));
        auto status = getMgmtOrNonQoSAckStatus(id);
        ASSERT(status != Status::WAITING_FOR_NORMAL_ACK);
        mgmtAckStatuses[id] = Status::FRAME_NOT_YET_TRANSMITTED;
    }
}

std::string QosAckHandler::getStatusString(Status status)
{
    switch (status) {
        case Status::FRAME_NOT_YET_TRANSMITTED: return "FRAME_NOT_YET_TRANSMITTED";
        case Status::NO_ACK_REQUIRED: return "NO_ACK_REQUIRED";
        case Status::BLOCK_ACK_NOT_YET_REQUESTED: return "BLOCK_ACK_NOT_YET_REQUESTED";
        case Status::WAITING_FOR_NORMAL_ACK: return "WAITING_FOR_NORMAL_ACK";
        case Status::NORMAL_ACK_NOT_ARRIVED: return "NORMAL_ACK_NOT_ARRIVED";
        case Status::BLOCK_ACK_ARRIVED_UNACKED: return "BLOCK_ACK_ARRIVED_UNACKED";
        case Status::BLOCK_ACK_ARRIVED_ACKED: return "BLOCK_ACK_ARRIVED_ACKED";
        case Status::WAITING_FOR_BLOCK_ACK: return "WAITING_FOR_BLOCK_ACK";
        case Status::NORMAL_ACK_ARRIVED: return "NORMAL_ACK_ARRIVED";
        default: throw cRuntimeError("Unknown status");
    }
}

void QosAckHandler::printAckStatuses()
{
    for (auto ackStatus : ackStatuses) {
        std::cout << "Seq Num = " << ackStatus.first.second.second.getSequenceNumber() << " " << "Frag Num = " << (int)ackStatus.first.second.second.getFragmentNumber() << std::endl;
        std::cout << "Status = " << getStatusString(ackStatus.second) << std::endl;
    }
    std::cout << "=========================================" << std::endl;
}

} /* namespace ieee80211 */
} /* namespace inet */
