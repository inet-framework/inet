# RFC 2597 (Assured Forwarding PHB Group) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC2597-*` · **Stands on:** [diffserv/standards.md](../../protocol/diffserv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 2597, of June 1999, Proposed Standard: the Assured Forwarding PHB group. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc2597.txt`](../../../../../../standards/RFC/rfc2597.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc2597.txt>.

The family of documents and the in-scope set are in [`diffserv/standards.md`](../../protocol/diffserv/standards.md). The features these statements build are in [`diffserv/features.md`](../../protocol/diffserv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`diffserv/coverage.md`](../../model/diffserv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc2597.txt:120-123` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §2 (the AF PHB group), §4 (queueing and discard) and §6 (the recommended codepoints). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC2597-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (the DSCP or another field of the IP header of a packet that a node sends, or the presence or absence of a packet), `end-to-end` (what happens to the packets of a traffic stream: which are forwarded, dropped, delayed or reordered, at which rate), `error-signal` (what a node does with a packet that has an unknown or an improperly mapped DSCP), `internal` (state inside a node: a token bucket, a meter parameter, a classifier rule, a queue), `encoding` (the exact bit layout of the DS field and the codepoints).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC2597-AFG-1](#rfc2597-afg-1) | The AF PHB group gives N independent AF classes, and each AF class has M levels of drop precedence; the codepoint of a packet of class i and drop precedence j is AFij. |
| [RFC2597-AFG-2](#rfc2597-afg-2) | The general use AF PHB group has four AF classes with three levels of drop precedence in each class. |
| [RFC2597-AFG-3](#rfc2597-afg-3) | A domain may define more AF classes or more levels of drop precedence for local use. |
| [RFC2597-AFG-4](#rfc2597-afg-4) | A DS node implements all four general use AF classes. |
| [RFC2597-AFG-5](#rfc2597-afg-5) | A DS node forwards the packets of one AF class independently from the packets of another AF class. |
| [RFC2597-AFG-6](#rfc2597-afg-6) | A DS node does not aggregate two or more AF classes together. |
| [RFC2597-AFG-7](#rfc2597-afg-7) | A DS node allocates a configurable minimum amount of buffer space and bandwidth to each implemented AF class. |
| [RFC2597-AFG-8](#rfc2597-afg-8) | A DS node services each AF class so that the class gets its configured service rate over small and over large time scales. |
| [RFC2597-AFG-9](#rfc2597-afg-9) | An AF class can get more forwarding resources than its minimum when excess resources are free. |
| [RFC2597-AFG-10](#rfc2597-afg-10) | An implementation states which algorithms it supports for the allocation of excess resources and how to set their parameters. |
| [RFC2597-AFG-11](#rfc2597-afg-11) | Within an AF class, a DS node does not forward a packet with drop precedence p with smaller probability than a packet with drop precedence q when p is smaller than q. |
| [RFC2597-AFG-12](#rfc2597-afg-12) | Within each AF class, a DS node accepts all three drop precedence codepoints. |
| [RFC2597-AFG-13](#rfc2597-afg-13) | The three drop precedence codepoints of one AF class yield at least two different levels of loss probability. |
| [RFC2597-AFG-14](#rfc2597-afg-14) | In networks with rare and brief transient congestion, a DS node may implement only two levels of loss probability per AF class. |
| [RFC2597-AFG-15](#rfc2597-afg-15) | In DS domains where congestion is common, a DS node supports three different levels of loss probability. |
| [RFC2597-AFG-16](#rfc2597-afg-16) | With two levels of loss probability, the codepoint AFx1 yields the lower loss probability. |
| [RFC2597-AFG-17](#rfc2597-afg-17) | With two levels of loss probability, the codepoints AFx2 and AFx3 yield the higher loss probability. |
| [RFC2597-AFG-18](#rfc2597-afg-18) | A DS node does not reorder the AF packets of one microflow that belong to the same AF class, whatever their drop precedence. |
| [RFC2597-AFG-19](#rfc2597-afg-19) | The AF PHB group has no quantifiable timing requirement for delay or delay variation. |
| [RFC2597-AFG-20](#rfc2597-afg-20) | The AF PHB group is usable for end-to-end services and for domain edge-to-domain edge services. |
| [RFC2597-AFQ-1](#rfc2597-afq-1) | An AF implementation tries to minimize long-term congestion within each class and allows short-term congestion from bursts. |
| [RFC2597-AFQ-2](#rfc2597-afq-2) | The minimization of long-term congestion needs an active queue management algorithm. |
| [RFC2597-AFQ-3](#rfc2597-afq-3) | An AF implementation detects long-term congestion in each class and responds with packet drops; it queues packets of short-term congestion. |
| [RFC2597-AFQ-4](#rfc2597-afq-4) | The AF implementation has a smoothing function that computes a smoothed congestion level from the instantaneous congestion level, and the dropping algorithm uses it. |
| [RFC2597-AFQ-5](#rfc2597-afq-5) | The dropping algorithm is insensitive to the short-term traffic characteristics of the microflows that use an AF class. |
| [RFC2597-AFQ-6](#rfc2597-afq-6) | Flows with different short-term burst shapes and identical longer-term packet rates have packets discarded with essentially equal probability. |
| [RFC2597-AFQ-7](#rfc2597-afq-7) | The dropping algorithm treats all packets of one class and one precedence level identically. |
| [RFC2597-AFQ-8](#rfc2597-afq-8) | At a given smoothed congestion level, the discard rate of a microflow within one precedence level is proportional to the share of that flow in the traffic of that level. |
| [RFC2597-AFQ-9](#rfc2597-afq-9) | The level of packet discard at each drop precedence rises gradually, and not abruptly, with congestion. |
| [RFC2597-AFQ-10](#rfc2597-afq-10) | The control parameters of the dropping algorithm are configurable independently for each drop precedence and for each AF class. |
| [RFC2597-AFCP-1](#rfc2597-afcp-1) | The recommended AF codepoints do not overlap with any other general use PHB group. |
| [RFC2597-AFCP-2](#rfc2597-afcp-2) | The recommended codepoint of AF11 is 001010. |
| [RFC2597-AFCP-3](#rfc2597-afcp-3) | The recommended codepoint of AF12 is 001100. |
| [RFC2597-AFCP-4](#rfc2597-afcp-4) | The recommended codepoint of AF13 is 001110. |
| [RFC2597-AFCP-5](#rfc2597-afcp-5) | The recommended codepoint of AF21 is 010010. |
| [RFC2597-AFCP-6](#rfc2597-afcp-6) | The recommended codepoint of AF22 is 010100. |
| [RFC2597-AFCP-7](#rfc2597-afcp-7) | The recommended codepoint of AF23 is 010110. |
| [RFC2597-AFCP-8](#rfc2597-afcp-8) | The recommended codepoint of AF31 is 011010. |
| [RFC2597-AFCP-9](#rfc2597-afcp-9) | The recommended codepoint of AF32 is 011100. |
| [RFC2597-AFCP-10](#rfc2597-afcp-10) | The recommended codepoint of AF33 is 011110. |
| [RFC2597-AFCP-11](#rfc2597-afcp-11) | The recommended codepoint of AF41 is 100010. |
| [RFC2597-AFCP-12](#rfc2597-afcp-12) | The recommended codepoint of AF42 is 100100. |
| [RFC2597-AFCP-13](#rfc2597-afcp-13) | The recommended codepoint of AF43 is 100110. |

## AFG: The AF PHB group

### RFC2597-AFG-1

**The AF PHB group gives N independent AF classes, and each AF class has M levels of drop precedence; the codepoint of a packet of class i and drop precedence j is AFij.**

> "Assured Forwarding (AF) PHB group provides forwarding of IP packets
>    in N independent AF classes.  Within each AF class, an IP packet is
>    assigned one of M different levels of drop precedence.  An IP packet
>    that belongs to an AF class i and has drop precedence j is marked
>    with the AF codepoint AFij, where 1 <= i <= N and 1 <= j <= M." — §2, `rfc2597.txt:121-125`

- Strength: description. Class: wire.
- Check idea: Send packets of each AF class and drop precedence through the DS node. Check that each packet keeps its AFij codepoint and that the classes are separate.

### RFC2597-AFG-2

**The general use AF PHB group has four AF classes with three levels of drop precedence in each class.**

> "Currently, four classes (N=4) with three levels of drop precedence in
>    each class (M=3) are defined for general use." — §2, `rfc2597.txt:126-128`

- Strength: description. Class: encoding.
- Check idea: Check that the DS node tells four AF classes apart and three drop precedences in each class, so twelve AFij codepoints in all.

### RFC2597-AFG-3

**A domain may define more AF classes or more levels of drop precedence for local use.**

> "More AF classes or
>    levels of drop precedence MAY be defined for local use." — §2, `rfc2597.txt:127-128`

- Strength: may. Class: wire.
- Check idea: Configure a DS node with an extra AF class or an extra drop precedence for local use. Check that it treats these packets as its own AF class or level.

### RFC2597-AFG-4

**A DS node implements all four general use AF classes.**

> "A DS node SHOULD implement all four general use AF classes." — §2, `rfc2597.txt:130`

- Strength: should. Class: end-to-end.
- Check idea: Send packets of AF class 1 to AF class 4 to the DS node. Check that it forwards the packets of every class with the AF treatment.

### RFC2597-AFG-5

**A DS node forwards the packets of one AF class independently from the packets of another AF class.**

> "Packets
>    in one AF class MUST be forwarded independently from packets in
>    another AF class" — §2, `rfc2597.txt:130-132`

- Strength: must. Class: end-to-end.
- Check idea: Overload one AF class and send a light stream in another AF class. Check that the stream of the second class keeps its forwarding.

### RFC2597-AFG-6

**A DS node does not aggregate two or more AF classes together.**

> "a DS node MUST NOT aggregate two or more AF
>    classes together." — §2, `rfc2597.txt:132-133`

- Strength: must not. Class: end-to-end.
- Check idea: Load two AF classes at the same time. Check that each class has its own queue state and its own drop decisions, and that the packets of one class do not change the loss of the other.

### RFC2597-AFG-7

**A DS node allocates a configurable minimum amount of buffer space and bandwidth to each implemented AF class.**

> "A DS node MUST allocate a configurable, minimum amount of forwarding
>    resources (buffer space and bandwidth) to each implemented AF class." — §2, `rfc2597.txt:135-136`

- Strength: must. Class: internal.
- Check idea: Configure a minimum buffer space and a minimum bandwidth for an AF class. Check that the DS node accepts the values and keeps them for that class when other classes are busy.

### RFC2597-AFG-8

**A DS node services each AF class so that the class gets its configured service rate over small and over large time scales.**

> "Each class SHOULD be serviced in a manner to achieve the configured
>    service rate (bandwidth) over both small and large time scales." — §2, `rfc2597.txt:137-138`

- Strength: should. Class: end-to-end.
- Check idea: Keep all AF classes backlogged. Measure the rate of each class over short and over long intervals. Check that each rate is near its configured service rate.

### RFC2597-AFG-9

**An AF class can get more forwarding resources than its minimum when excess resources are free.**

> "An AF class MAY also be configurable to receive more forwarding
>    resources than the minimum when excess resources are available either
>    from other AF classes or from other PHB groups." — §2, `rfc2597.txt:140-142`

- Strength: may. Class: end-to-end.
- Check idea: Keep one AF class backlogged and leave the other classes and PHB groups idle. Check that the class gets more than its minimum rate.

### RFC2597-AFG-10

**An implementation states which algorithms it supports for the allocation of excess resources and how to set their parameters.**

> "This memo does not
>    specify how the excess resources should be allocated, but
>    implementations MUST specify what algorithms are actually supported
>    and how they can be parameterized." — §2, `rfc2597.txt:142-145`

- Strength: must. Class: internal.
- Check idea: Read the documentation of the implementation. Check that it names each excess allocation algorithm and each parameter of it.

### RFC2597-AFG-11

**Within an AF class, a DS node does not forward a packet with drop precedence p with smaller probability than a packet with drop precedence q when p is smaller than q.**

> "Within an AF class, a DS node MUST NOT forward an IP packet with
>    smaller probability if it contains a drop precedence value p than if
>    it contains a drop precedence value q when p < q." — §2, `rfc2597.txt:147-149`

- Strength: must not. Class: end-to-end.
- Check idea: Send equal loads of packets with each drop precedence in one AF class into a congested DS node. Check that the forwarded share of drop precedence p is not smaller than that of q when p is smaller than q.

### RFC2597-AFG-12

**Within each AF class, a DS node accepts all three drop precedence codepoints.**

> "Within each AF class, a DS node MUST accept all three drop precedence
>    codepoints" — §2, `rfc2597.txt:153-154`

- Strength: must. Class: wire.
- Check idea: Send packets with AFx1, AFx2 and AFx3 in turn. Check that the DS node accepts and forwards each of them as an AF packet.

### RFC2597-AFG-13

**The three drop precedence codepoints of one AF class yield at least two different levels of loss probability.**

> "they MUST yield at least two different levels of loss
>    probability." — §2, `rfc2597.txt:154-155`

- Strength: must. Class: end-to-end.
- Check idea: Congest one AF class and send packets of all three drop precedences. Check that the measured loss shows at least two different levels.

### RFC2597-AFG-14

**In networks with rare and brief transient congestion, a DS node may implement only two levels of loss probability per AF class.**

> "In some networks, particularly in enterprise networks,
>    where transient congestion is a rare and brief occurrence, it may be
>    reasonable for a DS node to implement only two different levels of
>    loss probability per AF class." — §2, `rfc2597.txt:155-158`

- Strength: may. Class: end-to-end.
- Check idea: Use a DS node that has two levels of loss probability per AF class. Check that it still accepts all three codepoints and gives them two loss levels.

### RFC2597-AFG-15

**In DS domains where congestion is common, a DS node supports three different levels of loss probability.**

> "three different levels of loss probability SHOULD be
>    supported in DS domains where congestion is a common occurrence." — §2, `rfc2597.txt:159-160`

- Strength: should. Class: end-to-end.
- Check idea: Congest one AF class strongly and send packets of all three drop precedences. Check that AFx1, AFx2 and AFx3 show three different loss levels.

### RFC2597-AFG-16

**With two levels of loss probability, the codepoint AFx1 yields the lower loss probability.**

> "If a DS node only implements two different levels of loss probability
>    for an AF class x, the codepoint AFx1 MUST yield the lower loss
>    probability" — §2, `rfc2597.txt:162-164`

- Strength: must. Class: end-to-end.
- Check idea: Use a DS node with two loss levels and congest AF class x. Check that the loss of AFx1 is lower than the loss of AFx2 and of AFx3.

### RFC2597-AFG-17

**With two levels of loss probability, the codepoints AFx2 and AFx3 yield the higher loss probability.**

> "and the codepoints AFx2 and AFx3 MUST yield the higher
>    loss probability." — §2, `rfc2597.txt:164-165`

- Strength: must. Class: end-to-end.
- Check idea: Use a DS node with two loss levels and congest AF class x. Check that AFx2 and AFx3 show the same, higher loss than AFx1.

### RFC2597-AFG-18

**A DS node does not reorder the AF packets of one microflow that belong to the same AF class, whatever their drop precedence.**

> "A DS node MUST NOT reorder AF packets of the same microflow when they
>    belong to the same AF class regardless of their drop precedence." — §2, `rfc2597.txt:175-176`

- Strength: must not. Class: end-to-end.
- Check idea: Send one microflow whose packets carry mixed drop precedences of one AF class through a congested DS node. Check that the packets that leave keep the order of arrival.

### RFC2597-AFG-19

**The AF PHB group has no quantifiable timing requirement for delay or delay variation.**

> "There are no quantifiable timing requirements (delay or delay
>    variation) associated with the forwarding of AF packets." — §2, `rfc2597.txt:177-178`

- Strength: description. Class: end-to-end.
- Check idea: Measure the delay and the delay variation of AF packets. Check that the specification gives no bound to compare them with.

### RFC2597-AFG-20

**The AF PHB group is usable for end-to-end services and for domain edge-to-domain edge services.**

> "The AF PHB group MAY be used to implement both end-to-end and domain
>    edge-to-domain edge services." — §2, `rfc2597.txt:183-184`

- Strength: may. Class: end-to-end.
- Check idea: Send an AF stream across one domain and across several domains. Check that the AF treatment holds from edge to edge and from end to end.

## AFQ: Queueing and discard behavior

### RFC2597-AFQ-1

**An AF implementation tries to minimize long-term congestion within each class and allows short-term congestion from bursts.**

> "An AF implementation MUST attempt to minimize long-term congestion
>    within each class, while allowing short-term congestion resulting
>    from bursts." — §4, `rfc2597.txt:202-204`

- Strength: must. Class: end-to-end.
- Check idea: Offer a long-term overload to one AF class, and in another run a short burst. Check that the queue stays short in the first run and that the burst passes in the second run.

### RFC2597-AFQ-2

**The minimization of long-term congestion needs an active queue management algorithm.**

> "This requires an active queue management algorithm." — §4, `rfc2597.txt:204`

- Strength: description. Class: internal.
- Check idea: Offer a long-term overload to one AF class. Check that the DS node drops packets before the queue is full.

### RFC2597-AFQ-3

**An AF implementation detects long-term congestion in each class and responds with packet drops; it queues packets of short-term congestion.**

> "An AF implementation MUST detect and respond to long-term congestion
>    within each class by dropping packets, while handling short-term
>    congestion (packet bursts) by queueing packets." — §4, `rfc2597.txt:209-211`

- Strength: must. Class: end-to-end.
- Check idea: Send a short burst to an AF class and then a long-term overload. Check that the burst is queued without drops and that the overload causes drops.

### RFC2597-AFQ-4

**The AF implementation has a smoothing function that computes a smoothed congestion level from the instantaneous congestion level, and the dropping algorithm uses it.**

> "This implies the
>    presence of a smoothing or filtering function that monitors the
>    instantaneous congestion level and computes a smoothed congestion
>    level.  The dropping algorithm uses this smoothed congestion level to
>    determine when packets should be discarded." — §4, `rfc2597.txt:211-215`

- Strength: description. Class: internal.
- Check idea: Apply a short burst and a steady load of the same average. Check that the drop decisions follow the smoothed level and not the instantaneous queue length.

### RFC2597-AFQ-5

**The dropping algorithm is insensitive to the short-term traffic characteristics of the microflows that use an AF class.**

> "The dropping algorithm MUST be insensitive to the short-term traffic
>    characteristics of the microflows using an AF class." — §4, `rfc2597.txt:217-218`

- Strength: must. Class: end-to-end.
- Check idea: Send two microflows with the same long-term rate and different burst shapes into one AF class. Check that both microflows lose the same share of packets.

### RFC2597-AFQ-6

**Flows with different short-term burst shapes and identical longer-term packet rates have packets discarded with essentially equal probability.**

> "That is, flows
>    with different short-term burst shapes but identical longer-term
>    packet rates should have packets discarded with essentially equal
>    probability." — §4, `rfc2597.txt:218-221`

- Strength: should. Class: end-to-end.
- Check idea: Send a smooth flow and a bursty flow of the same mean rate and drop precedence. Check that their measured drop probabilities are essentially equal.

### RFC2597-AFQ-7

**The dropping algorithm treats all packets of one class and one precedence level identically.**

> "The dropping algorithm MUST treat all packets within a single class
>    and precedence level identically." — §4, `rfc2597.txt:231-232`

- Strength: must. Class: end-to-end.
- Check idea: Send packets of different microflows with the same AF class and drop precedence. Check that the drop probability does not depend on the microflow.

### RFC2597-AFQ-8

**At a given smoothed congestion level, the discard rate of a microflow within one precedence level is proportional to the share of that flow in the traffic of that level.**

> "This implies that for any given
>    smoothed congestion level, the discard rate of a particular
>    microflow's packets within a single precedence level will be
>    proportional to that flow's percentage of the total amount of traffic
>    passing through that precedence level." — §4, `rfc2597.txt:232-236`

- Strength: description. Class: end-to-end.
- Check idea: Send two microflows of different rates at one drop precedence of one AF class under constant congestion. Check that the number of discards of each flow is proportional to its rate.

### RFC2597-AFQ-9

**The level of packet discard at each drop precedence rises gradually, and not abruptly, with congestion.**

> "The congestion indication feedback to the end nodes, and thus the
>    level of packet discard at each drop precedence in relation to
>    congestion, MUST be gradual rather than abrupt, to allow the overall
>    system to reach a stable operating point." — §4, `rfc2597.txt:238-241`

- Strength: must. Class: end-to-end.
- Check idea: Raise the offered load of one AF class step by step. Check that the drop probability of each drop precedence rises in small steps and does not jump from zero to one.

### RFC2597-AFQ-10

**The control parameters of the dropping algorithm are configurable independently for each drop precedence and for each AF class.**

> "the dropping algorithm control parameters MUST be
>    independently configurable for each packet drop precedence and for
>    each AF class." — §4, `rfc2597.txt:253-255`

- Strength: must. Class: internal.
- Check idea: Set different dropping parameters for each drop precedence of each AF class. Check that each setting changes the drops of its own class and precedence only.

## AFCP: Recommended codepoints

### RFC2597-AFCP-1

**The recommended AF codepoints do not overlap with any other general use PHB group.**

> "These codepoints do not overlap with any other general use PHB
>    groups." — §6, `rfc2597.txt:290-291`

- Strength: description. Class: encoding.
- Check idea: Compare the twelve recommended AF codepoints with the codepoints of the other general use PHB groups. Check that no value is in both sets.

### RFC2597-AFCP-2

**The recommended codepoint of AF11 is 001010.**

> "AF11 = '
>    001010'" — §6, `rfc2597.txt:293-294`

- Strength: should. Class: wire.
- Check idea: Send packets of AF class 1 with low drop precedence from a DS node that marks AF11. Check that the DSCP in the IP header is 001010.

### RFC2597-AFCP-3

**The recommended codepoint of AF12 is 001100.**

> "AF12 = '001100'" — §6, `rfc2597.txt:294`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF12. Check that the DSCP in the IP header is 001100.

### RFC2597-AFCP-4

**The recommended codepoint of AF13 is 001110.**

> "AF13 = '001110'" — §6, `rfc2597.txt:294`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF13. Check that the DSCP in the IP header is 001110.

### RFC2597-AFCP-5

**The recommended codepoint of AF21 is 010010.**

> "AF21 = '010010'" — §6, `rfc2597.txt:294`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF21. Check that the DSCP in the IP header is 010010.

### RFC2597-AFCP-6

**The recommended codepoint of AF22 is 010100.**

> "AF22 = '
>    010100'" — §6, `rfc2597.txt:294-295`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF22. Check that the DSCP in the IP header is 010100.

### RFC2597-AFCP-7

**The recommended codepoint of AF23 is 010110.**

> "AF23 = '010110'" — §6, `rfc2597.txt:295`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF23. Check that the DSCP in the IP header is 010110.

### RFC2597-AFCP-8

**The recommended codepoint of AF31 is 011010.**

> "AF31 = '011010'" — §6, `rfc2597.txt:295`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF31. Check that the DSCP in the IP header is 011010.

### RFC2597-AFCP-9

**The recommended codepoint of AF32 is 011100.**

> "AF32 = '011100'" — §6, `rfc2597.txt:295`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF32. Check that the DSCP in the IP header is 011100.

### RFC2597-AFCP-10

**The recommended codepoint of AF33 is 011110.**

> "AF33 = '
>    011110'" — §6, `rfc2597.txt:295-296`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF33. Check that the DSCP in the IP header is 011110.

### RFC2597-AFCP-11

**The recommended codepoint of AF41 is 100010.**

> "AF41 = '100010'" — §6, `rfc2597.txt:296`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF41. Check that the DSCP in the IP header is 100010.

### RFC2597-AFCP-12

**The recommended codepoint of AF42 is 100100.**

> "AF42 = '100100'" — §6, `rfc2597.txt:296`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF42. Check that the DSCP in the IP header is 100100.

### RFC2597-AFCP-13

**The recommended codepoint of AF43 is 100110.**

> "AF43 = '100110'" — §6, `rfc2597.txt:296`

- Strength: should. Class: wire.
- Check idea: Mark packets as AF43. Check that the DSCP in the IP header is 100110.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 (the purpose), §3 (the traffic conditioning actions), §5 (tunneling), §7 (the interactions with other PHB groups), and §8 onward.

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc2597.txt:149-151` — the note that the drop precedence rule needs no dequeue and discard of queued packets: an implementation hint, no rule.
- `rfc2597.txt:180-181` — pointer to Section 7 of the memo: a cross reference, no rule.
- `rfc2597.txt:198-200` — the introduction of Section 4: says what the section defines.
- `rfc2597.txt:205-207` — the RED example and the statement that the memo names no algorithm: an example; the requirement itself is in AFQ-1 and AFQ-3.
- `rfc2597.txt:221-222` — "One way to achieve this is to use randomness": an example of a way to meet AFQ-5.
- `rfc2597.txt:241-250` — the description of RED with two thresholds: an example of a way to meet AFQ-9.
- `rfc2597.txt:257-262` — the closing remarks of Section 4 on the range of discard behaviors and later versions: rationale, no rule.
- `rfc2597.txt:289-290` — the introduction of Section 6: the codepoints are in AFCP-2 to AFCP-13.
- `rfc2597.txt:293` (the word "RECOMMENDED") and `rfc2597.txt:296-297` — "The RECOMMENDED values ... are as follows" and "The table below summarizes ...": the keyword is carried by AFCP-2 to AFCP-13 (strength should); the sentence at 296-297 only introduces the table.
- `rfc2597.txt:299-304` — the table of codepoints: a summary of AFCP-2 to AFCP-13; it adds the mapping of rows to Low, Medium and High drop precedence, which AFG-1 and AFG-16 cover by the names AFx1, AFx2 and AFx3.
