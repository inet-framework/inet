# The quota of PRR in whole segments: tests for "tcp: fix: PRR counts its proportional quota in whole segments"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the first of the four changes with which change F6 (Step 2b) lands, subject "tcp: fix: PRR counts its proportional quota in whole segments". The fault is BD-78 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6937PrrQuotaInSegments.test](rfc/Rfc6937PrrQuotaInSegments.test), program `Rfc6937PrrQuotaInSegments`

## Protocol requirement and current gap

RFC 6937 section 3 gives the proportional part of PRR, for an ACK at which pipe is above ssthresh: `sndcnt = CEIL(prr_delivered * ssthresh / RecoverFS) - prr_out`, and the window of the ACK is pipe + sndcnt. The RFC writes the formula in bytes, and its section 8 names the implementations "that change PRR from counting bytes to segments". RFC 9937 section 6.2 keeps the formula (`DIV_ROUND_UP(prr_delivered * ssthresh, RecoverFS)`). Linux counts in packets: `tcp_cwnd_reduction()` computes `div_u64(dividend, prior_cwnd)` with `dividend = ssthresh * prr_delivered + prior_cwnd - 1`, where all four quantities are packets, so a quota of a part of a packet sends one whole packet.

`Rfc6675Recovery::prrCwndReduction()` computed the quota in bytes. A quota that exceeds `prr_out` by a part of a segment gave a window of pipe plus less than one segment, and step (C) of RFC 6675 sends only when cwnd - pipe is at least one SMSS (C.5), so the ACK sent nothing. When it was the last ACK of a flight, nothing more came back, and the connection waited for its retransmission timeout. The gate B of F6 found it in `examples/inet/bulktransfer` `inet__inet` with F6: the server `conn-19` at the partial ACK at 9.6516894 s (pipe 7240, ssthresh 5792, prrDelivered 5792, prrOut 1448, priorCwnd 13354) got 1065 bytes and sent nothing, where Linux, with 5, 4, 4, 1 and 9 packets, sends one packet.

## Code correction and protocol result

`prrCwndReduction()` rounds the proportional quota `CEIL(prr_delivered * ssthresh / RecoverFS)` up to whole segments of `snd_effmss` (the size of the segments that step (C) sends; `snd_mss` before it is known) before it subtracts `prr_out`. The slow-start reduction bound, for an ACK at which pipe is at or below ssthresh, is unchanged: its terms are deliveries and sends, which are whole segments already. The count is not a parameter: RFC 6937 section 8 allows the count in segments, and the documentation of `Tcp.ned` says so.

The rounding gives at most one segment more than the quota in bytes over the whole recovery, because the rounded quota is a total and `prr_out` counts what was sent. So a receiver that acknowledges parts of segments (the ACK splitting of RFC 6937 section 8) gets no more than that one segment.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK and PRR, the defaults; mss 1000, no timestamps, an initial window of ten segments) sends 30000 bytes at 0.2 s over a link with a round trip of 20 ms; the relay removes the second segment of the first flight once. At the third SACK, RACK marks the second segment lost and the recovery starts (priorCwnd 11000, ssthresh 6000) at that duplicate ACK; the entry retransmits the second segment. At the next SACK, pipe is 9000, above ssthresh, and prr_delivered is 2000: the quota is CEIL(2000 * 6000 / 11000) = 1091 bytes, of which 1000 are sent, so sndcnt is 91 bytes; in segments it is CEIL(2 * 6 / 11) = 2 segments, of which one is sent, so sndcnt is one segment.

The ordered steps: the SYN of host A (captures the sequence number); the third SACK of the second segment; the retransmission of the second segment within 10 µs; the next SACK; a data segment within 10 µs of it (the assertion of the fault); the ACK of the last byte within 5 s.

- Before the commit (debug build of the base `85d4967382`): the test fails at 0.22062424 s, at the step of the data segment: at 0.22061424 s the log shows `PRR: pipe=9000 ssthresh=6000 prrDelivered=2000 prrOut=1000 sndcnt=91 -> cwnd=9091`, and nothing is sent.
- After the commit: the test passes; the same ACK shows `sndcnt=1000 -> cwnd=10000` and sends a segment, and the transfer ends at 0.301 s.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK, PRR)
    participant B as host B
    A-xB: segment 2, removed by the relay
    B->>A: three SACKs
    Note over A: the recovery starts, priorCwnd 11000, ssthresh 6000
    A->>B: segment 2 again (prr_out 1000)
    B->>A: the next SACK, prr_delivered 2000
    Note over A: quota CEIL(2000 * 6000 / 11000) = 1091 bytes
    Note over A: before: sndcnt 91 bytes, nothing sent
    Note over A: after: 2 segments, sndcnt one segment
    A->>B: a data segment
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6937PrrQuotaInSegments", mode = "debug")` runs the same).
- The module test `tcp_prr_1` (`tests/module`) changes its expected output with this commit: PRR sends its first two new segments at 0.026 s and 0.028 s in place of 0.027 s and 0.029 s, because at the third delivered segment the quota is 1.5 segments, rounded up to 2. Linux, in packets, sends at the same ACK.

## Coverage limits

- The test covers the proportional part at an ACK in the middle of a recovery. The case of the stall, the last ACK of a flight, is the same computation; it has no test of its own.
- The rounding takes `snd_effmss`; a recovery that sends segments shorter than that (an application that writes little) can send up to one segment more than the quota in bytes.
- PRR gets `newlyLost = 0` from each caller, where Linux passes the newly lost packets (`rs->losses`) to the slow-start reduction bound. This difference is older than the change and stays (BD-83).
