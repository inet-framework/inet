# The last two TCP defects: the classes that ignore ECE, and Karn's algorithm after a timeout

Status: **done**, 2026-12-19: both defects are repaired by the landing series of K4. After the end of
[tcp-model-findings.md](../done/tcp-model-findings.md) (R27), the user chose to repair exactly these two of its backlog,
as one last group (about 1.1 M tokens). A new finding of this work goes only into the backlog of that plan (section 6),
unless the user asks for work on it.

## 1. The defects

1. **The classes that ignore ECE** (item 10 of the plan of the model findings). `TcpTahoe`, `TcpVegas`, `TcpWestwood`
   and `TcpNoCongestionControl` negotiate ECN and send ECT, but they ignore ECE: no cut and no CWR, so each later ACK
   keeps ECE (RFC 3168 section 6.1.2). With the default `tcpEcnMode = "passive"`, a peer that requests ECN gets this
   behavior. The repair that the user chose: these classes do not negotiate ECN (a TCP without ECN support is allowed);
   the other way, a reaction to ECE as Reno, goes to gate A as the alternative.
2. **Karn's algorithm after a timeout** (candidate C49). The go-back after a retransmission timeout starts an RTT
   measurement on a retransmitted segment (`tcp_tlp_9` logs "measured 204 ms on rtseq 1501", the second send of that
   segment), against RFC 6298 section 3 (Karn's algorithm; rfc6298.txt:184-187). The test shows first whether the
   timestamps (on by default) prevent it.

## 2. Steps

- [x] **K1** A failing test and a preview repair of each defect (one agent); the texts that a repair makes false change
  in its commit: the notes "Known defect" in the NED comments and `doc/project/evidence/model/tcp/state.md`.
  - Done (series `k1-series`; the data in `runs/k1/` of the evidence folder
    `/home/projectured/workspace/tcp-model-findings-evidence`). Defect 1: the module tests `tcp_ecn_tahoe_1`,
    `tcp_ecn_vegas_1`, `tcp_ecn_westwood_1` and `tcp_ecn_nocongestioncontrol_1`, the class at both ends; the model sent
    an ECN-setup SYN and SYN-ACK and ECT(0).
    Repair: `TcpAlgorithm::supportsEcn()`, false in the four classes, and `configureStateVariables()` turns ECN off.
    Defect 2 happens only without the timestamp option, with SACK and without it; with the option the TSecr makes the
    sample unambiguous (RFC 7323). The protocol tests `Rfc6298KarnsRuleGoBack` and `Rfc6298KarnsRuleGoBackNoSack`;
    repair: `sendData()` ends the measurement that `dataSent()` starts on data below the SND.MAX of before the send.
  - New findings, to the backlog of tcp-model-findings.md: DumbTcp also ignores ECE (K1-B1); Limited Transmit during
    the go-back after a timeout times and skips the wrong data (K1-B2).
- [x] **K2** A black-box review of the tests.
  - Done (`results/k1r-01.md` of the review folder): all 6 tests OK. Its minor remark is taken: in the two Karn tests
    the go-back and its ACK have 0.5 s each, so the ACK comes inside the 1 s guard.
- [x] **K3** Gate A with the source diff.
  - Approved on 2026-12-19 with one change: the decline warns only when `tcpEcnMode` requests ECN ("rfc3168",
    "accecn") and is silent in "passive" and "accecn-passive", so the default logs no warning for each connection of
    these classes. The reaction to ECE as TcpReno is not taken; the Karn repair as previewed.
- [x] **K4** The landing with the re-records of the moved results, gate B; the backlog of the plan of the model findings
  marks the two defects as repaired; this plan moves to `plan/done/`.
  - The landing series: this plan, the ECN commit (tests, repair, texts; no result moves), the Karn commit (tests,
    repair, texts; 2 statistical tests move: `examples/inet/tcpwindowscale -c WS_enabled` and
    `showcases/visualizer/canvas/instrumentfigures`, where the go-back after a timeout took samples from earlier copies,
    0.024 ms against an RTT of 1.13 s in the first; re-recorded on the statistics branch
    `topic/tcp-ecn-classes-and-karn-rule`, no fingerprint moves), this change, and the move of this plan.

The rules of [tcp-model-findings.md](../done/tcp-model-findings.md) section 2 hold here.
