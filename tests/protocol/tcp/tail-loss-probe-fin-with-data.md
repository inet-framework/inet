# The tail loss probe of a FIN that went with data: tests for "tcp: fix: the tail loss probe of a FIN that went with data resends the data"

Plan and commit: [baseline-catch-up-defect-repairs-follow-up.md](../../../plan/done/baseline-catch-up-defect-repairs-follow-up.md), change F7, subject "tcp: fix: the tail loss probe of a FIN that went with data resends the data". The fault is BD-73 of [baseline-catch-up-defects.md](../../../plan/pending/baseline-catch-up-defects.md).
Included tests:

- [Rfc8985TailLossProbeFinWithData.test](rfc/Rfc8985TailLossProbeFinWithData.test), program `Rfc8985TailLossProbeFinWithData`
- [Rfc8985TailLossProbeFinAlone.test](rfc/Rfc8985TailLossProbeFinAlone.test), program `Rfc8985TailLossProbeFinAlone` (a guard for the case that the commit keeps: it passes before and after)
- [Rfc6298KarnsRuleTailLossProbe.test](rfc/Rfc6298KarnsRuleTailLossProbe.test), program `rfc6298_karns_rule_tail_loss_probe` (a guard for the rule that the new probe must keep: it passes before, fails with the probe and without the cancellation of the measurement, and passes after)

Changed test: [Rfc6298KarnsRule.test](rfc/Rfc6298KarnsRule.test) turns the tail loss probe off, see below.

## Protocol requirement and current gap

RFC 8985 section 7.3 (Sending a Loss Probe) sends, when the probe timer expires, new data if there is a segment of it and the receive window allows it, and otherwise the segment with the highest sequence number again, so that the ACK or SACK of the probe shows the loss of the tail before the retransmission timer expires. Linux (`tcp_send_loss_probe()`) sends new data, or the last skb of its retransmission queue. A FIN is part of that skb when the application closes while the last data is unsent: `tcp_send_fin()` sets the FIN on the last skb of the write queue and counts its octet in the end sequence number of the skb. A FIN goes alone only when no unsent skb is left at the close.

The model has the same two cases. `sendSegment()` sets the FIN on the segment that ends at `snd_fin_seq`, so a FIN that waits behind unsent data goes on the last data segment, and the octet of the FIN is in the retransmission queue with that segment. `sendFin()` sends a FIN alone, when the application closes after the last data segment has left, and its octet is not in the queue (see [fin-acked-in-sack-recovery.md](fin-acked-in-sack-recovery.md)). `TcpConnection::sendTlpProbe()` assumed the second case: when the FIN was sent and nothing follows it, the probe sent a bare FIN. When the last segment held data and the FIN, the bare FIN is a segment of its own behind the missing data, which the receiver cannot acknowledge, so the probe repairs nothing and the sender waits for its retransmission timeout, which the probe restarted. In `examples/ethernet/arptest`, a client loses its last segment, 224 bytes of data and the FIN; its probe at 1.3988 s sends the FIN alone ("TLP: probing by resending the FIN") and the client waits for its timeout at 2.3988 s.

## Code correction and protocol result

`sendTlpProbe()` tells the two cases by the last region of the retransmission queue: the FIN went with data when that region starts below `snd_fin_seq` and ends above it, that is, when it holds data that is not acknowledged and the octet of the FIN behind it. A FIN alone is in no region, and a FIN whose data is acknowledged is in a region that starts at it, so both still get the bare FIN, as before. For a FIN with data the probe sends the segment from the start of that region up to the FIN with `sendSegment()`, which sets the FIN on a segment that ends there, through the code that already sends the probe of the last segment (ECT rule, `segmentRetransmitted()`, `tlpRetrans`). `segmentRetransmitted()` now gets the range up to `snd_nxt`, which includes the octet of the FIN when the segment holds it; for a probe without a FIN `snd_nxt` equals the end of the bytes sent, as before.

The start of the segment is the start of the last region and not a number of bytes before the FIN, because `sendSegment()` cuts a segment that ends before `snd_max` at the last recorded boundary of an original transmission, and a segment that ends at the FIN ends before `snd_max`: with a segment before the last one still unacknowledged, a probe that takes the last MSS up to the FIN sends the end of that earlier segment without the FIN (a scratch variant of the commit did that in `Rfc8985TailLossProbeFinWithData`: it sent 792 bytes of the segment before the last one, up to the start of the last segment, and no FIN). The probe of a tail without a FIN keeps its rule.

**Karn's algorithm.** The probe of a FIN with data is a retransmission of data, and without the timestamp option the ACK of a retransmission does not say which copy it answers (RFC 6298 section 3). `Rfc6298KarnsRule` found the gap: its second segment holds the last 540 bytes and the FIN, and the old probe, a bare FIN, left the retransmission to the timer, which cancels the round-trip time measurement; the new probe is the retransmission, and the ACK of the probe gave a sample of 600 ms from the first copy of the segment. The probe of a FIN with data now calls the new hook `TcpAlgorithm::cancelRttMeasurement(fromseq, toseq)`, default empty, which `TcpAlgorithmBase` implements by ending the measurement when it times a byte of the range. A connection with the timestamp option starts no such measurement. `Rfc6298KarnsRule` turns the tail loss probe off (`tlpEnabled = false`), so that it keeps its subject, the retransmission by the timer; `Rfc6298KarnsRuleTailLossProbe` is the same scenario with the probe on.

Nothing else changes: the case of a FIN alone, the probe of new data, and the probe of a tail without a FIN send the same segments as before and take the same measurements. The probe of a tail without a FIN has the Karn gap too (a copy of `Rfc6298KarnsRule` without the FIN takes a sample of 800 ms from the ACK of the probe); it is not part of this change.

## Test scenarios and assertions

The first two tests use two hosts with a tap between them (a round trip of 40 ms) and the scenario "bulk": host A sends at 0.2 s and its `TcpSessionApp` closes at once (`tClose = -1s`), host B echoes nothing. The tap removes the first segment of host A with the FIN once. Nothing follows that segment, so no SACK shows the loss and the probe is the only early repair. Each test requires that host A has no retransmission timeout (`numRtos`) and that host B acknowledges all data and the FIN.

- **Rfc8985TailLossProbeFinWithData.** Host A sends 5000 bytes: three segments of 1448 bytes leave at 0.2 s (the initial window), and the last segment of 656 bytes with the FIN leaves at 0.2404 s, when the ACK of two segments arrives. The delayed ACK of the third segment is still missing at 0.3224 s, when the probe timer expires, so the segment before the last one is unacknowledged. The test asserts that the segment with the FIN holds 656 bytes of data, and that the probe is a segment with the FIN, the same sequence number and 656 bytes of data, within 0.5 s. Before the commit the probe is a bare FIN at the sequence number of the FIN (`TLP: probing by resending the FIN`), and the test fails at that assertion; after it the probe leaves at 0.3224 s with its 656 bytes and the FIN, and the ACK of all data and the FIN arrives at 0.3625 s.
- **Rfc8985TailLossProbeFinAlone.** Host A sends 4344 bytes, three segments, which are its whole initial window, and the FIN goes alone behind them (the tap removes it). The delayed ACK of the last data segment arrives at 0.44 s and arms the probe timer for 0.33 s, so the probe leaves at 0.7705 s; the retransmission timer would expire at 1.44 s. The test asserts that the segment with the FIN holds no data, and that the probe is a segment with the FIN, the same sequence number and no data. It passes before and after the commit.
- **Rfc6298KarnsRuleTailLossProbe.** The scenario of `Rfc6298KarnsRule` (two segments of 1460 and 540 bytes, no timestamp option, the relay removes the second segment once, the application closes at once), with the probe on: the probe sends the second segment again at 1.0008 s, and the guard forbids a round-trip sample from there on. Before the commit the second segment is sent again by the timer; with the new probe and without the cancellation of the measurement the guard fires at 1.0009 s; with the commit it holds. Since the repairs of the black-box review, the test also observes the probe: a guard forbids a retransmission timeout from the sample on, and the retransmission must leave no earlier than 2*SRTT after the first send of the segment (RFC 8985 section 7.2), so a retransmission by the timer, at 1.4003 s, fails. Since round 1 of the re-review, the test selects the segments by their sequence numbers (the ISN of the SYN; the first data segment at ISN+1, the second where the first ends) and takes the permitted sample at the ACK of the first data segment, so that a sender that also samples its SYN, as Linux does, passes too; a variant that publishes such a sample at the SYN-ACK passes, and the version before failed with it. Since round 2 of the re-review, the relay holds the SYN-ACK for 200 ms and host A writes at 0.4 s, so that a sample of the SYN is about 200 ms: with a sample of the SYN of about 30 us, the first PTO (2*SRTT plus at most 200 ms) expired before the delayed ACK of the first data segment, and the probe sent the second segment as new data, which the relay removed, so only the timer could repair it (RFC 8985 section 7.3 allows one probe in flight). The probe now leaves at 1.2008 s.

## Protocol diagrams

```mermaid
sequenceDiagram
    participant A as host A (TcpNewReno, SACK, RACK, TLP)
    participant B as host B
    A->>B: data segments 1 to 3
    B->>A: ACK of segments 1 and 2
    A-xB: last segment: 656 bytes of data and the FIN, removed by the tap
    Note over A: the probe timer expires, nothing new to send
    Note over A: before: a bare FIN, which repairs nothing
    Note over A: after: the last segment again, with its data and the FIN
    A->>B: the 656 bytes and the FIN
    B->>A: ACK of all data and the FIN
    Note over A: before: the retransmission timer sends the segment 1 s after the probe
```

## Execution and evidence

- After a debug build: the runner of each test is `opp_test` in `tests/protocol/tcp` (the editor verb `run_protocol_tests!(project; file = "Rfc8985TailLossProbeFinWithData", mode = "debug")` runs the same, with the name of each test).
- In a debug build of the commit before and after (`runs/f5-f7/` of the evidence folder of the follow-up): `Rfc8985TailLossProbeFinWithData` fails before the commit and passes after it; `Rfc8985TailLossProbeFinAlone` and `Rfc6298KarnsRuleTailLossProbe` pass before and after. The TCP protocol tests of the folders `app`, `parameter` and `rfc` and the TCP module tests have the same results before and after the commit, except the new tests.
- The image of the CI measures the stored fingerprints and the statistical tests with the commit; the message of the commit says what moves.

## Coverage limits

- The tests need no debug build to fail: the fault shows in a release build too.
- A last segment of a full MSS with the FIN gives the same probe (checked with a scratch variant of the first test, 5792 bytes: the probe sends 1448 bytes and the FIN), and the tests keep the tail that is smaller than the MSS.
- The tests lose the last segment only. A loss of an earlier segment with a FIN on the last one, which the tail loss probe cannot see, is repaired by RACK or by the timer, and needs the SACK processing that F5 repairs for the states after the FIN.
- The cancellation of the measurement covers the probe of a FIN with data; the probe of a tail without a FIN and the fast retransmit of a segment under measurement keep their behavior.
