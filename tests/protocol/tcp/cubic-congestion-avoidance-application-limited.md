# The congestion avoidance of TcpCubic for a sender that the application limits: tests for "tcp: fix: TcpCubic grows cwnd in congestion avoidance only while the sender uses it, and its curve does not count the time of an application limit (RFC 9438 section 5.8)"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R23, subject "tcp: fix: TcpCubic grows cwnd in congestion avoidance only while the sender uses it, and its curve does not count the time of an application limit (RFC 9438 section 5.8)". The fault is BD-64 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc9438CongestionAvoidanceApplicationLimited.test](rfc/Rfc9438CongestionAvoidanceApplicationLimited.test), program `Rfc9438CongestionAvoidanceApplicationLimited`
- [Rfc9438CongestionAvoidanceHold.test](rfc/Rfc9438CongestionAvoidanceHold.test), program `Rfc9438CongestionAvoidanceHold`
- [Rfc9438CongestionAvoidanceIdlePeriod.test](rfc/Rfc9438CongestionAvoidanceIdlePeriod.test), program `Rfc9438CongestionAvoidanceIdlePeriod`

## Protocol requirement and current gap

RFC 9438 section 5.8, "Behavior for Application-Limited Flows": "A flow is application limited if it is currently sending less than what is allowed by the congestion window. This can happen if the flow is limited by either the sender application or the receiver application (via the receiver's advertised window) and thus sends less data than what is allowed by the sender's congestion window. CUBIC does not increase its congestion window if a flow is application limited." The text does not name a phase, so it holds in slow start and in congestion avoidance.

Linux does the same in both phases: `cubictcp_cong_avoid()` returns at once when `tcp_is_cwnd_limited()` is false, and `tcp_is_cwnd_limited()` is true in congestion avoidance only when the sender filled cwnd in the current window of data (`tp->is_cwnd_limited`). In slow start, it is also true while `cwnd < 2 * max_packets_out`. (The code of Linux is quoted from memory.)

`TcpCubic::slowStart()` had this check since `f7ff78102b`. `TcpCubic::congestionAvoidance()` had none, so a flow that never used its window still grew it by one segment for each `cnt` ACKs, and a later write of the application, or a receive window that opened, sent a burst that the path never carried.

## Code correction and protocol result

`TcpConnection::isCwndLimited()` holds the check of Linux in one place: in slow start (`cwnd < ssthresh`) cwnd must be below twice the peak segments in flight of the current window of data (`maxPacketsOut`), as the check of `f7ff78102b` had it; in congestion avoidance the peak must reach cwnd (`cwnd / SMSS <= maxPacketsOut`). `TcpCubic::slowStart()` and `Rfc5681CongestionControl::slowStart()` call it in place of their own copy of the slow-start condition, so their result does not change. `TcpCubic::congestionAvoidance()` returns first when the sender does not use cwnd, before the curve and its counters take the ACK, as Linux does. There is no parameter: the gate is unconditional in `TcpCubic`, as in its slow start, because RFC 9438 says it.

The time t leaves out the two periods of an application limit, by moving `cubic_epoch_start` forward, never past now, and only when an epoch has started:

- An idle period, as Linux. `TcpCubic::dataSent()` runs when data is sent. Nothing was in flight when `snd_una` has reached `cubic_sent_max`, the `snd_max` that `TcpCubic` saw after its last `dataSent()` or `segmentRetransmitted()` call (the same test as `tcp_packets_in_flight() == 0` in `tcp_event_data_sent()`). The test is not "the data starts at `snd_una`": the go-back-N send after a timeout starts at `snd_una` while older data is still in flight. A `snd_max` that moves without a call leaves `cubic_sent_max` low, so no idle period is found and the epoch stays: the safe side. The start of the epoch moves by `now - time_last_data_sent`, and `TcpAlgorithmBase::dataSent()` sets `time_last_data_sent` afterwards, as Linux sets `lsndtime` after the event.
- A hold of the check, beyond Linux. `cubic_hold_start` (`TcpCubicState.msg`) is the time of the first ACK that the check stops in an epoch. The first later ACK that passes the check moves the start of the epoch by the length of the hold and clears `cubic_hold_start`. A reduction, which ends the epoch, and `cubicReset()` clear it too. An idle period inside a hold counts once: the idle shift covers the time from the earlier of the last send and the start of the hold, and the hold starts again at that send.

RFC 9438 section 4.2: "The elapsed time t in [Figure 1] MUST NOT include periods during which cwnd has not been updated due to application-limited behavior (see Section 5.8)." Section 5.8: "it is required that t in [Figure 1] not include application-limited periods, such as idle periods; otherwise, Wcubic(t) might be very high after restarting from these periods." `TcpCubic` computes t as `now + cubic_delay_min - cubic_epoch_start` and moved `cubic_epoch_start` for no such period, so after an idle period or a hold of the check the target of the curve was far above cwnd, and cwnd grew at the largest rate that `cubicUpdate()` allows (a `cnt` of 2: one segment for each two ACKs).

Linux excludes the idle period only: `bictcp_cwnd_event()` at `CA_EVENT_TX_START` (the sender sends with no packet in flight) moves `epoch_start` forward by `now - lsndtime`, not later than now. Linux does not exclude a period in which packets stay in flight and the check of `tcp_is_cwnd_limited()` fails, which section 4.2 also names.

## Test scenarios and assertions

**Rfc9438CongestionAvoidanceApplicationLimited.** Host A runs `TcpCubic` and sends 1000 bytes at 0.2 s, 0.7 s, 1.2 s and 1.7 s. The segment size is 1000 bytes, there are no TCP options, the initial window is 2 segments and `initialSsthresh` is 1000, below the initial window, so the connection is in congestion avoidance from the first ACK under RFC 9438 (slow start while cwnd is no more than ssthresh, rfc9438.txt:840-841) and Linux (slow start while cwnd < ssthresh, include/net/tcp.h:1520-1522); the test reads cwnd 2000 and ssthresh 1000 from the state of the connection at the first segment. With a threshold equal to the window, a CUBIC that follows RFC 9438 would be in slow start, and its check of slow start would hold cwnd without the check of congestion avoidance (group weak-12 of the black-box review). At most one segment is in flight, so the peak (1) is below cwnd (2 segments). `cntClamp = 2` and no Reno-friendly estimate make `cnt` 2, so each second ACK buys one segment of growth when the gate is absent. Assertion: host A publishes no value of `cwnd` other than 2000 until the ACK of the fourth segment arrives. Before the commit, the test fails at 0.94018208 s: `Congestion avoidance: cwnd=3000` at the second ACK. After the commit it passes.

**Rfc9438CongestionAvoidanceIdlePeriod.** Host A sends 2000 bytes (the whole initial window of 2 segments, in congestion avoidance from the start) at 0.2 s and again at 5.2 s. The first ACK starts the epoch at about 0.24 s, and `cntClamp = 20` with `tcpFriendliness = false` keeps cwnd while the curve is flat (t below about 1.36 s). At the first ACK after the idle period, t is about 5 s without the shift (the target is 52 segments, the count 2), and the round trip time with it. Assertion: host A publishes no value of `cwnd` other than 2000 until the ACK of the fourth segment arrives. With the check alone, without the shift of the epoch, the test fails at 5.24026832 s with `cwnd=3000`; with this commit it passes.

**Rfc9438CongestionAvoidanceHold.** The path has a round trip time of 0.4 s. Host A sends 6000 bytes (the initial window of 6 segments) when the connection is established, which starts the epoch at the first ACK (0.9 s). Then the application writes one segment every 0.2 s, so 2 to 4 segments are always in flight, fewer than cwnd, and the check holds cwnd from 1.3 s, with no idle period. At 4.0 s a write of 4000 bytes fills cwnd again, and the ACK at 4.1 s passes the check. With `c = 0.1` and `cntClamp = 100` the curve is flat while t is below about 2.15 s. Without the shift, t is about 3.6 s at 4.1 s (the target is 10 segments, the count 2); with the hold of about 2.8 s taken out, t is about 0.8 s. Assertion: host A publishes no value of `cwnd` other than 6000 until the ACK of the last byte arrives. With the check alone, without the shift of the epoch, the test fails at 4.10018208 s with `cwnd=7000`; with this commit it passes.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpCubic, application limits it)
    participant B as host B
    A->>B: 1000 bytes (cwnd 2000, congestion avoidance)
    B->>A: ACK
    A->>B: 1000 bytes (0.5 s later)
    B->>A: ACK
    Note over A: before: cwnd 3000 (cnt = 2). after: cwnd 2000.
```

## Execution and evidence

- Debug build, then the protocol tests of `tcp/rfc/` and `tcp/parameter/` and the module tests of TCP, before and after. The counts are in plan/done/baseline-catch-up-defect-repairs.md, section 6.3, R23.
- The fingerprints and the statistical tests that move, with their reasons, go into the message of the commit when the image of the CI has run them. No example of the repository selects `TcpCubic` or `LinuxTcp`, so none is expected to move.

## Coverage limits

- The test has no sender that fills cwnd. The existing tests of `TcpCubic` (`TcpCubicCntClampTight`, `TcpAlgorithmClassCubic` and the module tests `tcp_cubic_*`) grow cwnd in congestion avoidance with a bulk sender, and they must keep passing.
- A sender that the receive window limits in congestion avoidance takes the same line, and has no `TcpCubic` test of its own.
- An idle period inside a hold, and the go-back-N send after a timeout that the test of `cubic_sent_max` keeps from shifting the epoch, have no test of their own (after a timeout the epoch ends, and the go-back-N region is at most one window, which the window after the timeout covers in one round, so a CUBIC epoch that is older than a go-back-N send is not reachable in a protocol test of reasonable size). `time_last_data_sent` is set by the send of new data and by a timeout, not by a retransmission in recovery. A reduction ends the epoch there, so the start of the next epoch is after it.
