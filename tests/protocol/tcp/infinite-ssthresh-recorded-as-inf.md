# Each change of ssthresh is recorded, and an infinite threshold as inf: tests for "tcp: fix: each change of ssthresh is recorded, and an infinite threshold as inf"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R28, subject "tcp: fix: each change of ssthresh is recorded, and an infinite threshold as inf". The faults are BD-69 and BD-70 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md): BD-69 is the record of the infinite threshold as an integer, BD-70 is the two changes of the threshold that had no sample. It follows change R16 ([initial-window-recorded.md](initial-window-recorded.md)).

Included tests:

- [Rfc5681InfiniteSsthreshRecordedAsInf.test](rfc/Rfc5681InfiniteSsthreshRecordedAsInf.test), program `Rfc5681InfiniteSsthreshRecordedAsInf` (the default algorithm, `TcpNewReno`; a transfer with no loss)
- [Rfc5681InfiniteSsthreshRecordedAsInfTahoe.test](rfc/Rfc5681InfiniteSsthreshRecordedAsInfTahoe.test), program `Rfc5681InfiniteSsthreshRecordedAsInfTahoe`
- [Rfc5681InfiniteSsthreshRecordedAsInfWestwood.test](rfc/Rfc5681InfiniteSsthreshRecordedAsInfWestwood.test), program `Rfc5681InfiniteSsthreshRecordedAsInfWestwood`
- [Rfc5681InfiniteSsthreshRecordedAsInfVegas.test](rfc/Rfc5681InfiniteSsthreshRecordedAsInfVegas.test), program `Rfc5681InfiniteSsthreshRecordedAsInfVegas`
- [Rfc5681InfiniteSsthreshRecordedAsInfFirstLoss.test](rfc/Rfc5681InfiniteSsthreshRecordedAsInfFirstLoss.test), program `Rfc5681InfiniteSsthreshRecordedAsInfFirstLoss` (the default algorithm; a transfer with one loss)
- [Rfc5681InfiniteSsthreshRecordedAsInfOnUndo.test](rfc/Rfc5681InfiniteSsthreshRecordedAsInfOnUndo.test), program `Rfc5681InfiniteSsthreshRecordedAsInfOnUndo` (the first scenario of `TcpLossUndoEnabledOnDsack`, before step S5 of the TCP test repairs added a real loss to it, with `lossUndoEnabled`; the undo of a spurious reduction)
- [Rfc5681SsthreshRecordedAtHystartExit.test](rfc/Rfc5681SsthreshRecordedAtHystartExit.test), program `Rfc5681SsthreshRecordedAtHystartExit` (`TcpCubic` with HyStart; BD-70)
- [Rfc5681SsthreshRecordedAtWestwoodTimeoutFloor.test](rfc/Rfc5681SsthreshRecordedAtWestwoodTimeoutFloor.test), program `Rfc5681SsthreshRecordedAtWestwoodTimeoutFloor` (`TcpWestwood`, a timeout whose computed threshold is below 2*SMSS; BD-70)

The finite case is covered by the five tests of [initial-window-recorded.md](initial-window-recorded.md): they set `initialSsthresh = 8000` and read it as the first sample of `ssthresh` at the establishment, unchanged.

## Protocol requirement and current gap

RFC 5681 section 3.1 says that the initial `ssthresh` "SHOULD be set arbitrarily high" (RFC5681-SSTH-1 of [catalog.md](../../../doc/project/evidence/standard/rfc5681/catalog.md)). The model sets it to `initialSsthresh`, whose default and largest value is 4294967295. The value means "no threshold": slow start goes on until the first loss. The rule is about the value. This change is about the record of the value, the signal `ssthresh` and its vector.

Change R16 made each connection record its initial `ssthresh`, as the integer 4294967295 for the default. In most connections it was the only sample, so the maximum, the mean, the sum and the standard deviation of the vector were meaningless large numbers, and a plot had a scale that no finite sample fits. Dropping that one sample is not enough: the undo of a spurious reduction can restore 4294967295 later, and a missing sample hides when the threshold was set.

## Code correction and protocol result

`TcpConnection::emitSsthresh(uint32_t)` emits the signal `ssthresh` as a `double`: 0xFFFFFFFF becomes `+inf`, every other value is emitted unchanged (a double holds every `uint32_t` exactly). Every emission of `ssthresh` goes through it: the establishment of the four flavours that own an `ssthresh` (`TcpClassicAlgorithmBase`, so `TcpNewReno`, `TcpReno`, `DcTcp`, `TcpCubic` and `LinuxTcp`, then `TcpTahoe`, `TcpWestwood` and `TcpVegas`), the reductions of `Rfc5681Recovery`, `Rfc6675Recovery`, `TcpClassicAlgorithmBase`, `DcTcp`, `TcpTahoe`, `TcpWestwood` and `TcpVegas`, and the undo of `Rfc6675Recovery`. The state variable `ssthresh` stays a `uint32_t` and keeps 0xFFFFFFFF; no message, timer or parameter changes, so no event of a simulation moves, and `cwnd` does not change. 

Two changes of `ssthresh` had no sample (BD-70), and now each has one, with the value that the connection uses:

- **The exit of HyStart**, `TcpCubic::hystartUpdate()`: it sets `ssthresh` to the window, and now calls `emitSsthresh()` at that time. Before, the vector kept the previous value (usually the initial threshold) while the connection used the window.
- **The floor of `TcpWestwood` after a timeout**, `TcpWestwood::processRexmitTimer()`: `recalculateSlowStartThreshold()` computes the threshold from the estimate of the bandwidth and no longer emits it; the caller applies the floor 2*SMSS and then emits once, so the record shows only the value that the connection uses. The other caller, `receivedAckForUnackedData()` at the third duplicate ACK, applies no floor (unchanged) and emits right after the computation, as before. At a timeout with no RTT sample, the sample is emitted only when the floor changed the threshold.

Every assignment of `state->ssthresh` in `src/inet/transportlayer/tcp` is now followed by a sample at the same event, except the initial values (`initializeAlgorithm()`), which the sample of `established()` records.

## Test scenarios and assertions

**Rfc5681InfiniteSsthreshRecordedAsInf** and its variants. Host A opens a connection at 0.1 s and sends 10000 bytes at 0.2 s. The segment size is 1000 bytes, there are no TCP options, the initial window is 2 segments, the link has a delay of 10 ms and loses nothing, and `initialSsthresh` is the default. The steps: the SYN-ACK arrives at host A; the first `cwnd` is 2000; the first `ssthresh` of host A is `inf`, at the time of the establishment (the predicate language compares a signal value with `assertValue(std::numeric_limits<double>::infinity())`, since the value is a double and `inf == inf`); the ACK of host B arrives at host B and its first `ssthresh` is `inf` at that time; the ACK of the last byte arrives at host A and a counter says that the run had no sample of `ssthresh` at host A after the first. Each variant sets `tcpAlgorithmClass`, because each of the four flavours has its own call.

- Before the change, each fails at the first sample: the value is 4294967295, and it must be equal to inf.
- After the change, they pass.

**Rfc5681InfiniteSsthreshRecordedAsInfFirstLoss.** The same hosts, with 100000 bytes. The tap removes the 30th data segment of host A once, and the default algorithm (`TcpNewReno` with SACK) enters its recovery. A counter counts the samples of `ssthresh` at host A. The steps: the first sample is `inf` and the count is 1; the 30th data segment leaves host A and the count is still 1; the next sample is a value between 2 segments and the advertised window, and the count is 2. Since step S5 of the TCP test repairs, observers keep FlightSize and SMSS from the segments and the ACKs, and the next sample must be above 0, at most max(FlightSize / 2, 2*SMSS) with FlightSize at that moment (RFC 5681 section 3.2, step 2: "no more than the value given in equation (4)"), and equal to the threshold in the state of the connection: a threshold of FlightSize, not halved, fails, and so does a record of another value than the one that the connection set. The run gives 13050 with a bound of 14480.

- Before the change, it fails at the first sample (4294967295, not inf).
- After the change, it passes.

**Rfc5681InfiniteSsthreshRecordedAsInfOnUndo.** The first scenario of `TcpLossUndoEnabledOnDsack`: the tap delays the 30th data segment by 5 ms, RACK retransmits it, and the D-SACK undoes the reduction. The steps: the first sample is `inf`; the reduction is a sample at most 1e8; the undo is a sample at least 1e8 and its value is `inf` (`Rfc6675Recovery::undoCwndReduction()` restores 4294967295 and records it through the same function).

- Before the change, it fails at the first sample, and the undo, if it got there, records 4294967295.
- After the change, it passes.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (active)
    participant B as host B (passive)
    A->>B: SYN
    B->>A: SYN-ACK
    Note over A: cwnd = 4380 and ssthresh = inf at 0.14 s (recorded)
    A->>B: data
    B->>A: ACK
    A--xB: the 30th data segment is lost
    B->>A: duplicate ACKs
    Note over A: the loss sets ssthresh = 13756 (recorded as 13756)
```

## Execution and evidence

- In the editor, after a debug build: `run_protocol_tests!(project; file = "Rfc5681InfiniteSsthresh", mode = "debug")`, the protocol tests of `tcp/` and the module tests of TCP.
- The module tests and the protocol tests of TCP do not count the samples of a vector. The statistical baselines that hold the vector `ssthresh` of a TCP connection move: the value 4294967295 becomes `inf`, so in the rows `ssthresh:vector:*` of a connection with the default threshold, `max` (and `min` where the initial sample is the only one) becomes `inf`, and `sum`, `mean` and `stddev` become `nan`, because OMNeT++ sums the values of a vector with a compensated sum (`NeumaierSum`), which gives `nan` for an infinite value. They are measured in the image of the CI: 10652 rows of 85 files.

## Coverage limits

- The HyStart test triggers the delay-increase detector only; the ACK-train detector leads to the same line of code. The Westwood test covers the timeout; the floor has no other place.
- The tests read the establishment of a connection that opens at the first attempt, as the tests of change R16 do.
- `TcpCubic`, `TcpReno`, `DcTcp` and `LinuxTcp` have no establishment test of their own: they share the call of `TcpClassicAlgorithmBase`, which the default test covers.
- A threshold of 4294967295 that a computation reaches (`TcpWestwood` saturates its bandwidth estimate at that value) is also recorded as `inf`, and no test covers it.
- A threshold above 2147483647 and below 4294967295 is finite and is recorded with its value (Linux uses 2147483647 as its "infinite" value). No test sets one.
