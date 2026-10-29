# RFC 5492 (Capabilities Advertisement with BGP-4) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC5492-*` · **Stands on:** [bgp/standards.md](../../protocol/bgp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 5492, of February 2009, Draft Standard: the Capabilities Optional Parameter of the OPEN message. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc5492.txt`](../../../../../../standards/RFC/rfc5492.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc5492.txt>.

The family of documents and the in-scope set are in [`bgp/standards.md`](../../protocol/bgp/standards.md). The features these statements build are in [`bgp/features.md`](../../protocol/bgp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`bgp/coverage.md`](../../model/bgp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc5492.txt:690-693` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: the whole document. One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC5492-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure, and an event paragraph of a state of the Finite State Machine, is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of a message on the TCP connection, the presence, absence or order of a message, or a connection that opens or closes), `end-to-end` (what a speaker accepts, installs, selects or ignores, seen in what it advertises afterwards or in its routing table), `error-signal` (a NOTIFICATION message, or a connection that a speaker closes because of an error), `internal` (state inside a speaker: a state of the Finite State Machine, a timer, a counter, a RIB, a session attribute), `encoding` (the exact bit layout, sizes, byte order).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC5492-CAPOV-1](#rfc5492-capov-1) | The base BGP-4 rule is that a speaker ends the peering when an OPEN message holds an unrecognized Optional Parameter. |
| [RFC5492-CAPOV-2](#rfc5492-capov-2) | Two speakers that support this document can peer despite unrecognized capabilities, if they support the required ones. |
| [RFC5492-CAPOV-3](#rfc5492-capov-3) | A speaker that supports capabilities advertisement may include the Capabilities Optional Parameter in its OPEN message. |
| [RFC5492-CAPOV-4](#rfc5492-capov-4) | The Capabilities parameter lists the capabilities that the speaker supports. |
| [RFC5492-CAPOV-5](#rfc5492-capov-5) | A speaker learns the capabilities of its peer from the Capabilities Optional Parameter in the OPEN message of the peer. |
| [RFC5492-CAPOV-6](#rfc5492-capov-6) | A speaker uses a capability only when both peers advertised it. |
| [RFC5492-CAPOV-7](#rfc5492-capov-7) | A speaker learns that its peer lacks capabilities support from a NOTIFICATION message with Unsupported Optional Parameter. |
| [RFC5492-CAPOV-8](#rfc5492-capov-8) | After that NOTIFICATION message, the speaker tries again without the Capabilities Optional Parameter. |
| [RFC5492-CAPOV-9](#rfc5492-capov-9) | A speaker may send a NOTIFICATION message and end the peering when the peer lacks a capability that the speaker supports. |
| [RFC5492-CAPOV-10](#rfc5492-capov-10) | That NOTIFICATION message has the Error Subcode Unsupported Capability. |
| [RFC5492-CAPOV-11](#rfc5492-capov-11) | The NOTIFICATION message holds the capability or capabilities that cause it. |
| [RFC5492-CAPOV-12](#rfc5492-capov-12) | The decision to send the message and to end the peering is local to the speaker. |
| [RFC5492-CAPOV-13](#rfc5492-capov-13) | An ended peering is not set up again automatically. |
| [RFC5492-CAPOV-14](#rfc5492-capov-14) | A speaker ignores a capability that it does not support or recognize. |
| [RFC5492-CAPOV-15](#rfc5492-capov-15) | The speaker sends no Unsupported Capability NOTIFICATION message and does not end the session for an unsupported capability. |
| [RFC5492-CAPPAR-1](#rfc5492-cappar-1) | The parameter type of the Capabilities Optional Parameter is 2. |
| [RFC5492-CAPPAR-2](#rfc5492-cappar-2) | The parameter conveys the list of capabilities of the speaker, with the Optional Parameter encoding of RFC 4271. |
| [RFC5492-CAPPAR-3](#rfc5492-cappar-3) | The parameter holds one or more triples of Capability Code, Capability Length and Capability Value. |
| [RFC5492-CAPPAR-4](#rfc5492-cappar-4) | The Capability Code and Capability Length are one octet each, and the Capability Value is variable. |
| [RFC5492-CAPPAR-5](#rfc5492-cappar-5) | The Capability Code is a one-octet unsigned integer that identifies the capability. |
| [RFC5492-CAPPAR-6](#rfc5492-cappar-6) | The Capability Length is a one-octet unsigned integer with the length of the Capability Value in octets. |
| [RFC5492-CAPPAR-7](#rfc5492-cappar-7) | The Capability Value is variable and its meaning depends on the Capability Code. |
| [RFC5492-CAPPAR-8](#rfc5492-cappar-8) | A speaker does not send two instances with the same code, length and value. |
| [RFC5492-CAPPAR-9](#rfc5492-cappar-9) | A speaker accepts several identical instances of a capability. |
| [RFC5492-CAPPAR-10](#rfc5492-cappar-10) | A speaker may include several instances of a capability with a non-zero length and different values. |
| [RFC5492-CAPPAR-11](#rfc5492-cappar-11) | The document that defines a capability describes how several instances of it are processed. |
| [RFC5492-CAPPAR-12](#rfc5492-cappar-12) | A speaker includes the Capabilities Optional Parameter in the OPEN message only once. |
| [RFC5492-CAPPAR-13](#rfc5492-cappar-13) | A speaker lists several capabilities as TLVs in one Capabilities Optional Parameter. |
| [RFC5492-CAPPAR-14](#rfc5492-cappar-14) | A speaker accepts an OPEN message with several Capabilities Optional Parameters. |
| [RFC5492-CAPPAR-15](#rfc5492-cappar-15) | A speaker processes the capabilities the same way in one parameter or in several parameters. |
| [RFC5492-CAPERR-1](#rfc5492-caperr-1) | The Error Subcode Unsupported Capability has the value 7. |
| [RFC5492-CAPERR-2](#rfc5492-caperr-2) | The Data field of the NOTIFICATION message lists the capabilities that cause it. |
| [RFC5492-CAPERR-3](#rfc5492-caperr-3) | Each capability in the Data field has the encoding that it has in the OPEN message. |
| [RFC5492-CAPERR-4](#rfc5492-caperr-4) | The Unsupported Capability NOTIFICATION message tells that the peer lacks a required capability. |
| [RFC5492-CAPERR-5](#rfc5492-caperr-5) | A speaker does not use the NOTIFICATION message for a capability that it does not understand. |
| [RFC5492-CAPERR-6](#rfc5492-caperr-6) | A speaker ignores a capability that it does not understand. |

## CAPOV: Overview of operations, with the introduction

### RFC5492-CAPOV-1

**The base BGP-4 rule is that a speaker ends the peering when an OPEN message holds an unrecognized Optional Parameter.**

> "The base BGP-4 specification [RFC4271] requires that when a BGP
> speaker receives an OPEN message with one or more unrecognized
> Optional Parameters, the speaker must terminate the BGP peering.
> This complicates the introduction of new capabilities in BGP." — §1, `rfc5492.txt:65-68`

- Strength: description. Class: error-signal.
- Check idea: Send an OPEN message with an unrecognized Optional Parameter to a speaker without capabilities support. Observe that it closes the peering.

### RFC5492-CAPOV-2

**Two speakers that support this document can peer despite unrecognized capabilities, if they support the required ones.**

> "This specification defines an Optional Parameter and processing rules
> that allow BGP speakers to communicate capabilities in an OPEN
> message.  A pair of BGP speakers that supports this specification can
> establish the peering even when presented with unrecognized
> capabilities, so long as all capabilities required to support the
> peering are supported." — §1, `rfc5492.txt:70-75`

- Strength: description. Class: end-to-end.
- Check idea: Send an OPEN message with an unknown capability and all required capabilities. Observe that the peering reaches Established.

### RFC5492-CAPOV-3

**A speaker that supports capabilities advertisement may include the Capabilities Optional Parameter in its OPEN message.**

> "When a BGP speaker [RFC4271] that supports capabilities advertisement
> sends an OPEN message to its BGP peer, the message MAY include an
> Optional Parameter, called Capabilities.  The parameter lists the
> capabilities supported by the speaker." — §3, `rfc5492.txt:85-88`

- Strength: may. Class: wire.
- Check idea: Start a session. Observe that the OPEN message may hold a Capabilities Optional Parameter.

### RFC5492-CAPOV-4

**The Capabilities parameter lists the capabilities that the speaker supports.**

> "Optional Parameter, called Capabilities.  The parameter lists the
> capabilities supported by the speaker." — §3, `rfc5492.txt:87-88`

- Strength: description. Class: wire.
- Check idea: Capture the OPEN message. Observe that each supported capability is in the Capabilities Optional Parameter.

### RFC5492-CAPOV-5

**A speaker learns the capabilities of its peer from the Capabilities Optional Parameter in the OPEN message of the peer.**

> "A BGP speaker determines the capabilities supported by its peer by
> examining the list of capabilities present in the Capabilities
> Optional Parameter carried by the OPEN message that the speaker
> receives from the peer." — §3, `rfc5492.txt:90-93`

- Strength: description. Class: internal.
- Check idea: Send an OPEN message with a capability. Observe that the speaker acts on the capability.

### RFC5492-CAPOV-6

**A speaker uses a capability only when both peers advertised it.**

> "A BGP speaker that supports a particular capability may use this
> capability with its peer after the speaker determines (as described
> above) that the peer supports this capability.  Simply put, a given
> capability can be used on a peering if that capability has been
> advertised by both peers.  If either peer has not advertised it, the
> capability cannot be used." — §3, `rfc5492.txt:95-100`

- Strength: may. Class: end-to-end.
- Check idea: Advertise a capability from one side only. Observe that neither speaker uses it.

### RFC5492-CAPOV-7

**A speaker learns that its peer lacks capabilities support from a NOTIFICATION message with Unsupported Optional Parameter.**

> "A BGP speaker determines that its peer doesn't support capabilities
> advertisement if, in response to an OPEN message that carries the
> Capabilities Optional Parameter, the speaker receives a NOTIFICATION
> message with the Error Subcode set to Unsupported Optional Parameter." — §3, `rfc5492.txt:102-105`

- Strength: description. Class: internal.
- Check idea: Send an OPEN message with capabilities to a peer that answers with that NOTIFICATION message. Observe that the speaker marks the peer as without capabilities support.

### RFC5492-CAPOV-8

**After that NOTIFICATION message, the speaker tries again without the Capabilities Optional Parameter.**

> "not a new requirement.)  In this case, the speaker SHOULD attempt to
> re-establish a BGP connection with the peer without sending to the
> peer the Capabilities Optional Parameter." — §3, `rfc5492.txt:107-109`

- Strength: should. Class: wire.
- Check idea: Answer an OPEN message with the NOTIFICATION message Unsupported Optional Parameter. Observe a new connection and an OPEN message without the Capabilities Optional Parameter.

### RFC5492-CAPOV-9

**A speaker may send a NOTIFICATION message and end the peering when the peer lacks a capability that the speaker supports.**

> "If a BGP speaker that supports a certain capability determines that
> its peer doesn't support this capability, the speaker MAY send a
> NOTIFICATION message to the peer and terminate peering (see Section
> "Extensions to Error Handling" for more details).  For example, a BGP" — §3, `rfc5492.txt:119-122`

- Strength: may. Class: error-signal.
- Check idea: Send an OPEN message without a capability that the speaker needs. Observe whether the speaker sends a NOTIFICATION message and closes.

### RFC5492-CAPOV-10

**That NOTIFICATION message has the Error Subcode Unsupported Capability.**

> "Multiprotocol Extensions for BGP-4 [RFC4760].  The Error Subcode in
> the NOTIFICATION message is then set to Unsupported Capability.  The" — §3, `rfc5492.txt:125-126`

- Strength: description. Class: error-signal.
- Check idea: Trigger the NOTIFICATION message. Observe subcode 7 in it.

### RFC5492-CAPOV-11

**The NOTIFICATION message holds the capability or capabilities that cause it.**

> "message MUST contain the capability or capabilities that cause the
> speaker to send the message.  The decision to send the message and" — §3, `rfc5492.txt:127-128`

- Strength: must. Class: error-signal.
- Check idea: Trigger the NOTIFICATION message. Observe the capability in its Data field.

### RFC5492-CAPOV-12

**The decision to send the message and to end the peering is local to the speaker.**

> "speaker to send the message.  The decision to send the message and
> terminate the peering is local to the speaker.  If terminated, such" — §3, `rfc5492.txt:128-129`

- Strength: description. Class: internal.
- Check idea: Configure the speaker with and without the need for the capability. Observe that only the local decision changes the result.

### RFC5492-CAPOV-13

**An ended peering is not set up again automatically.**

> "terminate the peering is local to the speaker.  If terminated, such
> peering SHOULD NOT be re-established automatically." — §3, `rfc5492.txt:129-130`

- Strength: should not. Class: wire.
- Check idea: After the NOTIFICATION message, wait. Observe that the speaker opens no new BGP connection.

### RFC5492-CAPOV-14

**A speaker ignores a capability that it does not support or recognize.**

> "If a BGP speaker receives from its peer a capability that it does not
> itself support or recognize, it MUST ignore that capability.  In" — §3, `rfc5492.txt:132-133`

- Strength: must. Class: end-to-end.
- Check idea: Send an OPEN message with an unknown capability. Observe that the speaker proceeds as if it were not there.

### RFC5492-CAPOV-15

**The speaker sends no Unsupported Capability NOTIFICATION message and does not end the session for an unsupported capability.**

> "itself support or recognize, it MUST ignore that capability.  In
> particular, the Unsupported Capability NOTIFICATION message MUST NOT
> be generated and the BGP session MUST NOT be terminated in response
> to reception of a capability that is not supported by the local
> speaker." — §3, `rfc5492.txt:133-137`

- Strength: must not. Class: error-signal.
- Check idea: Send an OPEN message with an unsupported capability. Observe no NOTIFICATION message and an Established session.

## CAPPAR: The Capabilities Optional Parameter

### RFC5492-CAPPAR-1

**The parameter type of the Capabilities Optional Parameter is 2.**

> "of [RFC4271].  The parameter type of the Capabilities Optional
> Parameter is 2." — §4, `rfc5492.txt:144-145`

- Strength: description. Class: encoding.
- Check idea: Capture an OPEN message. Observe Parameter Type 2 for the Capabilities parameter.

### RFC5492-CAPPAR-2

**The parameter conveys the list of capabilities of the speaker, with the Optional Parameter encoding of RFC 4271.**

> "This is an Optional Parameter that is used by a BGP speaker to convey
> to its BGP peer the list of capabilities supported by the speaker.
> The encoding of BGP Optional Parameters is specified in Section 4.2
> of [RFC4271].  The parameter type of the Capabilities Optional" — §4, `rfc5492.txt:141-144`

- Strength: description. Class: encoding.
- Check idea: Capture an OPEN message. Observe Parameter Type, Parameter Length and Parameter Value around the capabilities.

### RFC5492-CAPPAR-3

**The parameter holds one or more triples of Capability Code, Capability Length and Capability Value.**

> "The parameter contains one or more triples <Capability Code,
> Capability Length, Capability Value>, where each triple is encoded as" — §4, `rfc5492.txt:147-148`

- Strength: description. Class: encoding.
- Check idea: Capture an OPEN message. Observe at least one triple in the parameter.

### RFC5492-CAPPAR-4

**The Capability Code and Capability Length are one octet each, and the Capability Value is variable.**

> "| Capability Code (1 octet)    |" — §4, `rfc5492.txt:152` and
> "| Capability Length (1 octet)  |" — §4, `rfc5492.txt:154` and
> "| Capability Value (variable)  |" — §4, `rfc5492.txt:156`

- Strength: description. Class: encoding.
- Check idea: Capture a capability. Check the order and the widths of the three fields.

### RFC5492-CAPPAR-5

**The Capability Code is a one-octet unsigned integer that identifies the capability.**

> "Capability Code is a one-octet unsigned binary integer that
> unambiguously identifies individual capabilities." — §4, `rfc5492.txt:164-165`

- Strength: description. Class: encoding.
- Check idea: Capture the multiprotocol capability. Observe Capability Code 1 in one octet.

### RFC5492-CAPPAR-6

**The Capability Length is a one-octet unsigned integer with the length of the Capability Value in octets.**

> "Capability Length is a one-octet unsigned binary integer that
> contains the length of the Capability Value field in octets." — §4, `rfc5492.txt:177-178`

- Strength: description. Class: encoding.
- Check idea: Capture a capability. Observe that the length equals the octets of the value.

### RFC5492-CAPPAR-7

**The Capability Value is variable and its meaning depends on the Capability Code.**

> "Capability Value is a variable-length field that is interpreted
> according to the value of the Capability Code field." — §4, `rfc5492.txt:182-183`

- Strength: description. Class: encoding.
- Check idea: Capture capabilities with different codes. Observe values with different layouts.

### RFC5492-CAPPAR-8

**A speaker does not send two instances with the same code, length and value.**

> "BGP speakers SHOULD NOT include more than one instance of a
> capability with the same Capability Code, Capability Length, and
> Capability Value.  Note, however, that processing of multiple" — §4, `rfc5492.txt:185-187`

- Strength: should not. Class: wire.
- Check idea: Capture an OPEN message. Observe no repeated identical capability.

### RFC5492-CAPPAR-9

**A speaker accepts several identical instances of a capability.**

> "Capability Value.  Note, however, that processing of multiple
> instances of such capability does not require special handling, as
> additional instances do not change the meaning of the announced
> capability; thus, a BGP speaker MUST be prepared to accept such
> multiple instances." — §4, `rfc5492.txt:187-191`

- Strength: must. Class: end-to-end.
- Check idea: Send an OPEN message with the same capability twice. Observe that the speaker accepts it and treats it as one capability.

### RFC5492-CAPPAR-10

**A speaker may include several instances of a capability with a non-zero length and different values.**

> "BGP speakers MAY include more than one instance of a capability (as
> identified by the Capability Code) with non-zero Capability Length
> field, but with different Capability Value and either the same or
> different Capability Length.  Processing of these capability" — §4, `rfc5492.txt:193-196`

- Strength: may. Class: wire.
- Check idea: Configure two values for one capability code. Observe two instances in the OPEN message.

### RFC5492-CAPPAR-11

**The document that defines a capability describes how several instances of it are processed.**

> "different Capability Length.  Processing of these capability
> instances is specific to the Capability Code and MUST be described in
> the document introducing the new capability." — §4, `rfc5492.txt:196-198`

- Strength: must. Class: internal.
- Check idea: Check the definition of a capability that allows several instances. Observe the processing rule.

### RFC5492-CAPPAR-12

**A speaker includes the Capabilities Optional Parameter in the OPEN message only once.**

> "The Capabilities Optional Parameter (OPEN Optional Parameter Type 2)
> SHOULD only be included in the OPEN message once.  If the BGP speaker" — §4, `rfc5492.txt:200-201`

- Strength: should. Class: wire.
- Check idea: Capture an OPEN message with several capabilities. Observe one Capabilities Optional Parameter.

### RFC5492-CAPPAR-13

**A speaker lists several capabilities as TLVs in one Capabilities Optional Parameter.**

> "SHOULD only be included in the OPEN message once.  If the BGP speaker
> wishes to include multiple capabilities in the OPEN message, it
> SHOULD do so as discussed above -- by listing all those capabilities
> as TLVs within a single Capabilities Optional Parameter.  However," — §4, `rfc5492.txt:201-204`

- Strength: should. Class: wire.
- Check idea: Capture an OPEN message with several capabilities. Observe all of them in one parameter.

### RFC5492-CAPPAR-14

**A speaker accepts an OPEN message with several Capabilities Optional Parameters.**

> "as TLVs within a single Capabilities Optional Parameter.  However,
> for backward compatibility, a BGP speaker MUST be prepared to receive
> an OPEN message that contains multiple Capabilities Optional
> Parameters, each of which contains one or more capabilities TLVs." — §4, `rfc5492.txt:204-207`

- Strength: must. Class: end-to-end.
- Check idea: Send an OPEN message with two Capabilities Optional Parameters. Observe that the speaker accepts both.

### RFC5492-CAPPAR-15

**A speaker processes the capabilities the same way in one parameter or in several parameters.**

> "The set of capabilities should be processed in the same way in either
> case, whether it is enumerated within a single Capabilities Optional
> Parameter of the OPEN message or split across multiple Capabilities
> Optional Parameters." — §4, `rfc5492.txt:208-211`

- Strength: description. Class: end-to-end.
- Check idea: Send the same capabilities in one parameter and in two. Observe the same behavior.

## CAPERR: Extensions to error handling

### RFC5492-CAPERR-1

**The Error Subcode Unsupported Capability has the value 7.**

> "This document defines a new Error Subcode, Unsupported Capability.
> The value of this Subcode is 7.  The Data field in the NOTIFICATION" — §5, `rfc5492.txt:215-216`

- Strength: description. Class: encoding.
- Check idea: Trigger the NOTIFICATION message. Observe Error Subcode 7.

### RFC5492-CAPERR-2

**The Data field of the NOTIFICATION message lists the capabilities that cause it.**

> "The value of this Subcode is 7.  The Data field in the NOTIFICATION
> message MUST list the set of capabilities that causes the speaker to
> send the message.  Each such capability is encoded in the same way as" — §5, `rfc5492.txt:216-218`

- Strength: must. Class: error-signal.
- Check idea: Trigger the NOTIFICATION message. Observe the capabilities in its Data field.

### RFC5492-CAPERR-3

**Each capability in the Data field has the encoding that it has in the OPEN message.**

> "send the message.  Each such capability is encoded in the same way as
> it would be encoded in the OPEN message." — §5, `rfc5492.txt:218-219`

- Strength: description. Class: encoding.
- Check idea: Compare a capability in the Data field with the same capability in the OPEN message. Observe the same code, length and value.

### RFC5492-CAPERR-4

**The Unsupported Capability NOTIFICATION message tells that the peer lacks a required capability.**

> "As explained in the "Overview of Operations" section, the Unsupported
> Capability NOTIFICATION is a way for a BGP speaker to complain that
> its peer does not support a required capability without which the" — §5, `rfc5492.txt:231-233`

- Strength: description. Class: error-signal.
- Check idea: Remove a required capability from the OPEN message of the peer. Observe the NOTIFICATION message.

### RFC5492-CAPERR-5

**A speaker does not use the NOTIFICATION message for a capability that it does not understand.**

> "peering cannot proceed.  It MUST NOT be used when a BGP speaker
> receives a capability that it does not understand; such capabilities" — §5, `rfc5492.txt:234-235`

- Strength: must not. Class: error-signal.
- Check idea: Send an OPEN message with an unknown capability. Observe no Unsupported Capability NOTIFICATION message.

### RFC5492-CAPERR-6

**A speaker ignores a capability that it does not understand.**

> "receives a capability that it does not understand; such capabilities
> MUST be ignored." — §5, `rfc5492.txt:235-236`

- Strength: must. Class: end-to-end.
- Check idea: Send an OPEN message with an unknown capability. Observe that the speaker proceeds as if it were not there.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §6 to §9 (IANA, security, acknowledgements and references).

**Parts of the in-scope sections that state no behavior of a speaker**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- 63-64, 77-81 (headings, requirements language).
- 111-118, 167-174, 220-230 (blank lines, page breaks, headers).
- 122-125 (example of a speaker that needs Multiprotocol Extensions; the subcode is in an entry).
- 139-140 (heading and blank).
- 149-151, 157-163, 166, 175-176, 180-181, 184 (figure, field list, blank).
- 212-214, 237 (blank, heading).
