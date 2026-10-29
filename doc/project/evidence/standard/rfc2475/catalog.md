# RFC 2475 (An Architecture for Differentiated Services) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC2475-*` · **Stands on:** [diffserv/standards.md](../../protocol/diffserv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 2475, of December 1998, Informational: the architecture of Differentiated Services. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc2475.txt`](../../../../../../standards/RFC/rfc2475.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc2475.txt>.

The family of documents and the in-scope set are in [`diffserv/standards.md`](../../protocol/diffserv/standards.md). The features these statements build are in [`diffserv/features.md`](../../protocol/diffserv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`diffserv/coverage.md`](../../model/diffserv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc2475.txt:120-123` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §2.3.1 to §2.3.3 (the classifiers, the traffic profiles and the traffic conditioners). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC2475-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (the DSCP or another field of the IP header of a packet that a node sends, or the presence or absence of a packet), `end-to-end` (what happens to the packets of a traffic stream: which are forwarded, dropped, delayed or reordered, at which rate), `error-signal` (what a node does with a packet that has an unknown or an improperly mapped DSCP), `internal` (state inside a node: a token bucket, a meter parameter, a classifier rule, a queue), `encoding` (the exact bit layout of the DS field and the codepoints).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC2475-CLS-1](#rfc2475-cls-1) | The classifier selects packets of a traffic stream by the content of a part of the packet header. |
| [RFC2475-CLS-2](#rfc2475-cls-2) | The BA classifier classifies packets by the DS codepoint only. |
| [RFC2475-CLS-3](#rfc2475-cls-3) | The MF classifier selects packets by the value of a combination of one or more header fields. |
| [RFC2475-CLS-4](#rfc2475-cls-4) | The classifier steers the packets that match a rule to an element of a traffic conditioner. |
| [RFC2475-CLS-5](#rfc2475-cls-5) | Management configures the classifier according to the TCA. |
| [RFC2475-CLS-6](#rfc2475-cls-6) | The classifier authenticates the information that it uses to classify a packet. |
| [RFC2475-CLS-7](#rfc2475-cls-7) | An MF classifier that reads transport-layer fields may misclassify the fragments after the first fragment. |
| [RFC2475-PROF-1](#rfc2475-prof-1) | A traffic profile specifies the temporal properties of the traffic stream that a classifier selects. |
| [RFC2475-PROF-2](#rfc2475-prof-2) | A traffic profile gives rules that decide whether a packet is in-profile or out-of-profile. |
| [RFC2475-PROF-3](#rfc2475-prof-3) | A profile with a token bucket measures all packets with the named codepoint against a token bucket of rate r and burst size b. |
| [RFC2475-PROF-4](#rfc2475-prof-4) | A packet is out-of-profile in the token bucket example when it arrives with insufficient tokens in the bucket. |
| [RFC2475-PROF-5](#rfc2475-prof-5) | A profile can define more than two levels of conformance and the traffic conditioner enforces them. |
| [RFC2475-PROF-6](#rfc2475-prof-6) | The traffic conditioner may apply different conditioning actions or different accounting actions to in-profile and out-of-profile packets. |
| [RFC2475-PROF-7](#rfc2475-prof-7) | In-profile packets may enter the DS domain without further conditioning or with a changed DS codepoint. |
| [RFC2475-PROF-8](#rfc2475-prof-8) | The DS codepoint of an in-profile packet changes when it is set to a non-Default value for the first time or when the packet enters a DS domain with a different PHB group or mapping policy. |
| [RFC2475-PROF-9](#rfc2475-prof-9) | The traffic conditioner may queue, discard, re-mark or forward unchanged an out-of-profile packet. |
| [RFC2475-PROF-10](#rfc2475-prof-10) | Out-of-profile packets may map to a behavior aggregate that is inferior in forwarding performance to the BA of the in-profile packets. |
| [RFC2475-PROF-11](#rfc2475-prof-11) | A traffic profile is an optional component of a TCA. |
| [RFC2475-COND-1](#rfc2475-cond-1) | A traffic conditioner may contain a meter, a marker, a shaper and a dropper. |
| [RFC2475-COND-2](#rfc2475-cond-2) | The classifier selects a traffic stream and steers its packets to a logical instance of a traffic conditioner. |
| [RFC2475-COND-3](#rfc2475-cond-3) | The meter measures the traffic stream against a traffic profile where a profile applies. |
| [RFC2475-COND-4](#rfc2475-cond-4) | The state of the meter for a packet may affect the marking, dropping or shaping action. |
| [RFC2475-COND-5](#rfc2475-cond-5) | The DS codepoint of each packet that leaves the traffic conditioner of a DS boundary node is set to an appropriate value. |
| [RFC2475-COND-6](#rfc2475-cond-6) | A traffic conditioner may lack some of the four elements. |
| [RFC2475-COND-7](#rfc2475-cond-7) | When no traffic profile is in effect, packets may pass through only a classifier and a marker. |
| [RFC2475-METER-1](#rfc2475-meter-1) | The meter measures the temporal properties of the packets that a classifier selects against the traffic profile of the TCA. |
| [RFC2475-METER-2](#rfc2475-meter-2) | The meter passes state information to the other conditioning functions to trigger an action for each in-profile or out-of-profile packet. |
| [RFC2475-MARK-1](#rfc2475-mark-1) | The marker sets the DS field of a packet to a codepoint and so adds the packet to a behavior aggregate. |
| [RFC2475-MARK-2](#rfc2475-mark-2) | The marker sets all packets to one codepoint, or sets a packet to one of a set of codepoints of a PHB group by the state of a meter. |
| [RFC2475-MARK-3](#rfc2475-mark-3) | A marker that changes the codepoint of a packet re-marks the packet. |
| [RFC2475-SHAPE-1](#rfc2475-shape-1) | The shaper delays some or all packets of a traffic stream to bring the stream into compliance with a traffic profile. |
| [RFC2475-SHAPE-2](#rfc2475-shape-2) | The shaper usually has a finite buffer and may discard packets when the buffer cannot hold the delayed packets. |
| [RFC2475-DROP-1](#rfc2475-drop-1) | The dropper discards some or all packets of a traffic stream to bring the stream into compliance with a traffic profile. |
| [RFC2475-DROP-2](#rfc2475-drop-2) | A dropper can be a shaper with a buffer of zero or a few packets. |

## CLS: Classifiers

### RFC2475-CLS-1

**The classifier selects packets of a traffic stream by the content of a part of the packet header.**

> "Packet classifiers select packets in a traffic stream based on the
> content of some portion of the packet header." — §2.3.1, `rfc2475.txt:762-763`

- Strength: description. Class: end-to-end.
- Check idea: Send a traffic stream with different header values to the classifier. Observe that the classifier selects only the packets whose header content matches its rule.

### RFC2475-CLS-2

**The BA classifier classifies packets by the DS codepoint only.**

> "The BA (Behavior Aggregate) Classifier classifies
> packets based on the DS codepoint only." — §2.3.1, `rfc2475.txt:764-765`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with the same DSCP and different addresses, ports and protocol to the BA classifier. Observe that it gives all of them the same class. Change the DSCP and observe that the class changes.

### RFC2475-CLS-3

**The MF classifier selects packets by the value of a combination of one or more header fields.**

> "The MF (Multi-Field)
> classifier selects packets based on the value of a combination of one
> or more header fields, such as source address, destination address,
> DS field, protocol ID, source port and destination port numbers, and
> other information such as incoming interface." — §2.3.1, `rfc2475.txt:765-769`

- Strength: description. Class: end-to-end.
- Check idea: Send packets that differ in one field at a time (source address, destination address, DS field, protocol, source port, destination port, incoming interface) to the MF classifier. Observe that a rule on the combination selects only the packets that match all its fields.

### RFC2475-CLS-4

**The classifier steers the packets that match a rule to an element of a traffic conditioner.**

> "Classifiers are used to "steer" packets matching some specified rule
> to an element of a traffic conditioner for further processing." — §2.3.1, `rfc2475.txt:771-772`

- Strength: description. Class: end-to-end.
- Check idea: Send matching and non-matching packets to the classifier. Observe that only the matching packets reach the conditioner element that the rule names.

### RFC2475-CLS-5

**Management configures the classifier according to the TCA.**

> "Classifiers must be configured by some management procedure in
> accordance with the appropriate TCA." — §2.3.1, `rfc2475.txt:773-774`

- Strength: must. Class: internal.
- Check idea: Configure the classifier rules from a TCA by a management action. Observe that the classifier selects the packets that the TCA names and no others.

### RFC2475-CLS-6

**The classifier authenticates the information that it uses to classify a packet.**

> "The classifier should authenticate the information which it uses to
> classify the packet (see Sec. 6)." — §2.3.1, `rfc2475.txt:776-777`

- Strength: should. Class: end-to-end.
- Check idea: Send packets whose classification information is not authentic to the classifier. Observe whether the classifier refuses to use that information.

### RFC2475-CLS-7

**An MF classifier that reads transport-layer fields may misclassify the fragments after the first fragment.**

> "Note that in the event of upstream packet fragmentation, MF
> classifiers which examine the contents of transport-layer header
> fields may incorrectly classify packet fragments subsequent to the
> first." — §2.3.1, `rfc2475.txt:779-782`

- Strength: may. Class: end-to-end.
- Check idea: Send a fragmented packet to an MF classifier with a rule on a transport port. Observe the class that the classifier gives to the first fragment and to each later fragment.

## PROF: Traffic profiles

### RFC2475-PROF-1

**A traffic profile specifies the temporal properties of the traffic stream that a classifier selects.**

> "A traffic profile specifies the temporal properties of a traffic
> stream selected by a classifier." — §2.3.2, `rfc2475.txt:798-799`

- Strength: description. Class: internal.
- Check idea: Configure a traffic profile for a classified stream. Observe that the profile applies only to the packets that the classifier selects.

### RFC2475-PROF-2

**A traffic profile gives rules that decide whether a packet is in-profile or out-of-profile.**

> "It provides rules for determining
> whether a particular packet is in-profile or out-of-profile." — §2.3.2, `rfc2475.txt:799-800`

- Strength: description. Class: end-to-end.
- Check idea: Send a stream that conforms to the profile and a stream that exceeds it. Observe that the traffic conditioner treats the packets of the first as in-profile and the excess packets of the second as out-of-profile.

### RFC2475-PROF-3

**A profile with a token bucket measures all packets with the named codepoint against a token bucket of rate r and burst size b.**

> "The above profile indicates that all packets marked with DS codepoint
> X should be measured against a token bucket meter with rate r and
> burst size b." — §2.3.2, `rfc2475.txt:805-808`

- Strength: description. Class: internal.
- Check idea: Configure the profile "codepoint X, token bucket r, b". Send packets with codepoint X and with other codepoints. Observe that only the packets with codepoint X are measured against the token bucket.

### RFC2475-PROF-4

**A packet is out-of-profile in the token bucket example when it arrives with insufficient tokens in the bucket.**

> "In this example out-of-profile packets are those
> packets in the traffic stream which arrive when insufficient tokens
> are available in the bucket." — §2.3.2, `rfc2475.txt:807-810`

- Strength: description. Class: end-to-end.
- Check idea: Send a burst larger than the burst size b at a rate above r. Observe that the packets that arrive when the bucket has too few tokens are out-of-profile and the others are in-profile.

### RFC2475-PROF-5

**A profile can define more than two levels of conformance and the traffic conditioner enforces them.**

> "The concept of in- and out-of-profile
> can be extended to more than two levels, e.g., multiple levels of
> conformance with a profile may be defined and enforced." — §2.3.2, `rfc2475.txt:809-811`

- Strength: may. Class: end-to-end.
- Check idea: Configure a profile with more than two levels of conformance. Send a stream that exceeds each level in turn. Observe that the traffic conditioner distinguishes each level.

### RFC2475-PROF-6

**The traffic conditioner may apply different conditioning actions or different accounting actions to in-profile and out-of-profile packets.**

> "Different conditioning actions may be applied to the in-profile
> packets and out-of-profile packets, or different accounting actions
> may be triggered." — §2.3.2, `rfc2475.txt:813-815`

- Strength: may. Class: end-to-end.
- Check idea: Send in-profile and out-of-profile packets. Observe that the traffic conditioner applies a different action to the two kinds of packet.

### RFC2475-PROF-7

**In-profile packets may enter the DS domain without further conditioning or with a changed DS codepoint.**

> "In-profile packets may be allowed to enter the DS
> domain without further conditioning; or, alternatively, their DS
> codepoint may be changed." — §2.3.2, `rfc2475.txt:815-817`

- Strength: may. Class: wire.
- Check idea: Send in-profile packets through the DS boundary node. Observe the DSCP of the packets at the output and compare it with the DSCP at the input.

### RFC2475-PROF-8

**The DS codepoint of an in-profile packet changes when it is set to a non-Default value for the first time or when the packet enters a DS domain with a different PHB group or mapping policy.**

> "The latter happens when the DS codepoint
> is set to a non-Default value for the first time [DSFIELD], or when
> the packets enter a DS domain that uses a different PHB group or
> codepoint->PHB mapping policy for this traffic stream." — §2.3.2, `rfc2475.txt:817-820`

- Strength: description. Class: wire.
- Check idea: Send packets with the Default DSCP to a DS boundary node that must set a non-Default DSCP. Send packets to a node that maps the codepoint to a different PHB. Observe the DSCP at the output in each case.

### RFC2475-PROF-9

**The traffic conditioner may queue, discard, re-mark or forward unchanged an out-of-profile packet.**

> "Out-of-
> profile packets may be queued until they are in-profile (shaped),
> discarded (policed), marked with a new codepoint (re-marked), or
> forwarded unchanged while triggering some accounting procedure." — §2.3.2, `rfc2475.txt:820-823`

- Strength: may. Class: end-to-end.
- Check idea: Send out-of-profile packets to a conditioner that is set to shape, to police, to re-mark, or to count. Observe that the packets are delayed until in-profile, dropped, sent with a new DSCP, or forwarded unchanged with a count.

### RFC2475-PROF-10

**Out-of-profile packets may map to a behavior aggregate that is inferior in forwarding performance to the BA of the in-profile packets.**

> "Out-of-profile packets may be mapped to one or more behavior
> aggregates that are "inferior" in some dimension of forwarding
> performance to the BA into which in-profile packets are mapped." — §2.3.2, `rfc2475.txt:824-826`

- Strength: may. Class: wire.
- Check idea: Send in-profile and out-of-profile packets through a conditioner that re-marks the excess. Observe that the out-of-profile packets leave with a DSCP of an inferior behavior aggregate.

### RFC2475-PROF-11

**A traffic profile is an optional component of a TCA.**

> "Note that a traffic profile is an optional component of a TCA and its
> use is dependent on the specifics of the service offering and the
> domain's service provisioning policy." — §2.3.2, `rfc2475.txt:828-830`

- Strength: description. Class: internal.
- Check idea: Configure a TCA with no traffic profile. Observe that the packets of the stream pass through the conditioner without a profile check.

## COND: Traffic conditioners

### RFC2475-COND-1

**A traffic conditioner may contain a meter, a marker, a shaper and a dropper.**

> "A traffic conditioner may contain the following elements: meter,
> marker, shaper, and dropper." — §2.3.3, `rfc2475.txt:834-835`

- Strength: may. Class: internal.
- Check idea: Build a traffic conditioner with each of the four elements. Observe that each element acts on the packets that pass through it.

### RFC2475-COND-2

**The classifier selects a traffic stream and steers its packets to a logical instance of a traffic conditioner.**

> "A traffic stream is selected by a
> classifier, which steers the packets to a logical instance of a
> traffic conditioner." — §2.3.3, `rfc2475.txt:835-837`

- Strength: description. Class: end-to-end.
- Check idea: Send two traffic streams to a classifier with one conditioner instance per stream. Observe that each stream reaches only its own conditioner instance.

### RFC2475-COND-3

**The meter measures the traffic stream against a traffic profile where a profile applies.**

> "A meter is used (where appropriate) to measure
> the traffic stream against a traffic profile." — §2.3.3, `rfc2475.txt:837-838`

- Strength: description. Class: internal.
- Check idea: Send a traffic stream to a conditioner with a meter and a profile. Observe that the meter reports the conformance of each packet to the profile.

### RFC2475-COND-4

**The state of the meter for a packet may affect the marking, dropping or shaping action.**

> "The state of the meter
> with respect to a particular packet (e.g., whether it is in- or out-
> of-profile) may be used to affect a marking, dropping, or shaping
> action." — §2.3.3, `rfc2475.txt:838`, `rfc2475.txt:847-849`

- Strength: may. Class: end-to-end.
- Check idea: Send in-profile and out-of-profile packets to a conditioner with a meter and a marker, a dropper or a shaper. Observe that the action on each packet depends on its meter state.

### RFC2475-COND-5

**The DS codepoint of each packet that leaves the traffic conditioner of a DS boundary node is set to an appropriate value.**

> "When packets exit the traffic conditioner of a DS boundary node the
> DS codepoint of each packet must be set to an appropriate value." — §2.3.3, `rfc2475.txt:851-852`

- Strength: must. Class: wire.
- Check idea: Send packets with various DSCPs into the DS boundary node. Observe that every packet that leaves its traffic conditioner carries a DSCP that the TCA allows.

### RFC2475-COND-6

**A traffic conditioner may lack some of the four elements.**

> "Note that a traffic conditioner may not necessarily
> contain all four elements." — §2.3.3, `rfc2475.txt:855-856`

- Strength: may. Class: internal.
- Check idea: Build traffic conditioners with only some of the four elements. Observe that packets pass through each of them.

### RFC2475-COND-7

**When no traffic profile is in effect, packets may pass through only a classifier and a marker.**

> "For example, in the case where no traffic
> profile is in effect, packets may only pass through a classifier and
> a marker." — §2.3.3, `rfc2475.txt:856-858`

- Strength: may. Class: wire.
- Check idea: Configure a classifier and a marker with no profile. Send packets. Observe that the marker sets the DSCP of every classified packet and that no packet is dropped or delayed.

## METER: Meters

### RFC2475-METER-1

**The meter measures the temporal properties of the packets that a classifier selects against the traffic profile of the TCA.**

> "Traffic meters measure the temporal properties of the stream of
> packets selected by a classifier against a traffic profile specified
> in a TCA." — §2.3.3.1, `rfc2475.txt:877-879`

- Strength: description. Class: internal.
- Check idea: Send a stream with known rate and burst to a meter. Observe that the meter judges the packets against the profile of the TCA.

### RFC2475-METER-2

**The meter passes state information to the other conditioning functions to trigger an action for each in-profile or out-of-profile packet.**

> "A meter passes state information to other conditioning
> functions to trigger a particular action for each packet which is
> either in- or out-of-profile (to some extent)." — §2.3.3.1, `rfc2475.txt:879-881`

- Strength: description. Class: end-to-end.
- Check idea: Send in-profile and out-of-profile packets through a meter that feeds a marker, a shaper or a dropper. Observe that each packet gets the action that matches its meter state.

## MARK: Markers

### RFC2475-MARK-1

**The marker sets the DS field of a packet to a codepoint and so adds the packet to a behavior aggregate.**

> "Packet markers set the DS field of a packet to a particular
> codepoint, adding the marked packet to a particular DS behavior
> aggregate." — §2.3.3.2, `rfc2475.txt:885-887`

- Strength: description. Class: wire.
- Check idea: Send unmarked packets to a marker. Observe that the DS field of each output packet holds the configured codepoint.

### RFC2475-MARK-2

**The marker sets all packets to one codepoint, or sets a packet to one of a set of codepoints of a PHB group by the state of a meter.**

> "The marker may be configured to mark all packets which
> are steered to it to a single codepoint, or may be configured to mark
> a packet to one of a set of codepoints used to select a PHB in a PHB
> group, according to the state of a meter." — §2.3.3.2, `rfc2475.txt:887-890`

- Strength: may. Class: wire.
- Check idea: Configure the marker with a single codepoint and observe that all packets leave with it. Configure the marker with a set of codepoints and a meter. Observe that the DSCP of each packet follows its meter state.

### RFC2475-MARK-3

**A marker that changes the codepoint of a packet re-marks the packet.**

> "When the marker changes
> the codepoint in a packet it is said to have "re-marked" the packet." — §2.3.3.2, `rfc2475.txt:890-891`

- Strength: description. Class: wire.
- Check idea: Send packets that carry a codepoint to a marker with a different codepoint. Observe that the DSCP at the output differs from the DSCP at the input.

## SHAPE: Shapers

### RFC2475-SHAPE-1

**The shaper delays some or all packets of a traffic stream to bring the stream into compliance with a traffic profile.**

> "Shapers delay some or all of the packets in a traffic stream in order
> to bring the stream into compliance with a traffic profile." — §2.3.3.3, `rfc2475.txt:905-906`

- Strength: description. Class: end-to-end.
- Check idea: Send a burst that exceeds the traffic profile to a shaper. Observe that the shaper delays packets so that the output stream conforms to the profile.

### RFC2475-SHAPE-2

**The shaper usually has a finite buffer and may discard packets when the buffer cannot hold the delayed packets.**

> "A shaper
> usually has a finite-size buffer, and packets may be discarded if
> there is not sufficient buffer space to hold the delayed packets." — §2.3.3.3, `rfc2475.txt:906-908`

- Strength: may. Class: end-to-end.
- Check idea: Send a burst to a shaper that is larger than its buffer. Observe that the shaper discards the packets that do not fit in the buffer.

## DROP: Droppers

### RFC2475-DROP-1

**The dropper discards some or all packets of a traffic stream to bring the stream into compliance with a traffic profile.**

> "Droppers discard some or all of the packets in a traffic stream in
> order to bring the stream into compliance with a traffic profile.
> This process is know as "policing" the stream." — §2.3.3.4, `rfc2475.txt:912-914`

- Strength: description. Class: end-to-end.
- Check idea: Send a stream that exceeds the traffic profile to a dropper. Observe that the dropper discards packets so that the output stream conforms to the profile.

### RFC2475-DROP-2

**A dropper can be a shaper with a buffer of zero or a few packets.**

> "Note that a dropper
> can be implemented as a special case of a shaper by setting the
> shaper buffer size to zero (or a few) packets." — §2.3.3.4, `rfc2475.txt:914-916`

- Strength: description. Class: end-to-end.
- Check idea: Send a burst that exceeds the traffic profile to a shaper with a buffer of zero packets. Observe that the excess packets are discarded and not delayed.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 (the introduction, the terms and the requirements), §2.1 and §2.2 (the DS domain and region), §2.3.4 (the location of the traffic conditioners), §2.4 and §2.5 (the PHBs and the resource allocation), and §3 onward.

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc2475.txt:783-790`, `rfc2475.txt:839-846`, `rfc2475.txt:893-902`: page break lines (author footer, form feed, header). Only the break inside the quote of RFC2475-COND-4 is part of an entry.
- `rfc2475.txt:782-783`, `rfc2475.txt:791-794`: "A possible solution ... maintain fragmentation state" and the limits of it, and "The policy to apply to packet fragments is outside the scope of this document": a suggestion and a scope statement, no rule.
- `rfc2475.txt:800-804`: "For example, a profile based on a token bucket may look like: codepoint=X, use token-bucket r, b": an example of the notation; its meaning is in RFC2475-PROF-3.
- `rfc2475.txt:854`: "Fig. 1 shows the block diagram ...": reference to a figure.
- `rfc2475.txt:859-873`: Fig. 1 and its caption: a figure.
