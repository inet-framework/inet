# The duplicate ACK of RFC 6675 that moves SND.UNA: tests for "tcp: fix: with DupThresh, an ACK that moves SND.UNA with new SACK information is a duplicate ACK"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the third of the three commits of BD-74 in F8 (the second gate A of F8), subject "tcp: fix: with DupThresh, an ACK that moves SND.UNA with new SACK information is a duplicate ACK". The fault is BD-74 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc6675DuplicateAckMovesSndUna.test](rfc/Rfc6675DuplicateAckMovesSndUna.test), program `Rfc6675DuplicateAckMovesSndUna` (step (2))
- [Rfc6675LimitedTransmitAckMovesSndUna.test](rfc/Rfc6675LimitedTransmitAckMovesSndUna.test), program `Rfc6675LimitedTransmitAckMovesSndUna` (step (3))

## Protocol requirement and current gap

RFC 6675 section 2 defines a duplicate acknowledgment as "a segment that arrives carrying a SACK block that identifies previously unacknowledged and un-SACKed octets between HighACK and HighData", and adds: "Note that an ACK which carries new SACK data is counted as a duplicate acknowledgment under this definition even if it carries new data, changes the advertised window, or moves the cumulative acknowledgment point". Section 5: "If the incoming ACK is a cumulative acknowledgment, the TCP MUST reset DupAcks to zero. If the incoming ACK is a duplicate acknowledgment per the definition in Section 2 (regardless of its status as a cumulative acknowledgment), and the TCP is not currently in loss recovery, the TCP MUST increase DupAcks by one and take the following steps": (1) "If DupAcks >= DupThresh, go to step (4)"; (2) "If DupAcks < DupThresh but IsLost (HighACK + 1) returns true ... go to step (4)"; (3) "The TCP MAY transmit previously unsent data segments as per Limited Transmit [RFC5681], except that the number of octets which may be sent is governed by pipe and cwnd".

These are the steps of the loss detection of DupThresh. With RACK, the default, RFC 8985 section 9.2 says that "the algorithm [RFC6675] MUST NOT be used with RACK-TLP", and the ACK of new data sends by the window of RFC 5681 section 3.1 (or by the count of Linux with `bytesInFlightRule = "linux"`). Linux runs `tcp_fastretrans_alert()` for an ACK with newly SACKed data and sends by `tcp_snd_cwnd() - tcp_packets_in_flight()` (Linux v7.0.14); it has no count of duplicate ACKs with SACK.

`Rfc6675Recovery::isDuplicateAck()` counts an ACK only when it does not move SND.UNA, so with DupThresh steps (1) to (3) did not run for such an ACK, and the recovery started only at a later duplicate ACK.

## Code correction and protocol result

- `TcpConnectionState`: `newSackInSegment`, set by `Rfc6675Recovery::processSACKOption()` when a block SACKs data that no SACK reported before and reset at each segment; `duplicateAckOfNewData`, set by the recovery when it counts an ACK of new data as a duplicate ACK.
- `Rfc6675Recovery::startRecoveryOnLoss()`: with DupThresh, an ACK of new data with new SACK information goes to step (4) when DupThresh is 1 (step (1), DupAcks being 1) or IsLost (SND.UNA) holds (step (2)); RFC 6675 section 5.1 still blocks a recovery before the RecoveryPoint of a timeout. With RACK it is unchanged.
- `ITcpRecovery::receivedAckForUnackedDataOutsideRecovery()`: new, called by `TcpClassicAlgorithmBase` and `TcpCubic` for an ACK of new data that started no recovery, after the window grew and before the sending by the window. With DupThresh, `Rfc6675Recovery` counts the ACK as a duplicate ACK when it carries new SACK information and runs step (3) (`limitedTransmitByPipe()`, steps (3.1) to (3.3), which the refactor of the first commit of BD-74 made a function, and which counts as Limited Transmit only the data beyond the window, by the second commit). Not in the recovery of a timeout (section 5 applies when "the TCP is not currently in loss recovery"), and not with RACK.
- `TcpConnection::resetDupAcksAfterAckOfNewData()`: after an ACK of new data DupAcks is 1 when the recovery counted it as a duplicate ACK, and the bytes of Limited Transmit of its step (3) stay; else DupAcks and those bytes are 0, as before.

There is no parameter. Connections without SACK do not change.

## Test scenarios and assertions

**Rfc6675DuplicateAckMovesSndUna.** Host A (TcpNewReno with SACK and `lossDetectionMode = "dupthresh"`; mss 1000, no timestamps, an initial window of ten segments) sends 30000 bytes at 0.2 s over a link with a round trip of 20 ms. The relay removes the second segment once, and the first two ACKs of 1000 of host B. The third, at 0.220528 s, moves SND.UNA and SACKs the third to the fifth segment, so IsLost (1000) holds. The ordered steps: the SYN of host A; that ACK; the first data segment at it must be the retransmission of the second segment (the assertion of the fault); the ACK of the last byte.

- Before the commit (debug build of the commit before, "tcp: fix: only the data beyond the window counts as Limited Transmit"): the test fails, "assertion failed for step 2"; at 0.220528 s the log shows `May send 2000 bytes`, and two new segments leave.
- After the commit: the test passes; the log shows `The ACK of new data is a duplicate ACK that shows a loss: the loss recovery starts before new data is sent`, and the retransmission leaves first.

**Rfc6675LimitedTransmitAckMovesSndUna.** Host A (TcpNewReno with SACK and `lossDetectionMode = "dupthresh"`; the same link and sizes) sends 30000 bytes at 0.2 s. The relay delays the second segment by 1 ms once, so host B answers the third at once with its first ACK, at 0.22035552 s, which acknowledges the first segment and SACKs the third; IsLost (SND.UNA) does not hold, and cwnd grows to 11000 bytes. By the count of RFC 5681 the room is 2000 bytes; by the pipe of RFC 6675 it is 3000. The ordered steps: the SYN of host A; that ACK; the third new segment, at 12000, within 10 µs (the assertion of the fault); no fourth new segment, at 13000, within 10 µs of it, because step (3.3) of RFC 6675 sends while "(cwnd - pipe) >= 1 SMSS" (a room off by one SMSS, or the Limited Transmit limit of RFC 5681, would send it); the ACK of the last byte.

- Before the commit: the test fails, "deadline missed for step 2"; the log shows `May send 2000 bytes`, and two new segments leave.
- After the commit: the test passes; three new segments leave at that ACK, and one of them, beyond the window, counts as Limited Transmit.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, DupThresh)
    participant B as host B
    A-xB: segment 2, removed by the relay
    B-xA: the first two ACKs of 1000, removed
    B->>A: ACK of 1000, SACK of segments 3 to 5
    Note over A: before: no duplicate ACK, two new segments
    Note over A: after: a duplicate ACK, IsLost (1000), the recovery starts
    A->>B: segment 2 again
```

## Execution and evidence

- After a debug build: the runner of the tests is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6675DuplicateAckMovesSndUna", mode = "debug")` runs the same).
- The parameter tests `TcpBytesInFlightRuleRfcSack` and `TcpBytesInFlightRuleLinuxSack` keep their verdicts.

## Coverage limits

- Step (1) at an ACK of new data needs a DupThresh of 1; it has no test of its own.
- The ACK that ends a recovery with new SACK information is the subject of the next change (BD-82).
