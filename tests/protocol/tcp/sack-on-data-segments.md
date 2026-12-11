# SACK blocks on data segments, and their duplicate ACKs: tests for "tcp: fix: SACK blocks go on each segment while out-of-order data stays, and a data segment with new SACK information is a duplicate ACK"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), the third change of F8 after the set of six (the second gate A of F8), subject "tcp: fix: SACK blocks go on each segment while out-of-order data stays, and a data segment with new SACK information is a duplicate ACK". The faults are BD-53 and BD-54, with its part N3, of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc6675DuplicateAckWithData.test](rfc/Rfc6675DuplicateAckWithData.test), program `Rfc6675DuplicateAckWithData`
- [Rfc2018NoSackWithoutHole.test](rfc/Rfc2018NoSackWithoutHole.test), program `Rfc2018NoSackWithoutHole`

## Protocol requirement and current gap

RFC 2018 section 4: "If sent at all, SACK options SHOULD be included in all ACKs which do not ACK the highest sequence number in the data receiver's queue", and the option is filled "by repeating the most recently reported SACK blocks", so that each block is "reported in at least three successive SACK options". RFC 6675 section 2 counts an ACK that carries new SACK information as a duplicate acknowledgment "even if it carries new data, changes the advertised window, or moves the cumulative acknowledgment point", and DupAcks counts them "since the last cumulative acknowledgment"; section 5 resets DupAcks only at a cumulative ACK. RFC 9937 runs PRR "On every ACK starting or during fast recovery". Linux writes `rx_opt.num_sacks` blocks on each segment until its out-of-order queue is empty (`tcp_established_options()`, `tcp_sack_remove()`), runs `tcp_fastretrans_alert()` for each ACK with newly SACKed data (`tcp_ack_is_dubious()`, `FLAG_DATA_SACKED`), and resets its duplicate ACK count only when SND.UNA advances (`tcp_reset_reno_sack()`) (Linux v7.0.14).

- BD-53: an INET receiver set `snd_sack` for the ACK that an out-of-order segment triggered, and `addSacks()` cleared it after that segment. Its later segments, its data segments among them, carried no SACK blocks while the hole stayed. With data in both directions the SACK information of a lost ACK never came again, and a recovery could not see a lost retransmission. The analysis of F8 traced the timeouts of `examples/inet/bulktransfer` at 35.27 s (`inet_inet_2a`, `inet_inet_2b`) and 35.45 s (`inet__inet`) on the set of six to it.
- BD-54: `Rfc6675Recovery::isDuplicateAck()` asked for a segment without data, so a data segment with new SACK information ran neither the duplicate ACK steps nor PRR and step (C).
- N3: `TcpAlgorithmBase::countDuplicateAck()` reset DupAcks and `limitedTransmitBytes` at each ACK at SND.UNA that is no duplicate ACK, a data segment of the peer among them.

## Code correction and protocol result

- `TcpConnection::hasSacksToSend()` (new): SACK blocks go on a segment while `snd_sack` or `snd_dsack` is set, as before, or while the receive queue holds out-of-order data. `writeHeaderOptions()` asks it for the SACK option and for the padding before the timestamp. Without a new trigger, `addSacks()` repeats the blocks of `sacks_array` and drops those below RCV.NXT, as before. The question is `TcpReceiveQueue::hasOutOfOrderData()`, data behind a hole. In-order data that the application did not take yet is no reason for a SACK option, and the segment keeps its two NOP options before the timestamp option.
- `Rfc6675Recovery::isDuplicateAck()`: a segment at SND.UNA with data counts when it SACKs new data (`prrNewlyDelivered() > 0`). Outside a recovery it then runs the steps of RFC 6675 section 5 (DupThresh counting, IsLost (SND.UNA), Limited Transmit); in a recovery it runs PRR and step (C).
- `TcpAlgorithmBase::countDuplicateAck()`: an ACK that is no duplicate ACK leaves DupAcks and `limitedTransmitBytes`; the cumulative ACK resets them, as before.

There is no parameter. LegacyTcp takes the change too.

## Test scenarios and assertions

### Rfc6675DuplicateAckWithData

Host A (TcpNewReno with SACK and `lossDetectionMode = "dupthresh"`; mss 1000, no timestamps, an initial window of ten segments) sends 10000 bytes at 0.2 s over a link with a round trip of 20 ms; host B (`TcpTestApp`) acknowledges each segment at once. The relay removes the second segment once, and the pure ACKs of host B after the ACK of the first segment, so that only data segments of host B bring the hole to host A. Host B sends 3000 bytes at 0.215 s, while it holds the third to the tenth segment out of order.

The ordered steps: the SYN of host A (captures the sequence number); the first data segment of host B with the ACK of the hole, which must carry one SACK option (the assertion of BD-53); within 50 ms the retransmission of the second segment (the assertion of BD-54); the ACK of the last byte.

- Before the commit (debug build of the commit before, "tcp: fix: the reordering timer of RACK sends a loss that it marks in a recovery"): the test fails, "assertion failed for step 3": the data segment of host B at 0.215 s carries no SACK option.
- With the receiver part alone (BD-53 without BD-54 and N3): the data segment carries the SACK option, and the test fails, "deadline missed for step 4": host A does not count it as a duplicate ACK.
- After the commit: the test passes; at 0.22517056 s host A counts the data segment as a duplicate ACK, IsLost (SND.UNA) holds, and the recovery retransmits the second segment.

### Rfc2018NoSackWithoutHole

Host A sends 30000 bytes at 0.2 s, and host B sends each byte back at once, over the same link with no loss (SACK and timestamps on, the defaults; mss 1000). A data segment of host B also acknowledges data of host A, so host A sends new segments while its queue holds the data that just arrived and that its application did not take yet.

The SYN of host A and the SYN-ACK of host B must carry SACK-Permitted, so that each host may send SACK options (RFC 2018 sections 2 and 4). From the SYN-ACK on, no segment of a host can have other options than two NOP options and the timestamp option.

- Before the commit: the test passes, because it is a guard of the new question.
- With `hasSacksToSend()` on any data in the queue (`getQueueLength() > 0`) in place of data behind a hole: the test fails, "forbidden event occurred at t=0.22034112": a data segment of host A has no NOP options and no SACK option.
- After the commit: the test passes.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, DupThresh)
    participant B as host B
    A-xB: segment 2, removed
    B-xA: the pure duplicate ACKs, removed by the relay
    B->>A: data segment, ack of segment 2, SACK of segments 3 to 10
    Note over A: before: no SACK option, no duplicate ACK
    Note over A: after: a duplicate ACK, IsLost (SND.UNA), the recovery starts
    A->>B: segment 2 again
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6675DuplicateAckWithData|Rfc2018NoSackWithoutHole", mode = "debug")` runs the same).

## Coverage limits

- PRR and step (C) for a data segment with new SACK information in a recovery, and N3 alone, have no test of their own.
- A window update with new SACK information outside a recovery stays no duplicate ACK when nothing is in flight or the persist timer runs (`processWindowUpdate()`), as before.
