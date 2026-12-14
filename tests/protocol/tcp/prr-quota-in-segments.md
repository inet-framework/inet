# The quota of PRR in whole segments: tests for "tcp: fix: PRR counts its proportional quota in whole segments"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the first of the four changes with which change F6 (Step 2b) lands, subject "tcp: fix: PRR counts its proportional quota in whole segments". The fault is BD-78 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6937PrrQuotaInSegments.test](rfc/Rfc6937PrrQuotaInSegments.test), program `Rfc6937PrrQuotaInSegments`

## Protocol requirement and current gap

RFC 9937 section 6.2 (RFC 9937 obsoletes RFC 6937) gives the proportional part of PRR, for an ACK at which pipe is above ssthresh: `out = DIV_ROUND_UP(prr_delivered * ssthresh, RecoverFS)` and `SndCnt = out - prr_out` (rfc9937.txt:515-517), and the window of the ACK is pipe + SndCnt. The RFC writes the formula in bytes, and its section 13 speaks of implementers "that change PRR from counting bytes to segments" (rfc9937.txt:863-866), as section 8 of RFC 6937 did. Linux counts in packets: `tcp_cwnd_reduction()` computes `div_u64(dividend, prior_cwnd)` with `dividend = ssthresh * prr_delivered + prior_cwnd - 1`, where all four quantities are packets, so a quota of a part of a packet sends one whole packet.

`Rfc6675Recovery::prrCwndReduction()` computed the quota in bytes. A quota that exceeds `prr_out` by a part of a segment gave a window of pipe plus less than one segment, and step (C) of RFC 6675 sends only when cwnd - pipe is at least one SMSS (C.5), so the ACK sent nothing. When it was the last ACK of a flight, nothing more came back, and the connection waited for its retransmission timeout. The gate B of F6 found it in `examples/inet/bulktransfer` `inet__inet` with F6: the server `conn-19` at the partial ACK at 9.6516894 s (pipe 7240, ssthresh 5792, prrDelivered 5792, prrOut 1448, priorCwnd 13354) got 1065 bytes and sent nothing, where Linux, with 5, 4, 4, 1 and 9 packets, sends one packet.

## Code correction and protocol result

`prrCwndReduction()` rounds the proportional quota `CEIL(prr_delivered * ssthresh / RecoverFS)` up to whole segments of `snd_effmss` (the size of the segments that step (C) sends; `snd_mss` before it is known) before it subtracts `prr_out`. The slow-start reduction bound, for an ACK at which pipe is at or below ssthresh, is unchanged: its terms are deliveries and sends, which are whole segments already. The count is not a parameter: RFC 9937 section 13 names the count in segments, and the documentation of `Tcp.ned` says so (Tcp.ned:350-353).

The rounding gives at most one segment more than the quota in bytes over the whole recovery, because the rounded quota is a total and `prr_out` counts what was sent. So a receiver that acknowledges parts of segments (the ACK splitting of RFC 9937 section 13) gets no more than that one segment.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK and PRR, the defaults; mss 1000, no timestamps, the initial window of four segments that RFC 5681 allows for this SMSS, rfc5681.txt:248-249, and the count of the bytes in flight of the RFCs) sends 40000 bytes at 0.2 s over a link with a round trip of 20 ms. Host B acknowledges each full-sized segment at once (`delayedAckFrameCount = 1`, which RFC 9293 SHLD-19 allows), so slow start sends the 5th to the 12th segment at the four ACKs of the first flight, and the 13th to the 26th at the seven ACKs of the 5th to the 11th. The relay removes the 12th segment, the last of the second flight, once. The 13th segment arrives out of order, and at its SACK RACK marks the 12th lost, as it was sent about 20 ms before the 13th, more than the reordering window of 5 ms: the recovery starts at the first SACK, before Limited Transmit sends anything, with 15000 bytes in flight and cwnd 15000 (priorCwnd 15000, ssthresh 7500; Linux: prior_cwnd 15 and ssthresh 7 packets). At the k-th SACK of the recovery, prr_delivered is k segments and pipe stays above ssthresh for k up to 3. In segments the quota is CEIL(k * 7500 / 15000) = 1, 1, 2 for k = 1, 2, 3: the retransmission of the 12th segment, nothing, one new segment. In bytes the quota at the third SACK is CEIL(3000 * 7500 / 15000) = 1500 bytes, of which 1000 are sent: sndcnt is 500 bytes, and step (C) sends nothing.

The first version of this test reached a quota of a part of a segment with an initial window of ten segments (`initialWindow = "rfc6928"`, against the MUST of RFC 5681 section 3.1) and the count of Linux (`bytesInFlightRule = "linux"`, against the MUST NOT of RFC 5681 section 2). Step S6 of [tcp-test-repairs.md](../../../plan/pending/tcp-test-repairs.md) replaced both with the scenario above, which every source allows.

The ordered steps: the SYN of host A (captures the sequence number); the first SACK of host B at the hole; in the same instant the threshold, which must be at most FlightSize / 2 and above FlightSize / 3, the range in which the quotas above hold (FlightSize from the wire); the fourth SACK at the hole, at which an assertion checks what host A sent after each of the first three: the retransmission of the 12th segment, nothing, and exactly one segment of SMSS bytes (the assertion of the fault); the ACK of the last byte within 5 s.

- Before the commit (debug build of the base `85d4967382`), the first version of the test failed at 0.22062424 s, at the step of the data segment: at 0.22061424 s the log showed `PRR: pipe=9000 ssthresh=6000 prrDelivered=2000 prrOut=1000 sndcnt=91 -> cwnd=9091`, and nothing was sent. In the scenario of today the quota in bytes gives `sndcnt=500` at the third SACK, and nothing is sent there.
- After the commit: the test passes; the log shows `PRR: pipe=13000 ssthresh=7500 prrDelivered=1000 prrOut=0 sndcnt=1000`, then `prrDelivered=2000 prrOut=1000 sndcnt=0`, then `pipe=12000 ... prrDelivered=3000 prrOut=1000 sndcnt=1000 -> cwnd=13000`, which sends one segment, and the transfer ends at 0.302 s.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK, PRR)
    participant B as host B
    A-xB: segment 12, removed by the relay
    B->>A: the first SACK, of segment 13
    Note over A: the recovery starts, priorCwnd 15000, ssthresh 7500
    A->>B: segment 12 again (prr_out 1000)
    B->>A: the second SACK, prr_delivered 2000
    Note over A: quota 1 segment, nothing sent
    B->>A: the third SACK, prr_delivered 3000
    Note over A: quota CEIL(3000 * 7500 / 15000) = 1500 bytes
    Note over A: before: sndcnt 500 bytes, nothing sent
    Note over A: after: 2 segments, sndcnt one segment
    A->>B: a data segment
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6937PrrQuotaInSegments", mode = "debug")` runs the same).
- The module test `tcp_prr_1` (`tests/module`) changes its expected output with this commit: PRR sends its first two new segments at 0.026 s and 0.028 s in place of 0.027 s and 0.029 s, because at the third delivered segment the quota is 1.5 segments, rounded up to 2. Linux, in packets, sends at the same ACK. `tcp_prr_1` now accepts both pairs of times, because RFC 9937 writes the quota in bytes and names the count in segments.

## Coverage limits

- The test covers the proportional part at an ACK in the middle of a recovery. The case of the stall, the last ACK of a flight, is the same computation; it has no test of its own.
- The rounding takes `snd_effmss`; a recovery that sends segments shorter than that (an application that writes little) can send up to one segment more than the quota in bytes.
- PRR gets `newlyLost = 0` from each caller, where Linux passes the newly lost packets (`rs->losses`) to the slow-start reduction bound. This difference is older than the change and stays (BD-83).
