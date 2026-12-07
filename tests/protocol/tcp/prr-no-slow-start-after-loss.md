# The slow-start bound of PRR after a loss: tests for "tcp: fix: PRR adds no segment at an ACK that shows a new loss"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the first commit of the set of small changes of F8 (Step 5a), subject "tcp: fix: PRR adds no segment at an ACK that shows a new loss". The fault is BD-83 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc9937PrrNoSlowStartAfterLoss.test](rfc/Rfc9937PrrNoSlowStartAfterLoss.test), program `Rfc9937PrrNoSlowStartAfterLoss`

## Protocol requirement and current gap

RFC 9937 (Proportional Rate Reduction, December 2025, which obsoletes RFC 6937) section 6.2: "SafeACK = (SND.UNA advances and no further loss indicated)"; for an ACK at which inflight is at or below ssthresh, "SndCnt = MAX(prr_delivered - prr_out, DeliveredData); if (SafeACK) { SndCnt += SMSS }; SndCnt = MIN(ssthresh - inflight, SndCnt)". RFC 6937 added the segment for each such ACK (PRR-SSRB). Linux `tcp_cwnd_reduction(sk, newly_acked_sacked, newly_lost, flag)` adds one packet when `flag & FLAG_SND_UNA_ADVANCED && !newly_lost`, and `tcp_cong_control()` passes `rs->losses`, the packets that the ACK marked lost, lost retransmissions too (`tp->lost`, counted in `tcp_mark_skb_lost()`; Linux v7.0.14, `tcp_input.c`).

`Rfc6675Recovery::prrCwndReduction()` has the condition of Linux, but each caller passed 0 as the newly lost data, so an ACK that advanced SND.UNA and marked a loss added a segment too: one segment more than RFC 9937 and Linux send at that ACK.

## Code correction and protocol result

- `TcpConnectionState`: `markedLostBytes`, the bytes that the loss detection marked lost since the start of the connection (Linux `tp->lost`), and `prrMarkedLostMark`, its value at the start of each segment, as `prrDeliveredMark` is for `deliveredBytes`.
- `Rfc6675Recovery`: RACK (`rackDetectAndMarkLost()`: newly marked segments and lost retransmissions) and the DupThresh rule (`updateLost()`) count what they mark; `prrNewlyLost()` gives the bytes marked at the ACK in hand, and the three calls of `prrCwndReduction()` pass it. The mark of the reordering timer belongs to no ACK; the next segment starts a new count.
- The comments cite RFC 9937, which obsoletes RFC 6937. There is no parameter.

## Test scenarios and assertions

Host A (TcpCubic with SACK, RACK and PRR; mss 1000, no timestamps, an initial window of ten segments) sends 30000 bytes at 0.2 s over a link with a round trip of 20 ms. The relay removes the segments from 1000 to 5999 once, and once the segment at 13000, the last one that Limited Transmit sends before the recovery. RACK marks the five segments lost at the third SACK, and the recovery (ssthresh 7000, the beta of CUBIC) sends them again one by one, with pipe below ssthresh. The ACK of the retransmission of the segment at 1000, at 0.241056 s, advances SND.UNA to 2000 and makes RACK mark the segment at 13000 lost: it was sent before that retransmission. There pipe is 4000, prr_delivered 6000 and prr_out 5000: SndCnt is 1000 bytes, and 2000 with the segment added. TcpCubic gives the room (ssthresh - pipe = 3000) in which the added segment shows; with TcpNewReno (ssthresh 5500) the difference ssthresh - pipe bounds both.

The ordered steps: the SYN of host A (captures the sequence number); the ACK of 2000; the retransmission of the segment at 13000 within 10 µs; no other data segment within 10 µs (the assertion of the fault); the ACK of the last byte within 5 s.

- Before the commit (debug build of the commit before, "tcp: fix: the minimum RTT of RACK comes from the send times"): the test fails, "forbidden event occurred at t=0.241056": the log shows `PRR: pipe=4000 ssthresh=7000 prrDelivered=6000 prrOut=5000 sndcnt=2000 -> cwnd=6000`, and the new segment at 14000 leaves after the retransmission.
- After the commit: the test passes; the same ACK shows `sndcnt=1000 -> cwnd=5000` and sends the retransmission alone. The next ACK, at 0.24114224 s, advances SND.UNA and marks nothing, and it sends two segments.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpCubic, SACK, RACK, PRR)
    participant B as host B
    A-xB: segments 1000 to 5999, removed
    A-xB: segment 13000 (Limited Transmit), removed
    B->>A: SACKs, the recovery starts (ssthresh 7000)
    A->>B: the retransmissions, one by one
    B->>A: ACK of 2000 (SND.UNA advances)
    Note over A: RACK marks 13000 lost at this ACK
    Note over A: before: sndcnt 2000, two segments
    Note over A: after: sndcnt 1000, the retransmission of 13000 alone
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc9937PrrNoSlowStartAfterLoss", mode = "debug")` runs the same).
- The module test `tcp_sack_old_ack_1` moves: at the ACK 4001, at which RACK marks 4001:10001 lost, PRR sends 4001:5001 alone (before, 5001:6001 left too), as the ACK is no SafeACK. Its expectations now name that segment, the new data of the late ACK from `A015`, and no segment from 5001 to 9001 again.

## Coverage limits

- The test covers a mark of RACK at a cumulative ACK. A mark of the DupThresh rule counts the same way; it has no test of its own.
- The proportional part of PRR does not use the newly lost data, in RFC 9937 and in Linux alike.
