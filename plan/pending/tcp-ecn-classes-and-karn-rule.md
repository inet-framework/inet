# The last two TCP defects: the classes that ignore ECE, and Karn's algorithm after a timeout

Status: **in work**, 2026-12-19. After the end of [tcp-model-findings.md](../done/tcp-model-findings.md) (R27), the
user chose to repair exactly these two of its backlog, as one last group (about 1.1 M tokens). A new finding of this
work goes only into the backlog of that plan (section 6), unless the user asks for work on it.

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

- [ ] **K1** A failing test and a preview repair of each defect (one agent); the texts that a repair makes false change
  in its commit: the notes "Known defect" in the NED comments and `doc/project/evidence/model/tcp/state.md`.
- [ ] **K2** A black-box review of the tests.
- [ ] **K3** Gate A with the source diff.
- [ ] **K4** The landing with the re-records of the moved results, gate B; the backlog of the plan of the model findings
  marks the two defects as repaired; this plan moves to `plan/done/`.

The rules of [tcp-model-findings.md](../done/tcp-model-findings.md) section 2 hold here.
