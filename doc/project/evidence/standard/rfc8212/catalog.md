# RFC 8212 (Default External BGP Route Propagation Behavior without Policies) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC8212-*` · **Stands on:** [bgp/standards.md](../../protocol/bgp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 8212, of July 2017, Proposed Standard: the default policy of an external BGP session. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc8212.txt`](../../../../../../standards/RFC/rfc8212.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc8212.txt>.

The family of documents and the in-scope set are in [`bgp/standards.md`](../../protocol/bgp/standards.md). The features these statements build are in [`bgp/features.md`](../../protocol/bgp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`bgp/coverage.md`](../../model/bgp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc8212.txt:690-693` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §3 (the changes to RFC 4271). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC8212-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure, and an event paragraph of a state of the Finite State Machine, is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of a message on the TCP connection, the presence, absence or order of a message, or a connection that opens or closes), `end-to-end` (what a speaker accepts, installs, selects or ignores, seen in what it advertises afterwards or in its routing table), `error-signal` (a NOTIFICATION message, or a connection that a speaker closes because of an error), `internal` (state inside a speaker: a state of the Finite State Machine, a timer, a counter, a RIB, a session attribute), `encoding` (the exact bit layout, sizes, byte order).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC8212-EBGP-1](#rfc8212-ebgp-1) | A BGP speaker may offer a configuration option that deviates from the default behaviors of this section. |
| [RFC8212-EBGP-2](#rfc8212-ebgp-2) | Routes in an Adj-RIB-In of an external peer are not eligible in the Decision Process when no explicit Import Policy is applied. |
| [RFC8212-EBGP-3](#rfc8212-ebgp-3) | A BGP speaker adds no routes to an Adj-RIB-Out of an external peer when no explicit Export Policy is applied. |

## EBGP: Changes to RFC 4271

### RFC8212-EBGP-1

**A BGP speaker may offer a configuration option that deviates from the default behaviors of this section.**

> "A BGP speaker MAY provide a
> configuration option to deviate from the following updated behaviors." — §3, `rfc8212.txt:149-150`

- Strength: may. Class: internal.
- Check idea: Look for a configuration option of the BGP speaker that turns off the default of rejecting routes without policy. The result is observable only with the option set.

### RFC8212-EBGP-2

**Routes in an Adj-RIB-In of an external peer are not eligible in the Decision Process when no explicit Import Policy is applied.**

> "Routes contained in an Adj-RIB-In associated with an EBGP peer
> SHALL NOT be considered eligible in the Decision Process if no
> explicit Import Policy has been applied." — §3, `rfc8212.txt:156-158`

- Strength: must not. Class: end-to-end.
- Check idea: Configure an external peer on the BGP speaker with no Import Policy. Send an UPDATE message from the peer. Check that the route is not in the Loc-RIB and is not advertised to other peers.

### RFC8212-EBGP-3

**A BGP speaker adds no routes to an Adj-RIB-Out of an external peer when no explicit Export Policy is applied.**

> "Routes SHALL NOT be added to an Adj-RIB-Out associated with an
> EBGP peer if no explicit Export Policy has been applied." — §3, `rfc8212.txt:164-165`

- Strength: must not. Class: end-to-end.
- Check idea: Configure an external peer on the BGP speaker with no Export Policy and put routes in the Loc-RIB. Check that the speaker sends no UPDATE message with routes to the peer.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 and §2 (the introduction and the terms), and §4 to §6 (security, IANA and references).

**Parts of the in-scope sections that state no behavior of a speaker**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc8212.txt:145-147`: section title and purpose statement; the rules follow in EBGP-1 to EBGP-3.
- `rfc8212.txt:152-154`, `rfc8212.txt:160-162`: where the paragraphs are added in RFC 4271; location of the text change.
- `rfc8212.txt:166-174`: blank lines, page footer and header.
