# TCP model findings that wait for a test

Status: pending. Created on 2026-12-19 by decision R24 of [tcp-test-repairs.md](tcp-test-repairs.md): step S9 of that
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
8. Minor: RACK logs a segment as lost by time that the same ACK acknowledges.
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

## 4. Steps

- [ ] **M1 Tests of items 1 to 8.** One agent writes a failing test for each item (or shows that the model is right, and
  the item is withdrawn), with the evidence of its run; black-box review; the user chooses the repairs.
- [ ] **M2 Repairs of items 1 to 8**, as a group of S9: preview, decisions, review, gate A, landing, gate B.
- [ ] **M3 Item 9**, the first window of LinuxTcp: a failing test, the measure of its reach in the LinuxTcp tests and in
  packetdrill, the repair, and `tcp_linux_defaults_1` without its own value.
- [ ] **M4 Item 10**, the classes that ignore ECE: the user decides between a reaction to ECE (with CWR) and no ECN for
  these classes; a failing test; the repair.
- [ ] **M5 The candidates.** A list of each candidate with its source; the user chooses which get a test here, which go
  to another plan, and which are closed.

## 5. Decisions

None yet. The decisions D2 to D4 and R1 to R24 of the plan of the test repairs hold here.
