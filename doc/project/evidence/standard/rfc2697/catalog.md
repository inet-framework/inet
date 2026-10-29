# RFC 2697 (A Single Rate Three Color Marker) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC2697-*` · **Stands on:** [diffserv/standards.md](../../protocol/diffserv/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 2697, of September 1999, Informational: the single rate three color marker. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc2697.txt`](../../../../../../standards/RFC/rfc2697.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc2697.txt>.

The family of documents and the in-scope set are in [`diffserv/standards.md`](../../protocol/diffserv/standards.md). The features these statements build are in [`diffserv/features.md`](../../protocol/diffserv/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`diffserv/coverage.md`](../../model/diffserv/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc2697.txt:120-123` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §2 to §4 (the configuration, the metering and the marking). One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC2697-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (the DSCP or another field of the IP header of a packet that a node sends, or the presence or absence of a packet), `end-to-end` (what happens to the packets of a traffic stream: which are forwarded, dropped, delayed or reordered, at which rate), `error-signal` (what a node does with a packet that has an unknown or an improperly mapped DSCP), `internal` (state inside a node: a token bucket, a meter parameter, a classifier rule, a queue), `encoding` (the exact bit layout of the DS field and the codepoints).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC2697-SRCFG-1](#rfc2697-srcfg-1) | The srTCM is configured with a mode and with the three traffic parameters CIR, CBS and EBS. |
| [RFC2697-SRCFG-2](#rfc2697-srcfg-2) | The CIR is a rate in bytes of IP packets per second and counts the IP header but not link specific headers. |
| [RFC2697-SRCFG-3](#rfc2697-srcfg-3) | The CBS and the EBS are sizes in bytes. |
| [RFC2697-SRCFG-4](#rfc2697-srcfg-4) | The CBS and the EBS are configured so that at least one of them is larger than 0. |
| [RFC2697-SRCFG-5](#rfc2697-srcfg-5) | A CBS or EBS that is larger than 0 should be at least the size of the largest possible IP packet of the stream. |
| [RFC2697-SRMET-1](#rfc2697-srmet-1) | The meter is specified by its mode and by two token buckets, C and E, that share the rate CIR. |
| [RFC2697-SRMET-2](#rfc2697-srmet-2) | The maximum size of token bucket C is CBS and the maximum size of token bucket E is EBS. |
| [RFC2697-SRMET-3](#rfc2697-srmet-3) | Both token buckets are full at time 0: Tc(0) is CBS and Te(0) is EBS. |
| [RFC2697-SRMET-4](#rfc2697-srmet-4) | The token counts Tc and Te are updated CIR times per second. |
| [RFC2697-SRMET-5](#rfc2697-srmet-5) | If Tc is less than CBS, the update increments Tc by one. |
| [RFC2697-SRMET-6](#rfc2697-srmet-6) | If Tc is not less than CBS and Te is less than EBS, the update increments Te by one. |
| [RFC2697-SRMET-7](#rfc2697-srmet-7) | If Tc is at CBS and Te is at EBS, the update increments neither. |
| [RFC2697-SRMET-8](#rfc2697-srmet-8) | In Color-Blind mode, a packet is green if Tc(t)-B >= 0, and Tc falls by B down to 0. |
| [RFC2697-SRMET-9](#rfc2697-srmet-9) | In Color-Blind mode, a packet that is not green is yellow if Te(t)-B >= 0, and Te falls by B down to 0. |
| [RFC2697-SRMET-10](#rfc2697-srmet-10) | In Color-Blind mode, a packet that is neither green nor yellow is red, and neither bucket changes. |
| [RFC2697-SRMET-11](#rfc2697-srmet-11) | In Color-Aware mode, a packet precolored green is green if Tc(t)-B >= 0, and Tc falls by B down to 0. |
| [RFC2697-SRMET-12](#rfc2697-srmet-12) | In Color-Aware mode, a packet precolored green or yellow is yellow if Te(t)-B >= 0, and Te falls by B down to 0. |
| [RFC2697-SRMET-13](#rfc2697-srmet-13) | In Color-Aware mode, any other packet is red, and neither bucket changes. |
| [RFC2697-SRMET-14](#rfc2697-srmet-14) | A packet gets a color only if the bucket of that color holds enough tokens for the whole packet. |
| [RFC2697-SRMET-15](#rfc2697-srmet-15) | An implementation of the meter need not follow the formal specification. |
| [RFC2697-SRMRK-1](#rfc2697-srmrk-1) | The marker sets the DS field of the packet to a codepoint that shows the metering result. |
| [RFC2697-SRMRK-2](#rfc2697-srmrk-2) | For the AF PHB, the marker can code the color as the drop precedence of the packet. |

## SRCFG: Configuration

### RFC2697-SRCFG-1

**The srTCM is configured with a mode and with the three traffic parameters CIR, CBS and EBS.**

> "The srTCM is configured by setting its mode and by assigning values
> to three traffic parameters: a Committed Information Rate (CIR), a
> Committed Burst Size (CBS), and an Excess Burst Size (EBS)." — §2, `rfc2697.txt:94-96`

- Strength: description. Class: internal.
- Check idea: Configure the meter with a mode, a CIR, a CBS and an EBS. Observe that the meter colors packets by these values.

### RFC2697-SRCFG-2

**The CIR is a rate in bytes of IP packets per second and counts the IP header but not link specific headers.**

> "The CIR is measured in bytes of IP packets per second, i.e., it
> includes the IP header, but not link specific headers." — §2, `rfc2697.txt:98-99`

- Strength: description. Class: internal.
- Check idea: Send packets with a known IP size over a link with a known link header size. Observe that the token count falls by the IP packet size only, without the link header.

### RFC2697-SRCFG-3

**The CBS and the EBS are sizes in bytes.**

> "The CBS and the EBS and are measured in bytes.  The CBS and EBS must" — §2, `rfc2697.txt:101`

- Strength: description. Class: internal.
- Check idea: Set the CBS and the EBS to values in bytes. Send packets of known size and observe how many bytes of each color the meter passes in a burst.

### RFC2697-SRCFG-4

**The CBS and the EBS are configured so that at least one of them is larger than 0.**

> "The CBS and EBS must
> be configured so that at least one of them is larger than 0." — §2, `rfc2697.txt:101-102`

- Strength: must. Class: internal.
- Check idea: Configure the CBS and the EBS with at least one value larger than 0 and observe normal metering. Configure both as 0 and observe whether the DS node rejects or flags this configuration.

### RFC2697-SRCFG-5

**A CBS or EBS that is larger than 0 should be at least the size of the largest possible IP packet of the stream.**

> "It is
> recommended that when the value of the CBS or the EBS is larger than
> 0, it is larger than or equal to the size of the largest possible IP
> packet in the stream." — §2, `rfc2697.txt:102-105`

- Strength: should. Class: internal.
- Check idea: Configure the CBS with the size of the largest IP packet of the stream and send such packets. Observe that the meter can give the color green to a full size packet.

## SRMET: Metering

### RFC2697-SRMET-1

**The meter is specified by its mode and by two token buckets, C and E, that share the rate CIR.**

> "The behavior of the Meter is specified in terms of its mode and two
> token buckets, C and E, which both share the common rate CIR." — §3, `rfc2697.txt:121-122`

- Strength: description. Class: internal.
- Check idea: Send a long stream at a rate above the CIR. Observe that the combined fill rate of both token buckets is the CIR and not twice the CIR.

### RFC2697-SRMET-2

**The maximum size of token bucket C is CBS and the maximum size of token bucket E is EBS.**

> "The
> maximum size of the token bucket C is CBS and the maximum size of the
> token bucket E is EBS." — §3, `rfc2697.txt:122-124`

- Strength: description. Class: internal.
- Check idea: Stay idle for a long time, then send a burst. Observe that the bytes colored green are at most CBS and the bytes colored yellow are at most EBS.

### RFC2697-SRMET-3

**Both token buckets are full at time 0: Tc(0) is CBS and Te(0) is EBS.**

> "The token buckets C and E are initially (at time 0) full, i.e., the
> token count Tc(0) = CBS and the token count Te(0) = EBS." — §3, `rfc2697.txt:126-127`

- Strength: description. Class: internal.
- Check idea: Send a burst at time 0 to a new meter. Observe that CBS bytes are green and the next EBS bytes are yellow.

### RFC2697-SRMET-4

**The token counts Tc and Te are updated CIR times per second.**

> "Thereafter,
> the token counts Tc and Te are updated CIR times per second as
> follows:" — §3, `rfc2697.txt:127-129`

- Strength: description. Class: internal.
- Check idea: Drain the token buckets, then wait a known time. Observe that the tokens gained equal CIR times the elapsed time, in bytes.

### RFC2697-SRMET-5

**If Tc is less than CBS, the update increments Tc by one.**

> "o If Tc is less than CBS, Tc is incremented by one, else" — §3, `rfc2697.txt:131`

- Strength: description. Class: internal.
- Check idea: Drain bucket C, then wait. Observe that the new tokens go to bucket C first, so later packets get the color green.

### RFC2697-SRMET-6

**If Tc is not less than CBS and Te is less than EBS, the update increments Te by one.**

> "o if Te is less then EBS, Te is incremented by one, else" — §3, `rfc2697.txt:133`

- Strength: description. Class: internal.
- Check idea: Keep bucket C full and drain bucket E, then wait. Observe that the new tokens fill bucket E, so later packets get the color yellow.

### RFC2697-SRMET-7

**If Tc is at CBS and Te is at EBS, the update increments neither.**

> "o neither Tc nor Te is incremented." — §3, `rfc2697.txt:135`

- Strength: description. Class: internal.
- Check idea: Stay idle with both buckets full for a long time. Observe that a burst gets at most CBS green bytes and EBS yellow bytes.

### RFC2697-SRMET-8

**In Color-Blind mode, a packet is green if Tc(t)-B >= 0, and Tc falls by B down to 0.**

> "When a packet of size B bytes arrives at time t, the following
> happens if the srTCM is configured to operate in the Color-Blind
> mode:" — §3, `rfc2697.txt:137-139`; and "o If Tc(t)-B >= 0, the packet is green and Tc is decremented by B
> down to the minimum value of 0, else" — §3, `rfc2697.txt:141-142`

- Strength: description. Class: internal.
- Check idea: In Color-Blind mode, send a packet of B bytes while Tc is at least B. Observe the color green, and that Tc falls by B.

### RFC2697-SRMET-9

**In Color-Blind mode, a packet that is not green is yellow if Te(t)-B >= 0, and Te falls by B down to 0.**

> "o if Te(t)-B >= 0, the packets is yellow and Te is decremented by B
> down to the minimum value of 0, else" — §3, `rfc2697.txt:144-145`

- Strength: description. Class: internal.
- Check idea: In Color-Blind mode, send a packet of B bytes while Tc is less than B and Te is at least B. Observe the color yellow, and that Te falls by B.

### RFC2697-SRMET-10

**In Color-Blind mode, a packet that is neither green nor yellow is red, and neither bucket changes.**

> "o the packet is red and neither Tc nor Te is decremented." — §3, `rfc2697.txt:147`

- Strength: description. Class: internal.
- Check idea: In Color-Blind mode, send a packet of B bytes while both Tc and Te are less than B. Observe the color red, and that Tc and Te stay the same.

### RFC2697-SRMET-11

**In Color-Aware mode, a packet precolored green is green if Tc(t)-B >= 0, and Tc falls by B down to 0.**

> "When a packet of size B bytes arrives at time t, the following
> happens if the srTCM is configured to operate in the Color-Aware
> mode:" — §3, `rfc2697.txt:149-151`; and "o If the packet has been precolored as green and Tc(t)-B >= 0, the
> packet is green and Tc is decremented by B down to the minimum
> value of 0, else" — §3, `rfc2697.txt:153-155`

- Strength: description. Class: internal.
- Check idea: In Color-Aware mode, send a green packet of B bytes while Tc is at least B. Observe the color green, and that Tc falls by B.

### RFC2697-SRMET-12

**In Color-Aware mode, a packet precolored green or yellow is yellow if Te(t)-B >= 0, and Te falls by B down to 0.**

> "o If the packet has been precolored as green or yellow and if
> Te(t)-B >= 0, the packets is yellow and Te is decremented by B
> down to the minimum value of 0, else" — §3, `rfc2697.txt:157-159`

- Strength: description. Class: internal.
- Check idea: In Color-Aware mode, send a yellow packet of B bytes while Te is at least B. Send also a green packet while Tc is less than B. Observe the color yellow, and that Te falls by B.

### RFC2697-SRMET-13

**In Color-Aware mode, any other packet is red, and neither bucket changes.**

> "o the packet is red and neither Tc nor Te is decremented." — §3, `rfc2697.txt:161`

- Strength: description. Class: internal.
- Check idea: In Color-Aware mode, send a red packet while both buckets are full. Observe the color red, and that Tc and Te stay the same.

### RFC2697-SRMET-14

**A packet gets a color only if the bucket of that color holds enough tokens for the whole packet.**

> "Note that according to the above rules, marking of a packet with a
> given color requires that there be enough tokens of that color to
> accommodate the entire packet." — §3, `rfc2697.txt:163-165`

- Strength: description. Class: internal.
- Check idea: Send a packet that is larger than the tokens in bucket C. Observe that the packet does not get the color green, even if Tc is larger than 0.

### RFC2697-SRMET-15

**An implementation of the meter need not follow the formal specification.**

> "The actual implementation of a Meter doesn't need to be modeled
> according to the above formal specification." — §3, `rfc2697.txt:179-180`

- Strength: may. Class: end-to-end.
- Check idea: Compare the colors that the meter gives to a stream with the colors that the formal specification gives. Observe that the colors agree for the same stream.

## SRMRK: Marking

### RFC2697-SRMRK-1

**The marker sets the DS field of the packet to a codepoint that shows the metering result.**

> "The Marker reflects the metering result by setting the DS field of
> the packet to a particular codepoint." — §4, `rfc2697.txt:184-185`

- Strength: description. Class: wire.
- Check idea: Send packets that get the colors green, yellow and red. Observe the DSCP of each packet at the output of the marker.

### RFC2697-SRMRK-2

**For the AF PHB, the marker can code the color as the drop precedence of the packet.**

> "In case of the AF PHB
> [RFC2597], the color can be coded as the drop precedence of the
> packet." — §4, `rfc2697.txt:185-187`

- Strength: may. Class: wire.
- Check idea: Mark packets of one AF class by color. Observe that green, yellow and red packets carry the low, medium and high drop precedence of that class.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 (the introduction), §5 (the service example), and §6 onward.

**Parts of the in-scope sections that state no behavior of a node**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc2697.txt:92`, `rfc2697.txt:119`, `rfc2697.txt:182`: section headings.
- `rfc2697.txt:106-118`, `rfc2697.txt:167-174`: blank lines, page footer and page header.
- `rfc2697.txt:165-166`, `rfc2697.txt:175-177`: rationale for the tokens-of-one-color policy ("Other marking policies are clearly possible. The above policy was chosen in order guarantee a deterministic behavior ..."), no rule.
