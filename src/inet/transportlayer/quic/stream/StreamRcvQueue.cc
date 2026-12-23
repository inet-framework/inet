//
// Copyright (C) 2019-2024 Timo Völker, Ekaterina Volodina
// Copyright (C) 2025 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "StreamRcvQueue.h"

namespace inet {
namespace quic {

StreamRcvQueue::StreamRcvQueue(Stream *stream, Statistics *stats)
{
    this->stream = stream;
    reorderBuffer.clear();
    reorderBuffer.setExpectedOffset(B(startSeq));

    this->stats = stats;
    this->streamRcvFrameStartOffsetStat = stats->createStatisticEntry("streamRcvFrameStartOffset");
    this->streamRcvFrameEndOffsetStat = stats->createStatisticEntry("streamRcvFrameEndOffset");
}

StreamRcvQueue::~StreamRcvQueue()
{
}

void StreamRcvQueue::push(Ptr<const Chunk> data, uint64_t offset)
{

    numStreamFramesReceived++;

    uint64_t dataStartOffset = offset;
    uint64_t dataEndOffset = offset + offsetToSeq(data->getChunkLength());

    stats->getMod()->emit(streamRcvFrameStartOffsetStat, dataStartOffset);
    stats->getMod()->emit(streamRcvFrameEndOffsetStat, dataEndOffset);


    CHUNK_CHECK_USAGE(data != nullptr, "data is nullptr");
    CHUNK_CHECK_USAGE(data->getChunkLength() > b(0), "data is empty");

    // A STREAM frame can repeat data that is buffered or already delivered
    // (RFC 9000 section 2.2), e.g. a retransmission after a spurious loss that
    // also carries new data. Drop the delivered part; ChunkBuffer::replace
    // merges any overlap with buffered regions.
    uint64_t expectedOffset = offsetToSeq(reorderBuffer.getExpectedOffset());
    if (dataEndOffset <= expectedOffset) {
        numDuplFrames++;
        return;
    }
    if (dataStartOffset < expectedOffset) {
        data = data->peek(B(expectedOffset - dataStartOffset), B(dataEndOffset - expectedOffset));
        offset = expectedOffset;
    }
    reorderBuffer.replace(B(offset), data);
}

bool StreamRcvQueue::hasDataForApp()
{
    if (!reorderBuffer.isEmpty()){
        return (offsetToSeq(reorderBuffer.getAvailableDataLength()) > 0);
    }
    return false;
}

const Ptr<const Chunk> StreamRcvQueue::pop(B dataSize)
{

    if (reorderBuffer.isEmpty()) return nullptr;

    B length;
    if(dataSize == B(0)){ //0 = infinity
        length = reorderBuffer.getAvailableDataLength();
    }else{
        length = std::min(B(reorderBuffer.getAvailableDataLength()), dataSize);
    }

    Ptr<const Chunk> chunk = reorderBuffer.popAvailableData(length);
    return chunk;
}


} /* namespace quic */
} /* namespace inet */
