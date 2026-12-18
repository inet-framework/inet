# One fast retransmit in each window for TcpTahoe and TcpWestwood: tests for "tcp: fix: TcpTahoe and TcpWestwood start one fast retransmit in each window (RFC 6582 section 6)"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R5, commit C13, subject "tcp: fix: TcpTahoe and TcpWestwood start one fast retransmit in each window (RFC 6582 section 6)". The fault is BD-39 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc6582TahoeOneFastRetransmitPerWindow.test](rfc/Rfc6582TahoeOneFastRetransmitPerWindow.test), program `rfc6582_tahoe_one_fast_retransmit_per_window`
- [Rfc6582WestwoodOneFastRetransmitPerWindow.test](rfc/Rfc6582WestwoodOneFastRetransmitPerWindow.test), program `rfc6582_westwood_one_fast_retransmit_per_window`

## Protocol requirement and current gap

RFC 6582 section 4 names the problem: without SACK, a sender can not tell the duplicate ACK of a lost segment from the duplicate ACK of a segment that it sent again and that the receiver already had, so the losses of one window can start several fast retransmits. Its guard is the variable recover: at a fast retransmit and at a retransmission timeout (the steps "Three duplicate ACKs" and "Retransmit timeouts" of section 3.2), recover is the highest sequence number sent, and the third duplicate ACK starts a fast retransmit only when the cumulative ACK covers more than recover.

`TcpTahoe` and `TcpWestwood` tested `dupacks == dupthresh` and nothing else. Tahoe goes back to slow start from the first unacknowledged segment at its fast retransmit and at a timeout; Westwood retransmits one segment and inflates cwnd at its fast retransmit, as Reno does, and goes back only at a timeout. After a go-back, the duplicates of the segments that the receiver already had started another fast retransmit and another go-back. In `examples/inet/tcpclientserver` `inet-tahoe` run 0 the sender repeats this cycle about every 8 ms: 163 fast retransmits.

## Code correction and protocol result

Both flavours start recover at ISS - 1 when the connection is established, as `Rfc6582Recovery` does, so that a loss of the first data segment gets a fast retransmit. At a timeout, both set recover to `snd_max - 1`. Tahoe also sets it at its fast retransmit, because that goes back too; the fast retransmit of Westwood does not go back, so this commit left recover there, and item 29 of the TCP test repairs sets it there too (below). The third duplicate ACK starts a fast retransmit only when `snd_una - 1 > recover`, the test of `Rfc6582Recovery`; Westwood also inflates cwnd for further duplicates only then. The heuristics of RFC 6582 section 4 stay out, as in `~TcpNewReno`. So a real loss inside a go-back, below recover, waits for the retransmission timer.

## Test scenarios and assertions

Both tests run the flavour without SACK; host A sends 300000 bytes to host B. An observer marks a fast retransmit: a segment that host A sends again while it holds three duplicates of one ACK.

**Rfc6582TahoeOneFastRetransmitPerWindow.** The relay removes the 40th, 42nd and 44th data segments, once each. The guard forbids a second fast retransmit while the cumulative ACK does not cover more than the highest octet that host A had sent at the last fast retransmit; a step observes that case, the third duplicate ACK below that octet (at 0.20890912 s); the run must end with the ACK of all data. Before the commit, the duplicates of the go-back start a second fast retransmit at t = 0.2089 s, with the cumulative ACK 117672 equal to that octet + 1; after it, the test passes.

**Rfc6582WestwoodOneFastRetransmitPerWindow.** The relay removes six data segments of one window, the 40th, 42nd, 44th, 46th, 48th and 50th, so the retransmission timer expires. The guard forbids a fast retransmit after a timeout while the cumulative ACK does not cover more than the highest octet that host A had sent at the timeout; a step observes that case, the third duplicate ACK below that octet (at 1.2092914 s). Before the commit, the go-back starts a fast retransmit at t = 1.2093 s with the cumulative ACK 95952 below 117672; after it, the test passes.

Since the repairs of the black-box review (S5, round 1), the Westwood test checks the rule of its name in both steps of RFC 6582 section 3.2 that set recover: at each fast retransmit (step 2) and at each timeout (step 4). The relay also holds the 43rd, 45th and 47th data segments for 10 ms the first time, so that they reach host B after the fast retransmit of the 40th and bring three duplicates of the ACK of 84368 (the lost 42nd), below the recover of that fast retransmit (117671). Its observer counts a retransmission as a fast retransmit only when it leaves at the arrival of the third duplicate, so a retransmission by the timer does not count. Two steps observe the two cases: the third duplicate below the recover of the fast retransmit (at 0.2159 s), and the third duplicate below the recover of the timeout. `TcpWestwood` left recover at its fast retransmit (the code correction above), so it started a second fast retransmit at 0.2159 s, of 84368, and the test failed there as a model finding. With recover set at the fast retransmit of Westwood (a trial change, not committed), the test passed: the timeout came at 1.2081 s and the third duplicate below its recover at 1.2098 s.

Since round 2 of the re-review, the relay also removes the first retransmission of the 42nd segment, so that every sender needs the timeout: a sender with the partial-ACK handling of RFC 6582 section 3.2 (TcpNewReno, or Linux Westwood with the NewReno state machine) retransmits the 42nd at the partial ACK of the 40th and would repair the six losses one per round trip without a timeout; now that copy is lost, the duplicate ACKs below recover start no fast retransmit, and the retransmission timer repairs it (RFC 6582 section 4). A variant with `TcpNewReno` passed both steps and the timeout; with the scenario before, it missed the step of the timeout. A Westwood with recover set at its fast retransmit lost the first copy that its timer sent and needed a second timeout. `TcpWestwood` still started the second fast retransmit at 0.2159 s, of 84368, and the test failed there as before.

Since the re-review of 2026-12-13, the Westwood test leaves room for the heuristics of RFC 6582 section 4, which let a sender start a fast retransmit below recover. The ACK heuristic of section 4.1 enters fast retransmit when cwnd is more than SMSS and the last advance of the cumulative ACK is at most 4 SMSS. With the 40th and the 42nd lost, the partial ACK of the 40th advanced only 2 SMSS, so a sender with that heuristic resent the 42nd at its third duplicate ACK and failed the guard. Now the relay removes the 36th in place of the 40th, so the ACK jumps six segments, from the 36th to the 42nd. The scenario also turns the timestamps off, so the timestamp heuristic of section 4.2 can not apply either; a data segment then carries 1460 bytes, and the relay rules count in 1460. An observer keeps the last advance of the cumulative ACK (prev_highest_ack and highest_ack of section 4.1). The guard fails only a fast retransmit below recover after an advance of more than 4 SMSS, and both steps of the rule require such an advance. `TcpWestwood` started the second fast retransmit at 0.2159 s, of 84860, after an advance of 8760 bytes (4 SMSS = 5840), and the test failed there as before, up to item 29 (below). A variant with `TcpNewReno` passes: the third duplicate ACK below the recover of the fast retransmit comes at 0.2083 s, after the advance of 8760 bytes; the timeout at 1.2074 s; the third duplicate ACK below its recover at 1.2090 s, after a jump of 42340 bytes. With the 40th lost as before (an advance of 2920 bytes), the guard lets the fast retransmit of `TcpWestwood` pass as one of the heuristic, and the step of the rule is never reached.

Since item 29 of the TCP test repairs (step S9, decisions R19.4 and R22.2 of [tcp-test-repairs.md](../../../plan/pending/tcp-test-repairs.md)), `TcpWestwood` also sets recover at each fast retransmit, as RFC 6582 section 3.2 step 2 says and as `TcpTahoe` and `TcpNewReno` do; Linux sets high_seq at each entry into recovery, for every congestion control (`tcp_init_cwnd_reduction()`). A flag of its state, `fastRecovery`, keeps the inflation of cwnd for the further duplicates of the fast recovery that a fast retransmit started; the first ACK of new data and a timeout end it, and only the end of a fast recovery sets cwnd to ssthresh. The first fast retransmit, of the 36th at 0.2051 s, sets recover to 109679; the third duplicate of the ACK of 84860 at 0.2159 s does not cover more than it and starts no fast retransmit; the timer expires at 1.2074 s, and again at 3.2074 s, because the relay removes the copy of the 42nd that the first timeout sends; the third duplicate below the recover of the timeouts comes at 3.2090 s, and the ACK of the last byte at 3.2273 s. The test passes. A second real loss in the window of a fast retransmit of `TcpWestwood` now waits for the timer, because it has no partial ACK of NewReno.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (Tahoe)
    participant B as host B
    Note over A,B: three segments of one window are lost
    B->>A: 3 duplicate ACKs
    Note over A: fast retransmit 1, recover = highest octet sent, go-back with cwnd = 1
    A->>B: segments of the go-back, some of them B already has
    B->>A: duplicate ACKs of the jumped ACK
    Note over A: before: the third starts fast retransmit 2 and another go-back
    Note over A: after: the ACK does not cover more than recover, no fast retransmit
```

## Execution and evidence

- In the editor, the 39 protocol tests of RFC 5681, RFC 6582, RFC 6298 and the TCP algorithm classes and 28 module tests that use TcpTahoe or TcpWestwood pass in debug mode after the series; before it, both new tests fail as above.
- `examples/inet/tcpclientserver` `inet-tahoe` and `inet-westwood`, runs 0 to 6, before and after the series: the table of the plan. Fewer fast retransmits in most runs (run 0 of Tahoe: 163 to 5); more timeouts in Tahoe runs 3 and 6 and Westwood run 5, which have high loss rates.
- The fingerprints and the statistical tests that move, with their reasons, are in the message of the commit.

## Coverage limits

- The timeout path of Tahoe has no test of its own.
