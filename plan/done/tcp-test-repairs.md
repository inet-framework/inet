# Repair of the TCP tests after the black-box review

Status: **done**, 2026-12-19. All steps S0 to S10 are done; the report of S10 is
`audit/tcp-test-repairs/report.md`, and the model findings without a failing test are in
[tcp-model-findings.md](../pending/tcp-model-findings.md).
The plan follows `plan/done/tcp-test-review.md` (the review) and its report in
`audit/tcp-test-review/` of inet-master (`report.md`, `groups.md`, `findings.md`, `verdicts.csv`).

## 1. Problem and goal

The review examined the 860 TCP tests (all except packetdrill) against their sources. Only 395
tests guard the correct behavior. 465 tests have a finding: 49 WRONG (the test guards a defect),
207 WEAK, 52 SELF-REPORT, 14 MISLABEL, 97 CONFLICT, 39 OVERSPEC and 7 UNCLEAR. Also, 349 module
tests check `LegacyTcp`, which the user calls obsolete.

Goal: each of the 860 tests guards the correct TCP behavior of `Tcp`. A test that then fails on
the model shows a model defect; the plan lists it for a model repair and does not soften the test.

Not a goal: new tests for behavior that has no test, and the removal of `LegacyTcp` from `src/`
(it stays for the users who still need it, R6).

## 2. Facts (origin/master `781649630e`, 2026-12-09)

- The review used master `9222030454`. origin/master has one more commit, and that commit changes
  no TCP test and no TCP model file. So the 465 findings apply to the current master.
- The 65 groups of the report (`groups.md`) give the cause, the source line and the repair of
  each non-OK test. A `shared` group has one repair point; a `pattern` group needs one repair in
  each test.
- Module tests (`tests/module/tcp*.test`, 385): 308 include `tests/module/lib/defaults.ini`, which
  selects `LegacyTcp` (`defaults.ini:51`); 42 include `tests/module/lib/tcp-legacy.ini`, which
  also selects it; one of them selects `Tcp` before the include. So 349 tests run `LegacyTcp`.
  11 tests select `LinuxTcp`, and 24 select no type (the default of their network).
- The parameter, RFC and app tests do not select `LegacyTcp`. 66 parameter files name it only in
  the text of a value class ("off (false; LegacyTcp)").
- The defaults of `LegacyTcp.ned:30-52` and of `Tcp.ned` differ in 20 parameters:

  | Parameter | LegacyTcp | Tcp |
  |---|---|---|
  | `sackSupport`, `timestampSupport`, `windowScalingSupport` | false | true |
  | `delayedAcksEnabled` | false (`defaults.ini` sets true) | true |
  | `limitedTransmitEnabled` | false | true |
  | `advertisedWindow`, `mss` | 14 * mss, 536 (`defaults.ini` sets 16384, 1024) | 65535, -1 (auto) |
  | `initialWindow` | `"rfc2001"` | `"rfc3390"` |
  | `tcpAlgorithmClass` | `"TcpReno"` (`defaults.ini` sets it too) | `"TcpNewReno"` |
  | `cwndLimitedCongestionAvoidance` | false | true |
  | `bytesInFlightRule` | `"linux"` | `"rfc"` |
  | `hystartEnabled` (of `TcpCubic`) | true | false (`TcpCubic.ned:23`, `Tcp.ned:314`) |
  | `initialRto` | 3 s | 1 s |
  | `lossDetectionMode`, `rackMinRttWindow` | `"dupthresh"`, -1 s | `"rack"`, 300 s |
  | `prrEnabled`, `tlpEnabled` | false | true |
  | `pushLastBufferedSegment` | false | true |
  | `tcpEcnMode` | `"off"` | `"passive"` |
  | `pmtudEnabled` | false | true |

- With the `Tcp` defaults, each segment carries a timestamp option and each SYN carries SACK and
  window-scale options. So a full switch changes almost every pinned dump line of the 349 tests.
- The tester dump prints `MaxSegSize`, `WinScale` and `SackPermitted` without values
  (`tests/module/lib/PacketDump.cc:606-612`), and no sequence number for a pure ACK or a bare RST.
- `TcpTestClient` sends only `ByteCountChunk` payloads (`tests/module/lib/TcpTestClient.cc:453,
  468, 474`), so a test cannot see the order or the content of the delivered bytes.
- The module suite runs in debug mode only (`.github/workflows/module-tests.yml`): release builds
  drop the `EV` lines that `%contains` expects.
- Project rules that apply:
  - A failing test is a finding: do not revert, skip or soften it.
  - `%# expected-result: FAIL` is allowed only for an unimplemented feature, or for a defect whose
    repair a documented limitation blocks (`doc/project/guide/derive-tests-from-a-standard.md`,
    step 7). Any other failure stays a plain FAIL.
  - The required checks of master must be green for a landing.
  - A change to the model is a task that the user orders.
- The review tools in `/var/tmp/claude-tcp-test-review/tools/` (primer, adjudicator, packet and
  check scripts) can examine a changed test again. They cost about 9 k Opus tokens for each test
  (measured in the review: 80 to 250 k tokens for a run of 10 to 25 tests).

## 3. Design

### 3.1 Rules of the repair

1. **The source gives the expected value.** The order of the sources is the user's decision of
   2026-12-09:
   - D2-B: a default follows the current RFC. Where the RFC gives no answer or two RFCs disagree,
     the source that is more generally accepted (D3) decides. Linux decides under D4.
   - D2-A: an opt-in value may break an RFC rule if its NED comment names the rule. The test then
     checks the NED claim.
   - D3: for an algorithm without an RFC (Vegas), its paper; RFC 5681 for what the paper does not
     give.
   - D4: follow Linux if the model change is small; else document the INET difference in the NED
     or `.msg` comment and remove the Linux claim.
2. **A model output is only a candidate.** When a run gives a new dump line, the line enters a
   test only with its cause and its source. The black-box review then examines the test.
3. **A failing test stays.** A repaired test that fails on the model is a model finding. It gets
   `expected-result: FAIL` only if the feature is not implemented, with a comment that says so.
   A defect stays a plain FAIL; section 3.4 gives the way to land it.
4. **No model behavior change in a test stage.** A test stage changes tests, test libraries, ini
   files and NED or `.msg` comments. Model repairs are separate stages (S9) that the user orders.
5. **Each changed test gets a black-box re-review** with the review tools. The target verdict is
   OK. A test that fails on the model for a confirmed source reason also counts as done.

### 3.2 The module tests select Tcp (D1)

The user decided that the module tests do not check `LegacyTcp`. Two ways are possible:

- **A. Scenario base (recommended).** The module tests select `Tcp`. One base file (the new
  `defaults.ini`, which also replaces `tcp-legacy.ini`) sets only scenario values that every
  source allows. A value that breaks a MUST or a SHOULD takes the `Tcp` default.
  - Values that the rule lets stay: SACK, timestamps and window scaling off (optional features of
    RFC 2018 and RFC 7323); `initialWindow = "rfc2001"` (one segment is below the upper bound of
    RFC 5681 section 3.1); `TcpReno`, `mss = 1024`, `advertisedWindow = 16384`, delayed ACKs on.
  - Values that go to the `Tcp` default: `pushLastBufferedSegment` (RFC 9293 MUST-61),
    `bytesInFlightRule` (RFC 5681 MUST NOT, group `other-11`), `initialRto` (RFC 6298 (2.1)
    SHOULD 1 s).
  - Step S2a classifies the other values with a source line each: `limitedTransmitEnabled`,
    `cwndLimitedCongestionAvoidance`, `lossDetectionMode`, `rackMinRttWindow`, `prrEnabled`,
    `tlpEnabled`, `tcpEcnMode`, `pmtudEnabled`, `hystartEnabled`.
  - A test that needs a feature (SACK, ECN, timestamps) turns it on in its own ini, as now.
  - Effect: the dumps change only where a corrected value has an effect, for example `P` on the
    last buffered segment, earlier timeouts, and other sends after a partial ACK.
- **B. Full Tcp defaults.** The base file sets nothing. Almost every dump line changes (timestamp
  options), and many scenarios stop at another place (RACK, TLP, a larger initial window). Each of
  the 349 tests needs a new derivation and a re-review.

Method of the switch (step S2): classify the values (S2a); change the base file; run the module
suite; explain each changed dump line by one changed value (a cause table); add each new line with
its cause; examine each changed test with the review tools. A changed line without a cause is a
finding: examine it before any pin. If a test no longer reaches its case, set the needed value in
its own ini only if every source allows that value (the same rule as the base file).

### 3.3 Test tools

- **Dump values.** `PacketDump.cc` prints the MSS value, the window-scale shift, and the sequence
  number of a pure ACK and of a bare RST. This repairs `other-4` (5 tests) and the seq part of
  `tcp_ack_seq_1`. It changes many pinned lines, but only by the added values. A script makes
  this change in one commit, and a check proves that each changed line is the old line plus the
  new values. Do this before S2, so that S2 has one kind of change only.
- **Byte content.** `TcpTestClient` sends bytes with a known pattern, and the receiver checks the
  order and the content (`weak-13`, 4 stress tests).
- **Prefix match.** `opp_test` belongs to OMNeT++, so do not change it. Each test of `weak-10`
  ends its block with the next line or adds a `%not-contains` (step S5).

### 3.4 Landing

A test-only change that passes lands at the end of its stage. A repaired test that fails on the
model would make master red, and a red master blocks all landings. So a failing repaired test
stays on the branch and lands together with its model repair (S9). Until then, master keeps the
old test. A failing test lands as an expected FAIL only in the case of rule 3.

Each landing goes through a pull request when the user asks for it, with the INET commit rules
(reviewable commits, one group or a part of a large group in one commit).

### 3.5 Cost control

- Scripts do the mechanical work: the dump-format commit, the diff of each test after S2, the
  cause table, the packets of the re-review, the checks.
- Sonnet subagents do the mechanical edits and the runs. Opus does the source derivation, the
  classification of S2a and the re-review, because Sonnet missed 40 % of the findings in the
  review.
- Each stage first repairs a pilot of about 10 tests and measures the cost. The full re-review of
  about 700 changed tests needs about 6 M Opus tokens at the rate of the review.

## 4. Scope by stage

Each non-OK test of `verdicts.csv` is in one stage. A test can also change in another stage (for
example the re-pin of S2), and its re-review then covers both changes.

| Stage | Groups | Tests |
|---|---|---|
| S1 Test tools | `other-4`, `weak-13` | 9 |
| S2 Tcp for the module tests | `wrong-1`, `other-11`, and the re-pin of the 349 tests | 27 |
| S3 WRONG | `wrong-2` to `wrong-16` without `wrong-6` | 26 |
| S4 SELF-REPORT | `other-1` to `other-3` | 47 |
| S5 WEAK | `weak-1` to `weak-18` without `weak-13` | 203 |
| S6 CONFLICT | `other-9` to `other-22` without `other-11` | 90 |
| S7 MISLABEL and OVERSPEC | `other-5` to `other-8`, `other-23` to `other-28` | 53 |
| S8 UNCLEAR and Vegas | `other-29` to `other-31`, `wrong-6` | 10 |
| **All** | 65 groups | **465** |

## 5. Steps

Work folder: `/var/tmp/claude-tcp-test-review/` (the review tools). Worktree:
`/home/levy/workspace/inet-tcp-test-repairs` on the local branch `topic/tcp-test-repairs`.

The second session (from 2026-12-09) works on another machine, with other places:

- Worktree: `/home/projectured/workspace/inet-cpp-tcp-test-repairs`, branch `topic/tcp-test-repairs`.
- Work folder: `/var/tmp/projectured-tcp-test-review/`, a copy of the work folder. The paths of its
  `tools/` point into the copy. The report is in its `report/`, the RFC texts in
  `standards/RFC/`, and the Linux sources in `linux/src/`.
- Evidence outside git: `/home/projectured/workspace/tcp-test-repairs-evidence/`. It holds the
  backup of the tools and of the report, the logs of the runs, the scripts, and the view files of
  the editor (`workflow.pred`, `tests.pred`, `ide-session.jl`).

- [x] **S0 Setup.** Rebase `topic/tcp-test-review` onto origin/master; make the branch
  `topic/tcp-test-repairs` from it, with its worktree. Build INET in debug mode. Run the module
  suite (debug), the TCP protocol tests and the TCP unit tests, and record each result as the
  baseline. Copy the review tools to a backup folder on disk. (Sonnet subagent for the build and
  the runs.)
  - Done on 2026-12-09. The branch is on origin/master `1300ea6b5a`.
  - The runs use the OMNeT++ of the CI: the head of `omnetpp-6.x` (`58ffac80a2`), built with
    the configuration of `_scripts/github/configure-omnetpp.sh`. All INET features are on. The
    runs use opp_repl `693d245` (the head of `github_ci`). The OMNeT++ of the IDE is not usable:
    it prints extra lines and orders the events at equal times in another way.
  - The script `scripts/run-suites.sh <label>` of the evidence folder builds and runs the three
    suites.
  - Baseline: 855 module tests PASS. The TCP protocol tests give 458 PASS and 1 expected FAIL
    (`Rfc9293ChecksumDefault`). The 306 packetdrill wrappers skip, because no inet-gpl is built.
    161 unit tests PASS, and 16 of them are TCP tests.
- [x] **S1 Test tools.** The dump-format commit of 3.3 with its check; the byte content of
  `TcpTestClient`; then the repairs of `other-4` and `weak-13`. Re-review the 9 tests.
  - Done: `e8be85923a`, the dump format. Every segment prints its sequence range, by one rule,
    so a bare FIN gets it too, besides the pure ACK and the bare RST of R2. The options print as
    `MaxSegSize(<mss>)` and `WinScale(<shift>)`. The script `scripts/repin_dump_format.py` of
    the evidence folder re-pinned 1089 lines of 286 module tests from the new outputs. Its check
    proves that each changed line is the old line plus the new values. The one `%not-contains`
    line keeps its meaning, because it is still a substring.
  - Done: `359c5cfd55`, the byte content. `TcpTestClient` sends with
    `dataTransferMode = "bytestream"` a stream whose byte k is a fixed function of k, and a
    receiver with `checkContent` compares each byte. A sender without content gives 652855 of
    655360 wrong bytes, so the check finds a wrong stream.
  - Done: `30c525a062` (`weak-13`) and `3cb103fe3a` (`other-4`). All 9 tests pass, and all 855
    module tests pass.
  - The primer of the review tools (section 4.2 and 4.3 of the copy) describes the new dump and
    the content mode, so a re-review does not report the old format.
  - The first re-review (`s1-rereview`) gave 3 OK and 6 WEAK. The stress tests did not confirm the
    stimulus of the channel, `tcp_rcv_space_3` did not show the default buffer, and
    `tcp_rcv_wscale_1` had no upper bound on the window field. `4c8d43dda5` repairs the six:
    each stress test requires a data segment of the client with each stimulus that it sets, a
    STATUS before the transfer shows `skRcvbuf=131072`, and the window field must be 128 to 32768.
    A second re-review (`s1-rereview-2`, a new reviewer) examines the six.
  - The second re-review gave 4 OK (the stress tests), 1 WEAK and 1 UNCLEAR. WEAK:
    `tcp_rcv_wscale_1` passed a server that announces 10 but shifts by 1. `0102f4420f` requires
    the field 64 of the first offer (65536 >> 10). UNCLEAR: the old DRS value of
    `tcp_rcv_space_3`, which goes to S8; its claim lines are OK. A third re-review examines
    `tcp_rcv_wscale_1`.
  - Done on 2026-12-09. The third re-review gave OK. So 8 of the 9 tests are OK, and
    `tcp_rcv_space_3` waits for its DRS item of S8. No repaired test fails on the model.
  - The end runs (`runs/s1-end`) equal the S0 baseline: 855 module tests pass; the TCP protocol
    tests give 458 PASS, 1 expected FAIL and 306 skipped packetdrill wrappers; 161 unit tests
    pass.
  - The three re-reviews cost about 326 k Opus tokens for 9 tests, 16 test reviews in all.
  - Landed through #1636 on 2026-12-10, after the push gates (`runs/s1-gates`: both builds, the
    script checks, `Selected 0 of 3267` fingerprint tests) and a green CI. The merge queue put
    the series on 5 newer commits of master, so the commits of S1 on master are `b089034f80`
    (the dump format), `9a89c92fe8` (the byte content), `f294fb7a04` (`weak-13`), `ee216db3bf`
    (`other-4`), `103672541e` and `5e19a08f81` (the repairs of the re-reviews) and `e43aff7d91`
    (this plan). The hashes above are those of the branch before the landing; `git range-diff`
    shows the same patches.
  - S6 gets one more item: `tcp_icmp_frag_syn_2` announces `MaxSegSize(760)` after an ICMP
    error, as Linux, but RFC 1191 says PMTU discovery does not change the MSS option.
- [x] **S2 Tcp for the module tests.** After decision R1 (done on 2026-12-10; landed through #1639
  with the repair of F-g5-1, see S9):
  - S2a: classify each value of the base file with a source line (Opus).
  - S2b: change the base file, run the suite, make the cause table of each changed dump line.
  - S2c: pin the explained lines; examine each unexplained line; repair `wrong-1` and `other-11`.
  - S2d: re-review each changed test, with the cause table as known points.
  - S2a done (2026-12-10, `s2a-classification.md` of the evidence folder). The base keeps only SACK,
    timestamps and window scaling off (RFC 2018, RFC 7323: MAY), the initial window of one segment
    (RFC 5681 section 3.1: an upper bound), and the MSS and window of `defaults.ini`. Every other
    value is the `Tcp` default. One change to the preliminary list of 3.2: `TcpNewReno`, not
    `TcpReno`, because RFC 5681 section 4.3 RECOMMENDs a loss recovery that copes with multiple
    losses in a window, and the base has no SACK. The 42 tests of `tcp-legacy.ini` also get the
    delayed ACK (RFC 5681 section 4.2, SHOULD). The new file `tests/module/lib/tcp-scenario.ini`
    holds the base for `*.*_tcp` and `**.tcp`; `defaults.ini` includes it, and it replaces
    `tcp-legacy.ini`. The four host tests that set no MSS keep their 536 bytes in their own ini.
  - S2b done (`s2b-cause-table.md`). The new base changes 206 module tests. Runs with one value at
    a time, leave-one-out runs and runs of the old base with exactly the needed values show that
    each changed test comes from its set of values: the set reproduces the new output of 205 of 205
    tests, and each value of the set is necessary. The 206th test, `tcp_fastopen_server_sack_1`,
    needs its SACK, timestamps, window scaling and initial window in its own ini. The values:
    PSH 187 tests, initial RTO 62, delayed ACK 21, Limited Transmit 21, RACK 20, TLP 11, PRR 8,
    bytes in flight 7, NewReno 4, ECN 1. All tests of `wrong-1` and `other-11` are among them.
    67 of the 206 tests had the verdict OK, so S2d reviews them again too.
  - Correction of S2a (2026-12-10, in S2c): RFC 6298 (2.1) allows an initial RTO of 3 s ("A TCP
    implementation MAY still use this value", rfc6298.txt:126-128), and ECN is optional (RFC 3168
    section 6.1.1). So the base keeps `initialRto = 3s` and `tcpEcnMode = "off"`. The first try of
    the RTO move broke the timeline of many tests, whose scripted times assume 3 s.
  - S2c, the commits: step 0 selects `Tcp` with a base file of all old `LegacyTcp` values (no output
    change); PSH on the last buffered segment (150 tests, each changed line is the old line plus
    `P`; repairs `wrong-1`); the move of the initial RTO and ECN to the kept values (no output
    change). The other values (delayed ACK, Limited Transmit, bytes in flight, NewReno, RACK, TLP,
    PRR, and four that change nothing) move in one commit: they change 48 tests, most of them of
    the old `tcp-legacy.ini` group, whose tester scripts name segments by number. A script
    re-pins them, and five Opus agents, each in its own worktree, judge each test: its case, its
    description, the source of each new pin (brief: `s2c-agent-brief.md` of the evidence folder).
  - S2c result: 47 of the 48 pass. Many mechanical re-pins had lost the case of their test; the
    agents changed scripts, times and sizes, and seven tests set their subject in their own ini.
    Nine tests set a value that is not their subject (decision R7). `tcp_pmtud_restore_1` fails on
    purpose (model finding F-g5-1, list of S9); a weaker version that ends before the delayed ACK
    would be a softening, which the rules forbid, so by R3 S2 lands only with the repair of F-g5-1.
  - S2d done: a full re-review of the 49 tests of the last commit and a re-review of the flag `P`
    in the 130 tests that only the PSH changed (about 1.2 M Opus tokens). Every pinned `P` is
    right. Two pins of S2 had no unique source and are repaired (`tcp_sack_4` ends at A010;
    `tcp_dctcp_recovery_count_1` checks that A043 has no ECT), and a third review finds them right.
    The reviewers carried some earlier verdicts, because their packets gave the notes of the earlier
    verdicts, not the group causes; `runs/s2d-adjudication.md` corrects them. After that: `wrong-1`
    17 OK, 2 WEAK (`tcp_notsent_lowat_1`, `_2`), 1 CONFLICT (RST with ACK); `other-11` 5 OK, 2
    CONFLICT. New items for S6: the 2 ms of Linux in the probe timeout of TLP (five tests); the end
    of the DCTCP window at ACK == WindowEnd (two tests); PRR in bytes or packets
    (`tcp_fastopen_server_sack_1`); the Linux window rule of a duplicate ACK
    (`tcp_rcvbuf_shrink_3`); a SYN with all the queued data and no PSH (six Fast Open and SYN
    tests). For S4: `tcp_frto_1` shows its undo only in log lines.
  - End runs (`runs/s2-end`): 854 of 855 module tests pass (`tcp_pmtud_restore_1` fails on
    purpose); the TCP protocol and unit tests equal the S0 baseline. No module test selects
    `LegacyTcp`, so step 0 also removes the sentence of the comment of `LegacyTcp.ned` that said
    so (found at the repair of F-g5-1).
  - The repair of F-g5-1 (S9, decision R8) goes into the series before the commit that moves the
    other values: at that place, `defaults.ini` already turns the delayed ACK on, so its test
    `tcp_gapfill_ack_2` fails without the repair, and the next commit finds `tcp_pmtud_restore_1`
    repaired. All 856 module tests pass at the end of the series.
  - Landed through #1639 on 2026-12-10, after the push gates (`runs/s2-f-g5-1-gates` and
    `runs/s2-f-g5-1-statistical`: both builds, the script checks, 133 fingerprint runs and 104
    statistical tests of the change-based selection pass), the module tests at each commit
    (`runs/series-f-g5-1`), the 306 packetdrill wrappers in the image of the CI with inet-gpl
    `1381fb0` (`runs/s2-packetdrill`: 303 PASS, 3 expected FAIL, as on master) and a green CI.
    Before the push, the series moved onto master `c3f0cce368` (21 commits of IEEE 802.11 tests),
    and two commit messages lost the statement that `tcp_pmtud_restore_1` fails. On master the
    commits of S2 are `e6ede8db65` (step 0), `89d11c81ee` (PSH), `7cba075ee0` (initial RTO and
    ECN), `347c9394e4` (the repair of F-g5-1), `c119f329a8` (the other values), `5e67676e0c` (the
    repairs of the re-review) and the plan commits up to `9ad46731b0`.
- [x] **S3 WRONG.** 26 tests. The expected values come from the source lines of `groups.md`. Each
  test that then fails goes to the findings list of S9.
  - Started on 2026-12-10. The groups `wrong-2` to `wrong-16` (without `wrong-6`, which S8 owns)
    form four clusters: A, the ACK and the PSH (`wrong-2`, `wrong-7`, `wrong-8`; 6 module tests);
    B, congestion control (`wrong-3`, `wrong-13`, `wrong-14`, `wrong-16`; 7 tests); C, the window
    and the state (`wrong-4`, `wrong-9`, `wrong-15`; 6 tests); D, Linux claims and recovery
    (`wrong-5`, `wrong-10`, `wrong-11`, `wrong-12`; 7 tests). The pilot of 3.5 is A and C: one Opus
    agent for each cluster, in its own worktree, with the brief `s3-agent-brief.md` of the
    evidence folder. A test that fails on the model comes with its evidence for R4.
  - Pilot result (reports `runs/s3-a/report.md` and `runs/s3-c/report.md`; about 706 k Opus
    tokens for 12 tests and 2 new tests, 50 to 60 k for each test):
    - A: `tcp_adaptive_delack_3` passes, because the WRONG verdict does not hold (Linux leaves the
      quick-ACK mode when the free space is below half of the buffer, tcp_output.c:3348-3349);
      its description is corrected. Five tests fail: F-s3a-1, no change-triggered ACK of AccECN
      (rfc9768.txt:1553-1555; the four AccECN tests, small), and F-s3a-2, no PSH on a record that
      TCP_CORK held (Tcp.ned:529; `tcp_eor_1`, small).
    - C: F-s3c-1, no receiver SWS avoidance in the window paths that count truesize (MUST-39;
      three tests, small); F-s3c-2, `windowShrinkAllowed` shrinks without a window scale (the new
      `tcp_rcvbuf_shrink_4`, small); F-s3c-3, snd_max falls at a zero-window probe
      (`tcp_snd_max_2`, large, or a `.msg` comment); F-s3c-4, FIN_WAIT_1 only when the FIN leaves
      (the new `Rfc9293CloseWithQueuedData`, large). `tcp_rcvbuf_shrink_1` (window scale on) and
      `Rfc9293SackInClosing` (anchor on the FIN segment) keep their subjects and pass.
    - Lesson: a test that fails before it reaches its subject checks nothing of it. When the
      source rule is not the subject of the test, the test keeps its subject and a new test takes
      the rule (rule 6 of the brief). B and D then ran with this rule. Such a new test does not
      cover behavior that had no test, which section 1 leaves out of the plan: it takes a rule
      out of a WRONG test that checked that rule wrongly. S3 adds 8 such tests.
  - B and D (reports `runs/s3-b/report.md` and `runs/s3-d/report.md`; about 1.04 M tokens):
    - B: the four DCTCP tests, `tcp_tlp_6` and `TcpCubicCntClampTight` pass. `tcp_tlp_6` first
      set IW10, which breaks the MUST bound of RFC 5681 section 3.1; it now accepts the window of
      each source and checks the factor 0.7 against the window that it sent. Three fail:
      F-s3b-1, DCTCP alpha starts at 0 (new `Rfc8257AlphaStartsAtOne`, small); F-s3b-2,
      `Rfc5681LimitedTransmitBeyondWindow` leaves all data of RFC 6675 step (3) out of FlightSize
      (reading (a); the maintainer approved reading (b) for BD-74 on 2026-12-08, so the user
      decides it); F-s3b-3, CUBIC ssthresh from a cwnd above the flight (new
      `tcp_cubic_flight_size_1`, small in code, large in reach).
    - D: `tcp_mtu_probe_3` passes (the WRONG verdict does not hold), `tcp_sndbuf_limited_1`,
      `tcp_reordering_4` and `tcp_tlp_3` keep their subjects and pass. Under D4 each Linux claim
      of `wrong-5` needs a small model change, so the tests follow Linux and fail: F-s3d-1
      TCP_MAXSEG on an open connection, F-s3d-2 the start of the sndbuf-limited time (new
      `tcp_sndbuf_limited_2`, `_3`), F-s3d-3 STATUS backoff and probes, F-s3d-4 the zerocopy
      completion. F-s3d-5: a D-SACK without outstanding data raises the reordering degree (new
      `tcp_reordering_5`). The new `tcp_tlp_7` fails as item 2 of S9.
    - The test library prints `STATUS: cwnd=... ssthresh=...` and `STATUS: state=...` at the
      end of each STATUS block.
  - All suites on the combined state (`runs/s3-combined`): module 862 tests, 844 PASS, 18 FAIL;
    TCP protocol 767 tests, 457 PASS, 1 expected FAIL, 306 SKIP, 3 FAIL. The 21 failures are
    exactly the tests of the 15 findings. A passing test names no failing new test, because the
    failing tests stay on the branch.
  - Commits: the library, then the 10 commits of the passing repairs and this plan (they land at
    the end of S3), then one commit for each finding with its failing tests (they land with the
    model repair, R3).
  - The black-box re-review (three rounds, fresh Opus reviewers; `runs/s3-rereview-1.md`, the
    notes `runs/s3-round1-notes.tsv` and `runs/s3-round2-notes.tsv`, the results `s3r-*`,
    `s3r2-*` and `s3r3` in the folder `results` of the review data):
    - Round 1 (36 tests, about 756 k tokens): every WRONG point repaired; 15 OK. Points that held:
      a fault of the lead's merge of the two STATUS lines (`tcp_status_2`); comments of
      `TcpCommand.msg`, `TcpZerocopyTag.msg` and `Tcp.ned` that stated other rules (corrected;
      `windowShrinkAllowed` now names MUST-39 by D2-A); values that the sources leave free and
      the tests pinned (the halving floor and the ACKs at the free ECN edges of AccECN, the scaled
      alpha of DCTCP, the cut over one RTT of Linux, the time of an opened window); weak checks
      (M = 1 of a fully marked flow, the precondition of the clamp test, the spacing of duplicate
      ACKs); own values that break an RFC rule (`initialCwnd = 10` in `tcp_reordering_4`, from
      master; `delayedAcksEnabled = false` in `tcp_mtu_probe_3`): both scenarios now use allowed
      values. The ECT check of `tcp_dctcp_recovery_count_1` stays (RFC 3168 MUST NOT, D2-B).
    - Round 2 (21 tests, about 495 k tokens): 17 OK; the ACK times of two AccECN option tests
      were not tied to the CE segment (now one regex), the values of snd_max after the window
      opens were free (now ranges), and RFC 5681 bounds ssthresh only from above (lower bound
      2*SMSS).
    - Round 3 (4 tests, about 116 k tokens): 3 OK. `Rfc5681LimitedTransmitBeyondWindow`: the
      checks that rejected half of cwnd are removed, because RFC 5681 bounds ssthresh only from
      above; its upper bound (4500 by reading (a), 6000 by reading (b)) waits for the decision
      of F-s3b-2 (item 18 of S9).
  - End runs (`runs/s3-final`, `runs/s3-final-2`, `runs/s3-final-3`): at the last passing commit
    all 856 module tests pass and the TCP protocol tests equal the baseline (458 PASS, 1 expected
    FAIL); at the head exactly the 18 module tests and 3 protocol tests of the findings fail.
  - Cost of S3: about 2.5 M Opus tokens for the repairs (four cluster agents with their
    follow-ups) and about 1.4 M for the three rounds of the re-review.
  - Done on 2026-12-10. The passing part landed through #1640 on 2026-12-10, after the push gates
    (`runs/s3-landing`, `runs/s3-gates`, `runs/s3-statistical`: module 856 PASS, the TCP protocol
    tests equal to the baseline, both builds, 902 fingerprint runs PASS, 763 statistical tests
    PASS and 36 that the local environment could not compare) and a green CI; jobs that could
    not install the packages of the runner were run again, and in the merge queue the job "Test
    map" failed at that step after all tests had passed. On master the commits of S3 are
    `cb2c3ec7ab` (the STATUS lines), `0ec0e4c687` to `924ad5694c` (the 10 passing repairs) and
    the plan commits up to `9ea52cf0a7`. The 15 commits of failing tests stay on the branch, one
    for each model finding of S9, and land with their repairs.
- [x] **S4 SELF-REPORT.** 47 tests: a pinned segment, a signal or a later burst in place of the
  log line. With the dump values of S1, some lines need no other change.
  - Started on 2026-12-10. Four clusters: A, the ECN, AccECN and DCTCP results of `other-1` (11
    tests); B, the other results of `other-1` (14 tests, and the SELF-REPORT point of `tcp_frto_1`,
    which S2d left for S4); C, `other-2` (13 tests); D, `other-3` (9 tests). The SELF-REPORT point of
    `tcp_dctcp_recovery_count_1` waits for the repair of item 17 of S9, because its cut depends on
    the start value of alpha. The pilot is C, with the brief `s4-agent-brief.md` of the evidence
    folder (the brief of S3, with the ways to observe an effect, the STATUS lines of the test
    client, and the lessons of S3 on own values and on names of failing tests).
  - Results (reports `runs/s4-a`, `s4-b`, `s4-c`, `s4-d`, `s4-lib`, `s4-x`, `s4-y`): all 48 tests
    observe their effect now (a dump line, a later segment or burst, the STATUS reply, an application
    indication, the ssthresh signal); no log line is pinned any more. 46 pass; `tcp_ecn_reno_1` and
    `tcp_ecn_newreno_1` fail as F-s4a-1 (item 27). The test library got the data of a forked
    connection, the AccECN counters and the reordering degree in STATUS, and the EOL bytes in the
    dump (5 tests re-pinned by the EOL marks only). Own values that broke an RFC rule are gone (the
    delayed ACK off in 9 tests, a PMTU timeout of 2 s). The new `tcp_options_align_3` (item 26, the
    user's decision) fails. `tcp_status_2` also pins the reordering degree 3 of a fresh socket (item
    22). Several scenarios changed, because the old value with the effect equalled the value without
    it (`tcp_tlp_4`, `tcp_undo_3`, `tcp_frto_4`, the DCTCP tests).
  - Re-review round 1 (50 tests, about 852 k tokens, `runs/s4-rereview-1.md`): 37 OK; 10 points
    held and were repaired by two fresh agents (X, Y); two did not hold (a log prefix that this
    setup does not print). The reason of three kept log lines ("alpha shows nowhere") did not hold:
    alpha shows in the next cut, so these tests now observe it too.
  - Re-review round 2 (12 tests, about 321 k tokens): 6 OK; six points held, and a fresh agent (Z,
    about 286 k tokens) repaired them. The three DCTCP tests accept the two ACKs that a DCTCP
    receiver MAY send (rfc8257.txt:308-310). `tcp_cubic_ecn_1` accepts a rate reduction of RFC 9937
    in bytes. `tcp_mtu_probe_2` pins its third probe, which shows search_high minus one. The early
    probe after a lost probe breaks a MUST NOT of RFC 4821, and mtuProbing is an opt-in, so the
    overview comment of Tcp.ned now names it (rule D2-A).
  - Re-review round 3 (6 tests, about 273 k tokens): 2 OK; four points held. `tcp_mtu_probe_2`
    also accepts new data between the two parts of the first lost probe, as a NewReno recovery
    sends them (rfc6582.txt:289-290). A fresh agent (W, about 260 k tokens) repaired the three DCTCP
    tests: the tester deletes one ACK, so that the first ACK with the CE feedback covers unmarked
    bytes in both ACK forms; `tcp_dctcp_gain_1` uses g = 0.3 after 27 windows without a mark, so the
    start value of alpha (item 17) does not change the result.
  - Re-review round 4 (4 tests, about 131 k tokens): 3 OK; one point held. With the start value 0 of
    the model, a sender that skips the update of alpha in a window without a mark passed
    `tcp_dctcp_gain_1` (rfc8257.txt:403-414). A fresh agent (V, about 252 k tokens) added two windows
    without a mark between the marked windows (alpha 0.0806 against 0.102 for the skipped update).
  - Re-review round 5 (1 test, about 106 k tokens): OK. All 47 tests of S4 have the verdict OK.
  - Stale line citations (found from a note of round 3): a comment change that adds lines to a file
    moves the lines that tests cite. The new deviation item moved 73 citations of Tcp.ned, and the
    S3 commit of `tcp_zerocopy_1` moved 10 of TcpCommand.msg; two tests cited lines 2 too early in
    every version. Rule: a commit that adds or removes lines of a commented src file moves the
    citations of the later lines in the same commit. The repair reordered the branch (the passing
    commits first) and moved the citations in each commit from the change on
    (`scripts/shift_citations.py` of the evidence folder, as a filter of git filter-branch); a check
    at each commit compares every citation with the line text of master.
  - Cost: the repairs about 4.1 M tokens (five cluster and library agents with follow-ups, and X, Y,
    Z, W and V); the five rounds of the re-review about 1.7 M tokens.
  - Landing: the passing commits and this record first, then the failing commits, one for each
    finding of S9; only the passing part is pushed.
  - Done on 2026-12-11. The passing part landed through #1641 on 2026-12-11, after the push gates
    (`runs/s4-landing`, `runs/s4-gates`, `runs/s4-gates-stat-2`: module 856 PASS, the TCP protocol
    tests equal to the baseline, both builds, 902 fingerprint runs PASS, 737 statistical tests
    PASS and 1 expected SKIP) and a green CI. The local statistical gate now runs every test: the
    venv of opp_repl uses the Python that built the result reader of OMNeT++ (3.14), as the CI
    does. On master the commits of S4 are `5025b53672` (the citation of tcp_sndbuf_limited_1),
    `48aeb5621d` to `1052ef70d6` (the test library and the 45 passing repairs) and the plan
    commit `92433af446`. The 17 commits of failing tests stay on the branch (15 of S3,
    `tcp_options_align_3` for item 26, `tcp_ecn_reno_1` and `tcp_ecn_newreno_1` for item 27).
- [x] **S5 WEAK.** 203 tests, one group in one commit (the large groups `weak-1` to `weak-5` in
  parts). Observe the precondition, narrow the bounds, check each named effect.
  - Started on 2026-12-11. The 203 tests are 91 parameter tests, 43 RFC tests, 67 module tests and
    2 unit tests. The pilot is 10 tests of `weak-1` (parameter, RFC and module tests), with the
    brief `s5-agent-brief.md` of the evidence folder: the brief of S4, with the protocol test
    language of the primer, the rule of the line citations, and the checks that made the rounds of
    the S4 re-review longer (the wrong behavior fails, every allowed behavior passes, the scenario
    separates, no dependency on a known defect outside the subject, a pinned line ends, the stimulus
    is observed).
  - The pilot (about 411 k tokens for the repair, 266 k for the first round of the re-review): all
    10 tests pass; every WEAK repair held, 7 tests OK after round 1, three new points repaired by a
    fresh agent. An ICMP error reaches the TCP without a signal, so the ICMP tests observe it at the
    IP layer (`quotedTcpHeaderOf()` in `TcpMutations.h`). Measured: about 100 k tokens a test with
    the rounds of the re-review.
  - The user approved the rest on 2026-12-11 ("yes", about 15 M tokens): 13 clusters of 13 to 18
    tests (`s5-clusters/` of the evidence folder), one fresh Opus agent each, four at a time, then
    the rounds of the re-review: `s5-a` to `s5-c` the rest of `weak-1`, `s5-d` and `s5-e` `weak-2`,
    `s5-f` and `s5-g` `weak-3` and `weak-14`, `s5-h` `weak-4`, `s5-i` `weak-5`, `s5-j` `weak-6` and
    `weak-9`, `s5-k` `weak-10`, `weak-11` and `weak-18`, `s5-l` `weak-7` and `weak-8`, `s5-m` the
    small groups `weak-12`, `weak-15` to `weak-17`. Each cluster is one commit.
  - On 2026-12-11 the S5 agents passed the budget: 74 agents, about 15.4 M tokens, with 166 of the
    203 tests OK after the re-review, 3 tests with a new point and 34 repaired tests that wait for
    their next round. The user approved about 3 M tokens more on 2026-12-13 ("yes", about 18 M in
    total for S5).
  - The round of 2026-12-13 on the tree of `5aab445ed0`: eight fresh Opus reviewers (about 1.17 M
    tokens) for the 34 repaired tests; 24 OK, 10 with a new point that holds, one point refuted
    (`runs/s5-rereview-1.md` of the evidence folder). Agent R11 repairs the round-2 points of
    `tcp_algorithm_cubic`, `tcp_cubic_hystart_1` and `tcp_undo_1`; agents R12 and R13 repair the 10
    new points. A candidate for S6: the default 10 ms of `TcpCubic.delta`, where Linux discards the
    delay samples for HZ (1 s) after the start of an epoch (tcp_cubic.c:460).
  - R11 (about 386 k tokens), R12 (about 347 k) and R13 (about 344 k): all repairs pass, failing sets
    unchanged; merged as fixups up to `338dcf5ed3` (suites on it: the same failing sets as on
    `5aab445ed0`). The lead repaired the last point of `tcp_algorithm_cubic` (bit errors and queue
    overflows counted apart; `b8e9db7861`). Re-reviews `s5r3-r11`, `s5r3-r12`, `s5r3-r13` (about
    0.46 M tokens): 202 of the 203 tests OK. The agents of the approval of 2026-12-13 used about
    2.7 M tokens.
  - `tcp_rfc5961_ack_1` (the user approved about 0.3 M tokens more on 2026-12-14): the lead added a
    run 1 with more bytes acknowledged than MAX.SND.WND, so that the bound of Linux is the bound of
    the RFC (Linux counts the SYN in bytes_acked, tcp_input.c:3908-3913), with data in flight at
    2 s (SEG.ACK = L accepted) and SEG.ACK = L - 1 at 7 s (dropped); three rounds of the
    re-review (`s5r4-lead` to `s5r6-lead`), the last OK.
  - **All 203 tests of S5 have the verdict OK** (2026-12-14, head `22ddb26c43`, local). Four
    commits hold tests that fail on the model and stay on the branch at the landing: S9 items 28
    (`TcpPushSegmentsOnWriteBoundaryLongWrite`), 29 (`Rfc6582WestwoodOneFastRetransmitPerWindow`),
    30 (`TcpCubicHystartLowWindowLinux`) and 31 (`TcpLossUndoEnabledOnDsack`).
  - Landing (the user agreed on 2026-12-14): the fixups squashed into their cluster commits, whose
    messages follow the final tests; the passing commits and this record first, then the commits of
    failing tests, 17 of S3 and S4 and 4 of S5 (items 28 to 31); only the passing part is pushed.
    No passing commit of S5 touches a test whose citation the failing commit of `tcp_zerocopy_1`
    moves, and S5 adds only citations of TcpCommand.msg below the lines that it moves.
  - Done on 2026-12-14. The passing part landed through #1665 on 2026-12-14, after the push gates
    (`runs/s5-landing`, `runs/s5-gates`, `runs/s5-gates-stat`: at each of the 14 commits that change
    tests, module 856 PASS and the TCP protocol tests equal to the baseline; unit 161 PASS; both
    builds; 831 fingerprint runs PASS; 737 statistical tests PASS and 1 expected SKIP) and a green
    CI. The gate check-required-contexts.sh, new on master, needs PyYAML, which the venv of
    opp_repl lacks: it runs with the system Python. On master the commits of S5 are `48dd5fa260`
    (the record of the S4 landing), `724227ae04` to `906e19078c` (the 14 commits of 199 repaired
    tests and the additions to the test libraries) and the plan commit `d48eca7aba`. The 21
    commits of failing tests stay on the branch (17 of S3 and S4, and 4 of S5 for items 28 to 31).
  - New for later stages: S6, `TcpAlgorithmClassWestwood` requires the paper's threshold above the
    MUST of RFC 5681 equation (4) (rfc5681.txt:483-484), and TcpWestwood.ned does not name the
    departure (D2-A); S7, Tcp.ned:547 says "off" means "classic cwnd inflation/halving", where
    Tcp.ned:278-282 keeps cwnd at ssthresh; S9 candidate without a test, TcpBasicClientApp does not
    wait at its stop (TcpBasicClientApp.cc:59-66), so its CLOSE reaches a TCP that has stopped.
- [x] **S6 CONFLICT.** 90 tests:
  - D2-A (`other-9`, `other-14`, 40 tests): add the departed RFC rule to each NED comment that does
    not name it. The tests stay.
  - D2-B (`other-12`, `other-13`, `other-16` to `other-22`, 33 tests): decide the source of each
    group with the rule. Where the rule changes a default of `Tcp`, the repaired tests fail: list
    these groups for the user in the findings list.
  - D4 (`other-10`, `other-15`, 17 tests): estimate the model change for each test (white box is
    allowed now). Small: expect the Linux value, and the test goes to the findings list. Large:
    document the INET difference and remove the Linux claim.
  - From S1: the MSS option of `tcp_icmp_frag_syn_2` after an ICMP error (Linux 760, RFC 1191
    the unchanged value). Decide it with D2-B and D4.
  - From S2d: the 2 ms of Linux in the probe timeout of TLP (`tcp_sack_1`, `tcp_sack_4`,
    `tcp_sack_5`, `tcp_tlp_1`, `tcp_tlp_2`; rfc8985.txt:968-975 against tcp_output.c:3125-3131); the
    end of the DCTCP window at ACK == WindowEnd (`tcp_dctcp_gain_1`, `tcp_dctcp_recovery_count_1`;
    rfc8257.txt:403-404 against rfc8257.txt:361-362 and tcp_dctcp.c:133); PRR in bytes or packets
    (`tcp_fastopen_server_sack_1`, as `tcp_prr_1`); the Linux window rule of a duplicate ACK
    (`tcp_rcvbuf_shrink_3`; rfc5681.txt:183-185 against tcp_input.c:3885-3887); a SYN with all the
    queued data and no PSH (`tcp_fastopen_cookie_len_1`, `tcp_fastopen_nocookie_2`,
    `tcp_fastopen_rexmit_1`, `tcp_fastopen_syn_data_1`, `tcp_syn_text_1`, `tcp_syn_data_drop_1`;
    MUST-61 against tcp_output.c:4229, 4365).
  - Started on 2026-12-14 (the user: "let's start yes"). The scope is larger than the 90 tests: 44
    tests carry "also CONFLICT" beside another main verdict (`verdicts.csv`), which the earlier
    stages left for S6 by rule, and S5 held more points: the factor of the Westwood paper in
    `TcpAlgorithmClassWestwood` against the MUST of equation (4) of RFC 5681, the default 10 ms of
    `TcpCubic.delta` against HZ of Linux, the limit 0 of Fast Open pending requests, no departure in
    Tcp.ned for a maxRexmitCount of 2, the switch of alpha_cubic to 1, the HyStart ACK train of the
    model, the undo of F-RTO of Linux against RFC 5682, and the immediate ACK of
    adaptiveDelayedAcks against SHLD-19. About 158 items.
  - S6a, the classification (brief `s6a-brief.md` of the evidence folder): four fresh Opus agents
    read and classify, one part each: A the opt-in values (D2-A, 54 items), B1 congestion control
    and recovery (D2-B, about 37), B2 the connection, the options and ECN (D2-B, about 38), C the
    Linux claims (D4, about 29). Their tables go into `s6a-classification.md`; the questions that
    the rules do not decide go to the user one at a time.
  - S6a done on 2026-12-14 (about 1.49 M tokens; `s6a/part-a.md`, `part-b1.md`, `part-b2.md`,
    `part-c.md`): 152 rows; 15 new findings with failing tests, more by the questions; 12
    questions, all decided by R10. Every comment change keeps its line count.
  - The repairs (brief `s6-agent-brief.md`, which builds on the brief of S5): first one agent for
    the comments of the `.ned` and `.msg` files of part A and the quoted claims of their tests
    (only text that is true for the model as it is; the text after a model repair lands with the
    repair); then three clusters in parallel on top of it: B1 (congestion control and recovery),
    B2 (connection, options, ECN, and tcp_syn_5, _6, _9 by R10.4) and C (the Linux claims, the clock
    ISS by R10.6, TcpFrtoEnabledOn). One commit for each review group or cluster of passing tests,
    one commit for each finding of failing tests; then the rounds of the re-review. Estimate:
    about 2 M tokens for the repairs and 6 to 8 M for the re-review of about 135 changed tests,
    about 10 M in total; it waits for the budget of the user.
  - The user approved about 10 M tokens on 2026-12-14 ("yes"). The repairs are done (about 1.85 M
    tokens; agents N, B1, B2, C; reports `runs/s6-n`, `runs/s6-b1`, `runs/s6-b2`, `runs/s6-c`):
    129 tests changed or added, committed as 4 passing commits and 22 commits of findings (F-S6-1
    to F-S6-6 without F-S6-5, F-B1-1 to F-B1-5, F-s6c-1 to F-s6c-11). Suites at `9024031523`:
    module 816 of 866 pass (21 old and 29 new failures), protocol 449 of 772 pass (306 skip, 1
    expected failure, 8 old and 8 new failures).
  - Re-review round 1 (30 packets, 147 tests: the 129 changed tests and 18 tests that the decisions
    settle without a change; about 4.0 M tokens; log `runs/s6-rereview.md`): 100 OK. 44 tests
    have a point that holds and go to round 2. F-s6c-10 is withdrawn: the ACK heuristic of RFC 6582
    section 4 allows the retransmission at the first segment, so `tcp_newreno_first_segment_1`
    accepts both times and its commit becomes a passing commit. Left for later stages: the
    citation of RFC 1981, which RFC 8201 obsoletes (S7); pinned timeout times that assume no RTT
    sample from the handshake (`seedRttFromHandshake = false`, a cross-cutting item for S7);
    `tlpEnabled = false` in `TcpMaxRexmitCountLimit`, `TcpMaxRexmitCountZero`,
    `TcpRetainSackAfterRtoRetain` and `TcpRackReoTimerGranularityTicks` joins the own values that
    the user decides at the end of S6 (`runs/s5-held-own-values.md`).
  - Round 2: five repair agents (brief `s6r2-brief.md`, clusters `s6r2-clusters/s6r2-a.md` to
    `-e.md`, about 1.75 M tokens) changed 62 tests, committed as fixups of the S6 commits and
    passing commits for the tests that no S6 commit changed. New finding F-s6r2-a-1:
    `tcp_fastopen_zerocopy_1` expects the zero-copy completion of Fast Open SYN data at the ACK
    of that data, as Linux (it leaves the PSH finding F-S6-3). `tcp_accecn_10` keeps its bare
    A005: Linux makes a closed socket a time-wait socket from FIN_WAIT_2 on
    (tcp_input.c:7302-7314). New candidate without a test: the truesize of a received segment,
    2280 bytes in INET and 2304 in Linux (Tcp.ned:505 names it). Re-review round 2 (11 packets,
    about 1.56 M tokens, `runs/s6-rereview-2.md`): 45 of 62 OK.
  - The user approved about 1.5 M more tokens for round 3 on 2026-12-14 ("yes"). Round 3: two
    repair agents (`s6r3-clusters/`) and text fixes of the lead, 28 tests; re-review (5 packets,
    `runs/s6-rereview-3.md`): 26 of 28 OK; the lead fixed the last text points with the values
    that the reviewers computed, and Tcp.ned:505 now names that the clamp of auto-tuning stays at
    half the buffer, where Linux moves it to the measured ratio (finding F-s6c-3).
  - Left for later stages from the rounds: the values of equation (3) of RFC 5681 that
    `TcpCwndLimitedCongestionAvoidanceOff` pins (S7); the own values tcpFriendliness = false and
    cntClamp = 2 of `Rfc9438CongestionAvoidanceApplicationLimited`, which its siblings Hold and
    IdlePeriod dropped in round 2 (S7); `LinuxTcp.ned:53` sets synRetries = 6, an open fails
    after about 127 s, under the 3 minutes of MUST-23, and names no departure (S7); Tcp.ned:496
    describes the limit of synRetries of Linux inexactly (S7). The tests that turn RACK-TLP off
    where it is not their subject (`tlpEnabled = false`, `lossDetectionMode = "dupthresh"`) wait
    for the decision of the user (`runs/s5-held-own-values.md`). The landing steps that the
    rounds collected are in `runs/s6-landing-todo.md`.
  - State on 2026-12-14 (end of the day): the repairs and three rounds of re-review are done,
    final head `65033d2173` (local, fixups not squashed); 89 of 90 S6 rows re-reviewed. Open: the
    decision of the user on the held own values (`runs/s5-held-own-values.md`: RACK-TLP off in 14
    tests, `TcpDropSynDataKeep` without a cookie; recommendation: accept them as exceptions as in
    R7, each test naming its reason; the other option is a repair of about 15 tests, about
    1.5 M tokens). Then the landing of S6 as for S5, with the approval of the user before the push.
  - 2026-12-15: the user accepted the held own values as permanent exceptions (decision R11). The
    passing commit "TcpDropSynDataKeep and TcpDropSynDataDrop name the RFC 7413 departure of their
    client" adds the one text that the decision needs. The user asked for the file diffs before the
    approval of the pull request: the landing range opens as a tab in the editor, the `src/` diff
    goes into the message, and the other files are listed with their line counts.
  - Landing (prepared on 2026-12-15): the 49 fixups squashed into their commits, whose messages
    follow the final tests; F-s6c-10 is withdrawn, so the commit of `tcp_newreno_first_segment_1`
    is a passing commit, and the commit of F-S6-3 holds ten tests, because
    `tcp_fastopen_zerocopy_1` is now F-s6r2-a-1. The passing part first: the record of the S5
    landing, the 14 passing commits of S6 and this record; then the commits of failing tests, 21 of
    S3 to S5 and 21 of S6. Only the passing part is pushed, after the user approves the file diffs.
    The passing commit of the comments of the parameters and the failing commit of
    `tcp_zerocopy_1` both change TcpCommand.msg; the S6 comment changes keep their line counts.
    The 21 findings of S6 are the items 32 to 52 of the list S9; the commit messages of S6 follow
    the final tests (a Sonnet check of each squashed message against its diff, then a check of each
    number and citation by the lead).
  - Done on 2026-12-15. The passing part landed through #1706 on 2026-12-15, after the push gates
    (`runs/s6-landing`, `runs/s6-gates`, `runs/s6-gates-stat`: at each of the 14 commits that change
    tests, module 856 PASS and the TCP protocol tests equal to the baseline; unit 162 PASS; both
    builds; 902 fingerprint runs PASS; 799 statistical tests PASS and 1 expected SKIP of 800) and a
    green CI. origin/master moved by three Wi-Fi commits after the gates, with no common file, so
    the approved commits went unchanged into the merge queue. On master the commits of S6 are
    `b21aabf0dc` (the record of the S5 landing), `e3832f68c4` to `09c8348bb5` (the 14 commits of
    108 test files, 7 test documents, the comments of 5 NED and msg files and TcpTestClient) and
    the plan commit `372c96f7df`; `git range-diff` shows each equal to the approved commit. The
    42 commits of failing tests stay on the branch (21 of S3 to S5, and 21 of S6 for items 32 to
    52).
- [x] **S7 MISLABEL and OVERSPEC.** 53 tests: correct the descriptions; match free values with a
  regex; end blocks earlier. The tests still pass.
  - Started on 2026-12-15, while the pull request of S6 waits in the merge queue; the S7 commits go
    on top of the local branch. The 53 tests are 14 MISLABEL (`other-5` to `other-8`) and 39
    OVERSPEC (`other-23` to `other-28`): 32 module, 13 parameter, 4 RFC and 4 unit tests. The
    earlier stages changed 36 of them after the review, so each repair first checks whether its
    point still holds; `tcp_fastopen_exp_1`, `tcp_fastopen_srvdata_2` and `tcp_persist_4` live in
    local commits of failing tests and get their change there. Six items that S5 and S6 carried to
    S7: the comment of `prrEnabled`, RFC 8201 in place of RFC 1981, the synRetries wording of Linux
    in Tcp.ned, `LinuxTcp.ned:53` under MUST-23, two own values of
    `Rfc9438CongestionAvoidanceApplicationLimited`, and the scope of `seedRttFromHandshake` for a
    decision of the user.
  - Brief `s7-agent-brief.md` of the evidence folder (it builds on the briefs of S5 and S6);
    clusters `s7-clusters/s7-a.md` (MISLABEL, 14), `s7-b.md` (`other-23`, 12), `s7-c.md`
    (`other-24`, 11), `s7-d.md` (`other-25` to `other-28`, 16, and the carried item RFC 8201, because
    three of its PMTU tests cite RFC 1981) and `s7-e.md` (the other five carried items). Estimate: about 4 M tokens, about 1.5 M for five repair agents and about 2.5 M for
    the rounds of the re-review; it waits for the budget of the user.
  - The user approved about 4 M tokens on 2026-12-15 ("yes"). Five repair agents, one for each
    cluster, in the worktrees `/var/tmp/projectured-tcp-test-review/wt-s7-a` to `wt-s7-e` (made
    by `scripts/s3-agent-worktrees.sh` from the head of the branch; remove them at the end of S7).
  - The five clusters (about 1.8 M tokens; reports `runs/s7-a` to `runs/s7-e`): of the 53 tests,
    6 were already repaired by S6; the rest pass, except the three that already fail as F-S6-1,
    F-S6-3 and F-S6-6; no new model finding. Each NED or msg comment changed in place with its
    line count. Candidates for S9 without a test: no immediate duplicate ACK for an out-of-order
    segment that carries only a FIN (rfc5681.txt:421-422); LinuxTcp fails an active open after
    about 11 s, Linux after about 131 s (it adds tcp_syn_linear_timeouts to the count); the default
    congestion avoidance uses equation (3) of RFC 5681, a MAY, where RFC 5681 recommends byte
    counting. Committed as one commit for each cluster and fixups of the commits of F-S6-3,
    F-S6-6 and F-s6c-11; the suites of the merged head `c82b19b05b` keep the failing sets.
  - Review round 1 (11 packets, 63 tests, about 1.5 M tokens, `runs/s7-rereview.md`): 55 OK; eight
    points, repaired in round 2 by one agent (`s7r2-clusters/s7r2.md`). The point of
    `tcp_accecn_option_5` is decided by D2-B: RFC 9768 gives r.cep on the ACK of a second SYN-ACK
    that does not confirm AccECN, where the model and Linux send the handshake encoding; the test
    then fails on the model as the new finding F-S7-1.
  - Decision R12 (section 8): the scenario bases fix `seedRttFromHandshake = false`.
  - Round 2: one agent repaired the eight points (about 0.35 M tokens, `runs/s7r2/report.md`);
    review round 2 (2 packets, about 0.27 M tokens): 2 of 8 OK, six new points
    (`runs/s7-rereview.md`). One of them: RFC 9768 section 3.1.5 lets a client ignore the flags of
    a SYN-ACK after ESTABLISHED (rfc9768.txt:954-956), so the reading behind F-S7-1 is not the only
    one; by R10.10 `tcp_accecn_option_5` accepts both encodings, and F-S7-1 is withdrawn. The user
    approved about 0.6 M more tokens for round 3 on 2026-12-15 ("yes"; S7 about 4.5 M in total).
  - Round 3: one agent repaired the six points (about 0.32 M tokens, `runs/s7r3/report.md`), and all
    six tests pass; review round 3 (2 packets, about 0.27 M tokens): 6 of 6 OK. **All 63 tests of
    the S7 review have the verdict OK** (2026-12-15). Of the 53 S7 tests, 5 landed through S6 and
    `tcp_fastopen_exp_1`, `tcp_fastopen_srvdata_2` and `tcp_persist_4` fail as F-S6-3, F-S6-6 and
    F-S6-1; their S7 changes are fixups of those commits. S7 adds no model finding (F-S7-1 is
    withdrawn).
  - Landing (prepared on 2026-12-15): the fixups squashed into their commits, whose messages
    follow the final tests; the commit of `tcp_accecn_option_5` joins the commit of cluster s7-c.
    The passing part first: the record of the S6 landing, the five cluster commits of S7, the
    commit of R12 and this record; then the 42 commits of failing tests with their S7 fixups.
    Only the passing part is pushed, after the user approves the file diffs. Open for later:
    the procedure documents `doc/project/evidence/protocol/tcp/checks/flow-control.md` and
    `termination.md` differ from their tests, which name the deviation.
  - Done on 2026-12-15. The passing part landed through #1714 on 2026-12-15 (14:48 UTC, merge
    queue), after the push gates (`runs/s7-landing`, `runs/s7-gates`, `runs/s7-gates-stat`: at each
    of the 6 commits that change tests, module 864 PASS and the TCP protocol tests equal to the
    baseline; unit 163 PASS; both builds; 910 fingerprint runs PASS; 807 statistical tests PASS and
    1 expected SKIP of 808) and a green CI. On master the commits of S7 are `986b71d87c` (the
    record of the S6 landing), `ce29c43b74` to `3045cbca65` (the five cluster commits),
    `e2df25a12d` (R12) and the plan commit `72e1ec7d5e`; `git range-diff` shows each equal to the
    approved commit. The 42 commits of failing tests stay on the branch with their S7 fixups.
- [x] **S8 UNCLEAR and Vegas.** Get the text of the Vegas paper (Brakmo and Peterson, IEEE JSAC
  13(8), 1995) into `/home/levy/workspace/standards/`. Decide `wrong-6`, `other-29` and
  `TcpVegasBetaOther` by D3. Close `other-30` and `other-31` with the missing source.
  - From S1: `tcp_rcv_space_3` pins the model log line `Window auto-tuning: the receive buffer
    grows to 241300`. A re-review could not derive 241300 from Linux: the arithmetic of
    tcp_input.c gives 241753 or 240447 with the inferred inputs. Decide the source of the values
    of Dynamic Right-Sizing (D4), then pin them or remove the pin.
  - Started on 2026-12-15 (the user: "yes"). The Vegas paper (R5): "TCP Vegas: End to End
    Congestion Avoidance on a Global Internet" (Brakmo and Peterson, IEEE JSAC 13(8), 1995), a
    22-page public text, probably the preprint of the journal article, from the course page
    `cs.princeton.edu/courses/archive/fall06/cos561/papers/vegas.pdf`; in `standards/` of the
    evidence folder as PDF, text and a picture of each page (the text lacks the Greek letters, so
    a passage with alpha, beta or gamma is read from its page picture), and a copy in
    `standards/papers/` of the review folder. Page 7: "define two thresholds, α < β", and the
    window grows when Diff < α and shrinks when Diff > β.
  - Scope: the 10 tests (`wrong-6`: TcpAlgorithmClassVegas, TcpAlgorithmClassVegasDupack,
    TcpVegasGammaLinux; `other-29`: TcpVegasAlphaInvalid, TcpVegasBetaInvalid,
    TcpVegasGammaInvalid; `other-30`: TcpVegasBetaLinux, TcpMaxReorderingLinux, tcp_push_write_2;
    `other-31`: tcp_persist_1), TcpVegasBetaOther (a CONFLICT that S6 left for the paper),
    tcp_rcv_space_3 (from S1), and the UNCLEAR parts of tcp_persist_3 and tcp_persist_4 that
    the answer of `other-31` decides. Two groups ask for a decision of the user: `other-29`
    (whether the range of the Vegas thresholds is a decision of the model) and `other-31`
    (whether the ACKs of a zero-window octet probe are duplicate ACKs).
  - The user approved about 1.5 M tokens for S8 on 2026-12-15 ("yes"). Two repair agents (brief
    `s8-agent-brief.md`, clusters `s8-clusters/s8-a.md`, the Vegas rules by the paper, and
    `s8-b.md`, TcpMaxReorderingLinux, tcp_push_write_2 and tcp_rcv_space_3), worktrees
    `wt-s8-a` and `wt-s8-b` (remove them at the end of S8); the lead applies the two decisions.
  - The two agents (about 0.73 M tokens; reports `runs/s8-a`, `runs/s8-b`). s8-a: the paper gives
    neither the window of 2 segments after a timeout nor the rule of three quarters, so `wrong-6`
    stays WRONG; TcpAlgorithmClassVegas (now separated by the slow start of the paper),
    TcpVegasBetaLinux and TcpVegasBetaOther pass; TcpAlgorithmClassVegasDupack, TcpVegasGammaLinux
    and the new Rfc5681TimeoutWindowVegas fail as F-S8-a-2, F-S8-a-3 and F-S8-a-1 (items 54 to
    56); TcpVegas.ned names the paper, the Diff of the paper and the exit window of INET, in place.
    s8-b: TcpMaxReorderingLinux, tcp_push_write_2 and tcp_rcv_space_3 check only what a source
    gives and pass; the comment of skRcvbuf in TcpCommand.msg names the growth by
    windowAutoTuning. The lead applied R13 (TcpVegas.ned states the range of the thresholds) and
    R14 (the comment of zeroWindowProbe), and fixed the observation column of TcpMaxReorderingLinux
    in `doc/project/evidence/model/tcp/parameters.md`. Protocol suite: 447 PASS, 19 failures (the
    16 of before and the three new findings); module suite: the same 49 failures (both on the tip
    `b8b47ba1b3`, `runs/s8-tip`).
  - Review round 1 on the tree of `b8b47ba1b3`: 3 packets `s8r-01` to `s8r-03`, 14 tests (the 8 tests
    of the clusters, the new Rfc5681TimeoutWindowVegas, the three Invalid tests of R13, and
    tcp_persist_1 and tcp_persist_3 of R14), one fresh Opus reviewer each; known points
    `tools/known-s8.md`, notes `runs/s8-notes.tsv`. **12 of 14 OK** (log `runs/s8-rereview.md`).
    TcpAlgorithmClassVegasDupack is WEAK: the age condition of the paper (p. 4) is not checked, and
    no ssthresh signal is required. TcpVegasBetaLinux is OVERSPEC: it requires the decrease in one
    step, as Linux, where the paper (p. 7) and TcpVegas.ned:19 also allow a decrease spread over the
    round trip. Round 2: one repair agent (cluster `s8r2-clusters/s8r2.md`) in `wt-s8-a` at
    `ae9980968a`; both points hold. TcpVegasBetaLinux now compares cwnd only at the ends of the
    round trips, so one step (Linux) and a spread decrease (the paper) both pass.
    TcpAlgorithmClassVegasDupack requires the ssthresh signal at the retransmission and adds a
    duplicate ACK for a segment at most 10 ms old, which must not be sent again; the paper gives no
    formula of the timeout, so the test does not check where between 10 ms and 0.18 s it lies.
    Merged as two fixups (tip `3e1ca2e1e1`); the protocol suite has the same 19 failures. Review
    round 2: packet `s8r2-01`, **1 of 2 OK** (TcpAlgorithmClassVegasDupack). TcpVegasBetaLinux is
    WEAK for a new point: Diff stays far above beta up to 3 s, so the value 4 is never exercised,
    and beta 3, beta 5 or Diff in bytes also pass. S8 used about 1.45 M tokens of the 1.5 M. The
    user approved about 0.35 M more for round 3 on 2026-12-15 ("yes"; S8 about 1.85 M): one repair
    agent (cluster `s8r3-clusters/s8r3.md`) in `wt-s8-a` at `3e1ca2e1e1` runs TcpVegasBetaLinux
    until the decrease stops and requires the window to settle in a band around path + beta, as
    narrow as the RTT measures of the paper and of Linux allow. The point held: in the old scenario
    the decrease of the model stopped at the ssthresh of the exit, because below it the model takes
    up slow start again (F-S8r3-1, item 57, new failing test TcpAlgorithmClassVegasLinearMode). On a
    path of 25.91 segments with gamma 10, both measures stop beta 4 at 29 segments, beta 3 at 28 and
    beta 5 at 30, so the test now requires the stop at 29; it passes. The nearest Diff is 0.05
    segments from beta, so the path is sensitive to a change of the frame size or the delays. Tip
    `bd3b4a08f1`; protocol suite: 447 PASS, 20 failures (the 19 of before and the new test). Review
    round 3: packet `s8r3-01`, **1 of 2 OK** (TcpAlgorithmClassVegasLinearMode). TcpVegasBetaLinux
    is OVERSPEC: the paper's WindowSize is the congestion window, which the model counts in units of
    1460 bytes while a segment carries 1448 bytes with the timestamp option; with that reading and a
    spread decrease, a correct Vegas stops at 28 segments. Proposed repair: timestamps off on host1
    (RFC 7323 MAY), so that cwnd equals the bytes in flight. S8 used about 1.78 M tokens. The user
    approved about 0.25 M more for round 4 on 2026-12-15 ("Yes"; S8 about 2.05 M): the agent of
    round 3 continues in `wt-s8-a` at `bd3b4a08f1`. TcpVegasBetaLinux now turns timestamps off on
    host1, counts in 1460-byte segments and centres the path at 25.93 segments; a decrease spread
    over the round trip with per-ACK steps cut to whole bytes leaves cwnd a remainder above its full
    segments, so the test also accepts the stop at 28 when that observed remainder is above 96
    bytes, and says that it then does not separate beta 3 or 5. Tip `2d2b629794`; the protocol
    suite has the same 20 failures. Review round 4: packet `s8r4-01`; the repair holds, and the one
    false sentence (the ssthresh bound of the description) the lead fixed with the words of the
    reviewer, text only. **All 15 tests of S8 have the verdict OK.** S8 used about 1.96 M tokens
    (log `runs/s8-rereview.md`).
  - Landing (prepared on 2026-12-15, steps in `runs/s8-landing-todo.md`): the fixups squashed into
    their commits, whose messages follow the final tests. The passing part first: the record of
    the S7 landing, the commit of R14, the commits of s8-a and s8-b, the commit of R13, the fix of
    the catalog and this record; then the 46 commits of failing tests: the 42 of S3 to S6 and the
    4 of S8 (F-S8-a-1, F-S8-a-2, F-S8-a-3, F-S8r3-1). In the passing part tcp_rcv_space_3 cites the
    lines of TcpCommand.msg of master; S9 item 23 moves them. Only the passing part is pushed,
    after the user approves the file diffs.
  - The catalog of the parameter tests (`doc/project/evidence/model/tcp/parameters.md`, checked by
    `tests/protocol/tcp/parameter/check_catalog.py`, which no CI job runs) had two errors on master:
    S5 (`32bba8eabc`, #1665) changed TcpCubicBetaOther to 0.3, and its row kept 0.5. A new passing
    commit fixes the row. The rows of the changed Vegas tests (`Tcp.tcpAlgorithmClass:vegas`,
    `:vegas-dupack`, `TcpVegas.gamma:linux`) and of two failing commits of S6
    (`TcpCubic.delta:settling` 1s, and the new `Tcp.adaptiveDelayedAcks:linux-read`) went into the
    commits of their tests by fixups, with a sentence in each message. `scripts/gates.sh` runs the
    check since then. Tip after the squash: `3ba041231e` (R13), then `ae9980968a` (the catalog);
    the tree equals the tree before the squash. One error stays inside the failing commits (item 51).
  - Done on 2026-12-15. The passing part landed through #1722 on 2026-12-15 (21:21 UTC, merge
    queue), after the push gates (`runs/s8-landing`, `runs/s8-gates`, `runs/s8-gates-stat`: at each
    of the 4 commits that change tests, module 873 PASS and the TCP protocol tests equal to the
    baseline, 458 PASS and 1 expected FAIL; unit 163 PASS; both builds; 902 fingerprint runs PASS;
    802 statistical tests PASS and 1 expected SKIP of 803; `check_catalog.py` PASS;
    check-pull-request.sh PASS after three subjects were reworded, two of which named a file and
    one had 142 characters) and a green CI. On master the commits of S8 are `d7cac2d4dc` (the record
    of the S7 landing), `b562b8027d` (R14), `f49bff7a4e` (s8-a), `b1c567f78e` (s8-b), `ce53853b49`
    (R13), `5e1d17920a` (the catalog) and the plan commit `4effd3650c`; `git range-diff` shows each
    equal to the approved commit. The 46 commits of failing tests stay on the branch.
- [x] **S9 Model findings.** The list of all failing repaired tests: test, source line, behavior,
  and the class "not implemented" or "defect". For each defect, a size estimate of the model
  repair. Each item carries its evidence (R4): the data of the runs, plots of the effect, and the
  diffs of the test and of the proposed repair. Report the list to the user and wait for the
  user's choice. Then each ordered repair lands with its tests (3.4).
  - Started on 2026-12-15. The view of S9 in the editor: the tab "S9 findings" (`s9-findings.pred`
    of the evidence folder, made by `scripts/make_s9_table.py` from this list and the commits of the
    branch: the group, the state, the size, the tests and the commit of each item) and two S9 cards
    in the tab "Progress". The proposed order (`s9-order.md`, the user: "yes"): nine groups, one
    landing each, so that one landing records the moved results once: 1 TcpVegas (items 54 to 58,
    the pilot), 2 the loss recovery of Tcp (2, 18, 24, 31, 38, 47, 48; items 3 to 10 need a test
    first), 3 TcpCubic, 4 handshake and Fast Open, 5 sender, persist and close, 6 receive window and
    ACKs, 7 ECN, AccECN and DCTCP, 8 reports to the application, 9 TcpWestwood.
  - Group 1, TcpVegas. A preview of the four repairs of items 54 to 57 (`runs/s9-a`, tab "S9 group
    1: TcpVegas" with the plots before and after, evidence page `s9-group1-evidence.md`) found that
    TcpVegas never deflates cwnd at the end of a fast recovery; the user added it as item 58 on
    2026-12-16 ("Yes"). The preview of the five repairs changes `TcpVegas.cc` and one field of
    `TcpVegasState.msg`; a new test for 58; `tcp_vegas_steps_1` starts congestion avoidance at a
    known window, because the slow-start exit of the paper leaves it too few changes;
    `TcpAlgorithmClassNewReno` gets a slow-start check that separates the repaired TcpVegas again;
    four class tests describe the new Vegas behavior. Three black-box rounds checked the new and
    changed tests (packets `s9r-01`, `s9r2-01`, `s9r3-01`); `tcp_vegas_steps_1` compares cwnd over
    whole round trips, as TcpVegasBetaLinux, drops a round trip only for a duplicate ACK or a
    timeout (Linux raises ssthresh at each round trip, tcp_vegas.c:284), and requires no decrease
    (on its fixed path a correct Vegas can settle with Diff at most beta, the goal of the paper,
    p. 8); S10 reviews it again. Reach: 6 fingerprint runs of `examples/inet/tcpclientserver -c
    inet-vegas`; no statistical test. The user approved the design and the diff (gate A) on
    2026-12-16 ("Yes"). The landing series has one commit for each finding, each with its repair,
    its tests, its release note and the fingerprints that it moves (the form "commit" of
    TR-BASELINE-ATTRIBUTION).
  - Landing of group 1 (prepared on 2026-12-16, `runs/s9-land`, brief `s9a-landing-brief.md`): the
    record of the S8 landing; five commits `tcp: fix: TcpVegas ...`, in the order of items 54, 55,
    56, 57 and 58, each under 30 changed lines of model source, each with its test, its release
    note in `doc/whatsnew/fixes/tcp-vegas-*.txt` and the fingerprint runs that it moves (runs 5
    and 6 at 54; runs 1 to 6 at 55; runs 5 and 6 at 56; none at 57; runs 1 to 6 at 58), and this
    record. At each commit the module tests pass (873) and the TCP protocol tests give their
    passes and the one expected failure; the change-based fingerprint selection at the end runs 9
    tests, which pass. The four commits of failing Vegas tests join their repair commits; the 42
    commits of failing tests of the other groups stay on the branch. Only the series is pushed,
    after the user approves the file diffs (gate B).
  - Group 1 done on 2026-12-16. The user approved the pull request (gate B, "yes"); it landed
    through #1724 on 2026-12-16 (09:16 UTC, merge queue), after the push gates (`runs/s9a-landing`,
    `runs/s9a-gates`, `runs/s9a-gates-stat`: at each of the five repair commits the 873 module tests
    pass and the TCP protocol tests give only the expected failure; 163 unit tests pass; both
    builds; 9 fingerprint runs and 3 statistical tests of the selection pass; check-catalog and
    check-pull-request pass) and a green CI. Before the push the lead moved the sentence of
    `tcp_vegas_steps_1` on the lowering of ssthresh to the commit of item 57, where it becomes true,
    and named the new state field `recoveryCwnd` (NR-MSG-FIELD). On master the commits are
    `20a45125b2` (the record of S8), `0d28208349` (54), `c9c3b7b415` (55), `23a41dd2fe` (56),
    `cd73afb78c` (57), `f426e0487a` (58) and the plan commit `eb1b1fb7bf`; `git range-diff` shows
    each equal to the approved commit. Group 1 used about 1.05 M tokens. Next: group 2 waits for
    the choice of the user.
  - Group 2, the loss recovery of Tcp: the user chose it on 2026-12-16 ("yes"; about 2 M tokens
    from the preview to the landing). Items 2 (with its test of item 25), 18, 24, 31, 38, 47 and 48;
    items 3 to 10, which have no failing test yet, are its second part. Three agents make previews
    in parallel (brief `s9b-agent-brief.md`, clusters `s9b-clusters/`): a, TLP (2, 47); b, RACK (48,
    38); c, Limited Transmit and D-SACK (18, 24, 31). Then the previews are merged and the combined
    reach is measured, with the packetdrill wrappers in the image of the CI. On 2026-12-16 the
    editor deadlocked during the first builds, and the three agents stopped with their previews
    written but not built or measured (`s9b-status.md`, 0.66 M tokens spent). Three new agents
    continue from that state; one run of the suites on the unchanged tip (`s9-b0/before`) serves
    the three parts. The three previews are done (`runs/s9-ba`, `s9-bb`, `s9-bc`, each with its
    `report.md`): all nine failing tests of the group pass, no other outcome changes; reach alone:
    a 32 fingerprint runs and 32 statistical tests (mostly the PTO without the 2 ms of Linux), b 7
    and 6 (the RFC order of RACK.rtt), c none. Part a moved two module tests by 1 s
    (tcp_accecn_option_13 and 14). With the RFC re-arm of the RTO at a skipped probe, the eight
    tests of R7 still need TLP off. The trace of an extra RTO in the reach of part a found item 59
    (a PRR stall), which the user added to group 2. The decisions for gate A are in the three
    reports. Do not let parallel agents use `git stash`: the stash is shared by all worktrees, and
    the previews of parts a and c swapped for six minutes (part a repaired it). The packetdrill
    run in the image of the CI found three failures of LinuxTcp scripts (the PTO cancel of part a,
    the RACK.rtt order of part b), which led to decision R15. The completed preview (`wt-s9-bm`,
    `runs/s9-bn`): all gates as on the tip apart from the repaired and the new tests, packetdrill
    303 PASS and the 3 expected failures, 34 fingerprint runs and 33 statistical tests moved (31
    and 29 in examples, the rest in showcases). Three black-box rounds checked the 22 new and
    changed tests (packets `s9br-01`, `s9br-02`, `s9br2-01`, `s9br3-01`): all OK;
    `Rfc5681LimitedTransmitBeyondWindow` accepts ssthresh up to 6000 (both readings of a
    duplicate ACK), and `tcp_prr_2` accepts a byte count that sends a segment that fits SndCnt
    (RFC 9937 counts bytes) and fails the stall of a byte count gated by one whole SMSS. The user
    approved the design and the diff (gate A) on 2026-12-16 ("I approve"), with about 0.5 M tokens
    more (group 2 about 3.7 M in total). The landing series: brief `s9b-landing-brief.md`.
  - Landing of group 2 (prepared on 2026-12-16, `runs/s9-land2`): on origin/master `306a359e31`, the
    record of group 1; eleven commits `tcp: ...`, one for each finding, in the order of items 2,
    47 (with R15.3), 48 (a commit that prepares, then the order of RACK.rtt), 38, 18 (a commit
    that prepares, then the DupThresh rule, then the RACK rule), 24, 31 and 59, each with its
    tests and release note (item 18 changes the note of BD-74, which is not released yet); the
    seven commits of failing tests of the group join their repairs. The commits of items 47, 48
    and 59 record the 32, 5 and 11 fingerprint runs that they move, and pin the statistical
    baselines of 32, 4 and 11 tests in three commits of the repository `statistics` (the user
    approved the re-record on 2026-12-16, "I approve", with about 0.3 M tokens more; group 2
    about 4.1 M in total). At each commit the module, TCP protocol and unit tests pass and the
    parameter catalog passes; the change-based selection of the series moves no other
    fingerprint or statistical result. Then this record. The 35 commits of failing tests of the
    other groups stay on the branch for their repairs.
  - Group 2 done on 2026-12-16. The user approved the pull request (gate B, "I approve"); the
    statistics branch `topic/tcp-test-repairs` (three commits, `9fec388f55`) was pushed first,
    then the INET branch; it landed through #1728 on 2026-12-16 (16:48 UTC, merge queue), after
    the push gates (`runs/s9b-gates`: both builds; the three project-wide scans as on master;
    check-source-seals, check-catalog, check-pull-request with the pins found; the 306 packetdrill
    wrappers in the image of the CI, 303 PASS and the 3 expected failures; the fingerprint
    selection, 860 PASS and 0 FAIL) and a green CI. On master the commits are `c7637050f2` (the
    record of group 1), `daf2123dc9` (2), `ad354d6df1` (47), `7b8aade172` and `409e6990ee` (48),
    `fc1dc2aef4` (38), `ffd41a9332`, `a5b898ff62` and `bceee47590` (18), `9131e0e72a` (24),
    `d32c7a143d` (31), `5dbc3616b8` (59) and the plan commit `545bcfabbb`; `git range-diff` shows
    each equal to the approved commit. Group 2 used about 4.1 M tokens, 0.66 M of them lost in the
    deadlock of the editor. Next: group 3 waits for the choice of the user.
  - Group 3, TcpCubic, the congestion control of LinuxTcp: the user chose it on 2026-12-16
    ("yes"; about 1.5 M tokens estimated from the preview to the landing). Items 19, 30, 49, 50
    and 51. One agent makes the preview, because the five repairs are in `TcpCubic.cc` and
    `TcpCubic.ned` (brief `s9c-agent-brief.md`, `runs/s9-c`); the packetdrill wrappers run
    LinuxTcp with TcpCubic, so the preview runs them in the image of the CI before gate A.
    The preview (`runs/s9-c/report.md`): the five failing tests pass, no other outcome changes;
    the RFC ssthresh of item 19 broke two packetdrill scripts of Linux, and the parameter
    `ssthreshRule` ("linux" in LinuxTcp) restores them; no fingerprint run and no statistical
    test moves (no example, showcase or tutorial uses TcpCubic or LinuxTcp). The user accepted
    the seven recommendations of the preview (R16). Candidates of group 3 without a test: the
    slow start of TcpCubic passes ssthresh (Linux stops at it); a Fast Open server that sends
    data before its SYN-ACK is acknowledged counts the sequence number of the SYN as Limited
    Transmit data (`countLimitedTransmitData`). Three black-box rounds checked the 18 new and
    changed tests whose checks or claims changed (packets `s9cr-01`, `s9cr-02`, `s9cr2-01`,
    `s9cr3-01`); 25 tests that changed only a function name in a sentence or a line citation wait
    for S10. The rounds found own values that broke a MUST (an initial window of 9 segments) and
    preconditions that only the growth of Linux met; the tests now build a larger window with an
    earlier flight that the window limits, and `tcp_cubic_flight_size_1` accepts ssthresh up to
    2450 (a sender that grows cwnd only while it limits the flight). The user approved the design
    and the diff (gate A) on 2026-12-16 ("yes, I approve"), with about 0.5 M tokens more (group 3
    about 2.0 M in total).
  - Landing of group 3 (prepared on 2026-12-16, brief `s9c-landing-brief.md`, `runs/s9-land3`): on
    origin/master, the record of group 2; a commit `tests: comment:` for texts that were false
    before the group (the name `cubicUpdate()`, the window and K of the C tests, catalog rows);
    five commits `tcp: fix: ...`, one for each item in the order 19, 30, 49 (with `alphaRule`), 50
    and 51, each with its tests and release note; the five commits of failing tests of the group
    join their repairs. No fingerprint run and no statistical test moves. Then this record. The
    30 commits of failing tests of the other groups stay on the branch for their repairs.
  - Group 3 done on 2026-12-16. The user approved the pull request (gate B, "I approve"); it landed
    through #1729 on 2026-12-16 (22:52 UTC, merge queue), after the push gates (`runs/s9c-gates`:
    both builds; the three project-wide scans as on master, after the commits of items 50 and 51
    renamed the two state fields whose lines they change to `cubicCntClamp` and `cubicDelta`;
    check-source-seals, check-catalog and check-pull-request; the 306 packetdrill wrappers in the
    image of the CI, 303 PASS and the 3 expected failures; the fingerprint selection, 3 PASS) and a
    green CI. No baseline moved. On master the commits are `f3feb020e2` (the record of group 2),
    `062ec3be10` (the comment commit), `f17730cc61` (19), `e9944a73d8` (30), `534c714d29` (49),
    `fa5dd5dc14` (50), `f538bf3f77` (51) and the plan commit `72251ab51d`; `git range-diff` shows
    each equal to the approved commit. Group 3 used about 2.0 M tokens. Next: group 4 waits for the
    choice of the user.
  - Group 4, the handshake and Fast Open: the user chose it on 2026-12-17 ("yes"; about 1.8 M tokens
    estimated). Items 26, 34, 35, 36, 44, 45 and 46. One agent makes the preview and a series with
    one commit for each item, because the items share `TcpConnectionUtil.cc` and
    `TcpConnectionRcvSegment.cc` (brief `s9d-agent-brief.md`, `runs/s9-d`); items 34, 44, 45 and 46
    go against a Linux behavior, so the packetdrill wrappers run in the image of the CI before
    gate A, and LinuxTcp may need parameters (D4). The preview (`runs/s9-d/report.md`): the 21
    failing tests of the group pass, five other tests accept the repaired behavior (among them two
    VLAN runtime tests whose host now gets 52 frames, not 53, because a repeated SYN gets the plain
    ACK); items 44, 45 and 46 broke four packetdrill scripts of Linux, and three LinuxTcp
    parameters restore them; item 36 moves 4 fingerprint runs and 6 statistical tests (a SYN timer
    of the client fires before the SYN-ACK arrives). The user accepted the seven recommendations
    of the preview (R17). Candidates of group 4 without a test: the immediate ACK of a crossing
    SYN-ACK goes only with SACK and D-SACK (RFC 9293 and Linux always send it); the ACE value of the
    plain ACK of an AccECN server in SYN-RECEIVED is not checked against RFC 9768; line anchors in
    `doc/project/evidence/model/tcp/notes.md` and `results.md` differ from their text. Two
    black-box rounds checked the 22 new and changed tests (packets `s9dr-01`, `s9dr-02`,
    `s9dr2-01`): the MSS tests of `mssOptionFollowsPathMtu` report an MTU of 800, because Linux
    keeps no path MTU below 552; the D-SACK tests observe SACK-Permitted; the Linux test of
    `synAckTsecrCheck` checks the SYN that follows the RST; the last two changes (a title and a
    copied assertion of the black-hole tests) were made as the reviewer gave them. The user
    approved the design and the diff (gate A) on 2026-12-17 ("Yes").
  - Landing of group 4 (prepared on 2026-12-17, brief `s9d-landing-brief.md`, `runs/s9-land4`): on
    origin/master, the record of group 3; a commit `tests: comment:` (README counts false before
    the group); one commit for each item in the order 26, 34, 35, 36 (two commits: the AccECN
    preparation without a change of results, then the default, which records the 4 fingerprint
    runs and pins the 6 statistical tests of a commit of the repository `statistics`), 44, 45 and
    46 (with the three LinuxTcp parameters), each with its tests and release note; the seven
    commits of failing tests of the group join their repairs. Then this record. The 23 commits of
    failing tests of the other groups stay on the branch for their repairs.
  - Group 4 done on 2026-12-17. The user approved the pull request (gate B, "Yes"); the statistics
    branch `topic/tcp-test-repairs` (`24750d399b`) was pushed first, then the INET branch; it landed
    through #1730 on 2026-12-17 (04:41 UTC, merge queue), after the push gates (`runs/s9d-gates`:
    both builds; the three project-wide scans as on master; check-source-seals, check-catalog and
    check-pull-request with the pin found; the 306 packetdrill wrappers in the image of the CI, 303
    PASS and the 3 expected failures; the fingerprint selection, 860 PASS and 0 FAIL) and a green CI;
    the workflow of the baselines put the statistics commit on its master with the mark
    `001cab105b`. The PSH repair of item 34 also changed the expected SYN line of three module tests
    in their master versions (`tcp_icmp_frag_syn_1`, `tcp_icmp6_frag_syn_1`,
    `tcp_fastopen_zerocopy_1`). On master the commits are `f19bf87101` (the record of group 3),
    `031283a1b9` (the comment commit), `7f5768a0bc` (26), `5ee7e53c4a` (34), `d7836b924f` (35),
    `addad0b0ad` and `29a1bc9a87` (36), `36fac7e56b` (44), `4586b9c3e4` (45), `768a03c0a6` (46) and
    the plan commit `11778521c8`; `git range-diff` shows each equal to the approved commit. Group 4
    used about 1.7 M tokens. Next: group 5 waits for the choice of the user.
  - Group 5, the sender, the persist timer and the close: the user chose it on 2026-12-17 ("Yes";
    about 2.5 M tokens estimated). Items 12, 15, 16, 20, 28, 32, 33 and 40; items 15 and 16 are
    large, and item 28 first checks its expected value against tcp_grow_skb() of Linux. One agent
    makes the preview and a series with one commit for each item (brief `s9e-agent-brief.md`,
    `runs/s9-e`), with the packetdrill wrappers in the image of the CI before gate A. The preview
    (`runs/s9-e/report.md`): the eight failing tests pass, item 15 by its second way; item 16 also
    moves a log line in three session tests; no packetdrill script fails; item 16 moves 15
    statistical tests (the state vector records FIN-WAIT-1 at the CLOSE) and item 33 moves 36
    fingerprint runs and 6 more statistical tests (TS.Recent from a resent segment changes the RTT
    samples), two re-records. The user accepted the seven recommendations of the preview (R18).
    Candidates of group 5 without a test: a CLOSE queued in SYN-RECEIVED (RFC 9293: processed after
    ESTABLISHED); the position of the forced PSH mark in an skb of several MSS; with
    tsRecentAfterAckCheck, an old copy that ends before RCV.NXT does not set TS.Recent. By R18
    the preview added `firstProbeFromDataWait` (LinuxTcp true) with two tests, and the rule of
    LinuxTcp under `tsRecentAfterAckCheck`. Two black-box rounds checked the 15 new and changed
    tests (packets `s9er-01`, `s9er2-01`): `TcpPushSegmentsOnWriteBoundaryLongWrite` offers three
    segments, so that a PSH at the end of a burst fails; the tests of TCP_NOTSENT_LOWAT separate the
    two wake rules (the mark raised to 8000; a write of 99000 bytes), and two that can not separate
    them say so; `tcp_notsent_lowat_1` keeps the delayed ACK on; the claim of Tcp.ned:530 states
    that the mark is also checked when it changes. The user approved the design and the diff
    (gate A) on 2026-12-17 ("yes").
  - Landing of group 5 (prepared on 2026-12-17, brief `s9e-landing-brief.md`, `runs/s9-land5`): on
    origin/master, the record of group 4; one commit for each item in the order 12, 15, 16, 20,
    28, 32, 33 and 40, each with its tests and release note (item 15, a definition without a
    change of behavior, may need none); the commit of item 16 pins the 15 statistical tests and the
    commit of item 33 records the 36 fingerprint runs and pins the 6 more statistical tests of
    commits of the repository `statistics`; the eight commits of failing tests of the group join
    their repairs. Then this record. The 15 commits of failing tests of the other groups stay on
    the branch for their repairs. The user approved the push (gate B) on 2026-12-17 ("I
    approve"). The CI of the first push of #1731 failed one statistical test, `examples/inet/
    bulktransfer -c lwip__inet` (a TcpLwip server and a Tcp client that closes with queued data,
    so its state vector moves by item 16): the runs of the landing lack the feature TcpLwip, so
    the selection gave an ERROR for each lwIP run, and the re-record missed the test. The landing
    series was built again with TcpLwip enabled, and its statistics commits record the test.
  - Group 5 done on 2026-12-17. After the failure of the first push, the user approved the
    force-push of both branches ("Yes"); the statistics branch `topic/tcp-test-repairs`
    (`d93928e393`, `83e76b1e1a`) was pushed first, then the INET branch; it landed through #1731 on
    2026-12-17 (12:28 UTC, merge queue), after the push gates (`runs/s9-land5-gates`: both builds;
    the three project-wide scans as on master; check-source-seals, check-catalog and
    check-pull-request with the pins found; the 306 packetdrill wrappers in the image of the CI,
    303 PASS and the 3 expected failures; the fingerprint selection, 860 PASS and 0 FAIL; the lwIP
    runs apart, with TcpLwip enabled) and a green CI; the workflow of the baselines put the two
    statistics commits on its master (`be06ac8475`, `f880f31200`) with the mark `570411e40b`.
    No test of master had to change. On master the commits are `7f22af7e57` (the record of group 4),
    `46b2295941` (12), `cc486fa643` (15), `a03edeaf49` (16), `d4e955327c` (20), `18649876e1`
    (28), `ab358b029b` (32), `5df2accf1b` (33), `f063ff9921` (40) and the plan commit
    `7a6df21914`; `git range-diff` shows each equal to the approved commit. Group 5 used about
    1.5 M tokens. Lesson: a landing worktree enables TcpLwip before the selection and the
    re-record, because an ERROR of an lwIP run hides a moved result. Next: group 6 waits for the
    choice of the user.
  - Group 6, the receive window, the buffers and the ACKs: the user chose it on 2026-12-17 ("Yes";
    about 1.5 M tokens estimated). Items 13, 14, 37, 39 and 43; item 43 chooses the automatic
    window scale of the default where RFC 7323 leaves it free. One agent makes the preview and a
    series with one commit for each item (brief `s9f-agent-brief.md`, `runs/s9-f`), with the
    packetdrill wrappers in the image of the CI before gate A and the selection with TcpLwip
    enabled.
    The preview (`runs/s9-f/report.md`): the eight failing tests pass; five more tests change by a
    repair (`tcp_rcvbuf_lock_1`, `tcp_rcvbuf_shrink_2`, `tcp_rcvbuf_truesize_1`, `tcp_rcv_wscale_1`,
    `tcp_linux_defaults_1`); packetdrill 303 PASS; no fingerprint and no statistical result moves,
    with the lwIP runs. Candidates of group 6 without a test: SO_RCVBUF on an open connection does
    not set the clamp (Linux tcp_set_rcvbuf()); check 2 of tcp_grow_window(); the clamp to the
    full space at establishment (tcp_init_buffer_space()); by R20.7 two more: the model lacks
    rcv_ssthresh = min(window_clamp, 2 * advmss) of tcp_clamp_window() (tcp_input.c:795-796); the
    arrival at which the model drops under an overflow of a locked buffer is not checked against
    tcp_try_rmem_schedule(). R20.7 as first written (reads after the ACKs of a burst) overflows the
    8000-byte buffer of the two tests, so they write one segment at a time and read 0.5 ms after
    each arrival and its ACK. The preview with R20 is `s9f-series` `9729491c89`. Black-box round 1
    (packets `s9fr-01`, `s9fr-02`, 14 tests): 11 OK; `tcp_rcvbuf_truesize_1` takes a buffer of
    102000 bytes, so that a truesize without page rounding fails; `TcpWindowAutoTuningOn` names the
    free buffer; `tcp_linux_defaults_1` sets the first windows of Linux (R20.8: 64240, and 65160
    for the passive open, whose MSS is 1448). Round 2 (`s9fr2-01`, 4 tests): all OK; its two text
    points made as the reviewer gave them. The series is `ea90737c94`. The user approved the design
    and the diff (gate A) on 2026-12-17 ("I approve"), with about 0.2 M tokens more for the landing
    (group 6 about 2.1 M).
  - Landing of group 6 (prepared on 2026-12-17, brief `s9f-landing-brief.md`, `runs/s9-land6`): on
    origin/master, the record of group 5; the `tests: comment:` commit; one commit for each item in
    the order 13, 14, 37, 39 and 43, each with its tests and release note; the five commits of
    failing tests of the group join their repairs; no fingerprint and no statistical result moves,
    checked with TcpLwip enabled. Then this record. The 10 commits of failing tests of the other
    groups stay on the branch for their repairs.
  - Group 6 done on 2026-12-17. The user approved the pull request (gate B, "I approve"); no
    statistics push was needed; it landed through #1732 on 2026-12-17 (16:52 UTC, merge queue), after
    the push gates (`runs/s9-land6-gates`: both builds; the three project-wide scans as on master;
    check-source-seals, check-catalog and check-pull-request; the 306 packetdrill wrappers in the
    image of the CI, 303 PASS and the 3 expected failures; the fingerprint selection with TcpLwip,
    866 PASS and 0 FAIL, the lwIP runs included) and a green CI. The master version of
    `tcp_rcvbuf_autotune_1` expects the offer of item 13 (10000) until item 39 replaces the file;
    item 43 changed the unreleased note `tcp-window-scale-auto.txt`. On master the commits are
    `99edd8673e` (the record of group 5), `b52dc7fb56` (the comment commit), `373b0ff884` (13),
    `8ab94cd13d` (14), `ecdbfb92a1` (37), `3b19a5cc99` (39), `f941d50af8` (43) and the plan commit
    `af2232b7f6`; `git range-diff` shows each equal to the approved commit. Group 6 used about
    2.1 M tokens. Next: group 7 (ECN, AccECN and DCTCP), which the user chose.
  - Group 7, ECN, AccECN and DCTCP (items 11, 17 and 27): the preview started on 2026-12-17 after
    the landing of group 6, as the user agreed (about 1.0 M tokens estimated). One agent makes the
    preview and a series with one commit for each item (brief `s9g-agent-brief.md`, `runs/s9-g`),
    with the packetdrill wrappers in the image of the CI before gate A and the selection with
    TcpLwip enabled; item 17 moves the DCTCP results.
    The preview (`runs/s9-g/report.md`): the seven failing tests pass; no other test changes its
    result; packetdrill 303 PASS; item 17 moves `examples/inet/dctcp -c DcTcpIncast` and item 27
    `dctcp -c TcpRenoIncast` and `redmarker -c TcpSender1`. A new finding with evidence: TcpTahoe,
    TcpVegas, TcpWestwood and TcpNoCongestionControl negotiate ECN and send ECT(0), but ignore ECE
    (RFC 3168 section 6.1.2), now finding 61. The user accepted the five recommendations as R21
    on 2026-12-17 ("Yes"); the preview agent adds R21.1, R21.2 and R21.4. Candidates of group 7
    without a test: the increment-triggered ACK of AccECN (in the plan before); Linux grows no cwnd on
    any ACK of its CWR state, up to an ACK above high_seq, and reduces by PRR, where the model cuts at
    once and grows on later ACKs without ECE (the same with classic ECN, different with AccECN).
    With R21 the series is `s9g-series` `f061744763` (the parameter `accEcnChangeTriggeredAck`,
    LinuxTcp "linux", with two tests; DcTcp without growth on ECN-Echo ACKs; `dctcpAlpha` and
    `dctcpGamma`). Black-box round 1 (packet `s9gr-01`, 4 tests): none OK; the AccECN tests observe
    their codepoints, and the test of the RFC value sends a third segment after the CE one;
    TcpConnection.ned documents the signals load and calcLoad; the DcTcp gain tests mark only the
    first flight, so that a sender with the one-MSS floor of RFC 3168 passes. The series is
    `21ffba48e5`. Round 2 (`s9gr2-01`): the test of the Linux value OK; the last repairs made as
    the reviewer gave them (the test of the RFC value marks a second CE segment and sends a fourth;
    `DcTcpGRfc8257` checks a marked window; the Linux sentences of the gain tests; a `tests:
    comment:` commit names 1/16 as RFC 8257 does). The series is `509d37f6c5`. The user approved the
    design and the diff (gate A) on 2026-12-17 ("Yes"), with about 0.2 M tokens more for the
    landing (group 7 about 1.4 M).
  - Landing of group 7 (prepared on 2026-12-17, brief `s9g-landing-brief.md`, `runs/s9-land7`): on
    origin/master, the record of group 6; the `tests: comment:` commit; one commit for each item in
    the order 11, 17 and 27, each with its tests and release note; the commit of item 17 records the
    fingerprints of `dctcp -c DcTcpIncast` and pins its statistical test, and the commit of item 27
    records those of `dctcp -c TcpRenoIncast`, `redmarker -c TcpSender1` and `DcTcpIncast` again and
    pins their statistical tests, in commits of the repository `statistics`; the three commits of
    failing tests of the group join their repairs; checked with TcpLwip enabled. Then this record.
    The 7 commits of failing tests of the other groups stay on the branch for their repairs.
  - Group 7 done on 2026-12-17. The user approved the pull request (gate B, "Yes"); the statistics
    branch `topic/tcp-test-repairs` (`52a3da7f05`, `6bf29e4391`) was force-pushed first with a lease
    (its old commits of group 5 were on statistics master already), then the INET branch; it landed
    through #1733 on 2026-12-17 (21:49 UTC, merge queue), after the push gates (`runs/s9-land7-gates`:
    both builds; the three project-wide scans as on master; check-source-seals, check-catalog and
    check-pull-request with the pins found; the 306 packetdrill wrappers in the image of the CI, 303
    PASS and the 3 expected failures; the fingerprint selection with TcpLwip, 866 PASS and 0 FAIL)
    and a green CI; the workflow of the baselines kept the two statistics commits on its master,
    with the mark `3fd51e7dc3`. On master the commits are `4c2a7d22c2` (the record of group 6),
    `2a4d2e16cf` (the comment commit), `f75d2682e1` (11), `4af3ada3be` (17), `dd9b45db5c` (27) and
    the plan commit `74e0ebafda`; `git range-diff` shows each equal to the approved commit. Group 7
    used about 1.4 M tokens. Next: groups 8 and 9 by R19, and the findings 60 and 61, which have no
    group yet; the choice of the user.
  - Groups 8 (the reports to the application: items 21, 22, 23, 41, 42 and 52) and 9 (TcpWestwood:
    item 29): the user chose them on 2026-12-17 ("Yes"; about 1.2 M and 0.4 M tokens estimated),
    with the two previews at the same time, because they change different files; the landings
    follow one another. Briefs `s9h-agent-brief.md` (`runs/s9-h`, `wt-s9-h`) and `s9i-agent-brief.md`
    (`runs/s9-i`, `wt-s9-i`); the design is R19; only the agent of group 8 uses the packetdrill job
    copy, and the landing of group 9 runs the wrappers.
    The preview of group 9 (`runs/s9-i/report.md`): the failing test passes; no other test changes
    its result; nothing moves; no packetdrill wrapper runs TcpWestwood; but in the module test
    `tcp_algorithm_westwood` the lossy runs take more timeouts (5 %: 18 → 52, the last ACK at 64.88 s
    instead of 27.91 s), because TcpWestwood now has the recover check of RFC 6582 without its
    partial ACK. The user accepted the three recommendations as R22 on 2026-12-18 ("Agreed").
    With R22 (`runs/s9-i/r22-report.md`) the lossy runs of `tcp_algorithm_westwood` take fewer
    timeouts than at the tip (5 %: 14), and the seven runs of `tcpclientserver -c inet-westwood`
    move. Item 29 is three commits (`runs/s9-i/split-report.md`; TR-BASELINE-ATTRIBUTION): the
    recover check with the flag (44 lines, no tested move), the deflation at the end of a fast
    recovery (7 lines; moves six runs) and the partial ACK (29 lines; moves seven); the series is
    `s9i-series` `b6ce5e7a5b`. Its two tests change one sentence each, so no review round of S9.
    The user approved the design and the diff of group 9 (gate A) on 2026-12-18 ("I approve"), with
    about 0.1 M tokens more for the landing (group 9 about 0.8 M); it lands after group 8, with the
    re-records of the inet-westwood runs at parts 2 and 3 of item 29.
  - Landing of group 9 (prepared on 2026-12-18, brief `s9i-landing-brief.md`, `runs/s9-land9`): on
    origin/master, the record of group 8; the `tests: comment:` commit; item 29 in three commits
    (the recover check, with the commit of the failing test; the deflation at the end of a fast
    recovery; the partial ACK); the commits of parts 2 and 3 record the fingerprints of
    `tcpclientserver -c inet-westwood` and pin its statistical test, in two commits of the repository
    `statistics`; the existing release note of BD-39 changes, and a new note covers parts 2 and 3.
    Then this record. No commit of failing tests is left on the branch.
  - Group 9 done on 2026-12-18. The user approved the pull request (gate B, "Approved"); the
    statistics branch `topic/tcp-test-repairs` (`9899ec9190`, `c6c6e54d63`) was pushed first, then
    the INET branch; the required check "Attribution runs" failed once, because the CI runner could
    not clone the statistics repository ("fatal: early EOF"), and passed when the lead ran the job
    again; it landed through #1738 on 2026-12-18 (09:51 UTC, merge queue), after the push gates
    (`runs/s9-land9-gates`: both builds; the three project-wide scans as on master;
    check-source-seals, check-catalog and check-pull-request with the pins found; the 306 packetdrill
    wrappers in the image of the CI, 303 PASS and the 3 expected failures; the fingerprint selection,
    8 PASS); the workflow of the baselines kept the two statistics commits on its master, with the
    mark `a1d1866c5f`. On master the commits are `b8461e9626` (the record of group 8), `0a9e9b7f76`
    (the comment commit), `339bfc27d9`, `65db21b886` and `1c82bdda78` (item 29) and the plan commit
    `7c76c545c6`; `git range-diff` shows each equal to the approved commit. Group 9 used about 0.8 M
    tokens.
  - State of S9 on 2026-12-18: each finding of the list S9 that has a failing test is repaired and
    landed (49 findings, through #1724 and #1728 to #1738); no commit of failing tests is left on the
    branch. Left: items 3 to 10 (each needs a test before its repair), the findings 60 (the first
    window of LinuxTcp) and 61 (classes that negotiate ECN but ignore ECE), which have no failing
    test yet, and the candidates without a test of each group; item 53 is withdrawn. Next: the choice
    of the user between these findings and step S10.
    The user chose S10 on 2026-12-19 (R24): the ten findings and the candidates moved to
    [tcp-model-findings.md](../pending/tcp-model-findings.md); S9 has no open item.
    The preview of group 8 (`runs/s9-h/report.md`): the seven failing tests pass; no other test
    changes its result; packetdrill 303 PASS (the tcp_info scripts and the 21 zero-copy scripts
    pass); nothing moves. The user accepted the five recommendations as R23 on 2026-12-18 ("I
    approve"). Candidates of group 8 without a test: `retrans` without SACK; the keepalive probes in
    `probes`; the condition of Linux that cwnd does not limit the sender (R23.1); the time can start
    at a zero-window probe octet; the fresh-socket reply keeps the sentinels of cwnd, ssthresh,
    srtt, rexmitCount, numRtos and retrans, and a closed connection replies as a fresh socket; a held
    Fast Open completion is lost when the connection ends before the ACK; a zero-copy SEND before
    ESTABLISHED without Fast Open completes at its end.
    With R23 the series of group 8 is `s9h-series` `6a5ed8e711` (the new test
    `tcp_fastopen_zerocopy_2` of the rejected Fast Open data; the three ledger citations); black-box
    round 1 (packet `s9hr-01`, 7 tests): all OK. The user approved the design and the diff (gate A)
    on 2026-12-18 ("I approve").
  - Landing of group 8 (prepared on 2026-12-18, brief `s9h-landing-brief.md`, `runs/s9-land8`): on
    origin/master, the record of group 7; the `tests: comment:` commit; one commit for each item in
    the order 21, 22, 23, 41, 42 and 52, each with its tests and release note; the six commits of
    failing tests of the group join their repairs (the msg change of the failing commit of item 23
    and the citation of `tcp_rcv_space_3` go into the commit of item 23); no fingerprint and no
    statistical result moves, checked with TcpLwip enabled. Then this record. The commit of failing
    tests of group 9 stays on the branch for its repair.
  - Group 8 done on 2026-12-18. The user approved the pull request (gate B, "Yes"); no statistics
    push was needed; it landed through #1734 on 2026-12-18 (08:37 UTC, merge queue), after the push
    gates (`runs/s9-land8-gates`: both builds; the three project-wide scans as on master;
    check-source-seals, check-catalog and check-pull-request; the 306 packetdrill wrappers in the
    image of the CI, 303 PASS and the 3 expected failures; the fingerprint selection with TcpLwip,
    874 PASS and 0 FAIL) and a green CI. On master the commits are `c797d0620a` (the record of
    group 7), `8db4d8ac69` (the comment commit), `c359ce8e49` (21), `cc35902083` (22), `46eb99f9d9`
    (23), `d7c743017b` (41), `8659a8539c` (42), `999101fa53` (52) and the plan commit `b239b46573`;
    `git range-diff` shows each equal to the approved commit. Group 8 used about 1.05 M tokens.
    Next: the landing of group 9.
  - Group 7, ECN, AccECN and DCTCP (items 11, 17 and 27), follows group 6: the user agreed on
    2026-12-17 (about 1.0 M tokens estimated). Its preview starts after the landing of group 6,
    because items 11 and 37 change the same decision of an ACK. Group 8 can prepare beside another
    group, because it changes no segment. The user decided groups 8 and 9 by R19 (2026-12-17):
    the repair of item 29, and Linux for the reports of group 8. Candidates of group 8 without a
    test: `retrans` without SACK; the keepalive probes in `probes`.
  - Candidates of group 3 without a test (continued): Tcp.ned:534 calls the initial window 4380 bytes
    "the upper bound of RFC 5681 section 3.1", where RFC 5681 gives 3 * SMSS (4344 bytes with
    timestamps) and 4380 is the bound of RFC 3390 (found in review round 3 of group 3).
  - Collected in S2c (the reports `runs/s2c-g1` to `runs/s2c-g5` of the evidence folder give the
    evidence of each):
    1. F-g5-1, a failing test (`tcp_pmtud_restore_1`): a segment that fills a gap and covers all
       the out-of-order data gets its ACK after 200 ms (rfc5681.txt:431-433 SHOULD at once; Linux
       tcp_input.c:5643-5650); cause TcpConnectionRcvSegment.cc:752; small.
       **Repaired** (decision R8, 2026-12-10) by the commit "tcp: fix: a segment that fills a gap
       and ends with the out-of-order data gets an immediate ACK": the receiver reads before the
       insert whether out-of-order data waits above rcv_nxt. New test `tcp_gapfill_ack_2`; release
       note `doc/whatsnew/fixes/tcp-gap-fill-ack.txt`. Evidence: `f-g5-1-evidence.md` and
       `runs/f-g5-1-*` of the evidence folder (dumps, time-sequence plots, gates). No fingerprint
       run and no statistical test moves (133 and 104 of the selection of the CI pass). Landed
       through #1639 as `347c9394e4`.
    2. TLP probes before any RTT sample, and its PTO without SRTT is the RTO (RFC 8985: "MUST skip
       sending a loss probe", rfc8985.txt:995-1003; the PTO SHOULD be 1 s, rfc8985.txt:955-957).
       The finding of `tcp_tlp_3` (A6, S3); eight tests turn TLP off for it.
       **Repaired** in group 2 of S9: no probe without a new RTT sample, the RTO re-armed to now +
       RTO, a PTO of 1 s without SRTT; LinuxTcp keeps the Linux probe by `tlpRule` (R15); the
       eight tests keep TLP off for good (R15.2). Landed through #1728 as `daf2123dc9`.
    3. TLP acts in the DupThresh mode (RFC 8985: TLP requires RACK, rfc8985.txt:499).
    4. No PTO is armed on an ACK of new data while a probe is out (RFC 8985 restarts it,
       rfc8985.txt:935-938, 987-993).
    5. The rule "rfc" does not hold after an RTO with SACK: `tcp_sack_5` sends 3501:4001 with cwnd
       1000 at SND.UNA 2501 (rfc5681.txt:152-154).
    6. PRR counts lost bytes as in flight after a tail loss probe (`tcp_sack_1`; rfc9937.txt:480-483).
    7. RACK and equal send times: a retransmission sent at the same instant as new data counts as
       older, so it is retransmitted again and comes back as a D-SACK (rfc8985.txt:680-692).
    8. A RACK retransmission carries SACKed data (`tcp_dsack_3`, default trace; rfc6675.txt:299-309).
    9. The cwnd of NewReno at a full ACK is min(ssthresh, FlightSize + SMSS), where RFC 6582 says
       max(FlightSize, SMSS) + SMSS (Rfc6582Recovery.cc:59-61; rfc6582.txt:263-266).
    10. Minor: RACK logs a segment as lost by time that the same ACK acknowledges.
        Items 3 to 10 moved to [tcp-model-findings.md](../pending/tcp-model-findings.md) by R24 (its items 1 to 8).
  - Collected in S3 (reports `runs/s3-a` to `runs/s3-d` of the evidence folder; the outputs of the
    failing tests in `runs/s3-*/findings/`; each item has its own commit of failing tests on the
    branch, which lands with its repair):
    11. F-s3a-1: no change-triggered ACK of AccECN, CE data after a packet that was not CE
        (rfc9768.txt:1553-1555; `tcp_accecn_1`, `_8`, `tcp_accecn_option_1`, `_2`); small.
        **Repaired** in group 7 of S9: the change-triggered ACK of RFC 9768; LinuxTcp keeps the rule of
        Linux by `accEcnChangeTriggeredAck` (R21.1). Landed through #1733 as `f75d2682e1`.
    12. F-s3a-2: no PSH on a record that TCP_CORK held (Tcp.ned:529; Linux tcp.c:750-751;
        `tcp_eor_1`); small.
        **Repaired** in group 5 of S9: the segment that ends a held record carries PSH. Landed
        through #1731 as `46b2295941`.
    13. F-s3c-1: no receiver SWS avoidance in the window paths that count truesize (MUST-39,
        rfc9293.txt:2274-2276; Linux tcp_output.c:3394-3395; `tcp_socket_rcvbuf_1`,
        `tcp_rcvbuf_truesize_1`, `tcp_rcvbuf_autotune_2`); small.
        **Repaired** in group 6 of S9: a locked or auto-tuned buffer selects the window as Linux
        __tcp_select_window() without a shrink (R20.1). Landed through #1732 as `373b0ff884`.
    14. F-s3c-2: `windowShrinkAllowed` shrinks without a window scale (Tcp.ned:503;
        ip-sysctl.rst:1213-1216; new `tcp_rcvbuf_shrink_4`); small.
        **Repaired** in group 6 of S9: the shrink only with a non-zero window scale. Landed through
        #1732 as `8ab94cd13d`.
    15. F-s3c-3: snd_max falls at each zero-window probe (TcpConnectionState.msg:144;
        `tcp_snd_max_2`); large, or a `.msg` comment that defines the fall.
        **Repaired** in group 5 of S9 by the comment (R18.1): the fall of the probe octet to SND.UNA
        is defined, and `tcp_snd_max_2` accepts it. Landed through #1731 as `cc486fa643`.
    16. F-s3c-4: a CLOSE with queued data enters FIN-WAIT-1 only when the FIN leaves
        (rfc9293.txt:3149-3153; new `Rfc9293CloseWithQueuedData`); large.
        **Repaired** in group 5 of S9: a CLOSE in ESTABLISHED enters FIN-WAIT-1 at once (R18.2); the
        commit pins 16 statistical tests, with `bulktransfer -c lwip__inet`, which the CI found.
        Landed through #1731 as `a03edeaf49`.
    17. F-s3b-1: DCTCP.Alpha starts at 0 (rfc8257.txt:345-347; new `Rfc8257AlphaStartsAtOne`);
        small; the DCTCP fingerprints move.
        **Repaired** in group 7 of S9: DCTCP.Alpha starts at 1; the field is `dctcpAlpha` (R21.3).
        Landed through #1733 as `4af3ada3be`.
    18. F-s3b-2: Limited Transmit data counts in FlightSize at the start of a recovery
        (`Rfc5681LimitedTransmitBeyondWindow`, RACK; a new test of the DupThresh mode); small.
        Decided by R9: with RACK and without SACK, the Limited Transmit data is the data that the
        sender sent beyond SND.UNA + cwnd at the ACKs that led to the recovery (RFC 3042 section
        2; RFC 5681 section 3.2; RFC 6675 does not apply with RACK, RFC 8985 section 9.2), and
        only that data stays out of FlightSize, whatever bytesInFlightRule is (the code of BD-74
        measures with getBytesInFlight(), which is the pipe under "linux", so nothing counts and
        the model gives 6500 where the RFC gives at most 5500). Data that lies beyond cwnd only
        because cwnd fell, after a timeout or an earlier recovery, stays in FlightSize: the
        formula min(SND.MAX - SND.UNA, cwnd) of the first recommendation would cut it (for
        example 7240 to 2896 after a timeout in TcpDropBeyondWindowEdgeDrop). In the DupThresh
        mode (RFC 6675), every byte that step (3) sends stays out (at most 4500 in the same
        scenario).
        The repair moves ssthresh in more tests than the two of this item, and none of them
        pins it; `Rfc6937PrrQuotaInSegments` needs a new scenario with the repair, because
        with 5500 its quota shows no rounding (its description already gives 6000 where the
        model gives 6500 since BD-74). The list: `runs/s3-lt/findings/` of the evidence folder.
        **Repaired** in group 2 of S9 in three commits (`ffd41a9332` prepares, `a5b898ff62` the
        DupThresh rule, then the RACK rule); `Rfc6937PrrQuotaInSegments` needed no new scenario
        (S6 had replaced it), and `Rfc5681LimitedTransmitBeyondWindow` accepts up to 6000 (review
        round 1). Landed through #1728 as `bceee47590`.
    19. F-s3b-3: CUBIC computes ssthresh from a cwnd that grew above the flight (MUST,
        rfc9438.txt:663-668; new `tcp_cubic_flight_size_1`); small in code, large in reach.
        **Repaired** in group 3 of S9: ssthresh = max(FlightSize x beta, 2 x SMSS) at a loss, at ECE and
        at a timeout; LinuxTcp keeps the Linux rule by `ssthreshRule` (R16). Landed through #1729 as
        `f17730cc61`.
    20. F-s3d-1: TCP_MAXSEG on an open connection changes the MSS (TcpCommand.msg:223-226; Linux
        tcp.c:3833; `tcp_maxseg_1`); small.
        **Repaired** in group 5 of S9: the option changes the MSS only before the SYN of the peer
        (R18.7). Landed through #1731 as `d4e955327c`.
    21. F-s3d-2: the sndbuf-limited time starts at the block and misses a transmission after it
        (Linux tcp_output.c:2176-2200; new `tcp_sndbuf_limited_2`, `_3`); small.
        **Repaired** in group 8 of S9: the time starts at a transmission of new data that leaves no
        unsent data (R23.1). Landed through #1734 as `c359ce8e49`.
    22. F-s3d-3: STATUS gives backoff and probes 4294967295 and reordering 0 on a fresh socket,
        where Linux gives 0, 0 and 3 (tcp.c:462, 4225, 4240, 4257-4258; tcp_ipv4.c:3446;
        `tcp_status_2`); small.
        **Repaired** in group 8 of S9: backoff 0, probes 0, reordering `dupthresh` (R23.2). Landed
        through #1734 as `cc35902083`.
    23. F-s3d-4: the zerocopy completion comes at the transmission, not at the end of the SEND on
        a copying device (Linux tcp.c:1154-1157, 1418-1420; `tcp_zerocopy_1`); small.
        The failing commit of `tcp_zerocopy_1` adds 3 lines to TcpCommand.msg after line 308 and
        changes lines of TcpZerocopyTag.msg, so at its landing it must also move the citations of
        the later lines in `tcp_accecn_option_10`, `tcp_reordering_1`, `tcp_sndbuf_limited_1` and
        `tcp_fastopen_zerocopy_1`, which give the numbers of master (found at the landing of S6),
        and in `tcp_rcv_space_3` (skRcvbuf and bytesReceived; found in S8).
        **Repaired** in group 8 of S9: the completion at the end of the SEND. Landed through #1734 as
        `46eb99f9d9`.
    24. F-s3d-5: a D-SACK without outstanding data raises the reordering degree (Linux
        tcp_input.c:1514-1518, 2252-2253; new `tcp_reordering_5`); small.
        **Repaired** in group 2 of S9: no raise when no data was outstanding before the ACK.
        Landed through #1728 as `9131e0e72a`.
    25. Item 2 gets the new test `tcp_tlp_7` (no probe before an RTT sample).
    26. F-s4c-1 (found in S4, added by the user's decision): with alignOptions on, a SYN-ACK with
        SACK-Permitted and no timestamp gets no NOPs before SACK-Permitted (Tcp.ned:487; Linux
        tcp_output.c:663-664, 750-756; new `tcp_options_align_3`, the SYN of the client is right);
        the alignment tests ts_support of the host, not the timestamp of the segment; small.
        **Repaired** in group 4 of S9: the NOPs follow the options of the segment, also before a
        timestamp (R17.1). Landed through #1730 as `7f5768a0bc`.
    27. F-s4a-1 (found in S4): cwnd grows on the ECE ACKs after an ECN reduction ("SHOULD NOT
        increase the congestion window in response to the receipt of an ECN-Echo ACK packet",
        rfc3168.txt:970-972; Linux tcp_input.c:3868-3874; `tcp_ecn_reno_1`, `tcp_ecn_newreno_1`; also
        TcpCubic); processEce() returns false for an ECE ACK inside the reaction window, and the
        growth runs; small.
        **Repaired** in group 7 of S9: an ECN-Echo ACK grows no cwnd, in TcpReno, TcpNewReno, TcpCubic
        and DcTcp (R21.2). Landed through #1733 as `dd9b45db5c`.
    28. F-s5e-1 (found in S5): a long write gets PSH only at its end, where Linux sets the forced
        PSH on every second full skb (tcp.c:687-695, 1388-1393; size goal from the MSS less the option
        bytes, tcp.h:840-848; `TcpPushSegmentsOnWriteBoundaryLongWrite`); the model computes the size
        goal from an MSS of 1460 and puts the mark where no segment ends; small. Check the expected
        value again before the repair (found in S8, `runs/s8-b/notes/item-28-tcp-grow-skb.txt`):
        Linux 7.1.3 also has tcp_grow_skb() in tcp_write_xmit() (tcp_output.c:2923-2947, 3017-3019),
        which pulls the next skb into a marked head and splits it, and tso_fragment() keeps PSH only
        on the second part (tcp_output.c:2425-2428), so in the scenario of the test Linux can set
        PSH on fewer segments than every second. Since S8, `tcp_push_write_2` pins only the PSH
        marks that Linux sets in every case, so it no longer moves with this repair.
        **Repaired** in group 5 of S9: the size goal from snd_effmss; the test requires PSH on
        segments 2 and 17, which both forms of Linux set (R18.3). Landed through #1731 as
        `18649876e1`.
    29. F-s5r1-1 (found in S5): with recover set at each fast retransmit (RFC 6582 step 2,
        rfc6582.txt:243-250), TcpWestwood starts a second fast retransmit at the third duplicate ACK
        below recover, because it sets recover only at a timeout
        (`Rfc6582WestwoodOneFastRetransmitPerWindow`); small (recover at the fast retransmit, as
        TcpTahoe); TcpWestwood has no RFC (Tcp.ned:327-329) and the test has an open OVERSPEC for S7,
        so the user decides between this repair and a test narrowed to the case after a timeout.
        **Repaired** in group 9 of S9 (R19.4, R22): recover at each fast retransmit, cwnd = ssthresh
        only at the end of a fast recovery, and the partial ACK of RFC 6582, in three commits. Landed
        through #1738 as `339bfc27d9`, `65db21b886` and `1c82bdda78`.
    30. F-s5g-1 (found in S5): the HyStart round of TcpCubic does not reset below the low window,
        so a fresh round starts at 16 segments and slow start ends early; Linux resets the round before
        it checks the low window (tcp_cubic.c:389-394, 432-443; `TcpCubicHystartLowWindowLinux`:
        ssthresh 34788 against 46372); small; HyStart-on configurations may move their fingerprints.
        **Repaired** in group 3 of S9: the low-window check after the round reset, in
        `hystartUpdate()`. Landed through #1729 as `e9944a73d8`.
    31. F-s5i-1 (found in S5): the undo of a spurious reduction by D-SACK waits for the next ACK
        that moves SND.UNA, where Linux undoes at the ACK that brings the D-SACK (tcp_input.c:111,
        1516-1518, 2922-2933, 3416-3417; Tcp.ned:361, 550; `TcpLossUndoEnabledOnDsack`: 40.1 ms
        late; at the end of a transfer no such ACK comes); small (run the undo check after the SACK
        processing of an ACK with a D-SACK).
        **Repaired** in group 2 of S9: the undo at the ACK that brings the D-SACK. Landed through
        #1728 as `d32c7a143d`.
    32. F-S6-1 (found in S6): the first zero-window probe goes one RTO after the data waits, where
        RFC 9293 says that a sender "SHOULD send the first zero-window probe when a zero window has
        existed for the retransmission timeout period" (SHLD-29, rfc9293.txt:2189-2190; Linux
        include/net/tcp.h:1637-1640, 1653-1658); startPersistTimer() always waits one RTO
        (TcpAlgorithmBase.cc:776-792); `tcp_persist_4` (probe at 10.001, model 11.001); small.
        **Repaired** in group 5 of S9: the first probe one RTO after the start of the zero window;
        LinuxTcp keeps the timer of Linux by `firstProbeFromDataWait` (R18.4). Landed through #1731
        as `ab358b029b`.
    33. F-S6-2 (found in S6): TS.Recent is not taken from the segment that a lost ACK made the
        sender send again (RFC 7323 section 4.3 rule (2), rfc7323.txt:923-927; Linux
        tcp_input.c:4816, 4092, 4316-4317); the model updates TS.Recent only after the window test
        (TcpConnectionRcvSegment.cc:193-197); `tcp_ts_recent_1` (echo 4000, model 1000); small.
        **Repaired** in group 5 of S9: TS.Recent before the acceptability test, as appendix D; under
        `tsRecentAfterAckCheck` (LinuxTcp) only from a copy that ends at RCV.NXT (R18.5); the commit
        records 36 fingerprint runs and pins 10 statistical tests. Landed through #1731 as
        `5df2accf1b`.
    34. F-S6-3 (found in S6): a SYN that carries all the queued data has no PSH, where MUST-61 asks
        for it (rfc9293.txt:2486-2490; Tcp.ned:523; Linux sets only the SYN flags,
        tcp_output.c:4229, 4365, so the RFC decides by D2-B); sendSyn() sets no PSH, only
        sendSegment() applies MUST-61; ten tests: `tcp_fastopen_1`, `tcp_fastopen_cookie_len_1`,
        `tcp_fastopen_exp_1`, `tcp_fastopen_nocookie_1`, `tcp_fastopen_nocookie_2`,
        `tcp_fastopen_rexmit_1`, `tcp_fastopen_syn_data_1`, `tcp_fastopen_blackhole_2`,
        `tcp_syn_data_drop_1`, `tcp_syn_text_1`; small.
        **Repaired** in group 4 of S9: PSH on a SYN that carries all the queued data; LinuxTcp keeps
        the SYN without PSH by `pushSegmentsOnWriteBoundary`. Landed through #1730 as `5ee7e53c4a`.
    35. F-S6-4 (found in S6): one timeout of a Fast Open SYN must turn Fast Open off on the path
        (RFC 7413 section 4.1.3.1, rfc7413.txt:534-537, 544-546; section 7.1, 1043-1047; decision
        R10.8); the model detects the black hole only at the second timeout and sends the next SYN
        with cookie and data (TFO_BLACKHOLE_REXMIT_COUNT, TcpConnection.h:46;
        TcpConnectionRcvSegment.cc:2112-2117); `tcp_fastopen_blackhole_3` (new); small.
        **Repaired** in group 4 of S9: the first timeout records the black hole. Landed through #1730
        as `d7836b924f`.
    36. F-S6-6 (found in S6): a SYN repeated in SYN-RECEIVED gets the plain ACK
        <SEQ=SND.NXT><ACK=RCV.NXT><CTL=ACK> (RFC 9293 section 3.10.7.4, rfc9293.txt:3523-3527;
        decision R10.4), where the model with its default resendSynAckForRepeatedSyn = true sends
        the SYN-ACK again, as Linux tcp_check_req() (Tcp.ned:494; tcp_minisocks.c:726-753);
        `tcp_syn_5`, `tcp_syn_6`, `tcp_syn_9`, `tcp_fastopen_srvdata_2`; small (default false;
        LinuxTcp.ned:91 keeps true).
        **Repaired** in group 4 of S9 in two commits (`addad0b0ad` prepares the AccECN rules; then the
        default false, which records 4 fingerprint runs and pins 6 statistical tests); a server in
        AccECN mode still sends the SYN-ACK again (R17.4). Landed through #1730 as `29a1bc9a87`.
    37. F-s6c-1 (found in S6): with adaptiveDelayedAcks outside the pingpong mode, Linux ACKs a
        short or pushed segment at the read that empties the receive queue (ICSK_ACK_PUSHED,
        tcp_input.c:277-278, 303-307; __tcp_cleanup_rbuf(), tcp.c:1552-1573; rule D4, decision
        R10.11); the model waits for the ATO (TcpAlgorithmBase.cc:906-926);
        `TcpAdaptiveDelayedAcksLinuxRead` (new); small.
        **Repaired** in group 6 of S9: an explicit READ that empties the receive queue sends the
        delayed ACK of a short or pushed segment (R20.4). Landed through #1732 as `ecdbfb92a1`.
    38. F-s6c-2 (found in S6): the RACK timer in ticks is (ceil(d/g)+1) ticks, 16 ms at a delay of 9
        ms, where Linux arms usecs_to_jiffies(delay + 2 ms) and retransmits 12 ms after the second
        duplicate ACK (tcp_recovery.c:107; include/net/tcp.h:165; rule D4);
        TcpConnectionBase.cc:645; `TcpRackReoTimerGranularityTicks` (requires 11 to 13 ms); small
        (one line). **Repaired** in group 2 of S9: ceil((d + 2 ms)/g) ticks. Landed through #1728
        as `fc1dc2aef4`.
    39. F-s6c-3 (found in S6): Linux grows the offered window into min(window_clamp, tcp_space()) at
        the measured payload/truesize ratio (tcp_input.c:239-258, 706; include/net/tcp.h:1764-1768;
        rule D4); the model keeps the clamp at half the buffer and gives 5000 and 6000 where Linux
        gives 4751 and 4751 (TcpConnectionUtil.cc:1119; TcpConnectionRcvSegment.cc:739-741);
        `tcp_rcvbuf_autotune_1`; small.
        **Repaired** in group 6 of S9: the clamp at the measured ratio without a floor, at most 65535 <<
        shift; the offer grows only into the free buffer (R20.2, R20.3). Landed through #1732 as
        `3b19a5cc99`.
    40. F-s6c-4 (found in S6): Linux wakes a writer only when twice the unsent bytes are below
        TCP_NOTSENT_LOWAT (tcp.c:506-515, 602, 4149; rule D4, decision R10.11); the model wakes at
        once (TcpConnectionEventProc.cc:293; TcpConnectionUtil.cc:1882); `tcp_notsent_lowat_5` (new:
        mark 6000 with 5000 B unsent, no TCP_I_SEND_MSG until the unsent bytes fall below 3000);
        small (three comparisons).
        **Repaired** in group 5 of S9: the wake when twice the unsent bytes are below the mark, also
        at the setsockopt (R18.6). Landed through #1731 as `f063ff9921`.
    41. F-s6c-5 (found in S6): STATUS lost is the Linux lost_out, which Linux also marks without
        SACK at a timeout (tcp.c:4290; tcp_input.c:2524-2551; TcpCommand.msg:389; rule D4); the
        model reports 4294967295 without SACK (TcpConnectionEventProc.cc:634-642), though it tracks
        the count; `tcp_info_fields_1` (lost=0 at 0.5 s, lost=4 at 4.2 s); small (two conditions).
        **Repaired** in group 8 of S9: lost without SACK; `tcp_status_2` expects lost=0 (R19.2).
        Landed through #1734 as `d7c743017b`.
    42. F-s6c-6 (found in S6): STATUS probes is icsk_probes_out, the count of unanswered probes,
        which each acceptable ACK resets (tcp.c:4257; tcp_input.c:4364; rule D4); the model counts
        all probes and gives 1, 1, 2 where Linux gives 1, 0, 0 (TcpAlgorithmBase.cc:529;
        TcpConnectionEventProc.cc:646); `tcp_info_fields_2`; small.
        **Repaired** in group 8 of S9: the field `unansweredProbes`, reset by the ACKs that answer the
        probes (R19.3, R23.3). Landed through #1734 as `8659a8539c`.
    43. F-s6c-7 (found in S6): the automatic window scale of Linux is clamp(ilog2(W)-15, 0, 14),
        with the offer clamped to 65535 shifted by it (tcp_output.c:262-273; RFC 7323 leaves the
        choice free, rfc7323.txt:480-482; rules D2-B and D4); the model takes the smallest exact
        shift, 2 for 131071 where Linux takes 1 (TcpConnectionUtil.cc:3330-3332);
        `TcpWindowScalingFactorAutoBoundary`, `TcpWindowScalingFactorAutoBoundarySynAck`; small.
        **Repaired** in group 6 of S9: clamp(ilog2(W) - 15, 0, 14) for every class (R20.5). Landed
        through #1732 as `f941d50af8`.
    44. F-s6c-8 (found in S6): a D-SACK block reports only a duplicate contiguous sequence of data
        (rfc2883.txt:189-190), and a SYN is no data (rule D2-B, against Linux tcp_data_queue(),
        tcp_input.c:5670); the model reports the SYN of a crossing SYN-ACK in a D-SACK block
        (TcpConnectionRcvSegment.cc:457-469); `tcp_syn_10`; small.
        **Repaired** in group 4 of S9: no D-SACK of a SYN by default; LinuxTcp keeps it by
        `dsackForRepeatedSyn`. Landed through #1730 as `36fac7e56b`.
    45. F-s6c-9 (found in S6): in SYN-SENT an acceptable SYN-ACK enters ESTABLISHED
        (rfc9293.txt:3407-3419), and RFC 7323 makes no TSecr check there (rfc7323.txt:2247-2259,
        1102; rule D2-B, against the PAWS check of Linux, tcp_input.c:6852-6858); the model sends an
        RST and stays in SYN_SENT (TcpConnectionRcvSegment.cc:1349-1369); `tcp_syn_13`; small.
        **Repaired** in group 4 of S9: no TSecr check in SYN-SENT by default; LinuxTcp keeps it by
        `synAckTsecrCheck`. Landed through #1730 as `4586b9c3e4`.
    46. F-s6c-11 (found in S6): PMTU discovery does not change the value of the MSS option
        (rfc1191.txt:771-773; rfc1981.txt:516; rule D2-B, against Linux tcp_advertise_mss(),
        tcp_output.c:145-159); the model lowers the announced MSS (TcpConnectionUtil.cc:3044-3045);
        `tcp_icmp_frag_syn_1`, `tcp_icmp_frag_syn_2`, `tcp_icmp6_frag_syn_1`; `tcp_icmp_frag_syn_1`
        and `tcp_icmp6_frag_syn_1` also need the repair of F-S6-3 (PSH on their first SYN); small.
        **Repaired** in group 4 of S9: the MSS option keeps its value by default; LinuxTcp lowers it
        by `mssOptionFollowsPathMtu`. Landed through #1730 as `768a03c0a6`.
    47. F-B1-1 (found in S6): RFC 8985 says that a sender SHOULD use PTO = 2 * SRTT and adds a delay
        for the delayed ACK only when one segment is in flight (rfc8985.txt:968-975; rule D2-B); the
        model adds 2 ms, as Linux, and probes at 1.015 where the RFC gives 1.013
        (TcpAlgorithmBase.cc:30, 340-341); the repair must also cancel a pending timeout at an ACK
        that leaves SACKed data outstanding (rfc8985.txt:1139-1145); `tcp_tlp_8` (new); small.
        **Repaired** in group 2 of S9: PTO = 2 * SRTT, and a pending PTO is cancelled while a whole
        segment is SACKed (R15.3); LinuxTcp keeps both Linux rules by `tlpRule`. Landed through
        #1728 as `ad354d6df1`.
    48. F-B1-2 (found in S6): RFC 8985 takes RACK.rtt from the most recently sent segment that an
        ACK delivers (rfc8985.txt:565-569, 694-704; rule D2-B); the model takes it from the older,
        cumulatively acknowledged segment, as Linux, and retransmits about 105 ms late where the RFC
        gives 4 to 50 ms after the ACK (Rfc6675Recovery.cc:936-945);
        `Rfc8985RackRttMostRecentlySent` (new); small.
        **Repaired** in group 2 of S9 in two commits (`7b8aade172`: a retransmission is ambiguous
        while no minimum RTT is known, as Linux; then the RFC order); LinuxTcp keeps the Linux
        order by `rackRttOrder` (R15). Landed through #1728 as `409e6990ee`.
    49. F-B1-3 (found in S6): CUBIC SHOULD set alpha_cubic to 1 once W_est has grown to cwnd_prior
        (rfc9438.txt:580-584; decision R10.3); the model keeps the fixed scale of Linux and reaches
        about 34 segments at 2.2 s where the RFC gives more than W_max + 25 (TcpCubic.cc:327-342);
        `Rfc9438RenoFriendlyAlphaOne` (new); small.
        **Repaired** in group 3 of S9: cwnd_prior (section 4.10 included) and alpha 1 once W_est reaches
        it; LinuxTcp keeps the fixed alpha by `alphaRule` (R16). Landed through #1729 as `534c714d29`.
    50. F-B1-4 (found in S6): without a W_max, CUBIC starts the curve with K = 0 at the window of
        the start of congestion avoidance (rfc9438.txt:745-750, 851-858) and grows in the convex
        region by (target - cwnd)/cwnd (rfc9438.txt:623-630, 564-584; decision R10.3); with the
        default clamp of 20 the model grows 93 segments in 1 s, where under 30 are allowed
        (TcpCubic.cc:322-325; TcpCubic.ned:21); `Rfc9438GrowthWithoutWmax` (new); small in code,
        moderate in reach.
        **Repaired** in group 3 of S9: `cntClamp` 0, no cap, by default; LinuxTcp sets 20. Landed
        through #1729 as `fa5dd5dc14`.
    51. F-B1-5 (found in S6): TcpCubic.delta defaults to 10 ms, where Linux discards the delay
        samples for HZ, 1 s, after the start of an epoch (tcp_cubic.c:459-461; rule D4); delay_min
        falls 0.11 s after the start (TcpCubic.ned:22); `TcpCubicDeltaSettling` (passes with delta =
        1s); small. Open point for the repair (found in S8): `check_catalog.py` wants the ini of the
        test to set `delta = 1s`, but the test keeps delta at its default to pin the default; the
        repair sets the default and decides how the test meets the check.
        **Repaired** in group 3 of S9: `delta` 1 s by default; the test sets `delta = default`
        (R16.5). Landed through #1729 as `f538bf3f77`.
    52. F-s6r2-a-1 (found in S6): the zero-copy completion of a SEND whose data goes on a Fast Open
        SYN comes at the ACK that covers the data in Linux (skb_zcopy_set(), tcp_output.c:4247;
        tcp_output.c:4271; tcp_ack(), tcp_input.c:6900; tcp_clean_rtx_queue(), tcp_input.c:3698);
        the model completes the SEND at t=0, when the SYN leaves (TcpConnectionUtil.cc:1454-1457);
        `tcp_fastopen_zerocopy_1` (one completion after B001, before A002); small.
        **Repaired** in group 8 of S9: the completion at the ACK of the SYN data, also when the server
        rejects it; new test `tcp_fastopen_zerocopy_2` (R23.4). Landed through #1734 as `999101fa53`.
    53. Withdrawn: F-S7-1 (found in S7, withdrawn in round 3 of S7). RFC 9768 asks for the
        handshake encoding only on the ACK of a SYN-ACK "that confirms that the TCP Server supports
        AccECN" (rfc9768.txt:1222-1224) and else for r.cep (rfc9768.txt:1331-1334), but section
        3.1.5 lets a client ignore the flags of a SYN-ACK after ESTABLISHED (rfc9768.txt:954-956);
        by R10.10 `tcp_accecn_option_5` accepts W, as the model and Linux send it, and r.cep.
    54. F-S8-a-1 (found in S8): TcpVegas sets cwnd to two segments after a timeout, where RFC 5681
        gives the loss window of one segment, a MUST (rfc5681.txt:403-405), and the Vegas paper keeps
        the timeout of Reno (p. 5, 17; one segment after a loss, p. 10); TcpVegas.cc:95-96;
        `Rfc5681TimeoutWindowVegas` (new; cwnd 2920 given); small (one line). **Repaired** in group 1 of
        S9: cwnd is one segment after a timeout. Landed through #1724 as `0d28208349`.
    55. F-S8-a-2 (found in S8): TcpVegas sets no ssthresh at a fast retransmit and cuts the window
        by a quarter, where RFC 5681 gives ssthresh = max(FlightSize / 2, 2*SMSS) and cwnd =
        ssthresh + 3*SMSS (rfc5681.txt:379, 483-489), the paper names no amount of its own (p. 4-5,
        20) and Linux halves (tcp_vegas.c:317); TcpVegas.cc:329-340; `TcpAlgorithmClassVegasDupack`
        (since round 2 of S8: ssthresh inf, not signalled at the retransmission, where at most 10220
        and a signal are expected, and cwnd 20440, where at most 14600); small; the class tests of NewReno, Reno, Westwood, Tahoe
        and Cubic name the old Vegas behavior in their descriptions, so check their separation.
        **Repaired** in group 1 of S9: ssthresh = max(FlightSize / 2, 2*SMSS), signalled, and cwnd =
        ssthresh + 3*SMSS, once for each loss; TcpAlgorithmClassNewReno got a slow-start check that
        separates TcpVegas again. Landed through #1724 as `c9c3b7b415`.
    56. F-S8-a-3 (found in S8): the slow start of TcpVegas compares the mean RTT of the ACKs of a
        round trip of growth, which met a passing queue, where the paper measures with a
        distinguished segment while the window is fixed (p. 7, 12); TcpVegas.cc:131-133, 256-259;
        `TcpVegasGammaLinux` (exit at 35040 bytes, expected in (50335, 101087]); small in code,
        moderate in reach (every slow start of Vegas, the Vegas module tests and fingerprints).
        **Repaired** in group 1 of S9: the RTT of the distinguished segment in slow start;
        `tcp_vegas_steps_1` starts congestion avoidance at a known window. Landed through #1724 as
        `23a41dd2fe`.
    57. F-S8r3-1 (found in round 3 of S8): after slow start, TcpVegas takes up slow start again
        when the decrease of the linear mode brings cwnd below the ssthresh of the exit, and grows
        with about 13 extra segments in the network, where the paper changes from slow-start mode
        to linear increase/decrease mode without a way back (p. 12) and grows only when Diff <
        alpha (p. 7), and Linux lowers ssthresh to cwnd at each decrease (tcp_vegas.c:264-266);
        TcpVegas.cc:168 (with the exit ssthresh of line 181); `TcpAlgorithmClassVegasLinearMode`
        (new; cwnd grows from 68620 to 70080 at 3.99 s); small (ssthresh = min(ssthresh, cwnd) at a
        decrease, as Linux), and reaches each Vegas run whose decrease passes half the exit window.
        **Repaired** in group 1 of S9: ssthresh follows cwnd at a linear decrease. Landed through
        #1724 as `cd73afb78c`.
    58. F-S9a-1 (found in S9, in the preview of group 1): TcpVegas does not deflate cwnd at the end
        of a fast recovery, where RFC 5681 step 6 says "When the next ACK arrives that acknowledges
        previously unacknowledged data, a TCP MUST set cwnd to ssthresh" (rfc5681.txt:525-527) and
        the Reno of the Vegas paper does the same (p. 20); with the repair of item 55 the inflation
        of one SMSS for each further duplicate ACK stays, and cwnd ends at 21104 in the scenario of
        `TcpAlgorithmClassVegasDupack` (ssthresh 7964, cwnd 20440 before the loss); a new test;
        small. The user added it to group 1 on 2026-12-16 ("Yes"). **Repaired** in group 1 of S9: the
        first ACK of new data after a fast retransmit sets cwnd to ssthresh (the state field
        recoveryCwnd), and the new test `Rfc5681FastRecoveryDeflationVegas` shows it. Landed through
        #1724 as `f426e0487a`.
    59. F-S9b-1 (found in S9, in the preview of group 2): in the conservative phase of PRR, the
        DeliveredData of an ACK counts in bytes (Rfc6675Recovery.cc:1022), and step (C) of RFC 6675
        sends only a whole current segment (BD-90); when SACK blocks shortened the delivered
        segments, each ACK allows less than one segment, nothing is sent, and the connection waits
        for its retransmission timeout, the mechanism of BD-78 that was repaired only in the
        proportional phase. Linux counts packets (`tcp_cwnd_reduction()`), and RFC 9937 section 13
        allows a count in segments. Seen in `examples/inet/tcpclientserver` default_tcp and
        tcp_ppp_reconnect with the preview of item 47 (an RTO at 1.48 s); evidence
        `runs/s9-ba/rto-trace/` of the evidence folder; a new test; small (DeliveredData rounded up
        to whole segments in the conservative phase too). The user added it to group 2 on
        2026-12-16 ("Yes, I agree"). New test `tcp_prr_2` (`runs/s9-bd`): on the tip the last
        duplicate ACK sends nothing and the RTO resends at 2.004; with the repair the
        retransmission goes at 1.005 and the full ACK comes at 1.015. **Repaired** in group 2 of
        S9: DeliveredData in whole segments in the conservative phase; `tcp_prr_2` was rebuilt in
        review rounds 1 and 2 (a flight of seven segments, a delayed duplicate ACK). Landed
        through #1728 as `5dbc3616b8`.
    - Candidates of group 2 of S9 without a test: newly SACKed segments that are older than the
      reference of RACK do not set RACK.rtt, where RFC 8985 and Linux set it (`runs/s9-bb`); the
      model lacks the Eifel undo at a partial ACK (Linux `tcp_try_undo_partial()`,
      tcp_input.c:3269-3276), so the full Linux form of item 24 can not come yet (R15.5,
      `runs/s9-bc`); the log line "Sending:" prints the length of a segment before the header is
      inserted, so it shows 32 bytes less (TcpConnectionUtil.cc:477 and 625, cosmetic,
      `runs/s9-ba/rto-trace`).
    - Candidates of S8 without a test: the defaults alpha = 2 and beta = 4 of TcpVegas are the
      values of Linux (tcp_vegas.c:44-45), where the paper sets 1 and 3 (p. 8; rule D3); the
      threshold of TcpVegas at a timeout is min(cwnd, send window) / 2 (TcpVegas.cc:80, a FIXME),
      as the Reno of the paper (p. 11), where RFC 5681 gives FlightSize / 2 (rfc5681.txt:377-379);
      the receive space and the advmss of STATUS ignore the 12 bytes of the timestamp option
      (14600 and 1460, where Linux gives 14480 and 1448; tcp_input.c:773-774, 6924, 7224;
      TcpConnectionUtil.cc:3616; `runs/s8-b/candidates/rcv-space-advmss/`).
    - Candidates without a test: DcTcp drops a pending CWR at each window end (DcTcp.cc:152;
      rfc3168.txt:1002-1006); no increment-triggered ACK of AccECN (rfc9768.txt:1566-1570); the
      over-window rule of the adaptive delayed ACK is narrower than the free-space rule of Linux.
      From S4: DCTCP ignores CE feedback on the ACK that ends its observation window (DcTcp.cc:151,
      73; rfc8257.txt:399-433); the idle restart before the restore of the PMTUD MSS computes the
      restart window from the old MSS, so the data wait for the persist timer (the time is free by
      the RFCs); STATUS gives ssthresh 4294967295 for TcpWestwood and TcpVegas
      (TcpConnectionEventProc.cc:610-613); the undo restores the ssthresh of the reduction, where
      RFC 4015 and Linux give other values (a decision of the source); the DcTcp ssthresh after a cut
      is max(3/4 cwnd, 2 SMSS), where Linux sets the new cwnd.
    60. F-s9fr-1 (found in the review of group 6 of S9): the first window that LinuxTcp offers is
        advertisedWindow 65535 of Tcp, where Linux 7.1.3 offers rounddown(tcp_full_space(), mss), 64240
        for an MSS of 1460, in its SYN (tcp_output.c:243-245, 4142-4151, 1653), and caps rcv_ssthresh at
        65536 - 1460 (tcp_input.c:764-771); `tcp_linux_defaults_1` sets advertisedWindow to 64240 since
        group 6 (R20.8); no failing test yet; small; the reach in the LinuxTcp tests and in packetdrill is
        not measured.
        Moved to [tcp-model-findings.md](../pending/tcp-model-findings.md) by R24 (its item 9).
    61. F-s9g-1 (found in the preview of group 7 of S9): TcpTahoe, TcpVegas, TcpWestwood and
        TcpNoCongestionControl negotiate ECN and send ECT(0), but ignore ECE: no cut and no CWR, so each
        later ACK keeps ECE (cwnd 8000 for TcpTahoe and TcpWestwood, 4000-5000 for TcpVegas, against
        2000 and CWR on A007 for TcpReno; `runs/s9-g/candidates/ece-ignored-*.out` of the evidence
        folder); RFC 3168 section 6.1.2; Linux enters CWR for every congestion control
        (tcp_enter_cwr()); no failing test yet; the repair chooses between a reaction to ECE and no
        ECN for these classes (R21.5).
        Moved to [tcp-model-findings.md](../pending/tcp-model-findings.md) by R24 (its item 10).
- [x] **S10 Final check.** Run the black-box review on all changed tests that have no OK verdict
  yet. Write `audit/tcp-test-repairs/report.md`: the new verdicts, the state of the suites, the
  findings that wait for a model repair. Move this plan to `plan/done/` when S9 has no open item.
  - The review set (2026-12-19, `scripts/s10_review_set.py` of the evidence folder): of the 653 test
    files that commits of this plan changed and that exist on master 7c76c545c6, 561 have an OK
    verdict for their text. 92 do not: 48 changed after their OK verdict, 40 have a last verdict that
    is not OK, and 4 were never reviewed.
  - The review (12 Opus reviewers, packets `s10r-01` to `s10r-12`, 1.77 M tokens): 68 OK, 8 WRONG,
    6 WEAK, 1 SELF-REPORT, 5 OVERSPEC, 3 MISLABEL and 1 UNCLEAR. No finding is a new model defect.
    The kinds of the 24 findings:
    1. The own value `delayedAcksEnabled = false` (SHLD-18, decided point 8), in 9 tests.
    2. A false text, in 4 tests.
    3. A range of a parameter that the NED does not state (DcTcp `g`, TcpCubic `hystartDetect` and
       `hystartLowWindow`), in 3 tests.
    4. A weak oracle, in 8 tests.
    5. An overspecified oracle, in 3 tests: the window of an abort RST, the order of the AccECN
       option, and the recover rule for TcpReno.
  - One model candidate: with an SMSS of 1448, `initialWindow = "rfc3390"` gives 4380 bytes, above
    the bound 3 × SMSS of RFC 5681 that `Tcp.ned` names. It moved to M5 of the plan of the model
    findings (R25).
  - The repairs (decision R25; one Opus agent, 0.55 M tokens, report `runs/s10/repairs/report.md` of
    the evidence folder): five commits, one for each kind of finding. The model source changes only
    in comments, each in place: the ranges of `DcTcp.g`, `TcpCubic.hystartDetect` and
    `TcpCubic.hystartLowWindow` as choices of INET (the form of R13); the guard of `TcpReno` after a
    timeout as a choice of INET (RFC 5681 leaves these duplicate ACKs free; RFC 6582 and Linux apply
    the guard, rule D2-B), so `Rfc6582RenoNoFastRetransmitAfterTimeout` keeps TcpReno; and the
    comment of `TcpSetCorkCommand`, which said that the uncork flushes a held partial (it sends it
    when Nagle allows it). No strengthened test fails on the model. The suites keep their results.
  - The check round (packets `s10r2-01` to `s10r2-03`, 0.48 M tokens): 23 of the 24 tests OK. The
    WEAK point of `tcp_cork_4` (a TCP that ignores the cork gave the same lines) and a wrong section
    in `TcpReno.ned` (RFC 5681 section 3.1, not 4.3) are repaired as the reviewers gave them, without
    a third round.
  - The repairs named four more candidates for M5 of the plan of the model findings: the window 0
    of the abort RST of `abortRstWithAck` (Linux sends its offered window), the ssthresh of DcTcp
    after an ECN cut (Linux sets the cut value), the log line "FAILED to set sacked bit" of
    `TcpSackRexmitQueue::setSackedBit()`, and the initial window above.
  - Gate A approved on 2026-12-19 ("Yes", 0.2 M more for the landing). S10 used about 3.3 M tokens.
    The report is `audit/tcp-test-repairs/report.md` (`audit/` is gitignored). Done.

After each stage: rebase, run the module suite and the TCP tests, compare with the S0 baseline,
commit, and report to the user. A new failure that the stage did not plan is a defect of the
stage: repair it before the next stage.

## 6. Verification

- Each non-OK test of `verdicts.csv` ends with the verdict OK, or as a failing test on the S9
  list with its source reason.
- Each pinned line that a stage adds has a cause and a source in the commit or in the test text.
- The module suite and the TCP tests have no unplanned new failure against the S0 baseline.
- No test selects `LegacyTcp` after S2 (`git grep` of the tests).
- The dump-format commit changes only the added values (the check script of S1).

## 7. Risks

- **The model output enters a pin without a source.** Rule 3.1.2, the cause table of S2, and the
  re-review of each changed test prevent this.
- **The re-pin of S2 is large.** The scenario base keeps it small; the dump-format commit comes
  first, so S2 has only behavior changes.
- **Failing tests wait long on the branch.** S9 reports them early; the user decides the order of
  the model repairs.
- **Master changes TCP tests during the plan.** Each stage rebases. A new test from master is not
  in the review; S10 reviews it if a stage changes it.
- **`/var/tmp` loses the tools.** S0 copies them to a backup folder.

## 8. Decisions

Settled by the user on 2026-12-09:

- **D1** The module tests do not check `LegacyTcp` ("LegacyTcp is obsolete basically, we should
  not test it").
- **D2-A** An opt-in value may break an RFC rule if its NED comment names the rule.
- **D2-B** A default follows the current RFC, then the more generally accepted source, then D4.
- **D3** The source that is more generally accepted.
- **D4** Follow Linux if the model change is small; else document the difference ("Linux
  constantly changes anyway, so there's no point in following it to the extreme").
- **R2 Dump values** (2026-12-09, "yes"): `PacketDump.cc` prints the option values and the
  sequence numbers of pure ACKs and RSTs, in one mechanical commit before S2. At S0, 116 test
  files pin an MSS, window-scale or SACK-permitted option (324 places), about 600 pinned lines
  are pure ACKs, and 7 files pin a bare RST.
- **R1 Base of the module tests** (2026-12-09, "Yes"): A, the scenario base of 3.2 (only values
  that every source allows).
- **R3 Landing of failing tests** (2026-12-09, "Agreed"): 3.4 (a failing repaired test lands with
  its model repair; test-only changes land at the end of each stage).

- **R4 Model repairs** (2026-12-09, "Yes, and I need evidence, date, plots, diffs, etc"): the
  user decides each one from the S9 list. Each item of the list comes with its evidence: the data
  of the runs (the dump lines, the values and their source lines), plots of the effect (such as
  a time-sequence or a cwnd plot, before and after), and the diffs of the test and of the proposed
  model repair.
- **R5 Vegas paper** (2026-12-09, "Yes"): download a public text of the paper into the folder
  `standards/` of the evidence folder. If the JSAC 1995 text is not public, use the public
  SIGCOMM 1994 paper of the same authors, and name it here.
- **R6 LegacyTcp itself** (2026-12-09, "It stays for users who still need it"): `LegacyTcp`
  stays in INET. This plan does not remove it, and no removal question follows S2.
- **R7 Own values that are not the subject of a test** (2026-12-10, "yes"): eight tests turn TLP off
  (`tcp_dsack_1`, `tcp_dsack_2`, `tcp_dsack_3`, `tcp_accecn_option_12`, `tcp_frto_1`, `tcp_frto_3`,
  `tcp_frto_5`, `tcp_undo_3`), because `Tcp` sends a loss probe before any RTT sample in place of
  their timeout, against RFC 8985 ("MUST skip sending a loss probe", rfc8985.txt:995-1003); and
  `tcp_prr_1` turns the delayed ACK and Limited Transmit off for its scenario of one ACK for each
  segment. Each line has a comment with its reason. The S9 repair of the TLP defect turns TLP back
  on in the eight tests.
- **R8 Repair of F-g5-1** (2026-12-10, "I approve"): the receiver sends an immediate ACK for a
  segment that fills a gap and ends with the out-of-order data (RFC 5681 section 3.2, Linux
  `tcp_data_queue()`). The user approved it at gate A after the evidence of the preview: the
  dumps of `tcp_gapfill_ack_2` and `tcp_pmtud_restore_1` before and after, their time-sequence
  plots, the diff, and the gates. It lands with S2.
- **R9 Limited Transmit data in FlightSize (F-s3b-2)** (2026-12-10, "I approve all"; it replaces
  the reading (b) of BD-74 of 2026-12-08, which the maintainer asked to re-derive without the
  earlier decision): RACK excludes RFC 6675 (RFC 8985 section 9.2), so with RACK and without SACK
  RFC 3042 and RFC 5681 govern: the Limited Transmit data is the outstanding data beyond
  SND.UNA + cwnd ("the sender can only send two segments beyond the congestion window",
  rfc3042.txt:137-140), measured by the outstanding data and not by bytesInFlightRule; only the
  data sent beyond the window at the ACKs that led to the recovery stays out, not data that lies
  beyond cwnd because cwnd fell (the first recommendation, min(SND.MAX - SND.UNA, cwnd), was
  too broad; found by the agent of the tests). In the
  DupThresh mode RFC 6675 governs, and every byte that its step (3) sends is Limited Transmit
  (rfc6675.txt:399-401, 422-429). `Rfc5681LimitedTransmitBeyondWindow` (RACK) requires
  2*SMSS <= ssthresh <= 5500 with these citations; a new test of the DupThresh mode requires at
  most 4500. The model repair waits in S9 (item 18) with its evidence. The maintainer also
  approved the push of the passing part of S3. Review round 1 of group 2 of S9 (2026-12-16)
  widened the bound of `Rfc5681LimitedTransmitBeyondWindow` to 2*SMSS <= ssthresh <= 6000: by
  the duplicate-ACK definition of RFC 5681 (rfc5681.txt:178-185, 473-474) the segment sent at
  the first ACK, which moves SND.UNA, is no Limited Transmit data, so FlightSize is 12000; the
  model counts the data beyond SND.UNA + cwnd and gives 5500; both comply, and 6500 still fails.
- **R10 The questions of the classification of S6** (2026-12-14, "I accept": all twelve
  recommendations of `s6a-classification.md` of the evidence folder):
  1. TcpWestwood keeps the threshold of its paper (D3), and TcpWestwood.ned names the departed MUST
     of RFC 5681 equation (4); the paper goes into `standards/`.
  2. The cwnd-limited gate of Linux stays the default (RFC 5681 allows the more conservative hold;
     RFC 7661 is Experimental); the NED says precisely that RFC 7661 grows at exactly half.
  3. The defaults of TcpCubic follow D2-B: the switch of alpha_cubic to 1 and the clamp default 20
     are model findings.
  4. `resendSynAckForRepeatedSyn` follows RFC 9293 section 3.10.7.4 (the plain ACK): the default
     becomes false with its model repair, and tcp_syn_5, _6 and _9 fail until then.
  5. Each opt-in comment states its departure from the RFC rule itself (C1 to C12 of part A), and
     the SO_RCVBUF comment of TcpCommand.msg too.
  6. The ISS without the keyed part F of SHLD-1 is a finding "not implemented"; the clock test
     checks only M.
  7. DcTcp is an opt-in class (D2-A): its ECT on SYN, SYN-ACK and RST follows RFC 8257 and Linux,
     and the NED names the MUST NOTs of RFC 3168.
  8. The Fast Open black-hole detection follows RFC 7413 (the first negative response); a new test
     with one timeout fails until the repair.
  9. tcp_rcvbuf_shrink_3 keeps `duplicateAckWindowRule = "linux"` (D2-A).
  10. Ambiguous RFC wording (the "idle" restart window, R2 of a passive open) is unanswered, so the
      generally accepted behavior, the model, decides, as for BD-79.
  11. Two new tests now, which fail until their repairs (the ACK at the read of a short segment
      with adaptiveDelayedAcks; the notsentLowat wake at half the mark); the immediate-ACK rule of
      adaptiveDelayedAcks and HyStart narrowed to Linux come with their model repairs.
  12. HyStart follows Linux (D4), which TcpCubic.ned names.
- **R11 The held own values** (2026-12-15, "yes"): the 15 tests of `runs/s5-held-own-values.md`
  keep their own values as permanent exceptions, because each value keeps the subject of its test
  apart from a second mechanism, and that reason stays after the repairs of S9. This is different
  from R7, where the value hides a defect and goes with its repair.
  - The test reads the RTO timing: `Rfc6298TimeoutAfterLostSyn`, `Rfc6298BackoffDoubling`,
    `TcpMaxRexmitCountLimit`, `TcpMaxRexmitCountZero`. A correct TLP also moves the RTO: "regardless
    of whether a loss probe was sent, the sender MUST re-arm the RTO timer" (rfc8985.txt:1037-1039),
    at now + RTO (rfc8985.txt:1065).
  - The test needs a timeout, which a correct TLP or RACK prevents by an earlier repair of the
    loss: `TcpRetainSackAfterRtoClear`, `TcpRetainSackAfterRtoRetain`,
    `TcpAlgorithmClassNoCongestionControlRto`, `tcp_frto_2`, `tcp_sack_rto_1`, `tcp_sack_rto_2`.
  - The test checks one loss detection alone: `TcpLossDetectionModeDupthresh` ("TLP requires
    RACK", rfc8985.txt:499), `TcpLossDetectionModeRack`, `TcpRackReoTimerGranularityTicks`,
    `TcpBytesInFlightRuleLinuxSack`.
  - The value makes the input of the host under test: `TcpDropSynDataKeep`, and its twin
    `TcpDropSynDataDrop`, which has the same value. The MUST of RFC 7413 (rfc7413.txt:643-644)
    applies to a Fast Open client; host1 only makes a SYN with text, which RFC 9293 allows
    (rfc9293.txt:3326-3327). Both tests now name the departure and this decision.
  - RACK-TLP is "RECOMMENDED as an alternative" to DupAck counting (rfc8985.txt:110-112), and
    RFC 6675 is current; a SHOULD allows a departure with a known reason. The defaults of `Tcp`
    keep RACK-TLP on. A check of a subject together with RACK-TLP is a new test with its own
    subject (rule 6 of the S3 brief), not a change of these tests.
- **R12 The RTT sample of the handshake** (2026-12-15, "I agree with option 1"): the scenario bases
  fix `seedRttFromHandshake = false`, the default of `Tcp`, with RFC 6298 (2.1) as the source: the
  initial RTO holds until "a round-trip time (RTT) measurement has been made for a segment"
  (rfc6298.txt:122-123), so a TCP may take its first sample from the handshake, as Linux does
  (LinuxTcp.ned:48), or from its first data. Two lines in `tests/module/lib/tcp-scenario.ini` cover
  the 36 module tests and one line in `tests/protocol/tcp/parameter/ini/_base.ini` the 4 protocol
  tests whose pinned timer values follow from that choice (the scope of cluster s7-e,
  `runs/s7-e/seed-on`); no result changes. A test of the parameter sets its own value first; no
  test that runs LinuxTcp includes a base. The other two options were a regular expression or an
  own value in each of the 40 tests (about 0.5 M tokens) and the default true, as Linux, which
  moves the RTO of every TCP connection and so many baselines (a model change for S9).
- **R13 The range of the Vegas thresholds** (2026-12-15, "agreed", group `other-29`): the check of
  the model (0 <= alpha <= beta and 0 <= gamma, else the run stops with an error, TcpVegas.cc:49)
  is a decision of the model, and TcpVegas.ned states it, in place, with the paper: it defines
  "two thresholds, α < β" (Vegas paper p. 7) and wants α greater than zero (p. 8), and the model
  also accepts α = 0 and α = β. TcpVegasAlphaInvalid, TcpVegasBetaInvalid and
  TcpVegasGammaInvalid stay, and quote the comment. The other options were the strict range of
  the paper (a model change) and no check, as Linux (a model change, and the three tests go).
- **R14 The ACK of a zero-window probe** (2026-12-15, "ye", after the question which way is more
  correct and future-proof; group `other-31`): the ACK of a zero-window octet probe is no
  duplicate ACK. The five conditions of RFC 5681 section 2 hold for it (rfc5681.txt:178-185), but
  the probe octet lies beyond a zero window, which the receiver answers with window zero (RFC
  9293 section 3.8.6.1), so the ACK shows no lost or reordered segment, the event that a
  duplicate ACK reports (rfc5681.txt:421-424); counting it would retransmit an octet that is not
  lost and halve ssthresh without congestion. Linux probes without data (tcp_xmit_probe_skb()),
  so the question does not arise there; FreeBSD resets its count of duplicate ACKs while its
  retransmission timer does not run (`if (!tcp_timer_active(tp, TT_REXMT)) tp->t_dupacks = 0;`).
  By R10.10 the generally accepted behavior of the model decides. The comment of zeroWindowProbe
  (Tcp.ned:524) states it in place; tcp_persist_1 and tcp_persist_3 cite it, and their checks
  stay; tcp_persist_4 has no such check. The other options were to accept both behaviors (the
  test then no longer checks the hazard) and the letter of RFC 5681 (a model finding for a
  behavior that harms and that Linux and FreeBSD do not have). Commit "tests: comment: the ACK of
  a zero-window probe is no duplicate ACK ...".
- **R15 The design of group 2 of S9** (2026-12-16, "yes", with about 0.95 M tokens more for the
  rest of group 2): five recommendations from the previews (`runs/s9-ba`, `s9-bb`, `s9-bc`,
  `s9-pd` of the evidence folder).
  1. LinuxTcp follows Linux in TLP and in the order of RACK.rtt, by two parameters of Tcp,
     `tlpRule` and `rackRttOrder` ("rfc", the default, and "linux", which LinuxTcp sets), each
     with two parameter tests and its rows in the catalog (rule D4). Without them three
     packetdrill scripts of Linux fail (fr-4pkt-fack-last-byte, prr-ss-ack-below-snd_una-cubic
     in its two wrappers).
  2. At a skipped probe, Tcp re-arms the RTO to now + RTO (RFC 8985, a MUST; rule D2-B). So the
     eight tests of R7 that turn TLP off keep it off for good, for the reason of R11 (a correct
     TLP also moves the RTO); the expectation of R7 that the repair turns TLP on again does not
     hold.
  3. The new cancel of a pending PTO and the existing guard before a PTO count whole SACKed
     segments, as RACK.segs_sacked of RFC 8985 (rfc8985.txt:554-556, 933-942) and as the
     sacked_out of Linux, not SACKed bytes.
  4. Item 18 without SACK keeps the count of the preview: each Limited Transmit segment counts
     whole (R9 gives an upper bound; the reviewed `Rfc5681FastRetransmit` pins it).
  5. Item 24 repairs only its finding; the full Linux form (no D-SACK reordering at or below the
     old SND.UNA) needs the Eifel undo at a partial ACK, which the model lacks, and stays a
     candidate.
- **R16 The design of group 3 of S9** (2026-12-16, "yes"): seven recommendations from the preview
  of the TcpCubic repairs (`runs/s9-c/report.md` of the evidence folder).
  1. Item 19: ssthresh = max(FlightSize × β, 2 × SMSS) in bytes at a loss, at ECE and at a
     timeout (RFC 9438 section 4.6, a MUST; rule D2-B); whole segments of the flight would make
     `tcp_cubic_ecn_1` fail.
  2. Item 19 for LinuxTcp: the parameter `ssthreshRule` of TcpCubic ("rfc", the default;
     "linux" in LinuxTcp: ssthresh from cwnd, as Linux); without it two packetdrill scripts of
     Linux fail.
  3. Item 49: cwnd_prior as RFC 9438 gives it (the cwnd before each reduction, kept across a
     timeout, and the window at the end of a slow start without a reduction, section 4.10);
     LinuxTcp keeps the fixed alpha of Linux by a parameter with two tests (rule D4).
  4. Item 50: `cntClamp` 0 means no cap and is the default, with a new catalog class and test;
     LinuxTcp sets 20.
  5. Item 51: `TcpCubicDeltaSettling` sets `delta = default`, so the parameter catalog passes and
     the test still pins the default.
  6. `TcpCubicCRfc9438` accepts K from 2.0 s; the slow start of TcpCubic passes ssthresh by the
     segments of one ACK, where Linux `tcp_slow_start()` stops at it, which stays a candidate.
  7. A text that a repair makes false is corrected in the commit that makes it false: the 16
     HyStart tests that name `processRttSample()` for the low-window check, the numbers of
     `TcpCubicCOther`, and the name `update()` in the catalog (the function is `cubicUpdate()`).
- **R17 The design of group 4 of S9** (2026-12-17, "Yes"): seven recommendations from the preview
  of the handshake and Fast Open repairs (`runs/s9-d/report.md` of the evidence folder).
  1. Item 26: the NOPs before SACK-Permitted and before a timestamp come from what the segment
     carries, also in the mirror case (a timestamp without SACK-Permitted).
  2. Item 34: no new parameter; LinuxTcp keeps the SYN without PSH through
     `pushSegmentsOnWriteBoundary`.
  3. Item 35: no LinuxTcp parameter; LinuxTcp has the black-hole detection off, as Linux by
     default.
  4. Item 36: a server in AccECN mode still sends the SYN-ACK again for a repeated SYN (RFC 9768,
     SHOULD); a repeated SYN without ECN records "no ECT" on the plain-ACK path too (MUST); item 36
     lands in two commits, the AccECN preparation without a change of results, then the new
     default, which records the 4 fingerprint runs and 6 statistical tests again.
  5. Items 44, 45 and 46: the parameters `dsackForRepeatedSyn`, `synAckTsecrCheck` and
     `mssOptionFollowsPathMtu` of Tcp (default false, the RFC; LinuxTcp true, as Linux), each with
     two tests, at the end of the Tcp parameter list (a place by meaning would move 399 line
     citations in 252 files).
  6. Item 44: the immediate ACK of a crossing SYN-ACK still goes only with SACK and D-SACK; RFC
     9293 and Linux always send it, a candidate.
  7. A first commit corrects the README counts that were false on the tip.
- **R18 The design of group 5 of S9** (2026-12-17, "yes"): seven recommendations from the preview
  of the sender, persist and close repairs (`runs/s9-e/report.md` of the evidence folder).
  1. Item 15 takes its second way: no model change; a comment line of TcpConnectionState.msg
     defines the fall of snd_max at a probe octet that the receiver did not accept; the test
     accepts the fall or no fall (BSD keeps snd_max). The full repair (60 to 100 lines, reach
     unknown) and a partial one stay alternatives.
  2. Item 16 changes only ESTABLISHED: a CLOSE there enters FIN-WAIT-1 at once; CLOSE-WAIT keeps
     LAST-ACK at the FIN, as the RFC text says; a CLOSE queued in SYN-RECEIVED is a candidate.
  3. Item 28: the model sets every forced mark (Linux without tcp_grow_skb()), and the test
     accepts both forms of Linux; the mark rule for an skb of several MSS is a candidate.
  4. Item 32: Tcp arms the first zero-window probe by SHLD-29; a parameter of Tcp keeps the timing
     of Linux (one RTO from when the data waits) for LinuxTcp, with two tests (rule D4).
  5. Item 33: Tcp takes TS.Recent in the order of RFC 7323 Appendix D; LinuxTcp, under
     tsRecentAfterAckCheck, takes it before the window test only from a copy that ends at RCV.NXT,
     as tcp_sequence() of Linux (rule D4).
  6. Item 40: the writer also waits when the unsent bytes equal the mark, as Linux stops a write
     there.
  7. Item 20: from SYN-RECEIVED on, TCP_MAXSEG is only stored, as Linux.

- **R19 The design of groups 8 and 9 of S9** (2026-12-17, "I approve and accept them"): four
  recommendations, given while the preview of group 6 ran, from the failing test commits, the code
  and Linux 7.1.3.
  1. Group 8: STATUS bridges the Linux tcp_info and the zero-copy completion the Linux
     MSG_ZEROCOPY, and no RFC covers them, so every TCP class, Tcp too, follows Linux, with no
     new parameter (rule D4, as R10.11).
  2. Item 41: `lost` gives the count also without SACK, as Linux; the definition of `lost` in
     TcpCommand.msg changes, and `tcp_status_2` (item 22) expects `lost=0` on a fresh socket in
     the same commit. `retrans`, which keeps the same value 4294967295 without SACK, is a
     candidate.
  3. Item 42: `probes` is reset at each acceptable ACK, as Linux icsk_probes_out, and its field
     gets a true name; the keepalive probes, which Linux also counts there
     (tcp_timer.c:843), are a candidate.
  4. Item 29: TcpWestwood sets recover at each fast retransmit (RFC 6582 step 2), as TcpTahoe and
     TcpNewReno; Linux sets high_seq at each entry into recovery for every congestion control
     (tcp_input.c:2588, 2975). The test is not narrowed.

- **R20 The design of group 6 of S9** (2026-12-17, "I accept them, let's go"): six recommendations
  from the preview of the receive window, buffer and ACK repairs (`runs/s9-f/report.md` of the
  evidence folder).
  1. Item 13: the window selection of Linux (__tcp_select_window() without a shrink) also applies
     to the unlocked windowAutoTuning path of LinuxTcp, so that `tcp_rcv_wscale_1` and
     `tcp_linux_defaults_1` pin the field 67 of Linux; if the reach in the LinuxTcp tests is large,
     the preview stops and reports.
  2. Item 39: the clamp has no floor at advertisedWindow, as Linux; `tcp_rcvbuf_grow_1` and `_2`
     derive their values again.
  3. Items 13 and 39: the clamp keeps the bound 65535 << shift; `tcp_rcvbuf_autotune_2` uses a
     locked buffer of at most 91180 bytes, where Linux and the model agree. An uncapped receive
     window on every path, as Linux after the SYN, is a candidate.
  4. Item 37: only an explicit READ sends the ACK; autoRead does not. The equal short segments as
     the MSS, the condition of more than one MSS at the read and max_ato with PUSHED are candidates.
  5. Item 43: the default takes the automatic window scale of Linux, because RFC 7323 leaves the
     choice free; no parameter.
  6. Items 13 and 39 stay one commit each (56 and 58 lines with comments after R20): they move no
     baseline.
  7. (2026-12-17, "I accept") An INET application in autoread mode reads a segment before its ACK
     goes, where a Linux reader that waits in recv() reads after it; `tcp_rcvbuf_grow_1` and
     `tcp_rcvbuf_lock_1` turn autoRead off and read by readScript after each ACK, so that they pin
     the values of Linux. The release of the space of an autoread segment after its ACK is a
     candidate (it changes every LinuxTcp receiver).
  8. (2026-12-17, "yes") Review round 1 found that `tcp_linux_defaults_1` pins the first window of
     the model: LinuxTcp takes advertisedWindow 65535 of Tcp, where Linux offers 64240 in its SYN
     (65536 rounded down to the MSS) and the field 63 at A012. The test sets advertisedWindow to
     64240, so that it pins the values of Linux; the default of LinuxTcp is the new finding 60 of
     S9, for a later group. The user approved about 0.4 M tokens more for group 6 (about 1.9 M).

- **R21 The design of group 7 of S9** (2026-12-17, "Yes"): five recommendations from the preview of
  the ECN, AccECN and DCTCP repairs (`runs/s9-g/report.md` of the evidence folder).
  1. Item 11: Tcp sends the change-triggered ACK of RFC 9768 (CE data after a packet that was not
     CE); a parameter at the end of the Tcp parameter list gives LinuxTcp the rule of Linux (an ACK at
     once at every change of the codepoint), with two tests and their catalog rows (rule D4).
  2. Item 27: DcTcp grows no cwnd on an ECN-Echo ACK after its cut either (RFC 8257 section 3.4,
     RFC 3168, Linux); `DcTcpGOther` and `DcTcpGRfc8257` get a new scenario.
  3. Item 17: `dctcp_alpha` becomes `dctcpAlpha`, because its msg line changes (NR-MSG-FIELD), and
     the start value stays at its declaration with its source.
  4. The stale comment at DcTcpFamilyState.msg:27 is corrected in place in the commit of item 17.
  5. TcpTahoe, TcpVegas, TcpWestwood and TcpNoCongestionControl negotiate ECN but ignore ECE: the new
     finding 61 of S9, for a later group. The user approved about 0.2 M tokens more for group 7
     (about 1.2 M).

- **R22 The design of group 9 of S9** (2026-12-18, "Agreed"): three recommendations from the preview
  of the TcpWestwood repair (`runs/s9-i/report.md` of the evidence folder).
  1. TcpWestwood also takes the partial ACK of RFC 6582 step 3: at a partial ACK it retransmits the
     first unacknowledged segment and stays in fast recovery until recover is acknowledged, as Linux
     for every congestion control; with the recover check of R19.4 alone, a second loss in the
     window waited for the retransmission timer (`tcp_algorithm_westwood`, 5 %: 18 → 52 timeouts).
  2. TcpWestwood deflates cwnd to ssthresh only at the end of a fast recovery (RFC 5681 step 6),
     not after a run of duplicate ACKs that started none.
  3. The state of the recovery is a private flag `fastRecovery` of TcpWestwood, not `lossRecovery`
     of the connection, which other parts also read.
  The user approved about 0.3 M tokens more for group 9 (about 0.7 M).

- **R23 The design of group 8 of S9** (2026-12-18, "I approve"): five recommendations from the preview
  of the repairs of the reports to the application (`runs/s9-h/report.md` of the evidence folder).
  1. Item 21: the send-buffer-limited time starts at a transmission of new data that leaves no unsent
     data while the writer waits, without the condition of Linux that cwnd does not limit the
     sender: with it, the two packetdrill scripts `tcp-info-sndbuf-limited` fail, because the
     packetdrill application of inet-gpl queues a whole blocking write at once; the condition is a
     candidate, and the texts name the difference.
  2. Item 22: `reordering` of a fresh socket is the parameter `dupthresh`, the counterpart of the
     sysctl of Linux.
  3. Item 42: the field of the unanswered zero-window probes is `unansweredProbes`.
  4. Item 52: the zero-copy completion of a SEND whose data start on a Fast Open SYN waits for the
     ACK of that data, also when the server rejects the data of the SYN; a new test checks the
     rejected case.
  5. The citations at doc/project/evidence/model/tcp/notes.md:27 and results.md:332, 336 are
     corrected in the `tests: comment:` commit.

- **R24 The end of S9** (2026-12-19, "agreed"): each finding of the list S9 that has a failing test is
  landed. The ten findings without a failing test (items 3 to 10, findings 60 and 61) are new model
  work, not repairs of existing tests, so they move to the new plan
  [tcp-model-findings.md](../pending/tcp-model-findings.md), with the candidates without a test of the groups;
  S9 has no open item, and step S10 follows.

- **R25 The scope of the repairs of S10** (2026-12-19, "c"): the review of S10 found 24 tests with a
  finding (the notes of S10). This plan repairs these 24 tests. 45 other tests turn the delayed ACK
  off with the own value `delayedAcksEnabled = false` (SHLD-18). They are outside the review set of
  S10, because the first review gave them OK before decided point 8. Their sweep moves to step M6 of
  [tcp-model-findings.md](../pending/tcp-model-findings.md). The model candidate of the initial window moves to
  its step M5. The budget of S10 is about 3.1 M tokens.

No decision is open.

## 9. Handover (state 2026-12-09)

This section holds what an agent needs to continue the plan without the session that wrote it.

### 9.1 State

- The review is done (`plan/done/tcp-test-review.md`). When this handover was written, the plan
  was a proposal: R1 to R6 of section 8 were open, and no repair was started. No test and no model
  file had changed. Since then, the second session did S0 and the user settled R1 to R6 (section
  8).
- Branch `topic/tcp-test-review` (worktree `/home/levy/workspace/inet-tcp-test-review`) holds only
  the commits of the two plans. It is on origin; it is not merged. S0 makes the repair branch.

### 9.2 Data outside git

Copy these folders before you rely on them: `/var/tmp` can be cleaned.

- The report: `/home/levy/workspace/inet-master/audit/tcp-test-review/` (`audit/` is gitignored):
  `report.md`, `groups.md` (the 65 groups with their tests), `findings.md` (the evidence of each
  non-OK test), `verdicts.csv` (860 rows).
- The work folder `/var/tmp/claude-tcp-test-review/` (336 MB):
  - `tree/`: `git archive` of `9222030454` (`tests/`, `doc/project/evidence/`, `src/**/*.ned`,
    `src/**/*.msg`). This is the view of the reviewers. Make it again from the commit under review
    before a re-review.
  - `linux/src/`: the TCP files of Linux 7.1.3 (stable tree, commit `199c9959d3`).
  - `packets/`: the 53 batch packets; `results/`: the result files (`<batch>.md` Sonnet,
    `<batch>.opus.md` Opus).
  - `adjudication/`: `packets/` and `results/` of the 45 runs, `joined.csv`, `verdicts.csv`,
    `findings-ordered.md`, `findings-<part>.md`, `groups-<part>.md`.
  - `pilot/`: the pilot. Do not show `seed-key.md` to a reviewer.
- The RFC texts: `/home/levy/workspace/standards/RFC/rfcNNNN.txt`.

### 9.3 Review tools (`/var/tmp/claude-tcp-test-review/tools/`)

| File | Use |
|---|---|
| `primer.md` | the rules of a reviewer: sources, black-box boundary, verdicts, library reference, result format |
| `adjudicator.md` | the rules of an adjudicator (Part A: confirm or reject findings; Part B: review from scratch) |
| `grouper.md` | the rules of a grouping agent |
| `known-module.md` | points that a re-review must not report again (an example of a known-points file) |
| `inventory.py`, `build_packets.py`, `expand_packet.py` | the inventory and the packets; `build_packets.py --only <file of test paths> --batch-id <id>` makes one packet for a subset |
| `check_results.py` | checks result files against their packets |
| `join_verdicts.py`, `build_adjudication.py`, `check_adjudication.py` | the adjudication: join, run packets, checks |
| `build_recheck.py <kind> [known-file]` | packets with only a Part B, for a re-review of OK tests |
| `merge_verdicts.py`, `split_findings.py`, `check_groups.py`, `build_report.py` | final verdicts, groups, report |

Run each script with `python3 -I`. To examine changed tests again:

1. Make `tree/` again from the commit under review (the `git archive` above).
2. Write the paths of the changed tests into a file, and run `build_packets.py --only` for groups
   of about 25 tests.
3. Start one Opus subagent for each packet with this prompt: "You are a reviewer in a black-box
   review of the TCP tests of the INET simulation framework. 1. Read the primer
   `/var/tmp/claude-tcp-test-review/tools/primer.md` completely. 2. Review the batch `<id>`: the
   packet is `/var/tmp/claude-tcp-test-review/packets/<id>.md`. 3. Write your result file to
   `/var/tmp/claude-tcp-test-review/results/<id>.md`. Write the full file name of each test in the
   `test` column. Reply with the one line of section 7 only." Run at most 5 agents at a time.
4. Run `check_results.py` on the result files. Examine each non-OK row of a repaired test; for many
   rows, use the adjudication tools.

The reviewers must not read the TCP model code, the results ledgers, the test logs or the git
history. The repair itself (S6 D4 estimates, S9) can read the model code.

### 9.4 Build, runs and commits

- Environment: `source /home/levy/workspace/omnetpp-6.x/setenv -q`, then `source setenv -q` in the
  worktree, then `export INET_ROOT=<worktree>`. Build in debug mode: the module suite runs in debug
  only.
- Runs: `opp_run_module_tests -m debug` and `opp_run_protocol_tests -m debug -w tcp` (opp_repl;
  the CI forms are in `.github/workflows/module-tests.yml:372` and `protocol-tests.yml:369`).
- Commits of a plan: subject `plan: change: <what>` (or `plan: add:` for a new plan), and the
  trailers `Plan: <plan path>` and `Change: plan | behavior.change | - | <plan name>`. A move to
  `plan/done/` is its own commit, without other changes (rule PR-SPLIT-MOVE). Before each push,
  run `doc/project/enforcement/check-commits.sh origin/master..HEAD` and
  `doc/project/enforcement/check-classification.sh origin/master..HEAD`.
- No `Co-Authored-By` trailer. Commit body: one line for each paragraph. Push only when the user
  asks; work on a local branch, without a pull request until the user asks for one.
- Report to the user after each stage and wait for the go.
