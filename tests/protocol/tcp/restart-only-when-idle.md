# The restart window of an idle connection: tests for "tcp: fix: the restart window applies only to an idle connection"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the third commit of the set of small changes of F8 (Step 5a), subject "tcp: fix: the restart window applies only to an idle connection". The fault is BD-79 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc5681RestartOnlyWhenIdle.test](rfc/Rfc5681RestartOnlyWhenIdle.test), program `Rfc5681RestartOnlyWhenIdle`

## Protocol requirement and current gap

RFC 5681 section 4.1, "Restarting Idle Connections", describes the problem of "a potentially inappropriate burst of traffic ... after TCP has been idle for a relatively long period of time", when "all the ACKs have drained from the network", and asks: "a TCP SHOULD set cwnd to no more than RW before beginning transmission if the TCP has not sent data in an interval exceeding the retransmission timeout." Linux `tcp_slow_start_after_idle_check()` returns while `tp->packets_out` is not 0, and restarts only after `delta > icsk_rto` with nothing in flight (Linux v7.0.14, `include/net/tcp.h`). The sentence of the SHOULD names no condition on data in flight, but its section and its reason are about an idle connection, whose ACKs have drained; with data in flight, ACKs still come. So the RFC does not answer for a connection with data in flight, and the generally accepted behavior of Linux decides.

`TcpAlgorithmBase::sendData()` applied the restart when data waited and the last data was sent more than one RTO before, also with data in flight. `time_last_data_sent` changes with new data sent by `dataSent()` and at a timeout, not at a fast retransmit or at a send of step (C), so a recovery or the wait for a timeout reached the condition. The preview of F6 found it in `examples/inet/bulktransfer` `inet__inet`, where cwnd fell from 8305 to 4380 at 10.4878 s during a stall.

## Code correction and protocol result

`sendData()` applies the restart only when no data is in flight (`snd_una == snd_max`), as Linux. The restart window and the condition on the time are unchanged. A connection that waits with data in flight gets its reduction from its timeout (RFC 5681 section 3.1), or from its recovery. There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK and RACK; mss 1000, no timestamps, the tail loss probe off so that a lost last segment waits for its timeout; the default initial window of 4000 bytes) writes 1000 bytes at 0.2 s, 4000 bytes at 0.3 s and 25000 bytes at 1.31 s over a link with a round trip of 20 ms; host B acknowledges each full-sized segment at once (`delayedAckFrameCount = 1`). The relay removes the last segment of the second write once. The ACKs of its first three segments arrive at 0.32 s, grow cwnd to 7000 bytes and restart the retransmission timer, which expires at 1.32035456 s. At 1.31 s the last data was sent 1.01 s before, more than the RTO of 1 s, and 1000 bytes are in flight.

The ordered steps: the SYN of host A (captures the sequence number); the first segment of the third write, at 1.31 s; the sixth segment of the third write within 10 µs (the assertion of the fault); the ACK of the last byte within 5 s.

- Before the commit (debug build of the commit before, "tcp: fix: the tail loss probe retransmits the last segment as it was sent"): the test fails at the step of the sixth segment: at 1.31 s the log shows `Restarting idle connection, CWND is set to 4000`, and host A sends three segments.
- After the commit: the test passes; at 1.31 s the log shows `May send 6000 bytes`, and host A sends six segments.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, no TLP)
    participant B as host B
    A->>B: 4000 bytes at 0.3 s, the last segment removed
    B->>A: ACKs of three segments at 0.32 s, cwnd 7000
    Note over A: 1000 bytes in flight, the RTO at 1.32 s
    Note over A: the application writes 25000 bytes at 1.31 s
    Note over A: before: restart, cwnd 4000, three segments
    Note over A: after: no restart, six segments
    A->>B: the new segments
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc5681RestartOnlyWhenIdle", mode = "debug")` runs the same).

## Coverage limits

- The test covers a wait for a timeout with the tail loss probe off. The wait in a SACK recovery reaches the same condition; it has no test of its own.
- The restart of an idle connection itself is unchanged (`Rfc9438CongestionAvoidanceIdlePeriod` covers an idle period of TcpCubic).
