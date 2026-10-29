# OSPFv2 checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 23 checks of this pass are **protocol tests**, and their tests are all in `tests/protocol/ospfv2/`. For the classes `wire`, `encoding` and `end-to-end`, the prediction that step 3 made from the observation class held: a field shows in the octets of a packet on a link, and a route shows in the datagrams that follow it. For the class `internal`, it held too: the state of an interface or of a neighbor, and the database of a router, show in the packets that the router sends: the Designated Router that its Hello packets name, the Database Description packets that it sends and to whom, and the LSAs that it floods.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The packet header](../../protocol/ospfv2/checks/packets.md#the-packet-header) | encoding, wire | protocol test | The OSPF header of every packet on the links, from its octets. |
| [The encapsulation](../../protocol/ospfv2/checks/packets.md#the-encapsulation) | encoding, end-to-end, wire | protocol test | The IP header of every OSPF packet: its protocol, its TTL, its addresses and its Type of Service octet. |
| [Hello packets on a broadcast network](../../protocol/ospfv2/checks/hello.md#hello-packets-on-a-broadcast-network) | encoding, end-to-end, internal, wire | protocol test | The fields of the Hello packets on L1. |
| [Hello packets on a point-to-point network](../../protocol/ospfv2/checks/hello.md#hello-packets-on-a-point-to-point-network) | internal, wire | protocol test | The fields and the destination of the Hello packets on L2. |
| [The election of the Designated Router](../../protocol/ospfv2/checks/hello.md#the-election-of-the-designated-router) | encoding, end-to-end, internal, wire | protocol test | The Designated Router and the Backup Designated Router that the Hello packets name. |
| [A router alone on its network](../../protocol/ospfv2/checks/hello.md#a-router-alone-on-its-network) | end-to-end, internal, wire | protocol test | The Hello packets of R4 on L3, where it is alone. |
| [A router that joins after the election](../../protocol/ospfv2/checks/hello.md#a-router-that-joins-after-the-election) | end-to-end, internal, wire | protocol test | The Hello and Database Description packets of a router that starts late. |
| [Hello packets on an NBMA network](../../protocol/ospfv2/checks/hello.md#hello-packets-on-an-nbma-network) | wire | protocol test | The destinations of the Hello and Link State Update packets on an NBMA L1. |
| [Adjacencies on a broadcast network](../../protocol/ospfv2/checks/adjacency.md#adjacencies-on-a-broadcast-network) | end-to-end, internal, wire | protocol test | The pairs of routers that exchange Database Description packets on L1. |
| [The adjacency on a point-to-point network](../../protocol/ospfv2/checks/adjacency.md#the-adjacency-on-a-point-to-point-network) | end-to-end, internal, wire | protocol test | The Database Description packets on L2. |
| [The negotiation of the master and the slave](../../protocol/ospfv2/checks/adjacency.md#the-negotiation-of-the-master-and-the-slave) | encoding, internal, wire | protocol test | The flags and the DD sequence numbers of the first Database Description packets. |
| [The exchange of the database descriptions](../../protocol/ospfv2/checks/adjacency.md#the-exchange-of-the-database-descriptions) | encoding, end-to-end, internal, wire | protocol test | The Database Description packets of an exchange, and the LSA headers that they hold. |
| [The request of LSAs](../../protocol/ospfv2/checks/adjacency.md#the-request-of-lsas) | encoding, end-to-end, internal, wire | protocol test | The Link State Request packets, and the Link State Update packets that answer them. |
| [The LSA header](../../protocol/ospfv2/checks/lsa.md#the-lsa-header) | encoding, end-to-end, internal, wire | protocol test | The LSA headers in the Link State Update packets, and the instances of each LSA. |
| [The LS checksum](../../protocol/ospfv2/checks/lsa.md#the-ls-checksum) | encoding, wire | protocol test | The LS checksum of every LSA, against the Fletcher checksum of its octets. |
| [The Router-LSA of a router on a point-to-point network](../../protocol/ospfv2/checks/lsa.md#the-router-lsa-of-a-router-on-a-point-to-point-network) | encoding, end-to-end, internal, wire | protocol test | The links of the Router-LSA of R4. |
| [The Router-LSA of a router on a broadcast network](../../protocol/ospfv2/checks/lsa.md#the-router-lsa-of-a-router-on-a-broadcast-network) | encoding, wire | protocol test | The links of the Router-LSAs of the routers of L1. |
| [The Router-LSA of a router on a Point-to-MultiPoint network](../../protocol/ospfv2/checks/lsa.md#the-router-lsa-of-a-router-on-a-point-to-multipoint-network) | internal, wire | protocol test | The links of the Router-LSA of R1, and the destinations of the Hello packets on a Point-to-MultiPoint L1. |
| [The Network-LSA](../../protocol/ospfv2/checks/lsa.md#the-network-lsa) | encoding, end-to-end, internal, wire | protocol test | The Network-LSA of the Designated Router, and the routers that it lists. |
| [Flooding of an LSA that the Backup Designated Router receives](../../protocol/ospfv2/checks/flooding.md#flooding-of-an-lsa-that-the-backup-designated-router-receives) | end-to-end, internal, wire | protocol test | The Link State Update packets on L1 and L2 after a new LSA reaches the Backup Designated Router. |
| [Flooding of an LSA of a router that is not the Designated Router](../../protocol/ospfv2/checks/flooding.md#flooding-of-an-lsa-of-a-router-that-is-not-the-designated-router) | internal, wire | protocol test | The destinations of the Link State Update packets on L1, and the LSAs that each router floods. |
| [The acknowledgment of LSAs](../../protocol/ospfv2/checks/flooding.md#the-acknowledgment-of-lsas) | encoding, internal, wire | protocol test | The Link State Acknowledgment packets, and the LSA headers that they hold. |
| [The routes of the area](../../protocol/ospfv2/checks/flooding.md#the-routes-of-the-area) | end-to-end, internal | protocol test | The datagrams of H1 to H2 on each link of the path. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| the timers of §9 to §14: HelloInterval, RouterDeadInterval, RxmtInterval, MinLSInterval, MinLSArrival and the aging of LSAs (the group "A timer" of the closing list) | a protocol test at level 4 | a value that changes over time, which a check measures with a tolerance |
| a second area, virtual links, external routes and authentication (the groups of level 5 of the closing list) | a protocol test at level 5, with a mockup of several areas | the mechanisms are outside the in-scope set of level 2 |

## A category this pass did not need

No check needs a module test: every checked behavior shows in a packet on a link, or in the datagrams that follow the routes. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
