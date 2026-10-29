# RFC 2698 (A Two Rate Three Color Marker) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC2698-*` · **Stands on:** [diffserv/standards.md](../../protocol/diffserv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 2698, of September 1999, Informational: the two rate three color marker. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc2698.txt`](../../../../../../standards/RFC/rfc2698.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc2698.txt>.

The family of documents and the in-scope set are in [`diffserv/standards.md`](../../protocol/diffserv/standards.md). The features these statements build are in [`diffserv/features.md`](../../protocol/diffserv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`diffserv/coverage.md`](../../model/diffserv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc2698.txt:120-123` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §2 to §4 (the configuration, the metering and the marking). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC2698-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (the DSCP or another field of the IP header of a packet that a node sends, or the presence or absence of a packet), `end-to-end` (what happens to the packets of a traffic stream: which are forwarded, dropped, delayed or reordered, at which rate), `error-signal` (what a node does with a packet that has an unknown or an improperly mapped DSCP), `internal` (state inside a node: a token bucket, a meter parameter, a classifier rule, a queue), `encoding` (the exact bit layout of the DS field and the codepoints).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC2698-TRCFG-1](#rfc2698-trcfg-1) | The trTCM is configured with a mode and with the four traffic parameters PIR, PBS, CIR and CBS. |
| [RFC2698-TRCFG-2](#rfc2698-trcfg-2) | The PIR and the CIR are rates in bytes of IP packets per second and count the IP header but not link specific headers. |
| [RFC2698-TRCFG-3](#rfc2698-trcfg-3) | The PIR is equal to or greater than the CIR. |
| [RFC2698-TRCFG-4](#rfc2698-trcfg-4) | The PBS and the CBS are sizes in bytes. |
| [RFC2698-TRCFG-5](#rfc2698-trcfg-5) | The PBS and the CBS are both configured to be greater than 0. |
| [RFC2698-TRCFG-6](#rfc2698-trcfg-6) | The PBS and the CBS should be at least the size of the largest possible IP packet of the stream. |
| [RFC2698-TRMET-1](#rfc2698-trmet-1) | The meter is specified by its mode and by two token buckets, P and C, with the rates PIR and CIR. |
| [RFC2698-TRMET-2](#rfc2698-trmet-2) | The maximum size of token bucket P is PBS and the maximum size of token bucket C is CBS. |
| [RFC2698-TRMET-3](#rfc2698-trmet-3) | Both token buckets are full at time 0: Tp(0) is PBS and Tc(0) is CBS. |
| [RFC2698-TRMET-4](#rfc2698-trmet-4) | The token count Tp is incremented by one PIR times per second, up to PBS. |
| [RFC2698-TRMET-5](#rfc2698-trmet-5) | The token count Tc is incremented by one CIR times per second, up to CBS. |
| [RFC2698-TRMET-6](#rfc2698-trmet-6) | In Color-Blind mode, a packet is red if Tp(t)-B < 0. |
| [RFC2698-TRMET-7](#rfc2698-trmet-7) | In Color-Blind mode, a packet that is not red is yellow if Tc(t)-B < 0, and Tp falls by B. |
| [RFC2698-TRMET-8](#rfc2698-trmet-8) | In Color-Blind mode, any other packet is green, and both Tp and Tc fall by B. |
| [RFC2698-TRMET-9](#rfc2698-trmet-9) | In Color-Aware mode, a packet is red if it is precolored red or if Tp(t)-B < 0. |
| [RFC2698-TRMET-10](#rfc2698-trmet-10) | In Color-Aware mode, a packet that is not red is yellow if it is precolored yellow or if Tc(t)-B < 0, and Tp falls by B. |
| [RFC2698-TRMET-11](#rfc2698-trmet-11) | In Color-Aware mode, any other packet is green, and both Tp and Tc fall by B. |
| [RFC2698-TRMET-12](#rfc2698-trmet-12) | An implementation of the meter need not follow the formal specification. |
| [RFC2698-TRMRK-1](#rfc2698-trmrk-1) | The marker sets the DS field of the packet to a codepoint that shows the metering result. |
| [RFC2698-TRMRK-2](#rfc2698-trmrk-2) | For the AF PHB, the marker can code the color as the drop precedence of the packet. |

## TRCFG: Configuration

### RFC2698-TRCFG-1

**The trTCM is configured with a mode and with the four traffic parameters PIR, PBS, CIR and CBS.**

> "The trTCM is configured by setting its mode and by assigning values
> to four traffic parameters: a Peak Information Rate (PIR) and its
> associated Peak Burst Size (PBS) and a Committed Information Rate
> (CIR) and its associated Committed Burst Size (CBS)." — §2, `rfc2698.txt:93-96`

- Strength: description. Class: internal.
- Check idea: Configure the meter with a mode, a PIR, a PBS, a CIR and a CBS. Observe that the meter colors packets by these values.

### RFC2698-TRCFG-2

**The PIR and the CIR are rates in bytes of IP packets per second and count the IP header but not link specific headers.**

> "The PIR and CIR are measured in bytes of IP packets per second, i.e.,
> it includes the IP header, but not link specific headers." — §2, `rfc2698.txt:98-99`

- Strength: description. Class: internal.
- Check idea: Send packets with a known IP size over a link with a known link header size. Observe that the token counts fall by the IP packet size only.

### RFC2698-TRCFG-3

**The PIR is equal to or greater than the CIR.**

> "The PIR
> must be equal to or greater than the CIR." — §2, `rfc2698.txt:99-100`

- Strength: must. Class: internal.
- Check idea: Configure a PIR that is equal to or greater than the CIR and observe normal metering. Configure a PIR below the CIR and observe whether the DS node rejects or flags this configuration.

### RFC2698-TRCFG-4

**The PBS and the CBS are sizes in bytes.**

> "The PBS and the CBS and are measured in bytes and both of them must" — §2, `rfc2698.txt:102`

- Strength: description. Class: internal.
- Check idea: Set the PBS and the CBS to values in bytes. Send a burst of known size and observe how many bytes the meter passes in each color.

### RFC2698-TRCFG-5

**The PBS and the CBS are both configured to be greater than 0.**

> "The PBS and the CBS and are measured in bytes and both of them must
> be configured to be greater than 0." — §2, `rfc2698.txt:102-103`

- Strength: must. Class: internal.
- Check idea: Configure the PBS and the CBS above 0 and observe normal metering. Configure one of them as 0 and observe whether the DS node rejects or flags this configuration.

### RFC2698-TRCFG-6

**The PBS and the CBS should be at least the size of the largest possible IP packet of the stream.**

> "It is recommended that they be
> configured to be equal to or greater than the size of the largest
> possible IP packet in the stream." — §2, `rfc2698.txt:103-105`

- Strength: should. Class: internal.
- Check idea: Configure the PBS and the CBS with the size of the largest IP packet of the stream and send such packets. Observe that the meter can give the color green to a full size packet.

## TRMET: Metering

### RFC2698-TRMET-1

**The meter is specified by its mode and by two token buckets, P and C, with the rates PIR and CIR.**

> "The behavior of the Meter is specified in terms of its mode and two
> token buckets, P and C, with rates PIR and CIR, respectively." — §3, `rfc2698.txt:121-122`

- Strength: description. Class: internal.
- Check idea: Send a long stream at a rate above the PIR. Observe that the bytes colored green and yellow together grow at the PIR, and the green bytes grow at the CIR.

### RFC2698-TRMET-2

**The maximum size of token bucket P is PBS and the maximum size of token bucket C is CBS.**

> "The
> maximum size of the token bucket P is PBS and the maximum size of the
> token bucket C is CBS." — §3, `rfc2698.txt:122-124`

- Strength: description. Class: internal.
- Check idea: Stay idle for a long time, then send a burst. Observe that the burst gets at most PBS bytes of non-red packets and at most CBS bytes of green packets.

### RFC2698-TRMET-3

**Both token buckets are full at time 0: Tp(0) is PBS and Tc(0) is CBS.**

> "The token buckets P and C are initially (at time 0) full, i.e., the
> token count Tp(0) = PBS and the token count Tc(0) = CBS." — §3, `rfc2698.txt:126-127`

- Strength: description. Class: internal.
- Check idea: Send a burst at time 0 to a new meter. Observe that the first CBS bytes are green and the packets up to PBS bytes in total are not red.

### RFC2698-TRMET-4

**The token count Tp is incremented by one PIR times per second, up to PBS.**

> "Thereafter,
> the token count Tp is incremented by one PIR times per second up to
> PBS" — §3, `rfc2698.txt:127-129`

- Strength: description. Class: internal.
- Check idea: Drain bucket P, then wait a known time. Observe that the tokens gained equal PIR times the elapsed time, in bytes, up to PBS.

### RFC2698-TRMET-5

**The token count Tc is incremented by one CIR times per second, up to CBS.**

> "and the token count Tc is incremented by one CIR times per second
> up to CBS." — §3, `rfc2698.txt:129-130`

- Strength: description. Class: internal.
- Check idea: Drain bucket C, then wait a known time. Observe that the tokens gained equal CIR times the elapsed time, in bytes, up to CBS.

### RFC2698-TRMET-6

**In Color-Blind mode, a packet is red if Tp(t)-B < 0.**

> "When a packet of size B bytes arrives at time t, the following
> happens if the trTCM is configured to operate in the Color-Blind
> mode:" — §3, `rfc2698.txt:132-134`; and "o If Tp(t)-B < 0, the packet is red, else" — §3, `rfc2698.txt:136`

- Strength: description. Class: internal.
- Check idea: In Color-Blind mode, send a packet of B bytes while Tp is less than B. Observe the color red, and that Tp and Tc stay the same.

### RFC2698-TRMET-7

**In Color-Blind mode, a packet that is not red is yellow if Tc(t)-B < 0, and Tp falls by B.**

> "o if Tc(t)-B < 0, the packet is yellow and Tp is decremented by B,
> else" — §3, `rfc2698.txt:138-139`

- Strength: description. Class: internal.
- Check idea: In Color-Blind mode, send a packet of B bytes while Tp is at least B and Tc is less than B. Observe the color yellow, that Tp falls by B and that Tc stays the same.

### RFC2698-TRMET-8

**In Color-Blind mode, any other packet is green, and both Tp and Tc fall by B.**

> "o the packet is green and both Tp and Tc are decremented by B." — §3, `rfc2698.txt:141`

- Strength: description. Class: internal.
- Check idea: In Color-Blind mode, send a packet of B bytes while both Tp and Tc are at least B. Observe the color green, and that Tp and Tc both fall by B.

### RFC2698-TRMET-9

**In Color-Aware mode, a packet is red if it is precolored red or if Tp(t)-B < 0.**

> "When a packet of size B bytes arrives at time t, the following
> happens if the trTCM is configured to operate in the Color-Aware
> mode:" — §3, `rfc2698.txt:143-145`; and "o If the packet has been precolored as red or if Tp(t)-B < 0, the
> packet is red, else" — §3, `rfc2698.txt:147-148`

- Strength: description. Class: internal.
- Check idea: In Color-Aware mode, send a red packet while both buckets are full. Send also a packet larger than Tp. Observe the color red for both, and that the buckets stay the same.

### RFC2698-TRMET-10

**In Color-Aware mode, a packet that is not red is yellow if it is precolored yellow or if Tc(t)-B < 0, and Tp falls by B.**

> "o if the packet has been precolored as yellow or if Tc(t)-B < 0,
> the packet is yellow and Tp is decremented by B, else" — §3, `rfc2698.txt:150-151`

- Strength: description. Class: internal.
- Check idea: In Color-Aware mode, send a yellow packet while both buckets are full. Observe the color yellow, that Tp falls by B and that Tc stays the same.

### RFC2698-TRMET-11

**In Color-Aware mode, any other packet is green, and both Tp and Tc fall by B.**

> "o the packet is green and both Tp and Tc are decremented by B." — §3, `rfc2698.txt:153`

- Strength: description. Class: internal.
- Check idea: In Color-Aware mode, send a green packet while both buckets are full. Observe the color green, and that Tp and Tc both fall by B.

### RFC2698-TRMET-12

**An implementation of the meter need not follow the formal specification.**

> "The actual implementation of a Meter doesn't need to be modeled
> according to the above formal specification." — §3, `rfc2698.txt:155-156`

- Strength: may. Class: end-to-end.
- Check idea: Compare the colors that the meter gives to a stream with the colors that the formal specification gives. Observe that the colors agree for the same stream.

## TRMRK: Marking

### RFC2698-TRMRK-1

**The marker sets the DS field of the packet to a codepoint that shows the metering result.**

> "The Marker reflects the metering result by setting the DS field of
> the packet to a particular codepoint." — §4, `rfc2698.txt:160-161`

- Strength: description. Class: wire.
- Check idea: Send packets that get the colors green, yellow and red. Observe the DSCP of each packet at the output of the marker.

### RFC2698-TRMRK-2

**For the AF PHB, the marker can code the color as the drop precedence of the packet.**

> "In case of the AF PHB
> [RFC2597], the color can be coded as the drop precedence of the
> packet." — §4, `rfc2698.txt:161-163`

- Strength: may. Class: wire.
- Check idea: Mark packets of one AF class by color. Observe that green, yellow and red packets carry the low, medium and high drop precedence of that class.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 (the introduction), §5 (the service example), and §6 onward.

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc2698.txt:91`, `rfc2698.txt:119`, `rfc2698.txt:158`: section headings.
- `rfc2698.txt:106-118`, `rfc2698.txt:164-174`: blank lines, page footer, page header and the heading of section 5 (line 175 is outside the range).
