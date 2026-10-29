# OSPFv2 — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `OSPFV2-F-*` · **Stands on:** [standards.md](standards.md), [rfc2328/catalog.md](../../standard/rfc2328/catalog.md)

Step 4 artifact of the standards test workflow. The catalog is flat, fine-grained, and per document. This document is the high-level view above it: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalog.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/ospfv2/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/ospfv2/conformance.md).

The feature list comes from the standard text only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/ospfv2/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

RFC 2328 writes its rules in lower case, and states most of its procedures without a normative word, so the "only path" reason decides the level of several features: the header of a packet, the Hello protocol, the election of the Designated Router, the request of LSAs, the checksum of an LSA, and the Network-LSA. The core statements of a feature are the rules that the feature cannot work without; a rule that holds only in a fault or for a timer is core where the feature is about that fault or that timer.

## Index

| ID | Feature |
| --- | --- |
| [OSPFV2-F-PACKET-HEADER](#ospfv2-f-packet-header) | Every OSPF packet starts with a header of 24 octets: the version 2, the packet type, the packet length, the Router ID of the sender, the Area ID, a checksum, the authentication type and 64 bits of authentication data. |
| [OSPFV2-F-ENCAPSULATION](#ospfv2-f-encapsulation) | The router sends OSPF packets directly in IP, protocol 89, to AllSPFRouters (224.0.0.5), AllDRouters (224.0.0.6) or the address of a neighbor, with the TTL 1 on a multicast address, the TOS 0 and the precedence Internetwork Control. |
| [OSPFV2-F-RECEIVE-CHECKS](#ospfv2-f-receive-checks) | A router accepts a received packet only when its IP checksum, destination, protocol, OSPF version, Area ID and source network are right and the sender is a known neighbor; it discards any other packet. |
| [OSPFV2-F-AUTHENTICATION](#ospfv2-f-authentication) | Each packet carries an authentication type and its data; the receiver checks them by the procedure of the type, and discards a packet that fails. |
| [OSPFV2-F-HELLO-PROTOCOL](#ospfv2-f-hello-protocol) | Each router sends Hello packets out each working interface — to AllSPFRouters on broadcast and point-to-point networks, every HelloInterval — with its network mask, HelloInterval, Options, Router Priority, RouterDeadInterval, its view of the Designated Router and the Backup Designated Router, and the routers that it heard from recently. |
| [OSPFV2-F-HELLO-RECEIPT](#ospfv2-f-hello-receipt) | A router accepts a Hello packet only when its network mask, HelloInterval and RouterDeadInterval match the receiving interface; it then finds or creates the neighbor, runs the neighbor events, and notes changes of the Router Priority and of the claims to be Designated Router or Backup Designated Router. |
| [OSPFV2-F-INTERFACE-STATE-MACHINE](#ospfv2-f-interface-state-machine) | An interface moves through the states Down, Loopback, Waiting, Point-to-point, DR Other, Backup and DR on the events InterfaceUp, WaitTimer, BackupSeen, NeighborChange, LoopInd, UnloopInd and InterfaceDown, with the actions of §9.3. |
| [OSPFV2-F-DR-ELECTION](#ospfv2-f-dr-election) | On a broadcast or NBMA network the routers elect a Designated Router and a Backup Designated Router from the bidirectional neighbors with a Router Priority above 0, by priority and then by Router ID, with the steps of §9.4; the Backup Designated Router takes over when the Designated Router fails. |
| [OSPFV2-F-NEIGHBOR-STATE-MACHINE](#ospfv2-f-neighbor-state-machine) | A neighbor moves through the states Down, Attempt, Init, 2-Way, ExStart, Exchange, Loading and Full on the events of §10.2, with the actions of §10.3: the Inactivity Timer, the decision on an adjacency, and the lists that the database exchange uses. |
| [OSPFV2-F-ADJACENCY-DECISION](#ospfv2-f-adjacency-decision) | Routers on a point-to-point network always become adjacent; on a broadcast or NBMA network a router becomes adjacent only to the Designated Router and the Backup Designated Router, and its other neighbors stay in state 2-Way. |
| [OSPFV2-F-DATABASE-EXCHANGE](#ospfv2-f-database-exchange) | Two routers that form an adjacency choose a master and a slave, then describe their databases in Database Description packets with the I, M and MS bits and a DD sequence number that the slave echoes; the master polls and retransmits, the slave answers. |
| [OSPFV2-F-LINK-STATE-REQUEST](#ospfv2-f-link-state-request) | A router asks for the LSAs of which the neighbor has more recent instances, in Link State Request packets of LS type, Link State ID and Advertising Router; the neighbor answers with Link State Update packets. |
| [OSPFV2-F-LSA-HEADER](#ospfv2-f-lsa-header) | Every LSA starts with a header of 20 octets — LS age, Options, LS type, Link State ID, Advertising Router, LS sequence number, LS checksum and length; the first instance has the sequence number 0x80000001, and each new instance adds 1. |
| [OSPFV2-F-LSA-CHECKSUM](#ospfv2-f-lsa-checksum) | The LS checksum is the Fletcher checksum of the whole LSA except the LS age; it is never 0, and a receiver discards an LSA with a wrong checksum. |
| [OSPFV2-F-OPTIONS](#ospfv2-f-options) | The Options field of Hello packets, Database Description packets and LSAs carries the capabilities of the router: in an area that is not a stub area the E-bit is set, and unknown bits are 0 on transmit and ignored on receipt. |
| [OSPFV2-F-DATABASE](#ospfv2-f-database) | Each area has one link-state database that holds the most recent instance of each LSA, which a router finds by LS type, Link State ID and Advertising Router; all routers of the area have the same database. |
| [OSPFV2-F-LSA-ORIGINATION](#ospfv2-f-lsa-origination) | A router originates a new instance of an LSA when its contents change — an interface state, a Designated Router, a neighbor that becomes Full or leaves Full — and refreshes it every LSRefreshTime, but never two instances within MinLSInterval. |
| [OSPFV2-F-ROUTER-LSA](#ospfv2-f-router-lsa) | Each router originates one Router-LSA for its area, with its Router ID as the Link State ID and one entry for each working interface: a point-to-point link and a stub link for a point-to-point network, a transit link for a network with a Designated Router, and a stub link otherwise. |
| [OSPFV2-F-NETWORK-LSA](#ospfv2-f-network-lsa) | The Designated Router of a transit network originates one Network-LSA, with its interface address as the Link State ID, the network mask, and the Router IDs of itself and the routers fully adjacent to it; it flushes the LSA when it stops being Designated Router. |
| [OSPFV2-F-FLOODING-RECEIPT](#ospfv2-f-flooding-receipt) | A router processes each LSA of a received Link State Update packet by the steps of §13: it discards an invalid one, installs a more recent one, floods it on and acknowledges it, treats a duplicate as an implied acknowledgment, and sends its own copy back for an older one. |
| [OSPFV2-F-LSA-COMPARISON](#ospfv2-f-lsa-comparison) | Of two instances of an LSA, the one with the larger LS sequence number is more recent; with equal numbers, the one with the larger LS checksum, then the one of age MaxAge, then the one with an age smaller by more than MaxAgeDiff. |
| [OSPFV2-F-FLOODING-SEND](#ospfv2-f-flooding-send) | A router installs a new LSA in place of the old one and floods it out each interface of its area to each neighbor in state Exchange or above, not back to the sender, in a Link State Update packet with InfTransDelay added to the age; on a broadcast network the Designated Router and the Backup Designated Router send it to AllSPFRouters, the others to AllDRouters. |
| [OSPFV2-F-SELF-ORIGINATED](#ospfv2-f-self-originated) | A router that receives an instance of its own LSA that is newer than its last one originates a new instance with a sequence number one larger, or flushes an LSA that it no longer wants. |
| [OSPFV2-F-ACKNOWLEDGEMENT](#ospfv2-f-acknowledgement) | A router acknowledges each new LSA, delayed, in a Link State Acknowledgment packet out the receiving interface — to AllSPFRouters from the Designated Router and the Backup Designated Router, to AllDRouters from the others — or directly to a neighbor for a duplicate; a received acknowledgment removes the LSA from the retransmission list. |
| [OSPFV2-F-RETRANSMISSION](#ospfv2-f-retransmission) | A router keeps each LSA that it floods on the retransmission list of the adjacency, and sends it again directly to the neighbor every RxmtInterval until the neighbor acknowledges it. |
| [OSPFV2-F-SHORTEST-PATH](#ospfv2-f-shortest-path) | Each router calculates the shortest-path tree of its area with itself as the root, from the Router-LSAs and Network-LSAs and then from the stub links, and takes from the tree the routes to the networks of the area, with their costs and next hops. |
| [OSPFV2-F-NBMA-AND-POINT-TO-MULTIPOINT](#ospfv2-f-nbma-and-point-to-multipoint) | On an NBMA network and on a Point-to-MultiPoint network the router sends its Hello packets as unicasts to configured or found neighbors, and it describes a Point-to-MultiPoint interface in its Router-LSA with a host link of its own address and a link to each fully adjacent neighbor. |
| [OSPFV2-F-VIRTUAL-LINKS](#ospfv2-f-virtual-links) | A virtual link joins two area border routers through a transit area, as an unnumbered point-to-point part of the backbone: its packets carry the Area ID of the backbone, and the router describes it as a link of type 4. |
| [OSPFV2-F-AREAS-AND-EXTERNAL-ROUTES](#ospfv2-f-areas-and-external-routes) | A router in several areas, or with routes from outside the AS, originates Summary-LSAs and AS-external-LSAs, sets the bits B and E in its Router-LSA, and calculates inter-area and external routes; a stub area carries no AS-external-LSAs. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [OSPFV2-F-PACKET-HEADER](#ospfv2-f-packet-header) | mandatory | §8.1, A.3.1 | RFC2328-SEND-5, SEND-7, SEND-8, SEND-9, SEND-10, PKT-3, PKT-9 |
| [OSPFV2-F-ENCAPSULATION](#ospfv2-f-encapsulation) | mandatory | §8.1, A.1 | RFC2328-ENC-7, ENC-15, ENC-17, SEND-16, SEND-18, SEND-19, SEND-20, SEND-21, SEND-23 |
| [OSPFV2-F-RECEIVE-CHECKS](#ospfv2-f-receive-checks) | mandatory | §8.2 | RFC2328-RECV-3, RECV-4, RECV-5, RECV-8, RECV-11, RECV-19, RECV-29 |
| [OSPFV2-F-AUTHENTICATION](#ospfv2-f-authentication) | mandatory | §8.1, §8.2, §9 | RFC2328-RECV-20, RECV-21, RECV-24 |
| [OSPFV2-F-HELLO-PROTOCOL](#ospfv2-f-hello-protocol) | mandatory | §7.1, §9.5, A.3.2 | RFC2328-HELLO-2, HELLO-3, HELLO-5, HELLO-11, HELLO-12, HELLO-13, HELLOF-12, HELLOF-16 |
| [OSPFV2-F-HELLO-RECEIPT](#ospfv2-f-hello-receipt) | mandatory | §10.5 | RFC2328-RHELLO-1, RHELLO-2, RHELLO-9, RHELLO-14, RHELLO-15, RHELLO-16 |
| [OSPFV2-F-INTERFACE-STATE-MACHINE](#ospfv2-f-interface-state-machine) | mandatory | §9, §9.1 to §9.3 | RFC2328-IFST-10, IFST-12, IFST-19, IFST-39, IFST-40, IFST-42, IFST-45, IFST-46 |
| [OSPFV2-F-DR-ELECTION](#ospfv2-f-dr-election) | mandatory | §7.3, §7.4, §9.4 | RFC2328-DR-2, DR-3, DR-5, DR-6, DR-7, DR-8, DR-9, DR-15, DR-16, IFACE-21 |
| [OSPFV2-F-NEIGHBOR-STATE-MACHINE](#ospfv2-f-neighbor-state-machine) | mandatory | §10, §10.1 to §10.3 | RFC2328-NBST-36, NBST-38, NBST-39, NBST-41, NBST-44, NBST-51, NBST-52, NBST-54, NBST-65 |
| [OSPFV2-F-ADJACENCY-DECISION](#ospfv2-f-adjacency-decision) | mandatory | §7, §10.4 | RFC2328-ADJW-1, ADJW-2, ADJW-4, ADJ-53 |
| [OSPFV2-F-DATABASE-EXCHANGE](#ospfv2-f-database-exchange) | mandatory | §7.2, §10.6, §10.8, A.3.3 | RFC2328-RDD-11, RDD-12, RDD-13, RDD-19, RDD-27, RDD-34, SDD-8, SDD-10, SDD-12, SDD-14, SDD-16, DDF-10, DDF-11, DDF-12 |
| [OSPFV2-F-LINK-STATE-REQUEST](#ospfv2-f-link-state-request) | mandatory | §10.7, §10.9, A.3.4 | RFC2328-RLSR-1, RLSR-3, SLSR-1, SLSR-4, LSRF-5 |
| [OSPFV2-F-LSA-HEADER](#ospfv2-f-lsa-header) | mandatory | §12.1, A.4.1 | RFC2328-LSA-7, LSA-8, LSA-32, LSA-33, LSA-42, LSA-50, LSA-51, LSA-52, LSAH-12, LSAH-19 |
| [OSPFV2-F-LSA-CHECKSUM](#ospfv2-f-lsa-checksum) | mandatory | §12.1.7, §13, A.4.1 | RFC2328-LSA-57, LSA-58, LSA-59, LSA-61, LSAH-18 |
| [OSPFV2-F-OPTIONS](#ospfv2-f-options) | mandatory | §10.5, §10.8, §12.1.2, A.2 | RFC2328-OPT-2, HELLO-8, SDD-6, LSA-20, RHELLO-4 |
| [OSPFV2-F-DATABASE](#ospfv2-f-database) | mandatory | §5, §6, §12.2 | RFC2328-LSDB-2, LSDB-8, LSDB-9, LSDB-14 |
| [OSPFV2-F-LSA-ORIGINATION](#ospfv2-f-lsa-origination) | mandatory | §12.4 | RFC2328-ORIG-1, ORIG-2, ORIG-7, ORIG-12, ORIG-13, ORIG-15, ORIG-17, ORIG-18, ORIG-21 |
| [OSPFV2-F-ROUTER-LSA](#ospfv2-f-router-lsa) | mandatory | §12.4.1, A.4.2 | RFC2328-RLSA-12, RLSA-14, RLSA-17, RLSA-18, RLSA-21, RLSA-31, RLSA-36, RLSA-40, RLSA-41, RLSAF-3, RLSAF-11 |
| [OSPFV2-F-NETWORK-LSA](#ospfv2-f-network-lsa) | mandatory | §7.3, §12.4.2, A.4.3 | RFC2328-NLSA-3, NLSA-4, NLSA-6, NLSA-7, NLSA-8, NLSA-10, NLSAF-7 |
| [OSPFV2-F-FLOODING-RECEIPT](#ospfv2-f-flooding-receipt) | mandatory | §13 | RFC2328-FLOOD-2, FLOOD-5, FLOOD-12, FLOOD-14, FLOOD-17, FLOOD-24, FLOOD-28 |
| [OSPFV2-F-LSA-COMPARISON](#ospfv2-f-lsa-comparison) | mandatory | §13.1 | RFC2328-FLOOD-31, FLOOD-34, FLOOD-35, FLOOD-36, FLOOD-37 |
| [OSPFV2-F-FLOODING-SEND](#ospfv2-f-flooding-send) | mandatory | §13.2, §13.3, A.3.5 | RFC2328-FLOOD-50, FLOOD-53, FLOOD-58, FLOOD-63, FLOOD-66, FLOOD-67, FLOOD-68, FLOOD-69, FLOOD-72, FLOOD-73 |
| [OSPFV2-F-SELF-ORIGINATED](#ospfv2-f-self-originated) | mandatory | §13.4 | RFC2328-SELF-3, SELF-4 |
| [OSPFV2-F-ACKNOWLEDGEMENT](#ospfv2-f-acknowledgement) | mandatory | §13.5, §13.7, A.3.6 | RFC2328-LSACK-1, LSACK-4, LSACK-11, LSACK-12, LSACK-14, LSACK-16, LSACK-18, RACK-3 |
| [OSPFV2-F-RETRANSMISSION](#ospfv2-f-retransmission) | mandatory | §13.6 | RFC2328-RXMT-2, RXMT-3, RXMT-7, RXMT-8 |
| [OSPFV2-F-SHORTEST-PATH](#ospfv2-f-shortest-path) | mandatory | §16, §16.1, §16.1.1 | RFC2328-SPF-2, SPF-25, SPF-27, SPF-30, SPF-33, SPF-38, SPF-43, SPF-44, SPF-47, SPF-51, SPF-56, SPF-57, SPF-59 |
| [OSPFV2-F-NBMA-AND-POINT-TO-MULTIPOINT](#ospfv2-f-nbma-and-point-to-multipoint) | mandatory | §7.1, §9.3, §9.4, §9.5.1, §10, §12.4.1.4, §16.1.1 | RFC2328-HELLO-20, HELLO-23, HELLO-24, DR-12, RLSA-46, RLSA-47 |
| [OSPFV2-F-VIRTUAL-LINKS](#ospfv2-f-virtual-links) | mandatory | §5, §6, §8.2, §9, §12.4.1.3, §16.1 | RFC2328-RECV-15, RECV-16, RECV-17, RLSA-44, SPF-36 |
| [OSPFV2-F-AREAS-AND-EXTERNAL-ROUTES](#ospfv2-f-areas-and-external-routes) | mandatory | §3, §6, §12.1, §12.4, §13, §16 | RFC2328-ORIG-24, ORIG-25, RLSA-8, SPF-8 |

## OSPFV2-F-PACKET-HEADER

**Every OSPF packet starts with a header of 24 octets: the version 2, the packet type, the packet length, the Router ID of the sender, the Area ID, a checksum, the authentication type and 64 bits of authentication data.**

- **Sources** — RFC 2328 §8.1, A.3.1.
- **Level** — mandatory (reason: only path). A.3.1 gives the one header that every OSPF packet starts with, and §8.1 the values that the sender writes into it.
- **Description** — The checksum is the IP checksum of the whole packet without the 64-bit Authentication field.
- **Checks** — core: RFC2328-SEND-5, SEND-7, SEND-8, SEND-9, SEND-10, PKT-3, PKT-9. Supporting: RFC2328-SEND-4, SEND-6, SEND-11, PKT-1, PKT-2, PKT-4, PKT-5, PKT-6, PKT-8, PKT-10, PKT-11, PKT-12, IFACE-4, IFACE-14.

## OSPFV2-F-ENCAPSULATION

**The router sends OSPF packets directly in IP, protocol 89, to AllSPFRouters (224.0.0.5), AllDRouters (224.0.0.6) or the address of a neighbor, with the TTL 1 on a multicast address, the TOS 0 and the precedence Internetwork Control.**

- **Sources** — RFC 2328 §8.1, A.1.
- **Level** — mandatory (reason: keyword). RFC2328-ENC-7 has the strength "must": "only. To ensure that these packets will not travel multiple hops, their IP TTL must be set to 1." (`rfc2328.txt:9245-9246`).
- **Description** — A packet to an OSPF multicast address never leaves its link.
- **Checks** — core: RFC2328-ENC-7, ENC-15, ENC-17, SEND-16, SEND-18, SEND-19, SEND-20, SEND-21, SEND-23. Supporting: RFC2328-ENC-1, ENC-2, ENC-3, ENC-4, ENC-6, ENC-8, ENC-9, ENC-10, ENC-11, ENC-12, ENC-13, ENC-14, ENC-16, ENC-18, SEND-1, SEND-2, SEND-3, SEND-15, SEND-17, SEND-22, SEND-24, SEND-25, LSUF-4, LSUF-5, LSAKF-4.

## OSPFV2-F-RECEIVE-CHECKS

**A router accepts a received packet only when its IP checksum, destination, protocol, OSPF version, Area ID and source network are right and the sender is a known neighbor; it discards any other packet.**

- **Sources** — RFC 2328 §8.2.
- **Level** — mandatory (reason: keyword). RFC2328-RECV-3 has the strength "must": "o The IP checksum must be correct." (`rfc2328.txt:3023`).
- **Description** — A packet to AllDRouters is accepted only on an interface in state DR or Backup.
- **Checks** — core: RFC2328-RECV-3, RECV-4, RECV-5, RECV-8, RECV-11, RECV-19, RECV-29. Supporting: RFC2328-RECV-1, RECV-2, RECV-6, RECV-7, RECV-9, RECV-10, RECV-12, RECV-13, RECV-25, RECV-26, RECV-27, RECV-28.

## OSPFV2-F-AUTHENTICATION

**Each packet carries an authentication type and its data; the receiver checks them by the procedure of the type, and discards a packet that fails.**

- **Sources** — RFC 2328 §8.1, §8.2, §9.
- **Level** — mandatory (reason: keyword). RFC2328-RECV-20 has the strength "must": "o The AuType specified in the packet must match the AuType specified for the associated area." (`rfc2328.txt:3082-3083`).
- **Description** — The procedures themselves are in Appendix D, outside the in-scope set.
- **Checks** — core: RFC2328-RECV-20, RECV-21, RECV-24. Supporting: RFC2328-SEND-12, SEND-13, SEND-14, RECV-22, RECV-23, IFACE-38, IFACE-39, IFACE-40, IFACE-41, IFACE-42, IFACE-43, IFACE-44.

## OSPFV2-F-HELLO-PROTOCOL

**Each router sends Hello packets out each working interface — to AllSPFRouters on broadcast and point-to-point networks, every HelloInterval — with its network mask, HelloInterval, Options, Router Priority, RouterDeadInterval, its view of the Designated Router and the Backup Designated Router, and the routers that it heard from recently.**

- **Sources** — RFC 2328 §7.1, §9.5, A.3.2.
- **Level** — mandatory (reason: only path). §9.5 gives the one way in which a router makes itself known to its neighbors and shows bidirectional communication.
- **Description** — HelloInterval and RouterDeadInterval are the same for all routers on a network.
- **Checks** — core: RFC2328-HELLO-2, HELLO-3, HELLO-5, HELLO-11, HELLO-12, HELLO-13, HELLOF-12, HELLOF-16. Supporting: RFC2328-ADJ-1, ADJ-2, ADJ-3, ADJ-4, ADJ-5, HELLO-1, HELLO-4, HELLO-6, HELLOF-1, HELLOF-2, HELLOF-3, HELLOF-4, HELLOF-5, HELLOF-6, HELLOF-7, HELLOF-8, HELLOF-9, HELLOF-10, HELLOF-11, HELLOF-13, HELLOF-14, HELLOF-15, IFACE-15, IFACE-16, IFACE-22.

## OSPFV2-F-HELLO-RECEIPT

**A router accepts a Hello packet only when its network mask, HelloInterval and RouterDeadInterval match the receiving interface; it then finds or creates the neighbor, runs the neighbor events, and notes changes of the Router Priority and of the claims to be Designated Router or Backup Designated Router.**

- **Sources** — RFC 2328 §10.5.
- **Level** — mandatory (reason: keyword). RFC2328-RHELLO-1 has the strength "must": "header. Next, the values of the Network Mask, HelloInterval, and RouterDeadInterval fields in the received Hello packet must be checked against the values confi…" (`rfc2328.txt:4784-4787`).
- **Description** — On a point-to-point network the network mask is not compared.
- **Checks** — core: RFC2328-RHELLO-1, RHELLO-2, RHELLO-9, RHELLO-14, RHELLO-15, RHELLO-16. Supporting: RFC2328-RHELLO-3, RHELLO-7, RHELLO-8, RHELLO-10, RHELLO-11, RHELLO-12, RHELLO-13, RHELLO-17, RHELLO-18, RHELLO-19, RHELLO-20, RHELLO-21.

## OSPFV2-F-INTERFACE-STATE-MACHINE

**An interface moves through the states Down, Loopback, Waiting, Point-to-point, DR Other, Backup and DR on the events InterfaceUp, WaitTimer, BackupSeen, NeighborChange, LoopInd, UnloopInd and InterfaceDown, with the actions of §9.3.**

- **Sources** — RFC 2328 §9, §9.1 to §9.3.
- **Level** — mandatory (reason: keyword). RFC2328-IFST-10 has the strength "must not (is not allowed)": "receives. The router is not allowed to elect a Backup Designated Router nor a Designated Router until it transitions out of Waiting state. This prevents unneces…" (`rfc2328.txt:3413-3416`).
- **Description** — An interface to a broadcast network waits RouterDeadInterval in state Waiting before the first election.
- **Checks** — core: RFC2328-IFST-10, IFST-12, IFST-19, IFST-39, IFST-40, IFST-42, IFST-45, IFST-46. Supporting: RFC2328-IFACE-1, IFACE-2, IFACE-3, IFACE-5, IFACE-6, IFACE-7, IFACE-8, IFACE-9, IFACE-10, IFACE-11, IFACE-12, IFACE-13, IFACE-23, IFACE-25, IFACE-26, IFACE-27, IFACE-35, IFACE-36, IFACE-37, IFST-1, IFST-2, IFST-3, IFST-4, IFST-5, IFST-6, IFST-7, IFST-8, IFST-9, IFST-11, IFST-13, IFST-14, IFST-15, IFST-16, IFST-17, IFST-18, IFST-20, IFST-22, IFST-23, IFST-24, IFST-25, IFST-26, IFST-27, IFST-28, IFST-29, IFST-30, IFST-31, IFST-32, IFST-33, IFST-34, IFST-35, IFST-36, IFST-37, IFST-38, IFST-41, IFST-44, IFST-47, IFST-48, IFST-49, IFST-50, IFST-51.

## OSPFV2-F-DR-ELECTION

**On a broadcast or NBMA network the routers elect a Designated Router and a Backup Designated Router from the bidirectional neighbors with a Router Priority above 0, by priority and then by Router ID, with the steps of §9.4; the Backup Designated Router takes over when the Designated Router fails.**

- **Sources** — RFC 2328 §7.3, §7.4, §9.4.
- **Level** — mandatory (reason: only path). §9.4 gives the one election procedure of the Designated Router and the Backup Designated Router.
- **Description** — A router that is already Designated Router keeps the role when a router of higher priority comes up.
- **Checks** — core: RFC2328-DR-2, DR-3, DR-5, DR-6, DR-7, DR-8, DR-9, DR-15, DR-16, IFACE-21. Supporting: RFC2328-ADJ-30, ADJ-34, ADJ-35, ADJ-36, ADJ-37, ADJ-38, ADJ-39, ADJ-41, ADJ-42, ADJ-43, ADJ-44, ADJ-45, ADJ-46, ADJ-47, ADJ-48, ADJ-49, DR-1, DR-4, DR-10, DR-11, DR-13, DR-14, IFACE-19, IFACE-20, IFACE-28, IFACE-30, IFACE-31, IFACE-32, IFACE-33, IFACE-34.

## OSPFV2-F-NEIGHBOR-STATE-MACHINE

**A neighbor moves through the states Down, Attempt, Init, 2-Way, ExStart, Exchange, Loading and Full on the events of §10.2, with the actions of §10.3: the Inactivity Timer, the decision on an adjacency, and the lists that the database exchange uses.**

- **Sources** — RFC 2328 §10, §10.1 to §10.3.
- **Level** — mandatory (reason: keyword). RFC2328-NBST-44 has the strength "must": "State(s): ExStart Event: NegotiationDone New state: Exchange Action: The router must list the contents of its entire area link state database in the neighbor Da…" (`rfc2328.txt:4519-4527`).
- **Description** — A neighbor that the router does not see in its Hello packets stays in state Init.
- **Checks** — core: RFC2328-NBST-36, NBST-38, NBST-39, NBST-41, NBST-44, NBST-51, NBST-52, NBST-54, NBST-65. Supporting: RFC2328-NBR-1, NBR-2, NBR-3, NBR-4, NBR-7, NBR-8, NBR-9, NBR-10, NBR-11, NBR-12, NBR-13, NBR-14, NBR-15, NBR-16, NBR-17, NBR-18, NBR-19, NBR-20, NBR-21, NBST-1, NBST-2, NBST-3, NBST-4, NBST-5, NBST-8, NBST-9, NBST-10, NBST-11, NBST-12, NBST-13, NBST-14, NBST-15, NBST-16, NBST-17, NBST-18, NBST-20, NBST-21, NBST-22, NBST-23, NBST-24, NBST-25, NBST-26, NBST-27, NBST-28, NBST-29, NBST-30, NBST-31, NBST-32, NBST-33, NBST-35, NBST-37, NBST-40, NBST-42, NBST-43, NBST-45, NBST-48, NBST-49, NBST-50, NBST-53, NBST-55, NBST-56, NBST-57, NBST-58, NBST-59, NBST-60, NBST-61, NBST-62, NBST-63, NBST-64, NBST-66, NBST-67.

## OSPFV2-F-ADJACENCY-DECISION

**Routers on a point-to-point network always become adjacent; on a broadcast or NBMA network a router becomes adjacent only to the Designated Router and the Backup Designated Router, and its other neighbors stay in state 2-Way.**

- **Sources** — RFC 2328 §7, §10.4.
- **Level** — mandatory (reason: keyword). RFC2328-ADJW-1 has the strength "must (always)": "Routers connected by point-to-point networks, Point-to-MultiPoint networks and virtual links always become adjacent." (`rfc2328.txt:4737-4739`).
- **Description** — The decision runs again when the Designated Router or the Backup Designated Router changes.
- **Checks** — core: RFC2328-ADJW-1, ADJW-2, ADJW-4, ADJ-53. Supporting: RFC2328-ADJ-11, ADJ-50, ADJ-51, ADJ-52, ADJW-3, ADJW-5, ADJW-6.

## OSPFV2-F-DATABASE-EXCHANGE

**Two routers that form an adjacency choose a master and a slave, then describe their databases in Database Description packets with the I, M and MS bits and a DD sequence number that the slave echoes; the master polls and retransmits, the slave answers.**

- **Sources** — RFC 2328 §7.2, §10.6, §10.8, A.3.3.
- **Level** — mandatory (reason: keyword). RFC2328-RDD-19 has the strength "must": "o Database Description packets must be processed in sequence, as indicated by the packets' DD sequence numbers. If the router is master, the next packet" (`rfc2328.txt:5012-5014`).
- **Description** — The router with the higher Router ID is the master.
- **Checks** — core: RFC2328-RDD-11, RDD-12, RDD-13, RDD-19, RDD-27, RDD-34, SDD-8, SDD-10, SDD-12, SDD-14, SDD-16, DDF-10, DDF-11, DDF-12. Supporting: RFC2328-ADJ-12, ADJ-13, ADJ-14, ADJ-15, ADJ-16, ADJ-17, ADJ-18, ADJ-19, ADJ-20, ADJ-21, ADJ-22, ADJ-23, ADJ-24, ADJ-27, ADJ-28, ADJ-29, NBR-5, NBR-6, RDD-1, RDD-2, RDD-3, RDD-4, RDD-5, RDD-6, RDD-7, RDD-8, RDD-9, RDD-10, RDD-14, RDD-15, RDD-16, RDD-17, RDD-18, RDD-20, RDD-21, RDD-22, RDD-23, RDD-24, RDD-25, RDD-26, RDD-28, RDD-29, RDD-30, RDD-31, RDD-32, RDD-33, RDD-35, RDD-36, SDD-1, SDD-3, SDD-4, SDD-5, SDD-9, SDD-11, SDD-13, SDD-15, SDD-17, SDD-18, SDD-19, SDD-20, DDF-1, DDF-2, DDF-3, DDF-4, DDF-5, DDF-6, DDF-8, DDF-9, DDF-13, DDF-14, DDF-15, DDF-16.

## OSPFV2-F-LINK-STATE-REQUEST

**A router asks for the LSAs of which the neighbor has more recent instances, in Link State Request packets of LS type, Link State ID and Advertising Router; the neighbor answers with Link State Update packets.**

- **Sources** — RFC 2328 §10.7, §10.9, A.3.4.
- **Level** — mandatory (reason: only path). §10.9 gives the one way in which a router gets the newer LSAs that it found in the database exchange.
- **Description** — A request for an LSA that the neighbor does not have ends the adjacency with the event BadLSReq.
- **Checks** — core: RFC2328-RLSR-1, RLSR-3, SLSR-1, SLSR-4, LSRF-5. Supporting: RFC2328-ADJ-25, ADJ-26, RLSR-2, RLSR-4, RLSR-5, SLSR-2, SLSR-3, SLSR-5, LSRF-1, LSRF-2, LSRF-3, LSRF-4, LSRF-6.

## OSPFV2-F-LSA-HEADER

**Every LSA starts with a header of 20 octets — LS age, Options, LS type, Link State ID, Advertising Router, LS sequence number, LS checksum and length; the first instance has the sequence number 0x80000001, and each new instance adds 1.**

- **Sources** — RFC 2328 §12.1, A.4.1.
- **Level** — mandatory (reason: keyword). RFC2328-LSA-8 has the strength "must": "when the LSA is originated. It must be incremented by InfTransDelay on every hop of the flooding procedure. LSAs" (`rfc2328.txt:5782-5783`).
- **Description** — The LS age grows by InfTransDelay at each hop and never passes MaxAge.
- **Checks** — core: RFC2328-LSA-7, LSA-8, LSA-32, LSA-33, LSA-42, LSA-50, LSA-51, LSA-52, LSAH-12, LSAH-19. Supporting: RFC2328-LSA-1, LSA-2, LSA-3, LSA-4, LSA-5, LSA-6, LSA-9, LSA-10, LSA-11, LSA-12, LSA-13, LSA-24, LSA-27, LSA-28, LSA-31, LSA-38, LSA-39, LSA-40, LSA-43, LSA-44, LSA-47, LSA-49, LSA-53, LSA-54, LSA-55, LSAH-1, LSAH-2, LSAH-3, LSAH-4, LSAH-5, LSAH-6, LSAH-7, LSAH-8, LSAH-9, LSAH-10, LSAH-11, LSAH-13, LSAH-14, LSAH-15, LSAH-16, LSAH-17.

## OSPFV2-F-LSA-CHECKSUM

**The LS checksum is the Fletcher checksum of the whole LSA except the LS age; it is never 0, and a receiver discards an LSA with a wrong checksum.**

- **Sources** — RFC 2328 §12.1.7, §13, A.4.1.
- **Level** — mandatory (reason: only path). §12.1.7 gives the one checksum of an LSA, and says that its calculation is not optional.
- **Description** — The checksum is the one of the ISO connectionless datagrams, RFC 905 Annex B.
- **Checks** — core: RFC2328-LSA-57, LSA-58, LSA-59, LSA-61, LSAH-18. Supporting: RFC2328-LSA-56, LSA-60, LSA-62, FLOOD-7.

## OSPFV2-F-OPTIONS

**The Options field of Hello packets, Database Description packets and LSAs carries the capabilities of the router: in an area that is not a stub area the E-bit is set, and unknown bits are 0 on transmit and ignored on receipt.**

- **Sources** — RFC 2328 §10.5, §10.8, §12.1.2, A.2.
- **Level** — mandatory (reason: keyword). RFC2328-RHELLO-4 has the strength "must": "could be the backbone). The setting of the E-bit found in the Hello Packet's Options field must match this area's" (`rfc2328.txt:4795-4796`).
- **Description** — A Hello packet with the wrong E-bit is not accepted.
- **Checks** — core: RFC2328-OPT-2, HELLO-8, SDD-6, LSA-20, RHELLO-4. Supporting: RFC2328-OPT-1, OPT-3, OPT-4, OPT-5, OPT-6, OPT-7, OPT-8, OPT-9, HELLO-7, HELLO-9, HELLO-10, RHELLO-5, RHELLO-6, SDD-7, LSA-16, LSA-17, LSA-18, LSA-19, LSA-21, LSA-22, LSA-23.

## OSPFV2-F-DATABASE

**Each area has one link-state database that holds the most recent instance of each LSA, which a router finds by LS type, Link State ID and Advertising Router; all routers of the area have the same database.**

- **Sources** — RFC 2328 §5, §6, §12.2.
- **Level** — mandatory (reason: keyword). RFC2328-LSDB-8 has the strength "must": "An implementation of OSPF must be able to access individual pieces of an area database. This lookup function is based on an LSA's LS type, Link State ID and Adv…" (`rfc2328.txt:6065-6067`).
- **Description** — An LSA that the router deletes leaves every retransmission list too.
- **Checks** — core: RFC2328-LSDB-2, LSDB-8, LSDB-9, LSDB-14. Supporting: RFC2328-STRUCT-1, STRUCT-2, STRUCT-3, STRUCT-4, STRUCT-13, AREA-1, AREA-2, AREA-3, AREA-4, AREA-6, AREA-7, AREA-9, AREA-13, AREA-14, AREA-16, LSDB-1, LSDB-3, LSDB-4, LSDB-5, LSDB-6, LSDB-10, LSDB-11, LSDB-12, LSDB-13.

## OSPFV2-F-LSA-ORIGINATION

**A router originates a new instance of an LSA when its contents change — an interface state, a Designated Router, a neighbor that becomes Full or leaves Full — and refreshes it every LSRefreshTime, but never two instances within MinLSInterval.**

- **Sources** — RFC 2328 §12.4.
- **Level** — mandatory (reason: keyword). RFC2328-ORIG-13 has the strength "must not (may not)": "originated. However, two instances of the same LSA may not be originated within the time period MinLSInterval. This may" (`rfc2328.txt:6206-6207`).
- **Description** — A new instance has LS age 0, the next sequence number and a new checksum.
- **Checks** — core: RFC2328-ORIG-1, ORIG-2, ORIG-7, ORIG-12, ORIG-13, ORIG-15, ORIG-17, ORIG-18, ORIG-21. Supporting: RFC2328-ORIG-5, ORIG-6, ORIG-8, ORIG-9, ORIG-10, ORIG-11, ORIG-14, ORIG-16, ORIG-19, ORIG-20.

## OSPFV2-F-ROUTER-LSA

**Each router originates one Router-LSA for its area, with its Router ID as the Link State ID and one entry for each working interface: a point-to-point link and a stub link for a point-to-point network, a transit link for a network with a Designated Router, and a stub link otherwise.**

- **Sources** — RFC 2328 §12.4.1, A.4.2.
- **Level** — mandatory (reason: keyword). RFC2328-RLSA-21 has the strength "must": "The output cost of a link is configurable. With the exception of links to stub networks, the output cost must always be non-zero." (`rfc2328.txt:6406-6408`).
- **Description** — The cost of a link is the output cost of the interface, and only a stub link can have the cost 0.
- **Checks** — core: RFC2328-RLSA-12, RLSA-14, RLSA-17, RLSA-18, RLSA-21, RLSA-31, RLSA-36, RLSA-40, RLSA-41, RLSAF-3, RLSAF-11. Supporting: RFC2328-RLSA-1, RLSA-2, RLSA-3, RLSA-4, RLSA-5, RLSA-10, RLSA-11, RLSA-13, RLSA-15, RLSA-16, RLSA-19, RLSA-20, RLSA-22, RLSA-23, RLSA-24, RLSA-25, RLSA-26, RLSA-27, RLSA-28, RLSA-29, RLSA-30, RLSA-32, RLSA-33, RLSA-34, RLSA-35, RLSA-37, RLSA-38, RLSA-39, RLSA-42, RLSAF-1, RLSAF-2, RLSAF-4, RLSAF-5, RLSAF-6, RLSAF-10, RLSAF-12, RLSAF-13, RLSAF-14, RLSAF-15, RLSAF-16, RLSAF-17, RLSAF-18, RLSAF-19, RLSAF-20, RLSAF-21, RLSAF-22, RLSAF-23, RLSAF-24, RLSAF-25, RLSAF-26, RLSAF-27, RLSAF-28.

## OSPFV2-F-NETWORK-LSA

**The Designated Router of a transit network originates one Network-LSA, with its interface address as the Link State ID, the network mask, and the Router IDs of itself and the routers fully adjacent to it; it flushes the LSA when it stops being Designated Router.**

- **Sources** — RFC 2328 §7.3, §12.4.2, A.4.3.
- **Level** — mandatory (reason: only path). §12.4.2 gives the one LSA that describes a transit network and its routers.
- **Description** — A network-LSA exists only while the Designated Router is fully adjacent to at least one other router.
- **Checks** — core: RFC2328-NLSA-3, NLSA-4, NLSA-6, NLSA-7, NLSA-8, NLSA-10, NLSAF-7. Supporting: RFC2328-ADJ-31, ADJ-32, ADJ-33, IFACE-29, NLSA-1, NLSA-2, NLSA-5, NLSA-9, NLSA-11, NLSA-12, NLSA-13, NLSA-14, NLSAF-1, NLSAF-2, NLSAF-3, NLSAF-4, NLSAF-5, NLSAF-6, NLSAF-8, NLSAF-9, NLSAF-10, NLSAF-11.

## OSPFV2-F-FLOODING-RECEIPT

**A router processes each LSA of a received Link State Update packet by the steps of §13: it discards an invalid one, installs a more recent one, floods it on and acknowledges it, treats a duplicate as an implied acknowledgment, and sends its own copy back for an older one.**

- **Sources** — RFC 2328 §13.
- **Level** — mandatory (reason: keyword). RFC2328-FLOOD-2 has the strength "must": "To make the flooding procedure reliable, each LSA must be acknowledged separately." (`rfc2328.txt:7109-7111`).
- **Description** — A new LSA that arrives less than MinLSArrival after the last one is discarded.
- **Checks** — core: RFC2328-FLOOD-2, FLOOD-5, FLOOD-12, FLOOD-14, FLOOD-17, FLOOD-24, FLOOD-28. Supporting: RFC2328-FLOOD-1, FLOOD-3, FLOOD-4, FLOOD-6, FLOOD-8, FLOOD-10, FLOOD-11, FLOOD-13, FLOOD-15, FLOOD-16, FLOOD-18, FLOOD-19, FLOOD-20, FLOOD-21, FLOOD-22, FLOOD-23, FLOOD-25, FLOOD-26, FLOOD-27, FLOOD-29, FLOOD-30.

## OSPFV2-F-LSA-COMPARISON

**Of two instances of an LSA, the one with the larger LS sequence number is more recent; with equal numbers, the one with the larger LS checksum, then the one of age MaxAge, then the one with an age smaller by more than MaxAgeDiff.**

- **Sources** — RFC 2328 §13.1.
- **Level** — mandatory (reason: keyword). RFC2328-FLOOD-31 has the strength "must": "When a router encounters two instances of an LSA, it must determine which is more recent." (`rfc2328.txt:7262-7263`).
- **Description** — Sequence numbers are compared as signed 32-bit integers.
- **Checks** — core: RFC2328-FLOOD-31, FLOOD-34, FLOOD-35, FLOOD-36, FLOOD-37. Supporting: RFC2328-FLOOD-32, FLOOD-33, FLOOD-38, LSA-14, LSA-15, LSA-48, LSA-63.

## OSPFV2-F-FLOODING-SEND

**A router installs a new LSA in place of the old one and floods it out each interface of its area to each neighbor in state Exchange or above, not back to the sender, in a Link State Update packet with InfTransDelay added to the age; on a broadcast network the Designated Router and the Backup Designated Router send it to AllSPFRouters, the others to AllDRouters.**

- **Sources** — RFC 2328 §13.2, §13.3, A.3.5.
- **Level** — mandatory (reason: keyword). RFC2328-FLOOD-50 has the strength "must": "When a new (and more recent) LSA has been received, it must be flooded out some set of the router's interfaces." (`rfc2328.txt:7368-7369`).
- **Description** — A changed Router-LSA or Network-LSA starts a new calculation of the routing table.
- **Checks** — core: RFC2328-FLOOD-50, FLOOD-53, FLOOD-58, FLOOD-63, FLOOD-66, FLOOD-67, FLOOD-68, FLOOD-69, FLOOD-72, FLOOD-73. Supporting: RFC2328-FLOOD-39, FLOOD-40, FLOOD-41, FLOOD-42, FLOOD-43, FLOOD-44, FLOOD-48, FLOOD-49, FLOOD-51, FLOOD-55, FLOOD-56, FLOOD-57, FLOOD-59, FLOOD-60, FLOOD-61, FLOOD-62, FLOOD-64, FLOOD-65, FLOOD-70, FLOOD-71, FLOOD-74, IFACE-17, IFACE-18, ADJ-40, LSUF-1, LSUF-2, LSUF-3, LSUF-6, LSUF-7.

## OSPFV2-F-SELF-ORIGINATED

**A router that receives an instance of its own LSA that is newer than its last one originates a new instance with a sequence number one larger, or flushes an LSA that it no longer wants.**

- **Sources** — RFC 2328 §13.4.
- **Level** — mandatory (reason: keyword). RFC2328-SELF-3 has the strength "must": "However, if the received self-originated LSA is newer than the last instance that the router actually originated, the router must take special action." (`rfc2328.txt:7524-7526`).
- **Description** — A router finds its own network-LSA by the Link State ID, which is one of its interface addresses.
- **Checks** — core: RFC2328-SELF-3, SELF-4. Supporting: RFC2328-SELF-1, SELF-2, SELF-6, SELF-7.

## OSPFV2-F-ACKNOWLEDGEMENT

**A router acknowledges each new LSA, delayed, in a Link State Acknowledgment packet out the receiving interface — to AllSPFRouters from the Designated Router and the Backup Designated Router, to AllDRouters from the others — or directly to a neighbor for a duplicate; a received acknowledgment removes the LSA from the retransmission list.**

- **Sources** — RFC 2328 §13.5, §13.7, A.3.6.
- **Level** — mandatory (reason: keyword). RFC2328-LSACK-1 has the strength "must": "Each newly received LSA must be acknowledged." (`rfc2328.txt:7557`).
- **Description** — An LSA that the router floods back out the receiving interface needs no acknowledgment.
- **Checks** — core: RFC2328-LSACK-1, LSACK-4, LSACK-11, LSACK-12, LSACK-14, LSACK-16, LSACK-18, RACK-3. Supporting: RFC2328-LSACK-2, LSACK-3, LSACK-5, LSACK-6, LSACK-7, LSACK-8, LSACK-9, LSACK-10, LSACK-13, LSACK-15, LSACK-17, LSACK-19, RACK-1, RACK-2, RACK-4, LSAKF-1, LSAKF-2, LSAKF-3, LSAKF-5, LSAKF-6.

## OSPFV2-F-RETRANSMISSION

**A router keeps each LSA that it floods on the retransmission list of the adjacency, and sends it again directly to the neighbor every RxmtInterval until the neighbor acknowledges it.**

- **Sources** — RFC 2328 §13.6.
- **Level** — mandatory (reason: keyword). RFC2328-RXMT-8 has the strength "must": "Each LSA's LS age must be incremented by InfTransDelay (which must be > 0) when it is copied into the outgoing Link State Update packet (until the LS age field …" (`rfc2328.txt:7719-7722`).
- **Description** — A retransmission packet carries only as many LSAs as fit in one packet.
- **Checks** — core: RFC2328-RXMT-2, RXMT-3, RXMT-7, RXMT-8. Supporting: RFC2328-RXMT-1, RXMT-4, RXMT-5, RXMT-6, RXMT-9, RXMT-10.

## OSPFV2-F-SHORTEST-PATH

**Each router calculates the shortest-path tree of its area with itself as the root, from the Router-LSAs and Network-LSAs and then from the stub links, and takes from the tree the routes to the networks of the area, with their costs and next hops.**

- **Sources** — RFC 2328 §16, §16.1, §16.1.1.
- **Level** — mandatory (reason: keyword). RFC2328-SPF-33 has the strength "must": "(removing it from the candidate list in the process). Note that when there is a choice of vertices closest to the root, network vertices must be chosen before r…" (`rfc2328.txt:8183-8186`).
- **Description** — A link enters the tree only when the far end has a link back.
- **Checks** — core: RFC2328-SPF-2, SPF-25, SPF-27, SPF-30, SPF-33, SPF-38, SPF-43, SPF-44, SPF-47, SPF-51, SPF-56, SPF-57, SPF-59. Supporting: RFC2328-SPF-1, SPF-3, SPF-4, SPF-6, SPF-12, SPF-13, SPF-14, SPF-15, SPF-16, SPF-17, SPF-18, SPF-19, SPF-21, SPF-23, SPF-24, SPF-26, SPF-28, SPF-29, SPF-31, SPF-32, SPF-34, SPF-35, SPF-39, SPF-40, SPF-41, SPF-42, SPF-45, SPF-46, SPF-48, SPF-49, SPF-50, SPF-52, SPF-53, SPF-54, SPF-55, SPF-61, SPF-62.

## OSPFV2-F-NBMA-AND-POINT-TO-MULTIPOINT

**On an NBMA network and on a Point-to-MultiPoint network the router sends its Hello packets as unicasts to configured or found neighbors, and it describes a Point-to-MultiPoint interface in its Router-LSA with a host link of its own address and a link to each fully adjacent neighbor.**

- **Sources** — RFC 2328 §7.1, §9.3, §9.4, §9.5.1, §10, §12.4.1.4, §16.1.1.
- **Level** — mandatory (reason: keyword). RFC2328-HELLO-20 has the strength "must": "If the router is eligible to become Designated Router, it must periodically send Hello Packets to all neighbors that are also eligible. In addition, if the rout…" (`rfc2328.txt:3925-3927`).
- **Description** — An NBMA neighbor in state Down gets Hello packets every PollInterval.
- **Checks** — core: RFC2328-HELLO-20, HELLO-23, HELLO-24, DR-12, RLSA-46, RLSA-47. Supporting: RFC2328-ADJ-6, ADJ-7, ADJ-8, ADJ-9, ADJ-10, HELLO-15, HELLO-16, HELLO-17, HELLO-18, HELLO-19, HELLO-21, HELLO-22, HELLO-25, HELLO-26, IFACE-24, IFST-43, NBST-6, NBST-7, NBST-19, NBST-34, RHELLO-22, RLSA-45, SPF-58.

## OSPFV2-F-VIRTUAL-LINKS

**A virtual link joins two area border routers through a transit area, as an unnumbered point-to-point part of the backbone: its packets carry the Area ID of the backbone, and the router describes it as a link of type 4.**

- **Sources** — RFC 2328 §5, §6, §8.2, §9, §12.4.1.3, §16.1.
- **Level** — mandatory (reason: keyword). RFC2328-RECV-15 has the strength "must": "been sent over a virtual link. The receiving router must be an area border router, and the Router ID" (`rfc2328.txt:3068-3069`).
- **Description** — Virtual links are level 5 by the standards map: they need a second area.
- **Checks** — core: RFC2328-RECV-15, RECV-16, RECV-17, RLSA-44, SPF-36. Supporting: RFC2328-STRUCT-5, STRUCT-6, STRUCT-7, STRUCT-8, STRUCT-9, STRUCT-10, AREA-10, AREA-11, AREA-12, AREA-17, AREA-18, AREA-22, RECV-14, RECV-18, PKT-7, SEND-26, IFST-21, HELLO-14, NBST-46, SDD-2, DDF-7, ENC-5, FLOOD-54, ORIG-26, RLSA-9, RLSA-43, RLSAF-7, SPF-7, SPF-20, SPF-22, SPF-37, SPF-60.

## OSPFV2-F-AREAS-AND-EXTERNAL-ROUTES

**A router in several areas, or with routes from outside the AS, originates Summary-LSAs and AS-external-LSAs, sets the bits B and E in its Router-LSA, and calculates inter-area and external routes; a stub area carries no AS-external-LSAs.**

- **Sources** — RFC 2328 §3, §6, §12.1, §12.4, §13, §16.
- **Level** — mandatory (reason: keyword). RFC2328-ORIG-24 has the strength "must not (never)": "LSA (for this route) to be originated in each attached area (but NEVER for the backbone)." (`rfc2328.txt:6244-6245`).
- **Description** — More than one area and external routes are level 5 by the standards map.
- **Checks** — core: RFC2328-ORIG-24, ORIG-25, RLSA-8, SPF-8. Supporting: RFC2328-STRUCT-11, STRUCT-12, AREA-5, AREA-8, AREA-15, AREA-19, AREA-20, AREA-21, AREA-23, LSA-25, LSA-26, LSA-29, LSA-30, LSA-34, LSA-35, LSA-36, LSA-37, LSA-41, LSA-45, LSA-46, LSDB-7, ORIG-3, ORIG-4, ORIG-22, ORIG-23, ORIG-27, ORIG-28, ORIG-29, NBST-47, FLOOD-9, FLOOD-45, FLOOD-46, FLOOD-47, FLOOD-52, RLSA-6, RLSA-7, RLSAF-8, RLSAF-9, SELF-5, SPF-5, SPF-9, SPF-10, SPF-11.

## Coverage of the catalog entries

Every one of the 954 entries of the catalog is in exactly one feature above, as core or as supporting.' + (' The RFC 2328 entries that a feature names are those of the procedures that RFC 5340 keeps.' if proto == 'ospfv3' else '') + '
