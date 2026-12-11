# The ACK of a FIN that went alone ends a SACK recovery: a test for "tcp: fix: the ACK of a lone FIN ends a SACK recovery without a failed assertion"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R22, commit C25, subject "tcp: fix: the ACK of a lone FIN ends a SACK recovery without a failed assertion". The fault is BD-62 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6675FinAckedInRecovery.test](rfc/Rfc6675FinAckedInRecovery.test), program `rfc6675_fin_acked_in_recovery`

## Protocol requirement and current gap

RFC 6675 section 5, step (A): "An incoming cumulative ACK for a sequence number greater than RecoveryPoint signals the end of loss recovery, and the loss recovery phase MUST be terminated. Any information contained in the scoreboard for sequence numbers greater than the new value of HighACK SHOULD NOT be cleared when leaving the loss recovery phase." The step ends the recovery. It does not remove data from the retransmission queue: the processing of the cumulative ACK does that for every ACK, in the recovery or not.

The model keeps the sent data in the retransmission queue `TcpSackRexmitQueue`. A FIN that rides on the last data segment (`sendSegment()`) is in the queue. A FIN that goes alone (`sendFin()`, when the application closes and no data waits) is not in the queue. `processAckInEstabEtc()` discards the acknowledged data up to `snd_una - 1` when the ACK covers the FIN, and then it calls the algorithm. `Rfc6675Recovery::stepA()` then discarded the queue a second time, up to `snd_una`. When the ACK that ends the recovery also acknowledges a FIN that went alone, `snd_una` is one past the end of the queue, and the debug assertion `seqLE(begin, seqNum) && seqLE(seqNum, end)` of `TcpSackRexmitQueue::discardUpTo()` fails: a debug run stops. A release build has no assertion, and the queue gets a start after its end on a connection that sends no more data. In each other case the second discard does nothing, because the first one already moved the start of the queue to `snd_una`.

The discard is older than the change R20 that found it: it came with the class of RFC 6675 (`459afcae0a`, 2023). A test of R20 reached the case, and the same scenario stops on the source of master of 2026-11-30, in 12 of 24 variants: those in which the FIN goes alone while data is in flight and the recovery is still open when the cumulative ACK of the data and the FIN arrives.

## Code correction and protocol result

`stepA()` no longer discards the retransmission queue; a comment says why. The discard of `processAckInEstabEtc()` stays the one place that removes acknowledged data. Nothing else changes: in each run that did not stop, the deleted call did nothing, except that it removed the octet of a FIN that rode on a data segment from the queue. That octet now stays in the queue of the closed connection, as it already stays when no recovery is open at the ACK of the FIN. The event logs of four scenarios with such a FIN are the same with and without the change.

## Test scenarios and assertions

- **Rfc6675FinAckedInRecovery** (`TcpNewReno`, SACK on, the default loss detection of RACK). Two hosts with a relay on the link. Host A sends four segments, its whole initial window, and closes the connection at once (`tClose = -1s`), so the FIN goes alone behind the data. The MSS of both hosts is 1000 bytes (`mss = 1000`), so a segment carries 988 bytes with the timestamps, and for such an SMSS the default initial window (`initialWindow = "rfc3390"`) is four segments, 3952 bytes, the bound of RFC 5681 section 3.1 for an SMSS of at most 1095 bytes. The relay removes the first data segment once. The three segments behind it make host B repeat its ACK with SACK blocks; host A finds the loss, enters the SACK recovery and sends the first segment again. The ACK of that segment covers the data and the FIN, and it ends the recovery. The test follows the FIN alone, the repair and the ACK of the FIN, and at the end it asserts that host A has the ACK of its FIN and no data in flight. Before the commit a debug run stops with the assertion at the ACK of the FIN, and the line of the verdict does not appear; after it, the test passes.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK)
    participant B as host B
    A-xB: segment 1, removed by the relay
    A->>B: segments 2, 3 and 4
    A->>B: the FIN, alone (not in the retransmission queue)
    B->>A: duplicate ACKs with SACK blocks
    Note over A: RACK finds the loss, the SACK recovery starts
    A->>B: segment 1 again
    B->>A: the ACK of the data and the FIN, past the recovery point
    Note over A: before: stepA() discards up to snd_una, one past the end of the queue: the assertion fails
    Note over A: after: the recovery ends, the queue is empty
```

## Execution and evidence

- In the editor, after a debug build: `run_protocol_tests!(project; file = "Rfc6675FinAckedInRecovery", mode = "debug")`. Before the commit the run stops with the assertion of `TcpSackRexmitQueue::discardUpTo()`; after it, the test passes.
- The analysis that found the cause ran on the source of master of 2026-11-30, in a debug build: the 24 variants of the scenario all pass with the change (12 stopped before), and 15 variants with the FIN on the last data segment pass before and after. Of the TCP protocol tests, all but the one expected failure `Rfc9293ChecksumDefault.test` pass; of the 378 TCP module tests, the ten that print an extra `Network hash` line on that machine fail before and after the change.
- The image of the CI measures the stored fingerprints and the statistical tests with the change; the message of the commit says what moves.

## Coverage limits

- The test needs a debug build: a release build has no assertion, and the test then passes before the commit too.
- The test covers a FIN that goes alone. A FIN on the last data segment is covered by the existing tests of the SACK recovery that close the connection.
- The asymmetry itself stays: a FIN that goes alone is not in the retransmission queue, and the paths that send it again (`retransmitOneSegment()`, the tail loss probe, `retransmitData()`) handle it apart.
