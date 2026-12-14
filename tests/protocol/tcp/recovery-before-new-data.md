# The recovery starts before new data: tests for "tcp: fix: an ACK that marks a loss starts the recovery before it sends new data"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), change F6 (Step 2b), subject "tcp: fix: an ACK that marks a loss starts the recovery before it sends new data". The fault is BD-71 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md). F6 lands last of four changes: BD-78 (the quota of PRR in whole segments), BD-80 (the bound of the reordering window of RACK) and BD-75 (RACK at the cumulative ACK) come before it, because F6 alone showed their faults.
Included tests:

- [Rfc6675RecoveryBeforeNewData.test](rfc/Rfc6675RecoveryBeforeNewData.test), program `Rfc6675RecoveryBeforeNewData` (the default loss detection, RACK)
- [Rfc6675RecoveryNotForAcknowledgedSegment.test](rfc/Rfc6675RecoveryNotForAcknowledgedSegment.test), program `Rfc6675RecoveryNotForAcknowledgedSegment`

## Protocol requirement and current gap

RFC 6675 section 2 defines a duplicate acknowledgment as an ACK that carries new SACK information, "even if it carries new data, changes the advertised window, or moves the cumulative acknowledgment point". For such an ACK, step (2) of section 5 says: "If DupAcks < DupThresh but IsLost (HighACK + 1) returns true ... go to step (4)", and step (4) sets ssthresh and cwnd from FlightSize, retransmits the first segment, and sends by the pipe. RFC 5681 section 4.3 asks the same of each recovery: "when the first loss in a window of data is detected, ssthresh MUST be set to no more than the value given by equation (4)". Linux enters the recovery inside the ACK: `tcp_ack()` calls `tcp_fastretrans_alert()`, whose `tcp_time_to_recover()` holds when a segment stays marked lost after `tcp_clean_rtx_queue()` (`tp->lost_out`), before `tcp_cong_control()` (PRR) and before the sending.

With RACK (RFC 8985, the default loss detection, which both tests use), RFC 8985 governs the start of the recovery: "the sender also enters fast recovery when there are any number of SACKed segments, as long as the reorder window has passed for some non-SACKed segments" (rfc8985.txt:747-751), and the SACK recovery of RFC 6675 "MUST NOT be used with RACK-TLP" (rfc8985.txt:1240-1241). The tests keep the names under which they were written. In the scenario of `Rfc6675RecoveryBeforeNewData`, with one SACKed segment, the IsLost (HighACK + 1) of RFC 6675 would be false; the recovery starts because RACK marks the segment lost. RFC 5681 section 4.3 still sets the threshold of that recovery (rfc5681.txt:665-666).

RACK (RFC 8985, the default loss detection) marks a segment lost while TCP processes the SACK option of an ACK, before the cumulative ACK of the same ACK advances SND.UNA. So `Rfc6675Recovery::rackDetectAndMarkLost()` did not start the recovery there: it armed the reordering timer of RACK with zero delay, and the timer started it. In the meantime the ACK went on: an ACK of new data grew cwnd and sent new data by the count of the bytes in flight, from which the segment just marked lost had left; a duplicate ACK whose lost segment was not at SND.UNA sent new data by the Limited Transmit of step (3). Then the timer entered the recovery and took ssthresh from a FlightSize that held that new data. The analysis of F2 found this order at the first difference of 23 of the 25 stored runs that the count of the RFCs moves.

## Code correction and protocol result

- `ITcpRecovery::startRecoveryOnLoss()`: new, called for an ACK of new data outside a recovery, after SND.UNA advanced and before the window grows; `false` by default.
- `Rfc6675Recovery::startRecoveryOnLoss()`: first runs the detection of RACK after the cumulative ACK when the ACK advanced the reference of RACK (`rackDetectAfterCumulativeAck()`, which BD-75 runs in a recovery only). It starts the recovery by step (4) when RACK marked a segment lost at this ACK and a marked segment stays after the cumulative ACK (`getLost() > 0`, as `tcp_time_to_recover()` and as the reordering timer of INET ask): the detection of the SACK option runs before SND.UNA moves, so it can mark a segment that the same ACK acknowledges, and such a mark alone starts no recovery. It respects RFC 6675 section 5.1 (no new recovery before the RecoveryPoint of an RTO). With the loss detection of DupThresh it starts no recovery: whether an ACK of new data counts as a duplicate ACK there is BD-74, decided later.
- `TcpClassicAlgorithmBase::receivedAckForUnackedData()` (TcpReno, TcpNewReno, DcTcp) and `TcpCubic::receivedAckForUnackedData()` call it first. When it starts the recovery, step (4) and PRR have processed the ACK: the ACK grows no window and does not go through the recovery a second time; DcTcp still counts its acknowledged bytes.
- `Rfc6675Recovery::receivedDuplicateAck()`: with RACK, a segment marked lost at this ACK starts the recovery in step (2) also when it is not at SND.UNA, so step (3) sends no new data before it.
- The reordering timer stays, and so does its arming at zero delay: an ACK that neither handler sees (a data segment of the peer at SND.UNA, which is no duplicate ACK) still starts its recovery from the timer. When the ACK has started the recovery already, the timer re-arms itself for the next deadline and runs step (C), which PRR has bounded, so it sends nothing more.

Without SACK nothing changes: `Rfc5681Recovery` and `Rfc6582Recovery` keep the default `false`. With SACK and the loss detection of DupThresh nothing changes either.

## Test scenarios and assertions

**Rfc6675RecoveryBeforeNewData.** Host A (TcpNewReno with SACK and RACK, the defaults; mss 1000, no timestamps) writes 10000 bytes at 0.2 s, 2000 bytes at 0.3 s and 20000 bytes at 0.32 s over a link with a round trip of 20 ms; host B delays its ACKs (the default). The first write grows cwnd in slow start (to 9000 bytes in INET), and host B acknowledges all of it by 0.3 s. The relay removes the second segment of the second write once. Host B delays the ACK of the first segment of that write. At 0.32 s the third write fills cwnd; its first segment arrives out of order, and host B answers at once with an ACK that acknowledges the first segment of the second write (new data) and SACKs the segment after the removed one. At that ACK RACK marks the removed segment lost: host A sent it 20 ms before the SACKed segment, which is more than the reordering window of 5 ms. The third write restarts the timer of the loss probe, about 40 ms, so no probe comes before the ACK. Until stage S6 of the TCP test repairs the test wrote 2000 bytes at 0.2 s and 6000 bytes at 0.3 s; there half of FlightSize was below 2*SMSS, so the threshold that it checked, 2000, was the floor of equation (4), and the step of the retransmission looked only at the segments after the threshold.

The ordered steps: observers record the segments, cwnd and ssthresh of host A and the ACKs of host B; the SYN of host A (captures the sequence number); the ACK of the first segment of the second write arrives at host A (assertion: a SACK block over the segment after the removed one); the first segment with data that host A sends after that ACK must be the retransmission of the removed segment (assertion `tcp.sequenceNo == {isn} + 1 + 11000`), and before it, in the instant of the ACK, the observers must have seen the threshold of the recovery at half of FlightSize after the ACK (8000 bytes in INET) or before it (9000 bytes), or between them (rfc5681.txt:379, 665-666; RFC 6675 step (4.2), rfc6675.txt:422; Linux max(cwnd / 2, 2) packets, `tcp_reno_ssthresh()`), with cwnd full at the ACK and half of FlightSize above 2*SMSS; the ACK of all 32000 bytes arrives. A sender that sends new data at the ACK fails the assertion of the retransmission. A sender that retransmits at the ACK and starts the recovery one event later, at the reordering timer, sends the retransmission before the threshold and fails too.

- Before the commit (debug build of the commit of BD-75, with the scenario of that time): the test fails at 0.32018304 s: after "RACK: marked 2000 bytes lost", the ACK sends four new segments (sequence numbers isn + 1 + 4000 to isn + 1 + 7000), and only then the reordering timer enters the recovery ("PRR fast recovery: entering, priorCwnd=5000 ssthresh=3500") and retransmits the second segment.
- After the commit (the scenario of that time): the test passes; at the same ACK "The ACK of new data shows a loss: the loss recovery starts before new data is sent", the recovery starts ("priorCwnd=4000 ssthresh=2000"), the second segment leaves first, and the new data follows by PRR.
- The scenario of S6 (tree of `e0e64fcc50`): the test passes; at 0.34018304 s the recovery starts at the ACK ("PRR fast recovery: entering, priorCwnd=9000 ssthresh=4000", half of FlightSize after the ACK), and the removed segment leaves first. A scratch build without the call of `startRecoveryOnLoss()` in `TcpClassicAlgorithmBase::receivedAckForUnackedData()`, which brings back the order of BD-71, fails: the ACK sends two new segments (isn + 1 + 19000 and isn + 1 + 20000), and then the reordering timer enters the recovery ("priorCwnd=10000 ssthresh=5000") and retransmits the removed segment.

**Rfc6675RecoveryNotForAcknowledgedSegment.** Host A sends 1000 bytes at 0.2 s and 2000 bytes at 0.3 s over the same link; host B delays its ACKs, and the relay removes the second segment once. Host B holds the ACK of the first segment; the third segment arrives out of order, and host B answers at once with an ACK that acknowledges the first segment and SACKs the third. At that ACK the detection of the SACK option marks the first segment lost, as it was sent 100 ms before the SACKed one, but the ACK acknowledges it; the second segment was sent with the third, so it is not marked there. The cumulatively acknowledged first segment then sets RACK.rtt to its own round trip, 120 ms (BD-75, the order of Linux), so the reordering timer of RACK marks the second segment lost about 105 ms later. RFC 8985 step 2 takes the segments in ascending order of their send times (rfc8985.txt:694-704), so RACK.rtt stays the 20 ms of the third segment, and its timer marks the second segment lost about 5 ms after the ACK, one reordering window of min_RTT/4. The test accepts both times: its subject is that the ACK starts no recovery.

The ordered steps: the SYN of host A; the ACK of the first segment with the SACK block of the third; meanwhile, for 4 ms, less than the reordering window, the second segment must not be sent again; the retransmission of the second segment within 200 ms; the ACK of all 3000 bytes.

- The test passes before the commit too (debug build of BD-75): there the ACK starts no recovery, and the reordering timer starts it at 0.4503366 s. It guards the condition `getLost() > 0` of this commit: a scratch build of this commit without the condition (the code of the preview of 2026-12-04 before its repair `9b85d4a3c4`) fails at 0.32026928 s, where "The ACK of new data shows a loss: the loss recovery starts before new data is sent" starts a recovery for the acknowledged segment ("PRR fast recovery: entering, priorCwnd=4000 ssthresh=2000") and retransmits the second segment at once.
- After the commit: the test passes; the ACK starts no recovery, and the reordering timer marks the second segment lost at 0.4503366 s (RACK.rtt 0.12026928 s) and starts the recovery. The tree of today does so at 0.4253366 s, one reordering window of 5 ms, a quarter of the minimum RTT of 20 ms, after 0.3 s + RACK.rtt.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK)
    participant R as relay
    participant B as host B (delayed ACK)
    A->>B: first write (0.2 s), all acknowledged
    A->>B: segment 1 of the second write (0.3 s, ACK delayed)
    A->>R: segment 2 of the second write
    Note over R: removes it
    A->>B: third write (0.32 s), cwnd full
    B->>A: ACK of segment 1, SACK of the first segment of the third write
    Note over A: RACK marks segment 2 lost
    Note over A: before: new data first, the recovery one event later
    Note over A: after: step (4) at this ACK, segment 2 first
    A->>B: segment 2 again
```

## Execution and evidence

- After a debug build: the runner of the tests is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6675RecoveryBeforeNewData", mode = "debug")` runs the same, with the name of each test).
- `examples/inet/tcpclientserver` `inet-newreno` showed the fault on master at 0.4362218 s: "RACK: marked 2896 bytes lost", "May send 5828 bytes" and four new segments, then the timer at the same time, "PRR fast recovery: entering".
- The module tests `tcp_reordering_1` and `tcp_reordering_3` (`tests/module`) change their expected output with this commit: the runs end at 3.004 s in place of 3.005 s. At the ACK of all data, the detection after the cumulative ACK re-arms the reordering timer of RACK, and with nothing left to mark it cancels the timer, which fired at 3.005 s with nothing to do.

## Coverage limits

- The tests cover the default loss detection, RACK, and an ACK of new data. The duplicate ACK whose lost segment is not at SND.UNA has no test of its own.
- The change does not reach the loss detection of DupThresh; no stored run uses it.
- At the ACK that ends a recovery, Linux can start a new recovery when a segment above the RecoveryPoint is marked lost; INET does not. PRR gets `newlyLost = 0` from each caller, where Linux passes the newly lost packets. Both differences are older than the change and stay (BD-82, BD-83).
- The duplicate ACK of RFC 6675 section 2 in general (an ACK of new data with new SACK information counts in DupAcks, and its step (3)) is BD-74, decided later.
