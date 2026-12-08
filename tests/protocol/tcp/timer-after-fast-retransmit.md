# The retransmission timer after a fast retransmit: tests for "tcp: fix: a retransmission of the segment at SND.UNA restarts the retransmission timer"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the first change of F8 after the set of six (the second gate A of F8), subject "tcp: fix: a retransmission of the segment at SND.UNA restarts the retransmission timer". The fault is BD-87 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6298TimerAfterFastRetransmit.test](rfc/Rfc6298TimerAfterFastRetransmit.test), program `Rfc6298TimerAfterFastRetransmit`

## Protocol requirement and current gap

RFC 6298 section 5: "An implementation MUST manage the retransmission timer(s) in such a way that a segment is never retransmitted too early, i.e., less than one RTO after the previous transmission of that segment." The timeout retransmits "the earliest segment that has not been acknowledged" (5.4). The RECOMMENDED steps (5.1) and (5.3) start the timer when it does not run and restart it at an ACK of new data; RFC 6675 section 6 also allows a re-arm at each retransmission of a recovery. Linux `tcp_xmit_retransmit_queue()` rearms the timer when it retransmits the head of the queue (`tcp_output.c`, Linux v7.0.14).

INET restarted the timer only at an ACK of new data. A fast retransmit that left long after the last ACK of new data therefore let the timer expire before the ACK of the fast retransmission could come back, and the timeout sent the segment again less than one RTO after the fast retransmit. In `examples/inet/tcpwindowscale` `WS_enabled` (RTT 1.13 s, RTO 1.91 s), the timeouts at 14.340 s and 30.217 s come 0.78 s after their fast retransmissions, whose ACKs come at 14.693 s and 30.514 s.

## Code correction and protocol result

`TcpAlgorithmBase::rearmRexmitTimerOnRetransmission()` (new, in the interface `TcpAlgorithm`) restarts the retransmission timer when a retransmission covers SND.UNA and the timer would expire sooner than one RTO from now. `TcpAlgorithmBase::segmentRetransmitted()` calls it, so the fast retransmit of each flavour (`retransmitOneSegment()`), `retransmitData()` and the tail loss probe take it; step (C) of `Rfc6675Recovery`, which sends with `sendSegment()`, calls it for a retransmission. The retransmission of the timeout itself finds the timer already set by the timeout (step 5.6), so it does not change. While the probe timeout of RFC 8985 runs in place of the timer, the probe rearms the timer, as RFC 8985 section 7.3 says. In a recovery there is no probe, and the timer restarts too (BD-92, [timer-in-rack-recovery.md](timer-in-rack-recovery.md)). The count of the retransmissions of the timeout (`rexmit_count`) does not change. There is no parameter.

## Test scenarios and assertions

Host A (TcpReno without SACK; mss 1000, no timestamps, an initial window of ten segments) sends 10000 bytes at 0.2 s over a path with a round trip of 100 ms; host B acknowledges each segment at once. The RTO is 1 s. The relay removes the second segment once and holds the third to the tenth segment for 0.98 s. The ACK of the first segment comes at 0.30021248 s; the third duplicate ACK sends the fast retransmission at 1.28055744 s; its ACK comes at 1.38073952 s.

The ordered steps: the SYN of host A (captures the sequence number); the fast retransmission of the second segment; from there a guard forbids a retransmission timeout for 0.5 s (the assertion of the fault); the ACK of all 10000 bytes.

- Before the commit (debug build of the commit before, "tcp: fix: Karn's rule ends the RTT measurement at each retransmission"): the test fails, "forbidden event occurred at t=1.30021248 for the guard of step 2": the timer, restarted by the ACK at 0.30021248 s, expires 19.7 ms after the fast retransmission.
- After the commit: the test passes; the ACK of the fast retransmission comes at 1.38073952 s, and no timeout comes.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpReno)
    participant B as host B
    A-xB: segment 2, removed
    B->>A: ACK of segment 1 (0.300 s): the timer runs until 1.300 s
    B->>A: three duplicate ACKs (from 1.280 s), segments 3 to 10 held by the relay
    A->>B: fast retransmission of segment 2 (1.2806 s)
    Note over A: before: the timeout at 1.300 s sends segment 2 again
    Note over A: after: the timer runs until 2.2806 s
    B->>A: ACK of all data (1.381 s)
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6298TimerAfterFastRetransmit", mode = "debug")` runs the same).

## Coverage limits

- The test covers the fast retransmit of TcpReno. Step (C), a retransmission of RACK and the probe take the same function; they have no test of their own.
