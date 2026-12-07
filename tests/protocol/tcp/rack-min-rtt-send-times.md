# The minimum RTT of RACK from the send times: tests for "tcp: fix: the minimum RTT of RACK comes from the send times"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the second change of F8 (Step 5a), subject "tcp: fix: the minimum RTT of RACK comes from the send times". The fault is BD-81 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md); the windowed filter of Linux is BD-88, not in this change.
Included test:

- [Rfc8985RackMinRttSendTimes.test](rfc/Rfc8985RackMinRttSendTimes.test), program `Rfc8985RackMinRttSendTimes`

## Protocol requirement and current gap

RFC 8985 section 6.2 step 1: "Use the RTT measurements obtained via [RFC6298] or [RFC7323] to update the estimated minimum RTT in RACK.min_RTT." Step 2 ignores a retransmitted segment as a reference of RACK when "the segment was last retransmitted less than RACK.min_rtt ago", and adds: "The second check is a heuristic when the TCP Timestamp option is not available or when the round-trip time is less than the TCP Timestamp clock granularity." RACK.min_RTT is also the base of the reordering window, `min(RACK.reo_wnd_mult * RACK.min_RTT / 4, SRTT)` (step 4). Linux `tcp_ack_update_rtt()` prefers the RTT of the send stamps, in microseconds ("Prefer RTT measured from ACK's timing to TS-ECR"), and feeds `tcp_update_rtt_min()` with the RTT of the most recently sent segment that the ACK delivers (`ca_rtt_us`: `last_ackt` of `tcp_clean_rtx_queue()`, `last_sackt` of `tcp_sacktag_one()`); with retransmitted data acknowledged (`FLAG_RETRANS_DATA_ACKED`) it takes no RTT of the send stamps from the cumulative ACK. `tcp_rack_advance()` rejects a retransmitted segment whose RTT is below `tcp_min_rtt()` (Linux v7.0.14, `tcp_input.c`).

With the timestamp option, INET took every RTT sample from the clock of the option (`rttMeasurementCompleteUsingTS()`), whose step is 1 ms, and `rttMeasurementComplete()` fed the minimum RTT from each sample. Samples of 0 ms do not count, so on a path with an RTT below 1 ms the minimum RTT was 1 ms, and the ACK of each retransmission was ambiguous for RACK. A segment that was sent before the retransmission and lost was never marked, and in a recovery no probe runs, so it waited for the retransmission timeout. The preview of F6 found it in `examples/ethernet/arptest`: the client `conn-6`, the ACK of the retransmission after 0.79 ms, the timeout at 2.196 s; on master `f3fad51f97` it is the only timeout of that run.

## Code correction and protocol result

- `TcpConnection::updateMinRtt()`: new, the one place that lowers the minimum RTT (`state->minRtt`, RACK.min_RTT), a global minimum of the connection; the windowed filter of Linux is BD-88.
- `TcpSackRexmitQueue::getLatestSendTimeOfOriginals()`: new, the send time of the most recently sent region of a range among the regions sent once and never SACKed; with Karn's rule, none when a region of the range was retransmitted.
- The cumulative ACK (`TcpConnection` at the processing of the ACK) feeds the minimum with the RTT of the send time of the most recently sent segment that it acknowledges first, unless it acknowledges a retransmission; the SACK option (`Rfc6675Recovery::processSACKOption()`) feeds it with the one of the most recently sent segment that it SACKs first. Both feed it after RACK has taken its references of the ACK, so the rule for a retransmission checks the minimum of before the ACK, as `tcp_rack_advance()` does.
- `TcpAlgorithmBase::rttMeasurementComplete()`, the measurements from a send time (without the option, and the handshake with `seedRttFromHandshake`), feeds the minimum as before; the RTT of the option (`rttMeasurementCompleteUsingTS()`) updates only srtt, rttvar and the RTO (`updateRttEstimate()`, the former body). Linux takes the RTT of the option for the minimum only when an ACK gives no RTT of the send stamps; INET never takes it, because of its step of 1 ms.

The reordering window of RACK, a quarter of the minimum RTT, changes with the minimum; this is the form of Linux, which has one minimum for both. There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK, TLP, PRR and timestamps, the defaults; mss 1012, so that a segment holds 1000 bytes beside the option; an initial window of ten segments) sends 13000 bytes at 0.2 s over a link with a round trip of about 0.6 ms (`linkDelay` 0.1 ms); host B acknowledges each segment at once (`delayedAcksEnabled` false). The relay removes the second segment once, and the last segment, at 12000, once. Limited Transmit sends the last segment before the recovery; RACK marks the second segment lost at the third SACK, and the recovery sends it again at 0.20093504 s. Its ACK, at 0.20171856 s, acknowledges everything up to the last segment; the RTT of the retransmission is 0.78 ms, below 1 ms and above the RTT of the send time of the first segment, 0.58 ms.

The ordered steps: the SYN of host A (captures the sequence number); the ACK of the retransmission (`tcp.ackNo == {isn} + 1 + 12000`); from there a guard forbids a retransmission timeout for 2 s; the retransmission of the last segment within 10 µs of that ACK (the assertion of the fault); the ACK of the last byte within 1 s.

- Before the commit (debug build of the commit before, "tcp: fix: the ACK that ends a loss recovery arms the tail loss probe"): the test fails at the step of the retransmission of the last segment, "deadline missed for step 3". At 0.20171856 s the log shows `Measured RTT=1ms` and no `RACK: marked`: the minimum RTT is 1 ms, and the retransmission is no reference.
- After the commit: the test passes. At 0.20171856 s the log shows `RACK: marked 1000 bytes lost by time (RACK.rtt=0.00078352)`, and the last segment leaves again at once.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK, timestamps)
    participant B as host B
    A-xB: segment 2, removed by the relay
    A-xB: the last segment, at 12000 (Limited Transmit), removed
    B->>A: SACKs, RACK marks segment 2 lost
    A->>B: segment 2 again, at 0.20093504 s
    B->>A: ACK of 12000, at 0.20171856 s (RTT 0.78 ms)
    Note over A: before: min RTT 1 ms, the retransmission is ambiguous, nothing marked
    Note over A: after: min RTT 0.58 ms, RACK marks the last segment
    A->>B: the last segment again
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985RackMinRttSendTimes", mode = "debug")` runs the same).

## Coverage limits

- The test covers the rule for a retransmission at the cumulative ACK. The reordering window, a quarter of the minimum RTT, changes in each run with the timestamp option over a short path; it has no test of its own here (`Rfc8985RackReorderingWindowSrtt` keeps its verdict).
- The minimum is global over the connection (BD-88).
