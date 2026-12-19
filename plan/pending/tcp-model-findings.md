# TCP model findings that wait for a test

Status: pending. Created on 2026-12-19 by decision R24 of [tcp-test-repairs.md](../done/tcp-test-repairs.md): step S9 of that
plan repaired and landed each model finding that had a failing test (49 findings, through #1724 and #1728 to #1738).
The findings below have no failing test yet, so they are new model work, not repairs of existing tests. This plan holds
them, so that the plan of the test repairs can close with its step S10.

## 1. Goal

For each finding: a test that fails on the model for the finding alone, reviewed black-box; then the repair of the
model, its gates, and its landing. A finding can end as withdrawn when its test shows that the model is right.

## 2. Rules

The rules of the plan of the test repairs hold here; read its sections 3 and 8 and its S9 notes:

- Rule D2-B: a default follows the current RFC; D2-A: an opt-in value may break an RFC rule if its NED comment names the
  rule; D4: a Linux behavior of LinuxTcp follows Linux where the change is small, by a parameter at the end of the Tcp
  parameter list (as R15 to R18 and R21.1).
- The rules of a test (lessons of S9): a test sets no own value that breaks a MUST or a SHOULD of a current RFC unless it
  is its subject; it observes its preconditions and its stimulus by what the tester sees; a test of a Linux behavior pins
  values that Linux gives; each sentence is true; it separates the repaired rule from each simpler wrong rule that its
  scenario allows.
- The procedure of a group (S9): one preview agent in a worktree, with one commit for each item, the suites at each
  commit, packetdrill in the image of the CI, and the reach with the feature TcpLwip enabled; the decisions of the user;
  black-box review rounds; gate A with the code; a landing series with the re-records in the commits that move results
  (TR-BASELINE-ATTRIBUTION: split a commit above 30 lines that moves a baseline); gate B; the statistics branch pushed
  before INET.
- Lessons: no `git stash` in parallel worktrees; one agent at a time uses the packetdrill job copy; an ERROR of an lwIP
  run hides a moved result; a CI clone fault ("fatal: early EOF") is cured by running the job again.

## 3. The findings

Items 1 to 8 are items 3 to 10 of the list S9 of the plan of the test repairs (loss recovery of `Tcp`, found in S2c);
items 9 and 10 are its findings 60 and 61.

1. TLP acts in the DupThresh mode (RFC 8985: TLP requires RACK, rfc8985.txt:499).
2. No PTO is armed on an ACK of new data while a probe is out (RFC 8985 restarts it, rfc8985.txt:935-938, 987-993).
3. The rule "rfc" does not hold after an RTO with SACK: `tcp_sack_5` sends 3501:4001 with cwnd 1000 at SND.UNA 2501
   (rfc5681.txt:152-154).
4. PRR counts lost bytes as in flight after a tail loss probe (`tcp_sack_1`; rfc9937.txt:480-483).
5. RACK and equal send times: a retransmission sent at the same instant as new data counts as older, so it is
   retransmitted again and comes back as a D-SACK (rfc8985.txt:680-692).
6. A RACK retransmission carries SACKed data (`tcp_dsack_3`, default trace; rfc6675.txt:299-309).
7. The cwnd of NewReno at a full ACK is min(ssthresh, FlightSize + SMSS), where RFC 6582 says max(FlightSize, SMSS) +
   SMSS (Rfc6582Recovery.cc:59-61; rfc6582.txt:263-266).
8. Minor: RACK logs a segment as lost by time that the same ACK acknowledges. Withdrawn by R26: no observable effect
   (M1).
9. F-s9fr-1: the first window that LinuxTcp offers is advertisedWindow 65535 of Tcp, where Linux 7.1.3 offers
   rounddown(tcp_full_space(), mss), 64240 for an MSS of 1460, in its SYN (tcp_output.c:243-245, 4142-4151, 1653), and
   caps rcv_ssthresh at 65536 - 1460 (tcp_input.c:764-771); `tcp_linux_defaults_1` sets advertisedWindow to 64240 since
   group 6 of S9 (R20.8); small; the reach in the LinuxTcp tests and in packetdrill is not measured.
10. F-s9g-1: TcpTahoe, TcpVegas, TcpWestwood and TcpNoCongestionControl negotiate ECN and send ECT(0), but ignore ECE: no
    cut and no CWR, so each later ACK keeps ECE (cwnd 8000 for TcpTahoe and TcpWestwood, 4000-5000 for TcpVegas, against
    2000 and CWR on A007 for TcpReno; `runs/s9-g/candidates/ece-ignored-*.out` of the evidence folder
    `/home/projectured/workspace/tcp-test-repairs-evidence`); RFC 3168 section 6.1.2; Linux enters CWR for every
    congestion control (tcp_enter_cwr()); the repair chooses between a reaction to ECE and no ECN for these classes
    (R21.5).

The candidates without a test that the groups of S9 found are in the S9 notes of the plan of the test repairs (the
paragraphs "Candidates of group N without a test", and the candidates of R20, R21 and R23 in its section 8) and on the
evidence pages `s9-groupN-evidence.md` of the evidence folder. Step M5 sorts them.

The final check S10 of that plan found one more candidate (decision R25): with an SMSS of 1448, the default
`initialWindow = "rfc3390"` gives an initial window of 4380 bytes (RFC 3390). RFC 5681 bounds it at 3 × SMSS = 4344
bytes (rfc5681.txt:246-247), and `Tcp.ned` calls 4380 "the upper bound of RFC 5681 section 3.1" (result
`s10r-09.md` of the review folder).

## 4. Steps

- [x] **M1 Tests of items 1 to 8.** One agent writes a failing test for each item (or shows that the model is right, and
  the item is withdrawn), with the evidence of its run; black-box review; the user chooses the repairs.
  - Started on 2026-12-19 with M5 (the user approved about 1.3 M tokens and asked to see the diff of the model when
    choosing, as in S9). One Opus agent (0.61 M) wrote a new module test for each of items 1 to 7, each failing on the
    model for its finding alone, and a preview repair of each (series `m1-series`; report `runs/m1/report.md` of the
    evidence folder `/home/projectured/workspace/tcp-model-findings-evidence`): tcp_tlp_9, tcp_tlp_10,
    tcp_sack_rto_3, tcp_prr_3, tcp_rack_4, tcp_sack_9 and tcp_newreno_full_ack_1. Item 8 has no observable effect.
  - Each repair follows the current RFC (D2-B): no TLP in the DupThresh mode; the PTO restarts at an ACK of new data
    while a probe is out, and its expiry re-arms the RTO; with rule "rfc" the data that the go-back after an RTO skips
    counts in the window; with RACK the inflight of PRR counts retransmissions by their marks; RACK orders the sends of
    one simulation time by their events; a retransmission ends before a segment that is SACKed whole; the full ACK of
    TcpNewReno takes max(FlightSize, SMSS) + SMSS. 133 lines of model source. Two tests change with their repairs:
    tcp_dctcp_recovery_count_1 (item 5) and tcp_newreno_partial_1 (item 7).
  - Suites at the tip: 893 module PASS (7 new), 487 TCP protocol PASS and 1 expected FAIL, 169 unit PASS; packetdrill
    303 PASS and the 3 failures of master (a first form of item 6, a cap at any SACKed byte, broke a Linux script);
    21 fingerprint runs and 14 statistical tests move (items 2, 3, 4 and 6), each attributed.
  - The black-box review (packet `m1r-01`, 0.20 M): 8 of the 9 tests OK; tcp_newreno_partial_1 pinned an end time that
    only option (1) of the full ACK gives (RFC 6582 allows option (2)), and pins only the count of A now.
  - New candidates for M5: the go-back after an RTO measures the RTT of a retransmitted segment (Karn,
    rfc6298.txt:184-187); with rule "linux" the skipped data of the go-back does not count against rwnd; `markLost()`
    keeps the retransmitted mark of a region that was not lost.
- [x] **M2 Repairs of items 1 to 8**, as a group of S9: preview, decisions, review, gate A, landing, gate B.
  - Gate A approved on 2026-12-19 (R26). The landing: one commit for each item with its test, its release note and the
    re-records of its moved results; item 6 in two commits (the helper of the queue, then the cap), so that each
    commit that moves a baseline has a small cause.
  - Landed through #1742 on 2026-12-19 (master `5f50a24e3c`, 9 commits, range-diff equal): `e2fb6460ab` (item 1),
    `c89dfdac42` (2), `7259b893c6` (3), `db5f1905b5` (4), `a153ae78ec` (5), `f99411dc65` (the helper of item 6),
    `fcb79d56cc` (6), `303a73b35a` (7) and the plan commit. 21 fingerprint runs and 14 statistical tests were recorded
    at items 2, 3, 4 and 6 (item 4 moves 13 statistical tests, not the 12 of the preview, and acts in every recovery
    with RACK, not only after a tail loss probe); the statistics commits f9267e531e, b5795998d6, 550af317fa and
    6e7a69c0ff are on statistics master with the mark d1e8c8cf. Gates: the suites at each commit, the new tests fail at
    their parents, the attribution, packetdrill 303 PASS and the 3 failures of master, check-pull-request.sh --pr 1742.
    Done.
- [ ] **M3 Item 9**, the first window of LinuxTcp: a failing test, the measure of its reach in the LinuxTcp tests and in
  packetdrill, the repair, and `tcp_linux_defaults_1` without its own value.
- [ ] **M4 Item 10**, the classes that ignore ECE: the user decides between a reaction to ECE (with CWR) and no ECN for
  these classes; a failing test; the repair.
- [ ] **M5 The candidates.** A list of each candidate with its source; the user chooses which get a test here, which go
  to another plan, and which are closed.
- [ ] **M6 The own value of the delayed ACK** (decision R25 of the plan of the test repairs). 45 tests turn the delayed
  ACK off with `delayedAcksEnabled = false`, which breaks SHLD-18 (rfc9293.txt:2326). The rule of a test forbids that
  own value unless it is the subject of the test (decided point 8 of the review). The first review gave these tests OK
  before that rule. The final check S10 repaired the 9 tests of its review set in the same way. For each test: use
  `delayedAckFrameCount = 1` (SHLD-19) where the scenario needs an ACK for each segment, or drop the line; re-pin a
  changed output with its source; black-box review. `TcpDelayedAcksEnabledOff` keeps the value, because it is its
  subject, and `tcp_prr_1` keeps it by decision R11. The list (under `tests/`, file
  `runs/s10/delayed-ack-off-m6.txt` of the evidence folder):
  - module: tcp_ack_seq_1, tcp_dctcp_inferred_sack_1, tcp_dctcp_sack_recovery_1, tcp_dsack_1, tcp_dsack_2,
    tcp_dsack_3, tcp_ecn_echo_2, tcp_path_mtu_1, tcp_rcvbuf_1, tcp_rcvbuf_2, tcp_rcvbuf_autotune_2, tcp_rcvbuf_grow_1,
    tcp_rcvbuf_grow_2, tcp_rcvbuf_lock_1, tcp_rcvbuf_lock_2, tcp_rcvbuf_lock_3, tcp_rcvbuf_shrink_1,
    tcp_rcvbuf_shrink_2, tcp_rcvbuf_shrink_3, tcp_rcvbuf_shrink_4, tcp_rcvbuf_truesize_1, tcp_rexmit_boundaries_1,
    tcp_rexmit_boundaries_2, tcp_rto_params_2, tcp_sack_1, tcp_sack_3, tcp_sack_inflight_1, tcp_tahoe_sack_1,
    tcp_window_update_read_1;
  - protocol/tcp/parameter: congestion/TcpVegasAlphaLinux, congestion/TcpVegasAlphaZero,
    congestion/TcpVegasGammaOther, send/TcpSwsOverrideAfterRtoRfcLower;
  - protocol/tcp/rfc: Rfc5681SsthreshRecordedAtHystartExit, Rfc6298KarnsRuleFastRetransmit,
    Rfc6298TimerAfterFastRetransmit, Rfc6298TimerInRackRecovery, Rfc6675DuplicateAckWithData,
    Rfc8985RackMinRttSendTimes, Rfc8985ReorderingTimerInRecovery, Rfc8985TailLossProbeLastSegment,
    Rfc9293SwsOverridePeerData, Rfc9293SwsOverrideWindowUpdate, Rfc9937PrrBudgetWithSackOption,
    Rfc9937PrrNoSlowStartAfterLoss.

## 5. Decisions

The decisions D2 to D4 and R1 to R25 of the plan of the test repairs hold here; the decisions of this plan go on with
R26.

- **R26 Gate A of items 1 to 8** (2026-12-19, "Yes"; about 0.8 M tokens for the landing): the seven repairs of items 1
  to 7 as previewed in M1, each by the current RFC; item 8 is withdrawn. The other ways that the preview names (TLP in
  the DupThresh mode as a choice of INET; a re-arm of the PTO only at ACKs; the Linux re-arm of the RTO from the send
  time of the head with tlpRule "linux"; option (2) of the full ACK) are not taken.
