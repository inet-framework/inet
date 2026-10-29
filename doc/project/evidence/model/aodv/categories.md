# AODV checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 15 checks of this pass are **protocol tests**, and their tests are all in `tests/protocol/aodv/`. For the classes `wire`, `encoding` and `end-to-end`, the prediction that step 3 made from the observation class held: a field shows in the octets of a message in the UDP payload on the air, and a route shows in the datagrams that follow it. For the class `error-signal`, a RERR shows on the air, with its destinations. For the class `internal`, the prediction held too: the route table, the sequence numbers and the precursor lists of a node show in the messages and the datagrams that the node sends: the fields of its RREQs and RREPs, the next hop of its RREPs and RERRs, and the route of its datagrams.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | encoding, wire | protocol test | The fields of every RREQ on the air, from its octets, and the UDP port of every AODV message. |
| [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | encoding, wire | protocol test | The fields of every RREP on the air, from its octets. |
| [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | encoding, wire | protocol test | The fields of the RERR of B after C moves away, from its octets. |
| [The RREP-ACK message](../../protocol/aodv/checks/messages.md#the-rrep-ack-message) | encoding, wire | protocol test | The RREP of B with the A flag, and the messages of A after it. |
| [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | internal, wire | protocol test | The RREQs that A originates, against its first datagram for D. |
| [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | internal, wire | protocol test | The IP TTLs of the RREQs of A for an address that no node has. |
| [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | internal, wire | protocol test | The RREQs of A and the RREP of D after the RERR of B, while C moves away and comes back. |
| [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | internal, wire | protocol test | Each copy of a RREQ, against the RREQ that its sender received. |
| [The buffer of data packets](../../protocol/aodv/checks/discovery.md#the-buffer-of-data-packets) | end-to-end | protocol test | The datagrams that A gives to UDP before the RREP, and the datagrams that D receives. |
| [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | internal, wire | protocol test | The RREP of D, its destination and its fields, against the RREQs that reach D. |
| [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | end-to-end, internal, wire | protocol test | The copies of the RREP toward A, and the senders of the datagrams of A after it. |
| [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | internal, wire | protocol test | The RREP of B to E, against the RREP of D that B forwarded, and the datagrams of E at D. |
| [The destination only flag](../../protocol/aodv/checks/replies.md#the-destination-only-flag) | wire | protocol test | The RREQs of E with the D flag, the messages of B, and the RREP of D for E. |
| [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | wire | protocol test | The RREQ of E with the G flag, and the gratuitous RREP of B toward D. |
| [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | error-signal, internal, wire | protocol test | The RERR of B after C moves away, its destination and its fields, and the RREQs and RERRs of A after it. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| the waits for a RREP and their backoff, the lifetimes of the routes, the rate limits and the jitter of RFC 5148 (the groups "A timer" and "Jitter" of the closing list) | a protocol test at level 4 | a value that changes over time, which a check measures with a tolerance |
| subnets and aggregated networks (the group "Subnets" of the closing list) | a protocol test at level 5 | the mechanisms are outside the in-scope set of level 2 |

## A category this pass did not need

No check needs a module test: every checked behavior shows in a message on the air, or in the datagrams that follow the routes. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
