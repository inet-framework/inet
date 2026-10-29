# DiffServ checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 8 checks of this pass are **protocol tests**, and their tests are all in `tests/protocol/diffserv/`. For the classes `wire`, `encoding` and `end-to-end`, the prediction that step 3 made from the observation class held: a field shows in the octets of the IPv4 header of a datagram on a link, and the fate of a stream shows in the datagrams that arrive. For the class `internal`, the prediction held too: the token buckets of a meter and the rules of a classifier show in the codepoint that the marker after them writes, and the queue of an AF class in the order of the packets that leave it.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | encoding, internal, wire | protocol test | The DS field of each datagram on L2, from the octets of its IPv4 header, against the PHB of its marker. |
| [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | encoding, end-to-end, internal, wire | protocol test | The DS field of each datagram on L2, against the DS field that H1 wrote and the rule of the BA classifier. |
| [The MF classifier](../../protocol/diffserv/checks/conditioning.md#the-mf-classifier) | end-to-end, internal, wire | protocol test | The DSCP of the datagrams of each stream on L2, against the rule of the MF classifier that matches them. |
| [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | end-to-end, internal, wire | protocol test | The codepoint of each datagram on L2, against the color of the algorithm of RFC 2697 for its arrival time and size. |
| [The srTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-aware-mode) | internal | protocol test | The codepoint of each datagram on L2, against the color of the algorithm of RFC 2697 for the precolor of the first meter. |
| [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | internal, wire | protocol test | The codepoint of each datagram on L2, against the color of the algorithm of RFC 2698 for its arrival time and size. |
| [The trTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-aware-mode) | internal | protocol test | The codepoint of each datagram on L2, against the color of the algorithm of RFC 2698 for the precolor of the first meter. |
| [The order of an AF microflow](../../protocol/diffserv/checks/phb.md#the-order-of-an-af-microflow) | encoding, end-to-end, wire | protocol test | The codepoints of the datagrams on L2, and the order of the datagrams that H2 receives. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| the service rate, the delay and the loss of EF, the forwarding resources of the AF classes, the loss of each drop precedence and the active queue management (the group "A rate, a delay or a loss over time" of the closing list) | a protocol test at level 4 | a value over time, which a check measures with a tolerance |
| an unknown codepoint, a fragment and a forbidden configuration (the group of level 3 of the closing list) | a protocol test at level 3 | a crafted packet or a configuration that the RFCs forbid |

## A category this pass did not need

No check needs a module test: every checked behavior shows in the DS field of a datagram on a link, or in the datagrams that arrive. The six module tests of the DiffServ elements stay as they are; they check the elements one by one, not against a statement of a catalog. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
