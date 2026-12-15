# The MSS of the first burst after a PMTUD restore: tests for "tcp: fix: the first burst after the timeout of PMTUD has the restored MSS"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the eighth change of F8 after the set of six (the second gate A of F8), subject "tcp: fix: the first burst after the timeout of PMTUD has the restored MSS". The fault is BD-89 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc1191MssRestoreFirstBurst.test](rfc/Rfc1191MssRestoreFirstBurst.test), program `Rfc1191MssRestoreFirstBurst`

## Protocol requirement and current gap

RFC 1191 section 6.3 lets a host detect an increase of the path MTU by a periodic restore of its estimate; `Tcp.pmtudTimeout` (600 s, the 10 minutes of the RFC) is the period. No RFC is broken by a burst at the old size: a segment smaller than the effective send MSS is allowed. Linux `tcp_current_mss()` (`tcp_output.c`, Linux v7.0.14) takes the path MTU of the route before each push is sized, so the first burst after a change has the new MSS.

`TcpConnection::sendSegment()` restored the MSS of the handshake at the first segment after the timeout, but `sendData()` had sized the segments of the burst before it, so the whole burst kept the reduced MSS, and only the next burst had the restored MSS. `tcp_pmtud_restore_1` showed it at 3.001 s (two segments of 360 bytes after the restore to 500).

## Code correction and protocol result

The check of the timeout moves into `TcpConnection::restoreMssAfterPmtudTimeout()` (new). `sendData()` calls it before it sizes the burst, and `sendSegment()` still calls it for the sends that `sendData()` does not make (a retransmission, a probe). There is no parameter.

## Test scenarios and assertions

Host A sends to host B through a router whose link to host B has an MTU of 1000 bytes (`TapRouterNetwork`): 10000 bytes at 0.2 s, which reduce the MSS to 960, and 20000 bytes at 1 s and at 3 s, with `pmtudTimeout = 2s`. The ordered steps: the first data frame at the reduced MSS; from 2.95 s, the first data frame of host A, which must have more than 1000 bytes of IP (the assertion of the fault).

- Before the commit (debug build of the commit before, "tcp: fix: the minimum RTT of RACK is the minimum of a window of time"): the test fails, "assertion failed for step 2": the first frame of the write at 3 s has the reduced size.
- After the commit: the test passes; at 3 s the log shows `PMTUD: probe timeout elapsed, restoring snd_mss from 960 to original 1460`, and the first frame at 3.00012208 s has the MSS of the handshake.
- The module test `tcp_pmtud_restore_1` moves: the burst of 3.001 s is one segment of 500 bytes, 1361:1861 (before, two segments of 360 bytes); Nagle holds the rest, so two duplicate ACKs come, not three, and 861:1001 goes again with the timeout at 4.207 s and not by a fast retransmit at 3.005 s. Since step S7 of the TCP test repairs, the test has `pmtudTimeout = 5s`, longer than the initial RTO of 3 s, and writes at t=1, t=5 and t=7, because RFC 1191 leaves the time of the retransmission of the dropped data free: it checks that a segment of the server after the one that the error answers and before t=6 carries exactly 360 bytes, that none in that time carries more, and that the first segment of the server from t=7 on carries 500 bytes.
- The module test `tcp_pmtud_restore_2` moves: the first segment of the send at 4.001 s carries 1460 bytes (before, 760 bytes, and 1460 from the second segment).
- The parameter tests `TcpPmtudTimeoutOther` and `TcpPmtudTimeoutRfc1191` keep their verdicts; their descriptions name the new place of the check.

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc1191MssRestoreFirstBurst", mode = "debug")` runs the same).

## Coverage limits

- An increase of the MSS by `mtuProbing` (RFC 4821) takes its own path and does not change.
