# RFC 4760 (Multiprotocol Extensions for BGP-4) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC4760-*` · **Stands on:** [bgp/standards.md](../../protocol/bgp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 4760, of January 2007, Draft Standard: the extensions that let BGP-4 carry the routes of other address families. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc4760.txt`](../../../../../../standards/RFC/rfc4760.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc4760.txt>.

The family of documents and the in-scope set are in [`bgp/standards.md`](../../protocol/bgp/standards.md). The features these statements build are in [`bgp/features.md`](../../protocol/bgp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`bgp/coverage.md`](../../model/bgp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc4760.txt:690-693` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: the whole document. One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC4760-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure, and an event paragraph of a state of the Finite State Machine, is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of a message on the TCP connection, the presence, absence or order of a message, or a connection that opens or closes), `end-to-end` (what a speaker accepts, installs, selects or ignores, seen in what it advertises afterwards or in its routing table), `error-signal` (a NOTIFICATION message, or a connection that a speaker closes because of an error), `internal` (state inside a speaker: a state of the Finite State Machine, a timer, a counter, a RIB, a session attribute), `encoding` (the exact bit layout, sizes, byte order).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC4760-MPINTRO-1](#rfc4760-mpintro-1) | A BGP speaker that supports the multiprotocol capabilities has an IPv4 address. |
| [RFC4760-MPINTRO-2](#rfc4760-mpintro-2) | A Network Layer protocol is identified by the Address Family and the Subsequent Address Family. |
| [RFC4760-MPINTRO-3](#rfc4760-mpintro-3) | The speaker carries reachable destinations and their next hop in MP_REACH_NLRI. |
| [RFC4760-MPINTRO-4](#rfc4760-mpintro-4) | The speaker carries unreachable destinations in MP_UNREACH_NLRI. |
| [RFC4760-MPINTRO-5](#rfc4760-mpintro-5) | MP_REACH_NLRI and MP_UNREACH_NLRI are optional and non-transitive attributes. |
| [RFC4760-MPINTRO-6](#rfc4760-mpintro-6) | A speaker without multiprotocol support ignores both attributes and does not pass them on. |
| [RFC4760-MPREACH-1](#rfc4760-mpreach-1) | The type code of MP_REACH_NLRI is 14. |
| [RFC4760-MPREACH-2](#rfc4760-mpreach-2) | MP_REACH_NLRI is an optional non-transitive attribute. |
| [RFC4760-MPREACH-3](#rfc4760-mpreach-3) | MP_REACH_NLRI advertises a feasible route to a peer. |
| [RFC4760-MPREACH-4](#rfc4760-mpreach-4) | MP_REACH_NLRI gives the Network Layer address of the router to use as next hop. |
| [RFC4760-MPREACH-5](#rfc4760-mpreach-5) | The attribute holds six fields in this order, with the given widths: AFI 2 octets, SAFI 1, next hop length 1, next hop variable, Reserved 1, NLRI variable. |
| [RFC4760-MPREACH-6](#rfc4760-mpreach-6) | The AFI and SAFI together identify the protocol of the next hop, its encoding and the NLRI semantics. |
| [RFC4760-MPREACH-7](#rfc4760-mpreach-7) | The next hop encoding must show its Network Layer protocol when it can come from more than one protocol. |
| [RFC4760-MPREACH-8](#rfc4760-mpreach-8) | The AFI values come from the IANA Address Family Numbers registry. |
| [RFC4760-MPREACH-9](#rfc4760-mpreach-9) | The SAFI and the AFI together identify the next hop protocol, its encoding and the NLRI semantics. |
| [RFC4760-MPREACH-10](#rfc4760-mpreach-10) | The next hop encoding must show its Network Layer protocol when it can come from more than one protocol (SAFI field text). |
| [RFC4760-MPREACH-11](#rfc4760-mpreach-11) | The Length of Next Hop Network Address field is one octet and gives the next hop length in octets. |
| [RFC4760-MPREACH-12](#rfc4760-mpreach-12) | The Network Address of Next Hop field holds the address of the next router, in the protocol of the AFI and SAFI. |
| [RFC4760-MPREACH-13](#rfc4760-mpreach-13) | The sender sets the Reserved field to 0. |
| [RFC4760-MPREACH-14](#rfc4760-mpreach-14) | The receiver ignores the Reserved field. |
| [RFC4760-MPREACH-15](#rfc4760-mpreach-15) | The NLRI field lists the feasible routes, with semantics from the AFI and SAFI. |
| [RFC4760-MPREACH-16](#rfc4760-mpreach-16) | For the SAFI values of this document, each NLRI uses the NLRI encoding of the document. |
| [RFC4760-MPREACH-17](#rfc4760-mpreach-17) | The next hop in MP_REACH_NLRI is the address that the receiver uses as next hop. |
| [RFC4760-MPREACH-18](#rfc4760-mpreach-18) | The rules for the next hop are the rules of the NEXT_HOP attribute. |
| [RFC4760-MPREACH-19](#rfc4760-mpreach-19) | An UPDATE message with MP_REACH_NLRI carries ORIGIN and AS_PATH, for external and internal peers. |
| [RFC4760-MPREACH-20](#rfc4760-mpreach-20) | In an internal exchange, such an UPDATE message also carries LOCAL_PREF. |
| [RFC4760-MPREACH-21](#rfc4760-mpreach-21) | An UPDATE message with only MP_REACH_NLRI as NLRI does not carry NEXT_HOP. |
| [RFC4760-MPREACH-22](#rfc4760-mpreach-22) | The receiver ignores NEXT_HOP in such a message. |
| [RFC4760-MPREACH-23](#rfc4760-mpreach-23) | An UPDATE message does not repeat a prefix of the same AFI and SAFI in more than one of four fields. |
| [RFC4760-MPREACH-24](#rfc4760-mpreach-24) | The processing of an UPDATE message with a repeated prefix is undefined. |
| [RFC4760-MPUNR-1](#rfc4760-mpunr-1) | The type code of MP_UNREACH_NLRI is 15. |
| [RFC4760-MPUNR-2](#rfc4760-mpunr-2) | MP_UNREACH_NLRI is optional and non-transitive and withdraws routes. |
| [RFC4760-MPUNR-3](#rfc4760-mpunr-3) | The attribute holds three fields in this order: AFI 2 octets, SAFI 1 octet, Withdrawn Routes variable. |
| [RFC4760-MPUNR-4](#rfc4760-mpunr-4) | The AFI and SAFI together identify the protocol and the NLRI semantics. |
| [RFC4760-MPUNR-5](#rfc4760-mpunr-5) | The next hop encoding must show its Network Layer protocol when it can come from more than one protocol (AFI field text). |
| [RFC4760-MPUNR-6](#rfc4760-mpunr-6) | The AFI values come from the IANA Address Family Numbers registry. |
| [RFC4760-MPUNR-7](#rfc4760-mpunr-7) | The SAFI and the AFI together identify the protocol and the NLRI semantics. |
| [RFC4760-MPUNR-8](#rfc4760-mpunr-8) | The next hop encoding must show its Network Layer protocol when it can come from more than one protocol (SAFI field text). |
| [RFC4760-MPUNR-9](#rfc4760-mpunr-9) | The Withdrawn Routes field lists the NLRI of the routes withdrawn from service. |
| [RFC4760-MPUNR-10](#rfc4760-mpunr-10) | For the SAFI values of this document, each withdrawn NLRI uses the NLRI encoding of the document. |
| [RFC4760-MPUNR-11](#rfc4760-mpunr-11) | An UPDATE message with MP_UNREACH_NLRI need not carry other path attributes. |
| [RFC4760-NLRI-1](#rfc4760-nlri-1) | NLRI is encoded as one or more tuples of length and prefix. |
| [RFC4760-NLRI-2](#rfc4760-nlri-2) | The Length field is one octet. |
| [RFC4760-NLRI-3](#rfc4760-nlri-3) | The Length field gives the prefix length in bits. |
| [RFC4760-NLRI-4](#rfc4760-nlri-4) | A length of zero is a prefix that matches all addresses and has zero octets. |
| [RFC4760-NLRI-5](#rfc4760-nlri-5) | The Prefix field holds the prefix and trailing bits up to an octet boundary. |
| [RFC4760-NLRI-6](#rfc4760-nlri-6) | The value of the trailing bits is irrelevant. |
| [RFC4760-SAFI-1](#rfc4760-safi-1) | The document defines the SAFI values for MP_REACH_NLRI and MP_UNREACH_NLRI. |
| [RFC4760-SAFI-2](#rfc4760-safi-2) | SAFI 1 is NLRI for unicast forwarding. |
| [RFC4760-SAFI-3](#rfc4760-safi-3) | SAFI 2 is NLRI for multicast forwarding. |
| [RFC4760-SAFI-4](#rfc4760-safi-4) | An implementation supports all, some or none of these SAFI values. |
| [RFC4760-MPERR-1](#rfc4760-mperr-1) | On an incorrect MP_REACH_NLRI or MP_UNREACH_NLRI, the speaker deletes all routes of that AFI and SAFI from that neighbor. |
| [RFC4760-MPERR-2](#rfc4760-mperr-2) | For the rest of the session, the speaker ignores later routes of that AFI and SAFI. |
| [RFC4760-MPERR-3](#rfc4760-mperr-3) | The speaker may end the BGP session after such an UPDATE message. |
| [RFC4760-MPERR-4](#rfc4760-mperr-4) | If the speaker ends the session, it sends a NOTIFICATION message with UPDATE Message Error and Optional Attribute Error. |
| [RFC4760-MPCAP-1](#rfc4760-mpcap-1) | A speaker that uses multiprotocol extensions uses capability advertisement to learn if it can use them with a peer. |
| [RFC4760-MPCAP-2](#rfc4760-mpcap-2) | The Capability Code of the multiprotocol capability is 1. |
| [RFC4760-MPCAP-3](#rfc4760-mpcap-3) | The Capability Length is 4. |
| [RFC4760-MPCAP-4](#rfc4760-mpcap-4) | The Capability Value has an AFI of 2 octets, a Reserved octet and a SAFI octet. |
| [RFC4760-MPCAP-5](#rfc4760-mpcap-5) | The AFI field is 16 bits, encoded as in the multiprotocol attributes. |
| [RFC4760-MPCAP-6](#rfc4760-mpcap-6) | The sender sets the Reserved field to 0 and the receiver ignores it. |
| [RFC4760-MPCAP-7](#rfc4760-mpcap-7) | The SAFI field is 8 bits, encoded as in the multiprotocol attributes. |
| [RFC4760-MPCAP-8](#rfc4760-mpcap-8) | A speaker with several AFI and SAFI tuples sends several Capabilities. |
| [RFC4760-MPCAP-9](#rfc4760-mpcap-9) | Both speakers advertise an AFI and SAFI to exchange routes both ways for it. |

## MPINTRO: Introduction

### RFC4760-MPINTRO-1

**A BGP speaker that supports the multiprotocol capabilities has an IPv4 address.**

> "NLRI (expressed as IPv4 address prefixes).  This document assumes
> that any BGP speaker (including the one that supports multiprotocol
> capabilities defined in this document) has to have an IPv4 address
> (which will be used, among other things, in the AGGREGATOR
> attribute).  Therefore, to enable BGP-4 to support routing for" — §1, `rfc4760.txt:68-72`

- Strength: description. Class: internal.
- Check idea: Configure a BGP speaker with multiprotocol capabilities. Observe that it has an IPv4 address and uses it in the AGGREGATOR attribute.

### RFC4760-MPINTRO-2

**A Network Layer protocol is identified by the Address Family and the Subsequent Address Family.**

> "associate a particular Network Layer protocol with NLRI.  To identify
> individual Network Layer protocols associated with the next hop
> information and semantics of NLRI, this document uses a combination
> of Address Family, as defined in [IANA-AF], and Subsequent Address
> Family (as described in this document)." — §1, `rfc4760.txt:76-80`

- Strength: description. Class: encoding.
- Check idea: Send an UPDATE message with NLRI. Observe that the AFI and SAFI fields name the Network Layer protocol of the next hop and of the NLRI.

### RFC4760-MPINTRO-3

**The speaker carries reachable destinations and their next hop in MP_REACH_NLRI.**

> "The first one (MP_REACH_NLRI) is used to carry the set of reachable
> destinations together with the next hop information to be used for
> forwarding to these destinations.  The second one (MP_UNREACH_NLRI)" — §1, `rfc4760.txt:97-99`

- Strength: description. Class: wire.
- Check idea: Advertise a reachable destination of a non-IPv4 protocol. Observe that one MP_REACH_NLRI attribute holds the destination and the next hop.

### RFC4760-MPINTRO-4

**The speaker carries unreachable destinations in MP_UNREACH_NLRI.**

> "forwarding to these destinations.  The second one (MP_UNREACH_NLRI)
> is used to carry the set of unreachable destinations.  Both of these" — §1, `rfc4760.txt:99-100`

- Strength: description. Class: wire.
- Check idea: Withdraw a destination of a non-IPv4 protocol. Observe that an MP_UNREACH_NLRI attribute holds the withdrawn destination.

### RFC4760-MPINTRO-5

**MP_REACH_NLRI and MP_UNREACH_NLRI are optional and non-transitive attributes.**

> "is used to carry the set of unreachable destinations.  Both of these
> attributes are optional and non-transitive.  This way, a BGP speaker" — §1, `rfc4760.txt:100-101`

- Strength: description. Class: encoding.
- Check idea: Capture an UPDATE message with either attribute. Observe that the Optional bit is 1 and the Transitive bit is 0.

### RFC4760-MPINTRO-6

**A speaker without multiprotocol support ignores both attributes and does not pass them on.**

> "attributes are optional and non-transitive.  This way, a BGP speaker
> that doesn't support the multiprotocol capabilities will just ignore
> the information carried in these attributes and will not pass it to
> other BGP speakers." — §1, `rfc4760.txt:101-104`

- Strength: description. Class: end-to-end.
- Check idea: Send an UPDATE message with MP_REACH_NLRI to a speaker that has no multiprotocol support. Observe that the speaker ignores it and does not send the attribute to its other peers.

## MPREACH: MP_REACH_NLRI

### RFC4760-MPREACH-1

**The type code of MP_REACH_NLRI is 14.**

> "3.  Multiprotocol Reachable NLRI - MP_REACH_NLRI (Type Code 14):" — §3, `rfc4760.txt:119`

- Strength: description. Class: encoding.
- Check idea: Capture an UPDATE message with MP_REACH_NLRI. Observe that the Attribute Type Code is 14.

### RFC4760-MPREACH-2

**MP_REACH_NLRI is an optional non-transitive attribute.**

> "This is an optional non-transitive attribute that can be used for the
> following purposes:" — §3, `rfc4760.txt:121-122`

- Strength: description. Class: encoding.
- Check idea: Capture the attribute. Observe that the Optional bit is 1 and the Transitive bit is 0.

### RFC4760-MPREACH-3

**MP_REACH_NLRI advertises a feasible route to a peer.**

> "(a) to advertise a feasible route to a peer" — §3, `rfc4760.txt:124`

- Strength: description. Class: wire.
- Check idea: Make a route feasible for a non-IPv4 protocol. Observe that the speaker advertises it in an MP_REACH_NLRI attribute.

### RFC4760-MPREACH-4

**MP_REACH_NLRI gives the Network Layer address of the router to use as next hop.**

> "(b) to permit a router to advertise the Network Layer address of the
> router that should be used as the next hop to the destinations
> listed in the Network Layer Reachability Information field of the
> MP_NLRI attribute." — §3, `rfc4760.txt:126-129`

- Strength: description. Class: wire.
- Check idea: Advertise a route in MP_REACH_NLRI. Observe that the attribute holds the next hop address for the destinations in its NLRI field.

### RFC4760-MPREACH-5

**The attribute holds six fields in this order, with the given widths: AFI 2 octets, SAFI 1, next hop length 1, next hop variable, Reserved 1, NLRI variable.**

> "| Address Family Identifier (2 octets)                    |" — §3, `rfc4760.txt:134` and
> "| Subsequent Address Family Identifier (1 octet)          |" — §3, `rfc4760.txt:136` and
> "| Length of Next Hop Network Address (1 octet)            |" — §3, `rfc4760.txt:138` and
> "| Network Address of Next Hop (variable)                  |" — §3, `rfc4760.txt:140` and
> "| Reserved (1 octet)                                      |" — §3, `rfc4760.txt:142` and
> "| Network Layer Reachability Information (variable)       |" — §3, `rfc4760.txt:144`

- Strength: description. Class: encoding.
- Check idea: Capture an MP_REACH_NLRI attribute. Check the order of the fields and the width of each fixed field.

### RFC4760-MPREACH-6

**The AFI and SAFI together identify the protocol of the next hop, its encoding and the NLRI semantics.**

> "This field in combination with the Subsequent Address Family
> Identifier field identifies the set of Network Layer protocols
> to which the address carried in the Next Hop field must belong,
> the way in which the address of the next hop is encoded, and
> the semantics of the Network Layer Reachability Information
> that follows.  If the Next Hop is allowed to be from more than" — §3, `rfc4760.txt:151-156`

- Strength: description. Class: encoding.
- Check idea: Send MP_REACH_NLRI with a known AFI and SAFI. Observe that the next hop and the NLRI use the encoding of that pair.

### RFC4760-MPREACH-7

**The next hop encoding must show its Network Layer protocol when it can come from more than one protocol.**

> "that follows.  If the Next Hop is allowed to be from more than
> one Network Layer protocol, the encoding of the Next Hop MUST
> provide a way to determine its Network Layer protocol." — §3, `rfc4760.txt:156-158`

- Strength: must. Class: encoding.
- Check idea: Use an AFI and SAFI whose next hop may be of several protocols. Observe that the next hop encoding allows the receiver to tell the protocol.

### RFC4760-MPREACH-8

**The AFI values come from the IANA Address Family Numbers registry.**

> "Presently defined values for the Address Family Identifier
> field are specified in the IANA's Address Family Numbers
> registry [IANA-AF]." — §3, `rfc4760.txt:160-162`

- Strength: description. Class: encoding.
- Check idea: Capture the attribute for IPv6. Observe that the AFI is the IANA value, 2.

### RFC4760-MPREACH-9

**The SAFI and the AFI together identify the next hop protocol, its encoding and the NLRI semantics.**

> "This field in combination with the Address Family Identifier
> field identifies the set of Network Layer protocols to which
> the address carried in the Next Hop must belong, the way in
> which the address of the next hop is encoded, and the semantics
> of the Network Layer Reachability Information that follows.  If" — §3, `rfc4760.txt:177-181`

- Strength: description. Class: encoding.
- Check idea: Send MP_REACH_NLRI with SAFI 1 or 2. Observe that the NLRI semantics follow the pair.

### RFC4760-MPREACH-10

**The next hop encoding must show its Network Layer protocol when it can come from more than one protocol (SAFI field text).**

> "of the Network Layer Reachability Information that follows.  If
> the Next Hop is allowed to be from more than one Network Layer
> protocol, the encoding of the Next Hop MUST provide a way to
> determine its Network Layer protocol." — §3, `rfc4760.txt:181-184`

- Strength: must. Class: encoding.
- Check idea: Use an AFI and SAFI whose next hop may be of several protocols. Observe that the receiver can tell the protocol from the next hop.

### RFC4760-MPREACH-11

**The Length of Next Hop Network Address field is one octet and gives the next hop length in octets.**

> "A 1-octet field whose value expresses the length of the
> "Network Address of Next Hop" field, measured in octets." — §3, `rfc4760.txt:188-189`

- Strength: description. Class: encoding.
- Check idea: Capture the attribute. Observe that this field equals the number of octets of the Network Address of Next Hop field.

### RFC4760-MPREACH-12

**The Network Address of Next Hop field holds the address of the next router, in the protocol of the AFI and SAFI.**

> "A variable-length field that contains the Network Address of
> the next router on the path to the destination system.  The
> Network Layer protocol associated with the Network Address of
> the Next Hop is identified by a combination of <AFI, SAFI>
> carried in the attribute." — §3, `rfc4760.txt:193-197`

- Strength: description. Class: encoding.
- Check idea: Capture the attribute. Observe that the next hop address is of the protocol that the pair AFI and SAFI names.

### RFC4760-MPREACH-13

**The sender sets the Reserved field to 0.**

> "A 1 octet field that MUST be set to 0, and SHOULD be ignored" — §3, `rfc4760.txt:201`

- Strength: must. Class: encoding.
- Check idea: Capture the attribute. Observe that the Reserved octet is 0.

### RFC4760-MPREACH-14

**The receiver ignores the Reserved field.**

> "A 1 octet field that MUST be set to 0, and SHOULD be ignored" — §3, `rfc4760.txt:201`

- Strength: should. Class: end-to-end.
- Check idea: Send the attribute with a non-zero Reserved octet. Observe that the speaker processes the attribute as if the octet were 0.

### RFC4760-MPREACH-15

**The NLRI field lists the feasible routes, with semantics from the AFI and SAFI.**

> "A variable length field that lists NLRI for the feasible routes
> that are being advertised in this attribute.  The semantics of
> NLRI is identified by a combination of <AFI, SAFI> carried in
> the attribute." — §3, `rfc4760.txt:206-209`

- Strength: description. Class: encoding.
- Check idea: Advertise two routes in one attribute. Observe that the NLRI field lists both.

### RFC4760-MPREACH-16

**For the SAFI values of this document, each NLRI uses the NLRI encoding of the document.**

> "When the Subsequent Address Family Identifier field is set to
> one of the values defined in this document, each NLRI is
> encoded as specified in the "NLRI encoding" section of this
> document." — §3, `rfc4760.txt:211-214`

- Strength: description. Class: encoding.
- Check idea: Advertise a route with SAFI 1. Observe that the NLRI is a length octet and a prefix.

### RFC4760-MPREACH-17

**The next hop in MP_REACH_NLRI is the address that the receiver uses as next hop.**

> "The next hop information carried in the MP_REACH_NLRI path attribute
> defines the Network Layer address of the router that SHOULD be used
> as the next hop to the destinations listed in the MP_NLRI attribute
> in the UPDATE message." — §3, `rfc4760.txt:216-219`

- Strength: should. Class: end-to-end.
- Check idea: Receive MP_REACH_NLRI with a next hop. Observe that the speaker uses this address as the next hop of the routes.

### RFC4760-MPREACH-18

**The rules for the next hop are the rules of the NEXT_HOP attribute.**

> "The rules for the next hop information are the same as the rules for
> the information carried in the NEXT_HOP BGP attribute (see Section
> 5.1.3 of [BGP-4])." — §3, `rfc4760.txt:231-233`

- Strength: description. Class: end-to-end.
- Check idea: Compare the next hop handling of MP_REACH_NLRI with that of NEXT_HOP for an IPv4 route. Observe the same rules.

### RFC4760-MPREACH-19

**An UPDATE message with MP_REACH_NLRI carries ORIGIN and AS_PATH, for external and internal peers.**

> "An UPDATE message that carries the MP_REACH_NLRI MUST also carry the
> ORIGIN and the AS_PATH attributes (both in EBGP and in IBGP
> exchanges).  Moreover, in IBGP exchanges such a message MUST also" — §3, `rfc4760.txt:235-237`

- Strength: must. Class: wire.
- Check idea: Capture an UPDATE message with MP_REACH_NLRI to an external and to an internal peer. Observe ORIGIN and AS_PATH in both.

### RFC4760-MPREACH-20

**In an internal exchange, such an UPDATE message also carries LOCAL_PREF.**

> "exchanges).  Moreover, in IBGP exchanges such a message MUST also
> carry the LOCAL_PREF attribute." — §3, `rfc4760.txt:237-238`

- Strength: must. Class: wire.
- Check idea: Capture the UPDATE message to an internal peer. Observe the LOCAL_PREF attribute.

### RFC4760-MPREACH-21

**An UPDATE message with only MP_REACH_NLRI as NLRI does not carry NEXT_HOP.**

> "An UPDATE message that carries no NLRI, other than the one encoded in
> the MP_REACH_NLRI attribute, SHOULD NOT carry the NEXT_HOP attribute." — §3, `rfc4760.txt:240-241`

- Strength: should not. Class: wire.
- Check idea: Advertise only a non-IPv4 route. Observe that the UPDATE message has no NEXT_HOP attribute.

### RFC4760-MPREACH-22

**The receiver ignores NEXT_HOP in such a message.**

> "If such a message contains the NEXT_HOP attribute, the BGP speaker
> that receives the message SHOULD ignore this attribute." — §3, `rfc4760.txt:242-243`

- Strength: should. Class: end-to-end.
- Check idea: Send such an UPDATE message with a NEXT_HOP attribute. Observe that the speaker ignores NEXT_HOP and uses the MP_REACH_NLRI next hop.

### RFC4760-MPREACH-23

**An UPDATE message does not repeat a prefix of the same AFI and SAFI in more than one of four fields.**

> "An UPDATE message SHOULD NOT include the same address prefix (of the
> same <AFI, SAFI>) in more than one of the following fields: WITHDRAWN
> ROUTES field, Network Reachability Information fields, MP_REACH_NLRI
> field, and MP_UNREACH_NLRI field.  The processing of an UPDATE" — §3, `rfc4760.txt:245-248`

- Strength: should not. Class: wire.
- Check idea: Advertise and withdraw routes in one UPDATE message. Observe that no prefix of one AFI and SAFI is in two of the four fields.

### RFC4760-MPREACH-24

**The processing of an UPDATE message with a repeated prefix is undefined.**

> "field, and MP_UNREACH_NLRI field.  The processing of an UPDATE
> message in this form is undefined." — §3, `rfc4760.txt:248-249`

- Strength: description. Class: end-to-end.
- Check idea: No check is possible, because the behavior is undefined. Observe that the speaker does not fail the session on a repeated prefix.

## MPUNR: MP_UNREACH_NLRI

### RFC4760-MPUNR-1

**The type code of MP_UNREACH_NLRI is 15.**

> "4.  Multiprotocol Unreachable NLRI - MP_UNREACH_NLRI (Type Code 15):" — §4, `rfc4760.txt:251`

- Strength: description. Class: encoding.
- Check idea: Capture an UPDATE message with MP_UNREACH_NLRI. Observe that the Attribute Type Code is 15.

### RFC4760-MPUNR-2

**MP_UNREACH_NLRI is optional and non-transitive and withdraws routes.**

> "This is an optional non-transitive attribute that can be used for the
> purpose of withdrawing multiple unfeasible routes from service." — §4, `rfc4760.txt:253-254`

- Strength: description. Class: encoding.
- Check idea: Capture the attribute. Observe that the Optional bit is 1 and the Transitive bit is 0, and that it holds withdrawn routes.

### RFC4760-MPUNR-3

**The attribute holds three fields in this order: AFI 2 octets, SAFI 1 octet, Withdrawn Routes variable.**

> "| Address Family Identifier (2 octets)                    |" — §4, `rfc4760.txt:259` and
> "| Subsequent Address Family Identifier (1 octet)          |" — §4, `rfc4760.txt:261` and
> "| Withdrawn Routes (variable)                             |" — §4, `rfc4760.txt:263`

- Strength: description. Class: encoding.
- Check idea: Capture the attribute. Check the order of the fields and the width of the fixed fields.

### RFC4760-MPUNR-4

**The AFI and SAFI together identify the protocol and the NLRI semantics.**

> "This field in combination with the Subsequent Address Family
> Identifier field identifies the set of Network Layer protocols
> to which the address carried in the Next Hop field must belong,
> the way in which the address of the next hop is encoded, and
> the semantics of the Network Layer Reachability Information
> that follows.  If the Next Hop is allowed to be from more than" — §4, `rfc4760.txt:270-275`

- Strength: description. Class: encoding.
- Check idea: Withdraw an IPv6 route. Observe the AFI and SAFI of that route.

### RFC4760-MPUNR-5

**The next hop encoding must show its Network Layer protocol when it can come from more than one protocol (AFI field text).**

> "that follows.  If the Next Hop is allowed to be from more than
> one Network Layer protocol, the encoding of the Next Hop MUST
> provide a way to determine its Network Layer protocol." — §4, `rfc4760.txt:275-277`

- Strength: must. Class: encoding.
- Check idea: Check the AFI field text for MP_UNREACH_NLRI. The text repeats the rule of MP_REACH_NLRI for the next hop encoding.

### RFC4760-MPUNR-6

**The AFI values come from the IANA Address Family Numbers registry.**

> "Presently defined values for the Address Family Identifier
> field are specified in the IANA's Address Family Numbers
> registry [IANA-AF]." — §4, `rfc4760.txt:287-289`

- Strength: description. Class: encoding.
- Check idea: Capture the attribute for IPv6. Observe that the AFI is the IANA value, 2.

### RFC4760-MPUNR-7

**The SAFI and the AFI together identify the protocol and the NLRI semantics.**

> "This field in combination with the Address Family Identifier
> field identifies the set of Network Layer protocols to which
> the address carried in the Next Hop must belong, the way in
> which the address of the next hop is encoded, and the semantics
> of the Network Layer Reachability Information that follows.  If" — §4, `rfc4760.txt:293-297`

- Strength: description. Class: encoding.
- Check idea: Withdraw a route with SAFI 1. Observe that the NLRI semantics follow the pair.

### RFC4760-MPUNR-8

**The next hop encoding must show its Network Layer protocol when it can come from more than one protocol (SAFI field text).**

> "of the Network Layer Reachability Information that follows.  If
> the Next Hop is allowed to be from more than one Network Layer
> protocol, the encoding of the Next Hop MUST provide a way to
> determine its Network Layer protocol." — §4, `rfc4760.txt:297-300`

- Strength: must. Class: encoding.
- Check idea: Check the SAFI field text for MP_UNREACH_NLRI. The text repeats the rule of MP_REACH_NLRI for the next hop encoding.

### RFC4760-MPUNR-9

**The Withdrawn Routes field lists the NLRI of the routes withdrawn from service.**

> "A variable-length field that lists NLRI for the routes that are
> being withdrawn from service.  The semantics of NLRI is
> identified by a combination of <AFI, SAFI> carried in the
> attribute." — §4, `rfc4760.txt:304-307`

- Strength: description. Class: encoding.
- Check idea: Withdraw two routes in one attribute. Observe that the field lists both.

### RFC4760-MPUNR-10

**For the SAFI values of this document, each withdrawn NLRI uses the NLRI encoding of the document.**

> "When the Subsequent Address Family Identifier field is set to
> one of the values defined in this document, each NLRI is
> encoded as specified in the "NLRI encoding" section of this
> document." — §4, `rfc4760.txt:309-312`

- Strength: description. Class: encoding.
- Check idea: Withdraw a route with SAFI 1. Observe that the withdrawn NLRI is a length octet and a prefix.

### RFC4760-MPUNR-11

**An UPDATE message with MP_UNREACH_NLRI need not carry other path attributes.**

> "An UPDATE message that contains the MP_UNREACH_NLRI is not required
> to carry any other path attributes." — §4, `rfc4760.txt:314-315`

- Strength: description. Class: wire.
- Check idea: Withdraw a non-IPv4 route only. Observe that the UPDATE message carries no other path attribute and the receiver accepts it.

## NLRI: NLRI encoding

### RFC4760-NLRI-1

**NLRI is encoded as one or more tuples of length and prefix.**

> "The Network Layer Reachability information is encoded as one or more
> 2-tuples of the form <length, prefix>, whose fields are described" — §5, `rfc4760.txt:345-346`

- Strength: description. Class: encoding.
- Check idea: Advertise two prefixes in one attribute. Observe two tuples of a length octet and a prefix.

### RFC4760-NLRI-2

**The Length field is one octet.**

> "|   Length (1 octet)        |" — §5, `rfc4760.txt:350`

- Strength: description. Class: encoding.
- Check idea: Capture an NLRI. Observe a one-octet length before each prefix.

### RFC4760-NLRI-3

**The Length field gives the prefix length in bits.**

> "The Length field indicates the length, in bits, of the address" — §5, `rfc4760.txt:359`

- Strength: description. Class: encoding.
- Check idea: Advertise a prefix of 24 bits. Observe that the Length field is 24.

### RFC4760-NLRI-4

**A length of zero is a prefix that matches all addresses and has zero octets.**

> "The Length field indicates the length, in bits, of the address
> prefix.  A length of zero indicates a prefix that matches all (as
> specified by the address family) addresses (with prefix, itself,
> of zero octets)." — §5, `rfc4760.txt:359-362`

- Strength: description. Class: encoding.
- Check idea: Advertise a default prefix. Observe that the Length is 0 and no prefix octet follows.

### RFC4760-NLRI-5

**The Prefix field holds the prefix and trailing bits up to an octet boundary.**

> "The Prefix field contains an address prefix followed by enough
> trailing bits to make the end of the field fall on an octet" — §5, `rfc4760.txt:366-367`

- Strength: description. Class: encoding.
- Check idea: Advertise a prefix of 20 bits. Observe that the Prefix field is 3 octets.

### RFC4760-NLRI-6

**The value of the trailing bits is irrelevant.**

> "trailing bits to make the end of the field fall on an octet
> boundary.  Note that the value of trailing bits is irrelevant." — §5, `rfc4760.txt:367-368`

- Strength: description. Class: end-to-end.
- Check idea: Send a prefix with non-zero trailing bits. Observe that the speaker treats the prefix as the same prefix as with zero bits.

## SAFI: Subsequent Address Family Identifier

### RFC4760-SAFI-1

**The document defines the SAFI values for MP_REACH_NLRI and MP_UNREACH_NLRI.**

> "This document defines the following values for the Subsequent Address
> Family Identifier field carried in the MP_REACH_NLRI and
> MP_UNREACH_NLRI attributes:" — §6, `rfc4760.txt:372-374`

- Strength: description. Class: encoding.
- Check idea: Capture the attributes. Observe that the SAFI field holds a value of this document.

### RFC4760-SAFI-2

**SAFI 1 is NLRI for unicast forwarding.**

> "1 - Network Layer Reachability Information used for unicast
> forwarding" — §6, `rfc4760.txt:376-377`

- Strength: description. Class: encoding.
- Check idea: Advertise a unicast route. Observe that the SAFI is 1.

### RFC4760-SAFI-3

**SAFI 2 is NLRI for multicast forwarding.**

> "2 - Network Layer Reachability Information used for multicast
> forwarding" — §6, `rfc4760.txt:379-380`

- Strength: description. Class: encoding.
- Check idea: Advertise a multicast route. Observe that the SAFI is 2.

### RFC4760-SAFI-4

**An implementation supports all, some or none of these SAFI values.**

> "An implementation MAY support all, some, or none of the Subsequent
> Address Family Identifier values defined in this document." — §6, `rfc4760.txt:382-383`

- Strength: may. Class: internal.
- Check idea: Configure a speaker without SAFI 2. Observe that it still works with SAFI 1.

## MPERR: Error handling

### RFC4760-MPERR-1

**On an incorrect MP_REACH_NLRI or MP_UNREACH_NLRI, the speaker deletes all routes of that AFI and SAFI from that neighbor.**

> "If a BGP speaker receives from a neighbor an UPDATE message that
> contains the MP_REACH_NLRI or MP_UNREACH_NLRI attribute, and if the
> speaker determines that the attribute is incorrect, the speaker MUST
> delete all the BGP routes received from that neighbor whose AFI/SAFI
> is the same as the one carried in the incorrect MP_REACH_NLRI or
> MP_UNREACH_NLRI attribute.  For the duration of the BGP session over" — §7, `rfc4760.txt:401-406`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message with an incorrect MP_REACH_NLRI. Observe that the speaker deletes the routes of that AFI and SAFI from this neighbor.

### RFC4760-MPERR-2

**For the rest of the session, the speaker ignores later routes of that AFI and SAFI.**

> "MP_UNREACH_NLRI attribute.  For the duration of the BGP session over
> which the UPDATE message was received, the speaker then SHOULD ignore
> all the subsequent routes with that AFI/SAFI received over that
> session." — §7, `rfc4760.txt:406-409`

- Strength: should. Class: end-to-end.
- Check idea: After the error, advertise a route of the same AFI and SAFI. Observe that the speaker does not install it.

### RFC4760-MPERR-3

**The speaker may end the BGP session after such an UPDATE message.**

> "In addition, the speaker MAY terminate the BGP session over which the
> UPDATE message was received.  The session SHOULD be terminated with" — §7, `rfc4760.txt:411-412`

- Strength: may. Class: wire.
- Check idea: Send the incorrect attribute. Observe whether the speaker closes the session.

### RFC4760-MPERR-4

**If the speaker ends the session, it sends a NOTIFICATION message with UPDATE Message Error and Optional Attribute Error.**

> "UPDATE message was received.  The session SHOULD be terminated with
> the Notification message code/subcode indicating "UPDATE Message
> Error"/"Optional Attribute Error"." — §7, `rfc4760.txt:412-414`

- Strength: should. Class: error-signal.
- Check idea: Send the incorrect attribute. If the session closes, observe a NOTIFICATION message with that code and subcode.

## MPCAP: Use of the capability advertisement

### RFC4760-MPCAP-1

**A speaker that uses multiprotocol extensions uses capability advertisement to learn if it can use them with a peer.**

> "A BGP speaker that uses Multiprotocol Extensions SHOULD use the
> Capability Advertisement procedures [BGP-CAP] to determine whether
> the speaker could use Multiprotocol Extensions with a particular
> peer." — §8, `rfc4760.txt:418-421`

- Strength: should. Class: wire.
- Check idea: Start a session with a multiprotocol speaker. Observe a Capabilities Optional Parameter in its OPEN message.

### RFC4760-MPCAP-2

**The Capability Code of the multiprotocol capability is 1.**

> "The Capability Code field is set to 1 (which indicates Multiprotocol
> Extensions capabilities).  The Capability Length field is set to 4." — §8, `rfc4760.txt:424-425`

- Strength: description. Class: encoding.
- Check idea: Capture the OPEN message. Observe Capability Code 1.

### RFC4760-MPCAP-3

**The Capability Length is 4.**

> "Extensions capabilities).  The Capability Length field is set to 4." — §8, `rfc4760.txt:425`

- Strength: description. Class: encoding.
- Check idea: Capture the OPEN message. Observe Capability Length 4.

### RFC4760-MPCAP-4

**The Capability Value has an AFI of 2 octets, a Reserved octet and a SAFI octet.**

> "|      AFI      | Res.  | SAFI  |" — §8, `rfc4760.txt:430`

- Strength: description. Class: encoding.
- Check idea: Capture the capability. Check the order of AFI, Reserved and SAFI and the width of each.

### RFC4760-MPCAP-5

**The AFI field is 16 bits, encoded as in the multiprotocol attributes.**

> "AFI  - Address Family Identifier (16 bit), encoded the same way as
> in the Multiprotocol Extensions" — §8, `rfc4760.txt:435-436`

- Strength: description. Class: encoding.
- Check idea: Capture the capability for IPv6. Observe AFI 2.

### RFC4760-MPCAP-6

**The sender sets the Reserved field to 0 and the receiver ignores it.**

> "Res. - Reserved (8 bit) field.  SHOULD be set to 0 by the sender
> and ignored by the receiver." — §8, `rfc4760.txt:438-439`

- Strength: should. Class: encoding.
- Check idea: Capture the capability. Observe a Reserved octet of 0. Send a non-zero Reserved octet and observe that the receiver ignores it.

### RFC4760-MPCAP-7

**The SAFI field is 8 bits, encoded as in the multiprotocol attributes.**

> "SAFI - Subsequent Address Family Identifier (8 bit), encoded the
> same way as in the Multiprotocol Extensions." — §8, `rfc4760.txt:455-456`

- Strength: description. Class: encoding.
- Check idea: Capture the capability for unicast. Observe SAFI 1.

### RFC4760-MPCAP-8

**A speaker with several AFI and SAFI tuples sends several Capabilities.**

> "A speaker that supports multiple <AFI, SAFI> tuples includes them as
> multiple Capabilities in the Capabilities Optional Parameter." — §8, `rfc4760.txt:458-459`

- Strength: description. Class: wire.
- Check idea: Configure two tuples. Observe two multiprotocol capabilities in the Capabilities Optional Parameter.

### RFC4760-MPCAP-9

**Both speakers advertise an AFI and SAFI to exchange routes both ways for it.**

> "To have a bi-directional exchange of routing information for a
> particular <AFI, SAFI> between a pair of BGP speakers, each such
> speaker MUST advertise to the other (via the Capability Advertisement
> mechanism) the capability to support that particular <AFI, SAFI>
> route." — §8, `rfc4760.txt:461-465`

- Strength: must. Class: end-to-end.
- Check idea: Let only one speaker advertise the capability for an AFI and SAFI. Observe that routes of that pair do not flow in both directions.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §9 to §14 (IANA, the comparisons with RFC 2858 and RFC 2283, security, acknowledgements and references).

**Parts of the in-scope sections that state no behavior of a speaker**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- 63-64, 65-67, 72-75 (§1: text that explains why only two additions are needed).
- 82-91 (§1: observation and rationale for the grouping of reachable and unreachable destinations).
- 106-118 (§2: requirements language and page break).
- 131-133, 146-148 (introduction of the attribute figure and of the field list).
- 133-145, 258-264, 349-353, 428-431 (ASCII figures; the fields are in entries).
- 164-174, 221-230, 279-286, 316-342, 384-398, 446-454 (blank lines, page breaks, headers).
- 266 (introduction of the field list of §4).
- 355-358, 364-365 (introduction of the field list and labels of §5).
- 423, 426-427, 433-434 (introductions of the capability fields).
- 441-444 (note: effects of a non-zero Reserved field; rationale).
- 466 (blank).
