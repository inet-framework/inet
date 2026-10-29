# RFC 5340 (OSPF for IPv6) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC5340-*` · **Stands on:** [ospfv3/standards.md](../../protocol/ospfv3/standards.md), [rfc2328/catalog.md](../rfc2328/catalog.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 5340, OSPF for IPv6, of July 2008, the base document of OSPFv3. RFC 5340 keeps many procedures of RFC 2328 unchanged; where it says so, an entry here records the reuse, and the statements of the procedure are in the [catalog of RFC 2328](../rfc2328/catalog.md). The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc5340.txt`](../../../../../../standards/RFC/rfc5340.txt) — OSPF for IPv6, July 2008. Downloaded 2026-09-23 from <https://www.rfc-editor.org/rfc/rfc5340.txt>.

The family of documents and the in-scope set are in [`ospfv3/standards.md`](../../protocol/ospfv3/standards.md). The features these statements build are in [`ospfv3/features.md`](../../protocol/ospfv3/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`ospfv3/coverage.md`](../../model/ospfv3/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc5340.txt:1071-1073` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §4.1 to §4.1.3, §4.2 to §4.2.2.1, §4.3 and §4.3.1, §4.4.1 to §4.4.3.3, §4.4.3.8, §4.4.3.9 and §4.4.4, §4.5 to §4.6, §4.8 to §4.8.2, and Appendix A.1 to A.4.4, A.4.9 and A.4.10. Three agents drafted the entries in three line ranges, and the drafts were merged; the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC5340-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the word the document uses. RFC 5340 uses the keywords of RFC 2119 in capitals; the entry records `must`, `must not`, `should`, `should not` or `may` for them (`must` for REQUIRED and SHALL, `should` for RECOMMENDED), and `description` for a normative sentence with no keyword. A lower-case "must" or "should" is recorded as written. A sentence that keeps a procedure of RFC 2328 is an entry of strength `description` that names the clause.
- **Class** — how a test can observe the statement: `wire`, `end-to-end`, `error-signal`, `internal` or `encoding`, as in the [catalog of RFC 2328](../rfc2328/catalog.md#how-to-read-an-entry).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC5340-STRUCT-1](#rfc5340-struct-1) | The top-level data structures of OSPF for IPv6 are those of OSPFv2, with the changes of this section. |
| [RFC5340-STRUCT-2](#rfc5340-struct-2) | The top-level data structure holds all LSAs of known LS type that have AS flooding scope. |
| [RFC5340-STRUCT-3](#rfc5340-struct-3) | The top-level data structure also holds an LSA of unknown LS type with the U-bit set to 1 and AS flooding scope. |
| [RFC5340-STRUCT-4](#rfc5340-struct-4) | The IPv6 area data structure holds all elements of the IPv4 area data structure. |
| [RFC5340-STRUCT-5](#rfc5340-struct-5) | The area data structure holds all LSAs of known type with area flooding scope: router-, network-, inter-area-prefix-, inter-area-router- and intra-area-prefix-LSAs. |
| [RFC5340-STRUCT-6](#rfc5340-struct-6) | The area data structure also holds an LSA of unknown LS type with the U-bit set to 1 and area scope. |
| [RFC5340-STRUCT-7](#rfc5340-struct-7) | The data structure of an NSSA area also holds NSSA-LSAs. |
| [RFC5340-STRUCT-8](#rfc5340-struct-8) | Every interface has an Interface ID that identifies the interface within the router. |
| [RFC5340-STRUCT-9](#rfc5340-struct-9) | An implementation may use the MIB-II IfIndex of the interface as its Interface ID. |
| [RFC5340-STRUCT-10](#rfc5340-struct-10) | The Interface ID appears in the Hello packets of the interface, in the Link-LSA for the link and in the Router-LSA for the area. |
| [RFC5340-STRUCT-11](#rfc5340-struct-11) | The Interface ID is the Link State ID of the Network-LSA that the router originates when it is the Designated Router. |
| [RFC5340-STRUCT-12](#rfc5340-struct-12) | The Interface ID of a virtual link is independent of the Interface ID of the outgoing interface in the transit area. |
| [RFC5340-STRUCT-13](#rfc5340-struct-13) | Every interface has an Instance ID. |
| [RFC5340-STRUCT-14](#rfc5340-struct-14) | The Instance ID of an interface defaults to 0. |
| [RFC5340-STRUCT-15](#rfc5340-struct-15) | A non-zero Instance ID is only needed on links with several separate communities of OSPF routers. |
| [RFC5340-STRUCT-16](#rfc5340-struct-16) | The OSPF transmit and receive processing keeps routers with different Instance IDs on one link separate. |
| [RFC5340-STRUCT-17](#rfc5340-struct-17) | All LSAs with link-local scope that the router originates or floods on a link belong to the interface structure of that link. |
| [RFC5340-STRUCT-18](#rfc5340-struct-18) | The source address of OSPF packets on an interface is almost always a link-local address. |
| [RFC5340-STRUCT-19](#rfc5340-struct-19) | A virtual link must use a global IPv6 address of the router as its IP interface address. |
| [RFC5340-STRUCT-20](#rfc5340-struct-20) | A router advertises the list of link prefixes of a link in Link-LSAs, for the Designated Router to advertise in Intra-Area-Prefix-LSAs. |
| [RFC5340-STRUCT-21](#rfc5340-struct-21) | Each interface has a single metric, the cost of sending packets on the interface. |
| [RFC5340-STRUCT-22](#rfc5340-struct-22) | OSPF for IPv6 relies on the IP Authentication Header and the IP Encapsulating Security Payload, so an interface has no AuType and no authentication key. |
| [RFC5340-STRUCT-23](#rfc5340-struct-23) | The interface states, events and the interface state machine are those of RFC 2328 sections 9.1, 9.2 and 9.3. |
| [RFC5340-STRUCT-24](#rfc5340-struct-24) | The election of the Designated Router and the Backup Designated Router is that of RFC 2328 section 9.4. |
| [RFC5340-STRUCT-25](#rfc5340-struct-25) | The neighbor structure collects the information for an adjacency, and each neighbor structure is bound to a single OSPF interface. |
| [RFC5340-STRUCT-26](#rfc5340-struct-26) | The router records the Interface ID that the neighbor advertises in its Hello packets. |
| [RFC5340-STRUCT-27](#rfc5340-struct-27) | The router includes the Interface ID of the neighbor in its Router-LSA for a point-to-point link, a point-to-multipoint link, or a network where the neighbor is the Designated Router. |
| [RFC5340-STRUCT-28](#rfc5340-struct-28) | The Neighbor IP address is the IPv6 source address of the OSPF packets of the neighbor, a link-local address on all links except virtual links. |
| [RFC5340-STRUCT-29](#rfc5340-struct-29) | The neighbor structure records the Designated Router of the neighbor as a Router ID. |
| [RFC5340-STRUCT-30](#rfc5340-struct-30) | The neighbor structure records the Backup Designated Router of the neighbor as a Router ID. |
| [RFC5340-STRUCT-31](#rfc5340-struct-31) | The neighbor states, events and the neighbor state machine are those of RFC 2328 sections 10.1, 10.2 and 10.3. |
| [RFC5340-STRUCT-32](#rfc5340-struct-32) | The decision which adjacencies to form is that of RFC 2328 section 10.4. |
| [RFC5340-PROC-1](#rfc5340-proc-1) | An OSPF for IPv6 packet travels in IPv6 headers, and the Next Header field of the encapsulating header is 89. |
| [RFC5340-PROC-2](#rfc5340-proc-2) | The router sends OSPF packets along adjacencies only, except Hello packets. |
| [RFC5340-PROC-3](#rfc5340-proc-3) | The OSPF packet types and their functions are the same for IPv4 and IPv6, and the Type field of the OSPF packet header encodes them. |
| [RFC5340-PROC-4](#rfc5340-proc-4) | The router fills in the fields of the OSPF for IPv6 packet header as listed below when it sends a packet. |
| [RFC5340-PROC-5](#rfc5340-proc-5) | The Version field of a packet is set to 3. |
| [RFC5340-PROC-6](#rfc5340-proc-6) | The Type field holds the type of the OSPF packet. |
| [RFC5340-PROC-7](#rfc5340-proc-7) | The Packet length field holds the length of the whole OSPF packet in bytes, with the header. |
| [RFC5340-PROC-8](#rfc5340-proc-8) | The Router ID field holds the Router ID of the router that sends the packet. |
| [RFC5340-PROC-9](#rfc5340-proc-9) | The Area ID field holds the area of the interface on which the router sends the packet. |
| [RFC5340-PROC-10](#rfc5340-proc-10) | The Instance ID field holds the Instance ID of the interface on which the router sends the packet. |
| [RFC5340-PROC-11](#rfc5340-proc-11) | The Checksum field holds the IPv6 upper-layer checksum over the whole OSPF packet and the IPv6 pseudo-header. |
| [RFC5340-PROC-12](#rfc5340-proc-12) | The router chooses the IPv6 source and destination addresses of OSPF packets as RFC 2328 section 8.1 says for IPv4. |
| [RFC5340-PROC-13](#rfc5340-proc-13) | The IPv6 destination address is AllSPFRouters, AllDRouters, or the Neighbor IP address of the other end of the adjacency. |
| [RFC5340-PROC-14](#rfc5340-proc-14) | The sending of Link State Request and Link State Acknowledgment packets is as in RFC 2328 sections 10.9 and 13.5. |
| [RFC5340-PROC-15](#rfc5340-proc-15) | The sending of Hello packets follows RFC 2328 section 9.5, with the changes below. |
| [RFC5340-PROC-16](#rfc5340-proc-16) | The router copies the Interface ID of the interface into the Hello packet before it sends the packet. |
| [RFC5340-PROC-17](#rfc5340-proc-17) | The Hello packet has no Network Mask field. |
| [RFC5340-PROC-18](#rfc5340-proc-18) | A Hello packet names the Designated Router and the Backup Designated Router by Router ID. |
| [RFC5340-PROC-19](#rfc5340-proc-19) | The router sets the Designated Router or Backup Designated Router field to 0.0.0.0 when none is chosen. |
| [RFC5340-PROC-20](#rfc5340-proc-20) | The Options bits of a Hello packet that must be set correctly: the E-bit is set if and only if the interface attaches to a regular area. |
| [RFC5340-PROC-21](#rfc5340-proc-21) | The N-bit of a Hello packet is set if and only if the interface attaches to an NSSA area. |
| [RFC5340-PROC-22](#rfc5340-proc-22) | The DC-bit of a Hello packet is set if and only if the router wants to suppress future Hello packets on the interface. |
| [RFC5340-PROC-23](#rfc5340-proc-23) | The router clears the unrecognized bits of the Options field of a Hello packet. |
| [RFC5340-PROC-24](#rfc5340-proc-24) | The sending of Hello packets on NBMA networks is the same as in RFC 2328 section 9.5.1. |
| [RFC5340-PROC-25](#rfc5340-proc-25) | The sending of Database Description packets follows RFC 2328 section 10.8, with the change below. |
| [RFC5340-PROC-26](#rfc5340-proc-26) | The DC-bit of a Database Description packet is set if and only if the router wants to suppress Hello packets on the interface. |
| [RFC5340-PROC-27](#rfc5340-proc-27) | The router clears the unrecognized bits of the Options field of a Database Description packet. |
| [RFC5340-PROC-28](#rfc5340-proc-28) | The router marks a received OSPF packet with the interface on which it arrived. |
| [RFC5340-PROC-29](#rfc5340-proc-29) | The router performs the tests on the encapsulating IPv6 headers before it passes the packet to OSPF. |
| [RFC5340-PROC-30](#rfc5340-proc-30) | The IP destination address of the packet must be a unicast address of the receiving interface, AllSPFRouters, AllDRouters, or a global address for virtual links. |
| [RFC5340-PROC-31](#rfc5340-proc-31) | The Next Header field of the encapsulating IPv6 header must specify OSPF, value 89. |
| [RFC5340-PROC-32](#rfc5340-proc-32) | The router processes and verifies all encapsulating IP Authentication Headers and IP Encapsulating Security Payloads. |
| [RFC5340-PROC-33](#rfc5340-proc-33) | The fields of the OSPF packet header must match those configured for the receiving interface, or the router discards the packet. |
| [RFC5340-PROC-34](#rfc5340-proc-34) | The version number field must specify version 3. |
| [RFC5340-PROC-35](#rfc5340-proc-35) | The router verifies the IPv6 upper-layer checksum over the whole OSPF packet and the pseudo-header. |
| [RFC5340-PROC-36](#rfc5340-proc-36) | The router verifies the Area ID and the Instance ID in the header, and discards the packet if both cases below fail. |
| [RFC5340-PROC-37](#rfc5340-proc-37) | Case 1: the Area ID and Instance ID match one Area ID and Interface Instance ID of the receiving link. |
| [RFC5340-PROC-38](#rfc5340-proc-38) | The IPv6 source address of a packet need not lie in the same subnet as the receiving link. |
| [RFC5340-PROC-39](#rfc5340-proc-39) | Case 2: the receiving router is an ABR and the Router ID in the packet is the other end of a configured virtual link. |
| [RFC5340-PROC-40](#rfc5340-proc-40) | Case 2 also needs an OSPFv3 interface in the transit area of the virtual link, and the Instance ID must match that of the virtual link. |
| [RFC5340-PROC-41](#rfc5340-proc-41) | If all checks of case 2 succeed, the router accepts the packet and associates it with the virtual link and the backbone area. |
| [RFC5340-PROC-42](#rfc5340-proc-42) | The router does not process locally originated packets, except for multiple interfaces attached to the same link. |
| [RFC5340-PROC-43](#rfc5340-proc-43) | The router accepts a packet to AllDRouters only if the receiving interface is in state DR or Backup. |
| [RFC5340-PROC-44](#rfc5340-proc-44) | A Hello packet goes to the Hello packet processing of section 4.2.2.1. |
| [RFC5340-PROC-45](#rfc5340-proc-45) | The router sends and receives all other packet types only on adjacencies, so a neighbor of the router must send them. |
| [RFC5340-PROC-46](#rfc5340-proc-46) | The router identifies the neighbor by the Router ID in the OSPF header of the packet. |
| [RFC5340-PROC-47](#rfc5340-proc-47) | The router discards a packet that matches no active neighbor. |
| [RFC5340-PROC-48](#rfc5340-proc-48) | The receive processing of Database Description, Link State Request and Link State Acknowledgment packets follows RFC 2328 sections 10.6, 10.7 and 13.7, with the exception below. |
| [RFC5340-PROC-49](#rfc5340-proc-49) | The router processes an LSA with unknown LS type and acceptable flooding scope in a Database Description packet like an LSA of known type. |
| [RFC5340-PROC-50](#rfc5340-proc-50) | The receive processing of Hello packets follows RFC 2328 section 10.5, with the changes below. |
| [RFC5340-PROC-51](#rfc5340-proc-51) | On all link types the router identifies neighbors only by their OSPF Router ID. |
| [RFC5340-PROC-52](#rfc5340-proc-52) | On all links except virtual links, the router sets the Neighbor IP address to the IPv6 source address of the received Hello packet. |
| [RFC5340-PROC-53](#rfc5340-proc-53) | The Hello packet has no Network Mask field. |
| [RFC5340-PROC-54](#rfc5340-proc-54) | The router reads the Designated Router and Backup Designated Router of the neighbor as OSPF Router IDs. |
| [RFC5340-RT-1](#rfc5340-rt-1) | The routing table has entries for IPv6 address prefixes and for AS boundary routers. |
| [RFC5340-RT-2](#rfc5340-rt-2) | The entries for AS boundary routers only hold intermediate results of the routing table build. |
| [RFC5340-RT-3](#rfc5340-rt-3) | Each area has a separate routing table that holds the intermediate results of the shortest-path calculation. |
| [RFC5340-RT-4](#rfc5340-rt-4) | The table of an area has an entry for each router in the area, identified by its Router ID, with the shortest paths to it. |
| [RFC5340-RT-5](#rfc5340-rt-5) | The entries for routers are also used to calculate paths for inter-area prefixes when the router is an area border router. |
| [RFC5340-RT-6](#rfc5340-rt-6) | The entry of the other endpoint of a virtual link describes the cost and viability of the virtual link. |
| [RFC5340-RT-7](#rfc5340-rt-7) | The table of an area has an entry for each transit link, identified by the Interface ID and the Router ID of the Designated Router. |
| [RFC5340-RT-8](#rfc5340-rt-8) | The transit link entries allow later calculation of paths to prefixes in Intra-Area-Prefix-LSAs for the link. |
| [RFC5340-RT-9](#rfc5340-rt-9) | The fields of the IPv4 routing table entry remain valid: optional capabilities, path type, cost, type 2 cost, link state origin, next hop and advertising routers. |
| [RFC5340-RT-10](#rfc5340-rt-10) | The link state origin of a route is the Router-LSA or Network-LSA that produced the entry, directly or indirectly. |
| [RFC5340-RT-11](#rfc5340-rt-11) | The routing table lookup during IP forwarding is the same for IPv6 as for IPv4. |
| [RFC5340-LSA-1](#rfc5340-lsa-1) | The LSAs do not encode Type of Service. |
| [RFC5340-LSA-2](#rfc5340-lsa-2) | All LSAs begin with a standard 20-byte LSA header. |
| [RFC5340-LSA-3](#rfc5340-lsa-3) | The LS age, Advertising Router, LS sequence number, LS checksum and length fields of the header are as in RFC 2328. |
| [RFC5340-LSA-4](#rfc5340-lsa-4) | The LSA header has no Options field. The Options field is in the body of Router-LSAs, Network-LSAs, Inter-Area-Router-LSAs and Link-LSAs. |
| [RFC5340-LSA-5](#rfc5340-lsa-5) | The Options field is 24 bits wide. |
| [RFC5340-LSA-6](#rfc5340-lsa-6) | Each prefix in the body of an LSA has a separate PrefixOptions field of 8 bits. |
| [RFC5340-LSA-7](#rfc5340-lsa-7) | The LS type field is 16 bits wide. The high-order bit codes the handling of unknown types and the next two bits code the flooding scope. |
| [RFC5340-LSA-8](#rfc5340-lsa-8) | The Link State ID is 32 bits wide. |
| [RFC5340-LSA-9](#rfc5340-lsa-9) | Except for Network-LSAs and Link-LSAs, the Link State ID has no addressing meaning. |
| [RFC5340-LSA-10](#rfc5340-lsa-10) | The Link State ID of other LSAs only separates several LSAs of the same originating router. |
| [RFC5340-LSA-11](#rfc5340-lsa-11) | The Link State ID of a Network-LSA is the Interface ID of the Designated Router on the link. |
| [RFC5340-LSA-12](#rfc5340-lsa-12) | The Link State ID of a Link-LSA equals the Interface ID of the originating router on the link. |
| [RFC5340-LSA-13](#rfc5340-lsa-13) | An LSA is identified by its LS type, Link State ID and Advertising Router fields. |
| [RFC5340-LSA-14](#rfc5340-lsa-14) | The most recent of two LSA instances has the higher LS sequence number. LS checksum and LS age break a tie. |
| [RFC5340-LSA-15](#rfc5340-lsa-15) | The router keeps an LSA with AS flooding scope in the top-level structure, if its LS type is known or its U-bit is 1. |
| [RFC5340-LSA-16](#rfc5340-lsa-16) | The router keeps an LSA with area flooding scope in the area structure, if its LS type is known or its U-bit is 1. |
| [RFC5340-LSA-17](#rfc5340-lsa-17) | The router keeps an LSA with unknown LS type and U-bit 0, or with link-local scope, in the interface structure. |
| [RFC5340-LSA-18](#rfc5340-lsa-18) | To look up or install an LSA, the router first uses the LS type and the context of the LSA, then the type, Link State ID and Advertising Router. |
| [RFC5340-ORIG-1](#rfc5340-orig-1) | To reoriginate an LSA, the router increments the LS sequence number, sets the LS age to 0 and calculates the LS checksum. |
| [RFC5340-ORIG-2](#rfc5340-orig-2) | The router adds the reoriginated LSA to the link state database and floods it on the appropriate interfaces. |
| [RFC5340-ORIG-3](#rfc5340-orig-3) | The events of RFC 2328 section 12.4 cause LSAs to be reoriginated, with the additional events below. |
| [RFC5340-ORIG-4](#rfc5340-orig-4) | When the state or Interface ID of an interface changes, the router may originate or flush its Link-LSA, Router-LSAs and Intra-Area-Prefix-LSAs. |
| [RFC5340-ORIG-5](#rfc5340-orig-5) | When the state or Interface ID of an interface changes, the Designated Router may originate or flush the Network-LSA of the interface. |
| [RFC5340-ORIG-6](#rfc5340-orig-6) | When the Designated Router of a link changes, the router may originate or flush the Network-LSA, Router-LSAs and Intra-Area-Prefix-LSAs. |
| [RFC5340-ORIG-7](#rfc5340-orig-7) | When a neighbor changes to or from Full state, the router may originate or flush the Network-LSA, Router-LSAs and Intra-Area-Prefix-LSAs. |
| [RFC5340-ORIG-8](#rfc5340-orig-8) | When the Interface ID of a neighbor changes, the router may originate a new Router-LSA for the area. |
| [RFC5340-ORIG-9](#rfc5340-orig-9) | When a prefix is added to or deleted from an attached link, the router reoriginates its Link-LSA, or its Intra-Area-Prefix-LSA if it is the only router on the link. |
| [RFC5340-ORIG-10](#rfc5340-orig-10) | When a new Link-LSA changes the prefixes of a link, the Designated Router originates a new Intra-Area-Prefix-LSA. |
| [RFC5340-ORIG-11](#rfc5340-orig-11) | When a new Link-LSA changes the logical OR of the options of the adjacent routers, the Designated Router originates a new Network-LSA. |
| [RFC5340-ORIG-12](#rfc5340-orig-12) | The router sets the V6-bit of the LSA options unless it does not take part in transit IPv6 routing. |
| [RFC5340-ORIG-13](#rfc5340-orig-13) | The router clears the E-bit if and only if the attached area is a stub or NSSA area. |
| [RFC5340-ORIG-14](#rfc5340-orig-14) | The E-bit is always set in LSAs with AS flooding scope. |
| [RFC5340-ORIG-15](#rfc5340-orig-15) | The N-bit is set if and only if the attached area is an NSSA area. |
| [RFC5340-ORIG-16](#rfc5340-orig-16) | The R-bit is set unless the router does not take part in any transit routing. |
| [RFC5340-ORIG-17](#rfc5340-orig-17) | The DC-bit is set if and only if the router can process the DoNotAge bit in the LS age field. |
| [RFC5340-ORIG-18](#rfc5340-orig-18) | The router clears all unrecognized bits of the Options field. |
| [RFC5340-ORIG-19](#rfc5340-orig-19) | The router examines the V6-bit and the R-bit only in Router-LSAs during the shortest-path calculation. |
| [RFC5340-RLSA-1](#rfc5340-rlsa-1) | The LS type of a Router-LSA is 0x2001. |
| [RFC5340-RLSA-2](#rfc5340-rlsa-2) | Router-LSAs have area flooding scope. |
| [RFC5340-RLSA-3](#rfc5340-rlsa-3) | A router may originate one or more Router-LSAs for an area. |
| [RFC5340-RLSA-4](#rfc5340-rlsa-4) | Each Router-LSA contains a whole number of interface descriptions. |
| [RFC5340-RLSA-5](#rfc5340-rlsa-5) | Together, the Router-LSAs of a router for an area describe the states of all its interfaces in the area, and the Link State IDs tell them apart. |
| [RFC5340-RLSA-6](#rfc5340-rlsa-6) | The router capability bits V, E and B are set as RFC 2328 section 12.4.1 says. |
| [RFC5340-RLSA-7](#rfc5340-rlsa-7) | Each link description is 16 bytes long, with the fields Type, Metric, Interface ID, Neighbor Interface ID and Neighbor Router ID. |
| [RFC5340-RLSA-8](#rfc5340-rlsa-8) | The Router-LSA does not describe an interface in state Down or Loopback. |
| [RFC5340-RLSA-9](#rfc5340-rlsa-9) | The Router-LSA does not describe an interface without full adjacencies, except for multiple Standby Interfaces. |
| [RFC5340-RLSA-10](#rfc5340-rlsa-10) | All other interfaces to the area add zero, one or more link descriptions, by interface type. |
| [RFC5340-RLSA-11](#rfc5340-rlsa-11) | In each link description, the Metric is the output cost of the interface and the Interface ID is the OSPF Interface ID of the interface. |
| [RFC5340-RLSA-12](#rfc5340-rlsa-12) | On a point-to-point interface with a fully adjacent neighbor, the router adds a Type 1 link description with the Interface ID and Router ID of the neighbor. |
| [RFC5340-RLSA-13](#rfc5340-rlsa-13) | On a broadcast or NBMA interface, the router adds a single Type 2 link description if it is fully adjacent to the Designated Router, or is the Designated Router and fully adjacent to one other router. |
| [RFC5340-RLSA-14](#rfc5340-rlsa-14) | In the Type 2 link description, the Neighbor Interface ID is the Interface ID of the Designated Router and the Neighbor Router ID is its Router ID. |
| [RFC5340-RLSA-15](#rfc5340-rlsa-15) | On a virtual link with a fully adjacent neighbor, the router adds a Type 4 link description with the Interface ID and Router ID of the neighbor. |
| [RFC5340-RLSA-16](#rfc5340-rlsa-16) | The router calculates the output cost of a virtual link during the routing table calculation. |
| [RFC5340-RLSA-17](#rfc5340-rlsa-17) | On a point-to-multipoint interface, the router adds a separate Type 1 link description for each fully adjacent neighbor, with the Interface ID and Router ID of that neighbor. |
| [RFC5340-RLSA-18](#rfc5340-rlsa-18) | Host routes for stub networks do not appear in the Router-LSA. They are in Intra-Area-Prefix-LSAs. |
| [RFC5340-NLSA-1](#rfc5340-nlsa-1) | The LS type of a Network-LSA is 0x2002. |
| [RFC5340-NLSA-2](#rfc5340-nlsa-2) | Network-LSAs have area flooding scope. |
| [RFC5340-NLSA-3](#rfc5340-nlsa-3) | The router originates a Network-LSA for every broadcast or NBMA link that has an elected Designated Router fully adjacent with at least one other router. |
| [RFC5340-NLSA-4](#rfc5340-nlsa-4) | The Designated Router originates the Network-LSA, and the LSA lists all routers with which the Designated Router is fully adjacent. |
| [RFC5340-NLSA-5](#rfc5340-nlsa-5) | The procedure to originate Network-LSAs is that of RFC 2328 section 12.4.2, with the exceptions below. |
| [RFC5340-NLSA-6](#rfc5340-nlsa-6) | The Link State ID of a Network-LSA is the Interface ID of the Designated Router on the link. |
| [RFC5340-NLSA-7](#rfc5340-nlsa-7) | A Network-LSA has no Network Mask. |
| [RFC5340-NLSA-8](#rfc5340-nlsa-8) | The addressing information of a link is in Intra-Area-Prefix-LSAs that the Designated Router originates. |
| [RFC5340-NLSA-9](#rfc5340-nlsa-9) | The Options field of a Network-LSA is the logical OR of the Options fields of the Link-LSAs of the fully adjacent neighbors. |
| [RFC5340-LINK-1](#rfc5340-link-1) | The LS type of a link-LSA is 0x0008. |
| [RFC5340-LINK-2](#rfc5340-link-2) | A link-LSA has link-local flooding scope. |
| [RFC5340-LINK-3](#rfc5340-link-3) | The router originates a separate link-LSA for each attached link that supports two or more routers. |
| [RFC5340-LINK-4](#rfc5340-link-4) | The router should not originate link-LSAs for virtual links. |
| [RFC5340-LINK-5](#rfc5340-link-5) | The Link State ID of a link-LSA is the Interface ID of the router on the link. |
| [RFC5340-LINK-6](#rfc5340-link-6) | The router puts the Router Priority of its interface into the link-LSA. |
| [RFC5340-LINK-7](#rfc5340-link-7) | The Options field of the link-LSA shows the capabilities of the router. |
| [RFC5340-LINK-8](#rfc5340-link-8) | The Designated Router ORs the Options fields of the link-LSAs of all fully adjacent neighbors in the network-LSA of the link. |
| [RFC5340-LINK-9](#rfc5340-link-9) | The router puts its link-local address on the link into the link-LSA. |
| [RFC5340-LINK-10](#rfc5340-link-10) | The router adds each IPv6 prefix configured on the link to the link-LSA with PrefixLength, PrefixOptions and Address Prefix. |
| [RFC5340-LINK-11](#rfc5340-link-11) | The router installs a new link-LSA in the data structure of the interface. |
| [RFC5340-LINK-12](#rfc5340-link-12) | The router floods the new link-LSA on the link. |
| [RFC5340-LINK-13](#rfc5340-link-13) | The other routers on the link receive the link-LSA and do not flood it on other links. |
| [RFC5340-LINK-14](#rfc5340-link-14) | The router may suppress the link-LSA when LinkLSASuppression is configured and the interface is not broadcast or NBMA. |
| [RFC5340-IAP-1](#rfc5340-iap-1) | The LS type of an Intra-Area-Prefix-LSA is 0x2009. |
| [RFC5340-IAP-2](#rfc5340-iap-2) | An Intra-Area-Prefix-LSA has area flooding scope. |
| [RFC5340-IAP-3](#rfc5340-iap-3) | An Intra-Area-Prefix-LSA lists the prefixes of a transit network through a network-LSA or the prefixes of a router through a router-LSA. |
| [RFC5340-IAP-4](#rfc5340-iap-4) | The prefixes of a stub link belong to the attached router. |
| [RFC5340-IAP-5](#rfc5340-iap-5) | A router may originate several Intra-Area-Prefix-LSAs for one area. |
| [RFC5340-IAP-6](#rfc5340-iap-6) | Each Intra-Area-Prefix-LSA has a unique Link State ID. |
| [RFC5340-IAP-7](#rfc5340-iap-7) | Each Intra-Area-Prefix-LSA holds a whole number of prefix descriptions. |
| [RFC5340-IAP-8](#rfc5340-iap-8) | The Designated Router of a link originates one or more Intra-Area-Prefix-LSAs for the prefixes of the link. |
| [RFC5340-IAP-9](#rfc5340-iap-9) | The Designated Router sets the Referenced fields to the LS type, Link State ID and Advertising Router of the network-LSA of the link. |
| [RFC5340-IAP-10](#rfc5340-iap-10) | The Referenced LS Type is 0x2002, the Referenced Link State ID is the Interface ID of the Designated Router and the Referenced Advertising Router is its Router ID. |
| [RFC5340-IAP-11](#rfc5340-iap-11) | The Designated Router copies the prefixes of the link-LSA of each fully adjacent neighbor into the Intra-Area-Prefix-LSA. |
| [RFC5340-IAP-12](#rfc5340-iap-12) | The Designated Router does not copy a prefix with the NU-bit or LA-bit set. |
| [RFC5340-IAP-13](#rfc5340-iap-13) | The Designated Router does not copy link-local addresses. |
| [RFC5340-IAP-14](#rfc5340-iap-14) | The Designated Router describes each prefix with PrefixLength, PrefixOptions and Address Prefix. |
| [RFC5340-IAP-15](#rfc5340-iap-15) | The Designated Router merges duplicate prefixes into one instance and ORs their PrefixOptions. |
| [RFC5340-IAP-16](#rfc5340-iap-16) | The Designated Router sets the Metric of all prefixes to 0. |
| [RFC5340-IAP-17](#rfc5340-iap-17) | The Designated Router sets "# prefixes" to the number of copied prefixes. |
| [RFC5340-IAP-18](#rfc5340-iap-18) | The router may spread the prefixes over several Intra-Area-Prefix-LSAs to keep each LSA small. |
| [RFC5340-IAP-19](#rfc5340-iap-19) | A router builds an Intra-Area-Prefix-LSA for its stub links, looped-back interfaces and hosts. |
| [RFC5340-IAP-20](#rfc5340-iap-20) | For its own prefixes the router sets Referenced LS Type 0x2001, Referenced Link State ID 0 and its own Router ID as Referenced Advertising Router. |
| [RFC5340-IAP-21](#rfc5340-iap-21) | The router leaves out the prefixes of an interface in the state Down. |
| [RFC5340-IAP-22](#rfc5340-iap-22) | The router skips the prefixes of an interface that the router-LSA reports as a Type 2 link. |
| [RFC5340-IAP-23](#rfc5340-iap-23) | The router advertises a prefix that would have the LA-bit set also when the interface is a transit link. |
| [RFC5340-IAP-24](#rfc5340-iap-24) | For a point-to-multipoint or Loopback interface the router copies the global addresses as /128 prefixes with the LA-bit and Metric 0. |
| [RFC5340-IAP-25](#rfc5340-iap-25) | For other interfaces the router copies the configured global prefixes with the output cost of the interface as Metric. |
| [RFC5340-IAP-26](#rfc5340-iap-26) | The router adds the prefixes of its directly attached hosts in the area. |
| [RFC5340-IAP-27](#rfc5340-iap-27) | With a virtual link through the area, the router adds one global address with the LA-bit, PrefixLength 128 and Metric 0. |
| [RFC5340-IAP-28](#rfc5340-iap-28) | The router sets "# prefixes" to the number of prefixes in the LSA. |
| [RFC5340-IAP-29](#rfc5340-iap-29) | The router may spread the prefixes over several Intra-Area-Prefix-LSAs to keep each LSA small. |
| [RFC5340-IAP-30](#rfc5340-iap-30) | The router may move prefixes from one Intra-Area-Prefix-LSA to another when conditions change. |
| [RFC5340-IAP-31](#rfc5340-iap-31) | A Designated Router with no other router on the link advertises the prefixes of the link in an Intra-Area-Prefix-LSA that refers to its router-LSA. |
| [RFC5340-IAP-32](#rfc5340-iap-32) | When another router appears on the link, the router originates a network-LSA and moves the prefixes to an Intra-Area-Prefix-LSA that refers to it. |
| [RFC5340-IAP-33](#rfc5340-iap-33) | The Referenced Advertising Router always equals the Advertising Router of the Intra-Area-Prefix-LSA. |
| [RFC5340-FUT-1](#rfc5340-fut-1) | A router does not use the information of a future LSA unless the originating router is reachable. |
| [RFC5340-FUT-2](#rfc5340-fut-2) | The router may check the reachability less often than at each SPF calculation. |
| [RFC5340-FUT-3](#rfc5340-fut-3) | A router that originates AS scoped LSAs is an AS Boundary Router. |
| [RFC5340-FLOOD-1](#rfc5340-flood-1) | Most of the flooding algorithm is the same as in RFC 2328 Section 13. |
| [RFC5340-FLOOD-2](#rfc5340-flood-2) | The procedures for newer LSA, self-originated LSA updates, Link State Acknowledgment sending, retransmission and Link State Acknowledgment receiving are exactly the same as in RFC 2328. |
| [RFC5340-FLOOD-3](#rfc5340-flood-3) | Receiving and sending Link State Updates takes the flooding scope and the U-bit of the LSA into account. |
| [RFC5340-FLOOD-4](#rfc5340-flood-4) | Installing LSAs in the database causes different events in IPv6. |
| [RFC5340-FLOOD-5](#rfc5340-flood-5) | For each received LSA, all steps of RFC 2328 Section 13 are the same except Steps 2 and 3. |
| [RFC5340-FLOOD-6](#rfc5340-flood-6) | Step 2: the router discards an LSA with AS flooding scope when the interface area is a stub or NSSA area. |
| [RFC5340-FLOOD-7](#rfc5340-flood-7) | Step 3: the router discards an LSA whose flooding scope is reserved. |
| [RFC5340-FLOOD-8](#rfc5340-flood-8) | Steps 5b and 5d of RFC 2328 Section 13 differ for IPv6. |
| [RFC5340-FLOOD-9](#rfc5340-flood-9) | The steps for sending a Link State Update packet are the same as in RFC 2328; the list of eligible interfaces differs. |
| [RFC5340-FLOOD-10](#rfc5340-flood-10) | The router selects the eligible interfaces by flooding scope, associated area or interface, recognized LS type and U-bit. |
| [RFC5340-FLOOD-11](#rfc5340-flood-11) | With U-bit 0 the router treats an unrecognized LS type as having link-local scope. |
| [RFC5340-FLOOD-12](#rfc5340-flood-12) | With U-bit 1 the router stores and floods an unrecognized LS type as if it were recognized. |
| [RFC5340-FLOOD-13](#rfc5340-flood-13) | Case 1: for a recognized LS type, the eligible interfaces depend on the flooding scope in the LS type. |
| [RFC5340-FLOOD-14](#rfc5340-flood-14) | Case 1: for AS flooding scope, the eligible interfaces are all interfaces except virtual links. |
| [RFC5340-FLOOD-15](#rfc5340-flood-15) | Case 1: the router does not flood AS-external-LSAs on interfaces to stub or NSSA areas. |
| [RFC5340-FLOOD-16](#rfc5340-flood-16) | Case 1: for area flooding scope, the eligible interfaces connect to the area of the LSA. |
| [RFC5340-FLOOD-17](#rfc5340-flood-17) | Case 1: for link-local flooding scope, the one eligible interface is the interface on which the LSA arrived. |
| [RFC5340-FLOOD-18](#rfc5340-flood-18) | Case 2: for an unrecognized LS type with U-bit 0, the one eligible interface is the receiving interface. |
| [RFC5340-FLOOD-19](#rfc5340-flood-19) | Case 3: for an unrecognized LS type with U-bit 1, the eligible interfaces follow the encoded flooding scope as in Case 1. |
| [RFC5340-FLOOD-20](#rfc5340-flood-20) | The router adds an LSA to the retransmission list of a neighbor that does not know the LS type, with U-bit 0, only if the neighbor is the Designated Router or Backup Designated Router. |
| [RFC5340-FLOOD-21](#rfc5340-flood-21) | The listed LS types are assumed to be understood by all routers. |
| [RFC5340-FLOOD-22](#rfc5340-flood-22) | A router may not understand an LS type; a new LS type with U-bit 0 may be understood by only some routers. |
| [RFC5340-FLOOD-23](#rfc5340-flood-23) | A new LS type is flooded only to a neighbor that understands it or to the Designated Router or Backup Designated Router. |
| [RFC5340-FLOOD-24](#rfc5340-flood-24) | The router stores an LSA with AS flooding scope in the global data structure when its LS type is known or its U-bit is 1. |
| [RFC5340-FLOOD-25](#rfc5340-flood-25) | The router stores an LSA with area flooding scope in the data structure of the area when its LS type is known or its U-bit is 1. |
| [RFC5340-FLOOD-26](#rfc5340-flood-26) | The router stores a link-local LSA, and an LSA of unknown LS type with U-bit 0, in the data structure of the interface. |
| [RFC5340-FLOOD-27](#rfc5340-flood-27) | When the router stores an LSA, it checks whether the contents changed, as in RFC 2328 Section 13.2. |
| [RFC5340-FLOOD-28](#rfc5340-flood-28) | After a contents change of a Router-LSA, Network-LSA, Intra-Area-Prefix-LSA or Link-LSA, the router recalculates the whole routing table. |
| [RFC5340-FLOOD-29](#rfc5340-flood-29) | After a contents change of an Inter-Area-Prefix-LSA or Inter-Area-Router-LSA, the router recalculates the best route to the destination. |
| [RFC5340-FLOOD-30](#rfc5340-flood-30) | When the destination is an AS boundary router, the router may re-examine all AS-external-LSAs. |
| [RFC5340-FLOOD-31](#rfc5340-flood-31) | After a contents change of an AS-external-LSA or NSSA-LSA, the router recalculates the best route to the destination. |
| [RFC5340-FLOOD-32](#rfc5340-flood-32) | The router removes the old instance of the LSA from the database when it installs the new one. |
| [RFC5340-FLOOD-33](#rfc5340-flood-33) | The router removes the old instance of the LSA from all retransmission lists of its neighbors. |
| [RFC5340-SELF-1](#rfc5340-self-1) | An LSA is self-originated when its Advertising Router equals the Router ID of the router. |
| [RFC5340-SPF-1](#rfc5340-spf-1) | The IPv6 routing calculation follows the five steps of RFC 2328 Section 16. |
| [RFC5340-SPF-2](#rfc5340-spf-2) | The router examines the prefixes in Intra-Area-Prefix-LSAs where RFC 2328 examines the stub networks of router-LSAs. |
| [RFC5340-SPF-3](#rfc5340-spf-3) | Addressing information is only in the body of LSAs, not in Link State IDs. |
| [RFC5340-SPF-4](#rfc5340-spf-4) | The shortest-path calculation treats the router-LSAs of one router in one area as a single aggregate. |
| [RFC5340-SPF-5](#rfc5340-spf-5) | The calculation creates routing table entries for the routers and transit links of the area. |
| [RFC5340-SPF-6](#rfc5340-spf-6) | Routing table change events and equal-cost multipath are the same as in IPv4. |
| [RFC5340-SPF-7](#rfc5340-spf-7) | The graph has the routers and transit links as vertices, represented by router-LSAs and network-LSAs. |
| [RFC5340-SPF-8](#rfc5340-spf-8) | A router is identified by its Router ID; a transit link by the Interface ID and Router ID of its Designated Router. |
| [RFC5340-SPF-9](#rfc5340-spf-9) | Routers and transit links have routing table entries in the area. |
| [RFC5340-SPF-10](#rfc5340-spf-10) | The calculation has two stages as in RFC 2328: Dijkstra first, then the stub links as leaves. |
| [RFC5340-SPF-11](#rfc5340-spf-11) | The Dijkstra calculation is the same as in IPv4 except for the changes below. |
| [RFC5340-SPF-12](#rfc5340-spf-12) | The Vertex ID of a router is its Router ID; the Vertex ID of a transit network combines the Interface ID and Router ID of its Designated Router. |
| [RFC5340-SPF-13](#rfc5340-spf-13) | Step 2: the router processes all router-LSAs of the vertex V as one aggregate. |
| [RFC5340-SPF-14](#rfc5340-spf-14) | Step 2: the Options field and router type bits come from the router-LSA with the smallest Link State ID. |
| [RFC5340-SPF-15](#rfc5340-spf-15) | Step 2a is not needed. |
| [RFC5340-SPF-16](#rfc5340-spf-16) | Step 2b: the router ignores a router W whose router-LSA has no V6-bit or R-bit set. |
| [RFC5340-SPF-17](#rfc5340-spf-17) | Step 2b: the router processes all router-LSAs of W as one aggregate. |
| [RFC5340-SPF-18](#rfc5340-spf-18) | Step 4: the area has routing table entries for each router of the area. |
| [RFC5340-SPF-19](#rfc5340-spf-19) | Step 4: for the other end of a virtual link, the router sets the neighbor address from the first prefix with the LA-bit in its Intra-Area-Prefix-LSAs. |
| [RFC5340-SPF-20](#rfc5340-spf-20) | Step 4: the router also calculates routing table entries for transit networks. |
| [RFC5340-SPF-21](#rfc5340-spf-21) | The second stage examines the Intra-Area-Prefix-LSAs of the area instead of the stub links. |
| [RFC5340-SPF-22](#rfc5340-spf-22) | The router does not use a prefix with the NU-bit set in the routing calculation. |
| [RFC5340-SPF-23](#rfc5340-spf-23) | The cost of a prefix is its metric plus the cost to the transit vertex that the Referenced fields name. |
| [RFC5340-SPF-24](#rfc5340-spf-24) | An alternate algorithm must produce an identical shortest-path tree. |
| [RFC5340-SPF-25](#rfc5340-spf-25) | An alternate algorithm must keep the rule that transit vertices are bidirectional. |
| [RFC5340-SPF-26](#rfc5340-spf-26) | The next-hop calculation follows RFC 2328 Section 16.1.1 with the differences below. |
| [RFC5340-SPF-27](#rfc5340-spf-27) | For a router X that shares a link, the next hop is the link-local address from the link-LSA of X for that link. |
| [RFC5340-SPF-28](#rfc5340-spf-28) | For other link types, the router may take the next hop from the IPv6 source address of the Hello packet of the neighbor. |
| [RFC5340-SPF-29](#rfc5340-spf-29) | For an Intra-Area-Prefix-LSA, the parent vertex can be a router-LSA or a network-LSA. |
| [RFC5340-SPF-30](#rfc5340-spf-30) | When the referenced network-LSA is directly connected, the prefixes are directly connected. |
| [RFC5340-SPF-31](#rfc5340-spf-31) | In that case the next hop is only the outgoing link, with no IPv6 next-hop address. |
| [RFC5340-ENC-1](#rfc5340-enc-1) | OSPF packets travel directly in IPv6, with only IPv6 and data-link headers around them. |
| [RFC5340-ENC-2](#rfc5340-enc-2) | OSPF has no fragmentation of its own and relies on IPv6 fragmentation for large packets. |
| [RFC5340-ENC-3](#rfc5340-enc-3) | An OSPF packet can be up to 65,535 bytes long. |
| [RFC5340-ENC-4](#rfc5340-enc-4) | The router should split large Database Description, Link State Request, Link State Update and Link State Acknowledgment packets into several packets, and should avoid IPv6 fragmentation. |
| [RFC5340-ENC-5](#rfc5340-enc-5) | The router should limit the size of OSPF packets on a virtual link to 1280 bytes, unless Path MTU Discovery is in use. |
| [RFC5340-ENC-6](#rfc5340-enc-6) | OSPF uses two IPv6 multicast addresses with link-local scope, and the router never forwards packets sent to them. |
| [RFC5340-ENC-7](#rfc5340-enc-7) | The router sets the IPv6 Hop Limit of packets sent to the OSPF multicast addresses to 1. |
| [RFC5340-ENC-8](#rfc5340-enc-8) | AllSPFRouters is the multicast address FF02::5. |
| [RFC5340-ENC-9](#rfc5340-enc-9) | A router that runs OSPF should be ready to receive packets sent to AllSPFRouters. |
| [RFC5340-ENC-10](#rfc5340-enc-10) | The router always sends Hello packets to AllSPFRouters. |
| [RFC5340-ENC-11](#rfc5340-enc-11) | The router sends certain OSPF packets to AllSPFRouters during flooding. |
| [RFC5340-ENC-12](#rfc5340-enc-12) | AllDRouters is the multicast address FF02::6. |
| [RFC5340-ENC-13](#rfc5340-enc-13) | The Designated Router and the Backup Designated Router must be ready to receive packets sent to AllDRouters. |
| [RFC5340-ENC-14](#rfc5340-enc-14) | The router sends certain OSPF packets to AllDRouters during flooding. |
| [RFC5340-ENC-15](#rfc5340-enc-15) | The router puts the value 89 in the Next Header field of the encapsulating IPv6 header. |
| [RFC5340-ENC-16](#rfc5340-enc-16) | If the routing domain maps the IPv6 Traffic Class to DSCP, the router sends OSPFv3 packets with DSCP CS6. |
| [RFC5340-OPT-1](#rfc5340-opt-1) | The Options field is 24 bits wide and the router sets it in Hello packets, Database Description packets, and some LSAs. |
| [RFC5340-OPT-2](#rfc5340-opt-2) | The bits of the Options field are, from bit 16 to bit 23: two reserved bits, DC, R, N, x, E and V6. |
| [RFC5340-OPT-3](#rfc5340-opt-3) | The router clears unrecognized Options bits when it sends Hello packets, Database Description packets and LSAs. |
| [RFC5340-OPT-4](#rfc5340-opt-4) | The router ignores unrecognized Options bits in received packets and LSAs and processes them as usual. |
| [RFC5340-OPT-5](#rfc5340-opt-5) | If the V6 bit is clear, the router excludes the router or link from IPv6 routing calculations. |
| [RFC5340-OPT-6](#rfc5340-opt-6) | The E bit describes how the router floods AS-external-LSAs. |
| [RFC5340-OPT-7](#rfc5340-opt-7) | The router sets the x bit to 0 and ignores it on receipt. |
| [RFC5340-OPT-8](#rfc5340-opt-8) | The N bit shows that the router is attached to an NSSA. |
| [RFC5340-OPT-9](#rfc5340-opt-9) | The R bit shows whether the originator is an active router. If it is clear, no route passes through that router. |
| [RFC5340-OPT-10](#rfc5340-opt-10) | The DC bit shows how the router handles demand circuits. |
| [RFC5340-OPT-11](#rfc5340-opt-11) | The two bits marked with an asterisk are reserved for the migration of OSPFv2 protocol extensions. |
| [RFC5340-PKT-1](#rfc5340-pkt-1) | Every OSPF packet starts with a standard 16-byte header, and there are five packet types. |
| [RFC5340-PKT-2](#rfc5340-pkt-2) | The Version field is 8 bits wide and holds 3. |
| [RFC5340-PKT-3](#rfc5340-pkt-3) | The Type field is 8 bits wide: 1 is Hello, 2 is Database Description, 3 is Link State Request, 4 is Link State Update, 5 is Link State Acknowledgment. |
| [RFC5340-PKT-4](#rfc5340-pkt-4) | The Packet length field is 16 bits wide and holds the length of the OSPF packet in bytes, with the header. |
| [RFC5340-PKT-5](#rfc5340-pkt-5) | The Router ID field is 32 bits wide and holds the Router ID of the source of the packet. |
| [RFC5340-PKT-6](#rfc5340-pkt-6) | The Area ID field is 32 bits wide and holds the number of the area to which the packet belongs. |
| [RFC5340-PKT-7](#rfc5340-pkt-7) | Every OSPF packet belongs to one area, and most packets travel one hop. |
| [RFC5340-PKT-8](#rfc5340-pkt-8) | A packet that crosses a virtual link carries the backbone Area ID 0. |
| [RFC5340-PKT-9](#rfc5340-pkt-9) | The Checksum field is 16 bits wide and holds the one's complement of the one's complement sum of the OSPF packet, as for IPv6 upper-layer protocols. |
| [RFC5340-PKT-10](#rfc5340-pkt-10) | The Upper-Layer Packet Length in the pseudo-header is the Packet length field of the OSPF header. |
| [RFC5340-PKT-11](#rfc5340-pkt-11) | The Next Header value in the pseudo-header is 89. |
| [RFC5340-PKT-12](#rfc5340-pkt-12) | If the packet length is odd, the sender adds a zero byte before it computes the checksum. |
| [RFC5340-PKT-13](#rfc5340-pkt-13) | The sender sets the Checksum field to 0 before it computes the checksum. |
| [RFC5340-PKT-14](#rfc5340-pkt-14) | The Instance ID field is 8 bits wide. Each OSPF instance on a link has its own Instance ID, with link-local meaning only. |
| [RFC5340-PKT-15](#rfc5340-pkt-15) | The router discards a received packet whose Instance ID differs from the Instance ID of the receiving interface. |
| [RFC5340-PKT-16](#rfc5340-pkt-16) | The sender sets the reserved 8-bit field of the header to 0. |
| [RFC5340-PKT-17](#rfc5340-pkt-17) | The receiver ignores the reserved 8-bit field of the header. |
| [RFC5340-HELLOF-1](#rfc5340-hellof-1) | A Hello packet has packet type 1. |
| [RFC5340-HELLOF-2](#rfc5340-hellof-2) | The router sends Hello packets periodically on all interfaces, including virtual links, to set up and keep neighbor relationships. |
| [RFC5340-HELLOF-3](#rfc5340-hellof-3) | The router multicasts Hello packets on links that support multicast or broadcast, so that it finds neighbors dynamically. |
| [RFC5340-HELLOF-4](#rfc5340-hellof-4) | All routers on a common link must agree on HelloInterval and RouterDeadInterval. |
| [RFC5340-HELLOF-5](#rfc5340-hellof-5) | The router puts HelloInterval and RouterDeadInterval in Hello packets, so that a difference stops the neighbor relationship. |
| [RFC5340-HELLOF-6](#rfc5340-hellof-6) | The Interface ID field is 32 bits wide and holds a number that identifies the interface among the interfaces of the router. |
| [RFC5340-HELLOF-7](#rfc5340-hellof-7) | The Rtr Priority field is 8 bits wide and holds the Router Priority of the router. The router uses it in the election. |
| [RFC5340-HELLOF-8](#rfc5340-hellof-8) | A router with Rtr Priority 0 cannot become Designated Router or Backup Designated Router. |
| [RFC5340-HELLOF-9](#rfc5340-hellof-9) | The Options field of a Hello packet is 24 bits wide and holds the optional capabilities of the router. |
| [RFC5340-HELLOF-10](#rfc5340-hellof-10) | The HelloInterval field is 16 bits wide and holds the number of seconds between Hello packets of the router. |
| [RFC5340-HELLOF-11](#rfc5340-hellof-11) | The RouterDeadInterval field is 16 bits wide and holds the number of seconds before the router declares a silent router down. |
| [RFC5340-HELLOF-12](#rfc5340-hellof-12) | The Designated Router ID field is 32 bits wide and holds the Router ID of the Designated Router as the sending router sees it. |
| [RFC5340-HELLOF-13](#rfc5340-hellof-13) | The router sets the Designated Router ID field to 0.0.0.0 when it sees no Designated Router. |
| [RFC5340-HELLOF-14](#rfc5340-hellof-14) | The Backup Designated Router ID field is 32 bits wide and holds the Router ID of the Backup Designated Router as the sending router sees it. |
| [RFC5340-HELLOF-15](#rfc5340-hellof-15) | The router sets the Backup Designated Router ID field to 0.0.0.0 when it sees no Backup Designated Router. |
| [RFC5340-HELLOF-16](#rfc5340-hellof-16) | Each Neighbor ID field is 32 bits wide and holds the Router ID of a router on the network whose neighbor state is 1-Way or higher. |
| [RFC5340-DDF-1](#rfc5340-ddf-1) | A Database Description packet has packet type 2. |
| [RFC5340-DDF-2](#rfc5340-ddf-2) | The routers exchange Database Description packets while they set up an adjacency, and the packets describe the link-state database. |
| [RFC5340-DDF-3](#rfc5340-ddf-3) | The router may use several Database Description packets to describe the database. |
| [RFC5340-DDF-4](#rfc5340-ddf-4) | One router is the master and the other is the slave. |
| [RFC5340-DDF-5](#rfc5340-ddf-5) | The master sends Database Description packets as polls and the slave answers them with Database Description packets as responses. |
| [RFC5340-DDF-6](#rfc5340-ddf-6) | The DD sequence numbers link the responses to the polls. |
| [RFC5340-DDF-7](#rfc5340-ddf-7) | The Database Description packet has two reserved fields, 8 bits before the Options field and 8 bits before the flags, with five zero bits in the flags byte. |
| [RFC5340-DDF-8](#rfc5340-ddf-8) | The router sends Database Description packets as RFC 2328 section 10.8 says. |
| [RFC5340-DDF-9](#rfc5340-ddf-9) | The router receives Database Description packets as RFC 2328 section 10.6 says. |
| [RFC5340-DDF-10](#rfc5340-ddf-10) | The Options field of a Database Description packet is 24 bits wide and holds the optional capabilities of the router. |
| [RFC5340-DDF-11](#rfc5340-ddf-11) | The Interface MTU field is 16 bits wide and holds the size in bytes of the largest IPv6 datagram that the interface can send without fragmentation. |
| [RFC5340-DDF-12](#rfc5340-ddf-12) | The router sets the Interface MTU field to 0 in Database Description packets sent over a virtual link. |
| [RFC5340-DDF-13](#rfc5340-ddf-13) | The I bit is 1 when the packet is the first in the sequence of Database Description packets. |
| [RFC5340-DDF-14](#rfc5340-ddf-14) | The M bit is 1 when more Database Description packets follow. |
| [RFC5340-DDF-15](#rfc5340-ddf-15) | The MS bit is 1 when the router is the master during the database exchange, and 0 when it is the slave. |
| [RFC5340-DDF-16](#rfc5340-ddf-16) | The DD sequence number is 32 bits wide and orders the Database Description packets. |
| [RFC5340-DDF-17](#rfc5340-ddf-17) | The initial DD sequence number, in the packet with the I bit set, is unique. |
| [RFC5340-DDF-18](#rfc5340-ddf-18) | The DD sequence number increases until both routers have sent the complete database. |
| [RFC5340-DDF-19](#rfc5340-ddf-19) | The rest of the packet is a list of LSA headers, possibly of a part of the database. |
| [RFC5340-LSRF-1](#rfc5340-lsrf-1) | A Link State Request packet has packet type 3. |
| [RFC5340-LSRF-2](#rfc5340-lsrf-2) | The router sends a Link State Request packet to ask for the parts of the neighbor database that are more recent. |
| [RFC5340-LSRF-3](#rfc5340-lsrf-3) | The Link State Request packet does not carry the LS sequence number, LS checksum or LS age of the LSA that is wanted. |
| [RFC5340-LSRF-4](#rfc5340-lsrf-4) | The router may receive an LSA instance that is more recent than the one it requested. |
| [RFC5340-LSRF-5](#rfc5340-lsrf-5) | The router sends Link State Request packets as RFC 2328 section 10.9 says. |
| [RFC5340-LSRF-6](#rfc5340-lsrf-6) | The router receives Link State Request packets as RFC 2328 section 10.7 says. |
| [RFC5340-LSRF-7](#rfc5340-lsrf-7) | The LS Type field of a request is 16 bits wide and is preceded by a 16-bit field of zeros. |
| [RFC5340-LSRF-8](#rfc5340-lsrf-8) | The Link State ID field of a request is 32 bits wide and the Advertising Router field is 32 bits wide. |
| [RFC5340-LSRF-9](#rfc5340-lsrf-9) | A request names the LSA by LS type, Link State ID and Advertising Router, with no instance. |
| [RFC5340-LSRF-10](#rfc5340-lsrf-10) | A Link State Request asks for the most recent instance of the named LSA. |
| [RFC5340-LSUF-1](#rfc5340-lsuf-1) | A Link State Update packet has packet type 4. |
| [RFC5340-LSUF-2](#rfc5340-lsuf-2) | Link State Update packets flood LSAs, and each packet carries LSAs one hop further from their origin. |
| [RFC5340-LSUF-3](#rfc5340-lsuf-3) | A Link State Update packet may hold several LSAs. |
| [RFC5340-LSUF-4](#rfc5340-lsuf-4) | The router multicasts Link State Update packets on physical networks that support multicast or broadcast. |
| [RFC5340-LSUF-5](#rfc5340-lsuf-5) | Link State Acknowledgment packets acknowledge flooded LSAs. |
| [RFC5340-LSUF-6](#rfc5340-lsuf-6) | The router sends retransmitted LSAs in unicast Link State Update packets. |
| [RFC5340-LSUF-7](#rfc5340-lsuf-7) | The # LSAs field is 32 bits wide and holds the number of LSAs in the update. |
| [RFC5340-LSUF-8](#rfc5340-lsuf-8) | The body of the packet is a list of LSAs. |
| [RFC5340-LSUF-9](#rfc5340-lsuf-9) | Each LSA in the packet begins with a common 20-byte header. |
| [RFC5340-LSAKF-1](#rfc5340-lsakf-1) | A Link State Acknowledgment packet has packet type 5. |
| [RFC5340-LSAKF-2](#rfc5340-lsakf-2) | The router acknowledges flooded LSAs explicitly or implicitly. |
| [RFC5340-LSAKF-3](#rfc5340-lsakf-3) | Explicit acknowledgment uses Link State Acknowledgment packets. |
| [RFC5340-LSAKF-4](#rfc5340-lsakf-4) | The router sends Link State Acknowledgment packets as RFC 2328 section 13.5 says. |
| [RFC5340-LSAKF-5](#rfc5340-lsakf-5) | The router receives Link State Acknowledgment packets as RFC 2328 section 13.7 says. |
| [RFC5340-LSAKF-6](#rfc5340-lsakf-6) | One Link State Acknowledgment packet may acknowledge several LSAs. |
| [RFC5340-LSAKF-7](#rfc5340-lsakf-7) | The router sends the acknowledgment to AllSPFRouters, to AllDRouters, or to the unicast address of a neighbor, as the interface state and the sender of the update require. |
| [RFC5340-LSAKF-8](#rfc5340-lsakf-8) | The body of the packet is a list of LSA headers, in the same way as in a Database Description packet. |
| [RFC5340-LSAKF-9](#rfc5340-lsakf-9) | Each acknowledged LSA is described by its LSA header. |
| [RFC5340-PFX-1](#rfc5340-pfx-1) | Every LSA begins with a standard 20-byte LSA header. |
| [RFC5340-PFX-2](#rfc5340-pfx-2) | Every router originates a router-LSA. |
| [RFC5340-PFX-3](#rfc5340-pfx-3) | The Designated Router originates a network-LSA for each link. |
| [RFC5340-PFX-4](#rfc5340-pfx-4) | The router advertises its link-local addresses to its neighbors in link-LSAs. |
| [RFC5340-PFX-5](#rfc5340-pfx-5) | The router advertises IPv6 prefixes in intra-area-prefix-LSAs, inter-area-prefix-LSAs, AS-external-LSAs and NSSA-LSAs. |
| [RFC5340-PFX-6](#rfc5340-pfx-6) | The router advertises the location of specific routers across area boundaries in inter-area-router-LSAs. |
| [RFC5340-PFX-7](#rfc5340-pfx-7) | The flooding of LSAs is reliable, so all routers with a common flooding scope have the same LSAs. |
| [RFC5340-PFX-8](#rfc5340-pfx-8) | Each router builds a shortest-path tree with itself as root from its link-state database. |
| [RFC5340-PFX-9](#rfc5340-pfx-9) | An IPv6 prefix is a bit string with a length between 0 and 128 bits. |
| [RFC5340-PFX-10](#rfc5340-pfx-10) | OSPF represents an IPv6 prefix by three fields: PrefixLength, PrefixOptions and Address Prefix. |
| [RFC5340-PFX-11](#rfc5340-pfx-11) | PrefixLength is the length of the prefix in bits. |
| [RFC5340-PFX-12](#rfc5340-pfx-12) | PrefixOptions is an 8-bit field with the capabilities of the prefix. |
| [RFC5340-PFX-13](#rfc5340-pfx-13) | Address Prefix holds the prefix padded with zero bits to a multiple of 32 bits. |
| [RFC5340-PFX-14](#rfc5340-pfx-14) | Address Prefix takes ((PrefixLength + 31) / 32) 32-bit words. |
| [RFC5340-PFX-15](#rfc5340-pfx-15) | The default route is a prefix of length 0. |
| [RFC5340-PFX-16](#rfc5340-pfx-16) | PrefixOptions is 8 bits wide: three reserved bits, then DN, P, x, LA and NU. |
| [RFC5340-PFX-17](#rfc5340-pfx-17) | When the NU bit is set, the router leaves the prefix out of IPv6 unicast calculations. When it is clear, the router includes the prefix. |
| [RFC5340-PFX-18](#rfc5340-pfx-18) | When the LA bit is set, the prefix is an IPv6 interface address of the Advertising Router. |
| [RFC5340-PFX-19](#rfc5340-pfx-19) | An implementation may also set the LA bit for a prefix with the host PrefixLength 128. |
| [RFC5340-PFX-20](#rfc5340-pfx-20) | The sender sets the x bit to 0 and the receiver ignores it. |
| [RFC5340-PFX-21](#rfc5340-pfx-21) | The P bit is set on NSSA prefixes that the translating NSSA area border router readvertises. |
| [RFC5340-PFX-22](#rfc5340-pfx-22) | The DN bit controls the readvertisement of inter-area-prefix-LSAs and AS-external-LSAs in a VPN environment. |
| [RFC5340-LSAH-1](#rfc5340-lsah-1) | All LSAs begin with a common 20-byte header. |
| [RFC5340-LSAH-2](#rfc5340-lsah-2) | The header holds LS type, Link State ID and Advertising Router, which identify the LSA. |
| [RFC5340-LSAH-3](#rfc5340-lsah-3) | The router compares LS age, LS sequence number and LS checksum to find the most recent instance of an LSA. |
| [RFC5340-LSAH-4](#rfc5340-lsah-4) | The LS Age field is 16 bits wide and holds the time in seconds since the LSA was originated. |
| [RFC5340-LSAH-5](#rfc5340-lsah-5) | The LS Type field is 16 bits wide and shows the function of the LSA. The high-order three bits give general properties and the rest is the LSA function code. |
| [RFC5340-LSAH-6](#rfc5340-lsah-6) | The Link State ID field is 32 bits wide and holds the identifier that the originating router gives the LSA. |
| [RFC5340-LSAH-7](#rfc5340-lsah-7) | The Link State ID, LS type and Advertising Router together identify the LSA in the database. |
| [RFC5340-LSAH-8](#rfc5340-lsah-8) | The Advertising Router field is 32 bits wide and holds the Router ID of the originating router. |
| [RFC5340-LSAH-9](#rfc5340-lsah-9) | In a network-LSA, the Advertising Router is the Router ID of the Designated Router. |
| [RFC5340-LSAH-10](#rfc5340-lsah-10) | The router gives successive instances of an LSA successive LS sequence numbers. The field is 32 bits wide. |
| [RFC5340-LSAH-11](#rfc5340-lsah-11) | The LS sequence number detects old or duplicate instances. |
| [RFC5340-LSAH-12](#rfc5340-lsah-12) | The LS checksum field is 16 bits wide and holds the Fletcher checksum of the whole LSA, without the LS age field. |
| [RFC5340-LSAH-13](#rfc5340-lsah-13) | The length field is 16 bits wide and holds the length of the LSA in bytes, with the 20-byte header. |
| [RFC5340-LSAH-14](#rfc5340-lsah-14) | The LS type field has the U bit, the S2 bit and the S1 bit, then a 13-bit LSA function code. |
| [RFC5340-LSAH-15](#rfc5340-lsah-15) | The U bit tells how a router that does not know the function code handles the LSA. |
| [RFC5340-LSAH-16](#rfc5340-lsah-16) | If the U bit is 0, the router treats an LSA of unknown type as if it had link-local flooding scope. |
| [RFC5340-LSAH-17](#rfc5340-lsah-17) | If the U bit is 1, the router stores and floods an LSA of unknown type as if it knew the type. |
| [RFC5340-LSAH-18](#rfc5340-lsah-18) | The S1 and S2 bits give the flooding scope of the LSA. |
| [RFC5340-LSAH-19](#rfc5340-lsah-19) | S2 = 0 and S1 = 0 means link-local scope: the router floods the LSA only on the originating link. |
| [RFC5340-LSAH-20](#rfc5340-lsah-20) | S2 = 0 and S1 = 1 means area scope: the router floods the LSA only in the originating area. |
| [RFC5340-LSAH-21](#rfc5340-lsah-21) | S2 = 1 and S1 = 0 means AS scope: the router floods the LSA throughout the AS. |
| [RFC5340-LSAH-22](#rfc5340-lsah-22) | S2 = 1 and S1 = 1 is reserved. |
| [RFC5340-LSAH-23](#rfc5340-lsah-23) | Each LSA function code implies a setting for the U, S1 and S2 bits. |
| [RFC5340-LSAH-24](#rfc5340-lsah-24) | Function code 1 is the Router-LSA, with LS type 0x2001. |
| [RFC5340-LSAH-25](#rfc5340-lsah-25) | Function code 2 is the Network-LSA, with LS type 0x2002. |
| [RFC5340-LSAH-26](#rfc5340-lsah-26) | Function code 3 is the Inter-Area-Prefix-LSA, with LS type 0x2003. |
| [RFC5340-LSAH-27](#rfc5340-lsah-27) | Function code 4 is the Inter-Area-Router-LSA, with LS type 0x2004. |
| [RFC5340-LSAH-28](#rfc5340-lsah-28) | Function code 5 is the AS-External-LSA, with LS type 0x4005. |
| [RFC5340-LSAH-29](#rfc5340-lsah-29) | Function code 6 is deprecated, with LS type 0x2006. It may be reassigned. |
| [RFC5340-LSAH-30](#rfc5340-lsah-30) | Function code 7 is the NSSA-LSA, with LS type 0x2007. |
| [RFC5340-LSAH-31](#rfc5340-lsah-31) | Function code 8 is the Link-LSA, with LS type 0x0008. |
| [RFC5340-LSAH-32](#rfc5340-lsah-32) | Function code 9 is the Intra-Area-Prefix-LSA, with LS type 0x2009. |
| [RFC5340-RLSAF-1](#rfc5340-rlsaf-1) | A Router-LSA has LS type 0x2001, that is U = 0, S2 = 0, S1 = 1 and function code 1. |
| [RFC5340-RLSAF-2](#rfc5340-rlsaf-2) | Each router in an area originates one or more Router-LSAs. |
| [RFC5340-RLSAF-3](#rfc5340-rlsaf-3) | The Router-LSAs of a router together describe the state and cost of its interfaces to the area. |
| [RFC5340-RLSAF-4](#rfc5340-rlsaf-4) | The router floods a Router-LSA only in one area. |
| [RFC5340-RLSAF-5](#rfc5340-rlsaf-5) | A router may originate several Router-LSAs. Each has its own Link State ID, which the router chooses freely. |
| [RFC5340-RLSAF-6](#rfc5340-rlsaf-6) | The Options field and the V, E and B bits are the same in all Router-LSAs of one originator. |
| [RFC5340-RLSAF-7](#rfc5340-rlsaf-7) | If these fields differ, the receiver uses the values of the Router-LSA with the lowest Link State ID. |
| [RFC5340-RLSAF-8](#rfc5340-rlsaf-8) | When a router receives several Router-LSAs from one router, it processes their links as one LSA. |
| [RFC5340-RLSAF-9](#rfc5340-rlsaf-9) | The flags byte of the Router-LSA has three reserved bits, then Nt, x, V, E and B, and the Options field is 24 bits wide. |
| [RFC5340-RLSAF-10](#rfc5340-rlsaf-10) | The V bit is set when the router is an endpoint of a fully adjacent virtual link with the described area as transit area. |
| [RFC5340-RLSAF-11](#rfc5340-rlsaf-11) | The E bit is set when the router is an AS boundary router. |
| [RFC5340-RLSAF-12](#rfc5340-rlsaf-12) | The B bit is set when the router is an area border router. |
| [RFC5340-RLSAF-13](#rfc5340-rlsaf-13) | The sender sets the x bit to 0 and the receiver ignores it. |
| [RFC5340-RLSAF-14](#rfc5340-rlsaf-14) | The Nt bit is set when the router is an NSSA border router that always translates NSSA-LSAs into AS-external-LSAs. |
| [RFC5340-RLSAF-15](#rfc5340-rlsaf-15) | The Options field of a Router-LSA holds the optional capabilities of the router. |
| [RFC5340-RLSAF-16](#rfc5340-rlsaf-16) | The Type field of a link description tells what kind of interface the link describes, and the other fields depend on the Type. |
| [RFC5340-RLSAF-17](#rfc5340-rlsaf-17) | The Type field is 8 bits wide and is followed by an 8-bit field of zeros and a 16-bit Metric field. |
| [RFC5340-RLSAF-18](#rfc5340-rlsaf-18) | Link Type 1 is a point-to-point connection to another router. |
| [RFC5340-RLSAF-19](#rfc5340-rlsaf-19) | Link Type 2 is a connection to a transit network. |
| [RFC5340-RLSAF-20](#rfc5340-rlsaf-20) | Link Type 3 is reserved. |
| [RFC5340-RLSAF-21](#rfc5340-rlsaf-21) | Link Type 4 is a virtual link. |
| [RFC5340-RLSAF-22](#rfc5340-rlsaf-22) | The Metric field holds the cost of sending traffic out of this interface. |
| [RFC5340-RLSAF-23](#rfc5340-rlsaf-23) | The Interface ID field is 32 bits wide and holds the Interface ID of the described interface. |
| [RFC5340-RLSAF-24](#rfc5340-rlsaf-24) | The Neighbor Interface ID field is 32 bits wide and holds the Interface ID that the neighbor advertises in its Hello packets. |
| [RFC5340-RLSAF-25](#rfc5340-rlsaf-25) | For a transit link, the neighbor is the Designated Router. For other link types, it is the one adjacent neighbor. |
| [RFC5340-RLSAF-26](#rfc5340-rlsaf-26) | The Neighbor Router ID field is 32 bits wide and holds the Router ID of the neighbor. |
| [RFC5340-RLSAF-27](#rfc5340-rlsaf-27) | For a transit link, the neighbor of the Neighbor Router ID is the Designated Router. For other link types, it is the one adjacent neighbor. |
| [RFC5340-RLSAF-28](#rfc5340-rlsaf-28) | For a transit link, the Neighbor Interface ID and Neighbor Router ID together find the Network-LSA in the database. |
| [RFC5340-NLSAF-1](#rfc5340-nlsaf-1) | A Network-LSA has LS type 0x2002, that is U = 0, S2 = 0, S1 = 1 and function code 2. |
| [RFC5340-NLSAF-2](#rfc5340-nlsaf-2) | The router originates a Network-LSA for each broadcast and NBMA link in the area with two or more adjacent routers. |
| [RFC5340-NLSAF-3](#rfc5340-nlsaf-3) | The Designated Router of the link originates the Network-LSA. |
| [RFC5340-NLSAF-4](#rfc5340-nlsaf-4) | The Network-LSA lists all routers attached to the link, including the Designated Router. |
| [RFC5340-NLSAF-5](#rfc5340-nlsaf-5) | The Link State ID of a Network-LSA is the Interface ID that the Designated Router advertises in its Hello packets on the link. |
| [RFC5340-NLSAF-6](#rfc5340-nlsaf-6) | The distance from the network to all attached routers is zero, so the Network-LSA has no Metric fields. |
| [RFC5340-NLSAF-7](#rfc5340-nlsaf-7) | A Network-LSA has an 8-bit field of zeros followed by a 24-bit Options field. |
| [RFC5340-NLSAF-8](#rfc5340-nlsaf-8) | Each Attached Router field is 32 bits wide and holds the Router ID of an attached router. |
| [RFC5340-NLSAF-9](#rfc5340-nlsaf-9) | Only routers that are fully adjacent to the Designated Router are in the list, and the Designated Router lists itself. |
| [RFC5340-NLSAF-10](#rfc5340-nlsaf-10) | The number of routers in the list follows from the length field of the LSA header. |
| [RFC5340-LINKF-1](#rfc5340-linkf-1) | A Link-LSA has LS type 0x0008, that is U = 0, S2 = 0, S1 = 0 and function code 8. |
| [RFC5340-LINKF-2](#rfc5340-linkf-2) | The router originates a separate Link-LSA for each attached physical link. |
| [RFC5340-LINKF-3](#rfc5340-linkf-3) | The router never floods a Link-LSA beyond the associated link. |
| [RFC5340-LINKF-4](#rfc5340-linkf-4) | A Link-LSA gives the link-local address of the router to all other routers on the link. |
| [RFC5340-LINKF-5](#rfc5340-linkf-5) | A Link-LSA tells the other routers on the link the IPv6 prefixes of the link. |
| [RFC5340-LINKF-6](#rfc5340-linkf-6) | A Link-LSA lets the router give the Options bits for the Network-LSA that the Designated Router originates on a broadcast or NBMA link. |
| [RFC5340-LINKF-7](#rfc5340-linkf-7) | The Link State ID of a Link-LSA is the Interface ID of the originating router on the link. |
| [RFC5340-LINKF-8](#rfc5340-linkf-8) | A Link-LSA holds an 8-bit Rtr Priority field followed by a 24-bit Options field. |
| [RFC5340-LINKF-9](#rfc5340-linkf-9) | The Rtr Priority field holds the Router Priority of the interface that attaches the router to the link. |
| [RFC5340-LINKF-10](#rfc5340-linkf-10) | The Options field holds the Options bits that the router wants in the Network-LSA of the Designated Router. |
| [RFC5340-LINKF-11](#rfc5340-linkf-11) | The Link-local Interface Address field is 128 bits wide and holds the link-local address of the router on the link. |
| [RFC5340-LINKF-12](#rfc5340-linkf-12) | The # prefixes field is 32 bits wide and holds the number of IPv6 prefixes in the LSA. |
| [RFC5340-LINKF-13](#rfc5340-linkf-13) | The rest of the Link-LSA is a list of IPv6 prefixes of the link. |
| [RFC5340-LINKF-14](#rfc5340-linkf-14) | Each prefix in a Link-LSA has PrefixLength, PrefixOptions, a 16-bit field of zeros and the Address Prefix. |
| [RFC5340-IAPF-1](#rfc5340-iapf-1) | An Intra-Area-Prefix-LSA has LS type 0x2009, that is U = 0, S2 = 0, S1 = 1 and function code 9. |
| [RFC5340-IAPF-2](#rfc5340-iapf-2) | The router uses Intra-Area-Prefix-LSAs for the prefixes of a local router address, an attached stub network, or an attached transit network. |
| [RFC5340-IAPF-3](#rfc5340-iapf-3) | Router-LSAs and Network-LSAs carry no addressing information. The Intra-Area-Prefix-LSAs carry it. |
| [RFC5340-IAPF-4](#rfc5340-iapf-4) | A router can originate several Intra-Area-Prefix-LSAs for each router or transit network. |
| [RFC5340-IAPF-5](#rfc5340-iapf-5) | Each such LSA has its own Link State ID. |
| [RFC5340-IAPF-6](#rfc5340-iapf-6) | The # prefixes field is 16 bits wide and holds the number of IPv6 prefixes in the LSA. |
| [RFC5340-IAPF-7](#rfc5340-iapf-7) | The Referenced LS Type is 16 bits wide, and the Referenced Link State ID and Referenced Advertising Router are each 32 bits wide. Together they name the Router-LSA or Network-LSA that the prefixes belong to. |
| [RFC5340-IAPF-8](#rfc5340-iapf-8) | If the Referenced LS Type is 0x2001, the prefixes belong to a Router-LSA, the Referenced Link State ID is 0, and the Referenced Advertising Router is the Router ID of the originating router. |
| [RFC5340-IAPF-9](#rfc5340-iapf-9) | If the Referenced LS Type is 0x2002, the prefixes belong to a Network-LSA, the Referenced Link State ID is the Interface ID of the Designated Router, and the Referenced Advertising Router is its Router ID. |
| [RFC5340-IAPF-10](#rfc5340-iapf-10) | The rest of the LSA is a list of IPv6 prefixes of the router or transit link, with their costs. |
| [RFC5340-IAPF-11](#rfc5340-iapf-11) | Each prefix has PrefixLength, PrefixOptions and the Address Prefix, and a 16-bit Metric field between them. |
| [RFC5340-IAPF-12](#rfc5340-iapf-12) | The Metric field holds the cost of the prefix, in the same units as the interface costs in Router-LSAs. |

## STRUCT: Protocol data structures: area, interface, neighbor

### RFC5340-STRUCT-1

**The top-level data structures of OSPF for IPv6 are those of OSPFv2, with the changes of this section.**

> "The major OSPF data structures are the same for both IPv4 and IPv6:
> areas, interfaces, neighbors, the link-state database, and the
> routing table.  The top-level data structures for IPv6 remain those
> listed in Section 5 of [OSPFV2], with the following modifications:" — §4.1, `rfc5340.txt:774-777`

- Strength: description. Class: internal.
- Check idea: Start a router and read its state. Check that it keeps areas, interfaces, neighbors, a link-state database and a routing table.

### RFC5340-STRUCT-2

**The top-level data structure holds all LSAs of known LS type that have AS flooding scope.**

> "All LSAs with known LS type and AS flooding scope appear in the
> top-level data structure, instead of belonging to a specific area
> or link.  AS-external-LSAs are the only LSAs defined by this" — §4.1, `rfc5340.txt:779-781`

- Strength: description. Class: internal.
- Check idea: Flood an AS-external-LSA to the router. Check that the router keeps it outside every area and every link.

### RFC5340-STRUCT-3

**The top-level data structure also holds an LSA of unknown LS type with the U-bit set to 1 and AS flooding scope.**

> "LSAs with unknown LS" — §4.1, `rfc5340.txt:782`;

> "type, U-bit set to 1 (flood even when unrecognized), and AS
> flooding scope also appear in the top-level data structure." — §4.1, `rfc5340.txt:791-792`

- Strength: description. Class: internal.
- Check idea: Send the router an LSA of unknown type with U-bit 1 and AS scope. Check that the router keeps it and floods it to all areas.

### RFC5340-STRUCT-4

**The IPv6 area data structure holds all elements of the IPv4 area data structure.**

> "The IPv6 area data structure contains all elements defined for IPv4
> areas in Section 6 of [OSPFV2].  In addition, all LSAs of known type
> that have area flooding scope are contained in the IPv6 area data" — §4.1.1, `rfc5340.txt:796-798`

- Strength: description. Class: internal.
- Check idea: Configure an area. Check that it has the same elements as an OSPFv2 area, for example its address ranges and its interfaces.

### RFC5340-STRUCT-5

**The area data structure holds all LSAs of known type with area flooding scope: router-, network-, inter-area-prefix-, inter-area-router- and intra-area-prefix-LSAs.**

> "that have area flooding scope are contained in the IPv6 area data
> structure.  This always includes the following LSA types: router-
> LSAs, network-LSAs, inter-area-prefix-LSAs, inter-area-router-LSAs,
> and intra-area-prefix-LSAs.  LSAs with unknown LS type, U-bit set to" — §4.1.1, `rfc5340.txt:798-801`

- Strength: description. Class: internal.
- Check idea: Flood each of the five LSA types into an area. Check that the router stores each one in the database of that area.

### RFC5340-STRUCT-6

**The area data structure also holds an LSA of unknown LS type with the U-bit set to 1 and area scope.**

> "and intra-area-prefix-LSAs.  LSAs with unknown LS type, U-bit set to
> 1 (flood even when unrecognized), and area scope also appear in the
> area data structure.  NSSA-LSAs are also included in an NSSA area's" — §4.1.1, `rfc5340.txt:801-803`

- Strength: description. Class: internal.
- Check idea: Send the router an LSA of unknown type with U-bit 1 and area scope. Check that it is stored with the LSAs of the area and flooded in the area.

### RFC5340-STRUCT-7

**The data structure of an NSSA area also holds NSSA-LSAs.**

> "area data structure.  NSSA-LSAs are also included in an NSSA area's
> data structure." — §4.1.1, `rfc5340.txt:803-804`

- Strength: description. Class: internal.
- Check idea: Flood an NSSA-LSA in an NSSA area. Check that the router stores it in the database of that area.

### RFC5340-STRUCT-8

**Every interface has an Interface ID that identifies the interface within the router.**

> "Interface ID
> Every interface is assigned an Interface ID, which uniquely
> identifies the interface with the router.  For example, some" — §4.1.2, `rfc5340.txt:812-814`

- Strength: description. Class: internal.
- Check idea: Configure two interfaces on a router. Check that their Interface IDs in the packets and LSAs of the router are different.

### RFC5340-STRUCT-9

**An implementation may use the MIB-II IfIndex of the interface as its Interface ID.**

> "identifies the interface with the router.  For example, some
> implementations MAY be able to use the MIB-II IfIndex ([INTFMIB])
> as the Interface ID.  The Interface ID appears in Hello packets" — §4.1.2, `rfc5340.txt:814-816`

- Strength: may. Class: internal.
- Check idea: Read the Interface ID of an interface. Any value that is unique in the router is correct; the IfIndex is one allowed choice.

### RFC5340-STRUCT-10

**The Interface ID appears in the Hello packets of the interface, in the Link-LSA for the link and in the Router-LSA for the area.**

> "as the Interface ID.  The Interface ID appears in Hello packets
> sent out the interface, the link-local-LSA originated by the
> router for the attached link, and the router-LSA originated by the
> router-LSA for the associated area.  It will also serve as the" — §4.1.2, `rfc5340.txt:816-819`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets, the Link-LSA and the Router-LSA of one interface. Check that all three carry the same Interface ID.

### RFC5340-STRUCT-11

**The Interface ID is the Link State ID of the Network-LSA that the router originates when it is the Designated Router.**

> "router-LSA for the associated area.  It will also serve as the
> Link State ID for the network-LSA that the router will originate
> for the link if the router is elected Designated Router." — §4.1.2, `rfc5340.txt:819-821`

- Strength: description. Class: wire.
- Check idea: Make the router the Designated Router of a link. Check that the Link State ID of its Network-LSA equals its Interface ID on the link.

### RFC5340-STRUCT-12

**The Interface ID of a virtual link is independent of the Interface ID of the outgoing interface in the transit area.**

> "The Interface ID for a virtual link is independent of the
> Interface ID of the outgoing interface it traverses in the transit
> area." — §4.1.2, `rfc5340.txt:822-824`

- Strength: description. Class: internal.
- Check idea: Configure a virtual link. Check that its Interface ID need not equal the Interface ID of the interface that carries it.

### RFC5340-STRUCT-13

**Every interface has an Instance ID.**

> "Instance ID
> Every interface is assigned an Instance ID.  This should default" — §4.1.2, `rfc5340.txt:826-827`

- Strength: description. Class: internal.
- Check idea: Configure an interface. Check that Hello packets from it carry an Instance ID.

### RFC5340-STRUCT-14

**The Instance ID of an interface defaults to 0.**

> "Every interface is assigned an Instance ID.  This should default" — §4.1.2, `rfc5340.txt:827`

- Strength: should. Class: wire.
- Check idea: Configure an interface without an Instance ID. Check that the packets from it carry Instance ID 0.

### RFC5340-STRUCT-15

**A non-zero Instance ID is only needed on links with several separate communities of OSPF routers.**

> "to 0.  It is only necessary to assign a value other than 0 on
> those links that will contain multiple separate communities of
> OSPF routers.  For example, suppose that there are two communities" — §4.1.2, `rfc5340.txt:828-830`

- Strength: description. Class: internal.
- Check idea: Put two communities on one link, one with Instance ID 0 and one with Instance ID 1. Check that they keep separate.

### RFC5340-STRUCT-16

**The OSPF transmit and receive processing keeps routers with different Instance IDs on one link separate.**

> "The first community is assigned an Instance ID of 0 and all the
> routers in the first community will be assigned 0 as the Instance
> ID for interfaces connected to the ethernet segment.  An Instance
> ID of 1 is assigned to the other routers' interfaces connected to
> the ethernet segment.  The OSPF transmit and receive processing
> (see Section 4.2) will then keep the two communities separate." — §4.1.2, `rfc5340.txt:833-838`

- Strength: description. Class: end-to-end.
- Check idea: Connect routers with Instance ID 0 and routers with Instance ID 1 to one link. Check that no neighbor forms between the two groups.

### RFC5340-STRUCT-17

**All LSAs with link-local scope that the router originates or floods on a link belong to the interface structure of that link.**

> "List of LSAs with link-local scope
> All LSAs with link-local scope and that were originated/flooded on
> the link belong to the interface structure that connects to the
> link.  This includes the collection of the link's link-LSAs." — §4.1.2, `rfc5340.txt:847-850`

- Strength: description. Class: internal.
- Check idea: Flood a Link-LSA on a link. Check that the router keeps it only for that interface.

### RFC5340-STRUCT-18

**The source address of OSPF packets on an interface is almost always a link-local address.**

> "For IPv6, the IPv6 address appearing in the source of OSPF packets
> sent on the interface is almost always a link-local address.  The" — §4.1.2, `rfc5340.txt:853-854`

- Strength: description. Class: wire.
- Check idea: Capture packets from an interface that is not a virtual link. Check that the IPv6 source address is link-local.

### RFC5340-STRUCT-19

**A virtual link must use a global IPv6 address of the router as its IP interface address.**

> "one exception is for virtual links that MUST use one of the
> router's own global IPv6 addresses as IP interface address." — §4.1.2, `rfc5340.txt:855-856`

- Strength: must. Class: wire.
- Check idea: Capture packets of a virtual link. Check that the IPv6 source address is a global address of the router.

### RFC5340-STRUCT-20

**A router advertises the list of link prefixes of a link in Link-LSAs, for the Designated Router to advertise in Intra-Area-Prefix-LSAs.**

> "List of link prefixes
> A list of IPv6 prefixes can be configured for the attached link.
> These will be advertised by the router in link-LSAs, so that they
> can be advertised by the link's Designated Router in intra-area-
> prefix-LSAs." — §4.1.2, `rfc5340.txt:858-862`

- Strength: description. Class: end-to-end.
- Check idea: Configure a prefix on an attached link. Check that the router puts it into its Link-LSA and that the Designated Router puts it into an Intra-Area-Prefix-LSA.

### RFC5340-STRUCT-21

**Each interface has a single metric, the cost of sending packets on the interface.**

> "In OSPF for IPv6, each router interface has a single metric
> representing the cost of sending packets on the interface.  In
> addition, OSPF for IPv6 relies on the IP Authentication Header (see" — §4.1.2, `rfc5340.txt:864-866`

- Strength: description. Class: internal.
- Check idea: Configure a cost on an interface. Check that the metric in the LSAs for that interface equals the cost.

### RFC5340-STRUCT-22

**OSPF for IPv6 relies on the IP Authentication Header and the IP Encapsulating Security Payload, so an interface has no AuType and no authentication key.**

> "addition, OSPF for IPv6 relies on the IP Authentication Header (see
> [IPAUTH]) and the IP Encapsulating Security Payload (see [IPESP]) as
> described in [OSPFV3-AUTH] to ensure integrity and authentication/
> confidentiality of routing exchanges.  For this reason, AuType and
> Authentication key are not associated with IPv6 OSPF interfaces." — §4.1.2, `rfc5340.txt:866-870`

- Strength: description. Class: wire.
- Check idea: Capture OSPF packets on an interface. Check that the packet header has no AuType and no Authentication field.

### RFC5340-STRUCT-23

**The interface states, events and the interface state machine are those of RFC 2328 sections 9.1, 9.2 and 9.3.**

> "Interface states, events, and the interface state machine remain
> unchanged from IPv4 as documented in Sections 9.1, 9.2, and 9.3 of
> [OSPFV2] respectively.  The Designated Router and Backup Designated" — §4.1.2, `rfc5340.txt:872-874`

- Strength: description. Class: internal.
- Check idea: Bring an interface up, run each event of the OSPFv2 interface state machine and check that the states follow RFC 2328.

### RFC5340-STRUCT-24

**The election of the Designated Router and the Backup Designated Router is that of RFC 2328 section 9.4.**

> "[OSPFV2] respectively.  The Designated Router and Backup Designated
> Router election algorithm also remains unchanged from the IPv4
> election in Section 9.4 of [OSPFV2]." — §4.1.2, `rfc5340.txt:874-876`

- Strength: description. Class: end-to-end.
- Check idea: Start several routers on a broadcast link with different priorities and Router IDs. Check that the elected Designated Router and Backup Designated Router follow RFC 2328 section 9.4.

### RFC5340-STRUCT-25

**The neighbor structure collects the information for an adjacency, and each neighbor structure is bound to a single OSPF interface.**

> "The neighbor structure performs the same function in both IPv6 and
> IPv4.  Namely, it collects all information required to form an
> adjacency between two routers when such an adjacency becomes
> necessary.  Each neighbor structure is bound to a single OSPF
> interface.  The differences between the IPv6 neighbor structure and" — §4.1.3, `rfc5340.txt:880-884`

- Strength: description. Class: internal.
- Check idea: Connect one neighbor on two interfaces. Check that the router keeps two separate neighbor structures.

### RFC5340-STRUCT-26

**The router records the Interface ID that the neighbor advertises in its Hello packets.**

> "Neighbor's Interface ID
> The Interface ID that the neighbor advertises in its Hello packets
> must be recorded in the neighbor structure.  The router will
> include the neighbor's Interface ID in the router's router-LSA" — §4.1.3, `rfc5340.txt:888-891`

- Strength: must. Class: internal.
- Check idea: Send a Hello packet with an Interface ID. Check that the router later uses that value as the Neighbor Interface ID in its Router-LSA.

### RFC5340-STRUCT-27

**The router includes the Interface ID of the neighbor in its Router-LSA for a point-to-point link, a point-to-multipoint link, or a network where the neighbor is the Designated Router.**

> "include the neighbor's Interface ID in the router's router-LSA
> when either a) advertising a point-to-point or point-to-multipoint
> link to the neighbor or b) advertising a link to a network where
> the neighbor has become the Designated Router." — §4.1.3, `rfc5340.txt:891-894`

- Strength: description. Class: wire.
- Check idea: Form an adjacency with a neighbor. Check that the Neighbor Interface ID in the Router-LSA equals the Interface ID from the Hello packets of the neighbor.

### RFC5340-STRUCT-28

**The Neighbor IP address is the IPv6 source address of the OSPF packets of the neighbor, a link-local address on all links except virtual links.**

> "Neighbor IP address
> The neighbor's IPv6 address contained as the source address in
> OSPF for IPv6 packets.  This will be an IPv6 link-local address
> for all link types except virtual links." — §4.1.3, `rfc5340.txt:903-906`

- Strength: description. Class: internal.
- Check idea: Receive a Hello packet from a neighbor. Check that the router sends unicast packets to the link-local source address of that Hello packet.

### RFC5340-STRUCT-29

**The neighbor structure records the Designated Router of the neighbor as a Router ID.**

> "Neighbor's Designated Router
> The neighbor's choice of Designated Router is now encoded as a
> Router ID instead of as an IP address." — §4.1.3, `rfc5340.txt:908-910`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet with a Designated Router field. Check that the router reads the field as a Router ID, not as an address.

### RFC5340-STRUCT-30

**The neighbor structure records the Backup Designated Router of the neighbor as a Router ID.**

> "Neighbor's Backup Designated Router
> The neighbor's choice of Backup Designated Router is now encoded
> as a Router ID instead of as an IP address." — §4.1.3, `rfc5340.txt:912-914`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet with a Backup Designated Router field. Check that the router reads the field as a Router ID, not as an address.

### RFC5340-STRUCT-31

**The neighbor states, events and the neighbor state machine are those of RFC 2328 sections 10.1, 10.2 and 10.3.**

> "Neighbor states, events, and the neighbor state machine remain
> unchanged from IPv4 as documented in Sections 10.1, 10.2, and 10.3 of
> [OSPFV2] respectively.  The decision as to which adjacencies to form" — §4.1.3, `rfc5340.txt:916-918`

- Strength: description. Class: internal.
- Check idea: Run each event of the OSPFv2 neighbor state machine. Check that the states follow RFC 2328.

### RFC5340-STRUCT-32

**The decision which adjacencies to form is that of RFC 2328 section 10.4.**

> "[OSPFV2] respectively.  The decision as to which adjacencies to form
> also remains unchanged from the IPv4 logic documented in Section 10.4
> of [OSPFV2]." — §4.1.3, `rfc5340.txt:918-920`

- Strength: description. Class: end-to-end.
- Check idea: Connect routers on broadcast, point-to-point and other links. Check that the router forms the same adjacencies as RFC 2328 section 10.4 requires.

## PROC: Protocol packet processing: sending and receiving, Hello and Database Description packets

### RFC5340-PROC-1

**An OSPF for IPv6 packet travels in IPv6 headers, and the Next Header field of the encapsulating header is 89.**

> "OSPF for IPv6 runs directly over IPv6's network layer.  As such, it
> is encapsulated in one or more IPv6 headers with the Next Header
> field of the immediately encapsulating IPv6 header set to the value
> 89." — §4.2, `rfc5340.txt:924-927`

- Strength: description. Class: wire.
- Check idea: Capture an OSPF packet. Check that the Next Header field of the last IPv6 header before the OSPF header is 89.

### RFC5340-PROC-2

**The router sends OSPF packets along adjacencies only, except Hello packets.**

> "As for OSPF for IPv4, OSPF for IPv6 OSPF routing protocol packets are
> sent along adjacencies only (with the exception of Hello packets,
> which are used to discover the adjacencies).  OSPF packet types and" — §4.2, `rfc5340.txt:929-931`

- Strength: description. Class: wire.
- Check idea: Hold a neighbor in a state below Exchange. Check that the router sends it no Database Description, Link State Request, Link State Update or Link State Acknowledgment packet.

### RFC5340-PROC-3

**The OSPF packet types and their functions are the same for IPv4 and IPv6, and the Type field of the OSPF packet header encodes them.**

> "which are used to discover the adjacencies).  OSPF packet types and
> functions are the same in both IPv4 and IPv6, encoded by the Type
> field of the standard OSPF packet header." — §4.2, `rfc5340.txt:931-933`

- Strength: description. Class: encoding.
- Check idea: Capture the five packet types. Check that the Type field has the values of OSPFv2.

### RFC5340-PROC-4

**The router fills in the fields of the OSPF for IPv6 packet header as listed below when it sends a packet.**

> "When an IPv6 router sends an OSPF routing protocol packet, it fills
> in the fields of the standard OSPF for IPv6 packet header (see
> Appendix A.3.1) as follows:" — §4.2.1, `rfc5340.txt:937-939`

- Strength: description. Class: wire.
- Check idea: Capture every packet that the router sends. Check each header field against the next entries.

### RFC5340-PROC-5

**The Version field of a packet is set to 3.**

> "Version #
> Set to 3, the version number of the protocol as documented in this
> specification." — §4.2.1, `rfc5340.txt:941-943`

- Strength: description. Class: wire.
- Check idea: Capture a packet. Check that the Version field is 3.

### RFC5340-PROC-6

**The Type field holds the type of the OSPF packet.**

> "Type
> The type of OSPF packet, such as Link State Update or Hello
> packet." — §4.2.1, `rfc5340.txt:945-947`

- Strength: description. Class: wire.
- Check idea: Capture one packet of each type. Check that the Type field matches the packet body.

### RFC5340-PROC-7

**The Packet length field holds the length of the whole OSPF packet in bytes, with the header.**

> "Packet length
> The length of the entire OSPF packet in bytes, including the
> standard OSPF packet header." — §4.2.1, `rfc5340.txt:959-961`

- Strength: description. Class: wire.
- Check idea: Capture a packet. Check that the Packet length equals the number of bytes of the OSPF packet, the header included.

### RFC5340-PROC-8

**The Router ID field holds the Router ID of the router that sends the packet.**

> "Router ID
> The identity of the router itself (who is originating the packet)." — §4.2.1, `rfc5340.txt:963-964`

- Strength: description. Class: wire.
- Check idea: Capture a packet. Check that the Router ID field equals the Router ID of the sending router.

### RFC5340-PROC-9

**The Area ID field holds the area of the interface on which the router sends the packet.**

> "Area ID
> The OSPF area for the interface on which the packet is being sent." — §4.2.1, `rfc5340.txt:966-967`

- Strength: description. Class: wire.
- Check idea: Capture packets on interfaces of two areas. Check that the Area ID equals the area of the sending interface.

### RFC5340-PROC-10

**The Instance ID field holds the Instance ID of the interface on which the router sends the packet.**

> "Instance ID
> The OSPF Instance ID associated with the interface out of which
> the packet is being sent." — §4.2.1, `rfc5340.txt:969-971`

- Strength: description. Class: wire.
- Check idea: Configure Instance ID 5 on an interface. Check that the packets sent on it carry Instance ID 5.

### RFC5340-PROC-11

**The Checksum field holds the IPv6 upper-layer checksum over the whole OSPF packet and the IPv6 pseudo-header.**

> "Checksum
> The standard IPv6 Upper-Layer checksum (as described in Section
> 8.1 of [IPV6]) covering the entire OSPF packet and prepended IPv6
> pseudo-header (see Appendix A.3.1)." — §4.2.1, `rfc5340.txt:973-976`

- Strength: description. Class: encoding.
- Check idea: Capture a packet. Compute the upper-layer checksum with the pseudo-header. Check that it matches the Checksum field.

### RFC5340-PROC-12

**The router chooses the IPv6 source and destination addresses of OSPF packets as RFC 2328 section 8.1 says for IPv4.**

> "Selection of OSPF routing protocol packets' IPv6 source and
> destination addresses is performed identically to the IPv4 logic in
> Section 8.1 of [OSPFV2].  The IPv6 destination address is chosen from
> among the addresses AllSPFRouters, AllDRouters, and the Neighbor IP" — §4.2.1, `rfc5340.txt:978-981`

- Strength: description. Class: wire.
- Check idea: Send packets of each type. Check that the source and destination address choice follows RFC 2328 section 8.1.

### RFC5340-PROC-13

**The IPv6 destination address is AllSPFRouters, AllDRouters, or the Neighbor IP address of the other end of the adjacency.**

> "Section 8.1 of [OSPFV2].  The IPv6 destination address is chosen from
> among the addresses AllSPFRouters, AllDRouters, and the Neighbor IP
> address associated with the other end of the adjacency (which in
> IPv6, for all links except virtual links, is an IPv6 link-local
> address)." — §4.2.1, `rfc5340.txt:980-984`

- Strength: description. Class: wire.
- Check idea: Capture packets of each type. Check that every destination address is one of these three, and that the unicast one is a link-local address except on virtual links.

### RFC5340-PROC-14

**The sending of Link State Request and Link State Acknowledgment packets is as in RFC 2328 sections 10.9 and 13.5.**

> "The sending of Link State Request packets and Link State
> Acknowledgment packets remains unchanged from the IPv4 procedures
> documented in Sections 10.9 and 13.5 of [OSPFV2] respectively." — §4.2.1, `rfc5340.txt:986-988`

- Strength: description. Class: wire.
- Check idea: Request an LSA from the router, and send it an LSA to acknowledge. Check that the Link State Request and Link State Acknowledgment packets follow RFC 2328.

### RFC5340-PROC-15

**The sending of Hello packets follows RFC 2328 section 9.5, with the changes below.**

> "IPv6 changes the way OSPF Hello packets are sent in the following
> ways (compare to Section 9.5 of [OSPFV2]):" — §4.2.1.1, `rfc5340.txt:995-996`

- Strength: description. Class: wire.
- Check idea: Capture Hello packets. Check them against RFC 2328 section 9.5 and the next entries.

### RFC5340-PROC-16

**The router copies the Interface ID of the interface into the Hello packet before it sends the packet.**

> "Before the Hello packet is sent on an interface, the interface's
> Interface ID MUST be copied into the Hello packet." — §4.2.1.1, `rfc5340.txt:998-999`

- Strength: must. Class: wire.
- Check idea: Capture a Hello packet. Check that its Interface ID field equals the Interface ID of the sending interface.

### RFC5340-PROC-17

**The Hello packet has no Network Mask field.**

> "The Hello packet no longer contains an IP network mask since OSPF
> for IPv6 runs per-link instead of per-subnet." — §4.2.1.1, `rfc5340.txt:1001-1002`

- Strength: description. Class: encoding.
- Check idea: Capture a Hello packet. Check that no Network Mask field is present and that the fields start at the Interface ID.

### RFC5340-PROC-18

**A Hello packet names the Designated Router and the Backup Designated Router by Router ID.**

> "The choice of Designated Router and Backup Designated Router is
> now indicated within Hellos by their Router IDs instead of by
> their IP interface addresses.  Advertising the Designated Router" — §4.2.1.1, `rfc5340.txt:1004-1006`

- Strength: description. Class: wire.
- Check idea: Elect a Designated Router and a Backup Designated Router. Check that their Router IDs are in the Hello packets.

### RFC5340-PROC-19

**The router sets the Designated Router or Backup Designated Router field to 0.0.0.0 when none is chosen.**

> "their IP interface addresses.  Advertising the Designated Router
> (or Backup Designated Router) as 0.0.0.0 indicates that the
> Designated Router (or Backup Designated Router) has not yet been
> chosen." — §4.2.1.1, `rfc5340.txt:1006-1007`, `rfc5340.txt:1015-1017`

- Strength: description. Class: wire.
- Check idea: Capture Hello packets before the election ends. Check that both fields are 0.0.0.0.

### RFC5340-PROC-20

**The Options bits of a Hello packet that must be set correctly: the E-bit is set if and only if the interface attaches to a regular area.**

> "The Options field within Hello packets has moved around, getting
> larger in the process.  More Options bits are now possible.  Those
> that MUST be set correctly in Hello packets are as follows.  The
> E-bit is set if and only if the interface attaches to a regular
> area, i.e., not a stub or NSSA area.  Similarly, the N-bit is set" — §4.2.1.1, `rfc5340.txt:1019-1023`

- Strength: must. Class: wire.
- Check idea: Send Hello packets on an interface in a regular area, a stub area and an NSSA area. Check that the E-bit is set only in the regular area.

### RFC5340-PROC-21

**The N-bit of a Hello packet is set if and only if the interface attaches to an NSSA area.**

> "area, i.e., not a stub or NSSA area.  Similarly, the N-bit is set
> if and only if the interface attaches to an NSSA area (see
> [NSSA]).  Finally, the DC-bit is set if and only if the router" — §4.2.1.1, `rfc5340.txt:1023-1025`

- Strength: description. Class: wire.
- Check idea: Send Hello packets on an NSSA interface and on other interfaces. Check that the N-bit is set only on the NSSA interface.

### RFC5340-PROC-22

**The DC-bit of a Hello packet is set if and only if the router wants to suppress future Hello packets on the interface.**

> "[NSSA]).  Finally, the DC-bit is set if and only if the router
> wishes to suppress the sending of future Hellos over the interface
> (see [DEMAND]).  Unrecognized bits in the Hello packet's Options" — §4.2.1.1, `rfc5340.txt:1025-1027`

- Strength: description. Class: wire.
- Check idea: Configure demand circuit behavior on an interface. Check that the DC-bit is set in its Hello packets, and clear otherwise.

### RFC5340-PROC-23

**The router clears the unrecognized bits of the Options field of a Hello packet.**

> "(see [DEMAND]).  Unrecognized bits in the Hello packet's Options
> field should be cleared." — §4.2.1.1, `rfc5340.txt:1027-1028`

- Strength: should. Class: wire.
- Check idea: Capture Hello packets. Check that all Options bits that the router does not define are 0.

### RFC5340-PROC-24

**The sending of Hello packets on NBMA networks is the same as in RFC 2328 section 9.5.1.**

> "Sending Hello packets on NBMA networks proceeds for IPv6 in exactly
> the same way as for IPv4, as documented in Section 9.5.1 of [OSPFV2]." — §4.2.1.1, `rfc5340.txt:1030-1031`

- Strength: description. Class: wire.
- Check idea: Configure an NBMA interface with neighbors. Check that the Hello packets go out as RFC 2328 section 9.5.1 says.

### RFC5340-PROC-25

**The sending of Database Description packets follows RFC 2328 section 10.8, with the change below.**

> "The sending of Database Description packets differs from Section 10.8
> of [OSPFV2] in the following ways:" — §4.2.1.2, `rfc5340.txt:1035-1036`

- Strength: description. Class: wire.
- Check idea: Capture Database Description packets. Check them against RFC 2328 section 10.8 and the next entries.

### RFC5340-PROC-26

**The DC-bit of a Database Description packet is set if and only if the router wants to suppress Hello packets on the interface.**

> "The Options field within Database Description packets has moved
> around, getting larger in the process.  More Options bits are now
> possible.  Those that MUST be set correctly in Database
> Description packets are as follows.  The DC-bit is set if and only
> if the router wishes to suppress the sending of Hellos over the
> interface (see [DEMAND]).  Unrecognized bits in the Database" — §4.2.1.2, `rfc5340.txt:1038-1043`

- Strength: must. Class: wire.
- Check idea: Configure demand circuit behavior on an interface. Check that the DC-bit is set in its Database Description packets, and clear otherwise.

### RFC5340-PROC-27

**The router clears the unrecognized bits of the Options field of a Database Description packet.**

> "interface (see [DEMAND]).  Unrecognized bits in the Database
> Description packet's Options field should be cleared." — §4.2.1.2, `rfc5340.txt:1043-1044`

- Strength: should. Class: wire.
- Check idea: Capture Database Description packets. Check that all Options bits that the router does not define are 0.

### RFC5340-PROC-28

**The router marks a received OSPF packet with the interface on which it arrived.**

> "Whenever a router receives an OSPF protocol packet, it is marked with
> the interface on which it was received.  For routers that have" — §4.2.2, `rfc5340.txt:1048-1049`

- Strength: description. Class: internal.
- Check idea: Receive packets on two interfaces. Check that the router handles each packet for the interface where it arrived.

### RFC5340-PROC-29

**The router performs the tests on the encapsulating IPv6 headers before it passes the packet to OSPF.**

> "In order for the packet to be passed to OSPF for processing, the
> following tests must be performed on the encapsulating IPv6 headers:" — §4.2.2, `rfc5340.txt:1059-1060`

- Strength: description. Class: end-to-end.
- Check idea: Send packets that fail one of the next three tests. Check that the router ignores them.

### RFC5340-PROC-30

**The IP destination address of the packet must be a unicast address of the receiving interface, AllSPFRouters, AllDRouters, or a global address for virtual links.**

> "The packet's IP destination address MUST be one of the IPv6
> unicast addresses associated with the receiving interface (this
> includes link-local addresses), one of the IPv6 multicast
> addresses AllSPFRouters or AllDRouters, or an IPv6 global address
> (for virtual links)." — §4.2.2, `rfc5340.txt:1071-1075`

- Strength: must. Class: end-to-end.
- Check idea: Send a Hello packet to an address that is none of these. Check that the router does not create a neighbor.

### RFC5340-PROC-31

**The Next Header field of the encapsulating IPv6 header must specify OSPF, value 89.**

> "The Next Header field of the immediately encapsulating IPv6 header
> MUST specify the OSPF protocol (89)." — §4.2.2, `rfc5340.txt:1077-1078`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with another Next Header value. Check that the router discards it.

### RFC5340-PROC-32

**The router processes and verifies all encapsulating IP Authentication Headers and IP Encapsulating Security Payloads.**

> "Any encapsulating IP Authentication Headers (see [IPAUTH]) and the
> IP Encapsulating Security Payloads (see [IPESP]) MUST be processed
> and/or verified to ensure integrity and authentication/
> confidentiality of OSPF routing exchanges.  This is described in
> [OSPFV3-AUTH]." — §4.2.2, `rfc5340.txt:1080-1084`

- Strength: must. Class: end-to-end.
- Check idea: Send packets with a wrong authentication value. Check that the router discards them.

### RFC5340-PROC-33

**The fields of the OSPF packet header must match those configured for the receiving interface, or the router discards the packet.**

> "After processing the encapsulating IPv6 headers, the OSPF packet
> header is processed.  The fields specified in the header must match
> those configured for the receiving OSPFv3 interface.  If they do not,
> the packet SHOULD be discarded:" — §4.2.2, `rfc5340.txt:1086-1089`

- Strength: should. Class: end-to-end.
- Check idea: Send a packet with a header field that does not match. Check that the router discards it.

### RFC5340-PROC-34

**The version number field must specify version 3.**

> "The version number field MUST specify protocol version 3." — §4.2.2, `rfc5340.txt:1091`

- Strength: must. Class: end-to-end.
- Check idea: Send a Hello packet with Version 2. Check that the router creates no neighbor.

### RFC5340-PROC-35

**The router verifies the IPv6 upper-layer checksum over the whole OSPF packet and the pseudo-header.**

> "The IPv6 Upper-Layer checksum (as described in Section 8.1 of
> [IPV6]), covering the entire OSPF packet and prepended IPv6
> pseudo-header, must be verified (see Appendix A.3.1)." — §4.2.2, `rfc5340.txt:1093-1095`

- Strength: description. Class: end-to-end.
- Check idea: Send a Hello packet with a wrong checksum. Check that the router creates no neighbor.

### RFC5340-PROC-36

**The router verifies the Area ID and the Instance ID in the header, and discards the packet if both cases below fail.**

> "The Area ID and Instance ID found in the OSPF header must be
> verified.  If both of the following cases fail, the packet should
> be discarded.  The Area ID and Instance ID specified in the header
> must either:" — §4.2.2, `rfc5340.txt:1097-1100`

- Strength: should. Class: end-to-end.
- Check idea: Send a packet with an Area ID that matches neither case. Check that the router discards it.

### RFC5340-PROC-37

**Case 1: the Area ID and Instance ID match one Area ID and Interface Instance ID of the receiving link.**

> "1.  Match one of the Area ID(s) and Interface Instance ID(s) for
> the receiving link.  Unlike IPv4, the IPv6 source address is" — §4.2.2, `rfc5340.txt:1102-1103`

- Strength: description. Class: end-to-end.
- Check idea: Send a Hello packet with matching Area ID and Instance ID. Check that the router accepts it.

### RFC5340-PROC-38

**The IPv6 source address of a packet need not lie in the same subnet as the receiving link.**

> "the receiving link.  Unlike IPv4, the IPv6 source address is
> not restricted to lie within the same IPv6 subnet as the
> receiving link.  IPv6 OSPF runs per-link instead of per-IP-
> subnet." — §4.2.2, `rfc5340.txt:1103-1106`

- Strength: description. Class: end-to-end.
- Check idea: Send a Hello packet with a link-local source address from outside any configured prefix. Check that the router accepts it.

### RFC5340-PROC-39

**Case 2: the receiving router is an ABR and the Router ID in the packet is the other end of a configured virtual link.**

> "2.  Match the backbone area and other criteria for a configured
> virtual link.  The receiving router must be an ABR (Area
> Border Router) and the Router ID specified in the packet (the
> source router) must be the other end of a configured virtual
> link.  Additionally, the receiving link must have an OSPFv3" — §4.2.2, `rfc5340.txt:1108-1112`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with the backbone Area ID from the Router ID of a virtual link end. Check that the receiving ABR accepts it.

### RFC5340-PROC-40

**Case 2 also needs an OSPFv3 interface in the transit area of the virtual link, and the Instance ID must match that of the virtual link.**

> "link.  Additionally, the receiving link must have an OSPFv3
> interface that attaches to the virtual link's configured
> transit area and the Instance ID must match the virtual link's
> Instance ID.  If all of these checks succeed, the packet is" — §4.2.2, `rfc5340.txt:1112-1115`

- Strength: must. Class: end-to-end.
- Check idea: Send a virtual link packet with another Instance ID. Check that the router discards it.

### RFC5340-PROC-41

**If all checks of case 2 succeed, the router accepts the packet and associates it with the virtual link and the backbone area.**

> "Instance ID.  If all of these checks succeed, the packet is
> accepted and is associated with the virtual link (and the
> backbone area)." — §4.2.2, `rfc5340.txt:1115-1117`

- Strength: description. Class: internal.
- Check idea: Send a valid virtual link packet. Check that the router handles it as a packet of the virtual link.

### RFC5340-PROC-42

**The router does not process locally originated packets, except for multiple interfaces attached to the same link.**

> "Locally originated packets SHOULD NOT be processed by OSPF except
> for support of multiple interfaces attached to the same link as
> described in Section 4.9.  Locally originated packets have a
> source address equal to one of the router's local addresses." — §4.2.2, `rfc5340.txt:1127-1130`

- Strength: should not. Class: end-to-end.
- Check idea: Send the router a copy of its own Hello packet. Check that it creates no neighbor from it.

### RFC5340-PROC-43

**The router accepts a packet to AllDRouters only if the receiving interface is in state DR or Backup.**

> "Packets whose IPv6 destination is AllDRouters should only be
> accepted if the state of the receiving OSPFv3 interface is DR or
> Backup (see Section 9.1 [OSPFV2])." — §4.2.2, `rfc5340.txt:1132-1134`

- Strength: should. Class: end-to-end.
- Check idea: Send a packet to AllDRouters to an interface in state DROther. Check that the router discards it.

### RFC5340-PROC-44

**A Hello packet goes to the Hello packet processing of section 4.2.2.1.**

> "If the packet type is Hello, it should then be further processed by
> the Hello packet processing as described in Section 4.2.2.1.  All" — §4.2.2, `rfc5340.txt:1140-1141`

- Strength: description. Class: end-to-end.
- Check idea: Send a Hello packet. Check that the router handles it as 4.2.2.1 says.

### RFC5340-PROC-45

**The router sends and receives all other packet types only on adjacencies, so a neighbor of the router must send them.**

> "the Hello packet processing as described in Section 4.2.2.1.  All
> other packet types are sent/received only on adjacencies.  This means
> that the packet must have been sent by one of the router's active
> neighbors.  The neighbor is identified by the Router ID appearing in" — §4.2.2, `rfc5340.txt:1141-1144`

- Strength: description. Class: end-to-end.
- Check idea: Send a Database Description packet from a router that is no neighbor. Check that the router does not reply.

### RFC5340-PROC-46

**The router identifies the neighbor by the Router ID in the OSPF header of the packet.**

> "neighbors.  The neighbor is identified by the Router ID appearing in
> the received packet's OSPF header.  Packets not matching any active" — §4.2.2, `rfc5340.txt:1144-1145`

- Strength: description. Class: internal.
- Check idea: Send packets with the Router ID of a known neighbor. Check that the router assigns them to that neighbor.

### RFC5340-PROC-47

**The router discards a packet that matches no active neighbor.**

> "the received packet's OSPF header.  Packets not matching any active
> neighbor are discarded." — §4.2.2, `rfc5340.txt:1145-1146`

- Strength: description. Class: end-to-end.
- Check idea: Send a Link State Update packet with an unknown Router ID. Check that the router discards it.

### RFC5340-PROC-48

**The receive processing of Database Description, Link State Request and Link State Acknowledgment packets follows RFC 2328 sections 10.6, 10.7 and 13.7, with the exception below.**

> "The receive processing of Database Description packets, Link State
> Request packets, and Link State Acknowledgment packets is almost
> identical to the IPv4 procedures documented in Sections 10.6, 10.7,
> and 13.7 of [OSPFV2] respectively with the exceptions noted below." — §4.2.2, `rfc5340.txt:1148-1151`

- Strength: description. Class: end-to-end.
- Check idea: Send each of the three packet types. Check that the router acts as RFC 2328 sections 10.6, 10.7 and 13.7 say.

### RFC5340-PROC-49

**The router processes an LSA with unknown LS type and acceptable flooding scope in a Database Description packet like an LSA of known type.**

> "LSAs with unknown LS types in Database Description packets that
> have an acceptable flooding scope are processed the same as LSAs
> with known LS types.  In OSPFv2 [OSPFV2], these would result in" — §4.2.2, `rfc5340.txt:1153-1155`

- Strength: description. Class: end-to-end.
- Check idea: Send a Database Description packet that lists an LSA of unknown type with acceptable scope. Check that the router does not end the adjacency and requests the LSA.

### RFC5340-PROC-50

**The receive processing of Hello packets follows RFC 2328 section 10.5, with the changes below.**

> "The receive processing of Hello packets differs from Section 10.5 of
> [OSPFV2] in the following ways:" — §4.2.2.1, `rfc5340.txt:1164-1165`

- Strength: description. Class: end-to-end.
- Check idea: Send Hello packets. Check them against RFC 2328 section 10.5 and the next entries.

### RFC5340-PROC-51

**On all link types the router identifies neighbors only by their OSPF Router ID.**

> "On all link types (e.g., broadcast, NBMA, point-to-point, etc.),
> neighbors are identified solely by their OSPF Router ID.  For all
> link types except virtual links, the Neighbor IP address is set to" — §4.2.2.1, `rfc5340.txt:1167-1169`

- Strength: description. Class: internal.
- Check idea: Send Hello packets from one Router ID with two source addresses. Check that the router keeps one neighbor.

### RFC5340-PROC-52

**On all links except virtual links, the router sets the Neighbor IP address to the IPv6 source address of the received Hello packet.**

> "link types except virtual links, the Neighbor IP address is set to
> the IPv6 source address in the IPv6 header of the received OSPF
> Hello packet." — §4.2.2.1, `rfc5340.txt:1169-1171`

- Strength: description. Class: internal.
- Check idea: Receive a Hello packet. Check that the router sends unicast packets to its source address.

### RFC5340-PROC-53

**The Hello packet has no Network Mask field.**

> "There is no longer a Network Mask field in the Hello packet." — §4.2.2.1, `rfc5340.txt:1173`

- Strength: description. Class: encoding.
- Check idea: Send a Hello packet with the IPv6 layout. Check that the router reads the fields without a Network Mask.

### RFC5340-PROC-54

**The router reads the Designated Router and Backup Designated Router of the neighbor as OSPF Router IDs.**

> "The neighbor's choice of Designated Router and Backup Designated
> Router is now encoded as an OSPF Router ID instead of an IP
> interface address." — §4.2.2.1, `rfc5340.txt:1183-1185`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet that names a Designated Router by Router ID. Check that the router elects with that Router ID.

## RT: The routing table structure

### RFC5340-RT-1

**The routing table has entries for IPv6 address prefixes and for AS boundary routers.**

> "The routing table used by OSPF for IPv4 is defined in Section 11 of
> [OSPFV2].  For IPv6, there are analogous routing table entries: there
> are routing table entries for IPv6 address prefixes and also for AS
> boundary routers.  The latter routing table entries are only used to" — §4.3, `rfc5340.txt:1189-1192`

- Strength: description. Class: internal.
- Check idea: Learn prefixes and an AS boundary router. Check that the routing table has an entry for each prefix and for the router.

### RFC5340-RT-2

**The entries for AS boundary routers only hold intermediate results of the routing table build.**

> "boundary routers.  The latter routing table entries are only used to
> hold intermediate results during the routing table build process (see
> Section 4.8)." — §4.3, `rfc5340.txt:1192-1194`

- Strength: description. Class: internal.
- Check idea: Learn an AS boundary router. Check that no IP forwarding path uses its entry directly.

### RFC5340-RT-3

**Each area has a separate routing table that holds the intermediate results of the shortest-path calculation.**

> "Also, to hold the intermediate results during the shortest-path
> calculation for each area, there is a separate routing table for each
> area holding the following entries:" — §4.3, `rfc5340.txt:1196-1198`

- Strength: description. Class: internal.
- Check idea: Run the calculation in two areas. Check that the results of one area do not change the table of the other.

### RFC5340-RT-4

**The table of an area has an entry for each router in the area, identified by its Router ID, with the shortest paths to it.**

> "An entry for each router in the area.  Routers are identified by
> their OSPF Router ID.  These routing table entries hold the set of
> shortest paths through a given area to a given router, which in
> turn allows calculation of paths to the IPv6 prefixes advertised
> by that router in intra-area-prefix-LSAs.  If the router is also" — §4.3, `rfc5340.txt:1200-1204`

- Strength: description. Class: internal.
- Check idea: Run the calculation in an area. Check that every router of the area has an entry with its shortest paths.

### RFC5340-RT-5

**The entries for routers are also used to calculate paths for inter-area prefixes when the router is an area border router.**

> "an area border router, these entries are also used to calculate
> paths for inter-area address prefixes.  If in addition the router" — §4.3, `rfc5340.txt:1205-1206`

- Strength: description. Class: end-to-end.
- Check idea: Advertise an inter-area prefix from an area border router. Check that the path to the prefix uses the path to that router.

### RFC5340-RT-6

**The entry of the other endpoint of a virtual link describes the cost and viability of the virtual link.**

> "paths for inter-area address prefixes.  If in addition the router
> is the other endpoint of a virtual link, the routing table entry
> describes the cost and viability of the virtual link." — §4.3, `rfc5340.txt:1206-1208`

- Strength: description. Class: internal.
- Check idea: Configure a virtual link. Check that its cost equals the cost of the path to the other endpoint.

### RFC5340-RT-7

**The table of an area has an entry for each transit link, identified by the Interface ID and the Router ID of the Designated Router.**

> "An entry for each transit link in the area.  Transit links have
> associated network-LSAs.  Both the transit link and the network-
> LSA are identified by a combination of the Designated Router's
> Interface ID on the link and the Designated Router's OSPF Router
> ID.  These routing table entries allow later calculation of paths" — §4.3, `rfc5340.txt:1210-1214`

- Strength: description. Class: internal.
- Check idea: Run the calculation on a link with a Designated Router. Check that the Network-LSA of the link has an entry with that identity.

### RFC5340-RT-8

**The transit link entries allow later calculation of paths to prefixes in Intra-Area-Prefix-LSAs for the link.**

> "ID.  These routing table entries allow later calculation of paths
> to IP prefixes advertised for the transit link in intra-area-
> prefix-LSAs." — §4.3, `rfc5340.txt:1214-1216`

- Strength: description. Class: end-to-end.
- Check idea: Advertise a prefix for a transit link. Check that the router installs a route to it through the link.

### RFC5340-RT-9

**The fields of the IPv4 routing table entry remain valid: optional capabilities, path type, cost, type 2 cost, link state origin, next hop and advertising routers.**

> "The fields in the IPv4 OSPF routing table (see Section 11 of
> [OSPFV2]) remain valid for IPv6: optional capabilities (routers
> only), path type, cost, type 2 cost, link state origin, and for each
> of the equal cost paths to the destination, the next-hop and
> advertising routers." — §4.3, `rfc5340.txt:1218-1222`

- Strength: description. Class: internal.
- Check idea: Install a route. Check that it has path type, cost, next hop and advertising routers for each equal cost path.

### RFC5340-RT-10

**The link state origin of a route is the Router-LSA or Network-LSA that produced the entry, directly or indirectly.**

> "For IPv6, the link-state origin field in the routing table entry is
> the router-LSA or network-LSA that has directly or indirectly
> produced the routing table entry.  For example, if the routing table
> entry describes a route to an IPv6 prefix, the link state origin is
> the router-LSA or network-LSA that is listed in the body of the
> intra-area-prefix-LSA that has produced the route (see
> Appendix A.4.10)." — §4.3, `rfc5340.txt:1224-1230`

- Strength: description. Class: internal.
- Check idea: Install a route from an Intra-Area-Prefix-LSA. Check that the link state origin is the Router-LSA or Network-LSA that the Intra-Area-Prefix-LSA lists.

### RFC5340-RT-11

**The routing table lookup during IP forwarding is the same for IPv6 as for IPv4.**

> "Routing table lookup (i.e., determining the best matching routing
> table entry during IP forwarding) is the same for IPv6 as for IPv4." — §4.3.1, `rfc5340.txt:1241-1242`

- Strength: description. Class: end-to-end.
- Check idea: Install overlapping prefixes. Check that a packet uses the entry with the longest matching prefix.

## LSA: The LSA header and the link-state database

### RFC5340-LSA-1

**The LSAs do not encode Type of Service.**

> "LSAs and intra-area-prefix-LSAs).  Type of Service (TOS) has been
> removed from the OSPFv2 specification [OSPFV2] and is not encoded
> within OSPF for IPv6's LSAs." — §4.4, `rfc5340.txt:1253-1255`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs. Check that none has TOS fields or TOS metrics.

### RFC5340-LSA-2

**All LSAs begin with a standard 20-byte LSA header.**

> "In both IPv4 and IPv6, all OSPF LSAs begin with a standard 20-byte
> LSA header.  However, the contents of this 20-byte header have" — §4.4.1, `rfc5340.txt:1262-1263`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of every type. Check that each begins with a header of 20 bytes.

### RFC5340-LSA-3

**The LS age, Advertising Router, LS sequence number, LS checksum and length fields of the header are as in RFC 2328.**

> "changed in IPv6.  The LS age, Advertising Router, LS Sequence Number,
> LS checksum, and length fields within the LSA header remain
> unchanged, as documented in Sections 12.1.1, 12.1.5, 12.1.6, 12.1.7,
> and A.4.1 of [OSPFV2], respectively.  However, the following fields" — §4.4.1, `rfc5340.txt:1264-1267`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check that these fields have the layout and meaning of RFC 2328.

### RFC5340-LSA-4

**The LSA header has no Options field. The Options field is in the body of Router-LSAs, Network-LSAs, Inter-Area-Router-LSAs and Link-LSAs.**

> "The Options field has been removed from the standard 20-byte LSA
> header and moved into the body of router-LSAs, network-LSAs,
> inter-area-router-LSAs, and link-LSAs.  The size of the Options" — §4.4.1, `rfc5340.txt:1271-1273`

- Strength: description. Class: encoding.
- Check idea: Capture these four LSA types. Check that Options is in the body and that the header has no Options field.

### RFC5340-LSA-5

**The Options field is 24 bits wide.**

> "inter-area-router-LSAs, and link-LSAs.  The size of the Options
> field has increased from 8 to 24 bits, and some of the bit
> definitions have changed (see Appendix A.2).  Additionally, a" — §4.4.1, `rfc5340.txt:1273-1275`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that its Options field is 24 bits wide.

### RFC5340-LSA-6

**Each prefix in the body of an LSA has a separate PrefixOptions field of 8 bits.**

> "definitions have changed (see Appendix A.2).  Additionally, a
> separate PrefixOptions field, 8 bits in length, is attached to
> each prefix advertised within the body of an LSA." — §4.4.1, `rfc5340.txt:1275-1277`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA with prefixes. Check that each prefix has a PrefixOptions field of 8 bits.

### RFC5340-LSA-7

**The LS type field is 16 bits wide. The high-order bit codes the handling of unknown types and the next two bits code the flooding scope.**

> "LS type
> The size of the LS type field has increased from 8 to 16 bits,
> with high-order bit encoding the handling of unknown types and the
> next two bits encoding flooding scope.  See Appendix A.4.2.1 for
> the current coding of the LS type field." — §4.4.1, `rfc5340.txt:1279-1283`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check that LS type is 16 bits wide and that the U-bit and the S bits are in the positions of Appendix A.4.2.1.

### RFC5340-LSA-8

**The Link State ID is 32 bits wide.**

> "Link State ID
> The Link State ID remains at 32 bits in length.  However, except" — §4.4.1, `rfc5340.txt:1295-1296`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check that the Link State ID is 32 bits wide.

### RFC5340-LSA-9

**Except for Network-LSAs and Link-LSAs, the Link State ID has no addressing meaning.**

> "The Link State ID remains at 32 bits in length.  However, except
> for network-LSAs and link-LSAs, the Link State ID has shed any
> addressing semantics.  For example, an IPv6 router originating" — §4.4.1, `rfc5340.txt:1296-1298`

- Strength: description. Class: wire.
- Check idea: Originate AS-external-LSAs. Check that their Link State IDs need not relate to the prefix.

### RFC5340-LSA-10

**The Link State ID of other LSAs only separates several LSAs of the same originating router.**

> "addressing semantics.  For example, an IPv6 router originating
> multiple AS-external-LSAs could start by assigning the first a
> Link State ID of 0.0.0.1, the second a Link State ID of 0.0.0.2,
> and so on.  Instead of the IPv4 behavior of encoding the network
> number within the AS-external-LSA's Link State ID, the IPv6 Link
> State ID simply serves as a way to differentiate multiple LSAs
> originated by the same router." — §4.4.1, `rfc5340.txt:1298-1304`

- Strength: description. Class: wire.
- Check idea: Originate two AS-external-LSAs. Check that their Link State IDs are different.

### RFC5340-LSA-11

**The Link State ID of a Network-LSA is the Interface ID of the Designated Router on the link.**

> "For network-LSAs, the Link State ID is set to the Designated
> Router's Interface ID on the link.  When a router originates a" — §4.4.1, `rfc5340.txt:1305-1306`

- Strength: description. Class: wire.
- Check idea: Capture a Network-LSA. Check that its Link State ID equals the Interface ID of the Designated Router.

### RFC5340-LSA-12

**The Link State ID of a Link-LSA equals the Interface ID of the originating router on the link.**

> "Router's Interface ID on the link.  When a router originates a
> link-LSA for a given link, its Link State ID is set equal to the
> router's Interface ID on the link." — §4.4.1, `rfc5340.txt:1306-1308`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA. Check that its Link State ID equals the Interface ID of the originating router.

### RFC5340-LSA-13

**An LSA is identified by its LS type, Link State ID and Advertising Router fields.**

> "In IPv6, as in IPv4, individual LSAs are identified by a combination
> of their LS type, Link State ID, and Advertising Router fields." — §4.4.2, `rfc5340.txt:1312-1313`

- Strength: description. Class: internal.
- Check idea: Flood two LSAs that differ in one of these fields. Check that the router keeps both.

### RFC5340-LSA-14

**The most recent of two LSA instances has the higher LS sequence number. LS checksum and LS age break a tie.**

> "Given two instances of an LSA, the most recent instance is determined
> by examining the LSAs' LS sequence number, using LS checksum and LS
> age as tiebreakers (see Section 13.1 of [OSPFV2])." — §4.4.2, `rfc5340.txt:1314-1316`

- Strength: description. Class: internal.
- Check idea: Flood two instances of one LSA with different sequence numbers. Check that the router keeps the higher one.

### RFC5340-LSA-15

**The router keeps an LSA with AS flooding scope in the top-level structure, if its LS type is known or its U-bit is 1.**

> "In IPv6, the link-state database is split across three separate data
> structures.  LSAs with AS flooding scope are contained within the
> top-level OSPF data structure (see Section 4.1) as long as either
> their LS type is known or their U-bit is 1 (flood even when
> unrecognized); this includes the AS-external-LSAs.  LSAs with area" — §4.4.2, `rfc5340.txt:1318-1322`

- Strength: description. Class: internal.
- Check idea: Flood an AS-external-LSA. Check that the router keeps it and floods it to all areas.

### RFC5340-LSA-16

**The router keeps an LSA with area flooding scope in the area structure, if its LS type is known or its U-bit is 1.**

> "unrecognized); this includes the AS-external-LSAs.  LSAs with area
> flooding scope are contained within the appropriate area structure
> (see Section 4.1.1) as long as either their LS type is known or their
> U-bit is 1 (flood even when unrecognized); this includes router-LSAs,
> network-LSAs, inter-area-prefix-LSAs, inter-area-router-LSAs, NSSA-
> LSAs, and intra-area-prefix-LSAs.  LSAs with an unknown LS type, the" — §4.4.2, `rfc5340.txt:1322-1327`

- Strength: description. Class: internal.
- Check idea: Flood a Router-LSA in an area. Check that the router keeps it only for that area.

### RFC5340-LSA-17

**The router keeps an LSA with unknown LS type and U-bit 0, or with link-local scope, in the interface structure.**

> "LSAs, and intra-area-prefix-LSAs.  LSAs with an unknown LS type, the
> U-bit set to 0, and/or link-local flooding scope are contained within
> the appropriate interface structure (see Section 4.1.2); this
> includes link-LSAs." — §4.4.2, `rfc5340.txt:1327-1330`

- Strength: description. Class: internal.
- Check idea: Send an LSA of unknown type with U-bit 0, and a Link-LSA. Check that the router keeps each only for the interface of arrival.

### RFC5340-LSA-18

**To look up or install an LSA, the router first uses the LS type and the context of the LSA, then the type, Link State ID and Advertising Router.**

> "To look up or install an LSA in the database, you first examine the
> LS type and the LSA's context (i.e., the area or link to which the
> LSA belongs).  This information allows you to find the correct
> database of LSAs where you then search based on the LSA's type, Link
> State ID, and Advertising Router." — §4.4.2, `rfc5340.txt:1332-1336`

- Strength: description. Class: internal.
- Check idea: Install LSAs with the same identifiers in two areas. Check that the router keeps them separate.

## ORIG: Originating LSAs, and the LSA options

### RFC5340-ORIG-1

**To reoriginate an LSA, the router increments the LS sequence number, sets the LS age to 0 and calculates the LS checksum.**

> "The process of reoriginating an LSA in IPv6 is the same as in IPv4:
> the LSA's LS sequence number is incremented, its LS age is set to 0,
> its LS checksum is calculated, and the LSA is added to the link state" — §4.4.3, `rfc5340.txt:1353-1355`

- Strength: description. Class: wire.
- Check idea: Cause an LSA to be reoriginated. Check that the sequence number is one higher, the age is 0 and the checksum is correct.

### RFC5340-ORIG-2

**The router adds the reoriginated LSA to the link state database and floods it on the appropriate interfaces.**

> "its LS checksum is calculated, and the LSA is added to the link state
> database and flooded on the appropriate interfaces." — §4.4.3, `rfc5340.txt:1355-1356`

- Strength: description. Class: end-to-end.
- Check idea: Cause an LSA to be reoriginated. Check that the neighbors receive it in a Link State Update packet.

### RFC5340-ORIG-3

**The events of RFC 2328 section 12.4 cause LSAs to be reoriginated, with the additional events below.**

> "The list of events causing LSAs to be reoriginated for IPv4 is given
> in Section 12.4 of [OSPFV2].  The following events and/or actions are
> added for IPv6:" — §4.4.3, `rfc5340.txt:1358-1360`

- Strength: description. Class: end-to-end.
- Check idea: Cause each event of RFC 2328 section 12.4. Check that the router reoriginates the LSAs.

### RFC5340-ORIG-4

**When the state or Interface ID of an interface changes, the router may originate or flush its Link-LSA, Router-LSAs and Intra-Area-Prefix-LSAs.**

> "The state or interface ID of one of the router's interfaces
> changes.  The router may need to (re)originate or flush its link-
> LSA and one or more router-LSAs and/or intra-area-prefix-LSAs.  If
> the router is the Designated Router, the router may also need to" — §4.4.3, `rfc5340.txt:1362-1365`

- Strength: may. Class: end-to-end.
- Check idea: Change the Interface ID of an interface. Check that the router floods new or flushed LSAs of these types.

### RFC5340-ORIG-5

**When the state or Interface ID of an interface changes, the Designated Router may originate or flush the Network-LSA of the interface.**

> "the router is the Designated Router, the router may also need to
> (re)originate and/or flush the network-LSA corresponding to the
> interface." — §4.4.3, `rfc5340.txt:1365-1367`

- Strength: may. Class: end-to-end.
- Check idea: Change the state of a Designated Router interface. Check that it floods a new or flushed Network-LSA.

### RFC5340-ORIG-6

**When the Designated Router of a link changes, the router may originate or flush the Network-LSA, Router-LSAs and Intra-Area-Prefix-LSAs.**

> "The identity of a link's Designated Router changes.  The router
> may need to (re)originate or flush the link's network-LSA and one
> or more router-LSAs and/or intra-area-prefix-LSAs." — §4.4.3, `rfc5340.txt:1369-1371`

- Strength: may. Class: end-to-end.
- Check idea: Change the Designated Router of a link. Check that the router floods new Router-LSAs and, as needed, a new Network-LSA.

### RFC5340-ORIG-7

**When a neighbor changes to or from Full state, the router may originate or flush the Network-LSA, Router-LSAs and Intra-Area-Prefix-LSAs.**

> "A neighbor transitions to/from" — §4.4.3, `rfc5340.txt:1373`;

> "state.  The router may need to (re)originate or flush the link's network-LSA and one
> or more router-LSAs and/or intra-area-prefix-LSAs." — §4.4.3, `rfc5340.txt:1373-1375`

- Strength: may. Class: end-to-end.
- Check idea: Bring a neighbor to Full state. Check that the router floods updated Router-LSAs.

### RFC5340-ORIG-8

**When the Interface ID of a neighbor changes, the router may originate a new Router-LSA for the area.**

> "The Interface ID of a neighbor changes.  This may cause a new
> instance of a router-LSA to be originated for the associated area." — §4.4.3, `rfc5340.txt:1377-1378`

- Strength: may. Class: end-to-end.
- Check idea: Change the Interface ID in the Hello packets of a neighbor. Check that the router floods a new Router-LSA.

### RFC5340-ORIG-9

**When a prefix is added to or deleted from an attached link, the router reoriginates its Link-LSA, or its Intra-Area-Prefix-LSA if it is the only router on the link.**

> "A new prefix is added to an attached link, or a prefix is deleted
> (both through configuration).  This causes the router to
> reoriginate its link-LSA for the link or, if it is the only router
> attached to the link, causes the router to reoriginate an intra-
> area-prefix-LSA." — §4.4.3, `rfc5340.txt:1380-1384`

- Strength: description. Class: end-to-end.
- Check idea: Add a prefix to a link. Check that the router floods a new Link-LSA, or a new Intra-Area-Prefix-LSA when it is alone on the link.

### RFC5340-ORIG-10

**When a new Link-LSA changes the prefixes of a link, the Designated Router originates a new Intra-Area-Prefix-LSA.**

> "A new link-LSA is received, causing the link's collection of
> prefixes to change.  If the router is the Designated Router for
> the link, it originates a new intra-area-prefix-LSA." — §4.4.3, `rfc5340.txt:1386-1388`

- Strength: description. Class: end-to-end.
- Check idea: Send a Link-LSA with a new prefix to the Designated Router. Check that it floods a new Intra-Area-Prefix-LSA.

### RFC5340-ORIG-11

**When a new Link-LSA changes the logical OR of the options of the adjacent routers, the Designated Router originates a new Network-LSA.**

> "A new link-LSA is received, causing the logical OR of LSA options
> advertised by adjacent routers on the link to change.  If the
> router is the Designated Router for the link, it originates a new
> network-LSA." — §4.4.3, `rfc5340.txt:1390-1393`

- Strength: description. Class: end-to-end.
- Check idea: Send a Link-LSA with a new option bit to the Designated Router. Check that it floods a new Network-LSA.

### RFC5340-ORIG-12

**The router sets the V6-bit of the LSA options unless it does not take part in transit IPv6 routing.**

> "The Options field in LSAs should be coded as follows.  The V6-bit
> should be set unless the router will not participate in transit IPv6" — §4.4.3.1, `rfc5340.txt:1479-1480`

- Strength: should. Class: wire.
- Check idea: Capture LSAs of a normal router. Check that the V6-bit is set.

### RFC5340-ORIG-13

**The router clears the E-bit if and only if the attached area is a stub or NSSA area.**

> "should be set unless the router will not participate in transit IPv6
> routing.  The E-bit should be clear if and only if the attached area
> is an OSPF stub or OSPF NSSA area.  The E-bit should always be set in" — §4.4.3.1, `rfc5340.txt:1480-1482`

- Strength: should. Class: wire.
- Check idea: Capture LSAs for a regular area, a stub area and an NSSA area. Check that the E-bit is clear only in the last two.

### RFC5340-ORIG-14

**The E-bit is always set in LSAs with AS flooding scope.**

> "is an OSPF stub or OSPF NSSA area.  The E-bit should always be set in
> AS scoped LSAs.  The N-bit should be set if and only if the attached" — §4.4.3.1, `rfc5340.txt:1482-1483`

- Strength: should. Class: wire.
- Check idea: Capture an AS-external-LSA. Check that the E-bit is set.

### RFC5340-ORIG-15

**The N-bit is set if and only if the attached area is an NSSA area.**

> "AS scoped LSAs.  The N-bit should be set if and only if the attached
> area is an OSPF NSSA area.  The R-bit should be set unless the router" — §4.4.3.1, `rfc5340.txt:1483-1484`

- Strength: should. Class: wire.
- Check idea: Capture LSAs for an NSSA area and for another area. Check that the N-bit is set only for the NSSA area.

### RFC5340-ORIG-16

**The R-bit is set unless the router does not take part in any transit routing.**

> "area is an OSPF NSSA area.  The R-bit should be set unless the router
> will not participate in any transit routing.  The DC-bit should be" — §4.4.3.1, `rfc5340.txt:1484-1485`

- Strength: should. Class: wire.
- Check idea: Capture LSAs of a normal router. Check that the R-bit is set.

### RFC5340-ORIG-17

**The DC-bit is set if and only if the router can process the DoNotAge bit in the LS age field.**

> "will not participate in any transit routing.  The DC-bit should be
> set if and only if the router can correctly process the DoNotAge bit
> when it appears in the LS age field of LSAs (see [DEMAND]).  All" — §4.4.3.1, `rfc5340.txt:1485-1487`

- Strength: should. Class: wire.
- Check idea: Capture LSAs of a router that supports demand circuits. Check that the DC-bit is set.

### RFC5340-ORIG-18

**The router clears all unrecognized bits of the Options field.**

> "when it appears in the LS age field of LSAs (see [DEMAND]).  All
> unrecognized bits in the Options field should be cleared." — §4.4.3.1, `rfc5340.txt:1487-1488`

- Strength: should. Class: wire.
- Check idea: Capture LSAs. Check that all undefined Options bits are 0.

### RFC5340-ORIG-19

**The router examines the V6-bit and the R-bit only in Router-LSAs during the shortest-path calculation.**

> "The V6-bit and R-bit are only examined in Router-LSAs during the SPF
> computation.  In other LSA types containing options, they are set for
> informational purposes only." — §4.4.3.1, `rfc5340.txt:1490-1492`

- Strength: description. Class: end-to-end.
- Check idea: Send a Network-LSA with the R-bit clear. Check that the routes through that link do not change.

## RLSA: Router-LSAs

### RFC5340-RLSA-1

**The LS type of a Router-LSA is 0x2001.**

> "The LS type of a router-LSA is set to the value 0x2001.  Router-LSAs
> have area flooding scope.  A router MAY originate one or more router-" — §4.4.3.2, `rfc5340.txt:1496-1497`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that LS type is 0x2001.

### RFC5340-RLSA-2

**Router-LSAs have area flooding scope.**

> "have area flooding scope.  A router MAY originate one or more router-" — §4.4.3.2, `rfc5340.txt:1497`

- Strength: description. Class: end-to-end.
- Check idea: Originate a Router-LSA. Check that the router floods it only in its area.

### RFC5340-RLSA-3

**A router may originate one or more Router-LSAs for an area.**

> "have area flooding scope.  A router MAY originate one or more router-
> LSAs for a given area.  Each router-LSA contains an integral number" — §4.4.3.2, `rfc5340.txt:1497-1498`

- Strength: may. Class: wire.
- Check idea: Describe more interfaces than one LSA holds. Check that the router originates more than one Router-LSA.

### RFC5340-RLSA-4

**Each Router-LSA contains a whole number of interface descriptions.**

> "LSAs for a given area.  Each router-LSA contains an integral number
> of interface descriptions.  Taken together, the collection of router-
> LSAs originated by the router for an area describes the collected" — §4.4.3.2, `rfc5340.txt:1498-1500`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that the body is a whole number of link descriptions.

### RFC5340-RLSA-5

**Together, the Router-LSAs of a router for an area describe the states of all its interfaces in the area, and the Link State IDs tell them apart.**

> "LSAs originated by the router for an area describes the collected
> states of all the router's interfaces attached to the area.  When
> multiple router-LSAs are used, they are distinguished by their Link
> State ID fields." — §4.4.3.2, `rfc5340.txt:1500-1503`

- Strength: description. Class: wire.
- Check idea: Capture all Router-LSAs of a router for an area. Check that they have different Link State IDs and cover every interface in the area.

### RFC5340-RLSA-6

**The router capability bits V, E and B are set as RFC 2328 section 12.4.1 says.**

> "To the left of the Options field, the router capability bits V, E,
> and B should be set according to Section 12.4.1 of [OSPFV2]." — §4.4.3.2, `rfc5340.txt:1505-1506`

- Strength: should. Class: wire.
- Check idea: Make the router an area border router and an AS boundary router. Check the B and E bits of its Router-LSA.

### RFC5340-RLSA-7

**Each link description is 16 bytes long, with the fields Type, Metric, Interface ID, Neighbor Interface ID and Neighbor Router ID.**

> "description is 16 bytes long, consisting of five fields: (link) Type," — §4.4.3.2, `rfc5340.txt:1510`;

> "Metric, Interface ID, Neighbor Interface ID, and Neighbor Router ID" — §4.4.3.2, `rfc5340.txt:1519`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that each link description is 16 bytes long, with these five fields.

### RFC5340-RLSA-8

**The Router-LSA does not describe an interface in state Down or Loopback.**

> "Interfaces in the state" — §4.4.3.2, `rfc5340.txt:1520`;

> "are not described (although looped back interfaces can contribute
> prefixes to intra-area-prefix-LSAs)" — §4.4.3.2, `rfc5340.txt:1521-1522`

- Strength: description. Class: wire.
- Check idea: Set an interface to Down state and to Loopback state. Check that the Router-LSA has no link description for it.

### RFC5340-RLSA-9

**The Router-LSA does not describe an interface without full adjacencies, except for multiple Standby Interfaces.**

> "prefixes to intra-area-prefix-LSAs), nor are interfaces without any
> full adjacencies described (except in the case of multiple Standby
> Interfaces as described in Section 4.9).  All other interfaces to the" — §4.4.3.2, `rfc5340.txt:1522-1524`

- Strength: description. Class: wire.
- Check idea: Connect an interface with no neighbor. Check that the Router-LSA has no link description for it.

### RFC5340-RLSA-10

**All other interfaces to the area add zero, one or more link descriptions, by interface type.**

> "Interfaces as described in Section 4.9).  All other interfaces to the
> area add zero, one, or more link descriptions.  The number and
> content of these depend on the interface type.  Within each link" — §4.4.3.2, `rfc5340.txt:1524-1526`

- Strength: description. Class: wire.
- Check idea: Bring up interfaces of each type. Check the number of link descriptions for each.

### RFC5340-RLSA-11

**In each link description, the Metric is the output cost of the interface and the Interface ID is the OSPF Interface ID of the interface.**

> "content of these depend on the interface type.  Within each link
> description, the Metric field is always set to the interface's output
> cost, and the Interface ID field is set to the interface's OSPF
> Interface ID." — §4.4.3.2, `rfc5340.txt:1526-1529`

- Strength: description. Class: wire.
- Check idea: Configure a cost on an interface. Check that every link description for it has that Metric and that Interface ID.

### RFC5340-RLSA-12

**On a point-to-point interface with a fully adjacent neighbor, the router adds a Type 1 link description with the Interface ID and Router ID of the neighbor.**

> "Point-to-point interfaces
> If the neighboring router is fully adjacent, add a Type 1 link
> description (point-to-point).  The Neighbor Interface ID field is
> set to the Interface ID advertised by the neighbor in its Hello
> packets, and the Neighbor Router ID field is set to the neighbor's
> Router ID." — §4.4.3.2, `rfc5340.txt:1531-1536`

- Strength: description. Class: wire.
- Check idea: Make a point-to-point neighbor fully adjacent. Check the Type 1 description, the Neighbor Interface ID and the Neighbor Router ID.

### RFC5340-RLSA-13

**On a broadcast or NBMA interface, the router adds a single Type 2 link description if it is fully adjacent to the Designated Router, or is the Designated Router and fully adjacent to one other router.**

> "Broadcast and NBMA interfaces
> If the router is fully adjacent to the link's Designated Router or
> if the router itself is the Designated Router and is fully
> adjacent to at least one other router, add a single Type 2 link" — §4.4.3.2, `rfc5340.txt:1538-1541`

- Strength: description. Class: wire.
- Check idea: Form adjacencies on a broadcast link. Check that the router adds exactly one Type 2 link description, and none when the conditions fail.

### RFC5340-RLSA-14

**In the Type 2 link description, the Neighbor Interface ID is the Interface ID of the Designated Router and the Neighbor Router ID is its Router ID.**

> "adjacent to at least one other router, add a single Type 2 link
> description (transit network).  The Neighbor Interface ID field is
> set to the Interface ID advertised by the Designated Router in its
> Hello packets, and the Neighbor Router ID field is set to the
> Designated Router's Router ID." — §4.4.3.2, `rfc5340.txt:1541-1545`

- Strength: description. Class: wire.
- Check idea: Read the Type 2 link description. Check these two fields against the Hello packets of the Designated Router.

### RFC5340-RLSA-15

**On a virtual link with a fully adjacent neighbor, the router adds a Type 4 link description with the Interface ID and Router ID of the neighbor.**

> "Virtual links
> If the neighboring router is fully adjacent, add a Type 4 link
> description (virtual).  The Neighbor Interface ID field is set to
> the Interface ID advertised by the neighbor in its Hello packets,
> and the Neighbor Router ID field is set to the neighbor's Router
> ID.  Note that the output cost of a virtual link is calculated" — §4.4.3.2, `rfc5340.txt:1547-1552`

- Strength: description. Class: wire.
- Check idea: Make the neighbor of a virtual link fully adjacent. Check the Type 4 description and its Neighbor fields.

### RFC5340-RLSA-16

**The router calculates the output cost of a virtual link during the routing table calculation.**

> "ID.  Note that the output cost of a virtual link is calculated
> during the routing table calculation (see Section 4.7)." — §4.4.3.2, `rfc5340.txt:1552-1553`

- Strength: description. Class: internal.
- Check idea: Change the path cost in the transit area. Check that the metric of the virtual link description follows it.

### RFC5340-RLSA-17

**On a point-to-multipoint interface, the router adds a separate Type 1 link description for each fully adjacent neighbor, with the Interface ID and Router ID of that neighbor.**

> "Point-to-Multipoint interfaces
> For each fully adjacent neighbor associated with the interface,
> add a separate Type 1 link description (point-to-point) with the
> Neighbor Interface ID field set to the Interface ID advertised by
> the neighbor in its Hello packets and the Neighbor Router ID field
> set to the neighbor's Router ID." — §4.4.3.2, `rfc5340.txt:1555-1560`

- Strength: description. Class: wire.
- Check idea: Connect two fully adjacent neighbors to one point-to-multipoint interface. Check that the Router-LSA has two Type 1 descriptions.

### RFC5340-RLSA-18

**Host routes for stub networks do not appear in the Router-LSA. They are in Intra-Area-Prefix-LSAs.**

> "Host routes for stub networks no longer appear in the router-LSA.
> Rather, they are included in intra-area-prefix-LSAs." — §4.4.3.2, `rfc5340.txt:1600-1601`

- Strength: description. Class: wire.
- Check idea: Attach a host route stub network. Check that the Router-LSA has no entry for it and that an Intra-Area-Prefix-LSA has.

## NLSA: Network-LSAs

### RFC5340-NLSA-1

**The LS type of a Network-LSA is 0x2002.**

> "The LS type of a network-LSA is set to the value 0x2002.  Network-
> LSAs have area flooding scope.  A network-LSA is originated for every" — §4.4.3.3, `rfc5340.txt:1605-1606`

- Strength: description. Class: encoding.
- Check idea: Capture a Network-LSA. Check that LS type is 0x2002.

### RFC5340-NLSA-2

**Network-LSAs have area flooding scope.**

> "LSAs have area flooding scope.  A network-LSA is originated for every" — §4.4.3.3, `rfc5340.txt:1606`

- Strength: description. Class: end-to-end.
- Check idea: Originate a Network-LSA. Check that the router floods it only in its area.

### RFC5340-NLSA-3

**The router originates a Network-LSA for every broadcast or NBMA link that has an elected Designated Router fully adjacent with at least one other router.**

> "LSAs have area flooding scope.  A network-LSA is originated for every
> broadcast or NBMA link with an elected Designated Router that is
> fully adjacent with at least one other router on the link.  The
> network-LSA is originated by the link's Designated Router and lists" — §4.4.3.3, `rfc5340.txt:1606-1609`

- Strength: description. Class: wire.
- Check idea: Elect a Designated Router and form one full adjacency. Check that it originates a Network-LSA, and none before the adjacency is full.

### RFC5340-NLSA-4

**The Designated Router originates the Network-LSA, and the LSA lists all routers with which the Designated Router is fully adjacent.**

> "network-LSA is originated by the link's Designated Router and lists
> all routers on the link with which it is fully adjacent." — §4.4.3.3, `rfc5340.txt:1609-1610`

- Strength: description. Class: wire.
- Check idea: Capture the Network-LSA. Check that the Attached Routers are the fully adjacent routers and the originating router.

### RFC5340-NLSA-5

**The procedure to originate Network-LSAs is that of RFC 2328 section 12.4.2, with the exceptions below.**

> "The procedure for originating network-LSAs in IPv6 is the same as the
> IPv4 procedure documented in Section 12.4.2 of [OSPFV2], with the
> following exceptions:" — §4.4.3.3, `rfc5340.txt:1612-1614`

- Strength: description. Class: wire.
- Check idea: Originate a Network-LSA. Check it against RFC 2328 section 12.4.2 and the next entries.

### RFC5340-NLSA-6

**The Link State ID of a Network-LSA is the Interface ID of the Designated Router on the link.**

> "An IPv6 network-LSA's Link State ID is set to the Interface ID of
> the Designated Router on the link." — §4.4.3.3, `rfc5340.txt:1616-1617`

- Strength: description. Class: wire.
- Check idea: Capture a Network-LSA. Check that its Link State ID equals the Interface ID of the Designated Router.

### RFC5340-NLSA-7

**A Network-LSA has no Network Mask.**

> "IPv6 network-LSAs do not contain a Network Mask.  All addressing" — §4.4.3.3, `rfc5340.txt:1619`

- Strength: description. Class: encoding.
- Check idea: Capture a Network-LSA. Check that no Network Mask field is present.

### RFC5340-NLSA-8

**The addressing information of a link is in Intra-Area-Prefix-LSAs that the Designated Router originates.**

> "IPv6 network-LSAs do not contain a Network Mask.  All addressing
> information formerly contained in the IPv4 network-LSA has now
> been consigned to intra-Area-Prefix-LSAs originated by the link's
> Designated Router." — §4.4.3.3, `rfc5340.txt:1619-1622`

- Strength: description. Class: wire.
- Check idea: Capture the LSAs of a Designated Router. Check that the prefixes of the link are in an Intra-Area-Prefix-LSA.

### RFC5340-NLSA-9

**The Options field of a Network-LSA is the logical OR of the Options fields of the Link-LSAs of the fully adjacent neighbors.**

> "The Options field in the network-LSA is set to the logical OR of
> the Options fields contained within the link's associated link-
> LSAs corresponding to fully adjacent neighbors.  In this way, the
> network link exhibits a capability when at least one fully
> adjacent neighbor on the link requests that the capability be
> advertised." — §4.4.3.3, `rfc5340.txt:1631-1636`

- Strength: description. Class: wire.
- Check idea: Give one neighbor a Link-LSA with an option bit. Check that the Network-LSA has that bit set once that neighbor is fully adjacent.

## LINK: Link-LSAs

### RFC5340-LINK-1

**The LS type of a link-LSA is 0x0008.**

> "The LS type of a link-LSA is set to the value 0x0008." — §4.4.3.8, `rfc5340.txt:1886`

- Strength: description. Class: encoding.
- Check idea: Receive a link-LSA from a router. Check that the LS type field holds 0x0008.

### RFC5340-LINK-2

**A link-LSA has link-local flooding scope.**

> "Link-LSAs have
> link-local flooding scope." — §4.4.3.8, `rfc5340.txt:1886-1887`

- Strength: description. Class: wire.
- Check idea: Make a router originate a link-LSA. Check that the router sends it only on the link it belongs to and that the neighbors do not flood it on other links.

### RFC5340-LINK-3

**The router originates a separate link-LSA for each attached link that supports two or more routers.**

> "A router originates a separate link-LSA
> for each attached link that supports two or more (including the
> originating router itself) routers." — §4.4.3.8, `rfc5340.txt:1887-1889`

- Strength: description. Class: wire.
- Check idea: Attach a router to two links that each support two routers. Check that the router originates one link-LSA for each link.

### RFC5340-LINK-4

**The router should not originate link-LSAs for virtual links.**

> "originating router itself) routers.  Link-LSAs SHOULD NOT be
> originated for virtual links." — §4.4.3.8, `rfc5340.txt:1889-1890`

- Strength: should not. Class: wire.
- Check idea: Configure a virtual link on the router. Check that the router originates no link-LSA for the virtual link.

### RFC5340-LINK-5

**The Link State ID of a link-LSA is the Interface ID of the router on the link.**

> "o  The Link State ID is set to the router's Interface ID on Link L." — §4.4.3.8, `rfc5340.txt:1913`

- Strength: description. Class: wire.
- Check idea: Receive a link-LSA from the router. Check that the Link State ID equals the Interface ID that the router uses for that link in its Hello packets.

### RFC5340-LINK-6

**The router puts the Router Priority of its interface into the link-LSA.**

> "o  The Router Priority of the router's interface to Link L is
> inserted into the link-LSA." — §4.4.3.8, `rfc5340.txt:1915-1916`

- Strength: description. Class: wire.
- Check idea: Set a Router Priority on the interface. Check that the link-LSA of that link carries the same priority.

### RFC5340-LINK-7

**The Options field of the link-LSA shows the capabilities of the router.**

> "o  The link-LSA's Options field is set to reflect the router's
> capabilities.  On multi-access links, the Designated Router will" — §4.4.3.8, `rfc5340.txt:1918-1919`

- Strength: description. Class: wire.
- Check idea: Receive the link-LSA of the router. Check that the Options field matches the capabilities of the router.

### RFC5340-LINK-8

**The Designated Router ORs the Options fields of the link-LSAs of all fully adjacent neighbors in the network-LSA of the link.**

> "capabilities.  On multi-access links, the Designated Router will
> logically OR the link-LSA Options fields for all fully adjacent
> neighbors in Link L's network-LSA." — §4.4.3.8, `rfc5340.txt:1919-1921`

- Strength: description. Class: end-to-end.
- Check idea: Make several routers fully adjacent to the Designated Router with different Options. Check that the Options field of the network-LSA is the logical OR of the link-LSA Options fields.

### RFC5340-LINK-9

**The router puts its link-local address on the link into the link-LSA.**

> "o  The router inserts its link-local address on Link L into the link-
> LSA.  This information will be used when the other routers on Link" — §4.4.3.8, `rfc5340.txt:1923-1924`

- Strength: description. Class: wire.
- Check idea: Receive the link-LSA of the router. Check that the Link-local Interface Address field holds the link-local address of the router on that link.

### RFC5340-LINK-10

**The router adds each IPv6 prefix configured on the link to the link-LSA with PrefixLength, PrefixOptions and Address Prefix.**

> "o  Each IPv6 address prefix that has been configured on Link L is
> added to the link-LSA by specifying values for the PrefixLength,
> PrefixOptions, and Address Prefix fields." — §4.4.3.8, `rfc5340.txt:1927-1929`

- Strength: description. Class: wire.
- Check idea: Configure two prefixes on the link. Check that the link-LSA lists both, each with a PrefixLength, PrefixOptions and Address Prefix field.

### RFC5340-LINK-11

**The router installs a new link-LSA in the data structure of the interface.**

> "After building a link-LSA for a given link, the router installs the
> link-LSA into the associated interface data structure" — §4.4.3.8, `rfc5340.txt:1931-1932`

- Strength: description. Class: internal.
- Check idea: Make the router build a link-LSA. Check that the interface keeps the link-LSA in its own list of link-LSAs.

### RFC5340-LINK-12

**The router floods the new link-LSA on the link.**

> "and floods the
> link-LSA on the link." — §4.4.3.8, `rfc5340.txt:1932-1933`

- Strength: description. Class: wire.
- Check idea: Make the router build a link-LSA. Check that the router sends it in a Link State Update packet on the link.

### RFC5340-LINK-13

**The other routers on the link receive the link-LSA and do not flood it on other links.**

> "link-LSA on the link.  All other routers on the link will receive the
> link-LSA, but they will not flood the link-LSA on other links." — §4.4.3.8, `rfc5340.txt:1933-1934`

- Strength: description. Class: wire.
- Check idea: Connect the neighbor to a second link. Check that the neighbor sends the link-LSA of the router on no other link.

### RFC5340-LINK-14

**The router may suppress the link-LSA when LinkLSASuppression is configured and the interface is not broadcast or NBMA.**

> "If LinkLSASuppression is configured for the interface and the
> interface type is not broadcast or NBMA, origination of the link-LSA
> may be suppressed.  This implies that other routers on the link will" — §4.4.3.8, `rfc5340.txt:1936-1938`

- Strength: may. Class: wire.
- Check idea: Configure link-LSA suppression on a point-to-point interface. Check that the router may send no link-LSA on that link. Repeat on a broadcast link and check that the router sends a link-LSA.

## IAP: Intra-Area-Prefix-LSAs

### RFC5340-IAP-1

**The LS type of an Intra-Area-Prefix-LSA is 0x2009.**

> "The LS type of an intra-area-prefix-LSA is set to the value 0x2009." — §4.4.3.9, `rfc5340.txt:1985`

- Strength: description. Class: encoding.
- Check idea: Receive an Intra-Area-Prefix-LSA. Check that the LS type field holds 0x2009.

### RFC5340-IAP-2

**An Intra-Area-Prefix-LSA has area flooding scope.**

> "The LS type of an intra-area-prefix-LSA is set to the value 0x2009.
> Intra-area-prefix-LSAs have area flooding scope.  An intra-area-" — §4.4.3.9, `rfc5340.txt:1985-1986`

- Strength: description. Class: wire.
- Check idea: Make a router originate an Intra-Area-Prefix-LSA. Check that the routers flood it in the whole area and not outside the area.

### RFC5340-IAP-3

**An Intra-Area-Prefix-LSA lists the prefixes of a transit network through a network-LSA or the prefixes of a router through a router-LSA.**

> "Intra-area-prefix-LSAs have area flooding scope.  An intra-area-
> prefix-LSA has one of two functions.  It either associates a list of
> IPv6 address prefixes with a transit network link by referencing a
> network-LSA, or associates a list of IPv6 address prefixes with a
> router by referencing a router-LSA.  A stub link's prefixes are" — §4.4.3.9, `rfc5340.txt:1986-1990`

- Strength: description. Class: wire.
- Check idea: Receive Intra-Area-Prefix-LSAs. Check that each one refers to a network-LSA or to a router-LSA.

### RFC5340-IAP-4

**The prefixes of a stub link belong to the attached router.**

> "router by referencing a router-LSA.  A stub link's prefixes are
> associated with its attached router." — §4.4.3.9, `rfc5340.txt:1990-1991`

- Strength: description. Class: wire.
- Check idea: Attach a stub link to a router. Check that the prefixes of the stub link are in an Intra-Area-Prefix-LSA that refers to the router-LSA of the router.

### RFC5340-IAP-5

**A router may originate several Intra-Area-Prefix-LSAs for one area.**

> "A router MAY originate multiple intra-area-prefix-LSAs for a given
> area.  Each intra-area-prefix-LSA has a unique Link State ID and" — §4.4.3.9, `rfc5340.txt:1993-1994`

- Strength: may. Class: wire.
- Check idea: Give a router many prefixes in one area. Check that the router may originate more than one Intra-Area-Prefix-LSA for the area.

### RFC5340-IAP-6

**Each Intra-Area-Prefix-LSA has a unique Link State ID.**

> "area.  Each intra-area-prefix-LSA has a unique Link State ID and" — §4.4.3.9, `rfc5340.txt:1994`

- Strength: description. Class: wire.
- Check idea: Receive two Intra-Area-Prefix-LSAs from one router. Check that their Link State ID values differ.

### RFC5340-IAP-7

**Each Intra-Area-Prefix-LSA holds a whole number of prefix descriptions.**

> "area.  Each intra-area-prefix-LSA has a unique Link State ID and
> contains an integral number of prefix descriptions." — §4.4.3.9, `rfc5340.txt:1994-1995`

- Strength: description. Class: encoding.
- Check idea: Receive an Intra-Area-Prefix-LSA. Check that the LSA length equals the header plus the "# prefixes" count of complete prefix descriptions.

### RFC5340-IAP-8

**The Designated Router of a link originates one or more Intra-Area-Prefix-LSAs for the prefixes of the link.**

> "A link's Designated Router originates one or more intra-area-prefix-
> LSAs to advertise the link's prefixes throughout the area.  For a" — §4.4.3.9, `rfc5340.txt:1997-1998`

- Strength: description. Class: wire.
- Check idea: Make a router the Designated Router of a link with prefixes. Check that the router originates an Intra-Area-Prefix-LSA that lists these prefixes.

### RFC5340-IAP-9

**The Designated Router sets the Referenced fields to the LS type, Link State ID and Advertising Router of the network-LSA of the link.**

> "o  In order to indicate that the prefixes are to be associated with
> the Link L, the fields Referenced LS Type, Referenced Link State
> ID, and Referenced Advertising Router are set to the corresponding
> fields in Link L's network-LSA (namely, LS type, Link State ID,
> and Advertising Router respectively).  This means that the" — §4.4.3.9, `rfc5340.txt:2002-2006`

- Strength: description. Class: wire.
- Check idea: Receive the Intra-Area-Prefix-LSA of the Designated Router. Check that the Referenced fields equal the LS type, Link State ID and Advertising Router of its network-LSA.

### RFC5340-IAP-10

**The Referenced LS Type is 0x2002, the Referenced Link State ID is the Interface ID of the Designated Router and the Referenced Advertising Router is its Router ID.**

> "and Advertising Router respectively).  This means that the
> Referenced LS Type is set to 0x2002, the Referenced Link State ID
> is set to the Designated Router's Interface ID on Link L, and the
> Referenced Advertising Router is set to the Designated Router's
> Router ID." — §4.4.3.9, `rfc5340.txt:2006-2010`

- Strength: description. Class: wire.
- Check idea: Receive the Intra-Area-Prefix-LSA of the Designated Router. Check these three values.

### RFC5340-IAP-11

**The Designated Router copies the prefixes of the link-LSA of each fully adjacent neighbor into the Intra-Area-Prefix-LSA.**

> "o  Each link-LSA associated with Link L is examined (these are in the
> Designated Router's interface structure for Link L).  If the link-
> LSA's Advertising Router is fully adjacent to the Designated" and
> "Router and the Link State ID matches the neighbor's interface ID,
> the list of prefixes in the link-LSA is copied into the intra-
> area-prefix-LSA that is being built.  Prefixes having the NU-bit" — §4.4.3.9, `rfc5340.txt:2012-2014`, `rfc5340.txt:2023-2025`

- Strength: description. Class: end-to-end.
- Check idea: Make a neighbor fully adjacent to the Designated Router. Check that the prefixes of the link-LSA of the neighbor appear in the Intra-Area-Prefix-LSA of the Designated Router.

### RFC5340-IAP-12

**The Designated Router does not copy a prefix with the NU-bit or LA-bit set.**

> "area-prefix-LSA that is being built.  Prefixes having the NU-bit
> and/or LA-bit set in their Options field SHOULD NOT be copied, nor" — §4.4.3.9, `rfc5340.txt:2025-2026`

- Strength: should not. Class: wire.
- Check idea: Put a prefix with the NU-bit in a link-LSA. Check that the Intra-Area-Prefix-LSA of the Designated Router does not hold the prefix. Repeat with the LA-bit.

### RFC5340-IAP-13

**The Designated Router does not copy link-local addresses.**

> "nor
> should link-local addresses be copied." — §4.4.3.9, `rfc5340.txt:2026-2027`

- Strength: should not. Class: wire.
- Check idea: Put a link-local prefix in a link-LSA. Check that the Intra-Area-Prefix-LSA of the Designated Router does not hold it.

### RFC5340-IAP-14

**The Designated Router describes each prefix with PrefixLength, PrefixOptions and Address Prefix.**

> "should link-local addresses be copied.  Each prefix is described
> by the PrefixLength, PrefixOptions, and Address Prefix fields." — §4.4.3.9, `rfc5340.txt:2027-2028`

- Strength: description. Class: encoding.
- Check idea: Receive the Intra-Area-Prefix-LSA. Check that each prefix has these three fields.

### RFC5340-IAP-15

**The Designated Router merges duplicate prefixes into one instance and ORs their PrefixOptions.**

> "Multiple prefixes having the same PrefixLength and Address Prefix
> are considered to be duplicates.  In this case, their
> PrefixOptions fields should be logically OR'ed together, and a
> single instance of the duplicate prefix should be included in the
> intra-area-prefix-LSA.  The Metric field for all prefixes is set" — §4.4.3.9, `rfc5340.txt:2029-2033`

- Strength: should. Class: wire.
- Check idea: Put the same prefix in the link-LSAs of two neighbors with different PrefixOptions. Check that the Intra-Area-Prefix-LSA holds the prefix once, with the logical OR of the PrefixOptions.

### RFC5340-IAP-16

**The Designated Router sets the Metric of all prefixes to 0.**

> "intra-area-prefix-LSA.  The Metric field for all prefixes is set
> to 0." — §4.4.3.9, `rfc5340.txt:2033-2034`

- Strength: description. Class: wire.
- Check idea: Receive the Intra-Area-Prefix-LSA of the Designated Router. Check that every Metric field is 0.

### RFC5340-IAP-17

**The Designated Router sets "# prefixes" to the number of copied prefixes.**

> "o  The "# prefixes" field is set to the number of prefixes that the
> router has copied into the LSA.  If necessary, the list of" — §4.4.3.9, `rfc5340.txt:2036-2037`

- Strength: description. Class: wire.
- Check idea: Receive the Intra-Area-Prefix-LSA. Check that "# prefixes" equals the number of prefix descriptions in the LSA.

### RFC5340-IAP-18

**The router may spread the prefixes over several Intra-Area-Prefix-LSAs to keep each LSA small.**

> "router has copied into the LSA.  If necessary, the list of
> prefixes can be spread across multiple intra-area-prefix-LSAs in
> order to keep the LSA size small." — §4.4.3.9, `rfc5340.txt:2037-2039`

- Strength: description. Class: wire.
- Check idea: Give the router many prefixes. Check that the prefixes are in more than one Intra-Area-Prefix-LSA and each LSA has its own count.

### RFC5340-IAP-19

**A router builds an Intra-Area-Prefix-LSA for its stub links, looped-back interfaces and hosts.**

> "A router builds an intra-area-prefix-LSA to advertise prefixes for
> its attached stub links, looped-back interfaces, and hosts.  A Router
> RTX would build its intra-area-prefix-LSA in the following fashion:" — §4.4.3.9, `rfc5340.txt:2041-2043`

- Strength: description. Class: wire.
- Check idea: Add a stub link, a looped-back interface and a host to a router. Check that the router originates an Intra-Area-Prefix-LSA that holds their prefixes.

### RFC5340-IAP-20

**For its own prefixes the router sets Referenced LS Type 0x2001, Referenced Link State ID 0 and its own Router ID as Referenced Advertising Router.**

> "o  In order to indicate that the prefixes are to be associated with
> the Router RTX itself, RTX sets the Referenced LS Type to 0x2001,
> the Referenced Link State ID to 0, and the Referenced Advertising
> Router to RTX's own Router ID." — §4.4.3.9, `rfc5340.txt:2045-2048`

- Strength: description. Class: wire.
- Check idea: Receive the router Intra-Area-Prefix-LSA for its own prefixes. Check the three Referenced fields.

### RFC5340-IAP-21

**The router leaves out the prefixes of an interface in the state Down.**

> "o  Router RTX examines its list of interfaces to the area.  If the
> interface is in the state Down, its prefixes are not included.  If" — §4.4.3.9, `rfc5340.txt:2050-2051`

- Strength: description. Class: wire.
- Check idea: Put an interface in the state Down. Check that no Intra-Area-Prefix-LSA of the router holds the prefixes of that interface.

### RFC5340-IAP-22

**The router skips the prefixes of an interface that the router-LSA reports as a Type 2 link.**

> "interface is in the state Down, its prefixes are not included.  If
> the interface has been reported in RTX's router-LSA as a Type 2
> link description (link to transit network), prefixes that will be
> included in the intra-area-prefix-LSA for the link are skipped." — §4.4.3.9, `rfc5340.txt:2051-2054`

- Strength: description. Class: wire.
- Check idea: Make the router-LSA report an interface as a link to a transit network. Check that the router Intra-Area-Prefix-LSA does not hold the prefixes of that interface.

### RFC5340-IAP-23

**The router advertises a prefix that would have the LA-bit set also when the interface is a transit link.**

> "included in the intra-area-prefix-LSA for the link are skipped.
> However, any prefixes that would normally have the LA-bit set
> SHOULD be advertised independent of whether or not the interface
> is advertised as a transit link.  If the interface type is point-" — §4.4.3.9, `rfc5340.txt:2054-2057`

- Strength: should. Class: wire.
- Check idea: Configure an LA-bit prefix on an interface that the router-LSA reports as a transit link. Check that the router Intra-Area-Prefix-LSA holds the prefix.

### RFC5340-IAP-24

**For a point-to-multipoint or Loopback interface the router copies the global addresses as /128 prefixes with the LA-bit and Metric 0.**

> "is advertised as a transit link.  If the interface type is point-
> to-multipoint or the interface is in the state Loopback, the
> global scope IPv6 addresses associated with the interface (if any)
> are copied into the intra-area-prefix-LSA with the PrefixOptions
> LA-bit set, the PrefixLength set to 128, and the metric set to 0." — §4.4.3.9, `rfc5340.txt:2057-2061`

- Strength: description. Class: wire.
- Check idea: Configure a global address on a point-to-multipoint interface. Check that the Intra-Area-Prefix-LSA holds it with PrefixLength 128, the LA-bit set and Metric 0. Repeat with a Loopback interface.

### RFC5340-IAP-25

**For other interfaces the router copies the configured global prefixes with the output cost of the interface as Metric.**

> "Otherwise, the list of global prefixes configured in RTX for the
> link are copied into the intra-area-prefix-LSA by specifying the
> PrefixLength, PrefixOptions, and Address Prefix fields.  The
> Metric field for each of these prefixes is set to the interface's
> output cost." — §4.4.3.9, `rfc5340.txt:2062-2066`

- Strength: description. Class: wire.
- Check idea: Configure a global prefix and an output cost on an interface. Check that the Intra-Area-Prefix-LSA holds the prefix with the output cost as Metric.

### RFC5340-IAP-26

**The router adds the prefixes of its directly attached hosts in the area.**

> "o  RTX adds the IPv6 prefixes for any directly attached hosts
> belonging to the area (see Appendix C.7) to the intra-area-prefix-
> LSA." — §4.4.3.9, `rfc5340.txt:2068-2070`

- Strength: description. Class: wire.
- Check idea: Attach a host to the router in the area. Check that the router Intra-Area-Prefix-LSA holds the prefix of the host.

### RFC5340-IAP-27

**With a virtual link through the area, the router adds one global address with the LA-bit, PrefixLength 128 and Metric 0.**

> "o  If RTX has one or more virtual links configured through the area,
> it includes one of its global scope IPv6 interface addresses in
> the LSA (if it hasn't already), setting the LA-bit in the
> PrefixOptions field, the PrefixLength to 128, and the Metric to 0." — §4.4.3.9, `rfc5340.txt:2079-2082`

- Strength: description. Class: wire.
- Check idea: Configure a virtual link through the area. Check that the router Intra-Area-Prefix-LSA holds one global address of the router with PrefixLength 128, the LA-bit set and Metric 0.

### RFC5340-IAP-28

**The router sets "# prefixes" to the number of prefixes in the LSA.**

> "o  The "# prefixes" field is set to the number of prefixes that the
> router has copied into the LSA.  If necessary, the list of" — §4.4.3.9, `rfc5340.txt:2087-2088`

- Strength: description. Class: wire.
- Check idea: Receive the router Intra-Area-Prefix-LSA. Check that "# prefixes" equals the number of prefix descriptions.

### RFC5340-IAP-29

**The router may spread the prefixes over several Intra-Area-Prefix-LSAs to keep each LSA small.**

> "router has copied into the LSA.  If necessary, the list of
> prefixes can be spread across multiple intra-area-prefix-LSAs in
> order to keep the LSA size small." — §4.4.3.9, `rfc5340.txt:2088-2090`

- Strength: description. Class: wire.
- Check idea: Give the router many prefixes. Check that the prefixes are in more than one Intra-Area-Prefix-LSA.

### RFC5340-IAP-30

**The router may move prefixes from one Intra-Area-Prefix-LSA to another when conditions change.**

> "When network conditions change, it may be necessary for a router to
> move prefixes from one intra-area-prefix-LSA to another.  For" — §4.4.3.9, `rfc5340.txt:2167-2168`

- Strength: description. Class: wire.
- Check idea: Change the topology so that a prefix needs another reference. Check that the prefix leaves the old LSA and appears in the new LSA.

### RFC5340-IAP-31

**A Designated Router with no other router on the link advertises the prefixes of the link in an Intra-Area-Prefix-LSA that refers to its router-LSA.**

> "example, if the router is the Designated Router for a link but the
> link has no other attached routers, the link's prefixes are
> advertised in an intra-area-prefix-LSA referring to the Designated
> Router's router-LSA.  When additional routers appear on the link, a" — §4.4.3.9, `rfc5340.txt:2169-2172`

- Strength: description. Class: wire.
- Check idea: Make a router the Designated Router of a link with no other router. Check that the prefixes of the link are in an Intra-Area-Prefix-LSA that refers to its router-LSA.

### RFC5340-IAP-32

**When another router appears on the link, the router originates a network-LSA and moves the prefixes to an Intra-Area-Prefix-LSA that refers to it.**

> "Router's router-LSA.  When additional routers appear on the link, a
> network-LSA is originated for the link and the link's prefixes are
> moved to an intra-area-prefix-LSA referring to the network-LSA." — §4.4.3.9, `rfc5340.txt:2172-2174`

- Strength: description. Class: wire.
- Check idea: Attach a second router to the link. Check that the Designated Router originates a network-LSA and that the prefixes appear in an Intra-Area-Prefix-LSA that refers to the network-LSA.

### RFC5340-IAP-33

**The Referenced Advertising Router always equals the Advertising Router of the Intra-Area-Prefix-LSA.**

> "Note that in the intra-area-prefix-LSA, the Referenced Advertising
> Router is always equal to the router that is originating the intra-
> area-prefix-LSA (i.e., the LSA's Advertising Router).  The reason the" — §4.4.3.9, `rfc5340.txt:2176-2178`

- Strength: description. Class: wire.
- Check idea: Receive an Intra-Area-Prefix-LSA. Check that the Referenced Advertising Router equals the Advertising Router.

## FUT: Future LSA validation

### RFC5340-FUT-1

**A router does not use the information of a future LSA unless the originating router is reachable.**

> "general, the new information advertised in future LSAs should not be
> used unless the OSPFv3 router originating the LSA is reachable.
> However, depending on the application and the data advertised, this" — §4.4.4, `rfc5340.txt:2202-2204`

- Strength: should not. Class: end-to-end.
- Check idea: Flood a future LSA from a router that the calculating router cannot reach. Check that the calculating router does not use the information.

### RFC5340-FUT-2

**The router may check the reachability less often than at each SPF calculation.**

> "However, depending on the application and the data advertised, this
> reachability validation MAY be done less frequently than every SPF
> calculation." — §4.4.4, `rfc5340.txt:2204-2206`

- Strength: may. Class: internal.
- Check idea: Change the reachability of the originating router. Check that the check may occur later than the next SPF calculation.

### RFC5340-FUT-3

**A router that originates AS scoped LSAs is an AS Boundary Router.**

> "To facilitate inter-area reachability validation, any OSPFv3 router
> originating AS scoped LSAs is considered an AS Boundary Router
> (ASBR)." — §4.4.4, `rfc5340.txt:2208-2210`

- Strength: description. Class: wire.
- Check idea: Make a router originate an AS scoped LSA. Check that the router treats itself as an AS Boundary Router, with the E-bit set in its router-LSA.

## FLOOD: Flooding, receiving and sending Link State Update packets, installing LSAs

### RFC5340-FLOOD-1

**Most of the flooding algorithm is the same as in RFC 2328 Section 13.**

> "Most of the flooding algorithm remains unchanged from the IPv4
> flooding mechanisms described in Section 13 of [OSPFV2].  In
> particular, the protocol processes for determining which LSA instance" — §4.5, `rfc5340.txt:2214-2216`

- Strength: description. Class: end-to-end.
- Check idea: Flood an LSA across routers. Check that the flooding steps follow RFC 2328 Section 13.

### RFC5340-FLOOD-2

**The procedures for newer LSA, self-originated LSA updates, Link State Acknowledgment sending, retransmission and Link State Acknowledgment receiving are exactly the same as in RFC 2328.**

> "particular, the protocol processes for determining which LSA instance
> is newer (Section 13.1 of [OSPFV2]), responding to updates of self-
> originated LSAs (Section 13.4 of [OSPFV2]), sending Link State
> Acknowledgment packets (Section 13.5 of [OSPFV2]), retransmitting
> LSAs (Section 13.6 of [OSPFV2]), and receiving Link State
> Acknowledgment packets (Section 13.7 of [OSPFV2]), are exactly the
> same for IPv6 and IPv4." — §4.5, `rfc5340.txt:2216-2222`

- Strength: description. Class: end-to-end.
- Check idea: Send an LSA with a newer instance, a self-originated LSA, and acknowledgments. Check that each result follows RFC 2328 Sections 13.1, 13.4, 13.5, 13.6 and 13.7.

### RFC5340-FLOOD-3

**Receiving and sending Link State Updates takes the flooding scope and the U-bit of the LSA into account.**

> "However, the addition of flooding scope and unknown LSA type handling
> (see Appendix A.4.2.1) has caused some changes in the OSPF flooding
> algorithm: the reception of Link State Updates (Section 13 in
> [OSPFV2]) and the sending of Link State Updates (Section 13.3 of
> [OSPFV2]) must take into account the LSA's scope and U-bit setting." — §4.5, `rfc5340.txt:2224-2228`

- Strength: must. Class: end-to-end.
- Check idea: Send LSAs with different scopes and U-bits. Check that the receiving router and the sending router treat them by scope and U-bit.

### RFC5340-FLOOD-4

**Installing LSAs in the database causes different events in IPv6.**

> "Also, installation of LSAs into the OSPF database (Section 13.2 of
> [OSPFV2]) causes different events in IPv6, due to the reorganization
> of LSA types and the IPv6 LSA contents.  These changes are described" — §4.5, `rfc5340.txt:2229-2231`

- Strength: description. Class: internal.
- Check idea: Install an LSA of each type. Check the events described in Section 4.5.3.

### RFC5340-FLOOD-5

**For each received LSA, all steps of RFC 2328 Section 13 are the same except Steps 2 and 3.**

> "State Update packet is examined.  In IPv4, eight steps are executed
> for each LSA, as described in Section 13 of [OSPFV2].  For IPv6, all
> the steps are the same, except that Steps 2 and 3 are modified as
> follows:" — §4.5.1, `rfc5340.txt:2247-2250`

- Strength: description. Class: end-to-end.
- Check idea: Send a Link State Update packet. Check that the receiving router executes the eight steps of RFC 2328 Section 13 for each LSA, with Steps 2 and 3 as below.

### RFC5340-FLOOD-6

**Step 2: the router discards an LSA with AS flooding scope when the interface area is a stub or NSSA area.**

> "Examine the LSA's LS type.  Discard the LSA and get
> the next one from the Link State Update packet if the
> interface area has been configured as a stub or
> NSSA area and the LS type indicates" — §4.5.1, `rfc5340.txt:2252-2255`

- Strength: description. Class: end-to-end.
- Check idea: Send an LSA with AS flooding scope on an interface of a stub area. Check that the router discards it, does not install it and does not acknowledge it. Repeat for an NSSA area.

### RFC5340-FLOOD-7

**Step 3: the router discards an LSA whose flooding scope is reserved.**

> "Else if the flooding scope in the LSA's LS type is set to" and
> "discard the LSA and get the next one from
> the Link State Update packet." — §4.5.1, `rfc5340.txt:2261-2262`, `rfc5340.txt:2262-2263`

- Strength: description. Class: end-to-end.
- Check idea: Send an LSA whose LS type holds the reserved flooding scope. Check that the router discards it and does not install it.

### RFC5340-FLOOD-8

**Steps 5b and 5d of RFC 2328 Section 13 differ for IPv6.**

> "Steps 5b (sending Link State Update packets) and 5d (installing LSAs
> in the link-state database) in Section 13 of [OSPFV2] are also
> somewhat different for IPv6, as described in Sections 4.5.2 and 4.5.3
> below." — §4.5.1, `rfc5340.txt:2265-2268`

- Strength: description. Class: end-to-end.
- Check idea: Flood an LSA. Check that the sending follows Section 4.5.2 and the installing follows Section 4.5.3.

### RFC5340-FLOOD-9

**The steps for sending a Link State Update packet are the same as in RFC 2328; the list of eligible interfaces differs.**

> "The sending of Link State Update packets is described in Section 13.3
> of [OSPFV2].  For IPv4 and IPv6, the steps for sending a Link State
> Update packet are the same (steps 1 through 5 of Section 13.3 in
> [OSPFV2]).  However, the list of eligible interfaces on which to
> flood the LSA is different.  For IPv6, the eligible interfaces are
> selected based on the following factors:" — §4.5.2, `rfc5340.txt:2272-2277`

- Strength: description. Class: wire.
- Check idea: Flood an LSA. Check that the router follows steps 1 to 5 of RFC 2328 Section 13.3 on the interfaces of Section 4.5.2.

### RFC5340-FLOOD-10

**The router selects the eligible interfaces by flooding scope, associated area or interface, recognized LS type and U-bit.**

> "flood the LSA is different.  For IPv6, the eligible interfaces are
> selected based on the following factors:";
> "o  The LSA's flooding scope.";
> "o  For LSAs with area or link-local flooding scope, the particular
> area or interface with which the LSA is associated." and
> "o  Whether the LSA has a recognized LS type." — §4.5.2, `rfc5340.txt:2276-2277`, `rfc5340.txt:2279`, `rfc5340.txt:2281-2282`, `rfc5340.txt:2284`

- Strength: description. Class: wire.
- Check idea: Flood LSAs of different scopes and types. Check that each LSA leaves on the interfaces that these factors select.

### RFC5340-FLOOD-11

**With U-bit 0 the router treats an unrecognized LS type as having link-local scope.**

> "o  The setting of the U-bit in the LS type.  If the U-bit is set to
> 0, unrecognized LS types are treated as having link-local scope." — §4.5.2, `rfc5340.txt:2286-2287`

- Strength: description. Class: wire.
- Check idea: Receive an LSA of unknown LS type with U-bit 0. Check that the router floods it only on the receiving interface.

### RFC5340-FLOOD-12

**With U-bit 1 the router stores and floods an unrecognized LS type as if it were recognized.**

> "0, unrecognized LS types are treated as having link-local scope.
> If set to 1, unrecognized LS types are stored and flooded as if
> they were recognized." — §4.5.2, `rfc5340.txt:2287-2289`

- Strength: description. Class: wire.
- Check idea: Receive an LSA of unknown LS type with U-bit 1. Check that the router stores it and floods it by its encoded scope.

### RFC5340-FLOOD-13

**Case 1: for a recognized LS type, the eligible interfaces depend on the flooding scope in the LS type.**

> "The LSA's LS type is recognized.  In this case, the set of
> eligible interfaces is set depending on the flooding scope encoded
> in the LS type." — §4.5.2, `rfc5340.txt:2307-2309`

- Strength: description. Class: wire.
- Check idea: Flood a recognized LSA. Check that the interfaces follow the scope of the LS type.

### RFC5340-FLOOD-14

**Case 1: for AS flooding scope, the eligible interfaces are all interfaces except virtual links.**

> "the
> eligible interfaces are all router interfaces excepting virtual
> links." — §4.5.2, `rfc5340.txt:2309-2311`

- Strength: description. Class: wire.
- Check idea: Flood an AS scoped LSA. Check that the router sends it on all interfaces and not on a virtual link.

### RFC5340-FLOOD-15

**Case 1: the router does not flood AS-external-LSAs on interfaces to stub or NSSA areas.**

> "links.  In addition, AS-external-LSAs are not flooded on
> interfaces connecting to stub or NSSA areas.  If the flooding" — §4.5.2, `rfc5340.txt:2311-2312`

- Strength: description. Class: wire.
- Check idea: Flood an AS-external-LSA. Check that the router sends it on no interface to a stub or NSSA area.

### RFC5340-FLOOD-16

**Case 1: for area flooding scope, the eligible interfaces connect to the area of the LSA.**

> "the eligible interfaces are those
> interfaces connecting to the LSA's associated area." — §4.5.2, `rfc5340.txt:2313-2314`

- Strength: description. Class: wire.
- Check idea: Flood an area scoped LSA. Check that the router sends it only on interfaces of that area.

### RFC5340-FLOOD-17

**Case 1: for link-local flooding scope, the one eligible interface is the interface on which the LSA arrived.**

> "then there is a
> single eligible interface, the one connecting to the LSA's
> associated link (which is also the interface on which the LSA was
> received in a Link State Update packet)." — §4.5.2, `rfc5340.txt:2315-2318`

- Strength: description. Class: wire.
- Check idea: Receive a link-local LSA. Check that the router floods it only on the receiving interface.

### RFC5340-FLOOD-18

**Case 2: for an unrecognized LS type with U-bit 0, the one eligible interface is the receiving interface.**

> "The LS type is unrecognized and the U-bit in the LS type is set to
> 0 (treat the LSA as if it had link-local flooding scope).  In this
> case, there is a single eligible interface, namely, the interface
> on which the LSA was received." — §4.5.2, `rfc5340.txt:2321-2324`

- Strength: description. Class: wire.
- Check idea: Receive an LSA of unknown LS type with U-bit 0. Check that the router sends it only on the receiving interface.

### RFC5340-FLOOD-19

**Case 3: for an unrecognized LS type with U-bit 1, the eligible interfaces follow the encoded flooding scope as in Case 1.**

> "The LS type is unrecognized, and the U-bit in the LS type is set
> to 1 (store and flood the LSA as if the type is understood).  In
> this case, select the eligible interfaces based on the encoded
> flooding scope the same as in Case 1 above." — §4.5.2, `rfc5340.txt:2327-2330`

- Strength: description. Class: wire.
- Check idea: Receive an LSA of unknown LS type with U-bit 1 and area scope. Check that the router floods it on all interfaces of the area.

### RFC5340-FLOOD-20

**The router adds an LSA to the retransmission list of a neighbor that does not know the LS type, with U-bit 0, only if the neighbor is the Designated Router or Backup Designated Router.**

> "A further decision must sometimes be made before adding an LSA to a
> given neighbor's link-state retransmission list (Step 1d in Section
> 13.3 of [OSPFV2]).  If the LS type is recognized by the router but
> not by the neighbor (as can be determined by examining the Options
> field that the neighbor advertised in its Database Description
> packet) and the LSA's U-bit is set to 0, then the LSA should be added
> to the neighbor's link-state retransmission list if and only if that
> neighbor is the Designated Router or Backup Designated Router for the" — §4.5.2, `rfc5340.txt:2332-2339`

- Strength: should. Class: wire.
- Check idea: Flood a known LS type with U-bit 0 to a neighbor whose Database Description Options show it does not know the type. Check that the router retransmits it to the neighbor only if the neighbor is the Designated Router or Backup Designated Router.

### RFC5340-FLOOD-21

**The listed LS types are assumed to be understood by all routers.**

> "attached link.  The LS types described in detail by this document,
> namely, router-LSAs (LS type 0x2001), network-LSAs (0x2002), inter-
> area-prefix-LSAs (0x2003), inter-area-router-LSAs (0x2004), NSSA-LSAs
> (0x2007), AS-external-LSAs (0x4005), link-LSAs (0x0008), and Intra-
> Area-Prefix-LSAs (0x2009), are assumed to be understood by all
> routers.  However, all LS types MAY not be understood by all routers." — §4.5.2, `rfc5340.txt:2340-2345`

- Strength: description. Class: internal.
- Check idea: Send each listed LS type to a neighbor. Check that the router does not hold back any listed type for that neighbor.

### RFC5340-FLOOD-22

**A router may not understand an LS type; a new LS type with U-bit 0 may be understood by only some routers.**

> "routers.  However, all LS types MAY not be understood by all routers.
> For example, a new LSA type with its U-bit set to 0 MAY only be
> understood by a subset of routers.  This new LS type should only be" — §4.5.2, `rfc5340.txt:2345-2347`

- Strength: may. Class: internal.
- Check idea: Flood a new LS type with U-bit 0. Check that the router handles neighbors that do not understand it.

### RFC5340-FLOOD-23

**A new LS type is flooded only to a neighbor that understands it or to the Designated Router or Backup Designated Router.**

> "understood by a subset of routers.  This new LS type should only be
> flooded to an OSPF neighbor that understands the LS type or when the
> neighbor is the Designated Router or Backup Designated Router for the
> attached link." — §4.5.2, `rfc5340.txt:2347-2350`

- Strength: should. Class: wire.
- Check idea: Flood a new LS type with U-bit 0. Check that the router sends it only to a neighbor that knows the type or to the Designated Router or Backup Designated Router.

### RFC5340-FLOOD-24

**The router stores an LSA with AS flooding scope in the global data structure when its LS type is known or its U-bit is 1.**

> "There are three separate places to store LSAs, depending on their
> flooding scope.  LSAs with AS flooding scope are stored in the global
> OSPF data structure (see Section 4.1) as long as their LS type is
> known or their U-bit is 1.  LSAs with area flooding scope are stored" — §4.5.3, `rfc5340.txt:2366-2369`

- Strength: description. Class: internal.
- Check idea: Receive an AS scoped LSA of known type, then one of unknown type with U-bit 1. Check that the router keeps both in its global database.

### RFC5340-FLOOD-25

**The router stores an LSA with area flooding scope in the data structure of the area when its LS type is known or its U-bit is 1.**

> "known or their U-bit is 1.  LSAs with area flooding scope are stored
> in the appropriate area data structure (see Section 4.1.1) as long as
> their LS type is known or their U-bit is 1.  LSAs with link-local" — §4.5.3, `rfc5340.txt:2369-2371`

- Strength: description. Class: internal.
- Check idea: Receive an area scoped LSA of known type, then one of unknown type with U-bit 1. Check that the router keeps both in the database of the area.

### RFC5340-FLOOD-26

**The router stores a link-local LSA, and an LSA of unknown LS type with U-bit 0, in the data structure of the interface.**

> "their LS type is known or their U-bit is 1.  LSAs with link-local
> flooding scope, and those LSAs with unknown LS type and U-bit set to
> 0 (treat the LSA as if it had link-local flooding scope), are stored
> in the appropriate interface data structure." — §4.5.3, `rfc5340.txt:2371-2374`

- Strength: description. Class: internal.
- Check idea: Receive a link-local LSA, then one of unknown type with U-bit 0. Check that the router keeps both in the database of the interface.

### RFC5340-FLOOD-27

**When the router stores an LSA, it checks whether the contents changed, as in RFC 2328 Section 13.2.**

> "When storing the LSA into the link-state database, a check must be
> made to see whether the LSA's contents have changed.  Changes in
> contents are indicated exactly as in Section 13.2 of [OSPFV2].  When" — §4.5.3, `rfc5340.txt:2376-2378`

- Strength: must. Class: internal.
- Check idea: Receive a new instance of an LSA with identical contents, then with changed contents. Check that only the second causes a recalculation.

### RFC5340-FLOOD-28

**After a contents change of a Router-LSA, Network-LSA, Intra-Area-Prefix-LSA or Link-LSA, the router recalculates the whole routing table.**

> "Router-LSAs, Network-LSAs, Intra-Area-Prefix-LSAs, and Link-LSAs
> The entire routing table is recalculated, starting with the
> shortest-path calculation for each area (see Section 4.8)." — §4.5.3, `rfc5340.txt:2382-2384`

- Strength: must. Class: end-to-end.
- Check idea: Change the contents of one of these LSAs. Check that the router recalculates the routing table, starting with the shortest-path calculation of each area.

### RFC5340-FLOOD-29

**After a contents change of an Inter-Area-Prefix-LSA or Inter-Area-Router-LSA, the router recalculates the best route to the destination.**

> "Inter-Area-Prefix-LSAs and Inter-Area-Router-LSAs
> The best route to the destination described by the LSA must be
> recalculated (see Section 16.5 in [OSPFV2]).  If this destination" — §4.5.3, `rfc5340.txt:2386-2388`

- Strength: must. Class: end-to-end.
- Check idea: Change the metric of an Inter-Area-Prefix-LSA. Check that the route to the prefix changes to the new best route.

### RFC5340-FLOOD-30

**When the destination is an AS boundary router, the router may re-examine all AS-external-LSAs.**

> "recalculated (see Section 16.5 in [OSPFV2]).  If this destination
> is an AS boundary router, it may also be necessary to re-examine
> all the AS-external-LSAs." — §4.5.3, `rfc5340.txt:2388-2390`

- Strength: may. Class: end-to-end.
- Check idea: Change an Inter-Area-Router-LSA for an AS boundary router. Check that the routes from its AS-external-LSAs follow the change.

### RFC5340-FLOOD-31

**After a contents change of an AS-external-LSA or NSSA-LSA, the router recalculates the best route to the destination.**

> "AS-external-LSAs and NSSA-LSAs
> The best route to the destination described by the AS-external-LSA
> or NSSA-LSA must be recalculated (see Section 16.6 in [OSPFV2] and
> Section 2.0 in [NSSA])." — §4.5.3, `rfc5340.txt:2392-2395`

- Strength: must. Class: end-to-end.
- Check idea: Change the metric of an AS-external-LSA. Check that the route to the destination changes to the new best route.

### RFC5340-FLOOD-32

**The router removes the old instance of the LSA from the database when it installs the new one.**

> "As in IPv4, any old instance of the LSA must be removed from the
> database when the new LSA is installed.  This old instance must also" — §4.5.3, `rfc5340.txt:2397-2398`

- Strength: must. Class: internal.
- Check idea: Install a new instance of an LSA. Check that the database holds only the new instance.

### RFC5340-FLOOD-33

**The router removes the old instance of the LSA from all retransmission lists of its neighbors.**

> "database when the new LSA is installed.  This old instance must also
> be removed from all neighbors' link-state retransmission lists." — §4.5.3, `rfc5340.txt:2398-2399`

- Strength: must. Class: end-to-end.
- Check idea: Install a new instance of an LSA that waits for acknowledgment. Check that the router retransmits no old instance afterward.

## SELF: Self-originated LSAs

### RFC5340-SELF-1

**An LSA is self-originated when its Advertising Router equals the Router ID of the router.**

> "[OSPFV2].  For IPv6, self-originated LSAs are those LSAs whose
> Advertising Router is equal to the router's own Router ID." — §4.6, `rfc5340.txt:2405-2406`

- Strength: description. Class: internal.
- Check idea: Receive an LSA with the Router ID of the router as Advertising Router. Check that the router treats it as self-originated.

## SPF: Routing table calculation, shortest-path tree and next hop

### RFC5340-SPF-1

**The IPv6 routing calculation follows the five steps of RFC 2328 Section 16.**

> "The IPv6 OSPF routing calculation proceeds along the same lines as
> the IPv4 OSPF routing calculation, following the five steps specified
> by Section 16 of [OSPFV2].  High-level differences between the IPv6" — §4.8, `rfc5340.txt:2446-2448`

- Strength: description. Class: end-to-end.
- Check idea: Build a topology and compare the routing table with the result of the five steps of RFC 2328 Section 16.

### RFC5340-SPF-2

**The router examines the prefixes in Intra-Area-Prefix-LSAs where RFC 2328 examines the stub networks of router-LSAs.**

> "o  Prefix information has been removed from router-LSAs and network-
> LSAs and is now advertised in intra-area-prefix-LSAs.  Whenever
> [OSPFV2] specifies that stub networks within router-LSAs be
> examined, IPv6 will instead examine prefixes within intra-area-
> prefix-LSAs." — §4.8, `rfc5340.txt:2451-2455`

- Strength: description. Class: end-to-end.
- Check idea: Advertise a prefix in an Intra-Area-Prefix-LSA. Check that the routing table has a route to the prefix.

### RFC5340-SPF-3

**Addressing information is only in the body of LSAs, not in Link State IDs.**

> "o  Addressing information is no longer encoded in Link State IDs and
> is now only found within the body of LSAs." — §4.8, `rfc5340.txt:2471-2472`

- Strength: description. Class: encoding.
- Check idea: Receive LSAs. Check that no Link State ID holds an address.

### RFC5340-SPF-4

**The shortest-path calculation treats the router-LSAs of one router in one area as a single aggregate.**

> "o  In IPv6, a router can originate multiple router-LSAs,
> distinguished by Link State ID, within a single area.  These
> router-LSAs MUST be treated as a single aggregate by the area's
> shortest-path calculation (see Section 4.8.1)." — §4.8, `rfc5340.txt:2474-2477`

- Strength: must. Class: end-to-end.
- Check idea: Make a router originate two router-LSAs with different Link State IDs. Check that the routing table uses the links of both LSAs.

### RFC5340-SPF-5

**The calculation creates routing table entries for the routers and transit links of the area.**

> "For each area, the shortest-path tree calculation creates routing
> table entries for the area's routers and transit links (see
> Section 4.8.1).  These entries are then used when processing intra-
> area-prefix-LSAs, inter-area-prefix-LSAs, and inter-area-router-LSAs,
> as described in Section 4.8.3." — §4.8, `rfc5340.txt:2479-2483`

- Strength: description. Class: internal.
- Check idea: Run the calculation in an area. Check that the area has an entry for each router and each transit link.

### RFC5340-SPF-6

**Routing table change events and equal-cost multipath are the same as in IPv4.**

> "Events generated as a result of routing table changes (Section 16.7
> of [OSPFV2]) and the equal-cost multipath logic (Section 16.8 of
> [OSPFV2]) are identical for both IPv4 and IPv6." — §4.8, `rfc5340.txt:2485-2487`

- Strength: description. Class: end-to-end.
- Check idea: Create two equal-cost paths. Check that the router installs both next hops as in RFC 2328 Section 16.8.

### RFC5340-SPF-7

**The graph has the routers and transit links as vertices, represented by router-LSAs and network-LSAs.**

> "[OSPFV2].  The graph used by the shortest-path tree calculation is
> identical for both IPv4 and IPv6.  The graph's vertices are routers
> and transit links, represented by router-LSAs and network-LSAs
> respectively.  A router is identified by its OSPF Router ID, while a" — §4.8.1, `rfc5340.txt:2492-2495`

- Strength: description. Class: internal.
- Check idea: Build a topology with a transit link. Check that the tree has a vertex for each router and for the transit link.

### RFC5340-SPF-8

**A router is identified by its Router ID; a transit link by the Interface ID and Router ID of its Designated Router.**

> "respectively.  A router is identified by its OSPF Router ID, while a
> transit link is identified by its Designated Router's Interface ID
> and OSPF Router ID.  Both routers and transit links have associated" — §4.8.1, `rfc5340.txt:2495-2497`

- Strength: description. Class: internal.
- Check idea: Build a transit link. Check that its vertex is the Interface ID and Router ID of the Designated Router.

### RFC5340-SPF-9

**Routers and transit links have routing table entries in the area.**

> "and OSPF Router ID.  Both routers and transit links have associated
> routing table entries within the area (see Section 4.3)." — §4.8.1, `rfc5340.txt:2497-2498`

- Strength: description. Class: internal.
- Check idea: Run the calculation. Check that the area table holds an entry for each router and each transit link.

### RFC5340-SPF-10

**The calculation has two stages as in RFC 2328: Dijkstra first, then the stub links as leaves.**

> "Section 16.1 of [OSPFV2] splits up the shortest-path calculations
> into two stages.  First, the Dijkstra calculation is performed, and
> then the stub links are added onto the tree as leaves.  The IPv6
> calculation maintains this split." — §4.8.1, `rfc5340.txt:2500-2503`

- Strength: description. Class: internal.
- Check idea: Run the calculation. Check that the prefixes join the tree after the Dijkstra stage.

### RFC5340-SPF-11

**The Dijkstra calculation is the same as in IPv4 except for the changes below.**

> "The Dijkstra calculation for IPv6 is identical to that specified for
> IPv4, with the following exceptions (referencing the steps from the
> Dijkstra calculation as described in Section 16.1 of [OSPFV2]):" — §4.8.1, `rfc5340.txt:2505-2507`

- Strength: description. Class: end-to-end.
- Check idea: Run the calculation on a topology. Check that the tree equals the IPv4 result apart from the changes below.

### RFC5340-SPF-12

**The Vertex ID of a router is its Router ID; the Vertex ID of a transit network combines the Interface ID and Router ID of its Designated Router.**

> "o  The Vertex ID for a router is the OSPF Router ID.  The Vertex ID
> for a transit network is a combination of the Interface ID and
> OSPF Router ID of the network's Designated Router." — §4.8.1, `rfc5340.txt:2509-2511`

- Strength: description. Class: internal.
- Check idea: Run the calculation. Check these vertex identifiers.

### RFC5340-SPF-13

**Step 2: the router processes all router-LSAs of the vertex V as one aggregate.**

> "router.  All router-LSAs with the Advertising Router set to V's
> OSPF Router ID MUST be processed as an aggregate, treating them as
> fragments of a single large router-LSA.  The Options field and the" — §4.8.1, `rfc5340.txt:2515-2517`

- Strength: must. Class: end-to-end.
- Check idea: Make router V originate two router-LSAs, each with one link. Check that the router reaches both neighbors through V.

### RFC5340-SPF-14

**Step 2: the Options field and router type bits come from the router-LSA with the smallest Link State ID.**

> "fragments of a single large router-LSA.  The Options field and the" and
> "router type bits (bits Nt, V, E, and B) should always be taken
> from the router-LSA with the smallest Link State ID." — §4.8.1, `rfc5340.txt:2517`, `rfc5340.txt:2527-2528`

- Strength: should. Class: end-to-end.
- Check idea: Make router V originate two router-LSAs with different bits. Check that the router uses the bits of the LSA with the smallest Link State ID.

### RFC5340-SPF-15

**Step 2a is not needed.**

> "o  Step 2a is not needed in IPv6, as there are no longer stub network
> links in router-LSAs." — §4.8.1, `rfc5340.txt:2530-2531`

- Strength: description. Class: end-to-end.
- Check idea: Run the calculation. Check that the router looks for no stub links in router-LSAs.

### RFC5340-SPF-16

**Step 2b: the router ignores a router W whose router-LSA has no V6-bit or R-bit set.**

> "o  In Step 2b, if W is a router and the router-LSA V6-bit or R-bit is
> not set in the LSA options, the transit link W is ignored and V's
> next link is examined." — §4.8.1, `rfc5340.txt:2533-2535`

- Strength: description. Class: end-to-end.
- Check idea: Clear the R-bit in the router-LSA of router W. Check that other routers do not route through W.

### RFC5340-SPF-17

**Step 2b: the router processes all router-LSAs of W as one aggregate.**

> "o  In Step 2b, if W is a router, there may again be multiple LSAs
> associated with the router.  All router-LSAs with the Advertising
> Router set to W's OSPF Router ID MUST be processed as an
> aggregate, treating them as fragments of a single large router-
> LSA." — §4.8.1, `rfc5340.txt:2537-2541`

- Strength: must. Class: end-to-end.
- Check idea: Make router W originate two router-LSAs. Check that the router uses the links of both.

### RFC5340-SPF-18

**Step 4: the area has routing table entries for each router of the area.**

> "o  In Step 4, there are now per-area routing table entries for each
> of an area's routers rather than just the area border routers.
> These entries subsume all the functionality of IPv4's area border
> router routing table entries, including the maintenance of virtual
> links.  When the router added to the area routing table in this" — §4.8.1, `rfc5340.txt:2543-2547`

- Strength: description. Class: internal.
- Check idea: Run the calculation. Check that the area table has an entry for each router, not only for area border routers.

### RFC5340-SPF-19

**Step 4: for the other end of a virtual link, the router sets the neighbor address from the first prefix with the LA-bit in its Intra-Area-Prefix-LSAs.**

> "links.  When the router added to the area routing table in this
> step is the other end of a virtual link, the virtual neighbor's IP
> address is set as follows: The collection of intra-area-prefix-
> LSAs originated by the virtual neighbor is examined, with the
> virtual neighbor's IP address being set to the first prefix
> encountered with the LA-bit set." — §4.8.1, `rfc5340.txt:2547-2552`

- Strength: description. Class: internal.
- Check idea: Configure a virtual link with two LA-bit prefixes at the far end. Check that the router uses the first prefix as the address of the virtual neighbor.

### RFC5340-SPF-20

**Step 4: the router also calculates routing table entries for transit networks.**

> "o  Routing table entries for transit networks, which are no longer
> associated with IP networks, are also calculated in Step 4 and
> added to the per-area routing table." — §4.8.1, `rfc5340.txt:2554-2556`

- Strength: description. Class: internal.
- Check idea: Run the calculation. Check that the area table has an entry for each transit network.

### RFC5340-SPF-21

**The second stage examines the Intra-Area-Prefix-LSAs of the area instead of the stub links.**

> "The next stage of the shortest-path calculation proceeds similarly to
> the two steps of the second stage of Section 16.1 in [OSPFV2].
> However, instead of examining the stub links within router-LSAs, the
> list of the area's intra-area-prefix-LSAs is examined.  A prefix" — §4.8.1, `rfc5340.txt:2558-2561`

- Strength: description. Class: end-to-end.
- Check idea: Advertise a prefix in an Intra-Area-Prefix-LSA. Check that the prefix is in the routing table.

### RFC5340-SPF-22

**The router does not use a prefix with the NU-bit set in the routing calculation.**

> "list of the area's intra-area-prefix-LSAs is examined.  A prefix
> advertisement whose NU-bit is set SHOULD NOT be included in the
> routing calculation.  The cost of any advertised prefix is the sum of" — §4.8.1, `rfc5340.txt:2561-2563`

- Strength: should not. Class: end-to-end.
- Check idea: Advertise a prefix with the NU-bit set. Check that the routing table has no route for the prefix.

### RFC5340-SPF-23

**The cost of a prefix is its metric plus the cost to the transit vertex that the Referenced fields name.**

> "routing calculation.  The cost of any advertised prefix is the sum of
> the prefix's advertised metric plus the cost to the transit vertex
> (either router or transit network) identified by intra-area-prefix-
> LSA's Referenced LS Type, Referenced Link State ID, and Referenced
> Advertising Router fields.  This latter cost is stored in the transit
> vertex's routing table entry for the area." — §4.8.1, `rfc5340.txt:2563-2568`

- Strength: description. Class: end-to-end.
- Check idea: Advertise a prefix with metric 5 on a router at cost 10. Check that the route cost is 15.

### RFC5340-SPF-24

**An alternate algorithm must produce an identical shortest-path tree.**

> "This specification does not require that the above algorithm be used
> to calculate the intra-area shortest-path tree.  However, if another
> algorithm or optimization is used, an identical shortest-path tree
> must be produced.  It is also important that any alternate algorithm" — §4.8.1, `rfc5340.txt:2570-2573`

- Strength: must. Class: end-to-end.
- Check idea: Compare the tree with the result of the algorithm above. Check that they are identical.

### RFC5340-SPF-25

**An alternate algorithm must keep the rule that transit vertices are bidirectional.**

> "must be produced.  It is also important that any alternate algorithm
> or optimization maintain the requirement that transit vertices must" and
> "be bidirectional for inclusion in the tree.  Alternate algorithms and" — §4.8.1, `rfc5340.txt:2573-2574`, `rfc5340.txt:2583`

- Strength: must. Class: end-to-end.
- Check idea: Make a network-LSA that lists a router that does not list the network in its router-LSA. Check that the router does not route through the network.

### RFC5340-SPF-26

**The next-hop calculation follows RFC 2328 Section 16.1.1 with the differences below.**

> "In IPv6, the calculation of the next-hop's IPv6 address (which will
> be a link-local address) proceeds along the same lines as the IPv4
> next-hop calculation (see Section 16.1.1 of [OSPFV2]).  However,
> there are some differences.  When calculating the next-hop IPv6" — §4.8.2, `rfc5340.txt:2588-2591`

- Strength: description. Class: end-to-end.
- Check idea: Compute a route through a neighbor. Check that the next hop follows RFC 2328 Section 16.1.1 and the differences below.

### RFC5340-SPF-27

**For a router X that shares a link, the next hop is the link-local address from the link-LSA of X for that link.**

> "there are some differences.  When calculating the next-hop IPv6
> address for a router (call it Router X) that shares a link with the
> calculating router, the calculating router assigns the next-hop IPv6
> address to be the link-local interface address contained in Router
> X's link-LSA (see Appendix A.4.9) for the link.  This procedure is" — §4.8.2, `rfc5340.txt:2591-2595`

- Strength: description. Class: end-to-end.
- Check idea: Route to a router X on a shared link. Check that the next hop is the link-local address in the link-LSA of X.

### RFC5340-SPF-28

**For other link types, the router may take the next hop from the IPv6 source address of the Hello packet of the neighbor.**

> "packets.  For other link types, the next-hop address may be
> determined via the IPv6 source address in the neighbor's Hello
> packet." — §4.8.2, `rfc5340.txt:2598-2600`

- Strength: may. Class: end-to-end.
- Check idea: Route through a point-to-point neighbor. Check that the next hop equals the IPv6 source address of its Hello packet.

### RFC5340-SPF-29

**For an Intra-Area-Prefix-LSA, the parent vertex can be a router-LSA or a network-LSA.**

> "Additionally, when calculating routes for the area's intra-area-
> prefix-LSAs, the parent vertex can be either a router-LSA or network-
> LSA.  This is in contrast to the second stage of the OSPFv2 intra-
> area SPF (Section 16.1 in [OSPFV2]) where the parent vertex is always
> a router-LSA.  In the case where the intra-area-prefix-LSA's" — §4.8.2, `rfc5340.txt:2602-2606`

- Strength: description. Class: internal.
- Check idea: Reference a network-LSA from an Intra-Area-Prefix-LSA. Check that the router uses the network as the parent vertex.

### RFC5340-SPF-30

**When the referenced network-LSA is directly connected, the prefixes are directly connected.**

> "a router-LSA.  In the case where the intra-area-prefix-LSA's
> referenced LSA is a directly connected network-LSA, the prefixes are
> also considered to be directly connected.  In this case, the next hop" — §4.8.2, `rfc5340.txt:2606-2608`

- Strength: description. Class: end-to-end.
- Check idea: Reference a directly connected network. Check that the routes to its prefixes are directly connected.

### RFC5340-SPF-31

**In that case the next hop is only the outgoing link, with no IPv6 next-hop address.**

> "also considered to be directly connected.  In this case, the next hop
> is solely the outgoing link and no IPv6 next-hop address is selected." — §4.8.2, `rfc5340.txt:2608-2609`

- Strength: description. Class: end-to-end.
- Check idea: Check the route to a prefix of a directly connected network. Check that it has an outgoing link and no next-hop address.

## ENC: Encapsulation of OSPF packets

### RFC5340-ENC-1

**OSPF packets travel directly in IPv6, with only IPv6 and data-link headers around them.**

> "OSPF runs directly over the IPv6's network layer.  OSPF packets are
> therefore encapsulated solely by IPv6 and local data-link headers." — §A.1, `rfc5340.txt:3164-3165`

- Strength: description. Class: wire.
- Check idea: Capture an OSPF packet on a link. Check that only the data-link header and the IPv6 header come before the OSPF packet.

### RFC5340-ENC-2

**OSPF has no fragmentation of its own and relies on IPv6 fragmentation for large packets.**

> "OSPF does not define a way to fragment its protocol packets, and
> depends on IPv6 fragmentation when transmitting packets larger than" — §A.1, `rfc5340.txt:3167-3168`

- Strength: description. Class: wire.
- Check idea: Make the router send a packet larger than the link MTU. Check that IPv6 fragments it and that the OSPF packet has no fragment field.

### RFC5340-ENC-3

**An OSPF packet can be up to 65,535 bytes long.**

> "If necessary, the length of OSPF packets can be up to
> 65,535 bytes.  The OSPF packet types that are likely to be large" — §A.1, `rfc5340.txt:3169-3170`

- Strength: description. Class: encoding.
- Check idea: Send an OSPF packet of 65,535 bytes to the router. Check that the router accepts it.

### RFC5340-ENC-4

**The router should split large Database Description, Link State Request, Link State Update and Link State Acknowledgment packets into several packets, and should avoid IPv6 fragmentation.**

> "65,535 bytes.  The OSPF packet types that are likely to be large
> (Database Description, Link State Request, Link State Update, and
> Link State Acknowledgment packets) can usually be split into multiple
> protocol packets without loss of functionality.  This is recommended;
> IPv6 fragmentation should be avoided whenever possible.  Using this" — §A.1, `rfc5340.txt:3170-3174`

- Strength: should (recommended). Class: wire.
- Check idea: Make the router send a long list of LSAs. Check that the packets stay within the link MTU and that the router does not send IPv6 fragments.

### RFC5340-ENC-5

**The router should limit the size of OSPF packets on a virtual link to 1280 bytes, unless Path MTU Discovery is in use.**

> "IPv6 fragmentation should be avoided whenever possible.  Using this
> reasoning, an attempt should be made to limit the size of OSPF
> packets sent over virtual links to 1280 bytes unless Path MTU
> Discovery is being performed [MTUDISC]." — §A.1, `rfc5340.txt:3174-3177`

- Strength: should. Class: wire.
- Check idea: Make the router send a long list of LSAs over a virtual link. Check that no OSPF packet is larger than 1280 bytes.

### RFC5340-ENC-6

**OSPF uses two IPv6 multicast addresses with link-local scope, and the router never forwards packets sent to them.**

> "o  Use of IPv6 multicast.  Some OSPF messages are multicast when sent
>    over broadcast networks.  Two distinct IP multicast addresses are
>    used.  Packets sent to these multicast addresses should never be
>    forwarded; they are meant to travel a single hop only.  As such,
>    the multicast addresses have been chosen with link-local scope and" — §A.1, `rfc5340.txt:3181-3185`

- Strength: should (never forwarded). Class: end-to-end.
- Check idea: Send an OSPF packet with an OSPF multicast destination to a router that has other interfaces. Check that the router does not forward it.

### RFC5340-ENC-7

**The router sets the IPv6 Hop Limit of packets sent to the OSPF multicast addresses to 1.**

> "the multicast addresses have been chosen with link-local scope and
> packets sent to these addresses should have their IPv6 Hop Limit
> set to 1." — §A.1, `rfc5340.txt:3185-3187`

- Strength: should. Class: wire.
- Check idea: Capture the multicast OSPF packets that the router sends. Check that the Hop Limit field is 1.

### RFC5340-ENC-8

**AllSPFRouters is the multicast address FF02::5.**

> "AllSPFRouters
>    This multicast address has been assigned the value FF02::5." — §A.1, `rfc5340.txt:3199-3200`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Check that the destination address is FF02::5.

### RFC5340-ENC-9

**A router that runs OSPF should be ready to receive packets sent to AllSPFRouters.**

> "This multicast address has been assigned the value FF02::5.
> All routers running OSPF should be prepared to receive packets
> sent to this address.  Hello packets are always sent to this" — §A.1, `rfc5340.txt:3200-3202`

- Strength: should. Class: end-to-end.
- Check idea: Send a Hello packet to FF02::5. Check that the router processes it and creates a neighbor.

### RFC5340-ENC-10

**The router always sends Hello packets to AllSPFRouters.**

> "sent to this address.  Hello packets are always sent to this
> destination.  Also, certain OSPF protocol packets are sent to" — §A.1, `rfc5340.txt:3202-3203`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets of the router on a broadcast network. Check that each destination is FF02::5.

### RFC5340-ENC-11

**The router sends certain OSPF packets to AllSPFRouters during flooding.**

> "destination.  Also, certain OSPF protocol packets are sent to
> this address during the flooding procedure." — §A.1, `rfc5340.txt:3203-3204`

- Strength: description. Class: wire.
- Check idea: Make the router flood an LSA. Check that some packets leave with destination FF02::5.

### RFC5340-ENC-12

**AllDRouters is the multicast address FF02::6.**

> "AllDRouters
>    This multicast address has been assigned the value FF02::6." — §A.1, `rfc5340.txt:3206-3207`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Update packet that a non-DR router sends to the Designated Router. Check that the destination address is FF02::6.

### RFC5340-ENC-13

**The Designated Router and the Backup Designated Router must be ready to receive packets sent to AllDRouters.**

> "This multicast address has been assigned the value FF02::6.
> Both the Designated Router and Backup Designated Router must be
> prepared to receive packets destined to this address.  Certain" — §A.1, `rfc5340.txt:3207-3209`

- Strength: must. Class: end-to-end.
- Check idea: Send a Link State Update packet to FF02::6. Check that the Designated Router and the Backup Designated Router process it.

### RFC5340-ENC-14

**The router sends certain OSPF packets to AllDRouters during flooding.**

> "prepared to receive packets destined to this address.  Certain
> OSPF protocol packets are sent to this address during the
> flooding procedure." — §A.1, `rfc5340.txt:3209-3211`

- Strength: description. Class: wire.
- Check idea: Make a router that is not the Designated Router flood an LSA on a broadcast network. Check that some packets leave with destination FF02::6.

### RFC5340-ENC-15

**The router puts the value 89 in the Next Header field of the encapsulating IPv6 header.**

> "o  OSPF is IP protocol 89.  This number SHOULD be inserted in the
>    Next Header field of the encapsulating IPv6 header." — §A.1, `rfc5340.txt:3213-3214`

- Strength: should. Class: wire.
- Check idea: Capture an OSPF packet. Check that the Next Header field of the IPv6 header is 89.

### RFC5340-ENC-16

**If the routing domain maps the IPv6 Traffic Class to DSCP, the router sends OSPFv3 packets with DSCP CS6.**

> "If routers in the OSPF
> routing domain map their IPv6 Traffic Class octet to the
> Differentiated Services Code Point (DSCP) as specified in
> [DIFF-SERV], then OSPFv3 packets SHOULD be sent with their DSCP
> set to CS6 (B'110000'), as specified in [SERV-CLASS].  In networks" — §A.1, `rfc5340.txt:3218-3222`

- Strength: should. Class: wire.
- Check idea: Enable the mapping of Traffic Class to DSCP in the domain. Capture an OSPF packet. Check that the DSCP is CS6 (110000).

## OPT: The Options field

### RFC5340-OPT-1

**The Options field is 24 bits wide and the router sets it in Hello packets, Database Description packets, and some LSAs.**

> "The 24-bit OSPF Options field is present in OSPF Hello packets,
> Database Description packets, and certain LSAs (router-LSAs, network-
> LSAs, inter-area-router-LSAs, and link-LSAs)." — §A.2, `rfc5340.txt:3228-3230`

- Strength: description. Class: encoding.
- Check idea: Capture a Hello packet, a Database Description packet and a Router-LSA. Check that each has a 24-bit Options field.

### RFC5340-OPT-2

**The bits of the Options field are, from bit 16 to bit 23: two reserved bits, DC, R, N, x, E and V6.**

> "| | | | | | | | | | | | | | | | |*|*|DC|R|N|x| E|V6|" — §A.2, `rfc5340.txt:3266`

- Strength: description. Class: encoding.
- Check idea: Capture a Hello packet. Check that bit 23 is the V6 bit, bit 22 the E bit, bit 21 the x bit, bit 20 the N bit, bit 19 the R bit and bit 18 the DC bit.

### RFC5340-OPT-3

**The router clears unrecognized Options bits when it sends Hello packets, Database Description packets and LSAs.**

> "Routers should reset (i.e., clear)
> unrecognized bits in the Options field when sending Hello packets or
> Database Description packets and when originating LSAs.  Conversely," — §A.2, `rfc5340.txt:3256-3258`

- Strength: should. Class: wire.
- Check idea: Capture the Hello packets, Database Description packets and LSAs of the router. Check that the unassigned Options bits are 0.

### RFC5340-OPT-4

**The router ignores unrecognized Options bits in received packets and LSAs and processes them as usual.**

> "Database Description packets and when originating LSAs.  Conversely,
> routers encountering unrecognized Options bits in received Hello
> packets, Database Description packets, or LSAs should ignore the
> unrecognized bits and process the packet or LSA normally." — §A.2, `rfc5340.txt:3258-3261`

- Strength: should. Class: end-to-end.
- Check idea: Send a Hello packet with an unassigned Options bit set. Check that the router forms the neighbor relationship as usual.

### RFC5340-OPT-5

**If the V6 bit is clear, the router excludes the router or link from IPv6 routing calculations.**

> "If this bit is clear, the router/link should be excluded from IPv6
> routing calculations.  See Section 4.8 for details." — §A.2, `rfc5340.txt:3274-3275`

- Strength: should. Class: end-to-end.
- Check idea: Originate a Router-LSA with the V6 bit clear. Check that no route in the routing table of the receiving router uses that router.

### RFC5340-OPT-6

**The E bit describes how the router floods AS-external-LSAs.**

> "This bit describes the way AS-external-LSAs are flooded, as
> described in Sections 3.6, 9.5, 10.8, and 12.1.2 of [OSPFV2]." — §A.2, `rfc5340.txt:3278-3279`

- Strength: description. Class: wire.
- Check idea: Check that the Options field has the E bit as specified for RFC 2328, for example that an area that does not flood AS-external-LSAs has E clear.

### RFC5340-OPT-7

**The router sets the x bit to 0 and ignores it on receipt.**

> "This bit was previously used by MOSPF (see [MOSPF]), which has
> been deprecated for OSPFv3.  The bit should be set to 0 and
> ignored when received.  It may be reassigned in the future." — §A.2, `rfc5340.txt:3282-3284`

- Strength: should (set to 0, ignore), may (reassigned later). Class: wire.
- Check idea: Capture a Hello packet. Check that the x bit is 0. Send a Hello packet with the x bit set. Check that the router ignores the bit.

### RFC5340-OPT-8

**The N bit shows that the router is attached to an NSSA.**

> "This bit indicates whether or not the router is attached to an
> NSSA as specified in [NSSA]." — §A.2, `rfc5340.txt:3287-3288`

- Strength: description. Class: wire.
- Check idea: Attach the router to an NSSA. Check that the N bit is set in its Hello packets.

### RFC5340-OPT-9

**The R bit shows whether the originator is an active router. If it is clear, no route passes through that router.**

> "active router.  If the router bit is clear, then routes that
> transit the advertising node cannot be computed.  Clearing the" — §A.2, `rfc5340.txt:3292-3293`

- Strength: description. Class: end-to-end.
- Check idea: Originate an LSA with the R bit clear. Check that the receiving router computes no route that passes through the originator.

### RFC5340-OPT-10

**The DC bit shows how the router handles demand circuits.**

> "This bit describes the router's handling of demand circuits, as
> specified in [DEMAND]." — §A.2, `rfc5340.txt:3299-3300`

- Strength: description. Class: wire.
- Check idea: Enable demand circuit handling. Check that the DC bit is set in the Options field.

### RFC5340-OPT-11

**The two bits marked with an asterisk are reserved for the migration of OSPFv2 protocol extensions.**

> "These bits are reserved for migration of OSPFv2 protocol
> extensions." — §A.2, `rfc5340.txt:3312-3313`

- Strength: description. Class: encoding.
- Check idea: Capture a Hello packet. Check that bits 16 and 17 of the Options field are 0.

## PKT: The OSPF packet header

### RFC5340-PKT-1

**Every OSPF packet starts with a standard 16-byte header, and there are five packet types.**

> "There are five distinct OSPF packet types.  All OSPF packet types
> begin with a standard 16-byte header.  This header is described" and
> "Every OSPF packet starts with a standard 16-byte header.  Together" — §A.3, `rfc5340.txt:3317-3318`, `rfc5340.txt:3333`

- Strength: description. Class: encoding.
- Check idea: Capture one packet of each type. Check that each starts with a header of 16 bytes.

### RFC5340-PKT-2

**The Version field is 8 bits wide and holds 3.**

> "The OSPF version number.  This specification documents version 3
> of the OSPF protocol." and
> "|   Version #   |     Type      |         Packet length         |" — §A.3.1, `rfc5340.txt:3354-3355`, `rfc5340.txt:3342`

- Strength: description. Class: wire.
- Check idea: Capture an OSPF packet. Check that the first byte is 3.

### RFC5340-PKT-3

**The Type field is 8 bits wide: 1 is Hello, 2 is Database Description, 3 is Link State Request, 4 is Link State Update, 5 is Link State Acknowledgment.**

> "The OSPF packet types are as follows.  See Appendix A.3.2 through
> Appendix A.3.6 for details.
>
>       Type   Description
>       ---------------------------------
>       1      Hello
>       2      Database Description
>       3      Link State Request
>       4      Link State Update
>       5      Link State Acknowledgment" — §A.3.1, `rfc5340.txt:3368-3377`

- Strength: description. Class: wire.
- Check idea: Capture packets of the five kinds. Check that the second byte is 1, 2, 3, 4 and 5 respectively.

### RFC5340-PKT-4

**The Packet length field is 16 bits wide and holds the length of the OSPF packet in bytes, with the header.**

> "The length of the OSPF protocol packet in bytes.  This length
> includes the standard OSPF header." — §A.3.1, `rfc5340.txt:3380-3381`

- Strength: description. Class: encoding.
- Check idea: Capture an OSPF packet. Check that the Packet length field equals the size of the OSPF packet in bytes.

### RFC5340-PKT-5

**The Router ID field is 32 bits wide and holds the Router ID of the source of the packet.**

> "The Router ID of the packet's source." and
> "|                         Router ID                             |" — §A.3.1, `rfc5340.txt:3384`, `rfc5340.txt:3344`

- Strength: description. Class: wire.
- Check idea: Capture an OSPF packet. Check that the Router ID field equals the Router ID of the sending router.

### RFC5340-PKT-6

**The Area ID field is 32 bits wide and holds the number of the area to which the packet belongs.**

> "A 32-bit number identifying the area to which this packet belongs." and
> "|                          Area ID                              |" — §A.3.1, `rfc5340.txt:3387`, `rfc5340.txt:3346`

- Strength: description. Class: wire.
- Check idea: Capture an OSPF packet on an interface in area 1. Check that the Area ID field is 1.

### RFC5340-PKT-7

**Every OSPF packet belongs to one area, and most packets travel one hop.**

> "A 32-bit number identifying the area to which this packet belongs.
> All OSPF packets are associated with a single area.  Most travel a
> single hop only.  Packets traversing a virtual link are labeled" — §A.3.1, `rfc5340.txt:3387-3389`

- Strength: description. Class: wire.
- Check idea: Capture OSPF packets on a link. Check that each packet has one Area ID and that its Hop Limit is 1.

### RFC5340-PKT-8

**A packet that crosses a virtual link carries the backbone Area ID 0.**

> "single hop only.  Packets traversing a virtual link are labeled
> with the backbone Area ID of 0." — §A.3.1, `rfc5340.txt:3389-3390`

- Strength: description. Class: wire.
- Check idea: Capture a packet that the router sends over a virtual link. Check that the Area ID is 0.

### RFC5340-PKT-9

**The Checksum field is 16 bits wide and holds the one's complement of the one's complement sum of the OSPF packet, as for IPv6 upper-layer protocols.**

> "OSPF uses the standard checksum calculation for IPv6 applications:
> The 16-bit one's complement of the one's complement sum of the
> entire contents of the packet, starting with the OSPF packet
> header, and prepending a" and
> "of IPv6 header fields, as
> specified in Section 8.1 of [IPV6]." — §A.3.1, `rfc5340.txt:3393-3396`, `rfc5340.txt:3396-3397`

- Strength: description. Class: encoding.
- Check idea: Capture an OSPF packet. Compute the IPv6 upper-layer checksum with the pseudo-header. Check that the value equals the Checksum field.

### RFC5340-PKT-10

**The Upper-Layer Packet Length in the pseudo-header is the Packet length field of the OSPF header.**

> "in the pseudo-header is set to the value of the OSPF
> packet header's length field." — §A.3.1, `rfc5340.txt:3398-3399`

- Strength: description. Class: encoding.
- Check idea: Compute the checksum of a captured packet with the Packet length value as upper-layer length. Check that it equals the Checksum field.

### RFC5340-PKT-11

**The Next Header value in the pseudo-header is 89.**

> "The Next Header value used in the
> pseudo-header is 89." — §A.3.1, `rfc5340.txt:3399-3400`

- Strength: description. Class: encoding.
- Check idea: Compute the checksum of a captured packet with Next Header 89 in the pseudo-header. Check that it equals the Checksum field.

### RFC5340-PKT-12

**If the packet length is odd, the sender adds a zero byte before it computes the checksum.**

> "pseudo-header is 89.  If the packet's length is not an integral
> number of 16-bit words, the packet is padded with a byte of zero
> before checksumming.  Before computing the checksum, the checksum" — §A.3.1, `rfc5340.txt:3400-3402`

- Strength: description. Class: encoding.
- Check idea: Capture a packet with an odd length. Check that the checksum is correct when computed over the packet plus one zero byte.

### RFC5340-PKT-13

**The sender sets the Checksum field to 0 before it computes the checksum.**

> "before checksumming.  Before computing the checksum, the checksum
> field in the OSPF packet header is set to 0." — §A.3.1, `rfc5340.txt:3402-3403`

- Strength: description. Class: encoding.
- Check idea: Capture an OSPF packet. Set the Checksum field to 0, compute the checksum, and check that it equals the original value.

### RFC5340-PKT-14

**The Instance ID field is 8 bits wide. Each OSPF instance on a link has its own Instance ID, with link-local meaning only.**

> "Instance ID
>    Enables multiple instances of OSPF to be run over a single link.
>    Each protocol instance would be assigned a separate Instance ID;
>    the Instance ID has link-local significance only.  Received" and
> "|          Checksum             |  Instance ID  |      0        |" — §A.3.1, `rfc5340.txt:3405-3408`, `rfc5340.txt:3348`

- Strength: description. Class: wire.
- Check idea: Run two instances on one link. Check that the packets of each instance carry their own Instance ID.

### RFC5340-PKT-15

**The router discards a received packet whose Instance ID differs from the Instance ID of the receiving interface.**

> "Received
> packets whose Instance ID is not equal to the receiving
> interface's Instance ID are discarded." — §A.3.1, `rfc5340.txt:3408-3410`

- Strength: description. Class: end-to-end.
- Check idea: Send a Hello packet with a wrong Instance ID. Check that the router creates no neighbor.

### RFC5340-PKT-16

**The sender sets the reserved 8-bit field of the header to 0.**

> "These fields are reserved.  They SHOULD be set to 0 when sending
> protocol packets" — §A.3.1, `rfc5340.txt:3424-3425`

- Strength: should. Class: wire.
- Check idea: Capture an OSPF packet. Check that the last byte of the header is 0.

### RFC5340-PKT-17

**The receiver ignores the reserved 8-bit field of the header.**

> "MUST be ignored when receiving protocol
> packets." — §A.3.1, `rfc5340.txt:3425-3426`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with a non-zero reserved field. Check that the router processes the packet as usual.

## HELLOF: The Hello packet

### RFC5340-HELLOF-1

**A Hello packet has packet type 1.**

> "Hello packets are OSPF packet type 1." and
> "|      3        |       1       |         Packet Length         |" — §A.3.2, `rfc5340.txt:3430`, `rfc5340.txt:3448`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Check that the Type field is 1 and the Version field is 3.

### RFC5340-HELLOF-2

**The router sends Hello packets periodically on all interfaces, including virtual links, to set up and keep neighbor relationships.**

> "These packets are sent
> periodically on all interfaces (including virtual links) in order to
> establish and maintain neighbor relationships.  In addition, Hello" — §A.3.2, `rfc5340.txt:3430-3432`

- Strength: description. Class: wire.
- Check idea: Capture the packets on an interface and on a virtual link. Check that Hello packets leave at regular intervals on both.

### RFC5340-HELLOF-3

**The router multicasts Hello packets on links that support multicast or broadcast, so that it finds neighbors dynamically.**

> "establish and maintain neighbor relationships.  In addition, Hello
> packets are multicast on those links having a multicast or broadcast
> capability, enabling dynamic discovery of neighboring routers." — §A.3.2, `rfc5340.txt:3432-3434`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on a broadcast link. Check that they go to a multicast destination and that a new router becomes a neighbor with no configuration.

### RFC5340-HELLOF-4

**All routers on a common link must agree on HelloInterval and RouterDeadInterval.**

> "All routers connected to a common link must agree on certain
> parameters (HelloInterval and RouterDeadInterval).  These parameters" — §A.3.2, `rfc5340.txt:3436-3437`

- Strength: must. Class: end-to-end.
- Check idea: Send a Hello packet with a different HelloInterval. Check that the router does not form a neighbor relationship. Repeat for RouterDeadInterval.

### RFC5340-HELLOF-5

**The router puts HelloInterval and RouterDeadInterval in Hello packets, so that a difference stops the neighbor relationship.**

> "These parameters
> are included in Hello packets allowing differences to inhibit the
> forming of neighbor relationships.  The Hello packet also contains" — §A.3.2, `rfc5340.txt:3437-3439`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Check that it carries the HelloInterval and the RouterDeadInterval of the interface.

### RFC5340-HELLOF-6

**The Interface ID field is 32 bits wide and holds a number that identifies the interface among the interfaces of the router.**

> "32-bit number uniquely identifying this interface among the
> collection of this router's interfaces.  For example, in some" and
> "|                        Interface ID                           |" — §A.3.2, `rfc5340.txt:3480-3481`, `rfc5340.txt:3456`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets of two interfaces of one router. Check that the Interface ID values differ.

### RFC5340-HELLOF-7

**The Rtr Priority field is 8 bits wide and holds the Router Priority of the router. The router uses it in the election.**

> "This router's Router Priority.  Used in (Backup) Designated Router
> election." and
> "| Rtr Priority  |             Options                           |" — §A.3.2, `rfc5340.txt:3486-3487`, `rfc5340.txt:3458`

- Strength: description. Class: wire.
- Check idea: Set a Router Priority on an interface. Check that the Rtr Priority field of its Hello packets has this value.

### RFC5340-HELLOF-8

**A router with Rtr Priority 0 cannot become Designated Router or Backup Designated Router.**

> "If set to 0, the router will be ineligible to become
> (Backup) Designated Router." — §A.3.2, `rfc5340.txt:3487-3488`

- Strength: description. Class: end-to-end.
- Check idea: Set the Router Priority to 0 on all routers but one on a broadcast link. Check that the router with priority 0 is never Designated Router or Backup Designated Router.

### RFC5340-HELLOF-9

**The Options field of a Hello packet is 24 bits wide and holds the optional capabilities of the router.**

> "The optional capabilities supported by the router, as documented
> in Section A.2." and
> "| Rtr Priority  |             Options                           |" — §A.3.2, `rfc5340.txt:3491-3492`, `rfc5340.txt:3458`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Check that the Options field holds the optional capabilities of the router.

### RFC5340-HELLOF-10

**The HelloInterval field is 16 bits wide and holds the number of seconds between Hello packets of the router.**

> "The number of seconds between this router's Hello packets." and
> "|        HelloInterval          |       RouterDeadInterval      |" — §A.3.2, `rfc5340.txt:3495`, `rfc5340.txt:3460`

- Strength: description. Class: wire.
- Check idea: Set HelloInterval to 7 seconds. Check that the field is 7 and that Hello packets leave every 7 seconds.

### RFC5340-HELLOF-11

**The RouterDeadInterval field is 16 bits wide and holds the number of seconds before the router declares a silent router down.**

> "The number of seconds before declaring a silent router down." — §A.3.2, `rfc5340.txt:3498`

- Strength: description. Class: wire.
- Check idea: Set RouterDeadInterval to 28 seconds. Check that the field is 28.

### RFC5340-HELLOF-12

**The Designated Router ID field is 32 bits wide and holds the Router ID of the Designated Router as the sending router sees it.**

> "The sending router's view of the identity of the Designated Router
> for this network.  The Designated Router is identified by its
> Router ID." and
> "|                   Designated Router ID                        |" — §A.3.2, `rfc5340.txt:3501-3503`, `rfc5340.txt:3462`

- Strength: description. Class: wire.
- Check idea: Elect a Designated Router. Check that the field in the Hello packets of the other routers is the Router ID of the Designated Router.

### RFC5340-HELLOF-13

**The router sets the Designated Router ID field to 0.0.0.0 when it sees no Designated Router.**

> "Router ID.  It is set to 0.0.0.0 if there is no Designated Router." — §A.3.2, `rfc5340.txt:3503`

- Strength: description. Class: wire.
- Check idea: Capture the first Hello packet of a router on a new link. Check that the Designated Router ID is 0.0.0.0.

### RFC5340-HELLOF-14

**The Backup Designated Router ID field is 32 bits wide and holds the Router ID of the Backup Designated Router as the sending router sees it.**

> "The sending router's view of the identity of the Backup Designated
> Router for this network.  The Backup Designated Router is
> identified by its IP Router ID." and
> "|                Backup Designated Router ID                    |" — §A.3.2, `rfc5340.txt:3506-3508`, `rfc5340.txt:3464`

- Strength: description. Class: wire.
- Check idea: Elect a Backup Designated Router. Check that the field in the Hello packets of the other routers is its Router ID.

### RFC5340-HELLOF-15

**The router sets the Backup Designated Router ID field to 0.0.0.0 when it sees no Backup Designated Router.**

> "It is set to 0.0.0.0 if there is
> no Backup Designated Router." — §A.3.2, `rfc5340.txt:3508-3509`

- Strength: description. Class: wire.
- Check idea: Capture the first Hello packet of a router on a new link. Check that the Backup Designated Router ID is 0.0.0.0.

### RFC5340-HELLOF-16

**Each Neighbor ID field is 32 bits wide and holds the Router ID of a router on the network whose neighbor state is 1-Way or higher.**

> "The Router IDs of each router on the network with neighbor state
> 1-Way or greater." and
> "|                         Neighbor ID                           |" — §A.3.2, `rfc5340.txt:3512-3513`, `rfc5340.txt:3466`

- Strength: description. Class: wire.
- Check idea: Bring a neighbor to state 1-Way. Check that the next Hello packet of the router lists its Router ID. Check that a router in state Down is not listed.

## DDF: The Database Description packet

### RFC5340-DDF-1

**A Database Description packet has packet type 2.**

> "Database Description packets are OSPF packet type 2." and
> "|      3        |       2       |        Packet Length           |" — §A.3.3, `rfc5340.txt:3517`, `rfc5340.txt:3538`

- Strength: description. Class: wire.
- Check idea: Capture a Database Description packet. Check that the Type field is 2 and the Version field is 3.

### RFC5340-DDF-2

**The routers exchange Database Description packets while they set up an adjacency, and the packets describe the link-state database.**

> "These packets
> are exchanged when an adjacency is being initialized.  They describe
> the contents of the link-state database.  Multiple packets may be" — §A.3.3, `rfc5340.txt:3517-3519`

- Strength: description. Class: wire.
- Check idea: Bring up an adjacency. Capture the packets. Check that Database Description packets list the LSAs of the database.

### RFC5340-DDF-3

**The router may use several Database Description packets to describe the database.**

> "Multiple packets may be
> used to describe the database.  For this purpose, a poll-response" — §A.3.3, `rfc5340.txt:3519-3520`

- Strength: may. Class: wire.
- Check idea: Give the router a database larger than one packet. Check that it sends several Database Description packets.

### RFC5340-DDF-4

**One router is the master and the other is the slave.**

> "used to describe the database.  For this purpose, a poll-response
> procedure is used.  One of the routers is designated to be the master
> and the other is the slave." — §A.3.3, `rfc5340.txt:3520-3522`

- Strength: description. Class: internal.
- Check idea: Bring up an adjacency. Check that one router sends packets with the MS bit set and the other sends packets with the MS bit clear.

### RFC5340-DDF-5

**The master sends Database Description packets as polls and the slave answers them with Database Description packets as responses.**

> "and the other is the slave.  The master sends Database Description
> packets (polls) that are acknowledged by Database Description packets
> sent by the slave (responses).  The responses are linked to the polls" — §A.3.3, `rfc5340.txt:3522-3524`

- Strength: description. Class: wire.
- Check idea: Capture a database exchange. Check that every packet of the master gets one packet from the slave.

### RFC5340-DDF-6

**The DD sequence numbers link the responses to the polls.**

> "sent by the slave (responses).  The responses are linked to the polls
> via the packets' DD sequence numbers." — §A.3.3, `rfc5340.txt:3524-3525`

- Strength: description. Class: wire.
- Check idea: Capture a database exchange. Check that each response of the slave has the DD sequence number of the poll of the master.

### RFC5340-DDF-7

**The Database Description packet has two reserved fields, 8 bits before the Options field and 8 bits before the flags, with five zero bits in the flags byte.**

> "|       0       |               Options                          |" and
> "|        Interface MTU          |      0        |0|0|0|0|0|I|M|MS|" — §A.3.3, `rfc5340.txt:3546`, `rfc5340.txt:3548`

- Strength: description. Class: encoding.
- Check idea: Capture a Database Description packet. Check that the reserved fields and the five high bits of the flags byte are 0.

### RFC5340-DDF-8

**The router sends Database Description packets as RFC 2328 section 10.8 says.**

> "describing a piece of the link-state database.  The sending of
> Database Description packets is documented in Section 10.8 of
> [OSPFV2]." — §A.3.3, `rfc5340.txt:3569-3571`

- Strength: description. Class: end-to-end.
- Check idea: Bring up an adjacency with the sending rules of RFC 2328 section 10.8. Check that the exchange completes.

### RFC5340-DDF-9

**The router receives Database Description packets as RFC 2328 section 10.6 says.**

> "[OSPFV2].  The reception of Database Description packets is
> documented in Section 10.6 of [OSPFV2]." — §A.3.3, `rfc5340.txt:3571-3572`

- Strength: description. Class: end-to-end.
- Check idea: Send Database Description packets that RFC 2328 section 10.6 covers, including a duplicate. Check that the router acts as that section says.

### RFC5340-DDF-10

**The Options field of a Database Description packet is 24 bits wide and holds the optional capabilities of the router.**

> "The optional capabilities supported by the router, as documented
> in Section A.2." and
> "|       0       |               Options                          |" — §A.3.3, `rfc5340.txt:3575-3576`, `rfc5340.txt:3546`

- Strength: description. Class: wire.
- Check idea: Capture a Database Description packet. Check that the Options field equals the Options field of the Hello packets.

### RFC5340-DDF-11

**The Interface MTU field is 16 bits wide and holds the size in bytes of the largest IPv6 datagram that the interface can send without fragmentation.**

> "The size in bytes of the largest IPv6 datagram that can be sent
> out the associated interface without fragmentation.  The MTUs of" and
> "|        Interface MTU          |      0        |0|0|0|0|0|I|M|MS|" — §A.3.3, `rfc5340.txt:3579-3580`, `rfc5340.txt:3548`

- Strength: description. Class: wire.
- Check idea: Set the MTU of an interface to 1400. Check that the Interface MTU field of its Database Description packets is 1400.

### RFC5340-DDF-12

**The router sets the Interface MTU field to 0 in Database Description packets sent over a virtual link.**

> "Interface MTU should be set to 0 in Database Description packets
> sent over virtual links." — §A.3.3, `rfc5340.txt:3591-3592`

- Strength: should. Class: wire.
- Check idea: Capture a Database Description packet sent over a virtual link. Check that the Interface MTU field is 0.

### RFC5340-DDF-13

**The I bit is 1 when the packet is the first in the sequence of Database Description packets.**

> "The Init bit.  When set to 1, this packet is the first in the
> sequence of Database Description packets." — §A.3.3, `rfc5340.txt:3595-3596`

- Strength: description. Class: wire.
- Check idea: Capture a database exchange. Check that only the first packet of a router has the I bit set.

### RFC5340-DDF-14

**The M bit is 1 when more Database Description packets follow.**

> "The More bit.  When set to 1, it indicates that more Database
> Description packets are to follow." — §A.3.3, `rfc5340.txt:3599-3600`

- Strength: description. Class: wire.
- Check idea: Capture a database exchange with several packets. Check that the M bit is set in all but the last packet of a router.

### RFC5340-DDF-15

**The MS bit is 1 when the router is the master during the database exchange, and 0 when it is the slave.**

> "The Master/Slave bit.  When set to 1, it indicates that the router
> is the master during the Database Exchange process.  Otherwise,
> the router is the slave." — §A.3.3, `rfc5340.txt:3603-3605`

- Strength: description. Class: wire.
- Check idea: Capture a database exchange. Check that the MS bit is 1 in the packets of the master and 0 in the packets of the slave.

### RFC5340-DDF-16

**The DD sequence number is 32 bits wide and orders the Database Description packets.**

> "Used to sequence the collection of Database Description packets." and
> "|                    DD sequence number                          |" — §A.3.3, `rfc5340.txt:3608`, `rfc5340.txt:3550`

- Strength: description. Class: wire.
- Check idea: Capture a database exchange. Check that the DD sequence numbers of the packets increase in order.

### RFC5340-DDF-17

**The initial DD sequence number, in the packet with the I bit set, is unique.**

> "The initial value (indicated by the Init bit being set) should be
> unique." — §A.3.3, `rfc5340.txt:3609-3610`

- Strength: should. Class: wire.
- Check idea: Bring up the same adjacency twice. Check that the initial DD sequence number differs between the two exchanges.

### RFC5340-DDF-18

**The DD sequence number increases until both routers have sent the complete database.**

> "The DD sequence number then increments until the complete
> database for both the master and slave routers have been
> exchanged." — §A.3.3, `rfc5340.txt:3610-3612`

- Strength: description. Class: wire.
- Check idea: Capture a database exchange. Check that the DD sequence number increases by 1 for each poll until the exchange ends.

### RFC5340-DDF-19

**The rest of the packet is a list of LSA headers, possibly of a part of the database.**

> "The rest of the packet consists of a (possibly partial) list of the
> link-state database's pieces.  Each LSA in the database is described
> by its LSA header.  The LSA header is documented in Appendix A.4.2." — §A.3.3, `rfc5340.txt:3614-3616`

- Strength: description. Class: wire.
- Check idea: Capture a Database Description packet. Check that after the fixed fields there is a list of 20-byte LSA headers.

## LSRF: The Link State Request packet

### RFC5340-LSRF-1

**A Link State Request packet has packet type 3.**

> "Link State Request packets are OSPF packet type 3." and
> "|      3        |       3       |        Packet Length          |" — §A.3.4, `rfc5340.txt:3622`, `rfc5340.txt:3650`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Request packet. Check that the Type field is 3 and the Version field is 3.

### RFC5340-LSRF-2

**The router sends a Link State Request packet to ask for the parts of the neighbor database that are more recent.**

> "find that parts of its link-state database are out-of-date.  The Link
> State Request packet is used to request the pieces of the neighbor's
> database that are more up-to-date.  Multiple Link State Request" — §A.3.4, `rfc5340.txt:3624-3626`

- Strength: description. Class: wire.
- Check idea: Let a neighbor offer an LSA that is newer than the database of the router. Check that the router sends a Link State Request for it.

### RFC5340-LSRF-3

**The Link State Request packet does not carry the LS sequence number, LS checksum or LS age of the LSA that is wanted.**

> "precise instance of the database pieces it is requesting.  Each
> instance is defined by its LS sequence number, LS checksum, and LS
> age, although these fields are not specified in the Link State
> Request packet itself.  The router may receive even more recent LSA" — §A.3.4, `rfc5340.txt:3630-3633`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Request packet. Check that each request holds only LS type, Link State ID and Advertising Router.

### RFC5340-LSRF-4

**The router may receive an LSA instance that is more recent than the one it requested.**

> "Request packet itself.  The router may receive even more recent LSA
> instances in response." — §A.3.4, `rfc5340.txt:3633-3634`

- Strength: may. Class: end-to-end.
- Check idea: Send an instance that is newer than the requested one. Check that the router accepts and installs it.

### RFC5340-LSRF-5

**The router sends Link State Request packets as RFC 2328 section 10.9 says.**

> "The sending of Link State Request packets is documented in Section
> 10.9 of [OSPFV2]." — §A.3.4, `rfc5340.txt:3636-3637`

- Strength: description. Class: end-to-end.
- Check idea: Set up an exchange that needs requests. Check that the requests follow RFC 2328 section 10.9.

### RFC5340-LSRF-6

**The router receives Link State Request packets as RFC 2328 section 10.7 says.**

> "The reception of Link State Request packets is
> documented in Section 10.7 of [OSPFV2]." — §A.3.4, `rfc5340.txt:3637-3638`

- Strength: description. Class: end-to-end.
- Check idea: Send a Link State Request. Check that the router answers as RFC 2328 section 10.7 says.

### RFC5340-LSRF-7

**The LS Type field of a request is 16 bits wide and is preceded by a 16-bit field of zeros.**

> "Each LSA requested is specified by its LS type, Link State ID, and" and
> "|              0                |        LS Type                |" — §A.3.4, `rfc5340.txt:3668`, `rfc5340.txt:3658`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Request packet. Check that the first 16 bits of each request are 0 and the next 16 bits are the LS type.

### RFC5340-LSRF-8

**The Link State ID field of a request is 32 bits wide and the Advertising Router field is 32 bits wide.**

> "Link State ID, and
> Advertising Router.";
> "|                         Link State ID                         |" and
> "|                       Advertising Router                      |" — §A.3.4, `rfc5340.txt:3668-3669`, `rfc5340.txt:3660`, `rfc5340.txt:3662`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Request packet. Check that each request is 12 bytes long.

### RFC5340-LSRF-9

**A request names the LSA by LS type, Link State ID and Advertising Router, with no instance.**

> "This uniquely identifies the LSA without
> specifying its instance.  Link State Request packets are understood" — §A.3.4, `rfc5340.txt:3669-3670`

- Strength: description. Class: wire.
- Check idea: Capture a request. Check that the three fields match the LSA that is wanted and that no instance fields exist.

### RFC5340-LSRF-10

**A Link State Request asks for the most recent instance of the named LSA.**

> "specifying its instance.  Link State Request packets are understood
> to be requests for the most recent instance of the specified LSAs." — §A.3.4, `rfc5340.txt:3670-3671`

- Strength: description. Class: end-to-end.
- Check idea: Hold two instances of an LSA in the neighbor. Check that the router receives the more recent instance after the request.

## LSUF: The Link State Update packet

### RFC5340-LSUF-1

**A Link State Update packet has packet type 4.**

> "Link State Update packets are OSPF packet type 4." and
> "|      3        |       4       |         Packet Length         |" — §A.3.5, `rfc5340.txt:3675`, `rfc5340.txt:3706`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Update packet. Check that the Type field is 4 and the Version field is 3.

### RFC5340-LSUF-2

**Link State Update packets flood LSAs, and each packet carries LSAs one hop further from their origin.**

> "These packets
> implement the flooding of LSAs.  Each Link State Update packet
> carries a collection of LSAs one hop further from their origin." — §A.3.5, `rfc5340.txt:3675-3677`

- Strength: description. Class: wire.
- Check idea: Originate an LSA. Check that the neighbors of the originating router receive it in a Link State Update packet.

### RFC5340-LSUF-3

**A Link State Update packet may hold several LSAs.**

> "Several LSAs may be included in a single packet." — §A.3.5, `rfc5340.txt:3678`

- Strength: may. Class: wire.
- Check idea: Originate several LSAs at once. Check that one Link State Update packet holds more than one LSA.

### RFC5340-LSUF-4

**The router multicasts Link State Update packets on physical networks that support multicast or broadcast.**

> "Link State Update packets are multicast on those physical networks
> that support multicast/broadcast." — §A.3.5, `rfc5340.txt:3680-3681`

- Strength: description. Class: wire.
- Check idea: Flood an LSA on a broadcast network. Check that the Link State Update packet has a multicast destination.

### RFC5340-LSUF-5

**Link State Acknowledgment packets acknowledge flooded LSAs.**

> "In order to make the flooding
> procedure reliable, flooded LSAs are acknowledged in Link State
> Acknowledgment packets.  If retransmission of certain LSAs is" — §A.3.5, `rfc5340.txt:3681-3683`

- Strength: description. Class: wire.
- Check idea: Flood an LSA to a neighbor. Check that the neighbor answers with a Link State Acknowledgment packet.

### RFC5340-LSUF-6

**The router sends retransmitted LSAs in unicast Link State Update packets.**

> "If retransmission of certain LSAs is
> necessary, the retransmitted LSAs are always carried by unicast Link
> State Update packets." — §A.3.5, `rfc5340.txt:3683-3685`

- Strength: description. Class: wire.
- Check idea: Drop the acknowledgment of an LSA. Check that the retransmitted LSA goes in a Link State Update packet with a unicast destination.

### RFC5340-LSUF-7

**The # LSAs field is 32 bits wide and holds the number of LSAs in the update.**

> "The number of LSAs included in this update." and
> "|                           # LSAs                              |" — §A.3.5, `rfc5340.txt:3726`, `rfc5340.txt:3714`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Update packet. Check that the field equals the number of LSAs in the packet.

### RFC5340-LSUF-8

**The body of the packet is a list of LSAs.**

> "The body of the Link State Update packet consists of a list of LSAs." — §A.3.5, `rfc5340.txt:3728`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Update packet. Check that after the # LSAs field there is a list of whole LSAs.

### RFC5340-LSUF-9

**Each LSA in the packet begins with a common 20-byte header.**

> "Each LSA begins with a common 20-byte header, described in" — §A.3.5, `rfc5340.txt:3729`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Update packet. Check that each LSA starts with a header of 20 bytes.

## LSAKF: The Link State Acknowledgment packet

### RFC5340-LSAKF-1

**A Link State Acknowledgment packet has packet type 5.**

> "Link State Acknowledgment packets are OSPF packet type 5." and
> "|      3        |       5       |        Packet Length          |" — §A.3.6, `rfc5340.txt:3735`, `rfc5340.txt:3765`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Acknowledgment packet. Check that the Type field is 5 and the Version field is 3.

### RFC5340-LSAKF-2

**The router acknowledges flooded LSAs explicitly or implicitly.**

> "To make
> the flooding of LSAs reliable, flooded LSAs are explicitly or
> implicitly acknowledged.  Explicit acknowledgment is accomplished" — §A.3.6, `rfc5340.txt:3735-3737`

- Strength: description. Class: wire.
- Check idea: Flood an LSA. Check that the neighbor acknowledges it, in a packet or with an LSA of the same instance in an update.

### RFC5340-LSAKF-3

**Explicit acknowledgment uses Link State Acknowledgment packets.**

> "Explicit acknowledgment is accomplished
> through the sending and receiving of Link State Acknowledgment
> packets." — §A.3.6, `rfc5340.txt:3737-3739`

- Strength: description. Class: wire.
- Check idea: Flood an LSA. Check that an explicit acknowledgment is a Link State Acknowledgment packet.

### RFC5340-LSAKF-4

**The router sends Link State Acknowledgment packets as RFC 2328 section 13.5 says.**

> "The sending of Link State Acknowledgment packets is
> documented in Section 13.5 of [OSPFV2]." — §A.3.6, `rfc5340.txt:3739-3740`

- Strength: description. Class: end-to-end.
- Check idea: Flood an LSA. Check that the acknowledgment follows RFC 2328 section 13.5.

### RFC5340-LSAKF-5

**The router receives Link State Acknowledgment packets as RFC 2328 section 13.7 says.**

> "The reception of Link State
> Acknowledgment packets is documented in Section 13.7 of [OSPFV2]." — §A.3.6, `rfc5340.txt:3740-3741`

- Strength: description. Class: end-to-end.
- Check idea: Send an acknowledgment for an LSA that is in the retransmission list. Check that the router acts as RFC 2328 section 13.7 says.

### RFC5340-LSAKF-6

**One Link State Acknowledgment packet may acknowledge several LSAs.**

> "Multiple LSAs MAY be acknowledged in a single Link State
> Acknowledgment packet." — §A.3.6, `rfc5340.txt:3743-3744`

- Strength: may. Class: wire.
- Check idea: Flood several LSAs at once. Check that one acknowledgment packet lists more than one LSA header.

### RFC5340-LSAKF-7

**The router sends the acknowledgment to AllSPFRouters, to AllDRouters, or to the unicast address of a neighbor, as the interface state and the sender of the update require.**

> "Acknowledgment packet.  Depending on the state of the sending
> interface and the sender of the corresponding Link State Update
> packet, a Link State Acknowledgment packet is sent to the multicast
> address AllSPFRouters, the multicast address AllDRouters, or to a
> neighbor's unicast address (see Section 13.5 of [OSPFV2] for
> details)." — §A.3.6, `rfc5340.txt:3744-3749`

- Strength: description. Class: wire.
- Check idea: Flood LSAs in the cases of RFC 2328 section 13.5. Check that each acknowledgment goes to the destination that the section names.

### RFC5340-LSAKF-8

**The body of the packet is a list of LSA headers, in the same way as in a Database Description packet.**

> "The format of this packet is similar to that of the Data Description
> packet.  The body of both packets is simply a list of LSA headers." — §A.3.6, `rfc5340.txt:3759-3760`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Acknowledgment packet. Check that after the common header there is a list of 20-byte LSA headers.

### RFC5340-LSAKF-9

**Each acknowledged LSA is described by its LSA header.**

> "Each acknowledged LSA is described by its LSA header." — §A.3.6, `rfc5340.txt:3787`

- Strength: description. Class: wire.
- Check idea: Acknowledge an LSA. Check that the header in the acknowledgment equals the header of the LSA that it acknowledges.

## PFX: The IPv6 prefix representation and the prefix options

### RFC5340-PFX-1

**Every LSA begins with a standard 20-byte LSA header.**

> "Each LSA begins
> with a standard 20-byte LSA header.  This header is explained in
> Appendix A.4.2.  Succeeding sections describe each LSA type" — §A.4, `rfc5340.txt:3794-3796`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of every type. Check that each starts with a header of 20 bytes.

### RFC5340-PFX-2

**Every router originates a router-LSA.**

> "Every router
> originates a router-LSA." — §A.4, `rfc5340.txt:3799-3800`

- Strength: description. Class: wire.
- Check idea: Start a router in an area. Check that it originates a Router-LSA.

### RFC5340-PFX-3

**The Designated Router originates a network-LSA for each link.**

> "A network-LSA is advertised for each link
> by its Designated Router." — §A.4, `rfc5340.txt:3800-3801`

- Strength: description. Class: wire.
- Check idea: Elect a Designated Router on a broadcast link. Check that it originates a Network-LSA for the link.

### RFC5340-PFX-4

**The router advertises its link-local addresses to its neighbors in link-LSAs.**

> "A router's link-local addresses are
> advertised to its neighbors in link-LSAs." — §A.4, `rfc5340.txt:3801-3802`

- Strength: description. Class: wire.
- Check idea: Capture the LSAs of a router. Check that its link-local address is in a Link-LSA.

### RFC5340-PFX-5

**The router advertises IPv6 prefixes in intra-area-prefix-LSAs, inter-area-prefix-LSAs, AS-external-LSAs and NSSA-LSAs.**

> "IPv6 prefixes are
> advertised in intra-area-prefix-LSAs, inter-area-prefix-LSAs, AS-
> external-LSAs, and NSSA-LSAs.  Location of specific routers can be" — §A.4, `rfc5340.txt:3802-3804`

- Strength: description. Class: wire.
- Check idea: Configure prefixes of each kind. Check that each prefix is in an LSA of the matching type.

### RFC5340-PFX-6

**The router advertises the location of specific routers across area boundaries in inter-area-router-LSAs.**

> "Location of specific routers can be
> advertised across area boundaries in inter-area-router-LSAs." — §A.4, `rfc5340.txt:3804-3805`

- Strength: description. Class: wire.
- Check idea: Place an AS boundary router in another area. Check that the area border router originates an Inter-Area-Router-LSA for it.

### RFC5340-PFX-7

**The flooding of LSAs is reliable, so all routers with a common flooding scope have the same LSAs.**

> "All
> LSAs are then flooded throughout the OSPF routing domain.  The" and
> "flooding algorithm is reliable, ensuring that all routers common to a
> flooding scope have the same collection of LSAs associated with that
> flooding scope." — §A.4, `rfc5340.txt:3805-3806`, `rfc5340.txt:3815-3817`

- Strength: description. Class: end-to-end.
- Check idea: Originate and change LSAs in an area. Check that all routers of the area end with the same LSAs.

### RFC5340-PFX-8

**Each router builds a shortest-path tree with itself as root from its link-state database.**

> "From the link-state database, each router constructs a shortest-path
> tree with itself as root." — §A.4, `rfc5340.txt:3821-3822`

- Strength: description. Class: end-to-end.
- Check idea: Build a topology with known costs. Check that the routing table of each router holds the shortest paths from that router.

### RFC5340-PFX-9

**An IPv6 prefix is a bit string with a length between 0 and 128 bits.**

> "IPv6 address prefixes are bit strings whose length ranges
> between 0 and 128 bits (inclusive)." — §A.4.1, `rfc5340.txt:3830-3831`

- Strength: description. Class: encoding.
- Check idea: Advertise prefixes of length 0 and of length 128. Check that the router accepts both.

### RFC5340-PFX-10

**OSPF represents an IPv6 prefix by three fields: PrefixLength, PrefixOptions and Address Prefix.**

> "Within OSPF, IPv6 address prefixes are always represented by a
> combination of three fields: PrefixLength, PrefixOptions, and Address" — §A.4.1, `rfc5340.txt:3833-3834`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA that holds a prefix. Check that the prefix has these three fields in this order.

### RFC5340-PFX-11

**PrefixLength is the length of the prefix in bits.**

> "PrefixLength is the length in bits of the prefix." — §A.4.1, `rfc5340.txt:3835`

- Strength: description. Class: encoding.
- Check idea: Advertise a prefix of 64 bits. Check that PrefixLength is 64.

### RFC5340-PFX-12

**PrefixOptions is an 8-bit field with the capabilities of the prefix.**

> "PrefixOptions is an 8-bit field describing various capabilities
> associated with the prefix (see Appendix A.4.1.1)." — §A.4.1, `rfc5340.txt:3836-3837`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA that holds a prefix. Check that PrefixOptions is one byte.

### RFC5340-PFX-13

**Address Prefix holds the prefix padded with zero bits to a multiple of 32 bits.**

> "Address Prefix is
> an encoding of the prefix itself as an even multiple of 32-bit words,
> padding with zero bits as necessary." — §A.4.1, `rfc5340.txt:3837-3839`

- Strength: description. Class: encoding.
- Check idea: Advertise a prefix of 33 bits. Check that Address Prefix is 8 bytes long and that the padding bits are 0.

### RFC5340-PFX-14

**Address Prefix takes ((PrefixLength + 31) / 32) 32-bit words.**

> "padding with zero bits as necessary.  This encoding consumes
> ((PrefixLength + 31) / 32) 32-bit words." — §A.4.1, `rfc5340.txt:3839-3840`

- Strength: description. Class: encoding.
- Check idea: Advertise prefixes of 0, 1, 32, 33 and 128 bits. Check that Address Prefix takes 0, 1, 1, 2 and 4 words.

### RFC5340-PFX-15

**The default route is a prefix of length 0.**

> "The default route is represented by a prefix of length 0." — §A.4.1, `rfc5340.txt:3842`

- Strength: description. Class: encoding.
- Check idea: Advertise a default route. Check that the prefix has PrefixLength 0 and no Address Prefix word.

### RFC5340-PFX-16

**PrefixOptions is 8 bits wide: three reserved bits, then DN, P, x, LA and NU.**

> "Each prefix is advertised along with an 8-bit field of capabilities." and
> "|  |  |  |DN| P|x|LA|NU|" — §A.4.1.1, `rfc5340.txt:3850`, `rfc5340.txt:3857`

- Strength: description. Class: encoding.
- Check idea: Capture a prefix. Check that bit 7 is NU, bit 6 is LA, bit 5 is x, bit 4 is P and bit 3 is DN.

### RFC5340-PFX-17

**When the NU bit is set, the router leaves the prefix out of IPv6 unicast calculations. When it is clear, the router includes the prefix.**

> "If set, the prefix should be
> excluded from IPv6 unicast calculations.  If not set, it should be
> included." — §A.4.1.1, `rfc5340.txt:3872-3874`

- Strength: should. Class: end-to-end.
- Check idea: Advertise a prefix with NU set. Check that no unicast route exists for it. Clear NU and check that the route exists.

### RFC5340-PFX-18

**When the LA bit is set, the prefix is an IPv6 interface address of the Advertising Router.**

> "If set, the prefix is
> actually an IPv6 interface address of the Advertising Router." — §A.4.1.1, `rfc5340.txt:3877-3878`

- Strength: description. Class: wire.
- Check idea: Advertise a local interface address. Check that its prefix has the LA bit set.

### RFC5340-PFX-19

**An implementation may also set the LA bit for a prefix with the host PrefixLength 128.**

> "An implementation MAY also set the LA-bit for
> prefixes advertised with a host PrefixLength (128)." — §A.4.1.1, `rfc5340.txt:3880-3881`

- Strength: may. Class: wire.
- Check idea: Advertise a host prefix of 128 bits. Check that the LA bit is either set or clear and that the router handles both.

### RFC5340-PFX-20

**The sender sets the x bit to 0 and the receiver ignores it.**

> "The bit should be set to 0 and ignored
> when received.  It may be reassigned in the future." — §A.4.1.1, `rfc5340.txt:3886-3887`

- Strength: should (set to 0, ignore), may (reassigned later). Class: wire.
- Check idea: Capture a prefix. Check that the x bit is 0. Send a prefix with the x bit set. Check that the router ignores the bit.

### RFC5340-PFX-21

**The P bit is set on NSSA prefixes that the translating NSSA area border router readvertises.**

> "Set on NSSA area prefixes that should be
> readvertised by the translating NSSA area border [NSSA]." — §A.4.1.1, `rfc5340.txt:3890-3891`

- Strength: description. Class: wire.
- Check idea: Advertise a prefix in an NSSA with the P bit set. Check that the translating router readvertises it outside the NSSA.

### RFC5340-PFX-22

**The DN bit controls the readvertisement of inter-area-prefix-LSAs and AS-external-LSAs in a VPN environment.**

> "This bit controls an inter-area-prefix-LSAs or AS-external-LSAs
> re-advertisement in a VPN environment as specified in [DN-BIT]." — §A.4.1.1, `rfc5340.txt:3894-3895`

- Strength: description. Class: end-to-end.
- Check idea: Send a prefix with the DN bit set to a router at the edge of a VPN. Check that the router does not readvertise the prefix.

## LSAH: The LSA header format and the LSA type

### RFC5340-LSAH-1

**All LSAs begin with a common 20-byte header.**

> "All LSAs begin with a common 20-byte header." — §A.4.2, `rfc5340.txt:3899`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of every type. Check that each starts with a header of 20 bytes.

### RFC5340-LSAH-2

**The header holds LS type, Link State ID and Advertising Router, which identify the LSA.**

> "This header contains
> enough information to uniquely identify the LSA (LS type, Link State
> ID, and Advertising Router)." — §A.4.2, `rfc5340.txt:3899-3901`

- Strength: description. Class: wire.
- Check idea: Capture an LSA. Check that the three fields are in the header.

### RFC5340-LSAH-3

**The router compares LS age, LS sequence number and LS checksum to find the most recent instance of an LSA.**

> "Multiple instances of the LSA may exist
> in the routing domain at the same time.  It is then necessary to
> determine which instance is more recent.  This is accomplished by
> examining the LS age, LS sequence number, and LS checksum fields that
> are also contained in the LSA header." — §A.4.2, `rfc5340.txt:3901-3905`

- Strength: description. Class: end-to-end.
- Check idea: Send two instances of one LSA with different sequence numbers. Check that the router keeps the more recent one.

### RFC5340-LSAH-4

**The LS Age field is 16 bits wide and holds the time in seconds since the LSA was originated.**

> "The time in seconds since the LSA was originated." and
> "|           LS Age              |           LS Type             |" — §A.4.2, `rfc5340.txt:3944`, `rfc5340.txt:3930`

- Strength: description. Class: wire.
- Check idea: Originate an LSA and capture it 10 seconds later. Check that the LS Age field is about 10.

### RFC5340-LSAH-5

**The LS Type field is 16 bits wide and shows the function of the LSA. The high-order three bits give general properties and the rest is the LSA function code.**

> "The LS type field indicates the function performed by the LSA.
> The high-order three bits of LS type encode generic properties of
> the LSA, while the remainder (called LSA function code) indicate
> the LSA's specific functionality.  See Appendix A.4.2.1 for a" and
> "|           LS Age              |           LS Type             |" — §A.4.2, `rfc5340.txt:3947-3950`, `rfc5340.txt:3930`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of several types. Check that the top three bits are U, S2 and S1 and that the low 13 bits are the function code.

### RFC5340-LSAH-6

**The Link State ID field is 32 bits wide and holds the identifier that the originating router gives the LSA.**

> "The originating router's identifier for the LSA.  The combination" and
> "|                       Link State ID                           |" — §A.4.2, `rfc5340.txt:3954`, `rfc5340.txt:3932`

- Strength: description. Class: wire.
- Check idea: Originate two LSAs of one type. Check that their Link State ID values differ.

### RFC5340-LSAH-7

**The Link State ID, LS type and Advertising Router together identify the LSA in the database.**

> "The combination
> of the Link State ID, LS type, and Advertising Router uniquely
> identify the LSA in the link-state database." — §A.4.2, `rfc5340.txt:3954-3956`

- Strength: description. Class: internal.
- Check idea: Originate two LSAs that differ in one of the three fields. Check that the router holds both in its database.

### RFC5340-LSAH-8

**The Advertising Router field is 32 bits wide and holds the Router ID of the originating router.**

> "The Router ID of the router that originated the LSA.  For example," and
> "|                    Advertising Router                         |" — §A.4.2, `rfc5340.txt:3959`, `rfc5340.txt:3934`

- Strength: description. Class: wire.
- Check idea: Capture an LSA. Check that the field equals the Router ID of the originating router.

### RFC5340-LSAH-9

**In a network-LSA, the Advertising Router is the Router ID of the Designated Router.**

> "For example,
> in network-LSAs this field is equal to the Router ID of the
> network's Designated Router." — §A.4.2, `rfc5340.txt:3959-3961`

- Strength: description. Class: wire.
- Check idea: Capture a Network-LSA. Check that the Advertising Router equals the Router ID of the Designated Router.

### RFC5340-LSAH-10

**The router gives successive instances of an LSA successive LS sequence numbers. The field is 32 bits wide.**

> "Successive instances of an LSA are given successive LS sequence" and
> "|                    LS Sequence Number                         |" — §A.4.2, `rfc5340.txt:3964`, `rfc5340.txt:3936`

- Strength: description. Class: wire.
- Check idea: Originate an LSA again after a change. Check that the LS sequence number is higher than before.

### RFC5340-LSAH-11

**The LS sequence number detects old or duplicate instances.**

> "The sequence number can be used to detect old or
> duplicate LSA instances.  See Section 12.1.6 in [OSPFV2] for more" — §A.4.2, `rfc5340.txt:3965-3966`

- Strength: description. Class: end-to-end.
- Check idea: Send an LSA with a lower sequence number than the one in the database. Check that the router keeps the database instance.

### RFC5340-LSAH-12

**The LS checksum field is 16 bits wide and holds the Fletcher checksum of the whole LSA, without the LS age field.**

> "The Fletcher checksum of the complete contents of the LSA,
> including the LSA header but excluding the LS age field.  See" and
> "|        LS Checksum            |             Length            |" — §A.4.2, `rfc5340.txt:3970-3971`, `rfc5340.txt:3938`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Compute the Fletcher checksum over the LSA without the LS age. Check that it equals the LS checksum.

### RFC5340-LSAH-13

**The length field is 16 bits wide and holds the length of the LSA in bytes, with the 20-byte header.**

> "The length in bytes of the LSA.  This includes the 20-byte LSA
> header." and
> "|        LS Checksum            |             Length            |" — §A.4.2, `rfc5340.txt:3984-3985`, `rfc5340.txt:3938`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check that the length field equals the size of the LSA in bytes.

### RFC5340-LSAH-14

**The LS type field has the U bit, the S2 bit and the S1 bit, then a 13-bit LSA function code.**

> "high-order three bits of LS type encode generic properties of the
> LSA, while the remainder (called LSA function code) indicate the
> LSA's specific functionality.  The format of the LS type is as
> follows:" and
> "|U |S2|S1|           LSA Function Code          |" — §A.4.2.1, `rfc5340.txt:3990-3993`, `rfc5340.txt:3997`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check that bit 0 of the LS type is U, bit 1 is S2, bit 2 is S1 and bits 3 to 15 are the function code.

### RFC5340-LSAH-15

**The U bit tells how a router that does not know the function code handles the LSA.**

> "The U-bit indicates how the LSA should be handled by a router that
> does not recognize the LSA's function code.  Its values are:" — §A.4.2.1, `rfc5340.txt:4002-4003`

- Strength: description. Class: end-to-end.
- Check idea: Send an LSA with an unknown function code. Check that the router handles it as the U bit says.

### RFC5340-LSAH-16

**If the U bit is 0, the router treats an LSA of unknown type as if it had link-local flooding scope.**

> "0       Treat the LSA as if it had link-local flooding scope" — §A.4.2.1, `rfc5340.txt:4007`

- Strength: description. Class: end-to-end.
- Check idea: Send an LSA with an unknown function code and U = 0. Check that the router floods it only on the link where it arrived.

### RFC5340-LSAH-17

**If the U bit is 1, the router stores and floods an LSA of unknown type as if it knew the type.**

> "1       Store and flood the LSA as if the type is understood" — §A.4.2.1, `rfc5340.txt:4008`

- Strength: description. Class: end-to-end.
- Check idea: Send an LSA with an unknown function code and U = 1 and scope area. Check that the router stores it and floods it in the area.

### RFC5340-LSAH-18

**The S1 and S2 bits give the flooding scope of the LSA.**

> "The S1 and S2 bits indicate the flooding scope of the LSA.  The
> values are:" — §A.4.2.1, `rfc5340.txt:4012-4013`

- Strength: description. Class: wire.
- Check idea: Capture LSAs of several types. Check that the S bits match the scope of each type.

### RFC5340-LSAH-19

**S2 = 0 and S1 = 0 means link-local scope: the router floods the LSA only on the originating link.**

> "0  0    Link-Local Scoping - Flooded only on originating link" — §A.4.2.1, `rfc5340.txt:4017`

- Strength: description. Class: end-to-end.
- Check idea: Originate a Link-LSA. Check that it appears only on the originating link.

### RFC5340-LSAH-20

**S2 = 0 and S1 = 1 means area scope: the router floods the LSA only in the originating area.**

> "0  1    Area Scoping - Flooded only in originating area" — §A.4.2.1, `rfc5340.txt:4018`

- Strength: description. Class: end-to-end.
- Check idea: Originate a Router-LSA. Check that it is in all routers of the area and in no router of another area.

### RFC5340-LSAH-21

**S2 = 1 and S1 = 0 means AS scope: the router floods the LSA throughout the AS.**

> "1  0    AS Scoping - Flooded throughout AS" — §A.4.2.1, `rfc5340.txt:4019`

- Strength: description. Class: end-to-end.
- Check idea: Originate an AS-external-LSA. Check that all routers of the AS receive it.

### RFC5340-LSAH-22

**S2 = 1 and S1 = 1 is reserved.**

> "1  1    Reserved" — §A.4.2.1, `rfc5340.txt:4020`

- Strength: description. Class: encoding.
- Check idea: Check that no LSA that the router originates has S2 = 1 and S1 = 1.

### RFC5340-LSAH-23

**Each LSA function code implies a setting for the U, S1 and S2 bits.**

> "As shown below, each LSA function" and
> "code also implies a
> specific setting for the U, S1, and S2 bits." — §A.4.2.1, `rfc5340.txt:4028`, `rfc5340.txt:4028-4029`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of every type. Check that the U, S1 and S2 bits match the table of function codes.

### RFC5340-LSAH-24

**Function code 1 is the Router-LSA, with LS type 0x2001.**

> "1                   0x2001    Router-LSA" — §A.4.2.1, `rfc5340.txt:4041`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that the LS type is 0x2001.

### RFC5340-LSAH-25

**Function code 2 is the Network-LSA, with LS type 0x2002.**

> "2                   0x2002    Network-LSA" — §A.4.2.1, `rfc5340.txt:4042`

- Strength: description. Class: encoding.
- Check idea: Capture a Network-LSA. Check that the LS type is 0x2002.

### RFC5340-LSAH-26

**Function code 3 is the Inter-Area-Prefix-LSA, with LS type 0x2003.**

> "3                   0x2003    Inter-Area-Prefix-LSA" — §A.4.2.1, `rfc5340.txt:4043`

- Strength: description. Class: encoding.
- Check idea: Capture an Inter-Area-Prefix-LSA. Check that the LS type is 0x2003.

### RFC5340-LSAH-27

**Function code 4 is the Inter-Area-Router-LSA, with LS type 0x2004.**

> "4                   0x2004    Inter-Area-Router-LSA" — §A.4.2.1, `rfc5340.txt:4044`

- Strength: description. Class: encoding.
- Check idea: Capture an Inter-Area-Router-LSA. Check that the LS type is 0x2004.

### RFC5340-LSAH-28

**Function code 5 is the AS-External-LSA, with LS type 0x4005.**

> "5                   0x4005    AS-External-LSA" — §A.4.2.1, `rfc5340.txt:4045`

- Strength: description. Class: encoding.
- Check idea: Capture an AS-External-LSA. Check that the LS type is 0x4005.

### RFC5340-LSAH-29

**Function code 6 is deprecated, with LS type 0x2006. It may be reassigned.**

> "6                   0x2006    Deprecated (may be reassigned)" — §A.4.2.1, `rfc5340.txt:4046`

- Strength: description, may (reassigned). Class: encoding.
- Check idea: Check that the router originates no LSA with LS type 0x2006.

### RFC5340-LSAH-30

**Function code 7 is the NSSA-LSA, with LS type 0x2007.**

> "7                   0x2007    NSSA-LSA" — §A.4.2.1, `rfc5340.txt:4047`

- Strength: description. Class: encoding.
- Check idea: Capture an NSSA-LSA. Check that the LS type is 0x2007.

### RFC5340-LSAH-31

**Function code 8 is the Link-LSA, with LS type 0x0008.**

> "8                   0x0008    Link-LSA" — §A.4.2.1, `rfc5340.txt:4048`

- Strength: description. Class: encoding.
- Check idea: Capture a Link-LSA. Check that the LS type is 0x0008.

### RFC5340-LSAH-32

**Function code 9 is the Intra-Area-Prefix-LSA, with LS type 0x2009.**

> "9                   0x2009    Intra-Area-Prefix-LSA" — §A.4.2.1, `rfc5340.txt:4049`

- Strength: description. Class: encoding.
- Check idea: Capture an Intra-Area-Prefix-LSA. Check that the LS type is 0x2009.

## RLSAF: The Router-LSA format

### RFC5340-RLSAF-1

**A Router-LSA has LS type 0x2001, that is U = 0, S2 = 0, S1 = 1 and function code 1.**

> "Router-LSAs have LS type equal to 0x2001." and
> "|           LS Age               |0|0|1|         1               |" — §A.4.3, `rfc5340.txt:4055`, `rfc5340.txt:4098`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that the LS type field is 0x2001.

### RFC5340-RLSAF-2

**Each router in an area originates one or more Router-LSAs.**

> "Each router in an area
> originates one or more router-LSAs.  The complete collection of" — §A.4.3, `rfc5340.txt:4055-4056`

- Strength: description. Class: wire.
- Check idea: Start a router in an area. Check that it originates at least one Router-LSA.

### RFC5340-RLSAF-3

**The Router-LSAs of a router together describe the state and cost of its interfaces to the area.**

> "The complete collection of
> router-LSAs originated by the router describe the state and cost of
> the router's interfaces to the area.  For details concerning the" — §A.4.3, `rfc5340.txt:4056-4058`

- Strength: description. Class: wire.
- Check idea: Capture the Router-LSAs of a router. Check that the links in them describe all interfaces in the area with their cost.

### RFC5340-RLSAF-4

**The router floods a Router-LSA only in one area.**

> "Router-LSAs are
> only flooded throughout a single area." — §A.4.3, `rfc5340.txt:4059-4060`

- Strength: description. Class: end-to-end.
- Check idea: Originate a Router-LSA in an area. Check that routers in other areas do not receive it.

### RFC5340-RLSAF-5

**A router may originate several Router-LSAs. Each has its own Link State ID, which the router chooses freely.**

> "A single router may originate one or more router-LSAs, distinguished
> by their Link State IDs (which are chosen arbitrarily by the
> originating router)." — §A.4.3, `rfc5340.txt:4132-4134`

- Strength: may. Class: wire.
- Check idea: Give a router many interfaces. Check that the Router-LSAs it originates have different Link State ID values.

### RFC5340-RLSAF-6

**The Options field and the V, E and B bits are the same in all Router-LSAs of one originator.**

> "The Options field and V, E, and B bits should
> be the same in all router-LSAs from a single originator." — §A.4.3, `rfc5340.txt:4134-4135`

- Strength: should. Class: wire.
- Check idea: Capture all Router-LSAs of one router. Check that the Options field and the V, E and B bits are equal.

### RFC5340-RLSAF-7

**If these fields differ, the receiver uses the values of the Router-LSA with the lowest Link State ID.**

> "However, in
> the case of a mismatch, the values in the LSA with the lowest Link
> State ID take precedence." — §A.4.3, `rfc5340.txt:4135-4137`

- Strength: description. Class: end-to-end.
- Check idea: Send two Router-LSAs of one router with different Options. Check that the router uses the Options of the one with the lowest Link State ID.

### RFC5340-RLSAF-8

**When a router receives several Router-LSAs from one router, it processes their links as one LSA.**

> "When more than one router-LSA is received
> from a single router, the links are processed as if concatenated into
> a single LSA." — §A.4.3, `rfc5340.txt:4137-4139`

- Strength: description. Class: end-to-end.
- Check idea: Split the links of a router over two Router-LSAs. Check that the routing table has routes through links of both.

### RFC5340-RLSAF-9

**The flags byte of the Router-LSA has three reserved bits, then Nt, x, V, E and B, and the Options field is 24 bits wide.**

> "|  0  |Nt|x|V|E|B|            Options                            |" — §A.4.3, `rfc5340.txt:4108`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that bits 0 to 2 of the flags are 0 and that the B bit is the lowest bit of the byte.

### RFC5340-RLSAF-10

**The V bit is set when the router is an endpoint of a fully adjacent virtual link with the described area as transit area.**

> "When set, the router is an endpoint of one or more fully adjacent
> virtual links having the described area as transit area (V is for
> virtual link endpoint)." — §A.4.3, `rfc5340.txt:4152-4154`

- Strength: description. Class: wire.
- Check idea: Set up a virtual link through an area. Check that the Router-LSA of the endpoint in that area has the V bit set.

### RFC5340-RLSAF-11

**The E bit is set when the router is an AS boundary router.**

> "When set, the router is an AS boundary router (E is for external)." — §A.4.3, `rfc5340.txt:4157`

- Strength: description. Class: wire.
- Check idea: Make a router an AS boundary router. Check that the E bit is set in its Router-LSA.

### RFC5340-RLSAF-12

**The B bit is set when the router is an area border router.**

> "When set, the router is an area border router (B is for border)." — §A.4.3, `rfc5340.txt:4160`

- Strength: description. Class: wire.
- Check idea: Connect a router to two areas. Check that the B bit is set in its Router-LSAs.

### RFC5340-RLSAF-13

**The sender sets the x bit to 0 and the receiver ignores it.**

> "This bit was previously used by MOSPF (see [MOSPF]) and has been
> deprecated for OSPFv3.  The bit should be set to 0 and ignored
> when received.  It may be reassigned in the future." — §A.4.3, `rfc5340.txt:4163-4165`

- Strength: should (set to 0, ignore), may (reassigned later). Class: wire.
- Check idea: Capture a Router-LSA. Check that the x bit is 0. Send a Router-LSA with the x bit set. Check that the router ignores the bit.

### RFC5340-RLSAF-14

**The Nt bit is set when the router is an NSSA border router that always translates NSSA-LSAs into AS-external-LSAs.**

> "When set, the router is an NSSA border router that is
> unconditionally translating NSSA-LSAs into AS-external-LSAs (Nt
> stands for NSSA translation).  Note that such routers have their
> NSSATranslatorRole area configuration parameter set to Always." — §A.4.3, `rfc5340.txt:4168-4171`

- Strength: description. Class: wire.
- Check idea: Configure NSSATranslatorRole Always. Check that the Nt bit is set in the Router-LSA.

### RFC5340-RLSAF-15

**The Options field of a Router-LSA holds the optional capabilities of the router.**

> "The optional capabilities supported by the router, as documented
> in Appendix A.2." — §A.4.3, `rfc5340.txt:4175-4176`

- Strength: description. Class: wire.
- Check idea: Capture a Router-LSA. Check that the Options field equals the Options field of the Hello packets of the router.

### RFC5340-RLSAF-16

**The Type field of a link description tells what kind of interface the link describes, and the other fields depend on the Type.**

> "The following fields are used to describe each router interface.  The
> Type field indicates the kind of interface being described.  It may
> be an interface to a transit network, a point-to-point connection to
> another router, or a virtual link.  The values of all the other
> fields describing a router interface depend on the interface's Type
> field." — §A.4.3, `rfc5340.txt:4178-4183`

- Strength: description. Class: wire.
- Check idea: Capture a Router-LSA with several link types. Check that the other fields match the Type of each link.

### RFC5340-RLSAF-17

**The Type field is 8 bits wide and is followed by an 8-bit field of zeros and a 16-bit Metric field.**

> "|     Type       |       0       |          Metric               |" — §A.4.3, `rfc5340.txt:4110`

- Strength: description. Class: encoding.
- Check idea: Capture a Router-LSA. Check that each link starts with a Type byte, a zero byte and a 16-bit Metric.

### RFC5340-RLSAF-18

**Link Type 1 is a point-to-point connection to another router.**

> "1      Point-to-point connection to another router" — §A.4.3, `rfc5340.txt:4190`

- Strength: description. Class: wire.
- Check idea: Connect two routers by a point-to-point link. Check that the Router-LSA has a link of Type 1.

### RFC5340-RLSAF-19

**Link Type 2 is a connection to a transit network.**

> "2      Connection to a transit network" — §A.4.3, `rfc5340.txt:4191`

- Strength: description. Class: wire.
- Check idea: Connect a router to a broadcast link with a Designated Router. Check that the Router-LSA has a link of Type 2.

### RFC5340-RLSAF-20

**Link Type 3 is reserved.**

> "3      Reserved" — §A.4.3, `rfc5340.txt:4192`

- Strength: description. Class: encoding.
- Check idea: Check that the router originates no link of Type 3.

### RFC5340-RLSAF-21

**Link Type 4 is a virtual link.**

> "4      Virtual link" — §A.4.3, `rfc5340.txt:4193`

- Strength: description. Class: wire.
- Check idea: Set up a virtual link. Check that the Router-LSA has a link of Type 4.

### RFC5340-RLSAF-22

**The Metric field holds the cost of sending traffic out of this interface.**

> "The cost of using this router interface for outbound traffic." — §A.4.3, `rfc5340.txt:4208`

- Strength: description. Class: wire.
- Check idea: Set the cost of an interface to 20. Check that the Metric of its link is 20.

### RFC5340-RLSAF-23

**The Interface ID field is 32 bits wide and holds the Interface ID of the described interface.**

> "The Interface ID assigned to the interface being described.  See" and
> "|                      Interface ID                              |" — §A.4.3, `rfc5340.txt:4211`, `rfc5340.txt:4112`

- Strength: description. Class: wire.
- Check idea: Capture a Router-LSA. Check that the Interface ID equals the Interface ID in the Hello packets on that interface.

### RFC5340-RLSAF-24

**The Neighbor Interface ID field is 32 bits wide and holds the Interface ID that the neighbor advertises in its Hello packets.**

> "The Interface ID the neighbor router has associated with the link,
> as advertised in the neighbor's Hello packets." and
> "|                   Neighbor Interface ID                        |" — §A.4.3, `rfc5340.txt:4215-4216`, `rfc5340.txt:4114`

- Strength: description. Class: wire.
- Check idea: Capture a Router-LSA and the Hello packets of the neighbor. Check that the field equals the Interface ID in the Hello packets of the neighbor.

### RFC5340-RLSAF-25

**For a transit link, the neighbor is the Designated Router. For other link types, it is the one adjacent neighbor.**

> "For transit (type
> 2) links, the link's Designated Router is the neighbor described.
> For other link types, the sole adjacent neighbor is described." — §A.4.3, `rfc5340.txt:4216-4218`

- Strength: description. Class: wire.
- Check idea: Capture the Router-LSAs on a broadcast link and on a point-to-point link. Check that the neighbor fields name the Designated Router and the adjacent neighbor.

### RFC5340-RLSAF-26

**The Neighbor Router ID field is 32 bits wide and holds the Router ID of the neighbor.**

> "The Router ID the of the neighbor router.  For transit (type 2)" and
> "|                    Neighbor Router ID                          |" — §A.4.3, `rfc5340.txt:4221`, `rfc5340.txt:4116`

- Strength: description. Class: wire.
- Check idea: Capture a Router-LSA. Check that the field equals the Router ID of the neighbor.

### RFC5340-RLSAF-27

**For a transit link, the neighbor of the Neighbor Router ID is the Designated Router. For other link types, it is the one adjacent neighbor.**

> "For transit (type 2)
> links, the link's Designated Router is the neighbor described.
> For other link types, the sole adjacent neighbor is described." — §A.4.3, `rfc5340.txt:4221-4223`

- Strength: description. Class: wire.
- Check idea: Capture the Router-LSAs on a broadcast link and on a point-to-point link. Check the Neighbor Router ID values.

### RFC5340-RLSAF-28

**For a transit link, the Neighbor Interface ID and Neighbor Router ID together find the Network-LSA in the database.**

> "For transit (Type 2) links, the combination of Neighbor Interface ID
> and Neighbor Router ID allows the network-LSA for the attached link
> to be found in the link-state database." — §A.4.3, `rfc5340.txt:4225-4227`

- Strength: description. Class: internal.
- Check idea: Capture a Router-LSA with a transit link. Check that a Network-LSA exists with Link State ID equal to the Neighbor Interface ID and Advertising Router equal to the Neighbor Router ID.

## NLSAF: The Network-LSA format

### RFC5340-NLSAF-1

**A Network-LSA has LS type 0x2002, that is U = 0, S2 = 0, S1 = 1 and function code 2.**

> "Network-LSAs have LS type equal to 0x2002." and
> "|           LS Age              |0|0|1|          2              |" — §A.4.4, `rfc5340.txt:4231`, `rfc5340.txt:4266`

- Strength: description. Class: encoding.
- Check idea: Capture a Network-LSA. Check that the LS type field is 0x2002.

### RFC5340-NLSAF-2

**The router originates a Network-LSA for each broadcast and NBMA link in the area with two or more adjacent routers.**

> "A network-LSA is
> originated for each broadcast and NBMA link in the area that includes
> two or more adjacent routers." — §A.4.4, `rfc5340.txt:4231-4233`

- Strength: description. Class: wire.
- Check idea: Connect three routers to a broadcast link. Check that a Network-LSA exists for the link. Remove two routers and check that the Network-LSA is gone.

### RFC5340-NLSAF-3

**The Designated Router of the link originates the Network-LSA.**

> "The network-LSA is originated by the
> link's Designated Router.  The LSA describes all routers attached to" — §A.4.4, `rfc5340.txt:4233-4234`

- Strength: description. Class: wire.
- Check idea: Capture a Network-LSA. Check that the Advertising Router is the Designated Router of the link.

### RFC5340-NLSAF-4

**The Network-LSA lists all routers attached to the link, including the Designated Router.**

> "link's Designated Router.  The LSA describes all routers attached to
> the link including the Designated Router itself.  The LSA's Link" — §A.4.4, `rfc5340.txt:4234-4235`

- Strength: description. Class: wire.
- Check idea: Capture a Network-LSA. Check that each fully adjacent router and the Designated Router are listed.

### RFC5340-NLSAF-5

**The Link State ID of a Network-LSA is the Interface ID that the Designated Router advertises in its Hello packets on the link.**

> "The LSA's Link
> State ID field is set to the Interface ID that the Designated Router
> has been advertising in Hello packets on the link." — §A.4.4, `rfc5340.txt:4235-4237`

- Strength: description. Class: wire.
- Check idea: Capture a Network-LSA and the Hello packets of the Designated Router. Check that the Link State ID equals the Interface ID of the Hello packets.

### RFC5340-NLSAF-6

**The distance from the network to all attached routers is zero, so the Network-LSA has no Metric fields.**

> "The distance from the network to all attached routers is zero.  This
> is why the Metric fields need not be specified in the network-LSA." — §A.4.4, `rfc5340.txt:4239-4240`

- Strength: description. Class: encoding.
- Check idea: Capture a Network-LSA. Check that it has no Metric field.

### RFC5340-NLSAF-7

**A Network-LSA has an 8-bit field of zeros followed by a 24-bit Options field.**

> "|      0        |              Options                          |" — §A.4.4, `rfc5340.txt:4276`

- Strength: description. Class: encoding.
- Check idea: Capture a Network-LSA. Check that the first byte after the header is 0.

### RFC5340-NLSAF-8

**Each Attached Router field is 32 bits wide and holds the Router ID of an attached router.**

> "The Router IDs of each of the routers attached to the link." and
> "|                       Attached Router                         |" — §A.4.4, `rfc5340.txt:4285`, `rfc5340.txt:4278`

- Strength: description. Class: wire.
- Check idea: Capture a Network-LSA. Check that each Attached Router is the Router ID of a router on the link.

### RFC5340-NLSAF-9

**Only routers that are fully adjacent to the Designated Router are in the list, and the Designated Router lists itself.**

> "Actually, only those routers that are fully adjacent to the
> Designated Router are listed.  The Designated Router includes" — §A.4.4, `rfc5340.txt:4286-4287`

- Strength: description. Class: wire.
- Check idea: Connect one router to the link that has not become fully adjacent. Check that it is not in the list and that the Designated Router is.

### RFC5340-NLSAF-10

**The number of routers in the list follows from the length field of the LSA header.**

> "The number of routers included can be
> deduced from the LSA header's length field." — §A.4.4, `rfc5340.txt:4288-4289`

- Strength: description. Class: encoding.
- Check idea: Capture a Network-LSA. Check that the length equals 24 bytes plus 4 bytes for each Attached Router.

## LINKF: The Link-LSA format

### RFC5340-LINKF-1

**A Link-LSA has LS type 0x0008, that is U = 0, S2 = 0, S1 = 0 and function code 8.**

> "Link-LSAs have LS type equal to 0x0008." and
> "|           LS Age              |0|0|0|          8              |" — §A.4.9, `rfc5340.txt:4559`, `rfc5340.txt:4602`

- Strength: description. Class: encoding.
- Check idea: Capture a Link-LSA. Check that the LS type field is 0x0008.

### RFC5340-LINKF-2

**The router originates a separate Link-LSA for each attached physical link.**

> "A router originates a
> separate link-LSA for each attached physical link.  These LSAs have" — §A.4.9, `rfc5340.txt:4559-4560`

- Strength: description. Class: wire.
- Check idea: Attach a router to two links. Check that it originates one Link-LSA for each link.

### RFC5340-LINKF-3

**The router never floods a Link-LSA beyond the associated link.**

> "These LSAs have
> link-local flooding scope; they are never flooded beyond the
> associated link.  Link-LSAs have three purposes:" — §A.4.9, `rfc5340.txt:4560-4562`

- Strength: description. Class: end-to-end.
- Check idea: Originate a Link-LSA. Check that only the routers on the same link receive it.

### RFC5340-LINKF-4

**A Link-LSA gives the link-local address of the router to all other routers on the link.**

> "1.  They provide the router's link-local address to all other routers
>     attached to the link." — §A.4.9, `rfc5340.txt:4564-4565`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA. Check that it holds the link-local address of the originating router.

### RFC5340-LINKF-5

**A Link-LSA tells the other routers on the link the IPv6 prefixes of the link.**

> "2.  They inform other routers attached to the link of a list of IPv6
>     prefixes to associate with the link." — §A.4.9, `rfc5340.txt:4567-4568`

- Strength: description. Class: wire.
- Check idea: Configure a prefix on a link. Check that the Link-LSA of the router lists the prefix.

### RFC5340-LINKF-6

**A Link-LSA lets the router give the Options bits for the Network-LSA that the Designated Router originates on a broadcast or NBMA link.**

> "3.  They allow the router to advertise a collection of Options bits
>     in the network-LSA originated by the Designated Router on a
>     broadcast or NBMA link." — §A.4.9, `rfc5340.txt:4570-4572`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA. Check that the Options field holds the bits that the router wants in the Network-LSA.

### RFC5340-LINKF-7

**The Link State ID of a Link-LSA is the Interface ID of the originating router on the link.**

> "A link-LSA's Link State ID is set equal to the originating router's
> Interface ID on the link." — §A.4.9, `rfc5340.txt:4577-4578`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA and the Hello packets on the link. Check that the Link State ID equals the Interface ID of the Hello packets.

### RFC5340-LINKF-8

**A Link-LSA holds an 8-bit Rtr Priority field followed by a 24-bit Options field.**

> "| Rtr Priority  |                Options                        |" — §A.4.9, `rfc5340.txt:4612`

- Strength: description. Class: encoding.
- Check idea: Capture a Link-LSA. Check that the first byte after the header is the Rtr Priority.

### RFC5340-LINKF-9

**The Rtr Priority field holds the Router Priority of the interface that attaches the router to the link.**

> "The Router Priority of the interface attaching the originating
> router to the link." — §A.4.9, `rfc5340.txt:4640-4641`

- Strength: description. Class: wire.
- Check idea: Set the Router Priority of an interface to 5. Check that the Rtr Priority of the Link-LSA is 5.

### RFC5340-LINKF-10

**The Options field holds the Options bits that the router wants in the Network-LSA of the Designated Router.**

> "The set of Options bits that the router would like set in the
> network-LSA that will be originated by the Designated Router on
> broadcast or NBMA links." — §A.4.9, `rfc5340.txt:4644-4646`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA. Check that the Options field holds the bits that the Designated Router uses in the Network-LSA.

### RFC5340-LINKF-11

**The Link-local Interface Address field is 128 bits wide and holds the link-local address of the router on the link.**

> "The originating router's link-local interface address on the link." and
> "+-                Link-local Interface Address                 -+" — §A.4.9, `rfc5340.txt:4656`, `rfc5340.txt:4617`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA. Check that the field equals the link-local address of the originating router on that link.

### RFC5340-LINKF-12

**The # prefixes field is 32 bits wide and holds the number of IPv6 prefixes in the LSA.**

> "The number of IPv6 address prefixes contained in the LSA." and
> "|                         # prefixes                            |" — §A.4.9, `rfc5340.txt:4659`, `rfc5340.txt:4622`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA with three prefixes. Check that the field is 3.

### RFC5340-LINKF-13

**The rest of the Link-LSA is a list of IPv6 prefixes of the link.**

> "The rest of the link-LSA contains a list of IPv6 prefixes to be
> associated with the link." — §A.4.9, `rfc5340.txt:4661-4662`

- Strength: description. Class: wire.
- Check idea: Capture a Link-LSA. Check that after the fixed fields there is a list of prefixes.

### RFC5340-LINKF-14

**Each prefix in a Link-LSA has PrefixLength, PrefixOptions, a 16-bit field of zeros and the Address Prefix.**

> "Representation of an IPv6 address prefix, as described in
> Appendix A.4.1." and
> "|  PrefixLength | PrefixOptions |             0                 |" — §A.4.9, `rfc5340.txt:4665-4666`, `rfc5340.txt:4624`

- Strength: description. Class: encoding.
- Check idea: Capture a Link-LSA. Check that each prefix starts with a PrefixLength byte, a PrefixOptions byte and two zero bytes, then the Address Prefix.

## IAPF: The Intra-Area-Prefix-LSA format

### RFC5340-IAPF-1

**An Intra-Area-Prefix-LSA has LS type 0x2009, that is U = 0, S2 = 0, S1 = 1 and function code 9.**

> "Intra-area-prefix-LSAs have LS type equal to 0x2009." and
> "|           LS Age              |0|0|1|            9            |" — §A.4.10, `rfc5340.txt:4670`, `rfc5340.txt:4714`

- Strength: description. Class: encoding.
- Check idea: Capture an Intra-Area-Prefix-LSA. Check that the LS type field is 0x2009.

### RFC5340-IAPF-2

**The router uses Intra-Area-Prefix-LSAs for the prefixes of a local router address, an attached stub network, or an attached transit network.**

> "A router uses
> intra-area-prefix-LSAs to advertise one or more IPv6 address prefixes
> that are associated with a local router address, an attached stub
> network segment, or an attached transit network segment." — §A.4.10, `rfc5340.txt:4670-4673`

- Strength: description. Class: wire.
- Check idea: Attach a router to a stub network and a transit network. Check that the prefixes of both are in Intra-Area-Prefix-LSAs.

### RFC5340-IAPF-3

**Router-LSAs and Network-LSAs carry no addressing information. The Intra-Area-Prefix-LSAs carry it.**

> "last via a network-LSA.  In OSPF for IPv6, all addressing information
> that was advertised in router-LSAs and network-LSAs has been removed
> and is now advertised in intra-area-prefix-LSAs.  For details" — §A.4.10, `rfc5340.txt:4675-4677`

- Strength: description. Class: wire.
- Check idea: Capture a Router-LSA and a Network-LSA. Check that they hold no prefix. Check that the Intra-Area-Prefix-LSAs hold the prefixes.

### RFC5340-IAPF-4

**A router can originate several Intra-Area-Prefix-LSAs for each router or transit network.**

> "A router can originate multiple intra-area-prefix-LSAs for each
> router or transit network." — §A.4.10, `rfc5340.txt:4681-4682`

- Strength: description. Class: wire.
- Check idea: Advertise many prefixes. Check that the router uses several Intra-Area-Prefix-LSAs for one router when the prefixes do not fit in one LSA.

### RFC5340-IAPF-5

**Each such LSA has its own Link State ID.**

> "Each such LSA is distinguished by its
> unique Link State ID." — §A.4.10, `rfc5340.txt:4682-4683`

- Strength: description. Class: wire.
- Check idea: Capture several Intra-Area-Prefix-LSAs of one router. Check that their Link State ID values differ.

### RFC5340-IAPF-6

**The # prefixes field is 16 bits wide and holds the number of IPv6 prefixes in the LSA.**

> "The number of IPv6 address prefixes contained in the LSA." and
> "|         # Prefixes            |     Referenced LS Type        |" — §A.4.10, `rfc5340.txt:4746`, `rfc5340.txt:4724`

- Strength: description. Class: wire.
- Check idea: Capture an Intra-Area-Prefix-LSA with three prefixes. Check that the field is 3.

### RFC5340-IAPF-7

**The Referenced LS Type is 16 bits wide, and the Referenced Link State ID and Referenced Advertising Router are each 32 bits wide. Together they name the Router-LSA or Network-LSA that the prefixes belong to.**

> "Identifies the router-LSA or network-LSA with which the IPv6
> address prefixes should be associated.  If Referenced LS Type is";
> "|         # Prefixes            |     Referenced LS Type        |";
> "|                  Referenced Link State ID                     |" and
> "|               Referenced Advertising Router                   |" — §A.4.10, `rfc5340.txt:4750-4751`, `rfc5340.txt:4724`, `rfc5340.txt:4726`, `rfc5340.txt:4728`

- Strength: description. Class: wire.
- Check idea: Capture an Intra-Area-Prefix-LSA. Check that the three fields name a Router-LSA or a Network-LSA of the area.

### RFC5340-IAPF-8

**If the Referenced LS Type is 0x2001, the prefixes belong to a Router-LSA, the Referenced Link State ID is 0, and the Referenced Advertising Router is the Router ID of the originating router.**

> "address prefixes should be associated.  If Referenced LS Type is
> 0x2001, the prefixes are associated with a router-LSA, Referenced
> Link State ID should be 0, and Referenced Advertising Router
> should be the originating router's Router ID.  If Referenced LS" — §A.4.10, `rfc5340.txt:4751-4754`

- Strength: should. Class: wire.
- Check idea: Capture an Intra-Area-Prefix-LSA that refers to a Router-LSA. Check that the Referenced Link State ID is 0 and that the Referenced Advertising Router is the originating router.

### RFC5340-IAPF-9

**If the Referenced LS Type is 0x2002, the prefixes belong to a Network-LSA, the Referenced Link State ID is the Interface ID of the Designated Router, and the Referenced Advertising Router is its Router ID.**

> "should be the originating router's Router ID.  If Referenced LS
> Type is 0x2002, the prefixes are associated with a network-LSA,
> Referenced Link State ID should be the Interface ID of the link's
> Designated Router, and Referenced Advertising Router should be the
> Designated Router's Router ID." — §A.4.10, `rfc5340.txt:4754-4758`

- Strength: should. Class: wire.
- Check idea: Capture an Intra-Area-Prefix-LSA that refers to a Network-LSA. Check that the Referenced Link State ID is the Interface ID of the Designated Router and the Referenced Advertising Router is its Router ID.

### RFC5340-IAPF-10

**The rest of the LSA is a list of IPv6 prefixes of the router or transit link, with their costs.**

> "The rest of the intra-area-prefix-LSA contains a list of IPv6
> prefixes to be associated with the router or transit link, as well as
> their associated costs." — §A.4.10, `rfc5340.txt:4767-4769`

- Strength: description. Class: wire.
- Check idea: Capture an Intra-Area-Prefix-LSA. Check that after the fixed fields there is a list of prefixes with a Metric each.

### RFC5340-IAPF-11

**Each prefix has PrefixLength, PrefixOptions and the Address Prefix, and a 16-bit Metric field between them.**

> "Representation of an IPv6 address prefix, as described in
> Appendix A.4.1." and
> "|  PrefixLength | PrefixOptions |          Metric               |" — §A.4.10, `rfc5340.txt:4772-4773`, `rfc5340.txt:4730`

- Strength: description. Class: encoding.
- Check idea: Capture an Intra-Area-Prefix-LSA. Check that each prefix starts with a PrefixLength byte, a PrefixOptions byte and a 16-bit Metric, then the Address Prefix.

### RFC5340-IAPF-12

**The Metric field holds the cost of the prefix, in the same units as the interface costs in Router-LSAs.**

> "The cost of this prefix.  Expressed in the same units as the
> interface costs in router-LSAs." — §A.4.10, `rfc5340.txt:4776-4777`

- Strength: description. Class: wire.
- Check idea: Set the cost of a prefix to 10. Check that the Metric of the prefix is 10 and that a path through it adds 10.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 to §3 (the introduction, the differences from OSPF for IPv4 and from RFC 2740), §4 before §4.1, §4.4.3.4 to §4.4.3.7 (Inter-Area-Prefix-LSAs, Inter-Area-Router-LSAs, AS-External-LSAs and NSSA-LSAs, level 5), §4.7 (virtual links, level 5), §4.8.3 to §4.8.5 (inter-area, transit-area and external routes, level 5), §4.9 (multiple interfaces to one link, level 5), §5 to §9, and Appendices A.4.5 to A.4.8 (the formats of the level 5 LSAs), B and C (the constants and the configurable parameters).

**Parts of the in-scope sections that state no behavior of a router**: the headings, the figures, the tables that repeat the fields, the examples, the rationale, and the notes. The parts, by line:

- `rfc5340.txt:772`, `794`, `806`, `878`, `922`, `935`, `993`, `1033`, `1046`, `1162`, `1187`, `1239`, `1244`, `1260`, `1310`, `1351`, `1477`, `1494`, `1603`: section headings, no rule.
- Page footers, form feeds and page headers ("Coltun, et al. Standards Track [Page N]", "RFC 5340 OSPF for IPv6 July 2008") at `rfc5340.txt:784-790`, `840-846`, `896-902`, `952-958`, `1008-1014`, `1064-1070`, `1120-1126`, `1176-1182`, `1232-1238`, `1288-1294`, `1344-1350`, `1400-1406`, `1456-1462`, `1512-1518`, `1568-1574`, `1624-1630`: not text of the RFC. The quotes skip them.
- `rfc5340.txt:830-832`: the example that opens the Instance ID explanation ("suppose that there are two communities"); the rule is in the entries on 828-838.
- `rfc5340.txt:988-991`: pointers to sections 4.2.1.1, 4.2.1.2 and 4.5.2. The rules are in those sections.
- `rfc5340.txt:1050-1057`: explanation of the choice of interface for a packet on a virtual link, with a reference to Figure 6 of RFC 2328. It only states an assumption.
- `rfc5340.txt:1136-1138`: the packet types and functions are the same for IPv4 and IPv6. Informative; repeats 931-933.
- `rfc5340.txt:1155-1156`: comparison with OSPFv2 (SequenceMismatch). Informative; the rule is in 1153-1155.
- `rfc5340.txt:1158-1160`: pointers to sections 4.2.2.1 and 4.5.1. The rules are there.
- `rfc5340.txt:1246-1252`, `1257-1258`: overview of the changes of LSA formats and LSA names. The rules are in later sections and in Appendix A.
- `rfc5340.txt:1395-1475`: the introduction of the seven LSA types, the example network (Figure 1), Table 1 and Table 2. Example material and figures.
- `rfc5340.txt:1508-1509`: the sentence that the router describes its interfaces by appended link descriptions; the format is in the entry for 1510-1519 and the rules follow in the entries after it.
- `rfc5340.txt:1562-1598`: the example Router-LSA of RT3 and the discussion of a second link description ("must" at 1563 belongs to the example). Example; no new rule.
- `rfc5340.txt:1638-1654`: the example Network-LSA for network N3. Example.
- 1884-1885, 1983-1984, 2196-2197, 2212-2213, 2234-2235, 2270-2271, 2364-2365, 2401-2402, 2444-2445, 2489-2490, 2586-2587: section headings.
- 1892-1902: the three purposes of link-LSAs; explanation, the behavior is in the build steps (1911-1934).
- 1940-1942: pointer to Appendix C.3 and the effect of suppression on other routers (1938-1940 consequence); explanation.
- 1944-1981: example link-LSA of RT3 and its figure; example.
- 2083-2085: reason for the virtual link address; rationale.
- 2092-2165: example Intra-Area-Prefix-LSAs of RT4 and RT3 and their figure; example.
- 2178-2194: reason for the Referenced Advertising Router field; rationale.
- 2198-2201: expectation that new LSAs will appear; informative.
- 2236-2246: introduction to the changes of received Link State Update processing; explanation.
- 2257-2259: note on how Step 2 generalizes the IPv4 behavior; informative.
- 2359-2362: note on the problem that the U-bit rule solves; rationale.
- 2403-2405: note that the IPv6 definition is simpler than the IPv4 one; comparison (the rule is in the entry of lines 2405-2406).
- 2457-2458: renaming of Type 3 and 4 summary-LSAs; naming only.
- 2583-2584: alternate algorithms are beyond the scope; scope statement.
- 2595-2598: why the link-LSA address is needed for NBMA links; rationale (the "may" at 2598-2600 is an entry).
- `rfc5340.txt:3162`, `3226`, `3315`, `3331`, `3428`, `3515`, `3620`, `3673`, `3733`, `3792`, `3826`, `3848`, `3897`, `3987`, `4053`, `4229`, `4557`, `4668`: section titles.
- `rfc5340.txt:3269`, `3271`, `3351`, `3470`, `3564`, `3666`, `3723`, `3785`, `3860`, `3941`, `4000`, `4010`, `4022`, `4051`, `4130`, `4195`, `4282`, `4637`, `4743`: figure captions.
- `rfc5340.txt:3273`, `3277`, `3281`, `3286`, `3290-3291`, `3298`, `3311`, `3353`, `3367`, `3379`, `3383`, `3386`, `3392`, `3423`, `3479`, `3485`, `3490`, `3494`, `3497`, `3500`, `3505`, `3511`, `3574`, `3578`, `3594`, `3598`, `3602`, `3607`, `3725`, `3871`, `3876`, `3883`, `3889`, `3893`, `3943`, `3946`, `3953`, `3958`, `3963`, `3969`, `3983`, `4151`, `4156`, `4159`, `4162`, `4167`, `4174`, `4185`, `4207`, `4210`, `4214`, `4220`, `4284`, `4639`, `4643`, `4655`, `4658`, `4664`, `4745`, `4748-4749`, `4771`, `4775`: field-name labels and the first words of a field description; the text of each is in the entry that quotes the lines after the label.
- `rfc5340.txt:3179`: the introduction of the list of encapsulation features.
- `rfc5340.txt:3216-3217` and `3223-3224`: the reference to the OSPFv2 precedence rule, and the note that OSPF packets get precedence in a network with the DSCP mapping; informative.
- `rfc5340.txt:3231-3234` and `3236-3245`: explanation of what the Options field is for and of the effects of an option mismatch; informative.
- `rfc5340.txt:3255`: the number of assigned Options bits; informative.
- `rfc5340.txt:3294-3296`: why a router clears the R bit ("would be appropriate for a multi-homed host"); rationale.
- `rfc5340.txt:3319-3326` and `3328-3329`: the plan of the section and pointers to Sections 4.2.1, 4.2.2 and A.4; informative.
- `rfc5340.txt:3334-3337`: the remark that the header and the IPv6 headers hold the information for the accept decision ("should be accepted"); the decision itself is in Section 4.2.2.
- `rfc5340.txt:3440-3443`: a summary of the Hello fields that the field entries state one by one.
- `rfc5340.txt:3482-3483`: an example of an Interface ID ("it may be possible to use the MIB-II IfIndex"); implementation advice with no rule.
- `rfc5340.txt:3566-3568`: the remark that the Database Description packet is similar to the other two packets; informative.
- `rfc5340.txt:3581`: a pointer to the MTUs of common link types.
- `rfc5340.txt:3617-3618`, `3788-3790`: the remark that an LSA header holds the information that identifies the LSA and its instance ("required to uniquely identify"); the fields are in the entries of Appendix A.4.2.
- `rfc5340.txt:3623`, `3627`: that a router "may find" its database out of date and "may need" several Link State Request packets; description of a situation with no rule.
- `rfc5340.txt:3629`: the remark that the sender of a request has an exact instance in mind; the part about the fields that the packet lacks is in an entry.
- `rfc5340.txt:3686`: a pointer to Section 4.5.
- `rfc5340.txt:3730-3731`: a pointer to the formats of the LSA types.
- `rfc5340.txt:3797`, `3818-3819`, `3823-3824`: the end of a sentence that an entry quotes, the definition of the term link-state database, and a pointer to Section 4.8.
- `rfc5340.txt:3828-3829`: the definition of an IPv6 address as a 128-bit string.
- `rfc5340.txt:3844-3846`: pointers to examples of the prefix representation.
- `rfc5340.txt:3851-3853`: why the prefix options exist; informative.
- `rfc5340.txt:3879`: a pointer to Section 4.4.3.9.
- `rfc5340.txt:3884-3885`: the history of the x bit of the prefix options ("never adequately specified"); the rule is in an entry.
- `rfc5340.txt:3951`, `3967`, `3972`: pointers to Appendix A.4.2.1 and to RFC 2328 Sections 12.1.6 and 12.1.7.
- `rfc5340.txt:3989`: the first sentence of Appendix A.4.2.1, a repeat of the description of the LS Type field in Appendix A.4.2.
- `rfc5340.txt:4005-4006`, `4015-4016`, `4039-4040`, `4188-4189`: column headings of tables.
- `rfc5340.txt:4024-4027`: the statement that the LSA types are defined elsewhere in the document, except the NSSA-LSA and the MOSPF type 0x2006; informative.
- `rfc5340.txt:4172`: a reference to the NSSA specification.
- `rfc5340.txt:4186`: the lead-in to the table of link types; the values are in entries.
- `rfc5340.txt:4212`: a pointer to Section 4.1.2 and Appendix C.3.
- `rfc5340.txt:4241-4242`, `4574-4575`, `4678-4679`: pointers to the construction of the LSAs in Section 4.4.3.
- `rfc5340.txt:4674`: the remark on how IPv4 advertised the addresses; background.
- Figures (not entries; their fields are in entries): `rfc5340.txt:3263-3267` (Options), `3339-3349` (OSPF header), `3445-3468` (Hello), `3535-3562` (Database Description), `3647-3664` (Link State Request), `3703-3720` (Link State Update), `3762-3783` (Link State Acknowledgment), `3855-3858` (PrefixOptions), `3927-3939` (LSA header), `3995-3998` (LS type), `4095-4128` (Router-LSA), `4263-4280` (Network-LSA), `4599-4635` (Link-LSA), `4711-4741` (Intra-Area-Prefix-LSA). Only the rows that carry a field width, a position or a fixed value are quoted in entries.
- Page headers and footers: the author line "Coltun, et al.  Standards Track  [Page N]" and the line "RFC 5340  OSPF for IPv6  July 2008" for N from 57 to 85 in the range.
