# The congestion avoidance of a sender that does not use its window: tests for "tcp: add: a parameter for the check of Linux in the congestion avoidance of TcpReno, TcpNewReno and DcTcp, on by default"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R24, subject "tcp: add: a parameter for the check of Linux in the congestion avoidance of TcpReno, TcpNewReno and DcTcp, on by default". The fault is BD-65 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md). The change follows the decision of R15: the check of slow start (`cwndLimitedSlowStart`) is on by default, with a parameter that gives the text of RFC 5681; congestion avoidance gets a parameter of its own.
Included tests:

- [TcpCwndLimitedCongestionAvoidanceOn.test](parameter/congestion/TcpCwndLimitedCongestionAvoidanceOn.test), program `TcpCwndLimitedCongestionAvoidanceOn` (`true`, the default; an application limits the sender)
- [TcpCwndLimitedCongestionAvoidanceOff.test](parameter/congestion/TcpCwndLimitedCongestionAvoidanceOff.test), program `TcpCwndLimitedCongestionAvoidanceOff` (`false`)
- [TcpCwndLimitedCongestionAvoidanceOnReceiveWindow.test](parameter/congestion/TcpCwndLimitedCongestionAvoidanceOnReceiveWindow.test), program `TcpCwndLimitedCongestionAvoidanceOnReceiveWindow` (`true`; the receive window limits the sender)

The three tests of `cwndLimitedSlowStart` ([On](parameter/congestion/TcpCwndLimitedSlowStartOn.test), [Off](parameter/congestion/TcpCwndLimitedSlowStartOff.test), [OffCubic](parameter/congestion/TcpCwndLimitedSlowStartOffCubic.test)) and its name and default are as on master.

## Protocol requirement and current gap

RFC 5681 section 3.1 has no condition of use for the growth of cwnd: in congestion avoidance cwnd grows by about one segment for each round trip, "cwnd += SMSS*SMSS/cwnd" at each ACK of new data (equation (3)). RFC 7661 (Experimental) section 4.4 says "A sender that is not cwnd-limited MUST NOT increase the cwnd when ACK packets are received in this phase", where this phase is the non-validated phase, in which pipeACK is below half of cwnd. So the check of slow start (cwnd below twice the peak segments in flight, that is, more than half of cwnd in use) matches RFC 7661 except at exactly half of cwnd in use, where RFC 7661 grows cwnd (its validated phase, section 4.3), and the check of congestion avoidance (the peak reaches cwnd) is stricter than RFC 7661 and follows Linux: `tcp_reno_cong_avoid()` returns at once when `tcp_is_cwnd_limited()` is false, in slow start and in congestion avoidance, and in congestion avoidance `tcp_is_cwnd_limited()` is true only when the sender filled cwnd in the current window of data. (The code of Linux is quoted from memory.)

`Rfc5681CongestionControl::congestionAvoidance()` had no check, so after a loss the window of a sender that the application or the receive window limits still grew without a bound that the path carried, and the burst that R15 prevents in slow start came back from congestion avoidance (BD-65).

## Code correction and protocol result

The new parameter `cwndLimitedCongestionAvoidance` (`bool`, default `true`, beside `cwndLimitedSlowStart`) selects the check in congestion avoidance; `configureStateVariables()` copies it to the state variable of the same name. `Rfc5681CongestionControl::congestionAvoidance()` returns first, with the parameter true, when `TcpConnection::isCwndLimited()` says that the sender does not use cwnd: the peak segments in flight of the current window of data must reach cwnd (`cwnd / SMSS <= maxPacketsOut`), the condition of Linux. `TcpReno`, `TcpNewReno` and `DcTcp` share the code. `TcpCubic` has the check with either value. `LinuxTcp` sets the parameter `true` and `LegacyTcp` sets it `false`, the old behavior, as its role says (it keeps the old value of each default that `Tcp` changed); the module tests, which select `LegacyTcp`, keep their packet dumps. `cwndLimitedSlowStart` is not changed.

## Test scenarios and assertions

**TcpCwndLimitedCongestionAvoidanceOn** and **TcpCwndLimitedCongestionAvoidanceOff.** Host A runs `TcpNewReno` and sends 1000 bytes at 0.2 s, 0.7 s, 1.2 s and 1.7 s (the Off test: at 0.2 s and 0.7 s). The segment size is 1000 bytes, there are no TCP options, and the initial window is 2 segments. The On test has `initialSsthresh = 1000`, below the initial window, so the connection is in congestion avoidance from the first ACK under each source (RFC 5681: cwnd > ssthresh, and either phase when the two are equal, rfc5681.txt:287-290; Linux: slow start while cwnd < ssthresh, include/net/tcp.h:1520-1522), and it reads cwnd 2000 and ssthresh 1000 from the state of the connection at the first segment. With a threshold equal to the window, a sender in slow start would hold cwnd by the check of slow start and pass without the check of congestion avoidance (group weak-12 of the black-box review). The Off test has `initialSsthresh = 1000` too; until step S7 of the TCP test repairs it had 2000, equal to the initial window, where RFC 5681 allows slow start as well. The Off test checks equation (3), which the claim of `false` names; RFC 5681 allows it (rfc5681.txt:347-353) beside the byte counting that it recommends (rfc5681.txt:328-333), which would give 2000 and 3000. At most one segment is in flight, so the peak (1) is below cwnd (2 segments). Host B acknowledges each segment when its delayed-ACK timer of 200 ms expires, long before the next segment. With the check, host A publishes no `cwnd` other than 2000. Without it, cwnd is 2500 after the first ACK (1000*1000/2000 = 500) and 2900 after the second (1000*1000/2500 = 400).

**TcpCwndLimitedCongestionAvoidanceOnReceiveWindow.** Host A sends 10000 bytes at 0.2 s. Host B offers 3000 bytes (`advertisedWindow`), so the receive window limits the sender to 3 segments in flight, and cwnd is 4 segments (`initialCwnd = 4`, `initialSsthresh = 2000`, congestion avoidance). With the check, cwnd stays 4000 until the ACK of all 10000 bytes arrives. With 3 of 4 segments in flight, more than half of cwnd, RFC 7661 (its validated phase, from half of cwnd in use) and the rule of Linux for slow start (cwnd below twice the peak in flight, 4 < 2 * 3) grow cwnd, so only the check of Linux for congestion avoidance holds it. Until stage S6 of the TCP test repairs host B offered 2000 bytes, exactly half of cwnd, where these two rules hold cwnd too.

Each test sets `cwndLimitedCongestionAvoidance` and no other parameter of the check. Before the commit (the same ini without the line that sets the new parameter, which the code before did not have), the On test and the OnReceiveWindow test fail at the first ACK (cwnd 2500, and 4250 for 1000*1000/4000), and the Off test passes; after the commit all three pass.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, congestion avoidance)
    participant B as host B
    A->>B: 1000 bytes (cwnd 2000)
    B->>A: ACK
    Note over A: before: cwnd 2500 (RFC 5681 equation (3)). after, true: cwnd 2000.
    A->>B: 1000 bytes (0.5 s later)
    B->>A: ACK
    Note over A: before: cwnd 2900. after, true: cwnd 2000. false: cwnd 2900.
```

## Execution and evidence

- Debug build, then the protocol tests of `tcp/rfc/` and `tcp/parameter/` and the module tests of TCP, before and after. `check_catalog.py` checks the new rows of the catalog.
- No module test needed a line for the new parameter: they select `LegacyTcp`, which sets it `false`.

## Coverage limits

- The tests cover `TcpNewReno`. `TcpReno` and `DcTcp` share the code of `Rfc5681CongestionControl`.
- No new test has a sender that fills cwnd in congestion avoidance with `cwndLimitedCongestionAvoidance = true`; the existing tests of congestion avoidance, which use a bulk sender, must keep passing.
- The check of congestion avoidance is stricter than RFC 7661; no test has a sender that uses more than half and less than all of cwnd.
