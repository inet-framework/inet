# Implementation plan: the follow-up of the defect repairs of the baseline catch-up

Checkout and revision: `/home/projectured/workspace/inet-cpp-defect-repairs`, branch
`topic/baseline-catch-up-defect-repairs`, on master `ecac4a6649` (2026-12-02). The facts of §2 were read there.

Plan revision: 2026-12-02, second text: F1 and F3 are deferred (the maintainer: "I want F1 and F3 deferred now.").
Approval: approved by the maintainer on 2026-12-02 with the recommended answers of §8 ("yes, I also want a progress
tab"): F2 first (its analysis, then its repair), F4 beside it; the plan stays open with F1 and F3 deferred; F4 in this
plan with the gates of `opp_repl`; the analysis of F2 measures the moves before any design. The view of §9 gets a tab
"Progress" of this plan.

On 2026-12-02 the maintainer closed the plan
[baseline-catch-up-defect-repairs.md](baseline-catch-up-defect-repairs.md) and asked for this one: "Close the
plan and create the new one. The NeumaierSum will be done by omnet developers and inet will be fixed only after."

## Summary (closed on 2026-12-08)

The plan ran from 2026-12-02 to 2026-12-08. Its changes F2 and F4 to F9 repaired 27 entries of the list of the defects
and the comparison of `opp_repl`, in 28 commits of INET and six pull requests; the maintainer approved the design (gate
A) and the result (gate B) of each change of INET, and the exact values of each re-record. The maintainer closed the
plan on 2026-12-08 and left F1 and F3 out ("F1 and F3 and deferred and won't be done in this plan"). Both are in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md): F1 is the entry BD-55, and F3 is section 6.

| Change | Entries | On master | Pull request | Baselines (statistics) |
| --- | --- | --- | --- | --- |
| F2 | BD-19, BD-20 | `996a64bc51`, `9a98581261` | #1597 | `5fecda2a` |
| F4 | the comparison of `opp_repl` with `inf` and `nan` | `642ede3` of `opp_repl` | (push) | none |
| F5 | BD-72 | `8d13c60882` | #1577 | `852a8731` |
| F6 | BD-78, BD-80, BD-75, BD-71 | `2570881ddf`, `c065a10cc4`, `57558d75c5`, `0906ba118a` | #1596 | `fbed0f1d`, `7914f080`, `8647f5aa`, `ccfeae9e` |
| F7 | BD-73 | `0c838651b8` | #1577 | `97690fa6` |
| F8, the set of six | BD-85, BD-81, BD-83, BD-77, BD-79, BD-76 | `eb10bf6569`, `0b65540090`, `7d6135142b`, `b4af8858ad`, `fb1d4fb68c`, `6c7bd465d7` | #1606 | `4621ca68`, `b1b5540f`, `0cf629aa`, `935e382b`, `15d294f6`, none |
| F8, the second set | BD-87, BD-86, BD-53 and BD-54, BD-74, BD-82, BD-84, BD-88, BD-89 | `b27735d894`, `de138239d9`, `6e88348001`, `c55b25aef4` with `0c03260fc2` and `72d5d45d3d`, `07d2386061`, `bfa9a66153`, `b2a8f37cf7`, `790c37a2ec` | #1616 | `3d3171b8`, `fbca2898`, `f14113db`, `4c2727a7`, `78d32795`, none, none, `4cea2696` |
| F9 | BD-91, BD-92, BD-90, BD-93 | `c5f6c3ac45`, `3921931951`, `6b56624584`, `d204897a1a` | #1618 | `f8eac0d4`, `29778c0a`, `3c47bae7`, `474937f6` |
| F1 | BD-55 | not done, left out on 2026-12-08 | | |
| F3 | the re-record after the repair of `NeumaierSum` | not done, left out on 2026-12-08 | | |

**What changed for a user.** `Tcp` now follows the RFCs in the points of these entries: the bytes in flight, RACK, the
tail loss probe, PRR, the SACK blocks on data segments, the retransmission timer and the delayed ACK. Two parameters are
new: `bytesInFlightRule` (F2) and `rackMinRttWindow` (BD-88). `LinuxTcp` keeps the count of Linux, and `LegacyTcp` the
old values of both. Each change of INET has a release note in `doc/whatsnew`. Each repair of F5 to F9 has a protocol
test that fails before it and a reviewer document in `tests/protocol/tcp`; F2 has the tests of its parameter,
`TcpBytesInFlightRule*`.

**What the work showed, for a later change of TCP:**

- The maintainer judges a repair by the RFCs and Linux, not by the timeouts that it removes (2026-12-07). A repair can
  add a timeout to a stored run: a loss comes at another place, or the repair shows the next fault.
- The full measure of the fingerprints and the statistics at each commit found a fault that the tests of a change did
  not: a commit of BD-53 moved runs with no loss, only in `~tND`. Look at the runs that a change must not move.
- A trace of one timeout on master after a landing found two gaps of the repairs that had just landed (BD-92, BD-93).
- The stress tests `tcp_stresstest_*` fail in a local build and pass in the image of the CI, so only a run in that image
  shows a change of them. The packetdrill wrappers need inet-gpl, else they skip.

## 1. Problem and intended behavior

The closed plan repaired or closed 33 of its 36 entries in scope. Three entries in scope had no change, and the plan
found two faults outside INET that move or hide INET results:

1. **BD-19 and BD-20.** `~Tcp` counts the bytes in flight as Linux does, with no parameter: without SACK always, and
   with SACK also outside a recovery. They left change R9 of the closed plan at its gate A, because the guard of BD-14
   did not remove them; each needs an analysis before a design. Intended: `~Tcp` counts the bytes in flight as the
   RFCs do, and a parameter selects the count of Linux, which `~LinuxTcp` sets (rule 6 of
   [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) §2).
2. **BD-55.** The four `TelnetApp` clients of `examples/inet/nclients` and `examples/ipv6/nclients` draw from one random
   stream, so a small change of timing moves the values of every client. Intended: one stream for each client
   application, as R18 did for `shutdownrestart` (BD-36).
3. **The sum of an infinite value in OMNeT++.** `NeumaierSum` (`src/common/statsum_t.h` of OMNeT++) computes `inf - inf`
   in its compensation term, so the sum, the mean and the stddev of a vector with an `inf` sample are `nan`, where they
   must be `inf` (sum, mean) and `nan` (stddev). The OMNeT++ developers repair it. Intended for INET: after the CI of
   INET runs the repaired OMNeT++, the stored baselines hold the values that it gives.
4. **The comparison of `opp_repl`.** Its statistical comparison gives the error `NaN` to a row that goes to `inf`
   (`symmetric_relative_error()`), raises "Encountered all NA values" in `idxmax()` of pandas 3 when each changed row of
   a test has the error `NaN`, so the test ends as ERROR and not FAIL, and counts a `nan` value as a missing row.
   Intended: such a row is a FAIL with its values, and a `nan` that stays `nan` is equal.

## 2. Current state and evidence

- **BD-19.** `TcpClassicAlgorithmBase::getBytesInFlight()` (`TcpClassicAlgorithmBase.h:117`) counts an inferred SACK
  for each duplicate ACK and the lost marks, always; the room to send is `cwnd - bytesInFlight`
  (`TcpConnectionUtil.cc:2033-2034`). The room equals the room of RFC 5681 except after a timeout, where the lost marks
  keep it smaller. From `5414ba0b34` (step 16 of the catch-up). Baselines named in
  [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md), BD-19: `arptest2`, `bulktransfer` `inet__inet` and
  `inet_inet_2a`, `tcp_ppp_reconnect`, `tcpthroughput` `Delay-100ms-advWin64K`, `tcpwindowscale` `WS_enabled`.
- **BD-20.** With SACK, the count is the outstanding bytes less the SACKed and lost bytes, plus the retransmitted
  bytes, always. RFC 6675 defines its pipe for the recovery, and its step (3) of section 5, Limited Transmit before the
  recovery, also sends by the pipe; so "only in the recovery" is not exact, and the analysis must say what the RFC asks
  outside a recovery. From `958dee5cf3` (step 21). Baseline: `bulktransfer` `inet_inet_2b`.
- **Changes since the entries were written.** R9 (the guard of BD-14), R14, R15, R23, R24 and R25 of the closed plan
  changed the code around these counts; the entries must be checked again on the master of that day.
- **BD-55.** `examples/inet/nclients/omnetpp.ini:46` and `examples/ipv6/nclients/omnetpp.ini:20` set the clients to
  `TelnetApp`, with no mapping of random streams. R10 of the closed plan showed the fault: its change of the delayed ACK
  moved the application data of 3 of the 8 clients of `inet__lwip` and `lwip__inet`. The repair of BD-36,
  `dfc4f042f4`, is the pattern.
- **The sum in OMNeT++.** In the image of the CI, a vector file with the one sample `inf` gives `sum nan` and `max inf`
  (`runs/r28-update-measure/inf-experiment/` of the evidence folder of the closed plan). The stored baselines hold this
  fault in the 2663 connections of R28 (`ssthresh:vector:sum` and `mean` are `nan`) and in 18 other rows `vector:sum nan`
  of 17 files, such as `incomingDataRate` of `tutorials/wireless` `Wireless11`.
- **The comparison of `opp_repl`.** `opp_repl/common/util.py` (`symmetric_relative_error()`,
  `unbounded_relative_error()`) and `opp_repl/test/statistical.py:120` (`idxmax()`), with pandas 3.1.1 in the image of
  the CI. A re-record is not affected: the update compares with `DataFrame.equals`, which takes `inf` and `nan` as equal.

## 3. Scope

In scope: the changes F1 (BD-55), F2 (BD-19 and BD-20), F3 (the re-record after the repair of OMNeT++) and F4 (the
comparison of `opp_repl`, in the repository of `opp_repl`). **F1 and F3 are deferred** (the maintainer, 2026-12-02): the
work now is F2 and F4, and F1 and F3 start only when the maintainer says so. **F8 joins** (the maintainer,
2026-12-06, "yes"): the open entries of TCP that the work of F2 and F6 found (BD-74, BD-76, BD-77, BD-79, BD-81, BD-82
and BD-83) and two new ones (BD-84 and BD-85), first an analysis that ranks them by the timeouts that they cause in the
stored runs, then their repairs. Out of scope: the repair of `NeumaierSum`, which the OMNeT++
developers make; the entries that the closed plan left out (IEEE 802.11, and the entries that are neither new since
v4.7.0 nor easy).

## 4. Acceptance criteria

1. For BD-19, BD-20 and BD-55, a test shows the fault before the repair and passes after it, or the entry is closed with
   the result of the test.
2. Each change moves a recorded result only with a record of the reason for each group of moved values, in the commit
   that causes the move, and the maintainer approves the exact values before each re-record.
3. The defaults of `~Tcp` follow the RFCs; a behavior that only Linux has gets a parameter, and `~LinuxTcp` sets it.
   `~LegacyTcp` keeps the old value of each changed default (its role, decided at R26 of the closed plan).
4. F3 starts only after the CI of INET runs an OMNeT++ with the repaired `NeumaierSum`, and it re-records only the rows
   that the repair moves.
5. The gates of the closed plan (§6.1 of [baseline-catch-up-defect-repairs.md](baseline-catch-up-defect-repairs.md))
   pass for each change, and each change lands through the merge queue.
6. [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) names the commit that repairs or closes each entry.
7. The window of `omnet_ide` shows the state of each change and each entry, as for the closed plan.

## 5. Proposed design

- **F1 (BD-55).** A mapping of one random stream for each client application in `[General]` of both ini files, as
  `dfc4f042f4` did; the image of the CI measures what moves, and the maintainer approves the re-record.
- **F2 (BD-19, BD-20).** First an analysis, in a report to the maintainer: what each RFC asks for the bytes in flight
  without SACK and with SACK outside a recovery, what Linux does, what `~Tcp` does on the master of that day, and which
  stored runs move with each option. Then gate A with the design: the count of the RFC as the default of `~Tcp`, a
  parameter for the count of Linux, `~LinuxTcp` sets it, and `~LegacyTcp` keeps the old value. One change or two is a
  question of gate A.
- **F3.** No work in INET until the OMNeT++ developers repair `NeumaierSum` and the CI of INET runs that OMNeT++. Then a
  measurement in the image of the CI finds every row that moves (expected: `nan` to `inf` in the sum and the mean of
  the vectors with an `inf` sample; the stddev stays `nan`), the maintainer approves the values, and one commit
  re-records them.
- **F4.** A change of `opp_repl` in its own repository, by its rules: a row that goes to or from `inf` is a FAIL with
  its values and an infinite error, `idxmax()` has no row with an error `NaN` to choose from, and two `nan` values are
  equal, not a missing row. Its tests: a stored and a current file with `inf` and `nan` rows.

## 6. Steps

The cycle of a change is the one of §6.1 of
[baseline-catch-up-defect-repairs.md](baseline-catch-up-defect-repairs.md): re-check, show the fault, prepare,
gate A, repair, results, document, gates, gate B, landing through the merge queue.

- [x] **Step 0. Set up.** A worktree and a branch for this plan, on the master of that day; the entries BD-19, BD-20
  and BD-55 checked again there; the view of the editor (§9). Done on 2026-12-02: the plan reuses the worktree
  `inet-cpp-defect-repairs` and its branch `topic/baseline-catch-up-defect-repairs`, which hold the paths of the
  evidence and the scripts of the image of the CI; the code equals master `42c2433176`. The analysis of F2 checks BD-19
  and BD-20 again; BD-55 is deferred. The view: the tabs "Workflow" and "Progress" of this plan.
- **Step 1. F1: one random stream for each client of `nclients` (BD-55).** Deferred (the maintainer, 2026-12-02). Not
  done in this plan (the maintainer, 2026-12-08, "F1 and F3 and deferred and won't be done in this plan"): BD-55 stays
  open in the list of the defects.
- [x] **Step 2. F2, the analysis of BD-19 and BD-20.** The report, and the questions for gate A. Analysis done on
  2026-12-02 (`runs/f2/analysis-report.md` of `evidence/defect-repairs-follow-up/`): the code of BD-19 holds, but its
  claim about the timeout does not hold on master (the guard of R9; 0 of 384 243 sends without SACK differ in the 97
  stored TCP runs); BD-20 holds; RFC 6675 counts an ACK that moves SND.UNA and carries new SACK information as a
  duplicate ACK, and INET does not; and a third fault: with RACK, an ACK that marks a loss sends new data by the count
  before the recovery starts (a zero-delay timer, `Rfc6675Recovery.cc:729-743`), the first difference in 23 of the 25
  stored runs that the count of the RFC moves. Preview `preview/f2` (worktree `inet-cpp-f2`): `255ed0dbf4` (part 1, the
  parameter `bytesInFlightRule`, default `"linux"`) and `2e4ec74951` (part 2, `~Tcp` takes `"rfc"`; `~LinuxTcp` and
  `~LegacyTcp` keep `"linux"`). In the image of the CI: part 1 moves nothing (1846 fingerprints pass with the one expected
  error; 934 statistical tests pass); part 2 moves 37 fingerprint values of 13 runs and 25 statistical tests (the 25 of
  the analysis), and 386 TCP module and 422 TCP protocol tests pass, with the one expected failure (`runs/f2-part1*`,
  `runs/f2-part2*` of the folder of the closed plan, `evidence/runs/255ed0dbf4/`, `evidence/runs/2e4ec74951/`).
  Charts of six moved runs, each with both counts (`runs/f2-charts/`, the tab "F2 charts"): `flatnet` has 0 timeouts in
  place of 2 with "rfc", but `arptest` has 5 in place of 1. The cause of `arptest` (`runs/f2-stall/stall-report.md`) is
  not the count: INET refuses the SACK option in CLOSE_WAIT, CLOSING and LAST_ACK (`Rfc6675Recovery.cc:427-432`; RFC 9293
  section 3.10.7.4 processes the ACK in CLOSE-WAIT as in ESTABLISHED), so a sender that drains its data in CLOSE_WAIT
  marks no loss and waits for each timeout; with "linux" a second fault, the tail loss probe of a FIN that went with data
  resends only the FIN (`TcpConnectionUtil.cc:2467-2480`), moves the timing so that `arptest` escapes the first fault,
  while `arptest2` has it with "linux" too (5 timeouts in its stored baseline). With the SACK option accepted in those
  states (a scratch fix), "rfc" has 0 timeouts in `arptest`, and no moved run has more timeouts with "rfc" than with
  "linux". Gate A asks to add BD-71 (the order of the recovery entry), BD-72 (the SACK option in CLOSE_WAIT, CLOSING and
  LAST_ACK) and BD-73 (the tail loss probe of a FIN with data), and to repair them before the change of the default.
  **Gate A of F2 (2026-12-03).** The maintainer approved the design with the revised recommended answers ("I approve
  F2"): the default of `~Tcp` is `"rfc"`; `bytesInFlightRule @enum("rfc","linux")`; `~LinuxTcp` and `~LegacyTcp` keep
  `"linux"`; in a SACK recovery the count of `"rfc"` is the pipe; BD-71, BD-72 and BD-73 join the list and are repaired
  first, each as its own change (F5, F6, F7 below), so that F2 moves only what the count changes; BD-74 waits for a later
  decision; the exact values come to the maintainer before any re-record.
- [x] **Step 2a. F5: the SACK option in CLOSE_WAIT, CLOSING and LAST_ACK (BD-72).** Preview `c4ebf5cd32`
  (`preview/f5-f7`): `processSACKOption()` accepts the option in the seven states in which the ACK is processed (RFC 9293
  section 3.10.7.4); three new tests `Rfc9293SackIn{CloseWait,LastAck,Closing}`. In the image of the CI: protocol tests
  421 PASS and the 1 expected FAIL, module tests 386 PASS; the fingerprints and the statistical tests move one run,
  `arptest2`, whose timeouts go from 5 to 0. **Gate A (2026-12-03, "I approve all"):** as previewed.
- [x] **Step 2b. F6: the recovery starts before new data at an ACK that marks a loss (BD-71).** Preview `13d099cf85`
  (`preview/f6`): a hook `ITcpRecovery::startRecoveryOnLoss()` starts the recovery in the ACK, after SND.UNA advanced and
  before the window grows, as Linux `tcp_ack()`; the zero-delay reordering timer stays for the ACKs that no handler
  sees. In the image of the CI: protocol tests 419 PASS and the 1 expected FAIL (the new test
  `Rfc6675RecoveryBeforeNewData` passes), module tests 386 PASS; 24 runs move in the fingerprints and in the statistical
  tests. The timeouts of the moved runs go from 26 to 32: older gaps meet the new timing, chiefly RACK that takes no
  reference from a segment that only the cumulative ACK acknowledges (RFC 8985 section 6.2 step 2), and a PRR budget
  below one segment. **Gate A (2026-12-03, "yes I approve"):** F6 only for RACK; the start at an ACK of new data with
  DupThresh is left to BD-74; the gap of RACK at the cumulative ACK joins the list as BD-75, analyzed separately. The
  preview became `815d51d36d` (RACK only; no stored run uses DupThresh, so the same 24 runs move); its debug build and
  its test pass. **Kept back at gate B (2026-12-04, "yes").** The maintainer asked why `sndNxt` of `bulktransfer`
  `inet__inet` grows much slower with F6. The server `conn-19` stalls from 9.65 s to its timeout at 10.65 s: at 9.55 s
  F6 starts the recovery and sends only the retransmission; the whole tail behind it is lost, so no SACK block comes back;
  at the partial ACK, PRR in bytes gives less than one segment (BD-78) and RACK takes no reference from the
  retransmission that the cumulative ACK acknowledges (BD-75). Master sent new data first, whose SACKs let RACK find the
  tail. The order of F6 is correct, but with it alone four stored runs get more timeouts, and a scratch repair of BD-75
  alone does not cure them. So F5 and F7 land first, and F6 lands later with the repair of BD-75 and BD-78 (BD-79 if the
  maintainer decides so). The chain with F6 stays on the branch `keep/f5-f6-f7-chain` (`523224a999`; statistics
  `keep/f5-f6-f7-chain` of the job copy, `7813b3b1`). **F6 with BD-78 and BD-75 (2026-12-04, "yes" to the
  analysis).** Preview `preview/f6-v2` from `e7ba12ae0d` (F5 and F7) in the worktree `inet-cpp-f6`: F6 `0f18bc916c`;
  BD-78 `387e8fe9d0` (the proportional quota of PRR in whole segments, as Linux `tcp_cwnd_reduction()` counts packets);
  BD-75 `c150f080a1` (RFC 8985 section 6.2 steps 2, 3 and 5 for the cumulatively acknowledged segments, and the walk
  of NextSeg up to snd_max, as Linux `tcp_clean_rtx_queue()` and `tcp_xmit_retransmit_queue()`); two new findings: the
  bound of the reordering window of RACK is SRTT, not SRTT/8 (`e506b946fb`; RFC 8985 step 4, Linux
  `tcp_rack_reo_wnd()`), and F6 started a recovery for segments that the same ACK acknowledges (`9b85d4a3c4`; Linux
  `tcp_time_to_recover()` checks `lost_out`). Each commit has a test that fails before it. Over the 105 stored TCP runs
  (debug): timeouts base 408, F6 415, + BD-78 408, + BD-75 411, + the bound 412, + the repair of F6 406; bulktransfer
  `inet__inet`, `_2a` and `_2b` go from 1 to 0, nclients stays 6; one run is above the base, `arptest` 0 to 1, from an
  older gap (the minRtt of INET has the 1-ms step of the TS clock, so the ACK of a fast retransmission is ambiguous).
  Protocol tests: the 5 new tests pass, no other change; packetdrill 303 PASS and the 3 expected FAIL, as the base;
  5 module tests need new expectations. BD-79 changes no count and stays out. The report:
  `runs/f6-v2/report.md` of `evidence/defect-repairs-follow-up/`; gate A asked with its 8 questions.
  **Gate A of F6 with BD-78, BD-80 and BD-75 (2026-12-05, "I approve with all recommended answers").** (1) PRR
  counts its proportional quota in whole segments always, with no parameter (RFC 6937 section 8 allows it, and
  `Tcp.ned` says so). (2) BD-79 does not join: it changes no count of timeouts. (3) The repair of F6 goes into the
  commit of F6. (4) The bound of the reordering window is a new entry, BD-80, in this set. (5) One commit for each
  entry, in the order BD-78, BD-80, BD-75, F6, so that the gaps are repaired before F6 shows them and no commit is worse
  than the one before it; if the measurement in the image of the CI does not confirm this, F6 goes first, as in the
  preview. Each commit has its test, its release note and the new expectations of its module tests, and
  `tcp_sack_old_ack_1` gets a new scenario. (6) RACK.rtt takes the order of Linux, and a comment names the difference
  from RFC 8985. (7) The one more timeout of `arptest` is accepted in this set; its cause is the new entry BD-81 (the
  1-ms step of the minimum RTT). (8) Two older differences from Linux are new entries, each decided later: BD-82 (no
  new recovery at the ACK that ends a recovery) and BD-83 (PRR never gets the newly lost data). The preview is made
  again in the approved order as `preview/f6-v3`, on master `85d4967382`, which this branch is now on.
  **The preview in the approved order (2026-12-05).** `preview/f6-v3`: BD-78 `9bb54ad6e7`, BD-80 `c016a8705a`, BD-75
  `ec0ae925c8`, F6 with its repair `37a6464a45`. The code of its last commit equals that of `preview/f6-v2`, except the
  sentence in `Tcp.ned` and the comment about the order of RACK.rtt. Because BD-75 now comes before F6, the detection
  of RACK after a cumulative ACK outside a recovery moves to the commit of F6, and with it the new expectations of
  `tcp_reordering_1` and `tcp_reordering_3`. Each protocol test fails before its commit and passes after it; the guard
  of the repair of F6 fails only without the repair. The module tests give the 10 known failures at each commit; at the
  last commit the TCP protocol tests give 429 PASS and the 1 known FAIL, and the packetdrill wrappers 303 PASS and the
  3 expected FAIL. Timeouts of the 105 stored TCP runs (debug) after each commit: 408 on master, BD-78 412, BD-80 412,
  BD-75 412, F6 406. So the order does not keep each commit at least as good as the one before it: BD-78 makes four
  runs worse (`bulktransfer` 1 to 3, 2 and 2, `nclients` 6 to 7: the peer then sends only data segments without SACK,
  BD-53), and BD-75 makes four runs worse at an equal total (`arptest` by BD-81, `arptest2` and `nclients` by the order
  of BD-71, which F6 repairs next). The order with F6 first is not better: its first step has 415 timeouts. The report:
  `runs/f6-v3/report.md`. **The maintainer keeps the approved order and accepts the steps between (2026-12-05, "agree
  with your recommendation").** The four commits land in one pull request; each records its own baselines, and its
  message names the timeouts that it adds and their cause. On the branch: BD-78 `2f9d7230aa`, BD-80 `c55e156f50`,
  BD-75 `3bd003b4c1`, F6 `f8bdc0d42f`. **The re-record (2026-12-06, "I approve it").** The chain measure in the image
  of the CI recorded all fingerprints and all statistics at each commit, against the commit before it. Fingerprint
  runs that move: BD-78 25, BD-80 5, BD-75 22, F6 24; statistics files that move: 25, 4, 22 and 24; the timeouts in
  these files go from 19 on master to 23, 23, 23 and 17. F6 makes ssthresh after a loss smaller, so the applications of
  `tcpthroughput` `Delay-100ms` receive 2.07 % fewer bytes than on master, those of `tcp_pmtud` 1.9 % fewer and those
  of `bulktransfer` 0.75 % to 1.08 % fewer, as in the record of F6 of 2026-12-03. Each commit has the `store.json` of
  its step and the pin of its statistics commit: BD-78 `fbed0f1d`, BD-80 `7914f080`, BD-75 `8647f5aa`, F6 `ccfeae9e`,
  on `9cff6e9c`. The commit of BD-75 changes 116 source lines, above the limit of 100 of TR-BASELINE-ATTRIBUTION, so
  its message gives a reverse reduction of 20 lines: without the call of `rackAdvanceOnCumulativeAck()`, with the old
  reordering check of `segmentsAcked()` and with the old bound of the walk of NextSeg, the commit gives the results of
  its parent. Its statistics commit holds the same patch as `attribution/rack-reference-from-the-cumulative-ack.patch`.
  The branch is rebased onto master `7711e0784a` (tutorials, showcases, build files and two test changes, no
  baseline). On the branch: BD-78 `f8e9fde360`, BD-80 `3e400032a1`, BD-75 `457c99ba71`, F6 `4be5dba767`.
  `check-commits.sh` and `check-baselines.sh` pass. **The gates pass (2026-12-06)** at `d040d1864c`, in the image of
  the CI: `baseline_attribution.py run` passes for the four commits and for the reverse reduction of BD-75 (with the
  patch, the 22 fingerprint tests and the 22 statistical tests give the values of BD-80); the 1137 release fingerprint
  runs of the store give 1136 PASS and the 1 expected ERROR (the store had 1847 runs at the gates of #1577: the plan
  `test-run-outliers` removed runs on master before `85d4967382`); the statistical probe gives 934 PASS and 8 expected
  SKIP, 0 unexpected; in debug, the 386 TCP module tests pass, the TCP protocol tests give 429 PASS and the 1 known
  FAIL, and the 306 packetdrill wrappers 303 PASS and the 3 expected FAIL, as master. **Gate B (2026-12-06, "yes, I
  approve"):** BD-78, BD-80, BD-75 and F6 land in one pull request. The statistics branch of this topic still held the
  commits of #1577, which the master of statistics holds under other hashes, so it is replaced by a push with
  `--force-with-lease`, by the word of the maintainer. On the branch: BD-78 `f8e9fde360`, BD-80 `3e400032a1`, BD-75
  `457c99ba71`, F6 `4be5dba767`. **Landed (2026-12-06)** through #1596: BD-78 `2570881ddf`, BD-80 `c065a10cc4`, BD-75
  `57558d75c5` and F6 `0906ba118a` on master `670b6d3908`; the statistics `fbed0f1d`, `7914f080`, `8647f5aa` and
  `ccfeae9e` on the master of the statistics, with the mark `44ee8000`.
- [x] **Step 2c. F7: the tail loss probe of a FIN that went with data (BD-73).** Preview `55a4f5c967` on F5: the probe
  sends the last region of data with the FIN again; a FIN alone keeps the bare FIN. A hook
  `TcpAlgorithm::cancelRttMeasurement()` keeps Karn's rule for this probe only. In the image of the CI: protocol tests
  424 PASS and the 1 expected FAIL, module tests 386 PASS; the fingerprints and the statistical tests move `arptest`
  (timeouts 1 to 0) and `flatnet` (2 to 0); the fingerprints of `arptest2` are those of F5. Two older faults found:
  INET cancels the RTT measurement only at the RTO (`TcpAlgorithmBase.cc:450`), so without timestamps the probe of a
  tail without a FIN gives an RTT sample from the first copy (a scratch run: 800 ms), and a fast retransmit can too;
  and the probe takes `snd_mss`, not `snd_effmss`, for the last segment (a scratch run: a probe of 12 bytes).
  **Gate A (2026-12-03, "I approve all"):** as previewed, with the narrow hook; the two faults join the list as BD-76
  and BD-77, decided later. The changes F5, F6 and F7 go on this branch in this order, and each re-records what it
  moves, as one statistics commit of its own in the chain; the values go to the maintainer before the re-record.
  **The chain on this branch (2026-12-03).** F5 `22eecc31b9`, F6 `41d1cc1585` and F7 `2f6fde1eee`, each measured in
  the image of the CI against the values of the commit before it: F5 moves 1 fingerprint run and 1 statistical test
  (`arptest2`, timeouts 5 to 0); F6 moves 36 fingerprint runs of 24 configurations and 24 statistical tests (timeouts
  21 to 27); F7 moves 2 fingerprint runs and 2 statistical tests, `arptest` (1 to 0) and `nclients` `filetransfer` (9
  to 8). In the chain F7 no longer moves `flatnet`, whose timeouts F6 removes first. Together: 25 statistical tests,
  and their timeouts go from 27 to 26. **The re-record (2026-12-03, "I approve").** Each change records what it moves:
  F5 `bcfbbb57d0` with the statistics `bfeba268`, F6 `9d22ee26c4` with `8837678d`, F7 `829e0fcb92` with `7813b3b1`,
  one statistics commit for each change on the master of the statistics `5817e19f`. **The gates pass** at the code of
  `7c540ff80d`, in the image of the CI: the attribution of the three commits (each run proves its attribution: 1 + 3, 24
  + 36 and 2 + 2 statistical and fingerprint tests); fingerprints 1846 PASS and 1 expected ERROR; the statistical tests
  934 PASS and 11 expected SKIP; the TCP module tests 386 PASS; the TCP protocol tests 425 PASS and the 1 expected FAIL.
  **F7 on F5 (2026-12-04).** With F6 kept back, F7 goes on F5 directly (its code is the same) and records again
  against the values of F5 (statistics `bfeba268`). It moves 2 fingerprint runs and 2 statistical tests: `arptest`
  (the same values as in the chain with F6; timeouts 1 to 0) and `flatnet` (timeouts 2 to 0: the clients `cli[0]` and
  `cli[1]` lose their last segment with data and FIN, and the probe at 0.98 s and 0.99 s repairs it in place of the
  timeouts at 2.15 s and 2.16 s; in the chain F6 had removed them first). `nclients` `filetransfer` no longer moves.
  **The re-record (2026-12-04, "yes").** F7 records the statistics `a7bb2149` on `bfeba268`. **The gates pass** in
  the image of the CI at the code of the branch: the attribution of F5 and F7 (1 + 3 and 2 + 2 statistical and
  fingerprint tests); fingerprints 1846 PASS and 1 expected ERROR; the statistical tests 934 PASS and 11 expected SKIP;
  the TCP module tests 386 PASS; the TCP protocol tests 424 PASS and the 1 expected FAIL; the 306 packetdrill wrappers
  303 PASS and the 3 expected FAIL. After the rebase onto master `545294c38a` (one change of IEEE 802.11 that moves no
  baseline) the fingerprints and the statistical tests give the same counts. **Gate B (2026-12-04, "yes"):** F5 and F7
  land in one pull request; F6 lands later. On the branch: F5 `b729f87240`, F7 `57c4ab5ed9`. **Landed (2026-12-04)**
  through #1577: F5 `8d13c60882` and F7 `0c838651b8` on master `d03b178c89`; the statistics `852a8731` and `97690fa6`
  on the master of the statistics, with the mark `9cff6e9c`.
- [x] **Step 3. F2, the repair of BD-19 and BD-20,** as gate A decided: the preview `preview/f2` (part 1, the parameter;
  part 2, the default `"rfc"`) on top of F5, F6 and F7, measured again. **Measured on master `670b6d3908` (2026-12-06).**
  The preview is rebased with no conflict. Part 1 moves nothing: the 1137 release fingerprint runs give 1136 PASS and
  the 1 expected ERROR, and the statistical probe 934 PASS, 8 expected SKIP, 0 unexpected. Part 2 moves 14 fingerprint
  runs and 13 statistical tests (the first preview: 13 runs with 37 values and 25 tests; F5, F6 and F7 took away the
  rest, chiefly the new data that went out before a recovery). The bytes that the applications of the moved runs
  receive change by +0.08 % to +0.78 % or not at all; the timeouts in these runs go from 8 to 9, in `nclients` from 6 to
  7: the timing shifts after the first timeouts, `cli[1]` `conn-24` resends a segment at a second recovery at 2.256 s
  with nothing else in flight, waits for its timeout at 3.237 s (no probe runs in a recovery), and that retransmission
  waits for the doubled timeout at 5.237 s. In debug, the 386 TCP module tests pass, the TCP protocol tests give 432
  PASS and the 1 known FAIL, and the packetdrill wrappers 303 PASS and the 3 expected FAIL, after one test change:
  `Rfc6937PrrQuotaInSegments` (BD-78) sets `bytesInFlightRule = "linux"`, because with the count of the RFCs only
  Limited Transmit sends before its recovery, ssthresh is 5500, and the quota of PRR at its key ACK is exactly the one
  segment sent (the trace shows that PRR acts correctly). The first update of the statistics of part 2 was killed after
  236 of 944 tests for lack of memory; it ran again with 12 workers. **The re-record (2026-12-06, "I approve").** On the
  branch: part 1 `5336c633f8` (`tcp: add:`, moves nothing) and part 2 `c5325d4448` (`tcp: change:`, the 40 fingerprint
  entries of the 14 runs and the pin of the statistics `5fecda2a` on `44ee8000`). `check-commits.sh` and
  `check-baselines.sh` pass. **The gates pass (2026-12-06)** at `7a75b89ce0`, in the image of the CI:
  `baseline_attribution.py run` passes for part 2 (13 statistical and 14 fingerprint tests at its parent and at it);
  the 1137 release fingerprint runs give 1136 PASS and the 1 expected ERROR; the statistical probe gives 934 PASS and 8
  expected SKIP, 0 unexpected; in debug, the 386 TCP module tests pass, the TCP protocol tests give 433 PASS and the 1
  known FAIL, and the 306 packetdrill wrappers 303 PASS and the 3 expected FAIL, as master. **Gate B (2026-12-06, "I
  approve"):** the two parts of F2 land in one pull request. On the branch: part 1 `5336c633f8`, part 2 `c5325d4448`.
  **Landed (2026-12-06)** through #1597: part 1 `996a64bc51` and part 2 `9a98581261` on master `f3fad51f97`; the
  statistics `5fecda2a` on the master of the statistics, with the mark `77bf242f`.
- [x] **Step 4. F4: the comparison of `opp_repl` with `inf` and `nan`** (repository `opp_repl`). Landed on 2026-12-02,
  with the approval of the maintainer ("yes"): `642ede3` on `main` and on `github_ci`, the branch that the CI of INET
  installs (each workflow reads its head with `git ls-remote`, for example `chart-test-map.yml:161`), as one
  fast-forward from `a42b288`; and `1266b33` on `opp_ci`, a cherry-pick with one line added by hand to the list of the
  self tests in `opp_repl/main.py`. A row that goes to or from `inf` is a difference with an infinite error; the
  largest difference never raises; the side of a row comes from the merge, so a `nan` value is a value; a row with a
  `NaN` error is never below the threshold. 21 new self tests (16 fail before); the self test passes on `main` (272)
  and on `opp_ci` (133). Report: `runs/f4/report.md` of `evidence/defect-repairs-follow-up/`.
- **Step 5. F3: the re-record after the repair of `NeumaierSum`.** Deferred (the maintainer, 2026-12-02); it
  also waits for the OMNeT++ developers. The fault is reported to them as omnetpp/omnetpp#1545 (2026-12-03, by `levy`, at
  the request of the maintainer; the private `omnetpp-dev` has no issues), with a reproduction and a tested sketch of a
  repair (`runs/f3/neumaier-issue.md` of `evidence/defect-repairs-follow-up/`). Not done in this plan (the
  maintainer, 2026-12-08): its facts are in section 6 of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).
- [x] **Step 5a. F8: the open entries of TCP.** The maintainer, 2026-12-06, after F2 landed ("yes" to: the open TCP
  entries join this plan as new steps, first an analysis that ranks them by the timeouts that they cause in the stored
  runs, and the two candidate entries of the preview of F6 join the list). The entries: BD-74 (an ACK that moves
  SND.UNA with new SACK information is no duplicate ACK), BD-76 (Karn's rule at a fast retransmit and at a probe),
  BD-77 (the probe takes snd_mss), BD-79 (the restart after an idle period with data outstanding), BD-81 (the 1-ms
  step of the minimum RTT), BD-82 (no new recovery at the ACK that ends a recovery), BD-83 (PRR gets no count of the
  newly lost data), and the new BD-84 (a go-back retransmission that RACK marks lost again waits for the next timeout)
  and BD-85 (no tail loss probe after the ACK that ends a recovery). The analysis, on master `f3fad51f97`: the first
  cause of each retransmission timeout of the stored TCP runs; for each entry, the timeouts that it causes; a scratch
  repair where it is small, measured over the stored runs; a report that ranks the entries and proposes the changes
  and their order. Then gate A of each change, in the order that the maintainer decides. **The analysis (2026-12-07,
  `runs/f8/report.md` of `evidence/defect-repairs-follow-up/`).** The 105 live stored TCP runs give 407 timeouts in
  debug on master, each run as its stored file (393 stored; 14 more in 3 BGP runs that record no vectors); 350 of them
  are `TcpNoCongestionControl` by its design, and most of the rest are legitimate (links down, radio outages, a crash
  of the peer, a lost retransmission with nothing after it). First causes: BD-81 1 (`arptest`), BD-85 1 (`nclients`),
  a new gap N2 2 (`tcpwindowscale`, a fast retransmit restarts no retransmission timer); the other entries and BD-53 0.
  Scratch repairs, each alone, over the 105 runs: BD-85 405 (no run worse); BD-81 408 in the form of Linux, 406 in a
  narrow form; BD-85 with the narrow BD-81 404; BD-83, BD-77, BD-79 and BD-76 407 (9, 3, 1 and 0 runs moved); BD-74 406
  (11 moved); BD-84 407 (0 moved). The sentence of BD-84 about Linux is partly wrong: in its Loss state Linux resends the
  segments marked lost, and a lost retransmission takes it to Recovery. A second new gap, N1: the reordering timer of
  RACK in a recovery sends by a stale pipe. Proposed order: BD-85; BD-81; BD-83, BD-77, BD-79 and BD-76 as one set of
  small commits; BD-74; BD-82, BD-84, N1 and N2 stay open. Gate A of F8 is asked with 7 questions. **Gate A of F8
  (2026-12-07, "yes I approve", with the recommended answers).** (1) BD-85: the probe is armed at the ACK that ends a
  recovery, by RFC 8985 section 7.2 with its condition of no SACKed segments, with no parameter. (2) BD-81: the form of
  Linux, one RACK.min_RTT from the send times, a global minimum; the windowed filter of Linux is a new entry, BD-88. (3)
  BD-83 (which cites RFC 9937), BD-77, BD-79 and BD-76 are small commits with no parameters; BD-76 moves no stored
  result, so it gets a protocol test and no re-record. (4) BD-74 is repaired: steps (1) to (3) of RFC 6675 for an ACK
  that moves SND.UNA with new SACK information. (5) BD-82 stays open until BD-85 lands. (6) BD-84 stays open, and its
  sentence about Linux is corrected. (7) N1 and N2 join the list as BD-86 and BD-87, decided later;
  `TcpNoCongestionControl` stays as it is. The order: BD-85, BD-81, the set of BD-83, BD-77, BD-79 and BD-76, then
  BD-74. Each change gets its preview, its measurement in the image of the CI, the re-record question and gate B.
  **The previews (2026-12-07, `runs/f8/preview-report.md`).** `preview/f8-v1` in the worktree `inet-cpp-f8`, from
  master `f3fad51f97`: BD-85 `9ae618d156`, BD-81 `55878a0ba1`, BD-83 `6e239ac0fe`, BD-77 `b112e9efb0`, BD-79
  `ab0286e45f`, BD-76 `35038af44b`, BD-74 `12a7cf0a04`; each with a protocol test that fails before and passes after,
  a reviewer document and a release note; new expectations of `tcp_sack_old_ack_1` (BD-83) and `tcp_pmtud_restore_1`
  (BD-76). At each commit the protocol tests give the 1 known FAIL, the module tests the 10 known FAIL, and the
  packetdrill wrappers 303 PASS and 3 expected FAIL. Timeouts of the 105 stored TCP runs (debug) after each commit:
  master 407, BD-85 405, BD-81 406, BD-83 406, BD-77 407, BD-79 407, BD-76 407, BD-74 418. After the first six commits
  `arptest` has 1 timeout less and `nclients` 2 less; the three `bulktransfer` runs have 1 more each, by a change of
  trajectory (BD-81) and by BD-53 (BD-77). BD-74 has a question of design that gate A did not settle: how the data that
  step (3) sends counts in FlightSize. In the reading (b) of the chain (only the data beyond cwnd is Limited Transmit)
  it adds 11 timeouts, most of them by BD-53 and by losses at the bottleneck; in the reading (a) (all of that data is
  Limited Transmit) the total stays 407, but ssthresh falls below master and below Linux, and two tests need new
  scenarios. The question goes to the maintainer. **The maintainer (2026-12-07): "I agree with your recommendation.
  Correctness is more important than reducing number of TOs, so we should think about the remaining BDs."** BD-74 is
  kept back; the six commits BD-85 to BD-76 go on as one set (their baselines, the re-record question, the gates and
  gate B). The remaining entries (BD-74, BD-82, BD-84, BD-86, BD-87, BD-88, BD-53, and the possible defect of the MSS
  after a PMTUD restore) are reviewed again by their correctness against the RFCs and Linux, not by the timeouts that
  they remove; the timeouts are an effect to explain at the re-record. **The correctness review (2026-12-07,
  `runs/f8/correctness-review.md`).** By the RFC texts and the sources of Linux v7.0.14: INET breaks an RFC in BD-87
  (RFC 6298 section 5 MUST: no retransmission less than one RTO after the previous one; a fast retransmit does not
  restart the timer), BD-86 (the pipe of RFC 6675 and RFC 9937 at the reordering timer), BD-53 with BD-54 and a new
  finding N3 (RFC 2018 section 4 SHOULD: SACK blocks on all ACKs while holes stay; RFC 6675 section 2: a DupAck even
  with data, DupAcks reset only at a cumulative ACK), BD-74 in the mode DupThresh only (RFC 6675 section 5 MUST; with
  RACK, RFC 8985 section 9.2 excludes RFC 6675, and INET follows RFC 5681), BD-82 (RFC 5681 section 4.3 MUST: lower
  twice for losses in two windows), BD-84 (RFC 6675 section 5.1 SHOULD fill the holes after an RTO; RFC 5681 section
  4.3) and BD-88 (RFC 8985 section 6.2 SHOULD: a windowed filter). The MSS after a PMTUD restore breaks no RFC; it is an
  internal ordering fault. For BD-74 the reading (b) is correct by RFC 5681 section 3.2; limited to DupThresh, it moves
  no stored run. Proposed order: BD-87, BD-86, BD-53 with BD-54 and N3, BD-74, BD-82, BD-84, BD-88, the PMTUD restore;
  no parameter except the window of BD-88 (Tcp 300 s, LegacyTcp infinite). Gate A of these entries is asked with 10
  questions. **The second gate A of F8 (2026-12-07, "yes, I approve", with the recommended answers).** BD-74 only in
  the mode DupThresh, with the reading (b) at each step (3); BD-87 with no parameter, in all flavours; BD-53, BD-54 and
  N3 in one change, with no parameter, LegacyTcp included (BD-53 and BD-54 join F8; N3 is a part of BD-54); BD-82 in
  the form of Linux; BD-84: the marked holes first in both modes, and with RACK a lost retransmission or a mark of the
  timer starts a fast recovery, DupThresh keeps the block of RFC 6675 section 5.1; BD-86: the pipe again, and a send only
  when the timer marked a loss; BD-88: a windowed filter with a parameter for the window (Tcp 300 s, LegacyTcp
  infinite), without the skip of delayed ACKs for now; the MSS after a PMTUD restore is the new entry BD-89, of low
  priority, with no parameter. The order: BD-87, BD-86, BD-53 with BD-54 and N3, BD-74, BD-82, BD-84, BD-88, BD-89;
  each one commit with a protocol test, after the set of six. **The re-record of the set of six (2026-12-07, "yes").**
  INET master moved to `fd23bd1dc2` (IEEE 802.11 repairs), so the branch was rebased first. The chain measure in the
  image of the CI (12 workers): fingerprint runs that move 3, 16, 8, 3, 1 and 0, statistics files 3, 15, 9, 3, 1 and 0
  (BD-85, BD-81, BD-83, BD-77, BD-79, BD-76); the timeouts in these files: `nclients` 7 to 5 (BD-85), `arptest` 1 to 0
  and `bulktransfer` 2a and 2b 0 to 1 (BD-81, a change of timing), `bulktransfer` `inet__inet` 0 to 1 (BD-77, by
  BD-53); the moved runs receive -0.42 % to +0.63 % more bytes or the same. The five commits that move results record
  them: BD-85 `0b72a26806`, BD-81 `0324509d99`, BD-83 `89b04fc092`, BD-77 `fe1852a781`, BD-79 `b1b53237b0`, with the
  statistics `4621ca68`, `b1b5540f`, `0cf629aa`, `935e382b` and `15d294f6` on `9ee62191`; BD-76 `b17f949fb2` moves
  nothing. `check-commits.sh` and `check-baselines.sh` pass. Next: the gates, then gate B. **The gates (2026-12-07)**,
  in the image of the CI, after a rebase onto master `b52cd46add` (build and plan files only): `baseline_attribution.py
  run` passes for the five commits; the 1137 release fingerprint runs give 1136 PASS and the 1 expected ERROR; the
  statistical probe 934 PASS and 8 expected SKIP, 0 unexpected; the TCP protocol tests 439 PASS and the 1 known FAIL;
  the packetdrill wrappers 303 PASS and the 3 expected FAIL. The TCP module tests first gave 3 unexpected FAIL:
  `tcp_stresstest_2`, `tcp_stresstest_3` and `tcp_stresstest_msgq_1` end at other times with the same bytes. They pass
  in the image of the CI on master, and the local runs of the previews count them as known failures, so the previews
  did not show it. A run at each commit found the cause in BD-76: an ACK of a retransmitted segment no longer collapses
  the backed-off timeout (RFC 6298 section 5), and in `tcp_stresstest_msgq_1`, which has no timestamps and delays 20 %
  of the segments, a series of retransmissions backs the timeout off to 157 s, so the run ends at 291.342 s in place of
  106.345 s. The commit of BD-76 (`2370b20e6b`) now carries their expectations and the reason, and the 386 TCP module
  tests pass. **Gate B of the set of six (2026-12-07, "I approve"):** the six land in one pull request. On the branch:
  BD-85 `84884f6171`, BD-81 `2b42494b35`, BD-83 `32b6331682`, BD-77 `5679d8e9c4`, BD-79 `ec1ade3fb1`, BD-76
  `2370b20e6b`. The eight other changes of F8 follow. **Landed (2026-12-07)** through #1606: BD-85 `eb10bf6569`, BD-81
  `0b65540090`, BD-83 `7d6135142b`, BD-77 `b4af8858ad`, BD-79 `fb1d4fb68c` and BD-76 `6c7bd465d7` on master
  `ca870febb6`; the statistics `4621ca68`, `b1b5540f`, `0cf629aa`, `935e382b` and `15d294f6` on the master of the
  statistics, with the mark `ba1da5d0`. **The previews of the eight (2026-12-08,
  `runs/f8/preview2-report.md`).** `preview/f8-v2` in the worktree `inet-cpp-f8` on the six: BD-87 `2ba9d2f063`, BD-86
  `48113a56d6`, BD-53 with BD-54 and N3 `471d9b4f38`, BD-74 `5f76d86b71`, BD-82 `c663edcc01`, BD-84 `59484e1079`, BD-88
  `96b7f5bcf4` (the parameter `rackMinRttWindow`, 300 s; `-1s` for no window in LegacyTcp), BD-89 `23e11c29ae`; each
  with a protocol test that fails before and passes after. Timeouts of the 105 stored TCP runs (debug) after each
  commit: 407, 407, 404, 408, 415, 409, 409, 409, 409; the new timeouts are losses with nothing behind them, a link that
  is down, or a budget of PRR below one segment (a candidate entry N4: the slow-start reduction bound of PRR counts bytes,
  Linux packets). The protocol tests give only the known failure, the packetdrill wrappers 303 PASS and the 3 expected
  FAIL. BD-87 and BD-53 change the output of stress tests that pass in the image of the CI; their exact expectations come
  from runs in that image. The commit of BD-74 has 193 source lines, so it is split into three (PR-SPLIT-PREPARE): a
  move-only refactor, the reading (b) at each step (3), and the duplicate ACK of DupThresh. Three questions go to the
  maintainer: the reading (b) in both modes or only in DupThresh (the agent: only in DupThresh, so that the RACK runs do
  not move; the assistant, by the principle of correctness: both modes, because RFC 5681 section 3.2 defines FlightSize
  for each mode), part 1 of BD-84, and N4. **The maintainer (2026-12-08, "I approve"):** the reading (b) at each step
  (3) in both modes; part 1 of BD-84 stays; N4 joins the list as BD-90, analysed later. The eight are rebased onto
  master `ca870febb6` (after #1606), with the commit of BD-74 split into three (a move-only refactor, the reading (b),
  the duplicate ACK of DupThresh); then their baselines are measured in the image of the CI. **A fault of the commit of
  BD-53, corrected (2026-12-08).** The first chain measure of the ten commits moved 18 runs of the fingerprints at BD-53
  only in `~tND`, among them the six runs of `examples/ethernet/vlan` with no loss. The cause: `hasSacksToSend()` asked
  for any data in the receive queue (`getQueueLength() > 0`) in place of data behind a hole. A data segment that also
  acknowledges data lets new segments leave before the application takes the data, so each such segment lost the two NOP
  options before the timestamp option, with no SACK option in their place. Now it asks `hasOutOfOrderData()`. The guard
  `Rfc2018NoSackWithoutHole.test` fails with the old question (0.220 s) and passes before and after the commit. The branch
  is rebased onto master `966bec217b`, and the measure runs again from BD-53 on. *A candidate entry (N5), found by reading
  and not measured:* the same question stands on master in `TcpConnection::processSegment1stThru8th()`
  (`TcpConnectionRcvSegment.cc:962`): with `autoRead = false`, an in-order segment sets `snd_sack` and `ack_now` while the
  application did not read the data before it, so the receiver sends an ACK at once, and the delayed ACK does not work.
  **The re-record of the second set (2026-12-08, "I approve").** INET master moved to `1c7815c23f` (the speed tests
  and a nightly build), so the branch was rebased first. The chain measures in the image of the CI (12 workers), in
  the order BD-87, BD-86, BD-53 with BD-54, the refactor, BD-74 (b), BD-74 (DupThresh), BD-82, BD-84, BD-88, BD-89:
  fingerprint runs that move 3, 4, 11, 0, 9, 0, 14, 0, 0 and 1, statistics files 1, 4, 45, 0, 8, 0, 14, 0, 0 and 1.
  With the correction, the 18 runs that moved only in `~tND` at BD-53 no longer move; 34 of its 45 files change only
  in the vector of `dupAcks` (N3) and by rounding. The timeouts in these files: 2 to 2, 8 to 5, 17 to 21, 9 to 16, 18
  to 12, and 0 to 0; from master to the end of the set `bulktransfer` and `nclients` keep their counts (1 each, and
  5), and `tcp_ppp_reconnect` goes from 2 to 4. Its received bytes fall by 7.07 % (5.80 % at BD-53, 1.35 % at BD-82):
  until 2.1 s the client has 1.0 % fewer bytes at BD-53; then the script of the example slows the link of the client to 1 Mbps, the
  upload ends at 3.247 s in place of 2.905 s, and the script cuts the link at 3.3 s. The six commits that move results
  record them: BD-87 `56a494de16`, BD-86 `f9d6825394`, BD-53 `599d680a26`, BD-74 (b) `5e74114fa1`, BD-82 `f0762b703c`,
  BD-89 `50f09e1a23`, with the statistics `3d3171b8`, `fbca2898`, `f14113db`, `4c2727a7`, `78d32795` and `4cea2696` on
  `109521a3`; the refactor `c57e5f2f49`, BD-74 (DupThresh) `c1e2d985e6`, BD-84 `c4dc5517b5` and BD-88 `9cd3e4bb5a`
  move nothing. `check-commits.sh` and `check-baselines.sh` pass. Next: the gates, then gate B. **The gates of the
  second set (2026-12-08)**, in the image of the CI on master `1c7815c23f`: `baseline_attribution.py run` passes for
  the six commits; the 1137 release fingerprint runs give 1136 PASS and the 1 expected ERROR; the statistical probe
  934 PASS and 8 expected SKIP, 0 unexpected; the TCP module tests 386 PASS, the stress tests among them; the TCP
  protocol tests 453 PASS and the 1 known FAIL; the packetdrill wrappers 303 PASS and the 3 expected FAIL.
  **Gate B of the second set (2026-12-08, "I approve"):** the ten commits land in one pull request, after a rebase
  onto master `2b4a9dae13` (plan files, and the limit of 3 % of the speed tests; the 222 speed tests pass in the image
  of the CI). On the branch: BD-87 `b4f0dd6317`, BD-86 `81c3eecb2d`, BD-53 and BD-54 `d930dc6c4e`, the refactor
  `f8c3ed0648`, BD-74 (b) `4de8f8e03e`, BD-74 (DupThresh) `808352b0fa`, BD-82 `d83a9c4de4`, BD-84 `d2d50ad82f`, BD-88
  `e39fb46173`, BD-89 `7ff271c4ab`.
  **Landed (2026-12-08)** through #1616: BD-87 `b27735d894`, BD-86 `de138239d9`, BD-53 and BD-54 `6e88348001`, the
  refactor `c55b25aef4`, BD-74 (b) `0c03260fc2`, BD-74 (DupThresh) `72d5d45d3d`, BD-82 `07d2386061`, BD-84
  `bfa9a66153`, BD-88 `b2a8f37cf7` and BD-89 `790c37a2ec` on master `a60e52cfd3`; the statistics `3d3171b8`,
  `fbca2898`, `f14113db`, `4c2727a7`, `78d32795` and `4cea2696` on the master of the statistics, with the mark
  `33258e02`. All entries of F8 are repaired. BD-90 and the candidate N5 are open, and F1 and F3 stay deferred.
- [x] **Step 5b. F9: BD-91, and the analysis of BD-90.** The maintainer, 2026-12-08, after the second set of F8 landed
  ("yes" to: N5 joins the list as BD-91 with its gate A, together with the analysis of BD-90, as the last part of TCP
  before the close). BD-91 gets a preview with a protocol test and its measure; BD-90 gets an analysis against RFC
  9937 and Linux, and the maintainer then decides whether it needs a repair or closes as no defect. The probe of N5
  (`runs/n5`, debug, master `a60e52cfd3`): for 20000 bytes in 21 segments, with delayed ACKs and no loss, the receiver
  sends 20 ACKs with `autoRead = false` and 11 with `autoRead = true`.
  **The analysis and the previews (2026-12-08, `runs/f9`).** BD-90 is a wrong size and not the unit of PRR: step (C)
  and the sender SWS avoidance compare with a segment without its SACK option. The trace of `bulktransfer` also shows
  two gaps of the second set of F8: BD-92, the timer of BD-87 does not restart while a probe timer is pending, and
  BD-93, new data at an out-of-order arrival has no SACK block. The previews on `preview/f9`: BD-91 `2f70ef3734`,
  BD-92 `2393f4997a`, BD-90 `f2ab57b5c7`, BD-93 `e176b22df1`, each with a protocol test that fails before it and
  passes after it. The measure in the image of the CI: fingerprint runs 2, 8, 11 and 11, statistics files 2, 5, 11 and
  11, timeouts in these files 0 to 0, 16 to 17, 7 to 4 and 4 to 7. The new timeouts are losses with nothing behind
  them: in `nclients` a retransmission and the three segments after it, in `bulktransfer` `inet__inet` the
  retransmission and the last segment. The 386 TCP module tests, the protocol tests and the packetdrill wrappers give
  no new failure; three protocol tests of the SWS avoidance set `delayedAcksEnabled = false` for their receiver.
  **Gate A of F9 (2026-12-08, "I approve"):** the four repairs in the order BD-91, BD-92, BD-90, BD-93, each one
  commit with no parameter, for `Tcp`, `LinuxTcp` and `LegacyTcp`; BD-92 and BD-93 join the list. Next: the commits
  with their documents, and the re-record.
  **The re-record of F9 (2026-12-08, "yse").** Master did not move since the measure of the previews, and the code and
  the tests of the commits equal the previews, so their values are exact. The four commits record them: BD-91
  `a2ff01d5ab`, BD-92 `072f145490`, BD-90 `9e5911529b`, BD-93 `cea41f1725`, with the statistics `f8eac0d4`,
  `29778c0a`, `3c47bae7` and `474937f6` on `33258e02`. From master to the end of F9 the timeouts of `nclients` go from
  5 to 6, and the `bulktransfer` runs keep 1 each; the received bytes of `bulktransfer` fall by 1.05 % to 1.20 %, and
  those of `tcp_ppp_reconnect` by 0.12 %. `check-commits.sh` and `check-baselines.sh` pass. Next: the gates, then gate
  B.
  **The gates of F9 (2026-12-08)**, in the image of the CI on master `a60e52cfd3`: `baseline_attribution.py run`
  passes for the four commits; the 1137 release fingerprint runs give 1136 PASS and the 1 expected ERROR; the
  statistical probe 934 PASS and 8 expected SKIP, 0 unexpected; the TCP module tests 386 PASS; the TCP protocol tests
  458 PASS and the 1 known FAIL; the packetdrill wrappers 303 PASS and the 3 expected FAIL; the 222 speed tests PASS
  with the limit of 3 %.
  **Gate B of F9 (2026-12-08, "I approve"):** the four commits land in one pull request. On the branch: BD-91
  `a2ff01d5ab`, BD-92 `072f145490`, BD-90 `9e5911529b`, BD-93 `cea41f1725`.
  **Landed (2026-12-08)** through #1618: BD-91 `c5f6c3ac45`, BD-92 `3921931951`, BD-90 `6b56624584` and BD-93
  `d204897a1a` on master `38316ef6ea`; the statistics `f8eac0d4`, `29778c0a`, `3c47bae7` and `474937f6` on the master
  of the statistics, with the mark `16a7ff9f`. All entries of TCP in this plan are repaired; F1 and F3 stay deferred.
- [x] **Step 6. Close.** The summary at the top of this plan, and the move to `plan/done/` (2026-12-08).

## 7. Verification

The image of the CI (Ubuntu 26.04, clang 21) measures the fingerprints, the module and protocol tests of TCP, and the
statistical tests of each change, as in the closed plan; the attribution run proves each re-record. A statistical probe
runs with 12 workers, because the full probe stopped three times at about 20 GB on 2026-12-02.

The TCP protocol gate also runs the 306 packetdrill wrappers (`tests/protocol/tcp/packetdrill` and
`tests/protocol/tcp/linux`) with inet-gpl, as the job "Test: protocol" of the CI does (from 2026-12-04; script
`runs/packetdrill-in-ci-image.sh`). Before that day the local gates ran without inet-gpl, so the wrappers skipped there;
the merge queue ran them at each landing of the closed plan (the run of #1562: 303 PASS and 3 expected FAIL). On
2026-12-04 master `41a78d8be2` and the chain F5, F6, F7 (`523224a999`) both give 303 PASS and the same 3 expected FAIL.

## 8. Risks, assumptions and questions for the approval

1. *The order.* F1 and F3 are deferred. The analysis of F2 first, then the repair of F2, then F4 (recommended: F2 is
   the larger part and needs the decisions of the maintainer; F4 is small and can run beside it).
2. *The deferred changes and the close.* The plan stays open with F1 and F3 as deferred steps, and the maintainer says
   when each starts (recommended); or the plan closes after F2 and F4, and F1 and F3 go back to the list of the defects
   and to a later plan.
3. *F4 in this plan.* F4 changes another repository; this plan names it so that the work is not lost, and its gates are
   those of `opp_repl` (recommended); or F4 leaves this plan.
4. *Risk.* BD-19 and BD-20 can move many stored results, because the count of the bytes in flight sets the room to
   send of every connection; the analysis measures it before any design.

## 9. The live view in the editor

A workflow of this plan, with one step for each step of §6 (F1 and F3 marked deferred), in the tab "Workflow", and a
tab "Progress" with the state of each change and of each entry, which the assistant draws again at each change of
state. The table of the defects ("Defects") keeps the states of BD-19, BD-20 and BD-55, and the explorer "Defect
repairs" names both plans. The files of the view are outside git, in `evidence/defect-repairs-follow-up/` of the job
copy of the catch-up. The tabs "Workflow" and "Progress" of the closed plan are closed; its workflow stays in
`evidence/defect-repairs/workflow.pred`.
