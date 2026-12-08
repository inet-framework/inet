# The retransmission timer in a recovery with RACK: tests for "tcp: fix: the retransmission timer restarts in a recovery while a probe timeout is pending"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the second change of F9 (gate A of F9), subject "tcp: fix: the retransmission timer restarts in a recovery while a probe timeout is pending". The fault is BD-92, a gap of the repair of BD-87 ([timer-after-fast-retransmit.md](timer-after-fast-retransmit.md)), of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6298TimerInRackRecovery.test](rfc/Rfc6298TimerInRackRecovery.test), program `Rfc6298TimerInRackRecovery`

## Protocol requirement and current gap

RFC 6298 section 5: "An implementation MUST manage the retransmission timer(s) in such a way that a segment is never retransmitted too early, i.e., less than one RTO after the previous transmission of that segment." RFC 8985 section 8: the reordering timer, the probe timer and the retransmission timer "are mutually exclusive and are used in different scenarios", and section 7.2 schedules no probe in a fast recovery. Linux has one timer with a type; `tcp_xmit_retransmit_queue()` (`tcp_output.c`, Linux v7.0.14) sets it to the retransmission timeout when it retransmits the head of the queue.

INET has two timers. `TcpAlgorithmBase::rearmRexmitTimerOnRetransmission()` (BD-87) returned while the probe timer was scheduled, because the probe restarts the retransmission timer. But an ACK of new data arms the probe timer, about two smoothed round trips, and the SACK blocks that start a recovery usually come sooner. Nothing cancelled the probe timer at the start of the recovery, and in a recovery `processPtoTimer()` returns without a probe and without a restart. In `examples/inet/bulktransfer` `inet__inet` on master `a60e52cfd3`, the timeout at 12.3317056 s came 0.886 s after the fast retransmission at 11.4453296 s.

## Code correction and protocol result

In a recovery, `rearmRexmitTimerOnRetransmission()` cancels the probe timer and restarts the retransmission timer. Outside a recovery, a pending probe still takes the restart on itself. There is no parameter.

## Test scenarios and assertions

Host A (SACK, RACK and the tail loss probe, the defaults; mss 1000, no timestamps, an initial window of ten segments) sends 10000 bytes at 0.2 s over a link with a round trip of 20 ms; host B acknowledges each segment at once. The relay removes the second segment two times and holds the third to the tenth segment for 30 ms. The ACK of the first segment comes at 0.22018208 s and arms the probe timer (about 42 ms); the SACK blocks come from 0.250528 s on.

The ordered steps: the SYN of host A (captures the sequence number); the fast retransmission of the second segment; for 0.9999 s no other transmission of it (the assertion of the fault); its transmission by the timeout; the ACK of all 10000 bytes.

- Before the commit: the test fails, "forbidden event occurred at t=1.22018208": the timer, restarted by the ACK at 0.22018208 s, expires 0.97 s after the fast retransmission at 0.250528 s.
- After the commit: the test passes; the timeout comes at 1.250528 s.

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6298TimerInRackRecovery", mode = "debug")` runs the same).

## Coverage limits

- A retransmission outside a recovery with a probe pending (a smaller path MTU) still waits for the restart by the probe, and has no test.
