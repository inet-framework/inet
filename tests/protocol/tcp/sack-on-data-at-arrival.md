# SACK blocks on new data at an out-of-order arrival: tests for "tcp: fix: new data at the arrival of an out-of-order segment reports it by SACK"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the fourth change of F9 (gate A of F9), subject "tcp: fix: new data at the arrival of an out-of-order segment reports it by SACK". The fault is BD-93, a gap of the repair of BD-53 ([sack-on-data-segments.md](sack-on-data-segments.md)), of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc2018SackOnDataAtArrival.test](rfc/Rfc2018SackOnDataAtArrival.test), program `Rfc2018SackOnDataAtArrival`

## Protocol requirement and current gap

RFC 2018 section 4: "If sent at all, SACK options SHOULD be included in all ACKs which do not ACK the highest sequence number in the data receiver's queue." A data segment is such an ACK too. Linux (`tcp_input.c`, Linux v7.0.14) processes the ACK, puts the segment into its out-of-order queue (`tcp_data_queue_ofo()`, which updates the SACK blocks), and then sends new data (`tcp_data_snd_check()`), so each data segment has the new block.

INET inserts the segment into the receive queue, notifies the algorithm of the ACK, which sends new data, and records the SACK block (`snd_sack`, `start_seqno`, `end_seqno`) only after that. Since BD-53 `hasSacksToSend()` sees the hole, so the new data segments left without the two NOP options of the alignment, and as `sacks_array` did not have the block yet, also without a SACK option. The immediate ACK after them reported the segment; when that ACK was lost, the information came only with a later segment.

## Code correction and protocol result

`TcpConnection::processSegment1stThru8th()` records the block of an out-of-order arrival that adds data before it notifies the algorithm. The first data segment writes the block and puts it into `sacks_array`, and the others repeat it. The code after the notification records the block again for the immediate ACK, as before; a duplicate (D-SACK) is still reported by the immediate ACK alone. There is no parameter.

## Test scenarios and assertions

Host A sends 30000 bytes at 0.2 s, and host B sends each byte back at once, over a link with a round trip of 20 ms (mss 1000, no timestamps, an initial window of ten segments). The relay removes the third data segment of host B once. The next segment of host B is out of order at host A, and it acknowledges data, so host A sends new data at once.

The ordered steps: the SYN-ACK of host B (captures the sequence number); the first out-of-order segment at host A; for 5 ms no segment of host A without a SACK option (the assertion of the fault); the ACK of the last byte of host B.

- Before the commit: the test fails, "forbidden event occurred at t=0.22059984": a data segment of host A has no SACK option.
- After the commit: the test passes; the two data segments at 0.22059984 s have the SACK option.

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc2018SackOnDataAtArrival", mode = "debug")` runs the same).

## Coverage limits

- The loss of the immediate ACK, where the block on the data segments is the only report, has no test.
