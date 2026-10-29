# BGP-4 checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 16 checks of this pass are **protocol tests**, and their tests are all in `tests/protocol/bgp/`. For the classes `wire`, `encoding` and `end-to-end`, the prediction that step 3 made from the observation class held: a field shows in the octets of a message in a TCP stream on a link, and a route shows in the datagrams that follow it. For the class `error-signal`, a NOTIFICATION message shows in the stream, and its absence too. For the class `internal`, the prediction held too: the state of the Finite State Machine of a session, and the routes in the RIBs of a speaker, show in the messages that the speaker sends: the messages that a connection carries and in which order, the connection that stays open, and the routes of the UPDATE messages.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The message header](../../protocol/bgp/checks/messages.md#the-message-header) | encoding, wire | protocol test | The header of every BGP message in the TCP streams on the links, from its octets. |
| [The OPEN message](../../protocol/bgp/checks/messages.md#the-open-message) | encoding, wire | protocol test | The fields of the OPEN messages on each link. |
| [The UPDATE message](../../protocol/bgp/checks/messages.md#the-update-message) | encoding, end-to-end, wire | protocol test | The lengths and the prefixes of the UPDATE messages on each link. |
| [The KEEPALIVE messages](../../protocol/bgp/checks/messages.md#the-keepalive-messages) | internal, wire | protocol test | The KEEPALIVE messages on L2 and L3, where R3 and R4 propose the Hold Time 0. |
| [The TCP connection](../../protocol/bgp/checks/session.md#the-tcp-connection) | internal, wire | protocol test | The TCP segments of each connection: its ports, its SYN segments, and the reset of a first SYN segment. |
| [The exchange of OPEN and KEEPALIVE messages](../../protocol/bgp/checks/session.md#the-exchange-of-open-and-keepalive-messages) | end-to-end, internal, wire | protocol test | The order of the OPEN, KEEPALIVE and UPDATE messages on each connection. |
| [A connection collision](../../protocol/bgp/checks/session.md#a-connection-collision) | error-signal, internal, wire | protocol test | The two connections of R2 and R3 on L2, the messages on each, the connection that stays open, and a NOTIFICATION message on the one that closes. |
| [The mandatory path attributes](../../protocol/bgp/checks/attributes.md#the-mandatory-path-attributes) | encoding, end-to-end, wire | protocol test | The attributes of the UPDATE messages with NLRI: their type codes, their flags and their order. |
| [The AS path](../../protocol/bgp/checks/attributes.md#the-as-path) | encoding, wire | protocol test | The AS_PATH of each UPDATE message, against the kind of the peer and the origin of the route. |
| [The next hop](../../protocol/bgp/checks/attributes.md#the-next-hop) | end-to-end, wire | protocol test | The NEXT_HOP of each UPDATE message, against the addresses of the link and the origin of the route. |
| [The local preference](../../protocol/bgp/checks/attributes.md#the-local-preference) | encoding, wire | protocol test | LOCAL_PREF in the UPDATE messages to internal and to external peers. |
| [The routes of the autonomous systems](../../protocol/bgp/checks/routes.md#the-routes-of-the-autonomous-systems) | end-to-end, internal, wire | protocol test | The prefixes that each speaker sends on each link, and the datagrams of H1 to H4 on each link of the path. |
| [Overlapping routes](../../protocol/bgp/checks/routes.md#overlapping-routes) | encoding, end-to-end | protocol test | The UPDATE messages for 192.168.0.0/16 and for the more specific prefixes, on each link. |
| [The default policy of an external session](../../protocol/bgp/checks/routes.md#the-default-policy-of-an-external-session) | end-to-end, internal | protocol test | The UPDATE messages on L1 and L2 when no external session has a policy. |
| [Routes of another address family](../../protocol/bgp/checks/capabilities.md#routes-of-another-address-family) | encoding, end-to-end, internal, wire | protocol test | The capabilities of the OPEN messages, and the MP_REACH_NLRI attributes of the UPDATE messages, in the IPv6 mockup. |
| [The four-octet AS number capability](../../protocol/bgp/checks/capabilities.md#the-four-octet-as-number-capability) | encoding, wire | protocol test | The capabilities of the OPEN messages. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| the timers of §4.2, §4.4, §8 and §10: the Hold Time, the HoldTimer, the KeepaliveTimer and the ConnectRetryTimer (the group "A timer" of the closing list) | a protocol test at level 4 | a value that changes over time, which a check measures with a tolerance |
| MULTI_EXIT_DISC, AGGREGATOR and the aggregation of routes (the group "The optional attributes and aggregation" of the closing list) | a protocol test at level 5 | the mechanisms are outside the in-scope set of level 2 |

## A category this pass did not need

No check needs a module test: every checked behavior shows in a message of a TCP stream on a link, or in the datagrams that follow the routes. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
