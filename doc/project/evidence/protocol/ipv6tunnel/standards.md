# IPv6 tunneling — standards family and in-scope set

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

Step 2 artifact of the standards test workflow. This document maps the family of standards around generic packet tunneling in IPv6, and pins the set that a level 2 pass tests against.

The relationships come from the RFC-editor metadata (`https://www.rfc-editor.org/rfc/rfcNNNN.json`), retrieved 2026-09-23.

## Target level

**Level 2 — Core** (see [the levels of the guide](../../../guide/derive-tests-from-a-standard.md#levels-of-depth)). The level 1 pass of 2026-09-23 mapped the family, pinned the in-scope set and recorded the claims of the model. The level 2 pass of 2026-10-29 writes the catalog of RFC 2473, the feature map, the checks and the tests.

The level 2 pass moved three sections from level 3 to level 2: §4 (Nested Encapsulation, `rfc2473.txt:585`, with the Tunnel Encapsulation Limit option, loopback and routing loops), §7 (Packet Size Issues, `rfc2473.txt:1133`) and §8 (Error Processing and Reporting, `rfc2473.txt:1219`). The level 1 pass put them at level 3 because they "need a crafted or oversized packet". But the guide decides a level by the toolset of a check: "An absence step alone stays at level 2: a don't-fragment discard or a TTL expiry needs only observation". An oversized packet is not a crafted packet; a nested tunnel and an encapsulation limit are configuration; and an error inside the tunnel follows from a route that a node does not have. A check of each needs only configuration and observation.

| To reach | Add to the in-scope set | Why |
| --- | --- | --- |
| level 2, Core | nothing new; RFC 2473 §2 (Terminology, `rfc2473.txt:105`), §3 to §3.4 (`rfc2473.txt:204,292,350,360,407`), §4 to §4.1.3 (`rfc2473.txt:585,643,679,804,820`), §5 and §5.1 (`rfc2473.txt:862,939`), §6 to §6.7 (`rfc2473.txt:1019`), §7 to §7.2 (`rfc2473.txt:1133,1166,1199`), and §8 to §8.4 (`rfc2473.txt:1219,1481,1544,1599,1655`) | everything that a check shows by configuration and observation alone: encapsulation at the entry point and the fields of the tunnel header, processing inside the tunnel, decapsulation at the exit point, nested tunnels with the encapsulation limit, loopback encapsulation, a packet too big for the tunnel, and the report of an error inside the tunnel |
| level 3, Edge | nothing new | the rules for a packet that no configuration makes: a header that the entry point cannot parse because it is encrypted or of an unknown type (§4.1.1 (a) (iv), `rfc2473.txt:746-748`), and a tunnel packet that a node changes or damages on its way; each needs a crafted or changed packet |
| level 4, Dynamics | nothing new | this document defines no timer and no control loop of its own; the Path MTU discovery that §6.7 names uses the timers of the Path MTU documents, the concern of the IPv6 pass |
| level 5, Complete | nothing new | the optional mechanisms of the document: the tunnel extension headers that a configuration adds (§5.1, `rfc2473.txt:941-944`), with their order (§3.1) and their processing inside the tunnel (§3.2); a Traffic Class copied from the original header (§6.4); an exit point with an anycast or a multicast address (§3, `rfc2473.txt:231-239`); and a secure tunnel (§9, `rfc2473.txt:1665`), whose security headers are those of the IPsec documents |

What a pass actually reached is not recorded here. It is in [`model/ipv6tunnel/coverage.md`](../../model/ipv6tunnel/coverage.md#achieved-level).

## Document list

| Document | Title | Date | Status | Relation | Downloaded |
| --- | --- | --- | --- | --- | --- |
| RFC 2473 | Generic Packet Tunneling in IPv6 Specification | December 1998 | Proposed Standard | `base` | [`standards/RFC/rfc2473.txt`](../../../../../../standards/RFC/rfc2473.txt), 2026-09-23 |

Source of the text:

- `rfc2473.txt` in [`standards/RFC/`](../../../../../../standards/RFC/rfc2473.txt) — <https://www.rfc-editor.org/rfc/rfc2473.txt>, downloaded 2026-09-23.

The register shows no `obsoletes`, `obsoleted by`, `updates` or `updated by` relation for RFC 2473 at all — checked directly. It is the sole document of this family, with no relative to add at any level: the cleanest register entry of the three protocols in this wave.

RFC 2473 postdates RFC 2119 by a year and formally adopts its keywords (`rfc2473.txt:101-103`: "The keywords MUST, MUST NOT, MAY, OPTIONAL, REQUIRED, RECOMMENDED, SHALL, SHALL NOT, SHOULD, SHOULD NOT are to be interpreted as defined in RFC 2119."), but the keywords never appear again: "MUST", "SHOULD" and "MAY" are each on exactly one line of the 36-page document — the boilerplate sentence itself. Every other statement of substance is descriptive prose, so nearly every catalog entry a level 2 pass writes will carry the strength `description`, the same pattern the RIP and ARP passes found in their oldest base documents, but reached here by a document that cites RFC 2119 and then does not use it.

## Override table

No entries. RFC 2473 is the only document of the family, and the register shows no relative that could override one of its clauses.

## In-scope set

The set that a level 2 pass tests against:

| Document | Version | Catalog file |
| --- | --- | --- |
| RFC 2473 | December 1998, Proposed Standard, no revision of the body since; §2 to §8 for level 2, and the whole document in the catalog | [`standard/rfc2473/catalog.md`](../../standard/rfc2473/catalog.md) |

Out of scope: none. RFC 2473 has no relative in the register, so there is no document to place in an out-of-scope table for this protocol.
