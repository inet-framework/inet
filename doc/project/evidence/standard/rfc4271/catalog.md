# RFC 4271 (A Border Gateway Protocol 4, BGP-4) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC4271-*` · **Stands on:** [bgp/standards.md](../../protocol/bgp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 4271, of January 2006, Draft Standard: the base document of BGP-4. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc4271.txt`](../../../../../../standards/RFC/rfc4271.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc4271.txt>.

The family of documents and the in-scope set are in [`bgp/standards.md`](../../protocol/bgp/standards.md). The features these statements build are in [`bgp/features.md`](../../protocol/bgp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`bgp/coverage.md`](../../model/bgp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc4271.txt:690-693` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §3 (the summary of operation), §4.1 to §4.4 (the header, OPEN, UPDATE and KEEPALIVE messages), §5 with §5.1.1 to §5.1.3, §5.1.5 and §5.1.6 (the path attributes, ORIGIN, AS_PATH, NEXT_HOP, LOCAL_PREF and ATOMIC_AGGREGATE), §6.8 (connection collision detection), §8 (the Finite State Machine), and §9 except §9.2.1 and §9.2.2.2 (UPDATE message handling, the Decision Process and the Update-Send Process). Six agents drafted the entries in six line ranges, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC4271-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure, and an event paragraph of a state of the Finite State Machine, is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of a message on the TCP connection, the presence, absence or order of a message, or a connection that opens or closes), `end-to-end` (what a speaker accepts, installs, selects or ignores, seen in what it advertises afterwards or in its routing table), `error-signal` (a NOTIFICATION message, or a connection that a speaker closes because of an error), `internal` (state inside a speaker: a state of the Finite State Machine, a timer, a counter, a RIB, a session attribute), `encoding` (the exact bit layout, sizes, byte order).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC4271-OPS-1](#rfc4271-ops-1) | BGP speakers exchange network reachability information with each other. |
| [RFC4271-OPS-2](#rfc4271-ops-2) | A BGP speaker advertises to its peers only the routes that it uses itself. |
| [RFC4271-OPS-3](#rfc4271-ops-3) | BGP-4 supports advertising a set of destinations as an IP prefix and has no network class. |
| [RFC4271-OPS-4](#rfc4271-ops-4) | BGP uses TCP as its transport protocol. |
| [RFC4271-OPS-5](#rfc4271-ops-5) | A BGP speaker listens on TCP port 179. |
| [RFC4271-OPS-6](#rfc4271-ops-6) | Two systems form a TCP connection and exchange messages to open and confirm the connection parameters. |
| [RFC4271-OPS-7](#rfc4271-ops-7) | The initial data flow is the part of the routing table that the export policy allows. |
| [RFC4271-OPS-8](#rfc4271-ops-8) | A BGP speaker sends incremental updates when its routing tables change, and does not refresh the table periodically. |
| [RFC4271-OPS-9](#rfc4271-ops-9) | A BGP speaker keeps the routes that its peers advertised, or uses Route Refresh, so that policy changes work without a connection reset. |
| [RFC4271-OPS-10](#rfc4271-ops-10) | KEEPALIVE messages can be sent periodically to show that the connection is live. |
| [RFC4271-OPS-11](#rfc4271-ops-11) | A BGP speaker sends a NOTIFICATION message and closes the connection when it finds an error. |
| [RFC4271-OPS-12](#rfc4271-ops-12) | A consistent view of external routes inside an AS needs all BGP speakers of the AS to keep IBGP with each other. |
| [RFC4271-OPS-13](#rfc4271-ops-13) | A route pairs a set of destinations with path attributes; the destinations are one prefix in the NLRI and the path is in the path attributes of the same UPDATE message. |
| [RFC4271-OPS-14](#rfc4271-ops-14) | Routes are advertised in UPDATE messages, and one UPDATE message can carry several prefixes that share path attributes. |
| [RFC4271-OPS-15](#rfc4271-ops-15) | Routes are stored in the Adj-RIBs-In, the Loc-RIB and the Adj-RIBs-Out. |
| [RFC4271-OPS-16](#rfc4271-ops-16) | A BGP speaker may add to or change the path attributes of a received route before it advertises the route. |
| [RFC4271-OPS-17](#rfc4271-ops-17) | A BGP speaker can withdraw a route by advertising its prefix in the Withdrawn Routes field of an UPDATE message. |
| [RFC4271-OPS-18](#rfc4271-ops-18) | A BGP speaker can withdraw a route by advertising a replacement route with the same NLRI. |
| [RFC4271-OPS-19](#rfc4271-ops-19) | Closing the BGP connection removes all routes that the two speakers advertised to each other. |
| [RFC4271-OPS-20](#rfc4271-ops-20) | A BGP speaker changes the attributes of a route by advertising a replacement route with the same prefix. |
| [RFC4271-OPS-21](#rfc4271-ops-21) | The Adj-RIBs-In stores routing information that inbound UPDATE messages carried, as input to the Decision Process. |
| [RFC4271-OPS-22](#rfc4271-ops-22) | The Loc-RIB holds the routes that the Decision Process selected from the Adj-RIBs-In by local policy. |
| [RFC4271-OPS-23](#rfc4271-ops-23) | The next hop of each route in the Loc-RIB is resolvable through the Routing Table of the local BGP speaker. |
| [RFC4271-OPS-24](#rfc4271-ops-24) | The Adj-RIBs-Out stores the information that the speaker selected to advertise to its peers. |
| [RFC4271-OPS-25](#rfc4271-ops-25) | An implementation does not need three separate copies of the routing information. |
| [RFC4271-OPS-26](#rfc4271-ops-26) | Whether a BGP route enters the Routing Table, and whether it overrides a route from another source, is a local policy decision. |
| [RFC4271-OPS-27](#rfc4271-ops-27) | The Routing Table resolves the next-hop addresses of BGP updates. |
| [RFC4271-HDR-1](#rfc4271-hdr-1) | A BGP speaker processes a message only after it receives the whole message. |
| [RFC4271-HDR-2](#rfc4271-hdr-2) | All implementations support a maximum message size of 4096 octets. |
| [RFC4271-HDR-3](#rfc4271-hdr-3) | The smallest message is a BGP header without data, 19 octets long. |
| [RFC4271-HDR-4](#rfc4271-hdr-4) | All multi-octet fields use network byte order. |
| [RFC4271-HDR-5](#rfc4271-hdr-5) | Each message has a fixed-size header, with an optional data portion that depends on the message type. |
| [RFC4271-HDR-6](#rfc4271-hdr-6) | The Marker field is 16 octets wide, is the first field of the header, and is all ones. |
| [RFC4271-HDR-7](#rfc4271-hdr-7) | The Length field is a 2-octet unsigned integer that gives the total message length, header included. |
| [RFC4271-HDR-8](#rfc4271-hdr-8) | The value of the Length field is at least 19 and at most 4096. |
| [RFC4271-HDR-9](#rfc4271-hdr-9) | The Length field can have a tighter range that depends on the message type. |
| [RFC4271-HDR-10](#rfc4271-hdr-10) | A message has no padding after its data. |
| [RFC4271-HDR-11](#rfc4271-hdr-11) | The Length field has the smallest value that the content of the message needs. |
| [RFC4271-HDR-12](#rfc4271-hdr-12) | The Type field is a 1-octet unsigned integer that gives the message type code, after the Length field. |
| [RFC4271-HDR-13](#rfc4271-hdr-13) | Type code 1 means OPEN. |
| [RFC4271-HDR-14](#rfc4271-hdr-14) | Type code 2 means UPDATE. |
| [RFC4271-HDR-15](#rfc4271-hdr-15) | Type code 3 means NOTIFICATION. |
| [RFC4271-HDR-16](#rfc4271-hdr-16) | Type code 4 means KEEPALIVE. |
| [RFC4271-OPEN-1](#rfc4271-open-1) | The first message that each side sends after the TCP connection opens is an OPEN message. |
| [RFC4271-OPEN-2](#rfc4271-open-2) | The speaker sends back a KEEPALIVE message to confirm an acceptable OPEN message. |
| [RFC4271-OPEN-3](#rfc4271-open-3) | The Version field is 1 octet and its value is 4. |
| [RFC4271-OPEN-4](#rfc4271-open-4) | The My Autonomous System field is 2 octets and holds the AS number of the sender. |
| [RFC4271-OPEN-5](#rfc4271-open-5) | The Hold Time field is 2 octets and holds the number of seconds that the sender proposes for the Hold Timer. |
| [RFC4271-OPEN-6](#rfc4271-open-6) | On receipt of an OPEN message, the BGP speaker sets its Hold Timer to the smaller of its configured Hold Time and the received Hold Time. |
| [RFC4271-OPEN-7](#rfc4271-open-7) | The Hold Time is zero or at least three seconds. |
| [RFC4271-OPEN-8](#rfc4271-open-8) | An implementation may reject a connection because of the Hold Time. |
| [RFC4271-OPEN-9](#rfc4271-open-9) | The calculated Hold Time is the maximum number of seconds between successive KEEPALIVE or UPDATE messages from the sender. |
| [RFC4271-OPEN-10](#rfc4271-open-10) | The BGP Identifier field is 4 octets and holds the BGP Identifier of the sender. |
| [RFC4271-OPEN-11](#rfc4271-open-11) | A BGP speaker sets its BGP Identifier to an IP address that is assigned to it. |
| [RFC4271-OPEN-12](#rfc4271-open-12) | The BGP Identifier is set at startup and is the same for every local interface and BGP peer. |
| [RFC4271-OPEN-13](#rfc4271-open-13) | The Optional Parameters Length field is 1 octet and holds the total length of the Optional Parameters field in octets. |
| [RFC4271-OPEN-14](#rfc4271-open-14) | A value of zero in the Optional Parameters Length field means that no Optional Parameters are present. |
| [RFC4271-OPEN-15](#rfc4271-open-15) | The Optional Parameters field is a list of parameters, each encoded as Parameter Type, Parameter Length and Parameter Value. |
| [RFC4271-OPEN-16](#rfc4271-open-16) | The Parameter Type is a one-octet field that identifies the parameter. |
| [RFC4271-OPEN-17](#rfc4271-open-17) | The Parameter Length is a one-octet field that holds the length of the Parameter Value in octets. |
| [RFC4271-OPEN-18](#rfc4271-open-18) | The Parameter Value has variable length and depends on the Parameter Type. |
| [RFC4271-OPEN-19](#rfc4271-open-19) | The minimum length of an OPEN message is 29 octets, header included. |
| [RFC4271-UPD-1](#rfc4271-upd-1) | UPDATE messages transfer routing information between BGP peers. |
| [RFC4271-UPD-2](#rfc4271-upd-2) | An UPDATE message advertises feasible routes that share path attributes, or withdraws unfeasible routes. |
| [RFC4271-UPD-3](#rfc4271-upd-3) | An UPDATE message can advertise a feasible route and withdraw unfeasible routes at the same time. |
| [RFC4271-UPD-4](#rfc4271-upd-4) | An UPDATE message always has the BGP header, and some of the other fields can be absent. |
| [RFC4271-UPD-5](#rfc4271-upd-5) | The Withdrawn Routes Length field is 2 octets and holds the length of the Withdrawn Routes field in octets. |
| [RFC4271-UPD-6](#rfc4271-upd-6) | The value of the Withdrawn Routes Length field lets a receiver find the length of the NLRI field. |
| [RFC4271-UPD-7](#rfc4271-upd-7) | A Withdrawn Routes Length of zero means that no routes are withdrawn and the Withdrawn Routes field is absent. |
| [RFC4271-UPD-8](#rfc4271-upd-8) | The Withdrawn Routes field is a variable-length list of prefixes, each encoded as a length and a prefix. |
| [RFC4271-UPD-9](#rfc4271-upd-9) | The Length of a withdrawn prefix is 1 octet and gives the prefix length in bits; zero means all addresses with a prefix of zero octets. |
| [RFC4271-UPD-10](#rfc4271-upd-10) | The Prefix of a withdrawn prefix holds the prefix and the fewest trailing bits that end the field on an octet boundary. |
| [RFC4271-UPD-11](#rfc4271-upd-11) | The value of the trailing bits of a withdrawn prefix is irrelevant. |
| [RFC4271-UPD-12](#rfc4271-upd-12) | The Total Path Attribute Length field is 2 octets and holds the length of the Path Attributes field in octets. |
| [RFC4271-UPD-13](#rfc4271-upd-13) | The value of the Total Path Attribute Length field lets a receiver find the length of the NLRI field. |
| [RFC4271-UPD-14](#rfc4271-upd-14) | A Total Path Attribute Length of zero means that neither the NLRI nor the Path Attributes are present. |
| [RFC4271-UPD-15](#rfc4271-upd-15) | Every UPDATE message has a Path Attributes field, except one that carries only withdrawn routes. |
| [RFC4271-UPD-16](#rfc4271-upd-16) | Each path attribute is a triple of attribute type, attribute length and attribute value. |
| [RFC4271-UPD-17](#rfc4271-upd-17) | The Attribute Type is two octets: the Attribute Flags octet and then the Attribute Type Code octet. |
| [RFC4271-UPD-18](#rfc4271-upd-18) | The high-order bit of the Attribute Flags octet is the Optional bit: 1 means optional and 0 means well-known. |
| [RFC4271-UPD-19](#rfc4271-upd-19) | The second bit of the Attribute Flags octet is the Transitive bit: 1 means transitive and 0 means non-transitive for an optional attribute. |
| [RFC4271-UPD-20](#rfc4271-upd-20) | The Transitive bit is 1 for well-known attributes. |
| [RFC4271-UPD-21](#rfc4271-upd-21) | The third bit of the Attribute Flags octet is the Partial bit: 1 means partial and 0 means complete for an optional transitive attribute. |
| [RFC4271-UPD-22](#rfc4271-upd-22) | The Partial bit is 0 for well-known attributes and for optional non-transitive attributes. |
| [RFC4271-UPD-23](#rfc4271-upd-23) | The fourth bit of the Attribute Flags octet is the Extended Length bit: 0 means a one-octet Attribute Length and 1 means two octets. |
| [RFC4271-UPD-24](#rfc4271-upd-24) | A sender sets the four low-order bits of the Attribute Flags octet to zero. |
| [RFC4271-UPD-25](#rfc4271-upd-25) | A receiver ignores the four low-order bits of the Attribute Flags octet. |
| [RFC4271-UPD-26](#rfc4271-upd-26) | The Attribute Type Code octet holds the attribute type code. |
| [RFC4271-UPD-27](#rfc4271-upd-27) | With the Extended Length bit at 0, the third octet of the path attribute holds the length of the attribute data. |
| [RFC4271-UPD-28](#rfc4271-upd-28) | With the Extended Length bit at 1, the third and fourth octets hold the length of the attribute data. |
| [RFC4271-UPD-29](#rfc4271-upd-29) | The remaining octets of a path attribute are the attribute value, read by the flags and the type code. |
| [RFC4271-UPD-30](#rfc4271-upd-30) | ORIGIN has type code 1. |
| [RFC4271-UPD-31](#rfc4271-upd-31) | ORIGIN is a well-known mandatory attribute that defines the origin of the path information. |
| [RFC4271-UPD-32](#rfc4271-upd-32) | The ORIGIN data octet holds 0, 1 or 2. |
| [RFC4271-UPD-33](#rfc4271-upd-33) | ORIGIN value 0 means IGP: the NLRI is interior to the originating AS. |
| [RFC4271-UPD-34](#rfc4271-upd-34) | ORIGIN value 1 means EGP: the NLRI was learned through the EGP protocol. |
| [RFC4271-UPD-35](#rfc4271-upd-35) | ORIGIN value 2 means INCOMPLETE: the NLRI was learned by some other means. |
| [RFC4271-UPD-36](#rfc4271-upd-36) | AS_PATH has type code 2. |
| [RFC4271-UPD-37](#rfc4271-upd-37) | AS_PATH is a well-known mandatory attribute made of a sequence of AS path segments, each a path segment type, length and value. |
| [RFC4271-UPD-38](#rfc4271-upd-38) | The path segment type is a 1-octet field. |
| [RFC4271-UPD-39](#rfc4271-upd-39) | Path segment type 1 means AS_SET, an unordered set of the ASes that the route traversed. |
| [RFC4271-UPD-40](#rfc4271-upd-40) | Path segment type 2 means AS_SEQUENCE, an ordered set of the ASes that the route traversed. |
| [RFC4271-UPD-41](#rfc4271-upd-41) | The path segment length is 1 octet and counts ASes, not octets. |
| [RFC4271-UPD-42](#rfc4271-upd-42) | The path segment value holds one or more AS numbers, each of 2 octets. |
| [RFC4271-UPD-43](#rfc4271-upd-43) | NEXT_HOP has type code 3. |
| [RFC4271-UPD-44](#rfc4271-upd-44) | NEXT_HOP is a well-known mandatory attribute. |
| [RFC4271-UPD-45](#rfc4271-upd-45) | NEXT_HOP holds the unicast IP address of the router to use as next hop to the NLRI destinations. |
| [RFC4271-UPD-46](#rfc4271-upd-46) | MULTI_EXIT_DISC has type code 4. |
| [RFC4271-UPD-47](#rfc4271-upd-47) | MULTI_EXIT_DISC is an optional non-transitive attribute with a four-octet unsigned integer value. |
| [RFC4271-UPD-48](#rfc4271-upd-48) | A BGP speaker may use the MULTI_EXIT_DISC value in the Decision Process to choose among entry points to a neighboring AS. |
| [RFC4271-UPD-49](#rfc4271-upd-49) | LOCAL_PREF has type code 5. |
| [RFC4271-UPD-50](#rfc4271-upd-50) | LOCAL_PREF is a well-known attribute with a four-octet unsigned integer value. |
| [RFC4271-UPD-51](#rfc4271-upd-51) | A BGP speaker uses LOCAL_PREF to tell its internal peers how much it prefers a route. |
| [RFC4271-UPD-52](#rfc4271-upd-52) | ATOMIC_AGGREGATE has type code 6. |
| [RFC4271-UPD-53](#rfc4271-upd-53) | ATOMIC_AGGREGATE is a well-known discretionary attribute of length 0. |
| [RFC4271-UPD-54](#rfc4271-upd-54) | AGGREGATOR has type code 7. |
| [RFC4271-UPD-55](#rfc4271-upd-55) | AGGREGATOR is an optional transitive attribute of length 6. |
| [RFC4271-UPD-56](#rfc4271-upd-56) | AGGREGATOR holds the last AS number that formed the aggregate in 2 octets, then the IP address of the speaker in 4 octets. |
| [RFC4271-UPD-57](#rfc4271-upd-57) | The AGGREGATOR address is the same as the BGP Identifier of the speaker. |
| [RFC4271-UPD-58](#rfc4271-upd-58) | The NLRI field is a variable-length list of IP address prefixes. |
| [RFC4271-UPD-59](#rfc4271-upd-59) | The length of the NLRI field is not encoded; it is the UPDATE message Length minus 23 minus the Total Path Attribute Length minus the Withdrawn Routes Length. |
| [RFC4271-UPD-60](#rfc4271-upd-60) | The NLRI is a list of one or more tuples of length and prefix. |
| [RFC4271-UPD-61](#rfc4271-upd-61) | The Length of an NLRI prefix is 1 octet and gives the prefix length in bits; zero means all addresses with a prefix of zero octets. |
| [RFC4271-UPD-62](#rfc4271-upd-62) | The Prefix of an NLRI prefix holds the prefix and enough trailing bits to end the field on an octet boundary. |
| [RFC4271-UPD-63](#rfc4271-upd-63) | The value of the trailing bits of an NLRI prefix is irrelevant. |
| [RFC4271-UPD-64](#rfc4271-upd-64) | The minimum length of an UPDATE message is 23 octets. |
| [RFC4271-UPD-65](#rfc4271-upd-65) | An UPDATE message advertises at most one set of path attributes, for several destinations that share them. |
| [RFC4271-UPD-66](#rfc4271-upd-66) | All path attributes of an UPDATE message apply to all destinations in its NLRI field. |
| [RFC4271-UPD-67](#rfc4271-upd-67) | An UPDATE message can list several routes to withdraw, each identified by its prefix for that connection. |
| [RFC4271-UPD-68](#rfc4271-upd-68) | An UPDATE message that only withdraws routes has no path attributes and no NLRI. |
| [RFC4271-UPD-69](#rfc4271-upd-69) | An UPDATE message that only advertises a route need not have a Withdrawn Routes field. |
| [RFC4271-UPD-70](#rfc4271-upd-70) | An UPDATE message does not hold the same prefix in the Withdrawn Routes and in the NLRI. |
| [RFC4271-UPD-71](#rfc4271-upd-71) | A BGP speaker can process an UPDATE message that holds the same prefix in both fields. |
| [RFC4271-UPD-72](#rfc4271-upd-72) | A BGP speaker treats such an UPDATE message as if the Withdrawn Routes did not hold the prefix. |
| [RFC4271-KA-1](#rfc4271-ka-1) | BGP uses KEEPALIVE messages and not TCP keepalive, and sends them often enough that the Hold Timer does not expire. |
| [RFC4271-KA-2](#rfc4271-ka-2) | A reasonable maximum time between KEEPALIVE messages is one third of the Hold Time. |
| [RFC4271-KA-3](#rfc4271-ka-3) | A BGP speaker sends KEEPALIVE messages at most once per second. |
| [RFC4271-KA-4](#rfc4271-ka-4) | An implementation may adjust the KEEPALIVE rate as a function of the Hold Time. |
| [RFC4271-KA-5](#rfc4271-ka-5) | A BGP speaker sends no periodic KEEPALIVE messages when the negotiated Hold Time is zero. |
| [RFC4271-KA-6](#rfc4271-ka-6) | A KEEPALIVE message has only the message header and a length of 19 octets. |
| [RFC4271-ATTR-1](#rfc4271-attr-1) | A BGP implementation recognizes all well-known attributes. |
| [RFC4271-ATTR-2](#rfc4271-attr-2) | A BGP speaker includes each mandatory well-known attribute in every UPDATE message that contains NLRI. |
| [RFC4271-ATTR-3](#rfc4271-attr-3) | A discretionary well-known attribute may be present or absent in a particular UPDATE message. |
| [RFC4271-ATTR-4](#rfc4271-attr-4) | A BGP peer that updated a well-known attribute passes the attribute on in every UPDATE message it sends. |
| [RFC4271-ATTR-5](#rfc4271-attr-5) | A path may contain optional attributes. |
| [RFC4271-ATTR-6](#rfc4271-attr-6) | The Transitive bit decides the handling of an unrecognized optional attribute. |
| [RFC4271-ATTR-7](#rfc4271-attr-7) | A BGP speaker accepts a path with an unrecognized transitive optional attribute. |
| [RFC4271-ATTR-8](#rfc4271-attr-8) | A BGP speaker passes an accepted unrecognized transitive optional attribute on with the Partial bit set to 1. |
| [RFC4271-ATTR-9](#rfc4271-attr-9) | A BGP speaker does not set the Partial bit back to 0 on a recognized transitive optional attribute. |
| [RFC4271-ATTR-10](#rfc4271-attr-10) | A BGP speaker ignores an unrecognized non-transitive optional attribute and does not pass it on. |
| [RFC4271-ATTR-11](#rfc4271-attr-11) | The originator or any other BGP speaker in the path may attach a new transitive optional attribute. |
| [RFC4271-ATTR-12](#rfc4271-attr-12) | A new transitive optional attribute that the originator did not attach carries the Partial bit set to 1. |
| [RFC4271-ATTR-13](#rfc4271-attr-13) | The rules to attach a new non-transitive optional attribute depend on the attribute. |
| [RFC4271-ATTR-14](#rfc4271-attr-14) | A BGP speaker in the path may update any optional attribute, transitive or non-transitive, if appropriate. |
| [RFC4271-ATTR-15](#rfc4271-attr-15) | The sender of an UPDATE message orders the path attributes in ascending order of attribute type. |
| [RFC4271-ATTR-16](#rfc4271-attr-16) | The receiver of an UPDATE message handles path attributes that are out of order. |
| [RFC4271-ATTR-17](#rfc4271-attr-17) | The same attribute type appears at most once in the Path Attributes field of an UPDATE message. |
| [RFC4271-ATTR-18](#rfc4271-attr-18) | A mandatory attribute is present in both IBGP and EBGP exchanges when the UPDATE message contains NLRI. |
| [RFC4271-ATTR-19](#rfc4271-attr-19) | An optional attribute may be purely discretionary, discretionary, required or disallowed, depending on the context. |
| [RFC4271-ATTR-20](#rfc4271-attr-20) | ORIGIN, AS_PATH and NEXT_HOP are mandatory in both EBGP and IBGP. |
| [RFC4271-ATTR-21](#rfc4271-attr-21) | MULTI_EXIT_DISC and AGGREGATOR are discretionary in both EBGP and IBGP. |
| [RFC4271-ATTR-22](#rfc4271-attr-22) | LOCAL_PREF is required in IBGP and follows Section 5.1.5 in EBGP. |
| [RFC4271-ATTR-23](#rfc4271-attr-23) | ATOMIC_AGGREGATE follows Sections 5.1.6 and 9.1.4 in both EBGP and IBGP. |
| [RFC4271-ORIGIN-1](#rfc4271-origin-1) | ORIGIN is a well-known mandatory attribute. |
| [RFC4271-ORIGIN-2](#rfc4271-origin-2) | The speaker that originates the routing information generates the ORIGIN attribute. |
| [RFC4271-ORIGIN-3](#rfc4271-origin-3) | No other speaker changes the value of the ORIGIN attribute. |
| [RFC4271-ASPATH-1](#rfc4271-aspath-1) | AS_PATH is a well-known mandatory attribute. |
| [RFC4271-ASPATH-2](#rfc4271-aspath-2) | AS_PATH identifies the autonomous systems that the routing information passed, as AS_SETs and AS_SEQUENCEs. |
| [RFC4271-ASPATH-3](#rfc4271-aspath-3) | A BGP speaker does not modify the AS_PATH when it advertises a route to an internal peer. |
| [RFC4271-ASPATH-4](#rfc4271-aspath-4) | To an external peer, the BGP speaker updates the AS_PATH attribute. |
| [RFC4271-ASPATH-5](#rfc4271-aspath-5) | If the first path segment is an AS_SEQUENCE, the local system prepends its own AS number to it. |
| [RFC4271-ASPATH-6](#rfc4271-aspath-6) | If the prepend would overflow the segment, the local system prepends a new AS_SEQUENCE segment. |
| [RFC4271-ASPATH-7](#rfc4271-aspath-7) | If the first path segment is an AS_SET, the local system prepends a new AS_SEQUENCE segment with its own AS number. |
| [RFC4271-ASPATH-8](#rfc4271-aspath-8) | If the AS_PATH is empty, the local system creates an AS_SEQUENCE segment with its own AS number. |
| [RFC4271-ASPATH-9](#rfc4271-aspath-9) | An originating speaker puts its own AS number alone in one AS_SEQUENCE segment in all UPDATE messages to an external peer. |
| [RFC4271-ASPATH-10](#rfc4271-aspath-10) | An originating speaker includes an empty AS_PATH in all UPDATE messages to internal peers. |
| [RFC4271-ASPATH-11](#rfc4271-aspath-11) | The local system may include or prepend its own AS number more than once, by local configuration. |
| [RFC4271-NHOP-1](#rfc4271-nhop-1) | NEXT_HOP is a well-known mandatory attribute that holds the IP address of the router to use as next hop. |
| [RFC4271-NHOP-2](#rfc4271-nhop-2) | To an internal peer, for a route that is not locally originated, the BGP speaker does not modify NEXT_HOP unless configured to announce its own address. |
| [RFC4271-NHOP-3](#rfc4271-nhop-3) | For a locally originated route sent to an internal peer, the BGP speaker uses the interface address through which the network is reachable. |
| [RFC4271-NHOP-4](#rfc4271-nhop-4) | If the route is directly connected, or the interface address is the internal peer's address, the BGP speaker uses its own address. |
| [RFC4271-NHOP-5](#rfc4271-nhop-5) | To a one-hop external peer, for a route from an internal peer or a local route, the speaker can use a third-party interface address on a common subnet. |
| [RFC4271-NHOP-6](#rfc4271-nhop-6) | To a one-hop external peer, for a route from an external peer, the speaker can use the address of an adjacent router on a common subnet. |
| [RFC4271-NHOP-7](#rfc4271-nhop-7) | If the one-hop external peer shares a subnet with an interface of the speaker, the speaker may use that interface address. |
| [RFC4271-NHOP-8](#rfc4271-nhop-8) | By default, to a one-hop external peer, the speaker uses the address of the interface of the BGP connection. |
| [RFC4271-NHOP-9](#rfc4271-nhop-9) | A speaker may be configured to propagate NEXT_HOP unchanged to a multihop external peer. |
| [RFC4271-NHOP-10](#rfc4271-nhop-10) | By default, to a multihop external peer, the speaker uses the address of the interface of the BGP connection. |
| [RFC4271-NHOP-11](#rfc4271-nhop-11) | A BGP speaker can disable the advertisement of third-party NEXT_HOP attributes. |
| [RFC4271-NHOP-12](#rfc4271-nhop-12) | A route that the speaker originates is not advertised to a peer with an address of that peer as NEXT_HOP. |
| [RFC4271-NHOP-13](#rfc4271-nhop-13) | A BGP speaker does not install a route with itself as the next hop. |
| [RFC4271-NHOP-14](#rfc4271-nhop-14) | The BGP speaker uses NEXT_HOP to find the outbound interface and immediate next-hop address for transit packets. |
| [RFC4271-NHOP-15](#rfc4271-nhop-15) | The immediate next-hop address comes from a recursive lookup of the NEXT_HOP address in the Routing Table. |
| [RFC4271-NHOP-16](#rfc4271-nhop-16) | The Routing Table entry that resolves the NEXT_HOP address always specifies the outbound interface. |
| [RFC4271-NHOP-17](#rfc4271-nhop-17) | If the resolving entry specifies only an attached subnet, the NEXT_HOP address is the immediate next-hop address. |
| [RFC4271-NHOP-18](#rfc4271-nhop-18) | If the resolving entry also specifies a next-hop address, that address is the immediate next-hop address. |
| [RFC4271-LPREF-1](#rfc4271-lpref-1) | A BGP speaker includes LOCAL_PREF in all UPDATE messages to internal peers. |
| [RFC4271-LPREF-2](#rfc4271-lpref-2) | A BGP speaker calculates the degree of preference of each external route from local policy and sends it to internal peers. |
| [RFC4271-LPREF-3](#rfc4271-lpref-3) | The higher degree of preference is preferred. |
| [RFC4271-LPREF-4](#rfc4271-lpref-4) | A BGP speaker uses the degree of preference from LOCAL_PREF in its Decision Process. |
| [RFC4271-LPREF-5](#rfc4271-lpref-5) | A BGP speaker does not include LOCAL_PREF in UPDATE messages to external peers, except with BGP Confederations. |
| [RFC4271-LPREF-6](#rfc4271-lpref-6) | A BGP speaker ignores LOCAL_PREF in an UPDATE message from an external peer, except with BGP Confederations. |
| [RFC4271-ATOMIC-1](#rfc4271-atomic-1) | ATOMIC_AGGREGATE is a well-known discretionary attribute. |
| [RFC4271-ATOMIC-2](#rfc4271-atomic-2) | When aggregation drops the AS_SET, the aggregate normally includes an AS_SET of the source ASes. |
| [RFC4271-ATOMIC-3](#rfc4271-atomic-3) | An aggregate that loses AS numbers by dropping the AS_SET includes ATOMIC_AGGREGATE. |
| [RFC4271-ATOMIC-4](#rfc4271-atomic-4) | A speaker that receives ATOMIC_AGGREGATE does not remove it when it propagates the route. |
| [RFC4271-ATOMIC-5](#rfc4271-atomic-5) | A speaker that receives ATOMIC_AGGREGATE does not make any NLRI of the route more specific. |
| [RFC4271-ATOMIC-6](#rfc4271-atomic-6) | A speaker that receives ATOMIC_AGGREGATE knows that the real path may differ from the AS_PATH. |
| [RFC4271-COLL-1](#rfc4271-coll-1) | When two BGP connections collide, the local system closes one of them. |
| [RFC4271-COLL-2](#rfc4271-coll-2) | A collision exists when the source and destination IP addresses of the two connections are swapped. |
| [RFC4271-COLL-3](#rfc4271-coll-3) | The BGP speaker retains only the connection that the speaker with the higher BGP Identifier initiated. |
| [RFC4271-COLL-4](#rfc4271-coll-4) | On receipt of an OPEN message, the local system examines all connections in the OpenConfirm state. |
| [RFC4271-COLL-5](#rfc4271-coll-5) | A BGP speaker may also examine connections in OpenSent if it knows the peer's BGP Identifier from outside the protocol. |
| [RFC4271-COLL-6](#rfc4271-coll-6) | If a connection to a speaker with the same BGP Identifier collides with the OPEN connection, the local system runs the resolution procedure. |
| [RFC4271-COLL-7](#rfc4271-coll-7) | The local system compares the two BGP Identifiers as 4-octet unsigned integers in host byte order. |
| [RFC4271-COLL-8](#rfc4271-coll-8) | If the local BGP Identifier is lower, the local system closes the existing OpenConfirm connection and accepts the remote one. |
| [RFC4271-COLL-9](#rfc4271-coll-9) | Otherwise, the local system closes the new connection and keeps the existing one. |
| [RFC4271-COLL-10](#rfc4271-coll-10) | Unless configuration allows it, a collision with an Established connection closes the new connection. |
| [RFC4271-COLL-11](#rfc4271-coll-11) | A collision cannot be detected with connections in Idle, Connect or Active. |
| [RFC4271-COLL-12](#rfc4271-coll-12) | The local system closes a connection from the collision procedure with a NOTIFICATION message with Error Code Cease. |
| [RFC4271-FSM-1](#rfc4271-fsm-1) | A BGP implementation may use other data structures and another FSM, if the functions and the visible behavior stay the same. |
| [RFC4271-FSM-2](#rfc4271-fsm-2) | Each BGP connection has eight mandatory session attributes. |
| [RFC4271-FSM-3](#rfc4271-fsm-3) | The State attribute holds the current state of the BGP FSM. |
| [RFC4271-FSM-4](#rfc4271-fsm-4) | The ConnectRetryCounter counts how many times the BGP peer tried to establish a peer session. |
| [RFC4271-FSM-5](#rfc4271-fsm-5) | Each timer has a timer and a time, and the time is the initial value of the timer. |
| [RFC4271-FSM-6](#rfc4271-fsm-6) | A speaker may support the thirteen optional session attributes, per connection or per local system. |
| [RFC4271-FSM-7](#rfc4271-fsm-7) | For each optional timer group, the first attribute switches the timer function on, the time is the initial value, and the timer is the actual timer. |
| [RFC4271-OPTEV-1](#rfc4271-optev-1) | An event is an input of the BGP FSM, and an event is mandatory or optional. |
| [RFC4271-OPTEV-2](#rfc4271-optev-2) | Some optional events are linked to optional session attributes, which enable groups of FSM functions. |
| [RFC4271-OPTEV-3](#rfc4271-optev-3) | AllowAutomaticStart says that the BGP connection supports an automatic start. |
| [RFC4271-OPTEV-4](#rfc4271-optev-4) | With AllowAutomaticStart, the peer may be restarted many times, and other options set the restart rate. |
| [RFC4271-OPTEV-5](#rfc4271-optev-5) | DampPeerOscillations says that the implementation damps oscillations of peers after sequences of automatic start and automatic stop. |
| [RFC4271-OPTEV-6](#rfc4271-optev-6) | IdleHoldTime is the time that the peer stays in Idle before the next automatic restart, and IdleHoldTimer is the timer that holds it there. |
| [RFC4271-OPTEV-7](#rfc4271-optev-7) | AllowAutomaticStart takes the value TRUE or FALSE. |
| [RFC4271-OPTEV-8](#rfc4271-optev-8) | AllowAutomaticStop says that the BGP connection allows an automatic stop. |
| [RFC4271-OPTEV-9](#rfc4271-optev-9) | AllowAutomaticStop takes the value TRUE or FALSE. |
| [RFC4271-OPTEV-10](#rfc4271-optev-10) | DampPeerOscillations says that the connection uses logic that damps peer oscillations in the Idle state. |
| [RFC4271-OPTEV-11](#rfc4271-optev-11) | IdleHoldTime is the value that the IdleHoldTimer starts with, in seconds. |
| [RFC4271-OPTEV-12](#rfc4271-optev-12) | IdleHoldTimer keeps the peer in Idle for a fixed time, and it aids control of peer oscillation. |
| [RFC4271-OPTEV-13](#rfc4271-optev-13) | AcceptConnectionsUnconfiguredPeers lets the FSM accept or reject BGP connections from neighbors that are not pre-configured. |
| [RFC4271-OPTEV-14](#rfc4271-optev-14) | PassiveTcpEstablishment says that the FSM waits for the remote peer to open the BGP TCP connection. |
| [RFC4271-OPTEV-15](#rfc4271-optev-15) | Normally the FSM tracks only the end result of a TCP connection attempt, not single TCP messages. |
| [RFC4271-OPTEV-16](#rfc4271-optev-16) | With TrackTcpState the FSM may support more interaction with the TCP connection negotiation. |
| [RFC4271-OPTEV-17](#rfc4271-optev-17) | DelayOpen lets an implementation delay the OPEN message for DelayOpenTime, so that the remote peer can send its OPEN first. |
| [RFC4271-OPTEV-18](#rfc4271-optev-18) | DelayOpenTime is the initial value of the DelayOpenTimer, in seconds. |
| [RFC4271-OPTEV-19](#rfc4271-optev-19) | DelayOpenTimer delays the sending of an OPEN message on a connection. |
| [RFC4271-OPTEV-20](#rfc4271-optev-20) | SendNOTIFICATIONwithoutOPEN lets a peer send a NOTIFICATION message before it sends an OPEN message. |
| [RFC4271-OPTEV-21](#rfc4271-optev-21) | Without SendNOTIFICATIONwithoutOPEN, a peer must send an OPEN message before it sends a NOTIFICATION message. |
| [RFC4271-OPTEV-22](#rfc4271-optev-22) | Normally the speaker ignores a Detect Collision in the Established state. |
| [RFC4271-OPTEV-23](#rfc4271-optev-23) | CollisionDetectEstablishedState says that the connection processes collisions in the Established state. |
| [RFC4271-OPTEV-24](#rfc4271-optev-24) | The optional session attributes may be pre-defined and not readable through management interfaces. |
| [RFC4271-ADMEV-1](#rfc4271-admev-1) | Only Events 1 and 2 are mandatory administrative events, and Events 3 to 8 are optional. |
| [RFC4271-ADMEV-2](#rfc4271-admev-2) | Each event has optional session attributes that should be set at each stage. |
| [RFC4271-ADMEV-3](#rfc4271-admev-3) | When the local system generates Events 1 to 8, it verifies the conditions of the Optional Attribute Status. |
| [RFC4271-ADMEV-4](#rfc4271-admev-4) | If a condition of the Optional Attribute Status is not met, the local system logs an FSM error. |
| [RFC4271-ADMEV-5](#rfc4271-admev-5) | The optional session attributes and the administrative states may be implicit in an implementation. |
| [RFC4271-ADMEV-6](#rfc4271-admev-6) | Event 1, ManualStart, is a mandatory event that starts the peer connection by the local administrator. |
| [RFC4271-ADMEV-7](#rfc4271-admev-7) | For Event 1, the PassiveTcpEstablishment attribute should be FALSE. |
| [RFC4271-ADMEV-8](#rfc4271-admev-8) | Event 2, ManualStop, is a mandatory event that stops the peer connection by the local administrator, with no link to optional attributes. |
| [RFC4271-ADMEV-9](#rfc4271-admev-9) | Event 3, AutomaticStart, is an optional event that starts the BGP connection automatically. |
| [RFC4271-ADMEV-10](#rfc4271-admev-10) | For Event 3, AllowAutomaticStart should be TRUE, PassiveTcpEstablishment should be FALSE and DampPeerOscillations should be FALSE. |
| [RFC4271-ADMEV-11](#rfc4271-admev-11) | Event 4, ManualStart_with_PassiveTcpEstablishment, is an optional event that starts the connection manually and waits for the remote peer to open TCP. |
| [RFC4271-ADMEV-12](#rfc4271-admev-12) | For Event 4, PassiveTcpEstablishment should be TRUE and DampPeerOscillations should be FALSE. |
| [RFC4271-ADMEV-13](#rfc4271-admev-13) | Event 5, AutomaticStart_with_PassiveTcpEstablishment, is an optional event that starts the connection automatically and waits for the remote peer to open TCP. |
| [RFC4271-ADMEV-14](#rfc4271-admev-14) | For Event 5, AllowAutomaticStart and PassiveTcpEstablishment should be TRUE, and DampPeerOscillations should be FALSE. |
| [RFC4271-ADMEV-15](#rfc4271-admev-15) | Event 6, AutomaticStart_with_DampPeerOscillations, is an optional event that starts the connection automatically with damping on. |
| [RFC4271-ADMEV-16](#rfc4271-admev-16) | For Event 6, AllowAutomaticStart and DampPeerOscillations should be TRUE, and PassiveTcpEstablishment should be FALSE. |
| [RFC4271-ADMEV-17](#rfc4271-admev-17) | Event 7 is an optional event that starts the connection automatically with damping on and with passive TCP establishment. |
| [RFC4271-ADMEV-18](#rfc4271-admev-18) | For Event 7, AllowAutomaticStart, DampPeerOscillations and PassiveTcpEstablishment should all be TRUE. |
| [RFC4271-ADMEV-19](#rfc4271-admev-19) | Event 8, AutomaticStop, is an optional event that stops the BGP connection automatically. |
| [RFC4271-ADMEV-20](#rfc4271-admev-20) | For Event 8, AllowAutomaticStop should be TRUE. |
| [RFC4271-TMREV-1](#rfc4271-tmrev-1) | Event 9, ConnectRetryTimer_Expires, is a mandatory event that occurs when the ConnectRetryTimer expires. |
| [RFC4271-TMREV-2](#rfc4271-tmrev-2) | Event 10, HoldTimer_Expires, is a mandatory event that occurs when the HoldTimer expires. |
| [RFC4271-TMREV-3](#rfc4271-tmrev-3) | Event 11, KeepaliveTimer_Expires, is a mandatory event that occurs when the KeepaliveTimer expires. |
| [RFC4271-TMREV-4](#rfc4271-tmrev-4) | Event 12, DelayOpenTimer_Expires, is an optional event that occurs when the DelayOpenTimer expires. |
| [RFC4271-TMREV-5](#rfc4271-tmrev-5) | For Event 12, DelayOpen should be TRUE, and DelayOpenTime and DelayOpenTimer should be supported. |
| [RFC4271-TMREV-6](#rfc4271-tmrev-6) | Event 13, IdleHoldTimer_Expires, is an optional event that occurs when the IdleHoldTimer expires after the back-off wait. |
| [RFC4271-TMREV-7](#rfc4271-tmrev-7) | The IdleHoldTimer is used only when DampPeerOscillations is TRUE. |
| [RFC4271-TMREV-8](#rfc4271-tmrev-8) | An implementation without peer oscillation damping may have no IdleHoldTimer. |
| [RFC4271-TMREV-9](#rfc4271-tmrev-9) | For Event 13, DampPeerOscillations should be TRUE and the IdleHoldTimer should have just expired. |
| [RFC4271-TCPEV-1](#rfc4271-tcpev-1) | Event 14, TcpConnection_Valid, is an optional event for a TCP connection request with a valid source and destination address and port. |
| [RFC4271-TCPEV-2](#rfc4271-tcpev-2) | The destination port of BGP should be port 179. |
| [RFC4271-TCPEV-3](#rfc4271-tcpev-3) | A TCP connection request is a TCP SYN that the local system receives. |
| [RFC4271-TCPEV-4](#rfc4271-tcpev-4) | For Event 14, TrackTcpState should be TRUE. |
| [RFC4271-TCPEV-5](#rfc4271-tcpev-5) | Event 15, Tcp_CR_Invalid, is an optional event for a TCP connection request with an invalid source or destination address or port. |
| [RFC4271-TCPEV-6](#rfc4271-tcpev-6) | The BGP destination port number should be 179. |
| [RFC4271-TCPEV-7](#rfc4271-tcpev-7) | A TCP connection request occurs when the local system receives a TCP SYN. |
| [RFC4271-TCPEV-8](#rfc4271-tcpev-8) | For Event 15, TrackTcpState should be TRUE. |
| [RFC4271-TCPEV-9](#rfc4271-tcpev-9) | Event 16, Tcp_CR_Acked, is a mandatory event after the local TCP sent SYN, received SYN/ACK and sent ACK. |
| [RFC4271-TCPEV-10](#rfc4271-tcpev-10) | Event 17, TcpConnectionConfirmed, is a mandatory event after the local TCP sent SYN/ACK and received the final ACK. |
| [RFC4271-TCPEV-11](#rfc4271-tcpev-11) | Event 18, TcpConnectionFails, is a mandatory event when the local system gets a TCP connection failure notice. |
| [RFC4271-MSGEV-1](#rfc4271-msgev-1) | Event 19, BGPOpen, is a mandatory event that occurs when a valid OPEN message arrives. |
| [RFC4271-MSGEV-2](#rfc4271-msgev-2) | For Event 19, DelayOpen should be FALSE and the DelayOpenTimer should not run. |
| [RFC4271-MSGEV-3](#rfc4271-msgev-3) | Event 20, BGPOpen with DelayOpenTimer running, is an optional event for a valid OPEN message while the local system delays its own OPEN. |
| [RFC4271-MSGEV-4](#rfc4271-msgev-4) | For Event 20, DelayOpen should be TRUE and the DelayOpenTimer should be running. |
| [RFC4271-MSGEV-5](#rfc4271-msgev-5) | Event 21, BGPHeaderErr, is a mandatory event when a received BGP message header is not valid. |
| [RFC4271-MSGEV-6](#rfc4271-msgev-6) | Event 22, BGPOpenMsgErr, is a mandatory event when an OPEN message with errors arrives. |
| [RFC4271-MSGEV-7](#rfc4271-msgev-7) | Event 23, OpenCollisionDump, is an optional event for an administrative drop of the connection that lost a collision. |
| [RFC4271-MSGEV-8](#rfc4271-msgev-8) | Event 23 is an administrative action of the implementation, and it may occur when the FSM is two linked state machines. |
| [RFC4271-MSGEV-9](#rfc4271-msgev-9) | To process Event 23 in Established, CollisionDetectEstablishedState should be TRUE. |
| [RFC4271-MSGEV-10](#rfc4271-msgev-10) | Event 23 can occur in Idle, Connect, Active, OpenSent and OpenConfirm with no optional attribute set. |
| [RFC4271-MSGEV-11](#rfc4271-msgev-11) | Event 24, NotifMsgVerErr, is a mandatory event when a NOTIFICATION message with the error "version error" arrives. |
| [RFC4271-MSGEV-12](#rfc4271-msgev-12) | Event 25, NotifMsg, is a mandatory event when a NOTIFICATION message with any other error code arrives. |
| [RFC4271-MSGEV-13](#rfc4271-msgev-13) | Event 26, KeepAliveMsg, is a mandatory event when a KEEPALIVE message arrives. |
| [RFC4271-MSGEV-14](#rfc4271-msgev-14) | Event 27, UpdateMsg, is a mandatory event when a valid UPDATE message arrives. |
| [RFC4271-MSGEV-15](#rfc4271-msgev-15) | Event 28, UpdateMsgErr, is a mandatory event when an invalid UPDATE message arrives. |
| [RFC4271-FSMD-1](#rfc4271-fsmd-1) | BGP maintains a separate FSM for each configured peer. |
| [RFC4271-FSMD-2](#rfc4271-fsmd-2) | Each peer tries to connect to the other, unless it is configured to stay in Idle or to stay passive. |
| [RFC4271-FSMD-3](#rfc4271-fsmd-3) | A BGP implementation connects to TCP port 179 of peers and also listens on TCP port 179 for incoming connections. |
| [RFC4271-FSMD-4](#rfc4271-fsmd-4) | The speaker instantiates a state machine for each incoming connection. |
| [RFC4271-FSMD-5](#rfc4271-fsmd-5) | For an incoming connection, the peer is known before its BGP identifier is known, so an incoming and an outgoing connection may exist for one peering. |
| [RFC4271-FSMD-6](#rfc4271-fsmd-6) | A BGP implementation has at most one FSM for each configured peering, plus one for each incoming connection from an unidentified peer. |
| [RFC4271-FSMD-7](#rfc4271-fsmd-7) | Each FSM corresponds to exactly one TCP connection. |
| [RFC4271-FSMD-8](#rfc4271-fsmd-8) | There may be more than one connection between two peers if the connections use different pairs of IP addresses. |
| [RFC4271-FSMD-9](#rfc4271-fsmd-9) | Each TCP connection has one active side and one passive side. |
| [RFC4271-FSMD-10](#rfc4271-fsmd-10) | A speaker configured as active may end up on either side of the connection that is established. |
| [RFC4271-FSMD-11](#rfc4271-fsmd-11) | After the TCP connection is complete, the only difference between the sides is that the passive side has port 179. |
| [RFC4271-FSMD-12](#rfc4271-fsmd-12) | There is one FSM for each BGP connection. |
| [RFC4271-FSMD-13](#rfc4271-fsmd-13) | Before a collision is resolved, there may be two connections for one peer. |
| [RFC4271-FSMD-14](#rfc4271-fsmd-14) | After the collision is resolved, the FSM of the closed connection is disposed. |
| [RFC4271-FSMD-15](#rfc4271-fsmd-15) | Optional session attributes are flags (TRUE or FALSE) or optional timers. |
| [RFC4271-FSMD-16](#rfc4271-fsmd-16) | If a flag attribute can be set to TRUE, the speaker supports the FSM actions that go with it. |
| [RFC4271-FSMD-17](#rfc4271-fsmd-17) | If an optional session attribute cannot be set to TRUE, the events for it do not need support. |
| [RFC4271-FSMD-18](#rfc4271-fsmd-18) | Each optional timer has three attributes: a flag, a time and a timer. |
| [RFC4271-FSMD-19](#rfc4271-fsmd-19) | If the flag of an optional timer cannot be TRUE, the timer and its events do not need support. |
| [RFC4271-FSMD-20](#rfc4271-fsmd-20) | An implementation may use the event numbers 1 to 28 for network management information. |
| [RFC4271-FSMD-21](#rfc4271-fsmd-21) | The exact form of the FSM and of its events is specific to each implementation. |
| [RFC4271-IDLE-1](#rfc4271-idle-1) | The BGP FSM starts in the Idle state. |
| [RFC4271-IDLE-2](#rfc4271-idle-2) | In the Idle state, the BGP speaker refuses all incoming BGP connections for the peer and allocates no resources to it. |
| [RFC4271-IDLE-3](#rfc4271-idle-3) | On a ManualStart or AutomaticStart event, the Idle BGP speaker initializes its resources, starts ConnectRetryTimer, opens a TCP connection and listens, and moves to Connect. |
| [RFC4271-IDLE-4](#rfc4271-idle-4) | The Idle BGP speaker ignores the ManualStop and AutomaticStop events. |
| [RFC4271-IDLE-5](#rfc4271-idle-5) | On a ManualStart_with_PassiveTcpEstablishment or AutomaticStart_with_PassiveTcpEstablishment event, the Idle BGP speaker initializes its resources, starts ConnectRetryTimer, listens, and moves to Active. |
| [RFC4271-IDLE-6](#rfc4271-idle-6) | The exact value of ConnectRetryTimer is a local matter, but it should be large enough for TCP initialization. |
| [RFC4271-IDLE-7](#rfc4271-idle-7) | If DampPeerOscillations is TRUE, three more events can occur in the Idle state: Events 6, 7 and 13. |
| [RFC4271-IDLE-8](#rfc4271-idle-8) | On Events 6, 7 and 13, the local system uses the events to prevent peer oscillations; the method is outside the RFC. |
| [RFC4271-IDLE-9](#rfc4271-idle-9) | The Idle BGP speaker does not change state on Events 9-12 and 15-28. |
| [RFC4271-CONN-1](#rfc4271-conn-1) | In the Connect state, the BGP FSM waits for the TCP connection to complete. |
| [RFC4271-CONN-2](#rfc4271-conn-2) | The Connect state ignores the start events 1 and 3-7. |
| [RFC4271-CONN-3](#rfc4271-conn-3) | On a ManualStop event in Connect, the BGP speaker drops the TCP connection, releases resources, clears ConnectRetryCounter and ConnectRetryTimer, and moves to Idle. |
| [RFC4271-CONN-4](#rfc4271-conn-4) | On ConnectRetryTimer_Expires in Connect, the BGP speaker drops the TCP connection, restarts ConnectRetryTimer, stops DelayOpenTimer, opens a new TCP connection, keeps listening, and stays in Connect. |
| [RFC4271-CONN-5](#rfc4271-conn-5) | On DelayOpenTimer_Expires in Connect, the BGP speaker sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent. |
| [RFC4271-CONN-6](#rfc4271-conn-6) | On TcpConnection_Valid in Connect, the BGP speaker processes the TCP connection and stays in Connect. |
| [RFC4271-CONN-7](#rfc4271-conn-7) | On Tcp_CR_Invalid in Connect, the BGP speaker rejects the TCP connection and stays in Connect. |
| [RFC4271-CONN-8](#rfc4271-conn-8) | When the TCP connection succeeds in Connect with DelayOpen TRUE, the BGP speaker stops ConnectRetryTimer, starts DelayOpenTimer, and stays in Connect. |
| [RFC4271-CONN-9](#rfc4271-conn-9) | When the TCP connection succeeds in Connect with DelayOpen FALSE, the BGP speaker stops ConnectRetryTimer, completes initialization, sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent. |
| [RFC4271-CONN-10](#rfc4271-conn-10) | A HoldTimer value of 4 minutes is suggested as the large value. |
| [RFC4271-CONN-11](#rfc4271-conn-11) | When the TCP connection fails in Connect and DelayOpenTimer runs, the BGP speaker restarts ConnectRetryTimer, stops DelayOpenTimer, keeps listening, and moves to Active. |
| [RFC4271-CONN-12](#rfc4271-conn-12) | When the TCP connection fails in Connect and DelayOpenTimer does not run, the BGP speaker stops ConnectRetryTimer, drops the connection, releases resources, and moves to Idle. |
| [RFC4271-CONN-13](#rfc4271-conn-13) | When an OPEN message arrives in Connect while DelayOpenTimer runs, the BGP speaker sends OPEN and KEEPALIVE messages, sets the Keepalive and Hold timers by the HoldTimer value, and moves to OpenConfirm. |
| [RFC4271-CONN-14](#rfc4271-conn-14) | If the autonomous system field of the OPEN message equals the local Autonomous System number, the connection is internal; otherwise it is external. |
| [RFC4271-CONN-15](#rfc4271-conn-15) | On a message header error or OPEN message error in Connect, the BGP speaker may first send a NOTIFICATION message, then releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle. |
| [RFC4271-CONN-16](#rfc4271-conn-16) | On a NOTIFICATION message with a version error in Connect while DelayOpenTimer runs, the BGP speaker stops both timers, releases resources, drops the connection, and moves to Idle. |
| [RFC4271-CONN-17](#rfc4271-conn-17) | On a NOTIFICATION message with a version error in Connect while DelayOpenTimer does not run, the BGP speaker stops ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle. |
| [RFC4271-CONN-18](#rfc4271-conn-18) | On Events 8, 10, 11, 13, 19, 23 and 25-28 in Connect, the BGP speaker stops its timers, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle. |
| [RFC4271-ACTV-1](#rfc4271-actv-1) | In the Active state, the BGP FSM tries to get a peer by listening for and accepting a TCP connection. |
| [RFC4271-ACTV-2](#rfc4271-actv-2) | The Active state ignores the start events 1 and 3-7. |
| [RFC4271-ACTV-3](#rfc4271-actv-3) | On a ManualStop event in Active, the BGP speaker may send a Cease NOTIFICATION message, releases resources, drops the connection, clears ConnectRetryCounter and ConnectRetryTimer, and moves to Idle. |
| [RFC4271-ACTV-4](#rfc4271-actv-4) | On ConnectRetryTimer_Expires in Active, the BGP speaker restarts ConnectRetryTimer, opens a TCP connection, keeps listening, and moves to Connect. |
| [RFC4271-ACTV-5](#rfc4271-actv-5) | On DelayOpenTimer_Expires in Active, the BGP speaker clears the timers, completes initialization, sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent. |
| [RFC4271-ACTV-6](#rfc4271-actv-6) | A HoldTimer value of 4 minutes is also suggested for the Active to OpenSent transition. |
| [RFC4271-ACTV-7](#rfc4271-actv-7) | On TcpConnection_Valid in Active, the BGP speaker processes the TCP connection flags and stays in Active. |
| [RFC4271-ACTV-8](#rfc4271-actv-8) | On Tcp_CR_Invalid in Active, the BGP speaker rejects the TCP connection and stays in Active. |
| [RFC4271-ACTV-9](#rfc4271-actv-9) | When the TCP connection succeeds in Active with DelayOpen TRUE, the BGP speaker stops ConnectRetryTimer, starts DelayOpenTimer, and stays in Active. |
| [RFC4271-ACTV-10](#rfc4271-actv-10) | When the TCP connection succeeds in Active with DelayOpen FALSE, the BGP speaker clears ConnectRetryTimer, completes initialization, sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent. |
| [RFC4271-ACTV-11](#rfc4271-actv-11) | A HoldTimer value of 4 minutes is suggested as the large value for the HoldTimer. |
| [RFC4271-ACTV-12](#rfc4271-actv-12) | On TcpConnectionFails in Active, the BGP speaker restarts ConnectRetryTimer, clears DelayOpenTimer, releases resources, adds 1 to ConnectRetryCounter, may damp peer oscillations, and moves to Idle. |
| [RFC4271-ACTV-13](#rfc4271-actv-13) | When an OPEN message arrives in Active while DelayOpenTimer runs, the BGP speaker sends OPEN and KEEPALIVE messages, sets the Keepalive and Hold timers by the HoldTimer value, and moves to OpenConfirm. |
| [RFC4271-ACTV-14](#rfc4271-actv-14) | If the autonomous system field of the OPEN message equals the local Autonomous System number, the connection is internal; otherwise it is external. |
| [RFC4271-ACTV-15](#rfc4271-actv-15) | On a message header error or OPEN message error in Active, the BGP speaker may send a NOTIFICATION message, then clears ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle. |
| [RFC4271-ACTV-16](#rfc4271-actv-16) | On a NOTIFICATION message with a version error in Active while DelayOpenTimer runs, the BGP speaker stops both timers, releases resources, drops the connection, and moves to Idle. |
| [RFC4271-ACTV-17](#rfc4271-actv-17) | On a NOTIFICATION message with a version error in Active while DelayOpenTimer does not run, the BGP speaker clears ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle. |
| [RFC4271-ACTV-18](#rfc4271-actv-18) | On Events 8, 10, 11, 13, 19, 23 and 25-28 in Active, the BGP speaker clears ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle. |
| [RFC4271-OSENT-1](#rfc4271-osent-1) | In OpenSent, the BGP FSM waits for an OPEN message from its peer. |
| [RFC4271-OSENT-2](#rfc4271-osent-2) | The BGP speaker ignores the start events (Events 1, 3-7) in OpenSent. |
| [RFC4271-OSENT-3](#rfc4271-osent-3) | On a ManualStop event in OpenSent, the local system sends a Cease NOTIFICATION, drops the TCP connection, zeroes the ConnectRetryCounter and goes to Idle. |
| [RFC4271-OSENT-4](#rfc4271-osent-4) | On an AutomaticStop event in OpenSent, the local system sends a Cease NOTIFICATION, drops the TCP connection, increments the ConnectRetryCounter and goes to Idle. |
| [RFC4271-OSENT-5](#rfc4271-osent-5) | On HoldTimer expiry in OpenSent, the local system sends a Hold Timer Expired NOTIFICATION, drops the TCP connection and goes to Idle. |
| [RFC4271-OSENT-6](#rfc4271-osent-6) | On a valid, confirmed or incoming TCP connection event in OpenSent, a second TCP connection may exist and is tracked until an OPEN message arrives. |
| [RFC4271-OSENT-7](#rfc4271-osent-7) | The local system ignores a TCP connection request for an invalid port in OpenSent. |
| [RFC4271-OSENT-8](#rfc4271-osent-8) | On a TcpConnectionFails event in OpenSent, the local system closes the BGP connection, restarts the ConnectRetryTimer, listens for the peer and goes to Active. |
| [RFC4271-OSENT-9](#rfc4271-osent-9) | On an OPEN message with no errors, the local system resets timers, sends a KEEPALIVE message, sets the HoldTimer to the negotiated value and goes to OpenConfirm. |
| [RFC4271-OSENT-10](#rfc4271-osent-10) | If the negotiated hold time is zero, the local system starts neither the HoldTimer nor the KeepaliveTimer. |
| [RFC4271-OSENT-11](#rfc4271-osent-11) | The connection is internal if the Autonomous System field of the OPEN message equals the local AS number; otherwise it is external. |
| [RFC4271-OSENT-12](#rfc4271-osent-12) | On a header error or an OPEN message error in OpenSent, the local system sends a NOTIFICATION with the matching error code, drops the TCP connection and goes to Idle. |
| [RFC4271-OSENT-13](#rfc4271-osent-13) | The local system applies connection collision detection when it receives a valid OPEN message (Event 19 or 20). |
| [RFC4271-OSENT-14](#rfc4271-osent-14) | A CollisionDetectDump event occurs when the implementation finds a connection collision by means outside this document. |
| [RFC4271-OSENT-15](#rfc4271-osent-15) | On an OpenCollisionDump event in OpenSent, the local system sends a Cease NOTIFICATION, drops the TCP connection and goes to Idle. |
| [RFC4271-OSENT-16](#rfc4271-osent-16) | On a NOTIFICATION message with a version error in OpenSent, the local system drops the TCP connection and goes to Idle. |
| [RFC4271-OSENT-17](#rfc4271-osent-17) | On any other event in OpenSent, the local system sends a Finite State Machine Error NOTIFICATION, drops the TCP connection and goes to Idle. |
| [RFC4271-OCONF-1](#rfc4271-oconf-1) | In OpenConfirm, the BGP speaker waits for a KEEPALIVE or a NOTIFICATION message. |
| [RFC4271-OCONF-2](#rfc4271-oconf-2) | The BGP speaker ignores any start event (Events 1, 3-7) in OpenConfirm. |
| [RFC4271-OCONF-3](#rfc4271-oconf-3) | On a ManualStop event in OpenConfirm, the local system sends a Cease NOTIFICATION, drops the TCP connection, zeroes the ConnectRetryCounter and goes to Idle. |
| [RFC4271-OCONF-4](#rfc4271-oconf-4) | On an AutomaticStop event in OpenConfirm, the local system sends a Cease NOTIFICATION, drops the TCP connection, increments the ConnectRetryCounter and goes to Idle. |
| [RFC4271-OCONF-5](#rfc4271-oconf-5) | On HoldTimer expiry before a KEEPALIVE message arrives, the local system sends a Hold Timer Expired NOTIFICATION and goes to Idle. |
| [RFC4271-OCONF-6](#rfc4271-oconf-6) | On KeepaliveTimer expiry in OpenConfirm, the local system sends a KEEPALIVE message, restarts the KeepaliveTimer and stays in OpenConfirm. |
| [RFC4271-OCONF-7](#rfc4271-oconf-7) | On a valid or confirmed TCP connection event in OpenConfirm, the local system tracks the second connection. |
| [RFC4271-OCONF-8](#rfc4271-oconf-8) | The local system ignores a TCP connection attempt to an invalid port in OpenConfirm. |
| [RFC4271-OCONF-9](#rfc4271-oconf-9) | On a TcpConnectionFails event or a NOTIFICATION message (Event 25) in OpenConfirm, the local system drops the connection and goes to Idle. |
| [RFC4271-OCONF-10](#rfc4271-oconf-10) | On a NOTIFICATION message with a version error in OpenConfirm, the local system drops the TCP connection and goes to Idle. |
| [RFC4271-OCONF-11](#rfc4271-oconf-11) | On a valid OPEN message in OpenConfirm, the local system runs collision detection; if this connection loses, it sends a Cease NOTIFICATION and goes to Idle. |
| [RFC4271-OCONF-12](#rfc4271-oconf-12) | On a header error or an OPEN message error in OpenConfirm, the local system sends a NOTIFICATION with the matching error code and goes to Idle. |
| [RFC4271-OCONF-13](#rfc4271-oconf-13) | On an OpenCollisionDump event in OpenConfirm, the local system sends a Cease NOTIFICATION, drops the TCP connection and goes to Idle. |
| [RFC4271-OCONF-14](#rfc4271-oconf-14) | On a KEEPALIVE message in OpenConfirm, the local system restarts the HoldTimer and goes to Established. |
| [RFC4271-OCONF-15](#rfc4271-oconf-15) | On any other event in OpenConfirm, the local system sends a Finite State Machine Error NOTIFICATION, drops the TCP connection and goes to Idle. |
| [RFC4271-ESTAB-1](#rfc4271-estab-1) | In Established, the BGP FSM exchanges UPDATE, NOTIFICATION and KEEPALIVE messages with its peer. |
| [RFC4271-ESTAB-2](#rfc4271-estab-2) | The BGP speaker ignores any start event (Events 1, 3-7) in Established. |
| [RFC4271-ESTAB-3](#rfc4271-estab-3) | On a ManualStop event in Established, the local system sends a Cease NOTIFICATION, deletes all routes of the connection, drops the TCP connection and goes to Idle. |
| [RFC4271-ESTAB-4](#rfc4271-estab-4) | On an AutomaticStop event in Established, the local system sends a Cease NOTIFICATION, deletes all routes of the connection, drops the TCP connection and goes to Idle. |
| [RFC4271-ESTAB-5](#rfc4271-estab-5) | One reason for an AutomaticStop event is that the UPDATE messages of a peer exceed the configured maximum number of prefixes; the local system then disconnects the peer. |
| [RFC4271-ESTAB-6](#rfc4271-estab-6) | On HoldTimer expiry in Established, the local system sends a Hold Timer Expired NOTIFICATION, drops the TCP connection and goes to Idle. |
| [RFC4271-ESTAB-7](#rfc4271-estab-7) | On KeepaliveTimer expiry in Established, the local system sends a KEEPALIVE message and restarts the KeepaliveTimer, unless the negotiated HoldTime is zero. |
| [RFC4271-ESTAB-8](#rfc4271-estab-8) | Each time the local system sends a KEEPALIVE or UPDATE message, it restarts its KeepaliveTimer, unless the negotiated HoldTime is zero. |
| [RFC4271-ESTAB-9](#rfc4271-estab-9) | A TcpConnection_Valid event for a valid port in Established makes the local system track the second connection. |
| [RFC4271-ESTAB-10](#rfc4271-estab-10) | The local system ignores an invalid TCP connection (Tcp_CR_Invalid, Event 15) in Established. |
| [RFC4271-ESTAB-11](#rfc4271-estab-11) | After a successful TCP connection (Event 16 or 17) in Established, the local system tracks the second connection until it sends an OPEN message. |
| [RFC4271-ESTAB-12](#rfc4271-estab-12) | With CollisionDetectEstablishedState TRUE, a valid OPEN message in Established is checked for collision; a losing connection gets a Cease NOTIFICATION and goes to Idle. |
| [RFC4271-ESTAB-13](#rfc4271-estab-13) | On a NOTIFICATION message (Event 24 or 25) or a TcpConnectionFails event in Established, the local system deletes the routes of the connection, drops it and goes to Idle. |
| [RFC4271-ESTAB-14](#rfc4271-estab-14) | On a KEEPALIVE message in Established, the local system restarts the HoldTimer if the negotiated HoldTime is non-zero and stays in Established. |
| [RFC4271-ESTAB-15](#rfc4271-estab-15) | On an UPDATE message in Established, the local system processes it, restarts the HoldTimer if the negotiated HoldTime is non-zero and stays in Established. |
| [RFC4271-ESTAB-16](#rfc4271-estab-16) | On an UPDATE message error in Established, the local system sends an Update error NOTIFICATION, deletes the routes, drops the connection and goes to Idle. |
| [RFC4271-ESTAB-17](#rfc4271-estab-17) | On any other event in Established, the local system sends a Finite State Machine Error NOTIFICATION, deletes the routes, drops the connection and goes to Idle. |
| [RFC4271-UPDH-1](#rfc4271-updh-1) | A BGP speaker accepts an UPDATE message only in the Established state. |
| [RFC4271-UPDH-2](#rfc4271-updh-2) | A BGP speaker treats an UPDATE message in any other state as an error. |
| [RFC4271-UPDH-3](#rfc4271-updh-3) | A BGP speaker checks each field of a received UPDATE message for validity. |
| [RFC4271-UPDH-4](#rfc4271-updh-4) | A BGP speaker ignores an unrecognized optional non-transitive attribute without a message. |
| [RFC4271-UPDH-5](#rfc4271-updh-5) | A BGP speaker sets the Partial bit of an unrecognized optional transitive attribute and keeps the attribute for propagation. |
| [RFC4271-UPDH-6](#rfc4271-updh-6) | A BGP speaker processes, retains and updates a recognized valid optional attribute as its type requires. |
| [RFC4271-UPDH-7](#rfc4271-updh-7) | A BGP speaker removes the routes in the Withdrawn Routes field from the Adj-RIB-In. |
| [RFC4271-UPDH-8](#rfc4271-updh-8) | A BGP speaker runs its Decision Process after it removes withdrawn routes. |
| [RFC4271-UPDH-9](#rfc4271-updh-9) | A new route with the same NLRI as a stored route replaces the stored route in the Adj-RIB-In. |
| [RFC4271-UPDH-10](#rfc4271-updh-10) | A new route with an NLRI that the Adj-RIB-In does not hold goes into the Adj-RIB-In. |
| [RFC4271-UPDH-11](#rfc4271-updh-11) | A BGP speaker runs its Decision Process after it updates the Adj-RIB-In. |
| [RFC4271-DEC-1](#rfc4271-dec-1) | The Decision Process selects routes for advertisement by applying the local policies to the Adj-RIBs-In. |
| [RFC4271-DEC-2](#rfc4271-dec-2) | A BGP speaker may implement the Decision Process in another way if the visible behavior is the same. |
| [RFC4271-DEC-3](#rfc4271-dec-3) | The selection function returns a non-negative degree of preference or a value that marks the route ineligible. |
| [RFC4271-DEC-4](#rfc4271-dec-4) | The degree of preference of a route does not depend on other routes. |
| [RFC4271-DEC-5](#rfc4271-dec-5) | Route selection applies the degree of preference function to each feasible route and chooses the highest. |
| [RFC4271-DEC-6](#rfc4271-dec-6) | The Decision Process selects local routes, selects routes to advertise, and reduces or aggregates routes. |
| [RFC4271-DEC-7](#rfc4271-dec-7) | The Decision Process has three phases, each started by a different event. |
| [RFC4271-DEC-8](#rfc4271-dec-8) | Phase 1 calculates the degree of preference for each route received from a peer. |
| [RFC4271-DEC-9](#rfc4271-dec-9) | Phase 2 starts after Phase 1, chooses the best route for each destination and installs it in the Loc-RIB. |
| [RFC4271-DEC-10](#rfc4271-dec-10) | Phase 3 starts after the Loc-RIB changes and sends routes in the Loc-RIB to each peer according to policy. |
| [RFC4271-DEC-11](#rfc4271-dec-11) | Route aggregation and information reduction may happen in Phase 3. |
| [RFC4271-DEC-12](#rfc4271-dec-12) | The Phase 1 decision function runs when an UPDATE message advertises a new, a replacement or a withdrawn route. |
| [RFC4271-DEC-13](#rfc4271-dec-13) | The Phase 1 decision function is a separate process that ends when it has no more work. |
| [RFC4271-DEC-14](#rfc4271-dec-14) | The Phase 1 decision function locks an Adj-RIB-In while it works on it. |
| [RFC4271-DEC-15](#rfc4271-dec-15) | For a route from an internal peer, the degree of preference is the LOCAL_PREF value or a value from local policy. |
| [RFC4271-DEC-16](#rfc4271-dec-16) | For a route from an external peer, the local BGP speaker computes the degree of preference from policy. |
| [RFC4271-DEC-17](#rfc4271-dec-17) | A route that the policy marks ineligible does not go to the next phase of route selection. |
| [RFC4271-DEC-18](#rfc4271-dec-18) | The degree of preference of an external route is the LOCAL_PREF value in an IBGP readvertisement. |
| [RFC4271-DEC-19](#rfc4271-dec-19) | Phase 2 starts after Phase 1 and considers all eligible routes in the Adj-RIBs-In. |
| [RFC4271-DEC-20](#rfc4271-dec-20) | Phase 2 does not run while Phase 3 runs, and it locks all Adj-RIBs-In while it runs. |
| [RFC4271-DEC-21](#rfc4271-dec-21) | A route with an unresolvable NEXT_HOP is excluded from Phase 2. |
| [RFC4271-DEC-22](#rfc4271-dec-22) | A route with an AS loop in its AS_PATH is excluded from Phase 2. |
| [RFC4271-DEC-23](#rfc4271-dec-23) | AS loop detection scans the full AS_PATH for the local autonomous system number. |
| [RFC4271-DEC-24](#rfc4271-dec-24) | For each destination, the speaker picks the route with the highest preference, the only route, or the tie-break winner. |
| [RFC4271-DEC-25](#rfc4271-dec-25) | The speaker installs the chosen route in the Loc-RIB and replaces the older route to the same destination. |
| [RFC4271-DEC-26](#rfc4271-dec-26) | When the speaker installs a BGP route, it removes existing routes to the destination that are now invalid. |
| [RFC4271-DEC-27](#rfc4271-dec-27) | Whether a new BGP route replaces an existing non-BGP route depends on local policy. |
| [RFC4271-DEC-28](#rfc4271-dec-28) | The speaker takes the immediate next-hop address from the NEXT_HOP attribute of the selected route. |
| [RFC4271-DEC-29](#rfc4271-dec-29) | A change of the immediate next-hop or of the IGP cost to the NEXT_HOP makes the speaker repeat Phase 2. |
| [RFC4271-DEC-30](#rfc4271-dec-30) | Before the speaker forwards a packet along a BGP route, it resolves the NEXT_HOP to a directly connected next hop. |
| [RFC4271-DEC-31](#rfc4271-dec-31) | The speaker removes unresolvable routes from the Loc-RIB and the routing table. |
| [RFC4271-DEC-32](#rfc4271-dec-32) | The speaker keeps unresolvable routes in the Adj-RIBs-In. |
| [RFC4271-DEC-33](#rfc4271-dec-33) | A BGP speaker excludes unresolvable routes from the Phase 2 decision. |
| [RFC4271-DEC-34](#rfc4271-dec-34) | A route that references only an intermediate address is resolvable if a resolvable route matches that address. |
| [RFC4271-DEC-35](#rfc4271-dec-35) | When several routes match the intermediate address, the speaker considers only the longest match. |
| [RFC4271-DEC-36](#rfc4271-dec-36) | A route that references an interface is resolvable if the interface is up and IP processing is enabled. |
| [RFC4271-DEC-37](#rfc4271-dec-37) | A BGP route is unresolvable if no route matches its NEXT_HOP or if the routes resolve each other. |
| [RFC4271-DEC-38](#rfc4271-dec-38) | The speaker does not consider a feasible route that would become unresolvable after installation. |
| [RFC4271-DEC-39](#rfc4271-dec-39) | The speaker logs an error when a route fails the resolvability check by mutual recursion. |
| [RFC4271-DEC-40](#rfc4271-dec-40) | The tie-breaking procedure considers routes from internal peers and from external peers together. |
| [RFC4271-DEC-41](#rfc4271-dec-41) | The tie-breaking algorithm removes routes from consideration and stops when one route remains. |
| [RFC4271-DEC-42](#rfc4271-dec-42) | The speaker applies the tie-breaking criteria in the order that the text gives. |
| [RFC4271-DEC-43](#rfc4271-dec-43) | A BGP implementation may use any algorithm that gives the same results as the tie-breaking criteria. |
| [RFC4271-DEC-44](#rfc4271-dec-44) | Tie-break step a) keeps only the routes with the fewest AS numbers in AS_PATH, and an AS_SET counts as one. |
| [RFC4271-DEC-45](#rfc4271-dec-45) | Tie-break step b) keeps only the routes with the lowest ORIGIN value. |
| [RFC4271-DEC-46](#rfc4271-dec-46) | Tie-break step c) removes routes with a less-preferred MULTI_EXIT_DISC, only among routes from the same neighboring AS. |
| [RFC4271-DEC-47](#rfc4271-dec-47) | A route without MULTI_EXIT_DISC has the lowest possible value, which is 0. |
| [RFC4271-DEC-48](#rfc4271-dec-48) | The MULTI_EXIT_DISC step removes route m when a route n of the same neighboring AS has a lower value. |
| [RFC4271-DEC-49](#rfc4271-dec-49) | The neighboring AS of an IBGP route is the AS from which the other IBGP speaker learned it, or the local AS if that speaker originated or aggregated it. |
| [RFC4271-DEC-50](#rfc4271-dec-50) | If the speaker removes MULTI_EXIT_DISC before IBGP readvertisement, it may still compare the received EBGP value. |
| [RFC4271-DEC-51](#rfc4271-dec-51) | If the speaker removes MULTI_EXIT_DISC, the optional comparison covers only EBGP-learned routes. |
| [RFC4271-DEC-52](#rfc4271-dec-52) | The best EBGP-learned route may be compared with IBGP-learned routes after the speaker removes MULTI_EXIT_DISC. |
| [RFC4271-DEC-53](#rfc4271-dec-53) | If the best EBGP-learned route keeps its MULTI_EXIT_DISC, the speaker uses the value in the comparison with IBGP-learned routes. |
| [RFC4271-DEC-54](#rfc4271-dec-54) | For IBGP-learned routes, the speaker uses MULTI_EXIT_DISC in the comparison at this step. |
| [RFC4271-DEC-55](#rfc4271-dec-55) | Tie-break step d) removes all IBGP-learned routes if at least one candidate came by EBGP. |
| [RFC4271-DEC-56](#rfc4271-dec-56) | Tie-break step e) removes routes with a less-preferred interior cost to the NEXT_HOP. |
| [RFC4271-DEC-57](#rfc4271-dec-57) | If the NEXT_HOP is reachable but no cost is known, the speaker skips the interior cost step. |
| [RFC4271-DEC-58](#rfc4271-dec-58) | Tie-break step f) keeps only the route from the BGP speaker with the lowest BGP Identifier. |
| [RFC4271-DEC-59](#rfc4271-dec-59) | Tie-break step g) selects the route from the lowest peer address. |
| [RFC4271-DEC-60](#rfc4271-dec-60) | Phase 3 starts after Phase 2 or on a change of local routes or a new BGP connection. |
| [RFC4271-DEC-61](#rfc4271-dec-61) | The Phase 3 function is a separate process, and Phase 2 does not run while Phase 3 runs. |
| [RFC4271-DEC-62](#rfc4271-dec-62) | The speaker processes all routes in the Loc-RIB into the Adj-RIBs-Out according to policy. |
| [RFC4271-DEC-63](#rfc4271-dec-63) | The policy may exclude a Loc-RIB route from a given Adj-RIB-Out. |
| [RFC4271-DEC-64](#rfc4271-dec-64) | The speaker installs a route in an Adj-RIB-Out only if the Routing Table can forward to its destination and NEXT_HOP. |
| [RFC4271-DEC-65](#rfc4271-dec-65) | The speaker withdraws a previously advertised route that policy now excludes from an Adj-RIB-Out. |
| [RFC4271-DEC-66](#rfc4271-dec-66) | Route aggregation and information reduction may apply in Phase 3. |
| [RFC4271-DEC-67](#rfc4271-dec-67) | When the update of the Adj-RIBs-Out and the Routing Table ends, the speaker runs the Update-Send process. |
| [RFC4271-OVL-1](#rfc4271-ovl-1) | The Decision Process considers both routes of an overlap according to the acceptance policy. |
| [RFC4271-OVL-2](#rfc4271-ovl-2) | If the speaker accepts a less and a more specific route, it installs both or installs their aggregate. |
| [RFC4271-OVL-3](#rfc4271-ovl-3) | A speaker that aggregates routes includes all ASes in an AS_SET or adds ATOMIC_AGGREGATE. |
| [RFC4271-OVL-4](#rfc4271-ovl-4) | A BGP speaker does not de-aggregate routes. |
| [RFC4271-OVL-5](#rfc4271-ovl-5) | A BGP speaker does not de-aggregate a route with the ATOMIC_AGGREGATE attribute. |
| [RFC4271-USEND-1](#rfc4271-usend-1) | The Update-Send process advertises UPDATE messages to all peers, inside and outside the autonomous system. |
| [RFC4271-USEND-2](#rfc4271-usend-2) | A speaker does not redistribute routes from an internal peer to other internal peers. |
| [RFC4271-USEND-3](#rfc4271-usend-3) | The speaker advertises newly installed routes and newly unfeasible routes without replacement by UPDATE messages. |
| [RFC4271-USEND-4](#rfc4271-usend-4) | The speaker does not advertise a route again if the UPDATE message would repeat the earlier one. |
| [RFC4271-USEND-5](#rfc4271-usend-5) | The speaker removes routes in the Loc-RIB that are marked unfeasible. |
| [RFC4271-USEND-6](#rfc4271-usend-6) | The speaker advertises changes to reachable destinations inside its own autonomous system by UPDATE messages. |
| [RFC4271-USEND-7](#rfc4271-usend-7) | The speaker does not advertise a route that does not fit into one UPDATE message. |
| [RFC4271-USEND-8](#rfc4271-usend-8) | The speaker may log an error when a route does not fit into an UPDATE message. |
| [RFC4271-RED-1](#rfc4271-red-1) | The Decision Process may reduce the information in the Adj-RIBs-Out by NLRI or by AS_PATH methods. |
| [RFC4271-RED-2](#rfc4271-red-2) | The speaker may reduce the NLRI in UPDATE messages by use of IP address prefixes. |
| [RFC4271-RED-3](#rfc4271-red-3) | The speaker may represent AS path information as AS_SEQUENCEs or as AS_SETs, which list each AS number once. |
| [RFC4271-SELC-1](#rfc4271-selc-1) | A new route with the local AS in its AS path is never better than another route. |
| [RFC4271-SELC-2](#rfc4271-selc-2) | An AS avoids the use of unstable routes. |
| [RFC4271-SELC-3](#rfc4271-selc-3) | An AS does not make rapid, spontaneous changes to its choice of route. |
| [RFC4271-ORIGR-1](#rfc4271-origr-1) | A BGP speaker may inject routes learned by other means into BGP. |
| [RFC4271-ORIGR-2](#rfc4271-origr-2) | A speaker that originates a route assigns its degree of preference by the Decision Process. |
| [RFC4271-ORIGR-3](#rfc4271-origr-3) | A speaker may distribute originated routes to other BGP speakers in the local AS. |
| [RFC4271-ORIGR-4](#rfc4271-origr-4) | Configuration controls whether the speaker distributes non-BGP routes within the AS by BGP. |

## OPS: Summary of operation, routes and the RIB

### RFC4271-OPS-1

**BGP speakers exchange network reachability information with each other.**

> "The primary function of a BGP speaking system is to exchange network
> reachability information with other BGP systems." — §3, `rfc4271.txt:365-366`

- Strength: description. Class: wire.
- Check idea: Open a BGP connection to the BGP speaker and observe that it sends UPDATE messages that carry reachability information.

### RFC4271-OPS-2

**A BGP speaker advertises to its peers only the routes that it uses itself.**

> "In the context of this document, we assume that a BGP speaker
> advertises to its peers only those routes that it uses itself (in
> this context, a BGP speaker is said to "use" a BGP route if it is the
> most preferred BGP route and is used in forwarding).  All other cases
> are outside the scope of this document." — §3, `rfc4271.txt:373-377`

- Strength: description. Class: end-to-end.
- Check idea: Give the BGP speaker two routes to one prefix. Observe that it advertises only the most preferred one, which it uses for forwarding.

### RFC4271-OPS-3

**BGP-4 supports advertising a set of destinations as an IP prefix and has no network class.**

> "These mechanisms
> include support for advertising a set of destinations as an IP prefix
> and eliminating the concept of a network "class" within BGP." — §3, `rfc4271.txt:407-409`

- Strength: description. Class: encoding.
- Check idea: Observe that every prefix in an UPDATE message has a length in bits and that no class rule changes the length.

### RFC4271-OPS-4

**BGP uses TCP as its transport protocol.**

> "BGP uses TCP [RFC793] as its transport protocol.  This eliminates the" — §3, `rfc4271.txt:426`

- Strength: description. Class: wire.
- Check idea: Observe that the BGP messages travel in the byte stream of a TCP connection.

### RFC4271-OPS-5

**A BGP speaker listens on TCP port 179.**

> "BGP listens on TCP port 179.  The" — §3, `rfc4271.txt:428`

- Strength: description. Class: wire.
- Check idea: Send a TCP SYN to port 179 of the BGP speaker. Observe that the speaker accepts the TCP connection.

### RFC4271-OPS-6

**Two systems form a TCP connection and exchange messages to open and confirm the connection parameters.**

> "A TCP connection is formed between two systems.  They exchange
> messages to open and confirm the connection parameters." — §3, `rfc4271.txt:433-434`

- Strength: description. Class: wire.
- Check idea: Observe a TCP connection between two BGP speakers. Observe that OPEN and KEEPALIVE messages follow the TCP handshake.

### RFC4271-OPS-7

**The initial data flow is the part of the routing table that the export policy allows.**

> "The initial data flow is the portion of the BGP routing table that is
> allowed by the export policy, called the Adj-Ribs-Out (see 3.2)." — §3, `rfc4271.txt:436-437`

- Strength: description. Class: end-to-end.
- Check idea: Start a session with an export policy that blocks one prefix. Observe that the initial UPDATE messages carry all allowed prefixes and not the blocked one.

### RFC4271-OPS-8

**A BGP speaker sends incremental updates when its routing tables change, and does not refresh the table periodically.**

> "Incremental updates are sent as the routing tables change.  BGP does
> not require a periodic refresh of the routing table.  To allow local" — §3, `rfc4271.txt:438-439`

- Strength: description. Class: wire.
- Check idea: Change one route after the session is up. Observe an UPDATE message for that route only. Observe no periodic repeat of the whole table.

### RFC4271-OPS-9

**A BGP speaker keeps the routes that its peers advertised, or uses Route Refresh, so that policy changes work without a connection reset.**

> "not require a periodic refresh of the routing table.  To allow local
> policy changes to have the correct effect without resetting any BGP
> connections, a BGP speaker SHOULD either (a) retain the current
> version of the routes advertised to it by all of its peers for the
> duration of the connection, or (b) make use of the Route Refresh
> extension [RFC2918]." — §3, `rfc4271.txt:439-444`

- Strength: should. Class: internal.
- Check idea: Change the local policy while the session is up. Observe that the new policy applies to the earlier received routes and that the BGP connection stays open.

### RFC4271-OPS-10

**KEEPALIVE messages can be sent periodically to show that the connection is live.**

> "KEEPALIVE messages may be sent periodically to ensure that the
> connection is live." — §3, `rfc4271.txt:455-456`

- Strength: description. Class: wire.
- Check idea: Leave the session idle. Observe that the BGP speaker sends KEEPALIVE messages.

### RFC4271-OPS-11

**A BGP speaker sends a NOTIFICATION message and closes the connection when it finds an error.**

> "connection is live.  NOTIFICATION messages are sent in response to
> errors or special conditions.  If a connection encounters an error
> condition, a NOTIFICATION message is sent and the connection is
> closed." — §3, `rfc4271.txt:456-459`

- Strength: description. Class: error-signal.
- Check idea: Send a malformed message to the BGP speaker. Observe a NOTIFICATION message and then the close of the TCP connection.

### RFC4271-OPS-12

**A consistent view of external routes inside an AS needs all BGP speakers of the AS to keep IBGP with each other.**

> "If a particular AS has multiple BGP speakers and is providing transit
> service for other ASes, then care must be taken to ensure a
> consistent view of routing within the AS.  A consistent view of the
> interior routes of the AS is provided by the IGP used within the AS.
> For the purpose of this document, it is assumed that a consistent
> view of the routes exterior to the AS is provided by having all BGP
> speakers within the AS maintain IBGP with each other." — §3, `rfc4271.txt:465-471`

- Strength: description. Class: end-to-end.
- Check idea: Connect three internal peers in one AS in a full mesh. Observe that an external route that one learns appears in all three.

### RFC4271-OPS-13

**A route pairs a set of destinations with path attributes; the destinations are one prefix in the NLRI and the path is in the path attributes of the same UPDATE message.**

> "For the purpose of this protocol, a route is defined as a unit of
> information that pairs a set of destinations with the attributes of a
> path to those destinations.  The set of destinations are systems
> whose IP addresses are contained in one IP address prefix that is
> carried in the Network Layer Reachability Information (NLRI) field of
> an UPDATE message, and the path is the information reported in the
> path attributes field of the same UPDATE message." — §3.1, `rfc4271.txt:480-486`

- Strength: description. Class: wire.
- Check idea: Send an UPDATE message with one NLRI prefix and path attributes. Observe that the BGP speaker treats the attributes as the path to that prefix.

### RFC4271-OPS-14

**Routes are advertised in UPDATE messages, and one UPDATE message can carry several prefixes that share path attributes.**

> "Routes are advertised between BGP speakers in UPDATE messages.
> Multiple routes that have the same path attributes can be advertised
> in a single UPDATE message by including multiple prefixes in the NLRI
> field of the UPDATE message." — §3.1, `rfc4271.txt:488-491`

- Strength: description. Class: wire.
- Check idea: Make the BGP speaker advertise two routes with equal path attributes. Observe that one UPDATE message can hold both prefixes in the NLRI field.

### RFC4271-OPS-15

**Routes are stored in the Adj-RIBs-In, the Loc-RIB and the Adj-RIBs-Out.**

> "Routes are stored in the Routing Information Bases (RIBs): namely,
> the Adj-RIBs-In, the Loc-RIB, and the Adj-RIBs-Out, as described in
> Section 3.2." — §3.1, `rfc4271.txt:493-495`

- Strength: description. Class: internal.
- Check idea: Receive a route. Observe it in the Adj-RIB-In, then in the Loc-RIB after selection, then in the Adj-RIB-Out when the speaker advertises it.

### RFC4271-OPS-16

**A BGP speaker may add to or change the path attributes of a received route before it advertises the route.**

> "If a BGP speaker chooses to advertise a previously received route, it
> MAY add to, or modify, the path attributes of the route before
> advertising it to a peer." — §3.1, `rfc4271.txt:497-499`

- Strength: may. Class: end-to-end.
- Check idea: Let the BGP speaker re-advertise a received route to an external peer. Observe the path attributes in the outgoing UPDATE message and compare them with the received ones.

### RFC4271-OPS-17

**A BGP speaker can withdraw a route by advertising its prefix in the Withdrawn Routes field of an UPDATE message.**

> "BGP provides mechanisms by which a BGP speaker can inform its peers
> that a previously advertised route is no longer available for use.
> There are three methods by which a given BGP speaker can indicate
> that a route has been withdrawn from service:
> 
> a) the IP prefix that expresses the destination for a previously
> advertised route can be advertised in the WITHDRAWN ROUTES
> field in the UPDATE message, thus marking the associated route
> as being no longer available for use," — §3.1, `rfc4271.txt:511-519`

- Strength: description. Class: wire.
- Check idea: Withdraw one route. Observe an UPDATE message that holds the prefix in the Withdrawn Routes field.

### RFC4271-OPS-18

**A BGP speaker can withdraw a route by advertising a replacement route with the same NLRI.**

> "b) a replacement route with the same NLRI can be advertised, or" — §3.1, `rfc4271.txt:521`

- Strength: description. Class: wire.
- Check idea: Advertise a route, then advertise a route to the same prefix with other attributes. Observe that the second UPDATE message replaces the first.

### RFC4271-OPS-19

**Closing the BGP connection removes all routes that the two speakers advertised to each other.**

> "c) the BGP speaker connection can be closed, which implicitly
> removes all routes the pair of speakers had advertised to each
> other from service." — §3.1, `rfc4271.txt:523-525`

- Strength: description. Class: end-to-end.
- Check idea: Close the BGP connection. Observe that the routes learned from that peer leave the Adj-RIB-In and the Loc-RIB.

### RFC4271-OPS-20

**A BGP speaker changes the attributes of a route by advertising a replacement route with the same prefix.**

> "Changing the attribute(s) of a route is accomplished by advertising a
> replacement route.  The replacement route carries new (changed)
> attributes and has the same address prefix as the original route." — §3.1, `rfc4271.txt:527-529`

- Strength: description. Class: wire.
- Check idea: Change one attribute of a route. Observe an UPDATE message with the same prefix and the new attribute value.

### RFC4271-OPS-21

**The Adj-RIBs-In stores routing information that inbound UPDATE messages carried, as input to the Decision Process.**

> "a) Adj-RIBs-In: The Adj-RIBs-In stores routing information learned
> from inbound UPDATE messages that were received from other BGP
> speakers.  Their contents represent routes that are available
> as input to the Decision Process." — §3.2, `rfc4271.txt:536-539`

- Strength: description. Class: internal.
- Check idea: Receive an UPDATE message. Observe the route in the Adj-RIB-In before and after the Decision Process.

### RFC4271-OPS-22

**The Loc-RIB holds the routes that the Decision Process selected from the Adj-RIBs-In by local policy.**

> "b) Loc-RIB: The Loc-RIB contains the local routing information the
> BGP speaker selected by applying its local policies to the
> routing information contained in its Adj-RIBs-In.  These are
> the routes that will be used by the local BGP speaker.  The" — §3.2, `rfc4271.txt:541-544`

- Strength: description. Class: internal.
- Check idea: Receive two routes to one prefix. Observe that the Loc-RIB holds the route that local policy selects.

### RFC4271-OPS-23

**The next hop of each route in the Loc-RIB is resolvable through the Routing Table of the local BGP speaker.**

> "the routes that will be used by the local BGP speaker.  The
> next hop for each of these routes MUST be resolvable via the
> local BGP speaker's Routing Table." — §3.2, `rfc4271.txt:544-546`

- Strength: must. Class: end-to-end.
- Check idea: Advertise a route with a next hop that the Routing Table cannot resolve. Observe that the BGP speaker does not put the route in the Loc-RIB.

### RFC4271-OPS-24

**The Adj-RIBs-Out stores the information that the speaker selected to advertise to its peers.**

> "c) Adj-RIBs-Out: The Adj-RIBs-Out stores information the local BGP
> speaker selected for advertisement to its peers.  The routing
> information stored in the Adj-RIBs-Out will be carried in the
> local BGP speaker's UPDATE messages and advertised to its
> peers." — §3.2, `rfc4271.txt:548-552`

- Strength: description. Class: internal.
- Check idea: Observe that each UPDATE message the speaker sends holds information from the Adj-RIB-Out for that peer.

### RFC4271-OPS-25

**An implementation does not need three separate copies of the routing information.**

> "Although the conceptual model distinguishes between Adj-RIBs-In,
> Loc-RIB, and Adj-RIBs-Out, this neither implies nor requires that an
> implementation must maintain three separate copies of the routing
> information.  The choice of implementation (for example, 3 copies of
> the information vs 1 copy with pointers) is not constrained by the
> protocol." — §3.2, `rfc4271.txt:571-576`

- Strength: description. Class: internal.
- Check idea: No check on the wire. A test reads the Adj-RIB-In, the Loc-RIB and the Adj-RIB-Out and sees the same results for any storage choice.

### RFC4271-OPS-26

**Whether a BGP route enters the Routing Table, and whether it overrides a route from another source, is a local policy decision.**

> "Whether a
> specific BGP route should be installed in the Routing Table, and
> whether a BGP route should override a route to the same destination
> installed by another source, is a local policy decision, and is not
> specified in this document.  In addition to actual packet forwarding," — §3.2, `rfc4271.txt:582-586`

- Strength: description. Class: end-to-end.
- Check idea: Give the speaker a BGP route and a static route to one prefix. Observe that the choice follows local policy.

### RFC4271-OPS-27

**The Routing Table resolves the next-hop addresses of BGP updates.**

> "In addition to actual packet forwarding,
> the Routing Table is used for resolution of the next-hop addresses
> specified in BGP updates (see Section 5.1.3)." — §3.2, `rfc4271.txt:586-588`

- Strength: description. Class: end-to-end.
- Check idea: Send an UPDATE message with a next hop that has an IGP route. Observe that the speaker uses that route to resolve the next hop.

## HDR: The message header

### RFC4271-HDR-1

**A BGP speaker processes a message only after it receives the whole message.**

> "A message is processed
> only after it is entirely received.  The maximum message size is 4096" — §4, `rfc4271.txt:594-595`

- Strength: description. Class: wire.
- Check idea: Send a message in two TCP segments with a pause between them. Observe that the BGP speaker reacts only after the second segment.

### RFC4271-HDR-2

**All implementations support a maximum message size of 4096 octets.**

> "The maximum message size is 4096
> octets.  All implementations are required to support this maximum
> message size.  The smallest message that may be sent consists of a" — §4, `rfc4271.txt:595-597`

- Strength: must. Class: wire.
- Check idea: Send a valid 4096-octet UPDATE message. Observe that the BGP speaker accepts and processes it.

### RFC4271-HDR-3

**The smallest message is a BGP header without data, 19 octets long.**

> "The smallest message that may be sent consists of a
> BGP header without a data portion (19 octets)." — §4, `rfc4271.txt:597-598`

- Strength: description. Class: encoding.
- Check idea: Send a KEEPALIVE message of 19 octets. Observe that the BGP speaker accepts it.

### RFC4271-HDR-4

**All multi-octet fields use network byte order.**

> "All multi-octet fields are in network byte order." — §4, `rfc4271.txt:600`

- Strength: description. Class: encoding.
- Check idea: Observe any multi-octet field in a message, for example Length, and check that the most significant octet comes first.

### RFC4271-HDR-5

**Each message has a fixed-size header, with an optional data portion that depends on the message type.**

> "Each message has a fixed-size header.  There may or may not be a data
> portion following the header, depending on the message type.  The" — §4.1, `rfc4271.txt:625-626`

- Strength: description. Class: encoding.
- Check idea: Observe that every message on the connection starts with the same 19-octet header.

### RFC4271-HDR-6

**The Marker field is 16 octets wide, is the first field of the header, and is all ones.**

> "This 16-octet field is included for compatibility; it MUST be
> set to all ones." — §4.1, `rfc4271.txt:645-646`

- Strength: must. Class: wire.
- Check idea: Observe the first 16 octets of each message and check that all bits are 1.

### RFC4271-HDR-7

**The Length field is a 2-octet unsigned integer that gives the total message length, header included.**

> "This 2-octet unsigned integer indicates the total length of the
> message, including the header in octets.  Thus, it allows one
> to locate the (Marker field of the) next message in the TCP
> stream." — §4.1, `rfc4271.txt:650-653`

- Strength: description. Class: encoding.
- Check idea: Observe that the Length field of each message equals the number of octets from the Marker to the end of the message.

### RFC4271-HDR-8

**The value of the Length field is at least 19 and at most 4096.**

> "The value of the Length field MUST always be at least
> 19 and no greater than 4096," — §4.1, `rfc4271.txt:653-654`

- Strength: must. Class: wire.
- Check idea: Send a message with a Length of 18 and then one with 4097. Observe that the BGP speaker refuses each one.

### RFC4271-HDR-9

**The Length field can have a tighter range that depends on the message type.**

> "and MAY be further constrained,
> depending on the message type." — §4.1, `rfc4271.txt:654-655`

- Strength: may. Class: wire.
- Check idea: Send a KEEPALIVE message with a Length above 19. Observe that the BGP speaker refuses it.

### RFC4271-HDR-10

**A message has no padding after its data.**

> ""padding" of extra data after
> the message is not allowed." — §4.1, `rfc4271.txt:655-656`

- Strength: description. Class: wire.
- Check idea: Observe that no octets follow the last field of any message. Check that the next Marker follows at once.

### RFC4271-HDR-11

**The Length field has the smallest value that the content of the message needs.**

> "Therefore, the Length field MUST
> have the smallest value required, given the rest of the
> message." — §4.1, `rfc4271.txt:656-658`

- Strength: must. Class: wire.
- Check idea: Observe each message and check that its Length equals the sum of the sizes of its fields.

### RFC4271-HDR-12

**The Type field is a 1-octet unsigned integer that gives the message type code, after the Length field.**

> "This 1-octet unsigned integer indicates the type code of the
> message." — §4.1, `rfc4271.txt:662-663`

- Strength: description. Class: encoding.
- Check idea: Observe that the octet that follows the Length field holds the type code.

### RFC4271-HDR-13

**Type code 1 means OPEN.**

> "1 - OPEN" — §4.1, `rfc4271.txt:665`

- Strength: description. Class: wire.
- Check idea: Observe the first message that each side sends. Check that its Type field is 1.

### RFC4271-HDR-14

**Type code 2 means UPDATE.**

> "2 - UPDATE" — §4.1, `rfc4271.txt:666`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message and check that its Type field is 2.

### RFC4271-HDR-15

**Type code 3 means NOTIFICATION.**

> "3 - NOTIFICATION" — §4.1, `rfc4271.txt:667`

- Strength: description. Class: wire.
- Check idea: Observe a NOTIFICATION message and check that its Type field is 3.

### RFC4271-HDR-16

**Type code 4 means KEEPALIVE.**

> "4 - KEEPALIVE" — §4.1, `rfc4271.txt:668`

- Strength: description. Class: wire.
- Check idea: Observe a KEEPALIVE message and check that its Type field is 4.

## OPEN: The OPEN message

### RFC4271-OPEN-1

**The first message that each side sends after the TCP connection opens is an OPEN message.**

> "After a TCP connection is established, the first message sent by each
> side is an OPEN message." — §4.2, `rfc4271.txt:681-682`

- Strength: description. Class: wire.
- Check idea: Open a TCP connection to the BGP speaker. Observe that the first BGP message that it sends is an OPEN message.

### RFC4271-OPEN-2

**The speaker sends back a KEEPALIVE message to confirm an acceptable OPEN message.**

> "If the OPEN message is acceptable, a
> KEEPALIVE message confirming the OPEN is sent back." — §4.2, `rfc4271.txt:682-683`

- Strength: description. Class: wire.
- Check idea: Send an acceptable OPEN message. Observe a KEEPALIVE message from the BGP speaker.

### RFC4271-OPEN-3

**The Version field is 1 octet and its value is 4.**

> "This 1-octet unsigned integer indicates the protocol version
> number of the message.  The current BGP version number is 4." — §4.2, `rfc4271.txt:708-709`

- Strength: description. Class: wire.
- Check idea: Observe the OPEN message of the BGP speaker. Check that the octet after the header is 4.

### RFC4271-OPEN-4

**The My Autonomous System field is 2 octets and holds the AS number of the sender.**

> "This 2-octet unsigned integer indicates the Autonomous System
> number of the sender." — §4.2, `rfc4271.txt:713-714`

- Strength: description. Class: wire.
- Check idea: Observe the OPEN message and check that the field holds the configured AS number of the sender.

### RFC4271-OPEN-5

**The Hold Time field is 2 octets and holds the number of seconds that the sender proposes for the Hold Timer.**

> "This 2-octet unsigned integer indicates the number of seconds
> the sender proposes for the value of the Hold Timer." — §4.2, `rfc4271.txt:718-719`

- Strength: description. Class: wire.
- Check idea: Configure a Hold Time on the speaker. Observe that the Hold Time field of its OPEN message equals this value.

### RFC4271-OPEN-6

**On receipt of an OPEN message, the BGP speaker sets its Hold Timer to the smaller of its configured Hold Time and the received Hold Time.**

> "Upon
> receipt of an OPEN message, a BGP speaker MUST calculate the
> value of the Hold Timer by using the smaller of its configured
> Hold Time and the Hold Time received in the OPEN message.  The" — §4.2, `rfc4271.txt:719-722`

- Strength: must. Class: internal.
- Check idea: Send an OPEN message with a Hold Time that differs from the configured one. Observe that the session stops after the smaller time without a message.

### RFC4271-OPEN-7

**The Hold Time is zero or at least three seconds.**

> "The
> Hold Time MUST be either zero or at least three seconds." — §4.2, `rfc4271.txt:722-723`

- Strength: must. Class: wire.
- Check idea: Observe the Hold Time field of the OPEN message of the BGP speaker. Check that it is 0 or at least 3.

### RFC4271-OPEN-8

**An implementation may reject a connection because of the Hold Time.**

> "An
> implementation MAY reject connections on the basis of the Hold
> Time." — §4.2, `rfc4271.txt:723-724`, `rfc4271.txt:735`

- Strength: may. Class: error-signal.
- Check idea: Send an OPEN message with a Hold Time that the speaker does not accept. Observe a NOTIFICATION message or a close of the connection.

### RFC4271-OPEN-9

**The calculated Hold Time is the maximum number of seconds between successive KEEPALIVE or UPDATE messages from the sender.**

> "The calculated value indicates the maximum number of
> seconds that may elapse between the receipt of successive
> KEEPALIVE and/or UPDATE messages from the sender." — §4.2, `rfc4271.txt:735-737`

- Strength: description. Class: internal.
- Check idea: Stay silent for longer than the calculated Hold Time. Observe that the BGP speaker closes the connection.

### RFC4271-OPEN-10

**The BGP Identifier field is 4 octets and holds the BGP Identifier of the sender.**

> "This 4-octet unsigned integer indicates the BGP Identifier of
> the sender." — §4.2, `rfc4271.txt:741-742`

- Strength: description. Class: wire.
- Check idea: Observe the OPEN message and check that the field holds the BGP Identifier of the sender.

### RFC4271-OPEN-11

**A BGP speaker sets its BGP Identifier to an IP address that is assigned to it.**

> "A given BGP speaker sets the value of its BGP
> Identifier to an IP address that is assigned to that BGP
> speaker.  The value of the BGP Identifier is determined upon" — §4.2, `rfc4271.txt:742-744`

- Strength: description. Class: wire.
- Check idea: Observe the BGP Identifier of the speaker and check that it equals an IP address of the speaker.

### RFC4271-OPEN-12

**The BGP Identifier is set at startup and is the same for every local interface and BGP peer.**

> "The value of the BGP Identifier is determined upon
> startup and is the same for every local interface and BGP peer." — §4.2, `rfc4271.txt:744-745`

- Strength: description. Class: wire.
- Check idea: Open sessions with two peers. Observe that the BGP Identifier in both OPEN messages is the same.

### RFC4271-OPEN-13

**The Optional Parameters Length field is 1 octet and holds the total length of the Optional Parameters field in octets.**

> "This 1-octet unsigned integer indicates the total length of the
> Optional Parameters field in octets." — §4.2, `rfc4271.txt:749-750`

- Strength: description. Class: wire.
- Check idea: Observe an OPEN message with Optional Parameters. Check that the field equals the number of octets of the Optional Parameters field.

### RFC4271-OPEN-14

**A value of zero in the Optional Parameters Length field means that no Optional Parameters are present.**

> "If the value of this
> field is zero, no Optional Parameters are present." — §4.2, `rfc4271.txt:750-751`

- Strength: description. Class: wire.
- Check idea: Observe an OPEN message with the value zero. Check that no octets follow the field.

### RFC4271-OPEN-15

**The Optional Parameters field is a list of parameters, each encoded as Parameter Type, Parameter Length and Parameter Value.**

> "This field contains a list of optional parameters, in which
> each parameter is encoded as a <Parameter Type, Parameter
> Length, Parameter Value> triplet." — §4.2, `rfc4271.txt:755-757`

- Strength: description. Class: encoding.
- Check idea: Observe an OPEN message with one Optional Parameter. Check that it holds a type octet, a length octet and a value.

### RFC4271-OPEN-16

**The Parameter Type is a one-octet field that identifies the parameter.**

> "Parameter Type is a one octet field that unambiguously
> identifies individual parameters." — §4.2, `rfc4271.txt:765-766`

- Strength: description. Class: encoding.
- Check idea: Observe the first octet of an Optional Parameter and check that it holds the type code.

### RFC4271-OPEN-17

**The Parameter Length is a one-octet field that holds the length of the Parameter Value in octets.**

> "Parameter Length is a one
> octet field that contains the length of the Parameter Value
> field in octets.  Parameter Value is a variable length field" — §4.2, `rfc4271.txt:766-768`

- Strength: description. Class: encoding.
- Check idea: Observe an Optional Parameter and check that its length octet equals the size of its value.

### RFC4271-OPEN-18

**The Parameter Value has variable length and depends on the Parameter Type.**

> "Parameter Value is a variable length field
> that is interpreted according to the value of the Parameter
> Type field." — §4.2, `rfc4271.txt:768-770`

- Strength: description. Class: encoding.
- Check idea: Observe Optional Parameters of two types. Check that the value is read by the rules of its type.

### RFC4271-OPEN-19

**The minimum length of an OPEN message is 29 octets, header included.**

> "The minimum length of the OPEN message is 29 octets (including the
> message header)." — §4.2, `rfc4271.txt:774-775`

- Strength: description. Class: encoding.
- Check idea: Observe an OPEN message without Optional Parameters. Check that its Length field is 29.

## UPD: The UPDATE message

### RFC4271-UPD-1

**UPDATE messages transfer routing information between BGP peers.**

> "UPDATE messages are used to transfer routing information between BGP
> peers." — §4.3, `rfc4271.txt:779-780`

- Strength: description. Class: wire.
- Check idea: Change a route on one peer. Observe an UPDATE message to the other peer.

### RFC4271-UPD-2

**An UPDATE message advertises feasible routes that share path attributes, or withdraws unfeasible routes.**

> "An UPDATE message is used to advertise feasible routes that share
> common path attributes to a peer, or to withdraw multiple unfeasible
> routes from service (see 3.1)." — §4.3, `rfc4271.txt:794-796`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message that advertises routes and one that withdraws routes.

### RFC4271-UPD-3

**An UPDATE message can advertise a feasible route and withdraw unfeasible routes at the same time.**

> "An UPDATE message MAY simultaneously
> advertise a feasible route and withdraw multiple unfeasible routes
> from service.  The UPDATE message always includes the fixed-size BGP" — §4.3, `rfc4271.txt:796-798`

- Strength: may. Class: wire.
- Check idea: Make the speaker advertise one route and withdraw another at once. Observe that one UPDATE message can hold both.

### RFC4271-UPD-4

**An UPDATE message always has the BGP header, and some of the other fields can be absent.**

> "The UPDATE message always includes the fixed-size BGP
> header, and also includes the other fields, as shown below (note,
> some of the shown fields may not be present in every UPDATE message):" — §4.3, `rfc4271.txt:798-800`

- Strength: description. Class: encoding.
- Check idea: Observe an UPDATE message that withdraws only. Check the header is present and some fields are absent.

### RFC4271-UPD-5

**The Withdrawn Routes Length field is 2 octets and holds the length of the Withdrawn Routes field in octets.**

> "This 2-octets unsigned integer indicates the total length of
> the Withdrawn Routes field in octets." — §4.3, `rfc4271.txt:816-817`

- Strength: description. Class: encoding.
- Check idea: Observe an UPDATE message and check that the field equals the size of the Withdrawn Routes field.

### RFC4271-UPD-6

**The value of the Withdrawn Routes Length field lets a receiver find the length of the NLRI field.**

> "Its value allows the
> length of the Network Layer Reachability Information field to
> be determined, as specified below." — §4.3, `rfc4271.txt:817-819`

- Strength: description. Class: encoding.
- Check idea: Send an UPDATE message and check that the receiver finds the NLRI by use of this value.

### RFC4271-UPD-7

**A Withdrawn Routes Length of zero means that no routes are withdrawn and the Withdrawn Routes field is absent.**

> "A value of 0 indicates that no routes are being withdrawn from
> service, and that the WITHDRAWN ROUTES field is not present in
> this UPDATE message." — §4.3, `rfc4271.txt:821-823`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message that only advertises. Check that the field is 0 and no withdrawn prefix follows.

### RFC4271-UPD-8

**The Withdrawn Routes field is a variable-length list of prefixes, each encoded as a length and a prefix.**

> "This is a variable-length field that contains a list of IP
> address prefixes for the routes that are being withdrawn from
> service.  Each IP address prefix is encoded as a 2-tuple of the
> form <length, prefix>, whose fields are described below:" — §4.3, `rfc4271.txt:827-830`

- Strength: description. Class: encoding.
- Check idea: Withdraw two prefixes. Observe two length-and-prefix tuples in the field.

### RFC4271-UPD-9

**The Length of a withdrawn prefix is 1 octet and gives the prefix length in bits; zero means all addresses with a prefix of zero octets.**

> "The Length field indicates the length in bits of the IP
> address prefix.  A length of zero indicates a prefix that
> matches all IP addresses (with prefix, itself, of zero
> octets)." — §4.3, `rfc4271.txt:851-854`

- Strength: description. Class: encoding.
- Check idea: Withdraw a prefix with length 24 and then one with length 0. Observe Length 24 with 3 prefix octets, then Length 0 with none.

### RFC4271-UPD-10

**The Prefix of a withdrawn prefix holds the prefix and the fewest trailing bits that end the field on an octet boundary.**

> "The Prefix field contains an IP address prefix, followed by
> the minimum number of trailing bits needed to make the end
> of the field fall on an octet boundary." — §4.3, `rfc4271.txt:858-860`

- Strength: description. Class: encoding.
- Check idea: Withdraw a prefix with length 20. Observe a Prefix field of 3 octets with 4 trailing bits.

### RFC4271-UPD-11

**The value of the trailing bits of a withdrawn prefix is irrelevant.**

> "Note that the value
> of trailing bits is irrelevant." — §4.3, `rfc4271.txt:860-861`

- Strength: description. Class: wire.
- Check idea: Send two withdrawals of one prefix with different trailing bits. Observe that the speaker treats both as the same prefix.

### RFC4271-UPD-12

**The Total Path Attribute Length field is 2 octets and holds the length of the Path Attributes field in octets.**

> "This 2-octet unsigned integer indicates the total length of the
> Path Attributes field in octets." — §4.3, `rfc4271.txt:865-866`

- Strength: description. Class: encoding.
- Check idea: Observe an UPDATE message and check that the field equals the size of the Path Attributes field.

### RFC4271-UPD-13

**The value of the Total Path Attribute Length field lets a receiver find the length of the NLRI field.**

> "Its value allows the length
> of the Network Layer Reachability field to be determined as
> specified below." — §4.3, `rfc4271.txt:866-868`

- Strength: description. Class: encoding.
- Check idea: Send an UPDATE message and check that the receiver finds the NLRI by use of this value.

### RFC4271-UPD-14

**A Total Path Attribute Length of zero means that neither the NLRI nor the Path Attributes are present.**

> "A value of 0 indicates that neither the Network Layer
> Reachability Information field nor the Path Attribute field is
> present in this UPDATE message." — §4.3, `rfc4271.txt:870-872`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message that only withdraws. Check that the field is 0 and nothing follows the Withdrawn Routes.

### RFC4271-UPD-15

**Every UPDATE message has a Path Attributes field, except one that carries only withdrawn routes.**

> "A variable-length sequence of path attributes is present in
> every UPDATE message, except for an UPDATE message that carries
> only the withdrawn routes." — §4.3, `rfc4271.txt:876-878`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message that advertises a route and check that path attributes are present.

### RFC4271-UPD-16

**Each path attribute is a triple of attribute type, attribute length and attribute value.**

> "Each path attribute is a triple
> <attribute type, attribute length, attribute value> of variable
> length." — §4.3, `rfc4271.txt:878-880`

- Strength: description. Class: encoding.
- Check idea: Observe a path attribute and check that it holds a type, a length and a value in this order.

### RFC4271-UPD-17

**The Attribute Type is two octets: the Attribute Flags octet and then the Attribute Type Code octet.**

> "Attribute Type is a two-octet field that consists of the
> Attribute Flags octet, followed by the Attribute Type Code
> octet." — §4.3, `rfc4271.txt:882-884`

- Strength: description. Class: encoding.
- Check idea: Observe a path attribute and check that the first octet holds the flags and the second the type code.

### RFC4271-UPD-18

**The high-order bit of the Attribute Flags octet is the Optional bit: 1 means optional and 0 means well-known.**

> "The high-order bit (bit 0) of the Attribute Flags octet is the
> Optional bit.  It defines whether the attribute is optional (if
> set to 1) or well-known (if set to 0)." — §4.3, `rfc4271.txt:892-894`

- Strength: description. Class: encoding.
- Check idea: Observe an ORIGIN attribute and an AGGREGATOR attribute. Check that the bit is 0 and 1.

### RFC4271-UPD-19

**The second bit of the Attribute Flags octet is the Transitive bit: 1 means transitive and 0 means non-transitive for an optional attribute.**

> "The second high-order bit (bit 1) of the Attribute Flags octet
> is the Transitive bit.  It defines whether an optional
> attribute is transitive (if set to 1) or non-transitive (if set
> to 0)." — §4.3, `rfc4271.txt:903-906`

- Strength: description. Class: encoding.
- Check idea: Observe a MULTI_EXIT_DISC attribute and an AGGREGATOR attribute. Check that the bit is 0 and 1.

### RFC4271-UPD-20

**The Transitive bit is 1 for well-known attributes.**

> "For well-known attributes, the Transitive bit MUST be set to 1." — §4.3, `rfc4271.txt:908`

- Strength: must. Class: encoding.
- Check idea: Observe the well-known attributes ORIGIN, AS_PATH and NEXT_HOP. Check that the Transitive bit is 1.

### RFC4271-UPD-21

**The third bit of the Attribute Flags octet is the Partial bit: 1 means partial and 0 means complete for an optional transitive attribute.**

> "The third high-order bit (bit 2) of the Attribute Flags octet
> is the Partial bit.  It defines whether the information
> contained in the optional transitive attribute is partial (if
> set to 1) or complete (if set to 0)." — §4.3, `rfc4271.txt:911-914`

- Strength: description. Class: encoding.
- Check idea: Pass an optional transitive attribute through a speaker that does not know it. Observe the Partial bit set to 1.

### RFC4271-UPD-22

**The Partial bit is 0 for well-known attributes and for optional non-transitive attributes.**

> "For well-known attributes
> and for optional non-transitive attributes, the Partial bit
> MUST be set to 0." — §4.3, `rfc4271.txt:914-916`

- Strength: must. Class: encoding.
- Check idea: Observe a well-known attribute and a MULTI_EXIT_DISC attribute. Check that the Partial bit is 0.

### RFC4271-UPD-23

**The fourth bit of the Attribute Flags octet is the Extended Length bit: 0 means a one-octet Attribute Length and 1 means two octets.**

> "The fourth high-order bit (bit 3) of the Attribute Flags octet
> is the Extended Length bit.  It defines whether the Attribute
> Length is one octet (if set to 0) or two octets (if set to 1)." — §4.3, `rfc4271.txt:918-920`

- Strength: description. Class: encoding.
- Check idea: Observe an attribute with a value longer than 255 octets. Check that the bit is 1 and that the length has two octets.

### RFC4271-UPD-24

**A sender sets the four low-order bits of the Attribute Flags octet to zero.**

> "The lower-order four bits of the Attribute Flags octet are
> unused.  They MUST be zero when sent" — §4.3, `rfc4271.txt:922-923`

- Strength: must. Class: encoding.
- Check idea: Observe the Attribute Flags octet of each sent attribute. Check that the low four bits are 0.

### RFC4271-UPD-25

**A receiver ignores the four low-order bits of the Attribute Flags octet.**

> "and MUST be ignored when
> received." — §4.3, `rfc4271.txt:923-924`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message with non-zero low bits in a flags octet. Observe that the speaker treats the attribute as if the bits were 0.

### RFC4271-UPD-26

**The Attribute Type Code octet holds the attribute type code.**

> "The Attribute Type Code octet contains the Attribute Type Code." — §4.3, `rfc4271.txt:926`

- Strength: description. Class: encoding.
- Check idea: Observe an attribute and check that the second octet of its type is the type code.

### RFC4271-UPD-27

**With the Extended Length bit at 0, the third octet of the path attribute holds the length of the attribute data.**

> "If the Extended Length bit of the Attribute Flags octet is set
> to 0, the third octet of the Path Attribute contains the length
> of the attribute data in octets." — §4.3, `rfc4271.txt:930-932`

- Strength: description. Class: encoding.
- Check idea: Observe an attribute with the bit at 0. Check that the third octet is the data length.

### RFC4271-UPD-28

**With the Extended Length bit at 1, the third and fourth octets hold the length of the attribute data.**

> "If the Extended Length bit of the Attribute Flags octet is set
> to 1, the third and fourth octets of the path attribute contain
> the length of the attribute data in octets." — §4.3, `rfc4271.txt:934-936`

- Strength: description. Class: encoding.
- Check idea: Observe an attribute with the bit at 1. Check that the third and fourth octets are the data length.

### RFC4271-UPD-29

**The remaining octets of a path attribute are the attribute value, read by the flags and the type code.**

> "The remaining octets of the Path Attribute represent the
> attribute value and are interpreted according to the Attribute
> Flags and the Attribute Type Code." — §4.3, `rfc4271.txt:959-962`

- Strength: description. Class: encoding.
- Check idea: Observe an attribute and check that the octets after the length are the value.

### RFC4271-UPD-30

**ORIGIN has type code 1.**

> "a) ORIGIN (Type Code 1):" — §4.3, `rfc4271.txt:964`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message with an advertised route and check that the ORIGIN attribute has type code 1.

### RFC4271-UPD-31

**ORIGIN is a well-known mandatory attribute that defines the origin of the path information.**

> "ORIGIN is a well-known mandatory attribute that defines the
> origin of the path information.  The data octet can assume" — §4.3, `rfc4271.txt:966-967`

- Strength: description. Class: wire.
- Check idea: Send an UPDATE message with NLRI and without ORIGIN. Observe an error response.

### RFC4271-UPD-32

**The ORIGIN data octet holds 0, 1 or 2.**

> "The data octet can assume
> the following values:" — §4.3, `rfc4271.txt:967-968`

- Strength: description. Class: encoding.
- Check idea: Observe the ORIGIN attribute and check that its value is one octet with 0, 1 or 2.

### RFC4271-UPD-33

**ORIGIN value 0 means IGP: the NLRI is interior to the originating AS.**

> "0         IGP - Network Layer Reachability Information
> is interior to the originating AS" — §4.3, `rfc4271.txt:972-973`

- Strength: description. Class: wire.
- Check idea: Originate a route from an interior source. Observe ORIGIN value 0.

### RFC4271-UPD-34

**ORIGIN value 1 means EGP: the NLRI was learned through the EGP protocol.**

> "1         EGP - Network Layer Reachability Information
> learned via the EGP protocol [RFC904]" — §4.3, `rfc4271.txt:975-976`

- Strength: description. Class: wire.
- Check idea: Originate a route that EGP learned. Observe ORIGIN value 1.

### RFC4271-UPD-35

**ORIGIN value 2 means INCOMPLETE: the NLRI was learned by some other means.**

> "2         INCOMPLETE - Network Layer Reachability
> Information learned by some other means" — §4.3, `rfc4271.txt:978-979`

- Strength: description. Class: wire.
- Check idea: Originate a route learned by other means. Observe ORIGIN value 2.

### RFC4271-UPD-36

**AS_PATH has type code 2.**

> "b) AS_PATH (Type Code 2):" — §4.3, `rfc4271.txt:983`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message and check that the AS_PATH attribute has type code 2.

### RFC4271-UPD-37

**AS_PATH is a well-known mandatory attribute made of a sequence of AS path segments, each a path segment type, length and value.**

> "AS_PATH is a well-known mandatory attribute that is composed
> of a sequence of AS path segments.  Each AS path segment is
> represented by a triple <path segment type, path segment
> length, path segment value>." — §4.3, `rfc4271.txt:985-988`

- Strength: description. Class: wire.
- Check idea: Observe AS_PATH and check that it holds segments of type, length and value. Send NLRI without AS_PATH and observe an error response.

### RFC4271-UPD-38

**The path segment type is a 1-octet field.**

> "The path segment type is a 1-octet length field with the" — §4.3, `rfc4271.txt:990`

- Strength: description. Class: encoding.
- Check idea: Observe an AS_PATH segment and check that its first octet is the type.

### RFC4271-UPD-39

**Path segment type 1 means AS_SET, an unordered set of the ASes that the route traversed.**

> "1         AS_SET: unordered set of ASes a route in the
> UPDATE message has traversed" — §4.3, `rfc4271.txt:995-996`

- Strength: description. Class: wire.
- Check idea: Aggregate two routes with different paths. Observe a segment of type 1.

### RFC4271-UPD-40

**Path segment type 2 means AS_SEQUENCE, an ordered set of the ASes that the route traversed.**

> "2         AS_SEQUENCE: ordered set of ASes a route in
> the UPDATE message has traversed" — §4.3, `rfc4271.txt:998-999`

- Strength: description. Class: wire.
- Check idea: Advertise a route to an external peer. Observe a segment of type 2.

### RFC4271-UPD-41

**The path segment length is 1 octet and counts ASes, not octets.**

> "The path segment length is a 1-octet length field,
> containing the number of ASes (not the number of octets) in
> the path segment value field." — §4.3, `rfc4271.txt:1001-1003`

- Strength: description. Class: encoding.
- Check idea: Observe a segment with three ASes. Check that its length octet is 3, not 6.

### RFC4271-UPD-42

**The path segment value holds one or more AS numbers, each of 2 octets.**

> "The path segment value field contains one or more AS
> numbers, each encoded as a 2-octet length field." — §4.3, `rfc4271.txt:1005-1006`

- Strength: description. Class: encoding.
- Check idea: Observe a segment with two ASes. Check that the value has 4 octets.

### RFC4271-UPD-43

**NEXT_HOP has type code 3.**

> "c) NEXT_HOP (Type Code 3):" — §4.3, `rfc4271.txt:1017`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message with an advertised route and check that the NEXT_HOP attribute has type code 3.

### RFC4271-UPD-44

**NEXT_HOP is a well-known mandatory attribute.**

> "This is a well-known mandatory attribute that defines the" — §4.3, `rfc4271.txt:1019-1020`

- Strength: description. Class: wire.
- Check idea: Send NLRI without NEXT_HOP. Observe an error response.

### RFC4271-UPD-45

**NEXT_HOP holds the unicast IP address of the router to use as next hop to the NLRI destinations.**

> "(unicast) IP address of the router that SHOULD be used as
> the next hop to the destinations listed in the Network Layer
> Reachability Information field of the UPDATE message." — §4.3, `rfc4271.txt:1020-1022`

- Strength: should. Class: wire.
- Check idea: Observe NEXT_HOP of an advertised route and check that it holds a unicast IP address of the router to use.

### RFC4271-UPD-46

**MULTI_EXIT_DISC has type code 4.**

> "d) MULTI_EXIT_DISC (Type Code 4):" — §4.3, `rfc4271.txt:1026`

- Strength: description. Class: wire.
- Check idea: Observe a MULTI_EXIT_DISC attribute and check that its type code is 4.

### RFC4271-UPD-47

**MULTI_EXIT_DISC is an optional non-transitive attribute with a four-octet unsigned integer value.**

> "This is an optional non-transitive attribute that is a
> four-octet unsigned integer." — §4.3, `rfc4271.txt:1028-1029`

- Strength: description. Class: encoding.
- Check idea: Observe the attribute and check that Optional is 1, Transitive is 0 and the value has 4 octets.

### RFC4271-UPD-48

**A BGP speaker may use the MULTI_EXIT_DISC value in the Decision Process to choose among entry points to a neighboring AS.**

> "The value of this attribute
> MAY be used by a BGP speaker's Decision Process to
> discriminate among multiple entry points to a neighboring
> autonomous system." — §4.3, `rfc4271.txt:1029-1032`

- Strength: may. Class: end-to-end.
- Check idea: Give the speaker two routes from one neighbor AS with different values. Observe that it can choose the lower one.

### RFC4271-UPD-49

**LOCAL_PREF has type code 5.**

> "e) LOCAL_PREF (Type Code 5):" — §4.3, `rfc4271.txt:1036`

- Strength: description. Class: wire.
- Check idea: Observe an UPDATE message to an internal peer and check that LOCAL_PREF has type code 5.

### RFC4271-UPD-50

**LOCAL_PREF is a well-known attribute with a four-octet unsigned integer value.**

> "LOCAL_PREF is a well-known attribute that is a four-octet
> unsigned integer." — §4.3, `rfc4271.txt:1038-1039`

- Strength: description. Class: encoding.
- Check idea: Observe LOCAL_PREF and check that Optional is 0 and the value has 4 octets.

### RFC4271-UPD-51

**A BGP speaker uses LOCAL_PREF to tell its internal peers how much it prefers a route.**

> "A BGP speaker uses it to inform its other
> internal peers of the advertising speaker's degree of
> preference for an advertised route." — §4.3, `rfc4271.txt:1039-1041`

- Strength: description. Class: wire.
- Check idea: Observe a route advertised to an internal peer. Check that LOCAL_PREF holds the preference of the speaker.

### RFC4271-UPD-52

**ATOMIC_AGGREGATE has type code 6.**

> "f) ATOMIC_AGGREGATE (Type Code 6)" — §4.3, `rfc4271.txt:1045`

- Strength: description. Class: wire.
- Check idea: Observe an aggregate route and check that ATOMIC_AGGREGATE has type code 6.

### RFC4271-UPD-53

**ATOMIC_AGGREGATE is a well-known discretionary attribute of length 0.**

> "ATOMIC_AGGREGATE is a well-known discretionary attribute of
> length 0." — §4.3, `rfc4271.txt:1047-1048`

- Strength: description. Class: encoding.
- Check idea: Observe the attribute and check that Optional is 0 and its length is 0.

### RFC4271-UPD-54

**AGGREGATOR has type code 7.**

> "g) AGGREGATOR (Type Code 7)" — §4.3, `rfc4271.txt:1052`

- Strength: description. Class: wire.
- Check idea: Observe an aggregate route and check that AGGREGATOR has type code 7.

### RFC4271-UPD-55

**AGGREGATOR is an optional transitive attribute of length 6.**

> "AGGREGATOR is an optional transitive attribute of length 6." — §4.3, `rfc4271.txt:1054`

- Strength: description. Class: encoding.
- Check idea: Observe the attribute and check that Optional is 1, Transitive is 1 and its length is 6.

### RFC4271-UPD-56

**AGGREGATOR holds the last AS number that formed the aggregate in 2 octets, then the IP address of the speaker in 4 octets.**

> "The attribute contains the last AS number that formed the
> aggregate route (encoded as 2 octets), followed by the IP
> address of the BGP speaker that formed the aggregate route
> (encoded as 4 octets)." — §4.3, `rfc4271.txt:1055-1058`

- Strength: description. Class: encoding.
- Check idea: Observe the attribute and check that the first 2 octets are the AS number and the last 4 are the address of the aggregating speaker.

### RFC4271-UPD-57

**The AGGREGATOR address is the same as the BGP Identifier of the speaker.**

> "This SHOULD be the same address as
> the one used for the BGP Identifier of the speaker." — §4.3, `rfc4271.txt:1058-1059`

- Strength: should. Class: wire.
- Check idea: Observe AGGREGATOR and the OPEN message of the same speaker. Check that the address equals the BGP Identifier.

### RFC4271-UPD-58

**The NLRI field is a variable-length list of IP address prefixes.**

> "This variable length field contains a list of IP address
> prefixes.  The length, in octets, of the Network Layer" — §4.3, `rfc4271.txt:1073-1074`

- Strength: description. Class: encoding.
- Check idea: Observe an UPDATE message that advertises two prefixes. Check that the NLRI field holds both.

### RFC4271-UPD-59

**The length of the NLRI field is not encoded; it is the UPDATE message Length minus 23 minus the Total Path Attribute Length minus the Withdrawn Routes Length.**

> "The length, in octets, of the Network Layer
> Reachability Information is not encoded explicitly, but can be
> calculated as:
> 
> UPDATE message Length - 23 - Total Path Attributes Length
> - Withdrawn Routes Length" — §4.3, `rfc4271.txt:1074-1079`

- Strength: description. Class: encoding.
- Check idea: Observe an UPDATE message and check that the NLRI size equals the result of this calculation.

### RFC4271-UPD-60

**The NLRI is a list of one or more tuples of length and prefix.**

> "Reachability information is encoded as one or more 2-tuples of
> the form <length, prefix>, whose fields are described below:" — §4.3, `rfc4271.txt:1088-1089`

- Strength: description. Class: encoding.
- Check idea: Observe an UPDATE message with two prefixes. Check that each is a length-and-prefix tuple.

### RFC4271-UPD-61

**The Length of an NLRI prefix is 1 octet and gives the prefix length in bits; zero means all addresses with a prefix of zero octets.**

> "The Length field indicates the length in bits of the IP
> address prefix.  A length of zero indicates a prefix that
> matches all IP addresses (with prefix, itself, of zero
> octets)." — §4.3, `rfc4271.txt:1101-1104`

- Strength: description. Class: encoding.
- Check idea: Advertise a prefix with length 16 and then one with length 0. Observe Length 16 with 2 octets and Length 0 with none.

### RFC4271-UPD-62

**The Prefix of an NLRI prefix holds the prefix and enough trailing bits to end the field on an octet boundary.**

> "The Prefix field contains an IP address prefix, followed by
> enough trailing bits to make the end of the field fall on an
> octet boundary." — §4.3, `rfc4271.txt:1108-1110`

- Strength: description. Class: encoding.
- Check idea: Advertise a prefix with length 20. Observe a Prefix field of 3 octets.

### RFC4271-UPD-63

**The value of the trailing bits of an NLRI prefix is irrelevant.**

> "Note that the value of the trailing bits is
> irrelevant." — §4.3, `rfc4271.txt:1110-1111`

- Strength: description. Class: wire.
- Check idea: Send two advertisements of one prefix with different trailing bits. Observe that the speaker treats them as the same prefix.

### RFC4271-UPD-64

**The minimum length of an UPDATE message is 23 octets.**

> "The minimum length of the UPDATE message is 23 octets -- 19 octets
> for the fixed header + 2 octets for the Withdrawn Routes Length + 2
> octets for the Total Path Attribute Length (the value of Withdrawn
> Routes Length is 0 and the value of Total Path Attribute Length is
> 0)." — §4.3, `rfc4271.txt:1113-1117`

- Strength: description. Class: encoding.
- Check idea: Observe an UPDATE message with both lengths at 0 and check that its Length is 23.

### RFC4271-UPD-65

**An UPDATE message advertises at most one set of path attributes, for several destinations that share them.**

> "An UPDATE message can advertise, at most, one set of path attributes,
> but multiple destinations, provided that the destinations share these" — §4.3, `rfc4271.txt:1127-1128`

- Strength: description. Class: wire.
- Check idea: Advertise two prefixes with different attributes. Observe two UPDATE messages.

### RFC4271-UPD-66

**All path attributes of an UPDATE message apply to all destinations in its NLRI field.**

> "All path attributes contained in a given UPDATE message
> apply to all destinations carried in the NLRI field of the UPDATE
> message." — §4.3, `rfc4271.txt:1129-1131`

- Strength: description. Class: end-to-end.
- Check idea: Send an UPDATE message with two prefixes. Observe that the speaker stores the same attributes for both.

### RFC4271-UPD-67

**An UPDATE message can list several routes to withdraw, each identified by its prefix for that connection.**

> "An UPDATE message can list multiple routes that are to be withdrawn
> from service.  Each such route is identified by its destination
> (expressed as an IP prefix), which unambiguously identifies the route
> in the context of the BGP speaker - BGP speaker connection to which
> it has been previously advertised." — §4.3, `rfc4271.txt:1134-1138`

- Strength: description. Class: end-to-end.
- Check idea: Send a withdrawal of two prefixes. Observe that the speaker removes both routes learned from that peer only.

### RFC4271-UPD-68

**An UPDATE message that only withdraws routes has no path attributes and no NLRI.**

> "An UPDATE message might advertise only routes that are to be
> withdrawn from service, in which case the message will not include
> path attributes or Network Layer Reachability Information." — §4.3, `rfc4271.txt:1141-1143`

- Strength: description. Class: wire.
- Check idea: Withdraw a route. Observe an UPDATE message without path attributes and without NLRI.

### RFC4271-UPD-69

**An UPDATE message that only advertises a route need not have a Withdrawn Routes field.**

> "Conversely, it may advertise only a feasible route, in which case the
> WITHDRAWN ROUTES field need not be present." — §4.3, `rfc4271.txt:1144-1145`

- Strength: description. Class: wire.
- Check idea: Advertise a route. Observe an UPDATE message with Withdrawn Routes Length 0.

### RFC4271-UPD-70

**An UPDATE message does not hold the same prefix in the Withdrawn Routes and in the NLRI.**

> "An UPDATE message SHOULD NOT include the same address prefix in the
> WITHDRAWN ROUTES and Network Layer Reachability Information fields." — §4.3, `rfc4271.txt:1147-1148`

- Strength: should not. Class: wire.
- Check idea: Change a route in a way that withdraws and advertises one prefix. Observe that no UPDATE message holds the prefix in both fields.

### RFC4271-UPD-71

**A BGP speaker can process an UPDATE message that holds the same prefix in both fields.**

> "However, a BGP speaker MUST be able to process UPDATE messages in
> this form." — §4.3, `rfc4271.txt:1149-1150`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message with the same prefix in both fields. Observe that the speaker processes it and keeps the session open.

### RFC4271-UPD-72

**A BGP speaker treats such an UPDATE message as if the Withdrawn Routes did not hold the prefix.**

> "A BGP speaker SHOULD treat an UPDATE message of this form
> as though the WITHDRAWN ROUTES do not contain the address prefix." — §4.3, `rfc4271.txt:1150-1151`

- Strength: should. Class: end-to-end.
- Check idea: Send an UPDATE message with the same prefix in both fields. Observe that the speaker installs the advertised route.

## KA: The KEEPALIVE message

### RFC4271-KA-1

**BGP uses KEEPALIVE messages and not TCP keepalive, and sends them often enough that the Hold Timer does not expire.**

> "BGP does not use any TCP-based, keep-alive mechanism to determine if
> peers are reachable.  Instead, KEEPALIVE messages are exchanged
> between peers often enough not to cause the Hold Timer to expire." — §4.4, `rfc4271.txt:1155-1157`

- Strength: description. Class: wire.
- Check idea: Leave the session idle. Observe KEEPALIVE messages and no TCP keepalive probe.

### RFC4271-KA-2

**A reasonable maximum time between KEEPALIVE messages is one third of the Hold Time.**

> "A
> reasonable maximum time between KEEPALIVE messages would be one third
> of the Hold Time interval." — §4.4, `rfc4271.txt:1157-1159`

- Strength: description. Class: wire.
- Check idea: Negotiate a Hold Time of 90 seconds. Observe KEEPALIVE messages at most 30 seconds apart.

### RFC4271-KA-3

**A BGP speaker sends KEEPALIVE messages at most once per second.**

> "KEEPALIVE messages MUST NOT be sent more
> frequently than one per second.  An implementation MAY adjust the" — §4.4, `rfc4271.txt:1159-1160`

- Strength: must not. Class: wire.
- Check idea: Negotiate a small Hold Time. Observe that two KEEPALIVE messages are at least one second apart.

### RFC4271-KA-4

**An implementation may adjust the KEEPALIVE rate as a function of the Hold Time.**

> "An implementation MAY adjust the
> rate at which it sends KEEPALIVE messages as a function of the Hold
> Time interval." — §4.4, `rfc4271.txt:1160-1162`

- Strength: may. Class: wire.
- Check idea: Negotiate two different Hold Times. Observe the KEEPALIVE interval for each.

### RFC4271-KA-5

**A BGP speaker sends no periodic KEEPALIVE messages when the negotiated Hold Time is zero.**

> "If the negotiated Hold Time interval is zero, then periodic KEEPALIVE
> messages MUST NOT be sent." — §4.4, `rfc4271.txt:1164-1165`

- Strength: must not. Class: wire.
- Check idea: Negotiate a Hold Time of zero. Observe that no periodic KEEPALIVE message follows.

### RFC4271-KA-6

**A KEEPALIVE message has only the message header and a length of 19 octets.**

> "A KEEPALIVE message consists of only the message header and has a
> length of 19 octets." — §4.4, `rfc4271.txt:1167-1168`

- Strength: description. Class: encoding.
- Check idea: Observe a KEEPALIVE message and check that its Length is 19 and no data follows the header.

## ATTR: Path attributes and their use

### RFC4271-ATTR-1

**A BGP implementation recognizes all well-known attributes.**

> "BGP implementations MUST recognize all well-known attributes." — §5, `rfc4271.txt:1295`

- Strength: must. Class: end-to-end.
- Check idea: The remote peer sends an UPDATE message with each well-known attribute. The BGP speaker accepts the attributes and sends no NOTIFICATION message about an unrecognized attribute.

### RFC4271-ATTR-2

**A BGP speaker includes each mandatory well-known attribute in every UPDATE message that contains NLRI.**

> "Some
>    of these attributes are mandatory and MUST be included in every
>    UPDATE message that contains NLRI." — §5, `rfc4271.txt:1295-1297`

- Strength: must. Class: wire.
- Check idea: The BGP speaker sends UPDATE messages that carry NLRI. Each such message holds the ORIGIN, AS_PATH and NEXT_HOP attributes.

### RFC4271-ATTR-3

**A discretionary well-known attribute may be present or absent in a particular UPDATE message.**

> "Others are discretionary and MAY
>    or MAY NOT be sent in a particular UPDATE message." — §5, `rfc4271.txt:1297-1298`

- Strength: may. Class: wire.
- Check idea: Observe UPDATE messages from the BGP speaker. A discretionary attribute such as ATOMIC_AGGREGATE is present in some messages and absent in others.

### RFC4271-ATTR-4

**A BGP peer that updated a well-known attribute passes the attribute on in every UPDATE message it sends.**

> "Once a BGP peer has updated any well-known attributes, it MUST pass
>    these attributes to its peers in any updates it transmits." — §5, `rfc4271.txt:1300-1301`

- Strength: must. Class: wire.
- Check idea: The BGP speaker receives a route and changes a well-known attribute. Each UPDATE message that it then sends for the route carries the changed attribute.

### RFC4271-ATTR-5

**A path may contain optional attributes.**

> "In addition to well-known attributes, each path MAY contain one or
>    more optional attributes." — §5, `rfc4271.txt:1303-1304`

- Strength: may. Class: wire.
- Check idea: The remote peer sends a path with one or more optional attributes. The BGP speaker accepts the path.

### RFC4271-ATTR-6

**The Transitive bit decides the handling of an unrecognized optional attribute.**

> "The handling of
>    an unrecognized optional attribute is determined by the setting of
>    the Transitive bit in the attribute flags octet." — §5, `rfc4271.txt:1305-1307`

- Strength: description. Class: end-to-end.
- Check idea: The remote peer sends one UPDATE message with an unrecognized optional transitive attribute and one with a non-transitive attribute. The BGP speaker handles the two attributes in different ways.

### RFC4271-ATTR-7

**A BGP speaker accepts a path with an unrecognized transitive optional attribute.**

> "Paths with
>    unrecognized transitive optional attributes SHOULD be accepted." — §5, `rfc4271.txt:1307-1309`

- Strength: should. Class: end-to-end.
- Check idea: The remote peer sends an UPDATE message with an unrecognized optional transitive attribute. The BGP speaker installs the route and sends no NOTIFICATION message.

### RFC4271-ATTR-8

**A BGP speaker passes an accepted unrecognized transitive optional attribute on with the Partial bit set to 1.**

> "If a
>    path with an unrecognized transitive optional attribute is accepted
>    and passed to other BGP peers, then the unrecognized transitive
>    optional attribute of that path MUST be passed, along with the path,
>    to other BGP peers with the Partial bit in the Attribute Flags octet
>    set to 1." — §5, `rfc4271.txt:1308-1313`

- Strength: must. Class: wire.
- Check idea: The remote peer sends a path with an unrecognized transitive optional attribute. The BGP speaker advertises the path to another peer. The attribute is present, and its Partial bit is 1.

### RFC4271-ATTR-9

**A BGP speaker does not set the Partial bit back to 0 on a recognized transitive optional attribute.**

> "If a path with a recognized, transitive optional attribute
>    is accepted and passed along to other BGP peers and the Partial bit
>    in the Attribute Flags octet is set to 1 by some previous AS, it MUST
>    NOT be set back to 0 by the current AS." — §5, `rfc4271.txt:1313-1316`

- Strength: must not. Class: wire.
- Check idea: The remote peer sends a path with a recognized transitive optional attribute whose Partial bit is 1. The BGP speaker advertises the path. The Partial bit stays 1.

### RFC4271-ATTR-10

**A BGP speaker ignores an unrecognized non-transitive optional attribute and does not pass it on.**

> "Unrecognized non-transitive
>    optional attributes MUST be quietly ignored and not passed along to
>    other BGP peers." — §5, `rfc4271.txt:1316-1318`

- Strength: must. Class: end-to-end.
- Check idea: The remote peer sends a path with an unrecognized non-transitive optional attribute. The BGP speaker sends no NOTIFICATION message. In the advertised path to another peer, the attribute is absent.

### RFC4271-ATTR-11

**The originator or any other BGP speaker in the path may attach a new transitive optional attribute.**

> "New, transitive optional attributes MAY be attached to the path by
>    the originator or by any other BGP speaker in the path." — §5, `rfc4271.txt:1320-1321`

- Strength: may. Class: wire.
- Check idea: The BGP speaker attaches a new transitive optional attribute to a path that it advertises. The receiving peer accepts the path with the attribute.

### RFC4271-ATTR-12

**A new transitive optional attribute that the originator did not attach carries the Partial bit set to 1.**

> "If they are
>    not attached by the originator, the Partial bit in the Attribute
>    Flags octet is set to 1." — §5, `rfc4271.txt:1321-1323`

- Strength: description. Class: wire.
- Check idea: A BGP speaker that is not the originator attaches a transitive optional attribute to a path. In the UPDATE message the Partial bit of the attribute is 1.

### RFC4271-ATTR-13

**The rules to attach a new non-transitive optional attribute depend on the attribute.**

> "The rules for attaching new non-transitive
>    optional attributes will depend on the nature of the specific
>    attribute." — §5, `rfc4271.txt:1323-1325`

- Strength: description. Class: end-to-end.
- Check idea: Check each non-transitive optional attribute against the rules of its own specification. The BGP speaker attaches the attribute only as those rules allow.

### RFC4271-ATTR-14

**A BGP speaker in the path may update any optional attribute, transitive or non-transitive, if appropriate.**

> "All optional
>    attributes (both transitive and non-transitive), MAY be updated (if
>    appropriate) by BGP speakers in the path." — §5, `rfc4271.txt:1327-1329`

- Strength: may. Class: end-to-end.
- Check idea: The BGP speaker receives a path with an optional attribute and advertises it again. Observe the attribute in the advertised UPDATE message. A changed value is accepted by the next peer.

### RFC4271-ATTR-15

**The sender of an UPDATE message orders the path attributes in ascending order of attribute type.**

> "The sender of an UPDATE message SHOULD order path attributes within
>    the UPDATE message in ascending order of attribute type." — §5, `rfc4271.txt:1331-1332`

- Strength: should. Class: wire.
- Check idea: Observe an UPDATE message from the BGP speaker with several path attributes. The attribute type codes rise from the first attribute to the last.

### RFC4271-ATTR-16

**The receiver of an UPDATE message handles path attributes that are out of order.**

> "The
>    receiver of an UPDATE message MUST be prepared to handle path
>    attributes within UPDATE messages that are out of order." — §5, `rfc4271.txt:1332-1334`

- Strength: must. Class: end-to-end.
- Check idea: The remote peer sends an UPDATE message with its path attributes in descending order of type. The BGP speaker accepts the message and installs the route.

### RFC4271-ATTR-17

**The same attribute type appears at most once in the Path Attributes field of an UPDATE message.**

> "The same attribute (attribute with the same type) cannot appear more
>    than once within the Path Attributes field of a particular UPDATE
>    message." — §5, `rfc4271.txt:1336-1338`

- Strength: description. Class: wire.
- Check idea: Observe UPDATE messages from the BGP speaker. No message holds two attributes with the same type code.

### RFC4271-ATTR-18

**A mandatory attribute is present in both IBGP and EBGP exchanges when the UPDATE message contains NLRI.**

> "The mandatory category refers to an attribute that MUST be present in
>    both IBGP and EBGP exchanges if NLRI are contained in the UPDATE
>    message." — §5, `rfc4271.txt:1351-1353`

- Strength: must. Class: wire.
- Check idea: Observe UPDATE messages with NLRI that the BGP speaker sends to an internal peer and to an external peer. Both kinds hold all mandatory attributes.

### RFC4271-ATTR-19

**An optional attribute may be purely discretionary, discretionary, required or disallowed, depending on the context.**

> "Attributes classified as optional for the purpose of the
>    protocol extension mechanism may be purely discretionary,
>    discretionary, required, or disallowed in certain contexts." — §5, `rfc4271.txt:1353-1355`

- Strength: description. Class: end-to-end.
- Check idea: Check an optional attribute in the contexts of its own specification. The BGP speaker includes it where it is required and omits it where it is disallowed.

### RFC4271-ATTR-20

**ORIGIN, AS_PATH and NEXT_HOP are mandatory in both EBGP and IBGP.**

> "ORIGIN             mandatory               mandatory
>          AS_PATH            mandatory               mandatory
>          NEXT_HOP           mandatory               mandatory" — §5, `rfc4271.txt:1358-1360`

- Strength: description. Class: wire.
- Check idea: Observe UPDATE messages with NLRI that the BGP speaker sends to an external peer and to an internal peer. Each message holds ORIGIN, AS_PATH and NEXT_HOP.

### RFC4271-ATTR-21

**MULTI_EXIT_DISC and AGGREGATOR are discretionary in both EBGP and IBGP.**

> "MULTI_EXIT_DISC    discretionary           discretionary" — §5, `rfc4271.txt:1361`

and

> "AGGREGATOR         discretionary           discretionary" — §5, `rfc4271.txt:1364`

- Strength: description. Class: wire.
- Check idea: Observe UPDATE messages from the BGP speaker to an external and an internal peer. The messages hold MULTI_EXIT_DISC and AGGREGATOR only when the speaker chooses to send them.

### RFC4271-ATTR-22

**LOCAL_PREF is required in IBGP and follows Section 5.1.5 in EBGP.**

> "LOCAL_PREF         see Section 5.1.5       required" — §5, `rfc4271.txt:1362`

- Strength: description. Class: wire.
- Check idea: Observe UPDATE messages that the BGP speaker sends to an internal peer. Each holds a LOCAL_PREF attribute. See the LPREF area for the EBGP rule.

### RFC4271-ATTR-23

**ATOMIC_AGGREGATE follows Sections 5.1.6 and 9.1.4 in both EBGP and IBGP.**

> "ATOMIC_AGGREGATE   see Section 5.1.6 and 9.1.4" — §5, `rfc4271.txt:1363`

- Strength: description. Class: wire.
- Check idea: See the ATOMIC_AGGREGATE area for the checks of this attribute.

## ORIGIN: ORIGIN

### RFC4271-ORIGIN-1

**ORIGIN is a well-known mandatory attribute.**

> "ORIGIN is a well-known mandatory attribute." — §5.1.1, `rfc4271.txt:1373`

- Strength: description. Class: wire.
- Check idea: Observe UPDATE messages with NLRI from the BGP speaker. Each message holds an ORIGIN attribute.

### RFC4271-ORIGIN-2

**The speaker that originates the routing information generates the ORIGIN attribute.**

> "The ORIGIN attribute is
>    generated by the speaker that originates the associated routing
>    information." — §5.1.1, `rfc4271.txt:1373-1375`

- Strength: description. Class: wire.
- Check idea: The BGP speaker originates a route and advertises it. The UPDATE message holds an ORIGIN attribute that the speaker generated.

### RFC4271-ORIGIN-3

**No other speaker changes the value of the ORIGIN attribute.**

> "Its value SHOULD NOT be changed by any other speaker." — §5.1.1, `rfc4271.txt:1375`

- Strength: should not. Class: end-to-end.
- Check idea: The BGP speaker receives a route with an ORIGIN value and advertises it again. The ORIGIN value in the advertised UPDATE message is the same.

## ASPATH: AS_PATH

### RFC4271-ASPATH-1

**AS_PATH is a well-known mandatory attribute.**

> "AS_PATH is a well-known mandatory attribute." — §5.1.2, `rfc4271.txt:1379`

- Strength: description. Class: wire.
- Check idea: Observe UPDATE messages with NLRI from the BGP speaker. Each message holds an AS_PATH attribute.

### RFC4271-ASPATH-2

**AS_PATH identifies the autonomous systems that the routing information passed, as AS_SETs and AS_SEQUENCEs.**

> "This attribute
>    identifies the autonomous systems through which routing information
>    carried in this UPDATE message has passed.  The components of this
>    list can be AS_SETs or AS_SEQUENCEs." — §5.1.2, `rfc4271.txt:1379-1382`

- Strength: description. Class: encoding.
- Check idea: Observe the AS_PATH of an UPDATE message. It lists the autonomous systems of the route as path segments of type AS_SET or AS_SEQUENCE.

### RFC4271-ASPATH-3

**A BGP speaker does not modify the AS_PATH when it advertises a route to an internal peer.**

> "a) When a given BGP speaker advertises the route to an internal
>          peer, the advertising speaker SHALL NOT modify the AS_PATH
>          attribute associated with the route." — §5.1.2, `rfc4271.txt:1389-1391`

- Strength: must not. Class: wire.
- Check idea: The BGP speaker learns a route from an external peer and advertises it to an internal peer. The AS_PATH is the same as in the received UPDATE message.

### RFC4271-ASPATH-4

**To an external peer, the BGP speaker updates the AS_PATH attribute.**

> "b) When a given BGP speaker advertises the route to an external
>          peer, the advertising speaker updates the AS_PATH attribute as
>          follows:" — §5.1.2, `rfc4271.txt:1393-1395`

- Strength: description. Class: wire.
- Check idea: The BGP speaker advertises a learned route to an external peer. The AS_PATH of the advertised UPDATE message differs from the received one, as the next three entries state.

### RFC4271-ASPATH-5

**If the first path segment is an AS_SEQUENCE, the local system prepends its own AS number to it.**

> "1) if the first path segment of the AS_PATH is of type
>             AS_SEQUENCE, the local system prepends its own AS number as
>             the last element of the sequence (put it in the leftmost
>             position with respect to the position of octets in the
>             protocol message)." — §5.1.2, `rfc4271.txt:1407-1411`

- Strength: description. Class: wire.
- Check idea: The BGP speaker advertises to an external peer a route whose first path segment is an AS_SEQUENCE. The first AS number in the advertised AS_SEQUENCE is the AS number of the speaker.

### RFC4271-ASPATH-6

**If the prepend would overflow the segment, the local system prepends a new AS_SEQUENCE segment.**

> "If the act of prepending will cause an
>             overflow in the AS_PATH segment (i.e., more than 255 ASes),
>             it SHOULD prepend a new segment of type AS_SEQUENCE and
>             prepend its own AS number to this new segment." — §5.1.2, `rfc4271.txt:1411-1414`

- Strength: should. Class: wire.
- Check idea: The BGP speaker advertises to an external peer a route whose first AS_SEQUENCE has 255 AS numbers. The advertised AS_PATH starts with a new AS_SEQUENCE segment that holds only the AS number of the speaker.

### RFC4271-ASPATH-7

**If the first path segment is an AS_SET, the local system prepends a new AS_SEQUENCE segment with its own AS number.**

> "2) if the first path segment of the AS_PATH is of type AS_SET,
>             the local system prepends a new path segment of type
>             AS_SEQUENCE to the AS_PATH, including its own AS number in
>             that segment." — §5.1.2, `rfc4271.txt:1416-1419`

- Strength: description. Class: wire.
- Check idea: The BGP speaker advertises to an external peer a route whose first path segment is an AS_SET. The advertised AS_PATH starts with a new AS_SEQUENCE segment that holds the AS number of the speaker.

### RFC4271-ASPATH-8

**If the AS_PATH is empty, the local system creates an AS_SEQUENCE segment with its own AS number.**

> "3) if the AS_PATH is empty, the local system creates a path
>             segment of type AS_SEQUENCE, places its own AS into that
>             segment, and places that segment into the AS_PATH." — §5.1.2, `rfc4271.txt:1421-1423`

- Strength: description. Class: wire.
- Check idea: The BGP speaker advertises to an external peer a route whose AS_PATH is empty. The advertised AS_PATH holds one AS_SEQUENCE segment with the AS number of the speaker.

### RFC4271-ASPATH-9

**An originating speaker puts its own AS number alone in one AS_SEQUENCE segment in all UPDATE messages to an external peer.**

> "a) the originating speaker includes its own AS number in a path
>          segment, of type AS_SEQUENCE, in the AS_PATH attribute of all
>          UPDATE messages sent to an external peer.  In this case, the AS
>          number of the originating speaker's autonomous system will be
>          the only entry the path segment, and this path segment will be
>          the only segment in the AS_PATH attribute." — §5.1.2, `rfc4271.txt:1427-1432`

- Strength: description. Class: wire.
- Check idea: The BGP speaker originates a route and advertises it to an external peer. The AS_PATH has one AS_SEQUENCE segment with one entry, the AS number of the speaker.

### RFC4271-ASPATH-10

**An originating speaker includes an empty AS_PATH in all UPDATE messages to internal peers.**

> "b) the originating speaker includes an empty AS_PATH attribute in
>          all UPDATE messages sent to internal peers.  (An empty AS_PATH
>          attribute is one whose length field contains the value zero)." — §5.1.2, `rfc4271.txt:1434-1436`

- Strength: description. Class: wire.
- Check idea: The BGP speaker originates a route and advertises it to an internal peer. The AS_PATH attribute is present, and its length field is zero.

### RFC4271-ASPATH-11

**The local system may include or prepend its own AS number more than once, by local configuration.**

> "Whenever the modification of the AS_PATH attribute calls for
>    including or prepending the AS number of the local system, the local
>    system MAY include/prepend more than one instance of its own AS
>    number in the AS_PATH attribute.  This is controlled via local
>    configuration." — §5.1.2, `rfc4271.txt:1438-1442`

- Strength: may. Class: wire.
- Check idea: Configure the BGP speaker to prepend its AS number several times. The AS_PATH that it advertises to an external peer holds that number of instances of its AS number.

## NHOP: NEXT_HOP

### RFC4271-NHOP-1

**NEXT_HOP is a well-known mandatory attribute that holds the IP address of the router to use as next hop.**

> "The NEXT_HOP is a well-known mandatory attribute that defines the IP
>    address of the router that SHOULD be used as the next hop to the
>    destinations listed in the UPDATE message." — §5.1.3, `rfc4271.txt:1446-1448`

- Strength: should. Class: wire.
- Check idea: Observe UPDATE messages with NLRI from the BGP speaker. Each holds a NEXT_HOP attribute with the IP address of the router to use as next hop.

### RFC4271-NHOP-2

**To an internal peer, for a route that is not locally originated, the BGP speaker does not modify NEXT_HOP unless configured to announce its own address.**

> "1) When sending a message to an internal peer, if the route is not
>          locally originated, the BGP speaker SHOULD NOT modify the
>          NEXT_HOP attribute unless it has been explicitly configured to
>          announce its own IP address as the NEXT_HOP." — §5.1.3, `rfc4271.txt:1451-1454`

- Strength: should not. Class: wire.
- Check idea: The BGP speaker learns a route from an external peer and advertises it to an internal peer. The NEXT_HOP is the same as in the received UPDATE message. With the configuration set, it is the address of the speaker.

### RFC4271-NHOP-3

**For a locally originated route sent to an internal peer, the BGP speaker uses the interface address through which the network is reachable.**

> "When announcing a" — §5.1.3, `rfc4271.txt:1454`

and

> "locally-originated route to an internal peer, the BGP speaker
>          SHOULD use the interface address of the router through which
>          the announced network is reachable for the speaker as the
>          NEXT_HOP." — §5.1.3, `rfc4271.txt:1463-1466`

- Strength: should. Class: wire.
- Check idea: The BGP speaker originates a route to a network that is reachable through another router. It advertises the route to an internal peer. The NEXT_HOP is the interface address of that router.

### RFC4271-NHOP-4

**If the route is directly connected, or the interface address is the internal peer's address, the BGP speaker uses its own address.**

> "If the route is directly connected to the speaker,
>          or if the interface address of the router through which the
>          announced network is reachable for the speaker is the internal
>          peer's address, then the BGP speaker SHOULD use its own IP
>          address for the NEXT_HOP attribute (the address of the
>          interface that is used to reach the peer)." — §5.1.3, `rfc4271.txt:1466-1471`

- Strength: should. Class: wire.
- Check idea: The BGP speaker originates a directly connected route and advertises it to an internal peer. The NEXT_HOP is the address of the interface of the speaker that reaches the peer.

### RFC4271-NHOP-5

**To a one-hop external peer, for a route from an internal peer or a local route, the speaker can use a third-party interface address on a common subnet.**

> "2) When sending a message to an external peer, X, and the peer is
>          one IP hop away from the speaker:
>
>          - If the route being announced was learned from an internal
>            peer or is locally originated, the BGP speaker can use an
>            interface address of the internal peer router (or the
>            internal router) through which the announced network is
>            reachable for the speaker for the NEXT_HOP attribute,
>            provided that peer X shares a common subnet with this
>            address.  This is a form of "third party" NEXT_HOP attribute." — §5.1.3, `rfc4271.txt:1473-1482`

- Strength: description. Class: wire.
- Check idea: The BGP speaker learns a route from an internal peer. A one-hop external peer X shares a subnet with the interface address of that internal router. The NEXT_HOP sent to X may be that address.

### RFC4271-NHOP-6

**To a one-hop external peer, for a route from an external peer, the speaker can use the address of an adjacent router on a common subnet.**

> "- Otherwise, if the route being announced was learned from an
>            external peer, the speaker can use an IP address of any
>            adjacent router (known from the received NEXT_HOP attribute)
>            that the speaker itself uses for local route calculation in
>            the NEXT_HOP attribute, provided that peer X shares a common
>            subnet with this address.  This is a second form of "third
>            party" NEXT_HOP attribute." — §5.1.3, `rfc4271.txt:1484-1490`

- Strength: description. Class: wire.
- Check idea: The BGP speaker learns a route from one external peer and advertises it to another external peer X on the same subnet. The NEXT_HOP may be the received NEXT_HOP address.

### RFC4271-NHOP-7

**If the one-hop external peer shares a subnet with an interface of the speaker, the speaker may use that interface address.**

> "- Otherwise, if the external peer to which the route is being
>            advertised shares a common subnet with one of the interfaces
>            of the announcing BGP speaker, the speaker MAY use the IP
>            address associated with such an interface in the NEXT_HOP
>            attribute.  This is known as a "first party" NEXT_HOP
>            attribute." — §5.1.3, `rfc4271.txt:1492-1497`

- Strength: may. Class: wire.
- Check idea: The BGP speaker advertises a route to a one-hop external peer on a common subnet. The NEXT_HOP may be the address of the speaker interface on that subnet.

### RFC4271-NHOP-8

**By default, to a one-hop external peer, the speaker uses the address of the interface of the BGP connection.**

> "- By default (if none of the above conditions apply), the BGP
>            speaker SHOULD use the IP address of the interface that the
>            speaker uses to establish the BGP connection to peer X in the
>            NEXT_HOP attribute." — §5.1.3, `rfc4271.txt:1499-1502`

- Strength: should. Class: wire.
- Check idea: The BGP speaker advertises a route to a one-hop external peer X, and no third-party case applies. The NEXT_HOP is the address of the interface of the BGP connection to X.

### RFC4271-NHOP-9

**A speaker may be configured to propagate NEXT_HOP unchanged to a multihop external peer.**

> "3) When sending a message to an external peer X, and the peer is
>          multiple IP hops away from the speaker (aka "multihop EBGP"):" — §5.1.3, `rfc4271.txt:1504-1505`

and

> "- The speaker MAY be configured to propagate the NEXT_HOP
>            attribute.  In this case, when advertising a route that the
>            speaker learned from one of its peers, the NEXT_HOP attribute
>            of the advertised route is exactly the same as the NEXT_HOP" — §5.1.3, `rfc4271.txt:1507-1511`

and

> "attribute of the learned route (the speaker does not modify
>            the NEXT_HOP attribute)." — §5.1.3, `rfc4271.txt:1519-1520`

- Strength: may. Class: wire.
- Check idea: Configure the BGP speaker to propagate NEXT_HOP, with a multihop external peer. The NEXT_HOP in the advertised UPDATE message equals the NEXT_HOP of the learned route.

### RFC4271-NHOP-10

**By default, to a multihop external peer, the speaker uses the address of the interface of the BGP connection.**

> "- By default, the BGP speaker SHOULD use the IP address of the
>            interface that the speaker uses in the NEXT_HOP attribute to
>            establish the BGP connection to peer X." — §5.1.3, `rfc4271.txt:1522-1524`

- Strength: should. Class: wire.
- Check idea: The BGP speaker advertises a route to a multihop external peer X with no propagation configured. The NEXT_HOP is the address of the interface of the BGP connection to X.

### RFC4271-NHOP-11

**A BGP speaker can disable the advertisement of third-party NEXT_HOP attributes.**

> "A BGP speaker MUST be able to support
>    the disabling advertisement of third party NEXT_HOP attributes in
>    order to handle imperfectly bridged media." — §5.1.3, `rfc4271.txt:1527-1529`

- Strength: must. Class: wire.
- Check idea: Disable third-party NEXT_HOP advertisement on the BGP speaker. It advertises to a peer on a shared subnet a route learned from another peer. The NEXT_HOP is an address of the speaker.

### RFC4271-NHOP-12

**A route that the speaker originates is not advertised to a peer with an address of that peer as NEXT_HOP.**

> "A route originated by a BGP speaker SHALL NOT be advertised to a peer
>    using an address of that peer as NEXT_HOP." — §5.1.3, `rfc4271.txt:1531-1532`

- Strength: must not. Class: wire.
- Check idea: The BGP speaker originates a route whose next hop is the address of a peer. It advertises the route to that peer. The NEXT_HOP is never an address of that peer.

### RFC4271-NHOP-13

**A BGP speaker does not install a route with itself as the next hop.**

> "A BGP speaker SHALL NOT
>    install a route with itself as the next hop." — §5.1.3, `rfc4271.txt:1532-1533`

- Strength: must not. Class: end-to-end.
- Check idea: The remote peer advertises a route whose NEXT_HOP is an address of the BGP speaker. The speaker does not install the route in its routing table.

### RFC4271-NHOP-14

**The BGP speaker uses NEXT_HOP to find the outbound interface and immediate next-hop address for transit packets.**

> "The NEXT_HOP attribute is used by the BGP speaker to determine the
>    actual outbound interface and immediate next-hop address that SHOULD
>    be used to forward transit packets to the associated destinations." — §5.1.3, `rfc4271.txt:1535-1537`

- Strength: should. Class: end-to-end.
- Check idea: The BGP speaker learns a route and forwards a transit packet to its destination. The packet leaves on the interface that resolves the NEXT_HOP, to the immediate next-hop address.

### RFC4271-NHOP-15

**The immediate next-hop address comes from a recursive lookup of the NEXT_HOP address in the Routing Table.**

> "The immediate next-hop address is determined by performing a
>    recursive route lookup operation for the IP address in the NEXT_HOP
>    attribute, using the contents of the Routing Table, selecting one
>    entry if multiple entries of equal cost exist." — §5.1.3, `rfc4271.txt:1539-1542`

- Strength: description. Class: end-to-end.
- Check idea: The NEXT_HOP of a route is reachable only through another route. Forward a packet to the destination. The packet goes to the next hop of the route that resolves the NEXT_HOP.

### RFC4271-NHOP-16

**The Routing Table entry that resolves the NEXT_HOP address always specifies the outbound interface.**

> "The Routing Table
>    entry that resolves the IP address in the NEXT_HOP attribute will
>    always specify the outbound interface." — §5.1.3, `rfc4271.txt:1542-1544`

- Strength: description. Class: end-to-end.
- Check idea: Resolve the NEXT_HOP of an installed route. The resolving entry of the Routing Table names an outbound interface.

### RFC4271-NHOP-17

**If the resolving entry specifies only an attached subnet, the NEXT_HOP address is the immediate next-hop address.**

> "If the entry specifies an
>    attached subnet, but does not specify a next-hop address, then the
>    address in the NEXT_HOP attribute SHOULD be used as the immediate
>    next-hop address." — §5.1.3, `rfc4271.txt:1544-1547`

- Strength: should. Class: end-to-end.
- Check idea: The NEXT_HOP of a route is on an attached subnet. Forward a packet to the destination. The packet goes to the NEXT_HOP address.

### RFC4271-NHOP-18

**If the resolving entry also specifies a next-hop address, that address is the immediate next-hop address.**

> "If the entry also specifies the next-hop address,
>    this address SHOULD be used as the immediate next-hop address for
>    packet forwarding." — §5.1.3, `rfc4271.txt:1547-1549`

- Strength: should. Class: end-to-end.
- Check idea: The NEXT_HOP of a route resolves to a Routing Table entry with a next-hop address. Forward a packet to the destination. The packet goes to the next-hop address of that entry.

## LPREF: LOCAL_PREF

### RFC4271-LPREF-1

**A BGP speaker includes LOCAL_PREF in all UPDATE messages to internal peers.**

> "LOCAL_PREF is a well-known attribute that SHALL be included in all
>    UPDATE messages that a given BGP speaker sends to other internal
>    peers." — §5.1.5, `rfc4271.txt:1590-1592`

- Strength: must. Class: wire.
- Check idea: The BGP speaker advertises routes to an internal peer. Each UPDATE message holds a LOCAL_PREF attribute.

### RFC4271-LPREF-2

**A BGP speaker calculates the degree of preference of each external route from local policy and sends it to internal peers.**

> "A BGP speaker SHALL calculate the degree of preference for
>    each external route based on the locally-configured policy, and
>    include the degree of preference when advertising a route to its
>    internal peers." — §5.1.5, `rfc4271.txt:1592-1595`

- Strength: must. Class: wire.
- Check idea: Configure a policy that gives an external route a degree of preference. The LOCAL_PREF of the UPDATE message to an internal peer holds that value.

### RFC4271-LPREF-3

**The higher degree of preference is preferred.**

> "The higher degree of preference MUST be preferred." — §5.1.5, `rfc4271.txt:1595`

- Strength: must. Class: end-to-end.
- Check idea: Two routes to one destination differ only in LOCAL_PREF. The BGP speaker selects the route with the higher value.

### RFC4271-LPREF-4

**A BGP speaker uses the degree of preference from LOCAL_PREF in its Decision Process.**

> "A BGP speaker uses the degree of preference learned via LOCAL_PREF in
>    its Decision Process (see Section 9.1.1)." — §5.1.5, `rfc4271.txt:1596-1597`

- Strength: description. Class: end-to-end.
- Check idea: The BGP speaker receives routes from internal peers with different LOCAL_PREF values. The Loc-RIB holds the route with the higher value.

### RFC4271-LPREF-5

**A BGP speaker does not include LOCAL_PREF in UPDATE messages to external peers, except with BGP Confederations.**

> "A BGP speaker MUST NOT include this attribute in UPDATE messages it
>    sends to external peers, except in the case of BGP Confederations
>    [RFC3065]." — §5.1.5, `rfc4271.txt:1599-1601`

- Strength: must not. Class: wire.
- Check idea: The BGP speaker advertises routes to an external peer. No UPDATE message holds a LOCAL_PREF attribute.

### RFC4271-LPREF-6

**A BGP speaker ignores LOCAL_PREF in an UPDATE message from an external peer, except with BGP Confederations.**

> "If it is contained in an UPDATE message that is received
>    from an external peer, then this attribute MUST be ignored by the
>    receiving speaker, except in the case of BGP Confederations
>    [RFC3065]." — §5.1.5, `rfc4271.txt:1601-1604`

- Strength: must. Class: end-to-end.
- Check idea: An external peer sends an UPDATE message with a LOCAL_PREF attribute. The route selection of the BGP speaker does not use the value.

## ATOMIC: ATOMIC_AGGREGATE

### RFC4271-ATOMIC-1

**ATOMIC_AGGREGATE is a well-known discretionary attribute.**

> "ATOMIC_AGGREGATE is a well-known discretionary attribute." — §5.1.6, `rfc4271.txt:1608`

- Strength: description. Class: wire.
- Check idea: Observe UPDATE messages from the BGP speaker. The ATOMIC_AGGREGATE attribute is present in some messages and absent in others.

### RFC4271-ATOMIC-2

**When aggregation drops the AS_SET, the aggregate normally includes an AS_SET of the source ASes.**

> "When a BGP speaker aggregates several routes for the purpose of
>    advertisement to a particular peer, the AS_PATH of the aggregated
>    route normally includes an AS_SET formed from the set of ASes from
>    which the aggregate was formed." — §5.1.6, `rfc4271.txt:1610-1613`

- Strength: description. Class: wire.
- Check idea: The BGP speaker aggregates several routes with different AS_PATHs. The AS_PATH of the aggregate holds an AS_SET of the ASes of the source routes.

### RFC4271-ATOMIC-3

**An aggregate that loses AS numbers by dropping the AS_SET includes ATOMIC_AGGREGATE.**

> "If an aggregate excludes at least some of the AS numbers present in
>    the AS_PATH of the routes that are aggregated as a result of dropping
>    the AS_SET, the aggregated route, when advertised to the peer, SHOULD
>    include the ATOMIC_AGGREGATE attribute." — §5.1.6, `rfc4271.txt:1617-1620`

- Strength: should. Class: wire.
- Check idea: Configure the BGP speaker to aggregate routes without an AS_SET, so that AS numbers are lost. The advertised aggregate holds the ATOMIC_AGGREGATE attribute.

### RFC4271-ATOMIC-4

**A speaker that receives ATOMIC_AGGREGATE does not remove it when it propagates the route.**

> "A BGP speaker that receives a route with the ATOMIC_AGGREGATE
>    attribute SHOULD NOT remove the attribute when propagating the route
>    to other speakers." — §5.1.6, `rfc4271.txt:1631-1633`

- Strength: should not. Class: wire.
- Check idea: The remote peer sends a route with ATOMIC_AGGREGATE. The BGP speaker advertises the route to another peer. The attribute is still present.

### RFC4271-ATOMIC-5

**A speaker that receives ATOMIC_AGGREGATE does not make any NLRI of the route more specific.**

> "A BGP speaker that receives a route with the ATOMIC_AGGREGATE
>    attribute MUST NOT make any NLRI of that route more specific (as
>    defined in 9.1.4) when advertising this route to other BGP speakers." — §5.1.6, `rfc4271.txt:1635-1637`

- Strength: must not. Class: wire.
- Check idea: The remote peer sends a route with ATOMIC_AGGREGATE. The BGP speaker advertises the route to another peer. The NLRI prefix is not longer than the received prefix.

### RFC4271-ATOMIC-6

**A speaker that receives ATOMIC_AGGREGATE knows that the real path may differ from the AS_PATH.**

> "A BGP speaker that receives a route with the ATOMIC_AGGREGATE
>    attribute needs to be aware of the fact that the actual path to
>    destinations, as specified in the NLRI of the route, while having the
>    loop-free property, may not be the path specified in the AS_PATH
>    attribute of the route." — §5.1.6, `rfc4271.txt:1639-1643`

- Strength: description. Class: internal.
- Check idea: The BGP speaker stores a route with ATOMIC_AGGREGATE. The route keeps the attribute in the Adj-RIB-In. The speaker does not treat the AS_PATH as the exact path.

## COLL: Connection collision detection

### RFC4271-COLL-1

**When two BGP connections collide, the local system closes one of them.**

> "In the
>    event of connection collision, one of the connections MUST be closed." — §6.8, `rfc4271.txt:1944-1945`

- Strength: must. Class: wire.
- Check idea: Two speakers open a BGP connection to each other at the same time, with swapped source and destination addresses. After the resolution, one of the two TCP connections is closed.

### RFC4271-COLL-2

**A collision exists when the source and destination IP addresses of the two connections are swapped.**

> "If the source IP address used by one of these connections is the same
>    as the destination IP address used by the other, and the destination
>    IP address used by the first connection is the same as the source IP
>    address used by the other, connection collision has occurred." — §6.8, `rfc4271.txt:1941-1944`

- Strength: description. Class: wire.
- Check idea: Open two connections where the source of one equals the destination of the other, in both directions. The BGP speaker treats the pair as a collision.

### RFC4271-COLL-3

**The BGP speaker retains only the connection that the speaker with the higher BGP Identifier initiated.**

> "The convention is to compare the BGP Identifiers
>    of the peers involved in the collision and to retain only the
>    connection initiated by the BGP speaker with the higher-valued BGP
>    Identifier." — §6.8, `rfc4271.txt:1948-1952`

- Strength: description. Class: wire.
- Check idea: Cause a collision between two speakers with different BGP Identifiers. Only the connection that the speaker with the higher BGP Identifier initiated stays open.

### RFC4271-COLL-4

**On receipt of an OPEN message, the local system examines all connections in the OpenConfirm state.**

> "Upon receipt of an OPEN message, the local system MUST examine all of
>    its connections that are in the OpenConfirm state." — §6.8, `rfc4271.txt:1954-1955`

- Strength: must. Class: wire.
- Check idea: Hold a connection in OpenConfirm with a peer. Send an OPEN message with the same BGP Identifier on a second connection. The local system resolves the collision.

### RFC4271-COLL-5

**A BGP speaker may also examine connections in OpenSent if it knows the peer's BGP Identifier from outside the protocol.**

> "A BGP speaker MAY
>    also examine connections in an OpenSent state if it knows the BGP
>    Identifier of the peer by means outside of the protocol." — §6.8, `rfc4271.txt:1955-1957`

- Strength: may. Class: wire.
- Check idea: Keep a connection in OpenSent with a peer whose BGP Identifier the speaker knows by configuration. An OPEN message arrives on a second connection. The speaker may resolve a collision.

### RFC4271-COLL-6

**If a connection to a speaker with the same BGP Identifier collides with the OPEN connection, the local system runs the resolution procedure.**

> "If, among
>    these connections, there is a connection to a remote BGP speaker
>    whose BGP Identifier equals the one in the OPEN message, and this
>    connection collides with the connection over which the OPEN message
>    is received, then the local system performs the following collision
>    resolution procedure:" — §6.8, `rfc4271.txt:1957-1959`, `rfc4271.txt:1967-1970`

- Strength: description. Class: wire.
- Check idea: A connection in OpenConfirm to a remote speaker collides with a new connection. The new connection delivers an OPEN message with the same BGP Identifier. The local system closes one of the two connections.

### RFC4271-COLL-7

**The local system compares the two BGP Identifiers as 4-octet unsigned integers in host byte order.**

> "1) The BGP Identifier of the local system is compared to the BGP
>          Identifier of the remote system (as specified in the OPEN
>          message).  Comparing BGP Identifiers is done by converting them
>          to host byte order and treating them as 4-octet unsigned
>          integers." — §6.8, `rfc4271.txt:1972-1976`

- Strength: description. Class: internal.
- Check idea: Use two BGP Identifiers that differ in byte order only, for example 1.0.0.2 and 2.0.0.1. The speaker compares them as unsigned integers and decides on that result.

### RFC4271-COLL-8

**If the local BGP Identifier is lower, the local system closes the existing OpenConfirm connection and accepts the remote one.**

> "2) If the value of the local BGP Identifier is less than the
>          remote one, the local system closes the BGP connection that
>          already exists (the one that is already in the OpenConfirm
>          state), and accepts the BGP connection initiated by the remote
>          system." — §6.8, `rfc4271.txt:1978-1982`

- Strength: description. Class: wire.
- Check idea: The local BGP Identifier is lower than the remote one. A collision occurs. The local system closes the connection that is in OpenConfirm and keeps the connection that the remote peer initiated.

### RFC4271-COLL-9

**Otherwise, the local system closes the new connection and keeps the existing one.**

> "3) Otherwise, the local system closes the newly created BGP
>          connection (the one associated with the newly received OPEN
>          message), and continues to use the existing one (the one that
>          is already in the OpenConfirm state)." — §6.8, `rfc4271.txt:1984-1987`

- Strength: description. Class: wire.
- Check idea: The local BGP Identifier is higher than the remote one. A collision occurs. The local system closes the connection with the new OPEN message and keeps the OpenConfirm connection.

### RFC4271-COLL-10

**Unless configuration allows it, a collision with an Established connection closes the new connection.**

> "Unless allowed via configuration, a connection collision with an
>    existing BGP connection that is in the Established state causes
>    closing of the newly created connection." — §6.8, `rfc4271.txt:1989-1991`

- Strength: description. Class: wire.
- Check idea: Keep a connection to a peer in Established. The same peer opens a second connection and sends an OPEN message. The local system closes the new connection.

### RFC4271-COLL-11

**A collision cannot be detected with connections in Idle, Connect or Active.**

> "Note that a connection collision cannot be detected with connections
>    that are in Idle, Connect, or Active states." — §6.8, `rfc4271.txt:1993-1994`

- Strength: description. Class: internal.
- Check idea: Hold a connection to a peer in Active and open a second connection from that peer. The local system does not run the collision resolution for the Active connection.

### RFC4271-COLL-12

**The local system closes a connection from the collision procedure with a NOTIFICATION message with Error Code Cease.**

> "Closing the BGP connection (that results from the collision
>    resolution procedure) is accomplished by sending the NOTIFICATION
>    message with the Error Code Cease." — §6.8, `rfc4271.txt:1996-1998`

- Strength: description. Class: error-signal.
- Check idea: Cause a collision. The local system sends a NOTIFICATION message with Error Code Cease on the connection that it closes.

## FSM: The FSM and its session attributes

### RFC4271-FSM-1

**A BGP implementation may use other data structures and another FSM, if the functions and the visible behavior stay the same.**

> "The data structures and FSM described in this document are conceptual
> and do not have to be implemented precisely as described here, as
> long as the implementations support the described functionality and
> they exhibit the same externally visible behavior." — §8, `rfc4271.txt:2025-2028`

- Strength: description. Class: end-to-end.
- Check idea: Observe a BGP speaker on the TCP connection. Its messages and their order must match the FSM of this section, whatever the internal design.

### RFC4271-FSM-2

**Each BGP connection has eight mandatory session attributes.**

> "Session attributes required (mandatory) for each connection are:
> 1) State
> 2) ConnectRetryCounter
> 3) ConnectRetryTimer
> 4) ConnectRetryTime
> 5) HoldTimer
> 6) HoldTime
> 7) KeepaliveTimer
> 8) KeepaliveTime" — §8, `rfc4271.txt:2036-2045`

- Strength: description. Class: internal.
- Check idea: Inspect the state kept for one BGP connection. Check that State, ConnectRetryCounter, ConnectRetryTimer, ConnectRetryTime, HoldTimer, HoldTime, KeepaliveTimer and KeepaliveTime all exist.

### RFC4271-FSM-3

**The State attribute holds the current state of the BGP FSM.**

> "The state session attribute indicates the current state of the BGP
> FSM." — §8, `rfc4271.txt:2047-2048`

- Strength: description. Class: internal.
- Check idea: Drive one BGP connection through its states. Check that State shows Idle, Connect, Active, OpenSent, OpenConfirm or Established at each step.

### RFC4271-FSM-4

**The ConnectRetryCounter counts how many times the BGP peer tried to establish a peer session.**

> "The ConnectRetryCounter indicates the number of times a BGP
> peer has tried to establish a peer session." — §8, `rfc4271.txt:2048-2049`

- Strength: description. Class: internal.
- Check idea: Let the connection attempts fail several times. Check that ConnectRetryCounter increases with each attempt.

### RFC4271-FSM-5

**Each timer has a timer and a time, and the time is the initial value of the timer.**

> "The mandatory attributes related to timers are described in Section
> 10. Each timer has a "timer" and a "time" (the initial value)." — §8, `rfc4271.txt:2051-2052`

- Strength: description. Class: internal.
- Check idea: Start a timer of a BGP connection. Check that the timer starts at the value of its matching time attribute.

### RFC4271-FSM-6

**A speaker may support the thirteen optional session attributes, per connection or per local system.**

> "The optional Session attributes are listed below. These optional
> attributes may be supported, either per connection or per local
> system:
> 1) AcceptConnectionsUnconfiguredPeers
> 2) AllowAutomaticStart
> 3) AllowAutomaticStop
> 4) CollisionDetectEstablishedState
> 5) DampPeerOscillations
> 6) DelayOpen
> 7) DelayOpenTime
> 8) DelayOpenTimer
> 9) IdleHoldTime
> 10) IdleHoldTimer
> 11) PassiveTcpEstablishment
> 12) SendNOTIFICATIONwithoutOPEN
> 13) TrackTcpState" — §8, `rfc4271.txt:2054-2070`

- Strength: may. Class: internal.
- Check idea: Inspect the optional attributes of a speaker. Check that each one that it supports applies per connection or per local system.

### RFC4271-FSM-7

**For each optional timer group, the first attribute switches the timer function on, the time is the initial value, and the timer is the actual timer.**

> "Two groups of the attributes which relate to timers
> are:
> group 1: DelayOpen, DelayOpenTime, DelayOpenTimer
> group 2: DampPeerOscillations, IdleHoldTime, IdleHoldTimer" — §8, `rfc4271.txt:2079-2085`
>
> "The first parameter (DelayOpen, DampPeerOscillations) is an optional
> attribute that indicates that the Timer function is active. The
> "Time" value specifies the initial value for the "Timer"
> (DelayOpenTime, IdleHoldTime). The "Timer" specifies the actual
> timer." — §8, `rfc4271.txt:2087-2091`

- Strength: description. Class: internal.
- Check idea: Set DelayOpen or DampPeerOscillations to TRUE. Check that the timer runs from DelayOpenTime or IdleHoldTime. With the flag FALSE, check that the timer does not run.

## OPTEV: Optional events and optional session attributes

### RFC4271-OPTEV-1

**An event is an input of the BGP FSM, and an event is mandatory or optional.**

> "The Inputs to the BGP FSM are events. Events can either be mandatory
> or optional." — §8.1.1, `rfc4271.txt:2102-2103`

- Strength: description. Class: internal.
- Check idea: Check that each of the 28 events of the FSM is marked mandatory or optional.

### RFC4271-OPTEV-2

**Some optional events are linked to optional session attributes, which enable groups of FSM functions.**

> "Some optional events are linked to optional session
> attributes. Optional session attributes enable several groups of FSM
> functionality." — §8.1.1, `rfc4271.txt:2103-2105`

- Strength: description. Class: internal.
- Check idea: Set an optional session attribute to TRUE. Check that the FSM accepts the events linked to this attribute.

### RFC4271-OPTEV-3

**AllowAutomaticStart says that the BGP connection supports an automatic start.**

> "The term
> "automatic" refers to a start being issued to the
> BGP peer connection FSM when such logic determines
> that the BGP peer connection should be restarted." — §8.1.1, `rfc4271.txt:2119-2126`
>
> "The AllowAutomaticStart attribute specifies that
> this BGP connection supports automatic starting of
> the BGP connection." — §8.1.1, `rfc4271.txt:2135-2137`

- Strength: description. Class: internal.
- Check idea: Set AllowAutomaticStart to TRUE. Check that an automatic start event starts the BGP connection.

### RFC4271-OPTEV-4

**With AllowAutomaticStart, the peer may be restarted many times, and other options set the restart rate.**

> "If the BGP implementation supports
> AllowAutomaticStart, the peer may be repeatedly
> restarted. Three other options control the rate
> at which the automatic restart occurs:
> DampPeerOscillations, IdleHoldTime, and the
> IdleHoldTimer." — §8.1.1, `rfc4271.txt:2139-2144`

- Strength: may. Class: internal.
- Check idea: Stop and automatically restart one peer many times. Observe that the spacing of restarts follows DampPeerOscillations, IdleHoldTime and IdleHoldTimer.

### RFC4271-OPTEV-5

**DampPeerOscillations says that the implementation damps oscillations of peers after sequences of automatic start and automatic stop.**

> "The DampPeerOscillations option specifies that the
> implementation engages additional logic to damp
> the oscillations of BGP peers in the face of
> sequences of automatic start and automatic stop." — §8.1.1, `rfc4271.txt:2146-2149`

- Strength: description. Class: end-to-end.
- Check idea: Cause repeated automatic start and automatic stop of one peer. Observe that the local system delays the later restarts.

### RFC4271-OPTEV-6

**IdleHoldTime is the time that the peer stays in Idle before the next automatic restart, and IdleHoldTimer is the timer that holds it there.**

> "IdleHoldTime specifies the length of time the BGP
> peer is held in the Idle state prior to allowing
> the next automatic restart. The IdleHoldTimer is
> the timer that holds the peer in Idle state." — §8.1.1, `rfc4271.txt:2150-2153`

- Strength: description. Class: internal.
- Check idea: After an automatic stop, measure the time in Idle before the next automatic start. It must equal IdleHoldTime.

### RFC4271-OPTEV-7

**AllowAutomaticStart takes the value TRUE or FALSE.**

> "Values: TRUE or FALSE" — §8.1.1, `rfc4271.txt:2163`

- Strength: description. Class: internal.
- Check idea: Check that the attribute holds one of two values, TRUE or FALSE.

### RFC4271-OPTEV-8

**AllowAutomaticStop says that the BGP connection allows an automatic stop.**

> "This BGP peer session optional attribute indicates
> that the BGP connection allows "automatic"
> stopping of the BGP connection. An "automatic"
> stop is defined as a stop under the control of
> implementation-specific logic. The
> implementation-specific logic is outside the scope
> of this specification." — §8.1.1, `rfc4271.txt:2167-2173`

- Strength: description. Class: internal.
- Check idea: Set AllowAutomaticStop to TRUE. Check that an automatic stop event stops the BGP connection.

### RFC4271-OPTEV-9

**AllowAutomaticStop takes the value TRUE or FALSE.**

> "Values: TRUE or FALSE" — §8.1.1, `rfc4271.txt:2175`

- Strength: description. Class: internal.
- Check idea: Check that the attribute holds one of two values, TRUE or FALSE.

### RFC4271-OPTEV-10

**DampPeerOscillations says that the connection uses logic that damps peer oscillations in the Idle state.**

> "The DampPeerOscillations optional session
> attribute indicates that the BGP connection is
> using logic that damps BGP peer oscillations in
> the Idle State." — §8.1.1, `rfc4271.txt:2179-2182`
>
> "Value: TRUE or FALSE" — §8.1.1, `rfc4271.txt:2191`

- Strength: description. Class: internal.
- Check idea: Set DampPeerOscillations to TRUE. Check that the oscillation damping acts while the connection is in Idle. The value is TRUE or FALSE.

### RFC4271-OPTEV-11

**IdleHoldTime is the value that the IdleHoldTimer starts with, in seconds.**

> "Description: The IdleHoldTime is the value that is set in the
> IdleHoldTimer." — §8.1.1, `rfc4271.txt:2195-2196`
>
> "Values: Time in seconds" — §8.1.1, `rfc4271.txt:2198`

- Strength: description. Class: internal.
- Check idea: Set IdleHoldTime to a number of seconds. Check that the IdleHoldTimer starts with that value.

### RFC4271-OPTEV-12

**IdleHoldTimer keeps the peer in Idle for a fixed time, and it aids control of peer oscillation.**

> "Description: The IdleHoldTimer aids in controlling BGP peer
> oscillation. The IdleHoldTimer is used to keep
> the BGP peer in Idle for a particular duration." — §8.1.1, `rfc4271.txt:2202-2204`
>
> "Values: Time in seconds" — §8.1.1, `rfc4271.txt:2208`

- Strength: description. Class: internal.
- Check idea: Start the IdleHoldTimer. Check that the connection stays in Idle until the IdleHoldTimer_Expires event.

### RFC4271-OPTEV-13

**AcceptConnectionsUnconfiguredPeers lets the FSM accept or reject BGP connections from neighbors that are not pre-configured.**

> "The BGP FSM optionally allows the acceptance of
> BGP peer connections from neighbors that are not
> pre-configured. The
> "AcceptConnectionsUnconfiguredPeers" optional
> session attribute allows the FSM to support the
> state transitions that allow the implementation to
> accept or reject these unconfigured peers." — §8.1.1, `rfc4271.txt:2216-2222`
>
> "Value: True or False" — §8.1.1, `rfc4271.txt:2228`

- Strength: description. Class: end-to-end.
- Check idea: Set the attribute to TRUE. Open a TCP connection from an unconfigured neighbor. Check that the speaker may accept it. The value is True or False.

### RFC4271-OPTEV-14

**PassiveTcpEstablishment says that the FSM waits for the remote peer to open the BGP TCP connection.**

> "Description: This option indicates that the BGP FSM will
> passively wait for the remote BGP peer to
> establish the BGP TCP connection." — §8.1.1, `rfc4271.txt:2247-2249`
>
> "value: TRUE or FALSE" — §8.1.1, `rfc4271.txt:2251`

- Strength: description. Class: wire.
- Check idea: Set the attribute to TRUE and start the connection. Observe that the local system sends no TCP SYN and waits for the remote peer to send one.

### RFC4271-OPTEV-15

**Normally the FSM tracks only the end result of a TCP connection attempt, not single TCP messages.**

> "The BGP FSM normally tracks the end result of a
> TCP connection attempt rather than individual TCP
> messages." — §8.1.1, `rfc4271.txt:2255-2257`

- Strength: description. Class: internal.
- Check idea: Make a TCP connection attempt without TrackTcpState. Check that the FSM sees only the success or the failure of the attempt.

### RFC4271-OPTEV-16

**With TrackTcpState the FSM may support more interaction with the TCP connection negotiation.**

> "Optionally, the BGP FSM can support
> additional interaction with the TCP connection
> negotiation." — §8.1.1, `rfc4271.txt:2257-2259`
>
> "Value: TRUE or FALSE" — §8.1.1, `rfc4271.txt:2264`

- Strength: may. Class: internal.
- Check idea: Set TrackTcpState to TRUE. Check that the FSM reacts to the TCP connection request events 14 and 15. The value is TRUE or FALSE.

### RFC4271-OPTEV-17

**DelayOpen lets an implementation delay the OPEN message for DelayOpenTime, so that the remote peer can send its OPEN first.**

> "Description: The DelayOpen optional session attribute allows
> implementations to be configured to delay sending
> an OPEN message for a specific time period
> (DelayOpenTime). The delay allows the remote BGP
> Peer time to send the first OPEN message." — §8.1.1, `rfc4271.txt:2275-2279`
>
> "Value: TRUE or FALSE" — §8.1.1, `rfc4271.txt:2281`

- Strength: description. Class: wire.
- Check idea: Set DelayOpen to TRUE and open the TCP connection. Observe that the local system sends no OPEN for DelayOpenTime seconds, unless it receives an OPEN first.

### RFC4271-OPTEV-18

**DelayOpenTime is the initial value of the DelayOpenTimer, in seconds.**

> "Description: The DelayOpenTime is the initial value set in the
> DelayOpenTimer." — §8.1.1, `rfc4271.txt:2285-2286`
>
> "Value: Time in seconds" — §8.1.1, `rfc4271.txt:2288`

- Strength: description. Class: internal.
- Check idea: Set DelayOpenTime to a number of seconds. Check that the DelayOpenTimer starts with that value.

### RFC4271-OPTEV-19

**DelayOpenTimer delays the sending of an OPEN message on a connection.**

> "The DelayOpenTimer optional session attribute is
> used to delay the sending of an OPEN message on a
> connection." — §8.1.1, `rfc4271.txt:2292-2293`, `rfc4271.txt:2303`
>
> "Value: Time in seconds" — §8.1.1, `rfc4271.txt:2306`

- Strength: description. Class: wire.
- Check idea: Run the DelayOpenTimer on a connection. Observe that no OPEN message leaves before the timer expires (Event 12).

### RFC4271-OPTEV-20

**SendNOTIFICATIONwithoutOPEN lets a peer send a NOTIFICATION message before it sends an OPEN message.**

> "The SendNOTIFICATIONwithoutOPEN allows a peer to
> send a NOTIFICATION without first sending an OPEN
> message." — §8.1.1, `rfc4271.txt:2310-2312`
>
> "Value: True or False" — §8.1.1, `rfc4271.txt:2317`

- Strength: description. Class: error-signal.
- Check idea: Set the attribute to TRUE and cause an error before any OPEN. Observe a NOTIFICATION message with no OPEN before it.

### RFC4271-OPTEV-21

**Without SendNOTIFICATIONwithoutOPEN, a peer must send an OPEN message before it sends a NOTIFICATION message.**

> "Without this optional session attribute,
> the BGP connection assumes that an OPEN message
> must be sent by a peer prior to the peer sending a
> NOTIFICATION message." — §8.1.1, `rfc4271.txt:2312-2315`

- Strength: must. Class: error-signal.
- Check idea: Leave the attribute FALSE and cause an error before any OPEN. Observe that the speaker sends an OPEN message first, then the NOTIFICATION message.

### RFC4271-OPTEV-22

**Normally the speaker ignores a Detect Collision in the Established state.**

> "Normally, a Detect Collision (see Section 6.8)
> will be ignored in the Established state." — §8.1.1, `rfc4271.txt:2321-2323`

- Strength: description. Class: end-to-end.
- Check idea: In Established, make a second connection to the same peer. Observe that the speaker keeps the first connection and takes no action for the collision.

### RFC4271-OPTEV-23

**CollisionDetectEstablishedState says that the connection processes collisions in the Established state.**

> "This
> optional session attribute indicates that this BGP
> connection processes collisions in the Established
> state." — §8.1.1, `rfc4271.txt:2322-2325`
>
> "Value: True or False" — §8.1.1, `rfc4271.txt:2327`

- Strength: description. Class: end-to-end.
- Check idea: Set the attribute to TRUE. In Established, make a second connection to the same peer. Observe that the speaker applies the collision rules of Section 6.8.

### RFC4271-OPTEV-24

**The optional session attributes may be pre-defined and not readable through management interfaces.**

> "The optional session attributes may be pre-defined for an
> implementation and not readable via management interfaces
> for existing correct implementations. As newer BGP MIBs
> (version 2 and beyond) are supported, these fields will be
> accessible via a management interface." — §8.1.1, `rfc4271.txt:2329-2335`

- Strength: may. Class: internal.
- Check idea: Read an optional session attribute through a management interface. The attribute may not be readable on an existing implementation.

## ADMEV: Administrative events

### RFC4271-ADMEV-1

**Only Events 1 and 2 are mandatory administrative events, and Events 3 to 8 are optional.**

> "Note that only Event 1 (ManualStart) and Event 2 (ManualStop) are
> mandatory administrative events. All other administrative events are
> optional (Events 3-8)." — §8.1.2, `rfc4271.txt:2359-2361`

- Strength: description. Class: internal.
- Check idea: Check that the speaker supports ManualStart and ManualStop. Events 3 to 8 are optional.

### RFC4271-ADMEV-2

**Each event has optional session attributes that should be set at each stage.**

> "Each event below has a name, definition,
> status (mandatory or optional), and the optional session attributes
> that SHOULD be set at each stage." — §8.1.2, `rfc4271.txt:2361-2363`

- Strength: should. Class: internal.
- Check idea: Generate Event 1 to Event 8. Check that the attributes named for the event have the stated values.

### RFC4271-ADMEV-3

**When the local system generates Events 1 to 8, it verifies the conditions of the Optional Attribute Status.**

> "When generating Event 1 through
> Event 8 for the BGP FSM, the conditions specified in the "Optional
> Attribute Status" section are verified." — §8.1.2, `rfc4271.txt:2363-2365`

- Strength: description. Class: internal.
- Check idea: Generate Event 1 to Event 8. Check that the local system verifies the attribute conditions of the event.

### RFC4271-ADMEV-4

**If a condition of the Optional Attribute Status is not met, the local system logs an FSM error.**

> "If any of these conditions
> are not satisfied, then the local system should log an FSM error." — §8.1.2, `rfc4271.txt:2365-2366`

- Strength: should. Class: internal.
- Check idea: Generate an event with one attribute condition not met. Check that the local system logs an FSM error.

### RFC4271-ADMEV-5

**The optional session attributes and the administrative states may be implicit in an implementation.**

> "The settings of optional session attributes may be implicit in some
> implementations, and therefore may not be set explicitly by an
> external operator action." — §8.1.2, `rfc4271.txt:2368-2370`
>
> "The administrative
> states described below may also be implicit in some implementations
> and not directly configurable by an external operator." — §8.1.2, `rfc4271.txt:2371-2373`

- Strength: may. Class: internal.
- Check idea: Start a peer on an implementation that has no explicit attribute setting. Check that the implicit setting gives the same events as an explicit setting.

### RFC4271-ADMEV-6

**Event 1, ManualStart, is a mandatory event that starts the peer connection by the local administrator.**

> "Definition: Local system administrator manually starts the peer
> connection." — §8.1.2, `rfc4271.txt:2377-2378`
>
> "Status: Mandatory" — §8.1.2, `rfc4271.txt:2380`

- Strength: description. Class: internal.
- Check idea: Issue a manual start from the local administrator. Check that the connection leaves Idle.

### RFC4271-ADMEV-7

**For Event 1, the PassiveTcpEstablishment attribute should be FALSE.**

> "Status: The PassiveTcpEstablishment attribute SHOULD be set
> to FALSE." — §8.1.2, `rfc4271.txt:2384-2385`

- Strength: should. Class: internal.
- Check idea: Issue ManualStart. Check that PassiveTcpEstablishment is FALSE.

### RFC4271-ADMEV-8

**Event 2, ManualStop, is a mandatory event that stops the peer connection by the local administrator, with no link to optional attributes.**

> "Definition: Local system administrator manually stops the peer
> connection." — §8.1.2, `rfc4271.txt:2389-2390`
>
> "Status: Mandatory" — §8.1.2, `rfc4271.txt:2392`
>
> "Status: No interaction with any optional attributes." — §8.1.2, `rfc4271.txt:2396`

- Strength: description. Class: internal.
- Check idea: Issue a manual stop with any optional attribute setting. Check that the connection stops in each case.

### RFC4271-ADMEV-9

**Event 3, AutomaticStart, is an optional event that starts the BGP connection automatically.**

> "Definition: Local system automatically starts the BGP
> connection." — §8.1.2, `rfc4271.txt:2400-2401`
>
> "Status: Optional, depending on local system" — §8.1.2, `rfc4271.txt:2403`

- Strength: description. Class: internal.
- Check idea: Make the local system start the BGP connection by its own logic. Check that the connection leaves Idle.

### RFC4271-ADMEV-10

**For Event 3, AllowAutomaticStart should be TRUE, PassiveTcpEstablishment should be FALSE and DampPeerOscillations should be FALSE.**

> "Status: 1) The AllowAutomaticStart attribute SHOULD be set
> to TRUE if this event occurs.
> 2) If the PassiveTcpEstablishment optional session
> attribute is supported, it SHOULD be set to
> FALSE.
> 3) If the DampPeerOscillations is supported, it
> SHOULD be set to FALSE when this event occurs." — §8.1.2, `rfc4271.txt:2417-2423`

- Strength: should. Class: internal.
- Check idea: Generate AutomaticStart. Check that AllowAutomaticStart is TRUE, and that PassiveTcpEstablishment and DampPeerOscillations are FALSE where supported.

### RFC4271-ADMEV-11

**Event 4, ManualStart_with_PassiveTcpEstablishment, is an optional event that starts the connection manually and waits for the remote peer to open TCP.**

> "Definition: Local system administrator manually starts the peer
> connection, but has PassiveTcpEstablishment
> enabled. The PassiveTcpEstablishment optional
> attribute indicates that the peer will listen prior
> to establishing the connection." — §8.1.2, `rfc4271.txt:2427-2431`
>
> "Status: Optional, depending on local system" — §8.1.2, `rfc4271.txt:2433`

- Strength: description. Class: wire.
- Check idea: Issue a manual start with passive establishment. Observe that the local system listens and sends no TCP SYN.

### RFC4271-ADMEV-12

**For Event 4, PassiveTcpEstablishment should be TRUE and DampPeerOscillations should be FALSE.**

> "Status: 1) The PassiveTcpEstablishment attribute SHOULD be
> set to TRUE if this event occurs.
> 2) The DampPeerOscillations attribute SHOULD be set
> to FALSE when this event occurs." — §8.1.2, `rfc4271.txt:2437-2440`

- Strength: should. Class: internal.
- Check idea: Generate ManualStart_with_PassiveTcpEstablishment. Check that PassiveTcpEstablishment is TRUE and DampPeerOscillations is FALSE.

### RFC4271-ADMEV-13

**Event 5, AutomaticStart_with_PassiveTcpEstablishment, is an optional event that starts the connection automatically and waits for the remote peer to open TCP.**

> "Definition: Local system automatically starts the BGP
> connection with the PassiveTcpEstablishment
> enabled. The PassiveTcpEstablishment optional
> attribute indicates that the peer will listen prior
> to establishing a connection." — §8.1.2, `rfc4271.txt:2444-2448`
>
> "Status: Optional, depending on local system" — §8.1.2, `rfc4271.txt:2450`

- Strength: description. Class: wire.
- Check idea: Make the local system start automatically with passive establishment. Observe that it listens and sends no TCP SYN.

### RFC4271-ADMEV-14

**For Event 5, AllowAutomaticStart and PassiveTcpEstablishment should be TRUE, and DampPeerOscillations should be FALSE.**

> "Status: 1) The AllowAutomaticStart attribute SHOULD be set
> to TRUE.
> 2) The PassiveTcpEstablishment attribute SHOULD be
> set to TRUE.
> 3) If the DampPeerOscillations attribute is
> supported, the DampPeerOscillations SHOULD be
> set to FALSE." — §8.1.2, `rfc4271.txt:2454-2460`

- Strength: should. Class: internal.
- Check idea: Generate AutomaticStart_with_PassiveTcpEstablishment. Check the three attribute values.

### RFC4271-ADMEV-15

**Event 6, AutomaticStart_with_DampPeerOscillations, is an optional event that starts the connection automatically with damping on.**

> "Definition: Local system automatically starts the BGP peer
> connection with peer oscillation damping enabled.
> The exact method of damping persistent peer
> oscillations is determined by the implementation
> and is outside the scope of this document." — §8.1.2, `rfc4271.txt:2473-2477`
>
> "Status: Optional, depending on local system." — §8.1.2, `rfc4271.txt:2479`

- Strength: description. Class: internal.
- Check idea: Make the local system start automatically with damping. Check that the connection starts and that the damping method is up to the implementation.

### RFC4271-ADMEV-16

**For Event 6, AllowAutomaticStart and DampPeerOscillations should be TRUE, and PassiveTcpEstablishment should be FALSE.**

> "Status: 1) The AllowAutomaticStart attribute SHOULD be set
> to TRUE.
> 2) The DampPeerOscillations attribute SHOULD be set
> to TRUE.
> 3) The PassiveTcpEstablishment attribute SHOULD be
> set to FALSE." — §8.1.2, `rfc4271.txt:2483-2488`

- Strength: should. Class: internal.
- Check idea: Generate AutomaticStart_with_DampPeerOscillations. Check the three attribute values.

### RFC4271-ADMEV-17

**Event 7 is an optional event that starts the connection automatically with damping on and with passive TCP establishment.**

> "Event 7: AutomaticStart_with_DampPeerOscillations_and_
> PassiveTcpEstablishment" — §8.1.2, `rfc4271.txt:2490-2491`
>
> "Definition: Local system automatically starts the BGP peer
> connection with peer oscillation damping enabled
> and PassiveTcpEstablishment enabled. The exact
> method of damping persistent peer oscillations is
> determined by the implementation and is outside the
> scope of this document." — §8.1.2, `rfc4271.txt:2493-2498`
>
> "Status: Optional, depending on local system" — §8.1.2, `rfc4271.txt:2500`

- Strength: description. Class: wire.
- Check idea: Make the local system start automatically with damping and passive establishment. Observe that it listens and sends no TCP SYN.

### RFC4271-ADMEV-18

**For Event 7, AllowAutomaticStart, DampPeerOscillations and PassiveTcpEstablishment should all be TRUE.**

> "Status: 1) The AllowAutomaticStart attribute SHOULD be set
> to TRUE.
> 2) The DampPeerOscillations attribute SHOULD be set
> to TRUE.
> 3) The PassiveTcpEstablishment attribute SHOULD be
> set to TRUE." — §8.1.2, `rfc4271.txt:2504-2509`

- Strength: should. Class: internal.
- Check idea: Generate Event 7. Check that the three attributes are TRUE.

### RFC4271-ADMEV-19

**Event 8, AutomaticStop, is an optional event that stops the BGP connection automatically.**

> "Definition: Local system automatically stops the BGP
> connection." — §8.1.2, `rfc4271.txt:2513-2514`
>
> "Status: Optional, depending on local system" — §8.1.2, `rfc4271.txt:2527`

- Strength: description. Class: end-to-end.
- Check idea: Make the local system stop the BGP connection by its own logic. Observe that the connection closes.

### RFC4271-ADMEV-20

**For Event 8, AllowAutomaticStop should be TRUE.**

> "Status: 1) The AllowAutomaticStop attribute SHOULD be TRUE." — §8.1.2, `rfc4271.txt:2531`

- Strength: should. Class: internal.
- Check idea: Generate AutomaticStop. Check that AllowAutomaticStop is TRUE.

## TMREV: Timer events

### RFC4271-TMREV-1

**Event 9, ConnectRetryTimer_Expires, is a mandatory event that occurs when the ConnectRetryTimer expires.**

> "Definition: An event generated when the ConnectRetryTimer
> expires." — §8.1.3, `rfc4271.txt:2537-2538`
>
> "Status: Mandatory" — §8.1.3, `rfc4271.txt:2540`

- Strength: description. Class: internal.
- Check idea: Let the ConnectRetryTimer run out. Check that the FSM gets Event 9.

### RFC4271-TMREV-2

**Event 10, HoldTimer_Expires, is a mandatory event that occurs when the HoldTimer expires.**

> "Definition: An event generated when the HoldTimer expires." — §8.1.3, `rfc4271.txt:2544`
>
> "Status: Mandatory" — §8.1.3, `rfc4271.txt:2546`

- Strength: description. Class: internal.
- Check idea: Let the HoldTimer run out. Check that the FSM gets Event 10.

### RFC4271-TMREV-3

**Event 11, KeepaliveTimer_Expires, is a mandatory event that occurs when the KeepaliveTimer expires.**

> "Definition: An event generated when the KeepaliveTimer expires." — §8.1.3, `rfc4271.txt:2550`
>
> "Status: Mandatory" — §8.1.3, `rfc4271.txt:2552`

- Strength: description. Class: internal.
- Check idea: Let the KeepaliveTimer run out. Check that the FSM gets Event 11.

### RFC4271-TMREV-4

**Event 12, DelayOpenTimer_Expires, is an optional event that occurs when the DelayOpenTimer expires.**

> "Definition: An event generated when the DelayOpenTimer expires." — §8.1.3, `rfc4271.txt:2556`
>
> "Status: Optional" — §8.1.3, `rfc4271.txt:2558`

- Strength: description. Class: internal.
- Check idea: Let the DelayOpenTimer run out. Check that the FSM gets Event 12.

### RFC4271-TMREV-5

**For Event 12, DelayOpen should be TRUE, and DelayOpenTime and DelayOpenTimer should be supported.**

> "Status: If this event occurs,
> 1) DelayOpen attribute SHOULD be set to TRUE,
> 2) DelayOpenTime attribute SHOULD be supported,
> 3) DelayOpenTimer SHOULD be supported." — §8.1.3, `rfc4271.txt:2562-2565`

- Strength: should. Class: internal.
- Check idea: Generate Event 12. Check that DelayOpen is TRUE and that the DelayOpenTime and DelayOpenTimer attributes exist.

### RFC4271-TMREV-6

**Event 13, IdleHoldTimer_Expires, is an optional event that occurs when the IdleHoldTimer expires after the back-off wait.**

> "Definition: An event generated when the IdleHoldTimer expires,
> indicating that the BGP connection has completed
> waiting for the back-off period to prevent BGP peer
> oscillation." — §8.1.3, `rfc4271.txt:2569-2572`
>
> "Status: Optional" — §8.1.3, `rfc4271.txt:2592`

- Strength: description. Class: internal.
- Check idea: Let the IdleHoldTimer run out. Check that the FSM gets Event 13 after the back-off period.

### RFC4271-TMREV-7

**The IdleHoldTimer is used only when DampPeerOscillations is TRUE.**

> "The IdleHoldTimer is only used when the persistent
> peer oscillation damping function is enabled by
> setting the DampPeerOscillations optional attribute
> to TRUE." — §8.1.3, `rfc4271.txt:2583-2586`

- Strength: description. Class: internal.
- Check idea: Set DampPeerOscillations to FALSE. Check that no IdleHoldTimer runs. Set it to TRUE and check that the timer runs.

### RFC4271-TMREV-8

**An implementation without peer oscillation damping may have no IdleHoldTimer.**

> "Implementations not implementing the persistent
> peer oscillation damping function may not have the
> IdleHoldTimer." — §8.1.3, `rfc4271.txt:2588-2590`

- Strength: may. Class: internal.
- Check idea: On an implementation without damping, check that it has no IdleHoldTimer and gets no Event 13.

### RFC4271-TMREV-9

**For Event 13, DampPeerOscillations should be TRUE and the IdleHoldTimer should have just expired.**

> "Status: If this event occurs:
> 1) DampPeerOscillations attribute SHOULD be set to
> TRUE.
> 2) IdleHoldTimer SHOULD have just expired." — §8.1.3, `rfc4271.txt:2596-2599`

- Strength: should. Class: internal.
- Check idea: Generate Event 13. Check that DampPeerOscillations is TRUE and that the IdleHoldTimer has just expired.

## TCPEV: TCP connection-based events

### RFC4271-TCPEV-1

**Event 14, TcpConnection_Valid, is an optional event for a TCP connection request with a valid source and destination address and port.**

> "Definition: Event indicating the local system reception of a
> TCP connection request with a valid source IP
> address, TCP port, destination IP address, and TCP
> Port. The definition of invalid source and invalid
> destination IP address is determined by the
> implementation." — §8.1.4, `rfc4271.txt:2605-2610`
>
> "Status: Optional" — §8.1.4, `rfc4271.txt:2618`

- Strength: description. Class: wire.
- Check idea: Send a TCP SYN with valid addresses and ports to the local system. Check that the FSM gets Event 14.

### RFC4271-TCPEV-2

**The destination port of BGP should be port 179.**

> "BGP's destination port SHOULD be port 179, as
> defined by IANA." — §8.1.4, `rfc4271.txt:2612-2613`

- Strength: should. Class: wire.
- Check idea: Send a TCP SYN to port 179. Check that the local system accepts it as a BGP connection request.

### RFC4271-TCPEV-3

**A TCP connection request is a TCP SYN that the local system receives.**

> "TCP connection request is denoted by the local
> system receiving a TCP SYN." — §8.1.4, `rfc4271.txt:2615-2616`

- Strength: description. Class: wire.
- Check idea: Send a TCP SYN to the local system. Check that the FSM treats it as a connection request.

### RFC4271-TCPEV-4

**For Event 14, TrackTcpState should be TRUE.**

> "Status: 1) The TrackTcpState attribute SHOULD be set to
> TRUE if this event occurs." — §8.1.4, `rfc4271.txt:2622-2623`

- Strength: should. Class: internal.
- Check idea: Generate Event 14. Check that TrackTcpState is TRUE.

### RFC4271-TCPEV-5

**Event 15, Tcp_CR_Invalid, is an optional event for a TCP connection request with an invalid source or destination address or port.**

> "Definition: Event indicating the local system reception of a
> TCP connection request with either an invalid
> source address or port number, or an invalid
> destination address or port number." — §8.1.4, `rfc4271.txt:2627-2630`
>
> "Status: Optional" — §8.1.4, `rfc4271.txt:2645`

- Strength: description. Class: wire.
- Check idea: Send a TCP SYN with an invalid source or destination to the local system. Check that the FSM gets Event 15.

### RFC4271-TCPEV-6

**The BGP destination port number should be 179.**

> "BGP destination port number SHOULD be 179, as
> defined by IANA." — §8.1.4, `rfc4271.txt:2639-2640`

- Strength: should. Class: wire.
- Check idea: Send a TCP SYN to a port other than 179. Check that the FSM treats it as invalid.

### RFC4271-TCPEV-7

**A TCP connection request occurs when the local system receives a TCP SYN.**

> "A TCP connection request occurs when the local
> system receives a TCP SYN." — §8.1.4, `rfc4271.txt:2642-2643`

- Strength: description. Class: wire.
- Check idea: Send a TCP SYN to the local system. Check that this starts a connection request.

### RFC4271-TCPEV-8

**For Event 15, TrackTcpState should be TRUE.**

> "Status: 1) The TrackTcpState attribute should be set to
> TRUE if this event occurs." — §8.1.4, `rfc4271.txt:2649-2650`

- Strength: should. Class: internal.
- Check idea: Generate Event 15. Check that TrackTcpState is TRUE.

### RFC4271-TCPEV-9

**Event 16, Tcp_CR_Acked, is a mandatory event after the local TCP sent SYN, received SYN/ACK and sent ACK.**

> "Definition: Event indicating the local system's request to
> establish a TCP connection to the remote peer.
> The local system's TCP connection sent a TCP SYN,
> received a TCP SYN/ACK message, and sent a TCP ACK." — §8.1.4, `rfc4271.txt:2654-2658`
>
> "Status: Mandatory" — §8.1.4, `rfc4271.txt:2660`

- Strength: description. Class: wire.
- Check idea: Open a TCP connection from the local system. After the SYN, SYN/ACK and ACK on the link, check that the FSM gets Event 16.

### RFC4271-TCPEV-10

**Event 17, TcpConnectionConfirmed, is a mandatory event after the local TCP sent SYN/ACK and received the final ACK.**

> "Definition: Event indicating that the local system has received
> a confirmation that the TCP connection has been
> established by the remote site.
> The remote peer's TCP engine sent a TCP SYN. The
> local peer's TCP engine sent a SYN, ACK message and
> now has received a final ACK." — §8.1.4, `rfc4271.txt:2664-2670`
>
> "Status: Mandatory" — §8.1.4, `rfc4271.txt:2672`

- Strength: description. Class: wire.
- Check idea: Let the remote peer open a TCP connection. After the final ACK arrives, check that the FSM gets Event 17.

### RFC4271-TCPEV-11

**Event 18, TcpConnectionFails, is a mandatory event when the local system gets a TCP connection failure notice.**

> "Definition: Event indicating that the local system has received
> a TCP connection failure notice.
> The remote BGP peer's TCP machine could have sent a
> FIN. The local peer would respond with a FIN-ACK.
> Another possibility is that the local peer
> indicated a timeout in the TCP connection and
> downed the connection." — §8.1.4, `rfc4271.txt:2676-2683`
>
> "Status: Mandatory" — §8.1.4, `rfc4271.txt:2685`

- Strength: description. Class: wire.
- Check idea: Close or time out the TCP connection, for example with a FIN from the remote peer. Check that the FSM gets Event 18.

## MSGEV: BGP message-based events

### RFC4271-MSGEV-1

**Event 19, BGPOpen, is a mandatory event that occurs when a valid OPEN message arrives.**

> "Definition: An event is generated when a valid OPEN message has
> been received." — §8.1.5, `rfc4271.txt:2699-2700`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2702`

- Strength: description. Class: wire.
- Check idea: Send a valid OPEN message to the local system. Check that the FSM gets Event 19.

### RFC4271-MSGEV-2

**For Event 19, DelayOpen should be FALSE and the DelayOpenTimer should not run.**

> "Status: 1) The DelayOpen optional attribute SHOULD be set
> to FALSE.
> 2) The DelayOpenTimer SHOULD not be running." — §8.1.5, `rfc4271.txt:2706-2708`

- Strength: should (DelayOpen FALSE), should not (DelayOpenTimer running). Class: internal.
- Check idea: Send a valid OPEN message with DelayOpen FALSE. Check that no DelayOpenTimer runs.

### RFC4271-MSGEV-3

**Event 20, BGPOpen with DelayOpenTimer running, is an optional event for a valid OPEN message while the local system delays its own OPEN.**

> "Definition: An event is generated when a valid OPEN message has
> been received for a peer that has a successfully
> established transport connection and is currently
> delaying the sending of a BGP open message." — §8.1.5, `rfc4271.txt:2712-2715`
>
> "Status: Optional" — §8.1.5, `rfc4271.txt:2717`

- Strength: description. Class: wire.
- Check idea: Run the DelayOpenTimer on an established TCP connection. Send a valid OPEN message. Check that the FSM gets Event 20.

### RFC4271-MSGEV-4

**For Event 20, DelayOpen should be TRUE and the DelayOpenTimer should be running.**

> "Status: 1) The DelayOpen attribute SHOULD be set to TRUE.
> 2) The DelayOpenTimer SHOULD be running." — §8.1.5, `rfc4271.txt:2721-2722`

- Strength: should. Class: internal.
- Check idea: Generate Event 20. Check that DelayOpen is TRUE and that the DelayOpenTimer runs.

### RFC4271-MSGEV-5

**Event 21, BGPHeaderErr, is a mandatory event when a received BGP message header is not valid.**

> "Definition: An event is generated when a received BGP message
> header is not valid." — §8.1.5, `rfc4271.txt:2726-2727`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2729`

- Strength: description. Class: error-signal.
- Check idea: Send a message with an invalid header. Check that the FSM gets Event 21.

### RFC4271-MSGEV-6

**Event 22, BGPOpenMsgErr, is a mandatory event when an OPEN message with errors arrives.**

> "Definition: An event is generated when an OPEN message has been
> received with errors." — §8.1.5, `rfc4271.txt:2733-2734`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2736`

- Strength: description. Class: error-signal.
- Check idea: Send an OPEN message with an error. Check that the FSM gets Event 22.

### RFC4271-MSGEV-7

**Event 23, OpenCollisionDump, is an optional event for an administrative drop of the connection that lost a collision.**

> "Definition: An event generated administratively when a
> connection collision has been detected while
> processing an incoming OPEN message and this" — §8.1.5, `rfc4271.txt:2740-2742`
>
> "connection has been selected to be disconnected.
> See Section 6.8 for more information on collision
> detection." — §8.1.5, `rfc4271.txt:2751-2753`
>
> "Status: Optional" — §8.1.5, `rfc4271.txt:2761`

- Strength: description. Class: internal.
- Check idea: Make two connections with one peer. Check that the FSM of the connection selected for closing gets Event 23.

### RFC4271-MSGEV-8

**Event 23 is an administrative action of the implementation, and it may occur when the FSM is two linked state machines.**

> "Event 23 is an administrative action generated by
> implementation logic that determines whether this
> connection needs to be dropped per the rules in
> Section 6.8. This event may occur if the FSM is
> implemented as two linked state machines." — §8.1.5, `rfc4271.txt:2755-2759`

- Strength: may. Class: internal.
- Check idea: Implement the FSM as two linked state machines. Check that the collision logic generates Event 23.

### RFC4271-MSGEV-9

**To process Event 23 in Established, CollisionDetectEstablishedState should be TRUE.**

> "Status: If the state machine is to process this event in
> the Established state,
> 1) CollisionDetectEstablishedState optional
> attribute SHOULD be set to TRUE." — §8.1.5, `rfc4271.txt:2765-2768`

- Strength: should. Class: internal.
- Check idea: Generate Event 23 in Established. Check that CollisionDetectEstablishedState is TRUE.

### RFC4271-MSGEV-10

**Event 23 can occur in Idle, Connect, Active, OpenSent and OpenConfirm with no optional attribute set.**

> "Please note: The OpenCollisionDump event can occur
> in Idle, Connect, Active, OpenSent, and OpenConfirm
> without any optional attributes being set." — §8.1.5, `rfc4271.txt:2770-2772`

- Strength: description. Class: internal.
- Check idea: Generate Event 23 in each of the five states with no optional attribute set. Check that the FSM accepts it.

### RFC4271-MSGEV-11

**Event 24, NotifMsgVerErr, is a mandatory event when a NOTIFICATION message with the error "version error" arrives.**

> "An event is generated when a NOTIFICATION message
> with "version error" is received." — §8.1.5, `rfc4271.txt:2776-2777`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2779`

- Strength: description. Class: error-signal.
- Check idea: Send a NOTIFICATION message with the Unsupported Version Number error. Check that the FSM gets Event 24.

### RFC4271-MSGEV-12

**Event 25, NotifMsg, is a mandatory event when a NOTIFICATION message with any other error code arrives.**

> "Definition: An event is generated when a NOTIFICATION message
> is received and the error code is anything but
> "version error"" — §8.1.5, `rfc4271.txt:2783-2785`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2787`

- Strength: description. Class: error-signal.
- Check idea: Send a NOTIFICATION message with an error code other than version error. Check that the FSM gets Event 25.

### RFC4271-MSGEV-13

**Event 26, KeepAliveMsg, is a mandatory event when a KEEPALIVE message arrives.**

> "Definition: An event is generated when a KEEPALIVE message is
> received." — §8.1.5, `rfc4271.txt:2791-2792`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2794`

- Strength: description. Class: wire.
- Check idea: Send a KEEPALIVE message to the local system. Check that the FSM gets Event 26.

### RFC4271-MSGEV-14

**Event 27, UpdateMsg, is a mandatory event when a valid UPDATE message arrives.**

> "Definition: An event is generated when a valid UPDATE message
> is received." — §8.1.5, `rfc4271.txt:2809-2810`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2812`

- Strength: description. Class: wire.
- Check idea: Send a valid UPDATE message. Check that the FSM gets Event 27.

### RFC4271-MSGEV-15

**Event 28, UpdateMsgErr, is a mandatory event when an invalid UPDATE message arrives.**

> "Definition: An event is generated when an invalid UPDATE
> message is received." — §8.1.5, `rfc4271.txt:2816-2817`
>
> "Status: Mandatory" — §8.1.5, `rfc4271.txt:2819`

- Strength: description. Class: error-signal.
- Check idea: Send an invalid UPDATE message. Check that the FSM gets Event 28.

## FSMD: The FSM definition

### RFC4271-FSMD-1

**BGP maintains a separate FSM for each configured peer.**

> "BGP MUST maintain a separate FSM for each configured peer." — §8.2.1, `rfc4271.txt:2825`

- Strength: must. Class: internal.
- Check idea: Configure two peers. Check that each peer has its own State and its own timers.

### RFC4271-FSMD-2

**Each peer tries to connect to the other, unless it is configured to stay in Idle or to stay passive.**

> "Each BGP
> peer paired in a potential connection will attempt to connect to the
> other, unless configured to remain in the idle state, or configured
> to remain passive." — §8.2.1, `rfc4271.txt:2825-2828`

- Strength: description. Class: wire.
- Check idea: Start a peer in the default mode. Observe a TCP SYN to the other peer. Configure it passive and observe no SYN.

### RFC4271-FSMD-3

**A BGP implementation connects to TCP port 179 of peers and also listens on TCP port 179 for incoming connections.**

> "A BGP implementation MUST connect to and listen on TCP port 179 for
> incoming connections in addition to trying to connect to peers." — §8.2.1, `rfc4271.txt:2835-2837`

- Strength: must. Class: wire.
- Check idea: Observe the TCP SYN to port 179 of a configured peer. Send a TCP SYN to port 179 of the local system and observe a SYN/ACK.

### RFC4271-FSMD-4

**The speaker instantiates a state machine for each incoming connection.**

> "For
> each incoming connection, a state machine MUST be instantiated." — §8.2.1, `rfc4271.txt:2836-2837`

- Strength: must. Class: internal.
- Check idea: Open an incoming TCP connection. Check that a new FSM exists for it.

### RFC4271-FSMD-5

**For an incoming connection, the peer is known before its BGP identifier is known, so an incoming and an outgoing connection may exist for one peering.**

> "There exists a period in which the identity of the peer on the other
> end of an incoming connection is known, but the BGP identifier is not
> known. During this time, both an incoming and outgoing connection
> may exist for the same configured peering. This is referred to as a
> connection collision (see Section 6.8)." — §8.2.1, `rfc4271.txt:2838-2842`

- Strength: description. Class: internal.
- Check idea: Open an incoming connection while an outgoing connection to the same peer exists. Check that both exist until the OPEN message gives the BGP Identifier.

### RFC4271-FSMD-6

**A BGP implementation has at most one FSM for each configured peering, plus one for each incoming connection from an unidentified peer.**

> "A BGP implementation will have, at most, one FSM for each configured
> peering, plus one FSM for each incoming TCP connection for which the
> peer has not yet been identified." — §8.2.1, `rfc4271.txt:2844-2846`

- Strength: description. Class: internal.
- Check idea: Count the FSMs with one configured peer and two unidentified incoming connections. The count is one plus two.

### RFC4271-FSMD-7

**Each FSM corresponds to exactly one TCP connection.**

> "Each FSM corresponds to exactly
> one TCP connection." — §8.2.1, `rfc4271.txt:2846-2847`

- Strength: description. Class: internal.
- Check idea: Open a second TCP connection to the same peer. Check that a second FSM serves it.

### RFC4271-FSMD-8

**There may be more than one connection between two peers if the connections use different pairs of IP addresses.**

> "There may be more than one connection between a pair of peers if the
> connections are configured to use a different pair of IP addresses.
> This is referred to as multiple "configured peerings" to the same
> peer." — §8.2.1, `rfc4271.txt:2849-2852`

- Strength: may. Class: wire.
- Check idea: Configure two peerings between two systems with different IP address pairs. Observe two BGP connections.

### RFC4271-FSMD-9

**Each TCP connection has one active side and one passive side.**

> "There is only one active side and one
> passive side to any one TCP connection, per the definition above and
> the state machine below." — §8.2.1.1, `rfc4271.txt:2868-2870`

- Strength: description. Class: wire.
- Check idea: Open one BGP TCP connection. The side that sent the first SYN is the active side, and the other side is the passive side.

### RFC4271-FSMD-10

**A speaker configured as active may end up on either side of the connection that is established.**

> "When a BGP speaker is configured as active,
> it may end up on either the active or passive side of the connection
> that eventually gets established." — §8.2.1.1, `rfc4271.txt:2870-2872`

- Strength: may. Class: wire.
- Check idea: Configure both peers as active. Check that each peer may be the active side or the passive side of the connection that is established.

### RFC4271-FSMD-11

**After the TCP connection is complete, the only difference between the sides is that the passive side has port 179.**

> "Once the TCP connection is
> completed, it doesn't matter which end was active and which was
> passive. The only difference is in which side of the TCP connection
> has port number 179." — §8.2.1.1, `rfc4271.txt:2872-2875`

- Strength: description. Class: wire.
- Check idea: Complete a BGP connection. Check that the BGP messages are the same from both sides, and that only the passive side uses port 179.

### RFC4271-FSMD-12

**There is one FSM for each BGP connection.**

> "There is one FSM per BGP connection." — §8.2.1.2, `rfc4271.txt:2879`

- Strength: description. Class: internal.
- Check idea: Open two connections to one peer. Check that there are two FSMs.

### RFC4271-FSMD-13

**Before a collision is resolved, there may be two connections for one peer.**

> "When the connection collision
> occurs prior to determining what peer a connection is associated
> with, there may be two connections for one peer." — §8.2.1.2, `rfc4271.txt:2879-2881`

- Strength: description. Class: internal.
- Check idea: Make a connection collision before the peer is identified. Check that two connections and two FSMs exist for the peer.

### RFC4271-FSMD-14

**After the collision is resolved, the FSM of the closed connection is disposed.**

> "After the
> connection collision is resolved (see Section 6.8), the FSM for the
> connection that is closed SHOULD be disposed." — §8.2.1.2, `rfc4271.txt:2881-2883`

- Strength: should. Class: internal.
- Check idea: Resolve a collision. Check that the FSM of the closed connection no longer exists.

### RFC4271-FSMD-15

**Optional session attributes are flags (TRUE or FALSE) or optional timers.**

> "Optional Session Attributes specify either attributes that act as
> flags (TRUE or FALSE) or optional timers." — §8.2.1.3, `rfc4271.txt:2887-2888`

- Strength: description. Class: internal.
- Check idea: Check that each optional attribute is a flag or an optional timer.

### RFC4271-FSMD-16

**If a flag attribute can be set to TRUE, the speaker supports the FSM actions that go with it.**

> "For optional attributes
> that act as flags, if the optional session attribute can be set to
> TRUE on the system, the corresponding BGP FSM actions must be
> supported." — §8.2.1.3, `rfc4271.txt:2888-2893`

- Strength: must. Class: internal.
- Check idea: Set a flag such as AutoStart or PassiveTcpEstablishment to TRUE. Check that the matching Events 3, 4 and 5 work.

### RFC4271-FSMD-17

**If an optional session attribute cannot be set to TRUE, the events for it do not need support.**

> "If an Optional Session attribute cannot
> be set to TRUE, the events supporting that set of options do not have
> to be supported." — §8.2.1.3, `rfc4271.txt:2893-2895`

- Strength: description. Class: internal.
- Check idea: On a speaker where a flag cannot be TRUE, check that the matching events are absent. No event for it occurs.

### RFC4271-FSMD-18

**Each optional timer has three attributes: a flag, a time and a timer.**

> "Each of the optional timers (DelayOpenTimer and IdleHoldTimer) has a
> group of attributes that are:
> - flag indicating support,
> - Time set in Timer
> - Timer.
> The two optional timers show this format:
> DelayOpenTimer: DelayOpen, DelayOpenTime, DelayOpenTimer
> IdleHoldTimer: DampPeerOscillations, IdleHoldTime,
> IdleHoldTimer" — §8.2.1.3, `rfc4271.txt:2897-2908`

- Strength: description. Class: internal.
- Check idea: Check that DelayOpenTimer has DelayOpen, DelayOpenTime and DelayOpenTimer, and that IdleHoldTimer has DampPeerOscillations, IdleHoldTime and IdleHoldTimer.

### RFC4271-FSMD-19

**If the flag of an optional timer cannot be TRUE, the timer and its events do not need support.**

> "If the flag indicating support for an optional timer (DelayOpen or
> DampPeerOscillations) cannot be set to TRUE, the timers and events
> supporting that option do not have to be supported." — §8.2.1.3, `rfc4271.txt:2919-2921`

- Strength: description. Class: internal.
- Check idea: On a speaker where DelayOpen or DampPeerOscillations cannot be TRUE, check that the timer and its events are absent.

### RFC4271-FSMD-20

**An implementation may use the event numbers 1 to 28 for network management information.**

> "The Event numbers (1-28) utilized in this state machine description
> aid in specifying the behavior of the BGP state machine." — §8.2.1.4, `rfc4271.txt:2925-2926`
>
> "Implementations MAY use these numbers to provide network management
> information." — §8.2.1.4, `rfc4271.txt:2927-2928`

- Strength: may. Class: internal.
- Check idea: Read the FSM event numbers through network management. Check that Events 1 to 28 keep their numbers.

### RFC4271-FSMD-21

**The exact form of the FSM and of its events is specific to each implementation.**

> "The exact form of an FSM or the FSM events are specific
> to each implementation." — §8.2.1.4, `rfc4271.txt:2928-2929`

- Strength: description. Class: internal.
- Check idea: Compare two implementations. Check that the visible behavior is the same although the internal form differs.

## IDLE: The Idle state

### RFC4271-IDLE-1

**The BGP FSM starts in the Idle state.**

> "Initially, the BGP peer FSM is in the Idle state.  Hereafter, the
> BGP peer FSM will be shortened to BGP FSM." — §8.2.2, `rfc4271.txt:2943-2944`

- Strength: description. Class: internal.
- Check idea: Start the BGP speaker with a configured peer. Observe that the FSM for the peer is in the Idle state and that no BGP connection exists.

### RFC4271-IDLE-2

**In the Idle state, the BGP speaker refuses all incoming BGP connections for the peer and allocates no resources to it.**

> "In this state, BGP FSM refuses all incoming BGP connections for
> this peer.  No resources are allocated to the peer.  In response
> to a ManualStart event (Event 1) or an AutomaticStart event (Event" — §8.2.2, `rfc4271.txt:2946-2948`

- Strength: description. Class: wire.
- Check idea: In the Idle state, let the remote peer open a TCP connection to the BGP speaker. Observe that the BGP speaker refuses the connection.

### RFC4271-IDLE-3

**On a ManualStart or AutomaticStart event, the Idle BGP speaker initializes its resources, starts ConnectRetryTimer, opens a TCP connection and listens, and moves to Connect.**

> "this peer.  No resources are allocated to the peer.  In response
> to a ManualStart event (Event 1) or an AutomaticStart event (Event
> 3), the local system:" — §8.2.2, `rfc4271.txt:2947-2949`
> "- initializes all BGP resources for the peer connection,
> - sets ConnectRetryCounter to zero,
> - starts the ConnectRetryTimer with the initial value,
> - initiates a TCP connection to the other BGP peer,
> - listens for a connection that may be initiated by the remote
> BGP peer, and
> - changes its state to Connect." — §8.2.2, `rfc4271.txt:2951-2962`

- Strength: description. Class: wire.
- Check idea: Give the Idle BGP speaker a ManualStart event or an AutomaticStart event. Observe that ConnectRetryCounter is zero, ConnectRetryTimer runs, the speaker sends a TCP connection request to the peer, and the FSM is in the Connect state. Observe that the speaker accepts a connection from the peer.

### RFC4271-IDLE-4

**The Idle BGP speaker ignores the ManualStop and AutomaticStop events.**

> "The ManualStop event (Event 2) and AutomaticStop (Event 8) event
> are ignored in the Idle state." — §8.2.2, `rfc4271.txt:2964-2965`

- Strength: description. Class: internal.
- Check idea: Give the Idle BGP speaker a ManualStop event, then an AutomaticStop event. Observe that the FSM stays in the Idle state.

### RFC4271-IDLE-5

**On a ManualStart_with_PassiveTcpEstablishment or AutomaticStart_with_PassiveTcpEstablishment event, the Idle BGP speaker initializes its resources, starts ConnectRetryTimer, listens, and moves to Active.**

> "In response to a ManualStart_with_PassiveTcpEstablishment event
> (Event 4) or AutomaticStart_with_PassiveTcpEstablishment event
> (Event 5), the local system:
> - initializes all BGP resources,
> - sets the ConnectRetryCounter to zero,
> - starts the ConnectRetryTimer with the initial value,
> - listens for a connection that may be initiated by the remote
> peer, and
> - changes its state to Active." — §8.2.2, `rfc4271.txt:2975-2988`

- Strength: description. Class: wire.
- Check idea: Give the Idle BGP speaker a start event with passive TCP establishment. Observe that ConnectRetryCounter is zero, ConnectRetryTimer runs, and the FSM is in the Active state. Observe that the speaker sends no TCP connection request and accepts a connection from the peer.

### RFC4271-IDLE-6

**The exact value of ConnectRetryTimer is a local matter, but it should be large enough for TCP initialization.**

> "The exact value of the ConnectRetryTimer is a local matter, but it
> SHOULD be sufficiently large to allow TCP initialization." — §8.2.2, `rfc4271.txt:2990-2991`

- Strength: should. Class: internal.
- Check idea: Read the initial value of ConnectRetryTimer. Check that it is long enough for a TCP connection to open on the path to the peer.

### RFC4271-IDLE-7

**If DampPeerOscillations is TRUE, three more events can occur in the Idle state: Events 6, 7 and 13.**

> "If the DampPeerOscillations attribute is set to TRUE, the
> following three additional events may occur within the Idle state:
> - AutomaticStart_with_DampPeerOscillations (Event 6),
> - AutomaticStart_with_DampPeerOscillations_and_
> PassiveTcpEstablishment (Event 7),
> - IdleHoldTimer_Expires (Event 13)." — §8.2.2, `rfc4271.txt:2993-3001`

- Strength: description. Class: internal.
- Check idea: Set DampPeerOscillations to TRUE. Give the Idle BGP speaker the AutomaticStart_with_DampPeerOscillations event, the passive variant, and the IdleHoldTimer_Expires event. Observe that the speaker accepts each event.

### RFC4271-IDLE-8

**On Events 6, 7 and 13, the local system uses the events to prevent peer oscillations; the method is outside the RFC.**

> "Upon receiving these 3 events, the local system will use these
> events to prevent peer oscillations.  The method of preventing
> persistent peer oscillation is outside the scope of this document." — §8.2.2, `rfc4271.txt:3003-3005`

- Strength: description. Class: internal.
- Check idea: With DampPeerOscillations TRUE, make the peer connection fail often. Observe that the speaker delays the next connection attempt. The RFC does not set the method.

### RFC4271-IDLE-9

**The Idle BGP speaker does not change state on Events 9-12 and 15-28.**

> "Any other event (Events 9-12, 15-28) received in the Idle state
> does not cause change in the state of the local system." — §8.2.2, `rfc4271.txt:3007-3008`

- Strength: description. Class: internal.
- Check idea: Give the Idle BGP speaker each of the events 9-12 and 15-28, one at a time. Observe that the FSM stays in the Idle state.

## CONN: The Connect state

### RFC4271-CONN-1

**In the Connect state, the BGP FSM waits for the TCP connection to complete.**

> "In this state, BGP FSM is waiting for the TCP connection to be
> completed." — §8.2.2, `rfc4271.txt:3012-3013`

- Strength: description. Class: internal.
- Check idea: Put the BGP speaker in the Connect state. Observe that it waits for the TCP connection and sends no OPEN message before the connection opens.

### RFC4271-CONN-2

**The Connect state ignores the start events 1 and 3-7.**

> "The start events (Events 1, 3-7) are ignored in the Connect state." — §8.2.2, `rfc4271.txt:3015`

- Strength: description. Class: internal.
- Check idea: In the Connect state, give the BGP speaker each start event (Events 1, 3, 4, 5, 6, 7). Observe that the FSM stays in the Connect state and no timer or connection changes.

### RFC4271-CONN-3

**On a ManualStop event in Connect, the BGP speaker drops the TCP connection, releases resources, clears ConnectRetryCounter and ConnectRetryTimer, and moves to Idle.**

> "In response to a ManualStop event (Event 2), the local system:
> - drops the TCP connection,
> - releases all BGP resources," — §8.2.2, `rfc4271.txt:3017-3021`
> "- sets ConnectRetryCounter to zero,
> - stops the ConnectRetryTimer and sets ConnectRetryTimer to
> zero, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3031-3036`

- Strength: description. Class: wire.
- Check idea: In the Connect state, give the BGP speaker a ManualStop event. Observe that the TCP connection closes, ConnectRetryCounter is zero, ConnectRetryTimer is stopped, and the FSM is in the Idle state.

### RFC4271-CONN-4

**On ConnectRetryTimer_Expires in Connect, the BGP speaker drops the TCP connection, restarts ConnectRetryTimer, stops DelayOpenTimer, opens a new TCP connection, keeps listening, and stays in Connect.**

> "In response to the ConnectRetryTimer_Expires event (Event 9), the
> local system:
> - drops the TCP connection,
> - restarts the ConnectRetryTimer,
> - stops the DelayOpenTimer and resets the timer to zero,
> - initiates a TCP connection to the other BGP peer,
> - continues to listen for a connection that may be initiated by
> the remote BGP peer, and
> - stays in the Connect state." — §8.2.2, `rfc4271.txt:3038-3052`

- Strength: description. Class: wire.
- Check idea: In the Connect state, let ConnectRetryTimer expire. Observe a new TCP connection request to the peer, a restarted ConnectRetryTimer, a zero DelayOpenTimer, and the FSM still in the Connect state.

### RFC4271-CONN-5

**On DelayOpenTimer_Expires in Connect, the BGP speaker sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent.**

> "If the DelayOpenTimer_Expires event (Event 12) occurs in the
> Connect state, the local system:
> - sends an OPEN message to its peer,
> - sets the HoldTimer to a large value, and
> - changes its state to OpenSent." — §8.2.2, `rfc4271.txt:3054-3061`

- Strength: description. Class: wire.
- Check idea: In the Connect state with a running DelayOpenTimer, let DelayOpenTimer expire. Observe an OPEN message on the TCP connection, a large HoldTimer value, and the FSM in the OpenSent state.

### RFC4271-CONN-6

**On TcpConnection_Valid in Connect, the BGP speaker processes the TCP connection and stays in Connect.**

> "If the BGP FSM receives a TcpConnection_Valid event (Event 14),
> the TCP connection is processed, and the connection remains in the
> Connect state." — §8.2.2, `rfc4271.txt:3063-3065`

- Strength: description. Class: internal.
- Check idea: In the Connect state, give the BGP speaker a valid incoming TCP connection event. Observe that the speaker processes the connection and the FSM stays in the Connect state.

### RFC4271-CONN-7

**On Tcp_CR_Invalid in Connect, the BGP speaker rejects the TCP connection and stays in Connect.**

> "If the BGP FSM receives a Tcp_CR_Invalid event (Event 15), the
> local system rejects the TCP connection, and the connection
> remains in the Connect state." — §8.2.2, `rfc4271.txt:3067-3069`

- Strength: description. Class: wire.
- Check idea: In the Connect state, let a TCP connection request arrive that is not valid for the peer. Observe that the speaker rejects it and the FSM stays in the Connect state.

### RFC4271-CONN-8

**When the TCP connection succeeds in Connect with DelayOpen TRUE, the BGP speaker stops ConnectRetryTimer, starts DelayOpenTimer, and stays in Connect.**

> "If the TCP connection succeeds (Event 16 or Event 17), the local
> system checks the DelayOpen attribute prior to processing.  If the
> DelayOpen attribute is set to TRUE, the local system:
> - stops the ConnectRetryTimer (if running) and sets the
> ConnectRetryTimer to zero,
> - sets the DelayOpenTimer to the initial value, and" — §8.2.2, `rfc4271.txt:3071-3078`
> "- stays in the Connect state." — §8.2.2, `rfc4271.txt:3087`

- Strength: description. Class: internal.
- Check idea: Set DelayOpen to TRUE. In the Connect state, let the TCP connection succeed. Observe a zero ConnectRetryTimer, a running DelayOpenTimer, no OPEN message, and the FSM in the Connect state.

### RFC4271-CONN-9

**When the TCP connection succeeds in Connect with DelayOpen FALSE, the BGP speaker stops ConnectRetryTimer, completes initialization, sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent.**

> "If the DelayOpen attribute is set to FALSE, the local system:
> - stops the ConnectRetryTimer (if running) and sets the
> ConnectRetryTimer to zero,
> - completes BGP initialization
> - sends an OPEN message to its peer,
> - sets the HoldTimer to a large value, and
> - changes its state to OpenSent." — §8.2.2, `rfc4271.txt:3089-3100`

- Strength: description. Class: wire.
- Check idea: Set DelayOpen to FALSE. In the Connect state, let the TCP connection succeed. Observe an OPEN message on the connection, a zero ConnectRetryTimer, a large HoldTimer value, and the FSM in the OpenSent state.

### RFC4271-CONN-10

**A HoldTimer value of 4 minutes is suggested as the large value.**

> "A HoldTimer value of 4 minutes is suggested." — §8.2.2, `rfc4271.txt:3102`

- Strength: description. Class: internal.
- Check idea: When the Connect state sends the OPEN message, read the HoldTimer value. Compare it with 4 minutes.

### RFC4271-CONN-11

**When the TCP connection fails in Connect and DelayOpenTimer runs, the BGP speaker restarts ConnectRetryTimer, stops DelayOpenTimer, keeps listening, and moves to Active.**

> "If the TCP connection fails (Event 18), the local system checks
> the DelayOpenTimer.  If the DelayOpenTimer is running, the local
> system:
> - restarts the ConnectRetryTimer with the initial value,
> - stops the DelayOpenTimer and resets its value to zero,
> - continues to listen for a connection that may be initiated by
> the remote BGP peer, and
> - changes its state to Active." — §8.2.2, `rfc4271.txt:3104-3115`

- Strength: description. Class: wire.
- Check idea: In the Connect state with a running DelayOpenTimer, let the TCP connection fail. Observe a restarted ConnectRetryTimer, a zero DelayOpenTimer, a listening speaker, and the FSM in the Active state.

### RFC4271-CONN-12

**When the TCP connection fails in Connect and DelayOpenTimer does not run, the BGP speaker stops ConnectRetryTimer, drops the connection, releases resources, and moves to Idle.**

> "If the DelayOpenTimer is not running, the local system:
> - stops the ConnectRetryTimer to zero,
> - drops the TCP connection,
> - releases all BGP resources, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3117-3125`

- Strength: description. Class: wire.
- Check idea: In the Connect state with no running DelayOpenTimer, let the TCP connection fail. Observe a zero ConnectRetryTimer, no TCP connection, and the FSM in the Idle state.

### RFC4271-CONN-13

**When an OPEN message arrives in Connect while DelayOpenTimer runs, the BGP speaker sends OPEN and KEEPALIVE messages, sets the Keepalive and Hold timers by the HoldTimer value, and moves to OpenConfirm.**

> "If an OPEN message is received while the DelayOpenTimer is running
> (Event 20), the local system:
> - stops the ConnectRetryTimer (if running) and sets the
> ConnectRetryTimer to zero,
> - completes the BGP initialization," — §8.2.2, `rfc4271.txt:3127-3133`
> "- stops and clears the DelayOpenTimer (sets the value to zero),
> - sends an OPEN message,
> - sends a KEEPALIVE message,
> - if the HoldTimer initial value is non-zero,
> - starts the KeepaliveTimer with the initial value and
> - resets the HoldTimer to the negotiated value,
> else, if the HoldTimer initial value is zero,
> - resets the KeepaliveTimer and
> - resets the HoldTimer value to zero,
> - and changes its state to OpenConfirm." — §8.2.2, `rfc4271.txt:3143-3161`

- Strength: description. Class: wire.
- Check idea: In the Connect state with a running DelayOpenTimer, send a valid OPEN message to the BGP speaker. Observe an OPEN message and a KEEPALIVE message in reply, a zero DelayOpenTimer, and the FSM in the OpenConfirm state. With a non-zero HoldTimer value, KeepaliveTimer runs and HoldTimer has the negotiated value. With a zero value, both timers are zero.

### RFC4271-CONN-14

**If the autonomous system field of the OPEN message equals the local Autonomous System number, the connection is internal; otherwise it is external.**

> "If the value of the autonomous system field is the same as the
> local Autonomous System number, set the connection status to an
> internal connection; otherwise it will be "external"." — §8.2.2, `rfc4271.txt:3163-3165`

- Strength: description. Class: internal.
- Check idea: Send an OPEN message with My Autonomous System equal to the local number. Observe an internal connection. Repeat with a different number. Observe an external connection.

### RFC4271-CONN-15

**On a message header error or OPEN message error in Connect, the BGP speaker may first send a NOTIFICATION message, then releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle.**

> "If BGP message header checking (Event 21) or OPEN message checking
> detects an error (Event 22) (see Section 6.2), the local system:
> - (optionally) If the SendNOTIFICATIONwithoutOPEN attribute is
> set to TRUE, then the local system first sends a NOTIFICATION
> message with the appropriate error code, and then
> - stops the ConnectRetryTimer (if running) and sets the
> ConnectRetryTimer to zero,
> - releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by 1,
> - (optionally) performs peer oscillation damping if the
> DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3167-3186`

- Strength: description. Class: error-signal.
- Check idea: In the Connect state, send a message with a bad header or an OPEN message with an error. With SendNOTIFICATIONwithoutOPEN TRUE, observe a NOTIFICATION message first. Observe a closed TCP connection, ConnectRetryCounter plus 1, and the FSM in the Idle state.

### RFC4271-CONN-16

**On a NOTIFICATION message with a version error in Connect while DelayOpenTimer runs, the BGP speaker stops both timers, releases resources, drops the connection, and moves to Idle.**

> "If a NOTIFICATION message is received with a version error (Event
> 24), the local system checks the DelayOpenTimer.  If the
> DelayOpenTimer is running, the local system:" — §8.2.2, `rfc4271.txt:3188-3190`
> "- stops the ConnectRetryTimer (if running) and sets the
> ConnectRetryTimer to zero,
> - stops and resets the DelayOpenTimer (sets to zero),
> - releases all BGP resources,
> - drops the TCP connection, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3199-3208`

- Strength: description. Class: wire.
- Check idea: In the Connect state with a running DelayOpenTimer, send a NOTIFICATION message with a version error. Observe zero timers, a closed TCP connection, the same ConnectRetryCounter, and the FSM in the Idle state.

### RFC4271-CONN-17

**On a NOTIFICATION message with a version error in Connect while DelayOpenTimer does not run, the BGP speaker stops ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle.**

> "If the DelayOpenTimer is not running, the local system:
> - stops the ConnectRetryTimer and sets the ConnectRetryTimer to
> zero,
> - releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by 1,
> - performs peer oscillation damping if the DampPeerOscillations
> attribute is set to True, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3210-3224`

- Strength: description. Class: wire.
- Check idea: In the Connect state with no running DelayOpenTimer, send a NOTIFICATION message with a version error. Observe a closed TCP connection, ConnectRetryCounter plus 1, and the FSM in the Idle state.

### RFC4271-CONN-18

**On Events 8, 10, 11, 13, 19, 23 and 25-28 in Connect, the BGP speaker stops its timers, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle.**

> "In response to any other events (Events 8, 10-11, 13, 19, 23,
> 25-28), the local system:
> - if the ConnectRetryTimer is running, stops and resets the
> ConnectRetryTimer (sets to zero),
> - if the DelayOpenTimer is running, stops and resets the
> DelayOpenTimer (sets to zero),
> - releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by 1,
> - performs peer oscillation damping if the DampPeerOscillations
> attribute is set to True, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3226-3244`

- Strength: description. Class: wire.
- Check idea: In the Connect state, give the BGP speaker one of these events. Observe stopped timers, a closed TCP connection, ConnectRetryCounter plus 1, and the FSM in the Idle state.

## ACTV: The Active state

### RFC4271-ACTV-1

**In the Active state, the BGP FSM tries to get a peer by listening for and accepting a TCP connection.**

> "In this state, BGP FSM is trying to acquire a peer by listening
> for, and accepting, a TCP connection." — §8.2.2, `rfc4271.txt:3257-3258`

- Strength: description. Class: wire.
- Check idea: Put the BGP speaker in the Active state. Let the peer open a TCP connection. Observe that the speaker accepts it.

### RFC4271-ACTV-2

**The Active state ignores the start events 1 and 3-7.**

> "The start events (Events 1, 3-7) are ignored in the Active state." — §8.2.2, `rfc4271.txt:3260`

- Strength: description. Class: internal.
- Check idea: In the Active state, give the BGP speaker each start event (Events 1, 3, 4, 5, 6, 7). Observe that the FSM stays in the Active state and no timer or connection changes.

### RFC4271-ACTV-3

**On a ManualStop event in Active, the BGP speaker may send a Cease NOTIFICATION message, releases resources, drops the connection, clears ConnectRetryCounter and ConnectRetryTimer, and moves to Idle.**

> "In response to a ManualStop event (Event 2), the local system:
> - If the DelayOpenTimer is running and the
> SendNOTIFICATIONwithoutOPEN session attribute is set, the
> local system sends a NOTIFICATION with a Cease,
> - releases all BGP resources including stopping the
> DelayOpenTimer
> - drops the TCP connection,
> - sets ConnectRetryCounter to zero,
> - stops the ConnectRetryTimer and sets the ConnectRetryTimer to
> zero, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3262-3278`

- Strength: description. Class: error-signal.
- Check idea: In the Active state, give the BGP speaker a ManualStop event. If DelayOpenTimer runs and SendNOTIFICATIONwithoutOPEN is set, observe a Cease NOTIFICATION message. Observe stopped timers, ConnectRetryCounter zero, and the FSM in the Idle state.

### RFC4271-ACTV-4

**On ConnectRetryTimer_Expires in Active, the BGP speaker restarts ConnectRetryTimer, opens a TCP connection, keeps listening, and moves to Connect.**

> "In response to a ConnectRetryTimer_Expires event (Event 9), the
> local system:
> - restarts the ConnectRetryTimer (with initial value),
> - initiates a TCP connection to the other BGP peer,
> - continues to listen for a TCP connection that may be initiated
> by a remote BGP peer, and
> - changes its state to Connect." — §8.2.2, `rfc4271.txt:3280-3290`

- Strength: description. Class: wire.
- Check idea: In the Active state, let ConnectRetryTimer expire. Observe a TCP connection request to the peer, a restarted ConnectRetryTimer, and the FSM in the Connect state.

### RFC4271-ACTV-5

**On DelayOpenTimer_Expires in Active, the BGP speaker clears the timers, completes initialization, sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent.**

> "If the local system receives a DelayOpenTimer_Expires event (Event
> 12), the local system:
> - sets the ConnectRetryTimer to zero,
> - stops and clears the DelayOpenTimer (set to zero),
> - completes the BGP initialization,
> - sends the OPEN message to its remote peer," — §8.2.2, `rfc4271.txt:3292-3301`
> "- sets its hold timer to a large value, and
> - changes its state to OpenSent." — §8.2.2, `rfc4271.txt:3311-3313`

- Strength: description. Class: wire.
- Check idea: In the Active state, let DelayOpenTimer expire. Observe a zero ConnectRetryTimer, an OPEN message on the connection, a large HoldTimer value, and the FSM in the OpenSent state.

### RFC4271-ACTV-6

**A HoldTimer value of 4 minutes is also suggested for the Active to OpenSent transition.**

> "A HoldTimer value of 4 minutes is also suggested for this state
> transition." — §8.2.2, `rfc4271.txt:3315-3316`

- Strength: description. Class: internal.
- Check idea: When the Active state sends the OPEN message, read the HoldTimer value. Compare it with 4 minutes.

### RFC4271-ACTV-7

**On TcpConnection_Valid in Active, the BGP speaker processes the TCP connection flags and stays in Active.**

> "If the local system receives a TcpConnection_Valid event (Event
> 14), the local system processes the TCP connection flags and stays
> in the Active state." — §8.2.2, `rfc4271.txt:3318-3320`

- Strength: description. Class: internal.
- Check idea: In the Active state, give the BGP speaker a valid incoming TCP connection event. Observe that the FSM stays in the Active state.

### RFC4271-ACTV-8

**On Tcp_CR_Invalid in Active, the BGP speaker rejects the TCP connection and stays in Active.**

> "If the local system receives a Tcp_CR_Invalid event (Event 15),
> the local system rejects the TCP connection and stays in the
> Active State." — §8.2.2, `rfc4271.txt:3322-3324`

- Strength: description. Class: wire.
- Check idea: In the Active state, let a TCP connection request arrive that is not valid for the peer. Observe that the speaker rejects it and the FSM stays in the Active state.

### RFC4271-ACTV-9

**When the TCP connection succeeds in Active with DelayOpen TRUE, the BGP speaker stops ConnectRetryTimer, starts DelayOpenTimer, and stays in Active.**

> "In response to the success of a TCP connection (Event 16 or Event
> 17), the local system checks the DelayOpen optional attribute
> prior to processing." — §8.2.2, `rfc4271.txt:3326-3328`
> "If the DelayOpen attribute is set to TRUE, the local system:
> - stops the ConnectRetryTimer and sets the ConnectRetryTimer
> to zero,
> - sets the DelayOpenTimer to the initial value
> (DelayOpenTime), and
> - stays in the Active state." — §8.2.2, `rfc4271.txt:3330-3338`

- Strength: description. Class: internal.
- Check idea: Set DelayOpen to TRUE. In the Active state, let the TCP connection succeed. Observe a zero ConnectRetryTimer, a running DelayOpenTimer, no OPEN message, and the FSM in the Active state.

### RFC4271-ACTV-10

**When the TCP connection succeeds in Active with DelayOpen FALSE, the BGP speaker clears ConnectRetryTimer, completes initialization, sends an OPEN message, sets HoldTimer to a large value, and moves to OpenSent.**

> "If the DelayOpen attribute is set to FALSE, the local system:
> - sets the ConnectRetryTimer to zero,
> - completes the BGP initialization,
> - sends the OPEN message to its peer,
> - sets its HoldTimer to a large value, and
> - changes its state to OpenSent." — §8.2.2, `rfc4271.txt:3340-3350`

- Strength: description. Class: wire.
- Check idea: Set DelayOpen to FALSE. In the Active state, let the TCP connection succeed. Observe an OPEN message on the connection, a zero ConnectRetryTimer, a large HoldTimer value, and the FSM in the OpenSent state.

### RFC4271-ACTV-11

**A HoldTimer value of 4 minutes is suggested as the large value for the HoldTimer.**

> "A HoldTimer value of 4 minutes is suggested as a "large value" for" — §8.2.2, `rfc4271.txt:3352`

- Strength: description. Class: internal.
- Check idea: When the Active state sends the OPEN message after a connection, read the HoldTimer value. Compare it with 4 minutes.

### RFC4271-ACTV-12

**On TcpConnectionFails in Active, the BGP speaker restarts ConnectRetryTimer, clears DelayOpenTimer, releases resources, adds 1 to ConnectRetryCounter, may damp peer oscillations, and moves to Idle.**

> "If the local system receives a TcpConnectionFails event (Event
> 18), the local system:
> - restarts the ConnectRetryTimer (with the initial value)," — §8.2.2, `rfc4271.txt:3355-3358`
> "- stops and clears the DelayOpenTimer (sets the value to zero),
> - releases all BGP resource,
> - increments the ConnectRetryCounter by 1,
> - optionally performs peer oscillation damping if the
> DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3367-3376`

- Strength: description. Class: internal.
- Check idea: In the Active state, let the TCP connection fail. Observe a restarted ConnectRetryTimer, a zero DelayOpenTimer, ConnectRetryCounter plus 1, and the FSM in the Idle state.

### RFC4271-ACTV-13

**When an OPEN message arrives in Active while DelayOpenTimer runs, the BGP speaker sends OPEN and KEEPALIVE messages, sets the Keepalive and Hold timers by the HoldTimer value, and moves to OpenConfirm.**

> "If an OPEN message is received and the DelayOpenTimer is running
> (Event 20), the local system:
> - stops the ConnectRetryTimer (if running) and sets the
> ConnectRetryTimer to zero,
> - stops and clears the DelayOpenTimer (sets to zero),
> - completes the BGP initialization,
> - sends an OPEN message,
> - sends a KEEPALIVE message,
> - if the HoldTimer value is non-zero,
> - starts the KeepaliveTimer to initial value,
> - resets the HoldTimer to the negotiated value,
> else if the HoldTimer is zero
> - resets the KeepaliveTimer (set to zero),
> - resets the HoldTimer to zero, and
> - changes its state to OpenConfirm." — §8.2.2, `rfc4271.txt:3378-3404`

- Strength: description. Class: wire.
- Check idea: In the Active state with a running DelayOpenTimer, send a valid OPEN message to the BGP speaker. Observe an OPEN message and a KEEPALIVE message in reply, a zero DelayOpenTimer, and the FSM in the OpenConfirm state. With a non-zero HoldTimer value, KeepaliveTimer runs and HoldTimer has the negotiated value. With a zero value, both timers are zero.

### RFC4271-ACTV-14

**If the autonomous system field of the OPEN message equals the local Autonomous System number, the connection is internal; otherwise it is external.**

> "If the value of the autonomous system field is the same as the
> local Autonomous System number, set the connection status to an
> internal connection; otherwise it will be external." — §8.2.2, `rfc4271.txt:3406-3408`

- Strength: description. Class: internal.
- Check idea: Send an OPEN message with My Autonomous System equal to the local number. Observe an internal connection. Repeat with a different number. Observe an external connection.

### RFC4271-ACTV-15

**On a message header error or OPEN message error in Active, the BGP speaker may send a NOTIFICATION message, then clears ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle.**

> "If BGP message header checking (Event 21) or OPEN message checking
> detects an error (Event 22) (see Section 6.2), the local system:" — §8.2.2, `rfc4271.txt:3410-3411`
> "- (optionally) sends a NOTIFICATION message with the appropriate
> error code if the SendNOTIFICATIONwithoutOPEN attribute is set
> to TRUE,
> - sets the ConnectRetryTimer to zero,
> - releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by 1,
> - (optionally) performs peer oscillation damping if the
> DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3423-3438`

- Strength: description. Class: error-signal.
- Check idea: In the Active state, send a message with a bad header or an OPEN message with an error. With SendNOTIFICATIONwithoutOPEN TRUE, observe a NOTIFICATION message. Observe a closed TCP connection, ConnectRetryCounter plus 1, and the FSM in the Idle state.

### RFC4271-ACTV-16

**On a NOTIFICATION message with a version error in Active while DelayOpenTimer runs, the BGP speaker stops both timers, releases resources, drops the connection, and moves to Idle.**

> "If a NOTIFICATION message is received with a version error (Event
> 24), the local system checks the DelayOpenTimer.  If the
> DelayOpenTimer is running, the local system:
> - stops the ConnectRetryTimer (if running) and sets the
> ConnectRetryTimer to zero,
> - stops and resets the DelayOpenTimer (sets to zero),
> - releases all BGP resources,
> - drops the TCP connection, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3440-3453`

- Strength: description. Class: wire.
- Check idea: In the Active state with a running DelayOpenTimer, send a NOTIFICATION message with a version error. Observe zero timers, a closed TCP connection, the same ConnectRetryCounter, and the FSM in the Idle state.

### RFC4271-ACTV-17

**On a NOTIFICATION message with a version error in Active while DelayOpenTimer does not run, the BGP speaker clears ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle.**

> "If the DelayOpenTimer is not running, the local system:
> - sets the ConnectRetryTimer to zero,
> - releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by 1,
> - (optionally) performs peer oscillation damping if the
> DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3455-3468`

- Strength: description. Class: wire.
- Check idea: In the Active state with no running DelayOpenTimer, send a NOTIFICATION message with a version error. Observe a closed TCP connection, ConnectRetryCounter plus 1, and the FSM in the Idle state.

### RFC4271-ACTV-18

**On Events 8, 10, 11, 13, 19, 23 and 25-28 in Active, the BGP speaker clears ConnectRetryTimer, releases resources, drops the connection, adds 1 to ConnectRetryCounter, and moves to Idle.**

> "In response to any other event (Events 8, 10-11, 13, 19, 23,
> 25-28), the local system:
> - sets the ConnectRetryTimer to zero,
> - releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by one,
> - (optionally) performs peer oscillation damping if the
> DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3479-3493`

- Strength: description. Class: wire.
- Check idea: In the Active state, give the BGP speaker one of these events. Observe a zero ConnectRetryTimer, a closed TCP connection, ConnectRetryCounter plus 1, and the FSM in the Idle state.

## OSENT: The OpenSent state

### RFC4271-OSENT-1

**In OpenSent, the BGP FSM waits for an OPEN message from its peer.**

> "In this state, BGP FSM waits for an OPEN message from its peer." — §8.2.2, `rfc4271.txt:3497`

- Strength: description. Class: internal.
- Check idea: Bring the BGP speaker to OpenSent. Send no message from the remote peer for a while. Observe that the speaker stays in OpenSent and sends no KEEPALIVE message.

### RFC4271-OSENT-2

**The BGP speaker ignores the start events (Events 1, 3-7) in OpenSent.**

> "The start events (Events 1, 3-7) are ignored in the OpenSent
> state." — §8.2.2, `rfc4271.txt:3499-3500`

- Strength: description. Class: internal.
- Check idea: In OpenSent, issue a start event. Observe that the state, the TCP connection and the timers do not change and that the speaker sends no message.

### RFC4271-OSENT-3

**On a ManualStop event in OpenSent, the local system sends a Cease NOTIFICATION, drops the TCP connection, zeroes the ConnectRetryCounter and goes to Idle.**

> "If a ManualStop event (Event 2) is issued in the OpenSent state,
> the local system:
>   - sends the NOTIFICATION with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - sets the ConnectRetryCounter to zero, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3502-3515`

- Strength: description. Class: wire.
- Check idea: In OpenSent, issue a ManualStop event. Observe a NOTIFICATION message with the Cease error code, then a closed TCP connection. Observe that the ConnectRetryTimer is zero, the ConnectRetryCounter is zero and the state is Idle.

### RFC4271-OSENT-4

**On an AutomaticStop event in OpenSent, the local system sends a Cease NOTIFICATION, drops the TCP connection, increments the ConnectRetryCounter and goes to Idle.**

> "If an AutomaticStop event (Event 8) is issued in the OpenSent
> state, the local system:
>   - sends the NOTIFICATION with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - releases all the BGP resources,
>   - drops the TCP connection," — §8.2.2, `rfc4271.txt:3517-3526`;
> "- increments the ConnectRetryCounter by 1,
> - (optionally) performs peer oscillation damping if the
>   DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3535-3540`

- Strength: description. Class: wire.
- Check idea: In OpenSent, issue an AutomaticStop event. Observe a NOTIFICATION message with the Cease error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

### RFC4271-OSENT-5

**On HoldTimer expiry in OpenSent, the local system sends a Hold Timer Expired NOTIFICATION, drops the TCP connection and goes to Idle.**

> "If the HoldTimer_Expires (Event 10), the local system:
>   - sends a NOTIFICATION message with the error code Hold Timer
>     Expired,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3542-3558`

- Strength: description. Class: error-signal.
- Check idea: In OpenSent, send no OPEN message until the HoldTimer expires. Observe a NOTIFICATION message with the Hold Timer Expired error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

### RFC4271-OSENT-6

**On a valid, confirmed or incoming TCP connection event in OpenSent, a second TCP connection may exist and is tracked until an OPEN message arrives.**

> "If a TcpConnection_Valid (Event 14), Tcp_CR_Acked (Event 16), or a
> TcpConnectionConfirmed event (Event 17) is received, a second TCP
> connection may be in progress.  This second TCP connection is
> tracked per Connection Collision processing (Section 6.8) until an
> OPEN message is received." — §8.2.2, `rfc4271.txt:3560-3564`

- Strength: may. Class: internal.
- Check idea: In OpenSent, let the remote peer open a second TCP connection to the BGP port. Observe that the speaker tracks both connections and applies the collision rules when an OPEN message arrives.

### RFC4271-OSENT-7

**The local system ignores a TCP connection request for an invalid port in OpenSent.**

> "A TCP Connection Request for an Invalid port (Tcp_CR_Invalid
> (Event 15)) is ignored." — §8.2.2, `rfc4271.txt:3566-3567`

- Strength: description. Class: wire.
- Check idea: In OpenSent, send a TCP connection request to a port that is not the BGP port. Observe that the speaker does not change state and does not affect the first connection.

### RFC4271-OSENT-8

**On a TcpConnectionFails event in OpenSent, the local system closes the BGP connection, restarts the ConnectRetryTimer, listens for the peer and goes to Active.**

> "If a TcpConnectionFails event (Event 18) is received, the local
> system:
>   - closes the BGP connection,
>   - restarts the ConnectRetryTimer,
>   - continues to listen for a connection that may be initiated by
>     the remote BGP peer, and
>   - changes its state to Active." — §8.2.2, `rfc4271.txt:3569-3579`

- Strength: description. Class: internal.
- Check idea: In OpenSent, make the TCP connection fail. Observe that the ConnectRetryTimer runs again, that the speaker accepts a new TCP connection from the remote peer and that the state is Active.

### RFC4271-OSENT-9

**On an OPEN message with no errors, the local system resets timers, sends a KEEPALIVE message, sets the HoldTimer to the negotiated value and goes to OpenConfirm.**

> "When an OPEN message is received, all fields are checked for
> correctness.  If there are no errors in the OPEN message (Event
> 19), the local system:
>   - resets the DelayOpenTimer to zero,
>   - sets the BGP ConnectRetryTimer to zero,
>   - sends a KEEPALIVE message, and
>   - sets a KeepaliveTimer (via the text below)
>   - sets the HoldTimer according to the negotiated value (see
>     Section 4.2),
>   - changes its state to OpenConfirm." — §8.2.2, `rfc4271.txt:3591-3606`

- Strength: description. Class: wire.
- Check idea: In OpenSent, send a valid OPEN message. Observe a KEEPALIVE message from the speaker. Observe that the ConnectRetryTimer and DelayOpenTimer are zero, that the HoldTimer has the negotiated value and that the state is OpenConfirm.

### RFC4271-OSENT-10

**If the negotiated hold time is zero, the local system starts neither the HoldTimer nor the KeepaliveTimer.**

> "If the negotiated hold time value is zero, then the HoldTimer and
> KeepaliveTimer are not started.  If the value of the Autonomous" — §8.2.2, `rfc4271.txt:3608-3609`

- Strength: description. Class: internal.
- Check idea: Send a valid OPEN message with Hold Time zero. Observe that the speaker sends no periodic KEEPALIVE message and does not close the connection for silence.

### RFC4271-OSENT-11

**The connection is internal if the Autonomous System field of the OPEN message equals the local AS number; otherwise it is external.**

> "KeepaliveTimer are not started.  If the value of the Autonomous
> System field is the same as the local Autonomous System number,
> then the connection is an "internal" connection; otherwise, it is
> an "external" connection.  (This will impact UPDATE processing as
> described below.)" — §8.2.2, `rfc4271.txt:3609-3613`

- Strength: description. Class: internal.
- Check idea: Send a valid OPEN message with the same AS number as the local system, then with a different one. Observe that later UPDATE message processing follows the internal rules in the first case and the external rules in the second.

### RFC4271-OSENT-12

**On a header error or an OPEN message error in OpenSent, the local system sends a NOTIFICATION with the matching error code, drops the TCP connection and goes to Idle.**

> "If the BGP message header checking (Event 21) or OPEN message
> checking detects an error (Event 22)(see Section 6.2), the local
> system:
>   - sends a NOTIFICATION message with the appropriate error code,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3615-3632`

- Strength: description. Class: error-signal.
- Check idea: In OpenSent, send an OPEN message with a bad field, then a message with a bad header. Observe a NOTIFICATION message with the matching error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

### RFC4271-OSENT-13

**The local system applies connection collision detection when it receives a valid OPEN message (Event 19 or 20).**

> "Collision detection mechanisms (Section 6.8) need to be applied
> when a valid BGP OPEN message is received (Event 19 or Event 20).
> Please refer to Section 6.8 for the details of the comparison.  A" — §8.2.2, `rfc4271.txt:3634-3636`

- Strength: description. Class: internal.
- Check idea: Create two connections with the same remote peer. Send a valid OPEN message on one. Observe that the speaker compares the BGP Identifiers as Section 6.8 says.

### RFC4271-OSENT-14

**A CollisionDetectDump event occurs when the implementation finds a connection collision by means outside this document.**

> "CollisionDetectDump event occurs when the BGP implementation
> determines, by means outside the scope of this document, that a
> connection collision has occurred." — §8.2.2, `rfc4271.txt:3647-3649`

- Strength: description. Class: internal.
- Check idea: Create a connection collision. Observe that one of the two connections ends because of the collision.

### RFC4271-OSENT-15

**On an OpenCollisionDump event in OpenSent, the local system sends a Cease NOTIFICATION, drops the TCP connection and goes to Idle.**

> "If a connection in the OpenSent state is determined to be the
> connection that must be closed, an OpenCollisionDump (Event 23) is
> signaled to the state machine.  If such an event is received in
> the OpenSent state, the local system:
>   - sends a NOTIFICATION with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3651-3669`

- Strength: description. Class: wire.
- Check idea: Create a collision so that the connection in OpenSent must close. Observe a NOTIFICATION message with the Cease error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

### RFC4271-OSENT-16

**On a NOTIFICATION message with a version error in OpenSent, the local system drops the TCP connection and goes to Idle.**

> "If a NOTIFICATION message is received with a version error (Event
> 24), the local system:
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3671-3680`

- Strength: description. Class: internal.
- Check idea: In OpenSent, send a NOTIFICATION message with the Unsupported Version Number error. Observe a closed TCP connection and the state Idle. Observe that the ConnectRetryCounter is unchanged.

### RFC4271-OSENT-17

**On any other event in OpenSent, the local system sends a Finite State Machine Error NOTIFICATION, drops the TCP connection and goes to Idle.**

> "In response to any other event (Events 9, 11-13, 20, 25-28), the
> local system:
>   - sends the NOTIFICATION with the Error Code Finite State
>     Machine Error,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1," — §8.2.2, `rfc4271.txt:3682-3694`;
> "- (optionally) performs peer oscillation damping if the
>   DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3703-3706`

- Strength: description. Class: error-signal.
- Check idea: In OpenSent, send a KEEPALIVE or an UPDATE message. Observe a NOTIFICATION message with the Finite State Machine Error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

## OCONF: The OpenConfirm state

### RFC4271-OCONF-1

**In OpenConfirm, the BGP speaker waits for a KEEPALIVE or a NOTIFICATION message.**

> "In this state, BGP waits for a KEEPALIVE or NOTIFICATION message." — §8.2.2, `rfc4271.txt:3710`

- Strength: description. Class: internal.
- Check idea: Bring the speaker to OpenConfirm. Observe that it stays there until a KEEPALIVE or a NOTIFICATION message arrives or a timer expires.

### RFC4271-OCONF-2

**The BGP speaker ignores any start event (Events 1, 3-7) in OpenConfirm.**

> "Any start event (Events 1, 3-7) is ignored in the OpenConfirm
> state." — §8.2.2, `rfc4271.txt:3712-3713`

- Strength: description. Class: internal.
- Check idea: In OpenConfirm, issue a start event. Observe that the state, the connection and the timers do not change.

### RFC4271-OCONF-3

**On a ManualStop event in OpenConfirm, the local system sends a Cease NOTIFICATION, drops the TCP connection, zeroes the ConnectRetryCounter and goes to Idle.**

> "In response to a ManualStop event (Event 2) initiated by the
> operator, the local system:
>   - sends the NOTIFICATION message with a Cease,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - sets the ConnectRetryCounter to zero,
>   - sets the ConnectRetryTimer to zero, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3715-3728`

- Strength: description. Class: wire.
- Check idea: In OpenConfirm, issue a ManualStop event. Observe a NOTIFICATION message with the Cease error code and a closed TCP connection. Observe that the ConnectRetryCounter is zero and the state is Idle.

### RFC4271-OCONF-4

**On an AutomaticStop event in OpenConfirm, the local system sends a Cease NOTIFICATION, drops the TCP connection, increments the ConnectRetryCounter and goes to Idle.**

> "In response to the AutomaticStop event initiated by the system
> (Event 8), the local system:
>   - sends the NOTIFICATION message with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3730-3746`

- Strength: description. Class: wire.
- Check idea: In OpenConfirm, issue an AutomaticStop event. Observe a NOTIFICATION message with the Cease error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

### RFC4271-OCONF-5

**On HoldTimer expiry before a KEEPALIVE message arrives, the local system sends a Hold Timer Expired NOTIFICATION and goes to Idle.**

> "If the HoldTimer_Expires event (Event 10) occurs before a
> KEEPALIVE message is received, the local system:" — §8.2.2, `rfc4271.txt:3748-3749`;
> "- sends the NOTIFICATION message with the Error Code Hold Timer
>   Expired,
> - sets the ConnectRetryTimer to zero,
> - releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by 1,
> - (optionally) performs peer oscillation damping if the
>   DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3759-3773`

- Strength: description. Class: error-signal.
- Check idea: In OpenConfirm, send no KEEPALIVE message until the HoldTimer expires. Observe a NOTIFICATION message with the Hold Timer Expired error code and a closed TCP connection. Observe the state Idle.

### RFC4271-OCONF-6

**On KeepaliveTimer expiry in OpenConfirm, the local system sends a KEEPALIVE message, restarts the KeepaliveTimer and stays in OpenConfirm.**

> "If the local system receives a KeepaliveTimer_Expires event (Event
> 11), the local system:
>   - sends a KEEPALIVE message,
>   - restarts the KeepaliveTimer, and
>   - remains in the OpenConfirmed state." — §8.2.2, `rfc4271.txt:3775-3782`

- Strength: description. Class: wire.
- Check idea: In OpenConfirm, wait for the KeepaliveTimer to expire. Observe a KEEPALIVE message from the speaker and a new KEEPALIVE message after one more period. Observe that the state stays OpenConfirm.

### RFC4271-OCONF-7

**On a valid or confirmed TCP connection event in OpenConfirm, the local system tracks the second connection.**

> "In the event of a TcpConnection_Valid event (Event 14), or the
> success of a TCP connection (Event 16 or Event 17) while in
> OpenConfirm, the local system needs to track the second
> connection." — §8.2.2, `rfc4271.txt:3784-3787`

- Strength: description. Class: internal.
- Check idea: In OpenConfirm, let the remote peer open a second TCP connection. Observe that the speaker tracks it for collision detection and keeps the first connection.

### RFC4271-OCONF-8

**The local system ignores a TCP connection attempt to an invalid port in OpenConfirm.**

> "If a TCP connection is attempted with an invalid port (Event 15),
> the local system will ignore the second connection attempt." — §8.2.2, `rfc4271.txt:3789-3790`

- Strength: description. Class: wire.
- Check idea: In OpenConfirm, send a TCP connection request to a port that is not the BGP port. Observe that the speaker ignores it and the state does not change.

### RFC4271-OCONF-9

**On a TcpConnectionFails event or a NOTIFICATION message (Event 25) in OpenConfirm, the local system drops the connection and goes to Idle.**

> "If the local system receives a TcpConnectionFails event (Event 18)
> from the underlying TCP or a NOTIFICATION message (Event 25), the
> local system:
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and" — §8.2.2, `rfc4271.txt:3792-3805`;
> "- changes its state to Idle." — §8.2.2, `rfc4271.txt:3815`

- Strength: description. Class: internal.
- Check idea: In OpenConfirm, fail the TCP connection, then repeat with a NOTIFICATION message. Observe a closed TCP connection, a ConnectRetryCounter that grows by 1 and the state Idle.

### RFC4271-OCONF-10

**On a NOTIFICATION message with a version error in OpenConfirm, the local system drops the TCP connection and goes to Idle.**

> "If the local system receives a NOTIFICATION message with a version
> error (NotifMsgVerErr (Event 24)), the local system:
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3817-3826`

- Strength: description. Class: internal.
- Check idea: In OpenConfirm, send a NOTIFICATION message with the Unsupported Version Number error. Observe a closed TCP connection and the state Idle. Observe that the ConnectRetryCounter is unchanged.

### RFC4271-OCONF-11

**On a valid OPEN message in OpenConfirm, the local system runs collision detection; if this connection loses, it sends a Cease NOTIFICATION and goes to Idle.**

> "If the local system receives a valid OPEN message (BGPOpen (Event
> 19)), the collision detect function is processed per Section 6.8.
> If this connection is to be dropped due to connection collision,
> the local system:
>   - sends a NOTIFICATION with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection (send TCP FIN),
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3828-3846`

- Strength: description. Class: wire.
- Check idea: Create two connections with one remote peer so that the connection in OpenConfirm must close. Send a valid OPEN message on it. Observe a NOTIFICATION message with the Cease error code, a TCP FIN and the state Idle.

### RFC4271-OCONF-12

**On a header error or an OPEN message error in OpenConfirm, the local system sends a NOTIFICATION with the matching error code and goes to Idle.**

> "If an OPEN message is received, all fields are checked for
> correctness.  If the BGP message header checking (BGPHeaderErr
> (Event 21)) or OPEN message checking detects an error (see Section
> 6.2) (BGPOpenMsgErr (Event 22)), the local system:
>   - sends a NOTIFICATION message with the appropriate error code,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1," — §8.2.2, `rfc4271.txt:3848-3861`;
> "- (optionally) performs peer oscillation damping if the
>   DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3871-3874`

- Strength: description. Class: error-signal.
- Check idea: In OpenConfirm, send an OPEN message with a bad field. Observe a NOTIFICATION message with the matching error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

### RFC4271-OCONF-13

**On an OpenCollisionDump event in OpenConfirm, the local system sends a Cease NOTIFICATION, drops the TCP connection and goes to Idle.**

> "If, during the processing of another OPEN message, the BGP
> implementation determines, by a means outside the scope of this
> document, that a connection collision has occurred and this
> connection is to be closed, the local system will issue an
> OpenCollisionDump event (Event 23).  When the local system
> receives an OpenCollisionDump event (Event 23), the local system:
>   - sends a NOTIFICATION with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3876-3896`

- Strength: description. Class: wire.
- Check idea: Create a collision found while the speaker processes another OPEN message. Observe a NOTIFICATION message with the Cease error code on the connection to close, a closed TCP connection and the state Idle.

### RFC4271-OCONF-14

**On a KEEPALIVE message in OpenConfirm, the local system restarts the HoldTimer and goes to Established.**

> "If the local system receives a KEEPALIVE message (KeepAliveMsg
> (Event 26)), the local system:
>   - restarts the HoldTimer and
>   - changes its state to Established." — §8.2.2, `rfc4271.txt:3898-3903`

- Strength: description. Class: internal.
- Check idea: In OpenConfirm, send a KEEPALIVE message. Observe that the speaker enters Established and that the HoldTimer restarts. Observe that the speaker accepts an UPDATE message afterward.

### RFC4271-OCONF-15

**On any other event in OpenConfirm, the local system sends a Finite State Machine Error NOTIFICATION, drops the TCP connection and goes to Idle.**

> "In response to any other event (Events 9, 12-13, 20, 27-28), the
> local system:
>   - sends a NOTIFICATION with a code of Finite State Machine
>     Error,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1," — §8.2.2, `rfc4271.txt:3905-3917`;
> "- (optionally) performs peer oscillation damping if the
>   DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:3927-3930`

- Strength: description. Class: error-signal.
- Check idea: In OpenConfirm, send an UPDATE message. Observe a NOTIFICATION message with the Finite State Machine Error code and a closed TCP connection. Observe that the ConnectRetryCounter grows by 1 and the state is Idle.

## ESTAB: The Established state

### RFC4271-ESTAB-1

**In Established, the BGP FSM exchanges UPDATE, NOTIFICATION and KEEPALIVE messages with its peer.**

> "In the Established state, the BGP FSM can exchange UPDATE,
> NOTIFICATION, and KEEPALIVE messages with its peer." — §8.2.2, `rfc4271.txt:3934-3935`

- Strength: description. Class: wire.
- Check idea: Bring the speaker to Established. Send UPDATE and KEEPALIVE messages. Observe that the speaker accepts them and sends KEEPALIVE and UPDATE messages.

### RFC4271-ESTAB-2

**The BGP speaker ignores any start event (Events 1, 3-7) in Established.**

> "Any Start event (Events 1, 3-7) is ignored in the Established
> state." — §8.2.2, `rfc4271.txt:3937-3938`

- Strength: description. Class: internal.
- Check idea: In Established, issue a start event. Observe that the state, the connection and the routes do not change.

### RFC4271-ESTAB-3

**On a ManualStop event in Established, the local system sends a Cease NOTIFICATION, deletes all routes of the connection, drops the TCP connection and goes to Idle.**

> "In response to a ManualStop event (initiated by an operator)
> (Event 2), the local system:
>   - sends the NOTIFICATION message with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - deletes all routes associated with this connection,
>   - releases BGP resources,
>   - drops the TCP connection,
>   - sets the ConnectRetryCounter to zero, and
>    - changes its state to Idle." — §8.2.2, `rfc4271.txt:3940-3955`

- Strength: description. Class: wire.
- Check idea: In Established, issue a ManualStop event. Observe a NOTIFICATION message with the Cease error code and a closed TCP connection. Observe that the routes from the peer leave the Adj-RIB-In, that the ConnectRetryCounter is zero and that the state is Idle.

### RFC4271-ESTAB-4

**On an AutomaticStop event in Established, the local system sends a Cease NOTIFICATION, deletes all routes of the connection, drops the TCP connection and goes to Idle.**

> "In response to an AutomaticStop event (Event 8), the local system:
>   - sends a NOTIFICATION with a Cease,
>   - sets the ConnectRetryTimer to zero
>   - deletes all routes associated with this connection,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3957-3974`

- Strength: description. Class: wire.
- Check idea: In Established, issue an AutomaticStop event. Observe a NOTIFICATION message with the Cease error code and a closed TCP connection. Observe that the routes from the peer are gone, that the ConnectRetryCounter grows by 1 and that the state is Idle.

### RFC4271-ESTAB-5

**One reason for an AutomaticStop event is that the UPDATE messages of a peer exceed the configured maximum number of prefixes; the local system then disconnects the peer.**

> "One reason for an AutomaticStop event is: A BGP receives an UPDATE
> messages with a number of prefixes for a given peer such that the
> total prefixes received exceeds the maximum number of prefixes
> configured.  The local system automatically disconnects the peer." — §8.2.2, `rfc4271.txt:3983-3986`

- Strength: description. Class: end-to-end.
- Check idea: Configure a maximum number of prefixes for the peer. Send UPDATE messages with more prefixes than the maximum. Observe that the speaker ends the session with a Cease NOTIFICATION message.

### RFC4271-ESTAB-6

**On HoldTimer expiry in Established, the local system sends a Hold Timer Expired NOTIFICATION, drops the TCP connection and goes to Idle.**

> "If the HoldTimer_Expires event occurs (Event 10), the local
> system:
>   - sends a NOTIFICATION message with the Error Code Hold Timer
>     Expired,
>   - sets the ConnectRetryTimer to zero,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:3988-4005`

- Strength: description. Class: error-signal.
- Check idea: In Established, send no message until the HoldTimer expires. Observe a NOTIFICATION message with the Hold Timer Expired error code and a closed TCP connection. Observe the state Idle.

### RFC4271-ESTAB-7

**On KeepaliveTimer expiry in Established, the local system sends a KEEPALIVE message and restarts the KeepaliveTimer, unless the negotiated HoldTime is zero.**

> "If the KeepaliveTimer_Expires event occurs (Event 11), the local
> system:
>   - sends a KEEPALIVE message, and
>   - restarts its KeepaliveTimer, unless the negotiated HoldTime
>     value is zero." — §8.2.2, `rfc4271.txt:4007-4013`

- Strength: description. Class: wire.
- Check idea: In Established, wait for the KeepaliveTimer to expire. Observe a KEEPALIVE message and, after one more period, another. With a negotiated HoldTime of zero, observe that no periodic KEEPALIVE message follows.

### RFC4271-ESTAB-8

**Each time the local system sends a KEEPALIVE or UPDATE message, it restarts its KeepaliveTimer, unless the negotiated HoldTime is zero.**

> "Each time the local system sends a KEEPALIVE or UPDATE message, it
> restarts its KeepaliveTimer, unless the negotiated HoldTime value
> is zero." — §8.2.2, `rfc4271.txt:4015-4017`

- Strength: description. Class: internal.
- Check idea: In Established, make the speaker send an UPDATE message. Observe that the next periodic KEEPALIVE message comes one full KeepaliveTime after the UPDATE message.

### RFC4271-ESTAB-9

**A TcpConnection_Valid event for a valid port in Established makes the local system track the second connection.**

> "A TcpConnection_Valid (Event 14), received for a valid port, will
> cause the second connection to be tracked." — §8.2.2, `rfc4271.txt:4019-4020`

- Strength: description. Class: internal.
- Check idea: In Established, let the remote peer open a second TCP connection to the BGP port. Observe that the speaker keeps the first session and tracks the second connection.

### RFC4271-ESTAB-10

**The local system ignores an invalid TCP connection (Tcp_CR_Invalid, Event 15) in Established.**

> "An invalid TCP connection (Tcp_CR_Invalid event (Event 15)) will
> be ignored." — §8.2.2, `rfc4271.txt:4022-4023`

- Strength: description. Class: wire.
- Check idea: In Established, send a TCP connection request to a port that is not the BGP port. Observe that the session stays in Established.

### RFC4271-ESTAB-11

**After a successful TCP connection (Event 16 or 17) in Established, the local system tracks the second connection until it sends an OPEN message.**

> "In response to an indication that the TCP connection is
> successfully established (Event 16 or Event 17), the second
> connection SHALL be tracked until it sends an OPEN message." — §8.2.2, `rfc4271.txt:4025-4027`

- Strength: must. Class: internal.
- Check idea: In Established, let a second TCP connection come up. Observe that the speaker tracks it until an OPEN message arrives on it.

### RFC4271-ESTAB-12

**With CollisionDetectEstablishedState TRUE, a valid OPEN message in Established is checked for collision; a losing connection gets a Cease NOTIFICATION and goes to Idle.**

> "If a valid OPEN message (BGPOpen (Event 19)) is received, and if
> the CollisionDetectEstablishedState optional attribute is TRUE,
> the OPEN message will be checked to see if it collides (Section
> 6.8) with any other connection.  If the BGP implementation
> determines that this connection needs to be terminated, it will
> process an OpenCollisionDump event (Event 23).  If this connection
> needs to be terminated, the local system:
>   - sends a NOTIFICATION with a Cease,
>   - sets the ConnectRetryTimer to zero,
>   - deletes all routes associated with this connection,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:4039-4062`

- Strength: description. Class: wire.
- Check idea: Enable collision detection in Established. Send a valid OPEN message on a second connection so that the established connection must close. Observe a NOTIFICATION message with the Cease error code, a closed TCP connection, removed routes and the state Idle.

### RFC4271-ESTAB-13

**On a NOTIFICATION message (Event 24 or 25) or a TcpConnectionFails event in Established, the local system deletes the routes of the connection, drops it and goes to Idle.**

> "If the local system receives a NOTIFICATION message (Event 24 or
> Event 25) or a TcpConnectionFails (Event 18) from the underlying
> TCP, the local system:
>   - sets the ConnectRetryTimer to zero,
>   - deletes all routes associated with this connection,
>   - releases all the BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:4064-4078`

- Strength: description. Class: end-to-end.
- Check idea: In Established, send a NOTIFICATION message, then repeat with a TCP failure. Observe a closed TCP connection, removed routes from the peer, a ConnectRetryCounter that grows by 1 and the state Idle.

### RFC4271-ESTAB-14

**On a KEEPALIVE message in Established, the local system restarts the HoldTimer if the negotiated HoldTime is non-zero and stays in Established.**

> "If the local system receives a KEEPALIVE message (Event 26), the
> local system:
>   - restarts its HoldTimer, if the negotiated HoldTime value is
>     non-zero, and
>   - remains in the Established state." — §8.2.2, `rfc4271.txt:4095-4101`

- Strength: description. Class: internal.
- Check idea: In Established, send KEEPALIVE messages at intervals less than the Hold Time. Observe that the session stays up past one Hold Time.

### RFC4271-ESTAB-15

**On an UPDATE message in Established, the local system processes it, restarts the HoldTimer if the negotiated HoldTime is non-zero and stays in Established.**

> "If the local system receives an UPDATE message (Event 27), the
> local system:
>   - processes the message,
>   - restarts its HoldTimer, if the negotiated HoldTime value is
>     non-zero, and
>   - remains in the Established state." — §8.2.2, `rfc4271.txt:4103-4111`

- Strength: description. Class: end-to-end.
- Check idea: In Established, send a valid UPDATE message with a new route. Observe that the route enters the Adj-RIB-In and that the session stays up past one Hold Time.

### RFC4271-ESTAB-16

**On an UPDATE message error in Established, the local system sends an Update error NOTIFICATION, deletes the routes, drops the connection and goes to Idle.**

> "If the local system receives an UPDATE message, and the UPDATE
> message error handling procedure (see Section 6.3) detects an
> error (Event 28), the local system:
>   - sends a NOTIFICATION message with an Update error,
>   - sets the ConnectRetryTimer to zero,
>   - deletes all routes associated with this connection,
>   - releases all BGP resources,
>   - drops the TCP connection,
>   - increments the ConnectRetryCounter by 1,
>   - (optionally) performs peer oscillation damping if the
>     DampPeerOscillations attribute is set to TRUE, and
>   - changes its state to Idle." — §8.2.2, `rfc4271.txt:4113-4132`

- Strength: description. Class: error-signal.
- Check idea: In Established, send an UPDATE message with a malformed attribute. Observe a NOTIFICATION message with the UPDATE Message Error code and a closed TCP connection. Observe removed routes and the state Idle.

### RFC4271-ESTAB-17

**On any other event in Established, the local system sends a Finite State Machine Error NOTIFICATION, deletes the routes, drops the connection and goes to Idle.**

> "In response to any other event (Events 9, 12-13, 20-22), the local
> system:
>   - sends a NOTIFICATION message with the Error Code Finite State
>     Machine Error,
>   - deletes all routes associated with this connection,
>   - sets the ConnectRetryTimer to zero," — §8.2.2, `rfc4271.txt:4134-4142`;
> "- releases all BGP resources,
> - drops the TCP connection,
> - increments the ConnectRetryCounter by 1,
> - (optionally) performs peer oscillation damping if the
>   DampPeerOscillations attribute is set to TRUE, and
> - changes its state to Idle." — §8.2.2, `rfc4271.txt:4151-4160`

- Strength: description. Class: error-signal.
- Check idea: In Established, send an OPEN message on the session connection. Observe a NOTIFICATION message with the Finite State Machine Error code and a closed TCP connection. Observe removed routes and the state Idle.

## UPDH: UPDATE message handling

### RFC4271-UPDH-1

**A BGP speaker accepts an UPDATE message only in the Established state.**

> "An UPDATE message may be received only in the Established state." — §9, `rfc4271.txt:4164`

- Strength: may. Class: wire.
- Check idea: Send an UPDATE message to the BGP speaker in the Established state. Observe that the BGP speaker accepts it and keeps the BGP connection.

### RFC4271-UPDH-2

**A BGP speaker treats an UPDATE message in any other state as an error.**

> "Receiving an UPDATE message in any other state is an error." — §9, `rfc4271.txt:4165`

- Strength: description. Class: error-signal.
- Check idea: Send an UPDATE message to the BGP speaker in a state other than Established, for example OpenConfirm. Observe a NOTIFICATION message and the close of the BGP connection.

### RFC4271-UPDH-3

**A BGP speaker checks each field of a received UPDATE message for validity.**

> "When an
> UPDATE message is received, each field is checked for validity, as
> specified in Section 6.3." — §9, `rfc4271.txt:4165-4167`

- Strength: description. Class: error-signal.
- Check idea: Send UPDATE messages that each hold one invalid field. Observe the NOTIFICATION message that Section 6.3 names for each field.

### RFC4271-UPDH-4

**A BGP speaker ignores an unrecognized optional non-transitive attribute without a message.**

> "If an optional non-transitive attribute is
> unrecognized, it is
> quietly ignored." — §9, `rfc4271.txt:4169-4170`

- Strength: description. Class: end-to-end.
- Check idea: Send an UPDATE message with an unknown optional non-transitive attribute. Observe that the BGP speaker sends no NOTIFICATION message and does not pass the attribute to its peers.

### RFC4271-UPDH-5

**A BGP speaker sets the Partial bit of an unrecognized optional transitive attribute and keeps the attribute for propagation.**

> "If an optional transitive attribute is
> unrecognized, the Partial bit (the third high-order bit) in the
> attribute flags octet is set to 1, and the attribute is retained for
> propagation to other BGP speakers." — §9, `rfc4271.txt:4170-4173`

- Strength: description. Class: wire.
- Check idea: Send an UPDATE message with an unknown optional transitive attribute. Observe that the UPDATE message that the BGP speaker sends to its peers holds the attribute with the Partial bit set to 1.

### RFC4271-UPDH-6

**A BGP speaker processes, retains and updates a recognized valid optional attribute as its type requires.**

> "If an optional attribute is recognized and has a valid value, then,
> depending on the type of the optional attribute, it is processed
> locally, retained, and updated, if necessary, for possible
> propagation to other BGP speakers." — §9, `rfc4271.txt:4175-4178`

- Strength: description. Class: end-to-end.
- Check idea: Send an UPDATE message with a recognized optional attribute of valid value. Observe that the BGP speaker uses the attribute and, where the type requires, changes it before it advertises the route.

### RFC4271-UPDH-7

**A BGP speaker removes the routes in the Withdrawn Routes field from the Adj-RIB-In.**

> "If the UPDATE message contains a non-empty WITHDRAWN ROUTES field,
> the previously advertised routes, whose destinations (expressed as IP
> prefixes) are contained in this field, SHALL be removed from the
> Adj-RIB-In." — §9, `rfc4271.txt:4180-4183`

- Strength: must. Class: internal.
- Check idea: Advertise a route, then send an UPDATE message that withdraws its prefix. Observe that the route leaves the Adj-RIB-In and that the BGP speaker no longer uses it.

### RFC4271-UPDH-8

**A BGP speaker runs its Decision Process after it removes withdrawn routes.**

> "This BGP speaker SHALL run its Decision Process because
> the previously advertised route is no longer available for use." — §9, `rfc4271.txt:4183-4184`

- Strength: must. Class: end-to-end.
- Check idea: Withdraw the best route of a prefix that has a second route. Observe that the BGP speaker selects the second route and advertises the change.

### RFC4271-UPDH-9

**A new route with the same NLRI as a stored route replaces the stored route in the Adj-RIB-In.**

> "If the UPDATE message contains a feasible route, the Adj-RIB-In will
> be updated with this route as follows: if the NLRI of the new route
> is identical to the one the route currently has stored in the Adj-
> RIB-In, then the new route SHALL replace the older route in the Adj-
> RIB-In, thus implicitly withdrawing the older route from service." — §9, `rfc4271.txt:4186-4190`

- Strength: must. Class: internal.
- Check idea: Advertise a route, then advertise the same NLRI with different attributes. Observe that the BGP speaker uses only the new attributes and that no second route exists.

### RFC4271-UPDH-10

**A new route with an NLRI that the Adj-RIB-In does not hold goes into the Adj-RIB-In.**

> "Otherwise, if the Adj-RIB-In has no route with NLRI identical to the
> new route, the new route SHALL be placed in the Adj-RIB-In." — §9, `rfc4271.txt:4191-4192`

- Strength: must. Class: internal.
- Check idea: Advertise a route with a new NLRI. Observe that the Adj-RIB-In holds the route and that the older routes stay.

### RFC4271-UPDH-11

**A BGP speaker runs its Decision Process after it updates the Adj-RIB-In.**

> "Once the BGP speaker updates the Adj-RIB-In, the speaker SHALL run
> its Decision Process." — §9, `rfc4271.txt:4194-4195`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message with a new feasible route. Observe that the BGP speaker installs the route and advertises it to its other peers.

## DEC: The Decision Process, phases 1 to 3

### RFC4271-DEC-1

**The Decision Process selects routes for advertisement by applying the local policies to the Adj-RIBs-In.**

> "The Decision Process selects routes for subsequent advertisement by
> applying the policies in the local Policy Information Base (PIB) to
> the routes stored in its Adj-RIBs-In.  The output of the Decision
> Process is the set of routes that will be advertised to peers; the
> selected routes will be stored in the local speaker's Adj-RIBs-Out,
> according to policy." — §9.1, `rfc4271.txt:4209-4214`

- Strength: description. Class: end-to-end.
- Check idea: Give the BGP speaker routes from several peers and a policy. Observe that the routes that it advertises are the routes that the policy selects.

### RFC4271-DEC-2

**A BGP speaker may implement the Decision Process in another way if the visible behavior is the same.**

> "The BGP Decision Process described here is conceptual, and does not
> have to be implemented precisely as described, as long as the
> implementations support the described functionality and they exhibit
> the same externally visible behavior." — §9.1, `rfc4271.txt:4216-4219`

- Strength: description. Class: end-to-end.
- Check idea: Compare the routes that the BGP speaker selects and advertises with the routes that the described process gives for the same input.

### RFC4271-DEC-3

**The selection function returns a non-negative degree of preference or a value that marks the route ineligible.**

> "The selection process is formalized by defining a function that takes
> the attribute of a given route as an argument and returns either (a)
> a non-negative integer denoting the degree of preference for the
> route, or (b) a value denoting that this route is ineligible to be
> installed in Loc-RIB and will be excluded from the next phase of
> route selection." — §9.1, `rfc4271.txt:4221-4226`

- Strength: description. Class: internal.
- Check idea: Configure a policy that marks a route ineligible. Observe that the Loc-RIB does not hold the route.

### RFC4271-DEC-4

**The degree of preference of a route does not depend on other routes.**

> "The function that calculates the degree of preference for a given
> route SHALL NOT use any of the following as its inputs: the existence
> of other routes, the non-existence of other routes, or the path
> attributes of other routes." — §9.1, `rfc4271.txt:4228-4231`

- Strength: must not. Class: internal.
- Check idea: Advertise one route, note its degree of preference. Add and remove other routes to the same prefix. Observe that the degree of preference of the first route does not change.

### RFC4271-DEC-5

**Route selection applies the degree of preference function to each feasible route and chooses the highest.**

> "Route selection then consists of the
> individual application of the degree of preference function to each
> feasible route, followed by the choice of the one with the highest
> degree of preference." — §9.1, `rfc4271.txt:4231-4234`

- Strength: description. Class: end-to-end.
- Check idea: Advertise two routes to one prefix with different degrees of preference. Observe that the BGP speaker selects the route with the higher degree.

### RFC4271-DEC-6

**The Decision Process selects local routes, selects routes to advertise, and reduces or aggregates routes.**

> "The Decision Process operates on routes contained in the Adj-RIBs-In,
> and is responsible for:
>
>       - selection of routes to be used locally by the speaker
>
>       - selection of routes to be advertised to other BGP peers
>
>       - route aggregation and route information reduction" — §9.1, `rfc4271.txt:4236-4243`

- Strength: description. Class: end-to-end.
- Check idea: Send routes to the BGP speaker. Observe the routes that it uses locally and the routes that it advertises to peers.

### RFC4271-DEC-7

**The Decision Process has three phases, each started by a different event.**

> "The Decision Process takes place in three distinct phases, each
> triggered by a different event:" — §9.1, `rfc4271.txt:4245-4246`

- Strength: description. Class: internal.
- Check idea: Change the input in turn by an UPDATE message, by a change of the Loc-RIB and by a new peer. Observe the matching effect of each phase.

### RFC4271-DEC-8

**Phase 1 calculates the degree of preference for each route received from a peer.**

> "a) Phase 1 is responsible for calculating the degree of preference
>          for each route received from a peer." — §9.1, `rfc4271.txt:4248-4249`

- Strength: description. Class: internal.
- Check idea: Receive routes from an internal peer and from an external peer. Observe that each route has a degree of preference before the best route selection.

### RFC4271-DEC-9

**Phase 2 starts after Phase 1, chooses the best route for each destination and installs it in the Loc-RIB.**

> "b) Phase 2 is invoked on completion of phase 1.  It is responsible
>          for choosing the best route out of all those available for each
>          distinct destination, and for installing each chosen route into
>          the Loc-RIB." — §9.1, `rfc4271.txt:4251-4254`

- Strength: description. Class: end-to-end.
- Check idea: Advertise two routes to one destination. Observe that the Loc-RIB holds only the best route for the destination.

### RFC4271-DEC-10

**Phase 3 starts after the Loc-RIB changes and sends routes in the Loc-RIB to each peer according to policy.**

> "c) Phase 3 is invoked after the Loc-RIB has been modified.  It is
>          responsible for disseminating routes in the Loc-RIB to each
>          peer, according to the policies contained in the PIB." — §9.1, `rfc4271.txt:4263-4265`

- Strength: description. Class: end-to-end.
- Check idea: Change the Loc-RIB by a new route. Observe the UPDATE message to each peer that the policy allows.

### RFC4271-DEC-11

**Route aggregation and information reduction may happen in Phase 3.**

> "Route
>          aggregation and information reduction can optionally be
>          performed within this phase." — §9.1, `rfc4271.txt:4265-4267`

- Strength: may. Class: end-to-end.
- Check idea: Give the BGP speaker routes that it may aggregate. Observe the routes in its UPDATE messages, either aggregated or not.

### RFC4271-DEC-12

**The Phase 1 decision function runs when an UPDATE message advertises a new, a replacement or a withdrawn route.**

> "The Phase 1 decision function is invoked whenever the local BGP
>    speaker receives, from a peer, an UPDATE message that advertises a
>    new route, a replacement route, or withdrawn routes." — §9.1.1, `rfc4271.txt:4271-4273`

- Strength: description. Class: internal.
- Check idea: Send each of the three kinds of UPDATE message. Observe a new degree of preference or a removed route for each.

### RFC4271-DEC-13

**The Phase 1 decision function is a separate process that ends when it has no more work.**

> "The Phase 1 decision function is a separate process,f which completes
>    when it has no further work to do." — §9.1.1, `rfc4271.txt:4275-4276`

- Strength: description. Class: internal.
- Check idea: Send many routes in a burst. Observe that the BGP speaker finishes the calculation of all degrees of preference.

### RFC4271-DEC-14

**The Phase 1 decision function locks an Adj-RIB-In while it works on it.**

> "The Phase 1 decision function locks an Adj-RIB-In prior to operating
>    on any route contained within it, and unlocks it after operating on
>    all new or unfeasible routes contained within it." — §9.1.1, `rfc4271.txt:4278-4280`

- Strength: description. Class: internal.
- Check idea: Send UPDATE messages from one peer in a burst. Observe that the routes of the peer are processed as a whole and not in a mixed state.

### RFC4271-DEC-15

**For a route from an internal peer, the degree of preference is the LOCAL_PREF value or a value from local policy.**

> "If the route is learned from an internal peer, either the value of
>       the LOCAL_PREF attribute is taken as the degree of preference, or
>       the local system computes the degree of preference of the route
>       based on preconfigured policy information." — §9.1.1, `rfc4271.txt:4285-4288`

- Strength: description. Class: end-to-end.
- Check idea: Send two routes to one prefix from an internal peer with different LOCAL_PREF values. Observe that the BGP speaker selects the route with the higher LOCAL_PREF.

### RFC4271-DEC-16

**For a route from an external peer, the local BGP speaker computes the degree of preference from policy.**

> "If the route is learned from an external peer, then the local BGP
>       speaker computes the degree of preference based on preconfigured
>       policy information." — §9.1.1, `rfc4271.txt:4291-4293`

- Strength: description. Class: end-to-end.
- Check idea: Send routes from an external peer and set a policy for the degree of preference. Observe that the selection follows the policy and not an attribute of the route.

### RFC4271-DEC-17

**A route that the policy marks ineligible does not go to the next phase of route selection.**

> "If the return value indicates the route is
>       ineligible, the route MAY NOT serve as an input to the next phase
>       of route selection;" — §9.1.1, `rfc4271.txt:4293-4295`

- Strength: must not (MAY NOT). Class: end-to-end.
- Check idea: Set a policy that marks a route from an external peer ineligible. Observe that the Loc-RIB does not hold the route.

### RFC4271-DEC-18

**The degree of preference of an external route is the LOCAL_PREF value in an IBGP readvertisement.**

> "otherwise, the return value MUST be used as
>       the LOCAL_PREF value in any IBGP readvertisement." — §9.1.1, `rfc4271.txt:4295-4296`

- Strength: must. Class: wire.
- Check idea: Receive a route from an external peer with a policy that gives a degree of preference. Observe that the UPDATE message to an internal peer holds that value in LOCAL_PREF.

### RFC4271-DEC-19

**Phase 2 starts after Phase 1 and considers all eligible routes in the Adj-RIBs-In.**

> "The Phase 2 decision function is invoked on completion of Phase 1.
>    The Phase 2 function is a separate process, which completes when it
>    has no further work to do.  The Phase 2 process considers all routes
>    that are eligible in the Adj-RIBs-In." — §9.1.2, `rfc4271.txt:4303-4306`

- Strength: description. Class: internal.
- Check idea: Hold eligible routes from several peers. Observe that the best-route choice considers the routes of all peers.

### RFC4271-DEC-20

**Phase 2 does not run while Phase 3 runs, and it locks all Adj-RIBs-In while it runs.**

> "The Phase 2 decision function is blocked from running while the Phase
>    3 decision function is in process.  The Phase 2 function locks all
>    Adj-RIBs-In prior to commencing its function, and unlocks them on
>    completion." — §9.1.2, `rfc4271.txt:4319-4322`

- Strength: description. Class: internal.
- Check idea: Send UPDATE messages while the BGP speaker sends routes to peers. Observe that the Loc-RIB is not changed until the dissemination ends.

### RFC4271-DEC-21

**A route with an unresolvable NEXT_HOP is excluded from Phase 2.**

> "If the NEXT_HOP attribute of a BGP route depicts an address that is
>    not resolvable, or if it would become unresolvable if the route was
>    installed in the routing table, the BGP route MUST be excluded from
>    the Phase 2 decision function." — §9.1.2, `rfc4271.txt:4324-4327`

- Strength: must. Class: end-to-end.
- Check idea: Send a route with a NEXT_HOP that no route in the Routing Table matches. Observe that the Loc-RIB does not hold the route.

### RFC4271-DEC-22

**A route with an AS loop in its AS_PATH is excluded from Phase 2.**

> "If the AS_PATH attribute of a BGP route contains an AS loop, the BGP
>    route should be excluded from the Phase 2 decision function." — §9.1.2, `rfc4271.txt:4329-4330`

- Strength: should. Class: end-to-end.
- Check idea: Send a route whose AS_PATH holds the autonomous system number of the local system. Observe that the Loc-RIB does not hold the route.

### RFC4271-DEC-23

**AS loop detection scans the full AS_PATH for the local autonomous system number.**

> "AS loop
>    detection is done by scanning the full AS path (as specified in the
>    AS_PATH attribute), and checking that the autonomous system number of
>    the local system does not appear in the AS path." — §9.1.2, `rfc4271.txt:4330-4333`

- Strength: description. Class: end-to-end.
- Check idea: Send routes with the local autonomous system number at the start, in the middle and at the end of AS_PATH. Observe that the BGP speaker rejects each route.

### RFC4271-DEC-24

**For each destination, the speaker picks the route with the highest preference, the only route, or the tie-break winner.**

> "For each set of destinations for which a feasible route exists in the
>    Adj-RIBs-In, the local BGP speaker identifies the route that has:
>
>       a) the highest degree of preference of any route to the same set
>          of destinations, or
>
>       b) is the only route to that destination, or
>
>       c) is selected as a result of the Phase 2 tie breaking rules
>          specified in Section 9.1.2.2." — §9.1.2, `rfc4271.txt:4341-4350`

- Strength: description. Class: end-to-end.
- Check idea: Offer one destination with one route, with two routes of unequal preference and with two equal routes. Observe the chosen route in each case.

### RFC4271-DEC-25

**The speaker installs the chosen route in the Loc-RIB and replaces the older route to the same destination.**

> "The local speaker SHALL then install that route in the Loc-RIB,
>    replacing any route to the same destination that is currently being
>    held in the Loc-RIB." — §9.1.2, `rfc4271.txt:4352-4354`

- Strength: must. Class: internal.
- Check idea: Advertise a better route to a destination that has a route in the Loc-RIB. Observe that the Loc-RIB holds only the better route.

### RFC4271-DEC-26

**When the speaker installs a BGP route, it removes existing routes to the destination that are now invalid.**

> "When the new BGP route is installed in the
>    Routing Table, care must be taken to ensure that existing routes to
>    the same destination that are now considered invalid are removed from
>    the Routing Table." — §9.1.2, `rfc4271.txt:4354-4357`

- Strength: must. Class: internal.
- Check idea: Install a BGP route to a destination, then replace it by a route with another next hop. Observe that the Routing Table keeps no entry for the old route.

### RFC4271-DEC-27

**Whether a new BGP route replaces an existing non-BGP route depends on local policy.**

> "Whether the new BGP
>    route replaces an existing
>    non-BGP route in the Routing Table depends on the policy configured
>    on the BGP speaker." — §9.1.2, `rfc4271.txt:4357-4359`

- Strength: description. Class: internal.
- Check idea: Hold a non-BGP route and a BGP route to the same destination. Change the policy and observe which route the Routing Table holds.

### RFC4271-DEC-28

**The speaker takes the immediate next-hop address from the NEXT_HOP attribute of the selected route.**

> "The local speaker MUST determine the immediate next-hop address from
>    the NEXT_HOP attribute of the selected route (see Section 5.1.3)." — §9.1.2, `rfc4271.txt:4361-4362`

- Strength: must. Class: end-to-end.
- Check idea: Select a route whose NEXT_HOP is resolved through another route. Observe that packets leave toward the directly connected next hop.

### RFC4271-DEC-29

**A change of the immediate next-hop or of the IGP cost to the NEXT_HOP makes the speaker repeat Phase 2.**

> "If
>    either the immediate next-hop or the IGP cost to the NEXT_HOP (where
>    the NEXT_HOP is resolved through an IGP route) changes, Phase 2 Route
>    Selection MUST be performed again." — §9.1.2, `rfc4271.txt:4362-4365`

- Strength: must. Class: end-to-end.
- Check idea: Change the IGP cost to the NEXT_HOP of the selected route so that another route is better. Observe that the BGP speaker selects the other route.

### RFC4271-DEC-30

**Before the speaker forwards a packet along a BGP route, it resolves the NEXT_HOP to a directly connected next hop.**

> "implementations MUST
>    take care that, before any packets are forwarded along a BGP route,
>    its associated NEXT_HOP address is resolved to the immediate
>    (directly connected) next-hop address, and that this address (or
>    multiple addresses) is finally used for actual packet forwarding." — §9.1.2, `rfc4271.txt:4376-4380`

- Strength: must. Class: end-to-end.
- Check idea: Install a BGP route with a distant NEXT_HOP. Send a packet along the route and observe that the link-layer destination is the directly connected next hop.

### RFC4271-DEC-31

**The speaker removes unresolvable routes from the Loc-RIB and the routing table.**

> "Unresolvable routes SHALL be removed from the Loc-RIB and the routing
>    table." — §9.1.2, `rfc4271.txt:4382-4383`

- Strength: must. Class: internal.
- Check idea: Remove the route that resolves the NEXT_HOP of an installed BGP route. Observe that the Loc-RIB and the routing table drop the BGP route.

### RFC4271-DEC-32

**The speaker keeps unresolvable routes in the Adj-RIBs-In.**

> "However, corresponding unresolvable routes SHOULD be kept in
>    the Adj-RIBs-In (in case they become resolvable)." — §9.1.2, `rfc4271.txt:4383-4384`

- Strength: should. Class: internal.
- Check idea: Make a route unresolvable, then resolve it again without a new UPDATE message. Observe that the BGP speaker installs the route again.

### RFC4271-DEC-33

**A BGP speaker excludes unresolvable routes from the Phase 2 decision.**

> "BGP speakers SHOULD exclude
>    unresolvable routes from the Phase 2 decision." — §9.1.2.1, `rfc4271.txt:4388-4389`

- Strength: should. Class: end-to-end.
- Check idea: Send a route whose NEXT_HOP has no matching route. Observe that the speaker does not select the route.

### RFC4271-DEC-34

**A route that references only an intermediate address is resolvable if a resolvable route matches that address.**

> "1) A route Rte1, referencing only the intermediate network
>          address, is considered resolvable if the Routing Table contains
>          at least one resolvable route Rte2 that matches Rte1's
>          intermediate network address and is not recursively resolved
>          (directly or indirectly) through Rte1." — §9.1.2.1, `rfc4271.txt:4394-4398`

- Strength: description. Class: internal.
- Check idea: Give the Routing Table a route that matches the NEXT_HOP of a BGP route. Observe that the BGP route is eligible. Remove the matching route and observe that it is not.

### RFC4271-DEC-35

**When several routes match the intermediate address, the speaker considers only the longest match.**

> "If multiple matching
>          routes are available, only the longest matching route SHOULD be
>          considered." — §9.1.2.1, `rfc4271.txt:4398-4400`

- Strength: should. Class: internal.
- Check idea: Give the Routing Table a short and a long prefix that match the NEXT_HOP, and make only the short prefix resolvable. Observe that the BGP route is unresolvable.

### RFC4271-DEC-36

**A route that references an interface is resolvable if the interface is up and IP processing is enabled.**

> "2) Routes referencing interfaces (with or without intermediate
>          addresses) are considered resolvable if the state of the
>          referenced interface is up and if IP processing is enabled on
>          this interface." — §9.1.2.1, `rfc4271.txt:4402-4405`

- Strength: description. Class: internal.
- Check idea: Use a route through an interface as the resolving route. Set the interface down and observe that the BGP route becomes unresolvable.

### RFC4271-DEC-37

**A BGP route is unresolvable if no route matches its NEXT_HOP or if the routes resolve each other.**

> "Note that a BGP route is considered unresolvable in a situation where
>    the BGP speaker's Routing Table contains no route matching the BGP
>    route's NEXT_HOP.  Mutually recursive routes (routes resolving each
>    other or themselves) also fail the resolvability check." — §9.1.2.1, `rfc4271.txt:4414-4417`

- Strength: description. Class: internal.
- Check idea: Make the Routing Table hold a route that resolves through the BGP route itself. Observe that the BGP route is not installed.

### RFC4271-DEC-38

**The speaker does not consider a feasible route that would become unresolvable after installation.**

> "It is also important that implementations do not consider feasible
>    routes that would become unresolvable if they were installed in the
>    Routing Table, even if their NEXT_HOPs are resolvable using the
>    current contents of the Routing Table" — §9.1.2.1, `rfc4271.txt:4419-4422`

- Strength: description. Class: end-to-end.
- Check idea: Send a route whose NEXT_HOP resolves now but would resolve through the route itself after installation. Observe that the Routing Table does not get the route.

### RFC4271-DEC-39

**The speaker logs an error when a route fails the resolvability check by mutual recursion.**

> "Whenever a BGP speaker identifies a route that fails the
>    resolvability check because of mutual recursion, an error message
>    SHOULD be logged." — §9.1.2.1, `rfc4271.txt:4437-4439`

- Strength: should. Class: internal.
- Check idea: Send a route that fails the check by mutual recursion. Observe a logged error message.

### RFC4271-DEC-40

**The tie-breaking procedure considers routes from internal peers and from external peers together.**

> "The local speaker considers all routes with the
>    same degrees of preference, both those received from internal peers,
>    and those received from external peers." — §9.1.2.2, `rfc4271.txt:4446-4448`

- Strength: description. Class: end-to-end.
- Check idea: Send routes of equal preference from an internal peer and an external peer. Observe that the choice follows the tie-breaking rules for both.

### RFC4271-DEC-41

**The tie-breaking algorithm removes routes from consideration and stops when one route remains.**

> "The tie-breaking algorithm begins by considering all equally
>    preferable routes to the same destination, and then selects routes to
>    be removed from consideration.  The algorithm terminates as soon as
>    only one route remains in consideration." — §9.1.2.2, `rfc4271.txt:4456-4459`

- Strength: description. Class: end-to-end.
- Check idea: Send routes that differ in the first criterion and in a later criterion. Observe that the first criterion decides and the later difference does not matter.

### RFC4271-DEC-42

**The speaker applies the tie-breaking criteria in the order that the text gives.**

> "The criteria MUST be
>    applied in the order specified." — §9.1.2.2, `rfc4271.txt:4459-4460`

- Strength: must. Class: end-to-end.
- Check idea: Send two routes where an earlier criterion prefers the first route and a later one prefers the second. Observe that the speaker selects the first route.

### RFC4271-DEC-43

**A BGP implementation may use any algorithm that gives the same results as the tie-breaking criteria.**

> "BGP
>    implementations MAY use any algorithm that produces the same results
>    as those described here." — §9.1.2.2, `rfc4271.txt:4464-4466`

- Strength: may. Class: end-to-end.
- Check idea: Compare the selected route with the result of the described criteria for several sets of routes.

### RFC4271-DEC-44

**Tie-break step a) keeps only the routes with the fewest AS numbers in AS_PATH, and an AS_SET counts as one.**

> "a) Remove from consideration all routes that are not tied for
>          having the smallest number of AS numbers present in their
>          AS_PATH attributes.  Note that when counting this number, an
>          AS_SET counts as 1, no matter how many ASes are in the set." — §9.1.2.2, `rfc4271.txt:4468-4471`

- Strength: description. Class: end-to-end.
- Check idea: Send routes with AS_PATH lengths of 2 and 3 and a route with an AS_SET of 5 ASes after one AS. Observe that the speaker selects the shortest path and counts the AS_SET as one.

### RFC4271-DEC-45

**Tie-break step b) keeps only the routes with the lowest ORIGIN value.**

> "b) Remove from consideration all routes that are not tied for
>          having the lowest Origin number in their Origin attribute." — §9.1.2.2, `rfc4271.txt:4473-4474`

- Strength: description. Class: end-to-end.
- Check idea: Send routes that are equal in step a) with ORIGIN values IGP, EGP and INCOMPLETE. Observe that the speaker selects the IGP route.

### RFC4271-DEC-46

**Tie-break step c) removes routes with a less-preferred MULTI_EXIT_DISC, only among routes from the same neighboring AS.**

> "c) Remove from consideration routes with less-preferred
>          MULTI_EXIT_DISC attributes.  MULTI_EXIT_DISC is only comparable
>          between routes learned from the same neighboring AS (the
>          neighboring AS is determined from the AS_PATH attribute)." — §9.1.2.2, `rfc4271.txt:4487-4490`

- Strength: description. Class: end-to-end.
- Check idea: Send routes from two neighboring ASes with different MULTI_EXIT_DISC values. Observe that the speaker compares the values only within the same neighboring AS.

### RFC4271-DEC-47

**A route without MULTI_EXIT_DISC has the lowest possible value, which is 0.**

> "Routes that do not have the MULTI_EXIT_DISC attribute are
>          considered to have the lowest possible MULTI_EXIT_DISC value." — §9.1.2.2, `rfc4271.txt:4491-4492`

and

> "If route n has
>          no MULTI_EXIT_DISC attribute, the function returns the lowest
>          possible MULTI_EXIT_DISC value (i.e., 0)." — §9.1.2.2, `rfc4271.txt:4502-4504`

- Strength: description. Class: end-to-end.
- Check idea: Send two routes from the same neighboring AS, one without MULTI_EXIT_DISC and one with a value of 10. Observe that the speaker selects the route without it.

### RFC4271-DEC-48

**The MULTI_EXIT_DISC step removes route m when a route n of the same neighboring AS has a lower value.**

> "for m = all routes still under consideration
>            for n = all routes still under consideration
>                if (neighborAS(m) == neighborAS(n)) and (MED(n) < MED(m))
>                    remove route m from consideration" — §9.1.2.2, `rfc4271.txt:4496-4499`

- Strength: description. Class: end-to-end.
- Check idea: Send three routes: two from AS 1 with values 5 and 7, and one from AS 2 with value 9. Observe that the route with 7 loses and the other two stay in consideration.

### RFC4271-DEC-49

**The neighboring AS of an IBGP route is the AS from which the other IBGP speaker learned it, or the local AS if that speaker originated or aggregated it.**

> "If the route is
>          learned via IBGP, and the other IBGP speaker didn't originate
>          the route, it is the neighbor AS from which the other IBGP
>          speaker learned the route.  If the route is learned via IBGP,
>          and the other IBGP speaker either (a) originated the route, or
>          (b) created the route by aggregation and the AS_PATH attribute
>          of the aggregate route is either empty or begins with an
>          AS_SET, it is the local AS." — §9.1.2.2, `rfc4271.txt:4507-4514`

- Strength: description. Class: end-to-end.
- Check idea: Send IBGP routes that the internal peer learned from an external AS, originated, or aggregated. Observe that the MULTI_EXIT_DISC comparison groups them by the neighboring AS that the text gives.

### RFC4271-DEC-50

**If the speaker removes MULTI_EXIT_DISC before IBGP readvertisement, it may still compare the received EBGP value.**

> "If a MULTI_EXIT_DISC attribute is removed before re-advertising
>          a route into IBGP, then comparison based on the received EBGP
>          MULTI_EXIT_DISC attribute MAY still be performed." — §9.1.2.2, `rfc4271.txt:4516-4518`

- Strength: may. Class: end-to-end.
- Check idea: Set the BGP speaker to remove MULTI_EXIT_DISC toward internal peers. Send EBGP routes with different values and observe the selection.

### RFC4271-DEC-51

**If the speaker removes MULTI_EXIT_DISC, the optional comparison covers only EBGP-learned routes.**

> "If an
>          implementation chooses to remove MULTI_EXIT_DISC, then the
>          optional comparison on MULTI_EXIT_DISC, if performed, MUST be
>          performed only among EBGP-learned routes." — §9.1.2.2, `rfc4271.txt:4518-4521`

- Strength: must. Class: end-to-end.
- Check idea: Send EBGP routes and an IBGP route with different values while the speaker removes MULTI_EXIT_DISC. Observe that the speaker does not compare the IBGP route by the EBGP values at this step.

### RFC4271-DEC-52

**The best EBGP-learned route may be compared with IBGP-learned routes after the speaker removes MULTI_EXIT_DISC.**

> "The best EBGP-
>          learned route may then be compared with IBGP-learned routes
>          after the removal of the MULTI_EXIT_DISC attribute." — §9.1.2.2, `rfc4271.txt:4521-4523`

- Strength: may. Class: end-to-end.
- Check idea: Set up one best EBGP route and one IBGP route. Observe that the later steps of the Decision Process compare the two routes.

### RFC4271-DEC-53

**If the best EBGP-learned route keeps its MULTI_EXIT_DISC, the speaker uses the value in the comparison with IBGP-learned routes.**

> "If
>          MULTI_EXIT_DISC is removed from a subset of EBGP-learned
>          routes, and the selected "best" EBGP-learned route will not
>          have MULTI_EXIT_DISC removed, then the MULTI_EXIT_DISC must be
>          used in the comparison with IBGP-learned routes." — §9.1.2.2, `rfc4271.txt:4523-4527`

- Strength: must. Class: end-to-end.
- Check idea: Remove MULTI_EXIT_DISC from some EBGP routes only. Let the best EBGP route keep it. Observe that its value takes part in the comparison with an IBGP route.

### RFC4271-DEC-54

**For IBGP-learned routes, the speaker uses MULTI_EXIT_DISC in the comparison at this step.**

> "For IBGP-
>          learned routes, the MULTI_EXIT_DISC MUST be used in route
>          comparisons that reach this step in the Decision Process." — §9.1.2.2, `rfc4271.txt:4527-4529`

- Strength: must. Class: end-to-end.
- Check idea: Send two IBGP routes from the same neighboring AS with different MULTI_EXIT_DISC values. Observe that the speaker selects the lower value.

### RFC4271-DEC-55

**Tie-break step d) removes all IBGP-learned routes if at least one candidate came by EBGP.**

> "d) If at least one of the candidate routes was received via EBGP,
>          remove from consideration all routes that were received via
>          IBGP." — §9.1.2.2, `rfc4271.txt:4543-4545`

- Strength: description. Class: end-to-end.
- Check idea: Send equal routes by EBGP and by IBGP. Observe that the speaker selects the EBGP route.

### RFC4271-DEC-56

**Tie-break step e) removes routes with a less-preferred interior cost to the NEXT_HOP.**

> "e) Remove from consideration any routes with less-preferred
>          interior cost.  The interior cost of a route is determined by
>          calculating the metric to the NEXT_HOP for the route using the
>          Routing Table." — §9.1.2.2, `rfc4271.txt:4547-4550`

and

> "for m = all routes still under consideration
>              for n = all routes in still under consideration
>                  if (cost(n) is lower than cost(m))
>                      remove m from consideration" — §9.1.2.2, `rfc4271.txt:4556-4559`

- Strength: description. Class: end-to-end.
- Check idea: Send two IBGP routes with NEXT_HOP addresses at different IGP metrics. Observe that the speaker selects the route with the lower metric.

### RFC4271-DEC-57

**If the NEXT_HOP is reachable but no cost is known, the speaker skips the interior cost step.**

> "If the NEXT_HOP hop for a route is reachable,
>          but no cost can be determined, then this step should be skipped
>          (equivalently, consider all routes to have equal costs)." — §9.1.2.2, `rfc4271.txt:4550-4552`

- Strength: should. Class: end-to-end.
- Check idea: Give routes a reachable NEXT_HOP with no metric. Observe that the choice falls to the later steps.

### RFC4271-DEC-58

**Tie-break step f) keeps only the route from the BGP speaker with the lowest BGP Identifier.**

> "f) Remove from consideration all routes other than the route that
>          was advertised by the BGP speaker with the lowest BGP
>          Identifier value." — §9.1.2.2, `rfc4271.txt:4565-4567`

- Strength: description. Class: end-to-end.
- Check idea: Send equal routes from two peers with different BGP Identifier values. Observe that the speaker selects the route from the lower identifier.

### RFC4271-DEC-59

**Tie-break step g) selects the route from the lowest peer address.**

> "g) Prefer the route received from the lowest peer address." — §9.1.2.2, `rfc4271.txt:4569`

- Strength: description. Class: end-to-end.
- Check idea: Send equal routes from two peers with the same BGP Identifier and different addresses. Observe that the speaker selects the route from the lower address.

### RFC4271-DEC-60

**Phase 3 starts after Phase 2 or on a change of local routes or a new BGP connection.**

> "The Phase 3 decision function is invoked on completion of Phase 2, or
>    when any of the following events occur:
>
>       a) when routes in the Loc-RIB to local destinations have changed
>
>       b) when locally generated routes learned by means outside of BGP
>          have changed
>
>       c) when a new BGP speaker connection has been established" — §9.1.3, `rfc4271.txt:4573-4581`

- Strength: description. Class: end-to-end.
- Check idea: Change a local route, then open a new BGP connection. Observe the UPDATE messages that the speaker sends in each case.

### RFC4271-DEC-61

**The Phase 3 function is a separate process, and Phase 2 does not run while Phase 3 runs.**

> "The Phase 3 function is a separate process that completes when it
>    has no further work to do.  The Phase 3 Routing Decision function is
>    blocked from running while the Phase 2 decision function is in
>    process." — §9.1.3, `rfc4271.txt:4583-4586`

- Strength: description. Class: internal.
- Check idea: Send UPDATE messages during the dissemination to peers. Observe that the speaker finishes the dissemination before it changes the Loc-RIB.

### RFC4271-DEC-62

**The speaker processes all routes in the Loc-RIB into the Adj-RIBs-Out according to policy.**

> "All routes in the Loc-RIB are processed into Adj-RIBs-Out according
>    to configured policy." — §9.1.3, `rfc4271.txt:4588-4589`

- Strength: description. Class: end-to-end.
- Check idea: Give the Loc-RIB several routes and a policy. Observe that each peer receives the routes that the policy allows.

### RFC4271-DEC-63

**The policy may exclude a Loc-RIB route from a given Adj-RIB-Out.**

> "This policy MAY exclude a route in the Loc-RIB
>    from being installed in a particular Adj-RIB-Out." — §9.1.3, `rfc4271.txt:4589-4590`

- Strength: may. Class: end-to-end.
- Check idea: Set a policy that blocks one route toward one peer. Observe that this peer does not receive the route and other peers do.

### RFC4271-DEC-64

**The speaker installs a route in an Adj-RIB-Out only if the Routing Table can forward to its destination and NEXT_HOP.**

> "A route SHALL NOT
>    be installed in the Adj-Rib-Out unless the destination, and NEXT_HOP
>    described by this route, may be forwarded appropriately by the
>    Routing Table." — §9.1.3, `rfc4271.txt:4590-4591`, `rfc4271.txt:4599-4601`

- Strength: must not. Class: end-to-end.
- Check idea: Hold a Loc-RIB route whose NEXT_HOP the Routing Table cannot forward to. Observe that the speaker does not advertise the route.

### RFC4271-DEC-65

**The speaker withdraws a previously advertised route that policy now excludes from an Adj-RIB-Out.**

> "If a route in Loc-RIB is excluded from a particular
>    Adj-RIB-Out, the previously advertised route in that Adj-RIB-Out MUST
>    be withdrawn from service by means of an UPDATE message (see 9.2)." — §9.1.3, `rfc4271.txt:4601-4603`

- Strength: must. Class: wire.
- Check idea: Advertise a route to a peer, then change the policy to exclude it. Observe an UPDATE message that withdraws the route.

### RFC4271-DEC-66

**Route aggregation and information reduction may apply in Phase 3.**

> "Route aggregation and information reduction techniques (see Section
>    9.2.2.1) may optionally be applied." — §9.1.3, `rfc4271.txt:4605-4606`

- Strength: may. Class: end-to-end.
- Check idea: Give the speaker aggregatable routes. Observe whether its UPDATE messages carry the aggregate.

### RFC4271-DEC-67

**When the update of the Adj-RIBs-Out and the Routing Table ends, the speaker runs the Update-Send process.**

> "When the updating of the Adj-RIBs-Out and the Routing Table is
>    complete, the local BGP speaker runs the Update-Send process of 9.2." — §9.1.3, `rfc4271.txt:4612-4613`

- Strength: description. Class: wire.
- Check idea: Change the Loc-RIB. Observe that the speaker sends the matching UPDATE messages after the change.

## OVL: Overlapping routes

### RFC4271-OVL-1

**The Decision Process considers both routes of an overlap according to the acceptance policy.**

> "If a BGP speaker receives overlapping routes, the Decision Process
>    MUST consider both routes based on the configured acceptance policy." — §9.1.4, `rfc4271.txt:4643-4644`

- Strength: must. Class: end-to-end.
- Check idea: Send a route to 10.0.0.0/8 and a route to 10.1.0.0/16. Observe that the speaker evaluates both routes by the acceptance policy.

### RFC4271-OVL-2

**If the speaker accepts a less and a more specific route, it installs both or installs their aggregate.**

> "If both a less and a more specific route are accepted, then the
>    Decision Process MUST install, in Loc-RIB, either both the less and
>
>    the more specific routes or aggregate the two routes and install, in
>    Loc-RIB, the aggregated route, provided that both routes have the
>    same value of the NEXT_HOP attribute." — §9.1.4, `rfc4271.txt:4645-4647`, `rfc4271.txt:4655-4657`

- Strength: must. Class: end-to-end.
- Check idea: Send a less specific and a more specific route with the same NEXT_HOP. Observe that the Loc-RIB holds both routes or one aggregate that covers both.

### RFC4271-OVL-3

**A speaker that aggregates routes includes all ASes in an AS_SET or adds ATOMIC_AGGREGATE.**

> "If a BGP speaker chooses to aggregate, then it SHOULD either include
>    all ASes used to form the aggregate in an AS_SET, or add the
>    ATOMIC_AGGREGATE attribute to the route." — §9.1.4, `rfc4271.txt:4659-4661`

- Strength: should. Class: wire.
- Check idea: Make the speaker aggregate routes from different ASes. Observe that the aggregate has an AS_SET with all the ASes or the ATOMIC_AGGREGATE attribute.

### RFC4271-OVL-4

**A BGP speaker does not de-aggregate routes.**

> "Routes SHOULD
>    NOT be de-aggregated." — §9.1.4, `rfc4271.txt:4665-4666`

- Strength: should not. Class: end-to-end.
- Check idea: Send an aggregate route to the speaker. Observe that it advertises no more specific routes of its own.

### RFC4271-OVL-5

**A BGP speaker does not de-aggregate a route with the ATOMIC_AGGREGATE attribute.**

> "In particular, a route that carries the
>    ATOMIC_AGGREGATE attribute MUST NOT be de-aggregated." — §9.1.4, `rfc4271.txt:4666-4667`

- Strength: must not. Class: end-to-end.
- Check idea: Send a route with ATOMIC_AGGREGATE. Observe that the speaker advertises no more specific NLRI for it.

## USEND: The Update-Send Process

### RFC4271-USEND-1

**The Update-Send process advertises UPDATE messages to all peers, inside and outside the autonomous system.**

> "The Update-Send process is responsible for advertising UPDATE
>    messages to all peers.  For example, it distributes the routes chosen
>    by the Decision Process to other BGP speakers, which may be located
>    in either the same autonomous system or a neighboring autonomous
>    system." — §9.2, `rfc4271.txt:4674-4678`

- Strength: description. Class: wire.
- Check idea: Install a route in the Loc-RIB with one internal and one external peer. Observe an UPDATE message to each peer.

### RFC4271-USEND-2

**A speaker does not redistribute routes from an internal peer to other internal peers.**

> "When a BGP speaker receives an UPDATE message from an internal peer,
>    the receiving BGP speaker SHALL NOT re-distribute the routing
>    information contained in that UPDATE message to other internal peers
>    (unless the speaker acts as a BGP Route Reflector [RFC2796])." — §9.2, `rfc4271.txt:4680-4683`

- Strength: must not. Class: end-to-end.
- Check idea: Send a route to the BGP speaker from one internal peer. Observe that it sends no UPDATE message for the route to a second internal peer.

### RFC4271-USEND-3

**The speaker advertises newly installed routes and newly unfeasible routes without replacement by UPDATE messages.**

> "All newly installed routes and all
>    newly unfeasible routes for which there is no replacement route SHALL
>    be advertised to its peers by means of an UPDATE message." — §9.2, `rfc4271.txt:4686-4688`

- Strength: must. Class: wire.
- Check idea: Install a route and then withdraw it with no replacement. Observe an UPDATE message with the route, and then an UPDATE message that withdraws it.

### RFC4271-USEND-4

**The speaker does not advertise a route again if the UPDATE message would repeat the earlier one.**

> "A BGP speaker SHOULD NOT advertise a given feasible BGP route from
>    its Adj-RIB-Out if it would produce an UPDATE message containing the
>    same BGP route as was previously advertised." — §9.2, `rfc4271.txt:4690-4692`

- Strength: should not. Class: wire.
- Check idea: Cause a change that leaves the route of a peer the same. Observe that no new UPDATE message with that route goes to the peer.

### RFC4271-USEND-5

**The speaker removes routes in the Loc-RIB that are marked unfeasible.**

> "Any routes in the Loc-RIB marked as unfeasible SHALL be removed." — §9.2, `rfc4271.txt:4694`

- Strength: must. Class: internal.
- Check idea: Make a route in the Loc-RIB unfeasible. Observe that the Loc-RIB no longer holds it.

### RFC4271-USEND-6

**The speaker advertises changes to reachable destinations inside its own autonomous system by UPDATE messages.**

> "Changes to the reachable destinations within its own autonomous
>    system SHALL also be advertised in an UPDATE message." — §9.2, `rfc4271.txt:4695-4696`

- Strength: must. Class: wire.
- Check idea: Change a destination inside the local autonomous system. Observe an UPDATE message to the peers.

### RFC4271-USEND-7

**The speaker does not advertise a route that does not fit into one UPDATE message.**

> "If, due to the limits on the maximum size of an UPDATE message (see
>    Section 4), a single route doesn't fit into the message, the BGP
>    speaker MUST not advertise the route to its peers" — §9.2, `rfc4271.txt:4698-4700`

- Strength: must not. Class: wire.
- Check idea: Create a route with attributes so large that one UPDATE message cannot hold it. Observe that no UPDATE message carries the route.

### RFC4271-USEND-8

**The speaker may log an error when a route does not fit into an UPDATE message.**

> "and MAY choose to
>    log an error locally." — §9.2, `rfc4271.txt:4700-4701`

- Strength: may. Class: internal.
- Check idea: Create a route that does not fit into one UPDATE message. Observe whether the speaker logs an error.

## RED: Information reduction

### RFC4271-RED-1

**The Decision Process may reduce the information in the Adj-RIBs-Out by NLRI or by AS_PATH methods.**

> "The Decision Process may optionally reduce the amount of information
>    that it will place in the Adj-RIBs-Out by any of the following
>    methods:" — §9.2.2.1, `rfc4271.txt:4779-4781`

- Strength: may. Class: end-to-end.
- Check idea: Give the speaker routes that it may reduce. Observe whether its UPDATE messages carry less information than the received routes.

### RFC4271-RED-2

**The speaker may reduce the NLRI in UPDATE messages by use of IP address prefixes.**

> "Destination IP addresses can be represented as IP address
>          prefixes.  In cases where there is a correspondence between the
>          address structure and the systems under control of an
>          autonomous system administrator, it will be possible to reduce
>          the size of the NLRI carried in the UPDATE messages." — §9.2.2.1, `rfc4271.txt:4785-4789`

- Strength: description. Class: wire.
- Check idea: Give the speaker adjacent prefixes in one administrative domain. Observe whether the NLRI in its UPDATE messages is shorter.

### RFC4271-RED-3

**The speaker may represent AS path information as AS_SEQUENCEs or as AS_SETs, which list each AS number once.**

> "AS path information can be represented as ordered AS_SEQUENCEs
>          or unordered AS_SETs.  AS_SETs are used in the route
>          aggregation algorithm described in Section 9.2.2.2.  They
>          reduce the size of the AS_PATH information by listing each AS
>          number only once, regardless of how many times it may have
>          appeared in multiple AS_PATHs that were aggregated." — §9.2.2.1, `rfc4271.txt:4793-4798`

- Strength: description. Class: wire.
- Check idea: Aggregate routes whose AS_PATH attributes repeat an AS number. Observe that the AS_SET lists the number once.

## SELC: Route selection criteria

### RFC4271-SELC-1

**A new route with the local AS in its AS path is never better than another route.**

> "If the local AS appears in the AS path of the new route being
>         considered, then that new route cannot be viewed as better than
>         any other route (provided that the speaker is configured to
>         accept such routes)." — §9.3, `rfc4271.txt:4956-4959`

- Strength: description. Class: end-to-end.
- Check idea: Configure the speaker to accept routes with its own AS number. Send such a route that otherwise wins. Observe that the speaker does not select it over another route.

### RFC4271-SELC-2

**An AS avoids the use of unstable routes.**

> "Thus, an
>         AS SHOULD avoid using unstable routes," — §9.3, `rfc4271.txt:4963-4964`

- Strength: should. Class: end-to-end.
- Check idea: Make a route flap many times. Observe that the speaker does not use the route while it is unstable.

### RFC4271-SELC-3

**An AS does not make rapid, spontaneous changes to its choice of route.**

> "and it SHOULD NOT make
>         rapid, spontaneous changes to its choice of route." — §9.3, `rfc4271.txt:4964-4965`

- Strength: should not. Class: end-to-end.
- Check idea: Change the input of the selection in quick steps. Observe that the speaker does not switch its selected route at the same rate.

## ORIGR: Originating BGP routes

### RFC4271-ORIGR-1

**A BGP speaker may inject routes learned by other means into BGP.**

> "A BGP speaker may originate BGP routes by injecting routing
>    information acquired by some other means (e.g., via an IGP) into BGP." — §9.4, `rfc4271.txt:4973-4974`

- Strength: may. Class: end-to-end.
- Check idea: Give the speaker a route from an IGP and the configuration to originate it. Observe an UPDATE message that carries the route.

### RFC4271-ORIGR-2

**A speaker that originates a route assigns its degree of preference by the Decision Process.**

> "A BGP speaker that originates BGP routes assigns the degree of
>    preference (e.g., according to local configuration) to these routes
>    by passing them through the Decision Process (see Section 9.1)." — §9.4, `rfc4271.txt:4975-4977`

- Strength: description. Class: end-to-end.
- Check idea: Originate a route that the speaker also learns from a peer. Set the local degree of preference higher. Observe that the speaker selects the originated route.

### RFC4271-ORIGR-3

**A speaker may distribute originated routes to other BGP speakers in the local AS.**

> "These routes MAY also be distributed to other BGP speakers within the
>    local AS as part of the update process (see Section 9.2)." — §9.4, `rfc4271.txt:4978-4979`

- Strength: may. Class: wire.
- Check idea: Originate a route with an internal peer. Observe whether an UPDATE message with the route goes to the internal peer.

### RFC4271-ORIGR-4

**Configuration controls whether the speaker distributes non-BGP routes within the AS by BGP.**

> "The
>    decision of whether to distribute non-BGP acquired routes within an
>    AS via BGP depends on the environment within the AS (e.g., type of
>    IGP) and SHOULD be controlled via configuration." — §9.4, `rfc4271.txt:4979-4982`

- Strength: should. Class: end-to-end.
- Check idea: Give the speaker a non-BGP route and switch the configuration on and off. Observe that the UPDATE messages to internal peers follow the configuration.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 and §2 (the introduction, the terms and the acknowledgements), §4.5 (the NOTIFICATION message, level 3), §5.1.4 and §5.1.7 (MULTI_EXIT_DISC and AGGREGATOR, optional attributes of level 5), §6.1 to §6.7 (error handling, level 3), §7 (version negotiation, level 3), §9.2.1 (the timers of the Update-Send Process, level 4), §9.2.2.2 (aggregation, level 5), §10 (the timers, level 4), §11 to §13 (IANA, security and references), and the appendices.

**Parts of the in-scope sections that state no behavior of a speaker**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc4271.txt:357`, `478`, `531`, `623`, `679`, `777`, `1153`: section headings.
- `rfc4271.txt:359-363`, `367-371`: introduction to BGP and what the AS graph is for; explanation.
- `rfc4271.txt:406`, `410-411`, `427`: the CIDR lead-in, the aggregation remark and the TCP rationale; explanation.
- `rfc4271.txt:379-380`: the term "IP address" means IPv4 in this document; a definition with no behavior.
- `rfc4271.txt:382-404`: explanation of destination-based forwarding and the policies that BGP cannot support; no rule on a speaker.
- `rfc4271.txt:413-424`: definition of the term Autonomous System; no behavior.
- `rfc4271.txt:428-431`: the assumption that TCP does a graceful close; rationale.
- `rfc4271.txt:461-463`: definitions of external peer, internal peer, IBGP and EBGP.
- `rfc4271.txt:473-476`: the statement that extensions document their own behavior; explanation.
- `rfc4271.txt:533-534`, `554-569`: the list of RIB parts and its summary; restate the RIB entries of this area.
- `rfc4271.txt:578-582`: description of what the Routing Table accumulates; definition.
- `rfc4271.txt:590-592`: heading text of section 4; no rule.
- `rfc4271.txt:627`, `629-641`, `759-763`, `970`, `991`, `993`: lead-ins, header and parameter figures, and table captions; not entries.
- `rfc4271.txt:643`, `648`, `660`, `706`, `711`, `716`, `739`, `747`, `753`, `814`, `825`, `849`, `856`, `863`, `874`, `1071`, `1099`, `1106`: field labels; the text under each label is in an entry.
- `rfc4271.txt:909`, `927-928`: pointers to section 5 for transitive attributes and attribute codes; the rules are in other drafts.
- `rfc4271.txt:670`: pointer to RFC 2918 for one more type code; defined outside this document.
- `rfc4271.txt:685-704`: lead-in and figure of the OPEN fields; the fields are in the entries from the text that describes them.
- `rfc4271.txt:772`: pointer to RFC 3392 for the Capabilities Optional Parameter; defined outside this document.
- `rfc4271.txt:781-792`: the use of UPDATE content to build an AS graph and detect loops; explanation.
- `rfc4271.txt:802-812`, `832-847`, `886-890`, `1091-1097`: figures of the UPDATE layout, of prefix tuples and of the Attribute Type; not entries.
- `rfc4271.txt:981`, `1015`, `1024`, `1034`, `1043`, `1050`, `1061`: pointers to usage in section 5; the rules are in other drafts.
- `rfc4271.txt:1081-1086`: explanation of the number 23 in the NLRI length formula.
- `rfc4271.txt:1170`: heading of the next section.
- `rfc4271.txt:1277-1286`: heading and the list of the four attribute categories. A definition with no behavior.
- `rfc4271.txt:1303-1305` (second sentence): "It is not required or expected that all BGP implementations support all optional attributes." States no rule.
- `rfc4271.txt:1324-1327` (documentation sentence): "The documentation of each new non-transitive optional attribute will be expected to include such rules." Addresses authors of specifications, not a speaker.
- `rfc4271.txt:1357`: header row of the attribute table.
- `rfc4271.txt:1366-1369`: heading and introduction of §5.1.
- `rfc4271.txt:1371-1373`, `1377`, `1444`, `1588`, `1606`: section headings.
- `rfc4271.txt:1384-1387`: lead-in sentence of the AS_PATH modification rules. The rules are in the entries ASPATH-3 and ASPATH-4.
- `rfc4271.txt:1425`, `1449`: lead-in sentences of lists. Their rules are in entries.
- `rfc4271.txt:1526-1527`: "Normally, the NEXT_HOP attribute is chosen such that the shortest available path will be taken." An aim with no checkable rule.
- `rfc4271.txt:1610-1615` (second sentence, `1613-1615`): "In many cases, the network administrator can determine if the aggregate can safely be advertised without the AS_SET." Explanation.
- `rfc4271.txt:1937-1939`: heading and the first clause of §6.8 (the cause of the collision), covered by COLL-2.
- 2023-2024, 2098-2101, 2337-2338, 2533-2534, 2601-2602, 2695-2696, 2821-2824, 2863-2864, 2877-2878, 2885-2886, 2923-2924, 2931-2932: section headings with no text of their own.
- 2030-2035: an outline of the two parts of the section (events, FSM description).
- 2093-2096: pointers to Section 8.1.1 and Section 8.2.1.3.
- 2107-2108: the sentence that introduces the list of linkages.
- 2110-2116, 2210-2213, 2230-2234, 2266-2272: group headings that list the attribute names; each attribute has its own entry.
- 2117-2118: the option name.
- 2155-2162: the example of DampPeerOscillations logic.
- 2224-2227: the note on the security implications of AcceptConnectionsUnconfiguredPeers.
- 2339-2349: the explanation of administrative events and the example of Event 5.
- 2516-2518: the example of an automatic stop.
- 2828-2833: the definitions of the terms outgoing and incoming connection.
- 2865-2868, first two sentences: background on the terms active and passive.
- 2933-2937: the statement that BGP initialization and resource deletion depend on the policy part of an implementation and are outside the FSM.
- 2939-2942: section title and the "Idle state:" label.
- 2967-2974, 3022-3030, 3079-3086, 3134-3142, 3191-3198, 3245-3254, 3301-3310, 3359-3366, 3412-3422, 3469-3478: page footers, form feeds and page headers.
- 3010-3011: the "Connect State:" label.
- 3255-3256: the "Active State:" label.
- `rfc4271.txt:3495` and `rfc4271.txt:3708` and `rfc4271.txt:3932`: the state names "OpenSent:", "OpenConfirm State:" and "Established State:" are headings.
- Page-break lines (the "Rekhter, et al." footer, the form feed and the "RFC 4271 BGP-4 January 2006" header) inside the range, and blank lines: no text.
- 4202-4206, 4256-4260, 4312-4316, 4368-4372, 4424-4428, 4480-4484, 4536-4540, 4592-4596, 4648-4652, 4704-4708, 4816-4820, 4984-4988: page footers, form feeds and headers.
- 4162, 4207, 4269, 4301, 4386, 4441, 4571, 4615, 4672, 4767, 4773, 4950, 4971: section titles.
- 4275: the typographic fault "process,f" is quoted as is in DEC-13.
- 4298-4299: "The exact nature of this policy information ... is a local matter": states no rule.
- 4333-4335: operation of a speaker that accepts routes with its own AS number is outside the scope of the document.
- 4337-4339: statement of a goal ("It is critical that BGP speakers within an AS do not make conflicting decisions"): no checkable action.
- 4407-4412: explanation of how BGP routes resolve and which routes name interfaces.
- 4431-4435: rationale of the resolvability check.
- 4443-4445: explanation that several routes of equal preference may exist.
- 4450-4454: assumption of the tie-breaking procedure.
- 4462-4464: note that the pseudo-code is for clarity.
- 4494: introduction to the pseudo-code (the pseudo-code is in DEC-48).
- 4501: first words of the definition of MED(n) (the zero default is in DEC-47).
- 4506-4507: first words of the definition of neighborAS(n) (the rest is in DEC-49).
- 4530-4533: statement that a practice causes route loops (rationale).
- 4554-4555: introduction to the pseudo-code of step e).
- 4561-4563: definition of the helper function cost(n).
- 4608-4610: policy that adds routes to an Adj-RIB-Out without forwarding table entries is outside the scope.
- 4617-4626: definition of NLRI overlap, and of more and less specific routes.
- 4628-4641: explanation of the precedence relationship and of the overlap.
- 4661-4665 (from "This attribute"), 4668-4670: informational remarks on ATOMIC_AGGREGATE and on forwarding along an aggregate.
- 4769-4777: introduction to efficient organization, and the remark that reduction can reduce the granularity of policy.
- 4800-4810: explanation of the effects of AS_SETs.
- 4952-4955: introduction ("additional rules ... are outside the scope").
- 4959-4960: rationale (a routing loop could result).
- 4965-4969: remarks on the terms "unstable" and "rapid" and on penalties.
