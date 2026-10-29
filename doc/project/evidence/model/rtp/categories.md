# RTP checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 6 checks of this pass are **protocol tests**, and their tests are all in `tests/protocol/rtp/`. For the classes `wire`, `encoding`, `end-to-end` and `error-signal`, the prediction that step 3 made from the observation class held: a field shows in the octets of an RTP or RTCP packet in the UDP payload of a datagram, a report of reception is an RTCP packet of its own, and the fate of the stream shows in the packets that arrive. For the class `internal`, the prediction held too: the jitter that a receiver calculates shows in the report blocks that it sends, and the relation of the clocks of a sender shows in the timestamps of its SRs.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The RTP header](../../protocol/rtp/checks/data.md#the-rtp-header) | encoding, end-to-end, wire | protocol test | The fields of the fixed header of each RTP packet of A, from the octets of its UDP payload, against the rules of §5.1 and the payload type of Table 5 of RFC 3551. |
| [The SR packet](../../protocol/rtp/checks/reports.md#the-sr-packet) | encoding, error-signal, wire | protocol test | The fields of each SR of A, from the octets of its UDP payload, against the times of its sends and the RTP packets that A sent before it. |
| [The report block of an RR](../../protocol/rtp/checks/reports.md#the-report-block-of-an-rr) | encoding, internal, wire | protocol test | The fields of each report block of B, against the values that the formulas of §6.4.1 give from the arrivals at B and the SRs of A. |
| [The compound RTCP packet](../../protocol/rtp/checks/rtcp.md#the-compound-rtcp-packet) | encoding, wire | protocol test | The order and the kinds of the RTCP packets in each compound packet of A and B, from the octets of its UDP payload. |
| [The SDES packet and the CNAME](../../protocol/rtp/checks/rtcp.md#the-sdes-packet-and-the-cname) | encoding, wire | protocol test | The chunks and the items of each SDES packet of A and B, from the octets, against the SSRC of the sender and the configured CNAME. |
| [The BYE packet](../../protocol/rtp/checks/rtcp.md#the-bye-packet) | encoding, end-to-end | protocol test | The fields of each BYE packet of A and B, from the octets, against the SSRC of its sender. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| a packet of an unknown payload type or RTCP type, a lost, late or duplicate data packet, and an SSRC collision (the group of level 3 of the closing list) | a protocol test at level 3 | a crafted packet, a link that loses or duplicates, or two sources with one SSRC |
| the random initial values, the report interval and a series of reports with loss (the group of level 4 of the closing list) | a protocol test at level 4 | a value over several runs or over time, which a check measures with a tolerance |
| mixers, translators, many sources, the encryption of RTCP, the padding and the header extension of RTP, the extensions of the reports and the optional items (the group of level 5 of the closing list) | a protocol test at level 5 | a mockup with a mixer, a translator or many sources, or a sender that uses an optional mechanism |

## A category this pass did not need

No check needs a module test: every checked behavior shows in the octets of an RTP or RTCP packet. The serializer suite keeps its round trips of the RTP and RTCP chunks (`tests/serializer/lib/fillers/ChunkFillers_rtp.cc`); they check that a chunk survives the serializer, not a statement of a catalog. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
