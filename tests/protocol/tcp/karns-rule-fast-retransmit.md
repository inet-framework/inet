# Karn's rule at each retransmission: tests for "tcp: fix: Karn's rule ends the RTT measurement at each retransmission"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the fourth commit of the set of small changes of F8 (Step 5a), subject "tcp: fix: Karn's rule ends the RTT measurement at each retransmission". The fault is BD-76 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6298KarnsRuleFastRetransmit.test](rfc/Rfc6298KarnsRuleFastRetransmit.test), program `Rfc6298KarnsRuleFastRetransmit`

## Protocol requirement and current gap

RFC 6298 section 3: "RTT samples MUST NOT be made using segments that were retransmitted (and thus for which it is ambiguous whether the reply was for the first instance of the packet or a later instance)." Linux takes no RTT of the send stamps from an ACK that acknowledges retransmitted data (`tcp_clean_rtx_queue()`: `FLAG_RETRANS_DATA_ACKED`; Linux v7.0.14, `tcp_input.c`).

Without the timestamp option, INET measures the RTT by timing one segment at a time (`rtseq`, `rtseq_sendtime` in `TcpAlgorithmBase`). The retransmission timeout ended the measurement (`processRexmitTimer()`), and F7 ended it for the probe of a FIN with data (`cancelRttMeasurement()`); no other retransmission did. A fast retransmit, a send of step (C) of RFC 6675 or a probe of the timed segment kept the measurement, and the ACK of the retransmission gave a sample from the first copy. The preview of F7 measured a sample of 800 ms from a probe (`runs/f5-f7/data/scratch-karn-no-fin-probe.log` of the evidence of the follow-up plan). The analysis of F8 found no stored run whose results this changes.

## Code correction and protocol result

`TcpAlgorithmBase::segmentRetransmitted()`, which the retransmission of the timer, the fast retransmit (`retransmitOneSegment()`), `retransmitData()` and the probe call, ends a measurement that times a byte of the retransmitted range (`cancelRttMeasurement()`). Step (C) of `Rfc6675Recovery` sends with `sendSegment()` and calls `cancelRttMeasurement()` itself for a retransmission. The rule is that of RFC 6298, on the timed segment: an ACK of the timed segment that also acknowledges an earlier retransmitted segment still gives a sample, where Linux takes none. There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK and RACK; mss 1000, no timestamps) writes 1000 bytes at 0.2 s and 3000 bytes at 0.3 s over a link with a round trip of 20 ms; host B acknowledges each segment at once. The first write gives the one permitted sample, 20.18 ms. The measurement then times the first segment of the second write, which the relay removes once. The reordering timer of RACK starts the recovery at 0.32540104 s, which sends the timed segment again; its ACK arrives at 0.34558312 s.

The ordered steps: the SYN of host A (captures the sequence number); the sample of the first write; the fast retransmission of the timed segment; from there a guard forbids a sample for 1 s (the assertion of the fault); the ACK of the retransmitted segment, inside the window of the guard.

- Before the commit (debug build of the commit before, "tcp: fix: the restart window applies only to an idle connection"): the test fails, "forbidden event occurred at t=0.34558312 for the guard of step 3": the log shows `Round-trip time measured on rtseq=26000: 46ms`.
- After the commit: the test passes; at 0.32540104 s the log shows `Cancelling RTT measurement on rtseq=26000: a retransmission sends it again`, and the ACK gives no sample.
- `Rfc6298KarnsRule` and `Rfc6298KarnsRuleTailLossProbe` pass before and after; the log line that the second quotes now reads "a retransmission sends it again".

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, no timestamps)
    participant B as host B
    A->>B: 1000 bytes at 0.2 s, sample 20 ms
    A-xB: the timed segment at 0.3 s, removed
    A->>B: two more segments
    B->>A: two SACKs
    Note over A: RACK starts the recovery at 0.3254 s
    A->>B: the timed segment again
    B->>A: the ACK at 0.3456 s
    Note over A: before: sample 46 ms from the first copy
    Note over A: after: the measurement ended at the retransmission
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6298KarnsRuleFastRetransmit", mode = "debug")` runs the same).
- The module test `tcp_pmtud_restore_1` moves: the ACK 861 at 1.205 s acknowledges the retransmission of 501:861 that the ICMP error of PMTUD sent, so it gives no sample, and the RTO stays at its initial 3 s. The rest of the segment, 861:1001, leaves again by the fast retransmit at 3.005 s and not by the timeout at 2.207 s; the test now expects that retransmission, 861:1361, with the restored 500 bytes.

## Coverage limits

- The test covers the fast retransmit. The send of step (C) and the probe of a segment without a FIN take the same call; they have no test of their own.
- With the timestamp option no measurement of `rtseq` runs, so the change does not reach those connections.
