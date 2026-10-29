# RFC 6793 (BGP Support for Four-Octet Autonomous System Number Space) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC6793-*` · **Stands on:** [bgp/standards.md](../../protocol/bgp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 6793, of December 2012, Proposed Standard: the four-octet AS numbers. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc6793.txt`](../../../../../../standards/RFC/rfc6793.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc6793.txt>.

The family of documents and the in-scope set are in [`bgp/standards.md`](../../protocol/bgp/standards.md). The features these statements build are in [`bgp/features.md`](../../protocol/bgp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`bgp/coverage.md`](../../model/bgp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc6793.txt:690-693` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §3 (the protocol extensions) and §4 (the operations). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC6793-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure, and an event paragraph of a state of the Finite State Machine, is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of a message on the TCP connection, the presence, absence or order of a message, or a connection that opens or closes), `end-to-end` (what a speaker accepts, installs, selects or ignores, seen in what it advertises afterwards or in its routing table), `error-signal` (a NOTIFICATION message, or a connection that a speaker closes because of an error), `internal` (state inside a speaker: a state of the Finite State Machine, a timer, a counter, a RIB, a session attribute), `encoding` (the exact bit layout, sizes, byte order).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC6793-AS4EXT-1](#rfc6793-as4ext-1) | A NEW BGP speaker advertises its four-octet AS number support to internal and external neighbors in a Capabilities Advertisement. |
| [RFC6793-AS4EXT-2](#rfc6793-as4ext-2) | The four-octet AS number capability carries the AS number of the speaker, as a four-octet value, in the Capability Value field. |
| [RFC6793-AS4EXT-3](#rfc6793-as4ext-3) | The Capability Length field of the four-octet AS number capability is 4. |
| [RFC6793-AS4EXT-4](#rfc6793-as4ext-4) | Between NEW BGP speakers, the AS_PATH attribute carries each AS number as a four-octet entity. |
| [RFC6793-AS4EXT-5](#rfc6793-as4ext-5) | Between NEW BGP speakers, the AGGREGATOR attribute carries its AS number as a four-octet entity. |
| [RFC6793-AS4EXT-6](#rfc6793-as4ext-6) | Between a NEW BGP speaker and an OLD BGP speaker, the AS_PATH and AGGREGATOR attributes carry two-octet AS numbers. |
| [RFC6793-AS4EXT-7](#rfc6793-as4ext-7) | The AS4_PATH attribute is optional transitive and carries the AS path with four-octet AS numbers. |
| [RFC6793-AS4EXT-8](#rfc6793-as4ext-8) | The AS4_PATH attribute has the semantics and the encoding of the AS_PATH attribute, except for the flags and the four-octet AS numbers. |
| [RFC6793-AS4EXT-9](#rfc6793-as4ext-9) | The AS4_PATH attribute never contains an AS_CONFED_SEQUENCE or AS_CONFED_SET path segment. |
| [RFC6793-AS4EXT-10](#rfc6793-as4ext-10) | The AS4_AGGREGATOR attribute is optional transitive. |
| [RFC6793-AS4EXT-11](#rfc6793-as4ext-11) | The AS4_AGGREGATOR attribute has the semantics and the encoding of the AGGREGATOR attribute, with a four-octet AS number. |
| [RFC6793-AS4EXT-12](#rfc6793-as4ext-12) | A two-octet AS number maps to a four-octet AS number by setting the two high-order octets to zero. |
| [RFC6793-AS4EXT-13](#rfc6793-as4ext-13) | A four-octet AS number with the two high-order octets zero is mappable to a two-octet AS number. |
| [RFC6793-AS4EXT-14](#rfc6793-as4ext-14) | AS_TRANS is a reserved two-octet AS number that stands for a non-mappable four-octet AS number in two-octet AS path information. |
| [RFC6793-AS4EXT-15](#rfc6793-as4ext-15) | A NEW BGP speaker puts AS_TRANS in the My Autonomous System field of its OPEN message if and only if it has no globally unique two-octet AS number. |
| [RFC6793-AS4NEW-1](#rfc6793-as4new-1) | A BGP speaker that supports four-octet AS numbers advertises this to its peers in a Capabilities Advertisement. |
| [RFC6793-AS4NEW-2](#rfc6793-as4new-2) | The speaker carries its own AS number in the Capability Value field of the four-octet AS number capability. |
| [RFC6793-AS4NEW-3](#rfc6793-as4new-3) | A NEW BGP speaker takes the peer AS number from the capability in the OPEN message, not from the My Autonomous System field. |
| [RFC6793-AS4NEW-4](#rfc6793-as4new-4) | After both peers advertise the capability, the speaker encodes AS numbers in AS_PATH and AGGREGATOR as four-octet entities in its updates. |
| [RFC6793-AS4NEW-5](#rfc6793-as4new-5) | After both peers advertise the capability, the speaker reads AS numbers in the received AS_PATH and AGGREGATOR attributes as four-octet entities. |
| [RFC6793-AS4NEW-6](#rfc6793-as4new-6) | NEW BGP speakers do not carry AS4_PATH or AS4_AGGREGATOR in an UPDATE message between them. |
| [RFC6793-AS4NEW-7](#rfc6793-as4new-7) | A NEW BGP speaker discards a received AS4_PATH or AS4_AGGREGATOR attribute from a NEW peer and keeps processing the UPDATE message. |
| [RFC6793-AS4OLD-1](#rfc6793-as4old-1) | A NEW BGP speaker can peer with an OLD BGP speaker only if the NEW speaker has a two-octet AS number. |
| [RFC6793-AS4OLD-2](#rfc6793-as4old-2) | A NEW BGP speaker without a two-octet AS number uses AS_TRANS, even if other Autonomous Systems use it too. |
| [RFC6793-AS4OLD-3](#rfc6793-as4old-3) | A NEW BGP speaker sends the AS path to an OLD BGP speaker in the AS_PATH attribute with two-octet AS numbers. |
| [RFC6793-AS4OLD-4](#rfc6793-as4old-4) | A NEW BGP speaker also sends the AS path in an AS4_PATH attribute with four-octet AS numbers, unless all AS numbers are mappable. |
| [RFC6793-AS4OLD-5](#rfc6793-as4old-5) | A NEW BGP speaker does not send AS4_PATH when all AS numbers in the AS path are mappable. |
| [RFC6793-AS4OLD-6](#rfc6793-as4old-6) | In the two-octet AS_PATH attribute, a non-mappable AS number appears as AS_TRANS. |
| [RFC6793-AS4OLD-7](#rfc6793-as4old-7) | A NEW BGP speaker leaves AS_CONFED_SEQUENCE and AS_CONFED_SET path segments out of the AS4_PATH attribute it builds. |
| [RFC6793-AS4OLD-8](#rfc6793-as4old-8) | An OLD BGP speaker passes the optional transitive AS4_PATH attribute on without change. |
| [RFC6793-AS4OLD-9](#rfc6793-as4old-9) | For a non-mappable aggregator AS number, a NEW BGP speaker sends AS4_AGGREGATOR and sets the AGGREGATOR AS number to AS_TRANS. |
| [RFC6793-AS4OLD-10](#rfc6793-as4old-10) | For a mappable aggregator AS number, a NEW BGP speaker does not send AS4_AGGREGATOR. |
| [RFC6793-AS4OLD-11](#rfc6793-as4old-11) | A NEW BGP speaker accepts an AS4_PATH attribute with the AS_PATH attribute from an OLD peer, and uses both for loop detection. |
| [RFC6793-AS4OLD-12](#rfc6793-as4old-12) | A NEW BGP speaker accepts an AS4_AGGREGATOR attribute with the AGGREGATOR attribute from an OLD peer. |
| [RFC6793-AS4OLD-13](#rfc6793-as4old-13) | If the AGGREGATOR AS number is not AS_TRANS, the NEW speaker ignores AS4_AGGREGATOR and AS4_PATH and uses AGGREGATOR and AS_PATH. |
| [RFC6793-AS4OLD-14](#rfc6793-as4old-14) | If the AGGREGATOR AS number is AS_TRANS, the NEW speaker ignores AGGREGATOR, uses AS4_AGGREGATOR, and builds the AS path. |
| [RFC6793-AS4OLD-15](#rfc6793-as4old-15) | To construct the AS path, the speaker first counts the AS numbers in AS_PATH and AS4_PATH with the Decision Process method. |
| [RFC6793-AS4OLD-16](#rfc6793-as4old-16) | If AS_PATH has fewer AS numbers than AS4_PATH, the speaker ignores AS4_PATH and takes AS_PATH as the AS path. |
| [RFC6793-AS4OLD-17](#rfc6793-as4old-17) | If AS_PATH has at least as many AS numbers as AS4_PATH, the speaker prepends the leading AS_PATH part to AS4_PATH to get the AS path. |
| [RFC6793-AS4OLD-18](#rfc6793-as4old-18) | A valid AS_CONFED_SEQUENCE or AS_CONFED_SET segment is prepended if it leads the AS_PATH or touches a prepended segment. |

## AS4EXT: Protocol extensions

### RFC6793-AS4EXT-1

**A NEW BGP speaker advertises its four-octet AS number support to internal and external neighbors in a Capabilities Advertisement.**

> "A NEW BGP speaker uses BGP Capabilities Advertisements [RFC5492] to
> advertise to its neighbors (either internal or external) that it
> supports four-octet AS number extensions, as specified in this
> document." — §3, `rfc6793.txt:105-108`

- Strength: description. Class: wire.
- Check idea: Open a BGP connection to a NEW BGP speaker, once as an internal peer and once as an external peer. Observe a Capabilities Optional Parameter with the four-octet AS number capability in each OPEN message.

### RFC6793-AS4EXT-2

**The four-octet AS number capability carries the AS number of the speaker, as a four-octet value, in the Capability Value field.**

> "The capability that is used by a BGP speaker to convey to its BGP
> peer the four-octet Autonomous System number capability also carries
> the AS number (encoded as a four-octet entity) of the speaker in the
> Capability Value field of the capability." — §3, `rfc6793.txt:119-122`

- Strength: description. Class: encoding.
- Check idea: Open a BGP connection to a NEW BGP speaker with a known four-octet AS number. Check that the Capability Value field of the capability holds this number in four octets.

### RFC6793-AS4EXT-3

**The Capability Length field of the four-octet AS number capability is 4.**

> "The Capability Length
> field of the capability is set to 4." — §3, `rfc6793.txt:122-123`

- Strength: description. Class: encoding.
- Check idea: Open a BGP connection to a NEW BGP speaker. Check that the Capability Length field of the four-octet AS number capability in its OPEN message is 4.

### RFC6793-AS4EXT-4

**Between NEW BGP speakers, the AS_PATH attribute carries each AS number as a four-octet entity.**

> "The AS path information exchanged between NEW BGP speakers is carried
> in the existing AS_PATH attribute, except that each AS number in the
> attribute is encoded as a four-octet entity (instead of a two-octet
> entity)." — §3, `rfc6793.txt:125-128`

- Strength: description. Class: encoding.
- Check idea: Let two NEW BGP speakers exchange an UPDATE message. Check that each AS number in the AS_PATH attribute uses four octets.

### RFC6793-AS4EXT-5

**Between NEW BGP speakers, the AGGREGATOR attribute carries its AS number as a four-octet entity.**

> "The same applies to the AGGREGATOR attribute -- the same
> attribute is used between NEW BGP speakers, except that the AS number
> carried in the attribute is encoded as a four-octet entity." — §3, `rfc6793.txt:128-130`

- Strength: description. Class: encoding.
- Check idea: Let a NEW BGP speaker send an aggregated route to another NEW BGP speaker. Check that the AGGREGATOR attribute is 8 octets long.

### RFC6793-AS4EXT-6

**Between a NEW BGP speaker and an OLD BGP speaker, the AS_PATH and AGGREGATOR attributes carry two-octet AS numbers.**

> "The AS_PATH attribute and the AGGREGATOR attribute carried between a
> NEW BGP speaker and an OLD BGP speaker will continue to contain
> two-octet AS numbers." — §3, `rfc6793.txt:132-134`

- Strength: description. Class: encoding.
- Check idea: Let a NEW BGP speaker send an UPDATE message with an AS_PATH and an AGGREGATOR attribute to an OLD BGP speaker. Check that each AS number in both attributes uses two octets.

### RFC6793-AS4EXT-7

**The AS4_PATH attribute is optional transitive and carries the AS path with four-octet AS numbers.**

> "this document defines a new BGP path attribute
> called AS4_PATH.  This is an optional transitive attribute that
> contains the AS path encoded with four-octet AS numbers." — §3, `rfc6793.txt:137-139`

- Strength: description. Class: encoding.
- Check idea: Let a NEW BGP speaker send an AS4_PATH attribute to an OLD BGP speaker. Check that the Optional and Transitive flags are set and that the AS numbers use four octets.

### RFC6793-AS4EXT-8

**The AS4_PATH attribute has the semantics and the encoding of the AS_PATH attribute, except for the flags and the four-octet AS numbers.**

> "The
> AS4_PATH attribute has the same semantics and the same encoding as
> the AS_PATH attribute, except that it is "optional transitive", and
> it carries four-octet AS numbers." — §3, `rfc6793.txt:139-142`

- Strength: description. Class: encoding.
- Check idea: Decode an AS4_PATH attribute from an UPDATE message. Check that it has path segments of type, length and value, as in AS_PATH, with four-octet AS numbers.

### RFC6793-AS4EXT-9

**The AS4_PATH attribute never contains an AS_CONFED_SEQUENCE or AS_CONFED_SET path segment.**

> "the path segment types
> AS_CONFED_SEQUENCE and AS_CONFED_SET [RFC5065] are declared invalid
> for the AS4_PATH attribute and MUST NOT be included in the AS4_PATH
> attribute of an UPDATE message." — §3, `rfc6793.txt:145-148`

- Strength: must not. Class: wire.
- Check idea: Let a NEW BGP speaker in a Confederation send a route with a Confederation path segment to an OLD BGP speaker outside it. Check that the AS4_PATH attribute holds no path segment of type AS_CONFED_SEQUENCE or AS_CONFED_SET.

### RFC6793-AS4EXT-10

**The AS4_AGGREGATOR attribute is optional transitive.**

> "this document defines a new BGP path attribute called
> AS4_AGGREGATOR, which is optional transitive." — §3, `rfc6793.txt:150-151`

- Strength: description. Class: encoding.
- Check idea: Let a NEW BGP speaker send an AS4_AGGREGATOR attribute. Check that the Optional and Transitive flags are set.

### RFC6793-AS4EXT-11

**The AS4_AGGREGATOR attribute has the semantics and the encoding of the AGGREGATOR attribute, with a four-octet AS number.**

> "The AS4_AGGREGATOR
> attribute has the same semantics and the same encoding as the
> AGGREGATOR attribute, except that it carries a four-octet AS number." — §3, `rfc6793.txt:151-153`

- Strength: description. Class: encoding.
- Check idea: Decode an AS4_AGGREGATOR attribute. Check that it holds a four-octet AS number followed by the four-octet IP address of the aggregator.

### RFC6793-AS4EXT-12

**A two-octet AS number maps to a four-octet AS number by setting the two high-order octets to zero.**

> "Currently assigned two-octet AS numbers are converted into four-octet
> AS numbers by setting the two high-order octets of the four-octet
> field to zero." — §3, `rfc6793.txt:155-157`

- Strength: description. Class: encoding.
- Check idea: Let a NEW BGP speaker send a four-octet AS path that holds a two-octet AS number. Check that the two high-order octets of the four-octet field are zero.

### RFC6793-AS4EXT-13

**A four-octet AS number with the two high-order octets zero is mappable to a two-octet AS number.**

> "Such a four-octet AS number is said to be mappable to
> a two-octet AS number." — §3, `rfc6793.txt:157-158`

- Strength: description. Class: internal.
- Check idea: Let a NEW BGP speaker send a route to an OLD BGP speaker, with a mappable AS number in the path. Check that the AS_PATH attribute holds this number unchanged in two octets.

### RFC6793-AS4EXT-14

**AS_TRANS is a reserved two-octet AS number that stands for a non-mappable four-octet AS number in two-octet AS path information.**

> "This document reserves a two-octet AS number called "AS_TRANS".
> AS_TRANS can be used to represent non-mappable four-octet AS numbers
> as two-octet AS numbers in AS path information that is encoded with
> two-octet AS numbers." — §3, `rfc6793.txt:160-163`

- Strength: may. Class: encoding.
- Check idea: Let a NEW BGP speaker send a route with a non-mappable AS number to an OLD BGP speaker. Check that the AS_PATH attribute holds the AS_TRANS number in place of this number.

### RFC6793-AS4EXT-15

**A NEW BGP speaker puts AS_TRANS in the My Autonomous System field of its OPEN message if and only if it has no globally unique two-octet AS number.**

> "This AS
> number is also placed in the "My Autonomous System" field of the OPEN
> message originated by a NEW BGP speaker, if and only if the speaker
> does not have a (globally unique) two-octet AS number." — §3, `rfc6793.txt:166`, `rfc6793.txt:175-177`

- Strength: description. Class: wire.
- Check idea: Open a BGP connection to a NEW BGP speaker with a non-mappable AS number. Check that the My Autonomous System field is AS_TRANS. Repeat with a speaker that has a two-octet AS number and check that the field holds this number.

## AS4NEW: Interaction between NEW BGP speakers

### RFC6793-AS4NEW-1

**A BGP speaker that supports four-octet AS numbers advertises this to its peers in a Capabilities Advertisement.**

> "A BGP speaker that supports four-octet AS numbers SHALL advertise
> this to its peers using BGP Capabilities Advertisements." — §4.1, `rfc6793.txt:183-184`

- Strength: must. Class: wire.
- Check idea: Open a BGP connection to a NEW BGP speaker. Check that its OPEN message holds the four-octet AS number capability.

### RFC6793-AS4NEW-2

**The speaker carries its own AS number in the Capability Value field of the four-octet AS number capability.**

> "The AS
> number of the BGP speaker MUST be carried in the Capability Value
> field of the "support for four-octet AS number capability"." — §4.1, `rfc6793.txt:184-186`

- Strength: must. Class: wire.
- Check idea: Open a BGP connection to a NEW BGP speaker with a known AS number. Check that the Capability Value field of the capability holds this number.

### RFC6793-AS4NEW-3

**A NEW BGP speaker takes the peer AS number from the capability in the OPEN message, not from the My Autonomous System field.**

> "When a NEW BGP speaker processes an OPEN message from another NEW BGP
> speaker, it MUST use the AS number encoded in the Capability Value
> field of the "support for four-octet AS number capability" in lieu of
> the "My Autonomous System" field of the OPEN message." — §4.1, `rfc6793.txt:188-191`

- Strength: must. Class: end-to-end.
- Check idea: Send an OPEN message to a NEW BGP speaker with a four-octet AS number in the capability and AS_TRANS in the My Autonomous System field. Check that the speaker accepts the session as with this four-octet AS number, and sends no NOTIFICATION message.

### RFC6793-AS4NEW-4

**After both peers advertise the capability, the speaker encodes AS numbers in AS_PATH and AGGREGATOR as four-octet entities in its updates.**

> "A BGP speaker that advertises such a capability to a particular peer,
> and receives from that peer the advertisement of such a capability,
> MUST encode AS numbers as four-octet entities in both the AS_PATH
> attribute and the AGGREGATOR attribute in the updates it sends to the
> peer" — §4.1, `rfc6793.txt:193-197`

- Strength: must. Class: encoding.
- Check idea: Let two NEW BGP speakers exchange capabilities and then an UPDATE message with an AS_PATH and an AGGREGATOR attribute. Check that all AS numbers in both attributes use four octets.

### RFC6793-AS4NEW-5

**After both peers advertise the capability, the speaker reads AS numbers in the received AS_PATH and AGGREGATOR attributes as four-octet entities.**

> "and MUST assume that these attributes in the updates received
> from the peer encode AS numbers as four-octet entities." — §4.1, `rfc6793.txt:197-198`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message with four-octet AS numbers in AS_PATH to a NEW BGP speaker that has exchanged the capability with the sender. Check that it installs the route with the full AS path and advertises it onward with the same AS numbers.

### RFC6793-AS4NEW-6

**NEW BGP speakers do not carry AS4_PATH or AS4_AGGREGATOR in an UPDATE message between them.**

> "The new attributes, AS4_PATH and AS4_AGGREGATOR, MUST NOT be carried
> in an UPDATE message between NEW BGP speakers." — §4.1, `rfc6793.txt:200-201`

- Strength: must not. Class: wire.
- Check idea: Let a NEW BGP speaker send updates to a NEW peer for routes that have non-mappable AS numbers and an aggregator. Check that no UPDATE message holds an AS4_PATH or AS4_AGGREGATOR attribute.

### RFC6793-AS4NEW-7

**A NEW BGP speaker discards a received AS4_PATH or AS4_AGGREGATOR attribute from a NEW peer and keeps processing the UPDATE message.**

> "A NEW BGP speaker
> that receives the AS4_PATH attribute or the AS4_AGGREGATOR attribute
> in an UPDATE message from another NEW BGP speaker MUST discard the
> path attribute and continue processing the UPDATE message." — §4.1, `rfc6793.txt:201-204`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message with an AS4_PATH attribute to a NEW BGP speaker from a NEW peer. Check that the speaker installs the route, does not close the session, and does not pass the attribute on.

## AS4OLD: Interaction between NEW and OLD BGP speakers

### RFC6793-AS4OLD-1

**A NEW BGP speaker can peer with an OLD BGP speaker only if the NEW speaker has a two-octet AS number.**

> "Note that peering between a NEW BGP speaker and an OLD BGP speaker is
> possible only if the NEW BGP speaker has a two-octet AS number." — §4.2.1, `rfc6793.txt:210-211`

- Strength: description. Class: wire.
- Check idea: Open a BGP connection between an OLD BGP speaker and a NEW BGP speaker with a two-octet AS number. Check that the session reaches Established.

### RFC6793-AS4OLD-2

**A NEW BGP speaker without a two-octet AS number uses AS_TRANS, even if other Autonomous Systems use it too.**

> "AS_TRANS MUST be used when the NEW BGP speaker does not have a
> two-octet AS number (even if multiple Autonomous Systems would
> use it)." — §4.2.1, `rfc6793.txt:214-216`

- Strength: must. Class: wire.
- Check idea: Open a BGP connection from a NEW BGP speaker with a non-mappable AS number to an OLD BGP speaker. Check that the My Autonomous System field of the OPEN message is AS_TRANS.

### RFC6793-AS4OLD-3

**A NEW BGP speaker sends the AS path to an OLD BGP speaker in the AS_PATH attribute with two-octet AS numbers.**

> "When communicating with an OLD BGP speaker, a NEW BGP speaker MUST
> send the AS path information in the AS_PATH attribute encoded with
> two-octet AS numbers." — §4.2.2, `rfc6793.txt:233-235`

- Strength: must. Class: encoding.
- Check idea: Let a NEW BGP speaker send an UPDATE message to an OLD BGP speaker. Check that the AS_PATH attribute uses two-octet AS numbers.

### RFC6793-AS4OLD-4

**A NEW BGP speaker also sends the AS path in an AS4_PATH attribute with four-octet AS numbers, unless all AS numbers are mappable.**

> "The NEW BGP speaker MUST also send the AS path
> information in the AS4_PATH attribute (encoded with four-octet AS
> numbers), except for the case where all of the AS path information is
> composed of mappable four-octet AS numbers only." — §4.2.2, `rfc6793.txt:235-238`

- Strength: must. Class: wire.
- Check idea: Let a NEW BGP speaker send a route with a non-mappable AS number in its path to an OLD BGP speaker. Check that the UPDATE message holds an AS4_PATH attribute with four-octet AS numbers.

### RFC6793-AS4OLD-5

**A NEW BGP speaker does not send AS4_PATH when all AS numbers in the AS path are mappable.**

> "In this case, the
> NEW BGP speaker MUST NOT send the AS4_PATH attribute." — §4.2.2, `rfc6793.txt:238-239`

- Strength: must not. Class: wire.
- Check idea: Let a NEW BGP speaker send a route with only mappable AS numbers in its path to an OLD BGP speaker. Check that the UPDATE message holds no AS4_PATH attribute.

### RFC6793-AS4OLD-6

**In the two-octet AS_PATH attribute, a non-mappable AS number appears as AS_TRANS.**

> "In the AS_PATH attribute encoded with two-octet AS numbers,
> non-mappable four-octet AS numbers are represented by the well-known
> two-octet AS number, AS_TRANS." — §4.2.2, `rfc6793.txt:241-243`

- Strength: description. Class: encoding.
- Check idea: Let a NEW BGP speaker send a route with a non-mappable AS number in the middle of its path to an OLD BGP speaker. Check that the AS_PATH attribute holds AS_TRANS at that place and has the same path length.

### RFC6793-AS4OLD-7

**A NEW BGP speaker leaves AS_CONFED_SEQUENCE and AS_CONFED_SET path segments out of the AS4_PATH attribute it builds.**

> "Whenever the AS path information contains the
> AS_CONFED_SEQUENCE or AS_CONFED_SET path segment, the NEW BGP speaker
> MUST exclude such path segments from the AS4_PATH attribute being
> constructed." — §4.2.2, `rfc6793.txt:249-252`

- Strength: must. Class: wire.
- Check idea: Give a NEW BGP speaker a route with a Confederation path segment and a non-mappable AS number. Let it send the route to an OLD BGP speaker. Check that the AS4_PATH attribute has no Confederation path segment.

### RFC6793-AS4OLD-8

**An OLD BGP speaker passes the optional transitive AS4_PATH attribute on without change.**

> "The AS4_PATH attribute, being optional transitive, will be carried
> across a series of OLD BGP speakers without modification" — §4.2.2, `rfc6793.txt:254-255`

- Strength: description. Class: end-to-end.
- Check idea: Send a route with an AS4_PATH attribute to an OLD BGP speaker. Check that the UPDATE message it sends onward holds the same AS4_PATH attribute.

### RFC6793-AS4OLD-9

**For a non-mappable aggregator AS number, a NEW BGP speaker sends AS4_AGGREGATOR and sets the AGGREGATOR AS number to AS_TRANS.**

> "if the NEW BGP speaker has to send the AGGREGATOR
> attribute, and if the aggregating Autonomous System's AS number is a
> non-mappable four-octet AS number, then the speaker MUST use the
> AS4_AGGREGATOR attribute and set the AS number field in the existing
> AGGREGATOR attribute to the reserved AS number, AS_TRANS." — §4.2.2, `rfc6793.txt:259-263`

- Strength: must. Class: wire.
- Check idea: Let a NEW BGP speaker with a non-mappable AS number aggregate routes and send them to an OLD BGP speaker. Check for an AS4_AGGREGATOR attribute and an AGGREGATOR attribute with AS_TRANS.

### RFC6793-AS4OLD-10

**For a mappable aggregator AS number, a NEW BGP speaker does not send AS4_AGGREGATOR.**

> "Note that
> if the AS number is mappable, then the AS4_AGGREGATOR attribute MUST
> NOT be sent." — §4.2.2, `rfc6793.txt:263-265`

- Strength: must not. Class: wire.
- Check idea: Let a NEW BGP speaker with a mappable AS number aggregate routes and send them to an OLD BGP speaker. Check that the UPDATE message holds no AS4_AGGREGATOR attribute.

### RFC6793-AS4OLD-11

**A NEW BGP speaker accepts an AS4_PATH attribute with the AS_PATH attribute from an OLD peer, and uses both for loop detection.**

> "When a NEW BGP speaker receives an update from an OLD BGP speaker, it
> MUST be prepared to receive the AS4_PATH attribute along with the
> existing AS_PATH attribute.  If the AS4_PATH attribute is also
> received, both of the attributes will be used to construct the exact
> AS path information, and therefore the information carried by both of
> the attributes will be considered for AS path loop detection." — §4.2.3, `rfc6793.txt:269-274`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message from an OLD peer with an AS4_PATH attribute that holds the AS number of the NEW speaker. Check that the speaker treats the route as a loop and does not select it.

### RFC6793-AS4OLD-12

**A NEW BGP speaker accepts an AS4_AGGREGATOR attribute with the AGGREGATOR attribute from an OLD peer.**

> "A NEW BGP speaker MUST also be prepared to receive the AS4_AGGREGATOR
> attribute along with the AGGREGATOR attribute from an OLD BGP
> speaker." — §4.2.3, `rfc6793.txt:309-311`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message from an OLD peer with both attributes to a NEW BGP speaker. Check that the speaker does not close the session and installs the route.

### RFC6793-AS4OLD-13

**If the AGGREGATOR AS number is not AS_TRANS, the NEW speaker ignores AS4_AGGREGATOR and AS4_PATH and uses AGGREGATOR and AS_PATH.**

> "When both of the attributes are received, if the AS number
> in the AGGREGATOR attribute is not AS_TRANS, then:
>
>    -  the AS4_AGGREGATOR attribute and the AS4_PATH attribute SHALL
>       be ignored,
>
>    -  the AGGREGATOR attribute SHALL be taken as the information
>       about the aggregating node, and
>
>    -  the AS_PATH attribute SHALL be taken as the AS path
>       information." — §4.2.3, `rfc6793.txt:311-321`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message from an OLD peer with an AGGREGATOR attribute that holds a normal AS number, plus AS4_AGGREGATOR and AS4_PATH attributes with other values. Check that the installed route and its onward advertisement use only the AGGREGATOR and AS_PATH values.

### RFC6793-AS4OLD-14

**If the AGGREGATOR AS number is AS_TRANS, the NEW speaker ignores AGGREGATOR, uses AS4_AGGREGATOR, and builds the AS path.**

> "Otherwise,
>
>    -  the AGGREGATOR attribute SHALL be ignored,
>
>    -  the AS4_AGGREGATOR attribute SHALL be taken as the information
>       about the aggregating node, and
>
>    -  the AS path information would need to be constructed, as in all
>       other cases." — §4.2.3, `rfc6793.txt:323-331`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message from an OLD peer with AS_TRANS in the AGGREGATOR attribute and a four-octet AS number in AS4_AGGREGATOR. Check that the speaker takes the AS4_AGGREGATOR value as the aggregator.

### RFC6793-AS4OLD-15

**To construct the AS path, the speaker first counts the AS numbers in AS_PATH and AS4_PATH with the Decision Process method.**

> "In order to construct the AS path information, it is necessary to
> first calculate the number of AS numbers in the AS_PATH and AS4_PATH
> attributes using the method specified in Section 9.1.2.2 of [RFC4271]
> and in [RFC5065] for route selection." — §4.2.3, `rfc6793.txt:343-346`

- Strength: description. Class: internal.
- Check idea: Send an UPDATE message with AS_PATH and AS4_PATH attributes that hold AS_SET and Confederation segments. Check that the AS path length used in route selection follows the counting rules of RFC 4271 and RFC 5065.

### RFC6793-AS4OLD-16

**If AS_PATH has fewer AS numbers than AS4_PATH, the speaker ignores AS4_PATH and takes AS_PATH as the AS path.**

> "If the number of AS numbers in the AS_PATH attribute is less than the
> number of AS numbers in the AS4_PATH attribute, then the AS4_PATH
> attribute SHALL be ignored, and the AS_PATH attribute SHALL be taken
> as the AS path information." — §4.2.3, `rfc6793.txt:348-351`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message from an OLD peer with an AS4_PATH attribute that is longer than the AS_PATH attribute. Check that the route advertised onward has the AS_PATH value as its AS path.

### RFC6793-AS4OLD-17

**If AS_PATH has at least as many AS numbers as AS4_PATH, the speaker prepends the leading AS_PATH part to AS4_PATH to get the AS path.**

> "If the number of AS numbers in the AS_PATH attribute is larger than
> or equal to the number of AS numbers in the AS4_PATH attribute, then
> the AS path information SHALL be constructed by taking as many AS
> numbers and path segments as necessary from the leading part of the
> AS_PATH attribute, and then prepending them to the AS4_PATH attribute
> so that the AS path information has a number of AS numbers identical
> to that of the AS_PATH attribute." — §4.2.3, `rfc6793.txt:353-359`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message from an OLD peer with AS_TRANS in AS_PATH and a shorter path with four-octet AS numbers in AS4_PATH. Check that the route advertised onward has the leading AS_PATH part followed by AS4_PATH, with the AS_PATH length.

### RFC6793-AS4OLD-18

**A valid AS_CONFED_SEQUENCE or AS_CONFED_SET segment is prepended if it leads the AS_PATH or touches a prepended segment.**

> "Note that a valid
> AS_CONFED_SEQUENCE or AS_CONFED_SET path segment SHALL be prepended
> if it is either the leading path segment or is adjacent to a path
> segment that is prepended." — §4.2.3, `rfc6793.txt:359-362`

- Strength: must. Class: end-to-end.
- Check idea: Send an UPDATE message with a Confederation segment at the head of AS_PATH and an AS4_PATH attribute. Check that the constructed AS path holds this Confederation segment.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 and §2 (the introduction and the keywords), §5 (communities), §6 (error handling, level 3), §7 (the transition), and §8 to §12 (manageability, IANA, security, acknowledgements and references).

**Parts of the in-scope sections that state no behavior of a speaker**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc6793.txt:93`: section title.
- `rfc6793.txt:95-98`: definition of OLD and NEW BGP speaker, no behavior.
- `rfc6793.txt:100-103`: statement of where BGP carries AS numbers, background.
- `rfc6793.txt:110-118`, `rfc6793.txt:167-174`, `rfc6793.txt:217-230`, `rfc6793.txt:275-286`, `rfc6793.txt:332-342`: page footers, headers and blank lines.
- `rfc6793.txt:179-181`, `rfc6793.txt:206-208`, `rfc6793.txt:267`: section titles.
- `rfc6793.txt:212-213`: explanation that an AS with NEW speakers needs no globally unique two-octet AS number; the rule is in RFC6793-AS4OLD-2.
- `rfc6793.txt:244-246`: rationale for AS_TRANS (path length, later update).
- `rfc6793.txt:255-257`: rationale (the attribute helps to preserve the AS numbers).
- `rfc6793.txt:287-294`: note on a route that crossed only OLD speakers; explanation.
- `rfc6793.txt:296-307`: note that the AS path may not be reconstructable; informative.
