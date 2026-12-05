# RACK at the cumulative ACK: tests for "tcp: fix: RACK takes its reference from the cumulatively acknowledged segments too"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the third of the four changes with which change F6 (Step 2b) lands, subject "tcp: fix: RACK takes its reference from the cumulatively acknowledged segments too". The fault is BD-75 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc8985RackCumulativeAck.test](rfc/Rfc8985RackCumulativeAck.test), program `Rfc8985RackCumulativeAck`

## Protocol requirement and current gap

RFC 8985 section 6.2 runs five steps at each ACK. Step 2 updates RACK.rtt, RACK.xmit_ts and RACK.end_seq "for each Segment newly acknowledged, cumulatively or selectively"; it skips a retransmitted segment when the TSecr of the ACK is older than its last transmission, or when it was retransmitted less than RACK.min_RTT ago. Step 3 sets RACK.reordering_seen when a never retransmitted segment below RACK.fack is acknowledged, selectively or cumulatively. Step 5 marks lost each unacknowledged segment that was sent before RACK.xmit_ts and whose time has passed. Linux `tcp_ack()` tags the SACK blocks (`tcp_sacktag_write_queue()`), then `tcp_clean_rtx_queue()` calls `tcp_rack_advance()` for each fully acknowledged segment that no SACK tagged before (and that `tcp_skb_spurious_retrans()` does not reject) and records the lowest never retransmitted one for `tcp_check_sack_reordering()`; then `tcp_fastretrans_alert()` runs `tcp_rack_mark_lost()` when the reference advanced (`tp->rack.advanced`), before PRR and the sending.

`Rfc6675Recovery::rackDetectAndMarkLost()` took the reference only from SACKed regions, and `processSACKOption()` called it only for an ACK with new SACK information. A partial ACK without SACK blocks, which is the ACK of a retransmission when the whole tail of the window is lost, advanced no reference and ran no detection, so the lost tail waited for the retransmission timeout. The preview of F6 found it in `examples/inet/bulktransfer` `inet__inet` (the server `conn-19` stalled from its partial ACK at 9.65 s to its timeout at 10.65 s). Two more gaps showed when the reference moved: the walk of `nextSeg()` for RACK stopped at the highest SACKed octet, so a marked tail above every SACK block was never sent, and the reordering check of a cumulative ACK looked only at its first segment, so a retransmission at SND.UNA hid a never retransmitted segment above it that arrived late.

## Code correction and protocol result

- `Rfc6675Recovery::rackAdvanceOnCumulativeAck()` (from `segmentsAcked()`, while the scoreboard of the acknowledged range is intact): step 2 for each fully acknowledged region that was never SACKed (`everSacked`, which the RTO keeps), in sequence order; it skips a retransmission whose TSecr is older than its last send, and a retransmission acknowledged in less than minRtt. RACK.rtt takes the RTT of the last segment processed, in the order of Linux: the SACKed ones first, then the cumulatively acknowledged ones in sequence order. RFC 8985 takes them in ascending order of their send times, so its RACK.rtt is that of the most recently sent one; a comment in the code names this difference.
- `Rfc6675Recovery::rackDetectAfterCumulativeAck()`: step 5 after SND.UNA moved, when the cumulative ACK advanced the reference. In this change it runs at each ACK of new data in a recovery (`receivedAckForUnackedData()`), before PRR and step (C) use the scoreboard. Outside a recovery the reference advances, and the detection runs at the next ACK with SACK blocks or at the reordering timer, as before. The change that starts the recovery at the ACK that shows a loss (F6, BD-71) runs it outside a recovery too: a mark there exists to start a recovery, which is the subject of F6.
- `segmentsAcked()`: step 3 takes the lowest cumulatively acknowledged region that was neither retransmitted nor SACKed (Linux `reord`), also when a retransmitted region lies below it.
- `nextSeg()`: the walk of RACK runs to SND.MAX, so a marked segment above every SACK block is sent, as Linux retransmits each segment marked lost.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK and PRR, the defaults; mss 1000, no timestamps, an initial window of ten segments) sends 10000 bytes at 0.2 s over a link with a round trip of 20 ms, all in its first flight. The relay removes the second segment and the last three segments of that flight once. The SACKs of the third to the seventh segment start the recovery at the third of them, which retransmits the second segment. Its ACK acknowledges the first seven segments and carries no SACK block, since host B has nothing above them. The relay holds that ACK for 2 ms, so the round trip of the retransmission is longer than the minimum RTT and not ambiguous. Host A sent the retransmission after the last three segments, so at that ACK RACK marks them lost.

The ordered steps: the SYN of host A (captures the sequence number); the retransmission of the second segment; the partial ACK (assertion: no option); the first data segment after it within 10 µs, which must be the eighth segment (assertion); the ACK of the last byte within 5 s.

- Before the commit (debug build of the commit of BD-80): the test fails at 0.24272008 s: at the partial ACK of 0.24271008 s PRR allows 1500 bytes (`PRR: pipe=3000 ssthresh=4500 prrDelivered=4000 prrOut=1000 sndcnt=1500`), but no segment is marked lost and no new data is left, so nothing is sent, and the tail would wait for the retransmission timeout.
- After the commit: the test passes; at the partial ACK the log shows `RACK: marked 3000 bytes lost by time (RACK.rtt=0.02218208)`, and the eighth and the ninth segment leave at once.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK, PRR)
    participant B as host B
    A-xB: segment 2, removed by the relay
    A->>B: segments 3 to 7
    A-xB: segments 8 to 10, removed by the relay
    B->>A: SACKs of segments 3 to 7
    Note over A: the recovery starts, segment 2 again
    A->>B: segment 2 again
    B->>A: ACK of segments 1 to 7, no SACK block (2 ms late)
    Note over A: before: no reference, nothing marked, the RTO later
    Note over A: after: the retransmission is the reference, segments 8 to 10 marked lost
    A->>B: segments 8 and 9 again, at once
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985RackCumulativeAck", mode = "debug")` runs the same).
- `Rfc6675RecoveryNotForAcknowledgedSegment`, the test of the change after this one, passes from this commit on: its scenario needs RACK.rtt from a cumulatively acknowledged segment.
- The module test `tcp_sack_old_ack_1` (`tests/module`) gets a new scenario with this commit. Its subject is an ACK below SND.UNA whose SACK blocks report new data. In its old scenario RACK found the hole only from the SACK blocks of the late ACKs. With this commit RACK marks every unSACKed segment lost at the ACK of the retransmission of segment 1, as Linux does, so the late ACKs had nothing left to show. In the new scenario the tester drops the four ACKs that SACK 5001:9001 and delays the one that SACKs 5001:10001. At the ACK 4001, RACK marks 4001:10001 lost, and PRR sends 4001:5001 and 5001:6001 again. At the late ACK, the SACKed 5001:10001 counts as delivered data: host A sends new data at once (t=1.010) and none of the SACKed segments again, as Linux does in the packetdrill script `prr-ss-ack-below-snd_una-cubic`. A scratch build without the processing of a late ACK (the old_ack path of `isDuplicateAck()`) sends the new data only after the ACK 10001, at t=1.013, and fails the test.

## Coverage limits

- The test covers a partial ACK without SACK blocks in a recovery. The checks of step 2 for an ambiguous retransmission (TSecr, minRtt) and the step 3 for a cumulative ACK have no test of their own.
- In this change the detection after a cumulative ACK runs in a recovery only; F6 adds it outside a recovery.
- INET's minimum RTT with timestamps has the step of the timestamp clock, 1 ms, so the ACK of a retransmission within less than 1 ms is ambiguous and gives no reference, where Linux measures the RTT of the send stamps in microseconds. This difference is older than the change; `examples/ethernet/arptest` shows it (BD-81).
