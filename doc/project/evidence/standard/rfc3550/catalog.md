# RFC 3550 (RTP: A Transport Protocol for Real-Time Applications) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC3550-*` · **Stands on:** [rtp/standards.md](../../protocol/rtp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 3550, of July 2003, Internet Standard: the base document of RTP and RTCP. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc3550.txt`](../../../../../../standards/RFC/rfc3550.txt) — downloaded from <https://www.rfc-editor.org/rfc/rfc3550.txt>.

The family of documents and the in-scope set are in [`rtp/standards.md`](../../protocol/rtp/standards.md). The features these statements build are in [`rtp/features.md`](../../protocol/rtp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`rtp/coverage.md`](../../model/rtp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc3550.txt:610-613` points to lines of that file. Where a quote crosses a page break of the RFC, the reference names both line groups.

The catalog holds the sections of the in-scope set of level 2: §5 (the RTP data transfer protocol), §6.1 (the RTCP packet format), §6.4 (the sender and receiver reports), §6.5 (the SDES packet) and §6.6 (the BYE packet). Five agents drafted the entries in five line ranges, and the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC3550-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the keyword of RFC 2119 that the document uses, in lower case: `must`, `must not`, `should`, `should not` or `may` (`must` for REQUIRED and SHALL, `should` for RECOMMENDED, `may` for OPTIONAL), or `description` for a normative sentence with no keyword. A lower-case "must", "should" or "may" that states a rule is recorded as that word. An entry with two words names what each one covers. A step of a procedure is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of an RTP or RTCP packet that a participant sends, its UDP ports, or the presence, absence or order of a packet), `end-to-end` (what a receiver does with the packets that it gets, seen in what it reports or delivers afterwards), `error-signal` (what a participant does with an invalid, truncated or unexpected packet), `internal` (state inside a participant: a counter, a sequence number cycle, a jitter estimate, a member table, a timer), `encoding` (the exact bit layout, sizes, byte order, padding and alignment).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC3550-HDR-1](#rfc3550-hdr-1) | The fixed header of an RTP packet has twelve octets, and the CSRC list follows only when a mixer inserts it. |
| [RFC3550-HDR-2](#rfc3550-hdr-2) | The fixed header has the fields V, P, X, CC, M, PT, sequence number, timestamp and SSRC in this order. |
| [RFC3550-HDR-3](#rfc3550-hdr-3) | The version field V is the first field of the header and is 2 bits wide. |
| [RFC3550-HDR-4](#rfc3550-hdr-4) | The sender sets the version field V to two. |
| [RFC3550-HDR-5](#rfc3550-hdr-5) | The padding bit P is 1 bit wide. |
| [RFC3550-HDR-6](#rfc3550-hdr-6) | When the sender sets P, the packet holds padding octets at the end that are not part of the payload. |
| [RFC3550-HDR-7](#rfc3550-hdr-7) | The last octet of the padding holds the count of padding octets, and this count includes the last octet itself. |
| [RFC3550-HDR-8](#rfc3550-hdr-8) | The extension bit X is 1 bit wide. |
| [RFC3550-HDR-9](#rfc3550-hdr-9) | When X is set, exactly one header extension follows the fixed header. |
| [RFC3550-HDR-10](#rfc3550-hdr-10) | The CSRC count CC is 4 bits wide. |
| [RFC3550-HDR-11](#rfc3550-hdr-11) | CC holds the number of CSRC identifiers that follow the fixed header. |
| [RFC3550-HDR-12](#rfc3550-hdr-12) | The marker bit M is 1 bit wide. |
| [RFC3550-HDR-13](#rfc3550-hdr-13) | A profile defines the meaning of the marker bit. |
| [RFC3550-HDR-14](#rfc3550-hdr-14) | A profile may define more marker bits or no marker bit by a change of the width of the payload type field. |
| [RFC3550-HDR-15](#rfc3550-hdr-15) | The payload type field PT is 7 bits wide. |
| [RFC3550-HDR-16](#rfc3550-hdr-16) | PT identifies the format of the payload and tells the application how to interpret it. |
| [RFC3550-HDR-17](#rfc3550-hdr-17) | A profile may specify a default static mapping of payload type codes to payload formats. |
| [RFC3550-HDR-18](#rfc3550-hdr-18) | Payload type codes may be defined dynamically through non-RTP means. |
| [RFC3550-HDR-19](#rfc3550-hdr-19) | A source may change the payload type during a session. |
| [RFC3550-HDR-20](#rfc3550-hdr-20) | The sender does not use the payload type field to multiplex separate media streams. |
| [RFC3550-HDR-21](#rfc3550-hdr-21) | A receiver ignores packets with a payload type that it does not understand. |
| [RFC3550-HDR-22](#rfc3550-hdr-22) | The sequence number is 16 bits wide. |
| [RFC3550-HDR-23](#rfc3550-hdr-23) | The sender increments the sequence number by one for each RTP data packet that it sends. |
| [RFC3550-HDR-24](#rfc3550-hdr-24) | The receiver may use the sequence number to detect packet loss and to restore the packet order. |
| [RFC3550-HDR-25](#rfc3550-hdr-25) | The initial value of the sequence number is random. |
| [RFC3550-HDR-26](#rfc3550-hdr-26) | The initial sequence number is random even when the source does not encrypt, as a translator on the path may encrypt. |
| [RFC3550-HDR-27](#rfc3550-hdr-27) | The timestamp is 32 bits wide. |
| [RFC3550-HDR-28](#rfc3550-hdr-28) | The timestamp reflects the sampling instant of the first octet of the payload. |
| [RFC3550-HDR-29](#rfc3550-hdr-29) | The sender derives the sampling instant from a clock that increments monotonically and linearly in time. |
| [RFC3550-HDR-30](#rfc3550-hdr-30) | The resolution of the timestamp clock is fine enough for synchronization and for the measure of packet arrival jitter. |
| [RFC3550-HDR-31](#rfc3550-hdr-31) | The profile or the payload format specification defines the timestamp clock frequency statically. |
| [RFC3550-HDR-32](#rfc3550-hdr-32) | The clock frequency may be specified dynamically for payload formats that are defined through non-RTP means. |
| [RFC3550-HDR-33](#rfc3550-hdr-33) | For periodic packets, the sender takes the nominal sampling instant from the sampling clock and not the system clock. |
| [RFC3550-HDR-34](#rfc3550-hdr-34) | The initial value of the timestamp is random. |
| [RFC3550-HDR-35](#rfc3550-hdr-35) | Packets that the sender generates at once have equal timestamps. |
| [RFC3550-HDR-36](#rfc3550-hdr-36) | Consecutive packets may have timestamps that are not monotonic when the sender sends the data out of sampling order. |
| [RFC3550-HDR-37](#rfc3550-hdr-37) | The sequence numbers of packets stay monotonic even when the timestamps are not. |
| [RFC3550-HDR-38](#rfc3550-hdr-38) | The RTP timestamp is related to the sampling instant by a pairing with a timestamp of a reference clock. |
| [RFC3550-HDR-39](#rfc3550-hdr-39) | All media that are to be synchronized share one reference clock. |
| [RFC3550-HDR-40](#rfc3550-hdr-40) | The sender transmits the timestamp pairs at a lower rate in RTCP SR packets and not in every data packet. |
| [RFC3550-HDR-41](#rfc3550-hdr-41) | For stored data, the RTP timestamp reflects the presentation time of each unit on a virtual presentation timeline. |
| [RFC3550-HDR-42](#rfc3550-hdr-42) | For stored data, the RTP timestamp of a unit relates to the wallclock time at which the unit becomes current. |
| [RFC3550-HDR-43](#rfc3550-hdr-43) | The SSRC field is 32 bits wide. |
| [RFC3550-HDR-44](#rfc3550-hdr-44) | The SSRC field identifies the synchronization source of the packet. |
| [RFC3550-HDR-45](#rfc3550-hdr-45) | A source chooses its SSRC identifier randomly, so that no two sources in a session have the same SSRC. |
| [RFC3550-HDR-46](#rfc3550-hdr-46) | Every RTP implementation detects and resolves SSRC collisions. |
| [RFC3550-HDR-47](#rfc3550-hdr-47) | A source that changes its source transport address chooses a new SSRC identifier. |
| [RFC3550-HDR-48](#rfc3550-hdr-48) | The CSRC list has 0 to 15 items of 32 bits each. |
| [RFC3550-HDR-49](#rfc3550-hdr-49) | The CSRC list identifies the contributing sources of the payload of the packet. |
| [RFC3550-HDR-50](#rfc3550-hdr-50) | The CC field gives the number of identifiers in the CSRC list. |
| [RFC3550-HDR-51](#rfc3550-hdr-51) | When more than 15 sources contribute, the CSRC list names only 15 of them. |
| [RFC3550-HDR-52](#rfc3550-hdr-52) | A mixer inserts the SSRC identifiers of the contributing sources into the CSRC list. |
| [RFC3550-MUX-1](#rfc3550-mux-1) | The design keeps the number of multiplexing points small. |
| [RFC3550-MUX-2](#rfc3550-mux-2) | The destination transport address, which differs for each RTP session, provides the multiplexing of RTP sessions. |
| [RFC3550-MUX-3](#rfc3550-mux-3) | A teleconference with separately encoded audio and video carries each medium in its own RTP session with its own destination transport address. |
| [RFC3550-MUX-4](#rfc3550-mux-4) | The participants do not carry separate audio and video streams in one RTP session and do not separate them by PT or SSRC. |
| [RFC3550-MUX-5](#rfc3550-mux-5) | Multiplexing several related sources of the same medium in one RTP session with different SSRC values is the norm for multicast sessions. |
| [RFC3550-MUX-6](#rfc3550-mux-6) | Streams of the same medium may be multiplexed with different SSRC values in other cases where the last two problems do not apply. |
| [RFC3550-PROF-1](#rfc3550-prof-1) | A profile may tailor the RTP header by modifications or additions, and profile-independent tools still work. |
| [RFC3550-PROF-2](#rfc3550-prof-2) | A profile may redefine the octet that holds the marker bit and the payload type field. |
| [RFC3550-PROF-3](#rfc3550-prof-3) | When a profile defines marker bits, one of them is the most significant bit of the octet. |
| [RFC3550-PROF-4](#rfc3550-prof-4) | Information that a payload format needs goes into the payload section of the packet. |
| [RFC3550-PROF-5](#rfc3550-prof-5) | A profile defines extra fixed fields for functions that do not depend on the payload format, right after the SSRC field. |
| [RFC3550-PROF-6](#rfc3550-prof-6) | A change that all profiles need is made by a new version of RTP. |
| [RFC3550-PROF-7](#rfc3550-prof-7) | An implementation that is not extended can ignore the header extension. |
| [RFC3550-PROF-8](#rfc3550-prof-8) | Information that a payload format needs does not use the header extension and goes into the payload section. |
| [RFC3550-PROF-9](#rfc3550-prof-9) | The header extension has a 16-bit field defined by the profile and a 16-bit length field. |
| [RFC3550-PROF-10](#rfc3550-prof-10) | When X is one, the sender appends a variable-length header extension after the CSRC list, if there is one. |
| [RFC3550-PROF-11](#rfc3550-prof-11) | The length field of the header extension counts the 32-bit words of the extension, without the four-octet extension header. |
| [RFC3550-PROF-12](#rfc3550-prof-12) | A length of zero is valid for the header extension. |
| [RFC3550-PROF-13](#rfc3550-prof-13) | An RTP data packet holds at most one header extension. |
| [RFC3550-PROF-14](#rfc3550-prof-14) | The first 16 bits of the header extension carry an identifier or parameters, in a format that the profile defines. |
| [RFC3550-PROF-15](#rfc3550-prof-15) | RFC 3550 itself defines no header extension. |
| [RFC3550-RTCPF-1](#rfc3550-rtcpf-1) | The SR packet carries transmission and reception statistics from a participant that is an active sender. |
| [RFC3550-RTCPF-2](#rfc3550-rtcpf-2) | The RR packet carries reception statistics from a participant that is not an active sender, and it extends an SR for more than 31 sources. |
| [RFC3550-RTCPF-3](#rfc3550-rtcpf-3) | Each RTCP packet begins with a fixed part that is similar to the header of an RTP data packet. |
| [RFC3550-RTCPF-4](#rfc3550-rtcpf-4) | The structured elements of an RTCP packet may have a variable length, but each one ends on a 32-bit boundary. |
| [RFC3550-RTCPF-5](#rfc3550-rtcpf-5) | A participant concatenates RTCP packets without separators to form a compound RTCP packet, and it sends the compound packet in one packet of the lower layer. |
| [RFC3550-RTCPF-6](#rfc3550-rtcpf-6) | A compound RTCP packet has no explicit count of its RTCP packets; the length of the lower layer packet gives its end. |
| [RFC3550-RTCPF-7](#rfc3550-rtcpf-7) | A receiver processes each RTCP packet of a compound packet on its own, with no rule on the order or the combination of the packets. |
| [RFC3550-RTCPF-8](#rfc3550-rtcpf-8) | Each compound RTCP packet that a participant sends periodically includes a report packet. |
| [RFC3550-RTCPF-9](#rfc3550-rtcpf-9) | Each compound RTCP packet includes the SDES CNAME item, except when the compound packet is split for partial encryption. |
| [RFC3550-RTCPF-10](#rfc3550-rtcpf-10) | A participant sends all RTCP packets in a compound packet of at least two RTCP packets. |
| [RFC3550-RTCPF-11](#rfc3550-rtcpf-11) | If and only if a compound RTCP packet is encrypted by the method of Section 9.1, a random 32-bit quantity prefixes it. |
| [RFC3550-RTCPF-12](#rfc3550-rtcpf-12) | The participant draws the encryption prefix again for every compound RTCP packet that it sends. |
| [RFC3550-RTCPF-13](#rfc3550-rtcpf-13) | If the encryption needs padding, the participant adds it to the last packet of the compound RTCP packet. |
| [RFC3550-RTCPF-14](#rfc3550-rtcpf-14) | The first RTCP packet of a compound packet is always a report packet, an SR or an RR. |
| [RFC3550-RTCPF-15](#rfc3550-rtcpf-15) | If the participant has sent or received no data, the first packet is an empty RR. |
| [RFC3550-RTCPF-16](#rfc3550-rtcpf-16) | The first packet is a report packet even when the only other packet of the compound RTCP packet is a BYE. |
| [RFC3550-RTCPF-17](#rfc3550-rtcpf-17) | If a participant reports on more than 31 sources, additional RR packets follow the first report packet. |
| [RFC3550-RTCPF-18](#rfc3550-rtcpf-18) | Each compound RTCP packet includes an SDES packet with a CNAME item, except for a split compound packet. |
| [RFC3550-RTCPF-19](#rfc3550-rtcpf-19) | An application may add other SDES items to the SDES packet, within the bandwidth constraints. |
| [RFC3550-RTCPF-20](#rfc3550-rtcpf-20) | BYE, APP and later packet types may follow the SDES packet in any order. |
| [RFC3550-RTCPF-21](#rfc3550-rtcpf-21) | A BYE packet is the last packet that a participant sends with a given SSRC or CSRC. |
| [RFC3550-RTCPF-22](#rfc3550-rtcpf-22) | A compound RTCP packet may hold more than one packet of the same type. |
| [RFC3550-RTCPF-23](#rfc3550-rtcpf-23) | A participant sends only one compound RTCP packet per report interval, except for a compound packet that is split for partial encryption. |
| [RFC3550-RTCPF-24](#rfc3550-rtcpf-24) | If all RR packets do not fit in one MTU, the participant includes only the subset that fits. |
| [RFC3550-RTCPF-25](#rfc3550-rtcpf-25) | The participant selects the subsets of reported sources round-robin across intervals, so that all sources are reported. |
| [RFC3550-RTCPF-26](#rfc3550-rtcpf-26) | Translators and mixers combine the RTCP packets of the sources they forward into one compound packet when feasible. |
| [RFC3550-RTCPF-27](#rfc3550-rtcpf-27) | If a compound RTCP packet would exceed the MTU, the sender segments it into shorter compound packets. |
| [RFC3550-RTCPF-28](#rfc3550-rtcpf-28) | Each segmented compound RTCP packet begins with an SR or an RR packet. |
| [RFC3550-RTCPF-29](#rfc3550-rtcpf-29) | An implementation ignores incoming RTCP packets of unknown types. |
| [RFC3550-BYE-1](#rfc3550-bye-1) | The BYE packet indicates that one or more sources are no longer active. |
| [RFC3550-BYE-2](#rfc3550-bye-2) | The fields V, P and length of a BYE packet are the same as those of an SR packet. |
| [RFC3550-BYE-3](#rfc3550-bye-3) | The packet type PT of a BYE packet is 8 bits wide and has the value 203. |
| [RFC3550-BYE-4](#rfc3550-bye-4) | The source count SC of a BYE packet is 5 bits wide and holds the number of SSRC or CSRC identifiers in the packet. |
| [RFC3550-BYE-5](#rfc3550-bye-5) | A count value of zero in a BYE packet is valid. |
| [RFC3550-BYE-6](#rfc3550-bye-6) | A mixer that receives a BYE packet forwards it with the SSRC or CSRC identifiers unchanged. |
| [RFC3550-BYE-7](#rfc3550-bye-7) | A mixer that shuts down sends a BYE packet that lists all contributing sources it handles and its own SSRC. |
| [RFC3550-BYE-8](#rfc3550-bye-8) | A BYE packet may end with an 8-bit octet count followed by that many octets of text that give the reason for leaving. |
| [RFC3550-BYE-9](#rfc3550-bye-9) | The reason string of a BYE packet has the same encoding as an SDES item text. |
| [RFC3550-BYE-10](#rfc3550-bye-10) | If the reason string fills the packet to the next 32-bit boundary, the string has no null terminator. |
| [RFC3550-BYE-11](#rfc3550-bye-11) | If the reason string does not fill the packet to a 32-bit boundary, the sender pads the BYE packet with null octets to that boundary. |
| [RFC3550-BYE-12](#rfc3550-bye-12) | The null padding of the reason string is separate from the padding that the P bit of the RTCP header shows. |
| [RFC3550-REP-1](#rfc3550-rep-1) | An RTP receiver reports reception quality in an RTCP report packet that takes the form of an SR or an RR. |
| [RFC3550-REP-2](#rfc3550-rep-2) | The SR and the RR differ only in the packet type code and in the 20-byte sender information section of the SR. |
| [RFC3550-REP-3](#rfc3550-rep-3) | The participant sends an SR if it sent data packets since its last report, and an RR otherwise. |
| [RFC3550-REP-4](#rfc3550-rep-4) | An SR or RR holds zero or more report blocks, one for each source heard since the last report. |
| [RFC3550-REP-5](#rfc3550-rep-5) | The participant issues no report block for a contributing source that appears only in a CSRC list. |
| [RFC3550-REP-6](#rfc3550-rep-6) | Each report block gives statistics about the data received from the one source that the block names. |
| [RFC3550-REP-7](#rfc3550-rep-7) | The participant stacks additional RR packets after the first SR or RR when more than 31 sources need report blocks. |
| [RFC3550-REP-8](#rfc3550-rep-8) | When all RR packets do not fit in one MTU, the participant includes only the subset that fits in each interval. |
| [RFC3550-REP-9](#rfc3550-rep-9) | The participant selects the subsets of sources round-robin across intervals so that all sources get reported. |
| [RFC3550-SR-1](#rfc3550-sr-1) | An SR packet has three sections, and a fourth profile-specific extension section is possible. |
| [RFC3550-SR-2](#rfc3550-sr-2) | The header of an SR packet is 8 octets long. |
| [RFC3550-SR-3](#rfc3550-sr-3) | The version field V of an SR packet is 2 bits wide and has the value 2. |
| [RFC3550-SR-4](#rfc3550-sr-4) | The padding bit P of an SR packet is 1 bit wide; when it is set, padding octets follow the control information and the last octet counts them. |
| [RFC3550-SR-5](#rfc3550-sr-5) | The participant adds padding only to the last individual packet of a compound RTCP packet. |
| [RFC3550-SR-6](#rfc3550-sr-6) | The participant sets the padding bit only on the last individual packet when it adds padding. |
| [RFC3550-SR-7](#rfc3550-sr-7) | The reception report count RC of an SR packet is 5 bits wide and holds the number of report blocks. |
| [RFC3550-SR-8](#rfc3550-sr-8) | An RC value of zero is valid. |
| [RFC3550-SR-9](#rfc3550-sr-9) | The packet type field PT of an SR packet is 8 bits wide and has the value 200. |
| [RFC3550-SR-10](#rfc3550-sr-10) | The length field of an SR packet is 16 bits wide; it counts the 32-bit words of the packet minus one, with the header and the padding. |
| [RFC3550-SR-11](#rfc3550-sr-11) | The SSRC field of an SR packet is 32 bits wide and holds the SSRC of the originator of the packet. |
| [RFC3550-SR-12](#rfc3550-sr-12) | The sender information section is 20 octets long and is present in every SR packet. |
| [RFC3550-SR-13](#rfc3550-sr-13) | The NTP timestamp field is 64 bits wide and holds the wallclock time at which the sender sent the report. |
| [RFC3550-SR-14](#rfc3550-sr-14) | A receiver expects that the accuracy of the NTP timestamp is much lower than its resolution. |
| [RFC3550-SR-15](#rfc3550-sr-15) | The sender does not state the measurement uncertainty of the NTP timestamp. |
| [RFC3550-SR-16](#rfc3550-sr-16) | A sender without wallclock time may use a system clock such as uptime to compute relative NTP timestamps. |
| [RFC3550-SR-17](#rfc3550-sr-17) | Implementations that produce streams of one session use the same commonly used clock for the NTP timestamp. |
| [RFC3550-SR-18](#rfc3550-sr-18) | A sender without a notion of wallclock or elapsed time may set the NTP timestamp to zero. |
| [RFC3550-SR-19](#rfc3550-sr-19) | The RTP timestamp field is 32 bits wide and has the same time as the NTP timestamp, in the units and with the random offset of the RTP data timestamps. |
| [RFC3550-SR-20](#rfc3550-sr-20) | A receiver may use the correspondence of the NTP and RTP timestamps for synchronization and to estimate the nominal RTP clock frequency. |
| [RFC3550-SR-21](#rfc3550-sr-21) | The sender calculates the RTP timestamp of an SR from the NTP timestamp, not by copying a data packet timestamp. |
| [RFC3550-SR-22](#rfc3550-sr-22) | The sender's packet count field is 32 bits wide and counts the RTP data packets sent since the start of transmission. |
| [RFC3550-SR-23](#rfc3550-sr-23) | The sender resets the sender's packet count when it changes its SSRC. |
| [RFC3550-SR-24](#rfc3550-sr-24) | The sender's octet count field is 32 bits wide and counts the payload octets sent in RTP data packets since the start of transmission. |
| [RFC3550-SR-25](#rfc3550-sr-25) | The sender resets the sender's octet count when it changes its SSRC. |
| [RFC3550-SR-26](#rfc3550-sr-26) | The third section of an SR holds zero or more report blocks for the sources that the sender heard since the last report. |
| [RFC3550-SR-27](#rfc3550-sr-27) | Each report block gives statistics on the RTP packets of a single synchronization source. |
| [RFC3550-SR-28](#rfc3550-sr-28) | The receiver does not carry statistics over when a source changes its SSRC because of a collision. |
| [RFC3550-SR-29](#rfc3550-sr-29) | The SSRC_n field of a report block is 32 bits wide and holds the SSRC of the source that the block describes. |
| [RFC3550-SR-30](#rfc3550-sr-30) | The fraction lost field is 8 bits wide and gives the fraction of packets lost since the previous report as a fixed point number with the binary point at the left edge. |
| [RFC3550-SR-31](#rfc3550-sr-31) | The fraction lost is the integer part of 256 times the number of packets lost divided by the number of packets expected. |
| [RFC3550-SR-32](#rfc3550-sr-32) | The receiver sets the fraction lost to zero when the loss is negative because of duplicates. |
| [RFC3550-SR-33](#rfc3550-sr-33) | The receiver issues no report block for a source when all packets of that source were lost in the interval. |
| [RFC3550-SR-34](#rfc3550-sr-34) | The cumulative number of packets lost field is 24 bits wide and counts the packets lost from the source since the start of reception. |
| [RFC3550-SR-35](#rfc3550-sr-35) | The cumulative number of packets lost is the number of packets expected less the number of packets received, with late and duplicate packets counted as received. |
| [RFC3550-SR-36](#rfc3550-sr-36) | A late packet does not count as lost, and the cumulative number lost is negative when duplicates arrive. |
| [RFC3550-SR-37](#rfc3550-sr-37) | The number of packets expected is the extended last sequence number received less the initial sequence number received. |
| [RFC3550-SR-38](#rfc3550-sr-38) | The extended highest sequence number received field is 32 bits wide; the low 16 bits hold the highest sequence number and the high 16 bits count the cycles. |
| [RFC3550-SR-39](#rfc3550-sr-39) | The interarrival jitter field is 32 bits wide and gives an estimate of the variance of the packet interarrival time in timestamp units, as an unsigned integer. |
| [RFC3550-SR-40](#rfc3550-sr-40) | The interarrival jitter J is the mean deviation (smoothed absolute value) of the difference D in packet spacing at the receiver compared with the sender. |
| [RFC3550-SR-41](#rfc3550-sr-41) | The difference D of two packets equals the difference of their relative transit times. |
| [RFC3550-SR-42](#rfc3550-sr-42) | D(i,j) is the difference of the arrival times less the difference of the RTP timestamps of packets i and j, in RTP timestamp units. |
| [RFC3550-SR-43](#rfc3550-sr-43) | The receiver calculates the jitter continuously for each data packet from the source with J(i) = J(i-1) + (|D(i-1,i)| - J(i-1))/16, in order of arrival. |
| [RFC3550-SR-44](#rfc3550-sr-44) | The receiver reports the current value of J whenever it issues a report. |
| [RFC3550-SR-45](#rfc3550-sr-45) | The jitter calculation conforms to the specified formula so that monitors can interpret reports from different implementations. |
| [RFC3550-SR-46](#rfc3550-sr-46) | The last SR timestamp field LSR is 32 bits wide and holds the middle 32 bits of the NTP timestamp of the most recent SR from the source. |
| [RFC3550-SR-47](#rfc3550-sr-47) | The LSR field is zero when the receiver got no SR from the source yet. |
| [RFC3550-SR-48](#rfc3550-sr-48) | The delay since last SR field DLSR is 32 bits wide and gives, in units of 1/65536 seconds, the delay between the last SR from the source and the report block. |
| [RFC3550-SR-49](#rfc3550-sr-49) | The DLSR field is zero when the receiver got no SR from the source yet. |
| [RFC3550-SR-50](#rfc3550-sr-50) | The source computes the round-trip propagation delay to the receiver as A - LSR - DLSR, where A is the arrival time of the report block. |
| [RFC3550-RR-1](#rfc3550-rr-1) | The packet type field of an RR packet holds the constant 201. |
| [RFC3550-RR-2](#rfc3550-rr-2) | An RR packet has no sender information: the NTP timestamp, the RTP timestamp and the two counts are absent. |
| [RFC3550-RR-3](#rfc3550-rr-3) | The other fields of an RR packet, the header and the report blocks, have the same meaning as in an SR packet. |
| [RFC3550-RR-4](#rfc3550-rr-4) | The end system puts an empty RR packet (RC = 0) at the head of a compound RTCP packet when it has no data transmission or reception to report. |
| [RFC3550-REPX-1](#rfc3550-repx-1) | A profile defines profile-specific extensions to the SR and RR packets when additional information needs regular reporting. |
| [RFC3550-REPX-2](#rfc3550-repx-2) | A profile uses an extension of the SR or RR packet and does not define another RTCP packet type for the extra information. |
| [RFC3550-REPX-3](#rfc3550-repx-3) | The extension is a fourth section of the SR or RR packet, at the end after the report blocks, if any. |
| [RFC3550-REPX-4](#rfc3550-repx-4) | In an SR packet, additional sender information comes first in the extension section. An RR packet does not carry it. |
| [RFC3550-REPX-5](#rfc3550-repx-5) | Receiver data in an extension forms an array of blocks parallel to the report blocks. The RC field gives the number of blocks. |
| [RFC3550-ANA-1](#rfc3550-ana-1) | A monitor gets the number of packets lost in an interval from the difference of the cumulative number of packets lost in two reports. |
| [RFC3550-ANA-2](#rfc3550-ana-2) | A monitor gets the number of packets expected in an interval from the difference of the extended highest sequence numbers received in two reports. |
| [RFC3550-ANA-3](#rfc3550-ana-3) | The ratio of the packets lost to the packets expected is the packet loss fraction over the interval. |
| [RFC3550-ANA-4](#rfc3550-ana-4) | For two consecutive reports, the loss fraction of the interval equals the fraction lost field. For other pairs it may differ. |
| [RFC3550-ANA-5](#rfc3550-ana-5) | A monitor gets the loss rate per second by dividing the loss fraction by the difference of the NTP timestamps in seconds. |
| [RFC3550-ANA-6](#rfc3550-ana-6) | The number of packets received in an interval is the number expected minus the number lost. |
| [RFC3550-ANA-7](#rfc3550-ana-7) | A monitor uses the number of packets expected to judge the statistical validity of a loss estimate. |
| [RFC3550-ANA-8](#rfc3550-ana-8) | From the sender information, a third-party monitor computes the average payload data rate and the average packet rate over an interval. |
| [RFC3550-ANA-9](#rfc3550-ana-9) | The ratio of the average payload data rate to the average packet rate is the average payload size. |
| [RFC3550-ANA-10](#rfc3550-ana-10) | If packet loss does not depend on packet size, the packets received by a receiver times the average payload size give the apparent throughput for that receiver. |
| [RFC3550-ANA-11](#rfc3550-ana-11) | The fraction lost field of one report gives a short-term loss measurement. |
| [RFC3550-ANA-12](#rfc3550-ana-12) | The interarrival jitter field gives a second short-term measure of network congestion. |
| [RFC3550-ANA-13](#rfc3550-ana-13) | All receivers calculate the interarrival jitter with the same formula, so that reports can be compared. |
| [RFC3550-SDES-1](#rfc3550-sdes-1) | An SDES packet has a header and zero or more chunks, and each chunk holds items for one source. |
| [RFC3550-SDES-2](#rfc3550-sdes-2) | The fields V, P and length of an SDES packet follow the rules of the SR packet. |
| [RFC3550-SDES-3](#rfc3550-sdes-3) | The packet type field PT of an SDES packet is 8 bits wide and has the value 202. |
| [RFC3550-SDES-4](#rfc3550-sdes-4) | The source count field SC of an SDES packet is 5 bits wide and holds the number of chunks in the packet. |
| [RFC3550-SDES-5](#rfc3550-sdes-5) | An SDES packet with SC equal to zero is valid. |
| [RFC3550-SDES-6](#rfc3550-sdes-6) | Each chunk holds an SSRC or CSRC identifier followed by a list of zero or more items about that source. |
| [RFC3550-SDES-7](#rfc3550-sdes-7) | Each chunk of an SDES packet starts on a 32-bit boundary. |
| [RFC3550-SDES-8](#rfc3550-sdes-8) | An SDES item has an 8-bit type field, an 8-bit octet count and the text, and the count does not include the two header octets. |
| [RFC3550-SDES-9](#rfc3550-sdes-9) | The text of an SDES item is at most 255 octets long. |
| [RFC3550-SDES-10](#rfc3550-sdes-10) | The text of an SDES item is encoded in UTF-8. |
| [RFC3550-SDES-11](#rfc3550-sdes-11) | A multi-octet UTF-8 character has the most significant bit of each of its octets set to one. |
| [RFC3550-SDES-12](#rfc3550-sdes-12) | Items in a chunk are contiguous, and the sender does not pad an item to a 32-bit boundary. |
| [RFC3550-SDES-13](#rfc3550-sdes-13) | The text of an item is not terminated by a null octet. |
| [RFC3550-SDES-14](#rfc3550-sdes-14) | The sender ends the list of items of each chunk with one or more null octets, and the first null octet is an item type of zero. |
| [RFC3550-SDES-15](#rfc3550-sdes-15) | No length octet follows the null item type octet. |
| [RFC3550-SDES-16](#rfc3550-sdes-16) | The sender adds null octets to pad the chunk until the next 32-bit boundary. |
| [RFC3550-SDES-17](#rfc3550-sdes-17) | The padding of the chunk is separate from the padding that the P bit of the RTCP header indicates. |
| [RFC3550-SDES-18](#rfc3550-sdes-18) | A chunk with zero items consists of four null octets after the identifier and is valid. |
| [RFC3550-SDES-19](#rfc3550-sdes-19) | An end system sends one SDES packet with its own source identifier, the same as the SSRC in the fixed RTP header. |
| [RFC3550-SDES-20](#rfc3550-sdes-20) | A mixer sends one SDES packet with a chunk for each contributing source from which it receives SDES information. |
| [RFC3550-SDES-21](#rfc3550-sdes-21) | A mixer sends several complete SDES packets when more than 31 sources contribute. |
| [RFC3550-SDES-22](#rfc3550-sdes-22) | Only the CNAME item is mandatory. |
| [RFC3550-SDES-23](#rfc3550-sdes-23) | All SDES item types are assigned from one common space. |
| [RFC3550-SDES-24](#rfc3550-sdes-24) | A profile may define additional items by registering the type numbers with IANA. |
| [RFC3550-CNAME-1](#rfc3550-cname-1) | The CNAME item has the type code 1. |
| [RFC3550-CNAME-2](#rfc3550-cname-2) | The participant includes a CNAME item to bind the SSRC identifier to a constant identifier of the source. |
| [RFC3550-CNAME-3](#rfc3550-cname-3) | The CNAME is unique among all participants in one RTP session. |
| [RFC3550-CNAME-4](#rfc3550-cname-4) | The CNAME is fixed for one participant across a set of related RTP sessions. |
| [RFC3550-CNAME-5](#rfc3550-cname-5) | The CNAME is suitable for a program or a person to locate the source. |
| [RFC3550-CNAME-6](#rfc3550-cname-6) | The participant derives the CNAME algorithmically and does not enter it manually, when possible. |
| [RFC3550-CNAME-7](#rfc3550-cname-7) | The CNAME has the format "user@host", or "host" if no user name is available, unless a profile specifies another syntax. |
| [RFC3550-CNAME-8](#rfc3550-cname-8) | The host part of the CNAME is the fully qualified domain name of the sending host, or the ASCII form of its numeric address on the RTP interface. |
| [RFC3550-CNAME-9](#rfc3550-cname-9) | An IPv4 address in a CNAME is in dotted decimal form, and an IPv6 address is in the textual form of colon-separated hexadecimal groups. |
| [RFC3550-CNAME-10](#rfc3550-cname-10) | An application that may run where the domain name is hard to obtain uses the ASCII form of the address instead. |
| [RFC3550-CNAME-11](#rfc3550-cname-11) | The user name in the CNAME has a form that a program such as "finger" or "talk" can use. |
| [RFC3550-CNAME-12](#rfc3550-cname-12) | An application that lets a user create several sources on one host uses the SSRC, or a profile syntax, to tell them apart. |
| [RFC3550-CNAME-13](#rfc3550-cname-13) | An application may provide a way to configure a unique CNAME for a host with a private address. |
| [RFC3550-CNAME-14](#rfc3550-cname-14) | The translator translates CNAMEs from private addresses to public addresses when needed to keep private addresses hidden. |
| [RFC3550-ITEM-1](#rfc3550-item-1) | The NAME item has the type code 2. |
| [RFC3550-ITEM-2](#rfc3550-item-2) | The NAME item holds the real name of the source, in any form that the user wants. |
| [RFC3550-ITEM-3](#rfc3550-item-3) | A conferencing application may send the NAME item most often of the items other than CNAME. |
| [RFC3550-ITEM-4](#rfc3550-item-4) | A profile may set the sending priorities of the SDES items. |
| [RFC3550-ITEM-5](#rfc3550-item-5) | The NAME value stays constant for at least the duration of a session. |
| [RFC3550-ITEM-6](#rfc3550-item-6) | The receiver does not rely on the NAME value to be unique among the participants of a session. |
| [RFC3550-ITEM-7](#rfc3550-item-7) | The EMAIL item has the type code 3. |
| [RFC3550-ITEM-8](#rfc3550-item-8) | The EMAIL item holds an email address in the format of RFC 2822. |
| [RFC3550-ITEM-9](#rfc3550-item-9) | The EMAIL value stays constant for the duration of a session. |
| [RFC3550-ITEM-10](#rfc3550-item-10) | The PHONE item has the type code 4. |
| [RFC3550-ITEM-11](#rfc3550-item-11) | The PHONE item has the plus sign in place of the international access code. |
| [RFC3550-ITEM-12](#rfc3550-item-12) | The LOC item has the type code 5. |
| [RFC3550-ITEM-13](#rfc3550-item-13) | The degree of detail of the LOC item is left to the implementation or the user, and a profile may prescribe format and content. |
| [RFC3550-ITEM-14](#rfc3550-item-14) | The LOC value stays constant for the duration of a session, except for mobile hosts. |
| [RFC3550-ITEM-15](#rfc3550-item-15) | The TOOL item has the type code 6. |
| [RFC3550-ITEM-16](#rfc3550-item-16) | The TOOL item holds the name, and possibly the version, of the application that generates the stream. |
| [RFC3550-ITEM-17](#rfc3550-item-17) | The TOOL value stays constant for the duration of a session. |
| [RFC3550-ITEM-18](#rfc3550-item-18) | The NOTE item has the type code 7. |
| [RFC3550-ITEM-19](#rfc3550-item-19) | A profile may define other semantics for the NOTE item than the suggested ones. |
| [RFC3550-ITEM-20](#rfc3550-item-20) | The NOTE item carries transient messages about the current state of the source. |
| [RFC3550-ITEM-21](#rfc3550-item-21) | The participant does not include the NOTE item routinely in all packets of all participants. |
| [RFC3550-ITEM-22](#rfc3550-item-22) | The participant does not take the NOTE item from a configuration file or generate it automatically. |
| [RFC3550-ITEM-23](#rfc3550-item-23) | While a NOTE item is active, the participant may reduce the rate of the other non-CNAME items. |
| [RFC3550-ITEM-24](#rfc3550-item-24) | When the message becomes inactive, the sender keeps sending the NOTE item a few times, at the same rate, with a string of length zero. |
| [RFC3550-ITEM-25](#rfc3550-item-25) | The receiver treats the NOTE item as inactive if it does not receive it for a small multiple of the repetition rate, perhaps 20 to 30 RTCP intervals. |
| [RFC3550-ITEM-26](#rfc3550-item-26) | The PRIV item has the type code 8. |
| [RFC3550-ITEM-27](#rfc3550-item-27) | The PRIV item defines experimental or application-specific SDES extensions. |
| [RFC3550-ITEM-28](#rfc3550-item-28) | The PRIV item holds a prefix of a length and a string, followed by the value string that fills the rest of the item. |
| [RFC3550-ITEM-29](#rfc3550-item-29) | The prefix length field of the PRIV item is 8 bits wide. |
| [RFC3550-ITEM-30](#rfc3550-item-30) | The prefix string of the PRIV item is a name that is unique among the PRIV items that the application can receive. |
| [RFC3550-ITEM-31](#rfc3550-item-31) | The creator of an application may use the application name plus a subtype as the prefix string. |
| [RFC3550-ITEM-32](#rfc3550-item-32) | Other parties choose a prefix name based on the entity they represent. |
| [RFC3550-ITEM-33](#rfc3550-item-33) | The prefix is short, because it uses part of the 255 octets of the item. |
| [RFC3550-ITEM-34](#rfc3550-item-34) | An application does not overload the PRIV facility with its control communication. |
| [RFC3550-ITEM-35](#rfc3550-item-35) | IANA does not register SDES PRIV prefixes. |
| [RFC3550-ITEM-36](#rfc3550-item-36) | A PRIV item of general use gets a regular SDES item type registered with IANA, which needs no prefix. |

## HDR: The RTP fixed header fields

### RFC3550-HDR-1

**The fixed header of an RTP packet has twelve octets, and the CSRC list follows only when a mixer inserts it.**

> "The first twelve octets are present in every RTP packet, while the
> list of CSRC identifiers is present only when inserted by a mixer." — §5.1, `rfc3550.txt:698-699`

- Strength: description. Class: wire.
- Check idea: Capture RTP packets from a source and from a mixer. Observe that every packet has at least twelve octets of header and that a CSRC list appears only in the packets of the mixer.

### RFC3550-HDR-2

**The fixed header has the fields V, P, X, CC, M, PT, sequence number, timestamp and SSRC in this order.**

> "|V=2|P|X|  CC   |M|     PT      |       sequence number         |" — §5.1, `rfc3550.txt:688`; "|                           timestamp                           |" — §5.1, `rfc3550.txt:690`; "|           synchronization source (SSRC) identifier            |" — §5.1, `rfc3550.txt:692`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Read the first twelve octets. Observe that the fields V, P, X, CC, M, PT, sequence number, timestamp and SSRC follow in this order and with these positions.

### RFC3550-HDR-3

**The version field V is the first field of the header and is 2 bits wide.**

> "version (V): 2 bits" — §5.1, `rfc3550.txt:702`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that V occupies the two most significant bits of the first octet.

### RFC3550-HDR-4

**The sender sets the version field V to two.**

> "This field identifies the version of RTP.  The version defined by
> this specification is two (2)." — §5.1, `rfc3550.txt:703-704`

- Strength: description. Class: wire.
- Check idea: Capture RTP packets from a sender. Observe that V is 2 in every packet.

### RFC3550-HDR-5

**The padding bit P is 1 bit wide.**

> "padding (P): 1 bit" — §5.1, `rfc3550.txt:708`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that P is the single bit that follows V.

### RFC3550-HDR-6

**When the sender sets P, the packet holds padding octets at the end that are not part of the payload.**

> "If the padding bit is set, the packet contains one or more
> additional padding octets at the end which are not part of the
> payload." — §5.1, `rfc3550.txt:709-711`

- Strength: description. Class: wire.
- Check idea: Make a sender add padding to a packet. Observe that P is 1 and that the packet ends with one or more octets that do not belong to the payload.

### RFC3550-HDR-7

**The last octet of the padding holds the count of padding octets, and this count includes the last octet itself.**

> "The last octet of the padding contains a count of how
> many padding octets should be ignored, including itself." — §5.1, `rfc3550.txt:711-713`

- Strength: description. Class: encoding.
- Check idea: Capture a packet with P set. Read the last octet. Observe that its value equals the number of padding octets, with the last octet counted.

### RFC3550-HDR-8

**The extension bit X is 1 bit wide.**

> "extension (X): 1 bit" — §5.1, `rfc3550.txt:717`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that X is the single bit that follows P.

### RFC3550-HDR-9

**When X is set, exactly one header extension follows the fixed header.**

> "If the extension bit is set, the fixed header MUST be followed by
> exactly one header extension, with a format defined in Section
> 5.3.1." — §5.1, `rfc3550.txt:718-720`

- Strength: must. Class: wire.
- Check idea: Make a sender add a header extension to a packet. Observe that X is 1 and that exactly one header extension follows the fixed header and the CSRC list.

### RFC3550-HDR-10

**The CSRC count CC is 4 bits wide.**

> "CSRC count (CC): 4 bits" — §5.1, `rfc3550.txt:722`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that CC is the four bits that follow X.

### RFC3550-HDR-11

**CC holds the number of CSRC identifiers that follow the fixed header.**

> "The CSRC count contains the number of CSRC identifiers that follow
> the fixed header." — §5.1, `rfc3550.txt:723-724`

- Strength: description. Class: wire.
- Check idea: Capture packets of a mixer that mixes two, then three sources. Observe that CC is 2, then 3, and that this number of CSRC identifiers follows the fixed header.

### RFC3550-HDR-12

**The marker bit M is 1 bit wide.**

> "marker (M): 1 bit" — §5.1, `rfc3550.txt:735`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that M is the single bit that follows CC.

### RFC3550-HDR-13

**A profile defines the meaning of the marker bit.**

> "The interpretation of the marker is defined by a profile." — §5.1, `rfc3550.txt:736`

- Strength: description. Class: wire.
- Check idea: Run a session under a profile that defines the marker. Observe that the sender sets M in the packets that the profile names and clears it in the other packets.

### RFC3550-HDR-14

**A profile may define more marker bits or no marker bit by a change of the width of the payload type field.**

> "A profile MAY define additional
> marker bits or specify that there is no marker bit by changing the
> number of bits in the payload type field (see Section 5.3)." — §5.1, `rfc3550.txt:738-740`

- Strength: may. Class: encoding.
- Check idea: Run a session under a profile that changes the width of the payload type field. Observe that the octet of M and PT has the layout that the profile defines.

### RFC3550-HDR-15

**The payload type field PT is 7 bits wide.**

> "payload type (PT): 7 bits" — §5.1, `rfc3550.txt:742`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that PT is the seven least significant bits of the second octet.

### RFC3550-HDR-16

**PT identifies the format of the payload and tells the application how to interpret it.**

> "This field identifies the format of the RTP payload and determines
> its interpretation by the application." — §5.1, `rfc3550.txt:743-744`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with different payload type values, each mapped to a payload format. Observe that the receiver decodes each packet as the format of its PT.

### RFC3550-HDR-17

**A profile may specify a default static mapping of payload type codes to payload formats.**

> "A profile MAY specify a
> default static mapping of payload type codes to payload formats." — §5.1, `rfc3550.txt:744-745`

- Strength: may. Class: wire.
- Check idea: Send packets with a static payload type code of the profile and no other set-up. Observe that the receiver uses the payload format of the static mapping.

### RFC3550-HDR-18

**Payload type codes may be defined dynamically through non-RTP means.**

> "Additional payload type codes MAY be defined dynamically through
> non-RTP means (see Section 3)." — §5.1, `rfc3550.txt:746-747`

- Strength: may. Class: wire.
- Check idea: Define a dynamic payload type code by a means outside RTP. Send packets with this code. Observe that the receiver decodes them as the format that was agreed.

### RFC3550-HDR-19

**A source may change the payload type during a session.**

> "An
> RTP source MAY change the payload type during a session" — §5.1, `rfc3550.txt:748-749`

- Strength: may. Class: wire.
- Check idea: Make a source change its payload type during a session. Observe that the receiver accepts the packets with the new PT and decodes them as the new format.

### RFC3550-HDR-20

**The sender does not use the payload type field to multiplex separate media streams.**

> "but this
> field SHOULD NOT be used for multiplexing separate media streams
> (see Section 5.2)." — §5.1, `rfc3550.txt:749-751`

- Strength: should not. Class: wire.
- Check idea: Make a sender carry two separate media streams. Observe that the sender does not separate them by PT in one RTP session.

### RFC3550-HDR-21

**A receiver ignores packets with a payload type that it does not understand.**

> "A receiver MUST ignore packets with payload types that it does not
> understand." — §5.1, `rfc3550.txt:753-754`

- Strength: must. Class: error-signal.
- Check idea: Send to a receiver a packet with a PT that has no mapping. Observe that the receiver does not deliver the payload and that it keeps the packets with known PT.

### RFC3550-HDR-22

**The sequence number is 16 bits wide.**

> "sequence number: 16 bits" — §5.1, `rfc3550.txt:756`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that the sequence number is the 16 bits at octets 2 and 3, in network byte order.

### RFC3550-HDR-23

**The sender increments the sequence number by one for each RTP data packet that it sends.**

> "The sequence number increments by one for each RTP data packet
> sent" — §5.1, `rfc3550.txt:757-758`

- Strength: description. Class: wire.
- Check idea: Capture a series of RTP data packets from one source. Observe that each sequence number is one more than the one before, modulo 65536.

### RFC3550-HDR-24

**The receiver may use the sequence number to detect packet loss and to restore the packet order.**

> "and may be used by the receiver to detect packet loss and to
> restore packet sequence." — §5.1, `rfc3550.txt:758-759`

- Strength: may. Class: end-to-end.
- Check idea: Drop one packet and swap two packets on the path to a receiver. Observe that the receiver reports the loss and delivers the other packets in sequence number order.

### RFC3550-HDR-25

**The initial value of the sequence number is random.**

> "The initial value of the sequence number
> SHOULD be random (unpredictable) to make known-plaintext attacks
> on encryption more difficult" — §5.1, `rfc3550.txt:759-761`

- Strength: should. Class: wire.
- Check idea: Start a source several times. Observe that the first sequence number differs from run to run and has no fixed value.

### RFC3550-HDR-26

**The initial sequence number is random even when the source does not encrypt, as a translator on the path may encrypt.**

> "even if the source itself does not
> encrypt according to the method in Section 9.1, because the
> packets may flow through a translator that does." — §5.1, `rfc3550.txt:761-763`

- Strength: should. Class: wire.
- Check idea: Start an unencrypted source several times. Observe that the first sequence number is random in each run.

### RFC3550-HDR-27

**The timestamp is 32 bits wide.**

> "timestamp: 32 bits" — §5.1, `rfc3550.txt:766`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that the timestamp is the 32 bits at octets 4 to 7, in network byte order.

### RFC3550-HDR-28

**The timestamp reflects the sampling instant of the first octet of the payload.**

> "The timestamp reflects the sampling instant of the first octet in
> the RTP data packet." — §5.1, `rfc3550.txt:767-768`

- Strength: description. Class: wire.
- Check idea: Sample a media source at known instants and send the data. Observe that the timestamp of each packet matches the sampling instant of its first octet.

### RFC3550-HDR-29

**The sender derives the sampling instant from a clock that increments monotonically and linearly in time.**

> "The sampling instant MUST be derived from a
> clock that increments monotonically and linearly in time to allow
> synchronization and jitter calculations (see Section 6.4.1)." — §5.1, `rfc3550.txt:768-770`

- Strength: must. Class: wire.
- Check idea: Capture the packets of a source with a constant sampling rate. Observe that the timestamp differences between the packets are proportional to the time between the sampling instants.

### RFC3550-HDR-30

**The resolution of the timestamp clock is fine enough for synchronization and for the measure of packet arrival jitter.**

> "The
> resolution of the clock MUST be sufficient for the desired
> synchronization accuracy and for measuring packet arrival jitter
> (one tick per video frame is typically not sufficient)." — §5.1, `rfc3550.txt:770-773`

- Strength: must. Class: wire.
- Check idea: Send video with one frame in several packets and with a frame rate that is high. Observe that the timestamp clock has a resolution that is finer than one tick per frame.

### RFC3550-HDR-31

**The profile or the payload format specification defines the timestamp clock frequency statically.**

> "The clock
> frequency is dependent on the format of data carried as payload
> and is specified statically in the profile or payload format
> specification that defines the format" — §5.1, `rfc3550.txt:773-776`

- Strength: description. Class: wire.
- Check idea: Send packets of a payload format with a static clock rate. Observe that the timestamp advances at this rate.

### RFC3550-HDR-32

**The clock frequency may be specified dynamically for payload formats that are defined through non-RTP means.**

> "or MAY be specified
> dynamically for payload formats defined through non-RTP means." — §5.1, `rfc3550.txt:776-777`

- Strength: may. Class: wire.
- Check idea: Agree a clock rate for a dynamic payload type by a means outside RTP. Observe that the timestamp advances at the agreed rate.

### RFC3550-HDR-33

**For periodic packets, the sender takes the nominal sampling instant from the sampling clock and not the system clock.**

> "If
> RTP packets are generated periodically, the nominal sampling
> instant as determined from the sampling clock is to be used, not a
> reading of the system clock." — §5.1, `rfc3550.txt:777-780`

- Strength: description. Class: wire.
- Check idea: Delay the read of the system clock for some packets of a periodic source. Observe that the timestamps still advance by the same step for each packet.

### RFC3550-HDR-34

**The initial value of the timestamp is random.**

> "The initial value of the timestamp SHOULD be random, as for the
> sequence number." — §5.1, `rfc3550.txt:795-796`

- Strength: should. Class: wire.
- Check idea: Start a source several times. Observe that the first timestamp differs from run to run.

### RFC3550-HDR-35

**Packets that the sender generates at once have equal timestamps.**

> "Several consecutive RTP packets will have equal
> timestamps if they are (logically) generated at once, e.g., belong
> to the same video frame." — §5.1, `rfc3550.txt:796-798`

- Strength: description. Class: wire.
- Check idea: Send a video frame in several packets. Observe that all packets of the frame have the same timestamp.

### RFC3550-HDR-36

**Consecutive packets may have timestamps that are not monotonic when the sender sends the data out of sampling order.**

> "Consecutive RTP packets MAY contain
> timestamps that are not monotonic if the data is not transmitted
> in the order it was sampled, as in the case of MPEG interpolated
> video frames." — §5.1, `rfc3550.txt:798-801`

- Strength: may. Class: wire.
- Check idea: Send frames in an order that differs from the sampling order. Observe that the timestamp of a packet can be less than the timestamp of the packet before it.

### RFC3550-HDR-37

**The sequence numbers of packets stay monotonic even when the timestamps are not.**

> "(The sequence numbers of the packets as transmitted
> will still be monotonic.)" — §5.1, `rfc3550.txt:801-802`

- Strength: description. Class: wire.
- Check idea: Send frames with non-monotonic timestamps. Observe that the sequence numbers still increase by one for each packet.

### RFC3550-HDR-38

**The RTP timestamp is related to the sampling instant by a pairing with a timestamp of a reference clock.**

> "Instead, for each medium the RTP timestamp is related to the
> sampling instant by pairing it with a timestamp from a reference
> clock (wallclock) that represents the time when the data
> corresponding to the RTP timestamp was sampled." — §5.1, `rfc3550.txt:809-812`

- Strength: description. Class: wire.
- Check idea: Send media with a known sampling time. Observe that the RTP timestamp and the NTP timestamp of the SR for the same source refer to the same sampling instant.

### RFC3550-HDR-39

**All media that are to be synchronized share one reference clock.**

> "The reference
> clock is shared by all media to be synchronized." — §5.1, `rfc3550.txt:812-813`

- Strength: description. Class: wire.
- Check idea: Send audio and video of one participant. Observe that the NTP timestamps in the SR packets of both media come from the same reference clock.

### RFC3550-HDR-40

**The sender transmits the timestamp pairs at a lower rate in RTCP SR packets and not in every data packet.**

> "The
> timestamp pairs are not transmitted in every data packet, but at a
> lower rate in RTCP SR packets as described in Section 6.4." — §5.1, `rfc3550.txt:813-815`

- Strength: description. Class: wire.
- Check idea: Capture the packets of a source. Observe that the data packets carry only the RTP timestamp and that the SR packets carry the pair of NTP timestamp and RTP timestamp.

### RFC3550-HDR-41

**For stored data, the RTP timestamp reflects the presentation time of each unit on a virtual presentation timeline.**

> "Applications transmitting stored data rather than data sampled in
> real time typically use a virtual presentation timeline derived
> from wallclock time to determine when the next frame or other unit
> of each medium in the stored data should be presented.  In this
> case, the RTP timestamp would reflect the presentation time for
> each unit." — §5.1, `rfc3550.txt:823-828`

- Strength: description. Class: wire.
- Check idea: Stream stored media. Observe that the RTP timestamps follow the presentation times of the units on the timeline.

### RFC3550-HDR-42

**For stored data, the RTP timestamp of a unit relates to the wallclock time at which the unit becomes current.**

> "That is, the RTP timestamp for each unit would be
> related to the wallclock time at which the unit becomes current on
> the virtual presentation timeline." — §5.1, `rfc3550.txt:828-830`

- Strength: description. Class: wire.
- Check idea: Stream stored media. Observe that the pair of NTP timestamp and RTP timestamp in the SR relates each unit to the wallclock time when it becomes current.

### RFC3550-HDR-43

**The SSRC field is 32 bits wide.**

> "SSRC: 32 bits" — §5.1, `rfc3550.txt:857`

- Strength: description. Class: encoding.
- Check idea: Capture an RTP packet. Observe that the SSRC is the 32 bits at octets 8 to 11, in network byte order.

### RFC3550-HDR-44

**The SSRC field identifies the synchronization source of the packet.**

> "The SSRC field identifies the synchronization source." — §5.1, `rfc3550.txt:858`

- Strength: description. Class: wire.
- Check idea: Start two sources in one RTP session. Observe that all packets of one source carry one SSRC and that the two sources use different SSRC values.

### RFC3550-HDR-45

**A source chooses its SSRC identifier randomly, so that no two sources in a session have the same SSRC.**

> "This
> identifier SHOULD be chosen randomly, with the intent that no two
> synchronization sources within the same RTP session will have the
> same SSRC identifier." — §5.1, `rfc3550.txt:858-861`

- Strength: should. Class: wire.
- Check idea: Start a source several times. Observe that the SSRC differs from run to run and has no fixed value.

### RFC3550-HDR-46

**Every RTP implementation detects and resolves SSRC collisions.**

> "all RTP implementations must be prepared to detect and
> resolve collisions." — §5.1, `rfc3550.txt:864-865`

- Strength: must. Class: wire.
- Check idea: Make two sources in one session use the same SSRC. Observe that at least one source detects the collision and changes to a new SSRC.

### RFC3550-HDR-47

**A source that changes its source transport address chooses a new SSRC identifier.**

> "If a source changes its source transport
> address, it must also choose a new SSRC identifier to avoid being
> interpreted as a looped source (see Section 8.2)." — §5.1, `rfc3550.txt:868-870`

- Strength: must. Class: wire.
- Check idea: Change the source transport address of a source during a session. Observe that its next packets carry a new SSRC.

### RFC3550-HDR-48

**The CSRC list has 0 to 15 items of 32 bits each.**

> "CSRC list: 0 to 15 items, 32 bits each" — §5.1, `rfc3550.txt:872`

- Strength: description. Class: encoding.
- Check idea: Capture packets with a different CC. Observe that the CSRC list has CC items of four octets each, and at most 15 items.

### RFC3550-HDR-49

**The CSRC list identifies the contributing sources of the payload of the packet.**

> "The CSRC list identifies the contributing sources for the payload
> contained in this packet." — §5.1, `rfc3550.txt:873-874`

- Strength: description. Class: wire.
- Check idea: Feed a mixer with two sources. Observe that the CSRC list of its output packet names the two sources that are mixed in the payload.

### RFC3550-HDR-50

**The CC field gives the number of identifiers in the CSRC list.**

> "The number of identifiers is given by
> the CC field." — §5.1, `rfc3550.txt:874-875`

- Strength: description. Class: wire.
- Check idea: Capture packets of a mixer. Observe that the number of items in the CSRC list equals CC.

### RFC3550-HDR-51

**When more than 15 sources contribute, the CSRC list names only 15 of them.**

> "If there are more than 15 contributing sources,
> only 15 can be identified." — §5.1, `rfc3550.txt:875-876`

- Strength: description. Class: wire.
- Check idea: Feed a mixer with 16 sources at once. Observe that CC is 15 and that the CSRC list holds 15 identifiers.

### RFC3550-HDR-52

**A mixer inserts the SSRC identifiers of the contributing sources into the CSRC list.**

> "CSRC identifiers are inserted by
> mixers (see Section 7.1), using the SSRC identifiers of
> contributing sources." — §5.1, `rfc3550.txt:876-878`

- Strength: description. Class: wire.
- Check idea: Feed a mixer with sources of known SSRC values. Observe that each CSRC value in the output equals the SSRC of a contributing source.

## MUX: Multiplexing RTP sessions

### RFC3550-MUX-1

**The design keeps the number of multiplexing points small.**

> "For efficient protocol processing, the number of multiplexing points
> should be minimized" — §5.2, `rfc3550.txt:885-886`

- Strength: should. Class: wire.
- Check idea: Run a session with several media. Observe that the participants use no multiplexing level other than the destination transport address.

### RFC3550-MUX-2

**The destination transport address, which differs for each RTP session, provides the multiplexing of RTP sessions.**

> "In RTP, multiplexing is provided by the
> destination transport address (network address and port number) which
> is different for each RTP session." — §5.2, `rfc3550.txt:887-889`

- Strength: description. Class: wire.
- Check idea: Run two RTP sessions at one host. Observe that the sessions use different destination transport addresses (network address and port number).

### RFC3550-MUX-3

**A teleconference with separately encoded audio and video carries each medium in its own RTP session with its own destination transport address.**

> "For example, in a teleconference
> composed of audio and video media encoded separately, each medium
> SHOULD be carried in a separate RTP session with its own destination
> transport address." — §5.2, `rfc3550.txt:889-892`

- Strength: should. Class: wire.
- Check idea: Start a teleconference with audio and video. Observe that audio packets and video packets go to different destination transport addresses.

### RFC3550-MUX-4

**The participants do not carry separate audio and video streams in one RTP session and do not separate them by PT or SSRC.**

> "Separate audio and video streams SHOULD NOT be carried in a single
> RTP session and demultiplexed based on the payload type or SSRC
> fields." — §5.2, `rfc3550.txt:903-905`

- Strength: should not. Class: wire.
- Check idea: Start a teleconference with audio and video. Observe that no RTP session carries both media, separated by PT or SSRC.

### RFC3550-MUX-5

**Multiplexing several related sources of the same medium in one RTP session with different SSRC values is the norm for multicast sessions.**

> "On the other hand, multiplexing multiple related sources of the same
> medium in one RTP session using different SSRC values is the norm for
> multicast sessions." — §5.2, `rfc3550.txt:938-940`

- Strength: description. Class: wire.
- Check idea: Start a multicast session with several audio sources. Observe that all sources send to one destination transport address and that each uses its own SSRC.

### RFC3550-MUX-6

**Streams of the same medium may be multiplexed with different SSRC values in other cases where the last two problems do not apply.**

> "It may also be appropriate
> to multiplex streams of the same medium using different SSRC values
> in other scenarios where the last two problems do not apply." — §5.2, `rfc3550.txt:942-944`

- Strength: may. Class: wire.
- Check idea: Start a unicast session with two streams of the same medium with different SSRC values. Observe that the receiver handles both streams in one RTP session.

## PROF: Profile-specific changes and the header extension

### RFC3550-PROF-1

**A profile may tailor the RTP header by modifications or additions, and profile-independent tools still work.**

> "the
> header MAY be tailored through modifications or additions defined in a
> profile specification while still allowing profile-independent
> monitoring and recording tools to function." — §5.3, `rfc3550.txt:964-966`

- Strength: may. Class: wire.
- Check idea: Run a session under a profile that changes the header. Observe that a monitor that reads only the first twelve octets still reads the packets.

### RFC3550-PROF-2

**A profile may redefine the octet that holds the marker bit and the payload type field.**

> "The octet containing
> these fields MAY be redefined by a profile to suit different
> requirements, for example with more or fewer marker bits." — §5.3, `rfc3550.txt:971-973`

- Strength: may. Class: encoding.
- Check idea: Run a session under a profile that gives two marker bits. Observe that the octet has two marker bits and a PT field of six bits.

### RFC3550-PROF-3

**When a profile defines marker bits, one of them is the most significant bit of the octet.**

> "If
> there are any marker bits, one SHOULD be located in the most
> significant bit of the octet since profile-independent monitors
> may be able to observe a correlation between packet loss patterns
> and the marker bit." — §5.3, `rfc3550.txt:973-977`

- Strength: should. Class: encoding.
- Check idea: Run a session under a profile that defines marker bits. Observe that one marker bit is the most significant bit of the octet.

### RFC3550-PROF-4

**Information that a payload format needs goes into the payload section of the packet.**

> "Additional information that is required for a particular payload
> format, such as a video encoding, SHOULD be carried in the payload
> section of the packet." — §5.3, `rfc3550.txt:979-981`

- Strength: should. Class: wire.
- Check idea: Send video with a payload format that needs extra data. Observe that the extra data is in the payload section and not in the header.

### RFC3550-PROF-5

**A profile defines extra fixed fields for functions that do not depend on the payload format, right after the SSRC field.**

> "If a particular class of applications needs additional
> functionality independent of payload format, the profile under
> which those applications operate SHOULD define additional fixed
> fields to follow immediately after the SSRC field of the existing
> fixed header." — §5.3, `rfc3550.txt:985-989`

- Strength: should. Class: encoding.
- Check idea: Run a session under a profile with an extra fixed field. Observe that the field follows the SSRC field at octet 12.

### RFC3550-PROF-6

**A change that all profiles need is made by a new version of RTP.**

> "If it turns out that additional functionality is needed in common
> across all profiles, then a new version of RTP should be defined to
> make a permanent change to the fixed header." — §5.3, `rfc3550.txt:994-996`

- Strength: should. Class: wire.
- Check idea: Look at the packets of a session that uses a header change that all profiles need. Observe that V has a value other than 2.

### RFC3550-PROF-7

**An implementation that is not extended can ignore the header extension.**

> "This
> mechanism is designed so that the header extension may be ignored by
> other interoperating implementations that have not been extended." — §5.3.1, `rfc3550.txt:1003-1005`

- Strength: description. Class: end-to-end.
- Check idea: Send packets with a header extension to a receiver that does not know the extension. Observe that the receiver skips the extension and delivers the payload.

### RFC3550-PROF-8

**Information that a payload format needs does not use the header extension and goes into the payload section.**

> "Additional information required for a particular payload
> format SHOULD NOT use this header extension, but SHOULD be carried in
> the payload section of the packet." — §5.3.1, `rfc3550.txt:1020-1022`

- Strength: should not (the header extension), should (the payload section). Class: wire.
- Check idea: Send media with a payload format that needs extra data. Observe that the sender does not use a header extension for the data and that it puts the data in the payload section.

### RFC3550-PROF-9

**The header extension has a 16-bit field defined by the profile and a 16-bit length field.**

> "|      defined by profile       |           length              |" — §5.3.1, `rfc3550.txt:1027`

- Strength: description. Class: encoding.
- Check idea: Capture a packet with a header extension. Observe that the first two octets are the profile-defined field and the next two octets are the length field.

### RFC3550-PROF-10

**When X is one, the sender appends a variable-length header extension after the CSRC list, if there is one.**

> "If the X bit in the RTP header is one, a variable-length header
> extension MUST be appended to the RTP header, following the CSRC list
> if present." — §5.3.1, `rfc3550.txt:1032-1034`

- Strength: must. Class: wire.
- Check idea: Capture packets with X set and a CC greater than zero. Observe that the header extension starts right after the last CSRC item.

### RFC3550-PROF-11

**The length field of the header extension counts the 32-bit words of the extension, without the four-octet extension header.**

> "The header extension contains a 16-bit length field that
> counts the number of 32-bit words in the extension, excluding the
> four-octet extension header" — §5.3.1, `rfc3550.txt:1034-1036`

- Strength: description. Class: encoding.
- Check idea: Send an extension of three words. Observe that the length field is 3 and that three words follow the four-octet extension header.

### RFC3550-PROF-12

**A length of zero is valid for the header extension.**

> "(therefore zero is a valid length)" — §5.3.1, `rfc3550.txt:1036`

- Strength: description. Class: encoding.
- Check idea: Send a packet with X set and an extension of length zero. Observe that the receiver accepts the packet and that the payload follows the four-octet extension header.

### RFC3550-PROF-13

**An RTP data packet holds at most one header extension.**

> "Only
> a single extension can be appended to the RTP data header." — §5.3.1, `rfc3550.txt:1036-1037`

- Strength: description. Class: wire.
- Check idea: Capture packets that a sender sends with header extensions. Observe that each packet holds one extension and not more.

### RFC3550-PROF-14

**The first 16 bits of the header extension carry an identifier or parameters, in a format that the profile defines.**

> "the first 16 bits of the header extension are left
> open for distinguishing identifiers or parameters.  The format of
> these 16 bits is to be defined by the profile specification under
> which the implementations are operating." — §5.3.1, `rfc3550.txt:1041-1044`

- Strength: description. Class: encoding.
- Check idea: Run two implementations with different extensions under one profile. Observe that the first 16 bits tell the extensions apart as the profile defines.

### RFC3550-PROF-15

**RFC 3550 itself defines no header extension.**

> "This RTP specification
> does not define any header extensions itself." — §5.3.1, `rfc3550.txt:1044-1045`

- Strength: description. Class: wire.
- Check idea: Run a session with no profile that defines an extension. Observe that the packets have X equal to zero.

## RTCPF: The RTCP packet format

### RFC3550-RTCPF-1

**The SR packet carries transmission and reception statistics from a participant that is an active sender.**

> "SR:   Sender report, for transmission and reception statistics from
>          participants that are active senders" — §6.1, `rfc3550.txt:1142-1143`

- Strength: description. Class: wire.
- Check idea: Make a participant send RTP packets and observe its RTCP. Check that it sends an SR packet with its statistics.

### RFC3550-RTCPF-2

**The RR packet carries reception statistics from a participant that is not an active sender, and it extends an SR for more than 31 sources.**

> "RR:   Receiver report, for reception statistics from participants
>          that are not active senders and in combination with SR for
>          active senders reporting on more than 31 sources" — §6.1, `rfc3550.txt:1145-1147`

- Strength: description. Class: wire.
- Check idea: Make a participant receive RTP packets and send none. Check that its report is an RR packet. Make an active sender report on more than 31 sources and check that RR packets follow its SR.

### RFC3550-RTCPF-3

**Each RTCP packet begins with a fixed part that is similar to the header of an RTP data packet.**

> "Each RTCP packet begins with a fixed part similar to that of RTP data
>    packets," — §6.1, `rfc3550.txt:1155-1156`

- Strength: description. Class: encoding.
- Check idea: Capture RTCP packets of each type. Check that each one begins with the fields V, P, a count, PT and length.

### RFC3550-RTCPF-4

**The structured elements of an RTCP packet may have a variable length, but each one ends on a 32-bit boundary.**

> "followed by structured elements that MAY be of variable
>    length according to the packet type but MUST end on a 32-bit
>    boundary." — §6.1, `rfc3550.txt:1156-1158`

- Strength: may (variable length), must (32-bit boundary). Class: encoding.
- Check idea: Capture RTCP packets of each type with items of different lengths. Check that the length of each packet is a multiple of 4 octets.

### RFC3550-RTCPF-5

**A participant concatenates RTCP packets without separators to form a compound RTCP packet, and it sends the compound packet in one packet of the lower layer.**

> "Multiple RTCP packets can be concatenated without any intervening
>    separators to form a compound RTCP packet that is sent in a single
>    packet of the lower layer protocol, for example UDP." — §6.1, `rfc3550.txt:1160-1162`

- Strength: description. Class: wire.
- Check idea: Capture the RTCP traffic of a participant. Check that each UDP packet holds a whole compound RTCP packet and that its RTCP packets follow each other with no gap.

### RFC3550-RTCPF-6

**A compound RTCP packet has no explicit count of its RTCP packets; the length of the lower layer packet gives its end.**

> "There is no
>    explicit count of individual RTCP packets in the compound packet
>    since the lower layer protocols are expected to provide an overall
>    length to determine the end of the compound packet." — §6.1, `rfc3550.txt:1162-1165`

- Strength: description. Class: encoding.
- Check idea: Send a compound RTCP packet to a receiver. Check that the receiver reads all its RTCP packets up to the end of the UDP payload with no count field.

### RFC3550-RTCPF-7

**A receiver processes each RTCP packet of a compound packet on its own, with no rule on the order or the combination of the packets.**

> "Each individual RTCP packet in the compound packet may be processed
>    independently with no requirements upon the order or combination of
>    packets." — §6.1, `rfc3550.txt:1167-1169`

- Strength: may. Class: end-to-end.
- Check idea: Send to a receiver the same RTCP packets in two different orders in two compound packets. Check that the receiver reaches the same state for both.

### RFC3550-RTCPF-8

**Each compound RTCP packet that a participant sends periodically includes a report packet.**

> "Reception statistics (in SR or RR) should be sent as often as
>       bandwidth constraints will allow to maximize the resolution of the
>       statistics, therefore each periodically transmitted compound RTCP
>       packet MUST include a report packet." — §6.1, `rfc3550.txt:1183-1186`

- Strength: must (the report packet), should (the frequency of the statistics). Class: wire.
- Check idea: Capture the periodic compound RTCP packets of a participant. Check that each one holds an SR or an RR packet.

### RFC3550-RTCPF-9

**Each compound RTCP packet includes the SDES CNAME item, except when the compound packet is split for partial encryption.**

> "so each compound RTCP packet MUST also
>       include the SDES CNAME except when the compound RTCP packet is
>       split for partial encryption as described in Section 9.1." — §6.1, `rfc3550.txt:1189-1192`

- Strength: must. Class: wire.
- Check idea: Capture the compound RTCP packets of a participant. Check that each one holds an SDES packet with a CNAME item.

### RFC3550-RTCPF-10

**A participant sends all RTCP packets in a compound packet of at least two RTCP packets.**

> "Thus, all RTCP packets MUST be sent in a compound packet of at least
>    two individual packets, with the following format:" — §6.1, `rfc3550.txt:1200-1201`

- Strength: must. Class: wire.
- Check idea: Capture all RTCP traffic of a participant, also its BYE. Check that no UDP packet holds only one RTCP packet.

### RFC3550-RTCPF-11

**If and only if a compound RTCP packet is encrypted by the method of Section 9.1, a random 32-bit quantity prefixes it.**

> "Encryption prefix:  If and only if the compound packet is to be
>       encrypted according to the method in Section 9.1, it MUST be
>       prefixed by a random 32-bit quantity" — §6.1, `rfc3550.txt:1203-1205`

- Strength: must. Class: wire.
- Check idea: Capture compound RTCP packets with and without encryption. Check that only the encrypted ones begin with a 32-bit prefix.

### RFC3550-RTCPF-12

**The participant draws the encryption prefix again for every compound RTCP packet that it sends.**

> "redrawn for every compound
>       packet transmitted." — §6.1, `rfc3550.txt:1205-1206`

- Strength: must. Class: wire.
- Check idea: Capture many encrypted compound RTCP packets of one participant. Check that the prefix values differ from packet to packet.

### RFC3550-RTCPF-13

**If the encryption needs padding, the participant adds it to the last packet of the compound RTCP packet.**

> "If padding is required for the encryption, it
>       MUST be added to the last packet of the compound packet." — §6.1, `rfc3550.txt:1206-1207`

- Strength: must. Class: encoding.
- Check idea: Capture an encrypted compound RTCP packet that needs padding. Check that the P bit and the padding are in the last RTCP packet only.

### RFC3550-RTCPF-14

**The first RTCP packet of a compound packet is always a report packet, an SR or an RR.**

> "SR or RR:  The first RTCP packet in the compound packet MUST
>       always be a report packet to facilitate header validation as
>       described in Appendix A.2." — §6.1, `rfc3550.txt:1209-1211`

- Strength: must. Class: wire.
- Check idea: Capture all compound RTCP packets of a participant. Check that the PT of the first RTCP packet is 200 or 201.

### RFC3550-RTCPF-15

**If the participant has sent or received no data, the first packet is an empty RR.**

> "This is true even if no data has been
>       sent or received, in which case an empty RR MUST be sent," — §6.1, `rfc3550.txt:1211-1212`

- Strength: must. Class: wire.
- Check idea: Make a participant that has sent and received no RTP packet send RTCP. Check that the first packet is an RR with zero report blocks.

### RFC3550-RTCPF-16

**The first packet is a report packet even when the only other packet of the compound RTCP packet is a BYE.**

> "and even
>       if the only other RTCP packet in the compound packet is a BYE." — §6.1, `rfc3550.txt:1212-1213`

- Strength: must. Class: wire.
- Check idea: Make a participant leave the session. Check that its compound RTCP packet holds an SR or an RR, then the BYE.

### RFC3550-RTCPF-17

**If a participant reports on more than 31 sources, additional RR packets follow the first report packet.**

> "Additional RRs:  If the number of sources for which reception
>       statistics are being reported exceeds 31, the number that will fit
>       into one SR or RR packet, then additional RR packets SHOULD follow
>       the initial report packet." — §6.1, `rfc3550.txt:1215-1218`

- Strength: should. Class: wire.
- Check idea: Make a participant receive from more than 31 sources. Check that RR packets follow the first report packet, with at most 31 report blocks in each packet.

### RFC3550-RTCPF-18

**Each compound RTCP packet includes an SDES packet with a CNAME item, except for a split compound packet.**

> "SDES:  An SDES packet containing a CNAME item MUST be included
>       in each compound RTCP packet, except as noted in Section 9.1." — §6.1, `rfc3550.txt:1220-1221`

- Strength: must. Class: wire.
- Check idea: Capture the compound RTCP packets of a participant. Check that each one holds an SDES packet that has a CNAME item.

### RFC3550-RTCPF-19

**An application may add other SDES items to the SDES packet, within the bandwidth constraints.**

> "Other source description items MAY optionally be included if
>       required by a particular application, subject to bandwidth
>       constraints (see Section 6.3.9)." — §6.1, `rfc3550.txt:1222-1224`

- Strength: may. Class: wire.
- Check idea: Configure a participant to send items such as NAME or EMAIL. Check that they appear in an SDES packet with the CNAME and that the RTCP bandwidth stays in limits.

### RFC3550-RTCPF-20

**BYE, APP and later packet types may follow the SDES packet in any order.**

> "BYE or APP:  Other RTCP packet types, including those yet to be
>       defined, MAY follow in any order," — §6.1, `rfc3550.txt:1226-1227`

- Strength: may. Class: wire.
- Check idea: Send a receiver compound RTCP packets with APP packets before and after other packets. Check that the receiver accepts them.

### RFC3550-RTCPF-21

**A BYE packet is the last packet that a participant sends with a given SSRC or CSRC.**

> "except that BYE SHOULD be the
>       last packet sent with a given SSRC/CSRC." — §6.1, `rfc3550.txt:1227-1228`

- Strength: should. Class: wire.
- Check idea: Capture a compound RTCP packet that holds a BYE. Check that no packet for the same SSRC follows the BYE.

### RFC3550-RTCPF-22

**A compound RTCP packet may hold more than one packet of the same type.**

> "Packet types MAY appear
>       more than once." — §6.1, `rfc3550.txt:1228-1229`

- Strength: may. Class: wire.
- Check idea: Send a receiver a compound RTCP packet with two APP packets. Check that the receiver accepts both packets.

### RFC3550-RTCPF-23

**A participant sends only one compound RTCP packet per report interval, except for a compound packet that is split for partial encryption.**

> "An individual RTP participant SHOULD send only one compound RTCP
>    packet per report interval in order for the RTCP bandwidth per
>    participant to be estimated correctly (see Section 6.2), except when
>    the compound RTCP packet is split for partial encryption as described
>    in Section 9.1." — §6.1, `rfc3550.txt:1239-1243`

- Strength: should. Class: wire.
- Check idea: Capture the RTCP traffic of one participant over many report intervals. Check that it sends one compound RTCP packet per interval.

### RFC3550-RTCPF-24

**If all RR packets do not fit in one MTU, the participant includes only the subset that fits.**

> "If there are too many sources to fit all the
>    necessary RR packets into one compound RTCP packet without exceeding
>    the maximum transmission unit (MTU) of the network path, then only
>    the subset that will fit into one MTU SHOULD be included in each
>    interval." — §6.1, `rfc3550.txt:1243-1247`

- Strength: should. Class: wire.
- Check idea: Make a participant receive from so many sources that the RR packets exceed one MTU. Check that each compound RTCP packet is not larger than the MTU.

### RFC3550-RTCPF-25

**The participant selects the subsets of reported sources round-robin across intervals, so that all sources are reported.**

> "The subsets SHOULD be selected round-robin across multiple
>    intervals so that all sources are reported." — §6.1, `rfc3550.txt:1247-1248`

- Strength: should. Class: wire.
- Check idea: Use the setup of the previous check and capture many intervals. Check that every source appears in a report block over the intervals.

### RFC3550-RTCPF-26

**Translators and mixers combine the RTCP packets of the sources they forward into one compound packet when feasible.**

> "It is RECOMMENDED that translators and mixers combine individual RTCP
>    packets from the multiple sources they are forwarding into one
>    compound packet whenever feasible in order to amortize the packet
>    overhead (see Section 7)." — §6.1, `rfc3550.txt:1250-1253`

- Strength: should. Class: wire.
- Check idea: Send RTCP from several sources through a mixer. Check that the mixer sends their RTCP packets in one compound packet.

### RFC3550-RTCPF-27

**If a compound RTCP packet would exceed the MTU, the sender segments it into shorter compound packets.**

> "If the overall length of
>    a compound packet would exceed the MTU of the network path, it SHOULD
>    be segmented into multiple shorter compound packets to be transmitted
>    in separate packets of the underlying protocol." — §6.1, `rfc3550.txt:1254-1257`

- Strength: should. Class: wire.
- Check idea: Make a mixer combine RTCP packets that exceed the MTU. Check that it sends several compound packets, each one in its own UDP packet.

### RFC3550-RTCPF-28

**Each segmented compound RTCP packet begins with an SR or an RR packet.**

> "Note that each of the compound
>    packets MUST begin with an SR or RR packet." — §6.1, `rfc3550.txt:1259-1260`

- Strength: must. Class: wire.
- Check idea: Use the setup of the previous check. Check that the first RTCP packet of each segmented compound packet has PT 200 or 201.

### RFC3550-RTCPF-29

**An implementation ignores incoming RTCP packets of unknown types.**

> "An implementation SHOULD ignore incoming RTCP packets with types
>    unknown to it." — §6.1, `rfc3550.txt:1262-1263`

- Strength: should. Class: error-signal.
- Check idea: Send a receiver a compound RTCP packet that has a packet of an unknown type. Check that the receiver ignores that packet and processes the other packets.

## BYE: The BYE packet

### RFC3550-BYE-1

**The BYE packet indicates that one or more sources are no longer active.**

> "The BYE packet indicates that one or more sources are no longer
>    active." — §6.6, `rfc3550.txt:2837-2838`

- Strength: description. Class: end-to-end.
- Check idea: Send a receiver a BYE packet for a source. Check that the receiver treats the source as no longer active.

### RFC3550-BYE-2

**The fields V, P and length of a BYE packet are the same as those of an SR packet.**

> "version (V), padding (P), length:
>       As described for the SR packet (see Section 6.4.1)." — §6.6, `rfc3550.txt:2840-2841`

- Strength: description. Class: encoding.
- Check idea: Capture a BYE packet. Check that V is 2, that P follows the rule of the SR packet, and that length counts 32-bit words minus one.

### RFC3550-BYE-3

**The packet type PT of a BYE packet is 8 bits wide and has the value 203.**

> "packet type (PT): 8 bits
>       Contains the constant 203 to identify this as an RTCP BYE packet." — §6.6, `rfc3550.txt:2843-2844`

- Strength: description. Class: encoding.
- Check idea: Capture a BYE packet. Check that its second octet is 203.

### RFC3550-BYE-4

**The source count SC of a BYE packet is 5 bits wide and holds the number of SSRC or CSRC identifiers in the packet.**

> "source count (SC): 5 bits
>       The number of SSRC/CSRC identifiers included in this BYE packet." — §6.6, `rfc3550.txt:2846-2847`

- Strength: description. Class: encoding.
- Check idea: Capture BYE packets with one and with several identifiers. Check that SC equals the number of 32-bit identifiers that follow the header.

### RFC3550-BYE-5

**A count value of zero in a BYE packet is valid.**

> "A count value of zero is valid, but useless." — §6.6, `rfc3550.txt:2848`

- Strength: description. Class: error-signal.
- Check idea: Send a receiver a BYE packet with SC set to 0. Check that the receiver accepts it and removes no source.

### RFC3550-BYE-6

**A mixer that receives a BYE packet forwards it with the SSRC or CSRC identifiers unchanged.**

> "If a BYE packet is received by a mixer, the mixer SHOULD forward the
>    BYE packet with the SSRC/CSRC identifier(s) unchanged." — §6.6, `rfc3550.txt:2863-2864`

- Strength: should. Class: wire.
- Check idea: Send a BYE packet to a mixer. Check that the mixer sends a BYE packet with the same identifiers on its other side.

### RFC3550-BYE-7

**A mixer that shuts down sends a BYE packet that lists all contributing sources it handles and its own SSRC.**

> "If a mixer
>    shuts down, it SHOULD send a BYE packet listing all contributing
>    sources it handles, as well as its own SSRC identifier." — §6.6, `rfc3550.txt:2864-2866`

- Strength: should. Class: wire.
- Check idea: Shut down a mixer that serves several sources. Check that its BYE packet lists each contributing source and the SSRC of the mixer.

### RFC3550-BYE-8

**A BYE packet may end with an 8-bit octet count followed by that many octets of text that give the reason for leaving.**

> "Optionally,
>    the BYE packet MAY include an 8-bit octet count followed by that many
>    octets of text indicating the reason for leaving, e.g., "camera
>    malfunction" or "RTP loop detected"." — §6.6, `rfc3550.txt:2866-2869`

- Strength: may. Class: encoding.
- Check idea: Capture a BYE packet that has a reason. Check that an 8-bit count follows the identifiers and that the text has that many octets.

### RFC3550-BYE-9

**The reason string of a BYE packet has the same encoding as an SDES item text.**

> "The string has the same
>    encoding as that described for SDES." — §6.6, `rfc3550.txt:2869-2870`

- Strength: description. Class: encoding.
- Check idea: Capture a BYE packet with a reason that has non-ASCII characters. Check that the text is valid UTF-8.

### RFC3550-BYE-10

**If the reason string fills the packet to the next 32-bit boundary, the string has no null terminator.**

> "If the string fills the packet
>    to the next 32-bit boundary, the string is not null terminated." — §6.6, `rfc3550.txt:2870-2871`

- Strength: description. Class: encoding.
- Check idea: Capture a BYE packet whose count and reason fill the packet to a 32-bit boundary. Check that no null octet follows the text.

### RFC3550-BYE-11

**If the reason string does not fill the packet to a 32-bit boundary, the sender pads the BYE packet with null octets to that boundary.**

> "If
>    not, the BYE packet MUST be padded with null octets to the next 32-
>    bit boundary." — §6.6, `rfc3550.txt:2871-2873`

- Strength: must. Class: encoding.
- Check idea: Capture a BYE packet whose count and reason do not fill a 32-bit boundary. Check that null octets complete the last word.

### RFC3550-BYE-12

**The null padding of the reason string is separate from the padding that the P bit of the RTCP header shows.**

> "This padding is separate from that indicated by the P
>    bit in the RTCP header." — §6.6, `rfc3550.txt:2873-2874`

- Strength: description. Class: encoding.
- Check idea: Capture a BYE packet with a reason that needs null padding. Check that the P bit is 0 and the length covers the null octets.

## REP: Sender and receiver reports, the introduction of §6.4

### RFC3550-REP-1

**An RTP receiver reports reception quality in an RTCP report packet that takes the form of an SR or an RR.**

> "RTP receivers provide reception quality feedback using RTCP report
> packets which may take one of two forms depending upon whether or not
> the receiver is also a sender." — §6.4, `rfc3550.txt:1927-1929`

- Strength: description. Class: wire.
- Check idea: Make a receiver that does not send data. Observe that it sends RR packets. Make a receiver that also sends data. Observe that it sends SR packets.

### RFC3550-REP-2

**The SR and the RR differ only in the packet type code and in the 20-byte sender information section of the SR.**

> "The only difference between the
> sender report (SR) and receiver report (RR) forms, besides the packet
> type code, is that the sender report includes a 20-byte sender
> information section for use by active senders." — §6.4, `rfc3550.txt:1929-1932`

- Strength: description. Class: encoding.
- Check idea: Capture an SR and an RR from the same participant. Observe that they have the same layout, except for the packet type and the 20-byte sender information section.

### RFC3550-REP-3

**The participant sends an SR if it sent data packets since its last report or the report before, and an RR otherwise.**

> "The SR is issued if a
> site has sent any data packets during the interval since issuing the
> last report or the previous one, otherwise the RR is issued." — §6.4, `rfc3550.txt:1932-1934`

- Strength: description. Class: wire.
- Check idea: Make a participant send data packets in one report interval. Observe an SR at the end of the interval. Make it send no data in the next intervals. Observe an RR.

### RFC3550-REP-4

**An SR or RR holds zero or more report blocks, one for each source from which the receiver received RTP data packets since the last report.**

> "Both the SR and RR forms include zero or more reception report
> blocks, one for each of the synchronization sources from which this
> receiver has received RTP data packets since the last report." — §6.4, `rfc3550.txt:1936-1938`

- Strength: description. Class: wire.
- Check idea: Make a receiver get RTP data packets from three sources in one interval. Observe that its next report holds three report blocks, one for each SSRC. Observe that a source silent in the interval has no block.

### RFC3550-REP-5

**The participant issues no report block for a contributing source that appears only in a CSRC list.**

> "Reports are not issued for contributing sources listed in the CSRC
> list." — §6.4, `rfc3550.txt:1939-1940`

- Strength: description. Class: wire.
- Check idea: Make a mixer send RTP packets that list a CSRC. Observe that the receiver sends no report block for that CSRC identifier.

### RFC3550-REP-6

**Each report block gives statistics about the data received from the one source that the block names.**

> "Each reception report block provides statistics about the data
> received from the particular source indicated in that block." — §6.4, `rfc3550.txt:1940-1941`

- Strength: description. Class: wire.
- Check idea: Make a receiver get packets from two sources with different loss. Observe that each report block shows the loss of its own source.

### RFC3550-REP-7

**The participant stacks additional RR packets after the first SR or RR when more than 31 sources need report blocks.**

> "Since a
> maximum of 31 reception report blocks will fit in an SR or RR packet,
> additional RR packets SHOULD be stacked after the initial SR or RR
> packet as needed to contain the reception reports for all sources
> heard during the interval since the last report." — §6.4, `rfc3550.txt:1941-1945`

- Strength: should. Class: wire.
- Check idea: Make a receiver hear 40 sources in one interval. Observe that its compound RTCP packet holds an SR or RR with 31 blocks, followed by an RR with the other blocks.

### RFC3550-REP-8

**When all RR packets do not fit in one MTU, the participant includes only the subset that fits in each interval.**

> "If there are too
> many sources to fit all the necessary RR packets into one compound
> RTCP packet without exceeding the MTU of the network path, then only
> the subset that will fit into one MTU SHOULD be included in each
> interval." — §6.4, `rfc3550.txt:1945-1949`

- Strength: should. Class: wire.
- Check idea: Make a receiver hear so many sources that the reports exceed the MTU. Observe that each compound RTCP packet is not larger than the MTU.

### RFC3550-REP-9

**The participant selects the subsets of sources round-robin across intervals so that all sources get reported.**

> "The subsets SHOULD be selected round-robin across multiple
> intervals so that all sources are reported." — §6.4, `rfc3550.txt:1949-1950`

- Strength: should. Class: wire.
- Check idea: Make a receiver hear more sources than fit in one MTU. Collect its reports over several intervals. Observe that every heard source appears in a report block.

## SR: The SR packet

### RFC3550-SR-1

**An SR packet has three sections, and a fourth profile-specific extension section is possible.**

> "The sender report packet consists of three sections, possibly
> followed by a fourth profile-specific extension section if defined." — §6.4.1, `rfc3550.txt:2005-2006`

- Strength: description. Class: encoding.
- Check idea: Capture an SR. Observe the header, the sender information and the report blocks in this order. Observe extra octets after the blocks only if the profile defines them.

### RFC3550-SR-2

**The header of an SR packet is 8 octets long.**

> "The first section, the header, is 8 octets long." — §6.4.1, `rfc3550.txt:2007-2008`

- Strength: description. Class: encoding.
- Check idea: Capture an SR. Observe that the header, up to and including the SSRC of the sender, is 8 octets.

### RFC3550-SR-3

**The version field V of an SR packet is 2 bits wide and has the value 2.**

> "version (V): 2 bits
>    Identifies the version of RTP, which is the same in RTCP packets
>    as in RTP data packets.  The version defined by this specification
>    is two (2)." — §6.4.1, `rfc3550.txt:2010-2013`

- Strength: description. Class: wire.
- Check idea: Capture an SR. Observe that the first two bits are 2, the same value as the V field of the RTP data packets of the session.

### RFC3550-SR-4

**The padding bit P of an SR packet is 1 bit wide; when it is set, padding octets follow the control information and the last octet counts them.**

> "padding (P): 1 bit
>    If the padding bit is set, this individual RTCP packet contains
>    some additional padding octets at the end which are not part of
>    the control information but are included in the length field.  The
>    last octet of the padding is a count of how many padding octets
>    should be ignored, including itself (it will be a multiple of
>    four)." — §6.4.1, `rfc3550.txt:2023-2029`

- Strength: description. Class: encoding.
- Check idea: Make a participant send an RTCP packet with padding. Observe that the P bit is 1, that the length field covers the padding, and that the last octet holds the padding count, a multiple of four.

### RFC3550-SR-5

**The participant adds padding only to the last individual packet of a compound RTCP packet.**

> "Thus, padding
> MUST only be added to the last individual packet" — §6.4.1, `rfc3550.txt:2032-2033`

- Strength: must. Class: wire.
- Check idea: Make a participant send a compound RTCP packet with encryption padding. Observe that only the last individual packet carries padding octets.

### RFC3550-SR-6

**The participant sets the padding bit only on the last individual packet when it adds padding.**

> "and if padding
> is added to that packet, the padding bit MUST be set only on that
> packet." — §6.4.1, `rfc3550.txt:2033-2035`

- Strength: must. Class: wire.
- Check idea: Make a participant send a compound RTCP packet with padding. Observe that the P bit is 1 in the last individual packet and 0 in all the others.

### RFC3550-SR-7

**The reception report count RC of an SR packet is 5 bits wide and holds the number of report blocks.**

> "reception report count (RC): 5 bits
>    The number of reception report blocks contained in this packet." — §6.4.1, `rfc3550.txt:2040-2041`

- Strength: description. Class: encoding.
- Check idea: Capture SR packets with different numbers of report blocks. Observe that the RC field equals the number of blocks in each packet.

### RFC3550-SR-8

**An RC value of zero is valid.**

> "A
>    value of zero is valid." — §6.4.1, `rfc3550.txt:2041-2042`

- Strength: description. Class: error-signal.
- Check idea: Send to a participant an SR with RC equal to 0 and no report block. Observe that the participant accepts the packet and processes its sender information.

### RFC3550-SR-9

**The packet type field PT of an SR packet is 8 bits wide and has the value 200.**

> "packet type (PT): 8 bits
>    Contains the constant 200 to identify this as an RTCP SR packet." — §6.4.1, `rfc3550.txt:2044-2045`

- Strength: description. Class: wire.
- Check idea: Capture an SR. Observe that the second octet is 200.

### RFC3550-SR-10

**The length field of an SR packet is 16 bits wide; it counts the 32-bit words of the packet minus one, with the header and the padding.**

> "length: 16 bits
>    The length of this RTCP packet in 32-bit words minus one,
>    including the header and any padding." — §6.4.1, `rfc3550.txt:2047-2049`

- Strength: description. Class: encoding.
- Check idea: Capture SR packets of different sizes, with and without padding. Observe that length plus one, times four, equals the size of the packet in octets.

### RFC3550-SR-11

**The SSRC field of an SR packet is 32 bits wide and holds the SSRC of the originator of the packet.**

> "SSRC: 32 bits
>    The synchronization source identifier for the originator of this
>    SR packet." — §6.4.1, `rfc3550.txt:2054-2056`

- Strength: description. Class: wire.
- Check idea: Capture an SR from a sender. Observe that the SSRC field equals the SSRC in the RTP data packets of that sender.

### RFC3550-SR-12

**The sender information section is 20 octets long and is present in every SR packet.**

> "The second section, the sender information, is 20 octets long and is
> present in every sender report packet." — §6.4.1, `rfc3550.txt:2058-2059`

- Strength: description. Class: encoding.
- Check idea: Capture SR packets with RC equal to 0 and with RC greater than 0. Observe 20 octets of sender information after the SSRC in each.

### RFC3550-SR-13

**The NTP timestamp field is 64 bits wide and holds the wallclock time at which the sender sent the report.**

> "NTP timestamp: 64 bits
>    Indicates the wallclock time (see Section 4) when this report was
>    sent" — §6.4.1, `rfc3550.txt:2063-2065`

- Strength: description. Class: wire.
- Check idea: Capture an SR and note its arrival time on a clock close to the wallclock of the sender. Observe that the NTP timestamp equals the send time within the clock error.

### RFC3550-SR-14

**A receiver expects that the accuracy of the NTP timestamp is much lower than its resolution.**

> "Receivers should
> expect that the measurement accuracy of the timestamp may be
> limited to far less than the resolution of the NTP timestamp." — §6.4.1, `rfc3550.txt:2067-2069`

- Strength: should. Class: internal.
- Check idea: Send to a receiver an SR whose NTP timestamp has a small error. Observe that the receiver does not treat the error as a fault of the packet.

### RFC3550-SR-15

**The sender does not state the measurement uncertainty of the NTP timestamp.**

> "The
>       measurement uncertainty of the timestamp is not indicated as it" — §6.4.1, `rfc3550.txt:2069-2071`
> and "may not be known." — §6.4.1, `rfc3550.txt:2079`

- Strength: description. Class: encoding.
- Check idea: Capture an SR. Observe that it has no field for the uncertainty of the NTP timestamp.

### RFC3550-SR-16

**A sender without wallclock time may use a system clock such as uptime to compute relative NTP timestamps.**

> "On a system that has no notion of wallclock
> time but does have some system-specific clock such as "system
> uptime", a sender MAY use that clock as a reference to calculate
> relative NTP timestamps." — §6.4.1, `rfc3550.txt:2077-2082`

- Strength: may. Class: wire.
- Check idea: Run a sender with no wallclock time. Observe that the NTP timestamps of its SR packets grow in step with real time from a relative origin.

### RFC3550-SR-17

**Implementations that produce streams of one session use the same commonly used clock for the NTP timestamp.**

> "It is important to choose a commonly
> used clock so that if separate implementations are used to produce
> the individual streams of a multimedia session, all
> implementations will use the same clock." — §6.4.1, `rfc3550.txt:2082-2085`

- Strength: description. Class: wire.
- Check idea: Capture SR packets of two streams of one session from different implementations. Observe that their NTP timestamps use the same clock and are comparable.

### RFC3550-SR-18

**A sender without a notion of wallclock or elapsed time may set the NTP timestamp to zero.**

> "A sender that
> has no notion of wallclock or elapsed time MAY set the NTP
> timestamp to zero." — §6.4.1, `rfc3550.txt:2088-2090`

- Strength: may. Class: wire.
- Check idea: Run a sender with no clock. Observe that the NTP timestamp of its SR packets is zero. Observe that a receiver accepts these packets.

### RFC3550-SR-19

**The RTP timestamp field is 32 bits wide and has the same time as the NTP timestamp, in the units and with the random offset of the RTP data timestamps.**

> "RTP timestamp: 32 bits
>    Corresponds to the same time as the NTP timestamp (above), but in
>    the same units and with the same random offset as the RTP
>    timestamps in data packets." — §6.4.1, `rfc3550.txt:2092-2095`

- Strength: description. Class: wire.
- Check idea: Capture the RTP data packets and an SR of one source. Observe that the RTP timestamp of the SR lies on the timestamp line of the data packets at the time of its NTP timestamp.

### RFC3550-SR-20

**A receiver may use the correspondence of the NTP and RTP timestamps for synchronization and to estimate the nominal RTP clock frequency.**

> "This correspondence may be used for
> intra- and inter-media synchronization for sources whose NTP
> timestamps are synchronized, and may be used by media-independent
> receivers to estimate the nominal RTP clock frequency." — §6.4.1, `rfc3550.txt:2095-2098`

- Strength: may. Class: end-to-end.
- Check idea: Send two SR packets of one source to a receiver. Observe that the receiver derives the nominal clock rate from the change of the NTP and RTP timestamps.

### RFC3550-SR-21

**The sender calculates the RTP timestamp of an SR from the NTP timestamp, not by copying a data packet timestamp.**

> "Rather, it MUST be
> calculated from the corresponding NTP timestamp using the
> relationship between the RTP timestamp counter and real time as
> maintained by periodically checking the wallclock time at a
> sampling instant." — §6.4.1, `rfc3550.txt:2100-2104`

- Strength: must. Class: wire.
- Check idea: Capture an SR between two data packets. Observe that its RTP timestamp equals the value from the timestamp line of the data packets at the NTP time of the SR.

### RFC3550-SR-22

**The sender's packet count field is 32 bits wide and counts the RTP data packets sent since the start of transmission.**

> "sender's packet count: 32 bits
>    The total number of RTP data packets transmitted by the sender
>    since starting transmission up until the time this SR packet was
>    generated." — §6.4.1, `rfc3550.txt:2106-2109`

- Strength: description. Class: wire.
- Check idea: Make a sender send a known number of RTP data packets. Observe that the packet count of the next SR equals that number.

### RFC3550-SR-23

**The sender resets the sender's packet count when it changes its SSRC.**

> "The count SHOULD be reset if the sender changes its
> SSRC identifier." — §6.4.1, `rfc3550.txt:2109-2110`

- Strength: should. Class: wire.
- Check idea: Force an SSRC change in a sender, for example after a collision. Observe that the packet count of the next SR starts again from the packets sent with the new SSRC.

### RFC3550-SR-24

**The sender's octet count field is 32 bits wide and counts the payload octets sent in RTP data packets since the start of transmission.**

> "sender's octet count: 32 bits
>    The total number of payload octets (i.e., not including header or
>    padding) transmitted in RTP data packets by the sender since
>    starting transmission up until the time this SR packet was
>    generated." — §6.4.1, `rfc3550.txt:2112-2116`

- Strength: description. Class: wire.
- Check idea: Make a sender send packets with known payload sizes, with header and padding. Observe that the octet count of the next SR equals the sum of the payload octets only.

### RFC3550-SR-25

**The sender resets the sender's octet count when it changes its SSRC.**

> "The count SHOULD be reset if the sender changes its
> SSRC identifier." — §6.4.1, `rfc3550.txt:2116-2117`

- Strength: should. Class: wire.
- Check idea: Force an SSRC change in a sender. Observe that the octet count of the next SR starts again from the payload octets sent with the new SSRC.

### RFC3550-SR-26

**The third section of an SR holds zero or more report blocks for the sources that the sender heard since the last report.**

> "The third section contains zero or more reception report blocks
> depending on the number of other sources heard by this sender since
> the last report." — §6.4.1, `rfc3550.txt:2120-2122`

- Strength: description. Class: wire.
- Check idea: Make a sender hear no other source, then two sources. Observe that its SR holds zero blocks, then two blocks.

### RFC3550-SR-27

**Each report block gives statistics on the RTP packets of a single synchronization source.**

> "Each reception report block conveys statistics on
> the reception of RTP packets from a single synchronization source." — §6.4.1, `rfc3550.txt:2122-2123`

- Strength: description. Class: wire.
- Check idea: Capture an SR with two report blocks. Observe that each block has a different SSRC_n and statistics for that source only.

### RFC3550-SR-28

**The receiver does not carry statistics over when a source changes its SSRC because of a collision.**

> "Receivers SHOULD NOT carry over statistics when a source changes its
> SSRC identifier due to a collision." — §6.4.1, `rfc3550.txt:2124-2125`

- Strength: should not. Class: internal.
- Check idea: Make a source change its SSRC after a collision. Observe that the report block for the new SSRC starts with new counts, and does not continue the counts of the old SSRC.

### RFC3550-SR-29

**The SSRC_n field of a report block is 32 bits wide and holds the SSRC of the source that the block describes.**

> "SSRC_n (source identifier): 32 bits
>    The SSRC identifier of the source to which the information in this
>    reception report block pertains." — §6.4.1, `rfc3550.txt:2135-2137`

- Strength: description. Class: wire.
- Check idea: Make a receiver get packets from a source with a known SSRC. Observe that the report block about it holds that SSRC in SSRC_n.

### RFC3550-SR-30

**The fraction lost field is 8 bits wide and gives the fraction of packets lost since the previous report as a fixed point number with the binary point at the left edge.**

> "fraction lost: 8 bits
>    The fraction of RTP data packets from source SSRC_n lost since the
>    previous SR or RR packet was sent, expressed as a fixed point
>    number with the binary point at the left edge of the field." — §6.4.1, `rfc3550.txt:2139-2142`

- Strength: description. Class: encoding.
- Check idea: Drop one in four packets of a source for one interval. Observe that the fraction lost field of the next report is 64.

### RFC3550-SR-31

**The fraction lost is the integer part of 256 times the number of packets lost divided by the number of packets expected.**

> "(That
>      is equivalent to taking the integer part after multiplying the
>      loss fraction by 256.)  This fraction is defined to be the number
>      of packets lost divided by the number of packets expected, as
>      defined in the next paragraph." — §6.4.1, `rfc3550.txt:2142-2146`

- Strength: description. Class: internal.
- Check idea: Make a source send 100 packets in an interval and drop 10 of them. Observe that the fraction lost field is 25, which is the integer part of 256 times 10/100.

### RFC3550-SR-32

**The receiver sets the fraction lost to zero when the loss is negative because of duplicates.**

> "If the loss is negative due to duplicates, the
> fraction lost is set to zero." — §6.4.1, `rfc3550.txt:2147-2148`

- Strength: description. Class: wire.
- Check idea: Send duplicate packets so that more packets arrive than expected in an interval. Observe that the fraction lost field is 0.

### RFC3550-SR-33

**The receiver issues no report block for a source when all packets of that source were lost in the interval.**

> "that there will be no reception report block issued for a source
>      if all packets from that source sent during the last reporting
>      interval have been lost." — §6.4.1, `rfc3550.txt:2150-2152`

- Strength: description. Class: wire.
- Check idea: Send packets from a source and drop all of them in one interval. Observe that the report of the receiver has no block for that source.

### RFC3550-SR-34

**The cumulative number of packets lost field is 24 bits wide and counts the packets lost from the source since the start of reception.**

> "cumulative number of packets lost: 24 bits
>    The total number of RTP data packets from source SSRC_n that have
>    been lost since the beginning of reception." — §6.4.1, `rfc3550.txt:2154-2156`

- Strength: description. Class: encoding.
- Check idea: Drop a known number of packets of a source over several intervals. Observe that the field in the last report equals the total number dropped.

### RFC3550-SR-35

**The cumulative number of packets lost is the number of packets expected less the number of packets received, with late and duplicate packets counted as received.**

> "This number is
>      defined to be the number of packets expected less the number of
>      packets actually received, where the number of packets received
>      includes any which are late or duplicates." — §6.4.1, `rfc3550.txt:2156-2159`

- Strength: description. Class: internal.
- Check idea: Send packets with a gap, then send a duplicate and a late packet. Observe that the cumulative number lost equals expected minus all packets received, late and duplicate included.

### RFC3550-SR-36

**A late packet does not count as lost, and the cumulative number lost is negative when duplicates arrive.**

> "Thus, packets that
>      arrive late are not counted as lost, and the loss may be negative
>      if there are duplicates." — §6.4.1, `rfc3550.txt:2159-2161`

- Strength: description. Class: wire.
- Check idea: Send a packet late, after its successors. Observe that the cumulative number lost returns to zero. Send duplicates. Observe a negative value in the 24-bit field.

### RFC3550-SR-37

**The number of packets expected is the extended last sequence number received less the initial sequence number received.**

> "The number of packets expected is
>      defined to be the extended last sequence number received, as
>      defined next, less the initial sequence number received." — §6.4.1, `rfc3550.txt:2161-2163`

- Strength: description. Class: internal.
- Check idea: Send packets from sequence number 1000 to 1099 with no loss. Observe that the cumulative number lost is zero, as 100 packets are expected.

### RFC3550-SR-38

**The extended highest sequence number received field is 32 bits wide; the low 16 bits hold the highest sequence number and the high 16 bits count the cycles.**

> "extended highest sequence number received: 32 bits
>    The low 16 bits contain the highest sequence number received in an
>    RTP data packet from source SSRC_n, and the most significant 16
>    bits extend that sequence number with the corresponding count of
>    sequence number cycles, which may be maintained according to the
>    algorithm in Appendix A.1." — §6.4.1, `rfc3550.txt:2166-2171`

- Strength: description. Class: encoding.
- Check idea: Send packets whose sequence number wraps from 65535 to 0. Observe that the low 16 bits follow the sequence number and the high 16 bits rise by one at the wrap.

### RFC3550-SR-39

**The interarrival jitter field is 32 bits wide and gives an estimate of the variance of the packet interarrival time in timestamp units, as an unsigned integer.**

> "interarrival jitter: 32 bits
>    An estimate of the statistical variance of the RTP data packet
>    interarrival time, measured in timestamp units and expressed as an
>    unsigned integer." — §6.4.1, `rfc3550.txt:2175-2178`

- Strength: description. Class: encoding.
- Check idea: Send packets with a known delay variation. Observe that the jitter field holds an unsigned integer in the units of the RTP timestamp clock.

### RFC3550-SR-40

**The interarrival jitter J is the mean deviation (smoothed absolute value) of the difference D in packet spacing at the receiver compared with the sender.**

> "The interarrival jitter J is defined to be the
>      mean deviation (smoothed absolute value) of the difference D in
>      packet spacing at the receiver compared to the sender for a pair
>      of packets." — §6.4.1, `rfc3550.txt:2178-2181`

- Strength: description. Class: internal.
- Check idea: Send packets at a constant spacing and observe a jitter of zero. Add a delay to some packets and observe a jitter above zero.

### RFC3550-SR-41

**The difference D of two packets equals the difference of their relative transit times.**

> "this is equivalent to
>      the difference in the "relative transit time" for the two packets;" — §6.4.1, `rfc3550.txt:2181-2183`
> and "the relative transit time is the difference between a packet's RTP
>      timestamp and the receiver's clock at the time of arrival,
>      measured in the same units." — §6.4.1, `rfc3550.txt:2191-2193`

- Strength: description. Class: internal.
- Check idea: Send two packets with a known timestamp difference and a known arrival time difference. Observe a jitter step that matches the difference of the two relative transit times.

### RFC3550-SR-42

**D(i,j) is the difference of the arrival times less the difference of the RTP timestamps of packets i and j, in RTP timestamp units.**

> "If Si is the RTP timestamp from packet i, and Ri is the time of
>      arrival in RTP timestamp units for packet i, then for two packets
>      i and j, D may be expressed as" — §6.4.1, `rfc3550.txt:2195-2197`
> and "D(i,j) = (Rj - Ri) - (Sj - Si) = (Rj - Sj) - (Ri - Si)" — §6.4.1, `rfc3550.txt:2199`

- Strength: description. Class: internal.
- Check idea: Send packets with RTP timestamps 0 and 160 that arrive 20 ms apart, at a clock rate of 8000 Hz. Observe a D of 0 and no change of the jitter.

### RFC3550-SR-43

**The receiver calculates the jitter continuously for each data packet from the source with J(i) = J(i-1) + (|D(i-1,i)| - J(i-1))/16, in order of arrival.**

> "The interarrival jitter SHOULD be calculated continuously as each
>      data packet i is received from source SSRC_n, using this
>      difference D for that packet and the previous packet i-1 in order
>      of arrival (not necessarily in sequence), according to the formula" — §6.4.1, `rfc3550.txt:2201-2204`
> and "J(i) = J(i-1) + (|D(i-1,i)| - J(i-1))/16" — §6.4.1, `rfc3550.txt:2206`

- Strength: should. Class: internal.
- Check idea: Send packets with a known sequence of D values, also with reordered packets. Observe that each report holds the value of the formula with gain 1/16 applied in arrival order.

### RFC3550-SR-44

**The receiver reports the current value of J whenever it issues a report.**

> "Whenever a reception report is issued, the current value of J is
>      sampled." — §6.4.1, `rfc3550.txt:2208-2209`

- Strength: description. Class: wire.
- Check idea: Send packets to a receiver and wait for two reports. Observe that each report shows the value of J at the time of the report.

### RFC3550-SR-45

**The jitter calculation conforms to the specified formula so that monitors can interpret reports from different implementations.**

> "The jitter calculation MUST conform to the formula specified here
>      in order to allow profile-independent monitors to make valid
>      interpretations of reports coming from different implementations." — §6.4.1, `rfc3550.txt:2211-2213`

- Strength: must. Class: wire.
- Check idea: Send one fixed packet sequence to two different receivers. Observe that both report the same jitter value, and that it matches the formula.

### RFC3550-SR-46

**The last SR timestamp field LSR is 32 bits wide and holds the middle 32 bits of the NTP timestamp of the most recent SR from the source.**

> "last SR timestamp (LSR): 32 bits
>    The middle 32 bits out of 64 in the NTP timestamp (as explained in
>    Section 4) received as part of the most recent RTCP sender report
>    (SR) packet from source SSRC_n." — §6.4.1, `rfc3550.txt:2221-2224`

- Strength: description. Class: wire.
- Check idea: Send an SR with NTP timestamp 0xb44db705 20000000 to a receiver. Observe that the next report block for that source holds LSR 0xb7052000.

### RFC3550-SR-47

**The LSR field is zero when the receiver got no SR from the source yet.**

> "If no SR has been received yet,
>      the field is set to zero." — §6.4.1, `rfc3550.txt:2224-2225`

- Strength: description. Class: wire.
- Check idea: Send RTP data packets of a source to a receiver, with no SR. Observe that the report block for that source has LSR equal to 0.

### RFC3550-SR-48

**The delay since last SR field DLSR is 32 bits wide and gives, in units of 1/65536 seconds, the delay between the last SR from the source and the report block.**

> "delay since last SR (DLSR): 32 bits
>    The delay, expressed in units of 1/65536 seconds, between
>    receiving the last SR packet from source SSRC_n and sending this
>    reception report block." — §6.4.1, `rfc3550.txt:2227-2230`

- Strength: description. Class: wire.
- Check idea: Send an SR to a receiver. Wait 5.25 seconds until its report. Observe that DLSR is 0x00054000.

### RFC3550-SR-49

**The DLSR field is zero when the receiver got no SR from the source yet.**

> "If no SR packet has been received yet
>      from SSRC_n, the DLSR field is set to zero." — §6.4.1, `rfc3550.txt:2230-2231`

- Strength: description. Class: wire.
- Check idea: Send RTP data packets of a source to a receiver, with no SR. Observe that the report block for that source has DLSR equal to 0.

### RFC3550-SR-50

**The source computes the round-trip propagation delay to the receiver as A - LSR - DLSR, where A is the arrival time of the report block.**

> "Source SSRC_n can compute the round-trip propagation delay to
>      SSRC_r by recording the time A when this reception report block is
>      received.  It calculates the total round-trip time A-LSR using the
>      last SR timestamp (LSR) field, and then subtracting this field to
>      leave the round-trip propagation delay as (A - LSR - DLSR)." — §6.4.1, `rfc3550.txt:2234-2238`

- Strength: description. Class: end-to-end.
- Check idea: Delay the path by a known time. Make the source send an SR and make the receiver answer after a known wait. Observe that A - LSR - DLSR equals the round-trip delay of the path.

## RR: The RR packet

### RFC3550-RR-1

**The packet type field of an RR packet holds the constant 201.**

> "The format of the receiver report (RR) packet is the same as that of
> the SR packet except that the packet type field contains the constant
> 201" — §6.4.2, `rfc3550.txt:2331-2333`

- Strength: description. Class: wire.
- Check idea: Capture an RR packet from a participant. Check that the PT field has the value 201.

### RFC3550-RR-2

**An RR packet has no sender information: the NTP timestamp, the RTP timestamp and the two counts are absent.**

> "the five words of sender information are omitted (these are
> the NTP and RTP timestamps and sender's packet and octet counts)." — §6.4.2, `rfc3550.txt:2333-2334`

- Strength: description. Class: encoding.
- Check idea: Capture an RR packet with one report block. Check that the first report block follows the SSRC of the packet sender directly. Check that the packet is 5 words shorter than an SR packet with the same report block.

### RFC3550-RR-3

**The other fields of an RR packet, the header and the report blocks, have the same meaning as in an SR packet.**

> "The remaining fields have the same meaning as for the SR packet." — §6.4.2, `rfc3550.txt:2335`

- Strength: description. Class: encoding.
- Check idea: Capture an RR packet and an SR packet from the same receiver state. Check that the V, P, RC, length, SSRC of packet sender and the report block fields have the same layout and meaning in both.

### RFC3550-RR-4

**The end system puts an empty RR packet (RC = 0) at the head of a compound RTCP packet when it has no data transmission or reception to report.**

> "An empty RR packet (RC = 0) MUST be put at the head of a compound
> RTCP packet when there is no data transmission or reception to
> report." — §6.4.2, `rfc3550.txt:2337-2339`

- Strength: must. Class: wire.
- Check idea: Make a participant that neither sends nor receives RTP packets send RTCP. Check that the compound RTCP packet starts with an RR packet with RC = 0 and no report block.

## REPX: Extending the reports

### RFC3550-REPX-1

**A profile defines profile-specific extensions to the SR and RR packets when additional information needs regular reporting.**

> "A profile SHOULD define profile-specific extensions to the sender
> report and receiver report if there is additional information that
> needs to be reported regularly about the sender or receivers." — §6.4.3, `rfc3550.txt:2343-2345`

- Strength: should. Class: wire.
- Check idea: Read a profile that reports more sender or receiver data regularly. Check that the profile defines the data as an extension of the SR or RR packet.

### RFC3550-REPX-2

**A profile uses an extension of the SR or RR packet and does not define another RTCP packet type for the extra information.**

> "This
> method SHOULD be used in preference to defining another RTCP packet
> type because it requires less overhead:" — §6.4.3, `rfc3550.txt:2345-2347`

- Strength: should. Class: wire.
- Check idea: Read a profile that adds regular report data. Check that the data travels in an SR or RR extension and not in a new RTCP packet type.

### RFC3550-REPX-3

**The extension is a fourth section of the SR or RR packet, at the end after the report blocks, if any.**

> "The extension is a fourth section in the sender- or receiver-report
> packet which comes at the end after the reception report blocks, if
> any." — §6.4.3, `rfc3550.txt:2363-2365`

- Strength: description. Class: encoding.
- Check idea: Capture an SR or RR packet of a profile with an extension. Check that the extension words follow the last report block, or the sender information when there is no report block.

### RFC3550-REPX-4

**In an SR packet, additional sender information comes first in the extension section. An RR packet does not carry it.**

> "If additional sender information is required, then for sender
> reports it would be included first in the extension section, but for
> receiver reports it would not be present." — §6.4.3, `rfc3550.txt:2365-2367`

- Strength: description. Class: encoding.
- Check idea: Capture an SR packet and an RR packet of a profile with sender information in the extension. Check that the SR extension starts with the sender data. Check that the RR extension has none.

### RFC3550-REPX-5

**Receiver data in an extension forms an array of blocks parallel to the report blocks. The RC field gives the number of blocks.**

> "If information about
> receivers is to be included, that data SHOULD be structured as an
> array of blocks parallel to the existing array of reception report
> blocks; that is, the number of blocks would be indicated by the RC
> field." — §6.4.3, `rfc3550.txt:2367-2371`

- Strength: should. Class: encoding.
- Check idea: Capture an RR packet of a profile with per-receiver extension data. Check that the extension holds one block for each report block and that RC counts both.

## ANA: Analyzing the reports

### RFC3550-ANA-1

**A monitor gets the number of packets lost in an interval from the difference of the cumulative number of packets lost in two reports.**

> "The difference in the cumulative
> number of packets lost gives the number lost during that interval." — §6.4.4, `rfc3550.txt:2396-2397`

- Strength: description. Class: internal.
- Check idea: Send two reports from one receiver with known cumulative losses. Check that the difference of the two values equals the packets lost in the interval.

### RFC3550-ANA-2

**A monitor gets the number of packets expected in an interval from the difference of the extended highest sequence numbers received in two reports.**

> "The difference in the extended last sequence numbers received gives
> the number of packets expected during the interval." — §6.4.4, `rfc3550.txt:2398-2399`

- Strength: description. Class: internal.
- Check idea: Send two reports with known extended highest sequence numbers. Check that the difference equals the packets expected in the interval.

### RFC3550-ANA-3

**The ratio of the packets lost to the packets expected is the packet loss fraction over the interval.**

> "The ratio of
> these two is the packet loss fraction over the interval." — §6.4.4, `rfc3550.txt:2399-2400`

- Strength: description. Class: internal.
- Check idea: Divide the interval loss by the interval expected count for two reports. Check that the result equals the true loss fraction of the interval.

### RFC3550-ANA-4

**For two consecutive reports, the loss fraction of the interval equals the fraction lost field. For other pairs it may differ.**

> "This ratio
> should equal the fraction lost field if the two reports are
> consecutive, but otherwise it may not." — §6.4.4, `rfc3550.txt:2400-2402`

- Strength: should (equal), may (differ). Class: end-to-end.
- Check idea: Send two consecutive reports. Check that the interval loss fraction matches the fraction lost field of the second report. Repeat with a skipped report and observe a possible difference.

### RFC3550-ANA-5

**A monitor gets the loss rate per second by dividing the loss fraction by the difference of the NTP timestamps in seconds.**

> "The loss rate per second can
> be obtained by dividing the loss fraction by the difference in NTP
> timestamps, expressed in seconds." — §6.4.4, `rfc3550.txt:2402-2404`

- Strength: description. Class: internal.
- Check idea: Take two SR packets with known NTP timestamps and the report blocks about them. Check that loss fraction divided by the NTP time difference gives the loss rate per second.

### RFC3550-ANA-6

**The number of packets received in an interval is the number expected minus the number lost.**

> "The number of packets received is
> the number of packets expected minus the number lost." — §6.4.4, `rfc3550.txt:2404-2405`

- Strength: description. Class: internal.
- Check idea: Compute expected minus lost for an interval of two reports. Check that the result equals the count of RTP packets that the receiver got in that interval.

### RFC3550-ANA-7

**A monitor uses the number of packets expected to judge the statistical validity of a loss estimate.**

> "The number of" — §6.4.4, `rfc3550.txt:2405`; and "packets expected may also be used to judge the statistical validity
> of any loss estimates." — §6.4.4, `rfc3550.txt:2415-2416`

- Strength: may. Class: internal.
- Check idea: Compare two loss estimates, 1 of 5 and 200 of 1000. Check that the monitor gives the larger expected count the higher weight.

### RFC3550-ANA-8

**From the sender information, a third-party monitor computes the average payload data rate and the average packet rate over an interval.**

> "From the sender information, a third-party monitor can calculate the
> average payload data rate and the average packet rate over an
> interval without receiving the data." — §6.4.4, `rfc3550.txt:2419-2421`

- Strength: description. Class: internal.
- Check idea: Take two SR packets of a sender. Divide the octet count difference and the packet count difference by the NTP time difference. Check that the results equal the rates that the sender used.

### RFC3550-ANA-9

**The ratio of the average payload data rate to the average packet rate is the average payload size.**

> "Taking the ratio of the two
> gives the average payload size." — §6.4.4, `rfc3550.txt:2421-2422`

- Strength: description. Class: internal.
- Check idea: Divide the octet count difference by the packet count difference of two SR packets. Check that the result equals the average payload size that the sender sent.

### RFC3550-ANA-10

**If packet loss does not depend on packet size, the packets received by a receiver times the average payload size give the apparent throughput for that receiver.**

> "If it can be assumed that packet
> loss is independent of packet size, then the number of packets
> received by a particular receiver times the average payload size (or
> the corresponding packet size) gives the apparent throughput
> available to that receiver." — §6.4.4, `rfc3550.txt:2422-2426`

- Strength: description. Class: internal.
- Check idea: Multiply the packets received in an interval by the average payload size. Check that the product equals the data that the receiver got, when the loss is independent of size.

### RFC3550-ANA-11

**The fraction lost field of one report gives a short-term loss measurement.**

> "the fraction
> lost field provides a short-term measurement from a single report." — §6.4.4, `rfc3550.txt:2429-2430`

- Strength: description. Class: internal.
- Check idea: Receive only one report from a receiver. Check that the fraction lost field alone gives the recent loss of that receiver.

### RFC3550-ANA-12

**The interarrival jitter field gives a second short-term measure of network congestion.**

> "The interarrival jitter field provides a second short-term measure of
> network congestion." — §6.4.4, `rfc3550.txt:2436-2437`

- Strength: description. Class: internal.
- Check idea: Add transient delay variation to a path without loss. Check that the interarrival jitter field in the report rises while the fraction lost stays 0.

### RFC3550-ANA-13

**All receivers calculate the interarrival jitter with the same formula, so that reports can be compared.**

> "To allow comparison across
> receivers, it is important the the jitter be calculated according to
> the same formula by all receivers." — §6.4.4, `rfc3550.txt:2444-2446`

- Strength: description. Class: internal.
- Check idea: Let two receivers get the same RTP packet stream. Check that their interarrival jitter fields match.

## SDES: The SDES packet

### RFC3550-SDES-1

**An SDES packet has a header and zero or more chunks, and each chunk holds items for one source.**

> "The SDES packet is a three-level structure composed of a header and
> zero or more chunks, each of which is composed of items describing
> the source identified in that chunk." — §6.5, `rfc3550.txt:2493-2495`

- Strength: description. Class: encoding.
- Check idea: Capture SDES packets. Check that each has a header followed by chunks, and that each chunk names one source and carries items for it.

### RFC3550-SDES-2

**The fields V, P and length of an SDES packet follow the rules of the SR packet.**

> "version (V), padding (P), length:
>       As described for the SR packet (see Section 6.4.1)." — §6.5, `rfc3550.txt:2498-2499`

- Strength: description. Class: encoding.
- Check idea: Capture SDES packets. Check that V is 2 and that P and length follow the same rules as in an SR packet.

### RFC3550-SDES-3

**The packet type field PT of an SDES packet is 8 bits wide and has the value 202.**

> "packet type (PT): 8 bits
>       Contains the constant 202 to identify this as an RTCP SDES packet." — §6.5, `rfc3550.txt:2501-2502`

- Strength: description. Class: encoding.
- Check idea: Capture SDES packets. Check that the field PT is one octet with the value 202.

### RFC3550-SDES-4

**The source count field SC of an SDES packet is 5 bits wide and holds the number of chunks in the packet.**

> "source count (SC): 5 bits
>       The number of SSRC/CSRC chunks contained in this SDES packet." — §6.5, `rfc3550.txt:2504-2505`

- Strength: description. Class: encoding.
- Check idea: Capture SDES packets with one, two and several chunks. Check that SC equals the number of chunks.

### RFC3550-SDES-5

**An SDES packet with SC equal to zero is valid.**

> "A
>       value of zero is valid but useless." — §6.5, `rfc3550.txt:2505-2506`

- Strength: description. Class: error-signal.
- Check idea: Send an SDES packet with SC equal to zero to a receiver. Check that the receiver accepts the packet and does not treat it as an error.

### RFC3550-SDES-6

**Each chunk holds an SSRC or CSRC identifier followed by a list of zero or more items about that source.**

> "Each chunk consists of an SSRC/CSRC identifier followed by a list of
>    zero or more items, which carry information about the SSRC/CSRC." — §6.5, `rfc3550.txt:2508-2509`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet. Check that each chunk starts with a 32-bit SSRC or CSRC identifier, followed by the items about that source.

### RFC3550-SDES-7

**Each chunk of an SDES packet starts on a 32-bit boundary.**

> "Each chunk starts on a 32-bit boundary." — §6.5, `rfc3550.txt:2510`

- Strength: description. Class: encoding.
- Check idea: Capture SDES packets with several chunks and items of odd text lengths. Check that the offset of each chunk from the start of the packet is a multiple of four octets.

### RFC3550-SDES-8

**An SDES item has an 8-bit type field, an 8-bit octet count and the text, and the count does not include the two header octets.**

> "Each item consists of an 8-
>    bit type field, an 8-bit octet count describing the length of the
>    text (thus, not including this two-octet header), and the text
>    itself." — §6.5, `rfc3550.txt:2510-2513`

- Strength: description. Class: encoding.
- Check idea: Capture SDES items. Check that the first octet is the type, the second octet is the length of the text only, and the text follows.

### RFC3550-SDES-9

**The text of an SDES item is at most 255 octets long.**

> "Note that the text can be no longer than 255 octets, but
>    this is consistent with the need to limit RTCP bandwidth consumption." — §6.5, `rfc3550.txt:2513-2514`

- Strength: description. Class: encoding.
- Check idea: Configure an item text longer than 255 octets. Check that the participant never sends an item whose length field is wrong or whose text exceeds 255 octets.

### RFC3550-SDES-10

**The text of an SDES item is encoded in UTF-8.**

> "The text is encoded according to the UTF-8 encoding specified in RFC
>    2279 [5].  US-ASCII is a subset of this encoding and requires no
>    additional encoding." — §6.5, `rfc3550.txt:2527-2529`

- Strength: description. Class: encoding.
- Check idea: Configure an item text with ASCII and with non-ASCII characters. Check that the octets of the text are valid UTF-8 and that ASCII characters are sent unchanged.

### RFC3550-SDES-11

**A multi-octet UTF-8 character has the most significant bit of each of its octets set to one.**

> "The presence of multi-octet encodings is
>    indicated by setting the most significant bit of a character to a
>    value of one." — §6.5, `rfc3550.txt:2529-2531`

- Strength: description. Class: encoding.
- Check idea: Configure an item text with a multi-octet character. Check that the most significant bit of the octets of the character is one.

### RFC3550-SDES-12

**Items in a chunk are contiguous, and the sender does not pad an item to a 32-bit boundary.**

> "Items are contiguous, i.e., items are not individually padded to a
>    32-bit boundary." — §6.5, `rfc3550.txt:2533-2534`

- Strength: description. Class: encoding.
- Check idea: Capture a chunk with two items of lengths that are not multiples of four. Check that the second item starts directly after the text of the first item.

### RFC3550-SDES-13

**The text of an item is not terminated by a null octet.**

> "Text is not null terminated because some multi-
>    octet encodings include null octets." — §6.5, `rfc3550.txt:2534-2535`

- Strength: description. Class: encoding.
- Check idea: Capture items. Check that the length field equals the number of text octets and that no null octet is added after the text.

### RFC3550-SDES-14

**The sender ends the list of items of each chunk with one or more null octets, and the first null octet is an item type of zero.**

> "The list of items in each chunk
>    MUST be terminated by one or more null octets, the first of which is
>    interpreted as an item type of zero to denote the end of the list." — §6.5, `rfc3550.txt:2535-2537`

- Strength: must. Class: wire.
- Check idea: Capture SDES chunks. Check that after the last item at least one null octet follows, and that the receiver reads the first null octet as the end of the list.

### RFC3550-SDES-15

**No length octet follows the null item type octet.**

> "No length octet follows the null item type octet" — §6.5, `rfc3550.txt:2538`

- Strength: description. Class: encoding.
- Check idea: Capture SDES chunks. Check that the null octet that ends the list has no length octet after it, and that further octets are only padding.

### RFC3550-SDES-16

**The sender adds null octets to pad the chunk until the next 32-bit boundary.**

> "but additional null
>    octets MUST be included if needed to pad until the next 32-bit
>    boundary." — §6.5, `rfc3550.txt:2538-2540`

- Strength: must. Class: wire.
- Check idea: Send chunks whose items end at each of the four offsets within a word. Check that the number of null octets makes the chunk length a multiple of four octets.

### RFC3550-SDES-17

**The padding of the chunk is separate from the padding that the P bit of the RTCP header indicates.**

> "Note that this padding is separate from that indicated by
>    the P bit in the RTCP header." — §6.5, `rfc3550.txt:2540-2541`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet. Check that the null octets of the chunk are counted as chunk data, and that the P bit and the padding count are used only for extra padding at the end of the packet.

### RFC3550-SDES-18

**A chunk with zero items consists of four null octets after the identifier and is valid.**

> "A chunk with zero items (four null
>    octets) is valid but useless." — §6.5, `rfc3550.txt:2541-2542`

- Strength: description. Class: error-signal.
- Check idea: Send an SDES packet with a chunk that holds an identifier and four null octets. Check that the receiver accepts it without error.

### RFC3550-SDES-19

**An end system sends one SDES packet with its own source identifier, the same as the SSRC in the fixed RTP header.**

> "End systems send one SDES packet containing their own source
>    identifier (the same as the SSRC in the fixed RTP header)." — §6.5, `rfc3550.txt:2544-2545`

- Strength: description. Class: wire.
- Check idea: Capture the RTCP packets of an end system. Check that its SDES packet has one chunk and that the chunk identifier equals the SSRC of its RTP packets.

### RFC3550-SDES-20

**A mixer sends one SDES packet with a chunk for each contributing source from which it receives SDES information.**

> "A mixer
>    sends one SDES packet containing a chunk for each contributing source
>    from which it is receiving SDES information," — §6.5, `rfc3550.txt:2545-2547`

- Strength: description. Class: wire.
- Check idea: Feed a mixer with several sources that send SDES information. Check that the SDES packet of the mixer holds one chunk for each such source.

### RFC3550-SDES-21

**A mixer sends several complete SDES packets when more than 31 sources contribute.**

> "or multiple complete
>    SDES packets in the format above if there are more than 31 such
>    sources (see Section 7)." — §6.5, `rfc3550.txt:2547-2549`

- Strength: description. Class: wire.
- Check idea: Feed a mixer with 40 sources that send SDES information. Check that the mixer sends at least two SDES packets and that no packet has SC above 31.

### RFC3550-SDES-22

**Only the CNAME item is mandatory.**

> "Only the CNAME item is mandatory." — §6.5, `rfc3550.txt:2552`

- Strength: description. Class: wire.
- Check idea: Capture the SDES packets of a participant. Check that every one that is sent includes a CNAME item, and that the other items are optional.

### RFC3550-SDES-23

**All SDES item types are assigned from one common space.**

> "Some items shown here may be
>    useful only for particular profiles, but the item types are all
>    assigned from one common space to promote shared use and to simplify
>    profile-independent applications." — §6.5, `rfc3550.txt:2552-2555`

- Strength: description. Class: encoding.
- Check idea: Use two profiles. Check that the same item type code has the same meaning in both.

### RFC3550-SDES-24

**A profile may define additional items by registering the type numbers with IANA.**

> "Additional items may be defined in a profile by registering the type numbers with IANA as described in
>    Section 15." — §6.5, `rfc3550.txt:2555-2557`

- Strength: may. Class: encoding.
- Check idea: Send an SDES item with a type code that is not defined in RFC 3550. Check that the receiver ignores or handles it by the profile and that known items in the packet are still read.

## CNAME: The CNAME item

### RFC3550-CNAME-1

**The CNAME item has the type code 1.**

> "|    CNAME=1    |     length    | user and domain name        ..." — §6.5.1, `rfc3550.txt:2564`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet. Check that the CNAME item has the type octet 1, followed by the length octet and the text.

### RFC3550-CNAME-2

**The participant includes a CNAME item to bind the SSRC identifier to a constant identifier of the source.**

> "Because the randomly allocated SSRC identifier may change if a
>       conflict is discovered or if a program is restarted, the CNAME
>       item MUST be included to provide the binding from the SSRC
>       identifier to an identifier for the source (sender or receiver)
>       that remains constant." — §6.5.1, `rfc3550.txt:2569-2573`

- Strength: must. Class: wire.
- Check idea: Capture the SDES packets of a participant. Check that a CNAME item is present. Then force an SSRC change or a restart and check that the CNAME stays the same.

### RFC3550-CNAME-3

**The CNAME is unique among all participants in one RTP session.**

> "Like the SSRC identifier, the CNAME identifier SHOULD also be
>       unique among all participants within one RTP session." — §6.5.1, `rfc3550.txt:2583-2584`

- Strength: should. Class: wire.
- Check idea: Start several participants in one RTP session. Check that no two participants send the same CNAME.

### RFC3550-CNAME-4

**The CNAME is fixed for one participant across a set of related RTP sessions.**

> "To provide a binding across multiple media tools used by one
>       participant in a set of related RTP sessions, the CNAME SHOULD be
>       fixed for that participant." — §6.5.1, `rfc3550.txt:2586-2588`

- Strength: should. Class: wire.
- Check idea: Run one participant in an audio session and in a video session. Check that both sessions carry the same CNAME for that participant.

### RFC3550-CNAME-5

**The CNAME is suitable for a program or a person to locate the source.**

> "To facilitate third-party monitoring, the CNAME SHOULD be suitable
>       for either a program or a person to locate the source." — §6.5.1, `rfc3550.txt:2590-2591`

- Strength: should. Class: wire.
- Check idea: Read the CNAME of a participant in a capture. Check that it names a user and host or a host that a program or a person can use to find the source.

### RFC3550-CNAME-6

**The participant derives the CNAME algorithmically and does not enter it manually, when possible.**

> "Therefore, the CNAME SHOULD be derived algorithmically and not
>    entered manually, when possible." — §6.5.1, `rfc3550.txt:2593-2594`

- Strength: should. Class: internal.
- Check idea: Start a participant without a configured CNAME. Check that it sends a CNAME that it built from its user and host data.

### RFC3550-CNAME-7

**The CNAME has the format "user@host", or "host" if no user name is available, unless a profile specifies another syntax.**

> "To meet these requirements, the
>    following format SHOULD be used unless a profile specifies an
>    alternate syntax or semantics.  The CNAME item SHOULD have the format
>    "user@host", or "host" if a user name is not available as on single-
>    user systems." — §6.5.1, `rfc3550.txt:2594-2598`

- Strength: should. Class: wire.
- Check idea: Capture the CNAME of a participant on a multi-user host and on a host with no user name. Check that the first has the form user@host and the second has the form host.

### RFC3550-CNAME-8

**The host part of the CNAME is the fully qualified domain name of the sending host, or the ASCII form of its numeric address on the RTP interface.**

> "For both formats, "host" is either the fully qualified
>    domain name of the host from which the real-time data originates,
>    formatted according to the rules specified in RFC 1034 [6], RFC 1035
>    [7] and Section 2.1 of RFC 1123 [8]; or the standard ASCII
>    representation of the host's numeric address on the interface used
>    for the RTP communication." — §6.5.1, `rfc3550.txt:2598-2603`

- Strength: description. Class: wire.
- Check idea: Capture the CNAME of a participant. Check that the host part is a valid domain name of the sending host, or the text form of the address of the interface that carries the RTP packets.

### RFC3550-CNAME-9

**An IPv4 address in a CNAME is in dotted decimal form, and an IPv6 address is in the textual form of colon-separated hexadecimal groups.**

> "For example, the standard ASCII
>    representation of an IP Version 4 address is "dotted decimal", also
>    known as dotted quad, and for IP Version 6, addresses are textually
>    represented as groups of hexadecimal digits separated by colons (with
>    variations as detailed in RFC 3513 [23])." — §6.5.1, `rfc3550.txt:2603-2607`

- Strength: description. Class: wire.
- Check idea: Run a participant that uses an address for its CNAME on an IPv4 host and on an IPv6 host. Check the text form of the address in each CNAME.

### RFC3550-CNAME-10

**An application that may run where the domain name is hard to obtain uses the ASCII form of the address instead.**

> "Applications that may be run in such environments
>    SHOULD use the ASCII representation of the address instead." — §6.5.1, `rfc3550.txt:2612-2613`

- Strength: should. Class: wire.
- Check idea: Run a participant on a host with no reliable fully qualified domain name. Check that the host part of its CNAME is the ASCII form of its address.

### RFC3550-CNAME-11

**The user name in the CNAME has a form that a program such as "finger" or "talk" can use.**

> "The user name SHOULD be in a form that a program such as "finger" or
>    "talk" could use, i.e., it typically is the login name rather than
>    the personal name." — §6.5.1, `rfc3550.txt:2620-2622`

- Strength: should. Class: wire.
- Check idea: Run a participant for a user with a login name and a personal name. Check that the user part of the CNAME is the login name.

### RFC3550-CNAME-12

**An application that lets a user create several sources on one host uses the SSRC, or a profile syntax, to tell them apart.**

> "Such an application would have to rely on the SSRC to further
>    identify the source, or the profile for that application would have
>    to specify additional syntax for the CNAME identifier." — §6.5.1, `rfc3550.txt:2627-2629`

- Strength: description. Class: end-to-end.
- Check idea: Create two sources on one host with the same CNAME. Check that a receiver tells them apart by their SSRC values.

### RFC3550-CNAME-13

**An application may provide a way to configure a unique CNAME for a host with a private address.**

> "To handle this case,
>    applications MAY provide a means to configure a unique CNAME," — §6.5.1, `rfc3550.txt:2652-2654`

- Strength: may. Class: internal.
- Check idea: Configure a unique CNAME for a participant that has a private address. Check that the participant sends the configured CNAME.

### RFC3550-CNAME-14

**The translator translates CNAMEs from private addresses to public addresses when needed to keep private addresses hidden.**

> "but the
>    burden is on the translator to translate CNAMEs from private
>    addresses to public addresses if necessary to keep private addresses
>    from being exposed." — §6.5.1, `rfc3550.txt:2653-2656`

- Strength: description. Class: wire.
- Check idea: Send RTCP packets with a CNAME that holds a private address through a translator to the public side. Check that the CNAME on the public side holds a public address.

## ITEM: The other SDES items, NAME to PRIV

### RFC3550-ITEM-1

**The NAME item has the type code 2.**

> "|     NAME=2    |     length    | common name of source       ..." — §6.5.2, `rfc3550.txt:2663`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet that carries a NAME item. Check that the type octet is 2.

### RFC3550-ITEM-2

**The NAME item holds the real name of the source, in any form that the user wants.**

> "This is the real name used to describe the source, e.g., "John Doe,
>    Bit Recycler".  It may be in any form desired by the user." — §6.5.2, `rfc3550.txt:2666-2667`

- Strength: may. Class: wire.
- Check idea: Configure a free-form real name. Check that the NAME item carries the text unchanged.

### RFC3550-ITEM-3

**A conferencing application may send the NAME item most often of the items other than CNAME.**

> "For
>    applications such as conferencing, this form of name may be the most
>    desirable for display in participant lists, and therefore might be
>    sent most frequently of those items other than CNAME." — §6.5.2, `rfc3550.txt:2667-2670`

- Strength: may. Class: wire.
- Check idea: Run a conferencing application with several items configured. Count the items in the SDES packets over time. Check whether NAME is the most frequent item after CNAME.

### RFC3550-ITEM-4

**A profile may set the sending priorities of the SDES items.**

> "Profiles MAY
>    establish such priorities." — §6.5.2, `rfc3550.txt:2670-2671`

- Strength: may. Class: wire.
- Check idea: Use a profile that sets item priorities. Check that the frequency of the items in the SDES packets follows those priorities.

### RFC3550-ITEM-5

**The NAME value stays constant for at least the duration of a session.**

> "The NAME value is expected to remain
>    constant at least for the duration of a session." — §6.5.2, `rfc3550.txt:2671-2672`

- Strength: description. Class: wire.
- Check idea: Capture all NAME items that one source sends in one session. Check that the value does not change.

### RFC3550-ITEM-6

**The receiver does not rely on the NAME value to be unique among the participants of a session.**

> "It SHOULD NOT be
>    relied upon to be unique among all participants in the session." — §6.5.2, `rfc3550.txt:2672-2673`

- Strength: should not. Class: end-to-end.
- Check idea: Send the same NAME from two sources with different SSRC values. Check that the receiver keeps them as two separate sources.

### RFC3550-ITEM-7

**The EMAIL item has the type code 3.**

> "|    EMAIL=3    |     length    | email address of source     ..." — §6.5.3, `rfc3550.txt:2680`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet that carries an EMAIL item. Check that the type octet is 3.

### RFC3550-ITEM-8

**The EMAIL item holds an email address in the format of RFC 2822.**

> "The email address is formatted according to RFC 2822 [9], for
>    example, "John.Doe@example.com"." — §6.5.3, `rfc3550.txt:2683-2684`

- Strength: description. Class: wire.
- Check idea: Configure an email address. Check that the EMAIL item holds the address in the RFC 2822 form.

### RFC3550-ITEM-9

**The EMAIL value stays constant for the duration of a session.**

> "The EMAIL value is expected to
>    remain constant for the duration of a session." — §6.5.3, `rfc3550.txt:2684-2685`

- Strength: description. Class: wire.
- Check idea: Capture all EMAIL items that one source sends in one session. Check that the value does not change.

### RFC3550-ITEM-10

**The PHONE item has the type code 4.**

> "|    PHONE=4    |     length    | phone number of source      ..." — §6.5.4, `rfc3550.txt:2700`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet that carries a PHONE item. Check that the type octet is 4.

### RFC3550-ITEM-11

**The PHONE item has the plus sign in place of the international access code.**

> "The phone number SHOULD be formatted with the plus sign replacing the
>    international access code." — §6.5.4, `rfc3550.txt:2703-2704`

- Strength: should. Class: wire.
- Check idea: Configure a phone number. Check that the PHONE item starts with a plus sign and not with an international access code.

### RFC3550-ITEM-12

**The LOC item has the type code 5.**

> "|     LOC=5     |     length    | geographic location of site ..." — §6.5.5, `rfc3550.txt:2712`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet that carries a LOC item. Check that the type octet is 5.

### RFC3550-ITEM-13

**The degree of detail of the LOC item is left to the implementation or the user, and a profile may prescribe format and content.**

> "The degree of detail is left to the implementation
>    and/or user, but format and content MAY be prescribed by a profile." — §6.5.5, `rfc3550.txt:2719-2720`

- Strength: may. Class: wire.
- Check idea: Use a profile that prescribes the LOC format. Check that the LOC item follows that format.

### RFC3550-ITEM-14

**The LOC value stays constant for the duration of a session, except for mobile hosts.**

> "The LOC value is expected to remain constant for the duration of a
>    session, except for mobile hosts." — §6.5.5, `rfc3550.txt:2721-2722`

- Strength: description. Class: wire.
- Check idea: Capture all LOC items of a fixed host in one session. Check that the value does not change.

### RFC3550-ITEM-15

**The TOOL item has the type code 6.**

> "|     TOOL=6    |     length    |name/version of source appl. ..." — §6.5.6, `rfc3550.txt:2729`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet that carries a TOOL item. Check that the type octet is 6.

### RFC3550-ITEM-16

**The TOOL item holds the name, and possibly the version, of the application that generates the stream.**

> "A string giving the name and possibly version of the application
>    generating the stream, e.g., "videotool 1.2"." — §6.5.6, `rfc3550.txt:2732-2733`

- Strength: description. Class: wire.
- Check idea: Capture a TOOL item. Check that it names the application that generates the stream, with an optional version.

### RFC3550-ITEM-17

**The TOOL value stays constant for the duration of a session.**

> "The TOOL value is expected to
>    remain constant for the duration of the session." — §6.5.6, `rfc3550.txt:2735-2736`

- Strength: description. Class: wire.
- Check idea: Capture all TOOL items that one source sends in one session. Check that the value does not change.

### RFC3550-ITEM-18

**The NOTE item has the type code 7.**

> "|     NOTE=7    |     length    | note about the source       ..." — §6.5.7, `rfc3550.txt:2756`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet that carries a NOTE item. Check that the type octet is 7.

### RFC3550-ITEM-19

**A profile may define other semantics for the NOTE item than the suggested ones.**

> "The following semantics are suggested for this item, but these or
>    other semantics MAY be explicitly defined by a profile." — §6.5.7, `rfc3550.txt:2759-2760`

- Strength: may. Class: wire.
- Check idea: Use a profile that defines NOTE semantics. Check that the NOTE item follows those semantics.

### RFC3550-ITEM-20

**The NOTE item carries transient messages about the current state of the source.**

> "The NOTE
>    item is intended for transient messages describing the current state
>    of the source, e.g., "on the phone, can't talk"." — §6.5.7, `rfc3550.txt:2760-2762`

- Strength: description. Class: wire.
- Check idea: Set a transient state message on a source. Check that the NOTE item carries it only while the state is active.

### RFC3550-ITEM-21

**The participant does not include the NOTE item routinely in all packets of all participants.**

> "It
>    should be used only to carry exceptional information and SHOULD NOT
>    be included routinely by all participants because this would slow
>    down the rate at which reception reports and CNAME are sent, thus
>    impairing the performance of the protocol." — §6.5.7, `rfc3550.txt:2763-2767`

- Strength: should not. Class: wire.
- Check idea: Run participants with no exceptional state. Check that none of them includes a NOTE item in its SDES packets.

### RFC3550-ITEM-22

**The participant does not take the NOTE item from a configuration file or generate it automatically.**

> "In particular, it SHOULD
>    NOT be included as an item in a user's configuration file nor
>    automatically generated as in a quote-of-the-day." — §6.5.7, `rfc3550.txt:2767-2769`

- Strength: should not. Class: wire.
- Check idea: Start a participant with a fixed NOTE text in its configuration. Check that the participant does not send it as a NOTE item.

### RFC3550-ITEM-23

**While a NOTE item is active, the participant may reduce the rate of the other non-CNAME items.**

> "Since the NOTE item may be important to display while it is active,
>    the rate at which other non-CNAME items such as NAME are transmitted
>    might be reduced so that the NOTE item can take that part of the RTCP
>    bandwidth." — §6.5.7, `rfc3550.txt:2771-2774`

- Strength: may. Class: wire.
- Check idea: Activate a NOTE item. Count the NAME items before and during the NOTE. Check whether the NAME rate falls.

### RFC3550-ITEM-24

**When the message becomes inactive, the sender keeps sending the NOTE item a few times, at the same rate, with a string of length zero.**

> "When the transient message becomes inactive, the NOTE
>    item SHOULD continue to be transmitted a few times at the same
>    repetition rate but with a string of length zero to signal the
>    receivers." — §6.5.7, `rfc3550.txt:2774-2777`

- Strength: should. Class: wire.
- Check idea: Activate and then clear a NOTE message. Check that the next few SDES packets carry a NOTE item of length zero at the earlier rate.

### RFC3550-ITEM-25

**The receiver treats the NOTE item as inactive if it does not receive it for a small multiple of the repetition rate, perhaps 20 to 30 RTCP intervals.**

> "However, receivers SHOULD also consider the NOTE item
>    inactive if it is not received for a small multiple of the repetition
>    rate, or perhaps 20-30 RTCP intervals." — §6.5.7, `rfc3550.txt:2777-2779`

- Strength: should. Class: internal.
- Check idea: Send a NOTE item and then stop. Check that the receiver reports the note as inactive after about 20 to 30 RTCP intervals.

### RFC3550-ITEM-26

**The PRIV item has the type code 8.**

> "|     PRIV=8    |     length    | prefix length |prefix string..." — §6.5.8, `rfc3550.txt:2786`

- Strength: description. Class: encoding.
- Check idea: Capture an SDES packet that carries a PRIV item. Check that the type octet is 8.

### RFC3550-ITEM-27

**The PRIV item defines experimental or application-specific SDES extensions.**

> "This item is used to define experimental or application-specific SDES
>    extensions." — §6.5.8, `rfc3550.txt:2791-2792`

- Strength: description. Class: wire.
- Check idea: Send an application-specific extension in an SDES packet. Check that it uses a PRIV item and not a new item type.

### RFC3550-ITEM-28

**The PRIV item holds a prefix of a length and a string, followed by the value string that fills the rest of the item.**

> "The item contains a prefix consisting of a length-string
>    pair, followed by the value string filling the remainder of the item
>    and carrying the desired information." — §6.5.8, `rfc3550.txt:2792-2794`

- Strength: description. Class: encoding.
- Check idea: Capture a PRIV item. Check that the prefix length octet and the prefix string come first, and that the value string takes the remaining octets of the item.

### RFC3550-ITEM-29

**The prefix length field of the PRIV item is 8 bits wide.**

> "The prefix length field is 8
>    bits long." — §6.5.8, `rfc3550.txt:2794-2795`

- Strength: description. Class: encoding.
- Check idea: Capture a PRIV item. Check that the prefix length is one octet and equals the number of octets in the prefix string.

### RFC3550-ITEM-30

**The prefix string of the PRIV item is a name that is unique among the PRIV items that the application can receive.**

> "The prefix string is a name chosen by the person defining
>    the PRIV item to be unique with respect to other PRIV items this
>    application might receive." — §6.5.8, `rfc3550.txt:2795-2797`

- Strength: description. Class: wire.
- Check idea: Capture the PRIV items of two applications. Check that their prefix strings differ.

### RFC3550-ITEM-31

**The creator of an application may use the application name plus a subtype as the prefix string.**

> "The application creator might choose to
>    use the application name plus an additional subtype identification if" — §6.5.8, `rfc3550.txt:2797-2799`; "needed." — §6.5.8, `rfc3550.txt:2807`

- Strength: may. Class: wire.
- Check idea: Capture the PRIV item of an application. Check whether its prefix string is the application name, with a subtype where the application needs one.

### RFC3550-ITEM-32

**Other parties choose a prefix name based on the entity they represent.**

> "Alternatively, it is RECOMMENDED that others choose a name
>    based on the entity they represent, then coordinate the use of the
>    name within that entity." — §6.5.8, `rfc3550.txt:2807-2809`

- Strength: should. Class: wire.
- Check idea: Capture the PRIV item of a third-party extension. Check that the prefix string names the entity that defines the extension.

### RFC3550-ITEM-33

**The prefix is short, because it uses part of the 255 octets of the item.**

> "Note that the prefix consumes some space within the item's total
>    length of 255 octets, so the prefix should be kept as short as
>    possible." — §6.5.8, `rfc3550.txt:2811-2813`

- Strength: should. Class: wire.
- Check idea: Capture PRIV items. Check that the prefix strings are short and that the item length, including the prefix, does not exceed 255 octets.

### RFC3550-ITEM-34

**An application does not overload the PRIV facility with its control communication.**

> "This facility and the constrained RTCP bandwidth SHOULD
>    NOT be overloaded; it is not intended to satisfy all the control
>    communication requirements of all applications." — §6.5.8, `rfc3550.txt:2813-2815`

- Strength: should not. Class: wire.
- Check idea: Run an application with a large control data set. Check that the PRIV items stay small and do not use a large part of the RTCP bandwidth.

### RFC3550-ITEM-35

**IANA does not register SDES PRIV prefixes.**

> "SDES PRIV prefixes will not be registered by IANA." — §6.5.8, `rfc3550.txt:2817`

- Strength: description. Class: encoding.
- Check idea: Check that a participant does not need a registered prefix to send a PRIV item, and that a receiver does not reject a prefix because it is not registered.

### RFC3550-ITEM-36

**A PRIV item of general use gets a regular SDES item type registered with IANA, which needs no prefix.**

> "If some form of
>    the PRIV item proves to be of general utility, it SHOULD instead be
>    assigned a regular SDES item type registered with IANA so that no
>    prefix is required." — §6.5.8, `rfc3550.txt:2817-2820`

- Strength: should. Class: encoding.
- Check idea: Check that an item of general use is sent with its own registered type code and has no prefix length or prefix string.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 to §4 (the introduction, the use scenarios, the definitions and the time format), §6 itself and §6.2 and §6.3 (the RTCP transmission interval and the send and receive rules, level 4), §6.7 (APP, level 5), §7 (translators and mixers, level 5), and §8 onward, the appendices included.

**Parts of the in-scope sections that state no behavior of a participant**: the headings, the figures, the examples, the rationale, and the notes. The parts, by line:

- `rfc3550.txt:679-684`, `697`, `700`: section headings and the introduction of the header figure. The figure itself (685-696) is not an entry; its fields are in HDR-2 and the entries that follow it.
- `rfc3550.txt:704-706`: the parenthetical note on the version values 1 and 0 of earlier protocols. It states a history and no rule.
- `rfc3550.txt:712-715`: the note on why padding may be needed (encryption with fixed block size, several RTP packets in one lower-layer unit). It is a rationale.
- `rfc3550.txt:737-738`: the intent of the marker bit. It is a rationale.
- `rfc3550.txt:747-748`: the pointer to the default mappings of RFC 3551. It states no rule for a participant.
- `rfc3550.txt:762-764`: the pointer to techniques for unpredictable numbers. It states no rule.
- `rfc3550.txt:780-793`: the example of fixed-rate audio with blocks of 160 sampling periods. It is an example of the timestamp rule in HDR-29 and HDR-33.
- `rfc3550.txt:804-808`: the note that timestamps of different media advance at different rates and that a direct comparison does not work. It is an explanation.
- `rfc3550.txt:817-821`: the reason to choose the sampling instant as the reference. It is a rationale.
- `rfc3550.txt:830-831`: the note that actual presentation occurs later, as the receiver decides. It states no rule on the packets.
- `rfc3550.txt:833-855`: the example of live audio narration of prerecorded video. It is an example.
- `rfc3550.txt:861-862`: the pointer to the example algorithm of Appendix A.6. It states no rule.
- `rfc3550.txt:863-868`: the probability of a collision and the pointer to Section 8. It is an explanation.
- `rfc3550.txt:878-881`: the example of the talker indication of mixed audio. It is an example.
- `rfc3550.txt:883-884`, `887`: the section heading and the reference to the integrated layer processing principle.
- `rfc3550.txt:905-932`: the five problems of interleaved media in one session. It is a rationale for MUX-4.
- `rfc3550.txt:934-936`: the note that a different SSRC for each medium avoids the first three problems but not the last two. It is a rationale.
- `rfc3550.txt:940-942`: the note that the problems do not apply to sources of the same medium. It is an explanation.
- `rfc3550.txt:959-963`: the section heading and the statement that the header is believed to be complete. It states no rule.
- `rfc3550.txt:968-971`: the note that the marker bit and PT are in the fixed header because many applications need them. It is a rationale.
- `rfc3550.txt:981-983`: the note on how a payload format may carry its data (a header at the start or a reserved value). It states no rule.
- `rfc3550.txt:989-992`: the benefit of fixed fields right after the SSRC. It is a rationale.
- `rfc3550.txt:998-1002`: the heading of Section 5.3.1 and the purpose of the extension mechanism (experiments).
- `rfc3550.txt:1015-1020`: the note that the header extension is for limited use and that a profile-specific extension is cheaper to process. It is a rationale; its rule is in PROF-8.
- `rfc3550.txt:1024-1030`: the figure of the header extension. Its fields are in PROF-9 to PROF-14.
- `rfc3550.txt:1037-1040`: the reason for the open 16 bits (independent experiments with different extensions). It is a rationale; the rule is in PROF-14.
- `rfc3550.txt:1137-1138`: section heading.
- `rfc3550.txt:1139-1141`: introduction of the list of packet types, with no rule.
- `rfc3550.txt:1149-1153`: definitions of SDES, BYE and APP. They name the purpose of the packets. Their fields and rules are in the sections of the packets.
- `rfc3550.txt:1158-1159`: rationale of the alignment and the length field ("stackable").
- `rfc3550.txt:1170`: lead-in to the constraints. The constraints are entries RTCPF-8 to RTCPF-14.
- `rfc3550.txt:1177-1182`, `1231-1238`, `1289-1294`: page break lines and blank lines.
- `rfc3550.txt:1194-1198`: rationale for a limited set of first packet types. The rule is RTCPF-14.
- `rfc3550.txt:1253-1254`: pointer to the example in Figure 1.
- `rfc3550.txt:1257-1259`: statement that segmentation does not impair the bandwidth estimation; this is rationale. It holds no keyword.
- `rfc3550.txt:1263-1265`: note that IANA may register more packet types (Section 15). No rule on a participant.
- `rfc3550.txt:1267-1282`: Figure 1, example of a compound RTCP packet.
- `rfc3550.txt:2823-2835`: heading and figure of the BYE packet. The fields are in BYE-2 to BYE-4 and BYE-8.
- `rfc3550.txt:2850-2851`: reference to the sections that tell when a BYE packet is sent (6.3.7 and 8.2). It states no rule here.
- `rfc3550.txt:2852-2862`, `2875`: page break lines and blank lines.
- `rfc3550.txt:1925` — the section heading, no statement.
- `rfc3550.txt:1952-1956` — a pointer to the next sections and to Section 7: no rule.
- `rfc3550.txt:1962-1966`, `2018-2022`, `2074-2078`, `2130-2134`, `2186-2190`, `2242-2246`, `2298-2302` — page footers, form feeds and page headers.
- `rfc3550.txt:1967-2003` — the heading and the ASCII diagram of the SR packet. The fields of the diagram are in SR-3 to SR-50.
- `rfc3550.txt:2029-2032` — a rationale for padding (encryption algorithms with fixed block size, the compound packet encrypted as a whole). The rule itself is in SR-5.
- `rfc3550.txt:2035-2038` — a rationale for the padding rule (header validity checks, early implementations).
- `rfc3550.txt:2049-2052` — a rationale for the offset of one in the length field.
- `rfc3550.txt:2065-2067` — the purpose of the NTP timestamp (round-trip measurement).
- `rfc3550.txt:2085-2088` — a note on the difference between relative and absolute timestamps until 2036.
- `rfc3550.txt:2098-2100` — a note that the RTP timestamp of an SR is mostly not equal to the timestamp of an adjacent data packet. The rule is in SR-21.
- `rfc3550.txt:2117-2118` — a remark that the octet count can serve to estimate the average payload data rate.
- `rfc3550.txt:2125` — the lead-in "These statistics are:" of the list of fields.
- `rfc3550.txt:2144-2147` and the clause "An implementation is shown in Appendix A.3" — a pointer to the appendix.
- `rfc3550.txt:2148-2150` — a note that a receiver cannot tell whether packets were lost after the last one received.
- `rfc3550.txt:2163-2164` — a pointer to Appendix A.3.
- `rfc3550.txt:2171-2173` — a note that different receivers of one session generate different sequence number extensions.
- `rfc3550.txt:2214-2219` — a rationale for the jitter gain of 1/16, a pointer to the sample implementation in Appendix A.8 and a pointer to Section 6.4.4.
- `rfc3550.txt:2238-2250`, `2252-2253` and the figure `2255-2273` — an explanation and a worked example of the round-trip computation, and a remark on the use of the delay to cluster receivers. The rule is in SR-50.
- `rfc3550.txt:2274-2297` — blank lines.
- Lines with a keyword of RFC 2119 are all in an entry, none in this list.
- `rfc3550.txt:2303-2330`: title of §6.4.2 and the RR figure. The fields come from the text of §6.4.2 and from the SR entries.
- `rfc3550.txt:2341-2342`: title of §6.4.3.
- `rfc3550.txt:2349` and `2359-2361`: the two reasons for the extension method (fewer octets, simpler parsing). They are rationale and state no rule.
- `rfc3550.txt:2350-2358` and `2406-2414`, `2462-2468`: page break furniture (author line, form feed, header line) and blank lines.
- `rfc3550.txt:2373`: title of §6.4.4.
- `rfc3550.txt:2375-2393`: expectation of use of the reports, and the reason for cumulative counts and the NTP timestamp. Rationale, no rule.
- `rfc3550.txt:2395`: "An example calculation is the packet loss rate over the interval between two reception reports." Introduction of the example. The steps are in ANA-1 to ANA-6.
- `rfc3550.txt:2428-2429` and `2430-2434`: reason why the fraction lost field gets more important in large sessions. Rationale.
- `rfc3550.txt:2437-2441` ("Packet loss tracks persistent congestion ... not intended to be taken quantitatively"): informative remarks on the use of the jitter field.
- `rfc3550.txt:2441-2444`: statement that the jitter field is for comparison across reports. Intent, no rule on a participant.
- `rfc3550.txt:2416-2417`: example of 1 of 5 and 200 of 1000 lost packets.
- `rfc3550.txt:2448-2473`: discussion of how the delay before transmission affects the jitter. Explanation and examples, no rule.
- `rfc3550.txt:2475`, `rfc3550.txt:2559`, `rfc3550.txt:2658`, `rfc3550.txt:2675`, `rfc3550.txt:2695`, `rfc3550.txt:2707`, `rfc3550.txt:2724`, `rfc3550.txt:2751`, `rfc3550.txt:2781`: section headings.
- `rfc3550.txt:2477-2491`, `rfc3550.txt:2561-2565`, `rfc3550.txt:2660-2664`, `rfc3550.txt:2677-2681`, `rfc3550.txt:2697-2701`, `rfc3550.txt:2709-2713`, `rfc3550.txt:2726-2730`, `rfc3550.txt:2753-2757`, `rfc3550.txt:2783-2789`: ASCII diagrams. The fields are cataloged from the text. The type codes of CNAME to PRIV are taken from the figure lines in the entries CNAME-1 and ITEM-1 to ITEM-26.
- `rfc3550.txt:2476`, `rfc3550.txt:2492`, `rfc3550.txt:2496`, `rfc3550.txt:2507`, `rfc3550.txt:2515-2526`, `rfc3550.txt:2530`, `rfc3550.txt:2543`, `rfc3550.txt:2550`, `rfc3550.txt:2558`: blank lines, page footers, form feeds and page headers.
- `rfc3550.txt:2495-2496`: the sentence "The items are described individually in subsequent sections." It points to later sections and states no rule.
- `rfc3550.txt:2551`: the sentence "The SDES items currently defined are described in the next sections." It states no rule.
- `rfc3550.txt:2566`, `rfc3550.txt:2574-2582`, `rfc3550.txt:2585`, `rfc3550.txt:2589`, `rfc3550.txt:2592`, `rfc3550.txt:2614`, `rfc3550.txt:2619`, `rfc3550.txt:2624`, `rfc3550.txt:2630-2638`, `rfc3550.txt:2645`, `rfc3550.txt:2657`: blank lines, the introduction "The CNAME identifier has the following properties:", page footers, form feeds and page headers.
- `rfc3550.txt:2608-2611`: "Other address types are expected to have ASCII representations that are mutually unique. The fully qualified domain name is more convenient ..." is rationale and an informative note.
- `rfc3550.txt:2615-2618`: examples of CNAME values.
- `rfc3550.txt:2622-2623`: the sentence "The host name is not necessarily identical to the one in the participant's electronic mail address." is an informative note.
- `rfc3550.txt:2625-2627`: "This syntax will not provide unique identifiers for each source if an application permits a user to generate multiple sources from one host." is an informative note. The consequence is in CNAME-12.
- `rfc3550.txt:2639-2644`: the explanation that independently created CNAMEs may differ, and that a coordination tool may configure them. It is rationale with no firm rule.
- `rfc3550.txt:2646-2652`: "Application writers should be aware that private network address assignments ..." is a warning to writers and rationale. The rule that follows is in CNAME-13 and CNAME-14.
- `rfc3550.txt:2665`, `rfc3550.txt:2682`, `rfc3550.txt:2686-2694`, `rfc3550.txt:2696`, `rfc3550.txt:2702`, `rfc3550.txt:2706`, `rfc3550.txt:2714`, `rfc3550.txt:2723`, `rfc3550.txt:2725`, `rfc3550.txt:2731`, `rfc3550.txt:2737-2750`, `rfc3550.txt:2752`, `rfc3550.txt:2758`, `rfc3550.txt:2770`, `rfc3550.txt:2780`, `rfc3550.txt:2782`, `rfc3550.txt:2790`, `rfc3550.txt:2800-2806`, `rfc3550.txt:2810`, `rfc3550.txt:2816`, `rfc3550.txt:2822`: blank lines, page footers, form feeds and page headers.
- `rfc3550.txt:2704-2705`: the example "+1 908 555 1212".
- `rfc3550.txt:2715-2719`: the examples of the degree of detail of LOC.
- `rfc3550.txt:2733-2735`: the use of TOOL for debugging, and the comparison with SMTP headers. It is rationale.
- `rfc3550.txt:2763`: the example of the talk title for NOTE, which is an example.
- `rfc3550.txt:2820-2821`: "This simplifies use and increases transmission efficiency." is rationale.
