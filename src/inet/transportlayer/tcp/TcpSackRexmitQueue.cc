//
// Copyright (C) 2009-2010 Thomas Reschka
// Copyright (C) 2011 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/transportlayer/tcp/TcpSackRexmitQueue.h"

namespace inet {

namespace tcp {

TcpSackRexmitQueue::TcpSackRexmitQueue()
{
    conn = nullptr;
    begin = end = 0;
}

TcpSackRexmitQueue::~TcpSackRexmitQueue()
{
    while (!rexmitQueue.empty())
        rexmitQueue.pop_front();
}

void TcpSackRexmitQueue::init(uint32_t seqNum)
{
    invalidateCounters();
    begin = seqNum;
    end = seqNum;
}

std::string TcpSackRexmitQueue::str() const
{
    std::stringstream out;

    out << "[" << begin << ".." << end << ")";
    return out.str();
}

std::string TcpSackRexmitQueue::detailedInfo() const
{
    std::stringstream out;
    out << str() << endl;

    uint j = 1;

    for (const auto& elem : rexmitQueue) {
        out << j << ". region: [" << elem.beginSeqNum << ".." << elem.endSeqNum
            << ") \t sacked=" << elem.sacked << "\t rexmitted=" << elem.rexmitted
            << endl;
        j++;
    }
    return out.str();
}

void TcpSackRexmitQueue::discardFrom(uint32_t seqNum)
{
    invalidateCounters();
    ASSERT(seqLE(begin, seqNum) && seqLE(seqNum, end));

    for (auto i = rexmitQueue.begin(); i != rexmitQueue.end(); ) {
        if (seqGE(i->beginSeqNum, seqNum))
            i = rexmitQueue.erase(i);
        else {
            if (seqGreater(i->endSeqNum, seqNum))
                i->endSeqNum = seqNum;
            ++i;
        }
    }
    for (auto s = xmitSegmentStarts.begin(); s != xmitSegmentStarts.end(); )
        s = seqGE(*s, seqNum) ? xmitSegmentStarts.erase(s) : std::next(s);
    end = seqNum;

    ASSERT(checkQueue());
}

void TcpSackRexmitQueue::discardUpTo(uint32_t seqNum)
{
    invalidateCounters();
    ASSERT(seqLE(begin, seqNum) && seqLE(seqNum, end));

    if (!rexmitQueue.empty()) {
        auto i = rexmitQueue.begin();

        while ((i != rexmitQueue.end()) && seqLE(i->endSeqNum, seqNum)) // discard/delete regions from rexmit queue, which have been acked
            i = rexmitQueue.erase(i);

        // prune recorded transmission boundaries the same way
        for (auto s = xmitSegmentStarts.begin(); s != xmitSegmentStarts.end(); )
            s = seqLess(*s, seqNum) ? xmitSegmentStarts.erase(s) : std::next(s);

        if (i != rexmitQueue.end()) {
            ASSERT(seqLE(i->beginSeqNum, seqNum) && seqLess(seqNum, i->endSeqNum));
            i->beginSeqNum = seqNum;
        }
    }

    // conn is null only when the queue is exercised standalone (unit tests); the
    // inferred-SACK emulation below is a connection-level concern.
    if (conn != nullptr && !conn->getState()->sack_enabled && !rexmitQueue.empty()) {
        auto& head = rexmitQueue.front();
        if (head.sacked) {
            // The first unacknowledged segment cannot be SACKed, otherwise the
            // cumulative ACK would cover it: the duplicate ACK stands for a later
            // segment, so the mark moves to the next segment. The number of
            // inferred SACKs then falls by the acknowledged segments but one, as in
            // Linux tcp_remove_reno_sacks(). The head is not lost for that reason.
            head.sacked = false;
            addInferredSack();
        }
    }

    begin = seqNum;

    // TESTING queue:
    ASSERT(checkQueue());
}

void TcpSackRexmitQueue::enqueueSentData(uint32_t fromSeqNum, uint32_t toSeqNum)
{
    invalidateCounters();
    ASSERT(seqLE(begin, fromSeqNum) && seqLE(fromSeqNum, end));

    bool found = false;
    Region region;

    EV_INFO << "rexmitQ: " << str() << " enqueueSentData [" << fromSeqNum << ".." << toSeqNum << ")\n";

    ASSERT(seqLess(fromSeqNum, toSeqNum));

    if (rexmitQueue.empty() || (end == fromSeqNum)) {
        xmitSegmentStarts.insert(fromSeqNum); // original transmission boundary (skb start)
        region.beginSeqNum = fromSeqNum;
        region.endSeqNum = toSeqNum;
        region.lost = false;
        region.sacked = false;
        region.rexmitted = false;
        region.firstSentTime = region.lastSentTime = simTime();
        region.lastSentEvent = getSimulation()->getEventNumber();
        region.transmitCount = 1;
        rexmitQueue.push_back(region);
        found = true;
        fromSeqNum = toSeqNum;
    }
    else {
        auto i = rexmitQueue.begin();

        while (i != rexmitQueue.end() && seqLE(i->endSeqNum, fromSeqNum))
            i++;

        ASSERT(i != rexmitQueue.end());
        ASSERT(seqLE(i->beginSeqNum, fromSeqNum) && seqLess(fromSeqNum, i->endSeqNum));

        if (i->beginSeqNum != fromSeqNum) {
            // chunk item
            region = *i;
            region.endSeqNum = fromSeqNum;
            rexmitQueue.insert(i, region);
            i->beginSeqNum = fromSeqNum;
        }

        while (i != rexmitQueue.end() && seqLE(i->endSeqNum, toSeqNum)) {
            i->rexmitted = true;
            i->lastSentTime = simTime();
            i->lastSentEvent = getSimulation()->getEventNumber();
            i->transmitCount++;
            fromSeqNum = i->endSeqNum;
            found = true;
            i++;
        }

        if (fromSeqNum != toSeqNum) {
            bool beforeEnd = (i != rexmitQueue.end());

            ASSERT(i == rexmitQueue.end() || seqLess(i->beginSeqNum, toSeqNum));

            region.beginSeqNum = fromSeqNum;
            region.endSeqNum = toSeqNum;
            region.lost = beforeEnd ? i->lost : false;
            region.sacked = beforeEnd ? i->sacked : false;
            region.everSacked = beforeEnd ? i->everSacked : false;
            region.rexmitted = beforeEnd;
            // a fragment split off *i is a retransmission of *i, so it inherits its
            // transmit history; firstSentTime must stay the ORIGINAL send time for
            // RACK's Karn check and Vegas' RTT sampling
            region.firstSentTime = beforeEnd ? i->firstSentTime : simTime();
            region.lastSentTime = simTime();
            region.lastSentEvent = getSimulation()->getEventNumber();
            region.transmitCount = beforeEnd ? i->transmitCount + 1 : 1;
            rexmitQueue.insert(i, region);
            found = true;
            fromSeqNum = toSeqNum;

            if (beforeEnd)
                i->beginSeqNum = toSeqNum;
        }
    }

    ASSERT(fromSeqNum == toSeqNum);

    if (!found) {
        EV_DEBUG << "Not found enqueueSentData(" << fromSeqNum << ", " << toSeqNum << ")\nThe Queue is:\n" << detailedInfo();
    }

    ASSERT(found);

    begin = rexmitQueue.front().beginSeqNum;
    end = rexmitQueue.back().endSeqNum;

    // TESTING queue:
    ASSERT(checkQueue());

//    tcpEV << "rexmitQ: rexmitQLength=" << getQueueLength() << "\n";
}

bool TcpSackRexmitQueue::checkQueue() const
{
    uint32_t b = begin;
    bool f = true;

    for (const auto& elem : rexmitQueue) {
        f = f && (b == elem.beginSeqNum);
        f = f && seqLess(elem.beginSeqNum, elem.endSeqNum);
        b = elem.endSeqNum;
    }

    f = f && (b == end);

    if (!f) {
        EV_DEBUG << "Invalid Queue\nThe Queue is:\n" << detailedInfo();
    }

    return f;
}

uint32_t TcpSackRexmitQueue::setSackedBit(uint32_t fromSeqNum, uint32_t toSeqNum)
{
    invalidateCounters();
    // lowest sequence number this call NEWLY marked sacked, skipping regions that
    // were ever retransmitted (a SACK for a retransmission is ambiguous, Linux's
    // !TCPCB_RETRANS rule); 0 = nothing new. Regions are kept in sequence order, so
    // the first hit is the lowest. Consumed by the caller's reordering detection
    // (a new SACK below the prior FACK proves reordering) and by F-RTO (the original
    // flight arrived). "Newly" and "ever retransmitted" hold across an RTO: the RTO
    // clears 'sacked' and 'rexmitted', but a block that the receiver reported before
    // the RTO and reports again is no new evidence (Linux FLAG_ORIG_SACK_ACKED).
    uint32_t newlySackedLow = 0;
    if (seqLess(fromSeqNum, begin))
        fromSeqNum = begin;

    ASSERT(seqLess(fromSeqNum, end));
    ASSERT(seqLess(begin, toSeqNum) && seqLE(toSeqNum, end));
    ASSERT(seqLess(fromSeqNum, toSeqNum));

    bool found = false;

    if (!rexmitQueue.empty()) {
        auto i = rexmitQueue.begin();

        while (i != rexmitQueue.end() && seqLE(i->endSeqNum, fromSeqNum))
            i++;

        ASSERT(i != rexmitQueue.end() && seqLE(i->beginSeqNum, fromSeqNum) && seqLess(fromSeqNum, i->endSeqNum));

        if (i->beginSeqNum != fromSeqNum) {
            Region region = *i;

            region.endSeqNum = fromSeqNum;
            rexmitQueue.insert(i, region);
            i->beginSeqNum = fromSeqNum;
        }

        while (i != rexmitQueue.end() && seqLE(i->endSeqNum, toSeqNum)) {
            if (seqGE(i->beginSeqNum, fromSeqNum)) { // Search region in queue!
                found = true;
                if (!i->sacked && !i->everSacked && i->transmitCount <= 1 && newlySackedLow == 0)
                    newlySackedLow = i->beginSeqNum;
                i->lost = false;
                i->sacked = true; // set sacked bit
                i->everSacked = true;
            }

            i++;
        }

        if (i != rexmitQueue.end() && seqLess(i->beginSeqNum, toSeqNum) && seqLess(toSeqNum, i->endSeqNum)) {
            Region region = *i;

            region.endSeqNum = toSeqNum;
            region.lost = false;
            region.sacked = true;
            region.everSacked = true;
            rexmitQueue.insert(i, region);
            i->beginSeqNum = toSeqNum;
        }
    }

    if (!found)
        EV_DETAIL << "FAILED to set sacked bit for region: [" << fromSeqNum << ".." << toSeqNum << "). Not found in retransmission queue.\n";

    ASSERT(checkQueue());
    return newlySackedLow;
}

bool TcpSackRexmitQueue::getSackedBit(uint32_t seqNum) const
{
    ASSERT(seqLE(begin, seqNum) && seqLE(seqNum, end));

    RexmitQueue::const_iterator i = rexmitQueue.begin();

    if (end == seqNum)
        return false;

    while (i != rexmitQueue.end() && seqLE(i->endSeqNum, seqNum))
        i++;

    ASSERT((i != rexmitQueue.end()) && seqLE(i->beginSeqNum, seqNum) && seqLess(seqNum, i->endSeqNum));

    return i->sacked;
}

uint32_t TcpSackRexmitQueue::getHighestSackedSeqNum() const
{
    for (RexmitQueue::const_reverse_iterator i = rexmitQueue.rbegin(); i != rexmitQueue.rend(); i++) {
        if (i->sacked)
            return i->endSeqNum;
    }

    return begin;
}

uint32_t TcpSackRexmitQueue::getHighestRexmittedSeqNum() const
{
    for (RexmitQueue::const_reverse_iterator i = rexmitQueue.rbegin(); i != rexmitQueue.rend(); i++) {
        if (i->rexmitted)
            return i->endSeqNum;
    }

    return begin;
}

simtime_t TcpSackRexmitQueue::getLatestSendTimeOfOriginals(uint32_t fromSeqNum, uint32_t toSeqNum, bool karnRule) const
{
    simtime_t latestSendTime = -1;
    for (const auto& region : rexmitQueue) {
        if (!seqLess(region.beginSeqNum, toSeqNum))
            break;
        if (!seqGreater(region.endSeqNum, fromSeqNum))
            continue;
        if (region.transmitCount > 1) {
            if (karnRule)
                return -1;
            continue;
        }
        if (region.sacked || region.everSacked)
            continue;
        if (region.lastSentTime > latestSendTime)
            latestSendTime = region.lastSentTime;
    }
    return latestSendTime;
}

uint32_t TcpSackRexmitQueue::checkRexmitQueueForSackedOrRexmittedSegments(uint32_t fromSeqNum) const
{
    ASSERT(seqLE(begin, fromSeqNum) && seqLE(fromSeqNum, end));

    if (rexmitQueue.empty() || (end == fromSeqNum))
        return 0;

    RexmitQueue::const_iterator i = rexmitQueue.begin();
    uint32_t bytes = 0;

    while (i != rexmitQueue.end() && seqLE(i->endSeqNum, fromSeqNum))
        i++;

    while (i != rexmitQueue.end() && ((i->sacked || i->rexmitted))) {
        ASSERT(seqLE(i->beginSeqNum, fromSeqNum) && seqLess(fromSeqNum, i->endSeqNum));

        bytes += (i->endSeqNum - fromSeqNum);
        fromSeqNum = i->endSeqNum;
        i++;
    }

    return bytes;
}

uint32_t TcpSackRexmitQueue::getStartOfNextSackedSegment(uint32_t fromSeqNum, uint32_t toSeqNum) const
{
    // RFC 2018 section 5: the SACKed flags go on "for all segments in the retransmission queue
    // that are wholly contained within" a SACK block; a SACK of a part of a segment marks no segment
    for (auto start = xmitSegmentStarts.upper_bound(fromSeqNum); start != xmitSegmentStarts.end() && seqLess(*start, toSeqNum); ++start) {
        auto next = std::next(start);
        uint32_t segmentEnd = next != xmitSegmentStarts.end() ? *next : end;
        bool sacked = true;
        for (const auto& region : rexmitQueue) {
            if (seqLE(region.endSeqNum, *start))
                continue;
            if (!seqLess(region.beginSeqNum, segmentEnd))
                break;
            if (!region.sacked) {
                sacked = false;
                break;
            }
        }
        if (sacked)
            return *start;
    }
    return toSeqNum;
}

void TcpSackRexmitQueue::markHeadLost()
{
    invalidateCounters();
    ASSERT(!rexmitQueue.empty());
    rexmitQueue.begin()->lost = true;
}

void TcpSackRexmitQueue::resetLostBit()
{
    invalidateCounters();
    for (auto& elem : rexmitQueue)
        elem.lost = false;
}

void TcpSackRexmitQueue::markLost(uint32_t fromSeqNum, uint32_t toSeqNum)
{
    invalidateCounters();
    if (seqLess(fromSeqNum, begin))
        fromSeqNum = begin;

    if (seqLE(toSeqNum, fromSeqNum))
        return;

    ASSERT(seqLess(fromSeqNum, end));
    ASSERT(seqLE(toSeqNum, end));

    if (!rexmitQueue.empty()) {
        auto i = rexmitQueue.begin();

        while (i != rexmitQueue.end() && seqLE(i->endSeqNum, fromSeqNum))
            i++;

        ASSERT(i != rexmitQueue.end() && seqLE(i->beginSeqNum, fromSeqNum) && seqLess(fromSeqNum, i->endSeqNum));

        if (i->beginSeqNum != fromSeqNum) { // split off the tail so lost applies exactly from fromSeqNum
            Region region = *i;

            region.endSeqNum = fromSeqNum;
            rexmitQueue.insert(i, region);
            i->beginSeqNum = fromSeqNum;
        }

        while (i != rexmitQueue.end() && seqLE(i->endSeqNum, toSeqNum)) {
            if (seqGE(i->beginSeqNum, fromSeqNum) && !i->sacked)
                i->lost = true;

            i++;
        }

        if (i != rexmitQueue.end() && seqLess(i->beginSeqNum, toSeqNum) && seqLess(toSeqNum, i->endSeqNum)) {
            Region region = *i;

            region.endSeqNum = toSeqNum;
            region.lost = !region.sacked;
            rexmitQueue.insert(i, region);
            i->beginSeqNum = toSeqNum;
        }
    }

    ASSERT(checkQueue());
}

void TcpSackRexmitQueue::resetSackedBit()
{
    invalidateCounters();
    for (auto& elem : rexmitQueue)
        elem.sacked = false; // reset sacked bit
}

void TcpSackRexmitQueue::resetRexmittedBit()
{
    invalidateCounters();
    for (auto& elem : rexmitQueue)
        elem.rexmitted = false; // reset rexmitted bit
}

uint32_t TcpSackRexmitQueue::getTotalAmountOfSackedBytes() const
{
    uint32_t bytes = 0;

    for (const auto& elem : rexmitQueue) {
        if (elem.sacked)
            bytes += (elem.endSeqNum - elem.beginSeqNum);
    }

    return bytes;
}

uint32_t TcpSackRexmitQueue::getAmountOfSackedBytes(uint32_t fromSeqNum) const
{
    ASSERT(seqLE(begin, fromSeqNum) && seqLE(fromSeqNum, end));

    uint32_t bytes = 0;
    RexmitQueue::const_reverse_iterator i = rexmitQueue.rbegin();

    for (; i != rexmitQueue.rend() && seqLE(fromSeqNum, i->beginSeqNum); i++) {
        if (i->sacked)
            bytes += (i->endSeqNum - i->beginSeqNum);
    }

    if (i != rexmitQueue.rend()
        && seqLess(i->beginSeqNum, fromSeqNum) && seqLess(fromSeqNum, i->endSeqNum) && i->sacked)
    {
        bytes += (i->endSeqNum - fromSeqNum);
    }

    return bytes;
}

uint32_t TcpSackRexmitQueue::getNumOfDiscontiguousSacks(uint32_t fromSeqNum) const
{
    ASSERT(seqLE(begin, fromSeqNum) && seqLE(fromSeqNum, end));

    if (rexmitQueue.empty() || (fromSeqNum == end))
        return 0;

    RexmitQueue::const_iterator i = rexmitQueue.begin();
    uint32_t counter = 0;

    while (i != rexmitQueue.end() && seqLE(i->endSeqNum, fromSeqNum)) // search for seqNum
        i++;

    // search for discontiguous sacked regions
    bool prevSacked = false;

    while (i != rexmitQueue.end()) {
        if (i->sacked && !prevSacked)
            counter++;

        prevSacked = i->sacked;
        i++;
    }

    return counter;
}

uint32_t TcpSackRexmitQueue::getNumOfSackedSegments() const
{
    // the regions are contiguous from begin to end (checkQueue()), and a SACK block can split
    // a segment into several regions, or a region can hold several segments
    uint32_t count = 0;
    auto nextStart = xmitSegmentStarts.upper_bound(begin);
    bool segmentSacked = true;
    for (const auto& region : rexmitQueue) {
        uint32_t seqNum = region.beginSeqNum;
        while (seqNum != region.endSeqNum) {
            uint32_t segmentEnd = nextStart != xmitSegmentStarts.end() ? *nextStart : end;
            seqNum = seqLess(segmentEnd, region.endSeqNum) ? segmentEnd : region.endSeqNum;
            segmentSacked = segmentSacked && region.sacked;
            if (seqNum == segmentEnd) {
                if (segmentSacked)
                    count++;
                segmentSacked = true;
                if (nextStart != xmitSegmentStarts.end())
                    ++nextStart;
            }
        }
    }
    return count;
}

void TcpSackRexmitQueue::checkSackBlock(uint32_t fromSeqNum, uint32_t& length, bool& sacked, bool& rexmitted) const
{
    ASSERT(seqLE(begin, fromSeqNum) && seqLess(fromSeqNum, end));

    RexmitQueue::const_iterator i = rexmitQueue.begin();

    while (i != rexmitQueue.end() && seqLE(i->endSeqNum, fromSeqNum)) // search for seqNum
        i++;

    ASSERT(i != rexmitQueue.end());
    ASSERT(seqLE(i->beginSeqNum, fromSeqNum) && seqLess(fromSeqNum, i->endSeqNum));

    length = (i->endSeqNum - fromSeqNum);
    sacked = i->sacked;
    rexmitted = i->rexmitted;
}

void TcpSackRexmitQueue::addInferredSack()
{
    invalidateCounters();
    if (rexmitQueue.empty())
        return;
    // Skip the head, which is assumed to be lost, and the lost segments: the
    // inferred SACKs and the lost segments together cannot exceed the outstanding
    // segments (Linux tcp_limit_reno_sacked()). After a timeout, when all
    // outstanding data is lost, a duplicate ACK adds no inferred SACK.
    auto i = ++rexmitQueue.begin();
    while (i != rexmitQueue.end() && (i->sacked || i->lost))
        i++;
    if (i != rexmitQueue.end())
        i->sacked = true;
}

void TcpSackRexmitQueue::updateLost()
{
    invalidateCounters();
    int numSacked = 0;
    for (auto it = rexmitQueue.rbegin(); it != rexmitQueue.rend(); it++) {
        if (it->sacked)
            numSacked++;
        if (numSacked >= conn->getState()->reordering && !it->sacked)
            it->lost = true;
    }
}

void TcpSackRexmitQueue::updateCounters() const
{
#ifdef NDEBUG
    if (countersValid)
        return;
#endif
    uint32_t lost = 0, sacked = 0, retrans = 0;
    for (auto& region : rexmitQueue) {
        uint32_t length = region.endSeqNum - region.beginSeqNum;
        if (region.lost)
            lost += length;
        if (region.sacked)
            sacked += length;
        if (region.rexmitted)
            retrans += length;
    }
    // a debug build walks the queue at each read, so a method that changes the
    // queue but forgets invalidateCounters() fails here
    ASSERT(!countersValid || (lost == lostBytes && sacked == sackedBytes && retrans == retransBytes));
    lostBytes = lost;
    sackedBytes = sacked;
    retransBytes = retrans;
    countersValid = true;
}

uint32_t TcpSackRexmitQueue::getLost() const
{
    updateCounters();
    return lostBytes;
}

uint32_t TcpSackRexmitQueue::getSacked() const
{
    updateCounters();
    return sackedBytes;
}

uint32_t TcpSackRexmitQueue::getRetrans() const
{
    updateCounters();
    return retransBytes;
}

const TcpSackRexmitQueue::Region& TcpSackRexmitQueue::getRegion(uint32_t seqNum) const
{
    ASSERT(seqLE(begin, seqNum) && seqLess(seqNum, end));

    RexmitQueue::const_iterator i = rexmitQueue.begin();

    while (i != rexmitQueue.end() && seqLE(i->endSeqNum, seqNum)) // search for seqNum
        i++;

    ASSERT(i != rexmitQueue.end());
    ASSERT(seqLE(i->beginSeqNum, seqNum) && seqLess(seqNum, i->endSeqNum));

    return *i;
}

void TcpSackRexmitQueue::clearRexmitted(uint32_t fromSeqNum, uint32_t toSeqNum)
{
    invalidateCounters();
    // RACK decided a RETRANSMISSION itself was lost (its send time matured
    // against the reordering window): Linux tcp_mark_skb_lost clears
    // TCPCB_SACKED_RETRANS (retrans_out--), which is what re-arms
    // tcp_xmit_retransmit_queue to send the range again. The lost mark stays.
    for (auto& region : rexmitQueue) {
        if (seqGE(region.beginSeqNum, toSeqNum))
            break;
        if (seqGE(region.beginSeqNum, fromSeqNum) && region.rexmitted && !region.sacked)
            region.rexmitted = false;
    }
}

} // namespace tcp

} // namespace inet

