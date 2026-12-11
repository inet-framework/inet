# The windowed minimum RTT of RACK: tests for "tcp: fix: the minimum RTT of RACK is the minimum of a window of time"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the seventh change of F8 after the set of six (the second gate A of F8), subject "tcp: fix: the minimum RTT of RACK is the minimum of a window of time". The fault is BD-88 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc8985RackMinRttWindow.test](rfc/Rfc8985RackMinRttWindow.test), program `Rfc8985RackMinRttWindow`
- [TcpRackMinRttWindowWindow.test](parameter/recovery/TcpRackMinRttWindowWindow.test), [TcpRackMinRttWindowNone.test](parameter/recovery/TcpRackMinRttWindowNone.test), [TcpRackMinRttWindowInvalid.test](parameter/recovery/TcpRackMinRttWindowInvalid.test): the classes of the new parameter `rackMinRttWindow` in the [catalog](../../../doc/project/evidence/model/tcp/parameters.md)

## Protocol requirement and current gap

RFC 8985 section 6.2 step 1: "Use the RTT measurements obtained via [RFC6298] or [RFC7323] to update the estimated minimum RTT in RACK.min_RTT. The sender SHOULD track a windowed min-filtered estimate of recent RTT measurements that can adapt when migrating to significantly longer paths rather than tracking a simple global minimum of all RTT measurements." The RFC gives no length of the window. Linux `tcp_update_rtt_min()` (`tcp_input.c`, Linux v7.0.14) keeps the minimum with `minmax_running_min()` over `sysctl_tcp_min_rtt_wlen` seconds; the default of the sysctl, 300 s, and the filter of `lib/win_minmax.c` (the best, second best and third best sample, each from a later part of the window) are from memory, as those files are not in the sources at hand. Linux also skips a sample that is larger than the minimum when the ACK may be delayed (`FLAG_ACK_MAYBE_DELAYED`); the second gate A of F8 left that out for now.

After BD-81, INET kept the minimum of all samples of the connection (`TcpConnection::updateMinRtt()`). After the round trip of a path grew, the reordering window of RACK (a quarter of the minimum RTT) stayed at the size of the old path, and RACK took a reordering of the new path as a loss.

## Code correction and protocol result

- `Tcp.rackMinRttWindow` (new, `@unit(s)`, default 300 s): the window of the filter; -1s: no window, the minimum of all samples of the connection, as INET 4.7; a value that is not positive and not -1s stops the run with an error (`configureStateVariables()`). LegacyTcp sets -1s. LinuxTcp keeps the default, the value of Linux.
- `TcpConnection::updateMinRtt()`: with a window, the filter of Linux: a sample at or below the best one, or a window without any sample, restarts the filter; else the sample can become the second or third choice, and when the best choice leaves the window, the second takes its place; a quarter and a half of the window without a new choice take a choice from the later part. `minRtt` is the best choice. The three choices are in `TcpConnectionState` (`minRttFilterTime`, `minRttFilterValue`).

## Test scenarios and assertions

**Rfc8985RackMinRttWindow.** Host A (TcpNewReno with SACK and RACK, the defaults; mss 1000, no timestamps) writes 2000 bytes at 0.2 s and every 10 s from 10 s to 310 s, and 3000 bytes at 320 s, over a link with a round trip of 20 ms. Both hosts keep the other defaults of `Tcp`: host B delays its ACKs and acknowledges each second full-sized segment (SHLD-18, SHLD-19), and it acknowledges out-of-order and gap-filling segments at once (RFC 5681 section 3.2); the initial window of host A is 4 segments, the upper bound of RFC 5681 section 3.1, and the restart window min(IW, cwnd) of RFC 5681 section 4.1 lets the 3 segments of the last write leave at once. (Until the repairs of the black-box review the test turned the delayed ACK of host B off and used the initial window "rfc6928", two values that break a SHOULD of RFC 9293 and the bound of RFC 5681; the scenario does not need them.) From the write at 10 s the relay holds each frame for 90 ms (a round trip of 200 ms). It holds the first segment of the last write 30 ms longer than the two segments behind it. Host B sends no D-SACK (`dsackEnabled = false`), so that the D-SACKs of the spurious tail loss probes while the round trip grows can not raise RACK.reo_wnd_mult (RFC 8985 section 6.2 step 4) in a sender that has that adaptation: with five of them, the reordering window of the minimum of all samples would be 30 ms, as long as the reordering. The ordered steps: the SYN of host A; the second write; the first segment of the last write, from where a guard forbids its retransmission for 1 s (the assertion of the fault); the reordering, the ACK of 64000 with a SACK block; the ACK of the last byte, 25 ms to 35 ms after that SACK.

- Before the commit (debug build of the commit before, "tcp: fix: in the recovery of a timeout, a segment marked lost again goes first, and with RACK it starts a fast recovery"): the test fails, "forbidden event occurred at t=320.20540104": with the minimum RTT of 20 ms the reordering window is 5 ms, and the log shows `RACK: marked 1000 bytes lost by time (RACK.rtt=0.20035552)`.
- After the commit: the test passes; the samples of 20 ms left the window of 300 s, the reordering window is about 50 ms, and the held segment arrives first (its ACK at 320.23018208 s).

**The parameter tests.** The same scenario in 15 s (a write every second, the round trip grows at 1 s, the reordering at 15 s): with `rackMinRttWindow = 10s` the segment is not sent again; with -1s it is sent again; with 0s the run stops with the error.

## Execution and evidence

- After a debug build: the runner of the tests is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985RackMinRttWindow", mode = "debug")` runs the same).
- `python3 tests/protocol/tcp/parameter/check_catalog.py`: PASS.

## Coverage limits

- The tests cover a path whose round trip grows. A path whose round trip falls needs no window: a smaller sample is the minimum at once.
