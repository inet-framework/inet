# The delayed ACK of a receiver that reads explicitly: tests for "tcp: fix: a receiver that reads explicitly delays its ACKs too"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the first change of F9 (gate A of F9), subject "tcp: fix: a receiver that reads explicitly delays its ACKs too". The fault is BD-91 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc5681DelayedAckExplicitRead.test](rfc/Rfc5681DelayedAckExplicitRead.test), program `Rfc5681DelayedAckExplicitRead`

## Protocol requirement and current gap

RFC 5681 section 4.2: "The delayed ACK algorithm specified in [RFC1122] SHOULD be used by a TCP receiver", and "an ACK SHOULD be generated for at least every second full-sized segment". An immediate ACK is asked for out-of-order data and for a segment that fills all or part of a gap. Linux `__tcp_ack_snd_check()` (`tcp_input.c`, Linux v7.0.14) sends an ACK at once for more than one full frame, in the quickack mode, and for data in its out-of-order queue; the data that the application did not read is no reason.

With SACK, `TcpConnection::processSegment1stThru8th()` set `snd_sack` and `ack_now` when RCV.NXT moved and `receiveQueue->getQueueLength() != 0`. The queue also counts in-order data that the application did not read: with `autoRead = false`, or before the application accepts the connection. So each segment got an ACK at once, and lost the two NOP options before its timestamp option.

## Code correction and protocol result

The branch asks `TcpReceiveQueue::hasOutOfOrderData()`, data behind a hole, as `TcpConnection::hasSacksToSend()` does since BD-53. The check for a segment that fills all or part of a gap stands before it, does not depend on the queue, and stays. There is no parameter.

## Test scenarios and assertions

Host A sends 20000 bytes at 0.2 s over a link with a round trip of 20 ms and no loss (mss 1000, no timestamps); the application of host B reads explicitly, 50 ms after each arrival, with the delayed ACK on. The first read is pending when the data arrive and takes the first segment; the second segment and the later ones stay in the receive queue.

The ordered steps: the SYN of host A (captures the sequence number); the second ACK of data of host B, which must acknowledge the third and the fourth segment (the assertion of the fault); the ACK of the last byte.

- Before the commit: the test fails, "assertion failed for step 1": the second ACK acknowledges the third segment alone.
- After the commit: the test passes; the second ACK leaves at 0.21042928 s, at the arrival of the fourth segment.
- A probe with the same scenario and timestamps (20000 bytes in 21 segments): host B sent 20 ACKs with `autoRead = false` and 11 with `autoRead = true` before the commit.
- The tests `Rfc9293SwsOverridePeerData`, `Rfc9293SwsOverrideWindowUpdate` and `TcpSwsOverrideAfterRtoRfcLower` have a receiver that reads nothing, and relied on its immediate ACK to make the small window known. They set `delayedAcksEnabled = false` for it now. Their subject is the sender, and their verdicts stay.

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc5681DelayedAckExplicitRead", mode = "debug")` runs the same).

## Coverage limits

- Data that arrives before the application accepts the connection takes the same branch and has no test of its own; `examples/inet/tcpapp` shows it.
- The condition of Linux that an ACK at once needs a window that advances (`__tcp_select_window()`) is not part of this change.
