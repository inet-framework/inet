# A new recovery at the ACK that ends a recovery: tests for "tcp: fix: the ACK that ends a loss recovery starts a new one for a loss of the next window"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the fifth change of F8 after the set of six (the second gate A of F8), subject "tcp: fix: the ACK that ends a loss recovery starts a new one for a loss of the next window". The fault is BD-82 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc5681NewRecoveryAtRecoveryEnd.test](rfc/Rfc5681NewRecoveryAtRecoveryEnd.test), program `Rfc5681NewRecoveryAtRecoveryEnd`

## Protocol requirement and current gap

RFC 5681 section 4.3: "Loss in two successive windows of data, or the loss of a retransmission, should be taken as two indications of congestion and, therefore, cwnd (and ssthresh) MUST be lowered twice in this case." RFC 9937 section 6.4: "A PRR episode ends upon either completing fast recovery or before initiating a new PRR episode due to a new congestion control response episode." RFC 8985 section 9.3: "A segment marked as lost by RACK-TLP MUST NOT be retransmitted until congestion control deems this appropriate." With DupThresh, RFC 6675 section 2 makes the ACK that ends a recovery a duplicate ACK when it carries new SACK information, and after step (A) the TCP is no longer in loss recovery, so section 5 increases DupAcks and takes steps (1) and (2). Linux `tcp_fastretrans_alert()` (`tcp_input.c`, Linux v7.0.14) leaves the recovery in its step D (`tcp_try_undo_recovery()`, `tcp_end_cwnd_reduction()`), and its step E enters a new one at the same ACK when data marked lost stays (`tcp_identify_packet_loss()`, `tcp_time_to_recover()`: `lost_out != 0`, `tcp_enter_recovery()` with `tcp_init_cwnd_reduction()`); `tcp_xmit_retransmit_queue()` sends no segment that was sent again already. The test uses RACK, where RFC 6675 does not apply ("the algorithm [RFC6675] MUST NOT be used with RACK-TLP", RFC 8985 section 9.2); RFC 8985 and RFC 5681 ask for the second reduction but name no instant for it, so the test checks the instant of Linux, the ACK that ends the recovery.

INET ended the recovery at that ACK (`Rfc6675Recovery::stepA()`) and started no new one: `startRecoveryOnLoss()` runs only before the recovery processes the ACK. A segment of the next window that stayed marked lost got no reduction of the window, and when it was not sent again it waited for a timeout, as the probe of BD-85 is not armed while segments are SACKed.

## Code correction and protocol result

`Rfc6675Recovery::startRecoveryAfterRecoveryEnded()` (new) runs after step (A) when the ACK ended the recovery. With RACK it starts a new recovery when data marked lost stays (`getLost() > 0`, as Linux `lost_out`); with DupThresh it counts the ACK as a duplicate ACK when it carries new SACK information (DupAcks is 1 after it) and starts a new recovery when DupThresh is 1 or IsLost (SND.UNA) holds. RFC 6675 section 5.1 still blocks a recovery before the RecoveryPoint of a timeout. The new recovery is step (4) (`step4()`): a new RecoveryPoint, the threshold of the flavour, a new PRR episode, which counts the data that this ACK delivered, as Linux `tcp_cwnd_reduction()` does after `tcp_enter_recovery()`. Step (4.3) is left out there: step (C) (`NextSeg()`) sends the segments that are marked lost and not sent again, so a segment at SND.UNA that was sent again already is not forced out once more. With the new recovery, no probe of RFC 8985 is armed at this ACK (section 7.2: not "in fast recovery"). There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK and PRR, the defaults; mss 1000, no timestamps, an initial window of ten segments) sends 40000 bytes at 0.2 s over a link with a round trip of 20 ms; host B acknowledges each full-sized segment at once (`delayedAckFrameCount = 1`). The relay holds the third segment for 0.2 ms (RACK sees reordering), removes the second segment once and holds its retransmission for 25 ms, and removes the segment at 20000, the first new segment of the recovery, once. The reordering timer starts the recovery at 0.2260852 s (threshold 5500 bytes, the RecoveryPoint at 20000); RACK sends the segment at 20000 again at 0.2656812 s. The ACK of the held retransmission, at 0.27126824 s, acknowledges up to 20000 and ends the recovery, while the segment at 20000 is marked lost and in flight again.

The ordered steps: the SYN of host A (captures the sequence number); the threshold of the first recovery (recorded); the ACK of 20000; from there a guard forbids a send of the segment at 20000 for 1 ms; at that ACK a lower threshold (the assertion of the fault); the ACK of the last byte.

- Before the commit (debug build of the commit before, "tcp: fix: with DupThresh, an ACK that moves SND.UNA with new SACK information is a duplicate ACK"): the test fails, "deadline missed for step 4": the log shows `PRR: leaving fast recovery, cwnd=ssthresh=5500` and no new threshold.
- After the commit: the test passes; the log shows `The ACK that ends the recovery shows a loss in the next window: a new recovery starts` and `PRR fast recovery: entering, priorCwnd=5500 ssthresh=2000`, and the segment at 20000 is not sent again at that ACK.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK)
    participant B as host B
    Note over A: 0.226 s: recovery, ssthresh 5500, RecoveryPoint 20000
    A-xB: segment at 20000 (first new segment of the recovery), removed
    A->>B: segment at 20000 again (0.2657 s, marked by RACK)
    B->>A: ACK of 20000, SACK of the segments after it (0.2713 s)
    Note over A: before: the recovery ends, cwnd = ssthresh = 5500
    Note over A: after: a new recovery, ssthresh 2000, no resend of 20000
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc5681NewRecoveryAtRecoveryEnd", mode = "debug")` runs the same).

## Coverage limits

- The test covers RACK. The DupThresh branch (a duplicate ACK with IsLost (SND.UNA) at the ending ACK) has no test of its own.
- With DupThresh, step (3) of RFC 6675 does not run at the ending ACK when no recovery starts; step (C) of the ended recovery sends there, as before.
