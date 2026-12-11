# The probe after a recovery: tests for "tcp: fix: the ACK that ends a loss recovery arms the tail loss probe"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the first change of F8 (Step 5a), subject "tcp: fix: the ACK that ends a loss recovery arms the tail loss probe". The fault is BD-85 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc8985TailLossProbeAfterRecovery.test](rfc/Rfc8985TailLossProbeAfterRecovery.test), program `Rfc8985TailLossProbeAfterRecovery`

## Protocol requirement and current gap

RFC 8985 section 7.2: "The sender SHOULD start or restart a loss probe PTO timer after transmitting new data (that was not itself a loss probe) or upon receiving an ACK that cumulatively acknowledges new data unless it is already in fast recovery, RTO recovery, or segments have been SACKed (i.e., RACK.segs_sacked is not zero)." Linux `tcp_ack()` calls `tcp_fastretrans_alert()`, which leaves the state Recovery at the ACK of `high_seq` (`tcp_try_undo_recovery()` sets Open), and then `tcp_set_xmit_timer()`, whose `tcp_schedule_loss_probe()` arms the probe in the states Open and CWR (Linux v7.0.14, `tcp_input.c`, `tcp_output.c`). Linux does not check the SACKed segments there; RFC 8985 does.

INET arms the probe in `TcpAlgorithmBase::receivedAckForUnackedData()`, which the flavours call before the recovery processes the ACK. At the ACK that ends a recovery, `schedulePto()` saw the recovery still running and armed nothing; then step (A) of RFC 6675 ended the recovery, and step (C) sent with `sendSegment()`, which does not call `dataSent()`, so nothing armed the probe afterwards. When the segments in flight after the recovery were all lost, no ACK came back, and the connection waited for its retransmission timeout. The preview of F6 found it in `examples/inet/nclients` `filetransfer`; on master `f3fad51f97` it is the first cause of the timeout of `cli[2]` at 2.423 s (the ACK that ends the recovery at 1.4231 s, two segments in flight, both lost).

## Code correction and protocol result

`TcpClassicAlgorithmBase::receivedAckForUnackedData()` (TcpReno, TcpNewReno, DcTcp) and `TcpCubic::receivedAckForUnackedData()` call `schedulePto()` at the end of an ACK that ended the fast recovery, after the sending and after the retransmission timer is armed. `schedulePto()` keeps every condition of RFC 8985 section 7.2: TLP and SACK on, no recovery of a timeout, no SACKed segment, no probe in flight, data outstanding; and its time is the PTO of section 7.2, bounded by the retransmission timeout. An ACK that does not end the recovery, and an ACK outside a recovery, change nothing. There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK, TLP and PRR, the defaults; mss 1000, no timestamps, an initial window of ten segments) sends 30000 bytes at 0.2 s over a link with a round trip of 20 ms. The relay removes the second segment once. Limited Transmit sends the segments from 10000 to 13999, and the recovery starts at the third SACK with the RecoveryPoint at 14000. PRR sends the segments from 14000 to 17999 as new data in the recovery, and the ACK of the RecoveryPoint sends the segment at 18000 by step (C); the relay removes these five segments once each. So the ACK of the RecoveryPoint ends the recovery with five segments in flight, all lost, and no segment SACKed.

The ordered steps: the SYN of host A (captures the sequence number); the ACK of the RecoveryPoint (`tcp.ackNo == {isn} + 1 + 14000`); from there a guard forbids a retransmission timeout for 3 s; the segment at 19000, the probe with new data, 40 ms to 50 ms after the ACK of the RecoveryPoint (the assertion of the fault): the PTO of 2*SRTT, about 40.8 ms, or later by the 2 ms and the jiffies of Linux, so a segment at 19000 sent at the ACK itself fails; the ACK of the last byte within 2 s.

- Before the commit (debug build of master `f3fad51f97`): the test fails at the step of the probe, "deadline missed for step 3" at 0.44088256 s. The log at the ACK of the RecoveryPoint (0.24088256 s) shows `PRR: leaving fast recovery`, the segment at 18000 sent, and no `TLP: probe timeout armed`; the retransmission timeout would come at 1.24 s.
- After the commit: the test passes. At 0.24088256 s the log shows `TLP: probe timeout armed for 0.04275392s`; the probe sends the segment at 19000 at 0.28363648 s; its SACK makes RACK mark 5000 bytes lost at 0.30381952 s, and the new recovery sends them again; no timeout comes.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK, TLP, PRR)
    participant B as host B
    A-xB: segment 2, removed by the relay
    B->>A: SACKs, the recovery starts (RecoveryPoint 14000)
    A-xB: segments 14000 to 18999, new data, removed once
    B->>A: the ACK of the RecoveryPoint ends the recovery
    Note over A: before: no probe timeout, the RTO at 1.24 s
    Note over A: after: probe timeout armed, 42.8 ms
    A->>B: the probe, new data at 19000
    B->>A: SACK of 19000
    Note over A: RACK marks 14000 to 18999 lost, a new recovery
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985TailLossProbeAfterRecovery", mode = "debug")` runs the same).

## Coverage limits

- The test covers TcpNewReno. TcpCubic gets the same call in its own `receivedAckForUnackedData()`; it has no test of its own.
- The ACK that ends the recovery can also show a new loss, at which Linux starts a new recovery (BD-82, open); this change arms the probe only when no recovery runs after the ACK.
