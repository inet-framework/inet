# The unacked signal in the SACK recovery: tests for "tcp: fix: the RFC 6675 recovery publishes unacked when it sends new data"

Plan and commit: [baseline-catch-up-defect-repairs.md](../../../plan/done/baseline-catch-up-defect-repairs.md), change R17, commit C23, subject "tcp: fix: the RFC 6675 recovery publishes unacked when it sends new data". The fault is BD-10 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc6675RecoveryUnackedFollowsSends.test](rfc/Rfc6675RecoveryUnackedFollowsSends.test), program `Rfc6675RecoveryUnackedFollowsSends` (the default loss detection, RACK; reaches step (C))
- [Rfc6675RecoveryUnackedFollowsSendsDupthresh.test](rfc/Rfc6675RecoveryUnackedFollowsSendsDupthresh.test), program `Rfc6675RecoveryUnackedFollowsSendsDupthresh` (the loss detection of DupThresh; reaches the Limited Transmit and step (C))

## Protocol requirement and current gap

The signal `unacked` of a TCP connection ([TcpConnection.ned](../../../src/inet/transportlayer/tcp/TcpConnection.ned), "Number of bytes unacknowledged", recorded as a sample-hold vector) is the number of bytes that the sender has sent and the peer has not cumulatively acknowledged, the FlightSize of RFC 5681 section 2 (rfc5681.txt:175-176), which the model keeps as snd_max - snd_una (RFC 9293 section 3.3.1 has no variable for the highest sequence number sent). No RFC says when a model publishes it; the model publishes it at each place that changes snd_max or snd_una: when an ACK advances snd_una (`processAckInEstabEtc()`), and when new data advances snd_max (`sendData()`, the window probe, the FIN, and the Limited Transmit of the algorithms without SACK, `sendOneNewSegment()`). The vector is a step function, so a missed publication shows a wrong value until the next ACK.

The recovery of RFC 6675 section 5 sends in two places of its own, which call `sendSegment()` directly:

- step (C), `Rfc6675Recovery::stepC()`: `NextSeg()` returns the next segment, a retransmission or, by rule (2), unsent data above HighData; the segment is sent while `cwnd - pipe` allows;
- step (3.3), the Limited Transmit before the recovery starts, in `Rfc6675Recovery::receivedDuplicateAck()`: up to `cwnd - pipe` of unsent data.

When these send new data, `sendSegment()` moves snd_max, but neither place published `unacked`. Before change d6da042a42 (step 12 of the catch-up) the SACK recovery of the connection did. So the vector missed the new data that the recovery sent and showed the values of the ACKs only, until the next ACK. A retransmission does not change snd_max, so the value is the same before and after it, and no place publishes at a retransmission.

## Code correction and protocol result

`Rfc6675Recovery` publishes `unacked` after each segment of new data that step (C) or the Limited Transmit sends: `snd_max - snd_una`, as `sendData()` does. A retransmission of step (C) publishes nothing. No packet takes another path, no event moves, and no state changes: only the vector `unacked` gets the values that it missed.

## Test scenarios and assertions

The two tests have one program. Host A sends 200000 bytes to host B, in segments of 1000 bytes without options, over a link with a round trip of 40 ms, and a relay removes the 30th data segment of host A once. The segments after the lost one bring duplicate ACKs with SACK blocks, and host A sends new data while the first hole is open. Three observers run beside the ordered steps and keep the end of the highest data that host A has sent, the highest cumulative ACK that it has received, and the last value of `unacked` that it has published. A guard checks each ACK when it arrives at host A, before TCP processes it: everything that host A has sent for the earlier events has left, so the last published value must be the end of the highest data minus the cumulative ACK. An old value fails the test. The guard compares only after a first published value, so a TCP that never published `unacked` would leave it silent (group weak-15 of the black-box review); the steps therefore require a published value and comparisons during the hole. The ordered steps: the SYN of host A (captures the sequence number); a value of `unacked` that host A publishes; the ACK that closes the first hole arrives, after host A has sent new data during the duplicate ACKs (the assertion makes the test reach the repaired code) and after the guard has compared a published value at no fewer than 4 duplicate ACKs; the ACK of the last byte arrives.

- **Rfc6675RecoveryUnackedFollowsSends** (the default `lossDetectionMode = "rack"`). RACK starts the recovery with its reordering timer at 0.36696883 s, before the first duplicate ACK, so the new data that leaves at the duplicate ACKs comes from step (C): 9 segments. Assertion: at least 4 new segments leave at the duplicate ACKs.
- **Rfc6675RecoveryUnackedFollowsSendsDupthresh** (`lossDetectionMode = "dupthresh"`). The first duplicate ACK does not start the recovery, so the Limited Transmit sends one segment of new data at it (74000..75000), and the recovery that starts at the next ACK sends 9 more by step (C). Assertion: at least 1 new segment leaves at the first two duplicate ACKs and at least 4 at the later ones.

Result before the commit, with the code of the head of the branch (debug build; logs in `runs/r17/protocol-before/`):

- the default test fails at 0.40134256 s: an ACK arrives while the last `unacked` is 20000 and the bytes sent and not acknowledged are 21000, because step (C) sent 74000..75000 at 0.40125632 s and published nothing;
- the Dupthresh test fails at 0.40125632 s with the same numbers, because the Limited Transmit sent 74000..75000 at 0.40117008 s and published nothing.

After the commit both pass. Each place of the repair is needed: with only step (C) repaired, the Dupthresh test still fails at 0.40125632 s and the default test passes; with only the Limited Transmit repaired, both tests fail at step (C) (at 0.40134256 s and at 0.40160128 s).

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK)
    participant R as relay
    participant B as host B
    A->>R: 30th data segment (54000..55000)
    Note over R: removes it
    A->>B: segments 31 to 49, to 74000
    Note over A: RACK timer: recovery starts, 54000..55000 is sent again
    B->>A: duplicate ACKs 54000 with SACK blocks
    Note over A: step (C) sends 74000..75000, 75000..76000, ...
    Note over A: before: unacked stays 20000 while snd_max - snd_una grows to 21000 and more
    Note over A: after: unacked is published after each new segment
    B->>A: ACK that closes the hole, then the ACKs of the rest
```

## Execution and evidence

- In the editor, after a debug build: `run_protocol_tests!(project; file = "Rfc6675RecoveryUnackedFollowsSends", mode = "debug")`; the 390 protocol tests of `tcp/` that run without inet-gpl (these two included) and the module tests of TCP pass, as the plan records.
- `examples/inet/bulktransfer` `inet_inet_2b` shows the fault: the vector `unacked` of the connections gets 4650 to 4896 samples (client1) and 4750 to 4997 (the connection conn-17 of the server), and the largest value that conn-17 records goes from 28800 to 33120 bytes. The stored statistical results of the examples with a SACK recovery that sends new data change, as the message of the commit lists; no fingerprint changes.

## Coverage limits

- The tests cover `Tcp` with SACK and `TcpNewReno` (the default); `TcpReno` and `TcpCubic` use the same `Rfc6675Recovery`.
- The probe of new data of a tail loss probe (`TcpConnection::sendTlpProbe()`) has the same gap and is not part of this commit: no recovery sends it.
- A retransmission of step (C) publishes nothing, as the other retransmissions do.
