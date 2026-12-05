# The recovery starts before new data: tests for "tcp: fix: an ACK that marks a loss starts the recovery before it sends new data"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), change F6 (Step 2b), subject "tcp: fix: an ACK that marks a loss starts the recovery before it sends new data". The fault is BD-71 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md). F6 lands last of four changes: BD-78 (the quota of PRR in whole segments), BD-80 (the bound of the reordering window of RACK) and BD-75 (RACK at the cumulative ACK) come before it, because F6 alone showed their faults.
Included tests:

- [Rfc6675RecoveryBeforeNewData.test](rfc/Rfc6675RecoveryBeforeNewData.test), program `Rfc6675RecoveryBeforeNewData` (the default loss detection, RACK)
- [Rfc6675RecoveryNotForAcknowledgedSegment.test](rfc/Rfc6675RecoveryNotForAcknowledgedSegment.test), program `Rfc6675RecoveryNotForAcknowledgedSegment`

## Protocol requirement and current gap

RFC 6675 section 2 defines a duplicate acknowledgment as an ACK that carries new SACK information, "even if it carries new data, changes the advertised window, or moves the cumulative acknowledgment point". For such an ACK, step (2) of section 5 says: "If DupAcks < DupThresh but IsLost (HighACK + 1) returns true ... go to step (4)", and step (4) sets ssthresh and cwnd from FlightSize, retransmits the first segment, and sends by the pipe. RFC 5681 section 4.3 asks the same of each recovery: "when the first loss in a window of data is detected, ssthresh MUST be set to no more than the value given by equation (4)". Linux enters the recovery inside the ACK: `tcp_ack()` calls `tcp_fastretrans_alert()`, whose `tcp_time_to_recover()` holds when a segment stays marked lost after `tcp_clean_rtx_queue()` (`tp->lost_out`), before `tcp_cong_control()` (PRR) and before the sending.

RACK (RFC 8985, the default loss detection) marks a segment lost while TCP processes the SACK option of an ACK, before the cumulative ACK of the same ACK advances SND.UNA. So `Rfc6675Recovery::rackDetectAndMarkLost()` did not start the recovery there: it armed the reordering timer of RACK with zero delay, and the timer started it. In the meantime the ACK went on: an ACK of new data grew cwnd and sent new data by the count of the bytes in flight, from which the segment just marked lost had left; a duplicate ACK whose lost segment was not at SND.UNA sent new data by the Limited Transmit of step (3). Then the timer entered the recovery and took ssthresh from a FlightSize that held that new data. The analysis of F2 found this order at the first difference of 23 of the 25 stored runs that the count of the RFCs moves.

## Code correction and protocol result

- `ITcpRecovery::startRecoveryOnLoss()`: new, called for an ACK of new data outside a recovery, after SND.UNA advanced and before the window grows; `false` by default.
- `Rfc6675Recovery::startRecoveryOnLoss()`: first runs the detection of RACK after the cumulative ACK when the ACK advanced the reference of RACK (`rackDetectAfterCumulativeAck()`, which BD-75 runs in a recovery only). It starts the recovery by step (4) when RACK marked a segment lost at this ACK and a marked segment stays after the cumulative ACK (`getLost() > 0`, as `tcp_time_to_recover()` and as the reordering timer of INET ask): the detection of the SACK option runs before SND.UNA moves, so it can mark a segment that the same ACK acknowledges, and such a mark alone starts no recovery. It respects RFC 6675 section 5.1 (no new recovery before the RecoveryPoint of an RTO). With the loss detection of DupThresh it starts no recovery: whether an ACK of new data counts as a duplicate ACK there is BD-74, decided later.
- `TcpClassicAlgorithmBase::receivedAckForUnackedData()` (TcpReno, TcpNewReno, DcTcp) and `TcpCubic::receivedAckForUnackedData()` call it first. When it starts the recovery, step (4) and PRR have processed the ACK: the ACK grows no window and does not go through the recovery a second time; DcTcp still counts its acknowledged bytes.
- `Rfc6675Recovery::receivedDuplicateAck()`: with RACK, a segment marked lost at this ACK starts the recovery in step (2) also when it is not at SND.UNA, so step (3) sends no new data before it.
- The reordering timer stays, and so does its arming at zero delay: an ACK that neither handler sees (a data segment of the peer at SND.UNA, which is no duplicate ACK) still starts its recovery from the timer. When the ACK has started the recovery already, the timer re-arms itself for the next deadline and runs step (C), which PRR has bounded, so it sends nothing more.

Without SACK nothing changes: `Rfc5681Recovery` and `Rfc6582Recovery` keep the default `false`. With SACK and the loss detection of DupThresh nothing changes either.

## Test scenarios and assertions

**Rfc6675RecoveryBeforeNewData.** Host A (TcpNewReno with SACK and RACK, the defaults; mss 1000, no timestamps) writes 2000 bytes at 0.2 s and 6000 bytes at 0.3 s over a link with a round trip of 20 ms; host B delays its ACKs (the default). The relay removes the second segment once. Host B delays the ACK of the first segment. At 0.3 s host A sends the third and the fourth segment; the third arrives out of order, and host B answers at once with an ACK that acknowledges the first segment (new data) and SACKs the third. At that ACK RACK marks the second segment lost: host A sent it 100 ms before the SACKed segment, which is more than the reordering window.

The ordered steps: the SYN of host A (captures the sequence number); the ACK of the first segment arrives at host A (assertion: it carries an option, the SACK block); the first segment with data that host A sends after it must be the retransmission of the second segment (assertion `tcp.sequenceNo == {isn} + 1 + 1000`); the ACK of all 8000 bytes arrives.

- Before the commit (debug build of the commit of BD-75): the test fails at 0.32018304 s: after "RACK: marked 2000 bytes lost", the ACK sends four new segments (sequence numbers isn + 1 + 4000 to isn + 1 + 7000), and only then the reordering timer enters the recovery ("PRR fast recovery: entering, priorCwnd=5000 ssthresh=3500") and retransmits the second segment.
- After the commit: the test passes; at the same ACK "The ACK of new data shows a loss: the loss recovery starts before new data is sent", the recovery starts ("priorCwnd=4000 ssthresh=2000"), the second segment leaves first, and the new data follows by PRR.

**Rfc6675RecoveryNotForAcknowledgedSegment.** Host A sends 1000 bytes at 0.2 s and 2000 bytes at 0.3 s over the same link; host B delays its ACKs, and the relay removes the second segment once. Host B holds the ACK of the first segment; the third segment arrives out of order, and host B answers at once with an ACK that acknowledges the first segment and SACKs the third. At that ACK the detection of the SACK option marks the first segment lost, as it was sent 100 ms before the SACKed one, but the ACK acknowledges it; the second segment was sent with the third, so it is not marked there. The cumulatively acknowledged first segment then sets RACK.rtt to its own round trip, 120 ms (BD-75, the order of Linux), so the reordering timer of RACK marks the second segment lost about 100 ms later.

The ordered steps: the SYN of host A; the ACK of the first segment with the SACK block of the third; meanwhile, for 50 ms, the second segment must not be sent again; the retransmission of the second segment within 200 ms; the ACK of all 3000 bytes.

- The test passes before the commit too (debug build of BD-75): there the ACK starts no recovery, and the reordering timer starts it at 0.4503366 s. It guards the condition `getLost() > 0` of this commit: a scratch build of this commit without the condition (the code of the preview of 2026-12-04 before its repair `9b85d4a3c4`) fails at 0.32026928 s, where "The ACK of new data shows a loss: the loss recovery starts before new data is sent" starts a recovery for the acknowledged segment ("PRR fast recovery: entering, priorCwnd=4000 ssthresh=2000") and retransmits the second segment at once.
- After the commit: the test passes; the ACK starts no recovery, and the reordering timer marks the second segment lost at 0.4503366 s (RACK.rtt 0.12026928 s) and starts the recovery.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK)
    participant R as relay
    participant B as host B (delayed ACK)
    A->>B: segment 1 (ACK delayed)
    A->>R: segment 2
    Note over R: removes it
    A->>B: segments 3 and 4 (0.3 s)
    B->>A: ACK of segment 1, SACK of segment 3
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
