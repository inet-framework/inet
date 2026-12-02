# The initial cwnd and ssthresh are recorded: tests for "tcp: fix: a connection records its initial cwnd and ssthresh"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/pending/baseline-catch-up-defect-repairs.md), change R16, commit C22, subject "tcp: fix: a connection records its initial cwnd and ssthresh". The fault is BD-3 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Change R28 (BD-69) records the default initial `ssthresh`, 4294967295, as `inf`; see [infinite-ssthresh-recorded-as-inf.md](infinite-ssthresh-recorded-as-inf.md).
Included tests:

- [Rfc5681InitialWindowRecorded.test](rfc/Rfc5681InitialWindowRecorded.test), program `Rfc5681InitialWindowRecorded` (the default algorithm, `TcpNewReno`)
- [Rfc5681InitialWindowRecordedTahoe.test](rfc/Rfc5681InitialWindowRecordedTahoe.test), program `Rfc5681InitialWindowRecordedTahoe`
- [Rfc5681InitialWindowRecordedWestwood.test](rfc/Rfc5681InitialWindowRecordedWestwood.test), program `Rfc5681InitialWindowRecordedWestwood`
- [Rfc5681InitialWindowRecordedVegas.test](rfc/Rfc5681InitialWindowRecordedVegas.test), program `Rfc5681InitialWindowRecordedVegas`
- [Rfc5681InitialWindowRecordedCubic.test](rfc/Rfc5681InitialWindowRecordedCubic.test), program `Rfc5681InitialWindowRecordedCubic`

## Protocol requirement and current gap

RFC 5681 section 3.1 gives the congestion control of a connection two initial values: "IW, the initial value of cwnd" (RFC5681-IW-1 of [catalog.md](../../../doc/project/evidence/standard/rfc5681/catalog.md)), and an initial ssthresh that "SHOULD be set arbitrarily high" (RFC5681-SSTH-1). Neither value is a message: the sender keeps them. The model shows them to a test and to a result file through the signals `cwnd` and `ssthresh` of the connection, whose vectors (`@statistic[cwnd]`, `@statistic[ssthresh]`) are the record of the two variables. A record of a variable begins with the value that the variable starts with.

The signals published a value only where an algorithm changed the variable. `TcpAlgorithmBase::established()` set cwnd to the initial window and published nothing, and each algorithm set ssthresh to `initialSsthresh` when the connection was made and published nothing, so:

- the vector of `cwnd` began with the first growth, one round trip after the establishment, at 3000 bytes for an initial window of 2000 bytes (4000 bytes for `TcpCubic`);
- the vector of `ssthresh` began with the first change of the threshold, which a loss causes, and a connection with no loss had a vector with no sample;
- a connection that sent no data (a passive connection that only receives, a BGP session at rest) had no sample in either vector.

The existing tests could not see it: [Rfc5681InitialWindow.test](rfc/Rfc5681InitialWindow.test) and [Rfc5681WindowAfterLostSyn.test](rfc/Rfc5681WindowAfterLostSyn.test) measure the initial window on the wire because the signal did not carry it, and [Rfc5681SlowStartGrowth.test](rfc/Rfc5681SlowStartGrowth.test) noted that the threshold could not be read before a loss. Linux does not matter here: this is the record, not the behavior.

## Code correction and protocol result

`TcpAlgorithmBase::established()` publishes `cwnd` when it has set the window, before the active side sends its first data: the initial window, or one segment when a SYN or a SYN-ACK was retransmitted. The flavours that own an `ssthresh` publish it in their `established()`: `TcpClassicAlgorithmBase` (`TcpNewReno`, `TcpReno`, `DcTcp`, `TcpCubic`, so `LinuxTcp`), `TcpTahoe`, `TcpWestwood`, and `TcpVegas`, which gets an `established()` for it. `TcpNoCongestionControl` has a window that never limits and no threshold, and `DumbTcp` has neither, so they publish nothing, as before. No state variable, no message and no timer changes, so no event of a simulation moves: the connection behaves as before and its results have one more sample at the start of each of the two vectors.

## Test scenarios and assertions

The five tests have one program. Host A opens a connection at 0.1 s (the plain "bulk" scenario of the parameter tests: 10000 bytes at 0.2 s, host B only receives). The segment size is 1000 bytes, there are no TCP options, the initial window is 2 segments, 2000 bytes (`initialCwnd = 2`), the initial threshold is 8000 bytes (`initialSsthresh = 8000`, so that the default 4294967295 does not match by chance), and the link has a delay of 10 ms.

Steps, for host A and then for host B: the segment that establishes the connection arrives (the SYN-ACK at host A, 0.14002496 s; the ACK of the SYN-ACK at host B, 0.16003648 s), and its time is captured; the first value of `cwnd` of the host is 2000 and has that time; the first value of `ssthresh` of the host is 8000 and has that time. The first value is the one that counts: an assertion on the first filtered event fails at once when it is another value, and a window of 0.5 s ends a step whose signal never comes.

- **Rfc5681InitialWindowRecorded** (`TcpNewReno`, the default, which `TcpReno` and `DcTcp` share with it). Before the commit, the first `cwnd` of host A is 3000 at 0.24026832 s, the ACK of the first data, and the test fails at its first assertion. With only the `cwnd` publication of the commit, the `cwnd` steps pass and the test fails at the `ssthresh` step of host A, which has no sample. After the commit it passes.
- **Rfc5681InitialWindowRecordedTahoe**, **...Westwood**, **...Vegas** (`tcpAlgorithmClass` of the name). Each owns its `established()` (Tahoe and Westwood) or its `ssthresh` (Vegas), so each has a test of its own. Before the commit the first `cwnd` is 3000 and the tests fail as the first one; after the commit they pass.
- **Rfc5681InitialWindowRecordedCubic** (`TcpCubic`, which `LinuxTcp` runs). Before the commit the first `cwnd` is 4000 (slow start grows by the segments that the ACK covers); after the commit it passes. The initial window of Linux (`initialWindow = "rfc6928"`) is not the one of the test: the ini of the test gives `initialCwnd = 2`.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (active)
    participant B as host B (passive)
    A->>B: SYN
    B->>A: SYN-ACK
    Note over A: after: cwnd = 2000, ssthresh = 8000 at 0.14 s (the establishment)
    A->>B: ACK
    Note over B: after: cwnd = 2000, ssthresh = 8000 at 0.16 s (the establishment)
    A->>B: first data, 0.2 s
    B->>A: ACK of the first data
    Note over A: before: the first cwnd, 3000, at 0.24 s; ssthresh has no sample
```

## Execution and evidence

- In the editor, after a debug build: `run_protocol_tests!(project; file = "Rfc5681InitialWindowRecorded", mode = "debug")`, the protocol tests of `tcp/rfc/` and `tcp/parameter/`, and the module tests of TCP; the results are in the plan.
- A run of `examples/inet/tcpclientserver` `inet__inet` with each algorithm (2 s, debug) shows the first samples of the vectors before and after: with the commit, each of `TcpNewReno`, `TcpReno`, `TcpTahoe`, `TcpWestwood`, `TcpVegas`, `TcpCubic`, `DcTcp` and `LinuxTcp` has a first sample of `cwnd` and of `ssthresh` at 0.2001 s, the time of the establishment (4380 bytes and 4294967295, which change R28 records as `inf`; 14480 bytes for `LinuxTcp`), and all other vectors and all scalars of the run are equal.

## Coverage limits

- The tests read the establishment of a connection that opens at the first attempt. After a lost SYN the window is one segment (see [Rfc5681WindowAfterLostSyn.test](rfc/Rfc5681WindowAfterLostSyn.test)); the commit publishes that value too, and no test reads it from the signal.
- No test covers a TCP Fast Open server, which sets its initial window when the SYN arrives (`established(false)` at the SYN), and `DcTcp`, `TcpReno` and `LinuxTcp` by a test of their own: they have no `established()` of their own.
- `TcpLwip` has its own congestion control and does not change; QUIC has its own signals.
