# OSPFv3 checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 16 checks of this pass are **protocol tests**, and their tests are all in `tests/protocol/ospfv3/`. For the classes `wire`, `encoding` and `end-to-end`, the prediction that step 3 made from the observation class held: a field shows in the octets of a packet on a link, and a route shows in the datagrams that follow it. For the class `internal`, it held too: the state of an interface or of a neighbor, and the database of a router, show in the packets that the router sends: the Designated Router that its Hello packets name, the Interface IDs that it records, the Database Description packets that it sends and to whom, and the LSAs that it floods.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The packet header](../../protocol/ospfv3/checks/packets.md#the-packet-header) | encoding, internal, wire | protocol test | The OSPF header of every packet on the links, from its octets, and its checksum over the IPv6 pseudo-header. |
| [The encapsulation](../../protocol/ospfv3/checks/packets.md#the-encapsulation) | end-to-end, wire | protocol test | The IPv6 header of every OSPF packet: its Next Header, its Hop Limit and its addresses. |
| [Hello packets](../../protocol/ospfv3/checks/hello.md#hello-packets) | encoding, end-to-end, internal, wire | protocol test | The fields of the Hello packets on L1 and L2. |
| [The election of the Designated Router](../../protocol/ospfv3/checks/hello.md#the-election-of-the-designated-router) | end-to-end, internal, wire | protocol test | The Designated Router and the Backup Designated Router that the Hello packets name. |
| [Adjacencies on a broadcast network](../../protocol/ospfv3/checks/adjacency.md#adjacencies-on-a-broadcast-network) | end-to-end, internal, wire | protocol test | The pairs of routers that exchange Database Description packets on L1. |
| [The database exchange](../../protocol/ospfv3/checks/adjacency.md#the-database-exchange) | encoding, end-to-end, internal, wire | protocol test | The Database Description, Link State Request and Link State Update packets on L2. |
| [The LSA header](../../protocol/ospfv3/checks/lsa.md#the-lsa-header) | encoding, end-to-end, internal, wire | protocol test | The LSA headers in the Link State Update packets, and the instances of each LSA. |
| [The LS checksum](../../protocol/ospfv3/checks/lsa.md#the-ls-checksum) | encoding | protocol test | The LS checksum of every LSA, against the Fletcher checksum of its octets. |
| [The Router-LSA](../../protocol/ospfv3/checks/lsa.md#the-router-lsa) | encoding, end-to-end, internal, wire | protocol test | The links, the flags and the Options of the Router-LSAs of R1 and R4. |
| [The Network-LSA](../../protocol/ospfv3/checks/lsa.md#the-network-lsa) | encoding, end-to-end, wire | protocol test | The Network-LSA of the Designated Router, against the Link-LSAs of L1. |
| [The Link-LSA](../../protocol/ospfv3/checks/lsa.md#the-link-lsa) | encoding, end-to-end, internal, wire | protocol test | The Link-LSAs on L1 and L2, against the Hello packets of their originators. |
| [The Intra-Area-Prefix-LSA](../../protocol/ospfv3/checks/lsa.md#the-intra-area-prefix-lsa) | encoding, end-to-end, wire | protocol test | The references and the prefixes of the Intra-Area-Prefix-LSAs, against the Router-LSAs and the Network-LSAs. |
| [The flooding scope](../../protocol/ospfv3/checks/flooding.md#the-flooding-scope) | end-to-end, internal, wire | protocol test | The links on which each type of LSA appears. |
| [Flooding and acknowledgment](../../protocol/ospfv3/checks/flooding.md#flooding-and-acknowledgment) | encoding, end-to-end, internal, wire | protocol test | The destinations of the Link State Update and Link State Acknowledgment packets on L1, and the datagrams of R1 after a new LSA. |
| [The routes of the area](../../protocol/ospfv3/checks/flooding.md#the-routes-of-the-area) | encoding, end-to-end, internal | protocol test | The datagrams of R1 on each link of the path. |
| [The point-to-point network](../../protocol/ospfv3/checks/flooding.md#the-point-to-point-network) | encoding, wire | protocol test | The OSPF packets on a point-to-point L2, the Router-LSA of R4, and the datagrams of R1. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| the timers that RFC 5340 keeps from RFC 2328, and the retransmission of LSAs (the group "A timer" of the closing list) | a protocol test at level 4 | a value that changes over time, which a check measures with a tolerance |
| a second area, virtual links, NSSA areas, external routes and IP security (the groups of level 5 of the closing list) | a protocol test at level 5, with a mockup of several areas | the mechanisms are outside the in-scope set of level 2 |

## A category this pass did not need

No check needs a module test: every checked behavior shows in a packet on a link, or in the datagrams that follow the routes. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
