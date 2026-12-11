# The SACK option in CLOSE_WAIT, CLOSING and LAST_ACK: tests for "tcp: fix: the SACK option is processed in CLOSE_WAIT, CLOSING and LAST_ACK"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), change F5, subject "tcp: fix: the SACK option is processed in CLOSE_WAIT, CLOSING and LAST_ACK". The fault is BD-72 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc9293SackInCloseWait.test](rfc/Rfc9293SackInCloseWait.test), program `Rfc9293SackInCloseWait`
- [Rfc9293SackInLastAck.test](rfc/Rfc9293SackInLastAck.test), program `Rfc9293SackInLastAck`
- [Rfc9293SackInClosing.test](rfc/Rfc9293SackInClosing.test), program `Rfc9293SackInClosing`

## Protocol requirement and current gap

RFC 9293 section 3.10.7.4, fifth step (check the ACK field), gives the processing of an ACK by state. ESTABLISHED, FIN-WAIT-1 and FIN-WAIT-2 have it in full, and the later states take it from them: "CLOSE-WAIT STATE: Do the same processing as for the ESTABLISHED state." "CLOSING STATE: In addition to the processing for the ESTABLISHED state, if the ACK acknowledges our FIN, then enter the TIME-WAIT state; otherwise, ignore the segment." LAST-ACK: "The only thing that can arrive in this state is an acknowledgment of our FIN"; the model processes each acceptable ACK there, because the data before the FIN can still be unacknowledged (the comment of `processSegment1stThru8th()` says so). A connection in these three states has the FIN of its peer, but it can still send data (CLOSE_WAIT), or it has sent its own FIN behind data that is not yet acknowledged (CLOSING, LAST_ACK), so segments can be in flight and be lost. The SACK option of RFC 2018 and the recovery of RFC 6675 are part of the processing of the ACK. Linux tags the SACK blocks in every synchronized state (`tcp_rcv_state_process()` calls `tcp_ack()` in each of them).

`Rfc6675Recovery::processSACKOption()` processed the option only in SYN_RCVD, ESTABLISHED, FIN_WAIT_1 and FIN_WAIT_2. In each other state it logged "ERROR: Tcp Header Option SACK received, but in unexpected state" and returned. The check is older than the recovery class: INET 4.5 had it already (`TcpConnectionSackUtil.cc` at v4.5.0). The cumulative ACK is processed in all seven synchronized states (`processAckInEstabEtc()`), so the sender in CLOSE_WAIT, CLOSING or LAST_ACK got the cumulative ACK of each duplicate ACK and none of its SACK blocks. The default loss detection, RACK, marks a loss from SACK information only, so RACK marked nothing, `isLost(snd_una)` stayed false, the recovery never started, and the segment waited for the retransmission timeout of 1 s. The tail loss probe did not help: it sends new data or the last segment, and the lost segment was not the last. `examples/ethernet/arptest2` has the fault in its stored baseline: its server enters CLOSE_WAIT with echo data still queued and has 5 timeouts while it drains the data.

## Code correction and protocol result

`processSACKOption()` processes the option in the seven states in which `processAckInEstabEtc()` processes the ACK: SYN_RCVD, ESTABLISHED, FIN_WAIT_1, FIN_WAIT_2, CLOSE_WAIT, CLOSING and LAST_ACK. A comment cites RFC 9293 section 3.10.7.4. The states that stay refused are those in which no data of this side can be in flight: LISTEN, SYN_SENT, CLOSED and TIME_WAIT (the ACK of the FIN has arrived there). No other place of the TCP code refuses the SACK option, the scoreboard or RACK by state: the check of the state before the processing of the segment text (`processSegment1stThru8th()`: SYN_RCVD, ESTABLISHED, FIN_WAIT_1 and FIN_WAIT_2 only) is the receive side, where RFC 9293 ignores the text of a segment after the FIN of the peer, and the other checks of the state concern the FSM, the ICMP errors that go to the application, the keepalive, the cork and the timestamp option. The generation of SACK blocks is the receive side too, so it is right as it is.

Nothing else changes. A connection that gets no SACK block in these three states behaves as before. One that gets SACK blocks there, from a loss or from reordering, now keeps a scoreboard, so its RACK marks, its recovery and its signals `sackedBytes`, `rcvSacks` and `delivered` change.

## Test scenarios and assertions

All three tests use two hosts with a tap between them (a round trip of 40 ms) and `TcpTestApp` on both, so that the program decides the instant of each socket call, and host B, the sender under test, sends 30000 bytes with the defaults of `Tcp` (SACK, timestamps, RACK and the tail loss probe on, a segment of 1448 bytes). The tap removes one data segment of host B once. Each test requires that host B sends the lost segment again within 0.5 s of its first transmission (a retransmission by the timer comes after 1 s), in a SACK recovery (`state.lossRecovery`), while its connection is in the state under test (a predicate on the state of the connection that reads `getFsmState()`), that host B has no retransmission timeout (`numRtos`), and that host A acknowledges all data.

- **Rfc9293SackInCloseWait.** Host A connects at 0.1 s and closes at 0.2 s, so host B enters CLOSE_WAIT at 0.22 s. Host B sends the 30000 bytes at 0.3 s and its application never closes. The tap removes the 20th segment (sent at 0.4215 s), the one before the last, so fewer than three duplicate ACKs follow it, too few for a fast retransmit without SACK (RFC 5681 section 3.2); only the SACK block can show the loss before the timer. The last segment of 1040 bytes waits for the acknowledgment of the data before it (the Nagle algorithm) and leaves with the tail loss probe; the test observes its duplicate ACK with the SACK block at host B in CLOSE_WAIT (0.5884 s). RACK marks the 20th segment lost, the recovery starts, and host B sends it again at 0.5884 s, still in CLOSE_WAIT. The commit was checked with an earlier scenario, which removed the third segment: before the commit the three segments behind it and a later one made four duplicate ACKs with SACK blocks, which host B refused, and the test failed at 0.8 s; after it host B sent the segment again at 0.381 s. That scenario could not tell such a sender from one that ignores the SACK blocks but repairs at the third duplicate ACK (a finding of the black-box review of the TCP tests), so step S5 of the TCP test repairs moved the loss to the 20th segment.
- **Rfc9293SackInLastAck.** The same, but the application of host B closes right after its send, so that the FIN waits behind the data and goes on the last segment (20 full segments, then 1040 bytes and the FIN, sent at 0.4215 s; host B enters LAST_ACK then). The tap removes the 20th segment, the one before the last. The only SACK block, which covers the last segment, reaches host B in LAST_ACK. Before the commit host B refuses it and the test fails at 0.92 s; after it the 20th segment is sent again at 0.4675 s, in LAST_ACK, and the ACK of all data and the FIN arrives at 0.5077 s.
- **Rfc9293SackInClosing.** Host A does not close first. The application of host B sends and closes as in the previous test, so that its FIN goes on the last segment (0.4215 s). RFC 9293 puts host B into FIN_WAIT_1 at its CLOSE (rfc9293.txt:3149-3153); the model enters it only when it sends that segment, so the test waits for that segment and not for the state. 5 ms after the segment with the FIN, host A closes. The FIN of host A reaches host B at 0.4465 s, before the acknowledgment of the FIN of host B, which host A cannot give behind the lost segment, so host B enters CLOSING. The SACK block of the last segment reaches host B there. Before the commit host B refuses it; after it the 20th segment is sent again at 0.4675 s, in CLOSING.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A
    participant B as host B (sender, TcpNewReno, SACK, RACK)
    Note over B: CLOSE_WAIT, CLOSING or LAST_ACK, with data in flight
    B-xA: segment n, removed by the tap
    B->>A: segments n+1 and later
    A->>B: duplicate ACKs with SACK blocks
    Note over B: before: "SACK received, but in unexpected state", RACK marks nothing, no recovery
    Note over B: after: RACK marks segment n lost, the SACK recovery starts
    B->>A: segment n again, at about one round trip
    Note over B: before: the retransmission timer sends it after 1 s
```

## Execution and evidence

- After a debug build: the runner of each test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc9293SackInCloseWait", mode = "debug")` runs the same, with the name of each test).
- In a debug build of the commit before and after (`runs/f5-f7/` of the evidence folder of the follow-up): the three tests fail before the commit, each at its retransmission step (the logs show "SACK received, but in unexpected state" 4 times in CLOSE_WAIT, once in LAST_ACK and once in CLOSING), and pass after it. Of the 419 TCP protocol tests of the folders `app`, `parameter` and `rfc`, 418 pass before and after the commit, with the one expected failure `Rfc9293ChecksumDefault.test`; of the 385 TCP module tests, 375 pass before and after, and the same ten fail (the tests that print an extra `Network hash` line on that machine). The wrappers of `linux/` and `packetdrill/` need inet-gpl and were not run.
- The image of the CI measures the stored fingerprints and the statistical tests with the commit; the message of the commit says what moves.

## Coverage limits

- The tests need no debug build to fail: the fault shows in a release build too.
- The test of CLOSING depends on the timing of two closes: host A closes 5 ms after host B sends its FIN, so that the FIN of host A arrives within the 40 ms before the acknowledgment of the FIN of host B. A change of the link delay or of the instant of the close changes the state that the SACK block meets, and the step "host B enters CLOSING" fails first.
- The tests cover the default loss detection, RACK. The loss detection of DupThresh reads the SACK blocks too (`isLost()` counts SACKed bytes), so the fault is the same there; it needs no test of its own.
- The tests lose one segment in each state. A loss of the last segment, which carries the FIN, is the fault BD-73, repaired by the next change (F7).
