# RFC 3260 (New Terminology and Clarifications for Diffserv) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC3260-*` · **Stands on:** [diffserv/standards.md](../../protocol/diffserv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 3260, of April 2002, Informational: the clarifications of the DS field. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc3260.txt`](../../../../../../standards/RFC/rfc3260.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc3260.txt>.

The family of documents and the in-scope set are in [`diffserv/standards.md`](../../protocol/diffserv/standards.md). The features these statements build are in [`diffserv/features.md`](../../protocol/diffserv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`diffserv/coverage.md`](../../model/diffserv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc3260.txt:120-123` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §4 (the definition of the DS field) and §7 (no backward compatibility with RFC 1349). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC3260-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (the DSCP or another field of the IP header of a packet that a node sends, or the presence or absence of a packet), `end-to-end` (what happens to the packets of a traffic stream: which are forwarded, dropped, delayed or reordered, at which rate), `error-signal` (what a node does with a packet that has an unknown or an improperly mapped DSCP), `internal` (state inside a node: a token bucket, a meter parameter, a classifier rule, a queue), `encoding` (the exact bit layout of the DS field and the codepoints).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC3260-DSFC-1](#rfc3260-dsfc-1) | Diffserv uses six bits of the IPv4 or IPv6 header to convey the DSCP, which selects a PHB. |
| [RFC3260-DSFC-2](#rfc3260-dsfc-2) | The DS field has a six-bit DSCP and two currently unused bits. |
| [RFC3260-DSFC-3](#rfc3260-dsfc-3) | The CU bits of the DS field are not assigned to Diffserv. RFC 3168 assigned them to explicit congestion notification. |
| [RFC3260-DSFC-4](#rfc3260-dsfc-4) | The IPv4 TOS field and the IPv6 traffic class field are superseded by a 6-bit DS field and a 2-bit CU field. |
| [RFC3260-DSFC-5](#rfc3260-dsfc-5) | The DS field is the six most significant bits of the former IPv4 TOS octet or IPv6 Traffic Class octet. |
| [RFC3260-DSFC-6](#rfc3260-dsfc-6) | Each DS node uses the DSCP to select the PHB that each packet it forwards experiences. |
| [RFC3260-DSFC-7](#rfc3260-dsfc-7) | The two least significant bits of the IPv4 TOS octet and the IPv6 Traffic Class octet are not used by Diffserv. |
| [RFC3260-DSFC-8](#rfc3260-dsfc-8) | The update of RFC 2474 considers changing the designation "CU" to "ECN" and references RFC 3168. |
| [RFC3260-DSFC-9](#rfc3260-dsfc-9) | The update of RFC 2474 also references BCP 37. |
| [RFC3260-TOS-1](#rfc3260-tos-1) | RFC 2474 makes no attempt to keep backward compatibility with the DTR or TOS bits of the IPv4 TOS octet. |
| [RFC3260-TOS-2](#rfc3260-tos-2) | RFC 2474 obsoletes RFC 1349 by IESG action. |
| [RFC3260-TOS-3](#rfc3260-tos-3) | The updated sentence of RFC 2474 states that no backward compatibility is kept with the DTR/MBZ or TOS bits of RFC 791 and RFC 1349. |
| [RFC3260-TOS-4](#rfc3260-tos-4) | The updated sentence of RFC 2474 states that TOS bit processing in RFC 1812, RFC 1122 and RFC 1123 is also obsoleted. |

## DSFC: The definition of the DS field

### RFC3260-DSFC-1

**Diffserv uses six bits of the IPv4 or IPv6 header to convey the DSCP, which selects a PHB.**

> "Diffserv uses six bits of the IPV4 or IPV6 header to convey the
> Diffserv Codepoint (DSCP), which selects a PHB.  RFC 2474 attempts to" — §4, `rfc3260.txt:161-162`

- Strength: description. Class: wire.
- Check idea: Send packets with different DSCPs through a DS node. Check that the six bits of the DS field select the PHB.

### RFC3260-DSFC-2

**The DS field has a six-bit DSCP and two currently unused bits.**

> "the IPV6 header, respectively, to the DS field.  The DS Field has a
> six bit Diffserv Codepoint and two "currently unused" bits." — §4, `rfc3260.txt:164-165`

- Strength: description. Class: encoding.
- Check idea: Inspect the DS field of packets that a DS node sends. Check that six bits are the DSCP and two bits are the CU bits.

### RFC3260-DSFC-3

**The CU bits of the DS field are not assigned to Diffserv. RFC 3168 assigned them to explicit congestion notification.**

> "ambiguities.  In particular, the "Currently Unused" (CU) bits of the
> DS Field have not been assigned to Diffserv, and subsequent to the
> publication of RFC 2474, they were assigned for explicit congestion
> notification, as defined in RFC 3168 [4].  In the current text, a" — §4, `rfc3260.txt:176-179`

- Strength: description. Class: encoding.
- Check idea: Send packets with each value of the CU bits through a DS node. Check that the DS node does not use them to select the PHB.

### RFC3260-DSFC-4

**The IPv4 TOS field and the IPv6 traffic class field are superseded by a 6-bit DS field and a 2-bit CU field.**

> "[5].  The IPV4 Type-of-Service (TOS) field and the IPV6 traffic class
> field are superseded by the 6 bit DS field and a 2 bit CU field.  The
> IANA allocates values in the DS field following the IANA" — §4, `rfc3260.txt:185-187`

- Strength: description. Class: encoding.
- Check idea: Inspect the octet of a packet from a DS node. Check that bits 0-5 are the DS field and bits 6-7 are the CU field.

### RFC3260-DSFC-5

**The DS field is the six most significant bits of the former IPv4 TOS octet or IPv6 Traffic Class octet.**

> "   -  the Differentiated Services Field (DSField) is the six most
>       significant bits of the (former) IPV4 TOS octet or the (former)
>       IPV6 Traffic Class octet." — §4, `rfc3260.txt:197-199`

- Strength: description. Class: encoding.
- Check idea: Send a packet with a known DSCP. Check that the DSCP is in the six most significant bits of the octet.

### RFC3260-DSFC-6

**Each DS node uses the DSCP to select the PHB that each packet it forwards experiences.**

> "   -  the Differentiated Services Codepoint (DSCP) is a value which
>       is encoded in the DS field, and which each DS Node MUST use to
>       select the PHB which is to be experienced by each packet it
>       forwards." — §4, `rfc3260.txt:201-204`

- Strength: must. Class: end-to-end.
- Check idea: Send packets with different DSCPs through a DS node. Check that each packet gets the PHB that its DSCP selects.

### RFC3260-DSFC-7

**The two least significant bits of the IPv4 TOS octet and the IPv6 Traffic Class octet are not used by Diffserv.**

> "The two least significant bits of the IPV4 TOS octet and the IPV6
> Traffic Class octet are not used by Diffserv." — §4, `rfc3260.txt:206-207`

- Strength: description. Class: encoding.
- Check idea: Send packets that differ only in the two least significant bits. Check that the DS node gives them the same PHB.

### RFC3260-DSFC-8

**The update of RFC 2474 considers changing the designation "CU" to "ECN" and references RFC 3168.**

> "When RFC 2474 is updated, consideration should be given to changing
> the designation "currently unused (CU)" to "explicit congestion
> notification (ECN)" and referencing RFC 3168 (or its successor)." — §4, `rfc3260.txt:209-211`

- Strength: should. Class: encoding.
- Check idea: Read the updated DS field definition. Check that it names the two bits as ECN bits and cites RFC 3168 or its successor.

### RFC3260-DSFC-9

**The update of RFC 2474 also references BCP 37.**

> "The update should also reference BCP 37." — §4, `rfc3260.txt:213`

- Strength: should. Class: encoding.
- Check idea: Read the updated DS field definition. Check that it cites BCP 37.

## TOS: No backward compatibility with RFC 1349

### RFC3260-TOS-1

**RFC 2474 makes no attempt to keep backward compatibility with the DTR or TOS bits of the IPv4 TOS octet.**

> "   "No attempt is made to maintain backwards compatibility with the
>    "DTR" or TOS bits of the IPv4 TOS octet, as defined in [RFC791]."," — §7, `rfc3260.txt:328-329`

- Strength: description. Class: wire.
- Check idea: Send a packet with RFC 791 DTR/TOS bits set. Check that the DS node reads them as part of the DSCP and does not give the TOS treatment.

### RFC3260-TOS-2

**RFC 2474 obsoletes RFC 1349 by IESG action.**

> "In addition, RFC 2474 obsoletes RFC 1349 by IESG action.  For" — §7, `rfc3260.txt:343`

- Strength: description. Class: wire.
- Check idea: Send a packet with the RFC 1349 TOS bits set. Check that the DS node does not apply RFC 1349 processing.

### RFC3260-TOS-3

**The updated sentence of RFC 2474 states that no backward compatibility is kept with the DTR/MBZ or TOS bits of RFC 791 and RFC 1349.**

> "In addition, RFC 2474 obsoletes RFC 1349 by IESG action.  For
> completeness, when RFC 2474 is updated, the sentence should read:" — §7, `rfc3260.txt:343-344`

> "   "No attempt is made to maintain backwards compatibility with the
>    "DTR/MBZ" or TOS bits of the IPv4 TOS octet, as defined in
>    [RFC791] and [RFC1349].  This implies that TOS bit processing as" — §7, `rfc3260.txt:346-348`

- Strength: should. Class: wire.
- Check idea: Send a packet with the DTR/MBZ bits set. Check that the DS node gives no special treatment to these bits.

### RFC3260-TOS-4

**The updated sentence of RFC 2474 states that TOS bit processing in RFC 1812, RFC 1122 and RFC 1123 is also obsoleted.**

> "   [RFC791] and [RFC1349].  This implies that TOS bit processing as
>    described in [RFC1812], [RFC1122] and [RFC1123] is also obsoleted" — §7, `rfc3260.txt:348-349`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with the TOS bits set through a DS node. Check that the node does not choose a route or a queue by the TOS bits of RFC 1812.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 to §3 (the introduction, the SLA terms and the PHB groups), §5 (ordered aggregates), §6 (the unknown DSCPs, level 3), §8 (IANA), §9 (the pending changes), and §10 onward.

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc3260.txt:159-160`, `rfc3260.txt:317-318`: section headings and blank lines.
- `rfc3260.txt:162-164`: the statement that RFC 2474 renames the TOS octet; history.
- `rfc3260.txt:166-174`, `rfc3260.txt:330-342`: blank lines, page footers, form feeds and page headers.
- `rfc3260.txt:175-176`: "It has been pointed out that this leads to inconsistencies and ambiguities." is motivation.
- `rfc3260.txt:179-181`: the note that the old text uses DSCP in two senses; an explanation of the problem.
- `rfc3260.txt:183-185`: the statement that the old text conflicts with BCP 37; rationale.
- `rfc3260.txt:187-189`: the IANA allocation rule; an administrative note on registry practice, not node behavior.
- `rfc3260.txt:191-192`: the consensus of the working group; rationale.
- `rfc3260.txt:194-195`: the line that introduces the new definitions; the definitions are in DSFC-5 and DSFC-6.
- `rfc3260.txt:208`, `rfc3260.txt:212`, `rfc3260.txt:214`: blank lines.
- `rfc3260.txt:319-326`: history of RFC 1349, OSPF extensions and their removal; no rule.
- `rfc3260.txt:327`, `rfc3260.txt:330`, `rfc3260.txt:345`, `rfc3260.txt:350-351`: the quote introducers, the closing mark and "Also see [RFC2780]"; a pointer with no rule.
