//
// Observers of the stimuli of the two detectors of HyStart, for the parameter tests of TcpCubic.
// A check that HyStart found no exit (state.hystart_found == false) passes also when the stimulus
// of a detector never comes, so such a test first observes the stimulus. An observer watches the
// data segments and the ACKs of one connection at the TCP of the sender, and matches the ACK at
// which the stimulus is complete.
//
// The source is Linux tcp_cubic.c (7.1.3). For each ACK that acknowledges new data and gives an
// RTT sample, in slow start (cwnd < ssthresh, tcp_in_slow_start()), cubictcp_acked() calls
// hystart_update() (tcp_cubic.c:449-473):
//
// - delay_min is the smallest RTT sample of the connection (tcp_cubic.c:467-469). Linux takes the
//   sample of an ACK from the newest segment that it acknowledges ("RTT of last (S)ACKed
//   packet", tcp_input.c:3483, 3713-3715), the model from the oldest
//   (TcpCubic::processAckRttSample()), and neither from an ACK of a retransmitted segment. The
//   observers take both: the sample of the newest segment is never larger than the sample of the
//   oldest, so a bound that holds for the newest sample against the smallest oldest sample holds
//   for both ways.
// - A round starts at the first ACK that acknowledges beyond end_seq, the snd_nxt at the start of
//   the round before (tcp_cubic.c:118-126, 389-390). So with seq0 the highest sequence number sent
//   at an ACK, a round starts at the latest by the ACK A1 that first acknowledges beyond seq0; with
//   seq1 the highest sequence number sent at A1, that round ends by the ACK A2 that first
//   acknowledges beyond seq1, and with seq2 the one at A2, the next round ends by A3.
// - Below hystart_low_window (16) segments no detector acts (tcp_cubic.c:57, 392-394).
// - Detector 1, the ACK train (tcp_cubic.c:396-426): an ACK at most hystart_ack_delta after the
//   last ACK of the train extends the train, and the train ends slow start when it reaches more
//   than (delay_min + ack_delay) / 2 past the start of the round; ack_delay is at most 1 ms
//   (tcp_cubic.c:372-381). The model ends it at delay_min past the start of the round
//   (TcpCubic::hystartUpdate()).
// - Detector 2, the delay increase (tcp_cubic.c:428-445): from the ninth sample of a round on
//   (HYSTART_MIN_SAMPLES 8), slow start ends when the smallest sample of the round is more than
//   clamp(delay_min / 8, 4 ms, 16 ms) above delay_min (tcp_cubic.c:44-47).
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#ifndef __INET_PROTOCOLTEST_TCPHYSTARTSTIMULUS_H
#define __INET_PROTOCOLTEST_TCPHYSTARTSTIMULUS_H

#include <algorithm>
#include <map>
#include <string>

#include "EventPattern.h"
#include "PacketField.h"
#include "TcpMutations.h"

namespace inet {
namespace protocoltest {

class TcpHystartStimulus
{
  public:
    // connection: the path of the connection module of the sender, as assertModule() reads it
    // ("host1.tcp.conn-*" is the newest connection of host1); peerPort: the port of the receiver.
    TcpHystartStimulus(const char *connection, int peerPort) : connection(connection), peerPort(peerPort) {}

    // For a guard on packetSentToLower at the TCP of the sender: records the time of the first
    // transmission of each data segment of the connection. Never matches.
    bool recordSegment(const MatchContext& context)
    {
        const Packet *packet = context.event.packet;
        if (packet == nullptr)
            return false;
        const auto& header = tcpHeaderOf(packet);
        uint32_t length = packet->getByteLength() - B(header->getHeaderLength()).get();
        if (header->getDestPort() != peerPort || header->getSynBit() || length == 0)
            return false;
        uint32_t sequenceNumber = header->getSequenceNo();
        auto it = segments.find(sequenceNumber);
        if (it == segments.end())
            segments[sequenceNumber] = Segment{sequenceNumber + length, context.event.time.dbl()};
        else
            it->second.sentAt = -1; // sent again: no RTT sample from it
        if (!anySent) {
            unacknowledged = sequenceNumber;
            highestSent = sequenceNumber + length;
            anySent = true;
        }
        else if (inet::tcp::seqGreater(sequenceNumber + length, highestSent))
            highestSent = sequenceNumber + length;
        return false;
    }

    // For a step on packetReceivedFromLower at the TCP of the sender: matches the ACK at which an
    // ACK train has filled a whole round. That is a run of ACKs of new data, each more than minGap
    // (-1: any gap) and at most maxGap after the ACK of new data before it, all in slow start at a
    // window of at least 16 segments, which reaches more than the smallest RTT sample plus 1 ms
    // past A1. A round starts in the run by A1, so the ACK-train detector with an ack delta of
    // maxGap or more ends slow start in the run; with an ack delta of minGap or less, no ACK of
    // the run extends a train.
    bool atAckTrain(const MatchContext& context, double minGap, double maxGap)
    {
        uint32_t ackNumber;
        double oldest, newest;
        if (!takeSamples(context, ackNumber, oldest, newest))
            return false;
        double now = context.event.time.dbl();
        double gap = lastAckAt < 0 ? -1 : now - lastAckAt;
        lastAckAt = now;
        if (!isInSlowStartFromLowWindow()) {
            inRun = false;
            return false;
        }
        if (!inRun || gap < 0 || (minGap >= 0 && gap <= minGap) || gap > maxGap) {
            startRun();
            return false;
        }
        if (phase == 0 && inet::tcp::seqGreater(ackNumber, mark)) {
            phase = 1;
            a1At = now;
        }
        if (phase >= 1 && now - a1At > smallestRtt + 0.001) {
            EV_INFO << "HyStart stimulus: an ACK train from " << runStartAt << " s to " << now << " s, A1 at " << a1At
                    << " s, the smallest RTT sample " << smallestRtt << " s\n";
            if (trainAt < 0)
                trainAt = now;
            return true;
        }
        return false;
    }

    // For the step that observes the end of slow start, the first value of the ssthresh signal
    // below infinity, beside a guard that runs followAckTrain() with the same gaps: true when the
    // ACK that ended slow start extended a run of atAckTrain() and came no later than the ACK at
    // which atAckTrain() first matches in the run. A round starts in the run by A1, so an
    // ACK-train detector with an ack delta of maxGap or more ends slow start in the run by that
    // ACK; an exit at an ACK outside such a run, or later, fails.
    bool isExitInAckTrain(const MatchContext& context) const
    {
        double now = context.event.time.dbl();
        bool inRunNow = inRun && lastAckAt == now && runStartAt < now;
        EV_INFO << "HyStart exit at " << now << " s: " << (inRunNow ? "in" : "not in") << " a run of the train from "
                << runStartAt << " s, A1 at " << a1At << " s, the smallest RTT sample " << smallestRtt
                << " s, the whole stimulus at " << trainAt << " s\n";
        return inRunNow && (trainAt < 0 || trainAt == now);
    }

    // For a guard on packetReceivedFromLower at the TCP of the sender: follows the runs of
    // atAckTrain() without matching, for isExitInAckTrain().
    bool followAckTrain(const MatchContext& context, double minGap, double maxGap)
    {
        atAckTrain(context, minGap, maxGap);
        return false;
    }

    // For a step on packetReceivedFromLower at the TCP of the sender: matches an ACK of new data
    // whose RTT sample of the oldest segment that it acknowledges first, the sample of the model
    // (TcpCubic::processAckRttSample()), is at most maxRtt.
    bool atRttSampleAtMost(const MatchContext& context, double maxRtt)
    {
        uint32_t ackNumber;
        double oldest, newest;
        return takeSamples(context, ackNumber, oldest, newest) && oldest <= maxRtt;
    }

    // For a step on packetReceivedFromLower at the TCP of the sender: matches the ACK at which a
    // queue has held for two whole rounds. That is a run of ACKs of new data whose RTT sample of
    // the newest segment exceeds the smallest RTT sample by more than the delay threshold
    // clamp(smallest / 8, 4 ms, 16 ms), all in slow start at a window of at least 16 segments,
    // from the start of the run to A3, with at least 18 samples from A1 up to A2. The delay_min
    // of Linux and of the model is at most the smallest sample here, and the threshold grows with
    // it, so each sample of the run is above the threshold of both. The rounds from the round
    // start by A1 to the round end by A3 lie in the run, two whole rounds that hold the samples
    // from A1 up to A2, so one of them has at least 9 samples, and the delay detector ends slow
    // start in it. (The model clamps by hystartDelayMin and hystartDelayMax, 4 ms and 16 ms by
    // default, as Linux.)
    bool atQueue(const MatchContext& context)
    {
        uint32_t ackNumber;
        double oldest, newest;
        if (!takeSamples(context, ackNumber, oldest, newest))
            return false;
        double threshold = std::min(std::max(smallestRtt / 8, 0.004), 0.016);
        if (newest <= smallestRtt + threshold || !isInSlowStartFromLowWindow()) {
            inRun = false;
            return false;
        }
        double now = context.event.time.dbl();
        if (!inRun) {
            startRun();
            return false;
        }
        if (inet::tcp::seqGreater(ackNumber, mark)) {
            if (phase == 0)
                a1At = now;
            else if (phase == 2) {
                if (samplesFromA1 >= 18) {
                    EV_INFO << "HyStart stimulus: a queue from " << runStartAt << " s to " << now << " s, A1 at " << a1At
                            << " s, " << samplesFromA1 << " samples from A1 up to A2, the smallest RTT sample "
                            << smallestRtt << " s, the last sample " << newest << " s\n";
                    return true;
                }
                startRun();
                return false;
            }
            phase++;
            mark = highestSent;
        }
        if (phase == 1)
            samplesFromA1++;
        return false;
    }

  private:
    struct Segment {
        uint32_t end;
        double sentAt; // -1: sent more than once
    };

    std::string connection;
    int peerPort;
    std::map<uint32_t, Segment> segments;
    bool anySent = false;
    uint32_t unacknowledged = 0; // the first sequence number that no ACK acknowledged yet
    uint32_t highestSent = 0;
    double smallestRtt = -1;     // the smallest RTT sample of the oldest acknowledged segment
    double lastAckAt = -1;
    bool inRun = false;
    double runStartAt = -1;
    int phase = 0;               // 0: up to A1; 1: from A1 up to A2; 2: from A2 up to A3
    uint32_t mark = 0;           // the highest sequence number sent at the start of the phase
    double a1At = -1;
    double trainAt = -1;         // the ACK at which atAckTrain() first matched in the run; -1: none
    int samplesFromA1 = 0;

    void startRun()
    {
        inRun = true;
        runStartAt = simTime().dbl();
        phase = 0;
        mark = highestSent;
        a1At = -1;
        trainAt = -1;
        samplesFromA1 = 0;
    }

    // Slow start (cwnd < ssthresh, Linux tcp_in_slow_start()) at a window of at least
    // hystart_low_window (16) segments, before the ACK of the event changes the window.
    bool isInSlowStartFromLowWindow() const
    {
        return evalObjectExpression("state.snd_cwnd < state.ssthresh && state.snd_cwnd >= 16 * state.snd_effmss",
                                    CaptureStore(), findModuleByPattern(connection)).boolValue();
    }

    // The RTT samples of the oldest and of the newest segment that an ACK of the connection
    // acknowledges first. False for an ACK without new data, and for an ACK that acknowledges a
    // segment that was sent more than once (no sample); the second also moves the
    // unacknowledged edge.
    bool takeSamples(const MatchContext& context, uint32_t& ackNumber, double& oldest, double& newest)
    {
        const Packet *packet = context.event.packet;
        if (packet == nullptr || !anySent)
            return false;
        const auto& header = tcpHeaderOf(packet);
        if (header->getSrcPort() != peerPort || !header->getAckBit())
            return false;
        ackNumber = header->getAckNo();
        if (!inet::tcp::seqGreater(ackNumber, unacknowledged))
            return false;
        double now = context.event.time.dbl();
        double oldestSentAt = -2, newestSentAt = -2;
        bool retransmitted = false;
        for (auto it = segments.lower_bound(unacknowledged); it != segments.end() && inet::tcp::seqLE(it->second.end, ackNumber); ++it) {
            if (it->second.sentAt < 0)
                retransmitted = true;
            if (oldestSentAt == -2)
                oldestSentAt = it->second.sentAt;
            newestSentAt = it->second.sentAt;
        }
        unacknowledged = ackNumber;
        if (retransmitted || oldestSentAt < 0 || newestSentAt < 0)
            return false;
        oldest = now - oldestSentAt;
        newest = now - newestSentAt;
        if (smallestRtt < 0 || oldest < smallestRtt)
            smallestRtt = oldest;
        return true;
    }
};

} // namespace protocoltest
} // namespace inet

#endif
