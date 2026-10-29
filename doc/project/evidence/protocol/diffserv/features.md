# DiffServ — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `DIFFSERV-F-*` · **Stands on:** [standards.md](standards.md), [rfc2474/catalog.md](../../standard/rfc2474/catalog.md), [rfc2475/catalog.md](../../standard/rfc2475/catalog.md), [rfc2597/catalog.md](../../standard/rfc2597/catalog.md), [rfc3246/catalog.md](../../standard/rfc3246/catalog.md), [rfc2697/catalog.md](../../standard/rfc2697/catalog.md), [rfc2698/catalog.md](../../standard/rfc2698/catalog.md), [rfc3260/catalog.md](../../standard/rfc3260/catalog.md)

Step 4 artifact of the standards test workflow. The catalogs are flat, fine-grained, and per document. This document is the high-level view above them: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalogs.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/diffserv/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/diffserv/conformance.md).

The feature list comes from the standard texts only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/diffserv/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

RFC 2475, RFC 2697 and RFC 2698 write no keyword of RFC 2119, so the "only path" reason decides the level of their mechanisms: the classifier, the marker and the two meters. A feature that one sentence makes optional as a whole, such as the traffic profile and the recommended codepoints, takes the level of that sentence. A feature takes the IDs of the document that it comes from; an ID without a document prefix in a list continues the prefix of the ID before it. The core statements of a feature are the rules that the feature cannot work without; a rule that holds only in a fault or for a timer is core where the feature is about that fault or that timer.

## Index

| ID | Feature |
| --- | --- |
| [DIFFSERV-F-DS-FIELD](#diffserv-f-ds-field) | The DS field replaces the IPv4 TOS octet and the IPv6 Traffic Class octet: its six most significant bits are the DSCP, and its two least significant bits are the CU bits. |
| [DIFFSERV-F-PHB-SELECTION](#diffserv-f-phb-selection) | A DS node selects the PHB of a packet by the whole six-bit DSCP, ignores the CU bits, and keeps a configurable table from codepoints to PHBs. |
| [DIFFSERV-F-RECOMMENDED-CODEPOINTS](#diffserv-f-recommended-codepoints) | Each PHB has a recommended codepoint, and a DS node uses the recommended codepoints in its default configuration: 001010 to 100110 for AF11 to AF43, 101110 for EF, and xxx000 for the Class Selectors. |
| [DIFFSERV-F-CLASS-SELECTOR-PHB](#diffserv-f-class-selector-phb) | A PHB that a Class Selector codepoint selects satisfies the Class Selector PHB requirements, and keeps the Default PHB on 000000. |
| [DIFFSERV-F-UNKNOWN-CODEPOINTS](#diffserv-f-unknown-codepoints) | A DS node forwards a packet with an unrecognized codepoint by the Default behavior, does not change its codepoint, and does not malfunction. |
| [DIFFSERV-F-DOMAIN-BOUNDARY](#diffserv-f-domain-boundary) | A DS domain protects itself with boundary nodes that re-mark the DS field, because an upstream node can set any value. |
| [DIFFSERV-F-TOS-COMPATIBILITY](#diffserv-f-tos-compatibility) | The DS field keeps no compatibility with the TOS bits of RFC 791 and RFC 1349, and RFC 1349 is obsolete. |
| [DIFFSERV-F-CLASSIFIER](#diffserv-f-classifier) | A classifier selects the packets of a traffic stream by the DS codepoint alone, a BA classifier, or by a combination of header fields, an MF classifier, and steers each packet that matches a rule to an element of a traffic conditioner. |
| [DIFFSERV-F-TRAFFIC-PROFILE](#diffserv-f-traffic-profile) | A traffic profile gives the temporal properties of a traffic stream and the rules that make a packet in-profile or out-of-profile, and the traffic conditioner can treat the two differently. |
| [DIFFSERV-F-TRAFFIC-CONDITIONER](#diffserv-f-traffic-conditioner) | A traffic conditioner holds a meter, a marker, a shaper and a dropper, or some of them; the meter measures the stream against the profile, and the DS codepoint of each packet that leaves the conditioner of a boundary node has an appropriate value. |
| [DIFFSERV-F-MARKER](#diffserv-f-marker) | A marker sets the DS field of a packet to a codepoint, one for all packets or one by the state of a meter, and so adds the packet to a behavior aggregate; for the AF PHB, a marker after a three color meter codes the color as the drop precedence. |
| [DIFFSERV-F-SHAPER-AND-DROPPER](#diffserv-f-shaper-and-dropper) | A shaper delays the packets of a stream, and a dropper discards them, to bring the stream into compliance with its profile. |
| [DIFFSERV-F-SRTCM](#diffserv-f-srtcm) | The single rate three color meter fills two token buckets, C and E, at the rate CIR up to CBS and EBS, both full at time 0, and in Color-Blind mode gives a packet green, yellow or red by the tokens that C and E hold. |
| [DIFFSERV-F-SRTCM-COLOR-AWARE](#diffserv-f-srtcm-color-aware) | In Color-Aware mode, the single rate three color meter keeps a precolored packet at its color or a worse one: only a green packet can stay green, and a red packet stays red. |
| [DIFFSERV-F-TRTCM](#diffserv-f-trtcm) | The two rate three color meter fills two token buckets, P and C, at the rates PIR and CIR up to PBS and CBS, both full at time 0, and in Color-Blind mode gives a packet red, yellow or green by the tokens that P and C hold. |
| [DIFFSERV-F-TRTCM-COLOR-AWARE](#diffserv-f-trtcm-color-aware) | In Color-Aware mode, the two rate three color meter keeps a precolored packet at its color or a worse one: a red packet stays red, and a yellow packet does not become green. |
| [DIFFSERV-F-AF-CLASSES](#diffserv-f-af-classes) | A DS node implements four AF classes, forwards each independently of the others with a configurable minimum of buffer space and bandwidth, and aggregates no two of them. |
| [DIFFSERV-F-AF-DROP-PRECEDENCE](#diffserv-f-af-drop-precedence) | Within an AF class, a DS node accepts the three drop precedences, gives them at least two levels of loss probability, and does not forward a packet of lower drop precedence with a smaller probability. |
| [DIFFSERV-F-AF-QUEUE-MANAGEMENT](#diffserv-f-af-queue-management) | An AF class detects long-term congestion and answers it with drops that rise gradually, treat all packets of one class and one precedence alike, and do not depend on the short-term burst shape of the microflows. |
| [DIFFSERV-F-MICROFLOW-ORDER](#diffserv-f-microflow-order) | A DS node does not reorder the packets of one microflow in one AF class, whatever their drop precedence, and in normal operation does not reorder the packets of one microflow of EF. |
| [DIFFSERV-F-EF-SERVICE-RATE](#diffserv-f-ef-service-rate) | A node that supports EF serves the EF aggregate of an output interface at no less than the configured rate R: each packet leaves no later than its ideal departure time plus the error terms E_a and E_p. |
| [DIFFSERV-F-EF-LOSS-AND-LIMITS](#diffserv-f-ef-loss-and-limits) | The equations of EF hold whatever the non-EF load, a node that lets EF preempt other traffic limits the damage, and EF traffic above the limit is discarded. |
| [DIFFSERV-F-EF-MARKING](#diffserv-f-ef-marking) | A DS domain does not demote or promote EF packets, re-marks them at a boundary only to codepoints that satisfy EF, and marks a tunnel packet of EF as EF. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [DIFFSERV-F-DS-FIELD](#diffserv-f-ds-field) | mandatory | RFC 2474 §3, §4.2.2.1; RFC 3260 §4 | RFC2474-DSF-2, DSF-3, RFC3260-DSFC-5 |
| [DIFFSERV-F-PHB-SELECTION](#diffserv-f-phb-selection) | mandatory | RFC 2474 §3; RFC 3260 §4 | RFC2474-DSF-6, DSF-7, RFC3260-DSFC-6 |
| [DIFFSERV-F-RECOMMENDED-CODEPOINTS](#diffserv-f-recommended-codepoints) | optional | RFC 2474 §3, §4.2.2.1; RFC 2597 §6; RFC 3246 §2.7 | RFC2474-DSF-12, CS-1, RFC2597-AFCP-2, AFCP-3, AFCP-4, AFCP-5, AFCP-6, AFCP-7, AFCP-8, AFCP-9, AFCP-10, AFCP-11, AFCP-12, AFCP-13, RFC3246-EFO-2 |
| [DIFFSERV-F-CLASS-SELECTOR-PHB](#diffserv-f-class-selector-phb) | mandatory | RFC 2474 §4.2.2.1 | RFC2474-CS-2, CS-3 |
| [DIFFSERV-F-UNKNOWN-CODEPOINTS](#diffserv-f-unknown-codepoints) | mandatory | RFC 2474 §3 | RFC2474-DSF-15, DSF-17 |
| [DIFFSERV-F-DOMAIN-BOUNDARY](#diffserv-f-domain-boundary) | unstated | RFC 2474 §3 | RFC2474-DSF-19, DSF-23 |
| [DIFFSERV-F-TOS-COMPATIBILITY](#diffserv-f-tos-compatibility) | unstated | RFC 2474 §3; RFC 3260 §7 | RFC3260-TOS-1, TOS-3 |
| [DIFFSERV-F-CLASSIFIER](#diffserv-f-classifier) | mandatory | RFC 2475 §2.3.1 | RFC2475-CLS-1, CLS-2, CLS-3, CLS-4 |
| [DIFFSERV-F-TRAFFIC-PROFILE](#diffserv-f-traffic-profile) | optional | RFC 2475 §2.3.2 | RFC2475-PROF-2, PROF-4 |
| [DIFFSERV-F-TRAFFIC-CONDITIONER](#diffserv-f-traffic-conditioner) | mandatory | RFC 2475 §2.3.3, §2.3.3.1 | RFC2475-COND-2, COND-3, COND-5 |
| [DIFFSERV-F-MARKER](#diffserv-f-marker) | mandatory | RFC 2475 §2.3.3.2; RFC 2697 §4; RFC 2698 §4 | RFC2475-MARK-1, RFC2697-SRMRK-1, RFC2698-TRMRK-1 |
| [DIFFSERV-F-SHAPER-AND-DROPPER](#diffserv-f-shaper-and-dropper) | optional | RFC 2475 §2.3.3.3, §2.3.3.4 | RFC2475-SHAPE-1, DROP-1 |
| [DIFFSERV-F-SRTCM](#diffserv-f-srtcm) | mandatory | RFC 2697 §2, §3 | RFC2697-SRMET-3, SRMET-4, SRMET-5, SRMET-6, SRMET-8, SRMET-9, SRMET-10 |
| [DIFFSERV-F-SRTCM-COLOR-AWARE](#diffserv-f-srtcm-color-aware) | mandatory | RFC 2697 §3 | RFC2697-SRMET-11, SRMET-12, SRMET-13 |
| [DIFFSERV-F-TRTCM](#diffserv-f-trtcm) | mandatory | RFC 2698 §2, §3 | RFC2698-TRMET-3, TRMET-4, TRMET-5, TRMET-6, TRMET-7, TRMET-8 |
| [DIFFSERV-F-TRTCM-COLOR-AWARE](#diffserv-f-trtcm-color-aware) | mandatory | RFC 2698 §3 | RFC2698-TRMET-9, TRMET-10, TRMET-11 |
| [DIFFSERV-F-AF-CLASSES](#diffserv-f-af-classes) | mandatory | RFC 2597 §2 | RFC2597-AFG-5, AFG-6, AFG-7 |
| [DIFFSERV-F-AF-DROP-PRECEDENCE](#diffserv-f-af-drop-precedence) | mandatory | RFC 2597 §2 | RFC2597-AFG-11, AFG-12, AFG-13, AFG-16, AFG-17 |
| [DIFFSERV-F-AF-QUEUE-MANAGEMENT](#diffserv-f-af-queue-management) | mandatory | RFC 2597 §4 | RFC2597-AFQ-1, AFQ-3, AFQ-5, AFQ-7, AFQ-9 |
| [DIFFSERV-F-MICROFLOW-ORDER](#diffserv-f-microflow-order) | mandatory | RFC 2597 §2; RFC 3246 §2.6 | RFC2597-AFG-18 |
| [DIFFSERV-F-EF-SERVICE-RATE](#diffserv-f-ef-service-rate) | mandatory | RFC 3246 §2.1 to §2.4 | RFC3246-EFD-1, EFD-14 |
| [DIFFSERV-F-EF-LOSS-AND-LIMITS](#diffserv-f-ef-loss-and-limits) | mandatory | RFC 3246 §2.5, §2.10 | RFC3246-EFO-6, EFO-7, EFO-8 |
| [DIFFSERV-F-EF-MARKING](#diffserv-f-ef-marking) | optional | RFC 3246 §2.8, §2.9 | RFC3246-EFO-4 |

## DIFFSERV-F-DS-FIELD

**The DS field replaces the IPv4 TOS octet and the IPv6 Traffic Class octet: its six most significant bits are the DSCP, and its two least significant bits are the CU bits.**

- **Sources** — RFC 2474 §3, §4.2.2.1; RFC 3260 §4.
- **Level** — mandatory (reason: only path). RFC 2474 §3 gives the one layout of the DS field.
- **Description** — The notation of a codepoint puts bit 0 of the DS field at the left.
- **Checks** — core: RFC2474-DSF-2, DSF-3, RFC3260-DSFC-5. Supporting: RFC2474-DSF-1, DSF-5, DSF-8, RFC3260-DSFC-1, DSFC-2, DSFC-3, DSFC-4, DSFC-7, DSFC-8, DSFC-9.

## DIFFSERV-F-PHB-SELECTION

**A DS node selects the PHB of a packet by the whole six-bit DSCP, ignores the CU bits, and keeps a configurable table from codepoints to PHBs.**

- **Sources** — RFC 2474 §3; RFC 3260 §4.
- **Level** — mandatory (reason: keyword). RFC2474-DSF-6 has the strength "must": "Implementors should note that the DSCP field is six bits wide. DS- compliant nodes MUST select PHBs by matching against the entire 6-bit DSCP field, e.g., by tr…" (`rfc2474.txt:403-407`).
- **Description** — The codepoints xxx000 are not configurable.
- **Checks** — core: RFC2474-DSF-6, DSF-7, RFC3260-DSFC-6. Supporting: RFC2474-DSF-4, DSF-9, DSF-10, DSF-14.

## DIFFSERV-F-RECOMMENDED-CODEPOINTS

**Each PHB has a recommended codepoint, and a DS node uses the recommended codepoints in its default configuration: 001010 to 100110 for AF11 to AF43, 101110 for EF, and xxx000 for the Class Selectors.**

- **Sources** — RFC 2474 §3, §4.2.2.1; RFC 2597 §6; RFC 3246 §2.7.
- **Level** — optional (reason: keyword of the mechanism). the recommended codepoints are "RECOMMENDED" (RFC 2597 §6) and "SHOULD" (RFC 2474 §3).
- **Description** — An operator may use other codepoints in addition to or in place of the recommended ones.
- **Checks** — core: RFC2474-DSF-12, CS-1, RFC2597-AFCP-2, AFCP-3, AFCP-4, AFCP-5, AFCP-6, AFCP-7, AFCP-8, AFCP-9, AFCP-10, AFCP-11, AFCP-12, AFCP-13, RFC3246-EFO-2. Supporting: RFC2474-DSF-11, DSF-13, RFC2597-AFCP-1.

## DIFFSERV-F-CLASS-SELECTOR-PHB

**A PHB that a Class Selector codepoint selects satisfies the Class Selector PHB requirements, and keeps the Default PHB on 000000.**

- **Sources** — RFC 2474 §4.2.2.1.
- **Level** — mandatory (reason: keyword). RFC2474-CS-2 has the strength "must": "Codepoints. PHBs which are mapped to by these codepoints MUST satisfy the Class Selector PHB requirements in addition to preserving" (`rfc2474.txt:602-603`).
- **Description** — The Class Selector PHB requirements of §4.2.2.2 are outside the in-scope set.
- **Checks** — core: RFC2474-CS-2, CS-3.

## DIFFSERV-F-UNKNOWN-CODEPOINTS

**A DS node forwards a packet with an unrecognized codepoint by the Default behavior, does not change its codepoint, and does not malfunction.**

- **Sources** — RFC 2474 §3.
- **Level** — mandatory (reason: keyword). RFC2474-DSF-17 has the strength "must not": "their codepoints should not be changed. Such packets MUST NOT cause the network node to malfunction." (`rfc2474.txt:431-432`).
- **Description** — RFC 3260 §6 clarifies the unknown and improperly mapped codepoints.
- **Checks** — core: RFC2474-DSF-15, DSF-17. Supporting: RFC2474-DSF-16.

## DIFFSERV-F-DOMAIN-BOUNDARY

**A DS domain protects itself with boundary nodes that re-mark the DS field, because an upstream node can set any value.**

- **Sources** — RFC 2474 §3.
- **Level** — unstated (reason: no keyword in the core statements).
- **Description** — A domain without configured boundary nodes may deliver unpredictable service.
- **Checks** — core: RFC2474-DSF-19, DSF-23. Supporting: RFC2474-DSF-20, DSF-21, DSF-22.

## DIFFSERV-F-TOS-COMPATIBILITY

**The DS field keeps no compatibility with the TOS bits of RFC 791 and RFC 1349, and RFC 1349 is obsolete.**

- **Sources** — RFC 2474 §3; RFC 3260 §7.
- **Level** — unstated (reason: no keyword in the core statements).
- **Description** — The TOS processing of RFC 1812, RFC 1122 and RFC 1123 is obsolete too.
- **Checks** — core: RFC3260-TOS-1, TOS-3. Supporting: RFC2474-DSF-18, RFC3260-TOS-2, TOS-4.

## DIFFSERV-F-CLASSIFIER

**A classifier selects the packets of a traffic stream by the DS codepoint alone, a BA classifier, or by a combination of header fields, an MF classifier, and steers each packet that matches a rule to an element of a traffic conditioner.**

- **Sources** — RFC 2475 §2.3.1.
- **Level** — mandatory (reason: only path). §2.3.1 gives the classifier as the only way to select a traffic stream.
- **Description** — Management configures the classifier.
- **Checks** — core: RFC2475-CLS-1, CLS-2, CLS-3, CLS-4. Supporting: RFC2475-CLS-5, CLS-6, CLS-7.

## DIFFSERV-F-TRAFFIC-PROFILE

**A traffic profile gives the temporal properties of a traffic stream and the rules that make a packet in-profile or out-of-profile, and the traffic conditioner can treat the two differently.**

- **Sources** — RFC 2475 §2.3.2.
- **Level** — optional (reason: keyword of the mechanism). a traffic profile is "an optional component of a TCA" (RFC 2475 §2.3.2).
- **Description** — A token bucket profile measures the packets against a rate and a burst size.
- **Checks** — core: RFC2475-PROF-2, PROF-4. Supporting: RFC2475-PROF-1, PROF-3, PROF-5, PROF-6, PROF-7, PROF-8, PROF-9, PROF-10, PROF-11.

## DIFFSERV-F-TRAFFIC-CONDITIONER

**A traffic conditioner holds a meter, a marker, a shaper and a dropper, or some of them; the meter measures the stream against the profile, and the DS codepoint of each packet that leaves the conditioner of a boundary node has an appropriate value.**

- **Sources** — RFC 2475 §2.3.3, §2.3.3.1.
- **Level** — mandatory (reason: keyword). RFC2475-COND-5 has the strength "must": "When packets exit the traffic conditioner of a DS boundary node the DS codepoint of each packet must be set to an appropriate value." (`rfc2475.txt:851-852`).
- **Description** — When no profile applies, a packet can pass through only a classifier and a marker.
- **Checks** — core: RFC2475-COND-2, COND-3, COND-5. Supporting: RFC2475-COND-1, COND-4, COND-6, COND-7, METER-1, METER-2.

## DIFFSERV-F-MARKER

**A marker sets the DS field of a packet to a codepoint, one for all packets or one by the state of a meter, and so adds the packet to a behavior aggregate; for the AF PHB, a marker after a three color meter codes the color as the drop precedence.**

- **Sources** — RFC 2475 §2.3.3.2; RFC 2697 §4; RFC 2698 §4.
- **Level** — mandatory (reason: only path). the marker is the only element that sets the DS field (RFC 2475 §2.3.3.2).
- **Description** — A marker that changes the codepoint re-marks the packet.
- **Checks** — core: RFC2475-MARK-1, RFC2697-SRMRK-1, RFC2698-TRMRK-1. Supporting: RFC2475-MARK-2, MARK-3, RFC2697-SRMRK-2, RFC2698-TRMRK-2.

## DIFFSERV-F-SHAPER-AND-DROPPER

**A shaper delays the packets of a stream, and a dropper discards them, to bring the stream into compliance with its profile.**

- **Sources** — RFC 2475 §2.3.3.3, §2.3.3.4.
- **Level** — optional (reason: keyword of the mechanism). a traffic conditioner "may" contain a shaper and a dropper (RFC 2475 §2.3.3).
- **Description** — A dropper can be a shaper with a buffer of zero or a few packets.
- **Checks** — core: RFC2475-SHAPE-1, DROP-1. Supporting: RFC2475-SHAPE-2, DROP-2.

## DIFFSERV-F-SRTCM

**The single rate three color meter fills two token buckets, C and E, at the rate CIR up to CBS and EBS, both full at time 0, and in Color-Blind mode gives a packet green, yellow or red by the tokens that C and E hold.**

- **Sources** — RFC 2697 §2, §3.
- **Level** — mandatory (reason: only path). §3 gives the one algorithm of the srTCM.
- **Description** — The CIR counts the IP header but no link specific header.
- **Checks** — core: RFC2697-SRMET-3, SRMET-4, SRMET-5, SRMET-6, SRMET-8, SRMET-9, SRMET-10. Supporting: RFC2697-SRCFG-1, SRCFG-2, SRCFG-3, SRCFG-4, SRCFG-5, SRMET-1, SRMET-2, SRMET-7, SRMET-14, SRMET-15.

## DIFFSERV-F-SRTCM-COLOR-AWARE

**In Color-Aware mode, the single rate three color meter keeps a precolored packet at its color or a worse one: only a green packet can stay green, and a red packet stays red.**

- **Sources** — RFC 2697 §3.
- **Level** — mandatory (reason: only path). §3 gives the one algorithm of the Color-Aware mode.
- **Description** — The meter assumes that some preceding entity precolored the stream.
- **Checks** — core: RFC2697-SRMET-11, SRMET-12, SRMET-13.

## DIFFSERV-F-TRTCM

**The two rate three color meter fills two token buckets, P and C, at the rates PIR and CIR up to PBS and CBS, both full at time 0, and in Color-Blind mode gives a packet red, yellow or green by the tokens that P and C hold.**

- **Sources** — RFC 2698 §2, §3.
- **Level** — mandatory (reason: only path). §3 gives the one algorithm of the trTCM.
- **Description** — The PIR is at least the CIR.
- **Checks** — core: RFC2698-TRMET-3, TRMET-4, TRMET-5, TRMET-6, TRMET-7, TRMET-8. Supporting: RFC2698-TRCFG-1, TRCFG-2, TRCFG-3, TRCFG-4, TRCFG-5, TRCFG-6, TRMET-1, TRMET-2, TRMET-12.

## DIFFSERV-F-TRTCM-COLOR-AWARE

**In Color-Aware mode, the two rate three color meter keeps a precolored packet at its color or a worse one: a red packet stays red, and a yellow packet does not become green.**

- **Sources** — RFC 2698 §3.
- **Level** — mandatory (reason: only path). §3 gives the one algorithm of the Color-Aware mode.
- **Description** — The meter assumes that some preceding entity precolored the stream.
- **Checks** — core: RFC2698-TRMET-9, TRMET-10, TRMET-11.

## DIFFSERV-F-AF-CLASSES

**A DS node implements four AF classes, forwards each independently of the others with a configurable minimum of buffer space and bandwidth, and aggregates no two of them.**

- **Sources** — RFC 2597 §2.
- **Level** — mandatory (reason: keyword). RFC2597-AFG-5 has the strength "must": "Packets in one AF class MUST be forwarded independently from packets in another AF class" (`rfc2597.txt:130-132`).
- **Description** — An AF class can use more resources than its minimum when they are free.
- **Checks** — core: RFC2597-AFG-5, AFG-6, AFG-7. Supporting: RFC2597-AFG-1, AFG-2, AFG-3, AFG-4, AFG-8, AFG-9, AFG-10, AFG-19, AFG-20.

## DIFFSERV-F-AF-DROP-PRECEDENCE

**Within an AF class, a DS node accepts the three drop precedences, gives them at least two levels of loss probability, and does not forward a packet of lower drop precedence with a smaller probability.**

- **Sources** — RFC 2597 §2.
- **Level** — mandatory (reason: keyword). RFC2597-AFG-11 has the strength "must not": "Within an AF class, a DS node MUST NOT forward an IP packet with smaller probability if it contains a drop precedence value p than if it contains a drop precede…" (`rfc2597.txt:147-149`).
- **Description** — With two levels of loss, AFx1 has the lower loss probability.
- **Checks** — core: RFC2597-AFG-11, AFG-12, AFG-13, AFG-16, AFG-17. Supporting: RFC2597-AFG-14, AFG-15.

## DIFFSERV-F-AF-QUEUE-MANAGEMENT

**An AF class detects long-term congestion and answers it with drops that rise gradually, treat all packets of one class and one precedence alike, and do not depend on the short-term burst shape of the microflows.**

- **Sources** — RFC 2597 §4.
- **Level** — mandatory (reason: keyword). RFC2597-AFQ-1 has the strength "must": "An AF implementation MUST attempt to minimize long-term congestion within each class, while allowing short-term congestion resulting from bursts." (`rfc2597.txt:202-204`).
- **Description** — The parameters of the dropping algorithm are configurable for each class and each precedence.
- **Checks** — core: RFC2597-AFQ-1, AFQ-3, AFQ-5, AFQ-7, AFQ-9. Supporting: RFC2597-AFQ-2, AFQ-4, AFQ-6, AFQ-8, AFQ-10.

## DIFFSERV-F-MICROFLOW-ORDER

**A DS node does not reorder the packets of one microflow in one AF class, whatever their drop precedence, and in normal operation does not reorder the packets of one microflow of EF.**

- **Sources** — RFC 2597 §2; RFC 3246 §2.6.
- **Level** — mandatory (reason: keyword). RFC2597-AFG-18 has the strength "must not": "A DS node MUST NOT reorder AF packets of the same microflow when they belong to the same AF class regardless of their drop precedence." (`rfc2597.txt:175-176`).
- **Description** — The order of a microflow survives a change of its drop precedence.
- **Checks** — core: RFC2597-AFG-18. Supporting: RFC3246-EFO-1.

## DIFFSERV-F-EF-SERVICE-RATE

**A node that supports EF serves the EF aggregate of an output interface at no less than the configured rate R: each packet leaves no later than its ideal departure time plus the error terms E_a and E_p.**

- **Sources** — RFC 3246 §2.1 to §2.4.
- **Level** — mandatory (reason: keyword). RFC3246-EFD-1 has the strength "must": "A node that supports EF on an interface I at some configured rate R MUST satisfy the following equations: d_j <= f_j + E_a for all j > 0 (eq_1)" (`rfc3246.txt:247-250`).
- **Description** — The delay bound of EF traffic also bounds its jitter.
- **Checks** — core: RFC3246-EFD-1, EFD-14. Supporting: RFC3246-EFI-1, EFI-2, EFI-3, EFI-4, EFI-5, EFI-6, EFI-7, EFD-2, EFD-3, EFD-4, EFD-5, EFD-6, EFD-7, EFD-8, EFD-9, EFD-10, EFD-11, EFD-12, EFD-13, EFD-15, EFD-16, EFD-17, EFD-18, EFD-19, EFD-20, EFD-21, EFD-22, EFD-23, EFD-24, EFD-25, EFD-26, EFM-1, EFM-2, EFM-3, EFM-4, EFM-5, EFM-6, EFM-7, EFM-8, EFM-9, EFM-10, EFM-11, EFM-14, EFM-15.

## DIFFSERV-F-EF-LOSS-AND-LIMITS

**The equations of EF hold whatever the non-EF load, a node that lets EF preempt other traffic limits the damage, and EF traffic above the limit is discarded.**

- **Sources** — RFC 3246 §2.5, §2.10.
- **Level** — mandatory (reason: keyword). RFC3246-EFO-6 has the strength "must": "The equations of Section 2.2 MUST hold for a node independent of the amount of non-EF traffic offered to it." (`rfc3246.txt:526-527`).
- **Description** — The administrator sets the maximum EF rate and the burst size.
- **Checks** — core: RFC3246-EFO-6, EFO-7, EFO-8. Supporting: RFC3246-EFM-12, EFM-13, EFM-16, EFO-9.

## DIFFSERV-F-EF-MARKING

**A DS domain does not demote or promote EF packets, re-marks them at a boundary only to codepoints that satisfy EF, and marks a tunnel packet of EF as EF.**

- **Sources** — RFC 3246 §2.8, §2.9.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC3246-EFO-4 has "should not".
- **Description** — The EF PHB is mutable at a boundary.
- **Checks** — core: RFC3246-EFO-4. Supporting: RFC3246-EFO-3, EFO-5.

## Coverage of the catalog entries

Every one of the 216 entries of the seven catalogs is in exactly one feature above, as core or as supporting: 26 of RFC 2474, 34 of RFC 2475, 43 of RFC 2597, 58 of RFC 3246, 22 of RFC 2697, 20 of RFC 2698, 13 of RFC 3260.
