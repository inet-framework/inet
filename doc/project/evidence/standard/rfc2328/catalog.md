# RFC 2328 (OSPF Version 2) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC2328-*` · **Stands on:** [ospfv2/standards.md](../../protocol/ospfv2/standards.md), [ospfv3/standards.md](../../protocol/ospfv3/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 2328, OSPF Version 2, of April 1998 (STD 54), the base document of OSPFv2. OSPFv3 uses it too: RFC 5340 keeps many procedures of RFC 2328 unchanged, and the catalog of RFC 5340 points at these entries. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc2328.txt`](../../../../../../standards/RFC/rfc2328.txt) — OSPF Version 2, April 1998. Downloaded 2026-09-23 from <https://www.rfc-editor.org/rfc/rfc2328.txt>.

The family of documents and the in-scope set are in [`ospfv2/standards.md`](../../protocol/ospfv2/standards.md). The features these statements build are in [`ospfv2/features.md`](../../protocol/ospfv2/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`ospfv2/coverage.md`](../../model/ospfv2/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc2328.txt:4930-4933` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §5 to §10 (the data structures, the processing of the packets, the interface and the neighbor), §12.1, §12.2, §12.4, §12.4.1 and §12.4.2 (the LSA header, the database, the origination of LSAs, the Router-LSA and the Network-LSA), §13 (flooding), §16.1 (the shortest-path tree of one area) and Appendix A.1 to A.4.3 (the encapsulation, the Options field, the packet formats and the LSA formats). Eight agents drafted the entries in eight line ranges, and the drafts were merged; the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC2328-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the word the document uses. RFC 2328 does not use the keywords of RFC 2119: its "must", "should" and "may" are all in lower case. The entry records the word as written: `must`, `must not`, `should`, `should not`, `may`, or `description` for a normative sentence with no such word. Where the text says "required", "always", "never" or "is not allowed", the entry names the word. An entry with two words names what each one covers. A step of a numbered procedure, and a row of a state machine, is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of a packet or an LSA on a link, or the presence or absence of a packet), `end-to-end` (what a router accepts, installs or discards, seen in what it sends or in its routes afterwards), `error-signal` (a packet that reports an error), `internal` (state inside a router: a data structure, a state, a timer, a list), `encoding` (the exact bit layout, sizes, byte order, checksum).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC2328-STRUCT-1](#rfc2328-struct-1) | The Router ID is a 32-bit number that identifies the router in the AS. |
| [RFC2328-STRUCT-2](#rfc2328-struct-2) | The router restarts its OSPF software before a changed Router ID takes effect. |
| [RFC2328-STRUCT-3](#rfc2328-struct-3) | The router flushes its self-originated LSAs before it restarts with a new Router ID. |
| [RFC2328-STRUCT-4](#rfc2328-struct-4) | Each area to which the router connects has its own area data structure. |
| [RFC2328-STRUCT-5](#rfc2328-struct-5) | A router with configured virtual links is an area border router. |
| [RFC2328-STRUCT-6](#rfc2328-struct-6) | A virtual link is identified by the Router ID of the other endpoint. |
| [RFC2328-STRUCT-7](#rfc2328-struct-7) | The two endpoints of a virtual link attach to a common Transit area. |
| [RFC2328-STRUCT-8](#rfc2328-struct-8) | A virtual link is part of the backbone and acts like an unnumbered point-to-point network. |
| [RFC2328-STRUCT-9](#rfc2328-struct-9) | A virtual link uses the intra-area routing of its Transit area to forward packets. |
| [RFC2328-STRUCT-10](#rfc2328-struct-10) | The shortest-path trees of the Transit area bring a virtual link up and down. |
| [RFC2328-STRUCT-11](#rfc2328-struct-11) | A router with external routes is an AS boundary router and advertises them in AS-external-LSAs. |
| [RFC2328-STRUCT-12](#rfc2328-struct-12) | Some AS-external-LSAs in the database of an AS boundary router are self-originated. |
| [RFC2328-STRUCT-13](#rfc2328-struct-13) | Each routing table entry is indexed by a destination and holds the cost and a set of paths. |
| [RFC2328-AREA-1](#rfc2328-area-1) | Each area keeps its own link state database. |
| [RFC2328-AREA-2](#rfc2328-area-2) | A network, an interface and an adjacency each belong to a single area. |
| [RFC2328-AREA-3](#rfc2328-area-3) | The area database holds the router-LSAs, network-LSAs and summary-LSAs of the area routers. |
| [RFC2328-AREA-4](#rfc2328-area-4) | The router floods these LSAs throughout a single area only. |
| [RFC2328-AREA-5](#rfc2328-area-5) | The list of AS-external-LSAs is part of the database of each area. |
| [RFC2328-AREA-6](#rfc2328-area-6) | The Area ID is a 32-bit number. |
| [RFC2328-AREA-7](#rfc2328-area-7) | The Area ID 0.0.0.0 is reserved for the backbone. |
| [RFC2328-AREA-8](#rfc2328-area-8) | An area address range is an address and mask pair with a status of Advertise or DoNotAdvertise. |
| [RFC2328-AREA-9](#rfc2328-area-9) | A router interface belongs to one and only one area. |
| [RFC2328-AREA-10](#rfc2328-area-10) | The backbone interface list includes all virtual links. |
| [RFC2328-AREA-11](#rfc2328-area-11) | A virtual link is identified by the Router ID of its other endpoint. |
| [RFC2328-AREA-12](#rfc2328-area-12) | The cost of a virtual link is the cost of the shortest intra-area path through the Transit area. |
| [RFC2328-AREA-13](#rfc2328-area-13) | Each router in the area generates a router-LSA that describes its interfaces to the area. |
| [RFC2328-AREA-14](#rfc2328-area-14) | The area holds one network-LSA for each transit broadcast and NBMA network. |
| [RFC2328-AREA-15](#rfc2328-area-15) | Summary-LSAs come from the area border routers and describe inter-area destinations. |
| [RFC2328-AREA-16](#rfc2328-area-16) | The shortest-path tree has the router as root and comes from the router-LSAs and network-LSAs. |
| [RFC2328-AREA-17](#rfc2328-area-17) | TransitCapability tells whether the area carries traffic that neither starts nor ends in the area. |
| [RFC2328-AREA-18](#rfc2328-area-18) | TransitCapability is TRUE if and only if a fully adjacent virtual link uses the area as Transit area. |
| [RFC2328-AREA-19](#rfc2328-area-19) | ExternalRoutingCapability tells whether the area floods AS-external-LSAs, and it is configurable. |
| [RFC2328-AREA-20](#rfc2328-area-20) | Routing to external destinations in a stub area uses only a default summary route. |
| [RFC2328-AREA-21](#rfc2328-area-21) | The backbone cannot be a stub area. |
| [RFC2328-AREA-22](#rfc2328-area-22) | A virtual link cannot go through a stub area. |
| [RFC2328-AREA-23](#rfc2328-area-23) | An area border router advertises a default summary-LSA with the StubDefaultCost into a stub area. |
| [RFC2328-ADJ-1](#rfc2328-adj-1) | The router sends Hello packets periodically out all its interfaces. |
| [RFC2328-ADJ-2](#rfc2328-adj-2) | A router shows bidirectional communication when it sees itself in the Hello packet of the neighbor. |
| [RFC2328-ADJ-3](#rfc2328-adj-3) | On broadcast and NBMA networks the Hello Protocol elects a Designated Router. |
| [RFC2328-ADJ-4](#rfc2328-adj-4) | On a broadcast network each router multicasts its Hello packets. |
| [RFC2328-ADJ-5](#rfc2328-adj-5) | The Hello packets hold the view of the router on the Designated Router and the routers seen recently. |
| [RFC2328-ADJ-6](#rfc2328-adj-6) | On an NBMA network a router that can become Designated Router has a list of all other routers. |
| [RFC2328-ADJ-7](#rfc2328-adj-7) | A router that can be Designated Router sends Hello packets to the other possible Designated Routers when its NBMA interface first works. |
| [RFC2328-ADJ-8](#rfc2328-adj-8) | A router that becomes Designated Router on an NBMA network sends Hello packets to all other routers. |
| [RFC2328-ADJ-9](#rfc2328-adj-9) | On a Point-to-MultiPoint network the router sends Hello packets to all neighbors it reaches directly. |
| [RFC2328-ADJ-10](#rfc2328-adj-10) | A router may find neighbors on a Point-to-MultiPoint network dynamically or by configuration. |
| [RFC2328-ADJ-11](#rfc2328-adj-11) | After it finds a neighbor, ensures bidirectional communication and elects a Designated Router, the router decides whether to form an adjacency. |
| [RFC2328-ADJ-12](#rfc2328-adj-12) | If the router forms an adjacency, its first step is to synchronize the link state databases. |
| [RFC2328-ADJ-13](#rfc2328-adj-13) | Only adjacent routers keep their link state databases synchronized. |
| [RFC2328-ADJ-14](#rfc2328-adj-14) | The synchronization starts as soon as the routers try to bring up the adjacency. |
| [RFC2328-ADJ-15](#rfc2328-adj-15) | Each router describes its database in a sequence of Database Description packets. |
| [RFC2328-ADJ-16](#rfc2328-adj-16) | A router that sees an LSA more recent than its own copy notes that it must request the LSA. |
| [RFC2328-ADJ-17](#rfc2328-adj-17) | The two routers form a master and slave relationship during the exchange. |
| [RFC2328-ADJ-18](#rfc2328-adj-18) | Each Database Description packet has a sequence number. |
| [RFC2328-ADJ-19](#rfc2328-adj-19) | The slave acknowledges each packet of the master by echoing its sequence number. |
| [RFC2328-ADJ-20](#rfc2328-adj-20) | Both polls and responses contain summaries of link state data. |
| [RFC2328-ADJ-21](#rfc2328-adj-21) | Only the master retransmits Database Description packets. |
| [RFC2328-ADJ-22](#rfc2328-adj-22) | The master retransmits only at fixed intervals of RxmtInterval. |
| [RFC2328-ADJ-23](#rfc2328-adj-23) | Each Database Description packet has an M-bit that tells that more packets follow. |
| [RFC2328-ADJ-24](#rfc2328-adj-24) | The Database Exchange Process ends when a router has received and sent packets with the M-bit off. |
| [RFC2328-ADJ-25](#rfc2328-adj-25) | A router requests the LSAs for which the neighbor has more recent instances in Link State Request packets. |
| [RFC2328-ADJ-26](#rfc2328-adj-26) | The router retransmits unsatisfied Link State Request packets every RxmtInterval. |
| [RFC2328-ADJ-27](#rfc2328-adj-27) | When the exchange is complete and all requests are satisfied, the routers are fully adjacent. |
| [RFC2328-ADJ-28](#rfc2328-adj-28) | A fully functional adjacency is advertised in the router-LSAs of the two routers. |
| [RFC2328-ADJ-29](#rfc2328-adj-29) | The flooding procedure uses the adjacency as soon as the Database Exchange Process starts. |
| [RFC2328-ADJ-30](#rfc2328-adj-30) | Every broadcast and NBMA network has a Designated Router. |
| [RFC2328-ADJ-31](#rfc2328-adj-31) | The Designated Router originates a network-LSA that lists the routers attached to the network, itself included. |
| [RFC2328-ADJ-32](#rfc2328-adj-32) | The Link State ID of the network-LSA is the IP interface address of the Designated Router. |
| [RFC2328-ADJ-33](#rfc2328-adj-33) | The IP network number comes from the Link State ID and the network mask. |
| [RFC2328-ADJ-34](#rfc2328-adj-34) | The Designated Router becomes adjacent to all other routers on the network. |
| [RFC2328-ADJ-35](#rfc2328-adj-35) | The Hello packet of a router has its Router Priority. |
| [RFC2328-ADJ-36](#rfc2328-adj-36) | The Router Priority is configurable on each interface. |
| [RFC2328-ADJ-37](#rfc2328-adj-37) | When its interface first works, the router checks whether the network has a Designated Router. |
| [RFC2328-ADJ-38](#rfc2328-adj-38) | If a Designated Router exists, the router accepts it whatever its Router Priority. |
| [RFC2328-ADJ-39](#rfc2328-adj-39) | Otherwise the router becomes Designated Router if it has the highest Router Priority. |
| [RFC2328-ADJ-40](#rfc2328-adj-40) | The Designated Router multicasts its Link State Update packets to AllSPFRouters. |
| [RFC2328-ADJ-41](#rfc2328-adj-41) | When the Designated Router changes, the network and its attached routers originate new LSAs. |
| [RFC2328-ADJ-42](#rfc2328-adj-42) | The Designated Router should change only infrequently. |
| [RFC2328-ADJ-43](#rfc2328-adj-43) | The administrator should set Router Priorities so that the most dependable router becomes Designated Router. |
| [RFC2328-ADJ-44](#rfc2328-adj-44) | Each broadcast and NBMA network has a Backup Designated Router. |
| [RFC2328-ADJ-45](#rfc2328-adj-45) | The Backup Designated Router is adjacent to all routers on the network. |
| [RFC2328-ADJ-46](#rfc2328-adj-46) | The Backup Designated Router becomes Designated Router when the Designated Router fails. |
| [RFC2328-ADJ-47](#rfc2328-adj-47) | The Backup Designated Router does not generate a network-LSA. |
| [RFC2328-ADJ-48](#rfc2328-adj-48) | The Hello Protocol elects the Backup Designated Router, and each Hello packet names it. |
| [RFC2328-ADJ-49](#rfc2328-adj-49) | In some steps of flooding the Backup Designated Router plays a passive role. |
| [RFC2328-ADJ-50](#rfc2328-adj-50) | An adjacency belongs to the network that the two routers have in common. |
| [RFC2328-ADJ-51](#rfc2328-adj-51) | Two routers with several common networks may have several adjacencies. |
| [RFC2328-ADJ-52](#rfc2328-adj-52) | On point-to-point networks, Point-to-MultiPoint networks and virtual links, routers become adjacent whenever they communicate directly. |
| [RFC2328-ADJ-53](#rfc2328-adj-53) | On broadcast and NBMA networks only the Designated Router and the Backup Designated Router become adjacent to all other routers. |
| [RFC2328-SEND-1](#rfc2328-send-1) | Routing protocol packets get preferential treatment over data packets in sending and receiving. |
| [RFC2328-SEND-2](#rfc2328-send-2) | Routers send routing protocol packets along adjacencies only, except Hello packets. |
| [RFC2328-SEND-3](#rfc2328-send-3) | All routing protocol packets travel one IP hop, except those on virtual links. |
| [RFC2328-SEND-4](#rfc2328-send-4) | All routing protocol packets begin with the standard OSPF header. |
| [RFC2328-SEND-5](#rfc2328-send-5) | The Version field of an OSPF packet is 2. |
| [RFC2328-SEND-6](#rfc2328-send-6) | The Packet type field holds the type of the OSPF packet. |
| [RFC2328-SEND-7](#rfc2328-send-7) | The Packet length field holds the length of the whole OSPF packet in bytes, header included. |
| [RFC2328-SEND-8](#rfc2328-send-8) | The Router ID field holds the Router ID of the router that sends the packet. |
| [RFC2328-SEND-9](#rfc2328-send-9) | The Area ID field holds the area into which the router sends the packet. |
| [RFC2328-SEND-10](#rfc2328-send-10) | The Checksum is the standard IP 16-bit one's complement checksum of the packet, without the 64-bit authentication field. |
| [RFC2328-SEND-11](#rfc2328-send-11) | The checksum is part of the authentication procedure, and some authentication types omit it. |
| [RFC2328-SEND-12](#rfc2328-send-12) | Each OSPF packet exchange is authenticated. |
| [RFC2328-SEND-13](#rfc2328-send-13) | A different authentication procedure can be used for each IP network or subnet. |
| [RFC2328-SEND-14](#rfc2328-send-14) | The AuType field gives the authentication procedure, and the 64-bit Authentication field serves that procedure. |
| [RFC2328-SEND-15](#rfc2328-send-15) | The router calls the authentication procedure last when it forms the packet. |
| [RFC2328-SEND-16](#rfc2328-send-16) | On physical point-to-point networks the IP destination is always AllSPFRouters. |
| [RFC2328-SEND-17](#rfc2328-send-17) | On other network types the router sends most packets as unicast to the Neighbor IP address. |
| [RFC2328-SEND-18](#rfc2328-send-18) | On broadcast networks the router sends Hello packets to AllSPFRouters. |
| [RFC2328-SEND-19](#rfc2328-send-19) | On broadcast networks the Designated Router and its Backup send Link State Update and Link State Acknowledgment packets to AllSPFRouters. |
| [RFC2328-SEND-20](#rfc2328-send-20) | On broadcast networks all other routers send Link State Update and Link State Acknowledgment packets to AllDRouters. |
| [RFC2328-SEND-21](#rfc2328-send-21) | The router always sends retransmissions of Link State Update packets directly to the neighbor. |
| [RFC2328-SEND-22](#rfc2328-send-22) | On multi-access networks the router sends retransmissions to the IP address of the neighbor. |
| [RFC2328-SEND-23](#rfc2328-send-23) | The IP source address is the address of the sending interface. |
| [RFC2328-SEND-24](#rfc2328-send-24) | On an unnumbered point-to-point interface the IP source is any other address of the router. |
| [RFC2328-SEND-25](#rfc2328-send-25) | The router has at least one IP address. |
| [RFC2328-SEND-26](#rfc2328-send-26) | A virtual link has an IP interface address, and the router uses it as IP source on that link. |
| [RFC2328-RECV-1](#rfc2328-recv-1) | The router marks each received packet with the interface it came in on. |
| [RFC2328-RECV-2](#rfc2328-recv-2) | The router first associates a received packet with the non-virtual link. |
| [RFC2328-RECV-3](#rfc2328-recv-3) | The IP checksum of a received packet is correct. |
| [RFC2328-RECV-4](#rfc2328-recv-4) | The IP destination of a packet is the address of the receiving interface, AllSPFRouters or AllDRouters. |
| [RFC2328-RECV-5](#rfc2328-recv-5) | The IP protocol of a received packet is OSPF (89). |
| [RFC2328-RECV-6](#rfc2328-recv-6) | The router does not pass its own multicast packets on to OSPF. |
| [RFC2328-RECV-7](#rfc2328-recv-7) | The OSPF header fields match those configured for the receiving interface, or the router discards the packet. |
| [RFC2328-RECV-8](#rfc2328-recv-8) | The version number of a received packet is 2. |
| [RFC2328-RECV-9](#rfc2328-recv-9) | The router discards a packet if neither of the two Area ID cases holds. |
| [RFC2328-RECV-10](#rfc2328-recv-10) | In the first case the Area ID matches the Area ID of the receiving interface. |
| [RFC2328-RECV-11](#rfc2328-recv-11) | For this case the IP source address is on the same network as the receiving interface. |
| [RFC2328-RECV-12](#rfc2328-recv-12) | The router compares the IP source address and the interface address after it masks both with the interface mask. |
| [RFC2328-RECV-13](#rfc2328-recv-13) | The router does not make this comparison on point-to-point networks. |
| [RFC2328-RECV-14](#rfc2328-recv-14) | In the second case the Area ID is the backbone, and the packet came over a virtual link. |
| [RFC2328-RECV-15](#rfc2328-recv-15) | The receiving router is an area border router. |
| [RFC2328-RECV-16](#rfc2328-recv-16) | The Router ID in the packet is that of the other end of a configured virtual link. |
| [RFC2328-RECV-17](#rfc2328-recv-17) | The receiving interface attaches to the configured Transit area of the virtual link. |
| [RFC2328-RECV-18](#rfc2328-recv-18) | If all virtual link checks succeed, the router accepts the packet and associates it with the virtual link and the backbone. |
| [RFC2328-RECV-19](#rfc2328-recv-19) | The router accepts packets for AllDRouters only if the receiving interface is in state DR or Backup. |
| [RFC2328-RECV-20](#rfc2328-recv-20) | The AuType of the packet matches the AuType of the associated area. |
| [RFC2328-RECV-21](#rfc2328-recv-21) | The packet is authenticated by the procedure that AuType gives. |
| [RFC2328-RECV-22](#rfc2328-recv-22) | The authentication procedure may use one or more keys set on each interface. |
| [RFC2328-RECV-23](#rfc2328-recv-23) | The authentication procedure may verify the checksum of the OSPF header. |
| [RFC2328-RECV-24](#rfc2328-recv-24) | If authentication fails, the router discards the packet. |
| [RFC2328-RECV-25](#rfc2328-recv-25) | The router processes Hello packets by the Hello Protocol. |
| [RFC2328-RECV-26](#rfc2328-recv-26) | A packet of another type must come from an active neighbor. |
| [RFC2328-RECV-27](#rfc2328-recv-27) | On broadcast, Point-to-MultiPoint and NBMA networks the IP source address identifies the sender. |
| [RFC2328-RECV-28](#rfc2328-recv-28) | On point-to-point networks and virtual links the Router ID in the OSPF header identifies the sender. |
| [RFC2328-RECV-29](#rfc2328-recv-29) | The router discards a packet that matches no active neighbor. |
| [RFC2328-IFACE-1](#rfc2328-iface-1) | The router has a single OSPF interface to each attached network or subnet. |
| [RFC2328-IFACE-2](#rfc2328-iface-2) | An interface structure has at most one IP interface address. |
| [RFC2328-IFACE-3](#rfc2328-iface-3) | An OSPF interface belongs to the area of the attached network. |
| [RFC2328-IFACE-4](#rfc2328-iface-4) | The router labels all routing protocol packets that it originates on an interface with the Area ID of that interface. |
| [RFC2328-IFACE-5](#rfc2328-iface-5) | One or more adjacencies may develop over an interface. |
| [RFC2328-IFACE-6](#rfc2328-iface-6) | The LSAs of the router reflect the state of its interfaces and their adjacencies. |
| [RFC2328-IFACE-7](#rfc2328-iface-7) | Configuration items of an interface must be the same for all routers on the attached network. |
| [RFC2328-IFACE-8](#rfc2328-iface-8) | The interface type is point-to-point, broadcast, NBMA, Point-to-MultiPoint or virtual link. |
| [RFC2328-IFACE-9](#rfc2328-iface-9) | The interface state decides whether full adjacencies form over the interface, and it shows in the LSAs of the router. |
| [RFC2328-IFACE-10](#rfc2328-iface-10) | The IP interface address is the IP source address of all routing protocol packets that the router originates on the interface. |
| [RFC2328-IFACE-11](#rfc2328-iface-11) | An interface to an unnumbered point-to-point network has no IP address. |
| [RFC2328-IFACE-12](#rfc2328-iface-12) | Masking the IP interface address with the IP interface mask gives the IP network number of the attached network. |
| [RFC2328-IFACE-13](#rfc2328-iface-13) | The IP interface mask is not defined on point-to-point networks and virtual links. |
| [RFC2328-IFACE-14](#rfc2328-iface-14) | The router labels all packets from an interface with the Area ID of the attached network. |
| [RFC2328-IFACE-15](#rfc2328-iface-15) | HelloInterval is the number of seconds between Hello packets, and the router advertises it in its Hello packets. |
| [RFC2328-IFACE-16](#rfc2328-iface-16) | RouterDeadInterval is the number of seconds before neighbors declare the router down, and the router advertises it in its Hello packets. |
| [RFC2328-IFACE-17](#rfc2328-iface-17) | The router adds InfTransDelay to the age of each LSA in a Link State Update packet before it sends the packet. |
| [RFC2328-IFACE-18](#rfc2328-iface-18) | InfTransDelay should account for transmission and propagation delay, and it must be greater than zero. |
| [RFC2328-IFACE-19](#rfc2328-iface-19) | Router Priority is an 8-bit unsigned integer. |
| [RFC2328-IFACE-20](#rfc2328-iface-20) | Of two routers that both attempt to become Designated Router, the one with the highest Router Priority takes precedence. |
| [RFC2328-IFACE-21](#rfc2328-iface-21) | A router with Router Priority 0 is not eligible to become Designated Router. |
| [RFC2328-IFACE-22](#rfc2328-iface-22) | The router advertises its Router Priority in its Hello packets. |
| [RFC2328-IFACE-23](#rfc2328-iface-23) | The Hello Timer fires every HelloInterval seconds and makes the interface send a Hello packet. |
| [RFC2328-IFACE-24](#rfc2328-iface-24) | On non-broadcast networks the router sends a separate Hello packet to each qualified neighbor. |
| [RFC2328-IFACE-25](#rfc2328-iface-25) | The Wait Timer is a single shot timer of RouterDeadInterval seconds that ends the Waiting state. |
| [RFC2328-IFACE-26](#rfc2328-iface-26) | The Hello Protocol forms the list of neighboring routers of the interface. |
| [RFC2328-IFACE-27](#rfc2328-iface-27) | The router finds the adjacent neighbors from the states of all neighbors. |
| [RFC2328-IFACE-28](#rfc2328-iface-28) | The Designated Router is selected on broadcast and NBMA networks, and the router keeps its Router ID and its interface address. |
| [RFC2328-IFACE-29](#rfc2328-iface-29) | The Designated Router labels its Network-LSA with its own IP address on the network. |
| [RFC2328-IFACE-30](#rfc2328-iface-30) | The Designated Router is initialized to 0.0.0.0, which means that there is no Designated Router. |
| [RFC2328-IFACE-31](#rfc2328-iface-31) | The Backup Designated Router is selected on broadcast and NBMA networks by the Hello Protocol. |
| [RFC2328-IFACE-32](#rfc2328-iface-32) | All routers on the attached network become adjacent to the Designated Router and the Backup Designated Router. |
| [RFC2328-IFACE-33](#rfc2328-iface-33) | The Backup Designated Router becomes Designated Router when the current Designated Router fails. |
| [RFC2328-IFACE-34](#rfc2328-iface-34) | The Backup Designated Router is initialized to 0.0.0.0, which means that there is no Backup Designated Router. |
| [RFC2328-IFACE-35](#rfc2328-iface-35) | The interface output cost is the cost of sending a data packet on the interface, and the router advertises it as the link cost in its Router-LSA. |
| [RFC2328-IFACE-36](#rfc2328-iface-36) | The cost of an interface must be greater than zero. |
| [RFC2328-IFACE-37](#rfc2328-iface-37) | RxmtInterval is the number of seconds between retransmissions of LSAs, Database Description packets and Link State Request packets. |
| [RFC2328-IFACE-38](#rfc2328-iface-38) | AuType is the type of authentication that the router uses on the attached network. |
| [RFC2328-IFACE-39](#rfc2328-iface-39) | The router authenticates all OSPF packet exchanges. |
| [RFC2328-IFACE-40](#rfc2328-iface-40) | Different networks may use different authentication schemes. |
| [RFC2328-IFACE-41](#rfc2328-iface-41) | The authentication key is configured data that the router uses to generate and verify packets, and it is set for each interface. |
| [RFC2328-IFACE-42](#rfc2328-iface-42) | With simple password authentication the key is a 64-bit clear password that the router inserts in the OSPF packet header. |
| [RFC2328-IFACE-43](#rfc2328-iface-43) | With cryptographic authentication the key is a shared secret that the router uses to make message digests, which it appends to the packets. |
| [RFC2328-IFACE-44](#rfc2328-iface-44) | With cryptographic authentication the router supports several keys at the same time, for a smooth key change. |
| [RFC2328-IFST-1](#rfc2328-ifst-1) | Down is the initial interface state. |
| [RFC2328-IFST-2](#rfc2328-ifst-2) | In state Down the router sends and receives no protocol traffic on the interface. |
| [RFC2328-IFST-3](#rfc2328-ifst-3) | In state Down the router should set the interface parameters to their initial values. |
| [RFC2328-IFST-4](#rfc2328-ifst-4) | In state Down the router should disable all interface timers. |
| [RFC2328-IFST-5](#rfc2328-ifst-5) | In state Down no adjacency should be associated with the interface. |
| [RFC2328-IFST-6](#rfc2328-ifst-6) | In state Loopback the interface is looped back and is not available for regular data traffic. |
| [RFC2328-IFST-7](#rfc2328-ifst-7) | IP packets may still be addressed to an interface in state Loopback. |
| [RFC2328-IFST-8](#rfc2328-ifst-8) | The router advertises an interface in state Loopback in its Router-LSA as a single host route to the IP interface address. |
| [RFC2328-IFST-9](#rfc2328-ifst-9) | In state Waiting the router monitors the Hello packets that it receives to find the (Backup) Designated Router. |
| [RFC2328-IFST-10](#rfc2328-ifst-10) | In state Waiting the router does not elect a Backup Designated Router or a Designated Router. |
| [RFC2328-IFST-11](#rfc2328-ifst-11) | On entering state Point-to-point the router tries to form an adjacency with the neighboring router. |
| [RFC2328-IFST-12](#rfc2328-ifst-12) | In state Point-to-point the router sends Hello packets to the neighbor every HelloInterval seconds. |
| [RFC2328-IFST-13](#rfc2328-ifst-13) | State DR Other means that another router is Designated Router and the router itself is not Backup Designated Router. |
| [RFC2328-IFST-14](#rfc2328-ifst-14) | In state DR Other the router forms adjacencies to the Designated Router and the Backup Designated Router, if they exist. |
| [RFC2328-IFST-15](#rfc2328-ifst-15) | In state Backup the router is the Backup Designated Router, and it becomes Designated Router when the present Designated Router fails. |
| [RFC2328-IFST-16](#rfc2328-ifst-16) | In state Backup the router establishes adjacencies to all other routers on the network. |
| [RFC2328-IFST-17](#rfc2328-ifst-17) | The Backup Designated Router acts in the flooding procedure in a different way from the Designated Router. |
| [RFC2328-IFST-18](#rfc2328-ifst-18) | In state DR the router is the Designated Router and establishes adjacencies to all other routers on the network. |
| [RFC2328-IFST-19](#rfc2328-ifst-19) | In state DR the router originates a Network-LSA that links to all routers on the network, itself included. |
| [RFC2328-IFST-20](#rfc2328-ifst-20) | Event InterfaceUp means that lower-level protocols show that the interface works, and it lets the interface leave state Down. |
| [RFC2328-IFST-21](#rfc2328-ifst-21) | On virtual links the InterfaceUp indication comes from the shortest path calculation. |
| [RFC2328-IFST-22](#rfc2328-ifst-22) | Event WaitTimer means that the waiting period before the election of the (Backup) Designated Router has ended. |
| [RFC2328-IFST-23](#rfc2328-ifst-23) | Event BackupSeen occurs when a Hello packet comes from a neighbor that claims to be Backup Designated Router. |
| [RFC2328-IFST-24](#rfc2328-ifst-24) | Event BackupSeen also occurs when a Hello packet comes from a neighbor that claims to be Designated Router and names no Backup Designated Router. |
| [RFC2328-IFST-25](#rfc2328-ifst-25) | For event BackupSeen there must be bidirectional communication with the neighbor. |
| [RFC2328-IFST-26](#rfc2328-ifst-26) | Event BackupSeen ends the Waiting state. |
| [RFC2328-IFST-27](#rfc2328-ifst-27) | Event NeighborChange means that the set of bidirectional neighbors has changed, and the (Backup) Designated Router needs a new calculation. |
| [RFC2328-IFST-28](#rfc2328-ifst-28) | Event NeighborChange occurs when a neighbor reaches state 2-Way or higher. |
| [RFC2328-IFST-29](#rfc2328-ifst-29) | Event NeighborChange occurs when a neighbor falls to state Init or lower. |
| [RFC2328-IFST-30](#rfc2328-ifst-30) | Event NeighborChange occurs when a bidirectional neighbor newly declares itself Designated Router or Backup Designated Router. |
| [RFC2328-IFST-31](#rfc2328-ifst-31) | Event NeighborChange occurs when a bidirectional neighbor stops declaring itself Designated Router or Backup Designated Router. |
| [RFC2328-IFST-32](#rfc2328-ifst-32) | Event NeighborChange occurs when the Router Priority of a bidirectional neighbor changes. |
| [RFC2328-IFST-33](#rfc2328-ifst-33) | Event LoopInd means that the interface is now looped back, as network management or lower-level protocols indicate. |
| [RFC2328-IFST-34](#rfc2328-ifst-34) | Event UnloopInd means that the interface is no longer looped back. |
| [RFC2328-IFST-35](#rfc2328-ifst-35) | Event InterfaceDown means that the interface is no longer functional, and the new state is Down in every interface state. |
| [RFC2328-IFST-36](#rfc2328-ifst-36) | Event InterfaceDown always forces state Down, and event LoopInd always forces state Loopback. |
| [RFC2328-IFST-37](#rfc2328-ifst-37) | When the state of an interface changes, the router may originate a new Router-LSA. |
| [RFC2328-IFST-38](#rfc2328-ifst-38) | When an interface becomes inoperative, the router destroys all neighbor connections of the interface. |
| [RFC2328-IFST-39](#rfc2328-ifst-39) | Down, InterfaceUp: the router starts the interval Hello Timer, so that it sends Hello packets periodically on the interface. |
| [RFC2328-IFST-40](#rfc2328-ifst-40) | Down, InterfaceUp: on a point-to-point network, a Point-to-MultiPoint network or a virtual link the new state is Point-to-Point. |
| [RFC2328-IFST-41](#rfc2328-ifst-41) | Down, InterfaceUp: if the router is not eligible to become Designated Router, the new state is DR Other. |
| [RFC2328-IFST-42](#rfc2328-ifst-42) | Down, InterfaceUp: on a broadcast or NBMA network where the router is eligible, the new state is Waiting and the Wait Timer starts. |
| [RFC2328-IFST-43](#rfc2328-ifst-43) | Down, InterfaceUp: on an NBMA network the router generates the neighbor event Start for each configured neighbor that is eligible to become Designated Router. |
| [RFC2328-IFST-44](#rfc2328-ifst-44) | Waiting, BackupSeen: the router calculates the Backup Designated Router and the Designated Router, and the new state is DR Other, Backup or DR. |
| [RFC2328-IFST-45](#rfc2328-ifst-45) | Waiting, WaitTimer: the router calculates the Backup Designated Router and the Designated Router, and the new state is DR Other, Backup or DR. |
| [RFC2328-IFST-46](#rfc2328-ifst-46) | DR Other, Backup or DR, NeighborChange: the router calculates again the Backup Designated Router and the Designated Router, and the new state is DR Other, Backup or DR. |
| [RFC2328-IFST-47](#rfc2328-ifst-47) | Any state, InterfaceDown: the new state is Down, the router resets all interface variables and disables the interface timers. |
| [RFC2328-IFST-48](#rfc2328-ifst-48) | Any state, InterfaceDown: the router destroys all neighbor connections by event KillNbr on all neighbors of the interface. |
| [RFC2328-IFST-49](#rfc2328-ifst-49) | Any state, LoopInd: the new state is Loopback, and the router does the actions of event InterfaceDown. |
| [RFC2328-IFST-50](#rfc2328-ifst-50) | Loopback, UnloopInd: the new state is Down, and the router does no action. |
| [RFC2328-IFST-51](#rfc2328-ifst-51) | After state Loopback the interface needs event InterfaceUp before it works again. |
| [RFC2328-DR-1](#rfc2328-dr-1) | At the first election on a network the Designated Router and the Backup Designated Router are 0.0.0.0. |
| [RFC2328-DR-2](#rfc2328-dr-2) | The election list holds the neighbors in state 2-Way or higher and the calculating router itself. |
| [RFC2328-DR-3](#rfc2328-dr-3) | The router removes from the election list all routers with Router Priority 0. |
| [RFC2328-DR-4](#rfc2328-dr-4) | Step 1: the router notes the current Designated Router and Backup Designated Router for later comparison. |
| [RFC2328-DR-5](#rfc2328-dr-5) | Step 2: only routers on the list that have not declared themselves Designated Router can become Backup Designated Router. |
| [RFC2328-DR-6](#rfc2328-dr-6) | Step 2: if routers declare themselves Backup Designated Router, the one with the highest Router Priority wins, and the highest Router ID breaks a tie. |
| [RFC2328-DR-7](#rfc2328-dr-7) | Step 2: if no router declares itself Backup Designated Router, the router with the highest priority wins, except the routers that declared themselves Designated Router, and the highest Router ID breaks a tie. |
| [RFC2328-DR-8](#rfc2328-dr-8) | Step 3: if routers declare themselves Designated Router, the one with the highest Router Priority wins, and the highest Router ID breaks a tie. |
| [RFC2328-DR-9](#rfc2328-dr-9) | Step 3: if no router declares itself Designated Router, the Designated Router is the newly elected Backup Designated Router. |
| [RFC2328-DR-10](#rfc2328-dr-10) | Step 4: if the calculating router newly becomes or no longer is Designated Router or Backup Designated Router, it repeats steps 2 and 3, then goes to step 5. |
| [RFC2328-DR-11](#rfc2328-dr-11) | Step 5: the router sets the interface state to DR, Backup or DR Other, to match the election result. |
| [RFC2328-DR-12](#rfc2328-dr-12) | Step 6: on an NBMA network a router that has just become Designated Router or Backup Designated Router starts to send Hello packets to the neighbors that are not eligible. |
| [RFC2328-DR-13](#rfc2328-dr-13) | Step 6: the router invokes neighbor event Start for each neighbor with Router Priority 0. |
| [RFC2328-DR-14](#rfc2328-dr-14) | Step 7: if the Designated Router or the Backup Designated Router changes, the router invokes event AdjOK? on all neighbors of state 2-Way or higher. |
| [RFC2328-DR-15](#rfc2328-dr-15) | The procedure may elect one router as both Designated Router and Backup Designated Router, but never the calculating router. |
| [RFC2328-DR-16](#rfc2328-dr-16) | If the router is the only eligible router, it selects itself as Designated Router and there is no Backup Designated Router. |
| [RFC2328-HELLO-1](#rfc2328-hello-1) | The router sends Hello packets out each functioning interface. |
| [RFC2328-HELLO-2](#rfc2328-hello-2) | The Hello packet carries the Router Priority and the HelloInterval of the sending interface. |
| [RFC2328-HELLO-3](#rfc2328-hello-3) | The Hello packet carries RouterDeadInterval, which tells how often a neighbor must be heard from to remain active. |
| [RFC2328-HELLO-4](#rfc2328-hello-4) | HelloInterval and RouterDeadInterval must be the same for all routers on a common network. |
| [RFC2328-HELLO-5](#rfc2328-hello-5) | The Hello packet carries the IP address mask of the attached network in the Network Mask field. |
| [RFC2328-HELLO-6](#rfc2328-hello-6) | On unnumbered point-to-point networks and on virtual links the Network Mask field should be 0.0.0.0. |
| [RFC2328-HELLO-7](#rfc2328-hello-7) | The Options field of the Hello packet describes the optional capabilities of the router. |
| [RFC2328-HELLO-8](#rfc2328-hello-8) | The router sets the E-bit of the Options field if and only if the attached area can process AS-external-LSAs. |
| [RFC2328-HELLO-9](#rfc2328-hello-9) | If the E-bit is wrong, neighboring routers refuse to accept the Hello packet. |
| [RFC2328-HELLO-10](#rfc2328-hello-10) | The router sets unrecognized bits of the Options field to zero. |
| [RFC2328-HELLO-11](#rfc2328-hello-11) | The Hello packet lists all routers from which the router has seen Hello packets recently. |
| [RFC2328-HELLO-12](#rfc2328-hello-12) | The Hello packet names the current Designated Router and Backup Designated Router, with 0.0.0.0 for a role not yet selected. |
| [RFC2328-HELLO-13](#rfc2328-hello-13) | On broadcast and physical point-to-point networks the router sends Hello packets every HelloInterval seconds to AllSPFRouters. |
| [RFC2328-HELLO-14](#rfc2328-hello-14) | On virtual links the router sends Hello packets every HelloInterval seconds as unicasts to the other end of the link. |
| [RFC2328-HELLO-15](#rfc2328-hello-15) | On Point-to-MultiPoint networks the router sends a separate Hello packet to each attached neighbor every HelloInterval seconds. |
| [RFC2328-HELLO-16](#rfc2328-hello-16) | On NBMA networks an eligible router knows all neighbors, and it labels each with the eligibility of that neighbor. |
| [RFC2328-HELLO-17](#rfc2328-hello-17) | The interface state must be at least Waiting for the router to send Hello packets out an NBMA interface. |
| [RFC2328-HELLO-18](#rfc2328-hello-18) | On NBMA networks the router sends Hello packets as unicasts directly to a subset of its neighbors. |
| [RFC2328-HELLO-19](#rfc2328-hello-19) | On NBMA networks the router sends a Hello packet periodically or as a response to a received Hello packet. |
| [RFC2328-HELLO-20](#rfc2328-hello-20) | An eligible router on an NBMA network periodically sends Hello packets to all neighbors that are also eligible. |
| [RFC2328-HELLO-21](#rfc2328-hello-21) | An eligible router that is Designated Router or Backup Designated Router also periodically sends Hello packets to all other neighbors. |
| [RFC2328-HELLO-22](#rfc2328-hello-22) | The number of eligible routers on an NBMA network should be small. |
| [RFC2328-HELLO-23](#rfc2328-hello-23) | A router that is not eligible periodically sends Hello packets to the Designated Router and the Backup Designated Router, if they exist. |
| [RFC2328-HELLO-24](#rfc2328-hello-24) | A router that is not eligible sends a Hello packet in reply to a Hello packet from any eligible neighbor, other than the Designated Router and the Backup Designated Router. |
| [RFC2328-HELLO-25](#rfc2328-hello-25) | The router sends periodic Hello packets to a neighbor in state Down every PollInterval seconds. |
| [RFC2328-HELLO-26](#rfc2328-hello-26) | The router sends periodic Hello packets to a neighbor not in state Down every HelloInterval seconds. |
| [RFC2328-NBR-1](#rfc2328-nbr-1) | Each conversation with a neighboring router is bound to one router interface and has its own neighbor data structure. |
| [RFC2328-NBR-2](#rfc2328-nbr-2) | Two routers with several attached networks in common have one conversation on each network. |
| [RFC2328-NBR-3](#rfc2328-nbr-3) | The neighbor data structure holds the State of the conversation. |
| [RFC2328-NBR-4](#rfc2328-nbr-4) | The Inactivity Timer is a single shot timer with a length of RouterDeadInterval seconds. |
| [RFC2328-NBR-5](#rfc2328-nbr-5) | In a database exchange, the master sends the first Database Description packet and is the only side that retransmits. |
| [RFC2328-NBR-6](#rfc2328-nbr-6) | The slave only responds to the Database Description packets of the master. |
| [RFC2328-NBR-7](#rfc2328-nbr-7) | The two neighbors negotiate the master/slave relationship in state ExStart. |
| [RFC2328-NBR-8](#rfc2328-nbr-8) | The neighbor data structure holds the DD sequence number of the Database Description packet that is currently sent. |
| [RFC2328-NBR-9](#rfc2328-nbr-9) | The router keeps the I, M and MS bits, the Options field and the DD sequence number of the last Database Description packet that it received, to detect duplicates. |
| [RFC2328-NBR-10](#rfc2328-nbr-10) | The Neighbor ID is the Router ID of the neighbor, learned from its Hello packets or configured for a virtual adjacency. |
| [RFC2328-NBR-11](#rfc2328-nbr-11) | The Neighbor Priority is the Router Priority from the Hello packets of the neighbor, and the router uses it to elect the Designated Router. |
| [RFC2328-NBR-12](#rfc2328-nbr-12) | The router sends unicast protocol packets on an adjacency to the Neighbor IP address. |
| [RFC2328-NBR-13](#rfc2328-nbr-13) | The router uses the Neighbor IP address as the Link ID of the attached network in its router-LSA when the neighbor is the Designated Router. |
| [RFC2328-NBR-14](#rfc2328-nbr-14) | The router learns the Neighbor IP address from the Hello packets of the neighbor, and for a virtual link from the routing table build process. |
| [RFC2328-NBR-15](#rfc2328-nbr-15) | The router learns the Neighbor Options during the database exchange. |
| [RFC2328-NBR-16](#rfc2328-nbr-16) | The router rejects a Hello packet when a crucial capability of the neighbor does not match, and no neighbor relationship starts to form. |
| [RFC2328-NBR-17](#rfc2328-nbr-17) | The neighbor data structure holds the neighbor's idea of the Designated Router, on broadcast and NBMA networks only. |
| [RFC2328-NBR-18](#rfc2328-nbr-18) | The neighbor data structure holds the neighbor's idea of the Backup Designated Router, on broadcast and NBMA networks only. |
| [RFC2328-NBR-19](#rfc2328-nbr-19) | The link state retransmission list holds the LSAs that the router flooded on the adjacency and that the neighbor did not acknowledge. |
| [RFC2328-NBR-20](#rfc2328-nbr-20) | The database summary list holds the LSAs of the area link-state database at the moment the neighbor enters state Exchange, and the router sends it in Database Description packets. |
| [RFC2328-NBR-21](#rfc2328-nbr-21) | The link state request list holds the LSAs that the router needs from the neighbor; the router builds it from Database Description packets, sends it in Link State Request packets, and removes entries as Link State Update packets arrive. |
| [RFC2328-NBST-1](#rfc2328-nbst-1) | The neighbor states are ordered by functionality, and the text refers to neighbors in a state greater than a given state. |
| [RFC2328-NBST-2](#rfc2328-nbst-2) | The adjacency starts to form when the neighbor is in state ExStart. |
| [RFC2328-NBST-3](#rfc2328-nbst-3) | When the master/slave status is known, the neighbor moves to Exchange and the router starts to use it in the flooding procedure. |
| [RFC2328-NBST-4](#rfc2328-nbst-4) | When the synchronization is finished, the neighbor is in state Full, and the adjacency appears in the LSAs. |
| [RFC2328-NBST-5](#rfc2328-nbst-5) | Down is the initial state of a neighbor conversation and means that the router received no recent information from the neighbor. |
| [RFC2328-NBST-6](#rfc2328-nbst-6) | On NBMA networks, the router may still send Hello packets to Down neighbors, at a reduced frequency. |
| [RFC2328-NBST-7](#rfc2328-nbst-7) | Attempt is valid only for neighbors on NBMA networks; the router sends them Hello packets at intervals of HelloInterval. |
| [RFC2328-NBST-8](#rfc2328-nbst-8) | In state Init, the router has seen a Hello packet from the neighbor but is not in the Hello packet of the neighbor. |
| [RFC2328-NBST-9](#rfc2328-nbst-9) | The router lists in its Hello packets the neighbors in state Init or higher. |
| [RFC2328-NBST-10](#rfc2328-nbst-10) | In state 2-Way, communication is bidirectional, and the router selects the (Backup) Designated Router from the neighbors in state 2-Way or greater. |
| [RFC2328-NBST-11](#rfc2328-nbst-11) | ExStart decides the master and the initial DD sequence number; neighbors in ExStart or greater are adjacencies. |
| [RFC2328-NBST-12](#rfc2328-nbst-12) | In state Exchange, the router describes its whole database in Database Description packets, each with a DD sequence number and an explicit acknowledgment. |
| [RFC2328-NBST-13](#rfc2328-nbst-13) | In state Exchange, only one Database Description packet is outstanding at a time. |
| [RFC2328-NBST-14](#rfc2328-nbst-14) | In state Exchange, the router may send Link State Request packets for newer LSAs of the neighbor. |
| [RFC2328-NBST-15](#rfc2328-nbst-15) | The flooding procedure uses adjacencies in state Exchange or greater, and they carry all types of OSPF packets. |
| [RFC2328-NBST-16](#rfc2328-nbst-16) | In state Loading, the router sends Link State Request packets for the newer LSAs found in Exchange. |
| [RFC2328-NBST-17](#rfc2328-nbst-17) | In state Full, the neighbors are fully adjacent, and the adjacency appears in router-LSAs and network-LSAs. |
| [RFC2328-NBST-18](#rfc2328-nbst-18) | HelloReceived means that the router received a Hello packet from the neighbor. |
| [RFC2328-NBST-19](#rfc2328-nbst-19) | Start tells the router to send Hello packets at intervals of HelloInterval; only neighbors on NBMA networks get it. |
| [RFC2328-NBST-20](#rfc2328-nbst-20) | 2-WayReceived means that the router sees itself in a Hello packet of the neighbor. |
| [RFC2328-NBST-21](#rfc2328-nbst-21) | NegotiationDone means that the master/slave relationship and the DD sequence numbers are agreed, and it starts the exchange of Database Description packets. |
| [RFC2328-NBST-22](#rfc2328-nbst-22) | ExchangeDone means that both routers sent a full sequence of Database Description packets. |
| [RFC2328-NBST-23](#rfc2328-nbst-23) | BadLSReq means that the router received a Link State Request for an LSA that is not in its database, which is an error of the database exchange. |
| [RFC2328-NBST-24](#rfc2328-nbst-24) | Loading Done means that the link state request list is empty after the database exchange. |
| [RFC2328-NBST-25](#rfc2328-nbst-25) | AdjOK? means that the router must decide whether to establish or keep an adjacency with the neighbor. |
| [RFC2328-NBST-26](#rfc2328-nbst-26) | SeqNumberMismatch means that a Database Description packet has an unexpected DD sequence number, an unexpected I bit, or Options that differ from the last packet. |
| [RFC2328-NBST-27](#rfc2328-nbst-27) | 1-Way means that the router received a Hello packet from the neighbor that does not mention the router. |
| [RFC2328-NBST-28](#rfc2328-nbst-28) | KillNbr forces the neighbor to Down, as all communication with the neighbor is impossible. |
| [RFC2328-NBST-29](#rfc2328-nbst-29) | The InactivityTimer event means that no Hello packet came recently, and the neighbor reverts to Down. |
| [RFC2328-NBST-30](#rfc2328-nbst-30) | LLDown is an indication from the lower level protocols that the neighbor is unreachable, and it forces the neighbor to Down. |
| [RFC2328-NBST-31](#rfc2328-nbst-31) | A change of neighbor state may cause the router to run the Designated Router election again. |
| [RFC2328-NBST-32](#rfc2328-nbst-32) | When the router is the Designated Router, a change of neighbor state may cause a new network-LSA. |
| [RFC2328-NBST-33](#rfc2328-nbst-33) | The neighbor state machine invokes the interface state machine as a scheduled task. |
| [RFC2328-NBST-34](#rfc2328-nbst-34) | State Down, event Start: the neighbor moves to Attempt, the router sends a Hello packet and starts the Inactivity Timer. |
| [RFC2328-NBST-35](#rfc2328-nbst-35) | State Attempt, event HelloReceived: the neighbor moves to Init and the router restarts the Inactivity Timer. |
| [RFC2328-NBST-36](#rfc2328-nbst-36) | State Down, event HelloReceived: the neighbor moves to Init and the router starts the Inactivity Timer. |
| [RFC2328-NBST-37](#rfc2328-nbst-37) | State Init or greater, event HelloReceived: the state does not change and the router restarts the Inactivity Timer. |
| [RFC2328-NBST-38](#rfc2328-nbst-38) | State Init, event 2-WayReceived: the router decides whether an adjacency is needed; if not, the new state is 2-Way. |
| [RFC2328-NBST-39](#rfc2328-nbst-39) | State Init, event 2-WayReceived, adjacency needed: the neighbor moves to ExStart and the router increments the DD sequence number. |
| [RFC2328-NBST-40](#rfc2328-nbst-40) | For the first adjacency attempt, the DD sequence number should get a unique value. |
| [RFC2328-NBST-41](#rfc2328-nbst-41) | On entry to ExStart, the router declares itself master and sends Database Description packets with the I, M and MS bits set. |
| [RFC2328-NBST-42](#rfc2328-nbst-42) | The first Database Description packet should carry no LSA headers. |
| [RFC2328-NBST-43](#rfc2328-nbst-43) | The router should retransmit this Database Description packet at intervals of RxmtInterval until the next state is entered. |
| [RFC2328-NBST-44](#rfc2328-nbst-44) | State ExStart, event NegotiationDone: the neighbor moves to Exchange, and the router must list its whole area database in the Database summary list. |
| [RFC2328-NBST-45](#rfc2328-nbst-45) | The area database for the Database summary list has the router-LSAs, network-LSAs and summary-LSAs of the area and the AS-external-LSAs of the global structure. |
| [RFC2328-NBST-46](#rfc2328-nbst-46) | The router leaves AS-external-LSAs out of the Database summary list of a virtual neighbor. |
| [RFC2328-NBST-47](#rfc2328-nbst-47) | The router leaves AS-external-LSAs out of the Database summary list when the area is a stub area. |
| [RFC2328-NBST-48](#rfc2328-nbst-48) | LSAs of age MaxAge go to the Link state retransmission list of the neighbor and not to the Database summary list. |
| [RFC2328-NBST-49](#rfc2328-nbst-49) | The router sends a summary of the Database summary list in Database Description packets with DD sequence numbers, each explicitly acknowledged. |
| [RFC2328-NBST-50](#rfc2328-nbst-50) | Only one Database Description packet is outstanding at any one time. |
| [RFC2328-NBST-51](#rfc2328-nbst-51) | State Exchange, event ExchangeDone: if the Link state request list is empty, the new state is Full. |
| [RFC2328-NBST-52](#rfc2328-nbst-52) | State Exchange, event ExchangeDone: if the Link state request list is not empty, the new state is Loading and the router sends Link State Request packets. |
| [RFC2328-NBST-53](#rfc2328-nbst-53) | The Link State Request packets ask for the more recent LSAs that were found in Exchange and are on the Link state request list. |
| [RFC2328-NBST-54](#rfc2328-nbst-54) | State Loading, event Loading Done: the neighbor moves to Full and no other action is needed. |
| [RFC2328-NBST-55](#rfc2328-nbst-55) | State 2-Way, event AdjOK?: if no adjacency is needed, the state stays 2-Way. |
| [RFC2328-NBST-56](#rfc2328-nbst-56) | State 2-Way, event AdjOK?, adjacency needed: the neighbor moves to ExStart and the router does the actions of state Init with event 2-WayReceived. |
| [RFC2328-NBST-57](#rfc2328-nbst-57) | State ExStart or greater, event AdjOK?: if the adjacency is still wanted, nothing changes. |
| [RFC2328-NBST-58](#rfc2328-nbst-58) | State ExStart or greater, event AdjOK?, adjacency no longer wanted: the router destroys the adjacency, the state is 2-Way, and it clears the three lists. |
| [RFC2328-NBST-59](#rfc2328-nbst-59) | State Exchange or greater, event SeqNumberMismatch: the router tears down the adjacency, moves to ExStart, and clears the three lists. |
| [RFC2328-NBST-60](#rfc2328-nbst-60) | After SeqNumberMismatch, the router increments the DD sequence number, declares itself master, and sends an empty Database Description packet with the I, M and MS bits set. |
| [RFC2328-NBST-61](#rfc2328-nbst-61) | State Exchange or greater, event BadLSReq: the action is the same as for SeqNumberMismatch. |
| [RFC2328-NBST-62](#rfc2328-nbst-62) | Any state, event KillNbr: the neighbor moves to Down, the router clears the three lists and disables the Inactivity Timer. |
| [RFC2328-NBST-63](#rfc2328-nbst-63) | Any state, event LLDown: the neighbor moves to Down, the router clears the three lists and disables the Inactivity Timer. |
| [RFC2328-NBST-64](#rfc2328-nbst-64) | Any state, event InactivityTimer: the neighbor moves to Down and the router clears the three lists. |
| [RFC2328-NBST-65](#rfc2328-nbst-65) | State 2-Way or greater, event 1-WayReceived: the neighbor moves to Init and the router clears the three lists. |
| [RFC2328-NBST-66](#rfc2328-nbst-66) | State 2-Way or greater, event 2-WayReceived: no state change and no action. |
| [RFC2328-NBST-67](#rfc2328-nbst-67) | State Init, event 1-WayReceived: no state change and no action. |
| [RFC2328-ADJW-1](#rfc2328-adjw-1) | Routers on point-to-point networks, Point-to-MultiPoint networks and virtual links always become adjacent. |
| [RFC2328-ADJW-2](#rfc2328-adjw-2) | On broadcast and NBMA networks, every router becomes adjacent to the Designated Router and to the Backup Designated Router. |
| [RFC2328-ADJW-3](#rfc2328-adjw-3) | The router decides on an adjacency when two-way communication starts and when the Designated Router or Backup Designated Router changes. |
| [RFC2328-ADJW-4](#rfc2328-adjw-4) | When the router decides not to form an adjacency, the neighbor communication stops at 2-Way. |
| [RFC2328-ADJW-5](#rfc2328-adjw-5) | The router should form an adjacency with a bidirectional neighbor on a point-to-point network, a Point-to-MultiPoint network or a virtual link. |
| [RFC2328-ADJW-6](#rfc2328-adjw-6) | The router should form an adjacency with a bidirectional neighbor when the router or the neighbor is the Designated Router or the Backup Designated Router. |
| [RFC2328-RHELLO-1](#rfc2328-rhello-1) | The router compares the Network Mask, HelloInterval and RouterDeadInterval of a received Hello packet with the values of the receiving interface. |
| [RFC2328-RHELLO-2](#rfc2328-rhello-2) | The router drops a Hello packet when one of these three fields differs. |
| [RFC2328-RHELLO-3](#rfc2328-rhello-3) | On a point-to-point network and on a virtual link, the router ignores the Network Mask of a received Hello packet. |
| [RFC2328-RHELLO-4](#rfc2328-rhello-4) | The E-bit of the Options field of a received Hello packet matches the ExternalRoutingCapability of the area of the receiving interface. |
| [RFC2328-RHELLO-5](#rfc2328-rhello-5) | In a stub area the E-bit must be clear in received Hello packets; otherwise it must be set; a mismatch drops the packet. |
| [RFC2328-RHELLO-6](#rfc2328-rhello-6) | The router ignores the other bits of the Options field of a received Hello packet. |
| [RFC2328-RHELLO-7](#rfc2328-rhello-7) | On a broadcast, Point-to-MultiPoint or NBMA network, the router identifies the sender of a Hello packet by the IP source address. |
| [RFC2328-RHELLO-8](#rfc2328-rhello-8) | On a point-to-point link or a virtual link, the router identifies the sender of a Hello packet by the Router ID in the OSPF header. |
| [RFC2328-RHELLO-9](#rfc2328-rhello-9) | The router creates a neighbor when a Hello packet matches no existing neighbor. |
| [RFC2328-RHELLO-10](#rfc2328-rhello-10) | The initial state of a newly created neighbor is Down. |
| [RFC2328-RHELLO-11](#rfc2328-rhello-11) | On a broadcast, Point-to-MultiPoint or NBMA network, the router sets the Neighbor ID to the Router ID of the OSPF header. |
| [RFC2328-RHELLO-12](#rfc2328-rhello-12) | For these network types the router copies the Router Priority, the Designated Router field and the Backup Designated Router field of the Hello packet to the neighbor, and notes changes. |
| [RFC2328-RHELLO-13](#rfc2328-rhello-13) | On a point-to-point network, but not on a virtual link, the router sets the Neighbor IP address to the IP source address of the Hello packet. |
| [RFC2328-RHELLO-14](#rfc2328-rhello-14) | Each Hello packet causes the neighbor state machine to run with the event HelloReceived. |
| [RFC2328-RHELLO-15](#rfc2328-rhello-15) | If the router is in the neighbor list of the Hello packet, the neighbor state machine runs with the event 2-WayReceived. |
| [RFC2328-RHELLO-16](#rfc2328-rhello-16) | If the router is not in the neighbor list, the neighbor state machine runs with the event 1-WayReceived, and the processing of the packet stops. |
| [RFC2328-RHELLO-17](#rfc2328-rhello-17) | A change of the Router Priority of the neighbor schedules the interface event NeighborChange. |
| [RFC2328-RHELLO-18](#rfc2328-rhello-18) | When the neighbor declares itself Designated Router, declares no Backup Designated Router, and the interface is in state Waiting, the router schedules the interface event BackupSeen. |
| [RFC2328-RHELLO-19](#rfc2328-rhello-19) | Otherwise, when the neighbor starts or stops declaring itself Designated Router, the router schedules the interface event NeighborChange. |
| [RFC2328-RHELLO-20](#rfc2328-rhello-20) | When the neighbor declares itself Backup Designated Router and the interface is in state Waiting, the router schedules the interface event BackupSeen. |
| [RFC2328-RHELLO-21](#rfc2328-rhello-21) | Otherwise, when the neighbor starts or stops declaring itself Backup Designated Router, the router schedules the interface event NeighborChange. |
| [RFC2328-RHELLO-22](#rfc2328-rhello-22) | On an NBMA network, the receipt of a Hello packet may cause the router to send a Hello packet back to the neighbor. |
| [RFC2328-RDD-1](#rfc2328-rdd-1) | The router saves the I, M and MS bits, the Options field and the DD sequence number of an accepted Database Description packet as the last received packet. |
| [RFC2328-RDD-2](#rfc2328-rdd-2) | Two consecutive Database Description packets with identical I, M, MS bits, Options field and DD sequence number make the second one a duplicate. |
| [RFC2328-RDD-3](#rfc2328-rdd-3) | The router rejects a Database Description packet whose Interface MTU is larger than the router can accept without fragmentation. |
| [RFC2328-RDD-4](#rfc2328-rdd-4) | In neighbor state Down the router rejects the Database Description packet. |
| [RFC2328-RDD-5](#rfc2328-rdd-5) | In neighbor state Attempt the router rejects the Database Description packet. |
| [RFC2328-RDD-6](#rfc2328-rdd-6) | In neighbor state Init the neighbor state machine runs with the event 2-WayReceived. |
| [RFC2328-RDD-7](#rfc2328-rdd-7) | If the new state is ExStart, the router continues with the packet as in state ExStart. |
| [RFC2328-RDD-8](#rfc2328-rdd-8) | In neighbor state 2-Way the router ignores the Database Description packet. |
| [RFC2328-RDD-9](#rfc2328-rdd-9) | In state ExStart, a packet that matches one of the two cases below runs the event NegotiationDone, records its Options field in the Neighbor Options field, and is accepted as next in sequence. |
| [RFC2328-RDD-10](#rfc2328-rdd-10) | In state ExStart, the router ignores a packet that matches neither case. |
| [RFC2328-RDD-11](#rfc2328-rdd-11) | If the I, M and MS bits are set, the packet is empty, and the Router ID of the neighbor is larger than the Router ID of the router, the router becomes the slave. |
| [RFC2328-RDD-12](#rfc2328-rdd-12) | The slave sets the master/slave bit to slave and copies the DD sequence number of the master to the neighbor. |
| [RFC2328-RDD-13](#rfc2328-rdd-13) | If the I and MS bits are off, the DD sequence number equals the neighbor DD sequence number and the Router ID of the neighbor is smaller, the router is the master. |
| [RFC2328-RDD-14](#rfc2328-rdd-14) | In state Exchange the master discards a duplicate Database Description packet. |
| [RFC2328-RDD-15](#rfc2328-rdd-15) | In state Exchange the slave retransmits its last Database Description packet when it receives a duplicate. |
| [RFC2328-RDD-16](#rfc2328-rdd-16) | If the MS bit is inconsistent with the master/slave state of the connection, the router generates the event SeqNumberMismatch and stops processing the packet. |
| [RFC2328-RDD-17](#rfc2328-rdd-17) | If the I bit is set in state Exchange, the router generates the event SeqNumberMismatch and stops processing the packet. |
| [RFC2328-RDD-18](#rfc2328-rdd-18) | If the Options field differs from the Neighbor Options field, the router generates the event SeqNumberMismatch and stops processing the packet. |
| [RFC2328-RDD-19](#rfc2328-rdd-19) | The router processes Database Description packets in sequence of the DD sequence numbers. |
| [RFC2328-RDD-20](#rfc2328-rdd-20) | The master expects the next packet to have a DD sequence number equal to the neighbor DD sequence number. |
| [RFC2328-RDD-21](#rfc2328-rdd-21) | The slave expects the next packet to have a DD sequence number one more than the neighbor DD sequence number. |
| [RFC2328-RDD-22](#rfc2328-rdd-22) | The router accepts a packet that is next in sequence and processes its contents. |
| [RFC2328-RDD-23](#rfc2328-rdd-23) | Otherwise, the router generates the event SeqNumberMismatch and stops processing the packet. |
| [RFC2328-RDD-24](#rfc2328-rdd-24) | In states Loading and Full the Options field of a packet matches the Neighbor Options field. |
| [RFC2328-RDD-25](#rfc2328-rdd-25) | In states Loading and Full any packet that is not a duplicate, also one with the I bit set, generates the event SeqNumberMismatch. |
| [RFC2328-RDD-26](#rfc2328-rdd-26) | In states Loading and Full the master discards duplicates. |
| [RFC2328-RDD-27](#rfc2328-rdd-27) | In states Loading and Full the slave responds to a duplicate by repeating its last Database Description packet. |
| [RFC2328-RDD-28](#rfc2328-rdd-28) | For each LSA in an accepted packet, the router checks the LS type. An unknown LS type, or an AS-external-LSA for a neighbor in a stub area, generates the event SeqNumberMismatch and stops the processing. |
| [RFC2328-RDD-29](#rfc2328-rdd-29) | If the router has no instance of the LSA, or its copy is less recent, the router puts the LSA on the Link state request list. |
| [RFC2328-RDD-30](#rfc2328-rdd-30) | The master increments the DD sequence number in the neighbor. |
| [RFC2328-RDD-31](#rfc2328-rdd-31) | The master generates ExchangeDone when it has sent all its packets and the accepted packet has M = 0. |
| [RFC2328-RDD-32](#rfc2328-rdd-32) | Otherwise, the master sends a new Database Description packet to the slave. |
| [RFC2328-RDD-33](#rfc2328-rdd-33) | The slave sets the DD sequence number to the number of the received packet. |
| [RFC2328-RDD-34](#rfc2328-rdd-34) | The slave sends a Database Description packet in reply. |
| [RFC2328-RDD-35](#rfc2328-rdd-35) | The slave generates ExchangeDone when the received packet and its reply both have M = 0. |
| [RFC2328-RDD-36](#rfc2328-rdd-36) | The slave generates ExchangeDone before the master. |
| [RFC2328-RLSR-1](#rfc2328-rlsr-1) | The router accepts a Link State Request packet in neighbor states Exchange, Loading and Full. |
| [RFC2328-RLSR-2](#rfc2328-rlsr-2) | In all other neighbor states the router ignores a Link State Request packet. |
| [RFC2328-RLSR-3](#rfc2328-rlsr-3) | The router copies each requested LSA from its database into Link State Update packets for the neighbor. |
| [RFC2328-RLSR-4](#rfc2328-rlsr-4) | The router does not place these LSAs on the Link state retransmission list of the neighbor. |
| [RFC2328-RLSR-5](#rfc2328-rlsr-5) | If a requested LSA is not in the database, the router generates the neighbor event BadLSReq. |
| [RFC2328-SDD-1](#rfc2328-sdd-1) | The Interface MTU field of a Database Description packet holds the size of the largest IP datagram that the router can send out the interface without fragmentation. |
| [RFC2328-SDD-2](#rfc2328-sdd-2) | The router sets the Interface MTU to 0 in Database Description packets on virtual links. |
| [RFC2328-SDD-3](#rfc2328-sdd-3) | The Options field of a Database Description packet holds the optional capabilities of the router. |
| [RFC2328-SDD-4](#rfc2328-sdd-4) | The router keeps the same optional capabilities during the Database Exchange and the flooding procedures. |
| [RFC2328-SDD-5](#rfc2328-sdd-5) | If the optional capabilities change, the router restarts the Database Exchange by reverting to neighbor state ExStart. |
| [RFC2328-SDD-6](#rfc2328-sdd-6) | The router sets the E-bit if and only if the attached network belongs to a non-stub area. |
| [RFC2328-SDD-7](#rfc2328-sdd-7) | The router sets unrecognized bits of the Options field to zero. |
| [RFC2328-SDD-8](#rfc2328-sdd-8) | In neighbor state ExStart the router sends empty Database Description packets with the I, M and MS bits set. |
| [RFC2328-SDD-9](#rfc2328-sdd-9) | The router retransmits these packets every RxmtInterval seconds. |
| [RFC2328-SDD-10](#rfc2328-sdd-10) | In state Exchange the Database Description packets contain summaries of the link state database of the router. |
| [RFC2328-SDD-11](#rfc2328-sdd-11) | Each LSA of the area database at the time of the transition into Exchange goes to the Database summary list of the neighbor. |
| [RFC2328-SDD-12](#rfc2328-sdd-12) | Each new Database Description packet copies its DD sequence number from the neighbor and describes the current top of the Database summary list. |
| [RFC2328-SDD-13](#rfc2328-sdd-13) | The router removes items from the Database summary list when the previous packet is acknowledged. |
| [RFC2328-SDD-14](#rfc2328-sdd-14) | The master sends a Database Description packet when the slave acknowledges the previous one by echoing the DD sequence number. |
| [RFC2328-SDD-15](#rfc2328-sdd-15) | The master retransmits the previous packet when RxmtInterval seconds pass without an acknowledgment. |
| [RFC2328-SDD-16](#rfc2328-sdd-16) | The slave sends Database Description packets only in response to packets from the master. |
| [RFC2328-SDD-17](#rfc2328-sdd-17) | The slave sends a new packet for a new packet from the master, and resends the previous packet otherwise. |
| [RFC2328-SDD-18](#rfc2328-sdd-18) | In states Loading and Full the slave resends its last Database Description packet in response to duplicates from the master. |
| [RFC2328-SDD-19](#rfc2328-sdd-19) | The slave waits RouterDeadInterval seconds before it frees the last Database Description packet. |
| [RFC2328-SDD-20](#rfc2328-sdd-20) | A Database Description packet from the master after this interval generates the event SeqNumberMismatch. |
| [RFC2328-SLSR-1](#rfc2328-slsr-1) | In neighbor states Exchange and Loading, the router sends the beginning of the Link state request list in a Link State Request packet. |
| [RFC2328-SLSR-2](#rfc2328-slsr-2) | When the neighbor sends the proper Link State Update packets, the router truncates the Link state request list and sends a new Link State Request packet, until the list is empty. |
| [RFC2328-SLSR-3](#rfc2328-slsr-3) | The router packages LSAs that are requested but not received into Link State Request packets and retransmits them every RxmtInterval. |
| [RFC2328-SLSR-4](#rfc2328-slsr-4) | At most one Link State Request packet is outstanding at any one time. |
| [RFC2328-SLSR-5](#rfc2328-slsr-5) | When the Link state request list is empty and the neighbor state is Loading, the router generates the event LoadingDone. |
| [RFC2328-LSA-1](#rfc2328-lsa-1) | Each router originates one or more LSAs. |
| [RFC2328-LSA-2](#rfc2328-lsa-2) | Each LSA begins with a standard header of 20 bytes. |
| [RFC2328-LSA-3](#rfc2328-lsa-3) | The LS type, Link State ID and Advertising Router fields together identify an LSA. |
| [RFC2328-LSA-4](#rfc2328-lsa-4) | A router compares the LS sequence number, LS checksum and LS age to find the more recent instance of an LSA. |
| [RFC2328-LSA-5](#rfc2328-lsa-5) | A reference to a specific LSA instance includes the LS sequence number, LS age and LS checksum. |
| [RFC2328-LSA-6](#rfc2328-lsa-6) | The LS age is an unsigned 16-bit integer in seconds. |
| [RFC2328-LSA-7](#rfc2328-lsa-7) | An LSA gets the LS age 0 when the router originates it. |
| [RFC2328-LSA-8](#rfc2328-lsa-8) | The LS age increases by InfTransDelay on every hop of the flooding procedure. |
| [RFC2328-LSA-9](#rfc2328-lsa-9) | A router ages an LSA while it holds the LSA in the database. |
| [RFC2328-LSA-10](#rfc2328-lsa-10) | The LS age of an LSA never grows past MaxAge. |
| [RFC2328-LSA-11](#rfc2328-lsa-11) | The router does not use an LSA of age MaxAge in the routing table calculation. |
| [RFC2328-LSA-12](#rfc2328-lsa-12) | The router refloods an LSA when its age first reaches MaxAge. |
| [RFC2328-LSA-13](#rfc2328-lsa-13) | The router flushes an LSA of age MaxAge from the database when it is no longer needed for database synchronization. |
| [RFC2328-LSA-14](#rfc2328-lsa-14) | A received instance of age MaxAge is the most recent when sequence number and checksum are the same. |
| [RFC2328-LSA-15](#rfc2328-lsa-15) | When the ages differ by more than MaxAgeDiff, the instance with the smaller age is the most recent. |
| [RFC2328-LSA-16](#rfc2328-lsa-16) | The Options field of the LSA header shows the optional capabilities of the LSA. |
| [RFC2328-LSA-17](#rfc2328-lsa-17) | The specification defines one optional capability in the LSA Options field: the E-bit. |
| [RFC2328-LSA-18](#rfc2328-lsa-18) | A router sets unrecognized bits in the LSA Options field to zero. |
| [RFC2328-LSA-19](#rfc2328-lsa-19) | The E-bit shows the ExternalRoutingCapability. |
| [RFC2328-LSA-20](#rfc2328-lsa-20) | A router sets the E-bit in all LSAs of the backbone and of non-stub areas. |
| [RFC2328-LSA-21](#rfc2328-lsa-21) | A router sets the E-bit in all AS-external-LSAs. |
| [RFC2328-LSA-22](#rfc2328-lsa-22) | A router clears the E-bit in router-LSAs, network-LSAs and summary-LSAs of a stub area. |
| [RFC2328-LSA-23](#rfc2328-lsa-23) | The E-bit is for information only and does not change the routing table calculation. |
| [RFC2328-LSA-24](#rfc2328-lsa-24) | The LS type field sets the format and the function of the LSA. |
| [RFC2328-LSA-25](#rfc2328-lsa-25) | All LSA types except AS-external-LSAs (LS type 5) are flooded in a single area only. |
| [RFC2328-LSA-26](#rfc2328-lsa-26) | AS-external-LSAs are flooded through the whole Autonomous System, except stub areas. |
| [RFC2328-LSA-27](#rfc2328-lsa-27) | LS type 1 is the router-LSA. |
| [RFC2328-LSA-28](#rfc2328-lsa-28) | LS type 2 is the network-LSA. |
| [RFC2328-LSA-29](#rfc2328-lsa-29) | LS type 3 is a summary-LSA for networks and LS type 4 is a summary-LSA for AS boundary routers. |
| [RFC2328-LSA-30](#rfc2328-lsa-30) | LS type 5 is the AS-external-LSA. |
| [RFC2328-LSA-31](#rfc2328-lsa-31) | The Link State ID names the piece of the routing domain that the LSA describes. |
| [RFC2328-LSA-32](#rfc2328-lsa-32) | In a router-LSA the Link State ID is the Router ID of the originating router. |
| [RFC2328-LSA-33](#rfc2328-lsa-33) | In a network-LSA the Link State ID is the IP interface address of the Designated Router. |
| [RFC2328-LSA-34](#rfc2328-lsa-34) | In a type 3 summary-LSA the Link State ID is the IP address of the destination network. |
| [RFC2328-LSA-35](#rfc2328-lsa-35) | In a type 4 summary-LSA the Link State ID is the Router ID of the described AS boundary router. |
| [RFC2328-LSA-36](#rfc2328-lsa-36) | In an AS-external-LSA the Link State ID is the IP address of the destination network. |
| [RFC2328-LSA-37](#rfc2328-lsa-37) | The Link State ID of a type 3 summary-LSA or an AS-external-LSA may also have host bits of the destination set. |
| [RFC2328-LSA-38](#rfc2328-lsa-38) | A router uses the network address itself as the Link State ID whenever it can. |
| [RFC2328-LSA-39](#rfc2328-lsa-39) | For LS type 2, 3 and 5 the router masks the Link State ID with the mask in the LSA body to get the network address. |
| [RFC2328-LSA-40](#rfc2328-lsa-40) | For LS type 1 and 4 the Link State ID is always the Router ID of the described router. |
| [RFC2328-LSA-41](#rfc2328-lsa-41) | An AS-external-LSA for a default route has Link State ID 0.0.0.0. |
| [RFC2328-LSA-42](#rfc2328-lsa-42) | The Advertising Router field holds the OSPF Router ID of the originator. |
| [RFC2328-LSA-43](#rfc2328-lsa-43) | In a router-LSA the Advertising Router equals the Link State ID. |
| [RFC2328-LSA-44](#rfc2328-lsa-44) | The Designated Router of the network originates the network-LSA. |
| [RFC2328-LSA-45](#rfc2328-lsa-45) | Area border routers originate summary-LSAs. |
| [RFC2328-LSA-46](#rfc2328-lsa-46) | AS boundary routers originate AS-external-LSAs. |
| [RFC2328-LSA-47](#rfc2328-lsa-47) | The LS sequence number is a signed 32-bit integer. |
| [RFC2328-LSA-48](#rfc2328-lsa-48) | The larger sequence number, compared as signed integers, is the more recent LSA. |
| [RFC2328-LSA-49](#rfc2328-lsa-49) | The sequence number 0x80000000 is reserved and is not used. |
| [RFC2328-LSA-50](#rfc2328-lsa-50) | The smallest sequence number is 0x80000001, called InitialSequenceNumber. |
| [RFC2328-LSA-51](#rfc2328-lsa-51) | A router uses InitialSequenceNumber the first time it originates any LSA. |
| [RFC2328-LSA-52](#rfc2328-lsa-52) | The router increments the sequence number each time it originates a new instance of the LSA. |
| [RFC2328-LSA-53](#rfc2328-lsa-53) | Before the sequence number passes MaxSequenceNumber, the router flushes the current instance by premature aging and reflooding. |
| [RFC2328-LSA-54](#rfc2328-lsa-54) | After all adjacent neighbors acknowledge the flush, the router originates a new instance with InitialSequenceNumber. |
| [RFC2328-LSA-55](#rfc2328-lsa-55) | The router may promote the sequence number of its own LSA when it receives a more recent instance. |
| [RFC2328-LSA-56](#rfc2328-lsa-56) | The LS checksum covers the whole LSA except the LS age field. |
| [RFC2328-LSA-57](#rfc2328-lsa-57) | The LS checksum is the Fletcher checksum of ISO connectionless datagrams. |
| [RFC2328-LSA-58](#rfc2328-lsa-58) | The checksum covers the LSA length minus the 2 bytes of the LS age field. |
| [RFC2328-LSA-59](#rfc2328-lsa-59) | The LS checksum field cannot be zero. |
| [RFC2328-LSA-60](#rfc2328-lsa-60) | A received LSA with LS checksum zero is a checksum failure. |
| [RFC2328-LSA-61](#rfc2328-lsa-61) | The calculation of the checksum is not optional. |
| [RFC2328-LSA-62](#rfc2328-lsa-62) | The router checks the LS checksum when it receives an LSA and at times during the aging of the database. |
| [RFC2328-LSA-63](#rfc2328-lsa-63) | When the sequence numbers are equal, the instance with the larger LS checksum is the most recent. |
| [RFC2328-LSDB-1](#rfc2328-lsdb-1) | A router has a separate link state database for each area it belongs to. |
| [RFC2328-LSDB-2](#rfc2328-lsdb-2) | All routers in the same area have identical link state databases for the area. |
| [RFC2328-LSDB-3](#rfc2328-lsdb-3) | The router handles the database of each area separately, and calculates the shortest paths per area. |
| [RFC2328-LSDB-4](#rfc2328-lsdb-4) | The router floods components of the area database in the area only. |
| [RFC2328-LSDB-5](#rfc2328-lsdb-5) | When an adjacency of Area A comes up, the routers synchronize only the database of Area A. |
| [RFC2328-LSDB-6](#rfc2328-lsdb-6) | The area database holds router-LSAs, network-LSAs and summary-LSAs. |
| [RFC2328-LSDB-7](#rfc2328-lsdb-7) | The databases of non-stub areas also hold AS-external-LSAs. |
| [RFC2328-LSDB-8](#rfc2328-lsdb-8) | The router can find an LSA in the area database by LS type, Link State ID and Advertising Router. |
| [RFC2328-LSDB-9](#rfc2328-lsdb-9) | The database holds a single instance, the most up to date, of each LSA. |
| [RFC2328-LSDB-10](#rfc2328-lsdb-10) | The router uses the database lookup during flooding and during the routing table calculation. |
| [RFC2328-LSDB-11](#rfc2328-lsdb-11) | The router can tell from the database whether it originated an LSA and with which sequence number. |
| [RFC2328-LSDB-12](#rfc2328-lsdb-12) | The router adds an LSA to the database when it receives it by flooding or originates it. |
| [RFC2328-LSDB-13](#rfc2328-lsdb-13) | The router deletes an LSA when a newer instance overwrites it, when it originates a newer instance, or when the LSA ages out. |
| [RFC2328-LSDB-14](#rfc2328-lsdb-14) | A router that deletes an LSA also removes it from all link state retransmission lists of its neighbors. |
| [RFC2328-ORIG-1](#rfc2328-orig-1) | Each router originates a router-LSA into each area. |
| [RFC2328-ORIG-2](#rfc2328-orig-2) | A Designated Router originates network-LSAs for the networks it serves. |
| [RFC2328-ORIG-3](#rfc2328-orig-3) | An area border router originates a single summary-LSA for each known inter-area destination. |
| [RFC2328-ORIG-4](#rfc2328-orig-4) | An AS boundary router originates a single AS-external-LSA for each known external destination. |
| [RFC2328-ORIG-5](#rfc2328-orig-5) | The router advertises destinations one at a time, so a route change floods without the other routes. |
| [RFC2328-ORIG-6](#rfc2328-orig-6) | A single Link State Update packet can carry many LSAs. |
| [RFC2328-ORIG-7](#rfc2328-orig-7) | A new instance of an LSA has a larger sequence number, LS age 0 and a calculated checksum. |
| [RFC2328-ORIG-8](#rfc2328-orig-8) | The router adds the new instance to the link state database and floods it out of the appropriate interfaces. |
| [RFC2328-ORIG-9](#rfc2328-orig-9) | Ten events cause the router to originate a new instance of an LSA. |
| [RFC2328-ORIG-10](#rfc2328-orig-10) | When the LS age of a self-originated LSA reaches LSRefreshTime, the router originates a new instance with the same contents. |
| [RFC2328-ORIG-11](#rfc2328-orig-11) | The router does not refresh an LSA that describes only unreachable destinations. It flushes the LSA. |
| [RFC2328-ORIG-12](#rfc2328-orig-12) | When the content that an LSA describes changes, the router originates a new LSA. |
| [RFC2328-ORIG-13](#rfc2328-orig-13) | The router does not originate two instances of the same LSA within MinLSInterval. |
| [RFC2328-ORIG-14](#rfc2328-orig-14) | The router may delay the next instance by up to MinLSInterval. |
| [RFC2328-ORIG-15](#rfc2328-orig-15) | A change event causes a new origination if and only if the new LSA content differs. |
| [RFC2328-ORIG-16](#rfc2328-orig-16) | Event 2: a change of interface state can cause a new router-LSA. |
| [RFC2328-ORIG-17](#rfc2328-orig-17) | Event 3: when the Designated Router of an attached network changes, the router originates a new router-LSA. |
| [RFC2328-ORIG-18](#rfc2328-orig-18) | Event 3: a router that becomes the Designated Router originates a network-LSA. |
| [RFC2328-ORIG-19](#rfc2328-orig-19) | Event 3: a router that stops being the Designated Router flushes its network-LSA. |
| [RFC2328-ORIG-20](#rfc2328-orig-20) | Event 4: when a neighbor changes to or from the FULL state, the router may originate a new router-LSA. |
| [RFC2328-ORIG-21](#rfc2328-orig-21) | Event 4: the Designated Router also originates a new network-LSA when a neighbor changes to or from FULL. |
| [RFC2328-ORIG-22](#rfc2328-orig-22) | Event 5: when an intra-area route changes, an area border router may originate a summary-LSA in each attached area. |
| [RFC2328-ORIG-23](#rfc2328-orig-23) | Event 6: when an inter-area route changes, an area border router may originate a summary-LSA in each attached area. |
| [RFC2328-ORIG-24](#rfc2328-orig-24) | Event 6: the router never originates a summary-LSA for an inter-area route into the backbone. |
| [RFC2328-ORIG-25](#rfc2328-orig-25) | Event 7: a router newly attached to an area originates summary-LSAs for all pertinent intra-area and inter-area routes. |
| [RFC2328-ORIG-26](#rfc2328-orig-26) | Event 8: when a virtual link changes state, the router may originate a new router-LSA into the Transit area and into the backbone. |
| [RFC2328-ORIG-27](#rfc2328-orig-27) | Event 9: when an external route changes, an AS boundary router originates a new AS-external-LSA. |
| [RFC2328-ORIG-28](#rfc2328-orig-28) | Event 10: a router that stops being an AS boundary router flushes all AS-external-LSAs that it originated. |
| [RFC2328-ORIG-29](#rfc2328-orig-29) | The router can flush these AS-external-LSAs by premature aging. |
| [RFC2328-RLSA-1](#rfc2328-rlsa-1) | A router originates one router-LSA for each area that it belongs to. |
| [RFC2328-RLSA-2](#rfc2328-rlsa-2) | The router-LSA describes the states of the links of the router to the area. |
| [RFC2328-RLSA-3](#rfc2328-rlsa-3) | The router floods the router-LSA throughout its area and no further. |
| [RFC2328-RLSA-4](#rfc2328-rlsa-4) | The first 20 bytes of a router-LSA are the generic LSA header. |
| [RFC2328-RLSA-5](#rfc2328-rlsa-5) | Router-LSAs have LS type 1. |
| [RFC2328-RLSA-6](#rfc2328-rlsa-6) | A router shows that it is an area border router or an AS boundary router with bit B and bit E. |
| [RFC2328-RLSA-7](#rfc2328-rlsa-7) | A router sets bit B when it is actively attached to two or more areas. |
| [RFC2328-RLSA-8](#rfc2328-rlsa-8) | A router never sets bit E in a router-LSA of a stub area. |
| [RFC2328-RLSA-9](#rfc2328-rlsa-9) | A router sets bit V in its router-LSA for Area A if and only if it ends a fully adjacent virtual link with Transit area A. |
| [RFC2328-RLSA-10](#rfc2328-rlsa-10) | The router-LSA describes the working links of the router to the area. |
| [RFC2328-RLSA-11](#rfc2328-rlsa-11) | Each link in the router-LSA has a type and a Link ID. |
| [RFC2328-RLSA-12](#rfc2328-rlsa-12) | For link type 1 (point-to-point link) the Link ID is the Router ID of the neighbor. |
| [RFC2328-RLSA-13](#rfc2328-rlsa-13) | For link type 2 (link to transit network) the Link ID is the interface address of the Designated Router. |
| [RFC2328-RLSA-14](#rfc2328-rlsa-14) | For link type 3 (link to stub network) the Link ID is the IP network number. |
| [RFC2328-RLSA-15](#rfc2328-rlsa-15) | For link type 4 (virtual link) the Link ID is the Router ID of the neighbor. |
| [RFC2328-RLSA-16](#rfc2328-rlsa-16) | Each link has a Link Data field of 32 bits. |
| [RFC2328-RLSA-17](#rfc2328-rlsa-17) | For links to transit networks, numbered point-to-point links and virtual links, the Link Data is the IP interface address of the router. |
| [RFC2328-RLSA-18](#rfc2328-rlsa-18) | For links to stub networks, the Link Data is the address mask of the stub network. |
| [RFC2328-RLSA-19](#rfc2328-rlsa-19) | For an unnumbered point-to-point link, the Link Data is the MIB-II ifIndex of the interface. |
| [RFC2328-RLSA-20](#rfc2328-rlsa-20) | Each link has an output cost, which the administrator can configure. |
| [RFC2328-RLSA-21](#rfc2328-rlsa-21) | Except for stub network links, the output cost of a link is never zero. |
| [RFC2328-RLSA-22](#rfc2328-rlsa-22) | To build a router-LSA for Area A, the router examines each interface in turn. |
| [RFC2328-RLSA-23](#rfc2328-rlsa-23) | The router adds no link for an interface whose network is not in Area A. |
| [RFC2328-RLSA-24](#rfc2328-rlsa-24) | The router adds no link for an interface in state Down. |
| [RFC2328-RLSA-25](#rfc2328-rlsa-25) | For an interface in state Loopback, the router adds a Type 3 link, unless the interface is an unnumbered point-to-point interface. |
| [RFC2328-RLSA-26](#rfc2328-rlsa-26) | The Loopback link has the interface address as Link ID, mask 0xffffffff as Link Data and cost 0. |
| [RFC2328-RLSA-27](#rfc2328-rlsa-27) | For other interface states, the link descriptions depend on the OSPF interface type. |
| [RFC2328-RLSA-28](#rfc2328-rlsa-28) | After all interfaces, the router adds host links for the attached hosts of Area A. |
| [RFC2328-RLSA-29](#rfc2328-rlsa-29) | A host route is a Type 3 link with the host address as Link ID, mask 0xffffffff as Link Data and the configured host cost. |
| [RFC2328-RLSA-30](#rfc2328-rlsa-30) | For a point-to-point interface the router adds one or more link descriptions. |
| [RFC2328-RLSA-31](#rfc2328-rlsa-31) | If the neighboring router is fully adjacent, the router adds a Type 1 link. |
| [RFC2328-RLSA-32](#rfc2328-rlsa-32) | The Link ID of the Type 1 link is the Router ID of the neighbor. |
| [RFC2328-RLSA-33](#rfc2328-rlsa-33) | For a numbered point-to-point network the Link Data is the IP interface address. |
| [RFC2328-RLSA-34](#rfc2328-rlsa-34) | For an unnumbered point-to-point network the Link Data is the MIB-II ifIndex. |
| [RFC2328-RLSA-35](#rfc2328-rlsa-35) | The cost of the Type 1 link is the output cost of the interface. |
| [RFC2328-RLSA-36](#rfc2328-rlsa-36) | While the interface is in state Point-to-Point, the router adds a Type 3 link whatever the neighbor state. |
| [RFC2328-RLSA-37](#rfc2328-rlsa-37) | Option 1: the Type 3 link has the neighbor IP address as Link ID, mask 0xffffffff as Link Data and the output cost. |
| [RFC2328-RLSA-38](#rfc2328-rlsa-38) | Option 2: the Type 3 link has the subnet address as Link ID, the subnet mask as Link Data and the output cost. |
| [RFC2328-RLSA-39](#rfc2328-rlsa-39) | For an operational broadcast or NBMA interface the router adds a single link description. |
| [RFC2328-RLSA-40](#rfc2328-rlsa-40) | In state Waiting the router adds a Type 3 link with the network number, the network mask and the output cost. |
| [RFC2328-RLSA-41](#rfc2328-rlsa-41) | When a Designated Router exists, a router fully adjacent to it, or a Designated Router fully adjacent to another router, adds one Type 2 link. |
| [RFC2328-RLSA-42](#rfc2328-rlsa-42) | Otherwise the router adds a link as in state Waiting. |
| [RFC2328-RLSA-43](#rfc2328-rlsa-43) | The router adds a link for a virtual link only when the virtual neighbor is fully adjacent. |
| [RFC2328-RLSA-44](#rfc2328-rlsa-44) | The virtual link description is a Type 4 link with the virtual neighbor Router ID, the interface address and the calculated cost. |
| [RFC2328-RLSA-45](#rfc2328-rlsa-45) | For an operational Point-to-MultiPoint interface the router adds one or more link descriptions. |
| [RFC2328-RLSA-46](#rfc2328-rlsa-46) | The router adds a single Type 3 link with its own interface address as Link ID, mask 0xffffffff as Link Data and cost 0. |
| [RFC2328-RLSA-47](#rfc2328-rlsa-47) | For each fully adjacent neighbor the router adds a Type 1 link with the neighbor Router ID, the interface address and the output cost. |
| [RFC2328-NLSA-1](#rfc2328-nlsa-1) | A network-LSA exists for every transit broadcast or NBMA network. |
| [RFC2328-NLSA-2](#rfc2328-nlsa-2) | The network-LSA describes all routers that attach to the network. |
| [RFC2328-NLSA-3](#rfc2328-nlsa-3) | The Designated Router of the network originates the network-LSA. |
| [RFC2328-NLSA-4](#rfc2328-nlsa-4) | The Designated Router originates the network-LSA only if it is fully adjacent to at least one other router. |
| [RFC2328-NLSA-5](#rfc2328-nlsa-5) | The router floods the network-LSA in the area of the transit network and no further. |
| [RFC2328-NLSA-6](#rfc2328-nlsa-6) | The network-LSA lists the routers fully adjacent to the Designated Router, each by its OSPF Router ID. |
| [RFC2328-NLSA-7](#rfc2328-nlsa-7) | The Designated Router includes itself in the list. |
| [RFC2328-NLSA-8](#rfc2328-nlsa-8) | The Link State ID of a network-LSA is the IP interface address of the Designated Router. |
| [RFC2328-NLSA-9](#rfc2328-nlsa-9) | The Link State ID masked by the network mask in the LSA gives the network IP address. |
| [RFC2328-NLSA-10](#rfc2328-nlsa-10) | A router that stops being the Designated Router flushes the network-LSA it originated. |
| [RFC2328-NLSA-11](#rfc2328-nlsa-11) | A former network-LSA of a router is no longer used in the routing table calculation. |
| [RFC2328-NLSA-12](#rfc2328-nlsa-12) | The router flushes the network-LSA by setting its age to MaxAge and reflooding it. |
| [RFC2328-NLSA-13](#rfc2328-nlsa-13) | After a Router ID change, the router flushes network-LSAs that carry its previous Router ID. |
| [RFC2328-NLSA-14](#rfc2328-nlsa-14) | The router finds such network-LSAs by Link State ID equal to one of its interface addresses and a different Advertising Router. |
| [RFC2328-FLOOD-1](#rfc2328-flood-1) | A Link State Update packet carries several LSAs, and the router floods each LSA one hop further. |
| [RFC2328-FLOOD-2](#rfc2328-flood-2) | The router acknowledges each LSA separately. |
| [RFC2328-FLOOD-3](#rfc2328-flood-3) | The router carries acknowledgments in Link State Acknowledgment packets. |
| [RFC2328-FLOOD-4](#rfc2328-flood-4) | The router can group many acknowledgments in one Link State Acknowledgment packet. |
| [RFC2328-FLOOD-5](#rfc2328-flood-5) | The router drops a Link State Update packet from a neighbor in a state lower than Exchange. |
| [RFC2328-FLOOD-6](#rfc2328-flood-6) | The router finds the area of an LSA from the header of the Link State Update packet. |
| [RFC2328-FLOOD-7](#rfc2328-flood-7) | Step 1: the router discards an LSA with an invalid LS checksum. |
| [RFC2328-FLOOD-8](#rfc2328-flood-8) | Step 2: the router discards an LSA with an unknown LS type. |
| [RFC2328-FLOOD-9](#rfc2328-flood-9) | Step 3: the router discards an AS-external-LSA that arrives in a stub area. |
| [RFC2328-FLOOD-10](#rfc2328-flood-10) | Step 4: the router acknowledges a MaxAge LSA that it does not hold, when no neighbor is in Exchange or Loading. |
| [RFC2328-FLOOD-11](#rfc2328-flood-11) | Step 4: the router then discards that MaxAge LSA. |
| [RFC2328-FLOOD-12](#rfc2328-flood-12) | Step 5: the router starts the receipt steps when it has no copy or when the received LSA is more recent. |
| [RFC2328-FLOOD-13](#rfc2328-flood-13) | Step 5a: the router discards a new LSA that arrives less than MinLSArrival seconds after the install of the copy, without acknowledgment. |
| [RFC2328-FLOOD-14](#rfc2328-flood-14) | Step 5b: the router immediately floods the new LSA out some interfaces. |
| [RFC2328-FLOOD-15](#rfc2328-flood-15) | The router can flood the LSA back out the receiving interface, and it notes this for the acknowledgment process. |
| [RFC2328-FLOOD-16](#rfc2328-flood-16) | Step 5c: the router removes the old database copy from all retransmission lists. |
| [RFC2328-FLOOD-17](#rfc2328-flood-17) | Step 5d: the router installs the new LSA in the database in place of the copy. |
| [RFC2328-FLOOD-18](#rfc2328-flood-18) | The router timestamps the new LSA with the time of receipt. |
| [RFC2328-FLOOD-19](#rfc2328-flood-19) | The flooding procedure cannot overwrite a new LSA until MinLSArrival seconds pass. |
| [RFC2328-FLOOD-20](#rfc2328-flood-20) | Step 5e: the router can acknowledge the LSA on the receiving interface. |
| [RFC2328-FLOOD-21](#rfc2328-flood-21) | Step 5f: the router takes special action for a self-originated LSA. |
| [RFC2328-FLOOD-22](#rfc2328-flood-22) | Step 6: the router restarts the Database Exchange when the LSA is on the Link state request list. |
| [RFC2328-FLOOD-23](#rfc2328-flood-23) | Step 7: for the same instance, the router does two steps. |
| [RFC2328-FLOOD-24](#rfc2328-flood-24) | Step 7a: the router treats a received duplicate as an implied acknowledgment. |
| [RFC2328-FLOOD-25](#rfc2328-flood-25) | The router notes an implied acknowledgment for the acknowledgment process. |
| [RFC2328-FLOOD-26](#rfc2328-flood-26) | Step 7b: the router can acknowledge the duplicate on the receiving interface. |
| [RFC2328-FLOOD-27](#rfc2328-flood-27) | Step 8: the router discards a received LSA, without acknowledgment, when the copy is MaxAge with the maximum sequence number. |
| [RFC2328-FLOOD-28](#rfc2328-flood-28) | Step 8: the router sends its database copy back to the neighbor when the received LSA is older. |
| [RFC2328-FLOOD-29](#rfc2328-flood-29) | The router sends this Link State Update packet directly to the neighbor. |
| [RFC2328-FLOOD-30](#rfc2328-flood-30) | The router does not put the database copy on the retransmission list, and it does not acknowledge the older LSA. |
| [RFC2328-FLOOD-31](#rfc2328-flood-31) | The router decides which LSA is more recent whenever it has two instances. |
| [RFC2328-FLOOD-32](#rfc2328-flood-32) | The router makes the same comparison during the Database Exchange. |
| [RFC2328-FLOOD-33](#rfc2328-flood-33) | An LSA is identified by LS type, Link State ID and Advertising Router. |
| [RFC2328-FLOOD-34](#rfc2328-flood-34) | The instance with the newer LS sequence number is more recent. |
| [RFC2328-FLOOD-35](#rfc2328-flood-35) | With equal sequence numbers, the instance with the larger LS checksum is more recent. |
| [RFC2328-FLOOD-36](#rfc2328-flood-36) | With equal sequence numbers and checksums, the instance of LS age MaxAge is more recent. |
| [RFC2328-FLOOD-37](#rfc2328-flood-37) | With equal sequence numbers and checksums, an LS age that is smaller by more than MaxAgeDiff is more recent. |
| [RFC2328-FLOOD-38](#rfc2328-flood-38) | Otherwise the two instances are identical. |
| [RFC2328-FLOOD-39](#rfc2328-flood-39) | The router compares the contents of a new LSA with the old instance before it recalculates the routing table. |
| [RFC2328-FLOOD-40](#rfc2328-flood-40) | A changed Options field is a difference in contents. |
| [RFC2328-FLOOD-41](#rfc2328-flood-41) | An instance with LS age MaxAge, when the other has not, is a difference in contents. |
| [RFC2328-FLOOD-42](#rfc2328-flood-42) | A changed length field in the LSA header is a difference in contents. |
| [RFC2328-FLOOD-43](#rfc2328-flood-43) | A changed LSA body is a difference in contents, and a changed sequence number or checksum is not. |
| [RFC2328-FLOOD-44](#rfc2328-flood-44) | A changed Router-LSA or Network-LSA recalculates the entire routing table. |
| [RFC2328-FLOOD-45](#rfc2328-flood-45) | A changed Summary-LSA recalculates the best route to its destination. |
| [RFC2328-FLOOD-46](#rfc2328-flood-46) | A changed Summary-LSA for an AS boundary router can need a new check of all AS-external-LSAs. |
| [RFC2328-FLOOD-47](#rfc2328-flood-47) | A changed AS-external-LSA recalculates the best route to its destination. |
| [RFC2328-FLOOD-48](#rfc2328-flood-48) | The router removes the old instance of an LSA from the database when it installs the new one. |
| [RFC2328-FLOOD-49](#rfc2328-flood-49) | The router removes the old instance from all retransmission lists. |
| [RFC2328-FLOOD-50](#rfc2328-flood-50) | The router floods a new and more recent LSA out some set of interfaces. |
| [RFC2328-FLOOD-51](#rfc2328-flood-51) | Section 13.3 is the whole flooding procedure for an LSA that the router originates itself. |
| [RFC2328-FLOOD-52](#rfc2328-flood-52) | An AS-external-LSA goes out all interfaces except virtual links and stub area interfaces. |
| [RFC2328-FLOOD-53](#rfc2328-flood-53) | Any other LSA goes out the interfaces that attach to its area. |
| [RFC2328-FLOOD-54](#rfc2328-flood-54) | If the area is the backbone, the eligible interfaces include all virtual links. |
| [RFC2328-FLOOD-55](#rfc2328-flood-55) | The databases stay synchronized over all adjacencies of the eligible interfaces. |
| [RFC2328-FLOOD-56](#rfc2328-flood-56) | The procedure may skip the flood on an interface, but the LSA still goes on each retransmission list. |
| [RFC2328-FLOOD-57](#rfc2328-flood-57) | For each eligible interface, the router examines each neighbor to decide whether it must receive the LSA. |
| [RFC2328-FLOOD-58](#rfc2328-flood-58) | Step 1a: a neighbor in a state lower than Exchange does not take part in flooding. |
| [RFC2328-FLOOD-59](#rfc2328-flood-59) | Step 1b: for a neighbor in Exchange or Loading, the router checks the Link state request list. |
| [RFC2328-FLOOD-60](#rfc2328-flood-60) | If the new LSA is less recent than the request list entry, the router examines the next neighbor. |
| [RFC2328-FLOOD-61](#rfc2328-flood-61) | If the new LSA is the same instance, the router deletes it from the request list and examines the next neighbor. |
| [RFC2328-FLOOD-62](#rfc2328-flood-62) | If the new LSA is more recent, the router deletes the LSA from the request list and goes on. |
| [RFC2328-FLOOD-63](#rfc2328-flood-63) | Step 1c: the router does not send the LSA back to the neighbor that sent it. |
| [RFC2328-FLOOD-64](#rfc2328-flood-64) | Step 1d: the router adds the LSA to the retransmission list of the adjacency. |
| [RFC2328-FLOOD-65](#rfc2328-flood-65) | Step 2: the router does not flood the LSA out an interface if no retransmission list got the LSA. |
| [RFC2328-FLOOD-66](#rfc2328-flood-66) | Step 3: the router does not flood an LSA back to the interface it came from, if the Designated Router or Backup Designated Router sent it. |
| [RFC2328-FLOOD-67](#rfc2328-flood-67) | Step 4: a Backup Designated Router does not flood an LSA back to the interface it came from. |
| [RFC2328-FLOOD-68](#rfc2328-flood-68) | Step 5: the router otherwise floods the LSA out the interface in a Link State Update packet. |
| [RFC2328-FLOOD-69](#rfc2328-flood-69) | The router adds InfTransDelay to the LS age of the LSA in the outgoing packet, up to MaxAge. |
| [RFC2328-FLOOD-70](#rfc2328-flood-70) | The value of InfTransDelay is greater than zero. |
| [RFC2328-FLOOD-71](#rfc2328-flood-71) | On broadcast networks, the router multicasts the Link State Update packets. |
| [RFC2328-FLOOD-72](#rfc2328-flood-72) | In interface state DR or Backup, the destination address is AllSPFRouters. |
| [RFC2328-FLOOD-73](#rfc2328-flood-73) | In other interface states, the destination address is AllDRouters. |
| [RFC2328-FLOOD-74](#rfc2328-flood-74) | On non-broadcast networks, the router sends separate unicast Link State Update packets to each adjacent neighbor. |
| [RFC2328-SELF-1](#rfc2328-self-1) | The router detects a self-originated LSA by its Advertising Router. |
| [RFC2328-SELF-2](#rfc2328-self-2) | The router detects a self-originated network-LSA by its Link State ID. |
| [RFC2328-SELF-3](#rfc2328-self-3) | If the received self-originated LSA is newer than the last instance that the router originated, the router takes special action. |
| [RFC2328-SELF-4](#rfc2328-self-4) | In most cases, the router originates a new instance with a sequence number one past the received one. |
| [RFC2328-SELF-5](#rfc2328-self-5) | The router flushes a summary-LSA or AS-external-LSA for which it has no route. |
| [RFC2328-SELF-6](#rfc2328-self-6) | The router flushes a network-LSA for a network where it is no longer the Designated Router. |
| [RFC2328-SELF-7](#rfc2328-self-7) | The router flushes a network-LSA with its interface address as Link State ID and another Advertising Router. |
| [RFC2328-LSACK-1](#rfc2328-lsack-1) | The router acknowledges each newly received LSA. |
| [RFC2328-LSACK-2](#rfc2328-lsack-2) | The router usually acknowledges with Link State Acknowledgment packets, and can acknowledge implicitly with Link State Update packets. |
| [RFC2328-LSACK-3](#rfc2328-lsack-3) | The router can group many acknowledgments in one packet. |
| [RFC2328-LSACK-4](#rfc2328-lsack-4) | The router sends the acknowledgment packet back out the interface that received the LSAs. |
| [RFC2328-LSACK-5](#rfc2328-lsack-5) | The router sends an acknowledgment delayed on an interval timer, or directly to a neighbor. |
| [RFC2328-LSACK-6](#rfc2328-lsack-6) | The fixed interval between delayed acknowledgments is shorter than RxmtInterval. |
| [RFC2328-LSACK-7](#rfc2328-lsack-7) | The router sends a direct acknowledgment in response to a duplicate LSA. |
| [RFC2328-LSACK-8](#rfc2328-lsack-8) | The router sends a direct acknowledgment immediately. |
| [RFC2328-LSACK-9](#rfc2328-lsack-9) | On multi-access networks, the router sends direct acknowledgments to the IP address of the neighbor. |
| [RFC2328-LSACK-10](#rfc2328-lsack-10) | Backup state and other states behave differently. |
| [RFC2328-LSACK-11](#rfc2328-lsack-11) | Table 19, row 1: no acknowledgment for an LSA that was flooded back out the receiving interface. |
| [RFC2328-LSACK-12](#rfc2328-lsack-12) | Table 19, row 2: an LSA that is more recent and not flooded back gets a delayed acknowledgment; in state Backup only if it came from the Designated Router. |
| [RFC2328-LSACK-13](#rfc2328-lsack-13) | Table 19, row 3: a duplicate that was an implied acknowledgment gets a delayed acknowledgment in state Backup if from the Designated Router, and none in other states. |
| [RFC2328-LSACK-14](#rfc2328-lsack-14) | Table 19, row 4: a duplicate that was not an implied acknowledgment gets a direct acknowledgment. |
| [RFC2328-LSACK-15](#rfc2328-lsack-15) | Table 19, row 5: a MaxAge LSA that the router does not hold gets a direct acknowledgment. |
| [RFC2328-LSACK-16](#rfc2328-lsack-16) | The router delivers delayed acknowledgments to all adjacent routers of the interface. |
| [RFC2328-LSACK-17](#rfc2328-lsack-17) | On broadcast networks, the router multicasts delayed acknowledgments. |
| [RFC2328-LSACK-18](#rfc2328-lsack-18) | The destination is AllSPFRouters in interface state DR or Backup, and AllDRouters in other states. |
| [RFC2328-LSACK-19](#rfc2328-lsack-19) | On non-broadcast networks, the router sends delayed acknowledgments as unicasts over each adjacency. |
| [RFC2328-RXMT-1](#rfc2328-rxmt-1) | The router places each LSA flooded out an adjacency on the retransmission list of the adjacency. |
| [RFC2328-RXMT-2](#rfc2328-rxmt-2) | The router retransmits these LSAs until they are acknowledged. |
| [RFC2328-RXMT-3](#rfc2328-rxmt-3) | The time between retransmissions is the RxmtInterval of the interface. |
| [RFC2328-RXMT-4](#rfc2328-rxmt-4) | Several retransmitted LSAs can fit in one Link State Update packet. |
| [RFC2328-RXMT-5](#rfc2328-rxmt-5) | A retransmission packet carries only as many LSAs as fit in one packet. |
| [RFC2328-RXMT-6](#rfc2328-rxmt-6) | The router can send the next packet of retransmissions after an acknowledgment or at the next timer firing. |
| [RFC2328-RXMT-7](#rfc2328-rxmt-7) | Retransmissions go directly to the neighbor, to its IP address on multi-access networks. |
| [RFC2328-RXMT-8](#rfc2328-rxmt-8) | The router adds InfTransDelay to the LS age of each retransmitted LSA, up to MaxAge. |
| [RFC2328-RXMT-9](#rfc2328-rxmt-9) | Retransmissions can continue until the Hello Protocol destroys the adjacency. |
| [RFC2328-RXMT-10](#rfc2328-rxmt-10) | When the adjacency is destroyed, the router clears the retransmission list. |
| [RFC2328-RACK-1](#rfc2328-rack-1) | The router discards a Link State Acknowledgment packet from a neighbor in a state lower than Exchange. |
| [RFC2328-RACK-2](#rfc2328-rack-2) | If the acknowledged LSA is not on the retransmission list of the neighbor, the router examines the next acknowledgment. |
| [RFC2328-RACK-3](#rfc2328-rack-3) | If the acknowledgment is for the same instance as on the list, the router removes the item from the list. |
| [RFC2328-RACK-4](#rfc2328-rack-4) | Otherwise the router logs the questionable acknowledgment and examines the next one. |
| [RFC2328-SPF-1](#rfc2328-spf-1) | The router reads the LSAs of the link state databases through the lookup function of Section 12.2. |
| [RFC2328-SPF-2](#rfc2328-spf-2) | The router does not use an LSA with LS age MaxAge in the routing table calculation. |
| [RFC2328-SPF-3](#rfc2328-spf-3) | The router builds the routing table again from scratch and keeps the old table to find the changes. |
| [RFC2328-SPF-4](#rfc2328-spf-4) | The router calculates the intra-area routes by building a shortest-path tree for each attached area. |
| [RFC2328-SPF-5](#rfc2328-spf-5) | The router calculates all routing table entries with destination type "area border router" in the intra-area step. |
| [RFC2328-SPF-6](#rfc2328-spf-6) | The router builds the tree first from the links between routers and transit networks, then adds the stub networks. |
| [RFC2328-SPF-7](#rfc2328-spf-7) | The router calculates the TransitCapability of the area during the shortest-path tree calculation, for use in step 4. |
| [RFC2328-SPF-8](#rfc2328-spf-8) | The router calculates the inter-area routes from summary-LSAs. |
| [RFC2328-SPF-9](#rfc2328-spf-9) | An area border router examines only backbone summary-LSAs for the inter-area routes. |
| [RFC2328-SPF-10](#rfc2328-spf-10) | An area border router with a transit area examines the summary-LSAs of the transit area for better paths. |
| [RFC2328-SPF-11](#rfc2328-spf-11) | The router calculates the routes to external destinations from AS-external-LSAs, using the AS boundary router locations from steps 2 to 4. |
| [RFC2328-SPF-12](#rfc2328-spf-12) | A change of a routing table entry makes the router take further actions, for example the origination of new summary-LSAs. |
| [RFC2328-SPF-13](#rfc2328-spf-13) | The router calculates the shortest-path tree of an area with itself as the root, in two stages. |
| [RFC2328-SPF-14](#rfc2328-spf-14) | A vertex ID is a 32-bit number. A router vertex has the Router ID of the router as ID. A network vertex has the IP address of the Designated Router of the network. |
| [RFC2328-SPF-15](#rfc2328-spf-15) | A transit vertex has an associated LSA, and the Link State ID of that LSA equals the vertex ID. |
| [RFC2328-SPF-16](#rfc2328-spf-16) | A vertex has a list of next hops. Equal-cost paths give several next hops, each with an outgoing interface. |
| [RFC2328-SPF-17](#rfc2328-spf-17) | A vertex has a distance from the root, which is the sum of the link state costs along the path. The shorter path has the smaller cost. |
| [RFC2328-SPF-18](#rfc2328-spf-18) | In stage 1, the router moves the closest candidate vertex into the tree and removes it from the candidate list. It stops when the candidate list is empty. |
| [RFC2328-SPF-19](#rfc2328-spf-19) | Step 1 of stage 1: the router clears the candidate list and initializes the tree to the root only. |
| [RFC2328-SPF-20](#rfc2328-spf-20) | Step 1 of stage 1: the router sets the TransitCapability of the area to FALSE. |
| [RFC2328-SPF-21](#rfc2328-spf-21) | Step 2 of stage 1: the router looks up the LSA of the vertex V that it added last in the database of the area. |
| [RFC2328-SPF-22](#rfc2328-spf-22) | Step 2 of stage 1: if the LSA of V is a router-LSA with bit V set, the router sets the TransitCapability of the area to TRUE. |
| [RFC2328-SPF-23](#rfc2328-spf-23) | Step 2 of stage 1: the router examines each link described by the LSA of V; the link gives the cost to an adjacent vertex W. |
| [RFC2328-SPF-24](#rfc2328-spf-24) | Step 2a: the router skips a link to a stub network. Stage 2 handles it. |
| [RFC2328-SPF-25](#rfc2328-spf-25) | Step 2b: the router skips a link when the LSA of W does not exist, has LS age MaxAge, or has no link back to V. |
| [RFC2328-SPF-26](#rfc2328-spf-26) | Step 2c: the router skips a link to a vertex W that is already in the tree. |
| [RFC2328-SPF-27](#rfc2328-spf-27) | Step 2d: the router calculates the cost D as the cost of the shortest path to V plus the advertised cost of the link from V to W. |
| [RFC2328-SPF-28](#rfc2328-spf-28) | Step 2d: if D is greater than the value of W on the candidate list, the router examines the next link. |
| [RFC2328-SPF-29](#rfc2328-spf-29) | Step 2d: if D equals the value of W on the candidate list, the router adds the next hops of the new link to the next hops of W. |
| [RFC2328-SPF-30](#rfc2328-spf-30) | Step 2d: if D is less than the value of W, or W is not on the candidate list, the router sets the distance of W to D and sets its next hops from the new link. |
| [RFC2328-SPF-31](#rfc2328-spf-31) | Step 3: when the candidate list is empty, stage 1 ends. |
| [RFC2328-SPF-32](#rfc2328-spf-32) | Step 3: otherwise, the router adds the candidate vertex that is closest to the root to the tree and removes it from the candidate list. |
| [RFC2328-SPF-33](#rfc2328-spf-33) | Step 3: when several vertices are equally close to the root, the router chooses network vertices before router vertices. |
| [RFC2328-SPF-34](#rfc2328-spf-34) | Step 4: for each routing table entry that it modifies, the router sets the area to Area A, the path type to intra-area, and the cost to the calculated distance. |
| [RFC2328-SPF-35](#rfc2328-spf-35) | Step 4: when the new vertex is an area border router or an AS boundary router, the router adds an entry with destination type "router" and copies the Options field of the router-LSA into it. |
| [RFC2328-SPF-36](#rfc2328-spf-36) | Step 4: when the new vertex is the endpoint of a virtual link that uses Area A as transit area, the router declares the virtual link up. |
| [RFC2328-SPF-37](#rfc2328-spf-37) | Step 4: for such a virtual link, the router sets the IP address of the virtual interface to the address of the outgoing interface, and the IP address of the virtual neighbor to the interface address of Router X that points back to the root. |
| [RFC2328-SPF-38](#rfc2328-spf-38) | Step 4: for a new transit network vertex, the router uses the network number, the Link State ID masked with the subnet mask of the network-LSA, as the Destination ID. |
| [RFC2328-SPF-39](#rfc2328-spf-39) | Step 4: when an intra-area route to the network exists, the router overwrites the entry only if the new path is just as short and the Link State Origin has a smaller Link State ID than the new LSA. |
| [RFC2328-SPF-40](#rfc2328-spf-40) | Step 4: when no entry exists for the network, the router adds one and sets its Link State Origin to the LSA of the new vertex. |
| [RFC2328-SPF-41](#rfc2328-spf-41) | Step 5: the router returns to step 2 and repeats. |
| [RFC2328-SPF-42](#rfc2328-spf-42) | Stage 2: the router examines all router vertices again and discards the unreachable ones. |
| [RFC2328-SPF-43](#rfc2328-spf-43) | Stage 2: for each reachable router vertex V, the router examines each stub network link of its router-LSA. |
| [RFC2328-SPF-44](#rfc2328-spf-44) | Stage 2 step 1: the router calculates the distance D of the stub network as the distance to V plus the advertised cost of the stub link. A larger D than the current cost ends the check of that link. |
| [RFC2328-SPF-45](#rfc2328-spf-45) | Stage 2 step 2: when D equals the current cost, the router adds the new next hops to the entry. |
| [RFC2328-SPF-46](#rfc2328-spf-46) | Stage 2 step 2: when D equals the current cost and the Link State Origin is a router-LSA with a smaller Link State ID than the Router ID of V, the router resets the Link State Origin to the router-LSA of V. |
| [RFC2328-SPF-47](#rfc2328-spf-47) | Stage 2 step 2: when D is smaller than the current cost, the router sets the cost to D, replaces the next hops, and sets the Link State Origin to the router-LSA of V. |
| [RFC2328-SPF-48](#rfc2328-spf-48) | Stage 2: for each entry that it adds or modifies, the router sets the area to Area A and the path type to intra-area. |
| [RFC2328-SPF-49](#rfc2328-spf-49) | Stage 2 ends when the list of reachable router-LSAs is empty, and all intra-area routes of Area A are then known. |
| [RFC2328-SPF-50](#rfc2328-spf-50) | A router may use another algorithm than the two-stage method, but it must produce an identical tree. |
| [RFC2328-SPF-51](#rfc2328-spf-51) | Links between transit vertices must be bidirectional to enter the tree. |
| [RFC2328-SPF-52](#rfc2328-spf-52) | A next hop consists of the outgoing interface and the IP address of the next hop router, if any. |
| [RFC2328-SPF-53](#rfc2328-spf-53) | The router starts the next hop calculation each time it finds a shorter path to the destination, in stage 1 or in stage 2. |
| [RFC2328-SPF-54](#rfc2328-spf-54) | The routing table entry of the destination always has the next hops of the absolute shortest paths at the end of the calculation. |
| [RFC2328-SPF-55](#rfc2328-spf-55) | The input of the next hop calculation is the destination and its parent. The parent is always a router or a transit network. |
| [RFC2328-SPF-56](#rfc2328-spf-56) | When at least one router lies between the destination and the root, the destination inherits the next hops of its parent. |
| [RFC2328-SPF-57](#rfc2328-spf-57) | When the parent is the root, the outgoing interface is the OSPF interface that connects to the destination network or router. |
| [RFC2328-SPF-58](#rfc2328-spf-58) | When the destination is a router on a Point-to-MultiPoint network, the next hop addresses come from the links of its router-LSA that point back to the router and have a Link Data field in the network. |
| [RFC2328-SPF-59](#rfc2328-spf-59) | A directly connected network, or a router over a point-to-point interface, needs no next hop IP address. |
| [RFC2328-SPF-60](#rfc2328-spf-60) | For a router that connects over a virtual link, the router defers the next hop until the calculation of Section 16.3. |
| [RFC2328-SPF-61](#rfc2328-spf-61) | When the parent is a network that connects the router directly to the destination router, the next hops come from the links of the destination router-LSA that point back to the parent network. |
| [RFC2328-SPF-62](#rfc2328-spf-62) | The outgoing interface follows from the next hop IP address, or it comes from the parent network. |
| [RFC2328-ENC-1](#rfc2328-enc-1) | OSPF packets have only IP and local data-link headers. |
| [RFC2328-ENC-2](#rfc2328-enc-2) | OSPF defines no fragmentation of its packets and uses IP fragmentation for packets larger than the MTU. |
| [RFC2328-ENC-3](#rfc2328-enc-3) | An OSPF packet can be up to 65,535 bytes long, including the IP header. |
| [RFC2328-ENC-4](#rfc2328-enc-4) | The router should split large Database Description, Link State Request, Link State Update and Link State Acknowledgment packets, and should avoid IP fragmentation. |
| [RFC2328-ENC-5](#rfc2328-enc-5) | The router should limit the size of OSPF packets on virtual links to 576 bytes, unless it performs Path MTU Discovery. |
| [RFC2328-ENC-6](#rfc2328-enc-6) | The router should never forward the packets that it sends to the OSPF multicast addresses; they travel one hop. |
| [RFC2328-ENC-7](#rfc2328-enc-7) | The router sets the IP TTL of the OSPF multicast packets to 1. |
| [RFC2328-ENC-8](#rfc2328-enc-8) | AllSPFRouters is the IP multicast address 224.0.0.5. |
| [RFC2328-ENC-9](#rfc2328-enc-9) | All routers that run OSPF are prepared to receive packets for 224.0.0.5. |
| [RFC2328-ENC-10](#rfc2328-enc-10) | The router always sends Hello packets to AllSPFRouters. |
| [RFC2328-ENC-11](#rfc2328-enc-11) | The router sends certain protocol packets to AllSPFRouters during flooding. |
| [RFC2328-ENC-12](#rfc2328-enc-12) | AllDRouters is the IP multicast address 224.0.0.6. |
| [RFC2328-ENC-13](#rfc2328-enc-13) | The Designated Router and the Backup Designated Router must be prepared to receive packets for 224.0.0.6. |
| [RFC2328-ENC-14](#rfc2328-enc-14) | The router sends certain protocol packets to AllDRouters during flooding. |
| [RFC2328-ENC-15](#rfc2328-enc-15) | OSPF is IP protocol number 89. |
| [RFC2328-ENC-16](#rfc2328-enc-16) | The router sends all OSPF packets with the TOS value of binary 0000. |
| [RFC2328-ENC-17](#rfc2328-enc-17) | The router sends OSPF packets with IP precedence Internetwork Control. |
| [RFC2328-ENC-18](#rfc2328-enc-18) | The router gives OSPF packets precedence over regular IP data traffic, in sending and in receiving. |
| [RFC2328-OPT-1](#rfc2328-opt-1) | The Options field is present in Hello packets, Database Description packets and all LSAs. |
| [RFC2328-OPT-2](#rfc2328-opt-2) | The router clears unrecognized bits of the Options field in Hello packets, Database Description packets and originated LSAs. |
| [RFC2328-OPT-3](#rfc2328-opt-3) | The router ignores the capability of unrecognized Options bits in received Hello packets, Database Description packets or LSAs, and processes the packet normally. |
| [RFC2328-OPT-4](#rfc2328-opt-4) | The bits of the Options field are, from the high bit to the low bit: unused, unused, DC, EA, N/P, MC, E, unused. |
| [RFC2328-OPT-5](#rfc2328-opt-5) | The E-bit describes the way AS-external-LSAs are flooded. |
| [RFC2328-OPT-6](#rfc2328-opt-6) | The MC-bit describes whether IP multicast datagrams are forwarded as in the multicast extensions. |
| [RFC2328-OPT-7](#rfc2328-opt-7) | The N/P-bit describes the handling of Type-7 LSAs. |
| [RFC2328-OPT-8](#rfc2328-opt-8) | The EA-bit describes the willingness to receive and forward External-Attributes-LSAs. |
| [RFC2328-OPT-9](#rfc2328-opt-9) | The DC-bit describes the handling of demand circuits. |
| [RFC2328-PKT-1](#rfc2328-pkt-1) | Every OSPF packet starts with a standard header of 24 bytes. |
| [RFC2328-PKT-2](#rfc2328-pkt-2) | The Version # field is one byte and holds 2 in OSPF version 2. |
| [RFC2328-PKT-3](#rfc2328-pkt-3) | The Type field is one byte and holds a value from 1 to 5 that names the packet type. |
| [RFC2328-PKT-4](#rfc2328-pkt-4) | The Packet length field is two bytes and gives the length of the whole packet, header included. |
| [RFC2328-PKT-5](#rfc2328-pkt-5) | The Router ID field is four bytes and holds the Router ID of the router that sends the packet. |
| [RFC2328-PKT-6](#rfc2328-pkt-6) | The Area ID field is 32 bits and names the one area that the packet belongs to. |
| [RFC2328-PKT-7](#rfc2328-pkt-7) | A packet that travels over a virtual link carries the backbone Area ID 0.0.0.0. |
| [RFC2328-PKT-8](#rfc2328-pkt-8) | The Checksum field is 16 bits and holds the standard IP checksum of the packet, without the Authentication field. |
| [RFC2328-PKT-9](#rfc2328-pkt-9) | A packet of odd length is padded with one zero byte for the checksum calculation. |
| [RFC2328-PKT-10](#rfc2328-pkt-10) | The checksum is part of the authentication of the packet, and some authentication types omit the checksum calculation. |
| [RFC2328-PKT-11](#rfc2328-pkt-11) | The AuType field is 16 bits and identifies the authentication procedure of the packet. |
| [RFC2328-PKT-12](#rfc2328-pkt-12) | The Authentication field is 64 bits and holds the data of the authentication scheme. |
| [RFC2328-HELLOF-1](#rfc2328-hellof-1) | A Hello packet is OSPF packet type 1. |
| [RFC2328-HELLOF-2](#rfc2328-hellof-2) | A router sends Hello packets periodically on all interfaces, virtual links included. |
| [RFC2328-HELLOF-3](#rfc2328-hellof-3) | A router multicasts Hello packets on a physical network that has a multicast or broadcast capability. |
| [RFC2328-HELLOF-4](#rfc2328-hellof-4) | All routers on a common network must agree on the network mask, the HelloInterval and the RouterDeadInterval. |
| [RFC2328-HELLOF-5](#rfc2328-hellof-5) | A router puts the network mask, the HelloInterval and the RouterDeadInterval in its Hello packets, so that a difference can stop a neighbor relationship. |
| [RFC2328-HELLOF-6](#rfc2328-hellof-6) | The Network mask field is four bytes and holds the network mask of the sending interface. |
| [RFC2328-HELLOF-7](#rfc2328-hellof-7) | The Options field is one byte and holds the optional capabilities of the sending router. |
| [RFC2328-HELLOF-8](#rfc2328-hellof-8) | The HelloInterval field is two bytes and holds the number of seconds between the Hello packets of the router. |
| [RFC2328-HELLOF-9](#rfc2328-hellof-9) | The Rtr Pri field is one byte and holds the Router Priority of the sending router. |
| [RFC2328-HELLOF-10](#rfc2328-hellof-10) | A router with Router Priority 0 is not eligible to become the Designated Router or the Backup Designated Router. |
| [RFC2328-HELLOF-11](#rfc2328-hellof-11) | The RouterDeadInterval field is four bytes and holds the number of seconds before the router declares a silent router down. |
| [RFC2328-HELLOF-12](#rfc2328-hellof-12) | The Designated Router field is four bytes and holds the interface address of the Designated Router, in the view of the sender. |
| [RFC2328-HELLOF-13](#rfc2328-hellof-13) | The Designated Router field is 0.0.0.0 when the sender sees no Designated Router. |
| [RFC2328-HELLOF-14](#rfc2328-hellof-14) | The Backup Designated Router field is four bytes and holds the interface address of the Backup Designated Router, in the view of the sender. |
| [RFC2328-HELLOF-15](#rfc2328-hellof-15) | The Backup Designated Router field is 0.0.0.0 when the sender sees no Backup Designated Router. |
| [RFC2328-HELLOF-16](#rfc2328-hellof-16) | The Neighbor fields list the Router IDs of each router from which the sender saw a valid Hello packet in the last RouterDeadInterval seconds. |
| [RFC2328-DDF-1](#rfc2328-ddf-1) | A Database Description packet is OSPF packet type 2. |
| [RFC2328-DDF-2](#rfc2328-ddf-2) | Routers exchange Database Description packets while an adjacency is initialized, and the packets describe the link-state database. |
| [RFC2328-DDF-3](#rfc2328-ddf-3) | Several Database Description packets may describe the database. |
| [RFC2328-DDF-4](#rfc2328-ddf-4) | One router is the master and the other is the slave. The master sends the polls and the slave sends the responses. |
| [RFC2328-DDF-5](#rfc2328-ddf-5) | A response is linked to its poll by the DD sequence number of the packets. |
| [RFC2328-DDF-6](#rfc2328-ddf-6) | The Interface MTU field is two bytes and holds the size in bytes of the largest IP datagram that the sending interface can send without fragmentation. |
| [RFC2328-DDF-7](#rfc2328-ddf-7) | The Interface MTU should be 0 in Database Description packets sent over a virtual link. |
| [RFC2328-DDF-8](#rfc2328-ddf-8) | The Options field is one byte and holds the optional capabilities of the sending router. |
| [RFC2328-DDF-9](#rfc2328-ddf-9) | The flags byte holds five zero bits, then the I-bit, the M-bit and the MS-bit. |
| [RFC2328-DDF-10](#rfc2328-ddf-10) | The I-bit is 1 in the first Database Description packet of the sequence. |
| [RFC2328-DDF-11](#rfc2328-ddf-11) | The M-bit is 1 when more Database Description packets follow. |
| [RFC2328-DDF-12](#rfc2328-ddf-12) | The MS-bit is 1 when the sender is the master and 0 when the sender is the slave. |
| [RFC2328-DDF-13](#rfc2328-ddf-13) | The DD sequence number field is four bytes and sequences the Database Description packets. |
| [RFC2328-DDF-14](#rfc2328-ddf-14) | The initial DD sequence number, with the I-bit set, should be unique. |
| [RFC2328-DDF-15](#rfc2328-ddf-15) | The DD sequence number then increments until the router has sent the complete database description. |
| [RFC2328-DDF-16](#rfc2328-ddf-16) | The rest of the packet is a possibly partial list of LSA headers. Each LSA in the database is described by its LSA header. |
| [RFC2328-LSRF-1](#rfc2328-lsrf-1) | A Link State Request packet is OSPF packet type 3. |
| [RFC2328-LSRF-2](#rfc2328-lsrf-2) | A router may need several Link State Request packets to request all out-of-date pieces of the neighbor database. |
| [RFC2328-LSRF-3](#rfc2328-lsrf-3) | A Link State Request packet does not carry the LS sequence number, the LS checksum or the LS age of the requested instance. |
| [RFC2328-LSRF-4](#rfc2328-lsrf-4) | The router may receive instances that are more recent than the instances that it has in mind. |
| [RFC2328-LSRF-5](#rfc2328-lsrf-5) | Each requested LSA is specified by three fields of four bytes: the LS type, the Link State ID and the Advertising Router. |
| [RFC2328-LSRF-6](#rfc2328-lsrf-6) | A request is for the most recent instance of the LSA, whatever that is. |
| [RFC2328-LSUF-1](#rfc2328-lsuf-1) | A Link State Update packet is OSPF packet type 4. |
| [RFC2328-LSUF-2](#rfc2328-lsuf-2) | A Link State Update packet carries a collection of LSAs one hop further from their origin. |
| [RFC2328-LSUF-3](#rfc2328-lsuf-3) | Several LSAs may be in one Link State Update packet. |
| [RFC2328-LSUF-4](#rfc2328-lsuf-4) | A router multicasts Link State Update packets on physical networks that support multicast or broadcast. |
| [RFC2328-LSUF-5](#rfc2328-lsuf-5) | A router sends retransmitted LSAs directly to the neighbor. |
| [RFC2328-LSUF-6](#rfc2328-lsuf-6) | The # LSAs field is four bytes and holds the number of LSAs in the update. |
| [RFC2328-LSUF-7](#rfc2328-lsuf-7) | The body of the packet is a list of LSAs. Each LSA begins with a common header of 20 bytes. |
| [RFC2328-LSAKF-1](#rfc2328-lsakf-1) | A Link State Acknowledgment packet is OSPF packet type 5. |
| [RFC2328-LSAKF-2](#rfc2328-lsakf-2) | A router acknowledges each flooded LSA explicitly, with Link State Acknowledgment packets. |
| [RFC2328-LSAKF-3](#rfc2328-lsakf-3) | One Link State Acknowledgment packet can acknowledge several LSAs. |
| [RFC2328-LSAKF-4](#rfc2328-lsakf-4) | A router sends a Link State Acknowledgment packet to AllSPFRouters, to AllDRouters or as a unicast, by the state of the sending interface and the sender of the Link State Update packet. |
| [RFC2328-LSAKF-5](#rfc2328-lsakf-5) | The body of the packet is a list of LSA headers. |
| [RFC2328-LSAKF-6](#rfc2328-lsakf-6) | Each acknowledged LSA is described by its LSA header, which identifies the LSA and its current instance. |
| [RFC2328-LSAH-1](#rfc2328-lsah-1) | OSPF defines five types of LSAs, and each begins with a standard header of 20 bytes. |
| [RFC2328-LSAH-2](#rfc2328-lsah-2) | Every router originates a router-LSA. |
| [RFC2328-LSAH-3](#rfc2328-lsah-3) | A router that is elected Designated Router originates a network-LSA. |
| [RFC2328-LSAH-4](#rfc2328-lsah-4) | A router may originate other types of LSAs. |
| [RFC2328-LSAH-5](#rfc2328-lsah-5) | All LSAs are flooded throughout the OSPF routing domain, so that all routers have the same collection of LSAs. |
| [RFC2328-LSAH-6](#rfc2328-lsah-6) | Each router builds a shortest path tree with itself as root from the link-state database, and this gives the routing table. |
| [RFC2328-LSAH-7](#rfc2328-lsah-7) | All LSAs begin with a common header of 20 bytes. |
| [RFC2328-LSAH-8](#rfc2328-lsah-8) | The LS type, Link State ID and Advertising Router fields identify an LSA. |
| [RFC2328-LSAH-9](#rfc2328-lsah-9) | The LS age, LS sequence number and LS checksum fields decide which instance of an LSA is more recent. |
| [RFC2328-LSAH-10](#rfc2328-lsah-10) | The LS age field is two bytes and holds the time in seconds since the LSA was originated. |
| [RFC2328-LSAH-11](#rfc2328-lsah-11) | The Options field is one byte and holds the optional capabilities of the described part of the routing domain. |
| [RFC2328-LSAH-12](#rfc2328-lsah-12) | The LS type field is one byte and holds 1 for Router-LSAs, 2 for Network-LSAs, 3 for Summary-LSAs of IP networks, 4 for Summary-LSAs of ASBRs and 5 for AS-external-LSAs. |
| [RFC2328-LSAH-13](#rfc2328-lsah-13) | The Link State ID field is four bytes and identifies the described part of the environment. Its content depends on the LS type. |
| [RFC2328-LSAH-14](#rfc2328-lsah-14) | In a network-LSA the Link State ID is the IP interface address of the Designated Router of the network. |
| [RFC2328-LSAH-15](#rfc2328-lsah-15) | The Advertising Router field is four bytes and holds the Router ID of the router that originated the LSA. |
| [RFC2328-LSAH-16](#rfc2328-lsah-16) | In a network-LSA the Advertising Router is the Router ID of the Designated Router of the network. |
| [RFC2328-LSAH-17](#rfc2328-lsah-17) | The LS sequence number field is four bytes and detects old or duplicate LSAs. Successive instances of an LSA get successive sequence numbers. |
| [RFC2328-LSAH-18](#rfc2328-lsah-18) | The LS checksum field is two bytes and holds the Fletcher checksum of the complete LSA, header included but without the LS age field. |
| [RFC2328-LSAH-19](#rfc2328-lsah-19) | The length field is two bytes and holds the length of the LSA in bytes, header included. |
| [RFC2328-RLSAF-1](#rfc2328-rlsaf-1) | A router-LSA is a Type 1 LSA, and each router in an area originates one. |
| [RFC2328-RLSAF-2](#rfc2328-rlsaf-2) | The router-LSA describes the state and cost of the links of the router to the area. |
| [RFC2328-RLSAF-3](#rfc2328-rlsaf-3) | A router must describe all its links to the area in a single router-LSA. |
| [RFC2328-RLSAF-4](#rfc2328-rlsaf-4) | The Link State ID of a router-LSA is the OSPF Router ID of the router. |
| [RFC2328-RLSAF-5](#rfc2328-rlsaf-5) | A router-LSA is flooded throughout a single area only. |
| [RFC2328-RLSAF-6](#rfc2328-rlsaf-6) | The flags byte of a router-LSA holds five zero bits, then the V, E and B bits, and the next byte is zero. |
| [RFC2328-RLSAF-7](#rfc2328-rlsaf-7) | The V bit is 1 when the router is the endpoint of one or more fully adjacent virtual links that have the described area as transit area. |
| [RFC2328-RLSAF-8](#rfc2328-rlsaf-8) | The E bit is 1 when the router is an AS boundary router. |
| [RFC2328-RLSAF-9](#rfc2328-rlsaf-9) | The B bit is 1 when the router is an area border router. |
| [RFC2328-RLSAF-10](#rfc2328-rlsaf-10) | The # links field is two bytes and holds the number of router links in the LSA. |
| [RFC2328-RLSAF-11](#rfc2328-rlsaf-11) | The # links must count the total collection of router links of the router to the area. |
| [RFC2328-RLSAF-12](#rfc2328-rlsaf-12) | Each router link has a Type that tells the kind of the link: a link to a transit network, to another router or to a stub network. |
| [RFC2328-RLSAF-13](#rfc2328-rlsaf-13) | The Type field of a link is one byte: 1 for a point-to-point connection to another router, 2 for a connection to a transit network, 3 for a connection to a stub network and 4 for a virtual link. |
| [RFC2328-RLSAF-14](#rfc2328-rlsaf-14) | A host route is a link to a stub network with the network mask 0xffffffff. |
| [RFC2328-RLSAF-15](#rfc2328-rlsaf-15) | The Link ID field is four bytes and its value depends on the Type of the link. |
| [RFC2328-RLSAF-16](#rfc2328-rlsaf-16) | When a link connects to an object that also originates an LSA, the Link ID equals the Link State ID of the neighboring LSA. |
| [RFC2328-RLSAF-17](#rfc2328-rlsaf-17) | The Link ID is the Router ID of the neighboring router for Type 1 and Type 4, the IP address of the Designated Router for Type 2 and the IP network or subnet number for Type 3. |
| [RFC2328-RLSAF-18](#rfc2328-rlsaf-18) | The Link Data field is 32 bits and holds the network mask for a link to a stub network and the interface address for other links. |
| [RFC2328-RLSAF-19](#rfc2328-rlsaf-19) | For a link to a stub network, the Link Data is the network mask. |
| [RFC2328-RLSAF-20](#rfc2328-rlsaf-20) | For an unnumbered point-to-point connection, the Link Data is the MIB-II ifIndex value of the interface. |
| [RFC2328-RLSAF-21](#rfc2328-rlsaf-21) | For the other link types, the Link Data is the IP address of the router interface. |
| [RFC2328-RLSAF-22](#rfc2328-rlsaf-22) | The # TOS field is one byte and counts the TOS metrics of the link, not counting the required link metric. |
| [RFC2328-RLSAF-23](#rfc2328-rlsaf-23) | The # TOS field is 0 when the link has no additional TOS metrics. |
| [RFC2328-RLSAF-24](#rfc2328-rlsaf-24) | The metric field is two bytes and holds the cost of using the router link. |
| [RFC2328-RLSAF-25](#rfc2328-rlsaf-25) | A router-LSA may carry additional TOS-specific information for a link, for backward compatibility. |
| [RFC2328-RLSAF-26](#rfc2328-rlsaf-26) | Each TOS entry is a TOS byte, a zero byte and a TOS metric of two bytes. |
| [RFC2328-RLSAF-27](#rfc2328-rlsaf-27) | The TOS field holds the IP Type of Service that the metric refers to. |
| [RFC2328-RLSAF-28](#rfc2328-rlsaf-28) | The TOS metric field holds the TOS-specific metric. |
| [RFC2328-NLSAF-1](#rfc2328-nlsaf-1) | A network-LSA is a Type 2 LSA. |
| [RFC2328-NLSAF-2](#rfc2328-nlsaf-2) | A network-LSA is originated for each broadcast and NBMA network in the area that supports two or more routers. |
| [RFC2328-NLSAF-3](#rfc2328-nlsaf-3) | The Designated Router of the network originates the network-LSA. |
| [RFC2328-NLSAF-4](#rfc2328-nlsaf-4) | The network-LSA describes all routers attached to the network, the Designated Router included. |
| [RFC2328-NLSAF-5](#rfc2328-nlsaf-5) | The Link State ID of a network-LSA is the IP interface address of the Designated Router. |
| [RFC2328-NLSAF-6](#rfc2328-nlsaf-6) | A network-LSA has no metric fields, because the distance from the network to all attached routers is zero. |
| [RFC2328-NLSAF-7](#rfc2328-nlsaf-7) | The Network Mask field is four bytes and holds the IP address mask of the network. |
| [RFC2328-NLSAF-8](#rfc2328-nlsaf-8) | The Attached Router fields list the Router IDs of the routers attached to the network. |
| [RFC2328-NLSAF-9](#rfc2328-nlsaf-9) | Only the routers that are fully adjacent to the Designated Router are listed. |
| [RFC2328-NLSAF-10](#rfc2328-nlsaf-10) | The Designated Router includes itself in the list. |
| [RFC2328-NLSAF-11](#rfc2328-nlsaf-11) | The number of attached routers is found from the length field of the LSA header. |

## STRUCT: Protocol data structures

### RFC2328-STRUCT-1

**The Router ID is a 32-bit number that identifies the router in the AS.**

> "    Router ID
>         A 32-bit number that uniquely identifies this router in the AS." — §5, `rfc2328.txt:2338-2339`

- Strength: description. Class: encoding.
- Check idea: Read the Router ID field of packets from one router. It is 32 bits wide, and no other router in the AS uses the same value.

### RFC2328-STRUCT-2

**The router restarts its OSPF software before a changed Router ID takes effect.**

> "        router's OSPF Router ID is changed, the router's OSPF software
>         should be restarted before the new Router ID takes effect.  In
>         this case the router should flush its self-originated LSAs from" — §5, `rfc2328.txt:2342-2344`

- Strength: should. Class: internal.
- Check idea: Change the Router ID of a router. Observe that the new value does not appear in packets until the router restarts.

### RFC2328-STRUCT-3

**The router flushes its self-originated LSAs before it restarts with a new Router ID.**

> "        this case the router should flush its self-originated LSAs from
>         the routing domain (see Section 14.1) before restarting, or they
>         will persist for up to MaxAge minutes." — §5, `rfc2328.txt:2344-2346`

- Strength: should. Class: end-to-end.
- Check idea: Change the Router ID and restart the router. Observe that the old LSAs reach MaxAge and leave the other routers.

### RFC2328-STRUCT-4

**Each area to which the router connects has its own area data structure.**

> "        Each one of the areas to which the router is connected has its
>         own data structure.  This data structure describes the working
>         of the basic OSPF algorithm.  Remember that each area runs a
>         separate copy of the basic OSPF algorithm." — §5, `rfc2328.txt:2356-2359`

- Strength: description. Class: internal.
- Check idea: Connect a router to two areas. Observe that it keeps a separate link state database and a separate shortest-path tree for each area.

### RFC2328-STRUCT-5

**A router with configured virtual links is an area border router.**

> "        In order to have configured virtual links, the router itself
>         must be an area border router.  Virtual links are identified by" — §5, `rfc2328.txt:2367-2368`

- Strength: must. Class: internal.
- Check idea: Configure a virtual link on a router that has only one area. Observe that the router does not bring up the virtual link.

### RFC2328-STRUCT-6

**A virtual link is identified by the Router ID of the other endpoint.**

> "        must be an area border router.  Virtual links are identified by
>         the Router ID of the other endpoint -- which is another area
>         border router.  These two endpoint routers must be attached to a" — §5, `rfc2328.txt:2368-2370`

- Strength: description. Class: internal.
- Check idea: Configure two virtual links to different routers. Observe that the router handles each as a separate link, named by the Router ID of the other end.

### RFC2328-STRUCT-7

**The two endpoints of a virtual link attach to a common Transit area.**

> "        border router.  These two endpoint routers must be attached to a
>         common area, called the virtual link's Transit area.  Virtual" — §5, `rfc2328.txt:2370-2371`

- Strength: must. Class: internal.
- Check idea: Configure a virtual link between two area border routers with no common area. Observe that the virtual link does not come up.

### RFC2328-STRUCT-8

**A virtual link is part of the backbone and acts like an unnumbered point-to-point network.**

> "        common area, called the virtual link's Transit area.  Virtual
>         links are part of the backbone, and behave as if they were
>         unnumbered point-to-point networks between the two routers.  A" — §5, `rfc2328.txt:2371-2373`

- Strength: description. Class: end-to-end.
- Check idea: Bring up a virtual link. Observe that the router lists it as a backbone interface and that no network-LSA exists for it.

### RFC2328-STRUCT-9

**A virtual link uses the intra-area routing of its Transit area to forward packets.**

> "        unnumbered point-to-point networks between the two routers.  A
>         virtual link uses the intra-area routing of its Transit area to
>         forward packets.  Virtual links are brought up and down through" — §5, `rfc2328.txt:2373-2375`

- Strength: description. Class: end-to-end.
- Check idea: Send an OSPF packet over a virtual link. Observe that it follows the intra-area path of the Transit area.

### RFC2328-STRUCT-10

**The shortest-path trees of the Transit area bring a virtual link up and down.**

> "        forward packets.  Virtual links are brought up and down through
>         the building of the shortest-path trees for the Transit area." — §5, `rfc2328.txt:2375-2376`

- Strength: description. Class: internal.
- Check idea: Break the intra-area path of the Transit area. Observe that the virtual link goes down at the next tree build.

### RFC2328-STRUCT-11

**A router with external routes is an AS boundary router and advertises them in AS-external-LSAs.**

> "        with configured metric). Any router having these external routes
>         is called an AS boundary router.  These routes are advertised by
>         the router into the OSPF routing domain via AS-external-LSAs." — §5, `rfc2328.txt:2384-2386`

- Strength: description. Class: end-to-end.
- Check idea: Give a router an external route. Observe that it originates an AS-external-LSA for the route.

### RFC2328-STRUCT-12

**Some AS-external-LSAs in the database of an AS boundary router are self-originated.**

> "        external to the Autonomous System.  Note that, if the router is
>         itself an AS boundary router, some of these AS-external-LSAs
>         have been self-originated." — §5, `rfc2328.txt:2391-2393`

- Strength: description. Class: internal.
- Check idea: Look at the AS-external-LSAs in the database of an AS boundary router. Observe that the ones for its own external routes carry its Router ID as the Advertising Router.

### RFC2328-STRUCT-13

**Each routing table entry is indexed by a destination and holds the cost and a set of paths.**

> "        Derived from the link-state database.  Each entry in the routing
>         table is indexed by a destination, and contains the
>         destination's cost and a set of paths to use in forwarding
>         packets to the destination. A path is described by its type and
>         next hop.  For more information, see Section 11." — §5, `rfc2328.txt:2406-2410`

- Strength: description. Class: end-to-end.
- Check idea: Compute routes for one destination. Observe that the table holds the cost and the paths, each with a type and a next hop.

## AREA: The area data structure

### RFC2328-AREA-1

**Each area keeps its own link state database.**

> "    basic OSPF routing algorithm. Each area maintains its own link-state" — §6, `rfc2328.txt:2424`

- Strength: description. Class: internal.
- Check idea: Connect a router to two areas. Observe that LSAs of one area do not appear in the database of the other area.

### RFC2328-AREA-2

**A network, an interface and an adjacency each belong to a single area.**

> "    database. A network belongs to a single area, and a router interface
>     connects to a single area. Each router adjacency also belongs to a
>     single area." — §6, `rfc2328.txt:2425-2427`

- Strength: description. Class: internal.
- Check idea: Look at the interfaces and adjacencies of a router in two areas. Observe that each one carries exactly one Area ID.

### RFC2328-AREA-3

**The area database holds the router-LSAs, network-LSAs and summary-LSAs of the area routers.**

> "    The area link-state database consists of the collection of router-
>     LSAs, network-LSAs and summary-LSAs that have originated from the
>     area's routers.  This information is flooded throughout a single" — §6, `rfc2328.txt:2432-2434`

- Strength: description. Class: internal.
- Check idea: Look at the database of one area. Observe that it holds these three LSA types from the area routers.

### RFC2328-AREA-4

**The router floods these LSAs throughout a single area only.**

> "    area's routers.  This information is flooded throughout a single
>     area only.  The list of AS-external-LSAs (see Section 5) is also" — §6, `rfc2328.txt:2434-2435`

- Strength: description. Class: end-to-end.
- Check idea: Originate a router-LSA in one area. Observe that no Link State Update packet sends it into another area.

### RFC2328-AREA-5

**The list of AS-external-LSAs is part of the database of each area.**

> "    area only.  The list of AS-external-LSAs (see Section 5) is also
>     considered to be part of each area's link-state database." — §6, `rfc2328.txt:2435-2436`

- Strength: description. Class: internal.
- Check idea: Look at the database of each non-stub area. Observe that it holds the same AS-external-LSAs.

### RFC2328-AREA-6

**The Area ID is a 32-bit number.**

> "    Area ID
>         A 32-bit number identifying the area. The Area ID of 0.0.0.0 is" — §6, `rfc2328.txt:2438-2439`

- Strength: description. Class: encoding.
- Check idea: Read the Area ID field of a packet. Observe that it is 32 bits wide.

### RFC2328-AREA-7

**The Area ID 0.0.0.0 is reserved for the backbone.**

> "        A 32-bit number identifying the area. The Area ID of 0.0.0.0 is
>         reserved for the backbone." — §6, `rfc2328.txt:2439-2440`

- Strength: description. Class: wire.
- Check idea: Send packets from an interface in the backbone. Observe that the Area ID is 0.0.0.0. Observe that no other area uses this value.

### RFC2328-AREA-8

**An area address range is an address and mask pair with a status of Advertise or DoNotAdvertise.**

> "        In order to aggregate routing information at area boundaries,
>         area address ranges can be employed. Each address range is
>         specified by an [address,mask] pair and a status indication of
>         either Advertise or DoNotAdvertise (see Section 12.4.3)." — §6, `rfc2328.txt:2443-2446`

- Strength: description. Class: internal.
- Check idea: Configure an address range with each status. Observe the summary-LSAs of the area border router for each status.

### RFC2328-AREA-9

**A router interface belongs to one and only one area.**

> "        This router's interfaces connecting to the area.  A router
>         interface belongs to one and only one area (or the backbone)." — §6, `rfc2328.txt:2488-2489`

- Strength: description. Class: internal.
- Check idea: Look at the interfaces of an area border router. Observe that each one has one Area ID.

### RFC2328-AREA-10

**The backbone interface list includes all virtual links.**

> "        For the backbone area this list includes all the virtual links." — §6, `rfc2328.txt:2490`

- Strength: description. Class: internal.
- Check idea: Configure a virtual link. Observe that the router treats it as an interface of the backbone.

### RFC2328-AREA-11

**A virtual link is identified by the Router ID of its other endpoint.**

> "        A virtual link is identified by the Router ID of its other
>         endpoint; its cost is the cost of the shortest intra-area path" — §6, `rfc2328.txt:2491-2492`

- Strength: description. Class: internal.
- Check idea: Configure a virtual link. Observe that the neighbor of the link has the Router ID of the other endpoint.

### RFC2328-AREA-12

**The cost of a virtual link is the cost of the shortest intra-area path through the Transit area.**

> "        endpoint; its cost is the cost of the shortest intra-area path
>         through the Transit area that exists between the two routers." — §6, `rfc2328.txt:2492-2493`

- Strength: description. Class: end-to-end.
- Check idea: Change the cost of the intra-area path in the Transit area. Observe that the cost of the virtual link in the router-LSA changes with it.

### RFC2328-AREA-13

**Each router in the area generates a router-LSA that describes its interfaces to the area.**

> "    List of router-LSAs
>         A router-LSA is generated by each router in the area.  It
>         describes the state of the router's interfaces to the area." — §6, `rfc2328.txt:2505-2507`

- Strength: description. Class: end-to-end.
- Check idea: Bring up a router in an area. Observe that it originates a router-LSA with one link for each interface to the area.

### RFC2328-AREA-14

**The area holds one network-LSA for each transit broadcast and NBMA network.**

> "        One network-LSA is generated for each transit broadcast and NBMA
>         network in the area.  A network-LSA describes the set of routers
>         currently connected to the network." — §6, `rfc2328.txt:2510-2512`

- Strength: description. Class: end-to-end.
- Check idea: Connect two routers to a broadcast network. Observe one network-LSA for the network, which lists the attached routers.

### RFC2328-AREA-15

**Summary-LSAs come from the area border routers and describe inter-area destinations.**

> "        Summary-LSAs originate from the area's area border routers.
>         They describe routes to destinations internal to the Autonomous
>         System, yet external to the area (i.e., inter-area
>         destinations)." — §6, `rfc2328.txt:2515-2518`

- Strength: description. Class: end-to-end.
- Check idea: Attach an area border router to a second area. Observe that it originates summary-LSAs for destinations of the other area.

### RFC2328-AREA-16

**The shortest-path tree has the router as root and comes from the router-LSAs and network-LSAs.**

> "        The shortest-path tree for the area, with this router itself as
>         root.  Derived from the collected router-LSAs and network-LSAs
>         by the Dijkstra algorithm (see Section 16.1)." — §6, `rfc2328.txt:2521-2523`

- Strength: description. Class: internal.
- Check idea: Build the tree for an area. Observe that the route costs follow the Dijkstra result from the router as root.

### RFC2328-AREA-17

**TransitCapability tells whether the area carries traffic that neither starts nor ends in the area.**

> "        This parameter indicates whether the area can carry data traffic
>         that neither originates nor terminates in the area itself. This
>         parameter is calculated when the area's shortest-path tree is" — §6, `rfc2328.txt:2526-2528`

- Strength: description. Class: internal.
- Check idea: Set up a virtual link through an area. Observe that the area carries traffic between the two ends of the link.

### RFC2328-AREA-18

**TransitCapability is TRUE if and only if a fully adjacent virtual link uses the area as Transit area.**

> "        built (see Section 16.1, where TransitCapability is set to TRUE
>         if and only if there are one or more fully adjacent virtual
>         links using the area as Transit area), and is used as an input" — §6, `rfc2328.txt:2529-2531`

- Strength: description. Class: internal.
- Check idea: Bring a virtual link to the Full state through an area. Observe that the area becomes transit. Take the link down and observe that it stops being transit.

### RFC2328-AREA-19

**ExternalRoutingCapability tells whether the area floods AS-external-LSAs, and it is configurable.**

> "        Whether AS-external-LSAs will be flooded into/throughout the
>         area.  This is a configurable parameter.  If AS-external-LSAs" — §6, `rfc2328.txt:2537-2538`

- Strength: description. Class: end-to-end.
- Check idea: Configure an area with and without external routing. Observe whether AS-external-LSAs enter the area.

### RFC2328-AREA-20

**Routing to external destinations in a stub area uses only a default summary route.**

> "        stub areas, routing to AS external destinations will be based
>         solely on a default summary route.  The backbone cannot be" — §6, `rfc2328.txt:2540-2541`

- Strength: description. Class: end-to-end.
- Check idea: Configure a stub area. Observe that routers in it have a default route and no route to external destinations.

### RFC2328-AREA-21

**The backbone cannot be a stub area.**

> "        solely on a default summary route.  The backbone cannot be
>         configured as a stub area.  Also, virtual links cannot be" — §6, `rfc2328.txt:2541-2542`

- Strength: description. Class: internal.
- Check idea: Configure the backbone as a stub area. Observe that the router refuses it.

### RFC2328-AREA-22

**A virtual link cannot go through a stub area.**

> "        configured as a stub area.  Also, virtual links cannot be
>         configured through stub areas.  For more information, see" — §6, `rfc2328.txt:2542-2543`

- Strength: description. Class: internal.
- Check idea: Configure a virtual link with a stub area as Transit area. Observe that the router refuses it.

### RFC2328-AREA-23

**An area border router advertises a default summary-LSA with the StubDefaultCost into a stub area.**

> "        If the area has been configured as a stub area, and the router
>         itself is an area border router, then the StubDefaultCost
>         indicates the cost of the default summary-LSA that the router
>         should advertise into the area. See Section 12.4.3 for more" — §6, `rfc2328.txt:2556-2559`

- Strength: should. Class: end-to-end.
- Check idea: Configure a stub area with a StubDefaultCost. Observe a default summary-LSA from the area border router with that cost.

## ADJ: Bringing up adjacencies

### RFC2328-ADJ-1

**The router sends Hello packets periodically out all its interfaces.**

> "        communication between neighbors is bidirectional.  Hello packets
>         are sent periodically out all router interfaces.  Bidirectional" — §7.1, `rfc2328.txt:2580-2581`

- Strength: description. Class: wire.
- Check idea: Watch the link of an interface. Observe Hello packets at fixed intervals.

### RFC2328-ADJ-2

**A router shows bidirectional communication when it sees itself in the Hello packet of the neighbor.**

> "        are sent periodically out all router interfaces.  Bidirectional
>         communication is indicated when the router sees itself listed in
>         the neighbor's Hello Packet.  On broadcast and NBMA networks," — §7.1, `rfc2328.txt:2581-2583`

- Strength: description. Class: wire.
- Check idea: Send Hello packets that list the router. Observe that the neighbor state moves to 2-Way. Send Hello packets without the router and observe that it does not.

### RFC2328-ADJ-3

**On broadcast and NBMA networks the Hello Protocol elects a Designated Router.**

> "        the neighbor's Hello Packet.  On broadcast and NBMA networks,
>         the Hello Protocol elects a Designated Router for the network." — §7.1, `rfc2328.txt:2583-2584`

- Strength: description. Class: end-to-end.
- Check idea: Start routers on a broadcast network. Observe that one of them becomes the Designated Router.

### RFC2328-ADJ-4

**On a broadcast network each router multicasts its Hello packets.**

> "        networks and Point-to-MultiPoint networks.  On broadcast
>         networks, each router advertises itself by periodically
>         multicasting Hello Packets.  This allows neighbors to be
>         discovered dynamically.  These Hello Packets contain the" — §7.1, `rfc2328.txt:2587-2590`

- Strength: description. Class: wire.
- Check idea: Watch a broadcast network. Observe that each router sends Hello packets to a multicast address.

### RFC2328-ADJ-5

**The Hello packets hold the view of the router on the Designated Router and the routers seen recently.**

> "        discovered dynamically.  These Hello Packets contain the
>         router's view of the Designated Router's identity, and the list
>         of routers whose Hello Packets have been seen recently." — §7.1, `rfc2328.txt:2590-2592`

- Strength: description. Class: wire.
- Check idea: Read a Hello packet. Observe the Designated Router field and the list of neighbors seen recently.

### RFC2328-ADJ-6

**On an NBMA network a router that can become Designated Router has a list of all other routers.**

> "        for the operation of the Hello Protocol.  Each router that may
>         potentially become Designated Router has a list of all other" — §7.1, `rfc2328.txt:2595-2596` and
> "        routers attached to the network.  A router, having Designated" — §7.1, `rfc2328.txt:2605`

- Strength: description. Class: internal.
- Check idea: Configure the list of routers on an NBMA network. Observe that Hello packets go to those routers.

### RFC2328-ADJ-7

**A router that can be Designated Router sends Hello packets to the other possible Designated Routers when its NBMA interface first works.**

> "        routers attached to the network.  A router, having Designated
>         Router potential, sends Hello Packets to all other potential
>         Designated Routers when its interface to the NBMA network first
>         becomes operational.  This is an attempt to find the Designated" — §7.1, `rfc2328.txt:2605-2608`

- Strength: description. Class: wire.
- Check idea: Bring up an NBMA interface. Observe Hello packets to every other router that can be Designated Router.

### RFC2328-ADJ-8

**A router that becomes Designated Router on an NBMA network sends Hello packets to all other routers.**

> "        Router for the network.  If the router itself is elected
>         Designated Router, it begins sending Hello Packets to all other
>         routers attached to the network." — §7.1, `rfc2328.txt:2609-2611`

- Strength: description. Class: wire.
- Check idea: Elect a router as Designated Router on an NBMA network. Observe that it then sends Hello packets to all routers on the network.

### RFC2328-ADJ-9

**On a Point-to-MultiPoint network the router sends Hello packets to all neighbors it reaches directly.**

> "        On Point-to-MultiPoint networks, a router sends Hello Packets to
>         all neighbors with which it can communicate directly. These" — §7.1, `rfc2328.txt:2613-2614`

- Strength: description. Class: wire.
- Check idea: Watch a Point-to-MultiPoint interface. Observe Hello packets to each neighbor.

### RFC2328-ADJ-10

**A router may find neighbors on a Point-to-MultiPoint network dynamically or by configuration.**

> "        all neighbors with which it can communicate directly. These
>         neighbors may be discovered dynamically through a protocol such
>         as Inverse ARP (see [Ref14]), or they may be configured." — §7.1, `rfc2328.txt:2614-2616`

- Strength: may. Class: internal.
- Check idea: Configure the neighbors on a Point-to-MultiPoint network. Observe that the router sends Hello packets to them.

### RFC2328-ADJ-11

**After it finds a neighbor, ensures bidirectional communication and elects a Designated Router, the router decides whether to form an adjacency.**

> "        After a neighbor has been discovered, bidirectional
>         communication ensured, and (if on a broadcast or NBMA network) a
>         Designated Router elected, a decision is made regarding whether
>         or not an adjacency should be formed with the neighbor (see
>         Section 10.4). If an adjacency is to be formed, the first step" — §7.1, `rfc2328.txt:2618-2622`

- Strength: description. Class: internal.
- Check idea: Bring a neighbor to 2-Way. Observe that the router starts an adjacency or stays in 2-Way, as Section 10.4 says.

### RFC2328-ADJ-12

**If the router forms an adjacency, its first step is to synchronize the link state databases.**

> "        Section 10.4). If an adjacency is to be formed, the first step
>         is to synchronize the neighbors' link-state databases.  This is" — §7.1, `rfc2328.txt:2622-2623`

- Strength: description. Class: wire.
- Check idea: Form an adjacency. Observe that the first packets are Database Description packets.

### RFC2328-ADJ-13

**Only adjacent routers keep their link state databases synchronized.**

> "        routers' link-state databases to stay synchronized.  OSPF
>         simplifies this by requiring only adjacent routers to remain
>         synchronized.  The synchronization process begins as soon as the" — §7.2, `rfc2328.txt:2630-2632`

- Strength: description. Class: end-to-end.
- Check idea: Connect three routers on a broadcast network. Observe that routers that are not adjacent do not exchange Database Description packets.

### RFC2328-ADJ-14

**The synchronization starts as soon as the routers try to bring up the adjacency.**

> "        synchronized.  The synchronization process begins as soon as the
>         routers attempt to bring up the adjacency.  Each router" — §7.2, `rfc2328.txt:2632-2633`

- Strength: description. Class: wire.
- Check idea: Start an adjacency. Observe that Database Description packets begin at once.

### RFC2328-ADJ-15

**Each router describes its database in a sequence of Database Description packets.**

> "        routers attempt to bring up the adjacency.  Each router
>         describes its database by sending a sequence of Database
>         Description packets to its neighbor.  Each Database Description
>         Packet describes a set of LSAs belonging to the router's" — §7.2, `rfc2328.txt:2633-2636`

- Strength: description. Class: wire.
- Check idea: Watch an adjacency come up. Observe that each router sends Database Description packets that list the LSAs of its database.

### RFC2328-ADJ-16

**A router that sees an LSA more recent than its own copy notes that it must request the LSA.**

> "        database.  When the neighbor sees an LSA that is more recent
>         than its own database copy, it makes a note that this newer LSA
>         should be requested." — §7.2, `rfc2328.txt:2637-2639`

- Strength: description. Class: internal.
- Check idea: Send a Database Description packet that lists a newer LSA. Observe that the router later requests that LSA in a Link State Request packet.

### RFC2328-ADJ-17

**The two routers form a master and slave relationship during the exchange.**

> "        the two routers form a master/slave relationship.  Each Database" — §7.2, `rfc2328.txt:2643`

- Strength: description. Class: wire.
- Check idea: Watch the exchange. Observe that one router sets the MS bit and the other does not.

### RFC2328-ADJ-18

**Each Database Description packet has a sequence number.**

> "        the two routers form a master/slave relationship.  Each Database
>         Description Packet has a sequence number.  Database Description" — §7.2, `rfc2328.txt:2643-2644`

- Strength: description. Class: wire.
- Check idea: Read Database Description packets. Observe that each one carries a sequence number.

### RFC2328-ADJ-19

**The slave acknowledges each packet of the master by echoing its sequence number.**

> "        Description Packet has a sequence number.  Database Description
>         Packets sent by the master (polls) are acknowledged by the slave
>         through echoing of the sequence number.  Both polls and their" — §7.2, `rfc2328.txt:2644-2646`

- Strength: description. Class: wire.
- Check idea: Send a Database Description packet from the master. Observe that the slave answers with the same sequence number.

### RFC2328-ADJ-20

**Both polls and responses contain summaries of link state data.**

> "        through echoing of the sequence number.  Both polls and their" — §7.2, `rfc2328.txt:2646` and
> "        responses contain summaries of link state data.  The master is" — §7.2, `rfc2328.txt:2655`

- Strength: description. Class: wire.
- Check idea: Read the packets of both routers. Observe LSA headers in both.

### RFC2328-ADJ-21

**Only the master retransmits Database Description packets.**

> "        responses contain summaries of link state data.  The master is
>         the only one allowed to retransmit Database Description Packets." — §7.2, `rfc2328.txt:2655-2656`

- Strength: description. Class: wire.
- Check idea: Drop a packet in each direction. Observe that only the master sends a packet again.

### RFC2328-ADJ-22

**The master retransmits only at fixed intervals of RxmtInterval.**

> "        the only one allowed to retransmit Database Description Packets.
>         It does so only at fixed intervals, the length of which is the
>         configured per-interface constant RxmtInterval." — §7.2, `rfc2328.txt:2656-2658`

- Strength: description. Class: wire.
- Check idea: Drop the answer of the slave. Observe that the master sends the packet again after RxmtInterval and not earlier.

### RFC2328-ADJ-23

**Each Database Description packet has an M-bit that tells that more packets follow.**

> "        Each Database Description contains an indication that there are
>         more packets to follow --- the M-bit.  The Database Exchange" — §7.2, `rfc2328.txt:2660-2661`

- Strength: description. Class: wire.
- Check idea: Read the packets of a long exchange. Observe the M-bit set in all but the last packet.

### RFC2328-ADJ-24

**The Database Exchange Process ends when a router has received and sent packets with the M-bit off.**

> "        more packets to follow --- the M-bit.  The Database Exchange
>         Process is over when a router has received and sent Database
>         Description Packets with the M-bit off." — §7.2, `rfc2328.txt:2661-2663`

- Strength: description. Class: internal.
- Check idea: Send the last packet with the M-bit off. Observe that the router, which has also sent M-bit off, leaves the exchange.

### RFC2328-ADJ-25

**A router requests the LSAs for which the neighbor has more recent instances in Link State Request packets.**

> "        During and after the Database Exchange Process, each router has
>         a list of those LSAs for which the neighbor has more up-to-date
>         instances.  These LSAs are requested in Link State Request
>         Packets.  Link State Request packets that are not satisfied are" — §7.2, `rfc2328.txt:2665-2668`

- Strength: description. Class: wire.
- Check idea: Let the neighbor list a newer LSA. Observe a Link State Request packet for that LSA.

### RFC2328-ADJ-26

**The router retransmits unsatisfied Link State Request packets every RxmtInterval.**

> "        Packets.  Link State Request packets that are not satisfied are
>         retransmitted at fixed intervals of time RxmtInterval.  When the" — §7.2, `rfc2328.txt:2668-2669`

- Strength: description. Class: wire.
- Check idea: Do not answer a Link State Request packet. Observe that it is sent again after RxmtInterval.

### RFC2328-ADJ-27

**When the exchange is complete and all requests are satisfied, the routers are fully adjacent.**

> "        retransmitted at fixed intervals of time RxmtInterval.  When the
>         Database Description Process has completed and all Link State
>         Requests have been satisfied, the databases are deemed
>         synchronized and the routers are marked fully adjacent.  At this" — §7.2, `rfc2328.txt:2669-2672`

- Strength: description. Class: internal.
- Check idea: Finish an exchange and answer all requests. Observe that the neighbor state is Full.

### RFC2328-ADJ-28

**A fully functional adjacency is advertised in the router-LSAs of the two routers.**

> "        synchronized and the routers are marked fully adjacent.  At this
>         time the adjacency is fully functional and is advertised in the
>         two routers' router-LSAs." — §7.2, `rfc2328.txt:2672-2674`

- Strength: description. Class: end-to-end.
- Check idea: Bring an adjacency to Full. Observe the link in the new router-LSAs of both routers.

### RFC2328-ADJ-29

**The flooding procedure uses the adjacency as soon as the Database Exchange Process starts.**

> "        The adjacency is used by the flooding procedure as soon as the
>         Database Exchange Process begins.  This simplifies database" — §7.2, `rfc2328.txt:2676-2677`

- Strength: description. Class: wire.
- Check idea: Start an exchange and originate a new LSA. Observe that the router floods it to the neighbor before the exchange ends.

### RFC2328-ADJ-30

**Every broadcast and NBMA network has a Designated Router.**

> "        Every broadcast and NBMA network has a Designated Router.  The" — §7.3, `rfc2328.txt:2684`

- Strength: description. Class: internal.
- Check idea: Start routers on a broadcast network. Observe that the network always has a Designated Router.

### RFC2328-ADJ-31

**The Designated Router originates a network-LSA that lists the routers attached to the network, itself included.**

> "        o   The Designated Router originates a network-LSA on behalf of
>             the network.  This LSA lists the set of routers (including
>             the Designated Router itself) currently attached to the" — §7.3, `rfc2328.txt:2688-2690`

- Strength: description. Class: end-to-end.
- Check idea: Elect a Designated Router. Observe a network-LSA that lists the Designated Router and every router that is fully adjacent to it.

### RFC2328-ADJ-32

**The Link State ID of the network-LSA is the IP interface address of the Designated Router.**

> "            network.  The Link State ID for this LSA (see Section
>             12.1.4) is the IP interface address of the Designated
>             Router.  The IP network number can then be obtained by using" — §7.3, `rfc2328.txt:2691-2693`

- Strength: description. Class: wire.
- Check idea: Read the network-LSA. Observe that the Link State ID equals the interface address of the Designated Router.

### RFC2328-ADJ-33

**The IP network number comes from the Link State ID and the network mask.**

> "            Router.  The IP network number can then be obtained by using
>             the network's subnet/network mask." — §7.3, `rfc2328.txt:2693-2694`

- Strength: description. Class: end-to-end.
- Check idea: Read the network-LSA and its mask. Observe that the route installed for the network has the masked address.

### RFC2328-ADJ-34

**The Designated Router becomes adjacent to all other routers on the network.**

> "        o   The Designated Router becomes adjacent to all other routers
>             on the network.  Since the link state databases are" — §7.3, `rfc2328.txt:2705-2706`

- Strength: description. Class: internal.
- Check idea: Add routers to a broadcast network. Observe that each one reaches the Full state with the Designated Router.

### RFC2328-ADJ-35

**The Hello packet of a router has its Router Priority.**

> "        The Designated Router is elected by the Hello Protocol.  A
>         router's Hello Packet contains its Router Priority, which is" — §7.3, `rfc2328.txt:2712-2713`

- Strength: description. Class: wire.
- Check idea: Read a Hello packet. Observe the Router Priority field.

### RFC2328-ADJ-36

**The Router Priority is configurable on each interface.**

> "        router's Hello Packet contains its Router Priority, which is
>         configurable on a per-interface basis.  In general, when a" — §7.3, `rfc2328.txt:2713-2714`

- Strength: description. Class: internal.
- Check idea: Set different priorities on two interfaces. Observe the two values in the Hello packets.

### RFC2328-ADJ-37

**When its interface first works, the router checks whether the network has a Designated Router.**

> "        configurable on a per-interface basis.  In general, when a
>         router's interface to a network first becomes functional, it
>         checks to see whether there is currently a Designated Router for" — §7.3, `rfc2328.txt:2714-2716`

- Strength: description. Class: internal.
- Check idea: Bring up an interface on a network with a Designated Router. Observe the Designated Router field of received Hello packets used.

### RFC2328-ADJ-38

**If a Designated Router exists, the router accepts it whatever its Router Priority.**

> "        checks to see whether there is currently a Designated Router for
>         the network.  If there is, it accepts that Designated Router,
>         regardless of its Router Priority.  (This makes it harder to" — §7.3, `rfc2328.txt:2716-2718`

- Strength: description. Class: end-to-end.
- Check idea: Add a router with a higher priority to a network with a Designated Router. Observe that the Designated Router does not change.

### RFC2328-ADJ-39

**Otherwise the router becomes Designated Router if it has the highest Router Priority.**

> "        Otherwise, the router itself becomes Designated Router if it has
>         the highest Router Priority on the network.  A more detailed" — §7.3, `rfc2328.txt:2721-2722`

- Strength: description. Class: end-to-end.
- Check idea: Start routers with different priorities at the same time. Observe that the router with the highest priority becomes Designated Router.

### RFC2328-ADJ-40

**The Designated Router multicasts its Link State Update packets to AllSPFRouters.**

> "        The Designated Router is the endpoint of many adjacencies.  In
>         order to optimize the flooding procedure on broadcast networks,
>         the Designated Router multicasts its Link State Update Packets
>         to the address AllSPFRouters, rather than sending separate
>         packets over each adjacency." — §7.3, `rfc2328.txt:2726-2730`

- Strength: description. Class: wire.
- Check idea: Make the Designated Router flood an LSA. Observe one Link State Update packet to AllSPFRouters and no copies on each adjacency.

### RFC2328-ADJ-41

**When the Designated Router changes, the network and its attached routers originate new LSAs.**

> "        Designated Router changes, it appears as if the network node on
>         the graph is replaced by an entirely new node.  This will cause
>         the network and all its attached routers to originate new LSAs." — §7.3, `rfc2328.txt:2736-2738`

- Strength: description. Class: end-to-end.
- Check idea: Change the Designated Router. Observe a new network-LSA and new router-LSAs from the attached routers.

### RFC2328-ADJ-42

**The Designated Router should change only infrequently.**

> "        For that reason, the Designated Router should change only
>         infrequently.  Router Priorities should be configured so that" — §7.3, `rfc2328.txt:2742-2743`

- Strength: should. Class: end-to-end.
- Check idea: Add a router with a higher priority and restart a non-DR router. Observe that the Designated Router does not change.

### RFC2328-ADJ-43

**The administrator should set Router Priorities so that the most dependable router becomes Designated Router.**

> "        infrequently.  Router Priorities should be configured so that
>         the most dependable router on a network eventually becomes
>         Designated Router." — §7.3, `rfc2328.txt:2743-2745`

- Strength: should. Class: internal.
- Check idea: Give one router the highest priority. Observe that it becomes Designated Router when the network starts.

### RFC2328-ADJ-44

**Each broadcast and NBMA network has a Backup Designated Router.**

> "        In order to make the transition to a new Designated Router
>         smoother, there is a Backup Designated Router for each broadcast
>         and NBMA network.  The Backup Designated Router is also adjacent" — §7.4, `rfc2328.txt:2757-2759`

- Strength: description. Class: internal.
- Check idea: Start three routers on a broadcast network. Observe a Designated Router and a Backup Designated Router.

### RFC2328-ADJ-45

**The Backup Designated Router is adjacent to all routers on the network.**

> "        and NBMA network.  The Backup Designated Router is also adjacent
>         to all routers on the network, and becomes Designated Router" — §7.4, `rfc2328.txt:2759-2760`

- Strength: description. Class: internal.
- Check idea: Observe the neighbor states on a broadcast network. Observe that the Backup Designated Router is Full with every router.

### RFC2328-ADJ-46

**The Backup Designated Router becomes Designated Router when the Designated Router fails.**

> "        to all routers on the network, and becomes Designated Router
>         when the previous Designated Router fails.  If there were no" — §7.4, `rfc2328.txt:2760-2761`

- Strength: description. Class: end-to-end.
- Check idea: Stop the Designated Router. Observe that the Backup Designated Router becomes Designated Router.

### RFC2328-ADJ-47

**The Backup Designated Router does not generate a network-LSA.**

> "        The Backup Designated Router does not generate a network-LSA for
>         the network.  (If it did, the transition to a new Designated" — §7.4, `rfc2328.txt:2774-2775`

- Strength: description. Class: end-to-end.
- Check idea: Look at the network-LSAs of a network. Observe that only the Designated Router originates one.

### RFC2328-ADJ-48

**The Hello Protocol elects the Backup Designated Router, and each Hello packet names it.**

> "        The Backup Designated Router is also elected by the Hello
>         Protocol.  Each Hello Packet has a field that specifies the
>         Backup Designated Router for the network." — §7.4, `rfc2328.txt:2780-2782`

- Strength: description. Class: wire.
- Check idea: Read a Hello packet. Observe the Backup Designated Router field.

### RFC2328-ADJ-49

**In some steps of flooding the Backup Designated Router plays a passive role.**

> "        In some steps of the flooding procedure, the Backup Designated
>         Router plays a passive role, letting the Designated Router do
>         more of the work.  This cuts down on the amount of local routing
>         traffic.  See Section 13.3 for more information." — §7.4, `rfc2328.txt:2784-2787`

- Strength: description. Class: wire.
- Check idea: Flood an LSA on a broadcast network. Observe that the Backup Designated Router acts only in the steps of Section 13.3.

### RFC2328-ADJ-50

**An adjacency belongs to the network that the two routers have in common.**

> "        An adjacency is bound to the network that the two routers have" — §7.5, `rfc2328.txt:2792`

- Strength: description. Class: internal.
- Check idea: Connect two routers by two networks. Observe that each adjacency names its own network.

### RFC2328-ADJ-51

**Two routers with several common networks may have several adjacencies.**

> "        in common.  If two routers have multiple networks in common,
>         they may have multiple adjacencies between them." — §7.5, `rfc2328.txt:2793-2794`

- Strength: may. Class: internal.
- Check idea: Connect two routers by two networks. Observe two adjacencies.

### RFC2328-ADJ-52

**On point-to-point networks, Point-to-MultiPoint networks and virtual links, routers become adjacent whenever they communicate directly.**

> "        Router is elected for the network.  On physical point-to-point
>         networks, Point-to-MultiPoint networks and virtual links,
>         neighboring routers become adjacent whenever they can
>         communicate directly.  In contrast, on broadcast and NBMA" — §7.5, `rfc2328.txt:2813-2816`

- Strength: description. Class: end-to-end.
- Check idea: Connect two routers by a point-to-point link. Observe that they reach the Full state.

### RFC2328-ADJ-53

**On broadcast and NBMA networks only the Designated Router and the Backup Designated Router become adjacent to all other routers.**

> "        communicate directly.  In contrast, on broadcast and NBMA
>         networks only the Designated Router and the Backup Designated
>         Router become adjacent to all other routers attached to the
>         network." — §7.5, `rfc2328.txt:2816-2819`

- Strength: description. Class: end-to-end.
- Check idea: Connect three or more routers to a broadcast network. Observe that routers that are neither DR nor BDR stay in 2-Way with each other.

## SEND: Sending protocol packets

### RFC2328-SEND-1

**Routing protocol packets get preferential treatment over data packets in sending and receiving.**

> "    protocol packets.  It is very important that the router link-state
>     databases remain synchronized.  For this reason, routing protocol
>     packets should get preferential treatment over ordinary data
>     packets, both in sending and receiving." — §8.1, `rfc2328.txt:2867-2870`

- Strength: should. Class: end-to-end.
- Check idea: Load a router with data packets. Observe that it still sends and receives routing protocol packets on time.

### RFC2328-SEND-2

**Routers send routing protocol packets along adjacencies only, except Hello packets.**

> "    Routing protocol packets are sent along adjacencies only (with the
>     exception of Hello packets, which are used to discover the
>     adjacencies).  This means that all routing protocol packets travel a" — §8.1, `rfc2328.txt:2872-2874`

- Strength: description. Class: wire.
- Check idea: Watch a broadcast network. Observe that only Hello packets go to routers that are not adjacent.

### RFC2328-SEND-3

**All routing protocol packets travel one IP hop, except those on virtual links.**

> "    adjacencies).  This means that all routing protocol packets travel a
>     single IP hop, except those sent over virtual links." — §8.1, `rfc2328.txt:2874-2875`

- Strength: description. Class: wire.
- Check idea: Watch an OSPF packet. Observe that its IP TTL stays at the value used for one hop, except on a virtual link.

### RFC2328-SEND-4

**All routing protocol packets begin with the standard OSPF header.**

> "    All routing protocol packets begin with a standard header.  The" — §8.1, `rfc2328.txt:2877`

- Strength: description. Class: encoding.
- Check idea: Read each packet type. Observe that the standard header comes first.

### RFC2328-SEND-5

**The Version field of an OSPF packet is 2.**

> "        Version #
>             Set to 2, the version number of the protocol as documented
>             in this specification." — §8.1, `rfc2328.txt:2888-2890`

- Strength: description. Class: wire.
- Check idea: Read the Version field of every packet. Observe the value 2.

### RFC2328-SEND-6

**The Packet type field holds the type of the OSPF packet.**

> "        Packet type
>             The type of OSPF packet, such as Link state Update or Hello" — §8.1, `rfc2328.txt:2892-2893`

- Strength: description. Class: wire.
- Check idea: Send each kind of packet. Observe the type value for each.

### RFC2328-SEND-7

**The Packet length field holds the length of the whole OSPF packet in bytes, header included.**

> "        Packet length
>             The length of the entire OSPF packet in bytes, including the
>             standard OSPF packet header." — §8.1, `rfc2328.txt:2905-2907`

- Strength: description. Class: encoding.
- Check idea: Read the Packet length of packets. Observe that it equals the number of OSPF bytes in the IP payload.

### RFC2328-SEND-8

**The Router ID field holds the Router ID of the router that sends the packet.**

> "        Router ID
>             The identity of the router itself (who is originating the
>             packet)." — §8.1, `rfc2328.txt:2909-2911`

- Strength: description. Class: wire.
- Check idea: Read the Router ID of packets. Observe the Router ID of the sender.

### RFC2328-SEND-9

**The Area ID field holds the area into which the router sends the packet.**

> "        Area ID
>             The OSPF area that the packet is being sent into." — §8.1, `rfc2328.txt:2913-2914`

- Strength: description. Class: wire.
- Check idea: Read the Area ID of packets from an interface. Observe the area of that interface.

### RFC2328-SEND-10

**The Checksum is the standard IP 16-bit one's complement checksum of the packet, without the 64-bit authentication field.**

> "        Checksum
>             The standard IP 16-bit one's complement checksum of the
>             entire OSPF packet, excluding the 64-bit authentication
>             field.  This checksum is calculated as part of the" — §8.1, `rfc2328.txt:2916-2919`

- Strength: description. Class: encoding.
- Check idea: Compute the checksum over the packet without the authentication field. Observe that it equals the Checksum field.

### RFC2328-SEND-11

**The checksum is part of the authentication procedure, and some authentication types omit it.**

> "            field.  This checksum is calculated as part of the
>             appropriate authentication procedure; for some OSPF
>             authentication types, the checksum calculation is omitted." — §8.1, `rfc2328.txt:2919-2921`

- Strength: description. Class: encoding.
- Check idea: Send packets with each authentication type. Observe the Checksum field for each type.

### RFC2328-SEND-12

**Each OSPF packet exchange is authenticated.**

> "            Each OSPF packet exchange is authenticated.  Authentication" — §8.1, `rfc2328.txt:2925`

- Strength: description. Class: wire.
- Check idea: Watch an exchange. Observe that every packet follows the authentication procedure of its AuType.

### RFC2328-SEND-13

**A different authentication procedure can be used for each IP network or subnet.**

> "            Appendix D.  A different authentication procedure can be
>             used for each IP network/subnet.  Autype indicates the type" — §8.1, `rfc2328.txt:2927-2928`

- Strength: description. Class: internal.
- Check idea: Configure two interfaces with different authentication types. Observe the AuType of each interface in its packets.

### RFC2328-SEND-14

**The AuType field gives the authentication procedure, and the 64-bit Authentication field serves that procedure.**

> "            used for each IP network/subnet.  Autype indicates the type
>             of authentication procedure in use. The 64-bit
>             authentication field is then for use by the chosen
>             authentication procedure.  This procedure should be the last" — §8.1, `rfc2328.txt:2928-2931`

- Strength: description. Class: encoding.
- Check idea: Read the AuType and Authentication fields. Observe the type and an 8-byte field.

### RFC2328-SEND-15

**The router calls the authentication procedure last when it forms the packet.**

> "            authentication procedure.  This procedure should be the last
>             called when forming the packet to be sent. See Section D.4" — §8.1, `rfc2328.txt:2931-2932`

- Strength: should. Class: wire.
- Check idea: Send a packet with authentication. Observe that the authentication data match the final packet content.

### RFC2328-SEND-16

**On physical point-to-point networks the IP destination is always AllSPFRouters.**

> "        follows.  On physical point-to-point networks, the IP
>         destination is always set to the address AllSPFRouters.  On all" — §8.1, `rfc2328.txt:2937-2938`

- Strength: description. Class: wire.
- Check idea: Watch a point-to-point link. Observe that every OSPF packet goes to AllSPFRouters.

### RFC2328-SEND-17

**On other network types the router sends most packets as unicast to the Neighbor IP address.**

> "        destination is always set to the address AllSPFRouters.  On all
>         other network types (including virtual links), the majority of
>         OSPF packets are sent as unicasts, i.e., sent directly to the
>         other end of the adjacency.  In this case, the IP destination is
>         just the Neighbor IP address associated with the other end of
>         the adjacency (see Section 10).  The only packets not sent as" — §8.1, `rfc2328.txt:2938-2943`

- Strength: description. Class: wire.
- Check idea: Watch a NBMA network or a virtual link. Observe the unicast destination of each packet.

### RFC2328-SEND-18

**On broadcast networks the router sends Hello packets to AllSPFRouters.**

> "        the adjacency (see Section 10).  The only packets not sent as
>         unicasts are on broadcast networks; on these networks Hello
>         packets are sent to the multicast destination AllSPFRouters, the" — §8.1, `rfc2328.txt:2943-2945`

- Strength: description. Class: wire.
- Check idea: Watch a broadcast network. Observe that Hello packets go to AllSPFRouters.

### RFC2328-SEND-19

**On broadcast networks the Designated Router and its Backup send Link State Update and Link State Acknowledgment packets to AllSPFRouters.**

> "        packets are sent to the multicast destination AllSPFRouters, the
>         Designated Router and its Backup send both Link State Update" — §8.1, `rfc2328.txt:2945-2946` and
> "        Packets and Link State Acknowledgment Packets to the multicast
>         address AllSPFRouters, while all other routers send both their" — §8.1, `rfc2328.txt:2955-2956`

- Strength: description. Class: wire.
- Check idea: Flood an LSA from the Designated Router. Observe the multicast destination of the update and the acknowledgment.

### RFC2328-SEND-20

**On broadcast networks all other routers send Link State Update and Link State Acknowledgment packets to AllDRouters.**

> "        address AllSPFRouters, while all other routers send both their
>         Link State Update and Link State Acknowledgment Packets to the
>         multicast address AllDRouters." — §8.1, `rfc2328.txt:2956-2958`

- Strength: description. Class: wire.
- Check idea: Flood an LSA from a router that is neither DR nor BDR. Observe that the destination is AllDRouters.

### RFC2328-SEND-21

**The router always sends retransmissions of Link State Update packets directly to the neighbor.**

> "        Retransmissions of Link State Update packets are ALWAYS sent
>         directly to the neighbor. On multi-access networks, this means" — §8.1, `rfc2328.txt:2960-2961`

- Strength: must (always). Class: wire.
- Check idea: Drop an acknowledgment. Observe that the retransmitted update goes to a unicast address.

### RFC2328-SEND-22

**On multi-access networks the router sends retransmissions to the IP address of the neighbor.**

> "        directly to the neighbor. On multi-access networks, this means
>         that retransmissions should be sent to the neighbor's IP
>         address." — §8.1, `rfc2328.txt:2961-2963`

- Strength: should. Class: wire.
- Check idea: Drop an acknowledgment on a broadcast network. Observe that the retransmission has the neighbor address as destination.

### RFC2328-SEND-23

**The IP source address is the address of the sending interface.**

> "        The IP source address should be set to the IP address of the
>         sending interface.  Interfaces to unnumbered point-to-point" — §8.1, `rfc2328.txt:2965-2966`

- Strength: should. Class: wire.
- Check idea: Send a packet from an interface. Observe that the IP source is the address of that interface.

### RFC2328-SEND-24

**On an unnumbered point-to-point interface the IP source is any other address of the router.**

> "        sending interface.  Interfaces to unnumbered point-to-point
>         networks have no associated IP address.  On these interfaces,
>         the IP source should be set to any of the other IP addresses
>         belonging to the router.  For this reason, there must be at" — §8.1, `rfc2328.txt:2966-2969`

- Strength: should. Class: wire.
- Check idea: Send a packet from an unnumbered interface. Observe an address that belongs to the router.

### RFC2328-SEND-25

**The router has at least one IP address.**

> "        belonging to the router.  For this reason, there must be at
>         least one IP address assigned to the router.[2] Note that, for" — §8.1, `rfc2328.txt:2969-2970`

- Strength: must. Class: internal.
- Check idea: Configure a router with no IP address. Observe that the router does not run OSPF.

### RFC2328-SEND-26

**A virtual link has an IP interface address, and the router uses it as IP source on that link.**

> "        unnumbered point-to-point networks.  However, each virtual link
>         does have an IP interface address (discovered during the routing
>         table build process) which is used as the IP source when sending
>         packets over the virtual link." — §8.1, `rfc2328.txt:2972-2975`

- Strength: description. Class: wire.
- Check idea: Send a packet over a virtual link. Observe that the IP source is the address found in the routing table build.

## RECV: Receiving protocol packets

### RFC2328-RECV-1

**The router marks each received packet with the interface it came in on.**

> "        Whenever a protocol packet is received by the router it is
>         marked with the interface it was received on.  For routers that" — §8.2, `rfc2328.txt:3007-3008`

- Strength: description. Class: internal.
- Check idea: Receive a packet on each interface. Observe that the router handles it with the data of that interface.

### RFC2328-RECV-2

**The router first associates a received packet with the non-virtual link.**

> "        backbone).  In the following, we assume that the packet is
>         initially associated with the non-virtual  link.[3]" — §8.2, `rfc2328.txt:3015-3016`

- Strength: description. Class: internal.
- Check idea: Receive a packet on an interface that has a virtual link. Observe that the router first checks it against the real interface.

### RFC2328-RECV-3

**The IP checksum of a received packet is correct.**

> "        o   The IP checksum must be correct." — §8.2, `rfc2328.txt:3023`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with a wrong IP checksum. Observe that the router does not process it.

### RFC2328-RECV-4

**The IP destination of a packet is the address of the receiving interface, AllSPFRouters or AllDRouters.**

> "        o   The packet's IP destination address must be the IP address
>             of the receiving interface, or one of the IP multicast
>             addresses AllSPFRouters or AllDRouters." — §8.2, `rfc2328.txt:3025-3027`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with another destination. Observe that the router does not process it.

### RFC2328-RECV-5

**The IP protocol of a received packet is OSPF (89).**

> "        o   The IP protocol specified must be OSPF (89)." — §8.2, `rfc2328.txt:3029`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with another protocol number. Observe that the router does not treat it as OSPF.

### RFC2328-RECV-6

**The router does not pass its own multicast packets on to OSPF.**

> "        o   Locally originated packets should not be passed on to OSPF.
>             That is, the source IP address should be examined to make
>             sure this is not a multicast packet that the router itself
>             generated." — §8.2, `rfc2328.txt:3031-3034`

- Strength: should. Class: end-to-end.
- Check idea: Let the router receive its own multicast packet. Observe that it does not process it.

### RFC2328-RECV-7

**The OSPF header fields match those configured for the receiving interface, or the router discards the packet.**

> "        Next, the OSPF packet header is verified.  The fields specified
>         in the header must match those configured for the receiving
>         interface.  If they do not, the packet should be discarded:" — §8.2, `rfc2328.txt:3037-3039`

- Strength: should. Class: end-to-end.
- Check idea: Send a packet with a field that differs from the interface. Observe that the router discards it.

### RFC2328-RECV-8

**The version number of a received packet is 2.**

> "        o   The version number field must specify protocol version 2." — §8.2, `rfc2328.txt:3042`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with Version 3. Observe that the router discards it.

### RFC2328-RECV-9

**The router discards a packet if neither of the two Area ID cases holds.**

> "        o   The Area ID found in the OSPF header must be verified.  If
>             both of the following cases fail, the packet should be
>             discarded.  The Area ID specified in the header must either:" — §8.2, `rfc2328.txt:3044-3046`

- Strength: should. Class: end-to-end.
- Check idea: Send a packet with an Area ID that is not the area of the interface and not the backbone. Observe that the router discards it.

### RFC2328-RECV-10

**In the first case the Area ID matches the Area ID of the receiving interface.**

> "            (1) Match the Area ID of the receiving interface.  In this
>                 case, the packet has been sent over a single hop." — §8.2, `rfc2328.txt:3055-3056`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with the Area ID of the interface from a neighbor. Observe that the router accepts it.

### RFC2328-RECV-11

**For this case the IP source address is on the same network as the receiving interface.**

> "                case, the packet has been sent over a single hop.
>                 Therefore, the packet's IP source address is required to
>                 be on the same network as the receiving interface.  This" — §8.2, `rfc2328.txt:3056-3058`

- Strength: must (required). Class: end-to-end.
- Check idea: Send a packet with the right Area ID and an IP source in another network. Observe that the router discards it.

### RFC2328-RECV-12

**The router compares the IP source address and the interface address after it masks both with the interface mask.**

> "                be on the same network as the receiving interface.  This
>                 can be verified by comparing the packet's IP source
>                 address to the interface's IP address, after masking
>                 both addresses with the interface mask.  This comparison" — §8.2, `rfc2328.txt:3058-3061`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with a source in and out of the subnet of the interface. Observe that only the first are accepted.

### RFC2328-RECV-13

**The router does not make this comparison on point-to-point networks.**

> "                both addresses with the interface mask.  This comparison
>                 should not be performed on point-to-point networks. On
>                 point-to-point networks, the interface addresses of each
>                 end of the link are assigned independently, if they are
>                 assigned at all." — §8.2, `rfc2328.txt:3061-3065`

- Strength: should not. Class: end-to-end.
- Check idea: Send a packet from an address outside the interface subnet on a point-to-point link. Observe that the router accepts it.

### RFC2328-RECV-14

**In the second case the Area ID is the backbone, and the packet came over a virtual link.**

> "            (2) Indicate the backbone.  In this case, the packet has
>                 been sent over a virtual link.  The receiving router
>                 must be an area border router, and the Router ID" — §8.2, `rfc2328.txt:3067-3069`

- Strength: description. Class: end-to-end.
- Check idea: Send a backbone packet over a virtual link. Observe that the router accepts it as a virtual link packet.

### RFC2328-RECV-15

**The receiving router is an area border router.**

> "                been sent over a virtual link.  The receiving router
>                 must be an area border router, and the Router ID" — §8.2, `rfc2328.txt:3068-3069`

- Strength: must. Class: end-to-end.
- Check idea: Send a backbone packet to a router that is not an area border router. Observe that the router discards it.

### RFC2328-RECV-16

**The Router ID in the packet is that of the other end of a configured virtual link.**

> "                must be an area border router, and the Router ID
>                 specified in the packet (the source router) must be the
>                 other end of a configured virtual link.  The receiving" — §8.2, `rfc2328.txt:3069-3071`

- Strength: must. Class: end-to-end.
- Check idea: Send a backbone packet with the Router ID of a router that has no virtual link. Observe that the router discards it.

### RFC2328-RECV-17

**The receiving interface attaches to the configured Transit area of the virtual link.**

> "                other end of a configured virtual link.  The receiving
>                 interface must also attach to the virtual link's
>                 configured Transit area.  If all of these checks" — §8.2, `rfc2328.txt:3071-3073`

- Strength: must. Class: end-to-end.
- Check idea: Send the packet on an interface of another area. Observe that the router discards it.

### RFC2328-RECV-18

**If all virtual link checks succeed, the router accepts the packet and associates it with the virtual link and the backbone.**

> "                configured Transit area.  If all of these checks
>                 succeed, the packet is accepted and is from now on
>                 associated with the virtual link (and the backbone
>                 area)." — §8.2, `rfc2328.txt:3073-3076`

- Strength: description. Class: end-to-end.
- Check idea: Send a correct virtual link packet. Observe that the router processes it for the virtual link neighbor.

### RFC2328-RECV-19

**The router accepts packets for AllDRouters only if the receiving interface is in state DR or Backup.**

> "        o   Packets whose IP destination is AllDRouters should only be
>             accepted if the state of the receiving interface is DR or
>             Backup (see Section 9.1)." — §8.2, `rfc2328.txt:3078-3080`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet to AllDRouters to an interface in state DROther. Observe that the router discards it. Do the same in state DR and observe that it accepts it.

### RFC2328-RECV-20

**The AuType of the packet matches the AuType of the associated area.**

> "        o   The AuType specified in the packet must match the AuType
>             specified for the associated area." — §8.2, `rfc2328.txt:3082-3083`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with another AuType. Observe that the router discards it.

### RFC2328-RECV-21

**The packet is authenticated by the procedure that AuType gives.**

> "        o   The packet must be authenticated.  The authentication
>             procedure is indicated by the setting of AuType (see
>             Appendix D).  The authentication procedure may use one or" — §8.2, `rfc2328.txt:3085-3087`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with wrong authentication data. Observe that the router discards it.

### RFC2328-RECV-22

**The authentication procedure may use one or more keys set on each interface.**

> "            Appendix D).  The authentication procedure may use one or
>             more Authentication keys, which can be configured on a per-
>             interface basis.  The authentication procedure may also" — §8.2, `rfc2328.txt:3087-3089`

- Strength: may. Class: internal.
- Check idea: Configure a key on an interface. Observe that packets with that key are accepted.

### RFC2328-RECV-23

**The authentication procedure may verify the checksum of the OSPF header.**

> "            interface basis.  The authentication procedure may also
>             verify the checksum field in the OSPF packet header (which,
>             when used, is set to the standard IP 16-bit one's complement
>             checksum of the OSPF packet's contents after excluding the
>             64-bit authentication field).  If the authentication" — §8.2, `rfc2328.txt:3089-3093`

- Strength: may. Class: end-to-end.
- Check idea: Send a packet with a wrong OSPF checksum under an AuType that checks it. Observe that the router discards it.

### RFC2328-RECV-24

**If authentication fails, the router discards the packet.**

> "            64-bit authentication field).  If the authentication
>             procedure fails, the packet should be discarded." — §8.2, `rfc2328.txt:3093-3094`

- Strength: should. Class: end-to-end.
- Check idea: Send a packet that fails authentication. Observe that the router does not process it.

### RFC2328-RECV-25

**The router processes Hello packets by the Hello Protocol.**

> "        If the packet type is Hello, it should then be further processed
>         by the Hello Protocol (see Section 10.5).  All other packet" — §8.2, `rfc2328.txt:3105-3106`

- Strength: should. Class: end-to-end.
- Check idea: Send a Hello packet. Observe that the neighbor data change as the Hello Protocol says.

### RFC2328-RECV-26

**A packet of another type must come from an active neighbor.**

> "        by the Hello Protocol (see Section 10.5).  All other packet
>         types are sent/received only on adjacencies.  This means that
>         the packet must have been sent by one of the router's active
>         neighbors.  If the receiving interface connects to a broadcast" — §8.2, `rfc2328.txt:3106-3109`

- Strength: description. Class: end-to-end.
- Check idea: Send a Database Description packet from a router that is not a neighbor. Observe that the router discards it.

### RFC2328-RECV-27

**On broadcast, Point-to-MultiPoint and NBMA networks the IP source address identifies the sender.**

> "        neighbors.  If the receiving interface connects to a broadcast
>         network, Point-to-MultiPoint network or NBMA network the sender
>         is identified by the IP source address found in the packet's IP
>         header.  If the receiving interface connects to a point-to-point" — §8.2, `rfc2328.txt:3109-3112`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet from a neighbor address on a broadcast network. Observe that the router matches it to that neighbor.

### RFC2328-RECV-28

**On point-to-point networks and virtual links the Router ID in the OSPF header identifies the sender.**

> "        header.  If the receiving interface connects to a point-to-point
>         network or a virtual link, the sender is identified by the
>         Router ID (source router) found in the packet's OSPF header." — §8.2, `rfc2328.txt:3112-3114`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet on a point-to-point link with the Router ID of the neighbor. Observe that the router matches it to that neighbor.

### RFC2328-RECV-29

**The router discards a packet that matches no active neighbor.**

> "        The data structure associated with the receiving interface
>         contains the list of active neighbors.  Packets not matching any
>         active neighbor are discarded." — §8.2, `rfc2328.txt:3115-3117`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet from an unknown sender. Observe that the router discards it.

## IFACE: The interface data structure

### RFC2328-IFACE-1

**The router has a single OSPF interface to each attached network or subnet.**

> "We assume a single OSPF interface to each attached network/subnet,
> although supporting multiple interfaces on a single network is
> considered in Appendix F. Each interface structure has at most one" — §9, `rfc2328.txt:3141-3143`

- Strength: description. Class: internal.
- Check idea: Attach the router to one network. Observe that the router keeps one interface for that network.

### RFC2328-IFACE-2

**An interface structure has at most one IP interface address.**

> "considered in Appendix F. Each interface structure has at most one
> IP interface address." — §9, `rfc2328.txt:3143-3144`

- Strength: description. Class: internal.
- Check idea: Configure an interface. Observe that it has no more than one IP interface address.

### RFC2328-IFACE-3

**An OSPF interface belongs to the area of the attached network.**

> "An OSPF interface can be considered to belong to the area that
> contains the attached network. All routing protocol packets" — §9, `rfc2328.txt:3155-3156`

- Strength: description. Class: internal.
- Check idea: Configure the attached network in an area. Observe that the interface uses that area.

### RFC2328-IFACE-4

**The router labels all routing protocol packets that it originates on an interface with the Area ID of that interface.**

> "contains the attached network. All routing protocol packets
> originated by the router over this interface are labelled with the
> interface's Area ID. One or more router adjacencies may develop" — §9, `rfc2328.txt:3156-3158`

- Strength: description. Class: wire.
- Check idea: Capture the OSPF packets that the router sends on an interface. Observe the Area ID field in each packet header.

### RFC2328-IFACE-5

**One or more adjacencies may develop over an interface.**

> "interface's Area ID. One or more router adjacencies may develop
> over an interface. A router's LSAs reflect the state of its" — §9, `rfc2328.txt:3158-3159`

- Strength: may. Class: internal.
- Check idea: Attach two or more routers to one network. Observe that the router forms an adjacency with more than one neighbor on the interface.

### RFC2328-IFACE-6

**The LSAs of the router reflect the state of its interfaces and their adjacencies.**

> "over an interface. A router's LSAs reflect the state of its
> interfaces and their associated adjacencies." — §9, `rfc2328.txt:3159-3160`

- Strength: description. Class: end-to-end.
- Check idea: Change the state of an interface. Observe the new Router-LSA that the router originates.

### RFC2328-IFACE-7

**Configuration items of an interface must be the same for all routers on the attached network.**

> "The following data items are associated with an interface. Note
> that a number of these items are actually configuration for the
> attached network; such items must be the same for all routers
> connected to the network." — §9, `rfc2328.txt:3162-3165`

- Strength: must. Class: wire.
- Check idea: Give two routers on one network different values of a shared item. Observe that the routers do not form an adjacency.

### RFC2328-IFACE-8

**The interface type is point-to-point, broadcast, NBMA, Point-to-MultiPoint or virtual link.**

> "Type
> The OSPF interface type is either point-to-point, broadcast,
> NBMA, Point-to-MultiPoint or virtual link." — §9, `rfc2328.txt:3167-3169`

- Strength: description. Class: internal.
- Check idea: Configure each interface type in turn. Observe that the router handles each type as the RFC describes.

### RFC2328-IFACE-9

**The interface state decides whether full adjacencies form over the interface, and it shows in the LSAs of the router.**

> "State
> The functional level of an interface. State determines whether
> or not full adjacencies are allowed to form over the interface.
> State is also reflected in the router's LSAs." — §9, `rfc2328.txt:3171-3174`

- Strength: description. Class: internal.
- Check idea: Bring an interface to each state. Observe the adjacencies and the Router-LSA of the router.

### RFC2328-IFACE-10

**The IP interface address is the IP source address of all routing protocol packets that the router originates on the interface.**

> "IP interface address
> The IP address associated with the interface. This appears as
> the IP source address in all routing protocol packets originated" — §9, `rfc2328.txt:3176-3178`

- Strength: description. Class: wire.
- Check idea: Capture the OSPF packets that the router sends on an interface. Observe the IP source address.

### RFC2328-IFACE-11

**An interface to an unnumbered point-to-point network has no IP address.**

> "over this interface. Interfaces to unnumbered point-to-point
> networks do not have an associated IP address." — §9, `rfc2328.txt:3179-3180`

- Strength: description. Class: internal.
- Check idea: Configure an unnumbered point-to-point interface. Observe that the router uses no interface address on it.

### RFC2328-IFACE-12

**Masking the IP interface address with the IP interface mask gives the IP network number of the attached network.**

> "IP interface mask
> Also referred to as the subnet mask, this indicates the portion
> of the IP interface address that identifies the attached
> network. Masking the IP interface address with the IP interface
> mask yields the IP network number of the attached network. On" — §9, `rfc2328.txt:3182-3186`

- Strength: description. Class: internal.
- Check idea: Configure an address and a mask on an interface. Observe the network number that the router advertises for it.

### RFC2328-IFACE-13

**The IP interface mask is not defined on point-to-point networks and virtual links.**

> "mask yields the IP network number of the attached network. On
> point-to-point networks and virtual links, the IP interface mask
> is not defined. On these networks, the link itself is not
> assigned an IP network number, and so the addresses of each side
> of the link are assigned independently, if they are assigned at
> all." — §9, `rfc2328.txt:3186-3191`

- Strength: description. Class: internal.
- Check idea: Configure a point-to-point interface. Observe that the router uses no mask for the link itself.

### RFC2328-IFACE-14

**The router labels all packets from an interface with the Area ID of the attached network.**

> "Area ID
> The Area ID of the area to which the attached network belongs.
> All routing protocol packets originating from the interface are
> labelled with this Area ID." — §9, `rfc2328.txt:3193-3196`

- Strength: description. Class: wire.
- Check idea: Capture the OSPF packets from an interface. Observe that the Area ID equals the area of the attached network.

### RFC2328-IFACE-15

**HelloInterval is the number of seconds between Hello packets, and the router advertises it in its Hello packets.**

> "HelloInterval
> The length of time, in seconds, between the Hello packets that
> the router sends on the interface. Advertised in Hello packets
> sent out this interface." — §9, `rfc2328.txt:3205-3208`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on an interface. Observe the spacing and the HelloInterval field.

### RFC2328-IFACE-16

**RouterDeadInterval is the number of seconds before neighbors declare the router down, and the router advertises it in its Hello packets.**

> "RouterDeadInterval
> The number of seconds before the router's neighbors will declare
> it down, when they stop hearing the router's Hello Packets.
> Advertised in Hello packets sent out this interface." — §9, `rfc2328.txt:3210-3213`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on an interface. Observe the RouterDeadInterval field.

### RFC2328-IFACE-17

**The router adds InfTransDelay to the age of each LSA in a Link State Update packet before it sends the packet.**

> "InfTransDelay
> The estimated number of seconds it takes to transmit a Link
> State Update Packet over this interface. LSAs contained in the
> Link State Update packet will have their age incremented by this
> amount before transmission. This value should take into account" — §9, `rfc2328.txt:3215-3219`

- Strength: description. Class: wire.
- Check idea: Send an LSA of known age over an interface. Observe that the LS age in the Link State Update packet is larger by InfTransDelay.

### RFC2328-IFACE-18

**InfTransDelay should account for transmission and propagation delay, and it must be greater than zero.**

> "amount before transmission. This value should take into account
> transmission and propagation delays; it must be greater than
> zero." — §9, `rfc2328.txt:3219-3221`

- Strength: should (account for delays), must (greater than zero). Class: internal.
- Check idea: Configure InfTransDelay as zero. Observe that the router does not accept the value.

### RFC2328-IFACE-19

**Router Priority is an 8-bit unsigned integer.**

> "Router Priority
> An 8-bit unsigned integer. When two routers attached to a" — §9, `rfc2328.txt:3223-3224`

- Strength: description. Class: encoding.
- Check idea: Capture a Hello packet. Observe that the Router Priority field is one octet.

### RFC2328-IFACE-20

**Of two routers that both attempt to become Designated Router, the one with the highest Router Priority takes precedence.**

> "An 8-bit unsigned integer. When two routers attached to a
> network both attempt to become Designated Router, the one with
> the highest Router Priority takes precedence. A router whose
> Router Priority is set to 0 is ineligible to become Designated" — §9, `rfc2328.txt:3224-3227`

- Strength: description. Class: end-to-end.
- Check idea: Start two eligible routers with different priorities on one network. Observe that the router with the higher priority becomes Designated Router.

### RFC2328-IFACE-21

**A router with Router Priority 0 is not eligible to become Designated Router.**

> "the highest Router Priority takes precedence. A router whose
> Router Priority is set to 0 is ineligible to become Designated
> Router on the attached network. Advertised in Hello packets" — §9, `rfc2328.txt:3226-3228`

- Strength: description. Class: end-to-end.
- Check idea: Set Router Priority 0 on one router. Observe that this router never becomes Designated Router or Backup Designated Router.

### RFC2328-IFACE-22

**The router advertises its Router Priority in its Hello packets.**

> "Router on the attached network. Advertised in Hello packets
> sent out this interface." — §9, `rfc2328.txt:3228-3229`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on an interface. Observe the Router Priority field.

### RFC2328-IFACE-23

**The Hello Timer fires every HelloInterval seconds and makes the interface send a Hello packet.**

> "Hello Timer
> An interval timer that causes the interface to send a Hello
> packet. This timer fires every HelloInterval seconds. Note" — §9, `rfc2328.txt:3231-3233`

- Strength: description. Class: internal.
- Check idea: Observe the Hello packets on an interface for a time. Observe that they leave every HelloInterval seconds.

### RFC2328-IFACE-24

**On non-broadcast networks the router sends a separate Hello packet to each qualified neighbor.**

> "packet. This timer fires every HelloInterval seconds. Note
> that on non-broadcast networks a separate Hello packet is sent
> to each qualified neighbor." — §9, `rfc2328.txt:3233-3235`

- Strength: description. Class: wire.
- Check idea: Attach the router to a non-broadcast network with two neighbors. Observe one Hello packet for each qualified neighbor.

### RFC2328-IFACE-25

**The Wait Timer is a single shot timer of RouterDeadInterval seconds that ends the Waiting state.**

> "Wait Timer
> A single shot timer that causes the interface to exit the
> Waiting state, and as a consequence select a Designated Router
> on the network. The length of the timer is RouterDeadInterval
> seconds." — §9, `rfc2328.txt:3237-3241`

- Strength: description. Class: internal.
- Check idea: Bring an interface up. Observe that the interface leaves the Waiting state after RouterDeadInterval seconds if no event ends it earlier.

### RFC2328-IFACE-26

**The Hello Protocol forms the list of neighboring routers of the interface.**

> "List of neighboring routers
> The other routers attached to this network. This list is formed
> by the Hello Protocol. Adjacencies will be formed to some of" — §9, `rfc2328.txt:3243-3245`

- Strength: description. Class: internal.
- Check idea: Attach neighbors to a network. Observe that the router lists the neighbors from which it receives Hello packets.

### RFC2328-IFACE-27

**The router finds the adjacent neighbors from the states of all neighbors.**

> "these neighbors. The set of adjacent neighbors can be
> determined by an examination of all of the neighbors' states." — §9, `rfc2328.txt:3255-3256`

- Strength: description. Class: internal.
- Check idea: Bring some neighbors to Full state and keep others in 2-Way state. Observe that only the Full neighbors count as adjacent.

### RFC2328-IFACE-28

**The Designated Router is selected on broadcast and NBMA networks, and the router keeps its Router ID and its interface address.**

> "Designated Router
> The Designated Router selected for the attached network. The
> Designated Router is selected on all broadcast and NBMA networks
> by the Hello Protocol. Two pieces of identification are kept
> for the Designated Router: its Router ID and its IP interface
> address on the network. The Designated Router advertises link" — §9, `rfc2328.txt:3258-3263`

- Strength: description. Class: internal.
- Check idea: Elect a Designated Router. Observe the Designated Router fields of the Hello packets of the router.

### RFC2328-IFACE-29

**The Designated Router labels its Network-LSA with its own IP address on the network.**

> "address on the network. The Designated Router advertises link
> state for the network; this network-LSA is labelled with the
> Designated Router's IP address. The Designated Router is" — §9, `rfc2328.txt:3263-3265`

- Strength: description. Class: wire.
- Check idea: Elect a Designated Router. Observe that the Link State ID of the Network-LSA is its interface address.

### RFC2328-IFACE-30

**The Designated Router is initialized to 0.0.0.0, which means that there is no Designated Router.**

> "Designated Router's IP address. The Designated Router is
> initialized to 0.0.0.0, which indicates the lack of a Designated
> Router." — §9, `rfc2328.txt:3265-3267`

- Strength: description. Class: wire.
- Check idea: Start a router on a network with no neighbor. Observe 0.0.0.0 in the Designated Router field of its first Hello packet.

### RFC2328-IFACE-31

**The Backup Designated Router is selected on broadcast and NBMA networks by the Hello Protocol.**

> "Backup Designated Router
> The Backup Designated Router is also selected on all broadcast
> and NBMA networks by the Hello Protocol. All routers on the
> attached network become adjacent to both the Designated Router" — §9, `rfc2328.txt:3269-3272`

- Strength: description. Class: internal.
- Check idea: Elect a Backup Designated Router. Observe the Backup Designated Router field of the Hello packets.

### RFC2328-IFACE-32

**All routers on the attached network become adjacent to the Designated Router and the Backup Designated Router.**

> "attached network become adjacent to both the Designated Router
> and the Backup Designated Router. The Backup Designated Router" — §9, `rfc2328.txt:3272-3273`

- Strength: description. Class: end-to-end.
- Check idea: Attach three or more routers to one broadcast network. Observe that each router reaches Full state with both the Designated Router and the Backup Designated Router.

### RFC2328-IFACE-33

**The Backup Designated Router becomes Designated Router when the current Designated Router fails.**

> "and the Backup Designated Router. The Backup Designated Router
> becomes Designated Router when the current Designated Router
> fails. The Backup Designated Router is initialized to 0.0.0.0," — §9, `rfc2328.txt:3273-3275`

- Strength: description. Class: end-to-end.
- Check idea: Stop the Designated Router. Observe that the Backup Designated Router becomes Designated Router.

### RFC2328-IFACE-34

**The Backup Designated Router is initialized to 0.0.0.0, which means that there is no Backup Designated Router.**

> "fails. The Backup Designated Router is initialized to 0.0.0.0,
> indicating the lack of a Backup Designated Router." — §9, `rfc2328.txt:3275-3276`

- Strength: description. Class: wire.
- Check idea: Start a router on a network with no neighbor. Observe 0.0.0.0 in the Backup Designated Router field of its first Hello packet.

### RFC2328-IFACE-35

**The interface output cost is the cost of sending a data packet on the interface, and the router advertises it as the link cost in its Router-LSA.**

> "Interface output cost(s)
> The cost of sending a data packet on the interface, expressed in
> the link state metric. This is advertised as the link cost for
> this interface in the router-LSA. The cost of an interface must" — §9, `rfc2328.txt:3278-3281`

- Strength: description. Class: wire.
- Check idea: Configure a cost on an interface. Observe the metric in the Router-LSA link for that interface.

### RFC2328-IFACE-36

**The cost of an interface must be greater than zero.**

> "this interface in the router-LSA. The cost of an interface must
> be greater than zero." — §9, `rfc2328.txt:3281-3282`

- Strength: must. Class: internal.
- Check idea: Configure a cost of zero. Observe that the router does not accept it.

### RFC2328-IFACE-37

**RxmtInterval is the number of seconds between retransmissions of LSAs, Database Description packets and Link State Request packets.**

> "RxmtInterval
> The number of seconds between LSA retransmissions, for
> adjacencies belonging to this interface. Also used when
> retransmitting Database Description and Link State Request
> Packets." — §9, `rfc2328.txt:3284-3288`

- Strength: description. Class: wire.
- Check idea: Withhold the acknowledgment of an LSA. Observe that the router retransmits it every RxmtInterval seconds.

### RFC2328-IFACE-38

**AuType is the type of authentication that the router uses on the attached network.**

> "AuType
> The type of authentication used on the attached network/subnet.
> Authentication types are defined in Appendix D. All OSPF packet" — §9, `rfc2328.txt:3290-3292`

- Strength: description. Class: internal.
- Check idea: Configure an authentication type. Observe the AuType field of the packets that the router sends.

### RFC2328-IFACE-39

**The router authenticates all OSPF packet exchanges.**

> "Authentication types are defined in Appendix D. All OSPF packet" — §9, `rfc2328.txt:3292`

- Strength: description. Class: wire.
- Check idea: Capture the OSPF packets on an interface. Observe that each packet follows the configured authentication type.

### RFC2328-IFACE-40

**Different networks may use different authentication schemes.**

> "exchanges are authenticated. Different authentication schemes
> may be used on different networks/subnets." — §9, `rfc2328.txt:3293-3294`

- Strength: may. Class: internal.
- Check idea: Configure two interfaces with different authentication types. Observe that each interface uses its own type.

### RFC2328-IFACE-41

**The authentication key is configured data that the router uses to generate and verify packets, and it is set for each interface.**

> "Authentication key
> This configured data allows the authentication procedure to
> generate and/or verify OSPF protocol packets. The
> Authentication key can be configured on a per-interface basis." — §9, `rfc2328.txt:3305-3308`

- Strength: description. Class: internal.
- Check idea: Configure different keys on two interfaces. Observe that each interface uses its own key.

### RFC2328-IFACE-42

**With simple password authentication the key is a 64-bit clear password that the router inserts in the OSPF packet header.**

> "For example, if the AuType indicates simple password, the
> Authentication key would be a 64-bit clear password which is
> inserted into the OSPF packet header. If instead Autype" — §9, `rfc2328.txt:3309-3311`

- Strength: description. Class: encoding.
- Check idea: Capture a packet on an interface with simple password authentication. Observe the 64-bit password in the header.

### RFC2328-IFACE-43

**With cryptographic authentication the key is a shared secret that the router uses to make message digests, which it appends to the packets.**

> "inserted into the OSPF packet header. If instead Autype
> indicates Cryptographic authentication, then the Authentication
> key is a shared secret which enables the generation/verification
> of message digests which are appended to the OSPF protocol
> packets. When Cryptographic authentication is used, multiple" — §9, `rfc2328.txt:3311-3315`

- Strength: description. Class: wire.
- Check idea: Capture a packet on an interface with cryptographic authentication. Observe the message digest after the packet.

### RFC2328-IFACE-44

**With cryptographic authentication the router supports several keys at the same time, for a smooth key change.**

> "packets. When Cryptographic authentication is used, multiple
> simultaneous keys are supported in order to achieve smooth key
> transition (see Section D.3)." — §9, `rfc2328.txt:3315-3317`

- Strength: description. Class: internal.
- Check idea: Configure two keys on an interface. Observe that the router accepts packets that use either key.

## IFST: Interface states, events and the interface state machine

### RFC2328-IFST-1

**Down is the initial interface state.**

> "Down
> This is the initial interface state. In this state, the
> lower-level protocols have indicated that the interface is" — §9.1, `rfc2328.txt:3336-3338`

- Strength: description. Class: internal.
- Check idea: Create an interface. Observe that its state is Down.

### RFC2328-IFST-2

**In state Down the router sends and receives no protocol traffic on the interface.**

> "lower-level protocols have indicated that the interface is
> unusable. No protocol traffic at all will be sent or
> received on such a interface. In this state, interface" — §9.1, `rfc2328.txt:3338-3340`

- Strength: description. Class: wire.
- Check idea: Keep an interface in state Down. Observe that no OSPF packet leaves it and that the router ignores incoming packets.

### RFC2328-IFST-3

**In state Down the router should set the interface parameters to their initial values.**

> "received on such a interface. In this state, interface
> parameters should be set to their initial values. All" — §9.1, `rfc2328.txt:3340-3341`

- Strength: should. Class: internal.
- Check idea: Change the interface variables, then force the state Down. Observe that the variables return to their initial values.

### RFC2328-IFST-4

**In state Down the router should disable all interface timers.**

> "parameters should be set to their initial values. All
> interface timers should be disabled, and there should be no" — §9.1, `rfc2328.txt:3341-3342`

- Strength: should. Class: internal.
- Check idea: Force the state Down. Observe that no Hello packet leaves the interface.

### RFC2328-IFST-5

**In state Down no adjacency should be associated with the interface.**

> "interface timers should be disabled, and there should be no
> adjacencies associated with the interface." — §9.1, `rfc2328.txt:3342-3343`

- Strength: should. Class: internal.
- Check idea: Force the state Down on an interface with adjacencies. Observe that the adjacencies are gone.

### RFC2328-IFST-6

**In state Loopback the interface is looped back and is not available for regular data traffic.**

> "Loopback
> In this state, the router's interface to the network is" — §9.1, `rfc2328.txt:3345-3347` and
> "looped back. The interface may be looped back in hardware
> or software. The interface will be unavailable for regular
> data traffic. However, it may still be desirable to gain" — §9.1, `rfc2328.txt:3386-3388`

- Strength: description. Class: internal.
- Check idea: Loop back an interface. Observe that no regular data traffic uses it.

### RFC2328-IFST-7

**IP packets may still be addressed to an interface in state Loopback.**

> "like a bit error test. For this reason, IP packets may
> still be addressed to an interface in Loopback state. To" — §9.1, `rfc2328.txt:3391-3392`

- Strength: may. Class: end-to-end.
- Check idea: Loop back an interface. Send a ping to its address. Observe the answer.

### RFC2328-IFST-8

**The router advertises an interface in state Loopback in its Router-LSA as a single host route to the IP interface address.**

> "facilitate this, such interfaces are advertised in router-
> LSAs as single host routes, whose destination is the IP
> interface address.[4]" — §9.1, `rfc2328.txt:3405-3407`

- Strength: description. Class: wire.
- Check idea: Loop back an interface. Observe a stub link with the interface address and mask 255.255.255.255 in the Router-LSA.

### RFC2328-IFST-9

**In state Waiting the router monitors the Hello packets that it receives to find the (Backup) Designated Router.**

> "Waiting
> In this state, the router is trying to determine the
> identity of the (Backup) Designated Router for the network.
> To do this, the router monitors the Hello Packets it" — §9.1, `rfc2328.txt:3409-3412`

- Strength: description. Class: internal.
- Check idea: Bring an interface up in state Waiting. Send a Hello packet that names a Designated Router. Observe the reaction of the router.

### RFC2328-IFST-10

**In state Waiting the router does not elect a Backup Designated Router or a Designated Router.**

> "receives. The router is not allowed to elect a Backup
> Designated Router nor a Designated Router until it
> transitions out of Waiting state. This prevents unnecessary
> changes of (Backup) Designated Router." — §9.1, `rfc2328.txt:3413-3416`

- Strength: must not (is not allowed). Class: end-to-end.
- Check idea: Bring an interface up in state Waiting. Observe that the router does not name a Designated Router in its Hello packets until it leaves state Waiting.

### RFC2328-IFST-11

**On entering state Point-to-point the router tries to form an adjacency with the neighboring router.**

> "link. Upon entering this state, the router attempts to form
> an adjacency with the neighboring router. Hello Packets are" — §9.1, `rfc2328.txt:3421-3422`

- Strength: description. Class: wire.
- Check idea: Bring up a point-to-point interface. Observe the Database Description packets that start the adjacency.

### RFC2328-IFST-12

**In state Point-to-point the router sends Hello packets to the neighbor every HelloInterval seconds.**

> "an adjacency with the neighboring router. Hello Packets are
> sent to the neighbor every HelloInterval seconds." — §9.1, `rfc2328.txt:3422-3423`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on a point-to-point interface. Observe the spacing.

### RFC2328-IFST-13

**State DR Other means that another router is Designated Router and the router itself is not Backup Designated Router.**

> "DR Other
> The interface is to a broadcast or NBMA network on which
> another router has been selected to be the Designated
> Router. In this state, the router itself has not been
> selected Backup Designated Router either. The router forms" — §9.1, `rfc2328.txt:3425-3429`

- Strength: description. Class: internal.
- Check idea: Attach a router to a network where other routers are Designated Router and Backup Designated Router. Observe the state DR Other.

### RFC2328-IFST-14

**In state DR Other the router forms adjacencies to the Designated Router and the Backup Designated Router, if they exist.**

> "selected Backup Designated Router either. The router forms
> adjacencies to both the Designated Router and the Backup
> Designated Router (if they exist)." — §9.1, `rfc2328.txt:3429-3431`

- Strength: description. Class: end-to-end.
- Check idea: Attach a DR Other router to a broadcast network. Observe that it reaches Full state with the Designated Router and the Backup Designated Router only.

### RFC2328-IFST-15

**In state Backup the router is the Backup Designated Router, and it becomes Designated Router when the present Designated Router fails.**

> "Backup
> In this state, the router itself is the Backup Designated
> Router on the attached network. It will be promoted to
> Designated Router when the present Designated Router fails." — §9.1, `rfc2328.txt:3433-3436`

- Strength: description. Class: end-to-end.
- Check idea: Stop the Designated Router. Observe that the Backup router takes over.

### RFC2328-IFST-16

**In state Backup the router establishes adjacencies to all other routers on the network.**

> "The router establishes adjacencies to all other routers
> attached to the network. The Backup Designated Router" — §9.1, `rfc2328.txt:3437-3438`

- Strength: description. Class: end-to-end.
- Check idea: Attach several routers to a broadcast network. Observe that the Backup Designated Router reaches Full state with each of them.

### RFC2328-IFST-17

**The Backup Designated Router acts in the flooding procedure in a different way from the Designated Router.**

> "attached to the network. The Backup Designated Router
> performs slightly different functions during the Flooding
> Procedure, as compared to the Designated Router (see Section
> 13.3). See Section 7.4 for more details on the functions" — §9.1, `rfc2328.txt:3438-3441`

- Strength: description. Class: internal.
- Check idea: Send an LSA to the Backup Designated Router. Compare its flooding with that of the Designated Router.

### RFC2328-IFST-18

**In state DR the router is the Designated Router and establishes adjacencies to all other routers on the network.**

> "DR In this state, this router itself is the Designated Router
> on the attached network. Adjacencies are established to all
> other routers attached to the network. The router must also" — §9.1, `rfc2328.txt:3444-3446`

- Strength: description. Class: end-to-end.
- Check idea: Attach several routers to a broadcast network. Observe that the Designated Router reaches Full state with each of them.

### RFC2328-IFST-19

**In state DR the router originates a Network-LSA that links to all routers on the network, itself included.**

> "other routers attached to the network. The router must also" — §9.1, `rfc2328.txt:3446` and
> "originate a network-LSA for the network node. The network-
> LSA will contain links to all routers (including the
> Designated Router itself) attached to the network. See" — §9.1, `rfc2328.txt:3455-3457`

- Strength: must. Class: wire.
- Check idea: Make a router Designated Router. Observe a Network-LSA that lists all attached routers and the router itself.

### RFC2328-IFST-20

**Event InterfaceUp means that lower-level protocols show that the interface works, and it lets the interface leave state Down.**

> "InterfaceUp
> Lower-level protocols have indicated that the network
> interface is operational. This enables the interface to
> transition out of Down state. On virtual links, the" — §9.2, `rfc2328.txt:3471-3474`

- Strength: description. Class: internal.
- Check idea: Raise the lower-level link. Observe that the interface leaves state Down.

### RFC2328-IFST-21

**On virtual links the InterfaceUp indication comes from the shortest path calculation.**

> "transition out of Down state. On virtual links, the
> interface operational indication is actually a result of the
> shortest path calculation (see Section 16.7)." — §9.2, `rfc2328.txt:3474-3476`

- Strength: description. Class: internal.
- Check idea: Make the virtual link endpoint reachable through the transit area. Observe that the virtual interface comes up.

### RFC2328-IFST-22

**Event WaitTimer means that the waiting period before the election of the (Backup) Designated Router has ended.**

> "WaitTimer
> The Wait Timer has fired, indicating the end of the waiting
> period that is required before electing a (Backup)
> Designated Router." — §9.2, `rfc2328.txt:3478-3481`

- Strength: description. Class: internal.
- Check idea: Let the Wait Timer fire. Observe that the router runs the election.

### RFC2328-IFST-23

**Event BackupSeen occurs when a Hello packet comes from a neighbor that claims to be Backup Designated Router.**

> "BackupSeen
> The router has detected the existence or non-existence of a
> Backup Designated Router for the network. This is done in
> one of two ways. First, an Hello Packet may be received
> from a neighbor claiming to be itself the Backup Designated
> Router. Alternatively, an Hello Packet may be received from" — §9.2, `rfc2328.txt:3483-3488`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet that names the sender as Backup Designated Router. Observe the end of state Waiting.

### RFC2328-IFST-24

**Event BackupSeen also occurs when a Hello packet comes from a neighbor that claims to be Designated Router and names no Backup Designated Router.**

> "Router. Alternatively, an Hello Packet may be received from
> a neighbor claiming to be itself the Designated Router, and
> indicating that there is no Backup Designated Router. In" — §9.2, `rfc2328.txt:3488-3490`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet that names the sender as Designated Router and 0.0.0.0 as Backup. Observe the end of state Waiting.

### RFC2328-IFST-25

**For event BackupSeen there must be bidirectional communication with the neighbor.**

> "indicating that there is no Backup Designated Router. In
> either case there must be bidirectional communication with
> the neighbor, i.e., the router must also appear in the
> neighbor's Hello Packet. This event signals an end to the" — §9.2, `rfc2328.txt:3490-3493`

- Strength: must. Class: internal.
- Check idea: Send the Hello packets without the router in the neighbor list. Observe that event BackupSeen does not occur.

### RFC2328-IFST-26

**Event BackupSeen ends the Waiting state.**

> "neighbor's Hello Packet. This event signals an end to the
> Waiting state." — §9.2, `rfc2328.txt:3493-3494`

- Strength: description. Class: internal.
- Check idea: Cause event BackupSeen in state Waiting. Observe that the interface leaves state Waiting.

### RFC2328-IFST-27

**Event NeighborChange means that the set of bidirectional neighbors has changed, and the (Backup) Designated Router needs a new calculation.**

> "NeighborChange
> There has been a change in the set of bidirectional
> neighbors associated with the interface. The (Backup)
> Designated Router needs to be recalculated. The following" — §9.2, `rfc2328.txt:3505-3508`

- Strength: description. Class: internal.
- Check idea: Change the set of bidirectional neighbors. Observe the new election.

### RFC2328-IFST-28

**Event NeighborChange occurs when a neighbor reaches state 2-Way or higher.**

> "o Bidirectional communication has been established to a
> neighbor. In other words, the state of the neighbor has
> transitioned to 2-Way or higher." — §9.2, `rfc2328.txt:3512-3514`

- Strength: description. Class: internal.
- Check idea: Bring a neighbor to state 2-Way. Observe the new election.

### RFC2328-IFST-29

**Event NeighborChange occurs when a neighbor falls to state Init or lower.**

> "o There is no longer bidirectional communication with a
> neighbor. In other words, the state of the neighbor has
> transitioned to Init or lower." — §9.2, `rfc2328.txt:3516-3518`

- Strength: description. Class: internal.
- Check idea: Stop the Hello packets of a bidirectional neighbor. Observe the new election.

### RFC2328-IFST-30

**Event NeighborChange occurs when a bidirectional neighbor newly declares itself Designated Router or Backup Designated Router.**

> "o One of the bidirectional neighbors is newly declaring
> itself as either Designated Router or Backup Designated
> Router. This is detected through examination of that
> neighbor's Hello Packets." — §9.2, `rfc2328.txt:3520-3523`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet in which a neighbor newly claims the role. Observe the new election.

### RFC2328-IFST-31

**Event NeighborChange occurs when a bidirectional neighbor stops declaring itself Designated Router or Backup Designated Router.**

> "o One of the bidirectional neighbors is no longer
> declaring itself as Designated Router, or is no longer
> declaring itself as Backup Designated Router. This is
> again detected through examination of that neighbor's
> Hello Packets." — §9.2, `rfc2328.txt:3525-3529`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet in which a neighbor drops the claim. Observe the new election.

### RFC2328-IFST-32

**Event NeighborChange occurs when the Router Priority of a bidirectional neighbor changes.**

> "o The advertised Router Priority for a bidirectional
> neighbor has changed. This is again detected through
> examination of that neighbor's Hello Packets." — §9.2, `rfc2328.txt:3531-3533`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet with a changed priority. Observe the new election.

### RFC2328-IFST-33

**Event LoopInd means that the interface is now looped back, as network management or lower-level protocols indicate.**

> "LoopInd
> An indication has been received that the interface is now
> looped back to itself. This indication can be received
> either from network management or from the lower level
> protocols." — §9.2, `rfc2328.txt:3535-3539`

- Strength: description. Class: internal.
- Check idea: Loop back the interface. Observe the state Loopback.

### RFC2328-IFST-34

**Event UnloopInd means that the interface is no longer looped back.**

> "UnloopInd
> An indication has been received that the interface is no
> longer looped back. As with the LoopInd event, this" — §9.2, `rfc2328.txt:3541-3543` and
> "indication can be received either from network management or
> from the lower level protocols." — §9.2, `rfc2328.txt:3555-3556`

- Strength: description. Class: internal.
- Check idea: Remove the loopback. Observe the state change.

### RFC2328-IFST-35

**Event InterfaceDown means that the interface is no longer functional, and the new state is Down in every interface state.**

> "InterfaceDown
> Lower-level protocols indicate that this interface is no
> longer functional. No matter what the current interface
> state is, the new interface state will be Down." — §9.2, `rfc2328.txt:3558-3561`

- Strength: description. Class: internal.
- Check idea: Fail the lower-level link in each interface state. Observe state Down each time.

### RFC2328-IFST-36

**Event InterfaceDown always forces state Down, and event LoopInd always forces state Loopback.**

> "In addition to the state transitions pictured,
> Event InterfaceDown always forces Down State, and
> Event LoopInd always forces Loopback State" — §9.1, `rfc2328.txt:3381-3383`

- Strength: description. Class: internal.
- Check idea: Cause each event in every interface state. Observe the forced state.

### RFC2328-IFST-37

**When the state of an interface changes, the router may originate a new Router-LSA.**

> "When an interface's state changes, it may be necessary to
> originate a new router-LSA. See Section 12.4 for more details." — §9.3, `rfc2328.txt:3573-3574`

- Strength: may. Class: wire.
- Check idea: Change the state of an interface. Observe a new Router-LSA from the router.

### RFC2328-IFST-38

**When an interface becomes inoperative, the router destroys all neighbor connections of the interface.**

> "Some of the required actions below involve generating events for
> the neighbor state machine. For example, when an interface
> becomes inoperative, all neighbor connections associated with
> the interface must be destroyed. For more information on the
> neighbor state machine, see Section 10.3." — §9.3, `rfc2328.txt:3576-3580`

- Strength: must. Class: internal.
- Check idea: Fail an interface that has neighbors. Observe that all neighbors go down.

### RFC2328-IFST-39

**Down, InterfaceUp: the router starts the interval Hello Timer, so that it sends Hello packets periodically on the interface.**

> "State(s): Down
> Event: InterfaceUp
> New state: Depends upon action routine
> Action: Start the interval Hello Timer, enabling the
> periodic sending of Hello packets out the interface." — §9.3, `rfc2328.txt:3583-3590`

- Strength: description. Class: wire.
- Check idea: Bring an interface up. Observe the periodic Hello packets.

### RFC2328-IFST-40

**Down, InterfaceUp: on a point-to-point network, a Point-to-MultiPoint network or a virtual link the new state is Point-to-Point.**

> "If the attached network is a physical point-to-point
> network, Point-to-MultiPoint network or virtual
> link, the interface state transitions to Point-to-" — §9.3, `rfc2328.txt:3591-3593`

- Strength: description. Class: internal.
- Check idea: Bring up an interface of each of these types. Observe the state Point-to-Point.

### RFC2328-IFST-41

**Down, InterfaceUp: if the router is not eligible to become Designated Router, the new state is DR Other.**

> "Point. Else, if the router is not eligible to
> become Designated Router the interface state
> transitions to DR Other." — §9.3, `rfc2328.txt:3594-3596`

- Strength: description. Class: internal.
- Check idea: Bring up a broadcast interface with Router Priority 0. Observe the state DR Other.

### RFC2328-IFST-42

**Down, InterfaceUp: on a broadcast or NBMA network where the router is eligible, the new state is Waiting and the Wait Timer starts.**

> "Otherwise, the attached network is a broadcast or
> NBMA network and the router is eligible to become
> Designated Router. In this case, in an attempt to
> discover the attached network's Designated Router
> the interface state is set to Waiting and the single
> shot Wait Timer is started. Additionally, if the" — §9.3, `rfc2328.txt:3605-3610`

- Strength: description. Class: internal.
- Check idea: Bring up a broadcast interface with a priority above 0. Observe the state Waiting and the later end of it.

### RFC2328-IFST-43

**Down, InterfaceUp: on an NBMA network the router generates the neighbor event Start for each configured neighbor that is eligible to become Designated Router.**

> "shot Wait Timer is started. Additionally, if the
> network is an NBMA network examine the configured
> list of neighbors for this interface and generate
> the neighbor event Start for each neighbor that is
> also eligible to become Designated Router." — §9.3, `rfc2328.txt:3610-3614`

- Strength: description. Class: internal.
- Check idea: Bring up an NBMA interface with configured neighbors. Observe Hello packets to the eligible neighbors.

### RFC2328-IFST-44

**Waiting, BackupSeen: the router calculates the Backup Designated Router and the Designated Router, and the new state is DR Other, Backup or DR.**

> "State(s): Waiting
> Event: BackupSeen
> New state: Depends upon action routine.
> Action: Calculate the attached network's Backup Designated
> Router and Designated Router, as shown in Section
> 9.4. As a result of this calculation, the new state
> of the interface will be either DR Other, Backup or
> DR." — §9.3, `rfc2328.txt:3617-3627`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet that causes BackupSeen in state Waiting. Observe the new state and the Hello fields.

### RFC2328-IFST-45

**Waiting, WaitTimer: the router calculates the Backup Designated Router and the Designated Router, and the new state is DR Other, Backup or DR.**

> "State(s): Waiting
> Event: WaitTimer
> New state: Depends upon action routine.
> Action: Calculate the attached network's Backup Designated
> Router and Designated Router, as shown in Section
> 9.4. As a result of this calculation, the new state
> of the interface will be either DR Other, Backup or
> DR." — §9.3, `rfc2328.txt:3630-3640`

- Strength: description. Class: internal.
- Check idea: Let the Wait Timer fire. Observe the new state and the Hello fields.

### RFC2328-IFST-46

**DR Other, Backup or DR, NeighborChange: the router calculates again the Backup Designated Router and the Designated Router, and the new state is DR Other, Backup or DR.**

> "State(s): DR Other, Backup or DR
> Event: NeighborChange" — §9.3, `rfc2328.txt:3643-3645` and
> "New state: Depends upon action routine.
> Action: Recalculate the attached network's Backup Designated
> Router and Designated Router, as shown in Section
> 9.4. As a result of this calculation, the new state
> of the interface will be either DR Other, Backup or
> DR." — §9.3, `rfc2328.txt:3655-3661`

- Strength: description. Class: internal.
- Check idea: Cause NeighborChange in each of these states. Observe the new state.

### RFC2328-IFST-47

**Any state, InterfaceDown: the new state is Down, the router resets all interface variables and disables the interface timers.**

> "State(s): Any State
> Event: InterfaceDown
> New state: Down
> Action: All interface variables are reset, and interface
> timers disabled. Also, all neighbor connections" — §9.3, `rfc2328.txt:3664-3671`

- Strength: description. Class: internal.
- Check idea: Fail an interface in each state. Observe the state Down and no Hello packets.

### RFC2328-IFST-48

**Any state, InterfaceDown: the router destroys all neighbor connections by event KillNbr on all neighbors of the interface.**

> "timers disabled. Also, all neighbor connections
> associated with the interface are destroyed. This
> is done by generating the event KillNbr on all
> associated neighbors (see Section 10.2)." — §9.3, `rfc2328.txt:3671-3674`

- Strength: description. Class: internal.
- Check idea: Fail an interface that has neighbors. Observe that each neighbor goes to state Down.

### RFC2328-IFST-49

**Any state, LoopInd: the new state is Loopback, and the router does the actions of event InterfaceDown.**

> "State(s): Any State
> Event: LoopInd
> New state: Loopback
> Action: Since this interface is no longer connected to the
> attached network the actions associated with the
> above InterfaceDown event are executed." — §9.3, `rfc2328.txt:3677-3685`

- Strength: description. Class: internal.
- Check idea: Loop back an interface in each state. Observe the state Loopback, no Hello packets and no neighbors.

### RFC2328-IFST-50

**Loopback, UnloopInd: the new state is Down, and the router does no action.**

> "State(s): Loopback
> Event: UnloopInd
> New state: Down
> Action: No actions are necessary. For example, the
> interface variables have already been reset upon
> entering the Loopback state. Note that reception of" — §9.3, `rfc2328.txt:3688-3696`

- Strength: description. Class: internal.
- Check idea: Remove the loopback. Observe the state Down.

### RFC2328-IFST-51

**After state Loopback the interface needs event InterfaceUp before it works again.**

> "entering the Loopback state. Note that reception of" — §9.3, `rfc2328.txt:3696` and
> "an InterfaceUp event is necessary before the
> interface again becomes fully functional." — §9.3, `rfc2328.txt:3705-3706`

- Strength: description. Class: internal.
- Check idea: Remove the loopback and give no InterfaceUp. Observe that the interface stays in state Down.

## DR: Electing the Designated Router

### RFC2328-DR-1

**At the first election on a network the Designated Router and the Backup Designated Router are 0.0.0.0.**

> "initial time a router runs the election algorithm for a network,
> the network's Designated Router and Backup Designated Router are
> initialized to 0.0.0.0. This indicates the lack of both a
> Designated Router and a Backup Designated Router." — §9.4, `rfc2328.txt:3714-3717`

- Strength: description. Class: internal.
- Check idea: Start the first election on a network. Observe 0.0.0.0 in both fields until the election ends.

### RFC2328-DR-2

**The election list holds the neighbors in state 2-Way or higher and the calculating router itself.**

> "Call the router doing the calculation Router X. The list of
> neighbors attached to the network and having established
> bidirectional communication with Router X is examined. This
> list is precisely the collection of Router X's neighbors (on
> this network) whose state is greater than or equal to 2-Way (see
> Section 10.1). Router X itself is also considered to be on the
> list. Discard all routers from the list that are ineligible to" — §9.4, `rfc2328.txt:3720-3726`

- Strength: description. Class: internal.
- Check idea: Put a neighbor in state Init. Observe that the election does not use it.

### RFC2328-DR-3

**The router removes from the election list all routers with Router Priority 0.**

> "list. Discard all routers from the list that are ineligible to
> become Designated Router. (Routers having Router Priority of 0
> are ineligible to become Designated Router.) The following
> steps are then executed, considering only those routers that
> remain on the list:" — §9.4, `rfc2328.txt:3726-3730`

- Strength: description. Class: internal.
- Check idea: Give one neighbor priority 0. Observe that it is not elected.

### RFC2328-DR-4

**Step 1: the router notes the current Designated Router and Backup Designated Router for later comparison.**

> "(1) Note the current values for the network's Designated Router
> and Backup Designated Router. This is used later for
> comparison purposes." — §9.4, `rfc2328.txt:3732-3734`

- Strength: description. Class: internal.
- Check idea: Run an election that changes the roles. Observe that the router compares old and new values.

### RFC2328-DR-5

**Step 2: only routers on the list that have not declared themselves Designated Router can become Backup Designated Router.**

> "(2) Calculate the new Backup Designated Router for the network
> as follows. Only those routers on the list that have not
> declared themselves to be Designated Router are eligible to
> become Backup Designated Router. If one or more of these" — §9.4, `rfc2328.txt:3736-3739`

- Strength: description. Class: internal.
- Check idea: Send Hello packets in which one router claims to be Designated Router. Observe that it is not elected Backup Designated Router.

### RFC2328-DR-6

**Step 2: if routers declare themselves Backup Designated Router, the one with the highest Router Priority wins, and the highest Router ID breaks a tie.**

> "become Backup Designated Router. If one or more of these
> routers have declared themselves Backup Designated Router
> (i.e., they are currently listing themselves as Backup
> Designated Router, but not as Designated Router, in their
> Hello Packets) the one having highest Router Priority is
> declared to be Backup Designated Router. In case of a tie,
> the one having the highest Router ID is chosen. If no" — §9.4, `rfc2328.txt:3739-3745`

- Strength: description. Class: end-to-end.
- Check idea: Let two routers claim the Backup role with equal and then with different priorities. Observe the elected router.

### RFC2328-DR-7

**Step 2: if no router declares itself Backup Designated Router, the router with the highest priority wins, except the routers that declared themselves Designated Router, and the highest Router ID breaks a tie.**

> "the one having the highest Router ID is chosen. If no
> routers have declared themselves Backup Designated Router," — §9.4, `rfc2328.txt:3745-3746` and
> "choose the router having highest Router Priority, (again
> excluding those routers who have declared themselves
> Designated Router), and again use the Router ID to break
> ties." — §9.4, `rfc2328.txt:3755-3758`

- Strength: description. Class: end-to-end.
- Check idea: Start routers with no Backup claim. Observe the elected Backup Designated Router.

### RFC2328-DR-8

**Step 3: if routers declare themselves Designated Router, the one with the highest Router Priority wins, and the highest Router ID breaks a tie.**

> "(3) Calculate the new Designated Router for the network as
> follows. If one or more of the routers have declared
> themselves Designated Router (i.e., they are currently
> listing themselves as Designated Router in their Hello
> Packets) the one having highest Router Priority is declared
> to be Designated Router. In case of a tie, the one having
> the highest Router ID is chosen. If no routers have" — §9.4, `rfc2328.txt:3760-3766`

- Strength: description. Class: end-to-end.
- Check idea: Let two routers claim the Designated Router role. Observe the elected router.

### RFC2328-DR-9

**Step 3: if no router declares itself Designated Router, the Designated Router is the newly elected Backup Designated Router.**

> "the highest Router ID is chosen. If no routers have" — §9.4, `rfc2328.txt:3766` and
> "declared themselves Designated Router, assign the Designated
> Router to be the same as the newly elected Backup Designated
> Router." — §9.4, `rfc2328.txt:3767-3769`

- Strength: description. Class: end-to-end.
- Check idea: Start routers with no Designated Router claim. Observe that the Backup Designated Router also becomes Designated Router.

### RFC2328-DR-10

**Step 4: if the calculating router newly becomes or no longer is Designated Router or Backup Designated Router, it repeats steps 2 and 3, then goes to step 5.**

> "(4) If Router X is now newly the Designated Router or newly the
> Backup Designated Router, or is now no longer the Designated
> Router or no longer the Backup Designated Router, repeat
> steps 2 and 3, and then proceed to step 5. For example, if" — §9.4, `rfc2328.txt:3771-3774`

- Strength: description. Class: internal.
- Check idea: Make the router win the Designated Router role. Observe that it is not also Backup Designated Router.

### RFC2328-DR-11

**Step 5: the router sets the interface state to DR, Backup or DR Other, to match the election result.**

> "entail. The router's interface state should be set
> accordingly. If the router itself is now Designated Router,
> the new interface state is DR. If the router itself is now
> Backup Designated Router, the new interface state is Backup.
> Otherwise, the new interface state is DR Other." — §9.4, `rfc2328.txt:3784-3788`

- Strength: should. Class: internal.
- Check idea: Elect the router as Designated Router, as Backup Designated Router and as neither. Observe the states DR, Backup and DR Other.

### RFC2328-DR-12

**Step 6: on an NBMA network a router that has just become Designated Router or Backup Designated Router starts to send Hello packets to the neighbors that are not eligible.**

> "(6) If the attached network is an NBMA network, and the router
> itself has just become either Designated Router or Backup
> Designated Router, it must start sending Hello Packets to
> those neighbors that are not eligible to become Designated
> Router (see Section 9.5.1). This is done by invoking the" — §9.4, `rfc2328.txt:3790-3794`

- Strength: must. Class: wire.
- Check idea: Elect the router on an NBMA network. Observe Hello packets to neighbors with priority 0.

### RFC2328-DR-13

**Step 6: the router invokes neighbor event Start for each neighbor with Router Priority 0.**

> "Router (see Section 9.5.1). This is done by invoking the
> neighbor event Start for each neighbor having a Router
> Priority of 0." — §9.4, `rfc2328.txt:3794-3796`

- Strength: description. Class: internal.
- Check idea: Elect the router on an NBMA network. Observe Hello packets to each neighbor with priority 0.

### RFC2328-DR-14

**Step 7: if the Designated Router or the Backup Designated Router changes, the router invokes event AdjOK? on all neighbors of state 2-Way or higher.**

> "(7) If the above calculations have caused the identity of either
> the Designated Router or Backup Designated Router to change,
> the set of adjacencies associated with this interface will
> need to be modified. Some adjacencies may need to be
> formed, and others may need to be broken. To accomplish
> this, invoke the event AdjOK? on all neighbors whose state
> is at least 2-Way. This will cause their eligibility for
> adjacency to be reexamined (see Sections 10.3 and 10.4)." — §9.4, `rfc2328.txt:3805-3812`

- Strength: description. Class: internal.
- Check idea: Change the Designated Router of a network. Observe that the router forms or breaks adjacencies.

### RFC2328-DR-15

**The procedure may elect one router as both Designated Router and Backup Designated Router, but never the calculating router.**

> "The above procedure may elect the same router to be both
> Designated Router and Backup Designated Router, although that
> router will never be the calculating router (Router X) itself." — §9.4, `rfc2328.txt:3823-3825`

- Strength: description. Class: end-to-end.
- Check idea: Let the calculating router see only one other eligible router. Observe the result.

### RFC2328-DR-16

**If the router is the only eligible router, it selects itself as Designated Router and there is no Backup Designated Router.**

> "Designated Router will be selected in the above procedure. Note
> also that if Router X is the only attached router that is
> eligible to become Designated Router, it will select itself as
> Designated Router and there will be no Backup Designated Router
> for the network." — §9.4, `rfc2328.txt:3831-3835`

- Strength: description. Class: end-to-end.
- Check idea: Attach one eligible router to a network. Observe itself as Designated Router and 0.0.0.0 as Backup.

## HELLO: Sending Hello packets

### RFC2328-HELLO-1

**The router sends Hello packets out each functioning interface.**

> "Hello packets are sent out each functioning router interface.
> They are used to discover and maintain neighbor" — §9.5, `rfc2328.txt:3840-3841`

- Strength: description. Class: wire.
- Check idea: Bring up an interface. Observe Hello packets.

### RFC2328-HELLO-2

**The Hello packet carries the Router Priority and the HelloInterval of the sending interface.**

> "The format of an Hello packet is detailed in Section A.3.2. The
> Hello Packet contains the router's Router Priority (used in
> choosing the Designated Router), and the interval between Hello
> Packets sent out the interface (HelloInterval). The Hello" — §9.5, `rfc2328.txt:3855-3858`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Observe the Router Priority and HelloInterval fields.

### RFC2328-HELLO-3

**The Hello packet carries RouterDeadInterval, which tells how often a neighbor must be heard from to remain active.**

> "Packets sent out the interface (HelloInterval). The Hello
> Packet also indicates how often a neighbor must be heard from to
> remain active (RouterDeadInterval). Both HelloInterval and" — §9.5, `rfc2328.txt:3858-3860`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Observe the RouterDeadInterval field.

### RFC2328-HELLO-4

**HelloInterval and RouterDeadInterval must be the same for all routers on a common network.**

> "remain active (RouterDeadInterval). Both HelloInterval and
> RouterDeadInterval must be the same for all routers attached to
> a common network. The Hello packet also contains the IP address" — §9.5, `rfc2328.txt:3860-3862`

- Strength: must. Class: end-to-end.
- Check idea: Give two routers different values. Observe that they do not become neighbors.

### RFC2328-HELLO-5

**The Hello packet carries the IP address mask of the attached network in the Network Mask field.**

> "a common network. The Hello packet also contains the IP address
> mask of the attached network (Network Mask). On unnumbered
> point-to-point networks and on virtual links this field should" — §9.5, `rfc2328.txt:3862-3864`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet on a numbered network. Observe the Network Mask field.

### RFC2328-HELLO-6

**On unnumbered point-to-point networks and on virtual links the Network Mask field should be 0.0.0.0.**

> "mask of the attached network (Network Mask). On unnumbered
> point-to-point networks and on virtual links this field should
> be set to 0.0.0.0." — §9.5, `rfc2328.txt:3863-3865`

- Strength: should. Class: wire.
- Check idea: Capture a Hello packet on an unnumbered point-to-point link. Observe the Network Mask field.

### RFC2328-HELLO-7

**The Options field of the Hello packet describes the optional capabilities of the router.**

> "The Hello packet's Options field describes the router's optional
> OSPF capabilities. One optional capability is defined in this
> specification (see Sections 4.5 and A.2). The E-bit of the" — §9.5, `rfc2328.txt:3867-3869`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Observe the Options field.

### RFC2328-HELLO-8

**The router sets the E-bit of the Options field if and only if the attached area can process AS-external-LSAs.**

> "specification (see Sections 4.5 and A.2). The E-bit of the
> Options field should be set if and only if the attached area is
> capable of processing AS-external-LSAs (i.e., it is not a stub" — §9.5, `rfc2328.txt:3869-3871`

- Strength: should. Class: wire.
- Check idea: Capture Hello packets in a normal area and in a stub area. Observe the E-bit.

### RFC2328-HELLO-9

**If the E-bit is wrong, neighboring routers refuse to accept the Hello packet.**

> "capable of processing AS-external-LSAs (i.e., it is not a stub
> area). If the E-bit is set incorrectly the neighboring routers
> will refuse to accept the Hello Packet (see Section 10.5)." — §9.5, `rfc2328.txt:3871-3873`

- Strength: description. Class: end-to-end.
- Check idea: Send a Hello packet with a wrong E-bit. Observe that the neighbor does not accept it.

### RFC2328-HELLO-10

**The router sets unrecognized bits of the Options field to zero.**

> "Unrecognized bits in the Hello Packet's Options field should be
> set to zero." — §9.5, `rfc2328.txt:3874-3875`

- Strength: should. Class: wire.
- Check idea: Capture a Hello packet. Observe that all unused option bits are zero.

### RFC2328-HELLO-11

**The Hello packet lists all routers from which the router has seen Hello packets recently.**

> "In order to ensure two-way communication between adjacent
> routers, the Hello packet contains the list of all routers on
> the network from which Hello Packets have been seen recently." — §9.5, `rfc2328.txt:3877-3879`

- Strength: description. Class: wire.
- Check idea: Let the router receive Hello packets from two neighbors. Observe that its next Hello packet lists both.

### RFC2328-HELLO-12

**The Hello packet names the current Designated Router and Backup Designated Router, with 0.0.0.0 for a role not yet selected.**

> "The Hello packet also contains the router's current choice for
> Designated Router and Backup Designated Router. A value of
> 0.0.0.0 in these fields means that one has not yet been
> selected." — §9.5, `rfc2328.txt:3880-3883`

- Strength: description. Class: wire.
- Check idea: Capture Hello packets before and after the election. Observe the two fields.

### RFC2328-HELLO-13

**On broadcast and physical point-to-point networks the router sends Hello packets every HelloInterval seconds to AllSPFRouters.**

> "On broadcast networks and physical point-to-point networks,
> Hello packets are sent every HelloInterval seconds to the IP
> multicast address AllSPFRouters. On virtual links, Hello" — §9.5, `rfc2328.txt:3885-3887`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on such an interface. Observe the destination address and the spacing.

### RFC2328-HELLO-14

**On virtual links the router sends Hello packets every HelloInterval seconds as unicasts to the other end of the link.**

> "multicast address AllSPFRouters. On virtual links, Hello
> packets are sent as unicasts (addressed directly to the other
> end of the virtual link) every HelloInterval seconds. On Point-" — §9.5, `rfc2328.txt:3887-3889`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on a virtual link. Observe the destination address and the spacing.

### RFC2328-HELLO-15

**On Point-to-MultiPoint networks the router sends a separate Hello packet to each attached neighbor every HelloInterval seconds.**

> "end of the virtual link) every HelloInterval seconds. On Point-
> to-MultiPoint networks, separate Hello packets are sent to each
> attached neighbor every HelloInterval seconds. Sending of Hello" — §9.5, `rfc2328.txt:3889-3891`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on such an interface. Observe one unicast packet for each neighbor.

### RFC2328-HELLO-16

**On NBMA networks an eligible router knows all neighbors, and it labels each with the eligibility of that neighbor.**

> "(see Sections C.5 and C.6). On NBMA networks, every
> attached router which is eligible to become Designated
> Router becomes aware of all of its neighbors on the network
> (either through configuration or by some unspecified
> mechanism). Each neighbor is labelled with the neighbor's
> Designated Router eligibility." — §9.5.1, `rfc2328.txt:3909-3914`

- Strength: description. Class: internal.
- Check idea: Configure an NBMA interface with neighbors of different priority. Observe the Hello packets that follow the eligibility.

### RFC2328-HELLO-17

**The interface state must be at least Waiting for the router to send Hello packets out an NBMA interface.**

> "The interface state must be at least Waiting for any Hello
> Packets to be sent out the NBMA interface. Hello Packets" — §9.5.1, `rfc2328.txt:3916-3917`

- Strength: must. Class: wire.
- Check idea: Keep an NBMA interface in state Down. Observe that no Hello packet leaves it.

### RFC2328-HELLO-18

**On NBMA networks the router sends Hello packets as unicasts directly to a subset of its neighbors.**

> "Packets to be sent out the NBMA interface. Hello Packets
> are then sent directly (as unicasts) to some subset of a
> router's neighbors. Sometimes an Hello Packet is sent" — §9.5.1, `rfc2328.txt:3917-3919`

- Strength: description. Class: wire.
- Check idea: Capture the Hello packets on an NBMA interface. Observe that all are unicasts.

### RFC2328-HELLO-19

**On NBMA networks the router sends a Hello packet periodically or as a response to a received Hello packet.**

> "router's neighbors. Sometimes an Hello Packet is sent
> periodically on a timer; at other times it is sent as a
> response to a received Hello Packet. A router's hello-" — §9.5.1, `rfc2328.txt:3919-3921`

- Strength: description. Class: wire.
- Check idea: Send a Hello packet to the router on an NBMA interface. Observe a Hello packet in reply.

### RFC2328-HELLO-20

**An eligible router on an NBMA network periodically sends Hello packets to all neighbors that are also eligible.**

> "If the router is eligible to become Designated Router, it
> must periodically send Hello Packets to all neighbors that
> are also eligible. In addition, if the router is itself the" — §9.5.1, `rfc2328.txt:3925-3927`

- Strength: must. Class: wire.
- Check idea: Observe an eligible router on an NBMA network. Observe periodic Hello packets to each eligible neighbor.

### RFC2328-HELLO-21

**An eligible router that is Designated Router or Backup Designated Router also periodically sends Hello packets to all other neighbors.**

> "are also eligible. In addition, if the router is itself the
> Designated Router or Backup Designated Router, it must also
> send periodic Hello Packets to all other neighbors. This" — §9.5.1, `rfc2328.txt:3927-3929`

- Strength: must. Class: wire.
- Check idea: Make an NBMA router the Designated Router. Observe periodic Hello packets to the non-eligible neighbors.

### RFC2328-HELLO-22

**The number of eligible routers on an NBMA network should be small.**

> "of the Designated Router election algorithm. To minimize
> the number of Hello Packets sent, the number of eligible
> routers on an NBMA network should be kept small." — §9.5.1, `rfc2328.txt:3932-3934`

- Strength: should. Class: internal.
- Check idea: Configure many eligible routers on an NBMA network. Observe the number of Hello packets.

### RFC2328-HELLO-23

**A router that is not eligible periodically sends Hello packets to the Designated Router and the Backup Designated Router, if they exist.**

> "If the router is not eligible to become Designated Router,
> it must periodically send Hello Packets to both the
> Designated Router and the Backup Designated Router (if they
> exist). It must also send an Hello Packet in reply to an" — §9.5.1, `rfc2328.txt:3936-3939`

- Strength: must. Class: wire.
- Check idea: Observe a router with priority 0 on an NBMA network. Observe periodic Hello packets to those two routers.

### RFC2328-HELLO-24

**A router that is not eligible sends a Hello packet in reply to a Hello packet from any eligible neighbor, other than the Designated Router and the Backup Designated Router.**

> "exist). It must also send an Hello Packet in reply to an
> Hello Packet received from any eligible neighbor (other than
> the current Designated Router and Backup Designated Router)." — §9.5.1, `rfc2328.txt:3939-3941`

- Strength: must. Class: wire.
- Check idea: Send a Hello packet from an eligible neighbor to a router with priority 0. Observe a Hello packet in reply.

### RFC2328-HELLO-25

**The router sends periodic Hello packets to a neighbor in state Down every PollInterval seconds.**

> "When sending Hello packets periodically to any neighbor, the
> interval between Hello Packets is determined by the" — §9.5.1, `rfc2328.txt:3945-3946` and
> "neighbor's state. If the neighbor is in state Down, Hello
> Packets are sent every PollInterval seconds. Otherwise," — §9.5.1, `rfc2328.txt:3955-3956`

- Strength: description. Class: wire.
- Check idea: Keep a configured neighbor in state Down. Observe that Hello packets leave every PollInterval seconds.

### RFC2328-HELLO-26

**The router sends periodic Hello packets to a neighbor not in state Down every HelloInterval seconds.**

> "Packets are sent every PollInterval seconds. Otherwise,
> Hello Packets are sent every HelloInterval seconds." — §9.5.1, `rfc2328.txt:3956-3957`

- Strength: description. Class: wire.
- Check idea: Bring a neighbor out of state Down. Observe that Hello packets leave every HelloInterval seconds.

## NBR: The neighbor data structure

### RFC2328-NBR-1

**Each conversation with a neighboring router is bound to one router interface and has its own neighbor data structure.**

> "Each conversation is bound to a particular OSPF router interface,
> and is identified either by the neighboring router's OSPF Router ID
> or by its Neighbor IP address (see below)." — §10, `rfc2328.txt:3964-3966`

- Strength: description. Class: internal.
- Check idea: connect the router to a neighbor on one interface and observe one conversation with that neighbor on that interface, identified by the Router ID of the neighbor or by its IP address.

### RFC2328-NBR-2

**Two routers with several attached networks in common have one conversation on each network.**

> "Thus if the OSPF router
> and another router have multiple attached networks in common,
> multiple conversations ensue, each described by a unique neighbor
> data structure." — §10, `rfc2328.txt:3966-3969`

- Strength: description. Class: internal.
- Check idea: connect the router and a second router by two networks. Observe that the two routers form two separate neighbor conversations, one for each network, with separate states.

### RFC2328-NBR-3

**The neighbor data structure holds the State of the conversation.**

> "State
>     The functional level of the neighbor conversation.  This is
>     described in more detail in Section 10.1." — §10, `rfc2328.txt:3979-3981`

- Strength: description. Class: internal.
- Check idea: bring a neighbor up through its states and observe that the state of the conversation changes with the events of the neighbor state machine.

### RFC2328-NBR-4

**The Inactivity Timer is a single shot timer with a length of RouterDeadInterval seconds.**

> "Inactivity Timer
>     A single shot timer whose firing indicates that no Hello Packet
>     has been seen from this neighbor recently.  The length of the
>     timer is RouterDeadInterval seconds." — §10, `rfc2328.txt:3983-3986`

- Strength: description. Class: internal.
- Check idea: stop the Hello packets of a neighbor. Observe that the router declares the neighbor dead RouterDeadInterval seconds after the last Hello packet, and that the timer fires only once.

### RFC2328-NBR-5

**In a database exchange, the master sends the first Database Description packet and is the only side that retransmits.**

> "The master sends the first Database
> Description Packet, and is the only part that is allowed to
> retransmit." — §10, `rfc2328.txt:3990-3992`

- Strength: may (is allowed). Class: wire.
- Check idea: start a database exchange with a master and a slave. Observe that the master sends the first Database Description packet. Drop a packet and observe that only the master retransmits.

### RFC2328-NBR-6

**The slave only responds to the Database Description packets of the master.**

> "The slave can only respond to the master's Database
> Description Packets." — §10, `rfc2328.txt:3992-3993`

- Strength: must (can only). Class: wire.
- Check idea: observe a database exchange. Check that every Database Description packet of the slave answers a Database Description packet of the master, and that the slave sends none on its own.

### RFC2328-NBR-7

**The two neighbors negotiate the master/slave relationship in state ExStart.**

> "The master/slave relationship is
> negotiated in state ExStart." — §10, `rfc2328.txt:3993-3994`

- Strength: description. Class: wire.
- Check idea: bring up an adjacency. Observe that the Database Description packets of the ExStart state decide which router is the master, before any LSA header is exchanged.

### RFC2328-NBR-8

**The neighbor data structure holds the DD sequence number of the Database Description packet that is currently sent.**

> "DD Sequence Number
>     The DD Sequence number of the Database Description packet that
>     is currently being sent to the neighbor." — §10, `rfc2328.txt:4005-4007`

- Strength: description. Class: internal.
- Check idea: observe a database exchange. Check that the DD sequence number in each Database Description packet that the router sends is the value that the router holds for the neighbor.

### RFC2328-NBR-9

**The router keeps the I, M and MS bits, the Options field and the DD sequence number of the last Database Description packet that it received, to detect duplicates.**

> "Last received Database Description packet
>     The initialize(I), more (M) and master(MS) bits, Options field,
>     and DD sequence number contained in the last Database
>     Description packet received from the neighbor. Used to determine
>     whether the next Database Description packet received from the
>     neighbor is a duplicate." — §10, `rfc2328.txt:4009-4014`

- Strength: description. Class: internal.
- Check idea: send the router the same Database Description packet twice. Observe that the router handles the second packet as a duplicate and does not take it as new data.

### RFC2328-NBR-10

**The Neighbor ID is the Router ID of the neighbor, learned from its Hello packets or configured for a virtual adjacency.**

> "Neighbor ID
>     The OSPF Router ID of the neighboring router.  The Neighbor ID
>     is learned when Hello packets are received from the neighbor, or
>     is configured if this is a virtual adjacency (see Section C.4)." — §10, `rfc2328.txt:4016-4019`

- Strength: description. Class: internal.
- Check idea: send the router a Hello packet with a given Router ID. Observe that the router records this Router ID as the Neighbor ID, and lists it in the Hello packets that it sends.

### RFC2328-NBR-11

**The Neighbor Priority is the Router Priority from the Hello packets of the neighbor, and the router uses it to elect the Designated Router.**

> "Neighbor Priority
>     The Router Priority of the neighboring router.  Contained in the
>     neighbor's Hello packets, this item is used when selecting the
>     Designated Router for the attached network." — §10, `rfc2328.txt:4021-4024`

- Strength: description. Class: end-to-end.
- Check idea: send Hello packets with different Router Priority values from the neighbors of a broadcast network. Observe that the router elects the Designated Router with the highest priority.

### RFC2328-NBR-12

**The router sends unicast protocol packets on an adjacency to the Neighbor IP address.**

> "Neighbor IP address
>     The IP address of the neighboring router's interface to the
>     attached network.  Used as the Destination IP address when
>     protocol packets are sent as unicasts along this adjacency." — §10, `rfc2328.txt:4026-4029`

- Strength: description. Class: wire.
- Check idea: bring up an adjacency on a network where the router sends unicast packets. Observe that the destination IP address of each unicast packet is the interface address of the neighbor.

### RFC2328-NBR-13

**The router uses the Neighbor IP address as the Link ID of the attached network in its router-LSA when the neighbor is the Designated Router.**

> "Also used in router-LSAs as the Link ID for the attached network
>     if the neighboring router is selected to be Designated Router
>     (see Section 12.4.1)." — §10, `rfc2328.txt:4030-4032`

- Strength: description. Class: wire.
- Check idea: make a neighbor the Designated Router of a broadcast network. Observe that the transit network link in the Router-LSA of the router has the IP address of that neighbor as Link ID.

### RFC2328-NBR-14

**The router learns the Neighbor IP address from the Hello packets of the neighbor, and for a virtual link from the routing table build process.**

> "The Neighbor IP address is learned when
>     Hello packets are received from the neighbor.  For virtual
>     links, the Neighbor IP address is learned during the routing
>     table build process (see Section 15)." — §10, `rfc2328.txt:4032-4035`

- Strength: description. Class: internal.
- Check idea: send a Hello packet from a neighbor with a source address. Observe that the router later sends unicast packets to that address. For a virtual link, observe that the address comes from the routing table calculation.

### RFC2328-NBR-15

**The router learns the Neighbor Options during the database exchange.**

> "Neighbor Options
>     The optional OSPF capabilities supported by the neighbor.
>     Learned during the Database Exchange process (see Section 10.6)." — §10, `rfc2328.txt:4037-4039`

- Strength: description. Class: internal.
- Check idea: send Database Description packets with a given Options field. Observe that the router keeps these Options for the neighbor.

### RFC2328-NBR-16

**The router rejects a Hello packet when a crucial capability of the neighbor does not match, and no neighbor relationship starts to form.**

> "The neighbor's optional OSPF capabilities are also listed in its
>     Hello packets.  This enables received Hello Packets to be
>     rejected (i.e., neighbor relationships will not even start to
>     form) if there is a mismatch in certain crucial OSPF
>     capabilities (see Section 10.5)." — §10, `rfc2328.txt:4040-4044`

- Strength: description. Class: end-to-end.
- Check idea: send the router a Hello packet whose Options field differs in a crucial capability (the E-bit). Observe that the neighbor stays in state Down and the router sends no Database Description packet.

### RFC2328-NBR-17

**The neighbor data structure holds the neighbor's idea of the Designated Router, on broadcast and NBMA networks only.**

> "Neighbor's Designated Router
>     The neighbor's idea of the Designated Router.  If this is the
>     neighbor itself, this is important in the local calculation of
>     the Designated Router.  Defined only on broadcast and NBMA
>     networks." — §10, `rfc2328.txt:4055-4059`

- Strength: description. Class: internal.
- Check idea: send a Hello packet that names the neighbor itself as Designated Router. Observe that the Designated Router election of the router takes this into account.

### RFC2328-NBR-18

**The neighbor data structure holds the neighbor's idea of the Backup Designated Router, on broadcast and NBMA networks only.**

> "Neighbor's Backup Designated Router
>     The neighbor's idea of the Backup Designated Router.  If this is
>     the neighbor itself, this is important in the local calculation
>     of the Backup Designated Router.  Defined only on broadcast and
>     NBMA networks." — §10, `rfc2328.txt:4061-4065`

- Strength: description. Class: internal.
- Check idea: send a Hello packet that names the neighbor itself as Backup Designated Router. Observe that the Backup Designated Router election of the router takes this into account.

### RFC2328-NBR-19

**The link state retransmission list holds the LSAs that the router flooded on the adjacency and that the neighbor did not acknowledge.**

> "Link state retransmission list
>     The list of LSAs that have been flooded but not acknowledged on
>     this adjacency.  These will be retransmitted at intervals until
>     they are acknowledged, or until the adjacency is destroyed." — §10, `rfc2328.txt:4076-4079`

- Strength: description. Class: wire.
- Check idea: flood an LSA to a neighbor that does not acknowledge. Observe that the router retransmits the LSA at intervals until it receives an acknowledgment, or until the adjacency goes down.

### RFC2328-NBR-20

**The database summary list holds the LSAs of the area link-state database at the moment the neighbor enters state Exchange, and the router sends it in Database Description packets.**

> "Database summary list
>     The complete list of LSAs that make up the area link-state
>     database, at the moment the neighbor goes into Database Exchange
>     state.  This list is sent to the neighbor in Database
>     Description packets." — §10, `rfc2328.txt:4081-4085`

- Strength: description. Class: wire.
- Check idea: add an LSA to the database after the neighbor enters state Exchange. Observe that the Database Description packets list the LSAs of the database at the time of entry, and not the new LSA.

### RFC2328-NBR-21

**The link state request list holds the LSAs that the router needs from the neighbor; the router builds it from Database Description packets, sends it in Link State Request packets, and removes entries as Link State Update packets arrive.**

> "Link state request list
>     The list of LSAs that need to be received from this neighbor in
>     order to synchronize the two neighbors' link-state databases.
>     This list is created as Database Description packets are
>     received, and is then sent to the neighbor in Link State Request
>     packets.  The list is depleted as appropriate Link State Update
>     packets are received." — §10, `rfc2328.txt:4087-4093`

- Strength: description. Class: wire.
- Check idea: send the router Database Description packets that list newer LSAs than it has. Observe Link State Request packets for those LSAs, and no more requests once the Link State Update packets deliver them.

## NBST: Neighbor states, events and the neighbor state machine

### RFC2328-NBST-1

**The neighbor states are ordered by functionality, and the text refers to neighbors in a state greater than a given state.**

> "The states are listed in order of
>         progressing functionality." — §10.1, `rfc2328.txt:4109-4110`

and

> "The
>         specification makes use of this ordering by sometimes making
>         references such as" — §10.1, `rfc2328.txt:4112-4114`

- Strength: description. Class: internal.
- Check idea: none beyond the states themselves; observe that a rule for a state or greater applies to every higher state in the order Down, Attempt, Init, 2-Way, ExStart, Exchange, Loading, Full.

### RFC2328-NBST-2

**The adjacency starts to form when the neighbor is in state ExStart.**

> "The adjacency starts to form when the neighbor is in
>         state ExStart." — §10.1, `rfc2328.txt:4127-4128`

- Strength: description. Class: wire.
- Check idea: bring a neighbor from 2-Way to ExStart. Observe that the first Database Description packet leaves the router at this point and not earlier.

### RFC2328-NBST-3

**When the master/slave status is known, the neighbor moves to Exchange and the router starts to use it in the flooding procedure.**

> "After the two routers discover their
>         master/slave status, the state transitions to Exchange.  At this
>         point the neighbor starts to be used in the flooding procedure,
>         and the two neighboring routers begin synchronizing their
>         databases." — §10.1, `rfc2328.txt:4128-4132`

- Strength: description. Class: end-to-end.
- Check idea: flood a new LSA while the neighbor is in state Exchange. Observe that the router sends the LSA to this neighbor in a Link State Update packet.

### RFC2328-NBST-4

**When the synchronization is finished, the neighbor is in state Full, and the adjacency appears in the LSAs.**

> "When this synchronization is finished, the neighbor
>         is in state Full and we say that the two routers are fully
>         adjacent.  At this point the adjacency is listed in LSAs." — §10.1, `rfc2328.txt:4132-4134`

- Strength: description. Class: wire.
- Check idea: complete a database exchange. Observe that the Router-LSA of the router lists the adjacency only after the neighbor reaches state Full.

### RFC2328-NBST-5

**Down is the initial state of a neighbor conversation and means that the router received no recent information from the neighbor.**

> "Down
>             This is the initial state of a neighbor conversation.  It
>             indicates that there has been no recent information received
>             from the neighbor." — §10.1, `rfc2328.txt:4141-4144`

- Strength: description. Class: internal.
- Check idea: create a neighbor conversation and observe that it starts in state Down, with no packet received from the neighbor.

### RFC2328-NBST-6

**On NBMA networks, the router may still send Hello packets to Down neighbors, at a reduced frequency.**

> "On NBMA networks, Hello packets may
>             still be sent to "Down" neighbors, although at a reduced
>             frequency (see Section 9.5.1)." — §10.1, `rfc2328.txt:4144-4146`

- Strength: may. Class: wire.
- Check idea: on an NBMA network with a neighbor in state Down, observe the Hello packets that the router sends to this neighbor at a rate lower than the HelloInterval.

### RFC2328-NBST-7

**Attempt is valid only for neighbors on NBMA networks; the router sends them Hello packets at intervals of HelloInterval.**

> "Attempt
>             This state is only valid for neighbors attached to NBMA
>             networks.  It indicates that no recent information has been
>             received from the neighbor, but that a more concerted effort
>             should be made to contact the neighbor.  This is done by
>             sending the neighbor Hello packets at intervals of
>             HelloInterval (see Section 9.5.1)." — §10.1, `rfc2328.txt:4233-4239`

- Strength: description. Class: wire.
- Check idea: on an NBMA network, put a neighbor in state Attempt. Observe Hello packets to this neighbor at intervals of HelloInterval. On a broadcast network, observe that no neighbor enters Attempt.

### RFC2328-NBST-8

**In state Init, the router has seen a Hello packet from the neighbor but is not in the Hello packet of the neighbor.**

> "Init
>             In this state, an Hello packet has recently been seen from
>             the neighbor.  However, bidirectional communication has not
>             yet been established with the neighbor (i.e., the router
>             itself did not appear in the neighbor's Hello packet)." — §10.1, `rfc2328.txt:4241-4245`

- Strength: description. Class: internal.
- Check idea: send the router a Hello packet that does not list the router. Observe that the neighbor state is Init.

### RFC2328-NBST-9

**The router lists in its Hello packets the neighbors in state Init or higher.**

> "All
>             neighbors in this state (or higher) are listed in the Hello
>             packets sent from the associated interface." — §10.1, `rfc2328.txt:4245`, `rfc2328.txt:4255-4256`

- Strength: description. Class: wire.
- Check idea: bring a neighbor to state Init. Observe that the Hello packets of the router list the Router ID of this neighbor.

### RFC2328-NBST-10

**In state 2-Way, communication is bidirectional, and the router selects the (Backup) Designated Router from the neighbors in state 2-Way or greater.**

> "2-Way
>             In this state, communication between the two routers is
>             bidirectional.  This has been assured by the operation of
>             the Hello Protocol.  This is the most advanced state short
>             of beginning adjacency establishment.  The (Backup)
>             Designated Router is selected from the set of neighbors in
>             state 2-Way or greater." — §10.1, `rfc2328.txt:4258-4264`

- Strength: description. Class: end-to-end.
- Check idea: on a broadcast network, add a neighbor that is in state Init and one that is in state 2-Way. Observe that only the neighbor in state 2-Way or greater can be elected Designated Router.

### RFC2328-NBST-11

**ExStart decides the master and the initial DD sequence number; neighbors in ExStart or greater are adjacencies.**

> "ExStart
>             This is the first step in creating an adjacency between the
>             two neighboring routers.  The goal of this step is to decide
>             which router is the master, and to decide upon the initial
>             DD sequence number.  Neighbor conversations in this state or
>             greater are called adjacencies." — §10.1, `rfc2328.txt:4266-4271`

- Strength: description. Class: wire.
- Check idea: bring up an adjacency. Observe that, in state ExStart, the Database Description packets fix the master and the first DD sequence number.

### RFC2328-NBST-12

**In state Exchange, the router describes its whole database in Database Description packets, each with a DD sequence number and an explicit acknowledgment.**

> "Exchange
>             In this state the router is describing its entire link state
>             database by sending Database Description packets to the
>             neighbor.  Each Database Description Packet has a DD
>             sequence number, and is explicitly acknowledged." — §10.1, `rfc2328.txt:4273-4277`

- Strength: description. Class: wire.
- Check idea: observe the Exchange state. Check that every Database Description packet has a DD sequence number and that each is answered by a packet with the same number.

### RFC2328-NBST-13

**In state Exchange, only one Database Description packet is outstanding at a time.**

> "Only one
>             Database Description Packet is allowed outstanding at any
>             one time." — §10.1, `rfc2328.txt:4277-4279`

- Strength: may (is allowed). Class: wire.
- Check idea: make the database large enough for several Database Description packets. Observe that the master sends the next packet only after it receives the answer to the previous one.

### RFC2328-NBST-14

**In state Exchange, the router may send Link State Request packets for newer LSAs of the neighbor.**

> "In this state, Link State Request Packets may
>             also be sent asking for the neighbor's more recent LSAs." — §10.1, `rfc2328.txt:4279-4280`

- Strength: may. Class: wire.
- Check idea: in state Exchange, list in a Database Description packet an LSA that is newer than the one of the router. Observe a Link State Request packet for it before the exchange ends.

### RFC2328-NBST-15

**The flooding procedure uses adjacencies in state Exchange or greater, and they carry all types of OSPF packets.**

> "All adjacencies in Exchange state or greater are used by the
>             flooding procedure.  In fact, these adjacencies are fully
>             capable of transmitting and receiving all types of OSPF
>             routing protocol packets." — §10.1, `rfc2328.txt:4281-4284`

- Strength: description. Class: end-to-end.
- Check idea: flood an LSA when one neighbor is in state Exchange and another is in state 2-Way. Observe the Link State Update packet on the adjacency in Exchange and none on the 2-Way neighbor.

### RFC2328-NBST-16

**In state Loading, the router sends Link State Request packets for the newer LSAs found in Exchange.**

> "Loading
>             In this state, Link State Request packets are sent to the
>             neighbor asking for the more recent LSAs that have been
>             discovered (but not yet received) in the Exchange state." — §10.1, `rfc2328.txt:4286-4289`

- Strength: description. Class: wire.
- Check idea: end the exchange with LSAs still to load. Observe Link State Request packets that name those LSAs while the neighbor is in state Loading.

### RFC2328-NBST-17

**In state Full, the neighbors are fully adjacent, and the adjacency appears in router-LSAs and network-LSAs.**

> "Full
>             In this state, the neighboring routers are fully adjacent.
>             These adjacencies will now appear in router-LSAs and
>             network-LSAs." — §10.1, `rfc2328.txt:4291-4294`

- Strength: description. Class: wire.
- Check idea: bring a neighbor to state Full. Observe the adjacency in the Router-LSA, and for a Designated Router in the Network-LSA, of the router.

### RFC2328-NBST-18

**HelloReceived means that the router received a Hello packet from the neighbor.**

> "HelloReceived
>             An Hello packet has been received from the neighbor." — §10.2, `rfc2328.txt:4312-4313`

- Strength: description. Class: internal.
- Check idea: send a valid Hello packet from a neighbor. Observe the state change that the neighbor state machine gives for HelloReceived.

### RFC2328-NBST-19

**Start tells the router to send Hello packets at intervals of HelloInterval; only neighbors on NBMA networks get it.**

> "Start
>             This is an indication that Hello Packets should now be sent
>             to the neighbor at intervals of HelloInterval seconds.  This
>             event is generated only for neighbors associated with NBMA
>             networks." — §10.2, `rfc2328.txt:4315-4319`

- Strength: should. Class: internal.
- Check idea: on an NBMA network, bring an interface up with a configured neighbor. Observe Hello packets to the neighbor every HelloInterval seconds. On other network types, observe no such event.

### RFC2328-NBST-20

**2-WayReceived means that the router sees itself in a Hello packet of the neighbor.**

> "2-WayReceived
>             Bidirectional communication has been realized between the
>             two neighboring routers.  This is indicated by the router
>             seeing itself in the neighbor's Hello packet." — §10.2, `rfc2328.txt:4321-4324`

- Strength: description. Class: internal.
- Check idea: send a Hello packet that lists the router. Observe that the neighbor state moves on from Init.

### RFC2328-NBST-21

**NegotiationDone means that the master/slave relationship and the DD sequence numbers are agreed, and it starts the exchange of Database Description packets.**

> "NegotiationDone
>             The Master/Slave relationship has been negotiated, and DD
>             sequence numbers have been exchanged.  This signals the
>             start of the sending/receiving of Database Description
>             packets." — §10.2, `rfc2328.txt:4326-4330`

- Strength: description. Class: internal.
- Check idea: complete the negotiation in state ExStart. Observe that the neighbor enters Exchange and that Database Description packets with LSA headers follow.

### RFC2328-NBST-22

**ExchangeDone means that both routers sent a full sequence of Database Description packets.**

> "ExchangeDone
>             Both routers have successfully transmitted a full sequence
>             of Database Description packets.  Each router now knows what
>             parts of its link state database are out of date." — §10.2, `rfc2328.txt:4333-4336`

- Strength: description. Class: internal.
- Check idea: finish the exchange of Database Description packets in both directions. Observe that the neighbor leaves state Exchange.

### RFC2328-NBST-23

**BadLSReq means that the router received a Link State Request for an LSA that is not in its database, which is an error of the database exchange.**

> "BadLSReq
>             A Link State Request has been received for an LSA not
>             contained in the database.  This indicates an error in the
>             Database Exchange process." — §10.2, `rfc2328.txt:4340-4343`

- Strength: description. Class: error-signal.
- Check idea: send the router a Link State Request packet for an LSA that it does not have. Observe that the neighbor state falls back to ExStart.

### RFC2328-NBST-24

**Loading Done means that the link state request list is empty after the database exchange.**

> "Loading Done
>             Link State Updates have been received for all out-of-date
>             portions of the database.  This is indicated by the Link
>             state request list becoming empty after the Database
>             Exchange process has completed." — §10.2, `rfc2328.txt:4345-4346`, `rfc2328.txt:4355-4357`

- Strength: description. Class: internal.
- Check idea: send Link State Update packets for all requested LSAs. Observe that the neighbor moves from Loading to Full.

### RFC2328-NBST-25

**AdjOK? means that the router must decide whether to establish or keep an adjacency with the neighbor.**

> "AdjOK?
>             A decision must be made as to whether an adjacency should be
>             established/maintained with the neighbor.  This event will
>             start some adjacencies forming, and destroy others." — §10.2, `rfc2328.txt:4359-4362`

- Strength: must. Class: internal.
- Check idea: change the Designated Router of a broadcast network. Observe that the router starts or ends adjacencies according to the new Designated Router.

### RFC2328-NBST-26

**SeqNumberMismatch means that a Database Description packet has an unexpected DD sequence number, an unexpected I bit, or Options that differ from the last packet.**

> "SeqNumberMismatch
>             A Database Description packet has been received that either
>             a) has an unexpected DD sequence number, b) unexpectedly has
>             the Init bit set or c) has an Options field differing from
>             the last Options field received in a Database Description
>             packet." — §10.2, `rfc2328.txt:4370-4375`

- Strength: description. Class: error-signal.
- Check idea: in state Exchange, send a Database Description packet with a wrong DD sequence number, with the I bit set, or with different Options. Observe that the neighbor falls back to ExStart in each case.

### RFC2328-NBST-27

**1-Way means that the router received a Hello packet from the neighbor that does not mention the router.**

> "1-Way
>             An Hello packet has been received from the neighbor, in
>             which the router is not mentioned.  This indicates that
>             communication with the neighbor is not bidirectional." — §10.2, `rfc2328.txt:4378-4381`

- Strength: description. Class: internal.
- Check idea: send a Hello packet that does not list the router, to a neighbor in state 2-Way or greater. Observe that the neighbor state falls back to Init.

### RFC2328-NBST-28

**KillNbr forces the neighbor to Down, as all communication with the neighbor is impossible.**

> "KillNbr
>             This  is  an  indication that  all  communication  with  the
>             neighbor  is now  impossible,  forcing  the  neighbor  to
>             revert  to  Down  state." — §10.2, `rfc2328.txt:4383-4386`

- Strength: description. Class: internal.
- Check idea: raise KillNbr for a neighbor in state Full. Observe that the neighbor state is Down.

### RFC2328-NBST-29

**The InactivityTimer event means that no Hello packet came recently, and the neighbor reverts to Down.**

> "InactivityTimer
>             The inactivity Timer has fired.  This means that no Hello
>             packets have been seen recently from the neighbor.  The
>             neighbor reverts to Down state." — §10.2, `rfc2328.txt:4388-4391`

- Strength: description. Class: internal.
- Check idea: stop the Hello packets of a neighbor in state Full. Observe that the neighbor is Down after RouterDeadInterval seconds.

### RFC2328-NBST-30

**LLDown is an indication from the lower level protocols that the neighbor is unreachable, and it forces the neighbor to Down.**

> "LLDown
>             This is an indication from the lower level protocols that
>             the neighbor is now unreachable." — §10.2, `rfc2328.txt:4393-4395`

and

> "This event
>             forces the neighbor into Down state." — §10.2, `rfc2328.txt:4405-4406`

- Strength: description. Class: internal.
- Check idea: take the link layer connection to the neighbor down. Observe that the neighbor state is Down at once, without wait for the Inactivity Timer.

### RFC2328-NBST-31

**A change of neighbor state may cause the router to run the Designated Router election again.**

> "When a neighbor's state changes, it may be necessary to rerun
>         the Designated Router election algorithm.  This is determined by
>         whether the interface NeighborChange event is generated (see
>         Section 9.2)." — §10.3, `rfc2328.txt:4419-4422`

- Strength: description. Class: end-to-end.
- Check idea: on a broadcast network, bring a neighbor to 2-Way. Observe that the router runs the election again and may change the Designated Router in its Hello packets.

### RFC2328-NBST-32

**When the router is the Designated Router, a change of neighbor state may cause a new network-LSA.**

> "Also, if the Interface is in DR state (the router
>         is itself Designated Router), changes in neighbor state may
>         cause a new network-LSA to be originated (see Section 12.4)." — §10.3, `rfc2328.txt:4422-4424`

- Strength: description. Class: wire.
- Check idea: make the router the Designated Router, then bring a new neighbor to state Full. Observe a new Network-LSA that lists the new neighbor.

### RFC2328-NBST-33

**The neighbor state machine invokes the interface state machine as a scheduled task.**

> "When the neighbor state machine needs to invoke the interface
>         state machine, it should be done as a scheduled task (see
>         Section 4.4).  This simplifies things, by ensuring that neither
>         state machine will be executed recursively." — §10.3, `rfc2328.txt:4426-4429`

- Strength: should. Class: internal.
- Check idea: none observable on a link; observe only that a neighbor event that triggers an interface event does not start the interface state machine inside the neighbor state machine.

### RFC2328-NBST-34

**State Down, event Start: the neighbor moves to Attempt, the router sends a Hello packet and starts the Inactivity Timer.**

> "State(s):  Down
>
>             Event:  Start
>
>         New state:  Attempt
>
>            Action:  Send an Hello Packet to the neighbor (this neighbor
>                     is always associated with an NBMA network) and start
>                     the Inactivity Timer for the neighbor." — §10.3, `rfc2328.txt:4432-4440`

- Strength: description. Class: wire.
- Check idea: on an NBMA network, raise Start for a neighbor in state Down. Observe a Hello packet to the neighbor, state Attempt, and the Inactivity Timer running.

### RFC2328-NBST-35

**State Attempt, event HelloReceived: the neighbor moves to Init and the router restarts the Inactivity Timer.**

> "State(s):  Attempt
>
>             Event:  HelloReceived
>
>         New state:  Init
>
>            Action:  Restart the Inactivity Timer for the neighbor, since
>                     the neighbor has now been heard from." — §10.3, `rfc2328.txt:4445`, `rfc2328.txt:4455-4460`

- Strength: description. Class: internal.
- Check idea: send a Hello packet from an NBMA neighbor in state Attempt. Observe state Init and a new Inactivity Timer of RouterDeadInterval seconds.

### RFC2328-NBST-36

**State Down, event HelloReceived: the neighbor moves to Init and the router starts the Inactivity Timer.**

> "State(s):  Down
>
>             Event:  HelloReceived
>
>         New state:  Init
>
>            Action:  Start the Inactivity Timer for the neighbor." — §10.3, `rfc2328.txt:4463-4469`

- Strength: description. Class: internal.
- Check idea: send a Hello packet from a new neighbor. Observe state Init, and observe that the router declares the neighbor Down when no further Hello packet arrives within RouterDeadInterval seconds.

### RFC2328-NBST-37

**State Init or greater, event HelloReceived: the state does not change and the router restarts the Inactivity Timer.**

> "State(s):  Init or greater
>
>             Event:  HelloReceived
>
>         New state:  No state change.
>
>            Action:  Restart the Inactivity Timer for the neighbor, since
>                     the neighbor has again been heard from." — §10.3, `rfc2328.txt:4474-4481`

- Strength: description. Class: internal.
- Check idea: send Hello packets at intervals shorter than RouterDeadInterval. Observe that the neighbor stays up and the state does not change.

### RFC2328-NBST-38

**State Init, event 2-WayReceived: the router decides whether an adjacency is needed; if not, the new state is 2-Way.**

> "State(s):  Init
>
>             Event:  2-WayReceived
>
>         New state:  Depends upon action routine.
>
>            Action:  Determine whether an adjacency should be established
>                     with the neighbor (see Section 10.4).  If not, the
>                     new neighbor state is 2-Way." — §10.3, `rfc2328.txt:4484-4492`

- Strength: description. Class: end-to-end.
- Check idea: on a broadcast network, send a Hello packet that lists the router from a neighbor that is neither Designated Router nor Backup Designated Router, while the router is neither. Observe that the neighbor stays in state 2-Way and no Database Description packet follows.

### RFC2328-NBST-39

**State Init, event 2-WayReceived, adjacency needed: the neighbor moves to ExStart and the router increments the DD sequence number.**

> "Otherwise (an adjacency should be established) the
>                     neighbor state transitions to ExStart.  Upon
>                     entering this state, the router increments the DD
>                     sequence number in the neighbor data structure." — §10.3, `rfc2328.txt:4494-4496`, `rfc2328.txt:4505`

- Strength: description. Class: wire.
- Check idea: bring up an adjacency. Observe that the DD sequence number in the first Database Description packet is one more than the stored value.

### RFC2328-NBST-40

**For the first adjacency attempt, the DD sequence number should get a unique value.**

> "If
>                     this is the first time that an adjacency has been
>                     attempted, the DD sequence number should be assigned
>                     some unique value (like the time of day clock)." — §10.3, `rfc2328.txt:4505-4508`

- Strength: should. Class: wire.
- Check idea: bring up the first adjacency of the router several times, with a restart in between. Observe that the DD sequence numbers of the first Database Description packets differ.

### RFC2328-NBST-41

**On entry to ExStart, the router declares itself master and sends Database Description packets with the I, M and MS bits set.**

> "It
>                     then declares itself master (sets the master/slave
>                     bit to master), and starts sending Database
>                     Description Packets, with the initialize (I), more
>                     (M) and master (MS) bits set." — §10.3, `rfc2328.txt:4508-4512`

- Strength: description. Class: wire.
- Check idea: bring up an adjacency. Observe that the first Database Description packet of the router has the I, M and MS bits set.

### RFC2328-NBST-42

**The first Database Description packet should carry no LSA headers.**

> "This Database
>                     Description Packet should be otherwise empty." — §10.3, `rfc2328.txt:4512-4513`

- Strength: should. Class: wire.
- Check idea: observe the first Database Description packet of the router in state ExStart. Check that it has no LSA header.

### RFC2328-NBST-43

**The router should retransmit this Database Description packet at intervals of RxmtInterval until the next state is entered.**

> "This Database
>                     Description Packet should be retransmitted
>                     at intervals of RxmtInterval until the next state is
>                     entered (see Section 10.8)." — §10.3, `rfc2328.txt:4513-4516`

- Strength: should. Class: wire.
- Check idea: do not answer the first Database Description packet. Observe that the router sends it again every RxmtInterval seconds, until the neighbor leaves ExStart.

### RFC2328-NBST-44

**State ExStart, event NegotiationDone: the neighbor moves to Exchange, and the router must list its whole area database in the Database summary list.**

> "State(s):  ExStart
>
>             Event:  NegotiationDone
>
>         New state:  Exchange
>
>            Action:  The router must list the contents of its entire area
>                     link state database in the neighbor Database summary
>                     list." — §10.3, `rfc2328.txt:4519-4527`

- Strength: must. Class: internal.
- Check idea: complete the negotiation for a router with a database of several LSAs. Observe that the Database Description packets list the headers of all LSAs of the area.

### RFC2328-NBST-45

**The area database for the Database summary list has the router-LSAs, network-LSAs and summary-LSAs of the area and the AS-external-LSAs of the global structure.**

> "The area link state database consists of the
>                     router-LSAs, network-LSAs and summary-LSAs contained
>                     in the area structure, along with the AS-external-
>                     LSAs contained in the global structure." — §10.3, `rfc2328.txt:4527-4530`

- Strength: description. Class: wire.
- Check idea: load a database with all four LSA types in a normal area. Observe the headers of all four types in the Database Description packets.

### RFC2328-NBST-46

**The router leaves AS-external-LSAs out of the Database summary list of a virtual neighbor.**

> "AS-
>                     external-LSAs are omitted from a virtual neighbor's
>                     Database summary list." — §10.3, `rfc2328.txt:4530-4532`

- Strength: description. Class: wire.
- Check idea: hold AS-external-LSAs in the database and bring up a virtual adjacency. Observe that no AS-external-LSA header appears in the Database Description packets.

### RFC2328-NBST-47

**The router leaves AS-external-LSAs out of the Database summary list when the area is a stub area.**

> "AS-external-LSAs are omitted
>                     from the Database summary list if the area has been
>                     configured as a stub (see Section 3.6)." — §10.3, `rfc2328.txt:4532-4534`

- Strength: description. Class: wire.
- Check idea: hold AS-external-LSAs in the database and bring up an adjacency in a stub area. Observe that no AS-external-LSA header appears in the Database Description packets.

### RFC2328-NBST-48

**LSAs of age MaxAge go to the Link state retransmission list of the neighbor and not to the Database summary list.**

> "LSAs whose
>                     age is equal to MaxAge are instead added to the
>                     neighbor's Link state retransmission list." — §10.3, `rfc2328.txt:4534-4536`

- Strength: description. Class: wire.
- Check idea: hold an LSA of age MaxAge when a neighbor enters Exchange. Observe that its header is not in the Database Description packets, and that the router sends it in a Link State Update packet.

### RFC2328-NBST-49

**The router sends a summary of the Database summary list in Database Description packets with DD sequence numbers, each explicitly acknowledged.**

> "A
>                     summary of the Database summary list will be sent to
>                     the neighbor in Database Description packets.  Each
>                     Database Description Packet has a DD sequence
>                     number, and is explicitly acknowledged." — §10.3, `rfc2328.txt:4536-4540`

- Strength: description. Class: wire.
- Check idea: observe the exchange. Check that the LSA headers of the database arrive in Database Description packets and that each packet gets an answer with its DD sequence number.

### RFC2328-NBST-50

**Only one Database Description packet is outstanding at any one time.**

> "Only one
>                     Database Description Packet is allowed outstanding
>                     at any one time." — §10.3, `rfc2328.txt:4540-4542`

- Strength: may (is allowed). Class: wire.
- Check idea: use a database that needs several Database Description packets. Observe that the router sends the next packet only after it gets the answer to the last one.

### RFC2328-NBST-51

**State Exchange, event ExchangeDone: if the Link state request list is empty, the new state is Full.**

> "State(s):  Exchange
>
>             Event:  ExchangeDone
>
>         New state:  Depends upon action routine.
>
>            Action:  If the neighbor Link state request list is empty,
>                     the new neighbor state is Full.  No other action is
>                     required.  This is an adjacency's final state." — §10.3, `rfc2328.txt:4555-4563`

- Strength: description. Class: end-to-end.
- Check idea: exchange two identical databases. Observe that the neighbor goes from Exchange to Full and the router sends no Link State Request packet.

### RFC2328-NBST-52

**State Exchange, event ExchangeDone: if the Link state request list is not empty, the new state is Loading and the router sends Link State Request packets.**

> "Otherwise, the new neighbor state is Loading.  Start
>                     (or continue) sending Link State Request packets to
>                     the neighbor (see Section 10.9)." — §10.3, `rfc2328.txt:4565-4567`

- Strength: description. Class: wire.
- Check idea: exchange databases where the neighbor holds a newer LSA. Observe state Loading and Link State Request packets for that LSA.

### RFC2328-NBST-53

**The Link State Request packets ask for the more recent LSAs that were found in Exchange and are on the Link state request list.**

> "These are requests
>                     for the neighbor's more recent LSAs (which were
>                     discovered but not yet received in the Exchange
>                     state).  These LSAs are listed in the Link state
>                     request list associated with the neighbor." — §10.3, `rfc2328.txt:4567-4571`

- Strength: description. Class: wire.
- Check idea: compare the LSAs of the Link State Request packets with the newer LSAs that the neighbor listed in its Database Description packets. They must be the same set.

### RFC2328-NBST-54

**State Loading, event Loading Done: the neighbor moves to Full and no other action is needed.**

> "State(s):  Loading
>
>             Event:  Loading Done
>
>         New state:  Full
>
>            Action:  No action required.  This is an adjacency's final
>                     state." — §10.3, `rfc2328.txt:4574-4581`

- Strength: description. Class: internal.
- Check idea: deliver all requested LSAs in Link State Update packets. Observe that the neighbor moves from Loading to Full.

### RFC2328-NBST-55

**State 2-Way, event AdjOK?: if no adjacency is needed, the state stays 2-Way.**

> "State(s):  2-Way
>
>             Event:  AdjOK?
>
>         New state:  Depends upon action routine.
>
>            Action:  Determine whether an adjacency should be formed with
>                     the neighboring router (see Section 10.4).  If not,
>                     the neighbor state remains at 2-Way." — §10.3, `rfc2328.txt:4584-4592`

- Strength: description. Class: end-to-end.
- Check idea: change the Designated Router so that the neighbor is not Designated Router or Backup Designated Router. Observe that the neighbor stays in state 2-Way and the router sends no Database Description packet.

### RFC2328-NBST-56

**State 2-Way, event AdjOK?, adjacency needed: the neighbor moves to ExStart and the router does the actions of state Init with event 2-WayReceived.**

> "Otherwise,
>                     transition the neighbor state to ExStart and perform
>                     the actions associated with the above state machine
>                     entry for state Init and event 2-WayReceived." — §10.3, `rfc2328.txt:4592-4595`

- Strength: description. Class: wire.
- Check idea: make the router or the neighbor the Designated Router while the neighbor is in state 2-Way. Observe that the router sends a Database Description packet with the I, M and MS bits set.

### RFC2328-NBST-57

**State ExStart or greater, event AdjOK?: if the adjacency is still wanted, nothing changes.**

> "State(s):  ExStart or greater
>
>             Event:  AdjOK?
>
>         New state:  Depends upon action routine.
>
>            Action:  Determine whether the neighboring router should
>                     still be adjacent.  If yes, there is no state change
>                     and no further action is necessary." — §10.3, `rfc2328.txt:4605-4613`

- Strength: description. Class: internal.
- Check idea: cause an AdjOK? event for a neighbor that stays adjacent. Observe that the neighbor state does not change.

### RFC2328-NBST-58

**State ExStart or greater, event AdjOK?, adjacency no longer wanted: the router destroys the adjacency, the state is 2-Way, and it clears the three lists.**

> "Otherwise, the (possibly partially formed) adjacency
>                     must be destroyed.  The neighbor state transitions
>                     to 2-Way.  The Link state retransmission list,
>                     Database summary list and Link state request list
>                     are cleared of LSAs." — §10.3, `rfc2328.txt:4615-4619`

- Strength: must. Class: end-to-end.
- Check idea: change the Designated Router so that an adjacent neighbor is no longer needed. Observe state 2-Way, no more packets of the database exchange or retransmissions to this neighbor.

### RFC2328-NBST-59

**State Exchange or greater, event SeqNumberMismatch: the router tears down the adjacency, moves to ExStart, and clears the three lists.**

> "State(s):  Exchange or greater
>
>             Event:  SeqNumberMismatch
>
>         New state:  ExStart
>
>            Action:  The (possibly partially formed) adjacency is torn
>                     down, and then an attempt is made at
>                     reestablishment.  The neighbor state first
>                     transitions to ExStart.  The Link state
>                     retransmission list, Database summary list and Link
>                     state request list are cleared of LSAs." — §10.3, `rfc2328.txt:4622-4633`

- Strength: description. Class: end-to-end.
- Check idea: send a Database Description packet with a wrong DD sequence number in state Exchange. Observe state ExStart and no more retransmissions or requests from the old lists.

### RFC2328-NBST-60

**After SeqNumberMismatch, the router increments the DD sequence number, declares itself master, and sends an empty Database Description packet with the I, M and MS bits set.**

> "Then the
>                     router increments the DD sequence number in the
>                     neighbor data structure, declares itself master
>                     (sets the master/slave bit to master), and starts
>                     sending Database Description Packets, with the
>                     initialize (I), more (M) and master (MS) bits set.
>                     This Database Description Packet should be otherwise
>                     empty (see Section 10.8)." — §10.3, `rfc2328.txt:4633-4640`

- Strength: should. Class: wire.
- Check idea: after the mismatch, observe a Database Description packet with the I, M and MS bits set, a higher DD sequence number than before, and no LSA header.

### RFC2328-NBST-61

**State Exchange or greater, event BadLSReq: the action is the same as for SeqNumberMismatch.**

> "State(s):  Exchange or greater
>
>             Event:  BadLSReq" — §10.3, `rfc2328.txt:4643-4645`

and

> "New state:  ExStart
>
>            Action:  The action for event BadLSReq is exactly the same as
>                     for the neighbor event SeqNumberMismatch.  The
>                     (possibly partially formed) adjacency is torn down,
>                     and then an attempt is made at reestablishment." — §10.3, `rfc2328.txt:4655-4661`

- Strength: description. Class: end-to-end.
- Check idea: send a Link State Request packet for an LSA that the router does not have. Observe state ExStart and a new Database Description packet with the I, M and MS bits set.

### RFC2328-NBST-62

**Any state, event KillNbr: the neighbor moves to Down, the router clears the three lists and disables the Inactivity Timer.**

> "State(s):  Any state
>
>             Event:  KillNbr
>
>         New state:  Down
>
>            Action:  The Link state retransmission list, Database summary
>                     list and Link state request list are cleared of
>                     LSAs.  Also, the Inactivity Timer is disabled." — §10.3, `rfc2328.txt:4666-4674`

- Strength: description. Class: internal.
- Check idea: raise KillNbr for a neighbor in state Full. Observe state Down, no retransmissions, and no firing of the Inactivity Timer later.

### RFC2328-NBST-63

**Any state, event LLDown: the neighbor moves to Down, the router clears the three lists and disables the Inactivity Timer.**

> "State(s):  Any state
>
>             Event:  LLDown
>
>         New state:  Down
>
>            Action:  The Link state retransmission list, Database summary
>                     list and Link state request list are cleared of
>                     LSAs.  Also, the Inactivity Timer is disabled." — §10.3, `rfc2328.txt:4677-4685`

- Strength: description. Class: internal.
- Check idea: take the link layer down for a neighbor in state Full. Observe state Down and no retransmissions to the neighbor.

### RFC2328-NBST-64

**Any state, event InactivityTimer: the neighbor moves to Down and the router clears the three lists.**

> "State(s):  Any state
>
>             Event:  InactivityTimer
>
>         New state:  Down
>
>            Action:  The Link state retransmission list, Database summary
>                     list and Link state request list are cleared of
>                     LSAs." — §10.3, `rfc2328.txt:4688-4696`

- Strength: description. Class: end-to-end.
- Check idea: stop the Hello packets of a neighbor in state Full. After RouterDeadInterval seconds, observe state Down and that the router stops retransmissions to it.

### RFC2328-NBST-65

**State 2-Way or greater, event 1-WayReceived: the neighbor moves to Init and the router clears the three lists.**

> "State(s):  2-Way or greater
>
>             Event:  1-WayReceived
>
>         New state:  Init
>
>            Action:  The Link state retransmission list, Database summary
>                     list and Link state request list are cleared of
>                     LSAs." — §10.3, `rfc2328.txt:4705-4713`

- Strength: description. Class: end-to-end.
- Check idea: send a Hello packet without the router in it, from a neighbor in state Full. Observe state Init, and the neighbor is dropped from the Hello packets of the router only when it is below Init.

### RFC2328-NBST-66

**State 2-Way or greater, event 2-WayReceived: no state change and no action.**

> "State(s):  2-Way or greater
>
>             Event:  2-WayReceived
>
>         New state:  No state change.
>
>            Action:  No action required." — §10.3, `rfc2328.txt:4716-4722`

- Strength: description. Class: internal.
- Check idea: send a Hello packet that lists the router, from a neighbor in state 2-Way or greater. Observe that the neighbor state does not change.

### RFC2328-NBST-67

**State Init, event 1-WayReceived: no state change and no action.**

> "State(s):  Init
>
>             Event:  1-WayReceived
>
>         New state:  No state change.
>
>            Action:  No action required." — §10.3, `rfc2328.txt:4725-4731`

- Strength: description. Class: internal.
- Check idea: send a Hello packet without the router in it, from a neighbor in state Init. Observe that the neighbor stays in state Init.

## ADJW: Whether to become adjacent

### RFC2328-ADJW-1

**Routers on point-to-point networks, Point-to-MultiPoint networks and virtual links always become adjacent.**

> "Routers connected by point-to-point networks,
>         Point-to-MultiPoint networks and virtual links always become
>         adjacent." — §10.4, `rfc2328.txt:4737-4739`

- Strength: must (always). Class: wire.
- Check idea: connect two routers by a point-to-point network, then by a Point-to-MultiPoint network, then by a virtual link. Observe that the neighbors reach state Full in each case.

### RFC2328-ADJW-2

**On broadcast and NBMA networks, every router becomes adjacent to the Designated Router and to the Backup Designated Router.**

> "On broadcast and NBMA networks, all routers become
>         adjacent to both the Designated Router and the Backup Designated
>         Router." — §10.4, `rfc2328.txt:4739-4741`

- Strength: description. Class: wire.
- Check idea: on a broadcast network with one Designated Router, one Backup Designated Router and other routers, observe that every other router reaches state Full with both of them.

### RFC2328-ADJW-3

**The router decides on an adjacency when two-way communication starts and when the Designated Router or Backup Designated Router changes.**

> "The adjacency-forming decision occurs in two places in the
>         neighbor state machine.  First, when bidirectional communication
>         is initially established with the neighbor, and secondly, when
>         the identity of the attached network's (Backup) Designated" — §10.4, `rfc2328.txt:4743-4746`

and

> "Router changes." — §10.4, `rfc2328.txt:4755`

- Strength: description. Class: end-to-end.
- Check idea: change the Designated Router of a broadcast network after the neighbors reach 2-Way. Observe that the router starts or ends adjacencies according to the new Designated Router.

### RFC2328-ADJW-4

**When the router decides not to form an adjacency, the neighbor communication stops at 2-Way.**

> "If the decision is made to not attempt an
>         adjacency, the state of the neighbor communication stops at 2-
>         Way." — §10.4, `rfc2328.txt:4755-4757`

- Strength: description. Class: end-to-end.
- Check idea: on a broadcast network, observe two routers that are neither Designated Router nor Backup Designated Router. Check that their neighbor state stays 2-Way and that they exchange no Database Description packet.

### RFC2328-ADJW-5

**The router should form an adjacency with a bidirectional neighbor on a point-to-point network, a Point-to-MultiPoint network or a virtual link.**

> "An adjacency should be established with a bidirectional neighbor
>         when at least one of the following conditions holds:" — §10.4, `rfc2328.txt:4759-4760`

and

> "o   The underlying network type is point-to-point" — §10.4, `rfc2328.txt:4763`

and

> "o   The underlying network type is Point-to-MultiPoint" — §10.4, `rfc2328.txt:4765`

and

> "o   The underlying network type is virtual link" — §10.4, `rfc2328.txt:4767`

- Strength: should. Class: end-to-end.
- Check idea: bring a bidirectional neighbor up on each of the three network types. Observe a Database Description packet with the I, M and MS bits set for each.

### RFC2328-ADJW-6

**The router should form an adjacency with a bidirectional neighbor when the router or the neighbor is the Designated Router or the Backup Designated Router.**

> "o   The router itself is the Designated Router" — §10.4, `rfc2328.txt:4769`

and

> "o   The router itself is the Backup Designated Router" — §10.4, `rfc2328.txt:4771`

and

> "o   The neighboring router is the Designated Router" — §10.4, `rfc2328.txt:4773`

and

> "o   The neighboring router is the Backup Designated Router" — §10.4, `rfc2328.txt:4775`

- Strength: should. Class: end-to-end.
- Check idea: on a broadcast network, test the four cases in turn. Observe a Database Description packet to the neighbor in each case, and none when none of the four holds.

## RHELLO: Receiving Hello packets

### RFC2328-RHELLO-1

**The router compares the Network Mask, HelloInterval and RouterDeadInterval of a received Hello packet with the values of the receiving interface.**

> "header.  Next, the values of the Network Mask, HelloInterval,
> and RouterDeadInterval fields in the received Hello packet must
> be checked against the values configured for the receiving
> interface.  Any mismatch causes processing to stop and the" — §10.5, `rfc2328.txt:4784-4787`

- Strength: must. Class: end-to-end.
- Check idea: Send a Hello packet with a HelloInterval that differs from the interface value. Observe that the router creates no neighbor.

### RFC2328-RHELLO-2

**The router drops a Hello packet when one of these three fields differs.**

> "interface.  Any mismatch causes processing to stop and the
> packet to be dropped.  In other words, the above fields are" — §10.5, `rfc2328.txt:4787-4788`

- Strength: description. Class: end-to-end.
- Check idea: Send a Hello packet with a wrong Network Mask on a broadcast network, then one with a wrong RouterDeadInterval. Observe that the neighbor stays unknown in both cases.

### RFC2328-RHELLO-3

**On a point-to-point network and on a virtual link, the router ignores the Network Mask of a received Hello packet.**

> "there is one exception to the above rule: on point-to-point
> networks and on virtual links, the Network Mask in the received
> Hello Packet should be ignored." — §10.5, `rfc2328.txt:4790-4792`

- Strength: should. Class: end-to-end.
- Check idea: Send a Hello packet with a different Network Mask on a point-to-point link. Observe that the router accepts the packet and forms the neighbor.

### RFC2328-RHELLO-4

**The E-bit of the Options field of a received Hello packet matches the ExternalRoutingCapability of the area of the receiving interface.**

> "could be the backbone).  The setting of the E-bit found in the
> Hello Packet's Options field must match this area's" — §10.5, `rfc2328.txt:4795-4796`
> and
> "ExternalRoutingCapability.  If AS-external-LSAs are not flooded" — §10.5, `rfc2328.txt:4805`

- Strength: must. Class: end-to-end.
- Check idea: Send a Hello packet with the wrong E-bit. Observe that the router does not accept it.

### RFC2328-RHELLO-5

**In a stub area the E-bit must be clear in received Hello packets; otherwise it must be set; a mismatch drops the packet.**

> "ExternalRoutingCapability.  If AS-external-LSAs are not flooded
> into/throughout the area (i.e, the area is a "stub") the E-bit
> must be clear in received Hello Packets, otherwise the E-bit
> must be set.  A mismatch causes processing to stop and the
> packet to be dropped.  The setting of the rest of the bits in" — §10.5, `rfc2328.txt:4805-4809`

- Strength: must. Class: end-to-end.
- Check idea: Send to a router in a stub area a Hello packet with the E-bit set. Observe that the router drops it. Repeat in a normal area with the E-bit clear.

### RFC2328-RHELLO-6

**The router ignores the other bits of the Options field of a received Hello packet.**

> "packet to be dropped.  The setting of the rest of the bits in
> the Hello Packet's Options field should be ignored." — §10.5, `rfc2328.txt:4809-4810`

- Strength: should. Class: end-to-end.
- Check idea: Send a Hello packet with an unknown Options bit set. Observe that the router still accepts the packet.

### RFC2328-RHELLO-7

**On a broadcast, Point-to-MultiPoint or NBMA network, the router identifies the sender of a Hello packet by the IP source address.**

> "the receiving interface connects to a broadcast, Point-to-
> MultiPoint or NBMA network the source is identified by the IP
> source address found in the Hello's IP header.  If the receiving" — §10.5, `rfc2328.txt:4814-4816`

- Strength: description. Class: internal.
- Check idea: Send Hello packets from one Router ID with two different IP source addresses on a broadcast network. Observe two separate neighbors.

### RFC2328-RHELLO-8

**On a point-to-point link or a virtual link, the router identifies the sender of a Hello packet by the Router ID in the OSPF header.**

> "source address found in the Hello's IP header.  If the receiving
> interface connects to a point-to-point link or a virtual link,
> the source is identified by the Router ID found in the Hello's
> OSPF packet header.  The interface's current list of neighbors" — §10.5, `rfc2328.txt:4816-4819`

- Strength: description. Class: internal.
- Check idea: Send Hello packets with the same Router ID and different IP source addresses on a point-to-point link. Observe one neighbor.

### RFC2328-RHELLO-9

**The router creates a neighbor when a Hello packet matches no existing neighbor.**

> "is contained in the interface's data structure.  If a matching
> neighbor structure cannot be found, (i.e., this is the first
> time the neighbor has been detected), one is created.  The" — §10.5, `rfc2328.txt:4820-4822`

- Strength: description. Class: internal.
- Check idea: Send the first Hello packet from a new router. Observe that the router lists this neighbor afterwards.

### RFC2328-RHELLO-10

**The initial state of a newly created neighbor is Down.**

> "time the neighbor has been detected), one is created.  The
> initial state of a newly created neighbor is set to Down." — §10.5, `rfc2328.txt:4822-4823`

- Strength: description. Class: internal.
- Check idea: Send the first Hello packet from a new router. Observe that the neighbor state starts from Down, before the HelloReceived event moves it.

### RFC2328-RHELLO-11

**On a broadcast, Point-to-MultiPoint or NBMA network, the router sets the Neighbor ID to the Router ID of the OSPF header.**

> "When receiving an Hello Packet from a neighbor on a broadcast,
> Point-to-MultiPoint or NBMA network, set the neighbor
> structure's Neighbor ID equal to the Router ID found in the
> packet's OSPF header.  For these network types, the neighbor" — §10.5, `rfc2328.txt:4825-4828`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet on a broadcast network. Observe that the neighbor appears with the Router ID of the packet.

### RFC2328-RHELLO-12

**For these network types the router copies the Router Priority, the Designated Router field and the Backup Designated Router field of the Hello packet to the neighbor, and notes changes.**

> "packet's OSPF header.  For these network types, the neighbor
> structure's Router Priority field, Neighbor's Designated Router
> field, and Neighbor's Backup Designated Router field are also
> set equal to the corresponding fields found in the received
> Hello Packet; changes in these fields should be noted for
> possible use in the steps below.  When receiving an Hello on a" — §10.5, `rfc2328.txt:4828-4833`

- Strength: should. Class: internal.
- Check idea: Change the priority in a later Hello packet. Observe that the router starts a new Designated Router election.

### RFC2328-RHELLO-13

**On a point-to-point network, but not on a virtual link, the router sets the Neighbor IP address to the IP source address of the Hello packet.**

> "possible use in the steps below.  When receiving an Hello on a
> point-to-point network (but not on a virtual link) set the
> neighbor structure's Neighbor IP address to the packet's IP
> source address." — §10.5, `rfc2328.txt:4833-4836`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet on a point-to-point link. Observe that the router later sends unicast packets to the IP source address of that Hello packet.

### RFC2328-RHELLO-14

**Each Hello packet causes the neighbor state machine to run with the event HelloReceived.**

> "o   Each Hello Packet causes the neighbor state machine to be
> executed with the event HelloReceived." — §10.5, `rfc2328.txt:4855-4856`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet to a router in state Down. Observe that the neighbor state leaves Down.

### RFC2328-RHELLO-15

**If the router is in the neighbor list of the Hello packet, the neighbor state machine runs with the event 2-WayReceived.**

> "o   Then the list of neighbors contained in the Hello Packet is
> examined.  If the router itself appears in this list, the
> neighbor state machine should be executed with the event 2-
> WayReceived.  Otherwise, the neighbor state machine should" — §10.5, `rfc2328.txt:4858-4861`

- Strength: should. Class: internal.
- Check idea: Send a Hello packet that lists the router. Observe that the neighbor state goes beyond Init.

### RFC2328-RHELLO-16

**If the router is not in the neighbor list, the neighbor state machine runs with the event 1-WayReceived, and the processing of the packet stops.**

> "WayReceived.  Otherwise, the neighbor state machine should
> be executed with the event 1-WayReceived, and the processing
> of the packet stops." — §10.5, `rfc2328.txt:4861-4863`

- Strength: should. Class: internal.
- Check idea: Send a Hello packet that does not list the router. Observe that the neighbor state is Init and that the router starts no Designated Router change from this packet.

### RFC2328-RHELLO-17

**A change of the Router Priority of the neighbor schedules the interface event NeighborChange.**

> "o   Next, if a change in the neighbor's Router Priority field
> was noted, the receiving interface's state machine is
> scheduled with the event NeighborChange." — §10.5, `rfc2328.txt:4865-4867`

- Strength: description. Class: internal.
- Check idea: Raise the priority of the neighbor in a Hello packet. Observe that the router runs a Designated Router election.

### RFC2328-RHELLO-18

**When the neighbor declares itself Designated Router, declares no Backup Designated Router, and the interface is in state Waiting, the router schedules the interface event BackupSeen.**

> "o   If the neighbor is both declaring itself to be Designated
> Router (Hello Packet's Designated Router field = Neighbor IP
> address) and the Backup Designated Router field in the
> packet is equal to 0.0.0.0 and the receiving interface is in
> state Waiting, the receiving interface's state machine is
> scheduled with the event BackupSeen.  Otherwise, if the" — §10.5, `rfc2328.txt:4869-4874`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet with the Designated Router field equal to the sender and a Backup Designated Router field of 0.0.0.0 to a router in state Waiting. Observe that the Waiting period ends.

### RFC2328-RHELLO-19

**Otherwise, when the neighbor starts or stops declaring itself Designated Router, the router schedules the interface event NeighborChange.**

> "scheduled with the event BackupSeen.  Otherwise, if the
> neighbor is declaring itself to be Designated Router and it
> had not previously, or the neighbor is not declaring itself
> Designated Router where it had previously, the receiving
> interface's state machine is scheduled with the event
> NeighborChange." — §10.5, `rfc2328.txt:4874-4879`

- Strength: description. Class: internal.
- Check idea: Let a neighbor stop declaring itself Designated Router in its Hello packets. Observe that the router runs a Designated Router election.

### RFC2328-RHELLO-20

**When the neighbor declares itself Backup Designated Router and the interface is in state Waiting, the router schedules the interface event BackupSeen.**

> "o   If the neighbor is declaring itself to be Backup Designated
> Router (Hello Packet's Backup Designated Router field =
> Neighbor IP address) and the receiving interface is in state
> Waiting, the receiving interface's state machine is
> scheduled with the event BackupSeen.  Otherwise, if the" — §10.5, `rfc2328.txt:4881-4885`

- Strength: description. Class: internal.
- Check idea: Send a Hello packet with the Backup Designated Router field equal to the sender to a router in state Waiting. Observe that the Waiting period ends.

### RFC2328-RHELLO-21

**Otherwise, when the neighbor starts or stops declaring itself Backup Designated Router, the router schedules the interface event NeighborChange.**

> "scheduled with the event BackupSeen.  Otherwise, if the
> neighbor is declaring itself to be Backup Designated Router
> and it had not previously, or the neighbor is not declaring
> itself Backup Designated Router where it had previously, the
> receiving interface's state machine is scheduled with the
> event NeighborChange." — §10.5, `rfc2328.txt:4885-4890`

- Strength: description. Class: internal.
- Check idea: Let a neighbor stop declaring itself Backup Designated Router in its Hello packets. Observe that the router runs a Designated Router election.

### RFC2328-RHELLO-22

**On an NBMA network, the receipt of a Hello packet may cause the router to send a Hello packet back to the neighbor.**

> "On NBMA networks, receipt of an Hello Packet may also cause an
> Hello Packet to be sent back to the neighbor in response. See
> Section 9.5.1 for more details." — §10.5, `rfc2328.txt:4892-4894`

- Strength: may. Class: wire.
- Check idea: Send a Hello packet to a router on an NBMA network. Observe whether the router sends a Hello packet to that neighbor at once.

## RDD: Receiving Database Description packets

### RFC2328-RDD-1

**The router saves the I, M and MS bits, the Options field and the DD sequence number of an accepted Database Description packet as the last received packet.**

> "If a Database Description packet is accepted, the following
> packet fields should be saved in the corresponding neighbor data
> structure under "last received Database Description packet":
> the packet's initialize(I), more (M) and master(MS) bits,
> Options field, and DD sequence number. If these fields are set" — §10.6, `rfc2328.txt:4915-4919`

- Strength: should. Class: internal.
- Check idea: Accept a Database Description packet. Send the same packet again. Observe that the router treats the second one as a duplicate.

### RFC2328-RDD-2

**Two consecutive Database Description packets with identical I, M, MS bits, Options field and DD sequence number make the second one a duplicate.**

> "Options field, and DD sequence number. If these fields are set
> identically in two consecutive Database Description packets
> received from the neighbor, the second Database Description
> packet is considered to be a "duplicate" in the processing
> described below." — §10.6, `rfc2328.txt:4919-4923`

- Strength: description. Class: internal.
- Check idea: Send the same Database Description packet twice. Observe that the router handles the second as a duplicate.

### RFC2328-RDD-3

**The router rejects a Database Description packet whose Interface MTU is larger than the router can accept without fragmentation.**

> "If the Interface MTU field in the Database Description packet
> indicates an IP datagram size that is larger than the router can
> accept on the receiving interface without fragmentation, the
> Database Description packet is rejected.  Otherwise, if the" — §10.6, `rfc2328.txt:4925-4928`

- Strength: description. Class: end-to-end.
- Check idea: Send a Database Description packet with a very large Interface MTU. Observe that the neighbor does not leave ExStart.

### RFC2328-RDD-4

**In neighbor state Down the router rejects the Database Description packet.**

> "Down
> The packet should be rejected." — §10.6, `rfc2328.txt:4931-4932`

- Strength: should. Class: end-to-end.
- Check idea: Send a Database Description packet from a neighbor in state Down. Observe that the router sends no reply.

### RFC2328-RDD-5

**In neighbor state Attempt the router rejects the Database Description packet.**

> "Attempt
> The packet should be rejected." — §10.6, `rfc2328.txt:4934-4935`

- Strength: should. Class: end-to-end.
- Check idea: Send a Database Description packet from a neighbor in state Attempt. Observe that the router sends no reply.

### RFC2328-RDD-6

**In neighbor state Init the neighbor state machine runs with the event 2-WayReceived.**

> "Init
> The neighbor state machine should be executed with the event
> 2-WayReceived.  This causes an immediate state change to
> either state 2-Way or state ExStart. If the new state is" — §10.6, `rfc2328.txt:4937-4940`

- Strength: should. Class: internal.
- Check idea: Send a Database Description packet from a neighbor in state Init. Observe a change to state 2-Way or ExStart.

### RFC2328-RDD-7

**If the new state is ExStart, the router continues with the packet as in state ExStart.**

> "either state 2-Way or state ExStart. If the new state is
> ExStart, the processing of the current packet should then
> continue in this new state by falling through to case
> ExStart below." — §10.6, `rfc2328.txt:4940-4943`

- Strength: should. Class: internal.
- Check idea: Send a Database Description packet from a neighbor in state Init when an adjacency is needed. Observe that the router answers it as in state ExStart.

### RFC2328-RDD-8

**In neighbor state 2-Way the router ignores the Database Description packet.**

> "The packet should be ignored.  Database Description Packets
> are used only for the purpose of bringing up adjacencies.[7]" — §10.6, `rfc2328.txt:4956-4957`

- Strength: should. Class: end-to-end.
- Check idea: Send a Database Description packet from a neighbor in state 2-Way. Observe that the router sends no reply.

### RFC2328-RDD-9

**In state ExStart, a packet that matches one of the two cases below runs the event NegotiationDone, records its Options field in the Neighbor Options field, and is accepted as next in sequence.**

> "If the received packet matches one of the following cases,
> then the neighbor state machine should be executed with the
> event NegotiationDone (causing the state to transition to
> Exchange), the packet's Options field should be recorded in
> the neighbor structure's Neighbor Options field and the
> packet should be accepted as next in sequence and processed
> further (see below).  Otherwise, the packet should be" — §10.6, `rfc2328.txt:4960-4966`

- Strength: should. Class: internal.
- Check idea: Send a matching Database Description packet in state ExStart. Observe that the neighbor state becomes Exchange.

### RFC2328-RDD-10

**In state ExStart, the router ignores a packet that matches neither case.**

> "further (see below).  Otherwise, the packet should be
> ignored." — §10.6, `rfc2328.txt:4966-4967`

- Strength: should. Class: end-to-end.
- Check idea: Send a Database Description packet that matches neither case in state ExStart. Observe that the neighbor state stays ExStart.

### RFC2328-RDD-11

**If the I, M and MS bits are set, the packet is empty, and the Router ID of the neighbor is larger than the Router ID of the router, the router becomes the slave.**

> "o   The initialize(I), more (M) and master(MS) bits are set,
> the contents of the packet are empty, and the neighbor's
> Router ID is larger than the router's own.  In this case
> the router is now Slave.  Set the master/slave bit to" — §10.6, `rfc2328.txt:4969-4972`

- Strength: description. Class: internal.
- Check idea: Send an empty Database Description packet with I, M and MS set from a neighbor with a larger Router ID. Observe that the router replies as the slave.

### RFC2328-RDD-12

**The slave sets the master/slave bit to slave and copies the DD sequence number of the master to the neighbor.**

> "the router is now Slave.  Set the master/slave bit to
> slave, and set the neighbor data structure's DD sequence
> number to that specified by the master." — §10.6, `rfc2328.txt:4972-4974`

- Strength: description. Class: wire.
- Check idea: Send the packet of the previous case. Observe that the reply has the MS bit clear and the DD sequence number of the master.

### RFC2328-RDD-13

**If the I and MS bits are off, the DD sequence number equals the neighbor DD sequence number and the Router ID of the neighbor is smaller, the router is the master.**

> "o   The initialize(I) and master(MS) bits are off, the
> packet's DD sequence number equals the neighbor data
> structure's DD sequence number (indicating
> acknowledgment) and the neighbor's Router ID is smaller
> than the router's own.  In this case the router is
> Master." — §10.6, `rfc2328.txt:4976-4981`

- Strength: description. Class: internal.
- Check idea: Send an acknowledging Database Description packet from a neighbor with a smaller Router ID. Observe that the router continues as the master.

### RFC2328-RDD-14

**In state Exchange the master discards a duplicate Database Description packet.**

> "Duplicate Database Description packets are discarded by the
> master, and cause the slave to retransmit the last Database" — §10.6, `rfc2328.txt:4984-4985`

- Strength: description. Class: wire.
- Check idea: Send a duplicate Database Description packet to the master. Observe that the master sends nothing in reply.

### RFC2328-RDD-15

**In state Exchange the slave retransmits its last Database Description packet when it receives a duplicate.**

> "master, and cause the slave to retransmit the last Database
> Description packet that it had sent. Otherwise (the packet" — §10.6, `rfc2328.txt:4985-4986`

- Strength: description. Class: wire.
- Check idea: Send a duplicate Database Description packet to the slave. Observe that the slave repeats its last packet.

### RFC2328-RDD-16

**If the MS bit is inconsistent with the master/slave state of the connection, the router generates the event SeqNumberMismatch and stops processing the packet.**

> "o   If the state of the MS-bit is inconsistent with the
> master/slave state of the connection, generate the
> neighbor event SeqNumberMismatch and stop processing the
> packet." — §10.6, `rfc2328.txt:4989-4992`

- Strength: description. Class: internal.
- Check idea: Send a Database Description packet with the wrong MS bit in state Exchange. Observe that the neighbor state returns to ExStart.

### RFC2328-RDD-17

**If the I bit is set in state Exchange, the router generates the event SeqNumberMismatch and stops processing the packet.**

> "o   If the initialize(I) bit is set, generate the neighbor
> event SeqNumberMismatch and stop processing the packet." — §10.6, `rfc2328.txt:4994-4995`

- Strength: description. Class: internal.
- Check idea: Send a Database Description packet with the I bit set in state Exchange. Observe that the neighbor state returns to ExStart.

### RFC2328-RDD-18

**If the Options field differs from the Neighbor Options field, the router generates the event SeqNumberMismatch and stops processing the packet.**

> "o   If the packet's Options field indicates a different set
> of optional OSPF capabilities than were previously
> received from the neighbor (recorded in the Neighbor
> Options field of the neighbor structure), generate the
> neighbor event SeqNumberMismatch and stop processing the
> packet." — §10.6, `rfc2328.txt:5005-5010`

- Strength: description. Class: internal.
- Check idea: Send a Database Description packet with changed Options in state Exchange. Observe that the neighbor state returns to ExStart.

### RFC2328-RDD-19

**The router processes Database Description packets in sequence of the DD sequence numbers.**

> "o   Database Description packets must be processed in
> sequence, as indicated by the packets' DD sequence
> numbers. If the router is master, the next packet" — §10.6, `rfc2328.txt:5012-5014`

- Strength: must. Class: end-to-end.
- Check idea: Send Database Description packets out of order. Observe that the router does not process the packet out of sequence.

### RFC2328-RDD-20

**The master expects the next packet to have a DD sequence number equal to the neighbor DD sequence number.**

> "numbers. If the router is master, the next packet
> received should have DD sequence number equal to the DD
> sequence number in the neighbor data structure. If the" — §10.6, `rfc2328.txt:5014-5016`

- Strength: should. Class: wire.
- Check idea: Let the master send a packet with DD sequence number n. Send the reply with n. Observe that the master accepts it.

### RFC2328-RDD-21

**The slave expects the next packet to have a DD sequence number one more than the neighbor DD sequence number.**

> "sequence number in the neighbor data structure. If the
> router is slave, the next packet received should have DD
> sequence number equal to one more than the DD sequence
> number stored in the neighbor data structure. In either" — §10.6, `rfc2328.txt:5016-5019`

- Strength: should. Class: wire.
- Check idea: Let the slave answer a packet with n. Send the next packet with n+1. Observe that the slave accepts it.

### RFC2328-RDD-22

**The router accepts a packet that is next in sequence and processes its contents.**

> "number stored in the neighbor data structure. In either
> case, if the packet is the next in sequence it should be
> accepted and its contents processed as specified below." — §10.6, `rfc2328.txt:5019-5021`

- Strength: should. Class: internal.
- Check idea: Send the next packet in sequence. Observe that the router requests the LSAs that it lacks.

### RFC2328-RDD-23

**Otherwise, the router generates the event SeqNumberMismatch and stops processing the packet.**

> "o   Else, generate the neighbor event SeqNumberMismatch and
> stop processing the packet." — §10.6, `rfc2328.txt:5023-5024`

- Strength: description. Class: internal.
- Check idea: Send a packet with a wrong DD sequence number in state Exchange. Observe that the neighbor state returns to ExStart.

### RFC2328-RDD-24

**In states Loading and Full the Options field of a packet matches the Neighbor Options field.**

> "received should be duplicates (see above).  In particular,
> the packet's Options field should match the set of optional
> OSPF capabilities previously indicated by the neighbor
> (stored in the neighbor structure's Neighbor Options field)." — §10.6, `rfc2328.txt:5029-5032`

- Strength: should. Class: wire.
- Check idea: Send a duplicate packet with the same Options in state Full. Observe that the router does not change state.

### RFC2328-RDD-25

**In states Loading and Full any packet that is not a duplicate, also one with the I bit set, generates the event SeqNumberMismatch.**

> "Any other packets received, including the reception of a
> packet with the Initialize(I) bit set, should generate the
> neighbor event SeqNumberMismatch.[8] Duplicates should be" — §10.6, `rfc2328.txt:5033-5035`

- Strength: description. Class: internal.
- Check idea: Send a Database Description packet with the I bit set in state Full. Observe that the neighbor state returns to ExStart.

### RFC2328-RDD-26

**In states Loading and Full the master discards duplicates.**

> "neighbor event SeqNumberMismatch.[8] Duplicates should be
> discarded by the master.  The slave must respond to" — §10.6, `rfc2328.txt:5035-5036`

- Strength: should. Class: wire.
- Check idea: Send a duplicate packet to the master in state Full. Observe that the master sends nothing.

### RFC2328-RDD-27

**In states Loading and Full the slave responds to a duplicate by repeating its last Database Description packet.**

> "discarded by the master.  The slave must respond to
> duplicates by repeating the last Database Description packet
> that it had sent." — §10.6, `rfc2328.txt:5036-5038`

- Strength: must. Class: wire.
- Check idea: Send a duplicate packet to the slave in state Full. Observe that the slave repeats its last packet.

### RFC2328-RDD-28

**For each LSA in an accepted packet, the router checks the LS type. An unknown LS type, or an AS-external-LSA for a neighbor in a stub area, generates the event SeqNumberMismatch and stops the processing.**

> "follows.  For each LSA listed, the LSA's LS type is checked for
> validity.  If the LS type is unknown (e.g., not one of the LS
> types 1-5 defined by this specification), or if this is an AS-
> external-LSA (LS type = 5) and the neighbor is associated with a" — §10.6, `rfc2328.txt:5043-5046`
> and
> "stub area, generate the neighbor event SeqNumberMismatch and
> stop processing the packet.  Otherwise, the router looks up the" — §10.6, `rfc2328.txt:5055-5056`

- Strength: description. Class: internal.
- Check idea: List an LSA of unknown LS type in a Database Description packet. Observe that the neighbor state returns to ExStart.

### RFC2328-RDD-29

**If the router has no instance of the LSA, or its copy is less recent, the router puts the LSA on the Link state request list.**

> "stop processing the packet.  Otherwise, the router looks up the
> LSA in its database to see whether it also has an instance of
> the LSA.  If it does not, or if the database copy is less recent
> (see Section 13.1), the LSA is put on the Link state request
> list so that it can be requested (immediately or at some later
> time) in Link State Request Packets." — §10.6, `rfc2328.txt:5056-5061`

- Strength: description. Class: internal.
- Check idea: List an LSA that the router lacks, then one with a newer sequence number. Observe a Link State Request packet for both.

### RFC2328-RDD-30

**The master increments the DD sequence number in the neighbor.**

> "Increments the DD sequence number in the neighbor data
> structure.  If the router has already sent its entire" — §10.6, `rfc2328.txt:5069-5070`

- Strength: description. Class: wire.
- Check idea: Let the master accept a packet. Observe that its next packet has a DD sequence number one larger.

### RFC2328-RDD-31

**The master generates ExchangeDone when it has sent all its packets and the accepted packet has M = 0.**

> "structure.  If the router has already sent its entire
> sequence of Database Description Packets, and the just
> accepted packet has the more bit (M) set to 0, the neighbor
> event ExchangeDone is generated.  Otherwise, it should send" — §10.6, `rfc2328.txt:5070-5073`

- Strength: description. Class: internal.
- Check idea: Let the master send its last packet and accept a reply with M = 0. Observe that the neighbor leaves state Exchange.

### RFC2328-RDD-32

**Otherwise, the master sends a new Database Description packet to the slave.**

> "event ExchangeDone is generated.  Otherwise, it should send
> a new Database Description to the slave." — §10.6, `rfc2328.txt:5073-5074`

- Strength: should. Class: wire.
- Check idea: Let the master accept a reply when more packets remain. Observe a new Database Description packet.

### RFC2328-RDD-33

**The slave sets the DD sequence number to the number of the received packet.**

> "Sets the DD sequence number in the neighbor data structure
> to the DD sequence number appearing in the received packet." — §10.6, `rfc2328.txt:5077-5078`

- Strength: description. Class: internal.
- Check idea: Send the slave a packet with DD sequence number n. Observe that the reply carries n.

### RFC2328-RDD-34

**The slave sends a Database Description packet in reply.**

> "The slave must send a Database Description Packet in reply." — §10.6, `rfc2328.txt:5079`

- Strength: must. Class: wire.
- Check idea: Send the next in-sequence packet to the slave. Observe a reply packet.

### RFC2328-RDD-35

**The slave generates ExchangeDone when the received packet and its reply both have M = 0.**

> "If the received packet has the more bit (M) set to 0, and
> the packet to be sent by the slave will also have the M-bit
> set to 0, the neighbor event ExchangeDone is generated." — §10.6, `rfc2328.txt:5080-5082`

- Strength: description. Class: internal.
- Check idea: Send the slave a packet with M = 0 when the slave has nothing more to send. Observe that the neighbor leaves state Exchange.

### RFC2328-RDD-36

**The slave generates ExchangeDone before the master.**

> "Note that the slave always generates this event before the
> master." — §10.6, `rfc2328.txt:5083-5084`

- Strength: description. Class: internal.
- Check idea: Complete an exchange. Observe that the slave leaves state Exchange before the master.

## RLSR: Receiving Link State Request packets

### RFC2328-RLSR-1

**The router accepts a Link State Request packet in neighbor states Exchange, Loading and Full.**

> "Link State Request Packets should be accepted when the neighbor
> is in states Exchange, Loading, or Full.  In all other states
> Link State Request Packets should be ignored." — §10.7, `rfc2328.txt:5092-5094`

- Strength: should. Class: end-to-end.
- Check idea: Send a Link State Request packet from a neighbor in state Exchange. Observe a Link State Update packet.

### RFC2328-RLSR-2

**In all other neighbor states the router ignores a Link State Request packet.**

> "is in states Exchange, Loading, or Full.  In all other states
> Link State Request Packets should be ignored." — §10.7, `rfc2328.txt:5093-5094`

- Strength: should. Class: end-to-end.
- Check idea: Send a Link State Request packet from a neighbor in state 2-Way. Observe that the router sends no Link State Update packet.

### RFC2328-RLSR-3

**The router copies each requested LSA from its database into Link State Update packets for the neighbor.**

> "Each LSA specified in the Link State Request packet should be
> located in the router's database, and copied into Link State
> Update packets for transmission to the neighbor.  These LSAs" — §10.7, `rfc2328.txt:5105-5107`

- Strength: should. Class: wire.
- Check idea: Request an LSA that the router holds. Observe the LSA in a Link State Update packet.

### RFC2328-RLSR-4

**The router does not place these LSAs on the Link state retransmission list of the neighbor.**

> "Update packets for transmission to the neighbor.  These LSAs
> should NOT be placed on the Link state retransmission list for
> the neighbor.  If an LSA cannot be found in the database," — §10.7, `rfc2328.txt:5107-5109`

- Strength: should not. Class: internal.
- Check idea: Request an LSA and send no acknowledgment. Observe that the router does not retransmit the LSA.

### RFC2328-RLSR-5

**If a requested LSA is not in the database, the router generates the neighbor event BadLSReq.**

> "the neighbor.  If an LSA cannot be found in the database,
> something has gone wrong with the Database Exchange process, and
> neighbor event BadLSReq should be generated." — §10.7, `rfc2328.txt:5109-5111`

- Strength: description. Class: internal.
- Check idea: Request an LSA that the router does not hold. Observe that the neighbor state returns to ExStart.

## SDD: Sending Database Description packets

### RFC2328-SDD-1

**The Interface MTU field of a Database Description packet holds the size of the largest IP datagram that the router can send out the interface without fragmentation.**

> "to a neighbor. The Database Description packet's Interface MTU
> field is set to the size of the largest IP datagram that can be
> sent out the sending interface, without fragmentation.  Common" — §10.8, `rfc2328.txt:5117-5119`

- Strength: description. Class: encoding.
- Check idea: Capture a Database Description packet. Compare its Interface MTU field with the interface MTU.

### RFC2328-SDD-2

**The router sets the Interface MTU to 0 in Database Description packets on virtual links.**

> "[Ref22]. Interface MTU should be set to 0 in Database
> Description packets sent over virtual links." — §10.8, `rfc2328.txt:5121-5122`

- Strength: should. Class: encoding.
- Check idea: Capture a Database Description packet on a virtual link. Observe an Interface MTU of 0.

### RFC2328-SDD-3

**The Options field of a Database Description packet holds the optional capabilities of the router.**

> "The router's optional OSPF capabilities (see Section 4.5) are
> transmitted to the neighbor in the Options field of the Database
> Description packet.  The router should maintain the same set of" — §10.8, `rfc2328.txt:5124-5126`

- Strength: description. Class: wire.
- Check idea: Capture a Database Description packet. Compare its Options field with the capabilities of the router.

### RFC2328-SDD-4

**The router keeps the same optional capabilities during the Database Exchange and the flooding procedures.**

> "Description packet.  The router should maintain the same set of
> optional capabilities throughout the Database Exchange and
> flooding procedures.  If for some reason the router's optional" — §10.8, `rfc2328.txt:5126-5128`

- Strength: should. Class: internal.
- Check idea: Observe the Options field in all Database Description packets of one exchange. Observe that it does not change.

### RFC2328-SDD-5

**If the optional capabilities change, the router restarts the Database Exchange by reverting to neighbor state ExStart.**

> "flooding procedures.  If for some reason the router's optional
> capabilities change, the Database Exchange procedure should be
> restarted by reverting to neighbor state ExStart.  One optional" — §10.8, `rfc2328.txt:5128-5130`

- Strength: should. Class: wire.
- Check idea: Change a capability of the router during an exchange. Observe that the router sends new empty Database Description packets with I, M and MS set.

### RFC2328-SDD-6

**The router sets the E-bit if and only if the attached network belongs to a non-stub area.**

> "and A.2). The E-bit should be set if and only if the attached" — §10.8, `rfc2328.txt:5132`

- Strength: should. Class: wire.
- Check idea: Capture Database Description packets in a stub area and in a normal area. Observe the E-bit clear in the first and set in the second.

### RFC2328-SDD-7

**The router sets unrecognized bits of the Options field to zero.**

> "network belongs to a non-stub area. Unrecognized bits in the
> Options field should be set to zero." — §10.8, `rfc2328.txt:5133-5134`

- Strength: should. Class: wire.
- Check idea: Capture a Database Description packet. Observe that all unassigned Options bits are zero.

### RFC2328-SDD-8

**In neighbor state ExStart the router sends empty Database Description packets with the I, M and MS bits set.**

> "neighbor's state.  In state ExStart the router sends empty
> Database Description packets, with the initialize (I), more (M)
> and master (MS) bits set.  These packets are retransmitted every" — §10.8, `rfc2328.txt:5137-5139`

- Strength: description. Class: wire.
- Check idea: Bring up a neighbor. Observe empty Database Description packets with I, M and MS set.

### RFC2328-SDD-9

**The router retransmits these packets every RxmtInterval seconds.**

> "and master (MS) bits set.  These packets are retransmitted every
> RxmtInterval seconds." — §10.8, `rfc2328.txt:5139-5140`

- Strength: description. Class: wire.
- Check idea: Leave the packets unanswered. Observe a retransmission every RxmtInterval seconds.

### RFC2328-SDD-10

**In state Exchange the Database Description packets contain summaries of the link state database of the router.**

> "In state Exchange the Database Description Packets actually
> contain summaries of the link state information contained in the
> router's database.  Each LSA in the area's link-state database" — §10.8, `rfc2328.txt:5142-5144`

- Strength: description. Class: wire.
- Check idea: Capture Database Description packets in state Exchange. Observe LSA headers from the database.

### RFC2328-SDD-11

**Each LSA of the area database at the time of the transition into Exchange goes to the Database summary list of the neighbor.**

> "router's database.  Each LSA in the area's link-state database
> (at the time the neighbor transitions into Exchange state) is
> listed in the neighbor Database summary list.  Each new Database" — §10.8, `rfc2328.txt:5144-5146`

- Strength: description. Class: internal.
- Check idea: Add an LSA to the database after the transition into Exchange. Observe that no Database Description packet of this exchange lists it.

### RFC2328-SDD-12

**Each new Database Description packet copies its DD sequence number from the neighbor and describes the current top of the Database summary list.**

> "listed in the neighbor Database summary list.  Each new Database" — §10.8, `rfc2328.txt:5146`
> and
> "Description Packet copies its DD sequence number from the
> neighbor data structure and then describes the current top of
> the Database summary list.  Items are removed from the Database" — §10.8, `rfc2328.txt:5155-5157`

- Strength: description. Class: wire.
- Check idea: Capture successive packets of one exchange. Observe each DD sequence number and the LSA headers in list order.

### RFC2328-SDD-13

**The router removes items from the Database summary list when the previous packet is acknowledged.**

> "the Database summary list.  Items are removed from the Database
> summary list when the previous packet is acknowledged." — §10.8, `rfc2328.txt:5157-5158`

- Strength: description. Class: internal.
- Check idea: Acknowledge a packet. Observe that the next packet lists the following LSA headers.

### RFC2328-SDD-14

**The master sends a Database Description packet when the slave acknowledges the previous one by echoing the DD sequence number.**

> "Database Description packets are sent when either a) the
> slave acknowledges the previous Database Description packet
> by echoing the DD sequence number or b) RxmtInterval seconds" — §10.8, `rfc2328.txt:5166-5168`

- Strength: description. Class: wire.
- Check idea: Echo the DD sequence number to the master. Observe the next packet of the master.

### RFC2328-SDD-15

**The master retransmits the previous packet when RxmtInterval seconds pass without an acknowledgment.**

> "by echoing the DD sequence number or b) RxmtInterval seconds
> elapse without an acknowledgment, in which case the previous
> Database Description packet is retransmitted." — §10.8, `rfc2328.txt:5168-5170`

- Strength: description. Class: wire.
- Check idea: Give the master no reply. Observe a retransmission of the previous packet after RxmtInterval seconds.

### RFC2328-SDD-16

**The slave sends Database Description packets only in response to packets from the master.**

> "Database Description packets are sent only in response to
> Database Description packets received from the master.  If" — §10.8, `rfc2328.txt:5173-5174`

- Strength: description. Class: wire.
- Check idea: Observe the slave when the master sends nothing. Observe that the slave sends no Database Description packet.

### RFC2328-SDD-17

**The slave sends a new packet for a new packet from the master, and resends the previous packet otherwise.**

> "Database Description packets received from the master.  If
> the Database Description packet received from the master is
> new, a new Database Description packet is sent, otherwise
> the previous Database Description packet is resent." — §10.8, `rfc2328.txt:5174-5177`

- Strength: description. Class: wire.
- Check idea: Send a new packet, then a duplicate to the slave. Observe a new packet, then a repeat of the previous packet.

### RFC2328-SDD-18

**In states Loading and Full the slave resends its last Database Description packet in response to duplicates from the master.**

> "In states Loading and Full the slave must resend its last
> Database Description packet in response to duplicate Database
> Description packets received from the master.  For this reason" — §10.8, `rfc2328.txt:5180-5182`

- Strength: must. Class: wire.
- Check idea: Send a duplicate packet to the slave in state Full. Observe that the slave repeats its last packet.

### RFC2328-SDD-19

**The slave waits RouterDeadInterval seconds before it frees the last Database Description packet.**

> "Description packets received from the master.  For this reason
> the slave must wait RouterDeadInterval seconds before freeing
> the last Database Description packet.  Reception of a Database" — §10.8, `rfc2328.txt:5182-5184`

- Strength: must. Class: internal.
- Check idea: Send a duplicate packet to the slave just before RouterDeadInterval seconds pass. Observe a repeat of the last packet.

### RFC2328-SDD-20

**A Database Description packet from the master after this interval generates the event SeqNumberMismatch.**

> "the last Database Description packet.  Reception of a Database
> Description packet from the master after this interval will
> generate a SeqNumberMismatch neighbor event." — §10.8, `rfc2328.txt:5184-5186`

- Strength: description. Class: internal.
- Check idea: Send a duplicate packet after RouterDeadInterval seconds. Observe that the neighbor state returns to ExStart.

## SLSR: Sending Link State Request packets

### RFC2328-SLSR-1

**In neighbor states Exchange and Loading, the router sends the beginning of the Link state request list in a Link State Request packet.**

> "In neighbor states Exchange or Loading, the Link state request
> list contains a list of those LSAs that need to be obtained from
> the neighbor.  To request these LSAs, a router sends the
> neighbor the beginning of the Link state request list, packaged
> in a Link State Request packet." — §10.9, `rfc2328.txt:5191-5195`

- Strength: description. Class: wire.
- Check idea: Let the router lack an LSA. Observe a Link State Request packet that lists it.

### RFC2328-SLSR-2

**When the neighbor sends the proper Link State Update packets, the router truncates the Link state request list and sends a new Link State Request packet, until the list is empty.**

> "When the neighbor responds to these requests with the proper
> Link State Update packet(s), the Link state request list is
> truncated and a new Link State Request packet is sent.  This
> process continues until the Link state request list becomes
> empty. LSAs on the Link state request list that have been" — §10.9, `rfc2328.txt:5205-5209`

- Strength: description. Class: wire.
- Check idea: Answer each request with the requested LSAs. Observe a new request until all LSAs arrive.

### RFC2328-SLSR-3

**The router packages LSAs that are requested but not received into Link State Request packets and retransmits them every RxmtInterval.**

> "empty. LSAs on the Link state request list that have been
> requested, but not yet received, are packaged into Link State
> Request packets for retransmission at intervals of RxmtInterval." — §10.9, `rfc2328.txt:5209-5211`

- Strength: description. Class: wire.
- Check idea: Give no Link State Update packet. Observe a retransmission of the request every RxmtInterval seconds.

### RFC2328-SLSR-4

**At most one Link State Request packet is outstanding at any one time.**

> "There should be at most one Link State Request packet
> outstanding at any one time." — §10.9, `rfc2328.txt:5212-5213`

- Strength: should. Class: wire.
- Check idea: Let the router lack many LSAs. Observe that it sends the next request only after the reply to the previous one.

### RFC2328-SLSR-5

**When the Link state request list is empty and the neighbor state is Loading, the router generates the event LoadingDone.**

> "When the Link state request list becomes empty, and the neighbor
> state is Loading (i.e., a complete sequence of Database
> Description packets has been sent to and received from the
> neighbor), the Loading Done neighbor event is generated." — §10.9, `rfc2328.txt:5215-5218`

- Strength: description. Class: internal.
- Check idea: Deliver the last requested LSA in state Loading. Observe that the neighbor state becomes Full.

## LSA: The LSA and its header

### RFC2328-LSA-1

**Each router originates one or more LSAs.**

> "Each router in the Autonomous System originates one or more link
> state advertisements (LSAs).  This memo defines five distinct types" — §12, `rfc2328.txt:5711-5712`

- Strength: description. Class: wire.
- Check idea: Start a router. Observe that it sends at least one LSA in a Link State Update packet.

### RFC2328-LSA-2

**Each LSA begins with a standard header of 20 bytes.**

> "Each LSA begins with a standard 20-byte header.  This LSA header is" — §12, `rfc2328.txt:5722`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check that the first 20 bytes are the LSA header.

### RFC2328-LSA-3

**The LS type, Link State ID and Advertising Router fields together identify an LSA.**

> "The LSA header contains the LS type, Link State ID and
> Advertising Router fields.  The combination of these three
> fields uniquely identifies the LSA." — §12.1, `rfc2328.txt:5757-5759`

- Strength: description. Class: internal.
- Check idea: Originate two LSAs that differ in one of these three fields. Check that the routers keep them as two LSAs.

### RFC2328-LSA-4

**A router compares the LS sequence number, LS checksum and LS age to find the more recent instance of an LSA.**

> "There may be several instances of an LSA present in the
> Autonomous System, all at the same time.  It must then be
> determined which instance is more recent.  This determination is
> made by examining the LS sequence, LS checksum and LS age
> fields.  These fields are also contained in the 20-byte LSA
> header." — §12.1, `rfc2328.txt:5761-5766`

- Strength: description. Class: internal.
- Check idea: Send two instances of one LSA with different values in these fields. Check which instance the router keeps.

### RFC2328-LSA-5

**A reference to a specific LSA instance includes the LS sequence number, LS age and LS checksum.**

> "Several of the OSPF packet types list LSAs.  When the instance
> is not important, an LSA is referred to by its LS type, Link
> State ID and Advertising Router (see Link State Request
> Packets).  Otherwise, the LS sequence number, LS age and LS
> checksum fields must also be referenced." — §12.1, `rfc2328.txt:5768-5772`

- Strength: must. Class: wire.
- Check idea: Observe a packet that names a specific instance. Check that it carries all three fields.

### RFC2328-LSA-6

**The LS age is an unsigned 16-bit integer in seconds.**

> "This field is the age of the LSA in seconds.  It should be
> processed as an unsigned 16-bit integer.  It is set to 0" — §12.1.1, `rfc2328.txt:5780-5781`

- Strength: should. Class: encoding.
- Check idea: Send an LSA with an LS age above 32767. Check that the router treats the value as unsigned.

### RFC2328-LSA-7

**An LSA gets the LS age 0 when the router originates it.**

> "processed as an unsigned 16-bit integer.  It is set to 0
> when the LSA is originated.  It must be incremented by" — §12.1.1, `rfc2328.txt:5781-5782`

- Strength: description. Class: wire.
- Check idea: Observe a newly originated LSA. Check that its LS age is 0.

### RFC2328-LSA-8

**The LS age increases by InfTransDelay on every hop of the flooding procedure.**

> "when the LSA is originated.  It must be incremented by
> InfTransDelay on every hop of the flooding procedure.  LSAs" — §12.1.1, `rfc2328.txt:5782-5783`

- Strength: must. Class: wire.
- Check idea: Flood an LSA across one hop. Check that the LS age in the sent copy is larger by InfTransDelay.

### RFC2328-LSA-9

**A router ages an LSA while it holds the LSA in the database.**

> "InfTransDelay on every hop of the flooding procedure.  LSAs
> are also aged as they are held in each router's database." — §12.1.1, `rfc2328.txt:5783-5784`

- Strength: description. Class: internal.
- Check idea: Hold an LSA in the database for some seconds. Check that its LS age grows.

### RFC2328-LSA-10

**The LS age of an LSA never grows past MaxAge.**

> "The age of an LSA is never incremented past MaxAge.  LSAs" — §12.1.1, `rfc2328.txt:5786`

- Strength: must not (never). Class: internal.
- Check idea: Hold an LSA at MaxAge for a long time. Check that the LS age stays at MaxAge.

### RFC2328-LSA-11

**The router does not use an LSA of age MaxAge in the routing table calculation.**

> "The age of an LSA is never incremented past MaxAge.  LSAs
> having age MaxAge are not used in the routing table
> calculation.  When an LSA's age first reaches MaxAge, it is" — §12.1.1, `rfc2328.txt:5786-5788`

- Strength: description. Class: end-to-end.
- Check idea: Age an LSA to MaxAge. Check that the routes from this LSA leave the routing table.

### RFC2328-LSA-12

**The router refloods an LSA when its age first reaches MaxAge.**

> "calculation.  When an LSA's age first reaches MaxAge, it is
> reflooded.  An LSA of age MaxAge is finally flushed from the" — §12.1.1, `rfc2328.txt:5788-5789`

- Strength: description. Class: wire.
- Check idea: Let an LSA age to MaxAge. Observe that the router sends it in a Link State Update packet.

### RFC2328-LSA-13

**The router flushes an LSA of age MaxAge from the database when it is no longer needed for database synchronization.**

> "reflooded.  An LSA of age MaxAge is finally flushed from the
> database when it is no longer needed to ensure database
> synchronization.  For more information on the aging of LSAs," — §12.1.1, `rfc2328.txt:5789-5791`

- Strength: description. Class: internal.
- Check idea: Age an LSA to MaxAge and acknowledge it on all adjacencies. Check that the router removes it.

### RFC2328-LSA-14

**A received instance of age MaxAge is the most recent when sequence number and checksum are the same.**

> "The LS age field is examined when a router receives two
> instances of an LSA, both having identical LS sequence
> numbers and LS checksums.  An instance of age MaxAge is then
> always accepted as most recent; this allows old LSAs to be
> flushed quickly from the routing domain.  Otherwise, if the" — §12.1.1, `rfc2328.txt:5794-5796`, `rfc2328.txt:5805-5806`

- Strength: description. Class: end-to-end.
- Check idea: Send an instance of age MaxAge with the same sequence number and checksum as the stored instance. Check that the router accepts it.

### RFC2328-LSA-15

**When the ages differ by more than MaxAgeDiff, the instance with the smaller age is the most recent.**

> "flushed quickly from the routing domain.  Otherwise, if the
> ages differ by more than MaxAgeDiff, the instance having the
> smaller age is accepted as most recent.[12] See Section 13.1" — §12.1.1, `rfc2328.txt:5806-5808`

- Strength: description. Class: end-to-end.
- Check idea: Send two instances with the same sequence number and checksum and ages that differ by more than MaxAgeDiff. Check that the router keeps the younger instance.

### RFC2328-LSA-16

**The Options field of the LSA header shows the optional capabilities of the LSA.**

> "The Options field in the LSA header indicates which optional
> capabilities are associated with the LSA.  OSPF's optional
> capabilities are described in Section 4.5.  One optional" — §12.1.2, `rfc2328.txt:5814-5816`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs. Check that the header holds an Options field.

### RFC2328-LSA-17

**The specification defines one optional capability in the LSA Options field: the E-bit.**

> "capabilities are described in Section 4.5.  One optional
> capability is defined by this specification, represented by
> the E-bit found in the Options field.  The unrecognized bits" — §12.1.2, `rfc2328.txt:5816-5818`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs. Check that the E-bit is the only defined bit.

### RFC2328-LSA-18

**A router sets unrecognized bits in the LSA Options field to zero.**

> "the E-bit found in the Options field.  The unrecognized bits
> in the Options field should be set to zero." — §12.1.2, `rfc2328.txt:5818-5819`

- Strength: should. Class: wire.
- Check idea: Observe LSAs from the router. Check that all bits except the E-bit are zero.

### RFC2328-LSA-19

**The E-bit shows the ExternalRoutingCapability.**

> "The E-bit represents OSPF's ExternalRoutingCapability.  This
> bit should be set in all LSAs associated with the backbone," — §12.1.2, `rfc2328.txt:5821-5822`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA with the E-bit set. Check that it belongs to an area with external routing.

### RFC2328-LSA-20

**A router sets the E-bit in all LSAs of the backbone and of non-stub areas.**

> "bit should be set in all LSAs associated with the backbone,
> and all LSAs associated with non-stub areas (see Section
> 3.6).  It should also be set in all AS-external-LSAs.  It" — §12.1.2, `rfc2328.txt:5822-5824`

- Strength: should. Class: wire.
- Check idea: Observe LSAs of the backbone and of a non-stub area. Check that the E-bit is 1.

### RFC2328-LSA-21

**A router sets the E-bit in all AS-external-LSAs.**

> "3.6).  It should also be set in all AS-external-LSAs.  It" — §12.1.2, `rfc2328.txt:5824`

- Strength: should. Class: wire.
- Check idea: Observe an AS-external-LSA. Check that the E-bit is 1.

### RFC2328-LSA-22

**A router clears the E-bit in router-LSAs, network-LSAs and summary-LSAs of a stub area.**

> "3.6).  It should also be set in all AS-external-LSAs.  It
> should be reset in all router-LSAs, network-LSAs and
> summary-LSAs associated with a stub area.  For all LSAs, the" — §12.1.2, `rfc2328.txt:5824-5826`

- Strength: should. Class: wire.
- Check idea: Observe these LSAs in a stub area. Check that the E-bit is 0.

### RFC2328-LSA-23

**The E-bit is for information only and does not change the routing table calculation.**

> "summary-LSAs associated with a stub area.  For all LSAs, the
> setting of the E-bit is for informational purposes only; it
> does not affect the routing table calculation." — §12.1.2, `rfc2328.txt:5826-5828`

- Strength: description. Class: end-to-end.
- Check idea: Flip the E-bit of an LSA. Check that the routing table does not change.

### RFC2328-LSA-24

**The LS type field sets the format and the function of the LSA.**

> "The LS type field dictates the format and function of the
> LSA.  LSAs of different types have different names (e.g.," — §12.1.3, `rfc2328.txt:5833-5834`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of each type. Check that the body format matches the LS type.

### RFC2328-LSA-25

**All LSA types except AS-external-LSAs (LS type 5) are flooded in a single area only.**

> "router-LSAs or network-LSAs).  All LSA types defined by this
> memo, except the AS-external-LSAs (LS type = 5), are flooded
> throughout a single area only.  AS-external-LSAs are flooded" — §12.1.3, `rfc2328.txt:5835-5837`

- Strength: description. Class: wire.
- Check idea: Originate a router-LSA in one area. Check that no neighbor in another area receives it.

### RFC2328-LSA-26

**AS-external-LSAs are flooded through the whole Autonomous System, except stub areas.**

> "throughout a single area only.  AS-external-LSAs are flooded
> throughout the entire Autonomous System, excepting stub
> areas (see Section 3.6).  Each separate LSA type is briefly" — §12.1.3, `rfc2328.txt:5837-5839`

- Strength: description. Class: wire.
- Check idea: Originate an AS-external-LSA. Check that routers in non-stub areas receive it and routers in a stub area do not.

### RFC2328-LSA-27

**LS type 1 is the router-LSA.**

> "1         These are the router-LSAs.
> They describe the collected" — §12.1.3, `rfc2328.txt:5859-5860`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check that LS type is 1.

### RFC2328-LSA-28

**LS type 2 is the network-LSA.**

> "2         These are the network-LSAs.
> They describe the set of routers
> attached to the network. For" — §12.1.3, `rfc2328.txt:5865-5867`

- Strength: description. Class: encoding.
- Check idea: Capture a network-LSA. Check that LS type is 2.

### RFC2328-LSA-29

**LS type 3 is a summary-LSA for networks and LS type 4 is a summary-LSA for AS boundary routers.**

> "3 or 4    These are the summary-LSAs.
> They describe inter-area routes,
> and enable the condensation of
> routing information at area
> borders. Originated by area border
> routers, the Type 3 summary-LSAs
> describe routes to networks while the
> Type 4 summary-LSAs describe routes to
> AS boundary routers." — §12.1.3, `rfc2328.txt:5871-5879`

- Strength: description. Class: encoding.
- Check idea: Capture summary-LSAs. Check the LS type 3 and 4 against the destination they describe.

### RFC2328-LSA-30

**LS type 5 is the AS-external-LSA.**

> "5         These are the AS-external-LSAs.
> Originated by AS boundary routers,
> they describe routes
> to destinations external to the
> Autonomous System. A default route for
> the Autonomous System can also be" — §12.1.3, `rfc2328.txt:5881-5886`

- Strength: description. Class: encoding.
- Check idea: Capture an AS-external-LSA. Check that LS type is 5.

### RFC2328-LSA-31

**The Link State ID names the piece of the routing domain that the LSA describes.**

> "This field identifies the piece of the routing domain that
> is being described by the LSA.  Depending on the LSA's LS
> type, the Link State ID takes on the values listed in Table" — §12.1.4, `rfc2328.txt:5844-5846`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of each type. Check the Link State ID against the LS type.

### RFC2328-LSA-32

**In a router-LSA the Link State ID is the Router ID of the originating router.**

> "1         The originating router's Router ID." — §12.1.4, `rfc2328.txt:5909`

- Strength: description. Class: wire.
- Check idea: Observe a router-LSA. Check that the Link State ID equals the Router ID.

### RFC2328-LSA-33

**In a network-LSA the Link State ID is the IP interface address of the Designated Router.**

> "2         The IP interface address of the
> network's Designated Router." — §12.1.4, `rfc2328.txt:5910-5911`

- Strength: description. Class: wire.
- Check idea: Observe a network-LSA. Check that the Link State ID equals the interface address of the Designated Router.

### RFC2328-LSA-34

**In a type 3 summary-LSA the Link State ID is the IP address of the destination network.**

> "3         The destination network's IP address." — §12.1.4, `rfc2328.txt:5912`

- Strength: description. Class: wire.
- Check idea: Observe a type 3 summary-LSA. Check the Link State ID against the destination network.

### RFC2328-LSA-35

**In a type 4 summary-LSA the Link State ID is the Router ID of the described AS boundary router.**

> "4         The Router ID of the described AS
> boundary router." — §12.1.4, `rfc2328.txt:5913-5914`

- Strength: description. Class: wire.
- Check idea: Observe a type 4 summary-LSA. Check the Link State ID against the AS boundary router.

### RFC2328-LSA-36

**In an AS-external-LSA the Link State ID is the IP address of the destination network.**

> "5         The destination network's IP address." — §12.1.4, `rfc2328.txt:5915`

- Strength: description. Class: wire.
- Check idea: Observe an AS-external-LSA. Check the Link State ID against the destination network.

### RFC2328-LSA-37

**The Link State ID of a type 3 summary-LSA or an AS-external-LSA may also have host bits of the destination set.**

> "Actually, for Type 3 summary-LSAs (LS type = 3) and AS-
> external-LSAs (LS type = 5), the Link State ID may
> additionally have one or more of the destination network's
> "host" bits set. For example, when originating an AS-" — §12.1.4, `rfc2328.txt:5895-5896`, `rfc2328.txt:5920-5921`

- Strength: may. Class: wire.
- Check idea: Originate two AS-external-LSAs for networks with the same address and different masks. Check that the Link State IDs differ in host bits.

### RFC2328-LSA-38

**A router uses the network address itself as the Link State ID whenever it can.**

> "range 10.0.0.0 through 10.255.255.255 inclusive (although
> 10.0.0.0 should be used whenever possible). The freedom to" — §12.1.4, `rfc2328.txt:5924-5925`

- Strength: should. Class: wire.
- Check idea: Originate an AS-external-LSA for 10.0.0.0 with mask 255.0.0.0 and no conflict. Check that the Link State ID is 10.0.0.0.

### RFC2328-LSA-39

**For LS type 2, 3 and 5 the router masks the Link State ID with the mask in the LSA body to get the network address.**

> "When the LSA is describing a network (LS type = 2, 3 or 5),
> the network's IP address is easily derived by masking the
> Link State ID with the network/subnet mask contained in the
> body of the LSA.  When the LSA is describing a router (LS" — §12.1.4, `rfc2328.txt:5930-5933`

- Strength: description. Class: internal.
- Check idea: Send such an LSA with host bits set in the Link State ID. Check that the router installs the route for the masked address.

### RFC2328-LSA-40

**For LS type 1 and 4 the Link State ID is always the Router ID of the described router.**

> "body of the LSA.  When the LSA is describing a router (LS
> type = 1 or 4), the Link State ID is always the described
> router's OSPF Router ID." — §12.1.4, `rfc2328.txt:5933-5935`

- Strength: description. Class: wire.
- Check idea: Observe LSAs of type 1 and 4. Check that the Link State ID equals the Router ID.

### RFC2328-LSA-41

**An AS-external-LSA for a default route has Link State ID 0.0.0.0.**

> "When an AS-external-LSA (LS Type = 5) is describing a
> default route, its Link State ID is set to
> DefaultDestination (0.0.0.0)." — §12.1.4, `rfc2328.txt:5937-5939`

- Strength: description. Class: wire.
- Check idea: Originate an AS-external-LSA for the default route. Check that the Link State ID is 0.0.0.0.

### RFC2328-LSA-42

**The Advertising Router field holds the OSPF Router ID of the originator.**

> "This field specifies the OSPF Router ID of the LSA's" — §12.1.5, `rfc2328.txt:5944`

- Strength: description. Class: wire.
- Check idea: Observe LSAs. Check that the Advertising Router equals the Router ID of the originator.

### RFC2328-LSA-43

**In a router-LSA the Advertising Router equals the Link State ID.**

> "originator.  For router-LSAs, this field is identical to the
> Link State ID field.  Network-LSAs are originated by the" — §12.1.5, `rfc2328.txt:5945-5946`

- Strength: description. Class: wire.
- Check idea: Observe a router-LSA. Check that both fields are equal.

### RFC2328-LSA-44

**The Designated Router of the network originates the network-LSA.**

> "Link State ID field.  Network-LSAs are originated by the
> network's Designated Router.  Summary-LSAs originated by" — §12.1.5, `rfc2328.txt:5946`, `rfc2328.txt:5955`

- Strength: description. Class: wire.
- Check idea: Observe a network-LSA. Check that the Advertising Router is the Designated Router.

### RFC2328-LSA-45

**Area border routers originate summary-LSAs.**

> "network's Designated Router.  Summary-LSAs originated by
> area border routers.  AS-external-LSAs are originated by AS" — §12.1.5, `rfc2328.txt:5955-5956`

- Strength: description. Class: wire.
- Check idea: Observe a summary-LSA. Check that the Advertising Router is an area border router.

### RFC2328-LSA-46

**AS boundary routers originate AS-external-LSAs.**

> "area border routers.  AS-external-LSAs are originated by AS
> boundary routers." — §12.1.5, `rfc2328.txt:5956-5957`

- Strength: description. Class: wire.
- Check idea: Observe an AS-external-LSA. Check that the Advertising Router is an AS boundary router.

### RFC2328-LSA-47

**The LS sequence number is a signed 32-bit integer.**

> "The sequence number field is a signed 32-bit integer.  It is" — §12.1.6, `rfc2328.txt:5962`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs. Check that the field is 32 bits wide and compared as signed.

### RFC2328-LSA-48

**The larger sequence number, compared as signed integers, is the more recent LSA.**

> "used to detect old and duplicate LSAs.  The space of
> sequence numbers is linearly ordered.  The larger the
> sequence number (when compared as signed 32-bit integers)
> the more recent the LSA.  To describe to sequence number" — §12.1.6, `rfc2328.txt:5963-5966`

- Strength: description. Class: end-to-end.
- Check idea: Send two instances with sequence numbers 0x7ffffffe and 0x80000001. Check that the router keeps the first.

### RFC2328-LSA-49

**The sequence number 0x80000000 is reserved and is not used.**

> "The sequence number -N (0x80000000) is reserved (and
> unused).  This leaves -N + 1 (0x80000001) as the smallest" — §12.1.6, `rfc2328.txt:5970-5971`

- Strength: description. Class: wire.
- Check idea: Observe all LSAs from the router. Check that no sequence number is 0x80000000.

### RFC2328-LSA-50

**The smallest sequence number is 0x80000001, called InitialSequenceNumber.**

> "unused).  This leaves -N + 1 (0x80000001) as the smallest
> (and therefore oldest) sequence number; this sequence number
> is referred to as the constant InitialSequenceNumber. A" — §12.1.6, `rfc2328.txt:5971-5973`

- Strength: description. Class: encoding.
- Check idea: Observe the first LSA of a router. Check that its sequence number is 0x80000001.

### RFC2328-LSA-51

**A router uses InitialSequenceNumber the first time it originates any LSA.**

> "is referred to as the constant InitialSequenceNumber. A
> router uses InitialSequenceNumber the first time it
> originates any LSA.  Afterwards, the LSA's sequence number" — §12.1.6, `rfc2328.txt:5973-5975`

- Strength: description. Class: wire.
- Check idea: Start a router. Check that its first instance of each LSA has sequence number 0x80000001.

### RFC2328-LSA-52

**The router increments the sequence number each time it originates a new instance of the LSA.**

> "originates any LSA.  Afterwards, the LSA's sequence number
> is incremented each time the router originates a new
> instance of the LSA.  When an attempt is made to increment" — §12.1.6, `rfc2328.txt:5975-5977`

- Strength: description. Class: wire.
- Check idea: Cause a new origination of an LSA. Check that the sequence number grows by one.

### RFC2328-LSA-53

**Before the sequence number passes MaxSequenceNumber, the router flushes the current instance by premature aging and reflooding.**

> "instance of the LSA.  When an attempt is made to increment
> the sequence number past the maximum value of N - 1
> (0x7fffffff; also referred to as MaxSequenceNumber), the
> current instance of the LSA must first be flushed from the
> routing domain.  This is done by prematurely aging the LSA
> (see Section 14.1) and reflooding it.  As soon as this flood" — §12.1.6, `rfc2328.txt:5977-5982`

- Strength: must. Class: wire.
- Check idea: Set the stored sequence number to 0x7fffffff and force a new origination. Check that the router floods the old instance with age MaxAge.

### RFC2328-LSA-54

**After all adjacent neighbors acknowledge the flush, the router originates a new instance with InitialSequenceNumber.**

> "(see Section 14.1) and reflooding it.  As soon as this flood
> has been acknowledged by all adjacent neighbors, a new
> instance can be originated with sequence number of
> InitialSequenceNumber." — §12.1.6, `rfc2328.txt:5982-5985`

- Strength: description. Class: wire.
- Check idea: Acknowledge the flushed instance on all adjacencies. Check that the new instance has sequence number 0x80000001.

### RFC2328-LSA-55

**The router may promote the sequence number of its own LSA when it receives a more recent instance.**

> "The router may be forced to promote the sequence number of
> one of its LSAs when a more recent instance of the LSA is
> unexpectedly received during the flooding process.  This" — §12.1.6, `rfc2328.txt:5987-5989`

- Strength: may. Class: internal.
- Check idea: Send a router a more recent instance of its own LSA. Check that it originates an instance with a larger sequence number.

### RFC2328-LSA-56

**The LS checksum covers the whole LSA except the LS age field.**

> "This field is the checksum of the complete contents of the
> LSA, excepting the LS age field.  The LS age field is" — §12.1.7, `rfc2328.txt:6007-6008`

- Strength: description. Class: encoding.
- Check idea: Change only the LS age of an LSA. Check that the checksum stays valid.

### RFC2328-LSA-57

**The LS checksum is the Fletcher checksum of ISO connectionless datagrams.**

> "updating the checksum.  The checksum used is the same that
> is used for ISO connectionless datagrams; it is commonly
> referred to as the Fletcher checksum.  It is documented in
> Annex B of [Ref6].  The LSA header also contains the length" — §12.1.7, `rfc2328.txt:6010-6013`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check the checksum with the Fletcher algorithm.

### RFC2328-LSA-58

**The checksum covers the LSA length minus the 2 bytes of the LS age field.**

> "Annex B of [Ref6].  The LSA header also contains the length
> of the LSA in bytes; subtracting the size of the LS age
> field (two bytes) yields the amount of data to checksum." — §12.1.7, `rfc2328.txt:6013-6015`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Check that the checksum covers all bytes after the LS age.

### RFC2328-LSA-59

**The LS checksum field cannot be zero.**

> "checksum field cannot take on the value of zero; the" — §12.1.7, `rfc2328.txt:6020`

- Strength: description. Class: encoding.
- Check idea: Observe all LSAs from the router. Check that no LS checksum is 0.

### RFC2328-LSA-60

**A received LSA with LS checksum zero is a checksum failure.**

> "checksum field cannot take on the value of zero; the
> occurrence of such a value should be considered a checksum
> failure.  In other words, calculation of the checksum is not" — §12.1.7, `rfc2328.txt:6020-6022`

- Strength: should. Class: end-to-end.
- Check idea: Send an LSA with LS checksum 0. Check that the router treats it as a checksum failure.

### RFC2328-LSA-61

**The calculation of the checksum is not optional.**

> "failure.  In other words, calculation of the checksum is not
> optional." — §12.1.7, `rfc2328.txt:6022-6023`

- Strength: description. Class: encoding.
- Check idea: Observe LSAs from the router. Check that every checksum is correct.

### RFC2328-LSA-62

**The router checks the LS checksum when it receives an LSA and at times during the aging of the database.**

> "The checksum of an LSA is verified in two cases:  a) when it
> is received in a Link State Update Packet and b) at times
> during the aging of the link state database.  The detection
> of a checksum failure leads to separate actions in each
> case.  See Sections 13 and 14 for more details." — §12.1.7, `rfc2328.txt:6025-6029`

- Strength: description. Class: internal.
- Check idea: Corrupt a received LSA and a stored LSA. Check that the router detects both.

### RFC2328-LSA-63

**When the sequence numbers are equal, the instance with the larger LS checksum is the most recent.**

> "Whenever the LS sequence number field indicates that two
> instances of an LSA are the same, the LS checksum field is
> examined.  If there is a difference, the instance with the
> larger LS checksum is considered to be most recent.[13] See" — §12.1.7, `rfc2328.txt:6031-6034`

- Strength: description. Class: end-to-end.
- Check idea: Send two instances with equal sequence number and different checksums. Check that the router keeps the larger checksum.

## LSDB: The link state database

### RFC2328-LSDB-1

**A router has a separate link state database for each area it belongs to.**

> "A router has a separate link state database for every area to
> which it belongs. All routers belonging to the same area have" — §12.2, `rfc2328.txt:6040-6041`

- Strength: description. Class: internal.
- Check idea: Attach a router to two areas. Check that it keeps the LSAs of each area apart.

### RFC2328-LSDB-2

**All routers in the same area have identical link state databases for the area.**

> "which it belongs. All routers belonging to the same area have
> identical link state databases for the area." — §12.2, `rfc2328.txt:6041-6042`

- Strength: description. Class: internal.
- Check idea: Wait for convergence in one area. Compare the databases of the routers.

### RFC2328-LSDB-3

**The router handles the database of each area separately, and calculates the shortest paths per area.**

> "The databases for each individual area are always dealt with
> separately.  The shortest path calculation is performed
> separately for each area (see Section 16).  Components of the" — §12.2, `rfc2328.txt:6044-6046`

- Strength: description. Class: internal.
- Check idea: Change an LSA in one area. Check that the calculation of the other area does not change.

### RFC2328-LSDB-4

**The router floods components of the area database in the area only.**

> "separately for each area (see Section 16).  Components of the
> area link-state database are flooded throughout the area only." — §12.2, `rfc2328.txt:6046`, `rfc2328.txt:6055`

- Strength: description. Class: wire.
- Check idea: Originate a router-LSA in one area. Check that no neighbor in another area receives it.

### RFC2328-LSDB-5

**When an adjacency of Area A comes up, the routers synchronize only the database of Area A.**

> "area link-state database are flooded throughout the area only.
> Finally, when an adjacency (belonging to Area A) is being
> brought up, only the database for Area A is synchronized between
> the two routers." — §12.2, `rfc2328.txt:6055-6058`

- Strength: description. Class: wire.
- Check idea: Bring up an adjacency of Area A at a router in two areas. Check that the Database Description packets list only LSAs of Area A.

### RFC2328-LSDB-6

**The area database holds router-LSAs, network-LSAs and summary-LSAs.**

> "The area database is composed of router-LSAs, network-LSAs and
> summary-LSAs (all listed in the area data structure).  In" — §12.2, `rfc2328.txt:6060-6061`

- Strength: description. Class: internal.
- Check idea: Inspect the database of an area. Check that it holds these types.

### RFC2328-LSDB-7

**The databases of non-stub areas also hold AS-external-LSAs.**

> "summary-LSAs (all listed in the area data structure).  In
> addition, external routes (AS-external-LSAs) are included in all
> non-stub area databases (see Section 3.6)." — §12.2, `rfc2328.txt:6061-6063`

- Strength: description. Class: internal.
- Check idea: Inspect the database of a non-stub area. Check that AS-external-LSAs are present.

### RFC2328-LSDB-8

**The router can find an LSA in the area database by LS type, Link State ID and Advertising Router.**

> "An implementation of OSPF must be able to access individual
> pieces of an area database.  This lookup function is based on an
> LSA's LS type, Link State ID and Advertising Router.[14] There" — §12.2, `rfc2328.txt:6065-6067`

- Strength: must. Class: internal.
- Check idea: Request a specific LSA by these three fields. Check that the router returns it.

### RFC2328-LSDB-9

**The database holds a single instance, the most up to date, of each LSA.**

> "LSA's LS type, Link State ID and Advertising Router.[14] There
> will be a single instance (the most up-to-date) of each LSA in
> the database.  The database lookup function is invoked during" — §12.2, `rfc2328.txt:6067-6069`

- Strength: description. Class: internal.
- Check idea: Send two instances of an LSA. Check that the router keeps only the newer instance.

### RFC2328-LSDB-10

**The router uses the database lookup during flooding and during the routing table calculation.**

> "the database.  The database lookup function is invoked during
> the LSA flooding procedure (Section 13) and the routing table
> calculation (Section 16).  In addition, using this lookup" — §12.2, `rfc2328.txt:6069-6071`

- Strength: description. Class: internal.
- Check idea: Flood an LSA. Check that the router compares it with the stored instance.

### RFC2328-LSDB-11

**The router can tell from the database whether it originated an LSA and with which sequence number.**

> "calculation (Section 16).  In addition, using this lookup
> function the router can determine whether it has itself ever
> originated a particular LSA, and if so, with what LS sequence
> number." — §12.2, `rfc2328.txt:6071-6074`

- Strength: description. Class: internal.
- Check idea: Send a router a copy of its own old LSA. Check that the router recognizes it as self-originated.

### RFC2328-LSDB-12

**The router adds an LSA to the database when it receives it by flooding or originates it.**

> "An LSA is added to a router's database when either a) it is
> received during the flooding process (Section 13) or b) it is
> originated by the router itself (Section 12.4).  An LSA is" — §12.2, `rfc2328.txt:6076-6078`

- Strength: description. Class: internal.
- Check idea: Receive an LSA by flooding and originate one. Check that both are in the database.

### RFC2328-LSDB-13

**The router deletes an LSA when a newer instance overwrites it, when it originates a newer instance, or when the LSA ages out.**

> "originated by the router itself (Section 12.4).  An LSA is
> deleted from a router's database when either a) it has been
> overwritten by a newer instance during the flooding process
> (Section 13) or b) the router originates a newer instance of one
> of its self-originated LSAs (Section 12.4) or c) the LSA ages
> out and is flushed from the routing domain (Section 14)." — §12.2, `rfc2328.txt:6078-6083`

- Strength: description. Class: internal.
- Check idea: Cause each of the three cases. Check that the old instance leaves the database.

### RFC2328-LSDB-14

**A router that deletes an LSA also removes it from all link state retransmission lists of its neighbors.**

> "Whenever an LSA is deleted from the database it must also be
> removed from all neighbors' Link state retransmission lists (see
> Section 10)." — §12.2, `rfc2328.txt:6084-6086`

- Strength: must. Class: internal.
- Check idea: Delete an LSA that is on a retransmission list. Check that the router stops retransmitting it.

## ORIG: Originating LSAs

### RFC2328-ORIG-1

**Each router originates a router-LSA into each area.**

> "Into any given OSPF area, a router will originate several LSAs.
> Each router originates a router-LSA.  If the router is also the
> Designated Router for any of the area's networks, it will
> originate network-LSAs for those networks." — §12.4, `rfc2328.txt:6135-6138`

- Strength: description. Class: wire.
- Check idea: Observe a router in an area. Check that it floods its router-LSA.

### RFC2328-ORIG-2

**A Designated Router originates network-LSAs for the networks it serves.**

> "Each router originates a router-LSA.  If the router is also the
> Designated Router for any of the area's networks, it will
> originate network-LSAs for those networks." — §12.4, `rfc2328.txt:6136-6138`

- Strength: description. Class: wire.
- Check idea: Make a router the Designated Router of a network. Check that it floods a network-LSA.

### RFC2328-ORIG-3

**An area border router originates a single summary-LSA for each known inter-area destination.**

> "Area border routers originate a single summary-LSA for each
> known inter-area destination.  AS boundary routers originate a" — §12.4, `rfc2328.txt:6140-6141`

- Strength: description. Class: wire.
- Check idea: Observe an area border router. Check that each destination has one summary-LSA.

### RFC2328-ORIG-4

**An AS boundary router originates a single AS-external-LSA for each known external destination.**

> "known inter-area destination.  AS boundary routers originate a
> single AS-external-LSA for each known AS external destination." — §12.4, `rfc2328.txt:6141-6142`

- Strength: description. Class: wire.
- Check idea: Give an AS boundary router several external routes. Check that each route has one AS-external-LSA.

### RFC2328-ORIG-5

**The router advertises destinations one at a time, so a route change floods without the other routes.**

> "Destinations are advertised one at a time so that the change in
> any single route can be flooded without reflooding the entire
> collection of routes.  During the flooding procedure, many LSAs" — §12.4, `rfc2328.txt:6143-6145`

- Strength: description. Class: wire.
- Check idea: Change one external route. Check that only one LSA is flooded.

### RFC2328-ORIG-6

**A single Link State Update packet can carry many LSAs.**

> "collection of routes.  During the flooding procedure, many LSAs
> can be carried by a single Link State Update packet." — §12.4, `rfc2328.txt:6145-6146`

- Strength: description. Class: wire.
- Check idea: Change many LSAs together. Check that one Link State Update packet can carry several LSAs.

### RFC2328-ORIG-7

**A new instance of an LSA has a larger sequence number, LS age 0 and a calculated checksum.**

> "Whenever a new instance of an LSA is originated, its LS sequence
> number is incremented, its LS age is set to 0, its LS checksum
> is calculated, and the LSA is added to the link state database" — §12.4, `rfc2328.txt:6175-6177`

- Strength: description. Class: wire.
- Check idea: Cause a new origination. Check that the sequence number grows, the age is 0 and the checksum is correct.

### RFC2328-ORIG-8

**The router adds the new instance to the link state database and floods it out of the appropriate interfaces.**

> "is calculated, and the LSA is added to the link state database
> and flooded out the appropriate interfaces.  See Section 13.2" — §12.4, `rfc2328.txt:6177-6178`

- Strength: description. Class: internal.
- Check idea: Cause a new origination. Check the database and the Link State Update packets on the links.

### RFC2328-ORIG-9

**Ten events cause the router to originate a new instance of an LSA.**

> "The ten events that can cause a new instance of an LSA to be
> originated are:" — §12.4, `rfc2328.txt:6184-6185`

- Strength: description. Class: internal.
- Check idea: Cause each of the ten events. Check that a new instance results.

### RFC2328-ORIG-10

**When the LS age of a self-originated LSA reaches LSRefreshTime, the router originates a new instance with the same contents.**

> "(1) The LS age field of one of the router's self-originated LSAs
> reaches the value LSRefreshTime. In this case, a new
> instance of the LSA is originated, even though the contents
> of the LSA (apart from the LSA header) will be the same." — §12.4, `rfc2328.txt:6188-6191`

- Strength: description. Class: wire.
- Check idea: Wait for LSRefreshTime. Check that a new instance with a larger sequence number appears.

### RFC2328-ORIG-11

**The router does not refresh an LSA that describes only unreachable destinations. It flushes the LSA.**

> "algorithm.  LSAs that solely describe unreachable
> destinations should not be refreshed, but should instead be
> flushed from the routing domain (see Section 14.1)." — §12.4, `rfc2328.txt:6194-6196`

- Strength: should not. Class: wire.
- Check idea: Make all destinations of an LSA unreachable. Check that the router floods it with age MaxAge at the refresh time.

### RFC2328-ORIG-12

**When the content that an LSA describes changes, the router originates a new LSA.**

> "When whatever is being described by an LSA changes, a new LSA is
> originated.  However, two instances of the same LSA may not be
> originated within the time period MinLSInterval.  This may" — §12.4, `rfc2328.txt:6205-6207`

- Strength: description. Class: wire.
- Check idea: Change a link. Check that a new instance appears.

### RFC2328-ORIG-13

**The router does not originate two instances of the same LSA within MinLSInterval.**

> "originated.  However, two instances of the same LSA may not be
> originated within the time period MinLSInterval.  This may" — §12.4, `rfc2328.txt:6206-6207`

- Strength: must not (may not). Class: wire.
- Check idea: Cause two changes within MinLSInterval. Check that the second instance comes after MinLSInterval.

### RFC2328-ORIG-14

**The router may delay the next instance by up to MinLSInterval.**

> "require that the generation of the next instance be delayed by
> up to MinLSInterval.  The following events may cause the" — §12.4, `rfc2328.txt:6208-6209`

- Strength: may. Class: wire.
- Check idea: Cause a change just after an origination. Check that the new instance comes after a delay of at most MinLSInterval.

### RFC2328-ORIG-15

**A change event causes a new origination if and only if the new LSA content differs.**

> "up to MinLSInterval.  The following events may cause the
> contents of an LSA to change.  These events should cause new
> originations if and only if the contents of the new LSA would be
> different:" — §12.4, `rfc2328.txt:6209-6212`

- Strength: should. Class: wire.
- Check idea: Cause an event that leaves the content unchanged. Check that the router originates no new instance.

### RFC2328-ORIG-16

**Event 2: a change of interface state can cause a new router-LSA.**

> "(2) An interface's state changes (see Section 9.1).  This may
> mean that it is necessary to produce a new instance of the
> router-LSA." — §12.4, `rfc2328.txt:6215-6217`

- Strength: description. Class: wire.
- Check idea: Change an interface state. Check that a new router-LSA appears if its content differs.

### RFC2328-ORIG-17

**Event 3: when the Designated Router of an attached network changes, the router originates a new router-LSA.**

> "(3) An attached network's Designated Router changes.  A new
> router-LSA should be originated.  Also, if the router itself" — §12.4, `rfc2328.txt:6219-6220`

- Strength: should. Class: wire.
- Check idea: Change the Designated Router of a network. Check that the router floods a new router-LSA.

### RFC2328-ORIG-18

**Event 3: a router that becomes the Designated Router originates a network-LSA.**

> "router-LSA should be originated.  Also, if the router itself
> is now the Designated Router, a new network-LSA should be
> produced.  If the router itself is no longer the Designated" — §12.4, `rfc2328.txt:6220-6222`

- Strength: should. Class: wire.
- Check idea: Make the router the Designated Router. Check that it floods a network-LSA.

### RFC2328-ORIG-19

**Event 3: a router that stops being the Designated Router flushes its network-LSA.**

> "produced.  If the router itself is no longer the Designated
> Router, any network-LSA that it might have originated for
> the network should be flushed from the routing domain (see
> Section 14.1)." — §12.4, `rfc2328.txt:6222-6225`

- Strength: should. Class: wire.
- Check idea: Remove the Designated Router role from the router. Check that it floods its network-LSA with age MaxAge.

### RFC2328-ORIG-20

**Event 4: when a neighbor changes to or from the FULL state, the router may originate a new router-LSA.**

> "(4) One of the neighboring routers changes to/from the FULL
> state.  This may mean that it is necessary to produce a new
> instance of the router-LSA.  Also, if the router is itself" — §12.4, `rfc2328.txt:6227-6229`

- Strength: description. Class: wire.
- Check idea: Bring a neighbor to FULL state. Check that a new router-LSA appears.

### RFC2328-ORIG-21

**Event 4: the Designated Router also originates a new network-LSA when a neighbor changes to or from FULL.**

> "instance of the router-LSA.  Also, if the router is itself
> the Designated Router for the attached network, a new
> network-LSA should be produced." — §12.4, `rfc2328.txt:6229-6231`

- Strength: should. Class: wire.
- Check idea: Bring a neighbor to FULL state at a Designated Router. Check that a new network-LSA appears.

### RFC2328-ORIG-22

**Event 5: when an intra-area route changes, an area border router may originate a summary-LSA in each attached area.**

> "(5) An intra-area route has been added/deleted/modified in the
> routing table.  This may cause a new instance of a summary-
> LSA (for this route) to be originated in each attached area
> (possibly including the backbone)." — §12.4, `rfc2328.txt:6237-6240`

- Strength: may. Class: wire.
- Check idea: Change an intra-area route. Check the summary-LSAs in all attached areas.

### RFC2328-ORIG-23

**Event 6: when an inter-area route changes, an area border router may originate a summary-LSA in each attached area.**

> "(6) An inter-area route has been added/deleted/modified in the
> routing table.  This may cause a new instance of a summary-
> LSA (for this route) to be originated in each attached area" — §12.4, `rfc2328.txt:6242-6244`

- Strength: may. Class: wire.
- Check idea: Change an inter-area route. Check the summary-LSAs in the attached areas.

### RFC2328-ORIG-24

**Event 6: the router never originates a summary-LSA for an inter-area route into the backbone.**

> "LSA (for this route) to be originated in each attached area
> (but NEVER for the backbone)." — §12.4, `rfc2328.txt:6244-6245`

- Strength: must not (never). Class: wire.
- Check idea: Change an inter-area route. Check that no summary-LSA for it enters the backbone.

### RFC2328-ORIG-25

**Event 7: a router newly attached to an area originates summary-LSAs for all pertinent intra-area and inter-area routes.**

> "(7) The router becomes newly attached to an area.  The router
> must then originate summary-LSAs into the newly attached
> area for all pertinent intra-area and inter-area routes in
> the router's routing table.  See Section 12.4.3 for more" — §12.4, `rfc2328.txt:6255-6258`

- Strength: must. Class: wire.
- Check idea: Attach an area border router to a new area. Check that it floods the summary-LSAs into that area.

### RFC2328-ORIG-26

**Event 8: when a virtual link changes state, the router may originate a new router-LSA into the Transit area and into the backbone.**

> "(8) When the state of one of the router's configured virtual
> links changes, it may be necessary to originate a new
> router-LSA into the virtual link's Transit area (see the
> discussion of the router-LSA's bit V in Section 12.4.1), as
> well as originating a new router-LSA into the backbone." — §12.4, `rfc2328.txt:6261-6265`

- Strength: description. Class: wire.
- Check idea: Change the state of a virtual link. Check the router-LSAs in the Transit area and the backbone.

### RFC2328-ORIG-27

**Event 9: when an external route changes, an AS boundary router originates a new AS-external-LSA.**

> "(9) An external route gained through direct experience with an
> external routing protocol (like BGP) changes.  This will
> cause an AS boundary router to originate a new instance of
> an AS-external-LSA." — §12.4, `rfc2328.txt:6272-6275`

- Strength: description. Class: wire.
- Check idea: Change an external route. Check that a new AS-external-LSA appears.

### RFC2328-ORIG-28

**Event 10: a router that stops being an AS boundary router flushes all AS-external-LSAs that it originated.**

> "(10)
> A router ceases to be an AS boundary router, perhaps after
> restarting. In this situation the router should flush all
> AS-external-LSAs that it had previously originated.  These
> LSAs can be flushed via the premature aging procedure" — §12.4, `rfc2328.txt:6277-6281`

- Strength: should. Class: wire.
- Check idea: Remove the AS boundary role. Check that the router floods its AS-external-LSAs with age MaxAge.

### RFC2328-ORIG-29

**The router can flush these AS-external-LSAs by premature aging.**

> "AS-external-LSAs that it had previously originated.  These
> LSAs can be flushed via the premature aging procedure
> specified in Section 14.1." — §12.4, `rfc2328.txt:6280-6282`

- Strength: may. Class: wire.
- Check idea: Observe the flush. Check that the LS age is MaxAge.

## RLSA: Router-LSAs

### RFC2328-RLSA-1

**A router originates one router-LSA for each area that it belongs to.**

> "A router originates a router-LSA for each area that it
> belongs to.  Such an LSA describes the collected states of" — §12.4.1, `rfc2328.txt:6293-6294`

- Strength: description. Class: wire.
- Check idea: Attach a router to two areas. Check that it floods one router-LSA into each area.

### RFC2328-RLSA-2

**The router-LSA describes the states of the links of the router to the area.**

> "belongs to.  Such an LSA describes the collected states of
> the router's links to the area.  The LSA is flooded" — §12.4.1, `rfc2328.txt:6294-6295`

- Strength: description. Class: wire.
- Check idea: Observe a router-LSA. Compare its links with the router interfaces in the area.

### RFC2328-RLSA-3

**The router floods the router-LSA throughout its area and no further.**

> "the router's links to the area.  The LSA is flooded
> throughout the particular area, and no further." — §12.4.1, `rfc2328.txt:6295-6296`

- Strength: description. Class: wire.
- Check idea: Originate a router-LSA. Check that no neighbor in another area receives it.

### RFC2328-RLSA-4

**The first 20 bytes of a router-LSA are the generic LSA header.**

> "A.4.2).  The first 20 bytes of the LSA consist of the
> generic LSA header that was discussed in Section 12.1." — §12.4.1, `rfc2328.txt:6333-6334`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check the first 20 bytes.

### RFC2328-RLSA-5

**Router-LSAs have LS type 1.**

> "router-LSAs have LS type = 1." — §12.4.1, `rfc2328.txt:6335`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check that LS type is 1.

### RFC2328-RLSA-6

**A router shows that it is an area border router or an AS boundary router with bit B and bit E.**

> "A router also indicates whether it is an area border router,
> or an AS boundary router, by setting the appropriate bits
> (bit B and bit E, respectively) in its router-LSAs. This" — §12.4.1, `rfc2328.txt:6337-6339`

- Strength: description. Class: wire.
- Check idea: Observe the router-LSA of an area border router and an AS boundary router. Check bit B and bit E.

### RFC2328-RLSA-7

**A router sets bit B when it is actively attached to two or more areas.**

> "external-LSAs.  Bit B should be set whenever the router is
> actively attached to two or more areas, even if the router
> is not currently attached to the OSPF backbone area.  Bit E" — §12.4.1, `rfc2328.txt:6342-6344`

- Strength: should. Class: wire.
- Check idea: Attach a router to two areas, with no link to the backbone. Check that bit B is 1.

### RFC2328-RLSA-8

**A router never sets bit E in a router-LSA of a stub area.**

> "is not currently attached to the OSPF backbone area.  Bit E
> should never be set in a router-LSA for a stub area (stub
> areas cannot contain AS boundary routers)." — §12.4.1, `rfc2328.txt:6344-6346`

- Strength: must not (never). Class: wire.
- Check idea: Make an AS boundary router a member of a stub area. Check that bit E is 0 in that router-LSA.

### RFC2328-RLSA-9

**A router sets bit V in its router-LSA for Area A if and only if it ends a fully adjacent virtual link with Transit area A.**

> "In addition, the router sets bit V in its router-LSA for
> Area A if and only if the router is the endpoint of one or
> more fully adjacent virtual links having Area A as their
> Transit area. The setting of bit V enables other routers in" — §12.4.1, `rfc2328.txt:6355-6358`

- Strength: description. Class: wire.
- Check idea: Bring a virtual link to FULL state. Check bit V in the router-LSA of the Transit area. Take the link down and check that bit V is 0.

### RFC2328-RLSA-10

**The router-LSA describes the working links of the router to the area.**

> "The router-LSA then describes the router's working
> connections (i.e., interfaces or links) to the area.  Each
> link is typed according to the kind of attached network." — §12.4.1, `rfc2328.txt:6362-6364`

- Strength: description. Class: wire.
- Check idea: Observe a router-LSA. Check that it lists each working link.

### RFC2328-RLSA-11

**Each link in the router-LSA has a type and a Link ID.**

> "link is typed according to the kind of attached network.
> Each link is also labelled with its Link ID.  This Link ID
> gives a name to the entity that is on the other end of the" — §12.4.1, `rfc2328.txt:6364-6366`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check that each link has a Type and a Link ID.

### RFC2328-RLSA-12

**For link type 1 (point-to-point link) the Link ID is the Router ID of the neighbor.**

> "1           Point-to-point    Neighbor Router ID
> link" — §12.4.1, `rfc2328.txt:6374-6375`

- Strength: description. Class: encoding.
- Check idea: Observe a type 1 link. Check that the Link ID equals the neighbor Router ID.

### RFC2328-RLSA-13

**For link type 2 (link to transit network) the Link ID is the interface address of the Designated Router.**

> "2           Link to transit   Interface address of
> network           Designated Router" — §12.4.1, `rfc2328.txt:6376-6377`

- Strength: description. Class: encoding.
- Check idea: Observe a type 2 link. Check that the Link ID equals the interface address of the Designated Router.

### RFC2328-RLSA-14

**For link type 3 (link to stub network) the Link ID is the IP network number.**

> "3           Link to stub      IP network number
> network" — §12.4.1, `rfc2328.txt:6378-6379`

- Strength: description. Class: encoding.
- Check idea: Observe a type 3 link. Check that the Link ID equals the network number.

### RFC2328-RLSA-15

**For link type 4 (virtual link) the Link ID is the Router ID of the neighbor.**

> "4           Virtual link      Neighbor Router ID" — §12.4.1, `rfc2328.txt:6380`

- Strength: description. Class: encoding.
- Check idea: Observe a type 4 link. Check that the Link ID equals the neighbor Router ID.

### RFC2328-RLSA-16

**Each link has a Link Data field of 32 bits.**

> "In addition, the Link Data field is specified for each link.
> This field gives 32 bits of extra information for the link." — §12.4.1, `rfc2328.txt:6387-6388`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check that each link has a 32-bit Link Data field.

### RFC2328-RLSA-17

**For links to transit networks, numbered point-to-point links and virtual links, the Link Data is the IP interface address of the router.**

> "For links to transit networks, numbered point-to-point links
> and virtual links, this field specifies the IP interface
> address of the associated router interface (this is needed
> by the routing table calculation, see Section 16.1.1).  For" — §12.4.1, `rfc2328.txt:6389-6392`

- Strength: description. Class: wire.
- Check idea: Observe these link types. Check that Link Data equals the own interface address.

### RFC2328-RLSA-18

**For links to stub networks, the Link Data is the address mask of the stub network.**

> "links to stub networks, this field specifies the stub
> network's IP address mask.  For unnumbered point-to-point" — §12.4.1, `rfc2328.txt:6393-6394`

- Strength: description. Class: wire.
- Check idea: Observe a type 3 link. Check that Link Data equals the network mask.

### RFC2328-RLSA-19

**For an unnumbered point-to-point link, the Link Data is the MIB-II ifIndex of the interface.**

> "network's IP address mask.  For unnumbered point-to-point
> links, the Link Data field should be set to the unnumbered
> interface's MIB-II [Ref8] ifIndex value." — §12.4.1, `rfc2328.txt:6394-6396`

- Strength: should. Class: wire.
- Check idea: Observe the link of an unnumbered point-to-point interface. Check that Link Data holds the ifIndex.

### RFC2328-RLSA-20

**Each link has an output cost, which the administrator can configure.**

> "Finally, the cost of using the link for output is specified.
> The output cost of a link is configurable.  With the" — §12.4.1, `rfc2328.txt:6405-6406`

- Strength: description. Class: wire.
- Check idea: Configure an interface cost. Check that the link metric in the router-LSA equals it.

### RFC2328-RLSA-21

**Except for stub network links, the output cost of a link is never zero.**

> "The output cost of a link is configurable.  With the
> exception of links to stub networks, the output cost must
> always be non-zero." — §12.4.1, `rfc2328.txt:6406-6408`

- Strength: must. Class: wire.
- Check idea: Observe all non-stub links in router-LSAs. Check that the metric is not 0.

### RFC2328-RLSA-22

**To build a router-LSA for Area A, the router examines each interface in turn.**

> "To further describe the process of building the list of link
> descriptions, suppose a router wishes to build a router-LSA
> for Area A.  The router examines its collection of interface
> data structures.  For each interface, the following steps
> are taken:" — §12.4.1, `rfc2328.txt:6410-6414`

- Strength: description. Class: internal.
- Check idea: Add an interface in Area A. Check that the next router-LSA reflects it.

### RFC2328-RLSA-23

**The router adds no link for an interface whose network is not in Area A.**

> "o   If the attached network does not belong to Area A, no
> links are added to the LSA, and the next interface
> should be examined." — §12.4.1, `rfc2328.txt:6417-6419`

- Strength: should. Class: wire.
- Check idea: Attach an interface to another area. Check that the router-LSA of Area A has no link for it.

### RFC2328-RLSA-24

**The router adds no link for an interface in state Down.**

> "o   If the state of the interface is Down, no links are
> added." — §12.4.1, `rfc2328.txt:6421-6422`

- Strength: description. Class: wire.
- Check idea: Take an interface down. Check that its link leaves the router-LSA.

### RFC2328-RLSA-25

**For an interface in state Loopback, the router adds a Type 3 link, unless the interface is an unnumbered point-to-point interface.**

> "o   If the state of the interface is Loopback, add a Type 3
> link (stub network) as long as this is not an interface
> to an unnumbered point-to-point network.  The Link ID" — §12.4.1, `rfc2328.txt:6424-6426`

- Strength: description. Class: wire.
- Check idea: Put an interface in state Loopback. Check that the router-LSA has a Type 3 link.

### RFC2328-RLSA-26

**The Loopback link has the interface address as Link ID, mask 0xffffffff as Link Data and cost 0.**

> "to an unnumbered point-to-point network.  The Link ID
> should be set to the IP interface address, the Link Data
> set to the mask 0xffffffff (indicating a host route),
> and the cost set to 0." — §12.4.1, `rfc2328.txt:6426-6429`

- Strength: should. Class: wire.
- Check idea: Observe the Type 3 link of a Loopback interface. Check Link ID, Link Data and metric.

### RFC2328-RLSA-27

**For other interface states, the link descriptions depend on the OSPF interface type.**

> "o   Otherwise, the link descriptions added to the router-LSA
> depend on the OSPF interface type. Link descriptions
> used for point-to-point interfaces are specified in
> Section 12.4.1.1, for virtual links in Section 12.4.1.2,
> for broadcast and NBMA interfaces in 12.4.1.3, and for
> Point-to-MultiPoint interfaces in 12.4.1.4." — §12.4.1, `rfc2328.txt:6431-6436`

- Strength: description. Class: wire.
- Check idea: Check the links of a point-to-point, a virtual, a broadcast and a Point-to-MultiPoint interface.

### RFC2328-RLSA-28

**After all interfaces, the router adds host links for the attached hosts of Area A.**

> "After consideration of all the router interfaces, host links
> are added to the router-LSA by examining the list of
> attached hosts belonging to Area A.  A host route is" — §12.4.1, `rfc2328.txt:6438-6440`

- Strength: description. Class: wire.
- Check idea: Configure an attached host in Area A. Check that the router-LSA has a link for it.

### RFC2328-RLSA-29

**A host route is a Type 3 link with the host address as Link ID, mask 0xffffffff as Link Data and the configured host cost.**

> "attached hosts belonging to Area A.  A host route is
> represented as a Type 3 link (stub network) whose Link ID is
> the host's IP address, Link Data is the mask of all ones
> (0xffffffff), and cost the host's configured cost (see
> Section C.7)." — §12.4.1, `rfc2328.txt:6440-6444`

- Strength: description. Class: wire.
- Check idea: Observe the host link. Check Link ID, Link Data and metric.

### RFC2328-RLSA-30

**For a point-to-point interface the router adds one or more link descriptions.**

> "For point-to-point interfaces, one or more link
> descriptions are added to the router-LSA as follows:" — §12.4.1.1, `rfc2328.txt:6457-6458`

- Strength: description. Class: wire.
- Check idea: Observe the router-LSA of a point-to-point interface. Check the links.

### RFC2328-RLSA-31

**If the neighboring router is fully adjacent, the router adds a Type 1 link.**

> "o   If the neighboring router is fully adjacent, add a
> Type 1 link (point-to-point). The Link ID should be" — §12.4.1.1, `rfc2328.txt:6460-6461`

- Strength: description. Class: wire.
- Check idea: Bring the neighbor to FULL state. Check that a Type 1 link appears.

### RFC2328-RLSA-32

**The Link ID of the Type 1 link is the Router ID of the neighbor.**

> "Type 1 link (point-to-point). The Link ID should be
> set to the Router ID of the neighboring router. For" — §12.4.1.1, `rfc2328.txt:6461-6462`

- Strength: should. Class: wire.
- Check idea: Observe the Type 1 link. Check the Link ID.

### RFC2328-RLSA-33

**For a numbered point-to-point network the Link Data is the IP interface address.**

> "set to the Router ID of the neighboring router. For
> numbered point-to-point networks, the Link Data
> should specify the IP interface address. For" — §12.4.1.1, `rfc2328.txt:6462-6464`

- Strength: should. Class: wire.
- Check idea: Observe the Type 1 link of a numbered network. Check the Link Data.

### RFC2328-RLSA-34

**For an unnumbered point-to-point network the Link Data is the MIB-II ifIndex.**

> "should specify the IP interface address. For
> unnumbered point-to-point networks, the Link Data
> field should specify the interface's MIB-II [Ref8]
> ifIndex value. The cost should be set to the output" — §12.4.1.1, `rfc2328.txt:6464-6467`

- Strength: should. Class: wire.
- Check idea: Observe the Type 1 link of an unnumbered network. Check the Link Data.

### RFC2328-RLSA-35

**The cost of the Type 1 link is the output cost of the interface.**

> "ifIndex value. The cost should be set to the output
> cost of the point-to-point interface." — §12.4.1.1, `rfc2328.txt:6467-6468`

- Strength: should. Class: wire.
- Check idea: Configure the interface cost. Check the metric of the Type 1 link.

### RFC2328-RLSA-36

**While the interface is in state Point-to-Point, the router adds a Type 3 link whatever the neighbor state.**

> "o   In addition, as long as the state of the interface
> is "Point-to-Point" (and regardless of the
> neighboring router state), a Type 3 link (stub
> network) should be added. There are two forms that
> this stub link can take:" — §12.4.1.1, `rfc2328.txt:6470-6474`

- Strength: should. Class: wire.
- Check idea: Keep the neighbor out of FULL state. Check that a Type 3 link is present.

### RFC2328-RLSA-37

**Option 1: the Type 3 link has the neighbor IP address as Link ID, mask 0xffffffff as Link Data and the output cost.**

> "Option 1
> Assuming that the neighboring router's IP
> address is known, set the Link ID of the Type 3
> link to the neighbor's IP address, the Link Data
> to the mask 0xffffffff (indicating a host
> route), and the cost to the interface's
> configured output cost.[15]" — §12.4.1.1, `rfc2328.txt:6476-6482`

- Strength: description. Class: wire.
- Check idea: Use option 1. Check the Link ID, Link Data and metric of the Type 3 link.

### RFC2328-RLSA-38

**Option 2: the Type 3 link has the subnet address as Link ID, the subnet mask as Link Data and the output cost.**

> "Option 2
> If a subnet has been assigned to the point-to-
> point link, set the Link ID of the Type 3 link
> to the subnet's IP address, the Link Data to the
> subnet's mask, and the cost to the interface's
> configured output cost.[16]" — §12.4.1.1, `rfc2328.txt:6484-6489`

- Strength: description. Class: wire.
- Check idea: Use option 2. Check the Link ID, Link Data and metric of the Type 3 link.

### RFC2328-RLSA-39

**For an operational broadcast or NBMA interface the router adds a single link description.**

> "For operational broadcast and NBMA interfaces, a single
> link description is added to the router-LSA as follows:" — §12.4.1.2, `rfc2328.txt:6494-6495`

- Strength: description. Class: wire.
- Check idea: Observe the router-LSA of a broadcast interface. Check that it has one link for it.

### RFC2328-RLSA-40

**In state Waiting the router adds a Type 3 link with the network number, the network mask and the output cost.**

> "o   If the state of the interface is Waiting, add a Type
> 3 link (stub network) with Link ID set to the IP
> network number of the attached network, Link Data
> set to the attached network's address mask, and cost
> equal to the interface's configured output cost." — §12.4.1.2, `rfc2328.txt:6505-6509`

- Strength: description. Class: wire.
- Check idea: Hold the interface in state Waiting. Check the Type 3 link.

### RFC2328-RLSA-41

**When a Designated Router exists, a router fully adjacent to it, or a Designated Router fully adjacent to another router, adds one Type 2 link.**

> "o   Else, there has been a Designated Router elected for
> the attached network.  If the router is fully
> adjacent to the Designated Router, or if the router
> itself is Designated Router and is fully adjacent to
> at least one other router, add a single Type 2 link
> (transit network) with Link ID set to the IP
> interface address of the attached network's
> Designated Router (which may be the router itself),
> Link Data set to the router's own IP interface
> address, and cost equal to the interface's
> configured output cost.  Otherwise, add a link as if" — §12.4.1.2, `rfc2328.txt:6511-6521`

- Strength: description. Class: wire.
- Check idea: Elect a Designated Router and form adjacencies. Check the Type 2 link: Link ID, Link Data and metric.

### RFC2328-RLSA-42

**Otherwise the router adds a link as in state Waiting.**

> "configured output cost.  Otherwise, add a link as if
> the interface state were Waiting (see above)." — §12.4.1.2, `rfc2328.txt:6521-6522`

- Strength: description. Class: wire.
- Check idea: Keep the router not fully adjacent to the Designated Router. Check that the link is a Type 3 link.

### RFC2328-RLSA-43

**The router adds a link for a virtual link only when the virtual neighbor is fully adjacent.**

> "For virtual links, a link description is added to the
> router-LSA only when the virtual neighbor is fully
> adjacent. In this case, add a Type 4 link (virtual link)" — §12.4.1.3, `rfc2328.txt:6527-6529`

- Strength: description. Class: wire.
- Check idea: Keep a virtual neighbor out of FULL state. Check that no Type 4 link appears.

### RFC2328-RLSA-44

**The virtual link description is a Type 4 link with the virtual neighbor Router ID, the interface address and the calculated cost.**

> "adjacent. In this case, add a Type 4 link (virtual link)
> with Link ID set to the Router ID of the virtual
> neighbor, Link Data set to the IP interface address
> associated with the virtual link and cost set to the
> cost calculated for the virtual link during the routing
> table calculation (see Section 15)." — §12.4.1.3, `rfc2328.txt:6529-6534`

- Strength: description. Class: wire.
- Check idea: Bring the virtual neighbor to FULL state. Check Link ID, Link Data and metric.

### RFC2328-RLSA-45

**For an operational Point-to-MultiPoint interface the router adds one or more link descriptions.**

> "For operational Point-to-MultiPoint interfaces, one or
> more link descriptions are added to the router-LSA as
> follows:" — §12.4.1.4, `rfc2328.txt:6539-6541`

- Strength: description. Class: wire.
- Check idea: Observe the router-LSA of such an interface. Check the links.

### RFC2328-RLSA-46

**The router adds a single Type 3 link with its own interface address as Link ID, mask 0xffffffff as Link Data and cost 0.**

> "o   A single Type 3 link (stub network) is added with
> Link ID set to the router's own IP interface
> address, Link Data set to the mask 0xffffffff
> (indicating a host route), and cost set to 0." — §12.4.1.4, `rfc2328.txt:6543-6546`

- Strength: description. Class: wire.
- Check idea: Observe the router-LSA. Check that Link ID, Link Data and metric have these values.

### RFC2328-RLSA-47

**For each fully adjacent neighbor the router adds a Type 1 link with the neighbor Router ID, the interface address and the output cost.**

> "o   For each fully adjacent neighbor associated with the
> interface, add an additional Type 1 link (point-to-
> point) with Link ID set to the Router ID of the
> neighboring router, Link Data set to the IP
> interface address and cost equal to the interface's
> configured output cost." — §12.4.1.4, `rfc2328.txt:6555-6560`

- Strength: description. Class: wire.
- Check idea: Bring neighbors to FULL state. Check that each has a Type 1 link.

## NLSA: Network-LSAs

### RFC2328-NLSA-1

**A network-LSA exists for every transit broadcast or NBMA network.**

> "A network-LSA is generated for every transit broadcast or
> NBMA network.  (A transit network is a network having two or" — §12.4.2, `rfc2328.txt:6643-6644`

- Strength: description. Class: wire.
- Check idea: Connect two routers to a broadcast network. Check that a network-LSA appears.

### RFC2328-NLSA-2

**The network-LSA describes all routers that attach to the network.**

> "more attached routers).  The network-LSA describes all the
> routers that are attached to the network." — §12.4.2, `rfc2328.txt:6645-6646`

- Strength: description. Class: wire.
- Check idea: Observe a network-LSA. Compare its list with the attached routers.

### RFC2328-NLSA-3

**The Designated Router of the network originates the network-LSA.**

> "The Designated Router for the network originates the LSA." — §12.4.2, `rfc2328.txt:6655`

- Strength: description. Class: wire.
- Check idea: Observe the Advertising Router of a network-LSA.

### RFC2328-NLSA-4

**The Designated Router originates the network-LSA only if it is fully adjacent to at least one other router.**

> "The Designated Router originates the LSA only if it is fully
> adjacent to at least one other router on the network.  The" — §12.4.2, `rfc2328.txt:6656-6657`

- Strength: description. Class: wire.
- Check idea: Keep the Designated Router alone on the network. Check that it floods no network-LSA.

### RFC2328-NLSA-5

**The router floods the network-LSA in the area of the transit network and no further.**

> "network-LSA is flooded throughout the area that contains the
> transit network, and no further.  The network-LSA lists" — §12.4.2, `rfc2328.txt:6658-6659`

- Strength: description. Class: wire.
- Check idea: Originate a network-LSA. Check that no neighbor in another area receives it.

### RFC2328-NLSA-6

**The network-LSA lists the routers fully adjacent to the Designated Router, each by its OSPF Router ID.**

> "transit network, and no further.  The network-LSA lists
> those routers that are fully adjacent to the Designated
> Router; each fully adjacent router is identified by its OSPF
> Router ID.  The Designated Router includes itself in this" — §12.4.2, `rfc2328.txt:6659-6662`

- Strength: description. Class: wire.
- Check idea: Bring routers to FULL state with the Designated Router. Check the list.

### RFC2328-NLSA-7

**The Designated Router includes itself in the list.**

> "Router ID.  The Designated Router includes itself in this
> list." — §12.4.2, `rfc2328.txt:6662-6663`

- Strength: description. Class: wire.
- Check idea: Observe the network-LSA. Check that the Router ID of the Designated Router is in the list.

### RFC2328-NLSA-8

**The Link State ID of a network-LSA is the IP interface address of the Designated Router.**

> "The Link State ID for a network-LSA is the IP interface
> address of the Designated Router.  This value, masked by the" — §12.4.2, `rfc2328.txt:6665-6666`

- Strength: description. Class: wire.
- Check idea: Observe the network-LSA. Check the Link State ID.

### RFC2328-NLSA-9

**The Link State ID masked by the network mask in the LSA gives the network IP address.**

> "address of the Designated Router.  This value, masked by the
> network's address mask (which is also contained in the
> network-LSA) yields the network's IP address." — §12.4.2, `rfc2328.txt:6666-6668`

- Strength: description. Class: internal.
- Check idea: Observe a network-LSA. Check that the masked Link State ID equals the network address.

### RFC2328-NLSA-10

**A router that stops being the Designated Router flushes the network-LSA it originated.**

> "A router that has formerly been the Designated Router for a
> network, but is no longer, should flush the network-LSA that
> it had previously originated.  This LSA is no longer used in" — §12.4.2, `rfc2328.txt:6670-6672`

- Strength: should. Class: wire.
- Check idea: Remove the Designated Router role. Check that the router floods the network-LSA with age MaxAge.

### RFC2328-NLSA-11

**A former network-LSA of a router is no longer used in the routing table calculation.**

> "it had previously originated.  This LSA is no longer used in
> the routing table calculation.  It is flushed by prematurely" — §12.4.2, `rfc2328.txt:6672-6673`

- Strength: description. Class: end-to-end.
- Check idea: Flush a network-LSA. Check that the routes through it leave the routing table.

### RFC2328-NLSA-12

**The router flushes the network-LSA by setting its age to MaxAge and reflooding it.**

> "the routing table calculation.  It is flushed by prematurely
> incrementing the LSA's age to MaxAge and reflooding (see
> Section 14.1). In addition, in those rare cases where a" — §12.4.2, `rfc2328.txt:6673-6675`

- Strength: description. Class: wire.
- Check idea: Observe the flush. Check that the LS age is MaxAge.

### RFC2328-NLSA-13

**After a Router ID change, the router flushes network-LSAs that carry its previous Router ID.**

> "Section 14.1). In addition, in those rare cases where a
> router's Router ID has changed, any network-LSAs that were
> originated with the router's previous Router ID must be
> flushed. Since the router may have no idea what it's" — §12.4.2, `rfc2328.txt:6675-6678`

- Strength: must. Class: wire.
- Check idea: Change the Router ID of a Designated Router. Check that the old network-LSA is flushed.

### RFC2328-NLSA-14

**The router finds such network-LSAs by Link State ID equal to one of its interface addresses and a different Advertising Router.**

> "previous Router ID might have been, these network-LSAs are
> indicated by having their Link State ID equal to one of the
> router's IP interface addresses and their Advertising Router
> equal to some value other than the router's current Router
> ID (see Section 13.4 for more details)." — §12.4.2, `rfc2328.txt:6679-6683`

- Strength: description. Class: internal.
- Check idea: Send a router a network-LSA with its interface address as Link State ID and another Advertising Router. Check that the router flushes it.

## FLOOD: The flooding procedure, which LSA is newer, installing LSAs, the next step of flooding

### RFC2328-FLOOD-1

**A Link State Update packet carries several LSAs, and the router floods each LSA one hop further.**

> "A Link State Update packet may contain several distinct LSAs, and
> floods each LSA one hop further from its point of origination." — §13, `rfc2328.txt:7108-7109`

- Strength: may. Class: wire.
- Check idea: the router sends one Link State Update packet that holds two or more LSAs. Each LSA is a separate LSA in the packet and the receiving router can process each one.

### RFC2328-FLOOD-2

**The router acknowledges each LSA separately.**

> "To
> make the flooding procedure reliable, each LSA must be acknowledged
> separately." — §13, `rfc2328.txt:7109-7111`

- Strength: must. Class: wire.
- Check idea: send a Link State Update packet with two LSAs to the router. Observe that the Link State Acknowledgment packets that follow name both LSA headers, one acknowledgment for each LSA.

### RFC2328-FLOOD-3

**The router carries acknowledgments in Link State Acknowledgment packets.**

> "Acknowledgments are transmitted in Link State
> Acknowledgment packets." — §13, `rfc2328.txt:7111-7112`

- Strength: description. Class: wire.
- Check idea: cause the router to acknowledge a new LSA. Observe that the acknowledgment leaves as a Link State Acknowledgment packet.

### RFC2328-FLOOD-4

**The router can group many acknowledgments in one Link State Acknowledgment packet.**

> "Many separate acknowledgments can also be
> grouped together into a single packet." — §13, `rfc2328.txt:7112-7113`

- Strength: description. Class: wire.
- Check idea: send several new LSAs to the router in a short time. Observe that one Link State Acknowledgment packet can hold the headers of more than one LSA.

### RFC2328-FLOOD-5

**The router drops a Link State Update packet from a neighbor in a state lower than Exchange.**

> "If
> the neighbor is in a lesser state than Exchange, the packet should
> be dropped without further processing." — §13, `rfc2328.txt:7119-7121`

- Strength: should. Class: end-to-end.
- Check idea: send a Link State Update packet with a new LSA from a neighbor in state ExStart or lower. Observe that the router does not install, flood, or acknowledge the LSA.

### RFC2328-FLOOD-6

**The router finds the area of an LSA from the header of the Link State Update packet.**

> "All types of LSAs, other than AS-external-LSAs, are associated with
> a specific area.  However, LSAs do not contain an area field.  An
> LSA's area must be deduced from the Link State Update packet header." — §13, `rfc2328.txt:7123-7125`

- Strength: must. Class: internal.
- Check idea: send a new Router-LSA in a Link State Update packet that carries area A. Observe that the router installs the LSA in the database of area A and in no other area.

### RFC2328-FLOOD-7

**Step 1: the router discards an LSA with an invalid LS checksum.**

> "(1) Validate the LSA's LS checksum.  If the checksum turns out to be
>     invalid, discard the LSA and get the next one from the Link
>     State Update packet." — §13, `rfc2328.txt:7131-7133`

- Strength: description. Class: end-to-end.
- Check idea: send a Link State Update packet with a new LSA that has a wrong LS checksum, followed by a valid LSA. Observe that the router drops the first LSA and processes the second.

### RFC2328-FLOOD-8

**Step 2: the router discards an LSA with an unknown LS type.**

> "(2) Examine the LSA's LS type.  If the LS type is unknown, discard
>     the LSA and get the next one from the Link State Update Packet.
>     This specification defines LS types 1-5 (see Section 4.3)." — §13, `rfc2328.txt:7135-7137`

- Strength: description. Class: end-to-end.
- Check idea: send a Link State Update packet with an LSA of LS type 99 followed by a valid LSA. Observe that the router drops the first LSA and processes the second.

### RFC2328-FLOOD-9

**Step 3: the router discards an AS-external-LSA that arrives in a stub area.**

> "(3) Else if this is an AS-external-LSA (LS type = 5), and the area
>     has been configured as a stub area, discard the LSA and get the
>     next one from the Link State Update Packet.  AS-external-LSAs
>     are not flooded into/throughout stub areas (see Section 3.6)." — §13, `rfc2328.txt:7139-7142`

- Strength: description. Class: end-to-end.
- Check idea: send an AS-external-LSA to the router on an interface in a stub area. Observe that the router does not install it, acknowledge it, or flood it.

### RFC2328-FLOOD-10

**Step 4: the router acknowledges a MaxAge LSA that it does not hold, when no neighbor is in Exchange or Loading.**

> "(4) Else if the LSA's LS age is equal to MaxAge, and there is
>     currently no instance of the LSA in the router's link state
>     database, and none of router's neighbors are in states Exchange" — §13, `rfc2328.txt:7144-7146`; "or Loading, then take the following actions: a) Acknowledge the
>     receipt of the LSA by sending a Link State Acknowledgment packet
>     back to the sending neighbor (see Section 13.5)" — `rfc2328.txt:7155-7157`

- Strength: description. Class: wire.
- Check idea: send an LSA with LS age MaxAge that the router does not hold. No neighbor is in Exchange or Loading. Observe a Link State Acknowledgment packet back to the sender.

### RFC2328-FLOOD-11

**Step 4: the router then discards that MaxAge LSA.**

> "and b) Discard
>     the LSA and examine the next LSA (if any) listed in the Link
>     State Update packet." — §13, `rfc2328.txt:7157-7159`

- Strength: description. Class: end-to-end.
- Check idea: repeat the stimulus of the previous entry. Observe that the router does not install the LSA and does not flood it.

### RFC2328-FLOOD-12

**Step 5: the router starts the receipt steps when it has no copy or when the received LSA is more recent.**

> "(5) Otherwise, find the instance of this LSA that is currently
>     contained in the router's link state database.  If there is no
>     database copy, or the received LSA is more recent than the
>     database copy (see Section 13.1 below for the determination of
>     which LSA is more recent) the following steps must be performed:" — §13, `rfc2328.txt:7161-7165`

- Strength: must. Class: end-to-end.
- Check idea: send an LSA that is new, and then an LSA with a higher LS sequence number. Observe that the router runs the steps (a) to (f) for both.

### RFC2328-FLOOD-13

**Step 5a: the router discards a new LSA that arrives less than MinLSArrival seconds after the install of the copy, without acknowledgment.**

> "(a) If there is already a database copy, and if the database
>     copy was received via flooding and installed less than
>     MinLSArrival seconds ago, discard the new LSA (without
>     acknowledging it) and examine the next LSA (if any) listed
>     in the Link State Update packet." — §13, `rfc2328.txt:7167-7171`

- Strength: description. Class: end-to-end.
- Check idea: send an LSA, then send a more recent instance within MinLSArrival seconds. Observe that the router does not install, flood, or acknowledge the second instance.

### RFC2328-FLOOD-14

**Step 5b: the router immediately floods the new LSA out some interfaces.**

> "(b) Otherwise immediately flood the new LSA out some subset of
>     the router's interfaces (see Section 13.3)." — §13, `rfc2328.txt:7173-7174`

- Strength: description. Class: wire.
- Check idea: send a more recent LSA to the router, which has other adjacencies. Observe a Link State Update packet with the LSA on the other interfaces without delay.

### RFC2328-FLOOD-15

**The router can flood the LSA back out the receiving interface, and it notes this for the acknowledgment process.**

> "In some cases
>     (e.g., the state of the receiving interface is DR and the
>     LSA was received from a router other than the Backup DR) the
>     LSA will be flooded back out the receiving interface.  This
>     occurrence should be noted for later use by the
>     acknowledgment process (Section 13.5)." — §13, `rfc2328.txt:7174-7179`

- Strength: should. Class: internal.
- Check idea: the router is the Designated Router. It receives a new LSA from a router that is not the Backup Designated Router. Observe the LSA on the same interface, and no acknowledgment from the router for it.

### RFC2328-FLOOD-16

**Step 5c: the router removes the old database copy from all retransmission lists.**

> "(c) Remove the current database copy from all neighbors' Link
>     state retransmission lists." — §13, `rfc2328.txt:7181-7182`

- Strength: description. Class: internal.
- Check idea: the router has an old instance of an LSA in a retransmission list of a neighbor. Send a more recent instance. Observe that the router does not retransmit the old instance.

### RFC2328-FLOOD-17

**Step 5d: the router installs the new LSA in the database in place of the copy.**

> "(d) Install the new LSA in the link state database (replacing
>     the current database copy).  This may cause the routing
>     table calculation to be scheduled." — §13, `rfc2328.txt:7184-7186`

- Strength: description. Class: internal.
- Check idea: send a more recent LSA with a changed body. Observe that the database holds the new instance and that the routing table follows the new content.

### RFC2328-FLOOD-18

**The router timestamps the new LSA with the time of receipt.**

> "In addition, timestamp
>     the new LSA with the current time (i.e., the time it was
>     received)." — §13, `rfc2328.txt:7186-7188`

- Strength: description. Class: internal.
- Check idea: install an LSA, then send a more recent instance after MinLSArrival seconds. Observe that the router accepts the second instance only after the time that follows the time stamp of the first.

### RFC2328-FLOOD-19

**The flooding procedure cannot overwrite a new LSA until MinLSArrival seconds pass.**

> "The flooding procedure cannot overwrite the
>     newly installed LSA until MinLSArrival seconds have elapsed." — §13, `rfc2328.txt:7188-7189`

- Strength: description. Class: end-to-end.
- Check idea: send an LSA, then a more recent instance after less than MinLSArrival seconds. Observe that the database still holds the first instance.

### RFC2328-FLOOD-20

**Step 5e: the router can acknowledge the LSA on the receiving interface.**

> "(e) Possibly acknowledge the receipt of the LSA by sending a
>     Link State Acknowledgment packet back out the receiving
>     interface.  This is explained below in Section 13.5." — §13, `rfc2328.txt:7193-7195`

- Strength: description. Class: wire.
- Check idea: send a new LSA to the router. Observe whether a Link State Acknowledgment packet leaves on the receiving interface, as the rows of the acknowledgment table say.

### RFC2328-FLOOD-21

**Step 5f: the router takes special action for a self-originated LSA.**

> "(f) If this new LSA indicates that it was originated by the
>     receiving router itself (i.e., is considered a self-
>     originated LSA), the router must take special action, either
>     updating the LSA or in some cases flushing it from the
>     routing domain." — §13, `rfc2328.txt:7205-7209`

- Strength: must. Class: end-to-end.
- Check idea: send to the router a more recent instance of an LSA that the router itself originated. Observe a new instance or a flush of the LSA.

### RFC2328-FLOOD-22

**Step 6: the router restarts the Database Exchange when the LSA is on the Link state request list.**

> "(6) Else, if there is an instance of the LSA on the sending
>     neighbor's Link state request list, an error has occurred in the
>     Database Exchange process.  In this case, restart the Database
>     Exchange process by generating the neighbor event BadLSReq for
>     the sending neighbor and stop processing the Link State Update
>     packet." — §13, `rfc2328.txt:7213-7218`

- Strength: description. Class: internal.
- Check idea: the router has an LSA on the Link state request list of a neighbor. That neighbor sends the router an LSA that is not more recent. Observe that the neighbor state falls back to ExStart and that the rest of the packet is not processed.

### RFC2328-FLOOD-23

**Step 7: for the same instance, the router does two steps.**

> "(7) Else, if the received LSA is the same instance as the database
>     copy (i.e., neither one is more recent) the following two steps
>     should be performed:" — §13, `rfc2328.txt:7220-7222`

- Strength: should. Class: end-to-end.
- Check idea: send to the router an LSA that is identical to its database copy. Observe the effects of steps 7a and 7b.

### RFC2328-FLOOD-24

**Step 7a: the router treats a received duplicate as an implied acknowledgment.**

> "(a) If the LSA is listed in the Link state retransmission list
>         for the receiving adjacency, the router itself is expecting
>         an acknowledgment for this LSA.  The router should treat the
>         received LSA as an acknowledgment by removing the LSA from
>         the Link state retransmission list." — §13, `rfc2328.txt:7224-7228`

- Strength: should. Class: end-to-end.
- Check idea: the router has an LSA on the retransmission list of a neighbor. The neighbor sends the same instance in a Link State Update packet. Observe that the router stops the retransmission of that LSA.

### RFC2328-FLOOD-25

**The router notes an implied acknowledgment for the acknowledgment process.**

> "Its occurrence should be noted
>             for later use by the acknowledgment process (Section 13.5)." — §13, `rfc2328.txt:7229-7230`

- Strength: should. Class: internal.
- Check idea: cause an implied acknowledgment on a router in state Backup. Observe that the acknowledgment action follows the table row for a duplicate that was an implied acknowledgment.

### RFC2328-FLOOD-26

**Step 7b: the router can acknowledge the duplicate on the receiving interface.**

> "(b) Possibly acknowledge the receipt of the LSA by sending a
>         Link State Acknowledgment packet back out the receiving
>         interface.  This is explained below in Section 13.5." — §13, `rfc2328.txt:7232-7234`

- Strength: description. Class: wire.
- Check idea: send a duplicate LSA that is not on the retransmission list. Observe a direct Link State Acknowledgment packet to the sender.

### RFC2328-FLOOD-27

**Step 8: the router discards a received LSA, without acknowledgment, when the copy is MaxAge with the maximum sequence number.**

> "(8) Else, the database copy is more recent.  If the database copy
>     has LS age equal to MaxAge and LS sequence number equal to
>     MaxSequenceNumber, simply discard the received LSA without
>     acknowledging it." — §13, `rfc2328.txt:7236-7239`

- Strength: description. Class: end-to-end.
- Check idea: the database holds an LSA with LS age MaxAge and the maximum LS sequence number. Send an older instance. Observe that the router sends no acknowledgment and no Link State Update packet.

### RFC2328-FLOOD-28

**Step 8: the router sends its database copy back to the neighbor when the received LSA is older.**

> "Otherwise, as long as the database copy has not been sent in a
>     Link State Update within the last MinLSArrival seconds, send the
>     database copy back to the sending neighbor, encapsulated within
>     a Link State Update Packet." — §13, `rfc2328.txt:7242-7245`

- Strength: description. Class: wire.
- Check idea: send to the router an LSA that is older than its database copy. Observe a Link State Update packet with the database copy to the sender. Send the old LSA again within MinLSArrival seconds and observe no second copy.

### RFC2328-FLOOD-29

**The router sends this Link State Update packet directly to the neighbor.**

> "The Link State Update Packet should
>     be sent directly to the neighbor." — §13, `rfc2328.txt:7245-7246`

- Strength: should. Class: wire.
- Check idea: repeat the stimulus of the previous entry on a broadcast network. Observe that the destination IP address is the unicast address of the neighbor.

### RFC2328-FLOOD-30

**The router does not put the database copy on the retransmission list, and it does not acknowledge the older LSA.**

> "In so doing, do not put the" — `rfc2328.txt:7246`; "database copy of the LSA on the neighbor's link state
>     retransmission list, and do not acknowledge the received (less
>     recent) LSA instance." — `rfc2328.txt:7255-7257`

- Strength: description. Class: wire.
- Check idea: repeat the stimulus of the previous entry. Observe no Link State Acknowledgment packet for the old LSA and no retransmission of the database copy.

### RFC2328-FLOOD-31

**The router decides which LSA is more recent whenever it has two instances.**

> "When a router encounters two instances of an LSA, it must
>         determine which is more recent." — §13.1, `rfc2328.txt:7262-7263`

- Strength: must. Class: end-to-end.
- Check idea: send to the router two instances of one LSA, one after the other, in both orders. Observe that the router keeps the more recent one in each case.

### RFC2328-FLOOD-32

**The router makes the same comparison during the Database Exchange.**

> "This comparison
>         must also be done during the Database Exchange procedure which
>         occurs during adjacency bring-up." — §13.1, `rfc2328.txt:7264-7266`

- Strength: must. Class: end-to-end.
- Check idea: the neighbor lists in a Database Description packet an LSA header that is older than the database copy of the router. Observe that the router does not put this LSA on its Link state request list.

### RFC2328-FLOOD-33

**An LSA is identified by LS type, Link State ID and Advertising Router.**

> "An LSA is identified by its LS type, Link State ID and
>         Advertising Router.  For two instances of the same LSA, the LS
>         sequence number, LS age, and LS checksum fields are used to
>         determine which instance is more recent:" — §13.1, `rfc2328.txt:7268-7271`

- Strength: description. Class: internal.
- Check idea: send two LSAs that differ only in the Link State ID. Observe that the router keeps both. Send two instances with the same three fields and observe that the router keeps one.

### RFC2328-FLOOD-34

**The instance with the newer LS sequence number is more recent.**

> "The LSA having the newer LS sequence number is more recent." — §13.1, `rfc2328.txt:7274`; "If both instances have the same LS sequence
>             number, then:" — `rfc2328.txt:7276-7277`

- Strength: description. Class: end-to-end.
- Check idea: send an LSA with a higher LS sequence number than the database copy. Observe that the router installs it and floods it.

### RFC2328-FLOOD-35

**With equal sequence numbers, the instance with the larger LS checksum is more recent.**

> "If the two instances have different LS checksums, then the
>         instance having the larger LS checksum (when considered as a
>         16-bit unsigned integer) is considered more recent." — §13.1, `rfc2328.txt:7279-7281`

- Strength: description. Class: end-to-end.
- Check idea: send two instances with equal LS sequence number and different LS checksum, the larger one second. Observe that the router installs the second. Send them in the other order and observe that the router keeps the larger.

### RFC2328-FLOOD-36

**With equal sequence numbers and checksums, the instance of LS age MaxAge is more recent.**

> "Else, if only one of the instances has its LS age field set
>         to MaxAge, the instance of age MaxAge is considered to be
>         more recent." — §13.1, `rfc2328.txt:7283-7285`

- Strength: description. Class: end-to-end.
- Check idea: send to the router a copy of its database LSA with LS age MaxAge. Observe that the router installs and floods the MaxAge instance.

### RFC2328-FLOOD-37

**With equal sequence numbers and checksums, an LS age that is smaller by more than MaxAgeDiff is more recent.**

> "Else, if the LS age fields of the two instances differ by
>         more than MaxAgeDiff, the instance having the smaller
>         (younger) LS age is considered to be more recent." — §13.1, `rfc2328.txt:7287-7289`

- Strength: description. Class: end-to-end.
- Check idea: send an otherwise identical LSA whose LS age is more than MaxAgeDiff lower than the copy. Observe that the router installs it. Use a difference below MaxAgeDiff and observe that the router treats it as a duplicate.

### RFC2328-FLOOD-38

**Otherwise the two instances are identical.**

> "Else, the two instances are considered to be identical." — §13.1, `rfc2328.txt:7291`

- Strength: description. Class: end-to-end.
- Check idea: send an LSA with the same sequence number and checksum and an LS age that differs by less than MaxAgeDiff. Observe the handling of a duplicate (no flood, an acknowledgment).

### RFC2328-FLOOD-39

**The router compares the contents of a new LSA with the old instance before it recalculates the routing table.**

> "Installing a new LSA in the database, either as the result of
>         flooding or a newly self-originated LSA, may cause the OSPF
>         routing table structure to be recalculated." — §13.2, `rfc2328.txt:7307-7309`; "The contents of the
>         new LSA should be compared to the old instance, if present.  If
>         there is no difference, there is no need to recalculate the
>         routing table." — §13.2, `rfc2328.txt:7309-7312`

- Strength: should. Class: internal.
- Check idea: send a new instance of an LSA with only a new LS sequence number. Observe that the routing table calculation does not start, and that the routing table stays the same.

### RFC2328-FLOOD-40

**A changed Options field is a difference in contents.**

> "o   The LSA's Options field has changed." — §13.2, `rfc2328.txt:7315`

- Strength: description. Class: internal.
- Check idea: send a new instance of an LSA with a changed Options field and the same body. Observe that the routing table calculation runs.

### RFC2328-FLOOD-41

**An instance with LS age MaxAge, when the other has not, is a difference in contents.**

> "o   One of the LSA instances has LS age set to MaxAge, and
>                 the other does not." — §13.2, `rfc2328.txt:7317-7318`

- Strength: description. Class: internal.
- Check idea: send a new instance of an LSA with LS age MaxAge and the same body. Observe that the routing table calculation runs.

### RFC2328-FLOOD-42

**A changed length field in the LSA header is a difference in contents.**

> "o   The length field in the LSA header has changed." — §13.2, `rfc2328.txt:7320`

- Strength: description. Class: internal.
- Check idea: send a new instance of an LSA with a different length. Observe that the routing table calculation runs.

### RFC2328-FLOOD-43

**A changed LSA body is a difference in contents, and a changed sequence number or checksum is not.**

> "o   The body of the LSA (i.e., anything outside the 20-byte
>                 LSA header) has changed. Note that this excludes changes
>                 in LS Sequence Number and LS Checksum." — §13.2, `rfc2328.txt:7322-7324`

- Strength: description. Class: internal.
- Check idea: send a new instance with a changed link metric. Observe that the routing table calculation runs. Send an instance with only a new sequence number and checksum, and observe that it does not run.

### RFC2328-FLOOD-44

**A changed Router-LSA or Network-LSA recalculates the entire routing table.**

> "Router-LSAs and network-LSAs
>             The entire routing table must be recalculated, starting with
>             the shortest path calculations for each area (not just the
>             area whose link-state database has changed)." — §13.2, `rfc2328.txt:7331-7335`

- Strength: must. Class: end-to-end.
- Check idea: the router is in two areas. Change a Router-LSA in the first area. Observe that the routes that depend on the second area are checked again.

### RFC2328-FLOOD-45

**A changed Summary-LSA recalculates the best route to its destination.**

> "Summary-LSAs
>             The best route to the destination described by the summary-
>             LSA must be recalculated (see Section 16.5)." — §13.2, `rfc2328.txt:7342-7344`

- Strength: must. Class: end-to-end.
- Check idea: withdraw the best Summary-LSA for a destination while a second one remains. Observe that the routing table uses the second one.

### RFC2328-FLOOD-46

**A changed Summary-LSA for an AS boundary router can need a new check of all AS-external-LSAs.**

> "If this
>             destination is an AS boundary router, it may also be
>             necessary to re-examine all the AS-external-LSAs." — §13.2, `rfc2328.txt:7344-7346`

- Strength: may. Class: end-to-end.
- Check idea: change the Summary-LSA that describes an AS boundary router. Observe that the routes to AS-external destinations behind it follow the change.

### RFC2328-FLOOD-47

**A changed AS-external-LSA recalculates the best route to its destination.**

> "AS-external-LSAs
>             The best route to the destination described by the AS-
>             external-LSA must be recalculated (see Section 16.6)." — §13.2, `rfc2328.txt:7355-7357`

- Strength: must. Class: end-to-end.
- Check idea: change the metric of an AS-external-LSA. Observe that the route to the external destination changes.

### RFC2328-FLOOD-48

**The router removes the old instance of an LSA from the database when it installs the new one.**

> "Also, any old instance of the LSA must be removed from the
>         database when the new LSA is installed." — §13.2, `rfc2328.txt:7360-7361`

- Strength: must. Class: internal.
- Check idea: install a new instance of an LSA. Observe that the router has one instance of the LSA only, for example in a database summary sent to a new neighbor.

### RFC2328-FLOOD-49

**The router removes the old instance from all retransmission lists.**

> "This old instance must
>         also be removed from all neighbors' Link state retransmission
>         lists (see Section 10)." — §13.2, `rfc2328.txt:7361-7363`

- Strength: must. Class: internal.
- Check idea: the old instance waits for an acknowledgment from a neighbor. Install a new instance. Observe that the router retransmits only the new instance.

### RFC2328-FLOOD-50

**The router floods a new and more recent LSA out some set of interfaces.**

> "When a new (and more recent) LSA has been received, it must be
>         flooded out some set of the router's interfaces." — §13.3, `rfc2328.txt:7368-7369`

- Strength: must. Class: wire.
- Check idea: send a more recent LSA to a router that has several adjacent neighbors. Observe the flood of the LSA out the eligible interfaces.

### RFC2328-FLOOD-51

**Section 13.3 is the whole flooding procedure for an LSA that the router originates itself.**

> "This section is equally applicable to the flooding of an LSA
>         that the router itself has just originated (see Section 12.4).
>         For these LSAs, this section provides the entirety of the
>         flooding procedure (i.e., the processing of Section 13 is not
>         performed, since, for example, the LSA has not been received
>         from a neighbor and therefore does not need to be acknowledged)." — §13.3, `rfc2328.txt:7377-7382`

- Strength: description. Class: wire.
- Check idea: cause the router to originate a new LSA. Observe the flood of the LSA on the eligible interfaces, with no acknowledgment from the router for it.

### RFC2328-FLOOD-52

**An AS-external-LSA goes out all interfaces except virtual links and stub area interfaces.**

> "AS-external-LSAs are flooded throughout the entire AS, with
>             the exception of stub areas (see Section 3.6).  The eligible
>             interfaces are all the router's interfaces, excluding
>             virtual links and those interfaces attaching to stub areas." — §13.3, `rfc2328.txt:7390-7393`

- Strength: description. Class: wire.
- Check idea: the router has an interface in a normal area, an interface in a stub area, and a virtual link. Flood an AS-external-LSA. Observe the LSA on the first interface only.

### RFC2328-FLOOD-53

**Any other LSA goes out the interfaces that attach to its area.**

> "All other types are specific to a single area (Area A).  The" — `rfc2328.txt:7396`; "eligible interfaces are all those interfaces attaching to
>             the Area A." — `rfc2328.txt:7405-7406`

- Strength: description. Class: wire.
- Check idea: the router has interfaces in area A and area B. Flood a Router-LSA of area A. Observe the LSA on the interfaces in area A only.

### RFC2328-FLOOD-54

**If the area is the backbone, the eligible interfaces include all virtual links.**

> "If Area A is the backbone, this includes all
>             the virtual links." — §13.3, `rfc2328.txt:7406-7407`

- Strength: description. Class: wire.
- Check idea: flood an LSA of the backbone area on a router with a virtual link. Observe the LSA on the virtual link.

### RFC2328-FLOOD-55

**The databases stay synchronized over all adjacencies of the eligible interfaces.**

> "Link state databases must remain synchronized over all
>         adjacencies associated with the above eligible interfaces." — §13.3, `rfc2328.txt:7410-7412`

- Strength: must. Class: end-to-end.
- Check idea: flood a new LSA through a router with several adjacencies. Observe that each neighbor has the LSA in its database at the end.

### RFC2328-FLOOD-56

**The procedure may skip the flood on an interface, but the LSA still goes on each retransmission list.**

> "It should be noted that this procedure may
>         decide not to flood an LSA out a particular interface, if there
>         is a high probability that the attached neighbors have already
>         received the LSA.  However, in these cases the flooding
>         procedure must be absolutely sure that the neighbors eventually
>         do receive the LSA, so the LSA is still added to each
>         adjacency's Link state retransmission list." — §13.3, `rfc2328.txt:7413-7419`

- Strength: may (not flood), must (be sure that the neighbors receive the LSA). Class: end-to-end.
- Check idea: the router receives an LSA from the Designated Router and does not flood it back. Lose the LSA at one neighbor. Observe that the router retransmits the LSA to that neighbor until acknowledgment.

### RFC2328-FLOOD-57

**For each eligible interface, the router examines each neighbor to decide whether it must receive the LSA.**

> "(1) Each of the neighbors attached to this interface are
>             examined, to determine whether they must receive the new
>             LSA.  The following steps are executed for each neighbor:" — §13.3, `rfc2328.txt:7423-7425`

- Strength: description. Class: internal.
- Check idea: flood a new LSA on an interface with three neighbors in different states. Observe that the router handles each neighbor on its own, as the steps (a) to (d) say.

### RFC2328-FLOOD-58

**Step 1a: a neighbor in a state lower than Exchange does not take part in flooding.**

> "(a) If the neighbor is in a lesser state than Exchange, it
>                 does not participate in flooding, and the next neighbor
>                 should be examined." — §13.3, `rfc2328.txt:7427-7429`

- Strength: description. Class: wire.
- Check idea: flood a new LSA on an interface with a neighbor in state Init or 2-Way. Observe that the router sends nothing to that neighbor and puts the LSA on no list for it.

### RFC2328-FLOOD-59

**Step 1b: for a neighbor in Exchange or Loading, the router checks the Link state request list.**

> "(b) Else, if the adjacency is not yet full (neighbor state
>                 is Exchange or Loading), examine the Link state request
>                 list associated with this adjacency.  If there is an
>                 instance of the new LSA on the list, it indicates that
>                 the neighboring router has an instance of the LSA
>                 already." — §13.3, `rfc2328.txt:7431-7436`

- Strength: description. Class: internal.
- Check idea: the neighbor is in Loading with an LSA on the request list. Flood a new instance of that LSA. Observe the handling that the next three entries describe.

### RFC2328-FLOOD-60

**If the new LSA is less recent than the request list entry, the router examines the next neighbor.**

> "Compare the new LSA to the neighbor's copy:" — `rfc2328.txt:7436`; "o   If the new LSA is less recent, then examine the next
>                     neighbor." — `rfc2328.txt:7438-7439`

- Strength: description. Class: internal.
- Check idea: flood an LSA that is older than the entry on the request list of a Loading neighbor. Observe that the router does not send it to that neighbor and does not remove the request.

### RFC2328-FLOOD-61

**If the new LSA is the same instance, the router deletes it from the request list and examines the next neighbor.**

> "o   If the two copies are the same instance, then delete
>                     the LSA from the Link state request list, and
>                     examine the next neighbor." — §13.3, `rfc2328.txt:7441-7443`

- Strength: description. Class: internal.
- Check idea: flood the same instance as the request list entry to a Loading neighbor. Observe that the router sends no request for that LSA and no update to that neighbor.

### RFC2328-FLOOD-62

**If the new LSA is more recent, the router deletes the LSA from the request list and goes on.**

> "o   Else, the new LSA is more recent.  Delete the LSA
>                     from the Link state request list." — §13.3, `rfc2328.txt:7445-7446`

- Strength: description. Class: internal.
- Check idea: flood a more recent instance than the request list entry. Observe that the router does not request the old instance and that it sends the new one to the neighbor.

### RFC2328-FLOOD-63

**Step 1c: the router does not send the LSA back to the neighbor that sent it.**

> "(c) If the new LSA was received from this neighbor, examine
>                 the next neighbor." — §13.3, `rfc2328.txt:7455-7456`

- Strength: description. Class: wire.
- Check idea: receive a new LSA from a neighbor. Observe that the router does not send that LSA to the same neighbor and does not put it on the retransmission list of that neighbor.

### RFC2328-FLOOD-64

**Step 1d: the router adds the LSA to the retransmission list of the adjacency.**

> "(d) At this point we are not positive that the neighbor has
>                 an up-to-date instance of this new LSA.  Add the new LSA
>                 to the Link state retransmission list for the adjacency.
>                 This ensures that the flooding procedure is reliable;
>                 the LSA will be retransmitted at intervals until an
>                 acknowledgment is seen from the neighbor." — §13.3, `rfc2328.txt:7458-7463`

- Strength: description. Class: internal.
- Check idea: flood a new LSA to an adjacent neighbor that does not acknowledge it. Observe that the router sends the LSA again at each retransmission interval until the neighbor acknowledges it.

### RFC2328-FLOOD-65

**Step 2: the router does not flood the LSA out an interface if no retransmission list got the LSA.**

> "(2) The router must now decide whether to flood the new LSA out
>             this interface.  If in the previous step, the LSA was NOT
>             added to any of the Link state retransmission lists, there
>             is no need to flood the LSA out the interface and the next
>             interface should be examined." — §13.3, `rfc2328.txt:7465-7469`

- Strength: description. Class: wire.
- Check idea: flood an LSA on an interface where all neighbors are below Exchange or sent the LSA. Observe no Link State Update packet on that interface.

### RFC2328-FLOOD-66

**Step 3: the router does not flood an LSA back to the interface it came from, if the Designated Router or Backup Designated Router sent it.**

> "(3) If the new LSA was received on this interface, and it was
>             received from either the Designated Router or the Backup
>             Designated Router, chances are that all the neighbors have
>             received the LSA already.  Therefore, examine the next
>             interface." — §13.3, `rfc2328.txt:7471-7475`

- Strength: description. Class: wire.
- Check idea: the router receives a new LSA from the Designated Router on a broadcast network. Observe that the router does not flood the LSA out that interface.

### RFC2328-FLOOD-67

**Step 4: a Backup Designated Router does not flood an LSA back to the interface it came from.**

> "(4) If the new LSA was received on this interface, and the
>             interface state is Backup (i.e., the router itself is the
>             Backup Designated Router), examine the next interface.  The
>             Designated Router will do the flooding on this interface." — §13.3, `rfc2328.txt:7477-7480`

- Strength: description. Class: wire.
- Check idea: the router is the Backup Designated Router. It receives a new LSA from a router that is not the Designated Router. Observe that the router does not flood the LSA on that interface.

### RFC2328-FLOOD-68

**Step 5: the router otherwise floods the LSA out the interface in a Link State Update packet.**

> "(5) If this step is reached, the LSA must be flooded out the
>             interface.  Send a Link State Update packet (including the
>             new LSA as contents) out the interface." — §13.3, `rfc2328.txt:7485-7487`

- Strength: must. Class: wire.
- Check idea: the router receives a new LSA on one interface from a router that is not the Designated Router or Backup Designated Router. Observe a Link State Update packet with the LSA on the other interfaces.

### RFC2328-FLOOD-69

**The router adds InfTransDelay to the LS age of the LSA in the outgoing packet, up to MaxAge.**

> "The LSA's LS age
>             must be incremented by InfTransDelay (which must be > 0)
>             when it is copied into the outgoing Link State Update packet
>             (until the LS age field reaches the maximum value of
>             MaxAge)." — §13.3, `rfc2328.txt:7487-7491`

- Strength: must. Class: wire.
- Check idea: flood an LSA with LS age 10 on an interface with a known InfTransDelay. Observe that the LS age in the packet equals 10 plus InfTransDelay. Use LS age near MaxAge and observe that it stops at MaxAge.

### RFC2328-FLOOD-70

**The value of InfTransDelay is greater than zero.**

> "(which must be > 0)" — §13.3, `rfc2328.txt:7488`

- Strength: must. Class: internal.
- Check idea: flood an LSA with the smallest InfTransDelay that can be set. Observe that the LS age in the outgoing packet is larger than the LS age of the stored copy.

### RFC2328-FLOOD-71

**On broadcast networks, the router multicasts the Link State Update packets.**

> "On broadcast networks, the Link State Update packets are
>             multicast." — §13.3, `rfc2328.txt:7493-7494`

- Strength: description. Class: wire.
- Check idea: flood a new LSA on a broadcast network. Observe that the destination IP address of the packet is a multicast address.

### RFC2328-FLOOD-72

**In interface state DR or Backup, the destination address is AllSPFRouters.**

> "The destination IP address specified for the
>             Link State Update Packet depends on the state of the
>             interface.  If the interface state is DR or Backup, the" — `rfc2328.txt:7494-7496`; "address AllSPFRouters should be used." — `rfc2328.txt:7505`

- Strength: should. Class: wire.
- Check idea: the router is the Designated Router on a broadcast network. Flood a new LSA. Observe the destination address 224.0.0.5.

### RFC2328-FLOOD-73

**In other interface states, the destination address is AllDRouters.**

> "Otherwise, the
>             address AllDRouters should be used." — §13.3, `rfc2328.txt:7505-7506`

- Strength: should. Class: wire.
- Check idea: the router is neither Designated Router nor Backup Designated Router. Flood a new LSA. Observe the destination address 224.0.0.6.

### RFC2328-FLOOD-74

**On non-broadcast networks, the router sends separate unicast Link State Update packets to each adjacent neighbor.**

> "On non-broadcast networks, separate Link State Update
>             packets must be sent, as unicasts, to each adjacent neighbor
>             (i.e., those in state Exchange or greater).  The destination
>             IP addresses for these packets are the neighbors' IP
>             addresses." — §13.3, `rfc2328.txt:7508-7512`

- Strength: must. Class: wire.
- Check idea: flood a new LSA on a non-broadcast network with two adjacent neighbors. Observe one packet for each neighbor, each sent to the IP address of that neighbor.

## SELF: Receiving self-originated LSAs

### RFC2328-SELF-1

**The router detects a self-originated LSA by its Advertising Router.**

> "A self-originated
> LSA is detected when either 1) the LSA's Advertising Router is
> equal to the router's own Router ID" — §13.4, `rfc2328.txt:7518-7520`

- Strength: description. Class: internal.
- Check idea: send to the router an LSA whose Advertising Router is the Router ID of the router. Observe that the router handles it as a self-originated LSA.

### RFC2328-SELF-2

**The router detects a self-originated network-LSA by its Link State ID.**

> "or 2) the LSA is a network-
> LSA and its Link State ID is equal to one of the router's own IP
> interface addresses." — §13.4, `rfc2328.txt:7520-7522`

- Strength: description. Class: internal.
- Check idea: send to the router a network-LSA of another Advertising Router with a Link State ID that equals an interface address of the router. Observe that the router handles it as a self-originated LSA.

### RFC2328-SELF-3

**If the received self-originated LSA is newer than the last instance that the router originated, the router takes special action.**

> "However, if the received self-originated LSA is newer than the
> last instance that the router actually originated, the router
> must take special action." — §13.4, `rfc2328.txt:7524-7526`

- Strength: must. Class: end-to-end.
- Check idea: send to the router a self-originated Router-LSA with a higher LS sequence number than its own last instance. Observe that the router does not keep the received instance as it is.

### RFC2328-SELF-4

**In most cases, the router originates a new instance with a sequence number one past the received one.**

> "In most cases, the router must then advance the LSA's LS
> sequence number one past the received LS sequence number, and
> originate a new instance of the LSA." — §13.4, `rfc2328.txt:7529-7531`

- Strength: must. Class: wire.
- Check idea: send a self-originated Router-LSA with LS sequence number N, which is higher than the number of the router. Observe that the router floods a new instance with LS sequence number N+1.

### RFC2328-SELF-5

**The router flushes a summary-LSA or AS-external-LSA for which it has no route.**

> "1) the LSA is a
> summary-LSA or AS-external-LSA and the router no longer has an
> (advertisable) route to the destination" — §13.4, `rfc2328.txt:7534-7536`; "In
> all these cases, instead of updating the LSA, the LSA should be
> flushed from the routing domain by incrementing the received
> LSA's LS age to MaxAge and reflooding (see Section 14.1)." — `rfc2328.txt:7542-7545`

- Strength: should. Class: wire.
- Check idea: send a self-originated summary-LSA for a destination that the router cannot reach. Observe that the router floods the same LSA with LS age MaxAge.

### RFC2328-SELF-6

**The router flushes a network-LSA for a network where it is no longer the Designated Router.**

> "2) the LSA is a
> network-LSA but the router is no longer Designated Router for
> the network" — §13.4, `rfc2328.txt:7536-7538`; "In
> all these cases, instead of updating the LSA, the LSA should be
> flushed from the routing domain by incrementing the received
> LSA's LS age to MaxAge and reflooding (see Section 14.1)." — `rfc2328.txt:7542-7545`

- Strength: should. Class: wire.
- Check idea: send a self-originated network-LSA for a network where the router is not the Designated Router. Observe that the router floods the LSA with LS age MaxAge.

### RFC2328-SELF-7

**The router flushes a network-LSA with its interface address as Link State ID and another Advertising Router.**

> "3) the LSA is a network-LSA whose Link State ID
> is one of the router's own IP interface addresses but whose
> Advertising Router is not equal to the router's own Router ID" — §13.4, `rfc2328.txt:7538-7540`; "In
> all these cases, instead of updating the LSA, the LSA should be
> flushed from the routing domain by incrementing the received
> LSA's LS age to MaxAge and reflooding (see Section 14.1)." — `rfc2328.txt:7542-7545`

- Strength: should. Class: wire.
- Check idea: send a network-LSA with a Link State ID that is an interface address of the router and the Advertising Router of another router. Observe that the router floods the LSA with LS age MaxAge.

## LSACK: Sending Link State Acknowledgment packets

### RFC2328-LSACK-1

**The router acknowledges each newly received LSA.**

> "Each newly received LSA must be acknowledged." — §13.5, `rfc2328.txt:7557`

- Strength: must. Class: wire.
- Check idea: send a new LSA to the router. Observe an acknowledgment for the LSA, by a Link State Acknowledgment packet or by an implied acknowledgment.

### RFC2328-LSACK-2

**The router usually acknowledges with Link State Acknowledgment packets, and can acknowledge implicitly with Link State Update packets.**

> "This is usually
> done by sending Link State Acknowledgment packets.  However,
> acknowledgments can also be accomplished implicitly by sending
> Link State Update packets (see step 7a of Section 13)." — §13.5, `rfc2328.txt:7557-7560`

- Strength: description. Class: wire.
- Check idea: receive an LSA that the router has on a retransmission list for that neighbor. Observe that the neighbor needs no Link State Acknowledgment packet from the router for that LSA.

### RFC2328-LSACK-3

**The router can group many acknowledgments in one packet.**

> "Many acknowledgments may be grouped together into a single Link
> State Acknowledgment packet." — §13.5, `rfc2328.txt:7562-7563`

- Strength: may. Class: wire.
- Check idea: send several new LSAs within one delay interval. Observe one Link State Acknowledgment packet that holds several LSA headers.

### RFC2328-LSACK-4

**The router sends the acknowledgment packet back out the interface that received the LSAs.**

> "Such a packet is sent back out the
> interface which received the LSAs." — §13.5, `rfc2328.txt:7563-7564`

- Strength: description. Class: wire.
- Check idea: send a new LSA on one of several interfaces. Observe the acknowledgment on that interface only.

### RFC2328-LSACK-5

**The router sends an acknowledgment delayed on an interval timer, or directly to a neighbor.**

> "The packet can be sent in
> one of two ways: delayed and sent on an interval timer, or sent
> directly to a particular neighbor.  The particular
> acknowledgment strategy used depends on the circumstances
> surrounding the receipt of the LSA." — §13.5, `rfc2328.txt:7564-7568`

- Strength: description. Class: wire.
- Check idea: send a new LSA, and then a duplicate LSA. Observe a delayed acknowledgment for the first and a direct acknowledgment for the second.

### RFC2328-LSACK-6

**The fixed interval between delayed acknowledgments is shorter than RxmtInterval.**

> "The fixed
> interval between a router's delayed transmissions must be short
> (less than RxmtInterval) or needless retransmissions will ensue." — §13.5, `rfc2328.txt:7576-7578`

- Strength: must. Class: wire.
- Check idea: send a new LSA that needs a delayed acknowledgment. Observe that the acknowledgment leaves within a time shorter than RxmtInterval.

### RFC2328-LSACK-7

**The router sends a direct acknowledgment in response to a duplicate LSA.**

> "Direct acknowledgments are sent directly to a particular
> neighbor in response to the receipt of duplicate LSAs." — §13.5, `rfc2328.txt:7580-7581`

- Strength: description. Class: wire.
- Check idea: send a duplicate LSA from a neighbor. Observe a Link State Acknowledgment packet addressed to that neighbor.

### RFC2328-LSACK-8

**The router sends a direct acknowledgment immediately.**

> "Direct
> acknowledgments are sent immediately when the duplicate is
> received." — §13.5, `rfc2328.txt:7581-7583`

- Strength: description. Class: wire.
- Check idea: send a duplicate LSA. Observe that the acknowledgment leaves without the delay of the interval timer.

### RFC2328-LSACK-9

**On multi-access networks, the router sends direct acknowledgments to the IP address of the neighbor.**

> "On multi-access networks, these acknowledgments are
> sent directly to the neighbor's IP address." — §13.5, `rfc2328.txt:7583-7584`

- Strength: description. Class: wire.
- Check idea: send a duplicate LSA on a broadcast network. Observe that the destination IP address of the acknowledgment is the unicast address of the neighbor.

### RFC2328-LSACK-10

**Backup state and other states behave differently.**

> "This action depends on the state of the
> concerned interface; interfaces in state Backup behave
> differently from interfaces in all other states." — §13.5, `rfc2328.txt:7590-7592`

- Strength: description. Class: wire.
- Check idea: repeat one stimulus on an interface in state Backup and on an interface in state DR. Observe the differences that the table rows below state.

### RFC2328-LSACK-11

**Table 19, row 1: no acknowledgment for an LSA that was flooded back out the receiving interface.**

> "Circumstances            Backup                All other states
>    _________________________________________________________________
>    LSA  has                 No  acknowledgment    No  acknowledgment
>    been  flooded back       sent.                 sent.
>    out receiving  in-
>    terface  (see Sec-
>    tion 13, step 5b)." — §13.5 Table 19, `rfc2328.txt:7610-7616`

- Strength: description. Class: wire.
- Check idea: the router is the Designated Router and floods a received LSA back out the receiving interface. Observe no acknowledgment for it. Repeat in state Backup, with the same result.

### RFC2328-LSACK-12

**Table 19, row 2: an LSA that is more recent and not flooded back gets a delayed acknowledgment; in state Backup only if it came from the Designated Router.**

> "LSA   is                 Delayed acknowledg-   Delayed       ack-
>    more  recent  than       ment sent if adver-   nowledgment sent.
>    database copy, but       tisement   received
>    was   not  flooded       from    Designated
>    back out receiving       Router,  otherwise
>    interface                do nothing" — §13.5 Table 19, `rfc2328.txt:7618-7623`

- Strength: description. Class: wire.
- Check idea: send a more recent LSA that the router does not flood back. In state Backup, send it from the Designated Router and from another router. Observe a delayed acknowledgment only for the first. In other states, observe a delayed acknowledgment.

### RFC2328-LSACK-13

**Table 19, row 3: a duplicate that was an implied acknowledgment gets a delayed acknowledgment in state Backup if from the Designated Router, and none in other states.**

> "LSA is a                 Delayed acknowledg-   No  acknowledgment
>    duplicate, and was       ment sent if adver-   sent.
>    treated as an  im-       tisement   received
>    plied  acknowledg-       from    Designated
>    ment (see  Section       Router,  otherwise
>    13, step 7a).            do nothing" — §13.5 Table 19, `rfc2328.txt:7625-7630`

- Strength: description. Class: wire.
- Check idea: send a duplicate LSA that the router treats as an implied acknowledgment. In state Backup, send it from the Designated Router and from another router. Observe a delayed acknowledgment only for the first. In other states, observe no acknowledgment.

### RFC2328-LSACK-14

**Table 19, row 4: a duplicate that was not an implied acknowledgment gets a direct acknowledgment.**

> "LSA is a                 Direct acknowledg-    Direct acknowledg-
>    duplicate, and was       ment sent.            ment sent.
>    not treated as  an
>    implied       ack-
>    nowledgment." — §13.5 Table 19, `rfc2328.txt:7632-7636`

- Strength: description. Class: wire.
- Check idea: send a duplicate LSA that is not on the retransmission list. Observe a direct acknowledgment, in state Backup and in the other states.

### RFC2328-LSACK-15

**Table 19, row 5: a MaxAge LSA that the router does not hold gets a direct acknowledgment.**

> "LSA's LS                 Direct acknowledg-    Direct acknowledg-
>    age is equal to          ment sent.            ment sent.
>    MaxAge, and there is
>    no current instance
>    of the LSA
>    in the link state
>    database, and none
>    of router's neighbors
>    are in states Exchange" — §13.5 Table 19, `rfc2328.txt:7638-7646`; "or Loading (see
>    Section 13, step 4)." — `rfc2328.txt:7655-7656`

- Strength: description. Class: wire.
- Check idea: send an LSA with LS age MaxAge that the router does not hold. No neighbor is in Exchange or Loading. Observe a direct acknowledgment.

### RFC2328-LSACK-16

**The router delivers delayed acknowledgments to all adjacent routers of the interface.**

> "Delayed
> acknowledgments must be delivered to all adjacent routers
> associated with the interface." — §13.5, `rfc2328.txt:7592-7594`

- Strength: must. Class: wire.
- Check idea: send a new LSA on a broadcast network with several adjacent routers. Observe that the delayed acknowledgment reaches every adjacent router.

### RFC2328-LSACK-17

**On broadcast networks, the router multicasts delayed acknowledgments.**

> "On broadcast networks, this is
> accomplished by sending the delayed Link State Acknowledgment
> packets as multicasts." — §13.5, `rfc2328.txt:7594-7596`

- Strength: description. Class: wire.
- Check idea: send a new LSA on a broadcast network. Observe that the delayed acknowledgment has a multicast destination address.

### RFC2328-LSACK-18

**The destination is AllSPFRouters in interface state DR or Backup, and AllDRouters in other states.**

> "The Destination IP address used depends" — `rfc2328.txt:7596`; "on the state of the interface.  If the interface state is DR or
> Backup, the destination AllSPFRouters is used.  In all other
> states, the destination AllDRouters is used." — `rfc2328.txt:7664-7666`

- Strength: description. Class: wire.
- Check idea: trigger a delayed acknowledgment on an interface in state DR, and on an interface in state DROther. Observe 224.0.0.5 for the first and 224.0.0.6 for the second.

### RFC2328-LSACK-19

**On non-broadcast networks, the router sends delayed acknowledgments as unicasts over each adjacency.**

> "On non-broadcast
> networks, delayed Link State Acknowledgment packets must be
> unicast separately over each adjacency (i.e., neighbor whose
> state is >= Exchange)." — §13.5, `rfc2328.txt:7666-7669`

- Strength: must. Class: wire.
- Check idea: send a new LSA on a non-broadcast network with two adjacent neighbors. Observe one unicast acknowledgment for each neighbor.

## RXMT: Retransmitting LSAs

### RFC2328-RXMT-1

**The router places each LSA flooded out an adjacency on the retransmission list of the adjacency.**

> "LSAs flooded out an adjacency are placed on the adjacency's Link
> state retransmission list." — §13.6, `rfc2328.txt:7692-7693`

- Strength: description. Class: internal.
- Check idea: flood a new LSA to a neighbor and do not acknowledge it. Observe that the router retransmits the LSA.

### RFC2328-RXMT-2

**The router retransmits these LSAs until they are acknowledged.**

> "In order to ensure that flooding is
> reliable, these LSAs are retransmitted until they are
> acknowledged." — §13.6, `rfc2328.txt:7693-7695`

- Strength: description. Class: wire.
- Check idea: flood a new LSA and acknowledge it only after the third retransmission. Observe that the retransmissions stop after the acknowledgment.

### RFC2328-RXMT-3

**The time between retransmissions is the RxmtInterval of the interface.**

> "The length of time between retransmissions is a
> configurable per-interface value, RxmtInterval." — §13.6, `rfc2328.txt:7695-7696`

- Strength: description. Class: wire.
- Check idea: set RxmtInterval on an interface to a known value and flood an LSA. Observe that the time between two retransmissions equals that value.

### RFC2328-RXMT-4

**Several retransmitted LSAs can fit in one Link State Update packet.**

> "Several retransmitted LSAs may fit into a single Link State
> Update packet." — §13.6, `rfc2328.txt:7709-7710`

- Strength: may. Class: wire.
- Check idea: flood several small LSAs to a neighbor that does not acknowledge. Observe a retransmission packet that holds more than one LSA.

### RFC2328-RXMT-5

**A retransmission packet carries only as many LSAs as fit in one packet.**

> "When LSAs are to be retransmitted, only the
> number fitting in a single Link State Update packet should be
> sent." — §13.6, `rfc2328.txt:7710-7712`

- Strength: should. Class: wire.
- Check idea: put more LSAs on the retransmission list than fit in one packet. Observe that one retransmission event sends one packet that is not larger than the interface MTU.

### RFC2328-RXMT-6

**The router can send the next packet of retransmissions after an acknowledgment or at the next timer firing.**

> "Another packet of retransmissions can be sent whenever
> some of the LSAs are acknowledged, or on the next firing of the
> retransmission timer." — §13.6, `rfc2328.txt:7712-7714`

- Strength: description. Class: wire.
- Check idea: acknowledge some of the LSAs of a long retransmission list. Observe that the router sends the next packet of retransmissions at that time or at the next timer firing.

### RFC2328-RXMT-7

**Retransmissions go directly to the neighbor, to its IP address on multi-access networks.**

> "Link State Update Packets carrying retransmissions are always
> sent directly to the neighbor. On multi-access networks, this
> means that retransmissions are sent directly to the neighbor's
> IP address." — §13.6, `rfc2328.txt:7716-7719`

- Strength: description. Class: wire.
- Check idea: do not acknowledge an LSA on a broadcast network. Observe that the retransmission has the unicast address of the neighbor as destination.

### RFC2328-RXMT-8

**The router adds InfTransDelay to the LS age of each retransmitted LSA, up to MaxAge.**

> "Each LSA's LS age must be incremented by
> InfTransDelay (which must be > 0) when it is copied into the
> outgoing Link State Update packet (until the LS age field
> reaches the maximum value of MaxAge)." — §13.6, `rfc2328.txt:7719-7722`

- Strength: must. Class: wire.
- Check idea: retransmit an LSA with a known stored LS age. Observe that the LS age in the packet equals the stored LS age plus InfTransDelay, and not more than MaxAge.

### RFC2328-RXMT-9

**Retransmissions can continue until the Hello Protocol destroys the adjacency.**

> "If an adjacent router goes down, retransmissions may occur until
> the adjacency is destroyed by OSPF's Hello Protocol." — §13.6, `rfc2328.txt:7724-7726`

- Strength: may. Class: wire.
- Check idea: stop all packets of a neighbor with an LSA on the retransmission list. Observe retransmissions until the Inactivity Timer expires, and none afterwards.

### RFC2328-RXMT-10

**When the adjacency is destroyed, the router clears the retransmission list.**

> "When the adjacency is destroyed, the Link state retransmission list is
> cleared." — §13.6, `rfc2328.txt:7725-7727`

- Strength: description. Class: internal.
- Check idea: let the Inactivity Timer of a neighbor expire with LSAs on the list. Bring the adjacency up again. Observe that the router does not retransmit the old entries.

## RACK: Receiving link state acknowledgments

### RFC2328-RACK-1

**The router discards a Link State Acknowledgment packet from a neighbor in a state lower than Exchange.**

> "If this neighbor is in a lesser state than
> Exchange, the Link State Acknowledgment packet is discarded." — §13.7, `rfc2328.txt:7735-7736`

- Strength: description. Class: end-to-end.
- Check idea: the router has an LSA on a retransmission list for a neighbor. Move the neighbor to state 2-Way, if possible, and send an acknowledgment for it. Observe that the router does not remove the LSA from the list.

### RFC2328-RACK-2

**If the acknowledged LSA is not on the retransmission list of the neighbor, the router examines the next acknowledgment.**

> "Does the LSA acknowledged have an instance on the Link state
>             retransmission list for the neighbor?  If not, examine the
>             next acknowledgment." — §13.7, `rfc2328.txt:7742-7744`

- Strength: description. Class: internal.
- Check idea: send a Link State Acknowledgment packet for an LSA that is not on the list, then one for an LSA that is. Observe that the router handles the second one.

### RFC2328-RACK-3

**If the acknowledgment is for the same instance as on the list, the router removes the item from the list.**

> "If the acknowledgment is for the same instance that is
>             contained on the list, remove the item from the list and
>             examine the next acknowledgment." — §13.7, `rfc2328.txt:7755-7757`

- Strength: description. Class: internal.
- Check idea: acknowledge the exact instance on the retransmission list. Observe that the router stops the retransmission of that LSA.

### RFC2328-RACK-4

**Otherwise the router logs the questionable acknowledgment and examines the next one.**

> "Otherwise:" — `rfc2328.txt:7757`; "Log the questionable acknowledgment, and examine the next
>             one." — `rfc2328.txt:7759-7760`

- Strength: description. Class: internal.
- Check idea: acknowledge an instance different from the one on the list. Observe that the router keeps the LSA on the list and continues to retransmit it.

## SPF: The routing table calculation and the shortest-path tree for one area

### RFC2328-SPF-1

**The router reads the LSAs of the link state databases through the lookup function of Section 12.2.**

> "each step, the router must access individual pieces of the link
> state databases (e.g., a router-LSA originated by a certain router).
> This access is performed by the lookup function discussed in Section
> 12.2.  The lookup process may return an LSA whose LS age is equal to" — §16, `rfc2328.txt:7964-7967`

- Strength: must. Class: internal.
- Check idea: Give the router a link state database. Check that the calculation uses only LSAs that the lookup of that database returns.

### RFC2328-SPF-2

**The router does not use an LSA with LS age MaxAge in the routing table calculation.**

> "12.2.  The lookup process may return an LSA whose LS age is equal to
> MaxAge.  Such an LSA should not be used in the routing table
> calculation, and is treated just as if the lookup process had
> failed." — §16, `rfc2328.txt:7967-7970`

- Strength: should not, may (the lookup process returns). Class: end-to-end.
- Check idea: Hold an LSA with LS age MaxAge in the database, and make it the only path to a destination. Check that the router installs no route through it.

### RFC2328-SPF-3

**The router builds the routing table again from scratch and keeps the old table to find the changes.**

> "(1) The present routing table is invalidated.  The routing table is
> built again from scratch.  The old routing table is saved so
> that changes in routing table entries can be identified." — §16, `rfc2328.txt:7977-7979`

- Strength: description. Class: internal.
- Check idea: Change the link state database and trigger the calculation. Check that routes that the new calculation no longer finds disappear, and that the router detects the changed entries.

### RFC2328-SPF-4

**The router calculates the intra-area routes by building a shortest-path tree for each attached area.**

> "(2) The intra-area routes are calculated by building the shortest-
> path tree for each attached area.  In particular, all routing
> table entries whose Destination Type is "area border router" are
> calculated in this step.  This step is described in two parts." — §16, `rfc2328.txt:7981-7984`

- Strength: description. Class: end-to-end.
- Check idea: Attach the router to two areas. Check that it has intra-area routes for the destinations of both areas.

### RFC2328-SPF-5

**The router calculates all routing table entries with destination type "area border router" in the intra-area step.**

> "path tree for each attached area.  In particular, all routing
> table entries whose Destination Type is "area border router" are
> calculated in this step.  This step is described in two parts." — §16, `rfc2328.txt:7982-7984`

- Strength: description. Class: internal.
- Check idea: Place an area border router in an attached area. Check that the table has an entry for it after the intra-area step.

### RFC2328-SPF-6

**The router builds the tree first from the links between routers and transit networks, then adds the stub networks.**

> "calculated in this step.  This step is described in two parts.
> At first the tree is constructed by only considering those links
> between routers and transit networks.  Then the stub networks
> are incorporated into the tree. During the area's shortest-path" — §16, `rfc2328.txt:7984-7987`

- Strength: description. Class: internal.
- Check idea: Give an area a stub network. Check that the router reaches the stub network through the router that advertises it.

### RFC2328-SPF-7

**The router calculates the TransitCapability of the area during the shortest-path tree calculation, for use in step 4.**

> "are incorporated into the tree. During the area's shortest-path
> tree calculation, the area's TransitCapability is also
> calculated for later use in Step 4." — §16, `rfc2328.txt:7987-7989`

- Strength: description. Class: internal.
- Check idea: Build an area with a router-LSA that has bit V set. Check that the router treats the area as a transit area in step 4.

### RFC2328-SPF-8

**The router calculates the inter-area routes from summary-LSAs.**

> "(3) The inter-area routes are calculated, through examination of
> summary-LSAs.  If the router is attached to multiple areas" — §16, `rfc2328.txt:7991-7992`

- Strength: description. Class: end-to-end.
- Check idea: Originate a summary-LSA for a network in another area. Check that the router installs an inter-area route to the network.

### RFC2328-SPF-9

**An area border router examines only backbone summary-LSAs for the inter-area routes.**

> "summary-LSAs.  If the router is attached to multiple areas
> (i.e., it is an area border router), only backbone summary-LSAs
> are examined." — §16, `rfc2328.txt:7992-7994`

- Strength: description. Class: end-to-end.
- Check idea: Attach the router to the backbone and to a non-backbone area. Originate a summary-LSA in the non-backbone area only. Check that the router installs no inter-area route from it.

### RFC2328-SPF-10

**An area border router with a transit area examines the summary-LSAs of the transit area for better paths.**

> "(4) In area border routers connecting to one or more transit areas
> (i.e, non-backbone areas whose TransitCapability is found to be
> TRUE), the transit areas' summary-LSAs are examined to see
> whether better paths exist using the transit areas than were
> found in Steps 2-3 above." — §16, `rfc2328.txt:8005-8009`

- Strength: description. Class: end-to-end.
- Check idea: Attach the router to the backbone and to a transit area. Advertise a destination with a better path through the transit area. Check that the router uses the better path.

### RFC2328-SPF-11

**The router calculates the routes to external destinations from AS-external-LSAs, using the AS boundary router locations from steps 2 to 4.**

> "(5) Routes to external destinations are calculated, through
> examination of AS-external-LSAs.  The locations of the AS
> boundary routers (which originate the AS-external-LSAs) have
> been determined in steps 2-4." — §16, `rfc2328.txt:8011-8014`

- Strength: description. Class: end-to-end.
- Check idea: Originate an AS-external-LSA. Check that the router installs a route to the external destination through the path to the AS boundary router.

### RFC2328-SPF-12

**A change of a routing table entry makes the router take further actions, for example the origination of new summary-LSAs.**

> "Changes made to routing table entries as a result of these
> calculations can cause the OSPF protocol to take further actions.
> For example, a change to an intra-area route will cause an area
> border router to originate new summary-LSAs (see Section 12.4).  See
> Section 16.7 for a complete list of the OSPF protocol actions
> resulting from routing table changes." — §16, `rfc2328.txt:8019-8024`

- Strength: description. Class: end-to-end.
- Check idea: Change an intra-area route of an area border router. Check that the router originates new summary-LSAs into its other areas.

### RFC2328-SPF-13

**The router calculates the shortest-path tree of an area with itself as the root, in two stages.**

> "with an area (called hereafter Area A).  A router calculates the
> shortest-path tree using itself as the root.[22] The formation
> of the shortest path tree is done here in two stages.  In the
> first stage, only links between routers and transit networks are
> considered.  Using the Dijkstra algorithm, a tree is formed from
> this subset of the link state database.  In the second stage,
> leaves are added to the tree by considering the links to stub
> networks." — §16.1, `rfc2328.txt:8030-8037`

- Strength: description. Class: internal.
- Check idea: Check that the router reaches every destination of the area over the shortest path from itself.

### RFC2328-SPF-14

**A vertex ID is a 32-bit number. A router vertex has the Router ID of the router as ID. A network vertex has the IP address of the Designated Router of the network.**

> "Vertex (node) ID
> A 32-bit number which together with the vertex type (router
> or network) uniquely identifies the vertex.  For router
> vertices the Vertex ID is the router's OSPF Router ID.  For
> network vertices, it is the IP address of the network's
> Designated Router." — §16.1, `rfc2328.txt:8055-8060`

- Strength: description. Class: internal.
- Check idea: Check that the router matches the router-LSA and network-LSA of a vertex by this ID.

### RFC2328-SPF-15

**A transit vertex has an associated LSA, and the Link State ID of that LSA equals the vertex ID.**

> "An LSA
> Each transit vertex has an associated LSA.  For router
> vertices, this is a router-LSA.  For transit networks, this
> is a network-LSA (which is actually originated by the
> network's Designated Router).  In any case, the LSA's Link
> State ID is always equal to the above Vertex ID." — §16.1, `rfc2328.txt:8062-8067`

- Strength: description. Class: internal.
- Check idea: Check that the router uses the router-LSA for a router vertex and the network-LSA for a transit network vertex.

### RFC2328-SPF-16

**A vertex has a list of next hops. Equal-cost paths give several next hops, each with an outgoing interface.**

> "List of next hops
> The list of next hops for the current set of shortest paths
> from the root to this vertex.  There can be multiple
> shortest paths due to the equal-cost multipath capability.
> Each next hop indicates the outgoing router interface to use
> when forwarding traffic to the destination.  On broadcast,
> Point-to-MultiPoint and NBMA networks, the next hop also
> includes the IP address of the next router (if any) in the
> path towards the destination." — §16.1, `rfc2328.txt:8069-8077`

- Strength: description. Class: end-to-end.
- Check idea: Give two equal-cost paths to a destination. Check that the routing table entry has two next hops. On a broadcast, Point-to-MultiPoint or NBMA network, check that each next hop has the IP address of the next router.

### RFC2328-SPF-17

**A vertex has a distance from the root, which is the sum of the link state costs along the path. The shorter path has the smaller cost.**

> "Distance from root
> The link state cost of the current set of shortest paths
> from the root to the vertex.  The link state cost of a path
> is calculated as the sum of the costs of the path's
> constituent links (as advertised in router-LSAs and
> network-LSAs).  One path is said to be "shorter" than
> another if it has a smaller link state cost." — §16.1, `rfc2328.txt:8079-8085`

- Strength: description. Class: end-to-end.
- Check idea: Give two paths of different cost to a destination. Check that the route uses the path with the smaller sum of costs.

### RFC2328-SPF-18

**In stage 1, the router moves the closest candidate vertex into the tree and removes it from the candidate list. It stops when the candidate list is empty.**

> "the root to these vertices have been found, but not necessarily
> the shortest ones.  However, the paths to the candidate vertex
> that is closest to the root are guaranteed to be shortest; this
> vertex is added to the shortest-path tree, removed from the
> candidate list, and its adjacent vertices are examined for
> possible addition to/modification of the candidate list.  The" — §16.1, `rfc2328.txt:8091-8096`
>
> and
>
> "algorithm then iterates again.  It terminates when the candidate
> list becomes empty." — §16.1, `rfc2328.txt:8105-8106`

- Strength: description. Class: internal.
- Check idea: Build a topology with several transit vertices. Check that the tree has a shortest path to every reachable vertex.

### RFC2328-SPF-19

**Step 1 of stage 1: the router clears the candidate list and initializes the tree to the root only.**

> "(1) Initialize the algorithm's data structures.  Clear the list
> of candidate vertices.  Initialize the shortest-path tree to
> only the root (which is the router doing the calculation)." — §16.1, `rfc2328.txt:8113-8115`

- Strength: description. Class: internal.
- Check idea: Start a new calculation. Check that no vertex of the earlier calculation stays in the tree or in the candidate list.

### RFC2328-SPF-20

**Step 1 of stage 1: the router sets the TransitCapability of the area to FALSE.**

> "only the root (which is the router doing the calculation).
> Set Area A's TransitCapability to FALSE." — §16.1, `rfc2328.txt:8115-8116`

- Strength: description. Class: internal.
- Check idea: Remove from an area every router-LSA with bit V set. Check that the router no longer treats the area as a transit area.

### RFC2328-SPF-21

**Step 2 of stage 1: the router looks up the LSA of the vertex V that it added last in the database of the area.**

> "(2) Call the vertex just added to the tree vertex V.  Examine
> the LSA associated with vertex V.  This is a lookup in the
> Area A's link state database based on the Vertex ID.  If
> this is a router-LSA, and bit V of the router-LSA (see" — §16.1, `rfc2328.txt:8118-8121`

- Strength: description. Class: internal.
- Check idea: Add a vertex to the tree. Check that the router uses the LSA with the Link State ID equal to the vertex ID.

### RFC2328-SPF-22

**Step 2 of stage 1: if the LSA of V is a router-LSA with bit V set, the router sets the TransitCapability of the area to TRUE.**

> "this is a router-LSA, and bit V of the router-LSA (see
> Section A.4.2) is set, set Area A's TransitCapability to
> TRUE.  In any case, each link described by the LSA gives the" — §16.1, `rfc2328.txt:8121-8123`

- Strength: description. Class: internal.
- Check idea: Originate a router-LSA with bit V set in the area. Check that the router treats the area as a transit area in step 4.

### RFC2328-SPF-23

**Step 2 of stage 1: the router examines each link described by the LSA of V; the link gives the cost to an adjacent vertex W.**

> "TRUE.  In any case, each link described by the LSA gives the
> cost to an adjacent vertex.  For each described link, (say
> it joins vertex V to vertex W):" — §16.1, `rfc2328.txt:8123-8125`

- Strength: description. Class: internal.
- Check idea: Check that the router considers every link of the LSA of V.

### RFC2328-SPF-24

**Step 2a: the router skips a link to a stub network. Stage 2 handles it.**

> "(a) If this is a link to a stub network, examine the next
> link in V's LSA.  Links to stub networks will be
> considered in the second stage of the shortest path
> calculation." — §16.1, `rfc2328.txt:8127-8130`

- Strength: description. Class: internal.
- Check idea: Add a stub network link to the LSA of V. Check that stage 1 builds no tree vertex for the stub network.

### RFC2328-SPF-25

**Step 2b: the router skips a link when the LSA of W does not exist, has LS age MaxAge, or has no link back to V.**

> "(b) Otherwise, W is a transit vertex (router or transit
> network).  Look up the vertex W's LSA (router-LSA or
> network-LSA) in Area A's link state database.  If the
> LSA does not exist, or its LS age is equal to MaxAge, or
> it does not have a link back to vertex V, examine the
> next link in V's LSA.[23]" — §16.1, `rfc2328.txt:8132-8137`

- Strength: description. Class: end-to-end.
- Check idea: Advertise a link from V to W where W has no link back. Check that the router uses no path through this link.

### RFC2328-SPF-26

**Step 2c: the router skips a link to a vertex W that is already in the tree.**

> "(c) If vertex W is already on the shortest-path tree,
> examine the next link in the LSA." — §16.1, `rfc2328.txt:8139-8140`

- Strength: description. Class: internal.
- Check idea: Give two paths to a vertex that is in the tree. Check that the later path does not change the tree entry.

### RFC2328-SPF-27

**Step 2d: the router calculates the cost D as the cost of the shortest path to V plus the advertised cost of the link from V to W.**

> "(d) Calculate the link state cost D of the resulting path
> from the root to vertex W.  D is equal to the sum of the
> link state cost of the (already calculated) shortest
> path to vertex V and the advertised cost of the link
> between vertices V and W.  If D is:" — §16.1, `rfc2328.txt:8142-8146`

- Strength: description. Class: end-to-end.
- Check idea: Give a link of known cost. Check that the route cost equals the cost to V plus the cost of the link.

### RFC2328-SPF-28

**Step 2d: if D is greater than the value of W on the candidate list, the router examines the next link.**

> "o   Greater than the value that already appears for
> vertex W on the candidate list, then examine the
> next link." — §16.1, `rfc2328.txt:8155-8157`

- Strength: description. Class: end-to-end.
- Check idea: Give a second, more expensive path to W. Check that the route and the next hops do not change.

### RFC2328-SPF-29

**Step 2d: if D equals the value of W on the candidate list, the router adds the next hops of the new link to the next hops of W.**

> "o   Equal to the value that appears for vertex W on the
> candidate list, calculate the set of next hops that
> result from using the advertised link.  Input to
> this calculation is the destination (W), and its
> parent (V).  This calculation is shown in Section
> 16.1.1.  This set of hops should be added to the
> next hop values that appear for W on the candidate
> list." — §16.1, `rfc2328.txt:8159-8166`

- Strength: should. Class: end-to-end.
- Check idea: Give two equal-cost paths to W. Check that the routing table entry for W lists the next hops of both paths.

### RFC2328-SPF-30

**Step 2d: if D is less than the value of W, or W is not on the candidate list, the router sets the distance of W to D and sets its next hops from the new link.**

> "o   Less than the value that appears for vertex W on the
> candidate list, or if W does not yet appear on the
> candidate list, then set the entry for W on the
> candidate list to indicate a distance of D from the
> root.  Also calculate the list of next hops that
> result from using the advertised link, setting the
> next hop values for W accordingly.  The next hop
> calculation is described in Section 16.1.1; it takes
> as input the destination (W) and its parent (V)." — §16.1, `rfc2328.txt:8168-8176`

- Strength: description. Class: end-to-end.
- Check idea: Give a cheaper path to W after a first path. Check that the route uses only the next hops of the cheaper path.

### RFC2328-SPF-31

**Step 3: when the candidate list is empty, stage 1 ends.**

> "(3) If at this step the candidate list is empty, the shortest-
> path tree (of transit vertices) has been completely built
> and this stage of the procedure terminates.  Otherwise," — §16.1, `rfc2328.txt:8178-8180`

- Strength: description. Class: internal.
- Check idea: Check that the calculation ends with a finite tree when no candidate vertex is left.

### RFC2328-SPF-32

**Step 3: otherwise, the router adds the candidate vertex that is closest to the root to the tree and removes it from the candidate list.**

> "and this stage of the procedure terminates.  Otherwise,
> choose the vertex belonging to the candidate list that is
> closest to the root, and add it to the shortest-path tree
> (removing it from the candidate list in the process). Note" — §16.1, `rfc2328.txt:8180-8183`

- Strength: description. Class: internal.
- Check idea: Give candidates of different distance. Check that the nearest one gets its final routing table entry first.

### RFC2328-SPF-33

**Step 3: when several vertices are equally close to the root, the router chooses network vertices before router vertices.**

> "(removing it from the candidate list in the process). Note
> that when there is a choice of vertices closest to the root,
> network vertices must be chosen before router vertices in
> order to necessarily find all equal-cost paths. This is" — §16.1, `rfc2328.txt:8183-8186`

- Strength: must. Class: end-to-end.
- Check idea: Give a router and a transit network at equal distance. Check that the router finds all equal-cost paths.

### RFC2328-SPF-34

**Step 4: for each routing table entry that it modifies, the router sets the area to Area A, the path type to intra-area, and the cost to the calculated distance.**

> "(4) Possibly modify the routing table.  For those routing table
> entries modified, the associated area will be set to Area A,
> the path type will be set to intra-area, and the cost will
> be set to the newly discovered shortest path's calculated
> distance." — §16.1, `rfc2328.txt:8191-8195`

- Strength: description. Class: end-to-end.
- Check idea: Add an intra-area route. Check that the entry shows the area, the type intra-area and the cost of the shortest path.

### RFC2328-SPF-35

**Step 4: when the new vertex is an area border router or an AS boundary router, the router adds an entry with destination type "router" and copies the Options field of the router-LSA into it.**

> "If the newly added vertex is an area border router or AS
> boundary router, a routing table entry is added whose
> destination type is "router".  The Options field found in
> the associated router-LSA is copied into the routing table
> entry's Optional capabilities field. Call the newly added" — §16.1, `rfc2328.txt:8205-8209`

- Strength: description. Class: internal.
- Check idea: Add an AS boundary router to an area. Check that the table has a router entry with the Options field of its router-LSA.

### RFC2328-SPF-36

**Step 4: when the new vertex is the endpoint of a virtual link that uses Area A as transit area, the router declares the virtual link up.**

> "vertex Router X.  If Router X is the endpoint of one of the
> calculating router's virtual links, and the virtual link
> uses Area A as Transit area:  the virtual link is declared
> up, the IP address of the virtual interface is set to the IP" — §16.1, `rfc2328.txt:8210-8213`

- Strength: description. Class: end-to-end.
- Check idea: Configure a virtual link through Area A. Make its endpoint reachable. Check that the virtual link comes up.

### RFC2328-SPF-37

**Step 4: for such a virtual link, the router sets the IP address of the virtual interface to the address of the outgoing interface, and the IP address of the virtual neighbor to the interface address of Router X that points back to the root.**

> "up, the IP address of the virtual interface is set to the IP
> address of the outgoing interface calculated above for
> Router X, and the virtual neighbor's IP address is set to
> Router X's interface address (contained in Router X's
> router-LSA) that points back to the root of the shortest-
> path tree; equivalently, this is the interface that points
> back to Router X's parent vertex on the shortest-path tree
> (similar to the calculation in Section 16.1.1)." — §16.1, `rfc2328.txt:8213-8220`

- Strength: description. Class: wire.
- Check idea: Bring up a virtual link. Check that the router sends packets to the virtual neighbor at the interface address from the router-LSA of Router X.

### RFC2328-SPF-38

**Step 4: for a new transit network vertex, the router uses the network number, the Link State ID masked with the subnet mask of the network-LSA, as the Destination ID.**

> "If the newly added vertex is a transit network, the routing
> table entry for the network is located.  The entry's
> Destination ID is the IP network number, which can be
> obtained by masking the Vertex ID (Link State ID) with its
> associated subnet mask (found in the body of the associated
> network-LSA).  If the routing table entry already exists" — §16.1, `rfc2328.txt:8222-8227`

- Strength: description. Class: end-to-end.
- Check idea: Add a transit network. Check that the route has the network number as destination, not the address of the Designated Router.

### RFC2328-SPF-39

**Step 4: when an intra-area route to the network exists, the router overwrites the entry only if the new path is just as short and the Link State Origin has a smaller Link State ID than the new LSA.**

> "network-LSA).  If the routing table entry already exists
> (i.e., there is already an intra-area route to the
> destination installed in the routing table), multiple
> vertices have mapped to the same IP network.  For example,
> this can occur when a new Designated Router is being
> established.  In this case, the current routing table entry
> should be overwritten if and only if the newly found path is
> just as short and the current routing table entry's Link
> State Origin has a smaller Link State ID than the newly
> added vertex' LSA." — §16.1, `rfc2328.txt:8227-8236`

- Strength: should. Class: end-to-end.
- Check idea: Elect a new Designated Router so that two network-LSAs map to one network. Check that the entry keeps the origin with the larger Link State ID.

### RFC2328-SPF-40

**Step 4: when no entry exists for the network, the router adds one and sets its Link State Origin to the LSA of the new vertex.**

> "If there is no routing table entry for the network (the
> usual case), a routing table entry for the IP network should
> be added.  The routing table entry's Link State Origin
> should be set to the newly added vertex' LSA." — §16.1, `rfc2328.txt:8238-8241`

- Strength: should. Class: internal.
- Check idea: Add a transit network. Check that the table has an entry that names the network-LSA as origin.

### RFC2328-SPF-41

**Step 5: the router returns to step 2 and repeats.**

> "(5) Iterate the algorithm by returning to Step 2." — §16.1, `rfc2328.txt:8243`

- Strength: description. Class: internal.
- Check idea: Check that the calculation continues until no candidate is left.

### RFC2328-SPF-42

**Stage 2: the router examines all router vertices again and discards the unreachable ones.**

> "The stub networks are added to the tree in the procedure's
> second stage.  In this stage, all router vertices are again
> examined.  Those that have been determined to be unreachable in
> the above first phase are discarded.  For each reachable router" — §16.1, `rfc2328.txt:8255-8258`

- Strength: description. Class: end-to-end.
- Check idea: Add a stub network on an unreachable router. Check that the router installs no route to it.

### RFC2328-SPF-43

**Stage 2: for each reachable router vertex V, the router examines each stub network link of its router-LSA.**

> "the above first phase are discarded.  For each reachable router
> vertex (call it V), the associated router-LSA is found in the
> link state database.  Each stub network link appearing in the
> LSA is then examined, and the following steps are executed:" — §16.1, `rfc2328.txt:8258-8261`

- Strength: description. Class: end-to-end.
- Check idea: Add stub network links to a reachable router. Check that the router installs a route to each stub network.

### RFC2328-SPF-44

**Stage 2 step 1: the router calculates the distance D of the stub network as the distance to V plus the advertised cost of the stub link. A larger D than the current cost ends the check of that link.**

> "(1) Calculate the distance D of stub network from the root.  D
> is equal to the distance from the root to the router vertex
> (calculated in stage 1), plus the stub network link's
> advertised cost.  Compare this distance to the current best
> cost to the stub network.  This is done by looking up the
> stub network's current routing table entry.  If the
> calculated distance D is larger, go on to examine the next
> stub network link in the LSA." — §16.1, `rfc2328.txt:8263-8270`

- Strength: description. Class: end-to-end.
- Check idea: Advertise a stub network from two routers with different cost. Check that the route uses the cheaper one.

### RFC2328-SPF-45

**Stage 2 step 2: when D equals the current cost, the router adds the new next hops to the entry.**

> "(2) If this step is reached, the stub network's routing table
> entry must be updated.  Calculate the set of next hops that
> would result from using the stub network link.  This
> calculation is shown in Section 16.1.1; input to this
> calculation is the destination (the stub network) and the
> parent vertex (the router vertex).  If the distance D is the
> same as the current routing table cost, simply add this set
> of next hops to the routing table entry's list of next hops.
> In this case, the routing table already has a Link State" — §16.1, `rfc2328.txt:8272-8280`

- Strength: must (the entry is updated). Class: end-to-end.
- Check idea: Advertise a stub network with equal cost from two routers. Check that the entry has the next hops of both.

### RFC2328-SPF-46

**Stage 2 step 2: when D equals the current cost and the Link State Origin is a router-LSA with a smaller Link State ID than the Router ID of V, the router resets the Link State Origin to the router-LSA of V.**

> "In this case, the routing table already has a Link State
> Origin.  If this Link State Origin is a router-LSA whose
> Link State ID is smaller than V's Router ID, reset the Link
> State Origin to V's router-LSA." — §16.1, `rfc2328.txt:8280-8283`

- Strength: description. Class: internal.
- Check idea: Advertise a stub network with equal cost from two routers. Check that the origin is the router with the larger Router ID.

### RFC2328-SPF-47

**Stage 2 step 2: when D is smaller than the current cost, the router sets the cost to D, replaces the next hops, and sets the Link State Origin to the router-LSA of V.**

> "Otherwise D is smaller than the routing table cost.
> Overwrite the current routing table entry by setting the
> routing table entry's cost to D, and by setting the entry's
> list of next hops to the newly calculated set.  Set the
> routing table entry's Link State Origin to V's router-LSA.
> Then go on to examine the next stub network link." — §16.1, `rfc2328.txt:8285-8290`

- Strength: description. Class: end-to-end.
- Check idea: Advertise a stub network from a nearer router after a farther one. Check that the route uses only the nearer router.

### RFC2328-SPF-48

**Stage 2: for each entry that it adds or modifies, the router sets the area to Area A and the path type to intra-area.**

> "For all routing table entries added/modified in the second
> stage, the associated area will be set to Area A and the path
> type will be set to intra-area.  When the list of reachable" — §16.1, `rfc2328.txt:8293-8295`

- Strength: description. Class: end-to-end.
- Check idea: Add a stub network route. Check that the entry shows Area A and path type intra-area.

### RFC2328-SPF-49

**Stage 2 ends when the list of reachable router-LSAs is empty, and all intra-area routes of Area A are then known.**

> "type will be set to intra-area.  When the list of reachable
> router-LSAs is exhausted, the second stage is completed.  At" — §16.1, `rfc2328.txt:8295-8296`
>
> and
>
> "this time, all intra-area routes associated with Area A have
> been determined." — §16.1, `rfc2328.txt:8305-8306`

- Strength: description. Class: internal.
- Check idea: Check that every stub network of every reachable router has a route after the calculation.

### RFC2328-SPF-50

**A router may use another algorithm than the two-stage method, but it must produce an identical tree.**

> "The specification does not require that the above two stage
> method be used to calculate the shortest path tree.  However, if
> another algorithm is used, an identical tree must be produced." — §16.1, `rfc2328.txt:8308-8310`

- Strength: must. Class: end-to-end.
- Check idea: Compare the routes of the router with the routes of the two-stage method on the same database. Check that they are identical.

### RFC2328-SPF-51

**Links between transit vertices must be bidirectional to enter the tree.**

> "For this reason, it is important to note that links between
> transit vertices must be bidirectional in order to be included
> in the above tree.  It should also be mentioned that more" — §16.1, `rfc2328.txt:8311-8313`

- Strength: must. Class: end-to-end.
- Check idea: Advertise a link in one direction only. Check that the router installs no route over that link.

### RFC2328-SPF-52

**A next hop consists of the outgoing interface and the IP address of the next hop router, if any.**

> "This section explains how to calculate the current set of
> next hops to use for a destination.  Each next hop consists
> of the outgoing interface to use in forwarding packets to
> the destination together with the IP address of the next hop
> router (if any).  The next hop calculation is invoked each" — §16.1.1, `rfc2328.txt:8320-8324`

- Strength: description. Class: end-to-end.
- Check idea: Check that a route over a broadcast network has an interface and a next hop address.

### RFC2328-SPF-53

**The router starts the next hop calculation each time it finds a shorter path to the destination, in stage 1 or in stage 2.**

> "router (if any).  The next hop calculation is invoked each
> time a shorter path to the destination is discovered.  This
> can happen in either stage of the shortest-path tree
> calculation (see Section 16.1).  In stage 1 of the
> shortest-path tree calculation a shorter path is found as
> the destination is added to the candidate list, or when the
> destination's entry on the candidate list is modified (Step
> 2d of Stage 1).  In stage 2 a shorter path is discovered
> each time the destination's routing table entry is modified
> (Step 2 of Stage 2)." — §16.1.1, `rfc2328.txt:8324-8333`

- Strength: description. Class: internal.
- Check idea: Change a link cost so that a shorter path exists. Check that the next hops change to those of the shorter path.

### RFC2328-SPF-54

**The routing table entry of the destination always has the next hops of the absolute shortest paths at the end of the calculation.**

> "The set of next hops to use for the destination may be
> recalculated several times during the shortest-path tree
> calculation, as shorter and shorter paths are discovered.
> In the end, the destination's routing table entry will
> always reflect the next hops resulting from the absolute
> shortest path(s)." — §16.1.1, `rfc2328.txt:8335-8340`

- Strength: may (the next hops are recalculated). Class: end-to-end.
- Check idea: Make several paths of different cost available. Check that the final entry has only next hops of the cheapest paths.

### RFC2328-SPF-55

**The input of the next hop calculation is the destination and its parent. The parent is always a router or a transit network.**

> "Input to the next hop calculation is a) the destination and
> b) its parent in the current shortest path between the root
> (the calculating router) and the destination.  The parent is
> always a transit vertex (i.e., always a router or a transit
> network)." — §16.1.1, `rfc2328.txt:8342-8346`

- Strength: description. Class: internal.
- Check idea: Check that the next hops of a destination depend on its parent in the tree.

### RFC2328-SPF-56

**When at least one router lies between the destination and the root, the destination inherits the next hops of its parent.**

> "If there is at least one intervening router in the current
> shortest path between the destination and the root, the
> destination simply inherits the set of next hops from the
> parent.  Otherwise, there are two cases.  In the first case," — §16.1.1, `rfc2328.txt:8355-8358`

- Strength: description. Class: end-to-end.
- Check idea: Place a destination two hops away. Check that its next hops equal the next hops of the first router.

### RFC2328-SPF-57

**When the parent is the root, the outgoing interface is the OSPF interface that connects to the destination network or router.**

> "parent.  Otherwise, there are two cases.  In the first case,
> the parent vertex is the root (the calculating router
> itself).  This means that the destination is either a
> directly connected network or directly connected router.
> The outgoing interface in this case is simply the OSPF
> interface connecting to the destination network/router. If" — §16.1.1, `rfc2328.txt:8358-8363`

- Strength: description. Class: end-to-end.
- Check idea: Connect a network directly to the router. Check that the route leaves through the interface of that network.

### RFC2328-SPF-58

**When the destination is a router on a Point-to-MultiPoint network, the next hop addresses come from the links of its router-LSA that point back to the router and have a Link Data field in the network.**

> "the destination is a router which connects to the
> calculating router via a Point-to-MultiPoint network, the
> destination's next hop IP address(es) can be determined by
> examining the destination's router-LSA: each link pointing
> back to the calculating router and having a Link Data field
> belonging to the Point-to-MultiPoint network provides an IP
> address of the next hop router. If the destination is a" — §16.1.1, `rfc2328.txt:8364-8370`

- Strength: description. Class: end-to-end.
- Check idea: Connect a neighbor router over a Point-to-MultiPoint network. Check that the next hop address is the address from the Link Data field of its router-LSA.

### RFC2328-SPF-59

**A directly connected network, or a router over a point-to-point interface, needs no next hop IP address.**

> "address of the next hop router. If the destination is a
> directly connected network, or a router which connects to
> the calculating router via a point-to-point interface, no
> next hop IP address is required. If the destination is a" — §16.1.1, `rfc2328.txt:8370-8373`

- Strength: must (required). Class: end-to-end.
- Check idea: Connect a router over a point-to-point interface. Check that the route has an interface and no next hop address.

### RFC2328-SPF-60

**For a router that connects over a virtual link, the router defers the next hop until the calculation of Section 16.3.**

> "next hop IP address is required. If the destination is a
> router connected to the calculating router via a virtual
> link, the setting of the next hop should be deferred until
> the calculation in Section 16.3." — §16.1.1, `rfc2328.txt:8373-8376`

- Strength: should. Class: internal.
- Check idea: Bring up a virtual link. Check that the next hop of the virtual neighbor is set after the transit area calculation.

### RFC2328-SPF-61

**When the parent is a network that connects the router directly to the destination router, the next hops come from the links of the destination router-LSA that point back to the parent network.**

> "In the second case, the parent vertex is a network that
> directly connects the calculating router to the destination
> router.  The list of next hops is then determined by
> examining the destination's router-LSA.  For each link in
> the router-LSA that points back to the parent network, the
> link's Link Data field provides the IP address of a next hop" — §16.1.1, `rfc2328.txt:8378-8383`

- Strength: description. Class: end-to-end.
- Check idea: Connect a destination router over a broadcast network. Check that the next hop address is the Link Data address of its link to the network.

### RFC2328-SPF-62

**The outgoing interface follows from the next hop IP address, or it comes from the parent network.**

> "link's Link Data field provides the IP address of a next hop
> router.  The outgoing interface to use can then be derived
> from the next hop IP address (or it can be inherited from
> the parent network)." — §16.1.1, `rfc2328.txt:8383-8386`

- Strength: description. Class: end-to-end.
- Check idea: Check that the route leaves through the interface of the network that holds the next hop address.

## ENC: Encapsulation of OSPF packets

### RFC2328-ENC-1

**OSPF packets have only IP and local data-link headers.**

> "OSPF runs directly over the Internet Protocol's network layer.  OSPF
> packets are therefore encapsulated solely by IP and local data-link
> headers." — §A.1, `rfc2328.txt:9222-9224`

- Strength: description. Class: wire.
- Check idea: Capture an OSPF packet. Check that the data-link header is followed by an IP header and then the OSPF packet, with no transport header.

### RFC2328-ENC-2

**OSPF defines no fragmentation of its packets and uses IP fragmentation for packets larger than the MTU.**

> "OSPF does not define a way to fragment its protocol packets, and
> depends on IP fragmentation when transmitting packets larger than
> the network MTU. If necessary, the length of OSPF packets can be up" — §A.1, `rfc2328.txt:9226-9228`

- Strength: description. Class: wire.
- Check idea: Send an OSPF packet larger than the MTU. Check that the router fragments it at the IP layer.

### RFC2328-ENC-3

**An OSPF packet can be up to 65,535 bytes long, including the IP header.**

> "the network MTU. If necessary, the length of OSPF packets can be up
> to 65,535 bytes (including the IP header).  The OSPF packet types" — §A.1, `rfc2328.txt:9228-9229`

- Strength: description. Class: encoding.
- Check idea: Check that no OSPF packet exceeds 65,535 bytes with the IP header.

### RFC2328-ENC-4

**The router should split large Database Description, Link State Request, Link State Update and Link State Acknowledgment packets, and should avoid IP fragmentation.**

> "that are likely to be large (Database Description Packets, Link
> State Request, Link State Update, and Link State Acknowledgment
> packets) can usually be split into several separate protocol
> packets, without loss of functionality.  This is recommended; IP
> fragmentation should be avoided whenever possible.  Using this" — §A.1, `rfc2328.txt:9230-9234`

- Strength: should. Class: wire.
- Check idea: Create a Link State Update that exceeds the MTU. Check that the router sends several packets and no IP fragments.

### RFC2328-ENC-5

**The router should limit the size of OSPF packets on virtual links to 576 bytes, unless it performs Path MTU Discovery.**

> "reasoning, an attempt should be made to limit the sizes of OSPF
> packets sent over virtual links to 576 bytes unless Path MTU
> Discovery is being performed (see [Ref22])." — §A.1, `rfc2328.txt:9235-9237`

- Strength: should. Class: wire.
- Check idea: Send a large Link State Update over a virtual link. Check that each packet is at most 576 bytes.

### RFC2328-ENC-6

**The router should never forward the packets that it sends to the OSPF multicast addresses; they travel one hop.**

> "addresses are used.  Packets sent to these multicast addresses
> should never be forwarded; they are meant to travel a single hop
> only.  To ensure that these packets will not travel multiple" — §A.1, `rfc2328.txt:9243-9245`

- Strength: must not (never). Class: end-to-end.
- Check idea: Send an OSPF multicast packet to a router that has a second interface. Check that the router does not forward it.

### RFC2328-ENC-7

**The router sets the IP TTL of the OSPF multicast packets to 1.**

> "only.  To ensure that these packets will not travel multiple
> hops, their IP TTL must be set to 1." — §A.1, `rfc2328.txt:9245-9246`

- Strength: must. Class: wire.
- Check idea: Capture a Hello packet. Check that the IP TTL is 1.

### RFC2328-ENC-8

**AllSPFRouters is the IP multicast address 224.0.0.5.**

> "AllSPFRouters
> This multicast address has been assigned the value
> 224.0.0.5.  All routers running OSPF should be prepared to" — §A.1, `rfc2328.txt:9255-9257`

- Strength: description. Class: encoding.
- Check idea: Capture a Hello packet. Check that the destination address is 224.0.0.5.

### RFC2328-ENC-9

**All routers that run OSPF are prepared to receive packets for 224.0.0.5.**

> "224.0.0.5.  All routers running OSPF should be prepared to
> receive packets sent to this address.  Hello packets are" — §A.1, `rfc2328.txt:9257-9258`

- Strength: should. Class: end-to-end.
- Check idea: Send a Hello packet to 224.0.0.5. Check that the router accepts it.

### RFC2328-ENC-10

**The router always sends Hello packets to AllSPFRouters.**

> "receive packets sent to this address.  Hello packets are
> always sent to this destination.  Also, certain OSPF" — §A.1, `rfc2328.txt:9258-9259`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet on a broadcast network. Check that the destination is 224.0.0.5.

### RFC2328-ENC-11

**The router sends certain protocol packets to AllSPFRouters during flooding.**

> "always sent to this destination.  Also, certain OSPF
> protocol packets are sent to this address during the
> flooding procedure." — §A.1, `rfc2328.txt:9259-9261`

- Strength: description. Class: wire.
- Check idea: Flood an LSA on a broadcast network. Check that some packets go to 224.0.0.5.

### RFC2328-ENC-12

**AllDRouters is the IP multicast address 224.0.0.6.**

> "AllDRouters
> This multicast address has been assigned the value
> 224.0.0.6.  Both the Designated Router and Backup Designated" — §A.1, `rfc2328.txt:9263-9265`

- Strength: description. Class: encoding.
- Check idea: Capture a flooding packet to the Designated Router. Check that the destination address is 224.0.0.6.

### RFC2328-ENC-13

**The Designated Router and the Backup Designated Router must be prepared to receive packets for 224.0.0.6.**

> "224.0.0.6.  Both the Designated Router and Backup Designated
> Router must be prepared to receive packets destined to this
> address.  Certain OSPF protocol packets are sent to this" — §A.1, `rfc2328.txt:9265-9267`

- Strength: must. Class: end-to-end.
- Check idea: Send a Link State Update to 224.0.0.6. Check that the Designated Router and the Backup Designated Router accept it.

### RFC2328-ENC-14

**The router sends certain protocol packets to AllDRouters during flooding.**

> "address.  Certain OSPF protocol packets are sent to this
> address during the flooding procedure." — §A.1, `rfc2328.txt:9267-9268`

- Strength: description. Class: wire.
- Check idea: Flood an LSA from a router that is not the Designated Router. Check that some packets go to 224.0.0.6.

### RFC2328-ENC-15

**OSPF is IP protocol number 89.**

> "o   OSPF is IP protocol number 89.  This number has been registered
> with the Network Information Center.  IP protocol number" — §A.1, `rfc2328.txt:9270-9271`

- Strength: description. Class: encoding.
- Check idea: Capture an OSPF packet. Check that the IP protocol field is 89.

### RFC2328-ENC-16

**The router sends all OSPF packets with the TOS value of binary 0000.**

> "o   All OSPF routing protocol packets are sent using the normal
> service TOS value of binary 0000 defined in [Ref12]." — §A.1, `rfc2328.txt:9274-9275`

- Strength: description. Class: encoding.
- Check idea: Capture OSPF packets. Check that the TOS bits of the IP header are 0000.

### RFC2328-ENC-17

**The router sends OSPF packets with IP precedence Internetwork Control.**

> "o   Routing protocol packets are sent with IP precedence set to
> Internetwork Control.  OSPF protocol packets should be given" — §A.1, `rfc2328.txt:9277-9278`

- Strength: description. Class: encoding.
- Check idea: Capture OSPF packets. Check that the IP precedence is Internetwork Control.

### RFC2328-ENC-18

**The router gives OSPF packets precedence over regular IP data traffic, in sending and in receiving.**

> "Internetwork Control.  OSPF protocol packets should be given
> precedence over regular IP data traffic, in both sending and
> receiving.  Setting the IP precedence field in the IP header to" — §A.1, `rfc2328.txt:9278-9280`

- Strength: should. Class: end-to-end.
- Check idea: Overload the router with data traffic. Check that Hello packets are still sent and received in time.

## OPT: The Options field

### RFC2328-OPT-1

**The Options field is present in Hello packets, Database Description packets and all LSAs.**

> "The OSPF Options field is present in OSPF Hello packets, Database
> Description packets and all LSAs.  The Options field enables OSPF
> routers to support (or not support) optional capabilities, and to" — §A.2, `rfc2328.txt:9307-9309`

- Strength: description. Class: wire.
- Check idea: Capture the packets. Check that the Hello, Database Description and LSAs have an Options field.

### RFC2328-OPT-2

**The router clears unrecognized bits of the Options field in Hello packets, Database Description packets and originated LSAs.**

> "is described briefly below. Routers should reset (i.e.  clear)
> unrecognized bits in the Options field when sending Hello packets or
> Database Description packets and when originating LSAs. Conversely,
> routers encountering unrecognized Option bits in received Hello" — §A.2, `rfc2328.txt:9325-9328`

- Strength: should. Class: wire.
- Check idea: Capture Hello packets, Database Description packets and originated LSAs. Check that unassigned bits are zero.

### RFC2328-OPT-3

**The router ignores the capability of unrecognized Options bits in received Hello packets, Database Description packets or LSAs, and processes the packet normally.**

> "Database Description packets and when originating LSAs. Conversely,
> routers encountering unrecognized Option bits in received Hello
> Packets, Database Description packets or LSAs should ignore the
> capability and process the packet/LSA normally." — §A.2, `rfc2328.txt:9327-9330`

- Strength: should. Class: end-to-end.
- Check idea: Send a Hello packet with an unassigned Options bit set. Check that the router forms the adjacency.

### RFC2328-OPT-4

**The bits of the Options field are, from the high bit to the low bit: unused, unused, DC, EA, N/P, MC, E, unused.**

> "| * | * | DC | EA | N/P | MC | E | * |" — §A.2, `rfc2328.txt:9333`

- Strength: description. Class: encoding.
- Check idea: Set only one option. Check that the matching bit position is set in the Options byte.

### RFC2328-OPT-5

**The E-bit describes the way AS-external-LSAs are flooded.**

> "E-bit
> This bit describes the way AS-external-LSAs are flooded, as
> described in Sections 3.6, 9.5, 10.8 and 12.1.2 of this memo." — §A.2, `rfc2328.txt:9339-9341`

- Strength: description. Class: encoding.
- Check idea: Check that a router that floods AS-external-LSAs sets the E-bit.

### RFC2328-OPT-6

**The MC-bit describes whether IP multicast datagrams are forwarded as in the multicast extensions.**

> "MC-bit
> This bit describes whether IP multicast datagrams are forwarded
> according to the specifications in [Ref18]." — §A.2, `rfc2328.txt:9343-9345`

- Strength: description. Class: encoding.
- Check idea: Check that the MC-bit is zero in a router that does not forward multicast datagrams.

### RFC2328-OPT-7

**The N/P-bit describes the handling of Type-7 LSAs.**

> "N/P-bit
> This bit describes the handling of Type-7 LSAs, as specified in
> [Ref19]." — §A.2, `rfc2328.txt:9355-9357`

- Strength: description. Class: encoding.
- Check idea: Check that the N/P-bit is zero in a router that does not handle Type-7 LSAs.

### RFC2328-OPT-8

**The EA-bit describes the willingness to receive and forward External-Attributes-LSAs.**

> "EA-bit
> This bit describes the router's willingness to receive and
> forward External-Attributes-LSAs, as specified in [Ref20]." — §A.2, `rfc2328.txt:9359-9361`

- Strength: description. Class: encoding.
- Check idea: Check that the EA-bit is zero in a router that does not forward External-Attributes-LSAs.

### RFC2328-OPT-9

**The DC-bit describes the handling of demand circuits.**

> "DC-bit
> This bit describes the router's handling of demand circuits, as
> specified in [Ref21]." — §A.2, `rfc2328.txt:9363-9365`

- Strength: description. Class: encoding.
- Check idea: Check that the DC-bit is zero in a router that does not handle demand circuits.

## PKT: The OSPF packet header

### RFC2328-PKT-1

**Every OSPF packet starts with a standard header of 24 bytes.**

> "Every OSPF packet starts with a standard 24 byte header.  This
> header contains all the information necessary to determine whether" — §A.3.1, `rfc2328.txt:9457-9458`

- Strength: description. Class: encoding.
- Check idea: Capture any OSPF packet. Check that the fixed header before the packet body is 24 bytes long.

### RFC2328-PKT-2

**The Version # field is one byte and holds 2 in OSPF version 2.**

> "The OSPF version number.  This specification documents version 2
> of the protocol." — §A.3.1, `rfc2328.txt:9482-9483`

- Strength: description. Class: wire.
- Check idea: Capture packets of every type. Check that the Version # field is 2.

### RFC2328-PKT-3

**The Type field is one byte and holds a value from 1 to 5 that names the packet type.**

> "The OSPF packet types are as follows. See Sections A.3.2 through
> A.3.6 for details." — §A.3.1, `rfc2328.txt:9486-9487`;
> and "1      Hello
> 2      Database Description
> 3      Link State Request
> 4      Link State Update
> 5      Link State Acknowledgment" — §A.3.1, `rfc2328.txt:9508-9512`

- Strength: description. Class: wire.
- Check idea: Capture one packet of each kind. Check that the Type field is 1 for a Hello packet, 2 for a Database Description packet, 3 for a Link State Request, 4 for a Link State Update and 5 for a Link State Acknowledgment.

### RFC2328-PKT-4

**The Packet length field is two bytes and gives the length of the whole packet, header included.**

> "The length of the OSPF protocol packet in bytes.  This length
> includes the standard OSPF header." — §A.3.1, `rfc2328.txt:9518-9519`

- Strength: description. Class: encoding.
- Check idea: Capture packets of different sizes. Check that the Packet length field equals the number of bytes of the OSPF packet, header included.

### RFC2328-PKT-5

**The Router ID field is four bytes and holds the Router ID of the router that sends the packet.**

> "The Router ID of the packet's source." — §A.3.1, `rfc2328.txt:9522`

- Strength: description. Class: wire.
- Check idea: Capture packets from a router. Check that the Router ID field is the Router ID of the sending router.

### RFC2328-PKT-6

**The Area ID field is 32 bits and names the one area that the packet belongs to.**

> "A 32 bit number identifying the area that this packet belongs
> to.  All OSPF packets are associated with a single area.  Most
> travel a single hop only.  Packets travelling over a virtual" — §A.3.1, `rfc2328.txt:9525-9527`

- Strength: description. Class: wire.
- Check idea: Capture packets from an interface that belongs to one area. Check that the Area ID field holds the Area ID of that area.

### RFC2328-PKT-7

**A packet that travels over a virtual link carries the backbone Area ID 0.0.0.0.**

> "travel a single hop only.  Packets travelling over a virtual
> link are labelled with the backbone Area ID of 0.0.0.0." — §A.3.1, `rfc2328.txt:9527-9528`

- Strength: description. Class: wire.
- Check idea: Capture a packet sent over a virtual link. Check that the Area ID field is 0.0.0.0.

### RFC2328-PKT-8

**The Checksum field is 16 bits and holds the standard IP checksum of the packet, without the Authentication field.**

> "The standard IP checksum of the entire contents of the packet,
> starting with the OSPF packet header but excluding the 64-bit
> authentication field.  This checksum is calculated as the 16-bit
> one's complement of the one's complement sum of all the 16-bit
> words in the packet, excepting the authentication field.  If the" — §A.3.1, `rfc2328.txt:9531-9535`

- Strength: description. Class: encoding.
- Check idea: Capture packets. Recompute the one's complement of the one's complement sum of the 16-bit words of the packet, without the 64-bit Authentication field. Check that the result equals the Checksum field.

### RFC2328-PKT-9

**A packet of odd length is padded with one zero byte for the checksum calculation.**

> "packet's length is not an integral number of 16-bit words, the
> packet is padded with a byte of zero before checksumming.  The" — §A.3.1, `rfc2328.txt:9536-9537`

- Strength: description. Class: encoding.
- Check idea: Capture a packet with an odd length. Check that the Checksum field is correct when one zero byte is appended for the calculation.

### RFC2328-PKT-10

**The checksum is part of the authentication of the packet, and some authentication types omit the checksum calculation.**

> "checksum is considered to be part of the packet authentication
> procedure; for some authentication types the checksum
> calculation is omitted." — §A.3.1, `rfc2328.txt:9538-9540`

- Strength: description. Class: wire.
- Check idea: Capture packets for an authentication type that omits the checksum. Check the value of the Checksum field against the rule of that type.

### RFC2328-PKT-11

**The AuType field is 16 bits and identifies the authentication procedure of the packet.**

> "Identifies the authentication procedure to be used for the
> packet.  Authentication is discussed in Appendix D of the" — §A.3.1, `rfc2328.txt:9543-9544`

- Strength: description. Class: wire.
- Check idea: Capture packets from an interface with a configured authentication type. Check that the AuType field holds the number of that type.

### RFC2328-PKT-12

**The Authentication field is 64 bits and holds the data of the authentication scheme.**

> "A 64-bit field for use by the authentication scheme. See" — §A.3.1, `rfc2328.txt:9556`

- Strength: description. Class: encoding.
- Check idea: Capture packets. Check that the Authentication field is 8 bytes long, at the end of the 24-byte header.

## HELLOF: The Hello packet

### RFC2328-HELLOF-1

**A Hello packet is OSPF packet type 1.**

> "Hello packets are OSPF packet type 1.  These packets are sent" — §A.3.2, `rfc2328.txt:9607`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Check that the Type field is 1.

### RFC2328-HELLOF-2

**A router sends Hello packets periodically on all interfaces, virtual links included.**

> "Hello packets are OSPF packet type 1.  These packets are sent
> periodically on all interfaces (including virtual links) in order to
> establish and maintain neighbor relationships.  In addition, Hello" — §A.3.2, `rfc2328.txt:9607-9609`

- Strength: description. Class: wire.
- Check idea: Watch every interface of a router, a virtual link included. Check that Hello packets leave at regular intervals.

### RFC2328-HELLOF-3

**A router multicasts Hello packets on a physical network that has a multicast or broadcast capability.**

> "establish and maintain neighbor relationships.  In addition, Hello
> Packets are multicast on those physical networks having a multicast
> or broadcast capability, enabling dynamic discovery of neighboring
> routers." — §A.3.2, `rfc2328.txt:9609-9612`

- Strength: description. Class: wire.
- Check idea: Watch a broadcast network. Check that the Hello packets of a router go to a multicast address.

### RFC2328-HELLOF-4

**All routers on a common network must agree on the network mask, the HelloInterval and the RouterDeadInterval.**

> "All routers connected to a common network must agree on certain
> parameters (Network mask, HelloInterval and RouterDeadInterval)." — §A.3.2, `rfc2328.txt:9614-9615`

- Strength: must. Class: end-to-end.
- Check idea: Connect two routers to one network with different values of one of the three parameters. Check that the two routers do not become neighbors.

### RFC2328-HELLOF-5

**A router puts the network mask, the HelloInterval and the RouterDeadInterval in its Hello packets, so that a difference can stop a neighbor relationship.**

> "parameters (Network mask, HelloInterval and RouterDeadInterval).
> These parameters are included in Hello packets, so that differences
> can inhibit the forming of neighbor relationships.  A detailed" — §A.3.2, `rfc2328.txt:9615-9617`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Check that it holds the network mask, the HelloInterval and the RouterDeadInterval of the sending interface.

### RFC2328-HELLOF-6

**The Network mask field is four bytes and holds the network mask of the sending interface.**

> "Network mask
> The network mask associated with this interface.  For example,
> if the interface is to a class B network whose third byte is
> used for subnetting, the network mask is 0xffffff00." — §A.3.2, `rfc2328.txt:9661-9664`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet from an interface with a known mask. Check that the Network mask field holds that mask.

### RFC2328-HELLOF-7

**The Options field is one byte and holds the optional capabilities of the sending router.**

> "The optional capabilities supported by the router, as documented
> in Section A.2." — §A.3.2, `rfc2328.txt:9667-9668`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet. Check that the Options field holds the capability bits that the router supports.

### RFC2328-HELLOF-8

**The HelloInterval field is two bytes and holds the number of seconds between the Hello packets of the router.**

> "The number of seconds between this router's Hello packets." — §A.3.2, `rfc2328.txt:9671`

- Strength: description. Class: wire.
- Check idea: Capture Hello packets from an interface. Check that the HelloInterval field equals the interval between the packets in seconds.

### RFC2328-HELLOF-9

**The Rtr Pri field is one byte and holds the Router Priority of the sending router.**

> "This router's Router Priority.  Used in (Backup) Designated" — §A.3.2, `rfc2328.txt:9674`

- Strength: description. Class: wire.
- Check idea: Configure a Router Priority on an interface. Check that the Rtr Pri field of its Hello packets holds that value.

### RFC2328-HELLOF-10

**A router with Router Priority 0 is not eligible to become the Designated Router or the Backup Designated Router.**

> "Router election.  If set to 0, the router will be ineligible to
> become (Backup) Designated Router." — §A.3.2, `rfc2328.txt:9675-9676`

- Strength: description. Class: end-to-end.
- Check idea: Connect a router with Router Priority 0 to a broadcast network with other routers. Check that this router does not become the Designated Router or the Backup Designated Router.

### RFC2328-HELLOF-11

**The RouterDeadInterval field is four bytes and holds the number of seconds before the router declares a silent router down.**

> "The number of seconds before declaring a silent router down." — §A.3.2, `rfc2328.txt:9679`

- Strength: description. Class: wire.
- Check idea: Capture Hello packets from an interface. Check that the RouterDeadInterval field holds the configured value in seconds.

### RFC2328-HELLOF-12

**The Designated Router field is four bytes and holds the interface address of the Designated Router, in the view of the sender.**

> "The identity of the Designated Router for this network, in the
> view of the sending router.  The Designated Router is identified
> here by its IP interface address on the network.  Set to 0.0.0.0" — §A.3.2, `rfc2328.txt:9682-9684`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet from a network with a Designated Router. Check that the field holds the IP interface address of the Designated Router on that network.

### RFC2328-HELLOF-13

**The Designated Router field is 0.0.0.0 when the sender sees no Designated Router.**

> "here by its IP interface address on the network.  Set to 0.0.0.0
> if there is no Designated Router." — §A.3.2, `rfc2328.txt:9684-9685`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet before the router elects a Designated Router. Check that the Designated Router field is 0.0.0.0.

### RFC2328-HELLOF-14

**The Backup Designated Router field is four bytes and holds the interface address of the Backup Designated Router, in the view of the sender.**

> "The identity of the Backup Designated Router for this network,
> in the view of the sending router.  The Backup Designated Router
> is identified here by its IP interface address on the network." — §A.3.2, `rfc2328.txt:9688-9690`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet from a network with a Backup Designated Router. Check that the field holds the IP interface address of the Backup Designated Router on that network.

### RFC2328-HELLOF-15

**The Backup Designated Router field is 0.0.0.0 when the sender sees no Backup Designated Router.**

> "is identified here by its IP interface address on the network.
> Set to 0.0.0.0 if there is no Backup Designated Router." — §A.3.2, `rfc2328.txt:9690-9691`

- Strength: description. Class: wire.
- Check idea: Capture a Hello packet before the router elects a Backup Designated Router. Check that the field is 0.0.0.0.

### RFC2328-HELLOF-16

**The Neighbor fields list the Router IDs of each router from which the sender saw a valid Hello packet in the last RouterDeadInterval seconds.**

> "The Router IDs of each router from whom valid Hello packets have
> been seen recently on the network.  Recently means in the last
> RouterDeadInterval seconds." — §A.3.2, `rfc2328.txt:9694-9696`

- Strength: description. Class: wire.
- Check idea: Let a router receive Hello packets from a neighbor. Check that the Hello packets of the router list the Router ID of the neighbor. Stop the neighbor for RouterDeadInterval seconds and check that the Router ID leaves the list.

## DDF: The Database Description packet

### RFC2328-DDF-1

**A Database Description packet is OSPF packet type 2.**

> "Database Description packets are OSPF packet type 2.  These packets" — §A.3.3, `rfc2328.txt:9707`

- Strength: description. Class: wire.
- Check idea: Capture a Database Description packet. Check that the Type field is 2.

### RFC2328-DDF-2

**Routers exchange Database Description packets while an adjacency is initialized, and the packets describe the link-state database.**

> "Database Description packets are OSPF packet type 2.  These packets
> are exchanged when an adjacency is being initialized.  They describe
> the contents of the link-state database.  Multiple packets may be" — §A.3.3, `rfc2328.txt:9707-9709`

- Strength: description. Class: wire.
- Check idea: Bring up an adjacency. Check that the routers send Database Description packets that describe their link-state databases.

### RFC2328-DDF-3

**Several Database Description packets may describe the database.**

> "the contents of the link-state database.  Multiple packets may be
> used to describe the database.  For this purpose a poll-response" — §A.3.3, `rfc2328.txt:9709-9710`

- Strength: may. Class: wire.
- Check idea: Give a router a link-state database larger than one packet. Check that the router sends the description in more than one Database Description packet.

### RFC2328-DDF-4

**One router is the master and the other is the slave. The master sends the polls and the slave sends the responses.**

> "procedure is used.  One of the routers is designated to be the
> master, the other the slave.  The master sends Database Description
> packets (polls) which are acknowledged by Database Description
> packets sent by the slave (responses).  The responses are linked to" — §A.3.3, `rfc2328.txt:9711-9714`

- Strength: description. Class: wire.
- Check idea: Bring up an adjacency. Check that the master sends Database Description packets as polls and that the slave answers each one with a Database Description packet.

### RFC2328-DDF-5

**A response is linked to its poll by the DD sequence number of the packets.**

> "packets sent by the slave (responses).  The responses are linked to
> the polls via the packets' DD sequence numbers." — §A.3.3, `rfc2328.txt:9714-9715`

- Strength: description. Class: wire.
- Check idea: Capture a poll and its response. Check that both packets carry the same DD sequence number.

### RFC2328-DDF-6

**The Interface MTU field is two bytes and holds the size in bytes of the largest IP datagram that the sending interface can send without fragmentation.**

> "The size in bytes of the largest IP datagram that can be sent
> out the associated interface, without fragmentation.  The MTUs
> of common Internet link types can be found in Table 7-1 of" — §A.3.3, `rfc2328.txt:9763-9765`

- Strength: description. Class: wire.
- Check idea: Capture a Database Description packet from an interface with a known MTU. Check that the Interface MTU field holds that MTU.

### RFC2328-DDF-7

**The Interface MTU should be 0 in Database Description packets sent over a virtual link.**

> "[Ref22]. Interface MTU should be set to 0 in Database
> Description packets sent over virtual links." — §A.3.3, `rfc2328.txt:9766-9767`

- Strength: should. Class: wire.
- Check idea: Capture a Database Description packet sent over a virtual link. Check that the Interface MTU field is 0.

### RFC2328-DDF-8

**The Options field is one byte and holds the optional capabilities of the sending router.**

> "The optional capabilities supported by the router, as documented
> in Section A.2." — §A.3.3, `rfc2328.txt:9770-9771`

- Strength: description. Class: wire.
- Check idea: Capture a Database Description packet. Check that the Options field holds the capability bits that the router supports.

### RFC2328-DDF-9

**The flags byte holds five zero bits, then the I-bit, the M-bit and the MS-bit.**

> "|         Interface MTU         |    Options    |0|0|0|0|0|I|M|MS" — §A.3.3, `rfc2328.txt:9732`

- Strength: description. Class: encoding.
- Check idea: Capture Database Description packets. Check that the five high bits of the flags byte are 0 and that the three low bits are I, M and MS in this order.

### RFC2328-DDF-10

**The I-bit is 1 in the first Database Description packet of the sequence.**

> "The Init bit.  When set to 1, this packet is the first in the
> sequence of Database Description Packets." — §A.3.3, `rfc2328.txt:9774-9775`

- Strength: description. Class: wire.
- Check idea: Bring up an adjacency. Check that the first Database Description packet has the I-bit 1 and that later packets have the I-bit 0.

### RFC2328-DDF-11

**The M-bit is 1 when more Database Description packets follow.**

> "The More bit.  When set to 1, it indicates that more Database
> Description Packets are to follow." — §A.3.3, `rfc2328.txt:9778-9779`

- Strength: description. Class: wire.
- Check idea: Give a router a database larger than one packet. Check that the M-bit is 1 in each packet except the last one, and 0 in the last one.

### RFC2328-DDF-12

**The MS-bit is 1 when the sender is the master and 0 when the sender is the slave.**

> "The Master/Slave bit.  When set to 1, it indicates that the
> router is the master during the Database Exchange process.
> Otherwise, the router is the slave." — §A.3.3, `rfc2328.txt:9782-9784`

- Strength: description. Class: wire.
- Check idea: Bring up an adjacency. Check that the MS-bit is 1 in the packets of the master and 0 in the packets of the slave.

### RFC2328-DDF-13

**The DD sequence number field is four bytes and sequences the Database Description packets.**

> "Used to sequence the collection of Database Description Packets." — §A.3.3, `rfc2328.txt:9787`

- Strength: description. Class: wire.
- Check idea: Capture the Database Description packets of one exchange. Check that the DD sequence number field of the master changes from packet to packet.

### RFC2328-DDF-14

**The initial DD sequence number, with the I-bit set, should be unique.**

> "The initial value (indicated by the Init bit being set) should
> be unique.  The DD sequence number then increments until the" — §A.3.3, `rfc2328.txt:9788-9789`

- Strength: should. Class: wire.
- Check idea: Bring up adjacencies several times. Check that the initial DD sequence number differs between the exchanges.

### RFC2328-DDF-15

**The DD sequence number then increments until the router has sent the complete database description.**

> "be unique.  The DD sequence number then increments until the
> complete database description has been sent." — §A.3.3, `rfc2328.txt:9789-9790`

- Strength: description. Class: wire.
- Check idea: Capture a long exchange. Check that the DD sequence number increases by one in each poll after the first one.

### RFC2328-DDF-16

**The rest of the packet is a possibly partial list of LSA headers. Each LSA in the database is described by its LSA header.**

> "The rest of the packet consists of a (possibly partial) list of the
> link-state database's pieces.  Each LSA in the database is described
> by its LSA header.  The LSA header is documented in Section A.4.1." — §A.3.3, `rfc2328.txt:9792-9794`

- Strength: description. Class: encoding.
- Check idea: Capture a Database Description packet. Check that after the DD sequence number the packet holds only 20-byte LSA headers.

## LSRF: The Link State Request packet

### RFC2328-LSRF-1

**A Link State Request packet is OSPF packet type 3.**

> "Link State Request packets are OSPF packet type 3.  After exchanging" — §A.3.4, `rfc2328.txt:9807`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Request packet. Check that the Type field is 3.

### RFC2328-LSRF-2

**A router may need several Link State Request packets to request all out-of-date pieces of the neighbor database.**

> "Database Description packets with a neighboring router, a router may
> find that parts of its link-state database are out-of-date.  The
> Link State Request packet is used to request the pieces of the
> neighbor's database that are more up-to-date.  Multiple Link State
> Request packets may need to be used." — §A.3.4, `rfc2328.txt:9808-9812`

- Strength: may. Class: wire.
- Check idea: Let a router find many out-of-date LSAs in a Database Description exchange. Check that it sends its requests in as many Link State Request packets as it needs.

### RFC2328-LSRF-3

**A Link State Request packet does not carry the LS sequence number, the LS checksum or the LS age of the requested instance.**

> "A router that sends a Link State Request packet has in mind the
> precise instance of the database pieces it is requesting. Each
> instance is defined by its LS sequence number, LS checksum, and LS
> age, although these fields are not specified in the Link State
> Request Packet itself.  The router may receive even more recent" — §A.3.4, `rfc2328.txt:9814-9818`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Request packet. Check that each request holds only an LS type, a Link State ID and an Advertising Router.

### RFC2328-LSRF-4

**The router may receive instances that are more recent than the instances that it has in mind.**

> "Request Packet itself.  The router may receive even more recent
> instances in response." — §A.3.4, `rfc2328.txt:9818-9819`

- Strength: may. Class: end-to-end.
- Check idea: Change an LSA on the neighbor after the Database Description exchange. Check that the router accepts the more recent instance that arrives in answer to its request.

### RFC2328-LSRF-5

**Each requested LSA is specified by three fields of four bytes: the LS type, the Link State ID and the Advertising Router.**

> "Each LSA requested is specified by its LS type, Link State ID, and
> Advertising Router.  This uniquely identifies the LSA, but not its" — §A.3.4, `rfc2328.txt:9855-9856`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Request packet. Check that each request is 12 bytes long and holds the LS type, the Link State ID and the Advertising Router of the LSA.

### RFC2328-LSRF-6

**A request is for the most recent instance of the LSA, whatever that is.**

> "Advertising Router.  This uniquely identifies the LSA, but not its
> instance.  Link State Request packets are understood to be requests
> for the most recent instance (whatever that might be)." — §A.3.4, `rfc2328.txt:9856-9858`

- Strength: description. Class: wire.
- Check idea: Request an LSA that the neighbor holds in a newer instance than the router expects. Check that the neighbor sends its most recent instance.

## LSUF: The Link State Update packet

### RFC2328-LSUF-1

**A Link State Update packet is OSPF packet type 4.**

> "Link State Update packets are OSPF packet type 4.  These packets" — §A.3.5, `rfc2328.txt:9907`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Update packet. Check that the Type field is 4.

### RFC2328-LSUF-2

**A Link State Update packet carries a collection of LSAs one hop further from their origin.**

> "Link State Update packets are OSPF packet type 4.  These packets
> implement the flooding of LSAs.  Each Link State Update packet
> carries a collection of LSAs one hop further from their origin.
> Several LSAs may be included in a single packet." — §A.3.5, `rfc2328.txt:9907-9910`

- Strength: description. Class: wire.
- Check idea: Originate an LSA on one router. Check that each neighbor sends the LSA onward in a Link State Update packet.

### RFC2328-LSUF-3

**Several LSAs may be in one Link State Update packet.**

> "Several LSAs may be included in a single packet." — §A.3.5, `rfc2328.txt:9910`

- Strength: may. Class: wire.
- Check idea: Change several LSAs at nearly the same time. Check that one Link State Update packet can carry more than one LSA.

### RFC2328-LSUF-4

**A router multicasts Link State Update packets on physical networks that support multicast or broadcast.**

> "Link State Update packets are multicast on those physical networks
> that support multicast/broadcast.  In order to make the flooding" — §A.3.5, `rfc2328.txt:9912-9913`

- Strength: description. Class: wire.
- Check idea: Flood an LSA on a broadcast network. Check that the Link State Update packet goes to a multicast address.

### RFC2328-LSUF-5

**A router sends retransmitted LSAs directly to the neighbor.**

> "Acknowledgment packets.  If retransmission of certain LSAs is
> necessary, the retransmitted LSAs are always sent directly to the
> neighbor.  For more information on the reliable flooding of LSAs," — §A.3.5, `rfc2328.txt:9915-9917`

- Strength: description. Class: wire.
- Check idea: Prevent a neighbor from acknowledging an LSA. Check that each retransmission goes as a unicast packet to that neighbor.

### RFC2328-LSUF-6

**The # LSAs field is four bytes and holds the number of LSAs in the update.**

> "# LSAs
> The number of LSAs included in this update." — §A.3.5, `rfc2328.txt:9955-9956`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Update packet. Check that the # LSAs field equals the number of LSAs in the body.

### RFC2328-LSUF-7

**The body of the packet is a list of LSAs. Each LSA begins with a common header of 20 bytes.**

> "The body of the Link State Update packet consists of a list of LSAs.
> Each LSA begins with a common 20 byte header, described in Section
> A.4.1. Detailed formats of the different types of LSAs are described" — §A.3.5, `rfc2328.txt:9959-9961`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Update packet. Check that the body after the # LSAs field is a list of LSAs, each with a 20-byte header.

## LSAKF: The Link State Acknowledgment packet

### RFC2328-LSAKF-1

**A Link State Acknowledgment packet is OSPF packet type 5.**

> "Link State Acknowledgment Packets are OSPF packet type 5.  To make" — §A.3.6, `rfc2328.txt:10007`

- Strength: description. Class: wire.
- Check idea: Capture a Link State Acknowledgment packet. Check that the Type field is 5.

### RFC2328-LSAKF-2

**A router acknowledges each flooded LSA explicitly, with Link State Acknowledgment packets.**

> "Link State Acknowledgment Packets are OSPF packet type 5.  To make
> the flooding of LSAs reliable, flooded LSAs are explicitly
> acknowledged.  This acknowledgment is accomplished through the
> sending and receiving of Link State Acknowledgment packets." — §A.3.6, `rfc2328.txt:10007-10010`

- Strength: description. Class: wire.
- Check idea: Flood an LSA to a router. Check that the router sends a Link State Acknowledgment packet for it.

### RFC2328-LSAKF-3

**One Link State Acknowledgment packet can acknowledge several LSAs.**

> "Multiple LSAs can be acknowledged in a single Link State
> Acknowledgment packet." — §A.3.6, `rfc2328.txt:10011-10012`

- Strength: description. Class: wire.
- Check idea: Send several LSAs to a router in a short time. Check that the router can acknowledge more than one LSA in one packet.

### RFC2328-LSAKF-4

**A router sends a Link State Acknowledgment packet to AllSPFRouters, to AllDRouters or as a unicast, by the state of the sending interface and the sender of the Link State Update packet.**

> "Depending on the state of the sending interface and the sender of
> the corresponding Link State Update packet, a Link State
> Acknowledgment packet is sent either to the multicast address
> AllSPFRouters, to the multicast address AllDRouters, or as a
> unicast.  The sending of Link State Acknowledgement packets is" — §A.3.6, `rfc2328.txt:10014-10018`

- Strength: description. Class: wire.
- Check idea: Send Link State Update packets from different senders to routers on a broadcast network. Check the destination address of each Link State Acknowledgment packet.

### RFC2328-LSAKF-5

**The body of the packet is a list of LSA headers.**

> "The format of this packet is similar to that of the Data Description
> packet.  The body of both packets is simply a list of LSA headers." — §A.3.6, `rfc2328.txt:10022-10023`

- Strength: description. Class: encoding.
- Check idea: Capture a Link State Acknowledgment packet. Check that after the OSPF header the packet holds only 20-byte LSA headers.

### RFC2328-LSAKF-6

**Each acknowledged LSA is described by its LSA header, which identifies the LSA and its current instance.**

> "Each acknowledged LSA is described by its LSA header.  The LSA
> header is documented in Section A.4.1.  It contains all the
> information required to uniquely identify both the LSA and the LSA's
> current instance." — §A.3.6, `rfc2328.txt:10062-10065`

- Strength: description. Class: wire.
- Check idea: Acknowledge an LSA. Check that the acknowledgment holds the LSA header with the LS type, Link State ID, Advertising Router, LS age, LS sequence number and LS checksum of the instance.

## LSAH: The LSA header format

### RFC2328-LSAH-1

**OSPF defines five types of LSAs, and each begins with a standard header of 20 bytes.**

> "This memo defines five distinct types of LSAs.  Each LSA begins with
> a standard 20 byte LSA header.  This header is explained in Section
> A.4.1.  Succeeding sections then diagram the separate LSA types." — §A.4, `rfc2328.txt:10107-10109`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of every type. Check that each one begins with a 20-byte header.

### RFC2328-LSAH-2

**Every router originates a router-LSA.**

> "Each LSA describes a piece of the OSPF routing domain.  Every router
> originates a router-LSA.  In addition, whenever the router is" — §A.4, `rfc2328.txt:10111-10112`

- Strength: description. Class: end-to-end.
- Check idea: Start a router. Check that it originates a router-LSA.

### RFC2328-LSAH-3

**A router that is elected Designated Router originates a network-LSA.**

> "originates a router-LSA.  In addition, whenever the router is
> elected Designated Router, it originates a network-LSA.  Other types" — §A.4, `rfc2328.txt:10112-10113`

- Strength: description. Class: end-to-end.
- Check idea: Elect a router Designated Router of a network. Check that it originates a network-LSA for that network.

### RFC2328-LSAH-4

**A router may originate other types of LSAs.**

> "elected Designated Router, it originates a network-LSA.  Other types
> of LSAs may also be originated (see Section 12.4).  All LSAs are" — §A.4, `rfc2328.txt:10113-10114`

- Strength: may. Class: end-to-end.
- Check idea: Make a router an area border router or an AS boundary router. Check that it originates the other types of LSAs.

### RFC2328-LSAH-5

**All LSAs are flooded throughout the OSPF routing domain, so that all routers have the same collection of LSAs.**

> "of LSAs may also be originated (see Section 12.4).  All LSAs are
> then flooded throughout the OSPF routing domain.  The flooding
> algorithm is reliable, ensuring that all routers have the same
> collection of LSAs.  (See Section 13 for more information concerning
> the flooding algorithm).  This collection of LSAs is called the" — §A.4, `rfc2328.txt:10114-10118`

- Strength: description. Class: end-to-end.
- Check idea: Originate an LSA on one router. Check that every router of the domain holds the LSA after flooding.

### RFC2328-LSAH-6

**Each router builds a shortest path tree with itself as root from the link-state database, and this gives the routing table.**

> "From the link state database, each router constructs a shortest path
> tree with itself as root.  This yields a routing table (see Section
> 11).  For the details of the routing table build process, see" — §A.4, `rfc2328.txt:10121-10123`

- Strength: description. Class: end-to-end.
- Check idea: Change a link of the topology. Check that the routing table of each router matches the shortest paths from itself.

### RFC2328-LSAH-7

**All LSAs begin with a common header of 20 bytes.**

> "All LSAs begin with a common 20 byte header.  This header contains" — §A.4, `rfc2328.txt:10157`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of every type. Check that each one begins with a header of 20 bytes.

### RFC2328-LSAH-8

**The LS type, Link State ID and Advertising Router fields identify an LSA.**

> "All LSAs begin with a common 20 byte header.  This header contains
> enough information to uniquely identify the LSA (LS type, Link State
> ID, and Advertising Router).  Multiple instances of the LSA may" — §A.4, `rfc2328.txt:10157-10159`

- Strength: description. Class: wire.
- Check idea: Capture two instances of one LSA. Check that the LS type, Link State ID and Advertising Router fields are the same.

### RFC2328-LSAH-9

**The LS age, LS sequence number and LS checksum fields decide which instance of an LSA is more recent.**

> "ID, and Advertising Router).  Multiple instances of the LSA may
> exist in the routing domain at the same time.  It is then necessary
> to determine which instance is more recent.  This is accomplished by
> examining the LS age, LS sequence number and LS checksum fields that
> are also contained in the LSA header." — §A.4, `rfc2328.txt:10159-10163`

- Strength: description. Class: wire.
- Check idea: Originate a new instance of an LSA. Check that the receiving router compares these three fields to find the more recent instance.

### RFC2328-LSAH-10

**The LS age field is two bytes and holds the time in seconds since the LSA was originated.**

> "The time in seconds since the LSA was originated." — §A.4, `rfc2328.txt:10183`

- Strength: description. Class: wire.
- Check idea: Capture an LSA at the time of origination and some seconds later. Check that the LS age field starts near 0 and grows in seconds.

### RFC2328-LSAH-11

**The Options field is one byte and holds the optional capabilities of the described part of the routing domain.**

> "The optional capabilities supported by the described portion of
> the routing domain.  OSPF's optional capabilities are documented
> in Section A.2." — §A.4, `rfc2328.txt:10186-10188`

- Strength: description. Class: wire.
- Check idea: Capture LSAs. Check that the Options field holds the capability bits of the described part of the domain.

### RFC2328-LSAH-12

**The LS type field is one byte and holds 1 for Router-LSAs, 2 for Network-LSAs, 3 for Summary-LSAs of IP networks, 4 for Summary-LSAs of ASBRs and 5 for AS-external-LSAs.**

> "The type of the LSA.  Each LSA type has a separate advertisement
> format.  The LSA types defined in this memo are as follows (see
> Section 12.1.3 for further explanation):" — §A.4, `rfc2328.txt:10191-10193`;
> and "1         Router-LSAs
> 2         Network-LSAs
> 3         Summary-LSAs (IP network)
> 4         Summary-LSAs (ASBR)
> 5         AS-external-LSAs" — §A.4, `rfc2328.txt:10208-10212`

- Strength: description. Class: wire.
- Check idea: Capture one LSA of each kind. Check that the LS type field holds the value of the kind.

### RFC2328-LSAH-13

**The Link State ID field is four bytes and identifies the described part of the environment. Its content depends on the LS type.**

> "This field identifies the portion of the internet environment
> that is being described by the LSA.  The contents of this field
> depend on the LSA's LS type.  For example, in network-LSAs the" — §A.4, `rfc2328.txt:10218-10220`

- Strength: description. Class: wire.
- Check idea: Capture LSAs of different types. Check that the Link State ID field follows the rule of the LS type.

### RFC2328-LSAH-14

**In a network-LSA the Link State ID is the IP interface address of the Designated Router of the network.**

> "depend on the LSA's LS type.  For example, in network-LSAs the
> Link State ID is set to the IP interface address of the
> network's Designated Router (from which the network's IP address
> can be derived).  The Link State ID is further discussed in" — §A.4, `rfc2328.txt:10220-10223`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA. Check that the Link State ID field is the interface address of the Designated Router on the network.

### RFC2328-LSAH-15

**The Advertising Router field is four bytes and holds the Router ID of the router that originated the LSA.**

> "The Router ID of the router that originated the LSA.  For" — §A.4, `rfc2328.txt:10227`

- Strength: description. Class: wire.
- Check idea: Capture LSAs from a router. Check that the Advertising Router field is the Router ID of the originating router.

### RFC2328-LSAH-16

**In a network-LSA the Advertising Router is the Router ID of the Designated Router of the network.**

> "The Router ID of the router that originated the LSA.  For
> example, in network-LSAs this field is equal to the Router ID of
> the network's Designated Router." — §A.4, `rfc2328.txt:10227-10229`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA. Check that the Advertising Router field is the Router ID of the Designated Router.

### RFC2328-LSAH-17

**The LS sequence number field is four bytes and detects old or duplicate LSAs. Successive instances of an LSA get successive sequence numbers.**

> "Detects old or duplicate LSAs.  Successive instances of an LSA
> are given successive LS sequence numbers.  See Section 12.1.6" — §A.4, `rfc2328.txt:10232-10233`

- Strength: description. Class: wire.
- Check idea: Cause a router to originate several instances of one LSA. Check that the LS sequence number grows by one with each new instance.

### RFC2328-LSAH-18

**The LS checksum field is two bytes and holds the Fletcher checksum of the complete LSA, header included but without the LS age field.**

> "The Fletcher checksum of the complete contents of the LSA,
> including the LSA header but excluding the LS age field. See" — §A.4, `rfc2328.txt:10237-10238`

- Strength: description. Class: encoding.
- Check idea: Capture an LSA. Recompute the Fletcher checksum over the LSA without the LS age field. Check that the result equals the LS checksum field.

### RFC2328-LSAH-19

**The length field is two bytes and holds the length of the LSA in bytes, header included.**

> "The length in bytes of the LSA.  This includes the 20 byte LSA
> header." — §A.4, `rfc2328.txt:10242-10243`

- Strength: description. Class: encoding.
- Check idea: Capture LSAs of different sizes. Check that the length field equals the number of bytes of the LSA, the 20-byte header included.

## RLSAF: The Router-LSA format

### RFC2328-RLSAF-1

**A router-LSA is a Type 1 LSA, and each router in an area originates one.**

> "Router-LSAs are the Type 1 LSAs.  Each router in an area originates
> a router-LSA.  The LSA describes the state and cost of the router's" — §A.4.2, `rfc2328.txt:10257-10258`

- Strength: description. Class: wire.
- Check idea: Capture the router-LSA of a router. Check that the LS type is 1 and that each router of the area originates one.

### RFC2328-RLSAF-2

**The router-LSA describes the state and cost of the links of the router to the area.**

> "a router-LSA.  The LSA describes the state and cost of the router's
> links (i.e., interfaces) to the area.  All of the router's links to" — §A.4.2, `rfc2328.txt:10258-10259`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA. Check that it holds one link entry for each interface of the router in the area, with its cost.

### RFC2328-RLSAF-3

**A router must describe all its links to the area in a single router-LSA.**

> "links (i.e., interfaces) to the area.  All of the router's links to
> the area must be described in a single router-LSA.  For details" — §A.4.2, `rfc2328.txt:10259-10260`

- Strength: must. Class: wire.
- Check idea: Give a router many interfaces in one area. Check that one router-LSA holds the links of all of them.

### RFC2328-RLSAF-4

**The Link State ID of a router-LSA is the OSPF Router ID of the router.**

> "In router-LSAs, the Link State ID field is set to the router's OSPF" — §A.4.2, `rfc2328.txt:10305`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA. Check that the Link State ID field equals the Router ID of the originating router.

### RFC2328-RLSAF-5

**A router-LSA is flooded throughout a single area only.**

> "In router-LSAs, the Link State ID field is set to the router's OSPF
> Router ID. Router-LSAs are flooded throughout a single area only." — §A.4.2, `rfc2328.txt:10305-10306`

- Strength: description. Class: end-to-end.
- Check idea: Originate a router-LSA in one area of a router with several areas. Check that routers of other areas do not receive it.

### RFC2328-RLSAF-6

**The flags byte of a router-LSA holds five zero bits, then the V, E and B bits, and the next byte is zero.**

> "|    0    |V|E|B|        0      |            # links            |" — §A.4.2, `rfc2328.txt:10277`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check that the five high bits of the flags byte are 0, then V, E and B, and that the following byte is 0.

### RFC2328-RLSAF-7

**The V bit is 1 when the router is the endpoint of one or more fully adjacent virtual links that have the described area as transit area.**

> "When set, the router is an endpoint of one or more fully
> adjacent virtual links having the described area as Transit area
> (V is for virtual link endpoint)." — §A.4.2, `rfc2328.txt:10309-10311`

- Strength: description. Class: wire.
- Check idea: Configure a virtual link through an area and bring up its adjacency. Check that the V bit of the router-LSA of that area is 1 on the endpoint.

### RFC2328-RLSAF-8

**The E bit is 1 when the router is an AS boundary router.**

> "When set, the router is an AS boundary router (E is for
> external)." — §A.4.2, `rfc2328.txt:10314-10315`

- Strength: description. Class: wire.
- Check idea: Make a router an AS boundary router. Check that the E bit of its router-LSA is 1.

### RFC2328-RLSAF-9

**The B bit is 1 when the router is an area border router.**

> "When set, the router is an area border router (B is for border)." — §A.4.2, `rfc2328.txt:10318`

- Strength: description. Class: wire.
- Check idea: Make a router an area border router. Check that the B bit of its router-LSA is 1.

### RFC2328-RLSAF-10

**The # links field is two bytes and holds the number of router links in the LSA.**

> "The number of router links described in this LSA.  This must be" — §A.4.2, `rfc2328.txt:10321`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check that the # links field equals the number of link entries in the LSA.

### RFC2328-RLSAF-11

**The # links must count the total collection of router links of the router to the area.**

> "The number of router links described in this LSA.  This must be
> the total collection of router links (i.e., interfaces) to the
> area." — §A.4.2, `rfc2328.txt:10321-10323`

- Strength: must. Class: wire.
- Check idea: Capture a router-LSA of a router with several interfaces in the area. Check that the # links field equals the number of interfaces in the area.

### RFC2328-RLSAF-12

**Each router link has a Type that tells the kind of the link: a link to a transit network, to another router or to a stub network.**

> "The following fields are used to describe each router link (i.e.,
> interface). Each router link is typed (see the below Type field).
> The Type field indicates the kind of link being described.  It may
> be a link to a transit network, to another router or to a stub
> network.  The values of all the other fields describing a router
> link depend on the link's Type.  For example, each link has an" — §A.4.2, `rfc2328.txt:10326-10331`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA with several link kinds. Check that each link entry has a Type that fits the kind of the link.

### RFC2328-RLSAF-13

**The Type field of a link is one byte: 1 for a point-to-point connection to another router, 2 for a connection to a transit network, 3 for a connection to a stub network and 4 for a virtual link.**

> "1      Point-to-point connection to another router
> 2      Connection to a transit network
> 3      Connection to a stub network
> 4      Virtual link" — §A.4.2, `rfc2328.txt:10358-10361`

- Strength: description. Class: wire.
- Check idea: Capture router-LSAs with each kind of link. Check that the Type field holds the value of the kind.

### RFC2328-RLSAF-14

**A host route is a link to a stub network with the network mask 0xffffffff.**

> "Note that host routes are classified as links to stub networks
> with network mask of 0xffffffff." — §A.4.2, `rfc2328.txt:10339-10340`

- Strength: description. Class: wire.
- Check idea: Configure a host route on a router. Check that its router-LSA holds a stub network link with Link Data 0xffffffff.

### RFC2328-RLSAF-15

**The Link ID field is four bytes and its value depends on the Type of the link.**

> "Identifies the object that this router link connects to.  Value
> depends on the link's Type.  When connecting to an object that" — §A.4.2, `rfc2328.txt:10367-10368`

- Strength: description. Class: wire.
- Check idea: Capture router-LSAs with links of different types. Check that the Link ID follows the rule of each type.

### RFC2328-RLSAF-16

**When a link connects to an object that also originates an LSA, the Link ID equals the Link State ID of the neighboring LSA.**

> "depends on the link's Type.  When connecting to an object that
> also originates an LSA (i.e., another router or a transit
> network) the Link ID is equal to the neighboring LSA's Link
> State ID.  This provides the key for looking up the neighboring" — §A.4.2, `rfc2328.txt:10368-10371`

- Strength: description. Class: wire.
- Check idea: Capture the router-LSA of a router with a point-to-point link and a link to a transit network. Check that each Link ID equals the Link State ID of the LSA of the object on the other side.

### RFC2328-RLSAF-17

**The Link ID is the Router ID of the neighboring router for Type 1 and Type 4, the IP address of the Designated Router for Type 2 and the IP network or subnet number for Type 3.**

> "1      Neighboring router's Router ID
> 2      IP address of Designated Router
> 3      IP network/subnet number
> 4      Neighboring router's Router ID" — §A.4.2, `rfc2328.txt:10379-10382`

- Strength: description. Class: wire.
- Check idea: Capture router-LSAs with links of each type. Check the Link ID of each link against this table.

### RFC2328-RLSAF-18

**The Link Data field is 32 bits and holds the network mask for a link to a stub network and the interface address for other links.**

> "link depend on the link's Type.  For example, each link has an
> associated 32-bit Link Data field.  For links to stub networks this
> field specifies the network's IP address mask.  For other link types
> the Link Data field specifies the router interface's IP address." — §A.4.2, `rfc2328.txt:10331-10334`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA with a stub network link and a transit network link. Check that the Link Data is the network mask on the first and the interface IP address on the second.

### RFC2328-RLSAF-19

**For a link to a stub network, the Link Data is the network mask.**

> "Value again depends on the link's Type field. For connections to
> stub networks, Link Data specifies the network's IP address
> mask. For unnumbered point-to-point connections, it specifies" — §A.4.2, `rfc2328.txt:10388-10390`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA with a stub network link. Check that the Link Data holds the network mask.

### RFC2328-RLSAF-20

**For an unnumbered point-to-point connection, the Link Data is the MIB-II ifIndex value of the interface.**

> "mask. For unnumbered point-to-point connections, it specifies
> the interface's MIB-II [Ref8] ifIndex value. For the other link" — §A.4.2, `rfc2328.txt:10390-10391`

- Strength: description. Class: wire.
- Check idea: Configure an unnumbered point-to-point link. Check that the Link Data of its link entry is the ifIndex value of the interface.

### RFC2328-RLSAF-21

**For the other link types, the Link Data is the IP address of the router interface.**

> "the interface's MIB-II [Ref8] ifIndex value. For the other link
> types it specifies the router interface's IP address. This" — §A.4.2, `rfc2328.txt:10391-10392`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA with a transit network link. Check that the Link Data is the IP address of the interface on that network.

### RFC2328-RLSAF-22

**The # TOS field is one byte and counts the TOS metrics of the link, not counting the required link metric.**

> "The number of different TOS metrics given for this link, not
> counting the required link metric (referred to as the TOS 0
> metric in [Ref9]).  For example, if no additional TOS metrics" — §A.4.2, `rfc2328.txt:10406-10408`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA. Check that the # TOS field equals the number of TOS metrics that follow the link entry.

### RFC2328-RLSAF-23

**The # TOS field is 0 when the link has no additional TOS metrics.**

> "metric in [Ref9]).  For example, if no additional TOS metrics
> are given, this field is set to 0." — §A.4.2, `rfc2328.txt:10408-10409`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA of a router without TOS metrics. Check that the # TOS field of each link is 0.

### RFC2328-RLSAF-24

**The metric field is two bytes and holds the cost of using the router link.**

> "The cost of using this router link." — §A.4.2, `rfc2328.txt:10412`

- Strength: description. Class: wire.
- Check idea: Configure the cost of an interface. Check that the metric of its link in the router-LSA is that cost.

### RFC2328-RLSAF-25

**A router-LSA may carry additional TOS-specific information for a link, for backward compatibility.**

> "Additional TOS-specific information may also be included, for
> backward compatibility with previous versions of the OSPF
> specification ([Ref9]). Within each link, and for each desired TOS,
> TOS TOS-specific link information may be encoded as follows:" — §A.4.2, `rfc2328.txt:10415-10418`

- Strength: may. Class: encoding.
- Check idea: Capture a router-LSA that has TOS metrics. Check that each TOS entry follows the link entry that it belongs to.

### RFC2328-RLSAF-26

**Each TOS entry is a TOS byte, a zero byte and a TOS metric of two bytes.**

> "|      TOS      |        0      |          TOS  metric          |" — §A.4.2, `rfc2328.txt:10287`

- Strength: description. Class: encoding.
- Check idea: Capture a router-LSA with a TOS metric. Check that the entry is 4 bytes: TOS, 0 and a 16-bit metric.

### RFC2328-RLSAF-27

**The TOS field holds the IP Type of Service that the metric refers to.**

> "TOS IP Type of Service that this metric refers to.  The encoding of
> TOS in OSPF LSAs is described in Section 12.3." — §A.4.2, `rfc2328.txt:10420-10421`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA with a TOS metric. Check that the TOS field names the type of service of the metric.

### RFC2328-RLSAF-28

**The TOS metric field holds the TOS-specific metric.**

> "TOS metric
> TOS-specific metric information." — §A.4.2, `rfc2328.txt:10423-10424`

- Strength: description. Class: wire.
- Check idea: Capture a router-LSA with a TOS metric. Check that the TOS metric field holds the cost for that type of service.

## NLSAF: The Network-LSA format

### RFC2328-NLSAF-1

**A network-LSA is a Type 2 LSA.**

> "Network-LSAs are the Type 2 LSAs.  A network-LSA is originated for" — §A.4.3, `rfc2328.txt:10457`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA. Check that the LS type is 2.

### RFC2328-NLSAF-2

**A network-LSA is originated for each broadcast and NBMA network in the area that supports two or more routers.**

> "Network-LSAs are the Type 2 LSAs.  A network-LSA is originated for
> each broadcast and NBMA network in the area which supports two or
> more routers.  The network-LSA is originated by the network's" — §A.4.3, `rfc2328.txt:10457-10459`

- Strength: description. Class: end-to-end.
- Check idea: Connect two or more routers to a broadcast network. Check that a network-LSA exists for the network.

### RFC2328-NLSAF-3

**The Designated Router of the network originates the network-LSA.**

> "more routers.  The network-LSA is originated by the network's
> Designated Router.  The LSA describes all routers attached to the" — §A.4.3, `rfc2328.txt:10459-10460`

- Strength: description. Class: end-to-end.
- Check idea: Elect a Designated Router on a broadcast network. Check that the Advertising Router of the network-LSA is that router.

### RFC2328-NLSAF-4

**The network-LSA describes all routers attached to the network, the Designated Router included.**

> "Designated Router.  The LSA describes all routers attached to the
> network, including the Designated Router itself.  The LSA's Link" — §A.4.3, `rfc2328.txt:10460-10461`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA. Check that it lists the Designated Router and the other attached routers.

### RFC2328-NLSAF-5

**The Link State ID of a network-LSA is the IP interface address of the Designated Router.**

> "network, including the Designated Router itself.  The LSA's Link
> State ID field lists the IP interface address of the Designated
> Router." — §A.4.3, `rfc2328.txt:10461-10463`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA. Check that the Link State ID is the interface address of the Designated Router.

### RFC2328-NLSAF-6

**A network-LSA has no metric fields, because the distance from the network to all attached routers is zero.**

> "The distance from the network to all attached routers is zero.  This
> is why metric fields need not be specified in the network-LSA.  For
> details concerning the construction of network-LSAs, see Section" — §A.4.3, `rfc2328.txt:10465-10467`

- Strength: description. Class: encoding.
- Check idea: Capture a network-LSA. Check that it holds no metric field.

### RFC2328-NLSAF-7

**The Network Mask field is four bytes and holds the IP address mask of the network.**

> "The IP address mask for the network.  For example, a class A
> network would have the mask 0xff000000." — §A.4.3, `rfc2328.txt:10493-10494`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA for a network with a known mask. Check that the Network Mask field holds that mask.

### RFC2328-NLSAF-8

**The Attached Router fields list the Router IDs of the routers attached to the network.**

> "The Router IDs of each of the routers attached to the network.
> Actually, only those routers that are fully adjacent to the" — §A.4.3, `rfc2328.txt:10506-10507`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA. Check that each Attached Router field is a four-byte Router ID.

### RFC2328-NLSAF-9

**Only the routers that are fully adjacent to the Designated Router are listed.**

> "Actually, only those routers that are fully adjacent to the
> Designated Router are listed.  The Designated Router includes" — §A.4.3, `rfc2328.txt:10507-10508`

- Strength: description. Class: wire.
- Check idea: Connect a router that does not become fully adjacent to the Designated Router. Check that the network-LSA does not list this router.

### RFC2328-NLSAF-10

**The Designated Router includes itself in the list.**

> "Designated Router are listed.  The Designated Router includes
> itself in this list.  The number of routers included can be" — §A.4.3, `rfc2328.txt:10508-10509`

- Strength: description. Class: wire.
- Check idea: Capture a network-LSA. Check that the Router ID of the originating Designated Router is in the list.

### RFC2328-NLSAF-11

**The number of attached routers is found from the length field of the LSA header.**

> "itself in this list.  The number of routers included can be
> deduced from the LSA header's length field." — §A.4.3, `rfc2328.txt:10509-10510`

- Strength: description. Class: encoding.
- Check idea: Capture a network-LSA. Check that the length field equals 24 bytes plus 4 bytes for each attached router.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 to §4 (the introduction, the link-state database and its representation, splitting the AS into areas, and the functional summary), §11 (the routing table structure), §12.3 (the representation of TOS), §12.4.3 and §12.4.4 (Summary-LSAs and AS-external-LSAs, level 5), §14 (aging the database, level 4), §15 (virtual links, level 5), §16.2 to §16.8 (inter-area and external routes, incremental updates, equal-cost multipath), and Appendices A.4.4 and A.4.5 (the Summary-LSA and AS-external-LSA formats), B to G (the constants, the configurable parameters, authentication, the Link State ID of a network-LSA, and the differences from RFC 2178).

**Parts of the in-scope sections that state no behavior of a router**: the headings, the figures, the tables that repeat the fields, the examples, the rationale, and the notes. The parts, by line:

- 2329-2336: introduction to the data structures, no rule.
- 2347-2355, 2398-2405, 2448-2457, 2495-2504, 2546-2555, 2596-2604, 2646-2654, 2696-2704, 2746-2754, 2796-2804, 2846-2854, 2896-2904, 2946-2954, 2996-3004, 3096-3104: page footers, form feeds and page headers.
- 2360-2363: the backbone area structure, definition only.
- 2365-2366: definition of the virtual links list; the rules are in entries of STRUCT.
- 2378-2383: definition of the list of external routes, no behavior beyond the entry on 2384-2386.
- 2388-2391: definition of the list of AS-external-LSAs; the rule is in the entry on 2391-2393.
- 2405-2406, 2412-2419: figure 9 and its text, an example.
- 2421-2423, 2428-2430, 2441, 2447: introduction and definition of the backbone and of area ranges, no rule.
- 2458-2486: Figure 9, a figure.
- 2519-2520, 2524-2525: headings and definition with no behavior.
- 2533-2534: definition of the term transit area.
- 2539: the definition of the term stub (the line holds quote marks, which the quote checker cannot take); the rule is in the entry on 2540-2541.
- 2544: pointer to Section 3.6.
- 2560-2562: pointer to Section 12.4.3.
- 2563-2564: scope statement for the remaining sections, no rule.
- 2567-2579, 2585-2587, 2593-2595, 2624-2626: introduction to Section 7, definition of the Hello Protocol and pointers.
- 2640-2642: the term Database Exchange Process (the line holds quote marks), and the sentence is a definition.
- 2627-2629, 2679-2681: reasons for synchronization of adjacent routers and for early use of the adjacency, rationale.
- 2695: pointer to Section 12.1.4 inside entry text (no separate rule).
- 2707-2711, 2719-2720, 2723-2725, 2731-2735, 2739-2741: rationale and pointers to Section 9.4 and to the graph of Section 2.
- 2762-2773, 2776-2779, 2783: rationale for the Backup Designated Router and the trade-off note.
- 2795, 2805-2812, 2820-2861: description of the graph of adjacencies, Figure 10 and its explanation, an example.
- 2864-2866, 2871, 2878-2887: introduction of Section 8 and of Section 8.1, pointers.
- 2894-2895: text with no rule beyond the entry on 2892-2893.
- 2922, 2933-2936, 2940: pointers to Section D.4 and a lead-in sentence.
- 2977-2991: Table 10, a table of pointers to sections.
- 3005-3006, 3009-3014, 3017-3022: introduction of Section 8.2 and the example of router RT11, an example.
- 3035-3036, 3040-3041, 3047-3054, 3084, 3095: blank lines, list lead-ins and the lead-in of the two cases.
- 3119-3134: Table 11, a table of pointers to sections.
- `rfc2328.txt:3138-3140`: Introduction of the interface structure and the definition of an OSPF interface.
- `rfc2328.txt:3320-3335`: Section text on the ordering of the states and the cross reference to the state machine and to Figure 11 (explanation).
- `rfc2328.txt:3356-3380`: Figure 11 and its caption: the transitions are in the rows of the state machine.
- `rfc2328.txt:3388-3391`: Rationale for gaining information on the quality of a looped back interface.
- `rfc2328.txt:3418-3421`: Definition of the state Point-to-point (the behavior is in the entries).
- `rfc2328.txt:3441-3442`: Cross reference to Section 7.4.
- `rfc2328.txt:3458-3459`: Cross reference to Section 7.3.
- `rfc2328.txt:3462-3470`: Introduction of the event list.
- `rfc2328.txt:3509-3511`: Introduction of the NeighborChange list (reference to Section 10.1).
- `rfc2328.txt:3563-3572`: Introduction of the state machine (organization of the table).
- `rfc2328.txt:3581-3582`: Heading of the state machine.
- `rfc2328.txt:3586-3588`: Row label lines, quoted in the entries of the row.
- `rfc2328.txt:3616-3616`: Row separator.
- `rfc2328.txt:3709-3718`: Introduction of the election: it states that the Interface state machine invokes the algorithm.
- `rfc2328.txt:3719-3719`: Lead-in line of the numbered steps.
- `rfc2328.txt:3774-3780`: Example and rationale of step 4, and the footnote marker.
- `rfc2328.txt:3781-3784`: Cross reference to Sections 7.3 and 7.4 for the duties of the Designated Router and the Backup Designated Router.
- `rfc2328.txt:3796-3804`: End of step 6.
- `rfc2328.txt:3813-3822`: Rationale of the election algorithm (hysteresis).
- `rfc2328.txt:3826-3831`: Informative remarks: the elected Designated Router may not have the highest priority; neither role may be filled when the calculating router is not eligible.
- `rfc2328.txt:3838-3839`: Section heading.
- `rfc2328.txt:3841-3844`: Purpose of Hello packets (explanation).
- `rfc2328.txt:3891-3892`: Pointer to the next section.
- `rfc2328.txt:3903-3908`: Section heading and the remark that static configuration may be necessary (Appendix C).
- `rfc2328.txt:3921-3924`: Introduction: the Hello behavior depends on eligibility.
- `rfc2328.txt:3930-3932`: Consequence of the preceding rule (explanation).
- `rfc2328.txt:3942-3944`: Rationale for the reply.
- `rfc2328.txt:3960-3961`: section title and blank line.
- `rfc2328.txt:3962-3963`, `3969-3970`: the naming of a conversation as a neighbor; a definition with no behavior.
- `rfc2328.txt:3972-3976`: introduction to the data structure; explanation (an adjacency as a conversation; not all neighbors become adjacent).
- `rfc2328.txt:3977-3978`: lead-in of the field list.
- `rfc2328.txt:4000-4004`, `4050-4054`, `4100-4104`, `4150-4155`, `4200-4204`, `4250-4254`, `4300-4304`, `4350-4354`, `4400-4404`, `4450-4454`, `4500-4504`, `4550-4554`, `4600-4604`, `4650-4654`, `4700-4704`, `4750-4754`: page footers, form feeds and page headers.
- `rfc2328.txt:4045`: only the pointer to Section 4.5 (the ending of the Neighbor Options field).
- `rfc2328.txt:4068-4073`: statement of the five LSA types and where they are stored; explanation of the lists.
- `rfc2328.txt:4105-4108`, `4110-4113`, `4115-4119`: introduction of §10.1; explanation of the state order and the figures (the order itself is in NBST-1).
- `rfc2328.txt:4120-4126`, `4135-4139`: explanation of Figures 12 and 13 and a pointer to §10.3; the Hello Protocol role is informative.
- `rfc2328.txt:4147-4149`, `4156-4181`: figure 12 and its note; the transitions are in the state machine rows NBST-34 to NBST-67. The note "Event KillNbr, InactivityTimer, LLDown always forces Down" is in NBST-62, NBST-63 and NBST-64.
- `rfc2328.txt:4205-4231`: figure 13 and its note; the transitions are in the rows of the state machine (SeqNumberMismatch NBST-59, BadLSReq NBST-61, 1-Way NBST-65, AdjOK? NBST-55 to NBST-58).
- `rfc2328.txt:4246-4249`: page break fragment of Init (covered by NBST-8 and NBST-9).
- `rfc2328.txt:4305-4311`: introduction of §10.2; the label definitions.
- `rfc2328.txt:4331`, `4337-4338`: pointers to Section 10.8 for the events NegotiationDone and ExchangeDone (the event text is in NBST-21 and NBST-22).
- `rfc2328.txt:4347-4349`: first lines of the Loading Done text (covered by NBST-24).
- `rfc2328.txt:4365-4369`: lead-in to the events that make neighbors revert to lesser states; explanation ("may occur when the neighbor conversation is in any of a number of states" has no rule).
- `rfc2328.txt:4376-4377`: remark that the conditions of SeqNumberMismatch indicate an error during adjacency establishment; explanation.
- `rfc2328.txt:4396-4404`: example of the X.25 clear indication for LLDown; example.
- `rfc2328.txt:4409-4418`: introduction of §10.3; explanation of how the state machine is organized.
- `rfc2328.txt:4441-4444`, `4470-4473`: rationale of the Inactivity Timer ("The timer's later firing would indicate ..."); explanation.
- `rfc2328.txt:4541-4544`: pointer to Sections 10.8 and 10.6 (the packet rules are in other sections).
- `rfc2328.txt:4662-4663`: pointer to the SeqNumberMismatch entry; covered by NBST-61.
- `rfc2328.txt:4734-4735`, `4747-4749`: heading and page break lines of §10.4.
- `rfc2328.txt:4736`: "Adjacencies are established with some subset of the router's neighbors."; informative summary.
Normative-word lines of the range that are in no entry: none, except those named above as explanation.
- `rfc2328.txt:4778-4783`: heading and introduction of §10.5 (scope of the section, pointer to the format in A.3.2); no rule of its own.
- `rfc2328.txt:4788-4789`: "In other words, the above fields are really describing the attached network's configuration": explanation.
- `rfc2328.txt:4794`: statement that the interface attaches to a single area; definition, the rule follows in the next lines.
- `rfc2328.txt:4812-4813`: introduction of the neighbor matching; the rules are in the entries that follow.
- `rfc2328.txt:4838-4843`: introduction to the event list ("may be effected" describes a possible outcome, not a rule; the execute-or-schedule choice is in §4.4).
- `rfc2328.txt:4905-4913`: heading and introduction of §10.6; "should be accepted ... depends upon the neighbor state" only points to the cases below.
- `rfc2328.txt:4929`: "Otherwise, if the neighbor state is:" lead-in of the state list.
- `rfc2328.txt:4955`, `4959`, `4983`, `5026-5028`: state names and the description of Loading and Full; the rules are in the entries.
- `rfc2328.txt:4987`, `5041-5042`, `5063-5065`, `5068`, `5076`: lead-ins to lists, no rule of their own.
- `rfc2328.txt:5087-5091`: heading and introduction of §10.7.
- `rfc2328.txt:5114-5116`, `5120`, `5131`, `5136`, `5160-5162`, `5165`, `5172`: heading, lead-ins, reference to [Ref22] and pointers to Sections 4.5 and A.2 in §10.8.
- `rfc2328.txt:5189`: heading of §10.9.
- `rfc2328.txt:5221-5326`: §10.10 example (Figure 14) with its figure and explanation; it states no rule that the text does not state elsewhere.
- Page footer, form feed and header lines at `4800-4802`, `4850-4852`, `4900-4902`, `4950-4952`, `5000-5002`, `5050-5052`, `5100-5102`, `5150-5152`, `5200-5202`, `5250-5252`, `5300-5302`: page breaks.
- Normative-word lines left out: `4843` ("may be effected", see above), `4911` and `4912` ("should be accepted", "should be further processed": lead-in that points to the cases).
- 5709-5720: introduction of §12 (five LSA types and their purposes); explanation without a rule.
- 5723-5744: a fragment of Table 14 (routing table changes from an additional virtual link) that precedes §12.1; no rule of §12. The line 5750-5752 is a page break.
- 5774-5775, 5792, 5809, 5842, 5846, 5849-5856, 5890-5893, 5918-5919: pointers to other sections, table captions, and the table layout.
- 5840-5841, 5857-5858, 5862-5864, 5868-5870, 5887-5889: table rows of Table 15 that only refer to other sections, and the table rules.
- 5920-5924: the example of the host bits of an AS-external-LSA (network 10.0.0.0, mask 255.0.0.0); the rule is in RFC2328-LSA-37 and RFC2328-LSA-38.
- 5925-5928: rationale for the host bits (two networks with the same address and different masks).
- 5835-5840: the closing sentence of 12.1.3 only points to Table 15.
- 5989-5993 (last part): "This should be a rare event. This may indicate ..." is explanation; the rule is RFC2328-LSA-55.
- 6017-6019: purpose of the checksum; explanation.
- 6025-6029: the second sentence points to Sections 13 and 14; the actions are in the other drafts.
- 6044-6046 and 6076-6086: pointers to Sections 13, 14 and 16 are inside the entries; no extra rule.
- 6089-6132: outside the range (§12.3, TOS).
- 6147-6149, 6155-6173: the example of Router RT4 and RT5 in Figure 6 (counts of LSAs, a stub area with a default summary-LSA); example.
- 6178-6181: pointers to Sections 13.2 and 13.3.
- 6192-6193: explanation of periodic updating ("adds robustness").
- 6234, 6268: sub-headings of the event list ("The next four events concern area border routers only", "The last two events concern AS boundary routers only"); the events are RFC2328-ORIG entries.
- 6285-6289: introduction of the LSA constructions; pointer to Section 12.1.
- 6300-6330: Figure 15 (area with IP addresses).
- 6332: pointer to Appendix A.
- 6340-6341: explanation of why the B and E bits exist.
- 6358-6360: purpose of bit V.
- 6368-6370, 6372, 6381-6384: introduction, header row and caption of Table 18.
- 6563-6639: Section 12.4.1.5, examples of router-LSAs (RT3, Figure 15); they state no rule that the text does not state elsewhere.
- 6646-6650: page footer lines.
- 6678-6679: "Since the router may have no idea ..." explains the next sentence; the rule is RFC2328-NLSA-14.
- 6686-6715: Section 12.4.2.1, example of a network-LSA for Network N3.
- Every page break (footer line, form feed and header line) in the range: 5750-5752, 5800-5802, 5850-5852, 5900-5902, 5950-5952, 6000-6002, 6050-6052, 6150-6152, 6200-6202, 6250-6252, 6300-6302, 6350-6352, 6400-6402, 6450-6452, 6500-6502, 6550-6552, 6600-6602, 6650-6652, 6700-6702.
- Completeness note: the lines with "may" that are not rules: 5761 ("There may be several instances"), 5987 ("may be forced", entry LSA-55), 5990 ("may indicate"), 6041 none; 6205-6212 are in entries.
- 7105 and the section headings 7260, 7305, 7366, 7515, 7555, 7690, 7730: titles with no behavior.
- 7115-7118: says when the flooding procedure starts and that checks of Section 8.2 precede it. Explanation; the checks are in another range.
- 7127-7128: introduction of the numbered steps; the steps are entries FLOOD-7 to FLOOD-30.
- 7239-7241: reason for the discard of the MaxSequenceNumber LSA (wrap of the sequence number). Rationale; the rule is in FLOOD-27.
- 7326-7330 and 7334-7340: introduction of the recalculation list, and the reason that the calculation covers all areas, with footnote mark [19]. Rationale.
- 7370-7376: description of how Section 13.3 fits into the procedure. Explanation.
- 7384-7388: introduction of the eligible interfaces; the rules are FLOOD-52 to FLOOD-54.
- 7420-7422: "For each eligible interface:" introduction of FLOOD-57.
- 7443 and 7446-7449: footnote mark [20] and the end of step 1b; the rules are in FLOOD-60 to FLOOD-62.
- 7480-7483: reason for step 4 (the Designated Router floods; the Backup Designated Router retransmits if it fails). Rationale.
- 7517-7518: "It is a common occurrence for a router to receive self-originated LSAs". Informative.
- 7526-7528: the meaning of the reception of a newer self-originated LSA (restart of the router). Explanation.
- 7533-7534 and 7540-7542: lead of the list of cases, and the note that case 3 is rare and shows a changed Router ID. Informative; the rules are in SELF-5 to SELF-7.
- 7570-7575: three reasons for delayed acknowledgments. Rationale.
- 7586-7589: introduction of Table 19 (where the columns stand). Explanation.
- 7659: caption of Table 19.
- 7671-7686: the example of Figure 15 and the reason that the acknowledgment logic of the Backup Designated Router differs. Example and rationale.
- 7705-7707: effect of a value of RxmtInterval that is too low or too high. Informative.
- 7732-7735: statement that checks have been made on a received Link State Acknowledgment packet before the flooding procedure. Explanation; the checks are in another range.
- 7738-7739: introduction of the per-acknowledgment steps, which are RACK-2 to RACK-4.
- Lines with a normative word that are in no entry, and why: 7240 ("must be completely flushed", rationale in parentheses in step 8); 7327 ("must be recalculated", lead of the list of FLOOD-44 to FLOOD-47); 7337 and 7338 ("may belong", "may force", reason for the recalculation of all areas); 7533 ("may be the case", lead of the cases of SELF-5 to SELF-7); 7541 ("should be rare", note on case 3); 7678 ("must ensure", in the example of Figure 15); 7707 ("may be affected", effect of a high RxmtInterval).
- `rfc2328.txt:7959-7960` heading of §16.
- `rfc2328.txt:7972-7975`: pointer to §11 and to the examples of §11.2 and §11.3; the sentence introduces the list of steps.
- `rfc2328.txt:7968-7970` ("is treated just as if the lookup process had failed") is inside entry RFC2328-SPF-2.
- `rfc2328.txt:7981-7989` ("In particular ... described in two parts") is covered by SPF-4 to SPF-7.
- `rfc2328.txt:8017-8018`: "Steps 2-5 are explained in further detail below"; a pointer.
- `rfc2328.txt:8027-8028`, `8318-8319`, `8389`: headings of §16.1, §16.1.1 and §16.2.
- `rfc2328.txt:8031` footnote marker [22] (text of the footnote lies outside this range).
- `rfc2328.txt:8039-8045`: explanation of the graph terminology; the vertices are routers, transit networks and stub networks (definition with no behavior).
- `rfc2328.txt:8046`, `8088-8091`, `8108-8111`: lead-in sentences to data and to the algorithm; the content is in entries SPF-14 to SPF-18.
- `rfc2328.txt:8186-8189`: reason for the tie-breaker (consistency with MOSPF); rationale.
- `rfc2328.txt:8137` footnote marker [23] (text of the footnote lies outside this range).
- `rfc2328.txt:8313-8315`: "more efficient algorithms exist"; an informative note.
- `rfc2328.txt:8326-8333` is inside entry SPF-53 (the next hop calculation trigger).
- `rfc2328.txt:9220-9221`, `9305-9306`: headings of A.1 and A.2.
- `rfc2328.txt:9239-9242`: "The other important features ..." lead-in and the statement that some messages are multicast on broadcast networks; the rules follow in the entries.
- `rfc2328.txt:9230-9233` first part ("can usually be split into several separate protocol packets, without loss of functionality"): explanation; the recommendation is in entry ENC-4.
- `rfc2328.txt:9246`-`9254`: page break and the lead-in of the two multicast address definitions.
- `rfc2328.txt:9280-9281`: "Setting the IP precedence ... may help implement this objective"; a hint, not a rule ("may" with no rule in it).
- `rfc2328.txt:9310-9321`: purpose of the Options field in Hello packets, Database Description packets and LSAs (explanation).
- `rfc2328.txt:9323-9325`: "Five bits have been assigned, although only one (the E-bit) is described completely"; informative. The figure `rfc2328.txt:9332-9336` is not an entry; the bit order of OPT-4 is read from it because the text gives the positions nowhere else.
- `rfc2328.txt:9405-9421`: Introduction to A.3: five packet types, common 24-byte header, pointers to §8.1 and §8.2. Explanation only.
- `rfc2328.txt:9459-9460`: Statement that the header holds the information needed to decide on acceptance; the decision itself is in §8.2. Explanation only ("should be accepted" is no rule here).
- `rfc2328.txt:9462-9477`: Figure of the OSPF packet header. Its fields are catalogued from the text.
- `rfc2328.txt:9481`: Field name Version #. Entry PKT-2 holds the text.
- `rfc2328.txt:9485`: Field name Type; the field text and table are in PKT-3.
- `rfc2328.txt:9506`: Table header of packet types.
- `rfc2328.txt:9517`: Field name Packet length.
- `rfc2328.txt:9521`: Field name Router ID.
- `rfc2328.txt:9524`: Field name Area ID.
- `rfc2328.txt:9530`: Field name Checksum.
- `rfc2328.txt:9542`: Field name AuType.
- `rfc2328.txt:9545-9546`: Pointer to Appendix D for the authentication types. Reference only.
- `rfc2328.txt:9555`: Field name Authentication.
- `rfc2328.txt:9557`: Pointer to Appendix D. Reference only.
- `rfc2328.txt:9619-9620`: Pointers to §10.5 and §9.5. Reference only.
- `rfc2328.txt:9622-9660`: Figure of the Hello packet. Its fields are catalogued from the text.
- `rfc2328.txt:9661`: Field name Network mask.
- `rfc2328.txt:9663-9664`: Example of a class B network with the mask 0xffffff00. Example only.
- `rfc2328.txt:9666`: Field name Options.
- `rfc2328.txt:9669-9670`: Field names Options pointer and HelloInterval. Pointer to Section A.2 is reference only.
- `rfc2328.txt:9673`: Field name Rtr Pri.
- `rfc2328.txt:9678`: Field name RouterDeadInterval.
- `rfc2328.txt:9681`: Field name Designated Router.
- `rfc2328.txt:9687`: Field name Backup Designated Router.
- `rfc2328.txt:9693`: Field name Neighbor.
- `rfc2328.txt:9716-9748`: Figure of the Database Description packet. Its fields are catalogued from the text and from the flags line (DDF-9).
- `rfc2328.txt:9755-9760`: Remark that the format is like the Link State Request and Link State Acknowledgment packets, and pointers to §10.8 and §10.6. Explanation only.
- `rfc2328.txt:9762`: Field name Interface MTU.
- `rfc2328.txt:9764-9766`: Pointer to Table 7-1 of [Ref22] with MTUs of Internet link types. Reference only.
- `rfc2328.txt:9769`: Field name Options.
- `rfc2328.txt:9773`: Field name I-bit.
- `rfc2328.txt:9777`: Field name M-bit.
- `rfc2328.txt:9781`: Field name MS-bit.
- `rfc2328.txt:9786`: Field name DD sequence number.
- `rfc2328.txt:9795-9796`: Remark that the LSA header holds the information to identify the LSA and its instance; pointer to A.4.1. Explanation only.
- `rfc2328.txt:9805-9806`: Heading and context of A.3.4.
- `rfc2328.txt:9821-9823`: Pointers to §10.9 and §10.7. Reference only.
- `rfc2328.txt:9825-9854`: Figure of the Link State Request packet. Its fields are catalogued from the text.
- `rfc2328.txt:9905-9906`: Heading A.3.5.
- `rfc2328.txt:9911`: Blank line inside the Link State Update introduction.
- `rfc2328.txt:9913-9915`: Statement that flooded LSAs are acknowledged so that flooding is reliable; the acknowledgment rule is in LSAKF-2 and §13. Explanation only.
- `rfc2328.txt:9917-9918`: Pointer to Section 13. Reference only.
- `rfc2328.txt:9920-9949`: Figure of the Link State Update packet. Its fields are catalogued from the text.
- `rfc2328.txt:9955`: Field name # LSAs.
- `rfc2328.txt:9961-9962`: Pointer to A.4.1 and to the formats of the LSA types. Reference only.
- `rfc2328.txt:10005-10006`: Heading A.3.6.
- `rfc2328.txt:10018-10020`: Pointers to §13.5 and §13.7. Reference only.
- `rfc2328.txt:10022`: Remark that the format is like that of the Database Description packet ("Data Description" in the text). Explanation only; the body rule is in LSAKF-5.
- `rfc2328.txt:10026-10049`: Figure of the Link State Acknowledgment packet and its continuation (page break at 10050-10054). Its fields are catalogued from the text.
- `rfc2328.txt:10055-10061`: Rest of the figure of the Link State Acknowledgment packet.
- `rfc2328.txt:10105-10106`: Heading A.4.
- `rfc2328.txt:10109-10110`: Pointer to A.4.1 and remark that later sections diagram the LSA types. Explanation only.
- `rfc2328.txt:10116-10118`: Rationale that flooding is reliable; the flooding rules are in §13. Covered by LSAH-5 and by the reference.
- `rfc2328.txt:10119-10120`: Definition of the term link-state database. Definition with no behavior.
- `rfc2328.txt:10123-10124`: Pointers to Section 11 and Section 16. Reference only.
- `rfc2328.txt:10160-10161`: Remark that several instances of an LSA can exist and need a recency decision; the decision rule is in LSAH-9 and §13.1. Explanation only.
- `rfc2328.txt:10165-10181`: Figure of the LSA header. Its fields are catalogued from the text.
- `rfc2328.txt:10182`: Field name LS age.
- `rfc2328.txt:10185`: Field name Options.
- `rfc2328.txt:10188`: Pointer to Section A.2. Reference only.
- `rfc2328.txt:10190`: Field name LS type.
- `rfc2328.txt:10193`: Pointer to Section 12.1.3. Reference only.
- `rfc2328.txt:10206-10207`: Table header of LS types.
- `rfc2328.txt:10217`: Field name Link State ID.
- `rfc2328.txt:10223-10224`: Pointer to Section 12.1.4. Reference only.
- `rfc2328.txt:10226`: Field name Advertising Router.
- `rfc2328.txt:10231`: Field name LS sequence number.
- `rfc2328.txt:10233-10234`: Pointer to Section 12.1.6. Reference only.
- `rfc2328.txt:10236`: Field name LS checksum.
- `rfc2328.txt:10238-10239`: Pointer to Section 12.1.7. Reference only.
- `rfc2328.txt:10241`: Field name length.
- `rfc2328.txt:10255-10256`: Heading A.4.2.
- `rfc2328.txt:10261`: Pointer to Section 12.4.1. Reference only.
- `rfc2328.txt:10264-10304`: Figure of the router-LSA. Its fields are catalogued from the text and from the figure lines RLSAF-6 and RLSAF-26.
- `rfc2328.txt:10308`: Field name bit V.
- `rfc2328.txt:10313`: Field name bit E.
- `rfc2328.txt:10317`: Field name bit B.
- `rfc2328.txt:10320`: Field name # links.
- `rfc2328.txt:10335-10336`: Blank lines inside the router-LSA text.
- `rfc2328.txt:10337-10338`: Field name Type and the introduction "One of the following".
- `rfc2328.txt:10340-10349`: Rest of the Type text; page break at 10350-10354.
- `rfc2328.txt:10356`: Table header of link types.
- `rfc2328.txt:10366`: Field name Link ID.
- `rfc2328.txt:10371-10375`: Pointer to Section 12.2 and the use of the Link ID as a key. Explanation only.
- `rfc2328.txt:10377-10378`: Table header of Link ID values.
- `rfc2328.txt:10387`: Field name Link Data.
- `rfc2328.txt:10392-10395`: Explanation of why the interface address is needed in the routing table build; pointer to Section 16.1.1. Explanation only.
- `rfc2328.txt:10405`: Field name # TOS.
- `rfc2328.txt:10409-10410`: Rest of the # TOS text.
- `rfc2328.txt:10411`: Field name metric.
- `rfc2328.txt:10417-10419`: Introduction of the TOS entries ("Within each link, and for each desired TOS ..."); the fields are in RLSAF-26 to RLSAF-28.
- `rfc2328.txt:10421-10422`: Pointer to Section 12.3. Reference only.
- `rfc2328.txt:10423`: Field name TOS metric.
- `rfc2328.txt:10455-10456`: Heading A.4.3.
- `rfc2328.txt:10467-10469`: Pointer to Section 12.4.2. Reference only.
- `rfc2328.txt:10471-10491`: Figure of the network-LSA. Its fields are catalogued from the text.
- `rfc2328.txt:10492`: Field name Network Mask.
- `rfc2328.txt:10493`: Example of a class A network with the mask 0xff000000; the mask rule is in NLSAF-7. Example only.
- `rfc2328.txt:10505`: Field name Attached Router.
- `rfc2328.txt:9422-9454, 9496-9505, 9548-9554, 9598-9604, 9648-9654, 9698-9704, 9748-9754, 9798-9804, 9848-9854, 9898-9904, 9948-9954, 9998-10004, 10098-10104, 10148-10154, 10198-10204, 10298-10304, 10348-10354, 10398-10404, 10448-10454, 10498-10504, 10548-10554`: blank lines, author footer lines, form feeds and header lines at page breaks.
- `rfc2328.txt:9455, 9605, 9705, 10155`: section headings A.3.1, A.3.2, A.3.3 and A.4.1.
- `rfc2328.txt:9507, 10357`: underline rules of the Type and link type tables (the table rows are in PKT-3 and RLSAF-13).
- `rfc2328.txt:9618`: end of the pointer sentence to §10.5 (reference only).
- `rfc2328.txt:10250, 10252`: page footer and page header at a page break.
