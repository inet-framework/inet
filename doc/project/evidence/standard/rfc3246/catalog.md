# RFC 3246 (An Expedited Forwarding PHB) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC3246-*` · **Stands on:** [diffserv/standards.md](../../protocol/diffserv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 3246, of March 2002, Proposed Standard: the Expedited Forwarding PHB. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc3246.txt`](../../../../../../standards/RFC/rfc3246.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc3246.txt>.

The family of documents and the in-scope set are in [`diffserv/standards.md`](../../protocol/diffserv/standards.md). The features these statements build are in [`diffserv/features.md`](../../protocol/diffserv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`diffserv/coverage.md`](../../model/diffserv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc3246.txt:120-123` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §2 (the definition of the EF PHB). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC3246-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (the DSCP or another field of the IP header of a packet that a node sends, or the presence or absence of a packet), `end-to-end` (what happens to the packets of a traffic stream: which are forwarded, dropped, delayed or reordered, at which rate), `error-signal` (what a node does with a packet that has an unknown or an improperly mapped DSCP), `internal` (state inside a node: a token bucket, a meter parameter, a classifier rule, a queue), `encoding` (the exact bit layout of the DS field and the codepoints).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC3246-EFI-1](#rfc3246-efi-1) | The DS node should serve EF traffic at an output interface at no less than the configured rate R, whatever the load of non-EF traffic. |
| [RFC3246-EFI-2](#rfc3246-efi-2) | The departure time of a packet is the time when its last bit leaves the node. |
| [RFC3246-EFI-3](#rfc3246-efi-3) | The ideal departure time is the arrival time plus L_j/R when all earlier EF packets have already left the node. |
| [RFC3246-EFI-4](#rfc3246-efi-4) | The ideal time to transmit a packet of length L_j at the configured rate R is L_j/R. |
| [RFC3246-EFI-5](#rfc3246-efi-5) | When the previous EF packet left after its ideal departure time, the ideal start of service of the new packet is the later of the previous ideal departure time and the new arrival time. |
| [RFC3246-EFI-6](#rfc3246-efi-6) | When the previous EF packet left before its ideal departure time, the service of the new packet should start at the actual departure time of the previous packet. |
| [RFC3246-EFI-7](#rfc3246-efi-7) | The ideal departure time of the j-th packet is L_j/R seconds after the ideal start of its service. |
| [RFC3246-EFD-1](#rfc3246-efd-1) | A node that supports EF at the configured rate R on an interface must satisfy the aggregate equation d_j <= f_j + E_a for all j > 0. |
| [RFC3246-EFD-2](#rfc3246-efd-2) | The ideal departure time f_j is the larger of a_j and the smaller of d_j-1 and f_j-1, plus l_j/R, with f_0 = 0 and d_0 = 0. |
| [RFC3246-EFD-3](#rfc3246-efd-3) | The value d_j is the time when the last bit of the j-th departing EF packet leaves the node from the interface. |
| [RFC3246-EFD-4](#rfc3246-efd-4) | The value f_j is the target time at or before which the last bit of the j-th departing EF packet should leave the node. |
| [RFC3246-EFD-5](#rfc3246-efd-5) | The value a_j is the time when the last bit of the j-th EF packet for the output interface arrives at the node. |
| [RFC3246-EFD-6](#rfc3246-efd-6) | The value l_j is the size in bits of the j-th departing EF packet, measured on the IP datagram without lower layer overhead. |
| [RFC3246-EFD-7](#rfc3246-efd-7) | The value R is the EF configured rate at the output interface, in bits per second. |
| [RFC3246-EFD-8](#rfc3246-efd-8) | The error term E_a is the worst-case deviation between the real and the ideal departure time of an EF packet. |
| [RFC3246-EFD-9](#rfc3246-efd-9) | The time origin of the recursion should have no EF packets in the system, and d_0 and f_0 stand for no real packet. |
| [RFC3246-EFD-10](#rfc3246-efd-10) | For a_j and d_j, the last bit of a packet includes the layer 2 trailer, if present. |
| [RFC3246-EFD-11](#rfc3246-efd-11) | An EF-compliant node must be characterized by the range of R values it supports on each interface and by the E_a it can meet there. |
| [RFC3246-EFD-12](#rfc3246-efd-12) | The configured rate R may be the line rate or less. |
| [RFC3246-EFD-13](#rfc3246-efd-13) | The node may state E_a as one worst-case value for all R or as a function of R. |
| [RFC3246-EFD-14](#rfc3246-efd-14) | A node that supports EF at the configured rate R on an interface must also satisfy the packet equation D_j <= F_j + E_p for all j > 0. |
| [RFC3246-EFD-15](#rfc3246-efd-15) | The ideal departure time F_j is the larger of A_j and the smaller of D_j-1 and F_j-1, plus L_j/R, with F_0 = 0 and D_0 = 0. |
| [RFC3246-EFD-16](#rfc3246-efd-16) | The value D_j is the time when the last bit of the individual EF packet that was the j-th to arrive leaves the node. |
| [RFC3246-EFD-17](#rfc3246-efd-17) | The value F_j is the target departure time of the individual EF packet that arrived at time A_j. |
| [RFC3246-EFD-18](#rfc3246-efd-18) | The value A_j is the time when the last bit of the j-th EF packet for the output interface arrives at the node. |
| [RFC3246-EFD-19](#rfc3246-efd-19) | The value L_j is the size in bits of the j-th EF packet to arrive for the output interface, measured on the IP datagram without lower layer overhead. |
| [RFC3246-EFD-20](#rfc3246-efd-20) | The error term E_p is the worst-case deviation between the real and the ideal departure time of an individual EF packet. |
| [RFC3246-EFD-21](#rfc3246-efd-21) | The time origin of the second recursion should have no EF packets in the system, and D_0 and F_0 stand for no real packet. |
| [RFC3246-EFD-22](#rfc3246-efd-22) | For A_j and D_j, the last bit of a packet includes the layer 2 trailer, if present. |
| [RFC3246-EFD-23](#rfc3246-efd-23) | An EF-compliant node should be characterized by the range of R values it supports on each interface and by the E_p it can meet there. |
| [RFC3246-EFD-24](#rfc3246-efd-24) | The node may state E_p as one worst-case value for all R or as a function of R. |
| [RFC3246-EFD-25](#rfc3246-efd-25) | The node may state the value "undefined" for E_p. |
| [RFC3246-EFD-26](#rfc3246-efd-26) | When the arrival times of EF packets on different inputs cannot be told apart, a random tie-break may decide which packet arrived first. |
| [RFC3246-EFM-1](#rfc3246-efm-1) | A smaller E_a means that the node serves the EF aggregate more smoothly at rate R over short timescales. |
| [RFC3246-EFM-2](#rfc3246-efm-2) | A larger E_a means that the node serves the EF aggregate at rate R only over longer intervals, and it can fall further behind the ideal service. |
| [RFC3246-EFM-3](#rfc3246-efm-3) | A lower E_p means a tighter bound on the delay of an individual EF packet. |
| [RFC3246-EFM-4](#rfc3246-efm-4) | E_p is typically greater than or equal to E_a. |
| [RFC3246-EFM-5](#rfc3246-efm-5) | E_a measures the deviation from the ideal service of the aggregate; E_p measures also the non-FIFO treatment of packets in the aggregate. |
| [RFC3246-EFM-6](#rfc3246-efm-6) | With a known E_p and a known bound on the EF traffic offered to an output interface, the delay of EF traffic is bounded by D = B/R + E_p. |
| [RFC3246-EFM-7](#rfc3246-efm-7) | For eq_5, R is the configured EF service rate on the output interface. |
| [RFC3246-EFM-8](#rfc3246-efm-8) | For eq_5, the total EF load for the output interface from all inputs is bounded by a token bucket of rate r <= R and depth B. |
| [RFC3246-EFM-9](#rfc3246-efm-9) | The delay bound D also bounds the jitter, because the minimum delay is at least zero. |
| [RFC3246-EFM-10](#rfc3246-efm-10) | To give a tighter jitter bound, the node may state E_p as the sum E_fixed + E_variable. |
| [RFC3246-EFM-11](#rfc3246-efm-11) | E_fixed is the minimum delay that an EF packet can have through the node. |
| [RFC3246-EFM-12](#rfc3246-efm-12) | The node conforms to the EF definition when the conformance test removes the lost packets from the input stream. |
| [RFC3246-EFM-13](#rfc3246-efm-13) | The remaining packets form the arrival stream and the packets that left form the departure stream; conformance is verified on the packets that passed. |
| [RFC3246-EFM-14](#rfc3246-efm-14) | A node may state the operating region in which EF loss from congestion does not occur. |
| [RFC3246-EFM-15](#rfc3246-efm-15) | The node may state the loss-free region as the sum of the traffic of all inputs that a token bucket of rate r <= R and burst size B bounds. |
| [RFC3246-EFM-16](#rfc3246-efm-16) | The EF packets that are not lost must conform to the equations of Section 2.2. |
| [RFC3246-EFO-1](#rfc3246-efo-1) | The packets of one microflow in the EF aggregate should not be reordered in normal operation. |
| [RFC3246-EFO-2](#rfc3246-efo-2) | The recommended codepoint for the EF PHB is 101110. |
| [RFC3246-EFO-3](#rfc3246-efo-3) | A DS domain boundary may remark EF packets only to other codepoints that satisfy the EF PHB. |
| [RFC3246-EFO-4](#rfc3246-efo-4) | A DS domain should not demote or promote packets marked for EF to another PHB. |
| [RFC3246-EFO-5](#rfc3246-efo-5) | The node should mark the tunneling packet as EF when it tunnels EF packets. |
| [RFC3246-EFO-6](#rfc3246-efo-6) | The equations of Section 2.2 must hold at a node whatever the amount of non-EF traffic offered to it. |
| [RFC3246-EFO-7](#rfc3246-efo-7) | An EF implementation that lets EF traffic preempt other traffic without limit must have a means to limit the damage to other traffic. |
| [RFC3246-EFO-8](#rfc3246-efo-8) | Traffic that exceeds the EF limit must be discarded. |
| [RFC3246-EFO-9](#rfc3246-efo-9) | The network administrator must be able to set the maximum EF rate and, if it applies, the burst size. |

## EFI: The intuitive description of EF

### RFC3246-EFI-1

**The DS node should serve EF traffic at an output interface at no less than the configured rate R, whatever the load of non-EF traffic.**

> "the rate at which EF
> traffic is served at a given output interface should be at least the
> configured rate R, over a suitably defined interval, independent of
> the offered load of non-EF traffic to that interface." — §2.1, `rfc3246.txt:155-158`

- Strength: should. Class: end-to-end.
- Check idea: Offer EF traffic at a rate above R and a large load of non-EF traffic to one output interface. Measure the EF output rate over a long interval. Observe that it is at least R.

### RFC3246-EFI-2

**The departure time of a packet is the time when its last bit leaves the node.**

> "We define the
> departure time of a packet as the time when the last bit of that
> packet leaves the node." — §2.1, `rfc3246.txt:186-188`

- Strength: description. Class: internal.
- Check idea: Record the time at which the last bit of each EF packet leaves the output interface. Use this time as the departure time in all later checks.

### RFC3246-EFI-3

**The ideal departure time is the arrival time plus L_j/R when all earlier EF packets have already left the node.**

> "In the case when an EF packet arrives at a device when all the
> previous EF packets have already departed, the computation of the
> ideal departure time is simple.  Service of the packet should
> (ideally) start as soon as it arrives, so the ideal departure time is
> simply the arrival time plus the ideal time to transmit the packet at
> rate R." — §2.1, `rfc3246.txt:191-196`

- Strength: description. Class: internal.
- Check idea: Send one EF packet to an idle node. Observe that the packet leaves not later than its arrival time plus L_j/R, plus the error term.

### RFC3246-EFI-4

**The ideal time to transmit a packet of length L_j at the configured rate R is L_j/R.**

> "For a packet of length L_j, that transmission time at the
> configured rate R is L_j/R." — §2.1, `rfc3246.txt:196-197`

- Strength: description. Class: internal.
- Check idea: Configure R and send EF packets of different lengths. Compute L_j/R for each packet and compare it with the ideal service time in the later checks.

### RFC3246-EFI-5

**When the previous EF packet left after its ideal departure time, the ideal start of service of the new packet is the later of the previous ideal departure time and the new arrival time.**

> "If
> the previous (j-1-th) departure occurred after its own ideal
> departure time, then the scheduler is running "late".  In this case,
> the ideal time to start service of the new packet is the ideal
> departure time of the previous (j-1-th) packet, or the arrival time
> of the new packet, whichever is later, because we cannot expect a
> packet to begin service before it arrives." — §2.1, `rfc3246.txt:204-210`

- Strength: description. Class: internal.
- Check idea: Send a burst of EF packets so that the node is late. Compute the ideal start time of each packet as the later of the previous ideal departure time and the arrival time. Compare the real departures with it.

### RFC3246-EFI-6

**When the previous EF packet left before its ideal departure time, the service of the new packet should start at the actual departure time of the previous packet.**

> "If the previous (j-1-th)
> departure occurred before its own ideal departure time, then the
> scheduler is running "early".  In this case, service of the new
> packet should begin at the actual departure time of the previous
> packet." — §2.1, `rfc3246.txt:210-214`

- Strength: should. Class: internal.
- Check idea: Send EF packets so that the node serves them faster than the rate R. Compute the ideal start of each packet as the real departure time of the previous packet. Compare the real departures with it.

### RFC3246-EFI-7

**The ideal departure time of the j-th packet is L_j/R seconds after the ideal start of its service.**

> "Once we know the time at which service of the j-th packet should
> (ideally) begin, then the ideal departure time of the j-th packet is
> L_j/R seconds later." — §2.1, `rfc3246.txt:216-218`

- Strength: description. Class: internal.
- Check idea: For each EF packet, add L_j/R to the ideal start time. Observe that the real departure time is not later than this sum plus the error term.

## EFD: The formal definition

### RFC3246-EFD-1

**A node that supports EF at the configured rate R on an interface must satisfy the aggregate equation d_j <= f_j + E_a for all j > 0.**

> "A node that supports EF on an interface I at some configured rate R
> MUST satisfy the following equations:
>
>       d_j <= f_j + E_a for all j > 0                             (eq_1)" — §2.2, `rfc3246.txt:247-250`

- Strength: must. Class: end-to-end.
- Check idea: Offer EF packets to one output interface at the configured rate R. Record the arrival and departure time of every EF packet. Observe that each departure is not later than the ideal departure time plus E_a.

### RFC3246-EFD-2

**The ideal departure time f_j is the larger of a_j and the smaller of d_j-1 and f_j-1, plus l_j/R, with f_0 = 0 and d_0 = 0.**

> "where f_j is defined iteratively by
>
>       f_0 = 0, d_0 = 0
>
>       f_j = max(a_j, min(d_j-1, f_j-1)) + l_j/R,  for all j > 0  (eq_2)" — §2.2, `rfc3246.txt:252-256`

- Strength: description. Class: internal.
- Check idea: Compute f_j for every EF packet with the recursion from the recorded arrival and departure times. Use the result in the check of eq_1.

### RFC3246-EFD-3

**The value d_j is the time when the last bit of the j-th departing EF packet leaves the node from the interface.**

> "d_j is the time that the last bit of the j-th EF packet to
> depart actually leaves the node from the interface I." — §2.2, `rfc3246.txt:260-261`

- Strength: description. Class: internal.
- Check idea: Record the time of the last bit of each EF packet that leaves the interface, in the order of departure. Use the times as d_j.

### RFC3246-EFD-4

**The value f_j is the target time at or before which the last bit of the j-th departing EF packet should leave the node.**

> "f_j is the target departure time for the j-th EF packet to
> depart from I, the "ideal" time at or before which the last bit
> of that packet should leave the node." — §2.2, `rfc3246.txt:263-265`

- Strength: should. Class: internal.
- Check idea: Compute f_j from eq_2. Observe that the last bit of the j-th departing EF packet leaves not later than f_j plus E_a.

### RFC3246-EFD-5

**The value a_j is the time when the last bit of the j-th EF packet for the output interface arrives at the node.**

> "a_j is the time that the last bit of the j-th EF packet
> destined to the output I actually arrives at the node." — §2.2, `rfc3246.txt:267-268`

- Strength: description. Class: internal.
- Check idea: Record the time of the last bit of each EF packet that arrives and goes to the output interface. Use the times as a_j.

### RFC3246-EFD-6

**The value l_j is the size in bits of the j-th departing EF packet, measured on the IP datagram without lower layer overhead.**

> "l_j is the size (bits) of the j-th EF packet to depart from I.
> l_j is measured on the IP datagram (IP header plus payload) and
> does not include any lower layer (e.g. MAC layer) overhead." — §2.2, `rfc3246.txt:270-272`

- Strength: description. Class: internal.
- Check idea: Send EF packets with lower layer overhead. Compute l_j from the length of the IP header plus the payload only. Observe that the overhead is not in l_j.

### RFC3246-EFD-7

**The value R is the EF configured rate at the output interface, in bits per second.**

> "R is the EF configured rate at output I (in bits/second)." — §2.2, `rfc3246.txt:274`

- Strength: description. Class: internal.
- Check idea: Configure R in bits per second for the output interface. Use this value in eq_2 and in the check of the EF service rate.

### RFC3246-EFD-8

**The error term E_a is the worst-case deviation between the real and the ideal departure time of an EF packet.**

> "E_a is the error term for the treatment of the EF aggregate.
> Note that E_a represents the worst case deviation between the
> actual departure time of an EF packet and the ideal departure
> time of the same packet, i.e. E_a provides an upper bound on
> (d_j - f_j) for all j." — §2.2, `rfc3246.txt:287-291`

- Strength: description. Class: end-to-end.
- Check idea: Compute d_j - f_j for every EF packet of a long run. Observe that the largest value is not greater than the E_a that the node states.

### RFC3246-EFD-9

**The time origin of the recursion should have no EF packets in the system, and d_0 and f_0 stand for no real packet.**

> "d_0 and f_0 do not refer to a real packet departure but are
> used purely for the purposes of the recursion.  The time origin
> should be chosen such that no EF packets are in the system at
> time 0." — §2.2, `rfc3246.txt:293-296`

- Strength: should. Class: internal.
- Check idea: Start the measurement when no EF packet is in the node. Use that time as time 0 of the recursion.

### RFC3246-EFD-10

**For a_j and d_j, the last bit of a packet includes the layer 2 trailer, if present.**

> "for the definitions of a_j and d_j, the "last bit" of the
> packet includes the layer 2 trailer if present, because a
> packet cannot generally be considered available for forwarding
> until such a trailer has been received." — §2.2, `rfc3246.txt:298-301`

- Strength: description. Class: internal.
- Check idea: Send EF packets with a layer 2 trailer. Take a_j and d_j at the last bit of the trailer, not at the last bit of the IP datagram.

### RFC3246-EFD-11

**An EF-compliant node must be characterized by the range of R values it supports on each interface and by the E_a it can meet there.**

> "An EF-compliant node MUST be able to be characterized by the range of
> possible R values that it can support on each of its interfaces while
> conforming to these equations, and the value of E_a that can be met
> on each interface." — §2.2, `rfc3246.txt:303-306`

- Strength: must. Class: internal.
- Check idea: Read the supported range of R and the E_a value for each interface of the node. Set R at the ends of the range. Observe that eq_1 holds with the stated E_a.

### RFC3246-EFD-12

**The configured rate R may be the line rate or less.**

> "R may be line rate or less." — §2.2, `rfc3246.txt:306`

- Strength: may. Class: internal.
- Check idea: Set R to the line rate of the interface. Then set R to a lower value. Observe that the node conforms to eq_1 in both cases.

### RFC3246-EFD-13

**The node may state E_a as one worst-case value for all R or as a function of R.**

> "E_a MAY be specified
> as a worst-case value for all possible R values or MAY be expressed
> as a function of R." — §2.2, `rfc3246.txt:306-308`

- Strength: may. Class: internal.
- Check idea: Measure the largest d_j - f_j at several values of R. Observe that it stays within the stated worst-case value or within the stated function of R.

### RFC3246-EFD-14

**A node that supports EF at the configured rate R on an interface must also satisfy the packet equation D_j <= F_j + E_p for all j > 0.**

> "In addition, a node that supports EF on an interface I at some
> configured rate R MUST satisfy the following equations:
>
>       D_j <= F_j + E_p for all j > 0                             (eq_3)" — §2.2, `rfc3246.txt:316-319`

- Strength: must. Class: end-to-end.
- Check idea: Offer EF packets from several inputs to one output interface. Track each packet by its order of arrival. Observe that each packet leaves not later than its ideal departure time plus E_p.

### RFC3246-EFD-15

**The ideal departure time F_j is the larger of A_j and the smaller of D_j-1 and F_j-1, plus L_j/R, with F_0 = 0 and D_0 = 0.**

> "where F_j is defined iteratively by
>
>       F_0 = 0, D_0 = 0
>
>       F_j = max(A_j, min(D_j-1, F_j-1)) + L_j/R,  for all j > 0  (eq_4)" — §2.2, `rfc3246.txt:321-325`

- Strength: description. Class: internal.
- Check idea: Compute F_j for every EF packet with the recursion from the recorded arrival and departure times. Use the result in the check of eq_3.

### RFC3246-EFD-16

**The value D_j is the time when the last bit of the individual EF packet that was the j-th to arrive leaves the node.**

> "D_j is the actual departure time of the individual EF packet
> that arrived at the node destined for interface I at time A_j,
> i.e., given a packet which was the j-th EF packet destined for
> I to arrive at the node via any input, D_j is the time at which
> the last bit of that individual packet actually leaves the node
> from the interface I." — §2.2, `rfc3246.txt:329-334`

- Strength: description. Class: internal.
- Check idea: Number the EF packets in the order of arrival at the node. Record when the last bit of each numbered packet leaves the interface. Use these times as D_j.

### RFC3246-EFD-17

**The value F_j is the target departure time of the individual EF packet that arrived at time A_j.**

> "F_j is the target departure time for the individual EF packet
> that arrived at the node destined for interface I at time A_j." — §2.2, `rfc3246.txt:343-344`

- Strength: description. Class: internal.
- Check idea: Compute F_j from eq_4 for the packet that arrived at time A_j. Compare the real departure of that packet with it.

### RFC3246-EFD-18

**The value A_j is the time when the last bit of the j-th EF packet for the output interface arrives at the node.**

> "A_j is the time that the last bit of the j-th EF packet
> destined to the output I to arrive actually arrives at the
> node." — §2.2, `rfc3246.txt:346-348`

- Strength: description. Class: internal.
- Check idea: Record the time of the last bit of each EF packet that arrives, over all inputs, and goes to the output interface. Use the times as A_j.

### RFC3246-EFD-19

**The value L_j is the size in bits of the j-th EF packet to arrive for the output interface, measured on the IP datagram without lower layer overhead.**

> "L_j is the size (bits) of the j-th EF packet to arrive at the
> node that is destined to output I. L_j is measured on the IP
> datagram (IP header plus payload) and does not include any
> lower layer (e.g. MAC layer) overhead." — §2.2, `rfc3246.txt:350-353`

- Strength: description. Class: internal.
- Check idea: Send EF packets with lower layer overhead. Compute L_j from the length of the IP header plus the payload only.

### RFC3246-EFD-20

**The error term E_p is the worst-case deviation between the real and the ideal departure time of an individual EF packet.**

> "E_p is the error term for the treatment of individual EF
> packets.  Note that E_p represents the worst case deviation
> between the actual departure time of an EF packet and the ideal
> departure time of the same packet, i.e. E_p provides an upper
> bound on (D_j - F_j) for all j." — §2.2, `rfc3246.txt:357-361`

- Strength: description. Class: end-to-end.
- Check idea: Compute D_j - F_j for every EF packet of a long run with several inputs. Observe that the largest value is not greater than the E_p that the node states.

### RFC3246-EFD-21

**The time origin of the second recursion should have no EF packets in the system, and D_0 and F_0 stand for no real packet.**

> "D_0 and F_0 do not refer to a real packet departure but are
> used purely for the purposes of the recursion.  The time origin
> should be chosen such that no EF packets are in the system at
> time 0." — §2.2, `rfc3246.txt:363-366`

- Strength: should. Class: internal.
- Check idea: Start the measurement when no EF packet is in the node. Use that time as time 0 of the second recursion.

### RFC3246-EFD-22

**For A_j and D_j, the last bit of a packet includes the layer 2 trailer, if present.**

> "for the definitions of A_j and D_j, the "last bit" of the
> packet includes the layer 2 trailer if present, because a
> packet cannot generally be considered available for forwarding
> until such a trailer has been received." — §2.2, `rfc3246.txt:368-371`

- Strength: description. Class: internal.
- Check idea: Send EF packets with a layer 2 trailer. Take A_j and D_j at the last bit of the trailer.

### RFC3246-EFD-23

**An EF-compliant node should be characterized by the range of R values it supports on each interface and by the E_p it can meet there.**

> "An EF-compliant node SHOULD be able to be characterized by the range
> of possible R values that it can support on each of its interfaces
> while conforming to these equations, and the value of E_p that can be
> met on each interface." — §2.2, `rfc3246.txt:378-381`

- Strength: should. Class: internal.
- Check idea: Read the supported range of R and the E_p value for each interface of the node. Set R at the ends of the range. Observe that eq_3 holds with the stated E_p.

### RFC3246-EFD-24

**The node may state E_p as one worst-case value for all R or as a function of R.**

> "E_p MAY be specified as a worst-case value
> for all possible R values or MAY be expressed as a function of R." — §2.2, `rfc3246.txt:381-383`

- Strength: may. Class: internal.
- Check idea: Measure the largest D_j - F_j at several values of R. Observe that it stays within the stated worst-case value or within the stated function of R.

### RFC3246-EFD-25

**The node may state the value "undefined" for E_p.**

> "An
> E_p value of "undefined" MAY be specified." — §2.2, `rfc3246.txt:382-383`

- Strength: may. Class: internal.
- Check idea: Read the E_p value of a node that states "undefined". Observe that no bound on D_j - F_j is claimed for that node.

### RFC3246-EFD-26

**When the arrival times of EF packets on different inputs cannot be told apart, a random tie-break may decide which packet arrived first.**

> "If two or more EF packets destined for
> the same output interface arrive (on different inputs) at almost the" — §2.2, `rfc3246.txt:388-389`, and "same time and the difference between their arrival times cannot be
> measured, then it is acceptable to use a random tie-breaking method
> to decide which packet arrived "first"." — §2.2, `rfc3246.txt:399-401`

- Strength: description. Class: internal.
- Check idea: Send EF packets to one output interface on two inputs at nearly the same time. Assign the order of arrival at random. Observe that eq_3 holds for the chosen order.

## EFM: Figures of merit, delay and jitter, and loss

### RFC3246-EFM-1

**A smaller E_a means that the node serves the EF aggregate more smoothly at rate R over short timescales.**

> "A smaller value of E_a means that the device serves the EF aggregate
> more smoothly at rate R over relatively short timescales" — §2.3, `rfc3246.txt:405-407`

- Strength: description. Class: end-to-end.
- Check idea: Measure the EF output rate over short intervals at a node with a small E_a. Observe that the rate stays close to R in every short interval.

### RFC3246-EFM-2

**A larger E_a means that the node serves the EF aggregate at rate R only over longer intervals, and it can fall further behind the ideal service.**

> "whereas a
> larger value of E_a implies a more bursty scheduler which serves the
> EF aggregate at rate R only when measured over longer intervals.  A
> device with a larger E_a can "fall behind" the ideal service rate R
> by a greater amount than a device with a smaller E_a." — §2.3, `rfc3246.txt:407-411`

- Strength: description. Class: end-to-end.
- Check idea: Measure the EF output rate at a node with a large E_a. Observe that the rate equals R only over longer intervals and that the node falls behind the ideal service by up to E_a.

### RFC3246-EFM-3

**A lower E_p means a tighter bound on the delay of an individual EF packet.**

> "A lower value of E_p implies a tighter bound on the delay experienced
> by an individual packet." — §2.3, `rfc3246.txt:413-414`

- Strength: description. Class: end-to-end.
- Check idea: Measure the largest delay of an individual EF packet at nodes with different E_p. Observe that the largest delay is smaller at the node with the lower E_p.

### RFC3246-EFM-4

**E_p is typically greater than or equal to E_a.**

> "We observe that factors that increase E_a such as those noted above
> will also increase E_p, and that E_p is thus typically greater than
> or equal to E_a." — §2.3, `rfc3246.txt:420-422`

- Strength: description. Class: end-to-end.
- Check idea: Measure the largest d_j - f_j and the largest D_j - F_j on the same node. Observe that the second value is not smaller than the first.

### RFC3246-EFM-5

**E_a measures the deviation from the ideal service of the aggregate; E_p measures also the non-FIFO treatment of packets in the aggregate.**

> "In summary, E_a is a measure of deviation from
> ideal service of the EF aggregate at rate R, while E_p measures both
> non-ideal service and non-FIFO treatment of packets within the
> aggregate." — §2.3, `rfc3246.txt:422-425`

- Strength: description. Class: end-to-end.
- Check idea: Send EF packets so that the node serves them in an order other than the order of arrival. Observe that D_j - F_j grows while d_j - f_j does not.

### RFC3246-EFM-6

**With a known E_p and a known bound on the EF traffic offered to an output interface, the delay of EF traffic is bounded by D = B/R + E_p.**

> "Given a known value of E_p and a knowledge of the bounds on the EF
> traffic offered to a given output interface, summed over all input
> interfaces, it is possible to bound the delay and jitter that will be
> experienced by EF traffic leaving the node via that interface.  The
> delay bound is
>
>       D = B/R + E_p          (eq_5)" — §2.4, `rfc3246.txt:431-437`

- Strength: description. Class: end-to-end.
- Check idea: Offer EF traffic from all inputs that fits a token bucket of rate r and depth B to one output interface. Observe that no EF packet has a delay greater than B/R + E_p.

### RFC3246-EFM-7

**For eq_5, R is the configured EF service rate on the output interface.**

> "R is the configured EF service rate on the output interface" — §2.4, `rfc3246.txt:441`

- Strength: description. Class: internal.
- Check idea: Use the configured EF rate of the output interface as R in the computation of the delay bound.

### RFC3246-EFM-8

**For eq_5, the total EF load for the output interface from all inputs is bounded by a token bucket of rate r <= R and depth B.**

> "the total offered load of EF traffic destined to the output
> interface, summed over all input interfaces, is bounded by a
> token bucket of rate r <= R and depth B" — §2.4, `rfc3246.txt:443-445`

- Strength: description. Class: internal.
- Check idea: Shape the sum of the EF traffic of all inputs with a token bucket of rate r not above R and depth B. Use B in the delay bound.

### RFC3246-EFM-9

**The delay bound D also bounds the jitter, because the minimum delay is at least zero.**

> "Since the minimum delay through the device is clearly at least zero,
> D also provides a bound on jitter." — §2.4, `rfc3246.txt:455-456`

- Strength: description. Class: end-to-end.
- Check idea: Offer conforming EF traffic and measure the difference between the largest and the smallest delay. Observe that it is not greater than D.

### RFC3246-EFM-10

**To give a tighter jitter bound, the node may state E_p as the sum E_fixed + E_variable.**

> "To provide a tighter bound on
> jitter, the value of E_p for a device MAY be specified as two
> separate components such that
>
>       E_p = E_fixed + E_variable" — §2.4, `rfc3246.txt:456-460`

- Strength: may. Class: internal.
- Check idea: Read E_fixed and E_variable of a node. Observe that their sum equals the stated E_p.

### RFC3246-EFM-11

**E_fixed is the minimum delay that an EF packet can have through the node.**

> "where E_fixed represents the minimum delay that can be experienced by
> an EF packet through the node." — §2.4, `rfc3246.txt:462-463`

- Strength: description. Class: end-to-end.
- Check idea: Send single EF packets to an idle node and measure the delays. Observe that no delay is smaller than E_fixed.

### RFC3246-EFM-12

**The node conforms to the EF definition when the conformance test removes the lost packets from the input stream.**

> "Thus, it must be
> possible to establish whether a device conforms to the EF definition
> even when some packets are lost.  This is done by performing an
> "off-line" test of conformance to equations 1 through 4.  After
> observing a sequence of packets entering and leaving the node, the
> packets which did not leave are assumed lost and are notionally
> removed from the input stream." — §2.5, `rfc3246.txt:470-476`

- Strength: must. Class: end-to-end.
- Check idea: Overload a node with EF traffic so that it drops packets. Remove the dropped packets from the arrival record. Test eq_1 to eq_4 on the packets that remain.

### RFC3246-EFM-13

**The remaining packets form the arrival stream and the packets that left form the departure stream; conformance is verified on the packets that passed.**

> "The remaining packets now constitute
> the arrival stream (the a_j's) and the packets which left the node
> constitute the departure stream (the d_j's).  Conformance to the
> equations can thus be verified by considering only those packets that
> successfully passed through the node." — §2.5, `rfc3246.txt:476-480`

- Strength: description. Class: end-to-end.
- Check idea: Take the a_j from the packets that left the node and the d_j from their departures. Check eq_1 to eq_4 with these values only.

### RFC3246-EFM-14

**A node may state the operating region in which EF loss from congestion does not occur.**

> "In addition, to assist in meeting the low loss objective of EF, a
> node MAY be characterized by the operating region in which loss of EF
> due to congestion will not occur." — §2.5, `rfc3246.txt:482-484`

- Strength: may. Class: end-to-end.
- Check idea: Read the stated operating region of the node. Offer EF traffic within it and observe that no EF packet is lost.

### RFC3246-EFM-15

**The node may state the loss-free region as the sum of the traffic of all inputs that a token bucket of rate r <= R and burst size B bounds.**

> "This MAY be specified, using a
> token bucket of rate r <= R and burstsize B, as the sum of traffic
> across all inputs to a given output interface that can be tolerated
> without loss." — §2.5, `rfc3246.txt:484-487`

- Strength: may. Class: end-to-end.
- Check idea: Offer EF traffic from all inputs that fits the stated token bucket to one output interface. Observe that no EF packet is lost.

### RFC3246-EFM-16

**The EF packets that are not lost must conform to the equations of Section 2.2.**

> "However it is a
> requirement that those packets not lost MUST conform to the equations
> of Section 2.2." — §2.5, `rfc3246.txt:490-492`

- Strength: must. Class: end-to-end.
- Check idea: Overload a node with EF traffic so that it drops some packets. Observe that the packets that leave satisfy eq_1 to eq_4.

## EFO: Microflow misordering, the recommended codepoint, mutability, tunneling and the interaction with other PHBs

### RFC3246-EFO-1

**The packets of one microflow in the EF aggregate should not be reordered in normal operation.**

> "Packets belonging to a single microflow within the EF aggregate
> passing through a device SHOULD NOT experience re-ordering in normal
> operation of the device." — §2.6, `rfc3246.txt:496-498`

- Strength: should not. Class: end-to-end.
- Check idea: Send numbered packets of one microflow in the EF aggregate through the node, with other EF microflows. Observe that the packets leave in the order of sending.

### RFC3246-EFO-2

**The recommended codepoint for the EF PHB is 101110.**

> "Codepoint 101110 is RECOMMENDED for the EF PHB." — §2.7, `rfc3246.txt:502`

- Strength: should. Class: encoding.
- Check idea: Configure a node to mark EF traffic with the recommended codepoint. Observe that the DSCP of the packets that it sends is 101110.

### RFC3246-EFO-3

**A DS domain boundary may remark EF packets only to other codepoints that satisfy the EF PHB.**

> "Packets marked for EF PHB MAY be remarked at a DS domain boundary
> only to other codepoints that satisfy the EF PHB." — §2.8, `rfc3246.txt:513-514`

- Strength: may. Class: wire.
- Check idea: Send EF packets through a DS boundary node that remarks. Observe that each remarked DSCP maps to a PHB that satisfies the EF definition.

### RFC3246-EFO-4

**A DS domain should not demote or promote packets marked for EF to another PHB.**

> "Packets marked for EF PHBs SHOULD NOT be demoted or promoted to another PHB by a DS
> domain." — §2.8, `rfc3246.txt:514-516`

- Strength: should not. Class: wire.
- Check idea: Send EF packets through a DS domain. Observe that the DSCP of the packets that leave selects the EF PHB.

### RFC3246-EFO-5

**The node should mark the tunneling packet as EF when it tunnels EF packets.**

> "When EF packets are tunneled, the tunneling packets SHOULD be marked
> as EF." — §2.9, `rfc3246.txt:520-521`

- Strength: should. Class: wire.
- Check idea: Send EF packets into a tunnel entry. Observe that the DSCP of the outer header of each tunneling packet selects the EF PHB.

### RFC3246-EFO-6

**The equations of Section 2.2 must hold at a node whatever the amount of non-EF traffic offered to it.**

> "The equations of Section 2.2 MUST hold for a
> node independent of the amount of non-EF traffic offered to it." — §2.10, `rfc3246.txt:526-527`

- Strength: must. Class: end-to-end.
- Check idea: Offer EF traffic with a heavy load of non-EF traffic to the same output interface. Test eq_1 to eq_4. Repeat with no non-EF traffic and observe the same result.

### RFC3246-EFO-7

**An EF implementation that lets EF traffic preempt other traffic without limit must have a means to limit the damage to other traffic.**

> "If the EF PHB is implemented by a mechanism that allows unlimited
> preemption of other traffic (e.g., a priority queue), the
> implementation MUST include some means to limit the damage EF traffic
> could inflict on other traffic (e.g., a token bucket rate limiter)." — §2.10, `rfc3246.txt:529-532`

- Strength: must. Class: end-to-end.
- Check idea: Offer EF traffic above the maximum EF rate and a load of non-EF traffic. Observe that the non-EF traffic still gets service.

### RFC3246-EFO-8

**Traffic that exceeds the EF limit must be discarded.**

> "Traffic that exceeds this limit MUST be discarded." — §2.10, `rfc3246.txt:533`

- Strength: must. Class: end-to-end.
- Check idea: Offer EF traffic above the limit. Observe that the node discards the excess and that the EF output does not exceed the limit.

### RFC3246-EFO-9

**The network administrator must be able to set the maximum EF rate and, if it applies, the burst size.**

> "This maximum EF
> rate, and burst size if appropriate, MUST be settable by a network
> administrator (using whatever mechanism the node supports for non-
> volatile configuration)." — §2.10, `rfc3246.txt:533-536`

- Strength: must. Class: internal.
- Check idea: Set the maximum EF rate and the burst size through the configuration of the node. Observe that the node limits EF traffic at the new values.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 (the introduction and the relationship to RFC 2598), and §3 onward.

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc3246.txt:151-153` — section headings.
- `rfc3246.txt:158-164` and `rfc3246.txt:175-181` — the two difficulties of the intuition (explanation).
- `rfc3246.txt:183-185` — the statement that the definition assumes service at rate R or faster and bounds the deviation (explanation of the equations that EFD-1 and EFD-14 state).
- `rfc3246.txt:188-189` — "The "ideal" departure time of each EF packet is computed iteratively." (statement of method; the steps are EFI-3 to EFI-7).
- `rfc3246.txt:197-200` — the parenthesis on line rate transmission (note).
- `rfc3246.txt:202-204` — introduction of the two cases of the ideal departure time (the cases are EFI-5 and EFI-6).
- `rfc3246.txt:218-222` — summary of the relation that eq_1 and eq_2 capture (explanation).
- `rfc3246.txt:231-243` — why the equations have two parts, and their significance (rationale).
- `rfc3246.txt:245` and `rfc3246.txt:252-254`, `rfc3246.txt:258`, `rfc3246.txt:327` — headings and lead-in lines of the definitions.
- `rfc3246.txt:310-314` — note on why eq_1 and eq_2 do not know the packet identity (explanation).
- `rfc3246.txt:373-376` — why eq_3 and eq_4 know the packet identity (explanation).
- `rfc3246.txt:386-388` — the introduction of the tie-break case (EFD-26 holds the rule).
- `rfc3246.txt:403-404` — heading of Section 2.3.
- `rfc3246.txt:414-418` — factors that raise E_p (rationale).
- `rfc3246.txt:427` — pointer to the Appendix.
- `rfc3246.txt:429` — heading.
- `rfc3246.txt:465-469` — the intent of EF as a building block for low loss and the statement that a finite buffer may discard packets (rationale).
- `rfc3246.txt:489-490` — "the specification of which packets are lost is beyond the scope of this document" (scope note).
- `rfc3246.txt:494`, `rfc3246.txt:500`, `rfc3246.txt:511`, `rfc3246.txt:518`, `rfc3246.txt:523` — section headings.
- `rfc3246.txt:521` — "A full discussion of tunneling issues is presented in [5]." (pointer).
- `rfc3246.txt:523-525` — other PHBs may be deployed in the same node or domain (note).
- Page break lines (footers, form feeds, headers) at `rfc3246.txt:170-172`, `226-228`, `282-284`, `338-340`, `394-396`, `450-452`, `506-508`.
Lines with a keyword (MUST, SHOULD, MAY, RECOMMENDED) in this range are all in entries; none is in this list.
