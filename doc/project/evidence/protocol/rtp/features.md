# RTP — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RTP-F-*` · **Stands on:** [standards.md](standards.md), [rfc3550/catalog.md](../../standard/rfc3550/catalog.md), [rfc3551/catalog.md](../../standard/rfc3551/catalog.md)

Step 4 artifact of the standards test workflow. The catalogs are flat, fine-grained, and per document. This document is the high-level view above them: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalogs.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/rtp/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/rtp/conformance.md).

The feature list comes from the standard texts only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/rtp/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

RFC 3550 states the fields of its packets and the computations of its reports mostly without a keyword of RFC 2119, so the "only path" reason decides the level of the header layout, the sequence number, the BYE packet and the payload types. A feature that is an option of the application or of a monitor as a whole takes the level of the sentence that makes it so. A feature takes the IDs of the document that it comes from; an ID without a document prefix in a list continues the prefix of the ID before it. The core statements of a feature are the rules that the feature cannot work without.

## Index

| ID | Feature |
| --- | --- |
| [RTP-F-HEADER-LAYOUT](#rtp-f-header-layout) | An RTP packet has a fixed header of twelve octets: the version 2, the bits P, X and M, the CSRC count, the payload type, the sequence number, the timestamp and the SSRC, followed by a CSRC list of CC entries. |
| [RTP-F-PAYLOAD-TYPE-AND-MARKER](#rtp-f-payload-type-and-marker) | The payload type identifies the format of the payload, a profile defines the marker bit and the mapping of payload types, and a receiver ignores packets of a payload type that it does not understand. |
| [RTP-F-SEQUENCE-NUMBER](#rtp-f-sequence-number) | The sender increments the sequence number by one for each RTP data packet, from a random initial value. |
| [RTP-F-TIMESTAMP](#rtp-f-timestamp) | The timestamp reflects the sampling instant of the first octet of the payload, from a clock that increments monotonically and linearly, with a random initial value; packets generated at once have equal timestamps. |
| [RTP-F-SSRC-AND-CSRC](#rtp-f-ssrc-and-csrc) | The SSRC identifies the synchronization source of a packet and is chosen at random; every implementation detects and resolves SSRC collisions; the CSRC list names the contributing sources that a mixer inserts. |
| [RTP-F-SESSION-MULTIPLEXING](#rtp-f-session-multiplexing) | Each medium has an RTP session of its own, multiplexed by the destination transport address; a sender does not mix payload types of different media in one session. |
| [RTP-F-HEADER-EXTENSION-AND-PROFILE](#rtp-f-header-extension-and-profile) | A profile may tailor the RTP header, and a sender that sets X appends exactly one header extension with a profile-defined field and a length in 32-bit words. |
| [RTP-F-COMPOUND-PACKET](#rtp-f-compound-packet) | A participant sends RTCP packets only in compound packets of at least two packets, which begin with an SR or an RR, include an SDES packet with a CNAME, and end with a BYE when it leaves. |
| [RTP-F-RTCP-ENCRYPTION](#rtp-f-rtcp-encryption) | An encrypted compound RTCP packet begins with a random 32-bit prefix that the participant draws again for each packet, and its padding is in the last packet. |
| [RTP-F-REPORT-SUBSETS](#rtp-f-report-subsets) | A participant sends one compound RTCP packet per report interval, and when its report blocks do not fit, it reports a subset in each interval, round-robin. |
| [RTP-F-REPORT-PACKETS](#rtp-f-report-packets) | An active sender sends an SR, of the type 200 with a sender information section, and another participant an RR, of the type 201 without it; each holds one report block for each source heard since the last report, and an empty RR begins a compound packet without data. |
| [RTP-F-SENDER-INFO](#rtp-f-sender-info) | The sender information of an SR holds the NTP timestamp of the sending time, the RTP timestamp of the same instant with the offset of the data timestamps, and the counts of the RTP data packets and payload octets sent. |
| [RTP-F-REPORT-BLOCK](#rtp-f-report-block) | A report block holds the SSRC of the source, the fraction lost and the cumulative number lost, the extended highest sequence number, the interarrival jitter by the formula of §6.4.1, and LSR and DLSR of the last SR. |
| [RTP-F-REPORT-EXTENSIONS](#rtp-f-report-extensions) | A profile that needs more information in the reports defines an extension section at the end of the SR or RR. |
| [RTP-F-REPORT-ANALYSIS](#rtp-f-report-analysis) | A monitor gets the loss, the loss rate, the data rate and the payload size of an interval from two consecutive reports, and the fraction lost of consecutive reports agrees with their counts. |
| [RTP-F-SDES-PACKET](#rtp-f-sdes-packet) | An SDES packet, of the type 202, holds one chunk per source, each with its SSRC and a list of items that ends with a null octet and is padded to 32 bits; only the CNAME item is mandatory. |
| [RTP-F-CNAME](#rtp-f-cname) | Each participant includes a CNAME item, of the type 1, that binds its SSRC to a constant identifier, unique in the session, of the form user@host. |
| [RTP-F-OTHER-SDES-ITEMS](#rtp-f-other-sdes-items) | A participant may send the items NAME, EMAIL, PHONE, LOC, TOOL, NOTE and PRIV, with their type codes and rules. |
| [RTP-F-BYE](#rtp-f-bye) | A BYE packet, of the type 203, holds the count and the SSRC or CSRC identifiers of the sources that leave, and may carry a reason; it is the last packet that a participant sends with that SSRC. |
| [RTP-F-AV-PAYLOAD-TYPES](#rtp-f-av-payload-types) | The AV profile defines static payload types for the PT field, with a media type for each, and payload types 96 to 127 for dynamic use. |
| [RTP-F-PAYLOAD-TYPE-10](#rtp-f-payload-type-10) | Payload type 10 is L16 audio with a clock rate of 44,100 Hz and 2 channels. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [RTP-F-HEADER-LAYOUT](#rtp-f-header-layout) | mandatory | RFC 3550 §5.1 | RFC3550-HDR-1, HDR-2, HDR-4, HDR-11 |
| [RTP-F-PAYLOAD-TYPE-AND-MARKER](#rtp-f-payload-type-and-marker) | mandatory | RFC 3550 §5.1 | RFC3550-HDR-16, HDR-21 |
| [RTP-F-SEQUENCE-NUMBER](#rtp-f-sequence-number) | mandatory | RFC 3550 §5.1 | RFC3550-HDR-23, HDR-25 |
| [RTP-F-TIMESTAMP](#rtp-f-timestamp) | mandatory | RFC 3550 §5.1 | RFC3550-HDR-28, HDR-29, HDR-34, HDR-35 |
| [RTP-F-SSRC-AND-CSRC](#rtp-f-ssrc-and-csrc) | mandatory | RFC 3550 §5.1 | RFC3550-HDR-44, HDR-45, HDR-46 |
| [RTP-F-SESSION-MULTIPLEXING](#rtp-f-session-multiplexing) | mandatory | RFC 3550 §5.2; RFC 3551 §6 | RFC3550-MUX-2, MUX-4, RFC3551-PT-9 |
| [RTP-F-HEADER-EXTENSION-AND-PROFILE](#rtp-f-header-extension-and-profile) | mandatory | RFC 3550 §5.3, §5.3.1 | RFC3550-PROF-10, PROF-11, PROF-13 |
| [RTP-F-COMPOUND-PACKET](#rtp-f-compound-packet) | mandatory | RFC 3550 §6.1 | RFC3550-RTCPF-5, RTCPF-8, RTCPF-10, RTCPF-14, RTCPF-15, RTCPF-18 |
| [RTP-F-RTCP-ENCRYPTION](#rtp-f-rtcp-encryption) | mandatory | RFC 3550 §6.1 | RFC3550-RTCPF-11, RTCPF-12 |
| [RTP-F-REPORT-SUBSETS](#rtp-f-report-subsets) | optional | RFC 3550 §6.1, §6.4 | RFC3550-RTCPF-23, RTCPF-24, RTCPF-25 |
| [RTP-F-REPORT-PACKETS](#rtp-f-report-packets) | mandatory | RFC 3550 §6.4, §6.4.1, §6.4.2 | RFC3550-REP-3, SR-3, SR-9, SR-10, SR-12, RR-1, RR-4 |
| [RTP-F-SENDER-INFO](#rtp-f-sender-info) | mandatory | RFC 3550 §6.4.1 | RFC3550-SR-13, SR-19, SR-21, SR-22, SR-24 |
| [RTP-F-REPORT-BLOCK](#rtp-f-report-block) | mandatory | RFC 3550 §6.4.1 | RFC3550-SR-29, SR-31, SR-35, SR-37, SR-38, SR-43, SR-45, SR-46, SR-48 |
| [RTP-F-REPORT-EXTENSIONS](#rtp-f-report-extensions) | optional | RFC 3550 §6.4.3 | RFC3550-REPX-1, REPX-2 |
| [RTP-F-REPORT-ANALYSIS](#rtp-f-report-analysis) | optional | RFC 3550 §6.4.4 | RFC3550-ANA-1, ANA-2, ANA-4 |
| [RTP-F-SDES-PACKET](#rtp-f-sdes-packet) | mandatory | RFC 3550 §6.5 | RFC3550-SDES-3, SDES-4, SDES-14, SDES-16, SDES-19 |
| [RTP-F-CNAME](#rtp-f-cname) | mandatory | RFC 3550 §6.5.1 | RFC3550-CNAME-1, CNAME-2, CNAME-3 |
| [RTP-F-OTHER-SDES-ITEMS](#rtp-f-other-sdes-items) | optional | RFC 3550 §6.5.2 to §6.5.8 | RFC3550-ITEM-1, ITEM-7, ITEM-10, ITEM-12, ITEM-15, ITEM-18, ITEM-26 |
| [RTP-F-BYE](#rtp-f-bye) | mandatory | RFC 3550 §6.6 | RFC3550-BYE-3, BYE-4 |
| [RTP-F-AV-PAYLOAD-TYPES](#rtp-f-av-payload-types) | mandatory | RFC 3551 §6 | RFC3551-PT-1, PT-8 |
| [RTP-F-PAYLOAD-TYPE-10](#rtp-f-payload-type-10) | mandatory | RFC 3551 §6 | RFC3551-PT-12 |

## RTP-F-HEADER-LAYOUT

**An RTP packet has a fixed header of twelve octets: the version 2, the bits P, X and M, the CSRC count, the payload type, the sequence number, the timestamp and the SSRC, followed by a CSRC list of CC entries.**

- **Sources** — RFC 3550 §5.1.
- **Level** — mandatory (reason: only path). §5.1 gives the one layout of the RTP header.
- **Description** — The padding count is the last octet of the padding.
- **Checks** — core: RFC3550-HDR-1, HDR-2, HDR-4, HDR-11. Supporting: RFC3550-HDR-3, HDR-5, HDR-6, HDR-7, HDR-8, HDR-9, HDR-10, HDR-12, HDR-15, HDR-22, HDR-27, HDR-43, HDR-48, HDR-50.

## RTP-F-PAYLOAD-TYPE-AND-MARKER

**The payload type identifies the format of the payload, a profile defines the marker bit and the mapping of payload types, and a receiver ignores packets of a payload type that it does not understand.**

- **Sources** — RFC 3550 §5.1.
- **Level** — mandatory (reason: keyword). RFC3550-HDR-21 has the strength "must": "A receiver MUST ignore packets with payload types that it does not understand." (`rfc3550.txt:753-754`).
- **Description** — A source may change the payload type during a session.
- **Checks** — core: RFC3550-HDR-16, HDR-21. Supporting: RFC3550-HDR-13, HDR-14, HDR-17, HDR-18, HDR-19, HDR-20.

## RTP-F-SEQUENCE-NUMBER

**The sender increments the sequence number by one for each RTP data packet, from a random initial value.**

- **Sources** — RFC 3550 §5.1.
- **Level** — mandatory (reason: only path). §5.1 gives the one rule of the sequence number.
- **Description** — A receiver uses the sequence number to detect loss and to restore the order.
- **Checks** — core: RFC3550-HDR-23, HDR-25. Supporting: RFC3550-HDR-24, HDR-26.

## RTP-F-TIMESTAMP

**The timestamp reflects the sampling instant of the first octet of the payload, from a clock that increments monotonically and linearly, with a random initial value; packets generated at once have equal timestamps.**

- **Sources** — RFC 3550 §5.1.
- **Level** — mandatory (reason: keyword). RFC3550-HDR-29 has the strength "must": "The sampling instant MUST be derived from a clock that increments monotonically and linearly in time to allow synchronization and jitter calculations (see Secti…" (`rfc3550.txt:768-770`).
- **Description** — The SR packets pair the RTP timestamp with a reference clock.
- **Checks** — core: RFC3550-HDR-28, HDR-29, HDR-34, HDR-35. Supporting: RFC3550-HDR-30, HDR-31, HDR-32, HDR-33, HDR-36, HDR-37, HDR-38, HDR-39, HDR-40, HDR-41, HDR-42.

## RTP-F-SSRC-AND-CSRC

**The SSRC identifies the synchronization source of a packet and is chosen at random; every implementation detects and resolves SSRC collisions; the CSRC list names the contributing sources that a mixer inserts.**

- **Sources** — RFC 3550 §5.1.
- **Level** — mandatory (reason: keyword). RFC3550-HDR-46 has the strength "must": "all RTP implementations must be prepared to detect and resolve collisions." (`rfc3550.txt:864-865`).
- **Description** — A source that changes its transport address chooses a new SSRC.
- **Checks** — core: RFC3550-HDR-44, HDR-45, HDR-46. Supporting: RFC3550-HDR-47, HDR-49, HDR-51, HDR-52.

## RTP-F-SESSION-MULTIPLEXING

**Each medium has an RTP session of its own, multiplexed by the destination transport address; a sender does not mix payload types of different media in one session.**

- **Sources** — RFC 3550 §5.2; RFC 3551 §6.
- **Level** — mandatory (reason: keyword). RFC3551-PT-9 has the strength "must not": "Payload types of different media types SHALL NOT be interleaved or multiplexed within a single RTP session," (`rfc3551.txt:1782-1784`).
- **Description** — Several sources of one medium can share one session with different SSRCs.
- **Checks** — core: RFC3550-MUX-2, MUX-4, RFC3551-PT-9. Supporting: RFC3550-MUX-1, MUX-3, MUX-5, MUX-6, RFC3551-PT-10.

## RTP-F-HEADER-EXTENSION-AND-PROFILE

**A profile may tailor the RTP header, and a sender that sets X appends exactly one header extension with a profile-defined field and a length in 32-bit words.**

- **Sources** — RFC 3550 §5.3, §5.3.1.
- **Level** — mandatory (reason: keyword). RFC3550-PROF-10 has the strength "must": "If the X bit in the RTP header is one, a variable-length header extension MUST be appended to the RTP header, following the CSRC list if present." (`rfc3550.txt:1032-1034`).
- **Description** — RFC 3550 defines no header extension itself.
- **Checks** — core: RFC3550-PROF-10, PROF-11, PROF-13. Supporting: RFC3550-PROF-1, PROF-2, PROF-3, PROF-4, PROF-5, PROF-6, PROF-7, PROF-8, PROF-9, PROF-12, PROF-14, PROF-15.

## RTP-F-COMPOUND-PACKET

**A participant sends RTCP packets only in compound packets of at least two packets, which begin with an SR or an RR, include an SDES packet with a CNAME, and end with a BYE when it leaves.**

- **Sources** — RFC 3550 §6.1.
- **Level** — mandatory (reason: keyword). RFC3550-RTCPF-8 has the strength "must (the report packet), should (the frequency of the statistics)": "Reception statistics (in SR or RR) should be sent as often as bandwidth constraints will allow to maximize the resolution of the statistics, therefore each peri…" (`rfc3550.txt:1183-1186`).
- **Description** — A receiver processes each packet of a compound packet on its own.
- **Checks** — core: RFC3550-RTCPF-5, RTCPF-8, RTCPF-10, RTCPF-14, RTCPF-15, RTCPF-18. Supporting: RFC3550-RTCPF-1, RTCPF-2, RTCPF-3, RTCPF-4, RTCPF-6, RTCPF-7, RTCPF-9, RTCPF-13, RTCPF-16, RTCPF-17, RTCPF-19, RTCPF-20, RTCPF-21, RTCPF-22, RTCPF-27, RTCPF-28, RTCPF-29.

## RTP-F-RTCP-ENCRYPTION

**An encrypted compound RTCP packet begins with a random 32-bit prefix that the participant draws again for each packet, and its padding is in the last packet.**

- **Sources** — RFC 3550 §6.1.
- **Level** — mandatory (reason: keyword). RFC3550-RTCPF-11 has the strength "must": "Encryption prefix: If and only if the compound packet is to be encrypted according to the method in Section 9.1, it MUST be prefixed by a random 32-bit quantity" (`rfc3550.txt:1203-1205`).
- **Description** — The encryption itself is in §9.1, outside the in-scope set.
- **Checks** — core: RFC3550-RTCPF-11, RTCPF-12.

## RTP-F-REPORT-SUBSETS

**A participant sends one compound RTCP packet per report interval, and when its report blocks do not fit, it reports a subset in each interval, round-robin.**

- **Sources** — RFC 3550 §6.1, §6.4.
- **Level** — optional (reason: keyword of the mechanism). the rules of the subsets are "SHOULD" (RFC 3550 §6.1).
- **Description** — Translators and mixers combine the RTCP packets of the sources that they forward.
- **Checks** — core: RFC3550-RTCPF-23, RTCPF-24, RTCPF-25. Supporting: RFC3550-RTCPF-26, REP-7, REP-8, REP-9.

## RTP-F-REPORT-PACKETS

**An active sender sends an SR, of the type 200 with a sender information section, and another participant an RR, of the type 201 without it; each holds one report block for each source heard since the last report, and an empty RR begins a compound packet without data.**

- **Sources** — RFC 3550 §6.4, §6.4.1, §6.4.2.
- **Level** — mandatory (reason: keyword). RFC3550-RR-4 has the strength "must": "An empty RR packet (RC = 0) MUST be put at the head of a compound RTCP packet when there is no data transmission or reception to report." (`rfc3550.txt:2337-2339`).
- **Description** — The padding of a compound packet is in its last packet only.
- **Checks** — core: RFC3550-REP-3, SR-3, SR-9, SR-10, SR-12, RR-1, RR-4. Supporting: RFC3550-REP-1, REP-2, REP-4, REP-5, REP-6, SR-1, SR-2, SR-4, SR-5, SR-6, SR-7, SR-8, SR-11, SR-26, SR-27, RR-2, RR-3.

## RTP-F-SENDER-INFO

**The sender information of an SR holds the NTP timestamp of the sending time, the RTP timestamp of the same instant with the offset of the data timestamps, and the counts of the RTP data packets and payload octets sent.**

- **Sources** — RFC 3550 §6.4.1.
- **Level** — mandatory (reason: keyword). RFC3550-SR-21 has the strength "must": "Rather, it MUST be calculated from the corresponding NTP timestamp using the relationship between the RTP timestamp counter and real time as maintained by perio…" (`rfc3550.txt:2100-2104`).
- **Description** — The counts start again when the sender changes its SSRC.
- **Checks** — core: RFC3550-SR-13, SR-19, SR-21, SR-22, SR-24. Supporting: RFC3550-SR-14, SR-15, SR-16, SR-17, SR-18, SR-20, SR-23, SR-25.

## RTP-F-REPORT-BLOCK

**A report block holds the SSRC of the source, the fraction lost and the cumulative number lost, the extended highest sequence number, the interarrival jitter by the formula of §6.4.1, and LSR and DLSR of the last SR.**

- **Sources** — RFC 3550 §6.4.1.
- **Level** — mandatory (reason: keyword). RFC3550-SR-45 has the strength "must": "The jitter calculation MUST conform to the formula specified here in order to allow profile-independent monitors to make valid interpretations of reports coming…" (`rfc3550.txt:2211-2213`).
- **Description** — The source computes the round-trip time from LSR and DLSR.
- **Checks** — core: RFC3550-SR-29, SR-31, SR-35, SR-37, SR-38, SR-43, SR-45, SR-46, SR-48. Supporting: RFC3550-SR-28, SR-30, SR-32, SR-33, SR-34, SR-36, SR-39, SR-40, SR-41, SR-42, SR-44, SR-47, SR-49, SR-50.

## RTP-F-REPORT-EXTENSIONS

**A profile that needs more information in the reports defines an extension section at the end of the SR or RR.**

- **Sources** — RFC 3550 §6.4.3.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC3550-REPX-1 has "should".
- **Description** — An RR has no sender information in the extension.
- **Checks** — core: RFC3550-REPX-1, REPX-2. Supporting: RFC3550-REPX-3, REPX-4, REPX-5.

## RTP-F-REPORT-ANALYSIS

**A monitor gets the loss, the loss rate, the data rate and the payload size of an interval from two consecutive reports, and the fraction lost of consecutive reports agrees with their counts.**

- **Sources** — RFC 3550 §6.4.4.
- **Level** — optional (reason: keyword of the mechanism). the analysis is for a monitor, and the agreement of two reports is a "SHOULD" (RFC 3550 §6.4.4).
- **Description** — All receivers compute the jitter by the same formula.
- **Checks** — core: RFC3550-ANA-1, ANA-2, ANA-4. Supporting: RFC3550-ANA-3, ANA-5, ANA-6, ANA-7, ANA-8, ANA-9, ANA-10, ANA-11, ANA-12, ANA-13.

## RTP-F-SDES-PACKET

**An SDES packet, of the type 202, holds one chunk per source, each with its SSRC and a list of items that ends with a null octet and is padded to 32 bits; only the CNAME item is mandatory.**

- **Sources** — RFC 3550 §6.5.
- **Level** — mandatory (reason: keyword). RFC3550-SDES-14 has the strength "must": "The list of items in each chunk MUST be terminated by one or more null octets, the first of which is interpreted as an item type of zero to denote the end of th…" (`rfc3550.txt:2535-2537`).
- **Description** — The text of an item is UTF-8, at most 255 octets, without a null terminator.
- **Checks** — core: RFC3550-SDES-3, SDES-4, SDES-14, SDES-16, SDES-19. Supporting: RFC3550-SDES-1, SDES-2, SDES-5, SDES-6, SDES-7, SDES-8, SDES-9, SDES-10, SDES-11, SDES-12, SDES-13, SDES-15, SDES-17, SDES-18, SDES-20, SDES-21, SDES-22, SDES-23, SDES-24.

## RTP-F-CNAME

**Each participant includes a CNAME item, of the type 1, that binds its SSRC to a constant identifier, unique in the session, of the form user@host.**

- **Sources** — RFC 3550 §6.5.1.
- **Level** — mandatory (reason: keyword). RFC3550-CNAME-2 has the strength "must": "Because the randomly allocated SSRC identifier may change if a conflict is discovered or if a program is restarted, the CNAME item MUST be included to provide t…" (`rfc3550.txt:2569-2573`).
- **Description** — The host part is the domain name or the address of the sending host.
- **Checks** — core: RFC3550-CNAME-1, CNAME-2, CNAME-3. Supporting: RFC3550-CNAME-4, CNAME-5, CNAME-6, CNAME-7, CNAME-8, CNAME-9, CNAME-10, CNAME-11, CNAME-12, CNAME-13, CNAME-14.

## RTP-F-OTHER-SDES-ITEMS

**A participant may send the items NAME, EMAIL, PHONE, LOC, TOOL, NOTE and PRIV, with their type codes and rules.**

- **Sources** — RFC 3550 §6.5.2 to §6.5.8.
- **Level** — optional (reason: keyword of the mechanism). each of these items is a "may" of the application (RFC 3550 §6.1, §6.5).
- **Description** — The NOTE item carries transient messages.
- **Checks** — core: RFC3550-ITEM-1, ITEM-7, ITEM-10, ITEM-12, ITEM-15, ITEM-18, ITEM-26. Supporting: RFC3550-ITEM-2, ITEM-3, ITEM-4, ITEM-5, ITEM-6, ITEM-8, ITEM-9, ITEM-11, ITEM-13, ITEM-14, ITEM-16, ITEM-17, ITEM-19, ITEM-20, ITEM-21, ITEM-22, ITEM-23, ITEM-24, ITEM-25, ITEM-27, ITEM-28, ITEM-29, ITEM-30, ITEM-31, ITEM-32, ITEM-33, ITEM-34, ITEM-35, ITEM-36.

## RTP-F-BYE

**A BYE packet, of the type 203, holds the count and the SSRC or CSRC identifiers of the sources that leave, and may carry a reason; it is the last packet that a participant sends with that SSRC.**

- **Sources** — RFC 3550 §6.6.
- **Level** — mandatory (reason: only path). §6.6 gives the one packet by which a source leaves.
- **Description** — A mixer forwards a BYE with its identifiers unchanged.
- **Checks** — core: RFC3550-BYE-3, BYE-4. Supporting: RFC3550-BYE-1, BYE-2, BYE-5, BYE-6, BYE-7, BYE-8, BYE-9, BYE-10, BYE-11, BYE-12.

## RTP-F-AV-PAYLOAD-TYPES

**The AV profile defines static payload types for the PT field, with a media type for each, and payload types 96 to 127 for dynamic use.**

- **Sources** — RFC 3551 §6.
- **Level** — mandatory (reason: only path). §6 gives the one table of static payload types of the profile.
- **Description** — Some payload types are reserved, so that RTCP and RTP packets can be told apart.
- **Checks** — core: RFC3551-PT-1, PT-8. Supporting: RFC3551-PT-2, PT-3, PT-4, PT-5, PT-6, PT-7, PT-11.

## RTP-F-PAYLOAD-TYPE-10

**Payload type 10 is L16 audio with a clock rate of 44,100 Hz and 2 channels.**

- **Sources** — RFC 3551 §6.
- **Level** — mandatory (reason: only path). Table 4 gives the one definition of payload type 10.
- **Description** — The encoding L16 is defined in §4.5.11, outside the in-scope set.
- **Checks** — core: RFC3551-PT-12.

## Coverage of the catalog entries

Every one of the 281 entries of the two catalogs is in exactly one feature above, as core or as supporting: 269 of RFC 3550, 12 of RFC 3551.
