# Step (2) of RFC 6675 at SND.UNA: tests for "tcp: fix: step (2) of RFC 6675 tests IsLost(HighACK + 1) at SND.UNA"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/pending/baseline-catch-up-defect-repairs.md), change R21, commit C26, subject "tcp: fix: step (2) of RFC 6675 tests IsLost(HighACK + 1) at SND.UNA". The fault is BD-9 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6675RecoveryStepTwoAtSndUna.test](rfc/Rfc6675RecoveryStepTwoAtSndUna.test), program `Rfc6675RecoveryStepTwoAtSndUna` (the default loss detection, RACK)

## Protocol requirement and current gap

RFC 6675 section 5, step (2), for a duplicate ACK when the TCP is not in loss recovery: "If DupAcks < DupThresh but IsLost (HighACK + 1) returns true -- indicating at least three segments have arrived above the current cumulative acknowledgment point, which is taken to indicate loss -- go to step (4)." Section 2 defines HighACK as the highest byte that is cumulatively acknowledged, so HighACK + 1 is SND.UNA. Step (4) starts the loss recovery and retransmits the first segment; step (3), the Limited Transmit, sends previously unsent data and starts nothing.

`Rfc6675Recovery::receivedDuplicateAck()` called `isLost(snd_una + 1)`. `isLost()` has two modes:

- DupThresh: it counts the discontiguous SACK blocks and the SACKed bytes above the byte. The segment at SND.UNA is never SACKed, so the count above SND.UNA and the count above SND.UNA + 1 are the same, whatever the segment length. The call with SND.UNA + 1 was right in this mode by accident.
- RACK (the default, RFC 8985): it returns the lost mark of the segment that holds the byte. A segment of 2 bytes or more holds SND.UNA and SND.UNA + 1, so the answer is the same. A segment of 1 byte at SND.UNA does not: SND.UNA + 1 is in the next segment, and the answer is the mark of that segment.

The entry BD-9 said that the results are the same. That holds for DupThresh only. A Telnet keystroke is a segment of 1 byte, so a keystroke at SND.UNA is the case.

## Code correction and protocol result

`isLost(state->snd_una)` in step (2), with a comment that cites RFC 6675 section 5 step (2). No other call changes: `setPipe()` and `nextSeg()` ask about the first byte of a segment already. When the segment at SND.UNA is marked lost and the next segment is SACKed (not marked), the sender now enters the recovery at the duplicate ACK: step (4) retransmits the segment at SND.UNA before the sender sends any new data. Before, step (3) sent the held new data first, the recovery started one event later from the reordering timer, and a later SACK, for the new data, made RACK presume the retransmission lost, so the segment at SND.UNA left a second time.

## Test scenarios and assertions

Host A (Nagle on, mss 1000, no timestamps) writes 1 byte at 0.2 s, 1000 bytes at 0.216 s and 500 bytes at 0.218 s over a link with a round trip of 40 ms. The relay removes the segment of 1 byte once. The first full-sized segment leaves at once. Nagle's algorithm holds the 500 bytes, because data is not acknowledged. Host B gets the full-sized segment out of order and sends at once a duplicate ACK with a SACK block for it (at 0.25618304 s). At that ACK RACK marks the segment of 1 byte lost: host A sent it 16 ms before the SACKed segment, which is more than the reordering window. DupThresh is not reached (one duplicate ACK), so step (2) decides.

The ordered steps: the SYN of host A (captures the sequence number); the first duplicate ACK arrives at host A; the first segment with data that host A sends after it must be the retransmission of the segment of 1 byte (assertion `tcp.sequenceNo == {isn} + 1`); the ACK of all 1501 bytes arrives.

Result before the commit (debug build of the head; log `runs/r21/protocol-before/`): the test fails at 0.25618304 s: the first segment with data after the duplicate ACK has the sequence number of the new data (isn + 1 + 1001), not isn + 1. Host A sends the held bytes by the Limited Transmit, retransmits the byte after that, and retransmits it a second time at 0.29628608 s. After the commit the test passes (`runs/r21/protocol-after/`): host A retransmits the byte at 0.25618304 s, once, and sends the held bytes at 0.29620608 s, when the recovery has ended.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK)
    participant R as relay
    participant B as host B
    A->>R: 1 byte (SND.UNA)
    Note over R: removes it
    A->>B: full-sized segment (SACKed at B)
    Note over A: Nagle holds 500 bytes
    B->>A: duplicate ACK, SACK block of the full-sized segment
    Note over A: RACK marks the segment at SND.UNA lost
    Note over A: before: IsLost(SND.UNA + 1) is false, the Limited Transmit sends the 500 bytes first
    Note over A: after: IsLost(SND.UNA) is true, step (4) retransmits the byte first
    A->>B: the byte of SND.UNA
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6675RecoveryStepTwoAtSndUna", mode = "debug")` runs the same).
- `examples/inet/shutdownrestart` `TCP` run 0 showed the fault before change R18 (`dfc4f042f4`) gave each client its own random stream: at 6.094179 s a keystroke of 1 byte at SND.UNA 596906 of `cli[0]` (conn-9), a tail loss probe of 5 bytes, one SACK block; the RACK mark of the keystroke was true, and the answer of `isLost(snd_una + 1)` false. The current run 0 draws other values and no longer reaches the case.

## Coverage limits

- The test covers the default loss detection, RACK. The DupThresh mode needs no test of its own: its answer is the same for both calls, as above.
- The test does not check the second retransmission, which a segment at SND.UNA together with SACKed bytes can still cause (BD-63 of the defect list, repaired later).
