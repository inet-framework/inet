# The bound of the reordering window of RACK: tests for "tcp: fix: the reordering window of RACK is bounded by SRTT"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the second of the four changes with which change F6 (Step 2b) lands, subject "tcp: fix: the reordering window of RACK is bounded by SRTT". The fault is BD-80 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md), found by the preview of F6 with BD-75 and BD-78.
Included test:

- [Rfc8985RackReorderingWindowSrtt.test](rfc/Rfc8985RackReorderingWindowSrtt.test), program `Rfc8985RackReorderingWindowSrtt`

## Protocol requirement and current gap

RFC 8985 section 6.2, step 4, gives the reordering window of RACK: when reordering was seen, or outside a recovery while fewer than DupThresh segments are SACKed, `RACK_update_reo_wnd()` returns `min(RACK.reo_wnd_mult * RACK.min_RTT / 4, SRTT)`. Linux `tcp_rack_reo_wnd()` returns `min((tcp_min_rtt(tp) >> 2) * tp->rack.reo_wnd_steps, tp->srtt_us >> 3)`, and `srtt_us` holds eight times the smoothed RTT (`include/linux/tcp.h`: "smoothed round trip time << 3 in usecs"), so its bound is SRTT too.

`Rfc6675Recovery::rackDetectAndMarkLost()` took the Linux expression as if `srtt_us` were SRTT, and bounded the window by SRTT / 8. The bound acts when SRTT is below twice the minimum RTT, which is the common case of a path without a standing queue, and there the window was smaller than it should be, down to half of it when SRTT equals the minimum RTT. A segment that arrived a little late, within the window of the RFC, was marked lost by the reordering timer and retransmitted, and the recovery reduced the window for nothing. The preview of F6 with BD-75 and BD-78 found it on 2026-12-04: the first version of the repair of BD-75, without its step 3 and with the window of SRTT / 8, failed two more packetdrill scripts of the inet-gpl wrappers (`fast_recovery`, `prr-ss-ack-below-snd_una-cubic`). This change lands before BD-75.

## Code correction and protocol result

The bound of the reordering window is SRTT: `reoWnd = min(minRtt / 4, srtt)`. The comment cites the RFC and the scale of `srtt_us` in Linux. The window of 0 (no reordering seen, and a recovery or DupThresh SACKed segments) is unchanged, and so is the multiplier, which INET does not adapt (`reo_wnd_mult` is 1).

## Test scenarios and assertions

Host A (TcpNewReno with SACK and RACK, the defaults; mss 1000, no timestamps) sends 2000 bytes at 0.2 s, which give the RTT of the path, 20 ms, and 3000 bytes at 0.5 s. The relay holds the second segment of the second write for 3.5 ms, so the third segment arrives first. Host B answers it at once with an ACK that acknowledges the first segment of the write and SACKs the third. One segment is SACKed, less than DupThresh, and no recovery runs, so RACK waits its reordering window: min(20 ms / 4, 20 ms) = 5 ms. The ACK of the late segment comes 3.4 ms after the SACK, within the window.

The ordered steps: the SYN of host A (captures the sequence number); the first transmission of the late segment; the ACK with the SACK block (assertion: it carries an option); meanwhile, for 10 ms, the late segment must not be sent a second time; the ACK of the last byte within 2 s.

- Before the commit (debug build of the commit of BD-78): the test fails at 0.5228904225 s: the window is min(5 ms, 20 ms / 8) = 2.5 ms, the reordering timer marks the late segment lost 2.5 ms after the SACK of 0.52035552 s ("RACK: marked 1000 bytes lost by time"), the recovery starts ("PRR fast recovery: entering, priorCwnd=5000 ssthresh=2000"), and the late segment is sent again.
- After the commit: the test passes; the ACK of the late segment arrives at 0.52376832 s, and the reordering timer at 0.5254226 s finds nothing to mark.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK)
    participant R as relay
    participant B as host B
    A->>B: segment 1 of the write
    A->>R: segment 2, held for 3.5 ms
    A->>B: segment 3
    B->>A: ACK of segment 1, SACK of segment 3
    Note over A: the reordering window: min(min_RTT / 4, SRTT) = 5 ms
    Note over A: before: min(min_RTT / 4, SRTT / 8) = 2.5 ms, segment 2 marked lost and sent again
    R->>B: segment 2, 3.5 ms late
    B->>A: ACK of all data, within the window
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985RackReorderingWindowSrtt", mode = "debug")` runs the same).
- The module test `tcp_reordering_2` (`tests/module`) changes its expected output with this commit: the run ends at 1.009 s in place of 1.008 s. Its SRTT and minimum RTT are 4 ms, so the reordering timer waits 1 ms in place of 0.5 ms before it marks the two lost segments, and their retransmissions and the rest of the run come 0.5 ms later.

## Coverage limits

- The test covers the window outside a recovery with fewer than DupThresh SACKed segments. The window after reordering was seen is the same expression; it has no test of its own.
- INET does not adapt the multiplier of the window to D-SACK (`RACK.reo_wnd_mult` of RFC 8985 section 6.2 step 4, `reo_wnd_steps` of Linux). This difference is older than the change and stays.
