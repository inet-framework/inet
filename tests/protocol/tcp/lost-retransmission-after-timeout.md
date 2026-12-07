# A lost retransmission in the recovery of a timeout: tests for "tcp: fix: in the recovery of a timeout, a segment marked lost again goes first, and with RACK it starts a fast recovery"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the sixth change of F8 after the set of six (the second gate A of F8), subject "tcp: fix: in the recovery of a timeout, a segment marked lost again goes first, and with RACK it starts a fast recovery". The fault is BD-84 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc6675LostRetransmissionAfterTimeout.test](rfc/Rfc6675LostRetransmissionAfterTimeout.test), program `Rfc6675LostRetransmissionAfterTimeout`

## Protocol requirement and current gap

RFC 6675 section 5.1: "If an RTO occurs during loss recovery as specified in this document, RecoveryPoint MUST be set to HighData ... In addition, a new recovery phase (as described in Section 5) MUST NOT be initiated until HighACK is greater than or equal to the new value of RecoveryPoint", and "a TCP sender SHOULD use this SACK information when determining what data should be sent in each segment following an RTO ... A relatively straightforward approach to 'filling in' the sequence space reported as missing should be a reasonable approach." RFC 8985 section 9.2: "the algorithm [RFC6675] MUST NOT be used with RACK-TLP". RFC 5681 section 4.3 takes "the loss of a retransmission" as a second indication of congestion ("cwnd (and ssthresh) MUST be lowered twice"), and RFC 8985 section 9.3 asks for an additional congestion response to a lost retransmission. Linux (Linux v7.0.14, `tcp_input.c`) sends in its state Loss the segments marked lost from the head of the queue (`tcp_process_loss()`: `REXMIT_LOST`, `tcp_xmit_retransmit_queue()`), and leaves Loss for Recovery with a new reduction when RACK finds a lost retransmission (`tcp_identify_packet_loss()`: `FLAG_LOST_RETRANS`, then `tcp_enter_recovery()`) or when the reordering timer marks a loss (`tcp_rack_reo_timeout()`).

INET kept the block of section 5.1 with RACK too, and the go-back after a timeout sent from snd_nxt. A retransmission of the go-back that RACK marked lost (RACK clears its mark of retransmission) waited below snd_nxt for the next timeout.

## Code correction and protocol result

- `Rfc6675Recovery::rackDetectAndMarkLost()`: with RACK, a lost retransmission or a mark of the reordering timer ends the block of a new recovery after a timeout (`recoveryAfterRtoBlocked`); the ACK or the timer then starts a fast recovery as for any other loss that RACK marks (`startRecoveryOnLoss()`, `receivedDuplicateAck()`, `reoTimeout()`): step (4) with the threshold of the flavour and a new PRR episode. With DupThresh the block stays.
- `TcpConnection::retransmitLostInRtoRecovery()` (new), which `sendData()` calls in the recovery of a timeout outside a fast recovery: the segments below snd_nxt that are marked lost and not sent again since the mark (lost, not retransmitted, not SACKed) go first, from the lowest, within the room of the window; the go-back then goes on from snd_nxt with the rest of the room.

There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK and PRR, the defaults; mss 1000, no timestamps, an initial window of ten segments) sends 40000 bytes at 0.2 s over a link with a round trip of 20 ms; host B acknowledges each segment at once. The relay removes the second segment once; from the retransmission that starts the fast recovery (0.220528 s) it removes each data segment of host A for 0.5 s, so the timeout comes at 1.22018208 s, during the fast recovery (ssthresh 7500). The go-back sends the segment at 10000 again at 1.24036416 s, and the relay removes it; the reordering timer of RACK marks that retransmission lost at 1.26567896 s.

The ordered steps: the SYN of host A (captures the sequence number); the retransmission of the second segment; from there a rule removes the data segments for 0.5 s; the timeout; the retransmission of the segment at 10000 in the go-back; from there a guard forbids a second timeout for 0.5 s; the segment at 10000 again within 50 ms (the assertion of the fault); the ACK of the last byte.

- Before the commit (debug build of the commit before, "tcp: fix: the ACK that ends a loss recovery starts a new one for a loss of the next window"): the test fails, "deadline missed for step 6": the log shows `RACK: retransmission of [35000, 36000) presumed lost, will re-send` at 1.26567896 s, and nothing leaves.
- After the commit: the test passes; the log shows `RACK: a loss in the recovery of the timeout ends the block of a new recovery` and `PRR fast recovery: entering, priorCwnd=2000 ssthresh=3000`, and the segment at 10000 leaves again at 1.26567896 s.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK)
    participant B as host B
    Note over A: 0.2205 s: fast recovery; the relay removes all data for 0.5 s
    Note over A: 1.2202 s: timeout during the fast recovery, go-back
    A-xB: segment at 10000 again (1.2404 s), removed
    A->>B: the next segments of the go-back
    B->>A: SACKs of the segments after 10000
    Note over A: 1.2657 s: the reordering timer marks the retransmission lost
    Note over A: before: blocked, it waits for the next timeout
    A->>B: after: a fast recovery, segment at 10000 again (1.2657 s)
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc6675LostRetransmissionAfterTimeout", mode = "debug")` runs the same).

## Coverage limits

- The test covers a mark of the reordering timer with RACK. A lost retransmission that an ACK shows takes the same path; it has no test of its own.
- `retransmitLostInRtoRecovery()` acts only when a segment below snd_nxt is marked lost again and no fast recovery starts: with RACK the mark starts a fast recovery at the same ACK or timer, and DupThresh does not detect a lost retransmission (RFC 8985 section 9.2). It has no test of its own.
- The threshold of the new fast recovery is the one of the flavour, max(FlightSize / 2, 2*SMSS) for TcpNewReno, by the FlightSize at the mark; Linux takes it from cwnd (`tcp_init_cwnd_reduction()`).
