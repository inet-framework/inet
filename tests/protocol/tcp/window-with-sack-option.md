# The window and the SACK option of the sender: tests for "tcp: fix: the sender compares its window with a segment that has its SACK option"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the third change of F9 (gate A of F9), subject "tcp: fix: the sender compares its window with a segment that has its SACK option". The fault is BD-90 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc9937PrrBudgetWithSackOption.test](rfc/Rfc9937PrrBudgetWithSackOption.test), program `Rfc9937PrrBudgetWithSackOption`
- [Rfc9293SwsWithSackOption.test](rfc/Rfc9293SwsWithSackOption.test), program `Rfc9293SwsWithSackOption`

## Protocol requirement and current gap

RFC 9293 section 3.7.1 (and RFC 1122 section 4.2.2.6) computes the effective send MSS with the size of the TCP header and its options. Step (C) of RFC 6675 section 5 sends when cwnd - pipe is at least one SMSS, RFC 9937 section 6.2 gives each ACK of a recovery a budget in bytes (in the bound part at least the data that the ACK delivered), and rule (1) of RFC 9293 section 3.8.6.2.1 sends a segment when the usable window has room for a maximum-sized one. Linux `tcp_current_mss()` (`tcp_output.c`, Linux v7.0.14) takes the length of all options of now off, "because we have SACK blocks etc".

Since BD-53 each data segment carries the SACK blocks while the host holds out-of-order data, so with the timestamp option it has 8 to 24 bytes less data than `snd_effmss`. Two places compared with `snd_effmss`:

- `Rfc6675Recovery::stepC()`: the delivery of one segment gave a budget of its size, 8 to 24 bytes too small, and the ACK sent nothing. The budget was lost when PRR took the delivered data of the ACK.
- The sender SWS avoidance in `TcpConnection::sendData()`: with a usable window between the real size and `snd_effmss`, a full-sized segment was held until the override timeout.

On master `a60e52cfd3` the budget is a part of a segment at 223 of the 2180 ACKs of a recovery in `examples/inet/bulktransfer` `inet__inet`. Counted in packets, as Linux counts, 211 of them send nothing either: ssthresh - inflight is below one packet, or the quota of the proportional part is used up. At the 12 others the delivered segments were shorter by their SACK option.

## Code correction and protocol result

`TcpConnection::calculateCurrentMss()` (new) gives the data of a full-sized segment that leaves now: `snd_effmss`, less the SACK option while the receive queue has a hole. It counts the blocks of `sacks_array` above RCV.NXT, at most as many as `addSacks()` writes. Both places compare with it, and so does the rest of the window after `retransmitLostInRtoRecovery()`. The congestion control, the initial window and the quota of PRR still count in `snd_effmss`. There is no parameter.

## Test scenarios and assertions

In both tests host B sends 3000 bytes at 0.15 s, and the relay removes their first segment until 1 s, so host A holds out-of-order data, and its data segments have 988 bytes of data (mss 1000, no timestamps, a SACK option of one block with its padding).

`Rfc9937PrrBudgetWithSackOption`: host A (the defaults, an initial window of ten segments) sends 30000 bytes at 0.2 s over a link with a round trip of 20 ms, and the relay removes its second to eighth segment once. The ordered steps: the two SYN segments (capture the sequence numbers); the retransmission of the second segment, the start of the recovery; the next ACK, which delivers one segment; within 10 us the retransmission of the third segment (the assertion of the fault); the ACK of the last byte.

- Before the commit: the test fails, "deadline missed for step 6": the ACK at 0.24036512 s has a budget of 988 bytes and sends nothing.
- After the commit: the test passes; the third segment leaves at that ACK.

`Rfc9293SwsWithSackOption`: host B offers a window of 2966 bytes and reads nothing; host A sends 1976 bytes at 0.2 s and 3000 bytes at 0.5 s. The ordered steps: the two SYN segments; the ACK of the first two segments with a window of 990 bytes; within 0.4 s the third segment (the assertion of the fault).

- Before the commit: the test fails, "deadline missed for step 5": the segment waits for the override timeout.
- After the commit: the test passes; the third segment leaves at 0.5 s.

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc9937PrrBudgetWithSackOption|Rfc9293SwsWithSackOption", mode = "debug")` runs the same).

## Coverage limits

- More than one SACK block, and the timestamp option together with the SACK option, have no test of their own; `examples/inet/bulktransfer` has both.
- The length of an AccECN option is not counted, as in `snd_effmss`.
- The retransmission of a segment that was sent without the SACK option leaves a rest of 8 to 24 bytes, which goes as a segment of its own, as in Linux (`tcp_fragment()`).
