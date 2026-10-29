# RFC 3551 (RTP Profile for Audio and Video Conferences with Minimal Control) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC3551-*` · **Stands on:** [rtp/standards.md](../../protocol/rtp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 3551, of July 2003, Internet Standard: the AV profile of RTP. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc3551.txt`](../../../../../../standards/RFC/rfc3551.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc3551.txt>.

The family of documents and the in-scope set are in [`rtp/standards.md`](../../protocol/rtp/standards.md). The features these statements build are in [`rtp/features.md`](../../protocol/rtp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`rtp/coverage.md`](../../model/rtp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc3551.txt:610-613` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: the introduction of §6 (the payload type definitions) and the row of payload type 10 of its Table 4. One agent drafted the entries, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC3551-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of an RTP or RTCP packet that a participant sends, its UDP ports, or the presence, absence or order of a packet), `end-to-end` (what a receiver does with the packets that it gets, seen in what it reports or delivers afterwards), `error-signal` (what a participant does with an invalid, truncated or unexpected packet), `internal` (state inside a participant: a counter, a sequence number cycle, a jitter estimate, a member table, a timer), `encoding` (the exact bit layout, sizes, byte order, padding and alignment).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC3551-PT-1](#rfc3551-pt-1) | Tables 4 and 5 define the static payload type values of this profile for the PT field of the RTP data header. |
| [RFC3551-PT-2](#rfc3551-pt-2) | Payload type values 96 to 127 may be defined dynamically through a conference control protocol. |
| [RFC3551-PT-3](#rfc3551-pt-3) | A table entry with payload type "dyn" has no static payload type and is only used with a dynamic payload type. |
| [RFC3551-PT-4](#rfc3551-pt-4) | Static payload type 2 is reserved, and its use is deprecated. |
| [RFC3551-PT-5](#rfc3551-pt-5) | Payload type 13 indicates the Comfort Noise (CN) payload format of RFC 3389. |
| [RFC3551-PT-6](#rfc3551-pt-6) | Static payload type 19 is reserved. |
| [RFC3551-PT-7](#rfc3551-pt-7) | The payload type range 72 to 76 is reserved, so that RTCP and RTP packets can be told apart. |
| [RFC3551-PT-8](#rfc3551-pt-8) | Each payload type of this profile belongs to exactly one media type: audio only (A), video only (V) or audio and video (AV). |
| [RFC3551-PT-9](#rfc3551-pt-9) | A sender does not interleave or multiplex payload types of different media types within one RTP session. |
| [RFC3551-PT-10](#rfc3551-pt-10) | A participant may use several RTP sessions in parallel to send several media types. |
| [RFC3551-PT-11](#rfc3551-pt-11) | An RTP source may change its payload type during a session, within the same media type. |
| [RFC3551-PT-12](#rfc3551-pt-12) | Payload type 10 is L16, an audio encoding with a clock rate of 44,100 Hz and 2 channels. |

## PT: Payload type definitions

### RFC3551-PT-1

**Tables 4 and 5 define the static payload type values of this profile for the PT field of the RTP data header.**

> "Tables 4 and 5 define this profile's static payload type values for
>    the PT field of the RTP data header." — §6, `rfc3551.txt:1758-1759`

- Strength: description. Class: wire.
- Check idea: Send RTP packets with a static payload type of the tables. Check that the PT field of each packet holds the value that the table gives.

### RFC3551-PT-2

**Payload type values 96 to 127 may be defined dynamically through a conference control protocol.**

> "In addition, payload type
>    values in the range 96-127 MAY be defined dynamically through a
>    conference control protocol, which is beyond the scope of this
>    document." — §6, `rfc3551.txt:1759-1762`

- Strength: may. Class: wire.
- Check idea: Define a payload type in the range 96 to 127 for an encoding. Check that the sender uses it in the PT field and the receiver decodes the payload with that encoding.

### RFC3551-PT-3

**A table entry with payload type "dyn" has no static payload type and is only used with a dynamic payload type.**

> "Entries in Tables 4 and 5 with payload
>    type "dyn" have no static payload type assigned and are only used
>    with a dynamic payload type." — §6, `rfc3551.txt:1764-1766`

- Strength: description. Class: wire.
- Check idea: Send RTP packets of an encoding that is marked "dyn". Check that the PT field holds a dynamic value from 96 to 127.

### RFC3551-PT-4

**Static payload type 2 is reserved, and its use is deprecated.**

> "Payload type 2 was assigned to G721 in
>    RFC 1890 and to its equivalent successor G726-32 in draft versions of
>    this specification, but its use is now deprecated and that static
>    payload type is marked reserved due to conflicting use for the
>    payload formats G726-32 and AAL2-G726-32 (see Section 4.5.4)." — §6, `rfc3551.txt:1766-1770`

- Strength: description. Class: wire.
- Check idea: Capture the RTP packets of a sender. Check that no packet carries PT 2.

### RFC3551-PT-5

**Payload type 13 indicates the Comfort Noise (CN) payload format of RFC 3389.**

> "Payload type 13 indicates the Comfort Noise (CN) payload format
>    specified in RFC 3389 [9]." — §6, `rfc3551.txt:1771-1772`

- Strength: description. Class: wire.
- Check idea: Make a sender send comfort noise with the static payload type. Check that the PT field is 13 and the payload follows RFC 3389.

### RFC3551-PT-6

**Static payload type 19 is reserved.**

> "Payload type 19 is marked "reserved"
>    because some draft versions of this specification assigned that
>    number to an earlier version of the comfort noise payload format." — §6, `rfc3551.txt:1772-1774`

- Strength: description. Class: wire.
- Check idea: Capture the RTP packets of a sender. Check that no packet carries PT 19.

### RFC3551-PT-7

**The payload type range 72 to 76 is reserved, so that RTCP and RTP packets can be told apart.**

> "The payload type range 72-76 is marked "reserved" so that RTCP and
>    RTP packets can be reliably distinguished (see Section "Summary of
>    Protocol Constants" of the RTP protocol specification)." — §6, `rfc3551.txt:1775-1777`

- Strength: description. Class: wire.
- Check idea: Capture the RTP packets of a sender. Check that no packet carries a PT from 72 to 76.

### RFC3551-PT-8

**Each payload type of this profile belongs to exactly one media type: audio only (A), video only (V) or audio and video (AV).**

> "The payload types currently defined in this profile are assigned to
>    exactly one of three categories or media types:  audio only, video
>    only and those combining audio and video.  The media types are marked
>    in Tables 4 and 5 as "A", "V" and "AV", respectively." — §6, `rfc3551.txt:1779-1782`

- Strength: description. Class: wire.
- Check idea: Check each static payload type of the tables. Check that it has exactly one of the media types A, V and AV.

### RFC3551-PT-9

**A sender does not interleave or multiplex payload types of different media types within one RTP session.**

> "Payload types
>    of different media types SHALL NOT be interleaved or multiplexed
>    within a single RTP session," — §6, `rfc3551.txt:1782-1784`

- Strength: must not. Class: wire.
- Check idea: Capture one RTP session of a sender that sends audio and video. Check that all payload types of the session have the same media type.

### RFC3551-PT-10

**A participant may use several RTP sessions in parallel to send several media types.**

> "but multiple RTP sessions MAY be used in
>    parallel to send multiple media types." — §6, `rfc3551.txt:1784-1785`

- Strength: may. Class: wire.
- Check idea: Make a participant send audio and video. Check that it uses one RTP session for each media type, with separate ports.

### RFC3551-PT-11

**An RTP source may change its payload type during a session, within the same media type.**

> "An RTP source MAY change
>    payload types within the same media type during a session." — §6, `rfc3551.txt:1785-1786`

- Strength: may. Class: end-to-end.
- Check idea: Make a source change from one audio payload type to another during a session. Check that the receiver decodes the audio after the change.

### RFC3551-PT-12

**Payload type 10 is L16, an audio encoding with a clock rate of 44,100 Hz and 2 channels.**

> "10   L16         A           44,100       2" — Table 4, `rfc3551.txt:1812`

- Strength: description. Class: wire.
- Check idea: Send audio of the L16 encoding with 2 channels at 44,100 Hz. Check that the PT field is 10 and the RTP timestamp clock runs at 44,100 Hz.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 to §5 (the introduction, the profile and the encodings), the other rows of Tables 4 and 5, and §7 onward.

**Parts of the in-scope sections that state no behavior of a participant**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc3551.txt:1756-1757`: section heading.
- `rfc3551.txt:1762-1764`: example of a dynamic payload type for PCMU in a session directory. It is an example.
- `rfc3551.txt:1786-1788`: pointer to the section on multiplexing RTP sessions in RFC 3550. It states no rule.
- `rfc3551.txt:1789-1798`: page break lines and blank lines.
- `rfc3551.txt:1799-1801`: column headings of Table 4.
- `rfc3551.txt:1802-1811`: rows of Table 4 for payload types 0 to 9. They are outside this range.
