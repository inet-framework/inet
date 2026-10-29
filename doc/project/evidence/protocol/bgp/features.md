# BGP-4 — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `BGP-F-*` · **Stands on:** [standards.md](standards.md), [rfc4271/catalog.md](../../standard/rfc4271/catalog.md), [rfc4760/catalog.md](../../standard/rfc4760/catalog.md), [rfc5492/catalog.md](../../standard/rfc5492/catalog.md), [rfc6793/catalog.md](../../standard/rfc6793/catalog.md), [rfc8212/catalog.md](../../standard/rfc8212/catalog.md)

Step 4 artifact of the standards test workflow. The catalogs are flat, fine-grained, and per document. This document is the high-level view above them: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalogs.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/bgp/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/bgp/conformance.md).

The feature list comes from the standard texts only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/bgp/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

The five documents write their rules with the capital keywords of RFC 2119, but RFC 4271 states its Finite State Machine and much of its Decision Process without a keyword, so the "only path" reason decides the level of three features: the ORIGIN attribute, the exchange of the OPEN messages, and the Established state. A feature takes the IDs of the document that it comes from; an ID without a document prefix in a list continues the prefix of the ID before it. The core statements of a feature are the rules that the feature cannot work without; a rule that holds only in a fault or for a timer is core where the feature is about that fault or that timer.

## Index

| ID | Feature |
| --- | --- |
| [BGP-F-TRANSPORT](#bgp-f-transport) | BGP runs over TCP: a speaker connects to TCP port 179 of its peer and listens on port 179 for the connections of its peers. |
| [BGP-F-MESSAGE-HEADER](#bgp-f-message-header) | Every BGP message starts with a header of 19 octets: a Marker of 16 octets of all ones, a Length of 2 octets between 19 and 4096, and a Type of 1 octet. |
| [BGP-F-OPEN-MESSAGE](#bgp-f-open-message) | The first message on each side of a new connection is an OPEN message with the Version 4, the AS number of the sender, a proposed Hold Time of 0 or at least 3 seconds, the BGP Identifier of the sender, and the Optional Parameters. |
| [BGP-F-HOLD-TIME-AND-KEEPALIVE](#bgp-f-hold-time-and-keepalive) | The two speakers use the smaller of their two Hold Times, and each sends KEEPALIVE messages, of 19 octets, often enough that the Hold Timer of its peer does not expire, and at most once per second. |
| [BGP-F-UPDATE-MESSAGE](#bgp-f-update-message) | An UPDATE message carries the Withdrawn Routes, the Path Attributes and the NLRI, each with its length, and the prefixes as a length in bits and the fewest octets that hold them. |
| [BGP-F-PATH-ATTRIBUTES](#bgp-f-path-attributes) | A speaker recognizes every well-known attribute, includes every mandatory one in each UPDATE message with NLRI, passes the attributes on by their flags, and sends them in ascending order of type code, each at most once. |
| [BGP-F-ORIGIN](#bgp-f-origin) | The speaker that originates a route sets its ORIGIN, type code 1, to IGP, EGP or INCOMPLETE, and no other speaker changes it. |
| [BGP-F-AS-PATH](#bgp-f-as-path) | A speaker sends a route to an internal peer with its AS_PATH unchanged, and to an external peer with its own AS number prepended in an AS_SEQUENCE; it originates a route with an empty AS_PATH toward internal peers. |
| [BGP-F-NEXT-HOP](#bgp-f-next-hop) | A speaker sends to an external peer, by default, the address of the interface of the connection as NEXT_HOP; to an internal peer it keeps the NEXT_HOP of an external route and gives the address of the router for a route that it originates. |
| [BGP-F-LOCAL-PREF](#bgp-f-local-pref) | A speaker includes LOCAL_PREF in every UPDATE message to an internal peer, never in one to an external peer, ignores it from an external peer, and prefers the higher value. |
| [BGP-F-ATOMIC-AGGREGATE](#bgp-f-atomic-aggregate) | A speaker that receives a route with ATOMIC_AGGREGATE, a well-known discretionary attribute of length 0, keeps the attribute when it passes the route on and makes no prefix of the route more specific. |
| [BGP-F-OPTIONAL-ATTRIBUTES](#bgp-f-optional-attributes) | A speaker may use MULTI_EXIT_DISC, an optional non-transitive attribute, to choose among the entry points to a neighboring AS, and may add AGGREGATOR, an optional transitive attribute, to an aggregate. |
| [BGP-F-FSM-CONNECTION](#bgp-f-fsm-connection) | A speaker keeps one Finite State Machine for each peer: from Idle, a start opens the TCP connection in Connect or waits for it in Active, and a complete connection sends the OPEN message. |
| [BGP-F-FSM-OPEN-EXCHANGE](#bgp-f-fsm-open-exchange) | In OpenSent a speaker waits for the OPEN message of its peer and answers it with a KEEPALIVE message; in OpenConfirm it waits for the KEEPALIVE message of its peer, and then the session is Established. |
| [BGP-F-FSM-ESTABLISHED](#bgp-f-fsm-established) | In Established, and only there, the two speakers exchange UPDATE, KEEPALIVE and NOTIFICATION messages, and each UPDATE message goes to the processing of §9. |
| [BGP-F-SESSION-STOP-AND-ERRORS](#bgp-f-session-stop-and-errors) | A speaker that stops a session, or finds an error, sends a NOTIFICATION message with the error, closes the connection, deletes the routes of the peer, and goes to Idle. |
| [BGP-F-OPTIONAL-SESSION-ATTRIBUTES](#bgp-f-optional-session-attributes) | A speaker may support the optional session attributes and events of the Finite State Machine: automatic start and stop, passive TCP establishment, the damping of peer oscillations, the delay of the OPEN message, and the tracking of the TCP state. |
| [BGP-F-COLLISION](#bgp-f-collision) | When two connections between the same two speakers collide, the speaker keeps the connection that the speaker with the higher BGP Identifier opened, and closes the other with a Cease NOTIFICATION message. |
| [BGP-F-RIB-AND-UPDATE-HANDLING](#bgp-f-rib-and-update-handling) | A speaker keeps the routes of each peer in its Adj-RIB-In: a withdrawal removes a route, a new route with the same prefix replaces the stored one, and each change runs the Decision Process; a closed connection removes the routes of the peer. |
| [BGP-F-DECISION-PROCESS](#bgp-f-decision-process) | A speaker chooses for each destination the route with the highest degree of preference, leaves out the routes with an unresolvable NEXT_HOP or with its own AS in the AS_PATH, and breaks a tie by the steps of §9.1.2.2 in their order. |
| [BGP-F-ROUTE-DISSEMINATION](#bgp-f-route-dissemination) | A speaker advertises its selected routes, and withdraws the routes that it no longer selects, to its peers by policy, but never passes a route from an internal peer to another internal peer. |
| [BGP-F-OVERLAPPING-ROUTES](#bgp-f-overlapping-routes) | A speaker that accepts a less specific and a more specific route installs both or their aggregate, and does not de-aggregate a route. |
| [BGP-F-MULTIPROTOCOL-ATTRIBUTES](#bgp-f-multiprotocol-attributes) | A speaker advertises the routes of another address family in MP_REACH_NLRI, with the AFI, the SAFI and the next hop of that family, and withdraws them in MP_UNREACH_NLRI, two optional non-transitive attributes. |
| [BGP-F-MULTIPROTOCOL-CAPABILITY](#bgp-f-multiprotocol-capability) | A speaker that uses the multiprotocol extensions advertises the Multiprotocol Extensions capability, code 1, with each AFI and SAFI that it supports, and exchanges the routes of an AFI and SAFI only when both speakers advertised it. |
| [BGP-F-CAPABILITIES](#bgp-f-capabilities) | A speaker that supports capabilities advertisement lists its capabilities in one Capabilities Optional Parameter, type 2, of its OPEN message, and ignores a capability that it does not know. |
| [BGP-F-FOUR-OCTET-AS](#bgp-f-four-octet-as) | A speaker that supports four-octet AS numbers advertises the capability, code 65, with its AS number, encodes the AS numbers in four octets toward a peer with the capability, and uses AS_TRANS and AS4_PATH toward a peer without it. |
| [BGP-F-DEFAULT-EBGP-POLICY](#bgp-f-default-ebgp-policy) | Without an explicit policy, a speaker uses no route of an external peer in its Decision Process and advertises no route to an external peer. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [BGP-F-TRANSPORT](#bgp-f-transport) | mandatory | RFC 4271 §3, §8.1.4, §8.2.1 | RFC4271-OPS-4, OPS-5, FSMD-3 |
| [BGP-F-MESSAGE-HEADER](#bgp-f-message-header) | mandatory | RFC 4271 §4, §4.1 | RFC4271-HDR-2, HDR-6, HDR-7, HDR-8, HDR-11, HDR-12 |
| [BGP-F-OPEN-MESSAGE](#bgp-f-open-message) | mandatory | RFC 4271 §4.2 | RFC4271-OPEN-1, OPEN-3, OPEN-4, OPEN-5, OPEN-7, OPEN-10, OPEN-12, OPEN-13, OPEN-14 |
| [BGP-F-HOLD-TIME-AND-KEEPALIVE](#bgp-f-hold-time-and-keepalive) | mandatory | RFC 4271 §4.2, §4.4, §8.2.2 | RFC4271-OPEN-6, KA-3, KA-5, KA-6 |
| [BGP-F-UPDATE-MESSAGE](#bgp-f-update-message) | mandatory | RFC 4271 §3.1, §4.3 | RFC4271-UPD-5, UPD-7, UPD-8, UPD-12, UPD-14, UPD-17, UPD-20, UPD-22, UPD-24, UPD-27, UPD-28, UPD-59, UPD-60, UPD-61, UPD-62, UPD-70 |
| [BGP-F-PATH-ATTRIBUTES](#bgp-f-path-attributes) | mandatory | RFC 4271 §5, §9 | RFC4271-ATTR-1, ATTR-2, ATTR-4, ATTR-8, ATTR-9, ATTR-10, ATTR-15, ATTR-17, ATTR-18, ATTR-20 |
| [BGP-F-ORIGIN](#bgp-f-origin) | mandatory | RFC 4271 §4.3, §5.1.1 | RFC4271-UPD-30, UPD-32, ORIGIN-2, ORIGIN-3 |
| [BGP-F-AS-PATH](#bgp-f-as-path) | mandatory | RFC 4271 §4.3, §5.1.2 | RFC4271-UPD-40, UPD-42, ASPATH-3, ASPATH-4, ASPATH-5, ASPATH-8, ASPATH-9, ASPATH-10 |
| [BGP-F-NEXT-HOP](#bgp-f-next-hop) | mandatory | RFC 4271 §4.3, §5.1.3 | RFC4271-UPD-45, NHOP-2, NHOP-3, NHOP-4, NHOP-8, NHOP-12, NHOP-13 |
| [BGP-F-LOCAL-PREF](#bgp-f-local-pref) | mandatory | RFC 4271 §4.3, §5.1.5, §9.1.1 | RFC4271-LPREF-1, LPREF-3, LPREF-5, LPREF-6, DEC-18 |
| [BGP-F-ATOMIC-AGGREGATE](#bgp-f-atomic-aggregate) | mandatory | RFC 4271 §4.3, §5.1.6, §9.1.4 | RFC4271-UPD-53, ATOMIC-4, ATOMIC-5 |
| [BGP-F-OPTIONAL-ATTRIBUTES](#bgp-f-optional-attributes) | optional | RFC 4271 §4.3, §5.1.4, §5.1.7, §9.1.2.2 | RFC4271-UPD-48, UPD-57 |
| [BGP-F-FSM-CONNECTION](#bgp-f-fsm-connection) | mandatory | RFC 4271 §8, §8.1, §8.2.1, §8.2.2 | RFC4271-FSMD-1, FSMD-4, IDLE-1, IDLE-3, CONN-9, CONN-12, ACTV-10 |
| [BGP-F-FSM-OPEN-EXCHANGE](#bgp-f-fsm-open-exchange) | mandatory | RFC 4271 §8.1.5, §8.2.2 | RFC4271-OSENT-9, OSENT-11, OCONF-14 |
| [BGP-F-FSM-ESTABLISHED](#bgp-f-fsm-established) | mandatory | RFC 4271 §8.2.2, §9 | RFC4271-ESTAB-1, ESTAB-15, UPDH-1 |
| [BGP-F-SESSION-STOP-AND-ERRORS](#bgp-f-session-stop-and-errors) | mandatory | RFC 4271 §3, §8.1.2, §8.1.5, §8.2.2 | RFC4271-ESTAB-3, ESTAB-6, ESTAB-13, OSENT-17, OPTEV-21 |
| [BGP-F-OPTIONAL-SESSION-ATTRIBUTES](#bgp-f-optional-session-attributes) | optional | RFC 4271 §8, §8.1.1 to §8.1.5, §8.2.1.3, §8.2.2 | RFC4271-FSM-6, OPTEV-16 |
| [BGP-F-COLLISION](#bgp-f-collision) | mandatory | RFC 4271 §6.8, §8.2.1.2, §8.2.2 | RFC4271-COLL-1, COLL-3, COLL-4, COLL-8, COLL-9, COLL-10 |
| [BGP-F-RIB-AND-UPDATE-HANDLING](#bgp-f-rib-and-update-handling) | mandatory | RFC 4271 §3.1, §3.2, §9, §9.1, §9.1.1 | RFC4271-OPS-8, OPS-19, UPDH-7, UPDH-8, UPDH-9, UPDH-10, UPDH-11, DEC-25 |
| [BGP-F-DECISION-PROCESS](#bgp-f-decision-process) | mandatory | RFC 4271 §3.2, §9.1.2, §9.1.2.1, §9.1.2.2, §9.3 | RFC4271-OPS-23, DEC-21, DEC-22, DEC-24, DEC-42, DEC-44, DEC-45, DEC-55, DEC-58, DEC-59 |
| [BGP-F-ROUTE-DISSEMINATION](#bgp-f-route-dissemination) | mandatory | RFC 4271 §3, §9.1.3, §9.2, §9.2.2.1, §9.4 | RFC4271-OPS-2, DEC-64, DEC-65, USEND-2, USEND-3, USEND-4, USEND-6 |
| [BGP-F-OVERLAPPING-ROUTES](#bgp-f-overlapping-routes) | mandatory | RFC 4271 §3, §9.1.4 | RFC4271-OVL-1, OVL-2, OVL-4 |
| [BGP-F-MULTIPROTOCOL-ATTRIBUTES](#bgp-f-multiprotocol-attributes) | mandatory | RFC 4760 §1, §3 to §7 | RFC4760-MPREACH-1, MPREACH-5, MPREACH-13, MPREACH-17, MPREACH-19, MPREACH-20, MPREACH-21, MPUNR-1, MPUNR-3 |
| [BGP-F-MULTIPROTOCOL-CAPABILITY](#bgp-f-multiprotocol-capability) | mandatory | RFC 4760 §8 | RFC4760-MPCAP-1, MPCAP-2, MPCAP-4, MPCAP-9 |
| [BGP-F-CAPABILITIES](#bgp-f-capabilities) | mandatory | RFC 5492 §3 to §5 | RFC5492-CAPOV-3, CAPOV-14, CAPPAR-1, CAPPAR-3, CAPPAR-8, CAPPAR-12 |
| [BGP-F-FOUR-OCTET-AS](#bgp-f-four-octet-as) | mandatory | RFC 6793 §3, §4 | RFC6793-AS4NEW-1, AS4NEW-2, AS4NEW-4, AS4NEW-5, AS4OLD-3, AS4OLD-4 |
| [BGP-F-DEFAULT-EBGP-POLICY](#bgp-f-default-ebgp-policy) | mandatory | RFC 8212 §3 | RFC8212-EBGP-2, EBGP-3 |

## BGP-F-TRANSPORT

**BGP runs over TCP: a speaker connects to TCP port 179 of its peer and listens on port 179 for the connections of its peers.**

- **Sources** — RFC 4271 §3, §8.1.4, §8.2.1.
- **Level** — mandatory (reason: keyword). RFC4271-FSMD-3 has the strength "must": "A BGP implementation MUST connect to and listen on TCP port 179 for incoming connections in addition to trying to connect to peers." (`rfc4271.txt:2835-2837`).
- **Description** — After the TCP connection is complete, the active and the passive side differ only by the port 179.
- **Checks** — core: RFC4271-OPS-4, OPS-5, FSMD-3. Supporting: RFC4271-OPS-1, OPS-6, FSMD-2, FSMD-8, FSMD-9, FSMD-10, FSMD-11, TCPEV-2, TCPEV-3, TCPEV-6, TCPEV-7.

## BGP-F-MESSAGE-HEADER

**Every BGP message starts with a header of 19 octets: a Marker of 16 octets of all ones, a Length of 2 octets between 19 and 4096, and a Type of 1 octet.**

- **Sources** — RFC 4271 §4, §4.1.
- **Level** — mandatory (reason: keyword). RFC4271-HDR-2 has the strength "must": "The maximum message size is 4096 octets. All implementations are required to support this maximum message size. The smallest message that may be sent consists o…" (`rfc4271.txt:595-597`).
- **Description** — A message has no padding after its data, and its Length has the smallest value that its content needs.
- **Checks** — core: RFC4271-HDR-2, HDR-6, HDR-7, HDR-8, HDR-11, HDR-12. Supporting: RFC4271-HDR-1, HDR-3, HDR-4, HDR-5, HDR-9, HDR-10, HDR-13, HDR-14, HDR-15, HDR-16.

## BGP-F-OPEN-MESSAGE

**The first message on each side of a new connection is an OPEN message with the Version 4, the AS number of the sender, a proposed Hold Time of 0 or at least 3 seconds, the BGP Identifier of the sender, and the Optional Parameters.**

- **Sources** — RFC 4271 §4.2.
- **Level** — mandatory (reason: keyword). RFC4271-OPEN-7 has the strength "must": "The Hold Time MUST be either zero or at least three seconds." (`rfc4271.txt:722-723`).
- **Description** — The BGP Identifier is an IP address of the speaker, set at startup, and the same for every peer.
- **Checks** — core: RFC4271-OPEN-1, OPEN-3, OPEN-4, OPEN-5, OPEN-7, OPEN-10, OPEN-12, OPEN-13, OPEN-14. Supporting: RFC4271-OPEN-2, OPEN-11, OPEN-15, OPEN-16, OPEN-17, OPEN-18, OPEN-19.

## BGP-F-HOLD-TIME-AND-KEEPALIVE

**The two speakers use the smaller of their two Hold Times, and each sends KEEPALIVE messages, of 19 octets, often enough that the Hold Timer of its peer does not expire, and at most once per second.**

- **Sources** — RFC 4271 §4.2, §4.4, §8.2.2.
- **Level** — mandatory (reason: keyword). RFC4271-OPEN-6 has the strength "must": "Upon receipt of an OPEN message, a BGP speaker MUST calculate the value of the Hold Timer by using the smaller of its configured Hold Time and the Hold Time rec…" (`rfc4271.txt:719-722`).
- **Description** — With a negotiated Hold Time of zero, the speakers send no periodic KEEPALIVE message.
- **Checks** — core: RFC4271-OPEN-6, KA-3, KA-5, KA-6. Supporting: RFC4271-OPEN-8, OPEN-9, OPS-10, KA-1, KA-2, KA-4, TMREV-2, TMREV-3, OSENT-10, ESTAB-8, ESTAB-14.

## BGP-F-UPDATE-MESSAGE

**An UPDATE message carries the Withdrawn Routes, the Path Attributes and the NLRI, each with its length, and the prefixes as a length in bits and the fewest octets that hold them.**

- **Sources** — RFC 4271 §3.1, §4.3.
- **Level** — mandatory (reason: keyword). RFC4271-UPD-20 has the strength "must": "For well-known attributes, the Transitive bit MUST be set to 1." (`rfc4271.txt:908`).
- **Description** — The attribute flags of a well-known attribute have the Transitive bit 1 and the Partial bit 0, and the sender sets the four low-order bits to zero.
- **Checks** — core: RFC4271-UPD-5, UPD-7, UPD-8, UPD-12, UPD-14, UPD-17, UPD-20, UPD-22, UPD-24, UPD-27, UPD-28, UPD-59, UPD-60, UPD-61, UPD-62, UPD-70. Supporting: RFC4271-OPS-13, OPS-14, OPS-17, OPS-18, OPS-20, UPD-1, UPD-2, UPD-3, UPD-4, UPD-6, UPD-9, UPD-10, UPD-11, UPD-13, UPD-15, UPD-16, UPD-18, UPD-19, UPD-21, UPD-23, UPD-25, UPD-26, UPD-29, UPD-58, UPD-63, UPD-64, UPD-65, UPD-66, UPD-67, UPD-68, UPD-69, UPD-71, UPD-72.

## BGP-F-PATH-ATTRIBUTES

**A speaker recognizes every well-known attribute, includes every mandatory one in each UPDATE message with NLRI, passes the attributes on by their flags, and sends them in ascending order of type code, each at most once.**

- **Sources** — RFC 4271 §5, §9.
- **Level** — mandatory (reason: keyword). RFC4271-ATTR-1 has the strength "must": "BGP implementations MUST recognize all well-known attributes." (`rfc4271.txt:1295`).
- **Description** — ORIGIN, AS_PATH and NEXT_HOP are mandatory toward internal and external peers.
- **Checks** — core: RFC4271-ATTR-1, ATTR-2, ATTR-4, ATTR-8, ATTR-9, ATTR-10, ATTR-15, ATTR-17, ATTR-18, ATTR-20. Supporting: RFC4271-ATTR-3, ATTR-5, ATTR-6, ATTR-7, ATTR-11, ATTR-12, ATTR-13, ATTR-14, ATTR-16, ATTR-19, OPS-16, UPDH-3, UPDH-4, UPDH-5, UPDH-6.

## BGP-F-ORIGIN

**The speaker that originates a route sets its ORIGIN, type code 1, to IGP, EGP or INCOMPLETE, and no other speaker changes it.**

- **Sources** — RFC 4271 §4.3, §5.1.1.
- **Level** — mandatory (reason: only path). ORIGIN is a well-known mandatory attribute, and §5.1.1 gives the one way in which a route gets it.
- **Description** — The value is 0 for IGP, 1 for EGP and 2 for INCOMPLETE.
- **Checks** — core: RFC4271-UPD-30, UPD-32, ORIGIN-2, ORIGIN-3. Supporting: RFC4271-UPD-31, UPD-33, UPD-34, UPD-35, ORIGIN-1.

## BGP-F-AS-PATH

**A speaker sends a route to an internal peer with its AS_PATH unchanged, and to an external peer with its own AS number prepended in an AS_SEQUENCE; it originates a route with an empty AS_PATH toward internal peers.**

- **Sources** — RFC 4271 §4.3, §5.1.2.
- **Level** — mandatory (reason: keyword). RFC4271-ASPATH-3 has the strength "must not": "a) When a given BGP speaker advertises the route to an internal peer, the advertising speaker SHALL NOT modify the AS_PATH attribute associated with the route." (`rfc4271.txt:1389-1391`).
- **Description** — Each AS number of an AS_PATH segment is 2 octets in the base document.
- **Checks** — core: RFC4271-UPD-40, UPD-42, ASPATH-3, ASPATH-4, ASPATH-5, ASPATH-8, ASPATH-9, ASPATH-10. Supporting: RFC4271-UPD-36, UPD-37, UPD-38, UPD-39, UPD-41, ASPATH-1, ASPATH-2, ASPATH-6, ASPATH-7, ASPATH-11.

## BGP-F-NEXT-HOP

**A speaker sends to an external peer, by default, the address of the interface of the connection as NEXT_HOP; to an internal peer it keeps the NEXT_HOP of an external route and gives the address of the router for a route that it originates.**

- **Sources** — RFC 4271 §4.3, §5.1.3.
- **Level** — mandatory (reason: keyword). RFC4271-NHOP-12 has the strength "must not": "A route originated by a BGP speaker SHALL NOT be advertised to a peer using an address of that peer as NEXT_HOP." (`rfc4271.txt:1531-1532`).
- **Description** — A speaker never advertises a route to a peer with an address of that peer as NEXT_HOP, and never installs a route with itself as next hop.
- **Checks** — core: RFC4271-UPD-45, NHOP-2, NHOP-3, NHOP-4, NHOP-8, NHOP-12, NHOP-13. Supporting: RFC4271-UPD-43, UPD-44, NHOP-1, NHOP-5, NHOP-6, NHOP-7, NHOP-9, NHOP-10, NHOP-11, NHOP-14, NHOP-15, NHOP-16, NHOP-17, NHOP-18.

## BGP-F-LOCAL-PREF

**A speaker includes LOCAL_PREF in every UPDATE message to an internal peer, never in one to an external peer, ignores it from an external peer, and prefers the higher value.**

- **Sources** — RFC 4271 §4.3, §5.1.5, §9.1.1.
- **Level** — mandatory (reason: keyword). RFC4271-LPREF-1 has the strength "must": "LOCAL_PREF is a well-known attribute that SHALL be included in all UPDATE messages that a given BGP speaker sends to other internal peers." (`rfc4271.txt:1590-1592`).
- **Description** — For a route from an internal peer, the degree of preference is its LOCAL_PREF.
- **Checks** — core: RFC4271-LPREF-1, LPREF-3, LPREF-5, LPREF-6, DEC-18. Supporting: RFC4271-UPD-49, UPD-50, UPD-51, ATTR-22, LPREF-2, LPREF-4, DEC-15.

## BGP-F-ATOMIC-AGGREGATE

**A speaker that receives a route with ATOMIC_AGGREGATE, a well-known discretionary attribute of length 0, keeps the attribute when it passes the route on and makes no prefix of the route more specific.**

- **Sources** — RFC 4271 §4.3, §5.1.6, §9.1.4.
- **Level** — mandatory (reason: keyword). RFC4271-ATOMIC-5 has the strength "must not": "A BGP speaker that receives a route with the ATOMIC_AGGREGATE attribute MUST NOT make any NLRI of that route more specific (as defined in 9.1.4) when advertisin…" (`rfc4271.txt:1635-1637`).
- **Description** — A speaker that aggregates routes and loses AS numbers adds ATOMIC_AGGREGATE.
- **Checks** — core: RFC4271-UPD-53, ATOMIC-4, ATOMIC-5. Supporting: RFC4271-UPD-52, ATTR-23, ATOMIC-1, ATOMIC-2, ATOMIC-3, ATOMIC-6, OVL-3, OVL-5.

## BGP-F-OPTIONAL-ATTRIBUTES

**A speaker may use MULTI_EXIT_DISC, an optional non-transitive attribute, to choose among the entry points to a neighboring AS, and may add AGGREGATOR, an optional transitive attribute, to an aggregate.**

- **Sources** — RFC 4271 §4.3, §5.1.4, §5.1.7, §9.1.2.2.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC4271-UPD-48 has "may".
- **Description** — The standards map puts the two optional attributes at level 5.
- **Checks** — core: RFC4271-UPD-48, UPD-57. Supporting: RFC4271-UPD-46, UPD-47, UPD-54, UPD-55, UPD-56, ATTR-21, DEC-46, DEC-47, DEC-48, DEC-49, DEC-50, DEC-51, DEC-52, DEC-53, DEC-54.

## BGP-F-FSM-CONNECTION

**A speaker keeps one Finite State Machine for each peer: from Idle, a start opens the TCP connection in Connect or waits for it in Active, and a complete connection sends the OPEN message.**

- **Sources** — RFC 4271 §8, §8.1, §8.2.1, §8.2.2.
- **Level** — mandatory (reason: keyword). RFC4271-FSMD-1 has the strength "must": "BGP MUST maintain a separate FSM for each configured peer." (`rfc4271.txt:2825`).
- **Description** — In Idle the speaker refuses the connections of the peer; a failed connection attempt leads to Active.
- **Checks** — core: RFC4271-FSMD-1, FSMD-4, IDLE-1, IDLE-3, CONN-9, CONN-12, ACTV-10. Supporting: RFC4271-FSM-1, FSM-2, FSM-3, FSM-4, FSM-5, FSMD-5, FSMD-6, FSMD-7, FSMD-12, ADMEV-1, ADMEV-6, ADMEV-7, TMREV-1, TCPEV-9, TCPEV-10, TCPEV-11, IDLE-2, IDLE-4, IDLE-6, IDLE-9, CONN-1, CONN-2, CONN-4, CONN-10, CONN-14, ACTV-1, ACTV-2, ACTV-4, ACTV-6, ACTV-11, ACTV-12, ACTV-14.

## BGP-F-FSM-OPEN-EXCHANGE

**In OpenSent a speaker waits for the OPEN message of its peer and answers it with a KEEPALIVE message; in OpenConfirm it waits for the KEEPALIVE message of its peer, and then the session is Established.**

- **Sources** — RFC 4271 §8.1.5, §8.2.2.
- **Level** — mandatory (reason: only path). §8.2.2 gives the one sequence of the OpenSent and OpenConfirm states by which a session reaches Established.
- **Description** — The AS number of the OPEN message tells an internal connection from an external one.
- **Checks** — core: RFC4271-OSENT-9, OSENT-11, OCONF-14. Supporting: RFC4271-OSENT-1, OSENT-2, OSENT-7, OSENT-8, OCONF-1, OCONF-2, OCONF-6, OCONF-8, MSGEV-1, MSGEV-2, MSGEV-13.

## BGP-F-FSM-ESTABLISHED

**In Established, and only there, the two speakers exchange UPDATE, KEEPALIVE and NOTIFICATION messages, and each UPDATE message goes to the processing of §9.**

- **Sources** — RFC 4271 §8.2.2, §9.
- **Level** — mandatory (reason: only path). §8.2.2 makes Established the one state in which UPDATE messages carry routes.
- **Description** — An UPDATE message in another state is an error.
- **Checks** — core: RFC4271-ESTAB-1, ESTAB-15, UPDH-1. Supporting: RFC4271-ESTAB-2, ESTAB-7, MSGEV-14, UPDH-2.

## BGP-F-SESSION-STOP-AND-ERRORS

**A speaker that stops a session, or finds an error, sends a NOTIFICATION message with the error, closes the connection, deletes the routes of the peer, and goes to Idle.**

- **Sources** — RFC 4271 §3, §8.1.2, §8.1.5, §8.2.2.
- **Level** — mandatory (reason: keyword). RFC4271-OPTEV-21 has the strength "must": "Without this optional session attribute, the BGP connection assumes that an OPEN message must be sent by a peer prior to the peer sending a NOTIFICATION message…" (`rfc4271.txt:2312-2315`).
- **Description** — Without the optional attribute SendNOTIFICATIONwithoutOPEN, a speaker sends an OPEN message before a NOTIFICATION message.
- **Checks** — core: RFC4271-ESTAB-3, ESTAB-6, ESTAB-13, OSENT-17, OPTEV-21. Supporting: RFC4271-OPS-11, ADMEV-8, OPTEV-20, MSGEV-5, MSGEV-6, MSGEV-11, MSGEV-12, MSGEV-15, CONN-3, CONN-15, CONN-17, CONN-18, ACTV-3, ACTV-15, ACTV-17, ACTV-18, OSENT-3, OSENT-5, OSENT-12, OSENT-16, OCONF-3, OCONF-5, OCONF-9, OCONF-10, OCONF-12, OCONF-15, ESTAB-16, ESTAB-17.

## BGP-F-OPTIONAL-SESSION-ATTRIBUTES

**A speaker may support the optional session attributes and events of the Finite State Machine: automatic start and stop, passive TCP establishment, the damping of peer oscillations, the delay of the OPEN message, and the tracking of the TCP state.**

- **Sources** — RFC 4271 §8, §8.1.1 to §8.1.5, §8.2.1.3, §8.2.2.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC4271-FSM-6 has "may".
- **Description** — A speaker that can set an optional attribute to TRUE supports the actions that go with it.
- **Checks** — core: RFC4271-FSM-6, OPTEV-16. Supporting: RFC4271-FSM-7, OPTEV-1, OPTEV-2, OPTEV-3, OPTEV-4, OPTEV-5, OPTEV-6, OPTEV-7, OPTEV-8, OPTEV-9, OPTEV-10, OPTEV-11, OPTEV-12, OPTEV-13, OPTEV-14, OPTEV-15, OPTEV-17, OPTEV-18, OPTEV-19, OPTEV-24, ADMEV-2, ADMEV-3, ADMEV-4, ADMEV-5, ADMEV-9, ADMEV-10, ADMEV-11, ADMEV-12, ADMEV-13, ADMEV-14, ADMEV-15, ADMEV-16, ADMEV-17, ADMEV-18, ADMEV-19, ADMEV-20, TMREV-4, TMREV-5, TMREV-6, TMREV-7, TMREV-8, TMREV-9, TCPEV-1, TCPEV-4, TCPEV-5, TCPEV-8, MSGEV-3, MSGEV-4, FSMD-15, FSMD-16, FSMD-17, FSMD-18, FSMD-19, FSMD-20, FSMD-21, IDLE-5, IDLE-7, IDLE-8, CONN-5, CONN-6, CONN-7, CONN-8, CONN-11, CONN-13, CONN-16, ACTV-5, ACTV-7, ACTV-8, ACTV-9, ACTV-13, ACTV-16, OSENT-4, OCONF-4, ESTAB-4, ESTAB-5.

## BGP-F-COLLISION

**When two connections between the same two speakers collide, the speaker keeps the connection that the speaker with the higher BGP Identifier opened, and closes the other with a Cease NOTIFICATION message.**

- **Sources** — RFC 4271 §6.8, §8.2.1.2, §8.2.2.
- **Level** — mandatory (reason: keyword). RFC4271-COLL-1 has the strength "must": "In the event of connection collision, one of the connections MUST be closed." (`rfc4271.txt:1944-1945`).
- **Description** — A collision with an Established connection closes the new connection, unless configuration allows otherwise.
- **Checks** — core: RFC4271-COLL-1, COLL-3, COLL-4, COLL-8, COLL-9, COLL-10. Supporting: RFC4271-COLL-2, COLL-5, COLL-6, COLL-7, COLL-11, COLL-12, OSENT-6, OSENT-13, OSENT-14, OSENT-15, OCONF-7, OCONF-11, OCONF-13, ESTAB-9, ESTAB-10, ESTAB-11, ESTAB-12, FSMD-13, FSMD-14, MSGEV-7, MSGEV-8, MSGEV-9, MSGEV-10, OPTEV-22, OPTEV-23.

## BGP-F-RIB-AND-UPDATE-HANDLING

**A speaker keeps the routes of each peer in its Adj-RIB-In: a withdrawal removes a route, a new route with the same prefix replaces the stored one, and each change runs the Decision Process; a closed connection removes the routes of the peer.**

- **Sources** — RFC 4271 §3.1, §3.2, §9, §9.1, §9.1.1.
- **Level** — mandatory (reason: keyword). RFC4271-UPDH-7 has the strength "must": "If the UPDATE message contains a non-empty WITHDRAWN ROUTES field, the previously advertised routes, whose destinations (expressed as IP prefixes) are contained…" (`rfc4271.txt:4180-4183`).
- **Description** — A speaker sends incremental updates and no periodic refresh of the routes.
- **Checks** — core: RFC4271-OPS-8, OPS-19, UPDH-7, UPDH-8, UPDH-9, UPDH-10, UPDH-11, DEC-25. Supporting: RFC4271-OPS-7, OPS-9, OPS-15, OPS-21, OPS-22, OPS-24, OPS-25, DEC-1, DEC-2, DEC-3, DEC-4, DEC-5, DEC-6, DEC-7, DEC-8, DEC-9, DEC-10, DEC-11, DEC-12, DEC-13, DEC-14, DEC-16, DEC-17, DEC-19, DEC-20, DEC-26, DEC-27.

## BGP-F-DECISION-PROCESS

**A speaker chooses for each destination the route with the highest degree of preference, leaves out the routes with an unresolvable NEXT_HOP or with its own AS in the AS_PATH, and breaks a tie by the steps of §9.1.2.2 in their order.**

- **Sources** — RFC 4271 §3.2, §9.1.2, §9.1.2.1, §9.1.2.2, §9.3.
- **Level** — mandatory (reason: keyword). RFC4271-OPS-23 has the strength "must": "the routes that will be used by the local BGP speaker. The next hop for each of these routes MUST be resolvable via the local BGP speaker's Routing Table." (`rfc4271.txt:544-546`).
- **Description** — The tie-breaking steps prefer the shorter AS_PATH, the lower ORIGIN, an external route, the lower interior cost, the lower BGP Identifier and the lower peer address.
- **Checks** — core: RFC4271-OPS-23, DEC-21, DEC-22, DEC-24, DEC-42, DEC-44, DEC-45, DEC-55, DEC-58, DEC-59. Supporting: RFC4271-OPS-26, OPS-27, DEC-23, DEC-28, DEC-29, DEC-30, DEC-31, DEC-32, DEC-33, DEC-34, DEC-35, DEC-36, DEC-37, DEC-38, DEC-39, DEC-40, DEC-41, DEC-43, DEC-56, DEC-57, SELC-1, SELC-2, SELC-3.

## BGP-F-ROUTE-DISSEMINATION

**A speaker advertises its selected routes, and withdraws the routes that it no longer selects, to its peers by policy, but never passes a route from an internal peer to another internal peer.**

- **Sources** — RFC 4271 §3, §9.1.3, §9.2, §9.2.2.1, §9.4.
- **Level** — mandatory (reason: keyword). RFC4271-DEC-64 has the strength "must not": "A route SHALL NOT be installed in the Adj-Rib-Out unless the destination, and NEXT_HOP described by this route, may be forwarded appropriately by the Routing Ta…" (`rfc4271.txt:4590-4591`).
- **Description** — A speaker advertises only the routes that it uses itself, and does not send an UPDATE message again that repeats the earlier one.
- **Checks** — core: RFC4271-OPS-2, DEC-64, DEC-65, USEND-2, USEND-3, USEND-4, USEND-6. Supporting: RFC4271-OPS-12, DEC-60, DEC-61, DEC-62, DEC-63, DEC-66, DEC-67, USEND-1, USEND-5, USEND-7, USEND-8, ORIGR-1, ORIGR-2, ORIGR-3, ORIGR-4, RED-1, RED-2, RED-3.

## BGP-F-OVERLAPPING-ROUTES

**A speaker that accepts a less specific and a more specific route installs both or their aggregate, and does not de-aggregate a route.**

- **Sources** — RFC 4271 §3, §9.1.4.
- **Level** — mandatory (reason: keyword). RFC4271-OVL-1 has the strength "must": "If a BGP speaker receives overlapping routes, the Decision Process MUST consider both routes based on the configured acceptance policy." (`rfc4271.txt:4643-4644`).
- **Description** — BGP-4 advertises a set of destinations as an IP prefix, with no network class.
- **Checks** — core: RFC4271-OVL-1, OVL-2, OVL-4. Supporting: RFC4271-OPS-3.

## BGP-F-MULTIPROTOCOL-ATTRIBUTES

**A speaker advertises the routes of another address family in MP_REACH_NLRI, with the AFI, the SAFI and the next hop of that family, and withdraws them in MP_UNREACH_NLRI, two optional non-transitive attributes.**

- **Sources** — RFC 4760 §1, §3 to §7.
- **Level** — mandatory (reason: keyword). RFC4760-MPREACH-13 has the strength "must": "A 1 octet field that MUST be set to 0, and SHOULD be ignored" (`rfc4760.txt:201`).
- **Description** — An UPDATE message with MP_REACH_NLRI alone carries ORIGIN and AS_PATH, LOCAL_PREF toward an internal peer, and no NEXT_HOP.
- **Checks** — core: RFC4760-MPREACH-1, MPREACH-5, MPREACH-13, MPREACH-17, MPREACH-19, MPREACH-20, MPREACH-21, MPUNR-1, MPUNR-3. Supporting: RFC4760-MPINTRO-1, MPINTRO-2, MPINTRO-3, MPINTRO-4, MPINTRO-5, MPINTRO-6, MPREACH-2, MPREACH-3, MPREACH-4, MPREACH-6, MPREACH-7, MPREACH-8, MPREACH-9, MPREACH-10, MPREACH-11, MPREACH-12, MPREACH-14, MPREACH-15, MPREACH-16, MPREACH-18, MPREACH-22, MPREACH-23, MPREACH-24, MPUNR-2, MPUNR-4, MPUNR-5, MPUNR-6, MPUNR-7, MPUNR-8, MPUNR-9, MPUNR-10, MPUNR-11, NLRI-1, NLRI-2, NLRI-3, NLRI-4, NLRI-5, NLRI-6, SAFI-1, SAFI-2, SAFI-3, SAFI-4, MPERR-1, MPERR-2, MPERR-3, MPERR-4.

## BGP-F-MULTIPROTOCOL-CAPABILITY

**A speaker that uses the multiprotocol extensions advertises the Multiprotocol Extensions capability, code 1, with each AFI and SAFI that it supports, and exchanges the routes of an AFI and SAFI only when both speakers advertised it.**

- **Sources** — RFC 4760 §8.
- **Level** — mandatory (reason: keyword). RFC4760-MPCAP-9 has the strength "must": "To have a bi-directional exchange of routing information for a particular <AFI, SAFI> between a pair of BGP speakers, each such speaker MUST advertise to the ot…" (`rfc4760.txt:461-465`).
- **Description** — The Capability Value holds the AFI in 2 octets, a Reserved octet of zero, and the SAFI.
- **Checks** — core: RFC4760-MPCAP-1, MPCAP-2, MPCAP-4, MPCAP-9. Supporting: RFC4760-MPCAP-3, MPCAP-5, MPCAP-6, MPCAP-7, MPCAP-8.

## BGP-F-CAPABILITIES

**A speaker that supports capabilities advertisement lists its capabilities in one Capabilities Optional Parameter, type 2, of its OPEN message, and ignores a capability that it does not know.**

- **Sources** — RFC 5492 §3 to §5.
- **Level** — mandatory (reason: keyword). RFC5492-CAPOV-14 has the strength "must": "If a BGP speaker receives from its peer a capability that it does not itself support or recognize, it MUST ignore that capability. In" (`rfc5492.txt:132-133`).
- **Description** — A speaker uses a capability only when both peers advertised it.
- **Checks** — core: RFC5492-CAPOV-3, CAPOV-14, CAPPAR-1, CAPPAR-3, CAPPAR-8, CAPPAR-12. Supporting: RFC5492-CAPOV-1, CAPOV-2, CAPOV-4, CAPOV-5, CAPOV-6, CAPOV-7, CAPOV-8, CAPOV-9, CAPOV-10, CAPOV-11, CAPOV-12, CAPOV-13, CAPOV-15, CAPPAR-2, CAPPAR-4, CAPPAR-5, CAPPAR-6, CAPPAR-7, CAPPAR-9, CAPPAR-10, CAPPAR-11, CAPPAR-13, CAPPAR-14, CAPPAR-15, CAPERR-1, CAPERR-2, CAPERR-3, CAPERR-4, CAPERR-5, CAPERR-6.

## BGP-F-FOUR-OCTET-AS

**A speaker that supports four-octet AS numbers advertises the capability, code 65, with its AS number, encodes the AS numbers in four octets toward a peer with the capability, and uses AS_TRANS and AS4_PATH toward a peer without it.**

- **Sources** — RFC 6793 §3, §4.
- **Level** — mandatory (reason: keyword). RFC6793-AS4NEW-1 has the strength "must": "A BGP speaker that supports four-octet AS numbers SHALL advertise this to its peers using BGP Capabilities Advertisements." (`rfc6793.txt:183-184`).
- **Description** — A two-octet AS number maps to a four-octet one with the two high-order octets zero.
- **Checks** — core: RFC6793-AS4NEW-1, AS4NEW-2, AS4NEW-4, AS4NEW-5, AS4OLD-3, AS4OLD-4. Supporting: RFC6793-AS4EXT-1, AS4EXT-2, AS4EXT-3, AS4EXT-4, AS4EXT-5, AS4EXT-6, AS4EXT-7, AS4EXT-8, AS4EXT-9, AS4EXT-10, AS4EXT-11, AS4EXT-12, AS4EXT-13, AS4EXT-14, AS4EXT-15, AS4NEW-3, AS4NEW-6, AS4NEW-7, AS4OLD-1, AS4OLD-2, AS4OLD-5, AS4OLD-6, AS4OLD-7, AS4OLD-8, AS4OLD-9, AS4OLD-10, AS4OLD-11, AS4OLD-12, AS4OLD-13, AS4OLD-14, AS4OLD-15, AS4OLD-16, AS4OLD-17, AS4OLD-18.

## BGP-F-DEFAULT-EBGP-POLICY

**Without an explicit policy, a speaker uses no route of an external peer in its Decision Process and advertises no route to an external peer.**

- **Sources** — RFC 8212 §3.
- **Level** — mandatory (reason: keyword). RFC8212-EBGP-2 has the strength "must not": "Routes contained in an Adj-RIB-In associated with an EBGP peer SHALL NOT be considered eligible in the Decision Process if no explicit Import Policy has been ap…" (`rfc8212.txt:156-158`).
- **Description** — A speaker may offer a configuration option that deviates from this default.
- **Checks** — core: RFC8212-EBGP-2, EBGP-3. Supporting: RFC8212-EBGP-1.

## Coverage of the catalog entries

Every one of the 664 entries of the five catalogs is in exactly one feature above, as core or as supporting: 521 of RFC 4271, 64 of RFC 4760, 36 of RFC 5492, 40 of RFC 6793, 3 of RFC 8212.
