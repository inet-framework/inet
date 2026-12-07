# The probe of the last segment: tests for "tcp: fix: the tail loss probe retransmits the last segment as it was sent"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/pending/baseline-catch-up-defect-repairs-follow-up.md), the second commit of the set of small changes of F8 (Step 5a), subject "tcp: fix: the tail loss probe retransmits the last segment as it was sent". The fault is BD-77 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included test:

- [Rfc8985TailLossProbeLastSegment.test](rfc/Rfc8985TailLossProbeLastSegment.test), program `Rfc8985TailLossProbeLastSegment`

## Protocol requirement and current gap

RFC 8985 section 7.3: "If such an unsent segment is not available, then the sender SHOULD retransmit the highest-sequence segment sent so far and set TLP.is_retrans to true." Linux `tcp_send_loss_probe()` takes the last skb of the retransmission queue (`skb_rb_last()`), and when it holds more than one packet it cuts it to its last `tcp_current_mss()` bytes, the segment size beside the options (Linux v7.0.14, `tcp_output.c`).

`TcpConnection::sendTlpProbe()` took the last `snd_mss` bytes. With the timestamp option a segment holds `snd_effmss`, 12 bytes less, so the probe of a full-size last segment started 12 bytes before it. When the segment before was not acknowledged either, `sendSegment()` cut the probe at the original boundary of that segment, and the probe sent its last 12 bytes: a probe that the receiver cannot use to show the loss of the last segment. The preview of F7 found it in a scratch run (`runs/f5-f7/data/scratch-probe-full-sized-tail-no-fin.log` of the evidence of the follow-up plan); in the stored runs on master `f3fad51f97` the servers of `examples/inet/bulktransfer` send such probes at about 1.1 s.

## Code correction and protocol result

`sendTlpProbe()` takes the last segment from the start of its original transmission (the largest start below `snd_max` in `TcpSackRexmitQueue::xmitSegmentStarts`), not before the start of the send queue, and at most one effective MSS: when the last transmission was longer (an MTU probe), its last `snd_effmss` bytes, as Linux cuts the skb. A probe of new data and the probe of a FIN are unchanged. There is no parameter.

## Test scenarios and assertions

Host A (TcpNewReno with SACK, RACK, TLP and timestamps, the defaults; mss 1012, so that a full segment holds 1000 bytes beside the option) writes 1000 bytes at 0.2 s and 2000 bytes at 0.5 s over a link with a round trip of 20 ms; host B acknowledges each segment at once, so the first write gives an RTT of 20 ms. The relay removes both segments of the second write once. The probe timeout expires at 0.542 s, with no new data to send.

The ordered steps: the SYN of host A (captures the sequence number); the second segment of the second write; the next data segment of host A within 0.2 s, the probe, must start at 2000 and carry 1000 bytes (the assertion of the fault); the ACK of the last byte within 2 s.

- Before the commit (debug build of the commit before, "tcp: fix: PRR adds no segment at an ACK that shows a new loss"): the test fails at the step of the probe: at 0.542 s the log shows `TLP: probing by retransmitting the last 12 bytes`, and the probe starts at 1988.
- After the commit: the test passes; at 0.542 s the log shows `TLP: probing by retransmitting the last 1000 bytes`, from 2000.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, TLP, timestamps)
    participant B as host B
    A->>B: 1000 bytes at 0.2 s, ACK, RTT 20 ms
    A-xB: [1000, 2000) at 0.5 s, removed
    A-xB: [2000, 3000) at 0.5 s, removed
    Note over A: probe timeout at 0.542 s, no new data
    Note over A: before: the last snd_mss bytes, cut to [1988, 2000)
    Note over A: after: the last segment, [2000, 3000)
    A->>B: the probe
```

## Execution and evidence

- After a debug build: the runner of the test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985TailLossProbeLastSegment", mode = "debug")` runs the same).

## Coverage limits

- The test covers a full-size last segment with the timestamp option. A last segment longer than the effective MSS (an MTU probe) is cut to its last bytes; it has no test of its own.
