# The growth of cwnd in TcpTahoe, TcpWestwood and TcpVegas for a sender that does not use its window: tests for "tcp: fix: TcpTahoe, TcpWestwood and TcpVegas grow cwnd only while the sender uses it"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R25, subject "tcp: fix: TcpTahoe, TcpWestwood and TcpVegas grow cwnd only while the sender uses it". The fault is BD-66 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md). The parameters are `cwndLimitedSlowStart` (master) and `cwndLimitedCongestionAvoidance` (change R24), both with the default `true`. See [cwnd-limited-congestion-avoidance.md](cwnd-limited-congestion-avoidance.md) for R24.
Included tests, all with the default value `true` of the parameter of their phase and an application that limits the sender:

- [TcpCwndLimitedSlowStartOnTahoe.test](parameter/congestion/TcpCwndLimitedSlowStartOnTahoe.test) and [TcpCwndLimitedCongestionAvoidanceOnTahoe.test](parameter/congestion/TcpCwndLimitedCongestionAvoidanceOnTahoe.test)
- [TcpCwndLimitedSlowStartOnWestwood.test](parameter/congestion/TcpCwndLimitedSlowStartOnWestwood.test) and [TcpCwndLimitedCongestionAvoidanceOnWestwood.test](parameter/congestion/TcpCwndLimitedCongestionAvoidanceOnWestwood.test)
- [TcpCwndLimitedSlowStartOnVegas.test](parameter/congestion/TcpCwndLimitedSlowStartOnVegas.test) and [TcpCwndLimitedCongestionAvoidanceOnVegas.test](parameter/congestion/TcpCwndLimitedCongestionAvoidanceOnVegas.test)

## Protocol requirement and current gap

The check of a window that the sender does not use (Linux `tcp_is_cwnd_limited()`) reaches `TcpReno`, `TcpNewReno` and `DcTcp` through `Rfc5681CongestionControl`, and `TcpCubic` always. `TcpTahoe`, `TcpWestwood` and `TcpVegas` have their own code for the growth of cwnd, and it had no check with either value of the parameters, so a user who selected one of them got the text of RFC 5681 without a parameter that says so, and `Tcp.ned` named only three classes for the check (BD-66).

RFC 7661 (Experimental) section 4.4 says "A sender that is not cwnd-limited MUST NOT increase the cwnd when ACK packets are received in this phase", where this phase is the non-validated phase (pipeACK below half of cwnd). The check of slow start (cwnd below twice the peak segments in flight) matches RFC 7661 except at exactly half of cwnd in use, where RFC 7661 grows cwnd (its validated phase, section 4.3); the check of congestion avoidance (the peak reaches cwnd) is stricter than RFC 7661 and follows Linux.

Linux has no TcpTahoe. Its Westwood uses `tcp_reno_cong_avoid()`, which has the check. Its Vegas has its own `tcp_vegas_cong_avoid()`, which, as far as I remember, has the check in its fallback to Reno (slow start) and not on the path of its own once-per-RTT adjustment. So `TcpVegas` goes past Linux here: its once-per-RTT increase otherwise grows the window of a sender that the application limits by one segment per round trip with no bound. (The code of Linux is quoted from memory.)

## Code correction and protocol result

`TcpTahoe::receivedAckForUnackedData()` and `TcpWestwood::receivedAckForUnackedData()` have one more branch before slow start and congestion avoidance: with the parameter of the phase (`cwndLimitedSlowStart` while cwnd is below ssthresh, `cwndLimitedCongestionAvoidance` otherwise) true and `TcpConnection::isCwndLimited()` false, cwnd stays. `TcpVegas::receivedAckForUnackedData()` holds back only an increase (`v_incr > 0`) in that case, with the parameter of the phase of the increase (`v_incr_ss`: slow start): a decrease of the window and the once-per-RTT decision of Vegas stay as they are. The condition is the one of R24: below twice the peak segments in flight in slow start, at most the peak in congestion avoidance. A parameter `false` gives the code of before for its phase. `Tcp.ned`, `LinuxTcp.ned`, `LegacyTcp.ned` and the state variables name the six classes.

The slow start of TcpVegas grows cwnd in the RTTs of its increasing phase (every other RTT) by one segment for each ACK, and the check fits it: it holds back each of those increases while the sender uses no more than half of its window. In congestion avoidance, Vegas adds one segment when the estimate of the queue is below `alpha`, and an application-limited sender has no queue, so it grew at each RTT without a bound before.

## Test scenarios and assertions

Six tests with one scenario, as `TcpCwndLimitedCongestionAvoidanceOn` of R24 and the tests of the slow start of master, each with its algorithm. Host A sends 1000 bytes at 0.2 s, 0.7 s, 1.2 s and 1.7 s. The segment size is 1000 bytes, there are no TCP options, and the initial window is 2 segments. At most one segment is in flight. The slow-start tests (`cwndLimitedSlowStart = true`) have the high default threshold; the tests of congestion avoidance (`cwndLimitedCongestionAvoidance = true`) have `initialSsthresh = 1000`, below the initial window, so that each source puts the connection in congestion avoidance (rfc5681.txt:287-290), and read cwnd 2000 and ssthresh 1000 from the state of the connection at the first segment. Assertion: host A publishes no `cwnd` other than 2000 until the ACK of the fourth segment arrives. Before the commit, each test (the same ini without the line that sets the parameter in the tests of congestion avoidance) fails: TcpTahoe and TcpWestwood grow cwnd at the first ACK (at 0.44 s), TcpVegas at the second ACK (at 0.94 s).

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpTahoe, TcpWestwood or TcpVegas)
    participant B as host B
    A->>B: 1000 bytes (cwnd 2000)
    B->>A: ACK
    Note over A: before: cwnd grows (Tahoe, Westwood: at once; Vegas: from the second ACK). after, true: cwnd 2000.
```

## Execution and evidence

- Debug build, then the protocol tests of `tcp/rfc/` and `tcp/parameter/` and the module tests of TCP, before and after. `check_catalog.py` checks the new rows of the catalog.

## Coverage limits

- The tests have the default value only. The class `off` is tested for `TcpNewReno` (`TcpCwndLimitedSlowStartOff`, `TcpCwndLimitedCongestionAvoidanceOff`); the new branches take the same condition on the same fields.
- `TcpVegas` has no test for a decrease of the window or for the growth of a sender that fills cwnd; the module tests `tcp_vegas_*` and `tcp_algorithm_vegas` cover its normal growth and must keep passing.
- No test has a sender that uses more than half and less than all of cwnd, where the check of slow start and the check of congestion avoidance differ.
