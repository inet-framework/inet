# The reordering timer of RACK in a recovery: tests for "tcp: fix: the reordering timer of RACK sends a loss that it marks in a recovery"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the second change of F8 after the set of six (the second gate A of F8), subject "tcp: fix: the reordering timer of RACK sends a loss that it marks in a recovery". The fault is BD-86 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc8985ReorderingTimerInRecovery.test](rfc/Rfc8985ReorderingTimerInRecovery.test), program `Rfc8985ReorderingTimerInRecovery`

## Protocol requirement and current gap

RFC 6675 section 4 (step (4.4)) counts in the pipe the data that "has not been determined to have been dropped in the network", and with RACK RFC 9937 section 6.2 computes the data in flight "subtracting out bytes marked lost in the scoreboard". RFC 8985 section 6.2 recommends the reordering timer "for timely loss detection": it runs the detection when no ACK comes. Linux `tcp_rack_reo_timeout()` (`tcp_recovery.c`, Linux v7.0.14) compares `tcp_packets_in_flight()` before and after the detection, and when the timer changed it, it enters the recovery or calls `tcp_xmit_retransmit_queue()`, which sends by the data in flight of now.

In a recovery, `Rfc6675Recovery::reoTimeout()` ran step (C) with the pipe of the last ACK. That pipe still counted the segments that the timer had just marked, so `cwnd - pipe` stayed below one segment, step (C) sent nothing, and the marked segments waited for the next ACK. The analysis of F8 found no timeout of the stored runs with this first cause; in `examples/inet/nclients` the segments that the timer marks at 0.142 s and 0.148 s wait for the next ACK.

## Code correction and protocol result

`Rfc6675Recovery` records that a loss was marked since the last step (C) (`lossMarkedSinceStepC`): `rackDetectAndMarkLost()` sets it when it marks, and `stepC()` clears it. In a recovery, `reoTimeout()` computes the pipe again (`setPipe()`) and runs step (C) only when such a loss exists: a mark of the timer itself, as in Linux, or a mark of an ACK that the recovery did not process (such an ACK arms the timer at zero delay, see `rackDetectAndMarkLost()`), which Linux would have sent at the ACK. Outside a recovery the timer starts the recovery, as before. There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK and PRR, the defaults; mss 1000, no timestamps, an initial window of ten segments) sends 30000 bytes at 0.2 s over a link with a round trip of 20 ms; host B acknowledges each segment at once. The relay holds the second segment for 0.2 ms, so RACK sees reordering and keeps its reordering window (a quarter of the minimum RTT) in the recovery. It removes the segment at 5000 once and delays its retransmission by 30 ms, and it removes the segment at 11000 once. The reordering timer marks the segment at 5000 lost at 0.22600472 s and starts the recovery. The next timer marks the segment at 11000 lost at 0.2455844 s, after the last ACK of the window (0.241316 s) and before the ACKs of the segments that the recovery sent.

The ordered steps: the SYN of host A (captures the sequence number); the SACK of the segment at 2000 before the ACK of the segment at 1000, and that ACK, while a guard forbids a second send of the segment at 1000 (the reordering of RFC 8985 section 6.2, step 3); the retransmission of the segment at 5000, 5 ms to 10 ms after the last ACK at host A; the retransmission of the segment at 11000, 4.2 ms to 10 ms after the last ACK, which still acknowledges 5000 only (the assertion of the fault); the ACK of the last byte. A guard takes the time and the acknowledgment number of each ACK at host A. The times are the remaining time of RFC 8985 section 6.2, step 5, after the last ACK: min_RTT/4 for the segment at 5000 (5.006 ms with the RTT of the handshake, 5.046 ms with the RTT of the first data segment), and 0.777 ms less for the segment at 11000, which left 0.777 ms before the segment of that ACK. Linux arms the timer at `usecs_to_jiffies(timeout + TCP_TIMEOUT_MIN_US)` (`tcp_recovery.c`, Linux 7.1.3), at most 10 ms here. A retransmission at an ACK, of a sender that sees no reordering or that waits for the next ACK, fails.

- Before the commit (debug build of the commit before, "tcp: fix: a retransmission of the segment at SND.UNA restarts the retransmission timer"): the first version of the test failed, "deadline missed for step 2": the log shows `RACK: marked 1000 bytes lost by time` at 0.2455844 s, and nothing leaves. The segment at 11000 then leaves at the next ACK, at 0.26072416 s, so the present test fails at its retransmission: no time passes between the last ACK and it.
- After the commit: the test passes; the segment at 11000 leaves again at 0.2455844 s.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK)
    participant B as host B
    A-xB: segment at 5000 and segment at 11000, removed
    Note over A: 0.226 s: the timer marks 5000, the recovery starts
    B->>A: the last SACK of the window (0.2413 s)
    Note over A: 0.2456 s: the timer marks 11000
    Note over A: before: the pipe of the last ACK, nothing sent
    A->>B: after: segment at 11000 again (0.2456 s)
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985ReorderingTimerInRecovery", mode = "debug")` runs the same).

## Coverage limits

- The test covers a mark of the timer. A mark of an ACK that the recovery does not process, which arms the timer at zero delay, has no test of its own.
