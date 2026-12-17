//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "inet/transportlayer/tcp/flavours/TcpCubic.h"

#include <algorithm> // max
#include <cmath> // pow

#include "inet/transportlayer/tcp/Tcp.h"
#include "inet/transportlayer/tcp/TcpSackRexmitQueue.h"
#include "inet/transportlayer/tcp/flavours/Rfc6582Recovery.h"
#include "inet/transportlayer/tcp/flavours/Rfc6675Recovery.h"

namespace inet {
namespace tcp {

Define_Module(TcpCubic);

// RTT samples needed before the delay-increase detector may fire.
static const uint32_t HYSTART_MIN_SAMPLES = 8;

// While the window is unchanged, Linux recomputes ca->cnt at most once per
// HZ/32; in between it reuses the cached value. Keeping that rate limit
// matters: with a fast ACK clock the recomputation would otherwise happen many
// times per round trip and let the curve drift away from the kernel's.
static const double CNT_RECOMPUTE_INTERVAL = 1.0 / 32;

// The Reno-emulation estimator counts in units of beta_scale/8 segments per
// increment. Linux derives that scale from its fixed beta of 717/1024; the
// integer division is part of the result (it evaluates to 15), so it is spelled
// out the same way here.
static const uint32_t BETA_SCALE = 8 * (1024 + 717) / 3 / (1024 - 717);

TcpCubic::TcpCubic() : TcpClassicAlgorithmBase(),
    state((TcpCubicStateVariables *&)TcpAlgorithm::state)
{
}

void TcpCubic::initializeAlgorithm()
{
    TcpClassicAlgorithmBase::initializeAlgorithm();

    double beta = par("beta");
    if (!(beta > 0 && beta < 1))
        throw cRuntimeError("beta must be more than 0 and less than 1, but it is %g", beta);
    double c = par("c");
    if (!(c > 0))
        throw cRuntimeError("c must be more than 0, but it is %g", c);
    for (const char *name : {"cntClamp", "hystartLowWindow"})
        if (par(name).intValue() < 0)
            throw cRuntimeError("%s must be 0 or more, but it is %" PRId64, name, (int64_t)par(name).intValue());
    for (const char *name : {"delta", "hystartAckDelta", "hystartDelayMin", "hystartDelayMax"})
        if (par(name).doubleValue() < 0)
            throw cRuntimeError("%s must be 0 or more, but it is %gs", name, par(name).doubleValue());
    if (par("hystartDelayMax").doubleValue() < par("hystartDelayMin").doubleValue())
        throw cRuntimeError("hystartDelayMax must be at least hystartDelayMin (%gs), but it is %gs", par("hystartDelayMin").doubleValue(), par("hystartDelayMax").doubleValue());
    int hystartDetect = par("hystartDetect");
    if (hystartDetect < 0 || hystartDetect > 3)
        throw cRuntimeError("hystartDetect must be 0 to 3, but it is %d", hystartDetect);

    state->cubic_beta = par("beta");
    state->cubic_c = par("c");
    state->cubic_fast_convergence = par("fastConvergence");
    state->cubic_tcp_friendliness = par("tcpFriendliness");
    state->cubicDelta = par("delta");
    state->cubicCntClamp = par("cntClamp");
    state->hystart_enabled = par("hystartEnabled");
    state->hystart_detect = par("hystartDetect");
    state->hystart_low_window = par("hystartLowWindow");
    state->hystart_ack_delta = par("hystartAckDelta");
    state->hystart_delay_min = par("hystartDelayMin");
    state->hystart_delay_max = par("hystartDelayMax");
    state->linuxSsthreshRule = !strcmp(par("ssthreshRule").stringValue(), "linux");
    state->linuxAlphaRule = !strcmp(par("alphaRule").stringValue(), "linux");

    cubicReset();
}

ITcpRecovery *TcpCubic::createRecovery()
{
    // SACK is orthogonal to the congestion control flavour: when the connection
    // negotiated SACK, loss recovery must be the RFC 6675 scoreboard-based one,
    // because the SACK receive path requires an Rfc6675Recovery.
    if (state->sack_enabled)
        return new Rfc6675Recovery(state, conn);
    else
        return new Rfc6582Recovery(state, conn);
}

void TcpCubic::cubicReset()
{
    state->cubic_last_max_cwnd = 0;
    state->cubic_origin_point = 0;
    state->cubic_K = 0;
    state->cubic_delay_min = -1;
    state->cubic_cnt = 0;
    state->cubic_last_cwnd = 0;
    state->cubic_last_time = -1;
    state->cubic_hold_start = -1;
    state->cubic_ack_cnt = 0;
    state->cubic_tcp_cwnd = 0;
    state->hystart_found = false;
}

void TcpCubic::hystartReset()
{
    state->hystart_round_start = state->hystart_last_ack = simTime();
    state->hystart_end_seq = state->snd_max;
    state->hystart_curr_rtt = -1;
    state->hystart_sample_cnt = 0;
}

void TcpCubic::established(bool active)
{
    // Linux cubictcp_init(): the first HyStart round starts with the connection.
    // Before it, hystart_end_seq is no sequence number of the connection, and the
    // round does not end when the ISS is 2^31 or more.
    hystartReset();
    TcpClassicAlgorithmBase::established(active);
}

void TcpCubic::processRexmitTimer(TcpEventCode& event)
{
    TcpClassicAlgorithmBase::processRexmitTimer(event);

    if (event == TCP_E_ABORT)
        return;

    // Linux cubictcp_state(TCP_CA_Loss): a timeout invalidates the curve and the
    // W_max memory, and slow start begins again, so HyStart starts a new round.
    cubicReset();
    hystartReset();
}

void TcpCubic::receivedAckForUnackedData(uint32_t firstSeqAcked)
{
    TcpAlgorithmBase::receivedAckForUnackedData(firstSeqAcked);

    uint32_t numBytesAcked = state->snd_una - firstSeqAcked;
    uint32_t numSegmentsAcked = numBytesAcked / state->snd_effmss;

    processAckRttSample(firstSeqAcked);

    bool inFastRecovery = state->lossRecovery;

    // an ACK that shows a loss starts the recovery before the window grows and before
    // new data goes out (BD-71), and the start has processed this ACK
    if (!state->lossRecovery && recovery->startRecoveryOnLoss())
        ;
    else if (state->lossRecovery)
        recovery->receivedAckForUnackedData(numBytesAcked);
    else if (processEce(numBytesAcked))
        ; // an ECN-Echo ACK, with or without the reaction, does not grow the window (RFC 3168)
    else if (state->snd_cwnd < state->ssthresh)
        slowStart(numSegmentsAcked);
    else if (numSegmentsAcked > 0)
        congestionAvoidance(numSegmentsAcked);
    // RFC 6675 section 5 step (3) for an ACK of new data that counts as a duplicate ACK
    // (section 2), after the window grew (BD-74)
    if (!inFastRecovery && !state->lossRecovery)
        recovery->receivedAckForUnackedDataOutsideRecovery();

    sendData(false);
    ensureRexmitTimerArmed();

    // the ACK that ended the recovery arms the probe timeout (RFC 8985 section 7.2), as
    // in TcpClassicAlgorithmBase::receivedAckForUnackedData() (BD-85)
    if (inFastRecovery && !state->lossRecovery)
        schedulePto();
}

void TcpCubic::slowStart(uint32_t segmentsAcked)
{
    // Grow by the number of segments this ACK acknowledged (RFC 3465 byte
    // counting) rather than by one SMSS per ACK, so that a delayed-ACK receiver
    // does not halve the slow-start rate. The cwnd-limited gate (Linux
    // tcp_is_cwnd_limited) holds the window back while the sender is not
    // actually filling it -- an application-limited flow must not inflate cwnd
    // it has never used (RFC 9438 section 5.8: CUBIC does not increase its window
    // for a flow that is application limited). So the gate does not depend on
    // cwndLimitedSlowStart or cwndLimitedCongestionAvoidance.
    if (conn->isCwndLimited(state->snd_cwnd, state->ssthresh)) {
        state->snd_cwnd += segmentsAcked * state->snd_effmss;
        conn->emit(cwndSignal, state->snd_cwnd);
    }

    EV_INFO << "Slow start: cwnd=" << state->snd_cwnd << " ssthresh=" << state->ssthresh << "\n";
}

void TcpCubic::congestionAvoidance(uint32_t segmentsAcked)
{
    // The same gate in congestion avoidance (RFC 9438 section 5.8, Linux
    // cubictcp_cong_avoid()), before the curve and its counters take the ACK.
    // The time of the hold, from the first ACK that the gate stops to the first that
    // it passes, is not part of t (section 4.2: "MUST NOT include periods during which
    // cwnd has not been updated due to application-limited behavior"), so the epoch
    // start moves forward by it when the hold ends.
    if (!conn->isCwndLimited(state->snd_cwnd, state->ssthresh)) {
        if (state->cubic_epoch_start != -1 && state->cubic_hold_start == -1)
            state->cubic_hold_start = simTime();
        EV_INFO << "Congestion avoidance: not cwnd-limited, cwnd=" << state->snd_cwnd << "\n";
        return;
    }
    if (state->cubic_hold_start != -1) {
        shiftEpochStart(simTime() - state->cubic_hold_start);
        state->cubic_hold_start = -1;
    }

    uint32_t cnt = cubicUpdate(segmentsAcked);

    // Linux tcp_cong_avoid_ai. Credit accumulated while cnt was larger is spent
    // first (one SMSS, counter cleared), and only then do this ACK's segments
    // accumulate, with every further whole multiple of cnt buying one more SMSS.
    if (state->cubic_cwnd_cnt >= cnt) {
        state->cubic_cwnd_cnt = 0;
        state->snd_cwnd += state->snd_effmss;
        conn->emit(cwndSignal, state->snd_cwnd);
        EV_INFO << "Congestion avoidance: cwnd=" << state->snd_cwnd << "\n";
    }

    state->cubic_cwnd_cnt += segmentsAcked;

    if (state->cubic_cwnd_cnt >= cnt) {
        uint32_t increments = state->cubic_cwnd_cnt / cnt;
        state->cubic_cwnd_cnt -= increments * cnt;
        state->snd_cwnd += increments * state->snd_effmss;
        conn->emit(cwndSignal, state->snd_cwnd);
        EV_INFO << "Congestion avoidance: cwnd=" << state->snd_cwnd << "\n";
    }
    else
        EV_INFO << "Congestion avoidance: " << state->cubic_cwnd_cnt << " of " << cnt
                << " segments acked towards the next increment\n";
}

void TcpCubic::shiftEpochStart(const simtime_t& period)
{
    // Not later than now: t never gets negative (Linux bictcp_cwnd_event()).
    if (state->cubic_epoch_start != -1 && period > SIMTIME_ZERO)
        state->cubic_epoch_start = std::min(state->cubic_epoch_start + period, simTime());
}

void TcpCubic::dataSent(uint32_t fromseq)
{
    // Linux calls bictcp_cwnd_event(CA_EVENT_TX_START) from tcp_event_data_sent() when no
    // packet is in flight, before it sets lsndtime. This is called after the send and
    // before TcpAlgorithmBase::dataSent() sets time_last_data_sent. Nothing was in flight
    // when snd_una has reached the highest sequence number of the earlier sends: the test
    // is not fromseq == snd_una, because the go-back-N send after a timeout starts at
    // snd_una while older data is still in flight. cubic_sent_max is never above the true
    // snd_max, so if snd_max moves without a call, the test fails and no shift happens.
    if (state->cubic_epoch_start != -1 && state->snd_una == state->cubic_sent_max) {
        simtime_t start = state->time_last_data_sent;
        if (state->cubic_hold_start != -1) {
            // A hold that runs into the idle period counts once: the hold goes on from now.
            start = std::min(start, state->cubic_hold_start);
            state->cubic_hold_start = simTime();
        }
        shiftEpochStart(simTime() - start);
    }
    state->cubic_sent_max = state->snd_max;
    TcpClassicAlgorithmBase::dataSent(fromseq);
}

void TcpCubic::segmentRetransmitted(uint32_t fromseq, uint32_t toseq)
{
    state->cubic_sent_max = state->snd_max;
    TcpClassicAlgorithmBase::segmentRetransmitted(fromseq, toseq);
}

uint32_t TcpCubic::cubicUpdate(uint32_t segmentsAcked)
{
    uint32_t segCwnd = state->snd_cwnd / state->snd_effmss;

    // Counted even when the recomputation below is skipped, so no acked segment
    // is lost to the Reno-emulation estimator.
    state->cubic_ack_cnt += segmentsAcked;

    if (state->cubic_last_cwnd == segCwnd && state->cubic_last_time >= SIMTIME_ZERO
        && simTime() - state->cubic_last_time <= CNT_RECOMPUTE_INTERVAL)
        return std::max(state->cubic_cnt, 2u);

    state->cubic_last_cwnd = segCwnd;
    state->cubic_last_time = simTime();

    if (state->cubic_epoch_start == -1) {
        // A new epoch begins where the last window reduction left off.
        state->cubic_epoch_start = simTime();
        state->cubic_ack_cnt = segmentsAcked;
        state->cubic_tcp_cwnd = segCwnd;
        // RFC 9438 section 4.10: a slow start that ends without a congestion event leaves
        // W_max undefined and sets cwnd_prior = cwnd (rfc9438.txt:851-854).
        if (state->cwndPrior == 0)
            state->cwndPrior = segCwnd;

        if (state->cubic_last_max_cwnd <= segCwnd) {
            // Already at or above the last known W_max: the curve starts here
            // and only probes upwards.
            state->cubic_K = 0.0;
            state->cubic_origin_point = segCwnd;
        }
        else {
            // K is the time the curve needs to climb from the current window
            // back to W_max, i.e. cbrt((W_max - cwnd) / C).
            state->cubic_K = std::pow((state->cubic_last_max_cwnd - segCwnd) / state->cubic_c, 1 / 3.);
            state->cubic_origin_point = state->cubic_last_max_cwnd;
        }
    }

    // Aim one min-RTT ahead: the window computed now is the one that should be
    // in effect when the next round of ACKs comes back.
    double t = (simTime() + state->cubic_delay_min - state->cubic_epoch_start).dbl();
    double offs = (t < state->cubic_K) ? state->cubic_K - t : t - state->cubic_K;
    uint32_t delta = state->cubic_c * std::pow(offs, 3);
    uint32_t target = (t < state->cubic_K) ? state->cubic_origin_point - delta : state->cubic_origin_point + delta;

    // Turn the window target into an ACK count: growing by one SMSS every
    // cwnd/(target-cwnd) acked segments traces the curve without per-ACK
    // floating point.
    uint32_t cnt;
    if (target > segCwnd)
        cnt = segCwnd / (target - segCwnd);
    else
        cnt = 100 * segCwnd; // beyond the target: grow only marginally

    // Linux caps the count while no W_max is known (tcp_cubic.c:293-294); RFC 9438 has no
    // cap, and a cntClamp of 0 gives none (sections 4.5, 4.8 and 4.10).
    if (state->cubicCntClamp > 0 && state->cubic_last_max_cwnd == 0 && cnt > state->cubicCntClamp)
        cnt = state->cubicCntClamp;

    if (state->cubic_tcp_friendliness) {
        // Track the window W_est that a Reno flow would have reached and never grow
        // slower than it. This is the binding term just after an RTO, where W_max was
        // cleared and the curve alone would crawl. W_est grows by alpha_cubic for each
        // cwnd of acknowledged segments: the fixed 0.53 of Linux, and 1 once W_est has
        // reached cwnd_prior (RFC 9438 section 4.3, rfc9438.txt:580-584), unless alphaRule
        // is "linux".
        while (true) {
            bool alphaOne = !state->linuxAlphaRule && state->cubic_tcp_cwnd >= state->cwndPrior;
            delta = alphaOne ? segCwnd : (segCwnd * BETA_SCALE) >> 3;
            if (delta == 0 || state->cubic_ack_cnt <= delta)
                break;
            state->cubic_ack_cnt -= delta;
            state->cubic_tcp_cwnd++;
        }

        if (state->cubic_tcp_cwnd > segCwnd) {
            uint32_t maxCnt = segCwnd / (state->cubic_tcp_cwnd - segCwnd);
            if (cnt > maxCnt)
                cnt = maxCnt;
        }
    }

    // At most one SMSS per two acked segments, i.e. at most 1.5x per RTT.
    state->cubic_cnt = std::max(cnt, 2u);
    return state->cubic_cnt;
}

void TcpCubic::processAckRttSample(uint32_t firstSeqAcked)
{
    // Linux drives cubictcp_acked() from pkts_acked(), which gets the RTT of the
    // ACK being processed: tcp_clean_rtx_queue times the first newly acknowledged
    // segment against now (ack_sample::rtt_us), so EVERY ACK that advances snd_una
    // yields a sample. That per-ACK raw value is what HyStart needs -- both its
    // detectors count and compare individual samples, and the smoothed estimate
    // (which moves only an eighth of the way per ACK) can neither be counted
    // per-ACK nor rise fast enough to cross a threshold set 12.5% above the
    // connection minimum. Deliberately kept separate from the srtt/RTO estimator,
    // which stays on its own once-per-RTT schedule.
    const TcpSegmentTransmitInfoList::Item *sent = state->sentInfo.get(firstSeqAcked);
    if (sent == nullptr)
        return;
    // Karn's algorithm: a retransmitted segment cannot be timed, because there is
    // no telling which copy this ACK answers. Linux discards the sample for the
    // same reason (tcp_clean_rtx_queue only times !sacked_retrans segments when
    // the timestamp option is not available to disambiguate).
    if (sent->getTransmitCount() != 1)
        return;
    processRttSample(simTime() - sent->getFirstSentTime());
}

void TcpCubic::processRttSample(const simtime_t& rtt)
{
    // Right after a window reduction the samples still describe the old, larger
    // window, so let the connection settle before trusting them.
    if (state->cubic_epoch_start != -1 && simTime() - state->cubic_epoch_start < state->cubicDelta)
        return;

    if (state->cubic_delay_min == -1 || state->cubic_delay_min > rtt)
        state->cubic_delay_min = rtt;

    // HyStart only acts in slow start; hystartUpdate() keeps its rounds at every window
    // and looks for the exit only from the low window on.
    if (state->hystart_enabled && state->snd_cwnd <= state->ssthresh)
        hystartUpdate(rtt);
}

void TcpCubic::hystartUpdate(const simtime_t& delay)
{
    if (state->hystart_found)
        return;

    // A round ends when everything that was in flight when it began has been
    // acknowledged. Linux opens the new round here, at the TOP of hystart_update,
    // and the placement is load-bearing: the very ACK that closes a round also
    // provides the new round's first RTT sample, so resetting afterwards (from the
    // slow-start path, which runs later in the ACK's processing) would throw that
    // sample away and delay every delay check by one ACK.
    if (seqGreater(state->snd_una, state->hystart_end_seq))
        hystartReset();

    // Only once the window is large enough for the detectors to be meaningful. Linux
    // checks the low window after the start of a new round (tcp_cubic.c:389-394), so the
    // rounds also start and end below it.
    if (state->snd_cwnd < state->hystart_low_window * state->snd_effmss)
        return;

    simtime_t now = simTime();

    // ACK-train detector: while ACKs keep arriving back to back, the train's
    // length measures how much of the path is already filled; once it spans the
    // minimum RTT, the pipe is full.
    if (now - state->hystart_last_ack <= state->hystart_ack_delta) {
        state->hystart_last_ack = now;
        if (now - state->hystart_round_start > state->cubic_delay_min
            && (state->hystart_detect & HYSTART_ACK_TRAIN))
            state->hystart_found = true;
    }

    // Delay-increase detector: once enough samples are in, a round whose
    // minimum RTT sits clearly above the connection minimum means a queue is
    // building up ahead. The round minimum tracks EVERY sample, including the
    // ones after the count is full -- Linux commit b344579ca847 ("tcp_cubic: fix
    // spurious HYSTART_DELAY exit upon drop in min RTT") moved this out of the
    // counting branch precisely so that a late sample which lowers the minimum is
    // still taken into account, instead of comparing a stale round minimum
    // against a delay_min the same ACK just pushed down.
    if (state->hystart_curr_rtt == -1 || state->hystart_curr_rtt > delay)
        state->hystart_curr_rtt = delay;

    if (state->hystart_sample_cnt < HYSTART_MIN_SAMPLES)
        ++state->hystart_sample_cnt;
    else if (state->hystart_curr_rtt > state->cubic_delay_min + hystartDelayThresh(state->cubic_delay_min / 8)
             && (state->hystart_detect & HYSTART_DELAY))
        state->hystart_found = true;

    if (state->hystart_found) {
        // Leave slow start at the current window instead of overshooting into loss.
        EV_INFO << "HyStart: exiting slow start, ssthresh=" << state->snd_cwnd << "\n";
        state->ssthresh = state->snd_cwnd;
        conn->emitSsthresh(state->ssthresh);
    }
}

simtime_t TcpCubic::hystartDelayThresh(const simtime_t& t) const
{
    if (t > state->hystart_delay_max)
        return state->hystart_delay_max;
    if (t < state->hystart_delay_min)
        return state->hystart_delay_min;
    return t;
}

uint32_t TcpCubic::calculateSsthresh(uint32_t flightSize)
{
    uint32_t segCwnd = state->snd_cwnd / state->snd_effmss;

    EV_DETAIL << "Loss at cwnd=" << segCwnd << " segments, in flight="
              << flightSize / state->snd_effmss << " segments\n";

    // Fast convergence (RFC 9438 section 4.7): a flow that lost before reaching
    // the previous W_max is facing a new competitor, so it gives up a little
    // more of the window to let that competitor grow.
    if (segCwnd < state->cubic_last_max_cwnd && state->cubic_fast_convergence)
        state->cubic_last_max_cwnd = (segCwnd * (1 + state->cubic_beta)) / 2;
    else
        state->cubic_last_max_cwnd = segCwnd;

    state->cwndPrior = segCwnd; // RFC 9438 section 4.6, Figure 5: cwnd_prior = cwnd

    state->cubic_epoch_start = -1; // the epoch ends with the reduction, and a hold in it
    state->cubic_hold_start = -1;
    state->cubic_last_time = -1; // every window reduction forces a cnt recomputation

    // RFC 9438 section 4.6, Figure 5: ssthresh = max(flight_size * beta_cubic, 2*SMSS)
    // (rfc9438.txt:646-647, 678-685). Linux takes cwnd in whole segments (tcp_cubic.c:352),
    // which grows in slow start up to twice the flight (tcp_is_cwnd_limited()); RFC 9438
    // allows cwnd only with a measure that keeps cwnd from growing while less is in flight
    // (MUST, rfc9438.txt:663-668), so only ssthreshRule "linux" takes it.
    if (state->linuxSsthreshRule)
        return std::max(static_cast<uint32_t>(segCwnd * state->cubic_beta), 2u) * state->snd_effmss;
    return std::max(static_cast<uint32_t>(flightSize * state->cubic_beta), 2 * state->snd_effmss);
}

} // namespace tcp
} // namespace inet
