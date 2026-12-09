# Black-box review of the TCP tests

Status: **done** on 2026-12-09 (approved the same day: the user accepted each recommendation of section 8). The report is in `audit/tcp-test-review/` of inet-master; the repairs need a new plan.
Branch `topic/tcp-test-review`, worktree `/home/levy/workspace/inet-tcp-test-review`. The plan
commits go to this branch; the review changes no other INET file.

## 1. Problem and goal

The user wants to know that each TCP test guards the correct TCP behavior. If the model passes
all tests, then the model must do what the RFCs and Linux do, as far as the tests reach.

The review examines each test one at a time. It asks two questions:

1. Does the test expect the behavior that its source (an RFC, Linux, a paper, a NED claim) gives?
2. Does the test fail for a plausible wrong behavior of that claim?

The review is **black box**: it judges the test against the source, not against the model code.
It does not run a test, and it does not change INET. Repairs come later, in a separate plan, with
a decision of the user for each finding.

Not a goal: the completeness of the tests (behavior that has no test). The coverage ledger
`doc/project/evidence/model/tcp/coverage.md` already lists the owed rows.

## 2. Facts (master `9222030454`, 2026-12-09)

| Group | Path | Tests | Size | Oracle |
| --- | --- | --- | --- | --- |
| RFC tests | `tests/protocol/tcp/rfc/` | 101 | 555 KB | ProtocolTester steps; `Checks <ID>` lines that cite the catalogs |
| Parameter tests | `tests/protocol/tcp/parameter/<group>/` | 357 | 962 KB | ProtocolTester steps; the claim is the NED comment (`parameters.md`) |
| App test | `tests/protocol/tcp/app/` | 1 | small | ProtocolTester steps |
| Module tests | `tests/module/tcp*.test` | 386 | 890 KB | `%contains` lines of the TCPTester dump and of model log lines |
| Unit tests | `tests/unit/` (TCPReceiveQueue, TcpSackRexmitQueue, AccECN, AE bit, Fast Open wire formats) | 16 | small | `%contains` of printed values |

- In all, about 860 tests and about 2.4 MB of test text (about 600 k tokens).
- Statement catalogs with verbatim quotes and line numbers exist for RFC 1122, 5681, 6298 and
  9293 (`doc/project/evidence/standard/rfcNNNN/catalog.md`). The checks map
  (`doc/project/evidence/protocol/tcp/checks.md`, `checks/*.md`) connects a check ID to statements.
- The tests cite about 40 RFCs. The `standards` project has only 8 of them as text: 1122, 5681,
  5682, 6298, 7323, 8985, 9293, 9438. RFC 6675, 9768, 7413, 2018, 3168, 4821, 6582, 8257 and
  others are not there.
- No Linux source tree is on this machine (only headers). The packetdrill wrappers use Linux
  7.1.3 as the reference; some notes cite Linux v7.0.14.
- The module tests often check a model log line (for example `F-RTO: spurious retransmission
  timeout detected`). A log line is the model's own report, not an observable behavior.
- The parameter tests have a cross-class check (`cross_class.py`): each test fails with the values
  of the other classes. This shows discrimination between classes, not against a wrong behavior.
- `audit/tcp-parameter-review/` holds an earlier **white-box** review of the parameters (October
  2026). It reviewed the model, not the tests. This review does not reuse its verdicts.

## 3. Scope

| In scope | Out of scope, and why |
| --- | --- |
| `tests/protocol/tcp/rfc/`, `parameter/`, `app/` | `tests/protocol/tcp/packetdrill/`, `tests/protocol/tcp/linux/`: packetdrill (the user's exclusion) |
| `tests/module/tcp*.test`, `tcpapp_lifecycle_*` | `MIPv6_tcp_handover`: a MIPv6 test |
| The 6 module tests that are ports of packetdrill scripts (they are INET tests) | `tests/fingerprint/`, `tests/statistical/`, `tests/speed/`: regression values, no behavior claim |
| The 16 TCP unit tests | |

The inventory script of step 2 also searches the test text for TCP tests with other names.

## 4. Design

### 4.1 Sources of truth

1. The current RFC. An obsoleted RFC (793, 1323, 2988, 3517) counts only through its successor.
2. Linux (one fixed version, see D2), for a choice that the RFC leaves free (MAY, SHOULD, ranges)
   and for features that only Linux defines.
3. The paper of an algorithm (Vegas, Westwood) if no RFC exists.
4. The NED comment, for a parameter test. The review also asks if the NED claim agrees with 1 to 3.

If the sources disagree, the reviewer does not decide. It reports a CONFLICT.

### 4.2 The black-box boundary

The reviewer can read:

- the batch packet and the primer (section 4.4);
- RFC texts in `standards/RFC/`, by section;
- the Linux tree, by function name;
- interface files of INET: `*.ned` and `*.msg` of TCP (parameter and field docs), the test
  libraries `tests/protocol/lib/`, `tests/module/lib/`, `tests/unit/lib/`.

The reviewer must not read the TCP model code (`src/inet/transportlayer/tcp*/**/*.cc`, `*.h`),
the results ledgers, test logs, or the git history of a test. The description of a test is a claim:
the reviewer ignores what it says about the model ("the model conforms") and checks what it says
about the scenario against the test code.

### 4.3 Verdicts

One row for each test. If more than one class applies, the row gives the worst one first.

| Verdict | Meaning | Evidence that the row must give |
| --- | --- | --- |
| OK | The oracle agrees with the source, and a wrong behavior of the claim fails. | the source line |
| WRONG | The test expects a behavior that the source forbids. | source quote (file:line) + test line |
| WEAK | A named wrong behavior passes: tolerance too wide, wrong observable, absent precondition, a guard that cannot fire. | the named wrong behavior |
| SELF-REPORT | The only oracle is a model log line, so the model reports its own correctness. | the log line |
| OVERSPEC | The test also rejects a correct behavior that the source allows. | the allowed alternative + source |
| MISLABEL | The claim (description, `Checks` line, class) and the code check different things. | both texts |
| CONFLICT | The sources disagree, and the test picks one. | both sources |
| UNCLEAR | The reviewer cannot decide. | the open question |

A signal or field that carries an RFC state variable (cwnd, ssthresh, SRTT, RTO) counts as an
observable if its NED or msg doc gives the RFC meaning. A module test pins each `%contains` line,
so the reviewer checks each pinned line, not only the line of the claim.

### 4.4 Cost control

The main costs are the number of agents, the number of turns of each agent (each turn reads the
context again), and spec text that an agent reads but does not need. The design reduces all three:

1. **Scripts do the mechanical work.** A script makes the inventory and the batch packets. No
   agent searches for tests or reads whole RFCs.
2. **One packet for each batch.** A packet holds about 25 tests of one topic, with the boilerplate
   removed (a family base plus each test's delta), and the source excerpts that the tests cite:
   catalog quotes by check ID, RFC sections by section number, the NED claim. An agent reads the
   primer and its packet in 2 or 3 reads and writes one result file. Target: at most 12 turns.
3. **53 batches instead of 860 agents.** The batches follow the topics (the check groups of
   `checks/`, the parameter groups, the module test families), so the source excerpts are shared.
4. **Sonnet for the first pass, Opus only where judgment counts:** the primer, the pilot
   comparison, and the adjudication of non-OK verdicts (expected about 10 %).
5. **Short returns.** An agent writes its rows to a file and returns one line of counts. The
   main session reads only the counts and the non-OK rows.
6. **A pilot before the main pass**, with a measured cost for each test and a measured recall.

Rough estimate, to be replaced by the pilot's measurement: about 0.8 M tokens of fresh test and
source text in all batches (3.27 MB of packets); Sonnet total some 10 to 20 M tokens, most of them cache reads; Opus
about 1 to 2 M tokens. A naive design (one agent for each test, each reads whole RFCs) costs about
50 to 100 M tokens.

## 5. Steps

Work folder: `/var/tmp/claude-tcp-test-review/` (on disk, not in the tmpfs). Final report:
`audit/tcp-test-review/` of inet-master (gitignored).

- [x] **S1 Setup.** Pin the tree: `git archive 9222030454` of `tests/`, `doc/project/evidence/`,
  `src/**/*.ned`, `src/**/*.msg` into `tree/`. Download the absent RFC texts into
  `/home/levy/workspace/standards/RFC/` (never into INET). Get the Linux files of the chosen
  version with a sparse, blobless clone: `net/ipv4/tcp*.c`, `include/net/tcp*.h`,
  `include/uapi/linux/tcp.h`, `Documentation/networking/ip-sysctl.rst`. (Sonnet subagent.)
  Done: Linux 7.1.3 is commit `199c9959d3` of the stable tree, 1.8 MB of files (also
  `inet_connection_sock.c`, `syncookies.c`, `tcp_ipv6.c`, `net/core/sock.c`). 30 RFC texts were
  absent and are now in `standards/RFC/`, with 3465, 4015, 5827, 6528, 8312, 9406, 5482 and 1337
  for context. I did this step in the main session: it was a handful of commands.
- [x] **S2 Inventory.** A script writes `inventory.csv`: test, kind, family, cited sources (RFC +
  section, check IDs, Linux names, parameter + class), expected result, size. Opus checks the
  counts against section 2. (Sonnet subagent writes the script.)
  Done: 860 tests (rfc 101, parameter 357, module 385, unit 16, app 1). The search found 14 more
  files outside the list: `TransportConnectionVisualizer_1/2/5` (visualizer tests) and 11 self-tests
  of the protocol test library in `tests/protocol/self/`. They test no TCP behavior, so they stay
  out of scope.
- [x] **S3 Packets.** A script groups the tests into batches and writes one packet for each batch,
  at most about 120 KB, with the source excerpts. A check: each test of the inventory is in
  exactly one packet. (Sonnet subagent.)
  Done: 53 batches (module 20, parameter 21, rfc 11, unit 1), at most 25 tests each, 9 to 100 KB.
  The packets hold 3.27 MB: 2.24 MB of tests (2.46 MB before the shared blocks), 0.92 MB of sources
  and included ini files. A check rebuilds each test from its packet byte for byte; the packets
  hold no `%# expected-result:` line. 12 cited sections are not headings (the numbered rules of RFC
  6298 and the items of RFC 8257); the RFC 6298 catalog covers the former. The packets also hold
  each ini file that a test includes. Scripts: `tools/inventory.py`, `build_packets.py`,
  `expand_packet.py`.
- [x] **S4 Primer.** Opus writes the primer (about 10 KB): the semantics of the test libraries
  (ProtocolTester steps, the TCPTester script and dump format, unit tests), the boundary of 4.2,
  the verdicts of 4.3, and the result file format.
  Done: `tools/primer.md`, 24 KB: the rules (Opus) and a reference of the test libraries with
  file:line (a Sonnet subagent wrote it; I checked the end-of-run rule and `assertNotPacket` in the
  code). The library has no `expect`/`forbid`: the words are `once`, `never`, `meanwhile`,
  `capture*`. Its traps: at the end of the run a pending `never` or guard passes; a tap rule that
  never fires is silent; `assertNotPacket` passes when its expression throws; `%contains` is a
  substring; a dump line shows that TCP sent a segment, not that the peer got it.
- [x] **S5 Pilot.** One batch of about 25 tests (8 RFC, 8 parameter, 8 module, 1 unit) plus 5
  copies with seeded defects (a wrong expected value, a swapped order, an absent precondition, a
  too wide tolerance, a changed claim). The reviewer does not know which. A Sonnet agent reviews
  the batch; Opus reviews the same tests on its own. Measure: recall of the seeded defects,
  agreement with Opus, tokens for each test. **Report to the user and wait for the go.**
  Done (record: `pilot/pilot-adjudication.md`): recall of the seeds Sonnet 5/5, Opus 4/5 (Opus
  did not do the ack arithmetic of a dump line). 25 of 30 rows agree. Real findings: DcTcpGRfc8257
  WRONG (RFC 8257 starts alpha at 1, the test needs alpha from 0), Rfc6298InitialTimeout WEAK +
  OVERSPEC (3 s passes; a handshake sample + TLP fails), tcp_frto_1 SELF-REPORT + CONFLICT (RFC
  5682 vs Linux), and 4 more. Wrong OK rows: Sonnet 1/19, Opus 2/21. Cost: Sonnet 6.5 k tokens and
  Opus 7.8 k tokens for each test; 860 tests need about 5.6 M Sonnet tokens. Non-OK rate about
  22 %. Seven rules from the misses went into section 5 of the primer.
- [x] **S6 Main pass.** 53 batches, in waves of at most 8 agents. After each wave, a script
  checks that each test has exactly one row (no truncation), and Opus reads one result file.
  Done (2026-12-09): Sonnet reviewed all 53 batches in a rolling window of 8 agents; Opus
  reviewed the 11 RFC batches a second time (D4), in place of one Opus read for each wave.
  `tools/check_results.py` passes all 64 result files: each test has one row with its full name,
  and each non-OK row has a finding. Sonnet verdicts for the 860 tests: OK 544, WRONG 15, WEAK 97,
  SELF-REPORT 44, OVERSPEC 56, MISLABEL 11, CONFLICT 74, UNCLEAR 19 (non-OK 37 %). By kind: RFC
  51 of 101 non-OK, module 160 of 385, parameter 99 of 357, unit 6 of 17. Opus on the 101 RFC
  tests: OK 34, WRONG 2, WEAK 41, OVERSPEC 13, MISLABEL 2, CONFLICT 9. Sonnet and Opus give the
  same verdict for 51 of 101 RFC tests; Opus finds 25 non-OK rows that Sonnet gives OK, Sonnet 9
  the other way, so Sonnet misses about half of the real points. The RFC results come from before
  the instrumentation rule of the primer, so S7 groups their OVERSPEC rows on "Recorded" tests.
  Three reply lines of the agents had a wrong OK count; the result files are the record.
- [x] **S7 Adjudication.** A script joins the verdicts with the last run results (PASS, expected
  FAIL). Opus subagents (one for each topic, at most 5) confirm or reject each non-OK and UNCLEAR
  row, and re-review a random 5 % of the OK rows of each kind. If more than 1 of 20 sampled OK
  rows of a kind is wrong, Opus reviews that kind again.
  Facts (2026-12-09): the Opus second pass of all 53 batches is done; Opus verdicts for the 860
  tests: OK 431, WRONG 44, WEAK 170, SELF-REPORT 51, OVERSPEC 46, MISLABEL 12, CONFLICT 100,
  UNCLEAR 6. Both reviewers give OK to 375 tests; 485 tests have a non-OK verdict of at least one
  reviewer (same verdict 182, both non-OK with different verdicts 78, Opus only 169, Sonnet only
  56). Only `Rfc9293ChecksumDefault` declares `%# expected-result: FAIL`; the other 859 tests
  declare or imply PASS. 485 rows do not fit in 5 contexts, so the adjudication runs in 27 runs
  (`tools/build_adjudication.py`: the batches of one family, at most 30 rows; small parameter
  runs merged), at most 5 at a time, with `tools/adjudicator.md`. Each run also re-reviews its
  share of the sample (5 % of the both-OK tests of each kind, at least 2: 22 tests) without the
  reviewers' verdicts. `tools/check_adjudication.py` checks each result file.
  Adjudication done (27 runs, all files pass the check): final verdicts of the 485 + 22 rows: OK
  63, WRONG 45, WEAK 196, SELF-REPORT 52, OVERSPEC 36, MISLABEL 13, CONFLICT 95, UNCLEAR 7; 117
  reviewer findings rejected. Sample of the both-OK tests: module 2 of 8 not OK (one WRONG of the
  PSH cause below, one SELF-REPORT), parameter 1 of 10 (WEAK), RFC 0 of 2, unit 0 of 2. So the
  rule applies to module and parameter: Opus re-reviews their other both-OK tests (140 module in
  8 runs, 182 parameter in 10 runs, `tools/build_recheck.py`), with the known points of
  `tools/known-module.md` for the module runs.
  Systemic finding: `tests/module/lib/defaults.ini:51` selects `LegacyTcp` for all module tests,
  and `LegacyTcp.ned` sets `pushLastBufferedSegment = false`, which breaks RFC 9293 MUST-61 (PSH on
  the last buffered segment). 230 module tests pin a data segment and no pinned data segment has
  `P`. The module tests also inherit the other legacy defaults (`initialRto = 3s`, no PRR, no TLP,
  ECN and PMTUD off), so they check `LegacyTcp`, not `Tcp`.
  Re-review done (2026-12-09, 18 runs, all 45 result files pass the check): module 13 of 140
  not OK (9.3 %: WEAK 7, WRONG 4, MISLABEL 1, CONFLICT 1), parameter 8 of 182 (4.4 %: WEAK 4,
  OVERSPEC 3, CONFLICT 1). So each module and parameter test has an Opus verdict; 31 both-OK RFC
  and unit tests have only the two reviewers' OK. `tools/merge_verdicts.py` gives the final
  verdicts of the 860 tests (same set as `inventory.csv`): OK 395, WRONG 49, WEAK 207,
  SELF-REPORT 52, OVERSPEC 39, MISLABEL 14, CONFLICT 97, UNCLEAR 7. By kind, not OK: module 245
  of 385, parameter 156 of 357, RFC 58 of 101, unit 6 of 17. The only expected-FAIL test
  (`Rfc9293ChecksumDefault`) is WEAK, so no WRONG verdict is on an expected-FAIL test.
- [x] **S8 Report.** `audit/tcp-test-review/report.md` and `verdicts.csv`. Order of the findings:
  WRONG on a passing test (the test guards a defect), WRONG on an expected-FAIL test (a false
  model finding), WEAK, SELF-REPORT, MISLABEL, CONFLICT, OVERSPEC. Then a proposal for a repair
  plan.
  Done (2026-12-09): the 465 non-OK tests are in 65 groups by cause (WRONG 16, grouped in the main
  session; WEAK 18 and the other verdicts 31, grouped by two Opus agents with
  `tools/grouper.md`); `tools/check_groups.py` checks that each non-OK test is in exactly one
  group with its final verdict. `tools/build_report.py` writes `audit/tcp-test-review/` of
  inet-master from `tools/report-template.md`: `report.md` (summary, six systemic findings, the
  group tables, the WRONG groups in full, method and reliability, a repair plan of 4 decisions
  and 8 stages), `groups.md`, `findings.md` and `verdicts.csv` (860 rows, the set of
  `inventory.csv`). No WRONG verdict is on an expected-FAIL test. Reliability: of the 465
  non-OK tests Sonnet found 60 %, Opus 89 %, both together 95 %; the re-examination of 344
  both-OK tests found the other 24 (7 %).

## 6. Verification

- The counts of `verdicts.csv` agree with `inventory.csv`.
- Each non-OK row gives its evidence (4.3), with a source file:line and a test line.
- The pilot gives the recall of the seeded defects and the miss rate; S7 gives the miss rate of
  each kind in the main pass.

## 7. Risks

- Sonnet can miss a subtle RFC point. The pilot measures this; D4 lets the RFC batches use Opus.
- A false finding costs the user time. Each finding needs evidence, and Opus confirms each one.
- The user changes tests on master during the review. The review uses the pinned tree; the report
  names the commit.

## 8. Decisions (settled 2026-12-09: as recommended)

- **D1 Scope.** Section 3. Recommended: as written.
- **D2 Linux version.** Recommended: Linux 7.1.3, the reference of the packetdrill wrappers.
- **D3 Black-box boundary.** Section 4.2. Recommended: as written (no model code, no runs).
- **D4 Reviewer model.** Recommended: Sonnet for the first pass, Opus for the adjudication; after
  the pilot, Opus for a kind if Sonnet misses seeded defects in that kind.
  After the pilot (2026-12-09) the user chose: Sonnet for all 53 batches, and Opus as a second
  reviewer of the 11 RFC batches (`results/<batch>.opus.md`). After S6 the user chose Opus as a
  second reviewer of the other 42 batches too (module, parameter, unit; about 6.5 M Opus tokens),
  because on the RFC tests Opus found 25 non-OK rows that Sonnet gave OK. S7 starts when these
  runs are done, and it merges the findings of both reviewers.
- **D5 Orchestration.** Recommended: Agent tool in waves. A Workflow script can also run the
  batches, but only if the user asks for it.
- **D6 OVERSPEC.** Recommended: report it, with the lowest priority.
