# OSPFv3 — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `OSPFV3-F-*` · **Stands on:** [standards.md](standards.md), [rfc5340/catalog.md](../../standard/rfc5340/catalog.md), [rfc2328/catalog.md](../../standard/rfc2328/catalog.md)

Step 4 artifact of the standards test workflow. The catalog is flat, fine-grained, and per document. This document is the high-level view above it: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalog.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/ospfv3/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/ospfv3/conformance.md).

The feature list comes from the standard text only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/ospfv3/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

RFC 5340 writes its rules with the capital keywords of RFC 2119, but it keeps many procedures of RFC 2328, so the core statements of several features are entries of the RFC 2328 catalog; an ID with the prefix RFC2328 points there. The core statements of a feature are the rules that the feature cannot work without.

## Index

| ID | Feature |
| --- | --- |
| [OSPFV3-F-PACKET-HEADER](#ospfv3-f-packet-header) | Every OSPFv3 packet starts with a header of 16 octets: the version 3, the packet type, the packet length, the Router ID of the sender, the Area ID, the IPv6 upper-layer checksum with a pseudo-header, the Instance ID and a reserved octet. |
| [OSPFV3-F-ENCAPSULATION](#ospfv3-f-encapsulation) | The router sends OSPFv3 packets directly in IPv6 with the Next Header 89, from a link-local source address, to FF02::5, FF02::6 or the address of a neighbor, with the Hop Limit 1 on a multicast address. |
| [OSPFV3-F-RECEIVE-CHECKS](#ospfv3-f-receive-checks) | A router accepts a received packet only when its IPv6 destination and Next Header, its OSPF version, checksum, Area ID and Instance ID are right, and the sender is a known neighbor; it discards any other packet. |
| [OSPFV3-F-IPSEC-AUTHENTICATION](#ospfv3-f-ipsec-authentication) | OSPFv3 has no authentication of its own: it relies on the IP Authentication Header and the Encapsulating Security Payload, which the receiver verifies before OSPF sees the packet. |
| [OSPFV3-F-HELLO-PROTOCOL](#ospfv3-f-hello-protocol) | Each router sends Hello packets out each working interface, to FF02::5, with its Interface ID, Router Priority, Options, HelloInterval and RouterDeadInterval, the Router IDs of the Designated Router and the Backup Designated Router, and the Router IDs of the routers it heard from; a receiver identifies a neighbor by its Router ID. |
| [OSPFV3-F-INTERFACE-STATE-AND-DR-ELECTION](#ospfv3-f-interface-state-and-dr-election) | The interface states, events and state machine and the election of the Designated Router and the Backup Designated Router are those of RFC 2328 §9; OSPFv3 names the two routers by their Router IDs. |
| [OSPFV3-F-NEIGHBOR-AND-ADJACENCY](#ospfv3-f-neighbor-and-adjacency) | The neighbor states, events and state machine and the decision on an adjacency are those of RFC 2328 §10; the router records the Interface ID that the neighbor advertises in its Hello packets. |
| [OSPFV3-F-DATABASE-EXCHANGE](#ospfv3-f-database-exchange) | The routers exchange Database Description packets and Link State Request packets as RFC 2328 §10.6 to §10.9 say, with the OSPFv3 formats: a 24-bit Options field and 16-bit LS types. |
| [OSPFV3-F-OPTIONS](#ospfv3-f-options) | The 24-bit Options field of Hello packets, Database Description packets and LSAs carries the bits V6, E, x, N, R and DC; unknown bits are 0 on transmit and ignored on receipt. |
| [OSPFV3-F-LSA-HEADER](#ospfv3-f-lsa-header) | Every LSA starts with a header of 20 octets — LS age, a 16-bit LS type, Link State ID, Advertising Router, LS sequence number, LS checksum and length; the Link State ID has no addressing meaning, except in Network-LSAs and Link-LSAs. |
| [OSPFV3-F-FLOODING-SCOPE](#ospfv3-f-flooding-scope) | The U, S2 and S1 bits of the LS type give the handling of an unknown type and the flooding scope — link-local, area or AS; the router stores and floods each LSA by its scope, and an unknown LS type with the U bit 0 as a link-local one. |
| [OSPFV3-F-LSA-ORIGINATION](#ospfv3-f-lsa-origination) | A router originates a new instance of an LSA on the events of RFC 2328 §12.4 and on the events of OSPFv3: a change of an Interface ID, of a prefix of a link, or of the Link-LSAs that a Designated Router combines. |
| [OSPFV3-F-ROUTER-LSA](#ospfv3-f-router-lsa) | Each router originates Router-LSAs of LS type 0x2001 for its area, with a link description of 16 octets — Type, Metric, Interface ID, Neighbor Interface ID, Neighbor Router ID — for each interface with a full adjacency, and no address in them. |
| [OSPFV3-F-NETWORK-LSA](#ospfv3-f-network-lsa) | The Designated Router of a transit link originates a Network-LSA of LS type 0x2002, with its Interface ID as the Link State ID, the OR of the Options of the Link-LSAs, and the Router IDs of itself and the fully adjacent routers; it carries no network mask. |
| [OSPFV3-F-LINK-LSA](#ospfv3-f-link-lsa) | Each router originates a Link-LSA of LS type 0x0008 for each link with two or more routers, flooded on that link only, with its Interface ID as the Link State ID, its Router Priority, its Options, its link-local address and the IPv6 prefixes of the link. |
| [OSPFV3-F-PREFIX-REPRESENTATION](#ospfv3-f-prefix-representation) | An IPv6 prefix travels as PrefixLength, an 8-bit PrefixOptions field with the bits NU, LA, x, P and DN, and the Address Prefix in whole 32-bit words padded with zero bits. |
| [OSPFV3-F-INTRA-AREA-PREFIX-LSA](#ospfv3-f-intra-area-prefix-lsa) | The prefixes of a router and of a transit link travel in Intra-Area-Prefix-LSAs of LS type 0x2009, which refer to the Router-LSA or the Network-LSA that they belong to; the Designated Router copies the prefixes of the Link-LSAs of the link into one with the metric 0. |
| [OSPFV3-F-FLOODING](#ospfv3-f-flooding) | The flooding of OSPFv3 is that of RFC 2328 §13, with the flooding scope of the LS type: a router installs a new LSA in place of the old one, floods it to the eligible interfaces, and acknowledges it; a changed Router-LSA, Network-LSA, Intra-Area-Prefix-LSA or Link-LSA starts a new calculation of the routes. |
| [OSPFV3-F-SHORTEST-PATH](#ospfv3-f-shortest-path) | Each router calculates the shortest-path tree of its area as RFC 2328 §16.1 does, from the Router-LSAs and Network-LSAs, and then the routes to the prefixes of the Intra-Area-Prefix-LSAs, with the link-local address of the Link-LSA of a neighbor as the next hop. |
| [OSPFV3-F-VIRTUAL-LINKS](#ospfv3-f-virtual-links) | A virtual link joins two area border routers through a transit area: it uses a global IPv6 address of the router, its packets carry the Area ID 0, and the router describes it as a link of type 4. |
| [OSPFV3-F-AREAS-AND-EXTERNAL-ROUTES](#ospfv3-f-areas-and-external-routes) | A router in several areas, or with routes from outside the AS, floods LSAs with AS scope except into stub and NSSA areas, and calculates inter-area and external routes from Inter-Area-Prefix-LSAs, Inter-Area-Router-LSAs and AS-External-LSAs. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [OSPFV3-F-PACKET-HEADER](#ospfv3-f-packet-header) | mandatory | §4.2.1, A.3.1 | RFC5340-PROC-5, PROC-7, PROC-8, PROC-9, PROC-10, PROC-11, PKT-9, PKT-16 |
| [OSPFV3-F-ENCAPSULATION](#ospfv3-f-encapsulation) | mandatory | §4.1.2, §4.2.1, A.1 | RFC5340-PROC-1, STRUCT-18, ENC-7, ENC-8, ENC-10, ENC-12, ENC-13, ENC-15, PROC-13, RFC2328-SEND-19, SEND-20 |
| [OSPFV3-F-RECEIVE-CHECKS](#ospfv3-f-receive-checks) | mandatory | §4.1.2, §4.2.2, A.3.1 | RFC5340-PROC-30, PROC-31, PROC-34, PROC-35, PROC-36, PROC-43, PROC-47, PKT-15 |
| [OSPFV3-F-IPSEC-AUTHENTICATION](#ospfv3-f-ipsec-authentication) | mandatory | §4.1.2, §4.2.2 | RFC5340-PROC-32 |
| [OSPFV3-F-HELLO-PROTOCOL](#ospfv3-f-hello-protocol) | mandatory | §4.1.2, §4.2.1.1, §4.2.2.1, A.3.2 | RFC5340-PROC-16, PROC-17, PROC-18, PROC-19, PROC-51, HELLOF-6, HELLOF-12, HELLOF-16, RFC2328-HELLO-11, HELLO-13 |
| [OSPFV3-F-INTERFACE-STATE-AND-DR-ELECTION](#ospfv3-f-interface-state-and-dr-election) | mandatory | §4.1.2 | RFC5340-STRUCT-23, STRUCT-24, RFC2328-DR-5, DR-6, DR-7, DR-8, DR-9, IFST-10, IFST-45 |
| [OSPFV3-F-NEIGHBOR-AND-ADJACENCY](#ospfv3-f-neighbor-and-adjacency) | mandatory | §4.1.3 | RFC5340-STRUCT-26, STRUCT-31, STRUCT-32, RFC2328-NBST-39, NBST-51, ADJW-1, ADJW-2 |
| [OSPFV3-F-DATABASE-EXCHANGE](#ospfv3-f-database-exchange) | mandatory | §4.2.1.2, §4.2.2, A.3.3, A.3.4 | RFC5340-DDF-8, DDF-9, DDF-13, DDF-14, DDF-15, LSRF-5, LSRF-7, RFC2328-RDD-12, RDD-34, SDD-8 |
| [OSPFV3-F-OPTIONS](#ospfv3-f-options) | mandatory | §4.2.1.1, §4.2.1.2, §4.4.3.1, A.2 | RFC5340-PROC-20, OPT-2, OPT-3, ORIG-12, ORIG-16 |
| [OSPFV3-F-LSA-HEADER](#ospfv3-f-lsa-header) | mandatory | §4.4.1, A.4.2 | RFC5340-LSA-2, LSA-7, LSA-11, LSA-12, LSAH-5, LSAH-10, LSAH-12, LSAH-13, RFC2328-LSA-50, LSA-52, LSA-57 |
| [OSPFV3-F-FLOODING-SCOPE](#ospfv3-f-flooding-scope) | mandatory | §4.1, §4.4.2, §4.5.1, §4.5.2, A.4.2.1 | RFC5340-LSAH-18, LSAH-19, LSAH-20, FLOOD-3, FLOOD-11, FLOOD-12, FLOOD-16, FLOOD-17 |
| [OSPFV3-F-LSA-ORIGINATION](#ospfv3-f-lsa-origination) | mandatory | §4.4.3, §4.6 | RFC5340-ORIG-1, ORIG-3, ORIG-9, ORIG-10, RFC2328-ORIG-13 |
| [OSPFV3-F-ROUTER-LSA](#ospfv3-f-router-lsa) | mandatory | §4.4.3.2, A.4.3 | RFC5340-RLSA-1, RLSA-7, RLSA-8, RLSA-11, RLSA-12, RLSA-13, RLSA-14, RLSA-18, RLSAF-23, RLSAF-24, RLSAF-26 |
| [OSPFV3-F-NETWORK-LSA](#ospfv3-f-network-lsa) | mandatory | §4.4.3.3, A.4.4 | RFC5340-NLSA-1, NLSA-4, NLSA-6, NLSA-7, NLSA-9, NLSAF-9 |
| [OSPFV3-F-LINK-LSA](#ospfv3-f-link-lsa) | mandatory | §4.1.2, §4.4.3.8, A.4.9 | RFC5340-LINK-1, LINK-2, LINK-3, LINK-5, LINK-9, LINK-10, LINK-13, LINKF-11 |
| [OSPFV3-F-PREFIX-REPRESENTATION](#ospfv3-f-prefix-representation) | mandatory | A.4.1, A.4.1.1 | RFC5340-PFX-10, PFX-11, PFX-13, PFX-14, PFX-16 |
| [OSPFV3-F-INTRA-AREA-PREFIX-LSA](#ospfv3-f-intra-area-prefix-lsa) | mandatory | §4.4.3.9, A.4.10 | RFC5340-IAP-1, IAP-8, IAP-10, IAP-11, IAP-13, IAP-16, IAP-19, IAP-20, IAP-25, IAPF-7 |
| [OSPFV3-F-FLOODING](#ospfv3-f-flooding) | mandatory | §4.5, §4.5.1 to §4.5.3, A.3.5, A.3.6 | RFC5340-FLOOD-1, FLOOD-5, FLOOD-9, FLOOD-27, FLOOD-28, FLOOD-32, FLOOD-33, RFC2328-FLOOD-2, FLOOD-50, FLOOD-72, FLOOD-73, LSACK-1 |
| [OSPFV3-F-SHORTEST-PATH](#ospfv3-f-shortest-path) | mandatory | §4.3, §4.8, §4.8.1, §4.8.2 | RFC5340-SPF-2, SPF-4, SPF-7, SPF-13, SPF-16, SPF-21, SPF-23, SPF-24, SPF-27, SPF-31, RFC2328-SPF-27, SPF-30 |
| [OSPFV3-F-VIRTUAL-LINKS](#ospfv3-f-virtual-links) | mandatory | §4.1.2, §4.2.2, §4.4.3.2, §4.4.3.9, §4.8.1, A.1, A.3.3 | RFC5340-PROC-39, PROC-40, STRUCT-19 |
| [OSPFV3-F-AREAS-AND-EXTERNAL-ROUTES](#ospfv3-f-areas-and-external-routes) | mandatory | §4.1.1, §4.3, §4.4.4, §4.5.1, §4.5.2, §4.5.3, A.4.1.1, A.4.3 | RFC5340-FLOOD-6, FLOOD-15, FLOOD-31 |

## OSPFV3-F-PACKET-HEADER

**Every OSPFv3 packet starts with a header of 16 octets: the version 3, the packet type, the packet length, the Router ID of the sender, the Area ID, the IPv6 upper-layer checksum with a pseudo-header, the Instance ID and a reserved octet.**

- **Sources** — RFC 5340 §4.2.1, A.3.1.
- **Level** — mandatory (reason: only path). A.3.1 gives the one header that every OSPFv3 packet starts with, and §4.2.1 the values that the sender writes into it.
- **Description** — OSPFv3 has no authentication fields in its header.
- **Checks** — core: RFC5340-PROC-5, PROC-7, PROC-8, PROC-9, PROC-10, PROC-11, PKT-9, PKT-16. Supporting: RFC5340-PROC-3, PROC-4, PROC-6, PKT-1, PKT-2, PKT-3, PKT-4, PKT-5, PKT-6, PKT-7, PKT-10, PKT-11, PKT-12, PKT-13, PKT-17.

## OSPFV3-F-ENCAPSULATION

**The router sends OSPFv3 packets directly in IPv6 with the Next Header 89, from a link-local source address, to FF02::5, FF02::6 or the address of a neighbor, with the Hop Limit 1 on a multicast address.**

- **Sources** — RFC 5340 §4.1.2, §4.2.1, A.1.
- **Level** — mandatory (reason: keyword). RFC5340-ENC-13 has the strength "must": "This multicast address has been assigned the value FF02::6. Both the Designated Router and Backup Designated Router must be prepared to receive packets destined…" (`rfc5340.txt:3207-3209`).
- **Description** — The choice of the addresses follows RFC 2328 §8.1.
- **Checks** — core: RFC5340-PROC-1, STRUCT-18, ENC-7, ENC-8, ENC-10, ENC-12, ENC-13, ENC-15, PROC-13, RFC2328-SEND-19, SEND-20. Supporting: RFC5340-PROC-2, PROC-12, PROC-14, ENC-1, ENC-2, ENC-3, ENC-4, ENC-6, ENC-9, ENC-11, ENC-14, ENC-16, LSUF-4, LSUF-6, LSAKF-7.

## OSPFV3-F-RECEIVE-CHECKS

**A router accepts a received packet only when its IPv6 destination and Next Header, its OSPF version, checksum, Area ID and Instance ID are right, and the sender is a known neighbor; it discards any other packet.**

- **Sources** — RFC 5340 §4.1.2, §4.2.2, A.3.1.
- **Level** — mandatory (reason: keyword). RFC5340-PROC-30 has the strength "must": "The packet's IP destination address MUST be one of the IPv6 unicast addresses associated with the receiving interface (this includes link-local addresses), one …" (`rfc5340.txt:1071-1075`).
- **Description** — The IPv6 source address of a packet need not be in the subnet of the receiving link.
- **Checks** — core: RFC5340-PROC-30, PROC-31, PROC-34, PROC-35, PROC-36, PROC-43, PROC-47, PKT-15. Supporting: RFC5340-PROC-28, PROC-29, PROC-33, PROC-37, PROC-38, PROC-42, PROC-44, PROC-45, PROC-46, STRUCT-13, STRUCT-14, STRUCT-15, STRUCT-16, PKT-14.

## OSPFV3-F-IPSEC-AUTHENTICATION

**OSPFv3 has no authentication of its own: it relies on the IP Authentication Header and the Encapsulating Security Payload, which the receiver verifies before OSPF sees the packet.**

- **Sources** — RFC 5340 §4.1.2, §4.2.2.
- **Level** — mandatory (reason: keyword). RFC5340-PROC-32 has the strength "must": "Any encapsulating IP Authentication Headers (see [IPAUTH]) and the IP Encapsulating Security Payloads (see [IPESP]) MUST be processed and/or verified to ensure …" (`rfc5340.txt:1080-1084`).
- **Description** — The procedures are in RFC 4552, outside the in-scope set.
- **Checks** — core: RFC5340-PROC-32. Supporting: RFC5340-STRUCT-22.

## OSPFV3-F-HELLO-PROTOCOL

**Each router sends Hello packets out each working interface, to FF02::5, with its Interface ID, Router Priority, Options, HelloInterval and RouterDeadInterval, the Router IDs of the Designated Router and the Backup Designated Router, and the Router IDs of the routers it heard from; a receiver identifies a neighbor by its Router ID.**

- **Sources** — RFC 5340 §4.1.2, §4.2.1.1, §4.2.2.1, A.3.2.
- **Level** — mandatory (reason: keyword). RFC5340-PROC-16 has the strength "must": "Before the Hello packet is sent on an interface, the interface's Interface ID MUST be copied into the Hello packet." (`rfc5340.txt:998-999`).
- **Description** — The Hello packet of OSPFv3 has no Network Mask field.
- **Checks** — core: RFC5340-PROC-16, PROC-17, PROC-18, PROC-19, PROC-51, HELLOF-6, HELLOF-12, HELLOF-16, RFC2328-HELLO-11, HELLO-13. Supporting: RFC5340-STRUCT-8, STRUCT-9, STRUCT-10, PROC-15, PROC-24, PROC-50, PROC-52, PROC-53, PROC-54, HELLOF-1, HELLOF-2, HELLOF-3, HELLOF-4, HELLOF-5, HELLOF-7, HELLOF-8, HELLOF-9, HELLOF-10, HELLOF-11, HELLOF-13, HELLOF-14, HELLOF-15.

## OSPFV3-F-INTERFACE-STATE-AND-DR-ELECTION

**The interface states, events and state machine and the election of the Designated Router and the Backup Designated Router are those of RFC 2328 §9; OSPFv3 names the two routers by their Router IDs.**

- **Sources** — RFC 5340 §4.1.2.
- **Level** — mandatory (reason: only path). RFC 5340 §4.1.2 keeps the one interface state machine and election procedure of RFC 2328 §9.
- **Description** — Each interface has a single metric, its output cost.
- **Checks** — core: RFC5340-STRUCT-23, STRUCT-24, RFC2328-DR-5, DR-6, DR-7, DR-8, DR-9, IFST-10, IFST-45. Supporting: RFC5340-STRUCT-21, STRUCT-29, STRUCT-30.

## OSPFV3-F-NEIGHBOR-AND-ADJACENCY

**The neighbor states, events and state machine and the decision on an adjacency are those of RFC 2328 §10; the router records the Interface ID that the neighbor advertises in its Hello packets.**

- **Sources** — RFC 5340 §4.1.3.
- **Level** — mandatory (reason: keyword). RFC5340-STRUCT-26 has the strength "must": "Neighbor's Interface ID The Interface ID that the neighbor advertises in its Hello packets must be recorded in the neighbor structure. The router will include t…" (`rfc5340.txt:888-891`).
- **Description** — The Neighbor IP address is the link-local IPv6 source address of the packets of the neighbor.
- **Checks** — core: RFC5340-STRUCT-26, STRUCT-31, STRUCT-32, RFC2328-NBST-39, NBST-51, ADJW-1, ADJW-2. Supporting: RFC5340-STRUCT-25, STRUCT-28.

## OSPFV3-F-DATABASE-EXCHANGE

**The routers exchange Database Description packets and Link State Request packets as RFC 2328 §10.6 to §10.9 say, with the OSPFv3 formats: a 24-bit Options field and 16-bit LS types.**

- **Sources** — RFC 5340 §4.2.1.2, §4.2.2, A.3.3, A.3.4.
- **Level** — mandatory (reason: keyword). RFC2328-RDD-34 has the strength "must": "The slave must send a Database Description Packet in reply." (`rfc2328.txt:5079`).
- **Description** — An LSA of unknown LS type with an acceptable flooding scope is processed as a known one.
- **Checks** — core: RFC5340-DDF-8, DDF-9, DDF-13, DDF-14, DDF-15, LSRF-5, LSRF-7, RFC2328-RDD-12, RDD-34, SDD-8. Supporting: RFC5340-PROC-25, PROC-48, PROC-49, DDF-1, DDF-2, DDF-3, DDF-4, DDF-5, DDF-6, DDF-7, DDF-10, DDF-11, DDF-16, DDF-17, DDF-18, DDF-19, LSRF-1, LSRF-2, LSRF-3, LSRF-4, LSRF-6, LSRF-8, LSRF-9, LSRF-10.

## OSPFV3-F-OPTIONS

**The 24-bit Options field of Hello packets, Database Description packets and LSAs carries the bits V6, E, x, N, R and DC; unknown bits are 0 on transmit and ignored on receipt.**

- **Sources** — RFC 5340 §4.2.1.1, §4.2.1.2, §4.4.3.1, A.2.
- **Level** — mandatory (reason: keyword). RFC5340-PROC-20 has the strength "must": "The Options field within Hello packets has moved around, getting larger in the process. More Options bits are now possible. Those that MUST be set correctly in …" (`rfc5340.txt:1019-1023`).
- **Description** — A router with the V6-bit clear is left out of the IPv6 routing calculation.
- **Checks** — core: RFC5340-PROC-20, OPT-2, OPT-3, ORIG-12, ORIG-16. Supporting: RFC5340-PROC-21, PROC-22, PROC-23, PROC-26, PROC-27, OPT-1, OPT-4, OPT-5, OPT-6, OPT-7, OPT-8, OPT-9, OPT-10, OPT-11, ORIG-13, ORIG-14, ORIG-15, ORIG-17, ORIG-18, ORIG-19.

## OSPFV3-F-LSA-HEADER

**Every LSA starts with a header of 20 octets — LS age, a 16-bit LS type, Link State ID, Advertising Router, LS sequence number, LS checksum and length; the Link State ID has no addressing meaning, except in Network-LSAs and Link-LSAs.**

- **Sources** — RFC 5340 §4.4.1, A.4.2.
- **Level** — mandatory (reason: only path). A.4.2 gives the one header that every LSA starts with.
- **Description** — The LSA header has no Options field; the Options are in the bodies of the LSAs that need them.
- **Checks** — core: RFC5340-LSA-2, LSA-7, LSA-11, LSA-12, LSAH-5, LSAH-10, LSAH-12, LSAH-13, RFC2328-LSA-50, LSA-52, LSA-57. Supporting: RFC5340-STRUCT-1, LSA-1, LSA-3, LSA-4, LSA-5, LSA-6, LSA-8, LSA-9, LSA-10, LSA-13, LSA-14, LSAH-1, LSAH-2, LSAH-3, LSAH-4, LSAH-6, LSAH-7, LSAH-8, LSAH-9, LSAH-11, LSAH-24, LSAH-25, LSAH-26, LSAH-27, LSAH-28, LSAH-29, LSAH-30, LSAH-31, LSAH-32, PFX-1, PFX-2, PFX-3, PFX-4, PFX-5, PFX-6, PFX-7, PFX-8.

## OSPFV3-F-FLOODING-SCOPE

**The U, S2 and S1 bits of the LS type give the handling of an unknown type and the flooding scope — link-local, area or AS; the router stores and floods each LSA by its scope, and an unknown LS type with the U bit 0 as a link-local one.**

- **Sources** — RFC 5340 §4.1, §4.4.2, §4.5.1, §4.5.2, A.4.2.1.
- **Level** — mandatory (reason: keyword). RFC5340-FLOOD-3 has the strength "must": "However, the addition of flooding scope and unknown LSA type handling (see Appendix A.4.2.1) has caused some changes in the OSPF flooding algorithm: the recepti…" (`rfc5340.txt:2224-2228`).
- **Description** — An LSA with the reserved scope is discarded.
- **Checks** — core: RFC5340-LSAH-18, LSAH-19, LSAH-20, FLOOD-3, FLOOD-11, FLOOD-12, FLOOD-16, FLOOD-17. Supporting: RFC5340-STRUCT-2, STRUCT-3, STRUCT-4, STRUCT-5, STRUCT-6, STRUCT-17, LSA-15, LSA-16, LSA-17, LSA-18, LSAH-14, LSAH-15, LSAH-16, LSAH-17, LSAH-21, LSAH-22, LSAH-23, FLOOD-7, FLOOD-10, FLOOD-13, FLOOD-14, FLOOD-18, FLOOD-19, FLOOD-20, FLOOD-21, FLOOD-22, FLOOD-23, FLOOD-24, FLOOD-25, FLOOD-26, FUT-1, FUT-2.

## OSPFV3-F-LSA-ORIGINATION

**A router originates a new instance of an LSA on the events of RFC 2328 §12.4 and on the events of OSPFv3: a change of an Interface ID, of a prefix of a link, or of the Link-LSAs that a Designated Router combines.**

- **Sources** — RFC 5340 §4.4.3, §4.6.
- **Level** — mandatory (reason: keyword). RFC2328-ORIG-13 has the strength "must not (may not)": "originated. However, two instances of the same LSA may not be originated within the time period MinLSInterval. This may" (`rfc2328.txt:6206-6207`).
- **Description** — An LSA is self-originated when its Advertising Router is the Router ID of the router.
- **Checks** — core: RFC5340-ORIG-1, ORIG-3, ORIG-9, ORIG-10, RFC2328-ORIG-13. Supporting: RFC5340-ORIG-2, ORIG-4, ORIG-5, ORIG-6, ORIG-7, ORIG-8, ORIG-11, SELF-1.

## OSPFV3-F-ROUTER-LSA

**Each router originates Router-LSAs of LS type 0x2001 for its area, with a link description of 16 octets — Type, Metric, Interface ID, Neighbor Interface ID, Neighbor Router ID — for each interface with a full adjacency, and no address in them.**

- **Sources** — RFC 5340 §4.4.3.2, A.4.3.
- **Level** — mandatory (reason: only path). §4.4.3.2 gives the one LSA that describes the interfaces of a router to an area.
- **Description** — A stub network is not in a Router-LSA; its prefixes are in an Intra-Area-Prefix-LSA.
- **Checks** — core: RFC5340-RLSA-1, RLSA-7, RLSA-8, RLSA-11, RLSA-12, RLSA-13, RLSA-14, RLSA-18, RLSAF-23, RLSAF-24, RLSAF-26. Supporting: RFC5340-STRUCT-27, RLSA-2, RLSA-3, RLSA-4, RLSA-5, RLSA-6, RLSA-9, RLSA-10, RLSA-17, RLSAF-1, RLSAF-2, RLSAF-3, RLSAF-4, RLSAF-5, RLSAF-6, RLSAF-7, RLSAF-8, RLSAF-9, RLSAF-11, RLSAF-12, RLSAF-13, RLSAF-15, RLSAF-16, RLSAF-17, RLSAF-18, RLSAF-19, RLSAF-20, RLSAF-22, RLSAF-25, RLSAF-27, RLSAF-28.

## OSPFV3-F-NETWORK-LSA

**The Designated Router of a transit link originates a Network-LSA of LS type 0x2002, with its Interface ID as the Link State ID, the OR of the Options of the Link-LSAs, and the Router IDs of itself and the fully adjacent routers; it carries no network mask.**

- **Sources** — RFC 5340 §4.4.3.3, A.4.4.
- **Level** — mandatory (reason: only path). §4.4.3.3 gives the one LSA that describes a transit link and its routers.
- **Description** — The prefixes of the link are in an Intra-Area-Prefix-LSA that refers to the Network-LSA.
- **Checks** — core: RFC5340-NLSA-1, NLSA-4, NLSA-6, NLSA-7, NLSA-9, NLSAF-9. Supporting: RFC5340-STRUCT-11, NLSA-2, NLSA-3, NLSA-5, NLSA-8, NLSAF-1, NLSAF-2, NLSAF-3, NLSAF-4, NLSAF-5, NLSAF-6, NLSAF-7, NLSAF-8, NLSAF-10.

## OSPFV3-F-LINK-LSA

**Each router originates a Link-LSA of LS type 0x0008 for each link with two or more routers, flooded on that link only, with its Interface ID as the Link State ID, its Router Priority, its Options, its link-local address and the IPv6 prefixes of the link.**

- **Sources** — RFC 5340 §4.1.2, §4.4.3.8, A.4.9.
- **Level** — mandatory (reason: only path). §4.4.3.8 gives the one way in which a router tells the other routers of a link its link-local address and the prefixes of the link.
- **Description** — A Link-LSA is not originated for a virtual link.
- **Checks** — core: RFC5340-LINK-1, LINK-2, LINK-3, LINK-5, LINK-9, LINK-10, LINK-13, LINKF-11. Supporting: RFC5340-STRUCT-20, LINK-6, LINK-7, LINK-8, LINK-11, LINK-12, LINK-14, LINKF-1, LINKF-2, LINKF-3, LINKF-4, LINKF-5, LINKF-6, LINKF-7, LINKF-8, LINKF-9, LINKF-10, LINKF-12, LINKF-13, LINKF-14.

## OSPFV3-F-PREFIX-REPRESENTATION

**An IPv6 prefix travels as PrefixLength, an 8-bit PrefixOptions field with the bits NU, LA, x, P and DN, and the Address Prefix in whole 32-bit words padded with zero bits.**

- **Sources** — RFC 5340 A.4.1, A.4.1.1.
- **Level** — mandatory (reason: only path). A.4.1 gives the one representation of a prefix in every LSA that carries one.
- **Description** — A prefix with the NU-bit set is left out of the unicast calculation.
- **Checks** — core: RFC5340-PFX-10, PFX-11, PFX-13, PFX-14, PFX-16. Supporting: RFC5340-PFX-9, PFX-12, PFX-15, PFX-17, PFX-18, PFX-19, PFX-20.

## OSPFV3-F-INTRA-AREA-PREFIX-LSA

**The prefixes of a router and of a transit link travel in Intra-Area-Prefix-LSAs of LS type 0x2009, which refer to the Router-LSA or the Network-LSA that they belong to; the Designated Router copies the prefixes of the Link-LSAs of the link into one with the metric 0.**

- **Sources** — RFC 5340 §4.4.3.9, A.4.10.
- **Level** — mandatory (reason: only path). §4.4.3.9 gives the one LSA that carries the prefixes of the area.
- **Description** — A Designated Router alone on its link advertises the prefixes of the link as its own.
- **Checks** — core: RFC5340-IAP-1, IAP-8, IAP-10, IAP-11, IAP-13, IAP-16, IAP-19, IAP-20, IAP-25, IAPF-7. Supporting: RFC5340-IAP-2, IAP-3, IAP-4, IAP-5, IAP-6, IAP-7, IAP-9, IAP-12, IAP-14, IAP-15, IAP-17, IAP-18, IAP-21, IAP-22, IAP-23, IAP-24, IAP-26, IAP-28, IAP-29, IAP-30, IAP-31, IAP-32, IAP-33, IAPF-1, IAPF-2, IAPF-3, IAPF-4, IAPF-5, IAPF-6, IAPF-8, IAPF-9, IAPF-10, IAPF-11, IAPF-12.

## OSPFV3-F-FLOODING

**The flooding of OSPFv3 is that of RFC 2328 §13, with the flooding scope of the LS type: a router installs a new LSA in place of the old one, floods it to the eligible interfaces, and acknowledges it; a changed Router-LSA, Network-LSA, Intra-Area-Prefix-LSA or Link-LSA starts a new calculation of the routes.**

- **Sources** — RFC 5340 §4.5, §4.5.1 to §4.5.3, A.3.5, A.3.6.
- **Level** — mandatory (reason: keyword). RFC5340-FLOOD-27 has the strength "must": "When storing the LSA into the link-state database, a check must be made to see whether the LSA's contents have changed. Changes in contents are indicated exactl…" (`rfc5340.txt:2376-2378`).
- **Description** — The acknowledgment and the retransmission are those of RFC 2328 §13.5 to §13.7.
- **Checks** — core: RFC5340-FLOOD-1, FLOOD-5, FLOOD-9, FLOOD-27, FLOOD-28, FLOOD-32, FLOOD-33, RFC2328-FLOOD-2, FLOOD-50, FLOOD-72, FLOOD-73, LSACK-1. Supporting: RFC5340-FLOOD-2, FLOOD-4, FLOOD-8, LSUF-1, LSUF-2, LSUF-3, LSUF-5, LSUF-7, LSUF-8, LSUF-9, LSAKF-1, LSAKF-2, LSAKF-3, LSAKF-4, LSAKF-5, LSAKF-6, LSAKF-8, LSAKF-9.

## OSPFV3-F-SHORTEST-PATH

**Each router calculates the shortest-path tree of its area as RFC 2328 §16.1 does, from the Router-LSAs and Network-LSAs, and then the routes to the prefixes of the Intra-Area-Prefix-LSAs, with the link-local address of the Link-LSA of a neighbor as the next hop.**

- **Sources** — RFC 5340 §4.3, §4.8, §4.8.1, §4.8.2.
- **Level** — mandatory (reason: keyword). RFC5340-SPF-4 has the strength "must": "o In IPv6, a router can originate multiple router-LSAs, distinguished by Link State ID, within a single area. These router-LSAs MUST be treated as a single aggr…" (`rfc5340.txt:2474-2477`).
- **Description** — The Router-LSAs of one router are one aggregate in the calculation.
- **Checks** — core: RFC5340-SPF-2, SPF-4, SPF-7, SPF-13, SPF-16, SPF-21, SPF-23, SPF-24, SPF-27, SPF-31, RFC2328-SPF-27, SPF-30. Supporting: RFC5340-RT-1, RT-2, RT-3, RT-4, RT-7, RT-8, RT-9, RT-10, RT-11, SPF-1, SPF-3, SPF-5, SPF-6, SPF-8, SPF-9, SPF-10, SPF-11, SPF-12, SPF-14, SPF-15, SPF-17, SPF-18, SPF-20, SPF-22, SPF-25, SPF-26, SPF-28, SPF-29, SPF-30.

## OSPFV3-F-VIRTUAL-LINKS

**A virtual link joins two area border routers through a transit area: it uses a global IPv6 address of the router, its packets carry the Area ID 0, and the router describes it as a link of type 4.**

- **Sources** — RFC 5340 §4.1.2, §4.2.2, §4.4.3.2, §4.4.3.9, §4.8.1, A.1, A.3.3.
- **Level** — mandatory (reason: keyword). RFC5340-PROC-39 has the strength "must": "2. Match the backbone area and other criteria for a configured virtual link. The receiving router must be an ABR (Area Border Router) and the Router ID specifie…" (`rfc5340.txt:1108-1112`).
- **Description** — Virtual links are level 5 by the standards map: they need a second area.
- **Checks** — core: RFC5340-PROC-39, PROC-40, STRUCT-19. Supporting: RFC5340-STRUCT-12, PROC-41, PKT-8, RLSA-15, RLSA-16, RLSAF-10, RLSAF-21, IAP-27, SPF-19, RT-6, ENC-5, DDF-12, LINK-4.

## OSPFV3-F-AREAS-AND-EXTERNAL-ROUTES

**A router in several areas, or with routes from outside the AS, floods LSAs with AS scope except into stub and NSSA areas, and calculates inter-area and external routes from Inter-Area-Prefix-LSAs, Inter-Area-Router-LSAs and AS-External-LSAs.**

- **Sources** — RFC 5340 §4.1.1, §4.3, §4.4.4, §4.5.1, §4.5.2, §4.5.3, A.4.1.1, A.4.3.
- **Level** — mandatory (reason: keyword). RFC5340-FLOOD-31 has the strength "must": "AS-external-LSAs and NSSA-LSAs The best route to the destination described by the AS-external-LSA or NSSA-LSA must be recalculated (see Section 16.6 in [OSPFV2]…" (`rfc5340.txt:2392-2395`).
- **Description** — More than one area, NSSA areas and external routes are level 5 by the standards map.
- **Checks** — core: RFC5340-FLOOD-6, FLOOD-15, FLOOD-31. Supporting: RFC5340-STRUCT-7, FLOOD-29, FLOOD-30, PFX-21, PFX-22, RLSAF-14, RT-5, FUT-3.

## Coverage of the catalog entries

Every one of the 501 entries of the catalog is in exactly one feature above, as core or as supporting.' + (' The RFC 2328 entries that a feature names are those of the procedures that RFC 5340 keeps.' if proto == 'ospfv3' else '') + '
