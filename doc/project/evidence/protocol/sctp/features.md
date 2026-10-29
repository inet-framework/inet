# SCTP — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `SCTP-F-*` · **Stands on:** [standards.md](standards.md), [rfc9260/catalog.md](../../standard/rfc9260/catalog.md)

Step 4 artifact of the standards test workflow. The catalog is flat, fine-grained, and per document. This document is the high-level view above it: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalog.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/sctp/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/sctp/conformance.md).

The feature list comes from the standard text only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/sctp/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

RFC 9260 writes its rules with the keywords of RFC 2119 in capitals, so the keyword decides almost every level. Two features take the "only path" reason: the retransmission timer, whose rules are descriptions, and the format of an error cause. The core statements of a feature are the rules that the feature cannot work without; a rule that holds only in a fault or for a timer is core where the feature is about that fault or that timer.

## Index

| ID | Feature |
| --- | --- |
| [SCTP-F-PACKET-FORMAT](#sctp-f-packet-format) | An SCTP packet is a common header — source port, destination port, Verification Tag, checksum — followed by chunks; each chunk and each parameter is a type, a length and a value, padded with zero octets to a multiple of 4. |
| [SCTP-F-UNRECOGNIZED-TYPES](#sctp-f-unrecognized-types) | The upper two bits of an unrecognized chunk type or parameter type tell the receiver to stop or skip, and whether to report it; the reports travel in an INIT ACK or an ERROR chunk. |
| [SCTP-F-CHECKSUM](#sctp-f-checksum) | The sender puts the CRC32c of the whole packet, computed with the Checksum field set to 0, into the Checksum field; the receiver computes it again and treats a packet with another value as invalid. |
| [SCTP-F-DATA-CHUNK](#sctp-f-data-chunk) | A DATA chunk has the type 0, the flags I, U, B and E, a length of 16 plus the user data, a TSN, a Stream Identifier, a Stream Sequence Number and a Payload Protocol Identifier, and carries at least one octet of user data. |
| [SCTP-F-INIT-CHUNK](#sctp-f-init-chunk) | An INIT chunk carries the Initiate Tag (not 0), a_rwnd (at least 1500), the Number of Outbound Streams and of Inbound Streams (not 0), the Initial TSN, and then its parameters; it holds no Host Name Address parameter. |
| [SCTP-F-INIT-ACK-CHUNK](#sctp-f-init-ack-chunk) | An INIT ACK chunk carries the same fixed fields as an INIT chunk, with a Number of Outbound Streams not above the MIS of the INIT chunk, and the State Cookie as a mandatory parameter. |
| [SCTP-F-SETUP-VALIDATION](#sctp-f-setup-validation) | The receiver of an INIT or INIT ACK chunk with an invalid field — an Initiate Tag of 0, an a_rwnd below 1500, a stream count of 0, a Host Name Address — discards it or answers with an ABORT chunk, and changes no existing association. |
| [SCTP-F-ASSOCIATION-SETUP](#sctp-f-association-setup) | Endpoint A sends an INIT chunk, endpoint Z answers with an INIT ACK chunk that holds a State Cookie, A returns the cookie in a COOKIE ECHO chunk, and Z answers with a COOKIE ACK chunk; no DATA chunk precedes the COOKIE ECHO chunk, and the first DATA chunk is acknowledged at once. |
| [SCTP-F-STATE-COOKIE](#sctp-f-state-cookie) | The State Cookie holds all the state of the association and a MAC; the receiver of a COOKIE ECHO chunk checks the MAC, the ports, the tag and the lifespan, discards a cookie that fails, and reports an expired one with a Stale Cookie error. |
| [SCTP-F-SETUP-TIMERS](#sctp-f-setup-timers) | The T1-init and T1-cookie timers repeat the INIT and the COOKIE ECHO chunks by the rules of the retransmission timer, until an answer arrives or Max.Init.Retransmits is reached. |
| [SCTP-F-DUPLICATE-SETUP](#sctp-f-duplicate-setup) | An endpoint that gets an INIT, INIT ACK, COOKIE ECHO or COOKIE ACK chunk that it does not expect handles it by the rules of §5.2: a collision of two INIT chunks, a restart of the peer, and the cases of Table 12. |
| [SCTP-F-VERIFICATION-TAGS](#sctp-f-verification-tags) | Each packet carries the Initiate Tag of its receiver as the Verification Tag, except a packet with an INIT chunk (tag 0) and the cases with the T bit; the tag does not change during the association, and a new association gets a new random tag. |
| [SCTP-F-STREAMS](#sctp-f-streams) | Each endpoint uses the smaller of its own number of outbound streams and the MIS of its peer; every DATA chunk carries a valid Stream Identifier, and the Stream Sequence Number of each stream starts at 0 and increases by 1 for each ordered message. |
| [SCTP-F-ADDRESSES](#sctp-f-addresses) | The IP Address parameters of an INIT or INIT ACK chunk, with the source port, are the transport addresses of its sender; without them, the source address of the datagram is the only one; the receiver uses only these addresses as destinations. |
| [SCTP-F-PATH-VERIFICATION](#sctp-f-path-verification) | An endpoint probes each UNCONFIRMED address of its peer with HEARTBEAT chunks that carry a random nonce, sends no other chunk to it until a HEARTBEAT ACK chunk returns the nonce, and answers each HEARTBEAT chunk with a HEARTBEAT ACK chunk that returns its Heartbeat Information. |
| [SCTP-F-DATA-TRANSFER](#sctp-f-data-transfer) | An endpoint sends and accepts DATA chunks only in the states of an established association, sends no new data beyond the window of its peer or the congestion window, sends the retransmissions first, and limits a burst. |
| [SCTP-F-ACKNOWLEDGEMENT](#sctp-f-acknowledgement) | The data receiver acknowledges each valid DATA chunk in a SACK chunk whose Cumulative TSN Ack is the last TSN received in sequence, at least for every second packet and within 200 ms, and with its current a_rwnd. |
| [SCTP-F-GAP-REPORTS](#sctp-f-gap-reports) | A data receiver that finds a gap in the TSNs sends a SACK chunk at once, with Gap Ack Blocks relative to the Cumulative TSN Ack, and the data sender counts the missing reports for each outstanding DATA chunk. |
| [SCTP-F-RETRANSMISSION-TIMER](#sctp-f-retransmission-timer) | Each destination address has an RTO from the RTT measurements by the rules C1 to C7, and a T3-rtx timer by the rules R1 to R4; at its expiry the endpoint doubles the RTO and retransmits by the rules E1 to E4. |
| [SCTP-F-MULTIHOMING](#sctp-f-multihoming) | An endpoint sends to the primary path of a multi-homed peer, answers a control chunk to the address it came from, and sends a retransmission to another active address. |
| [SCTP-F-ORDERED-DELIVERY](#sctp-f-ordered-delivery) | Within a stream, the receiver delivers the user messages of the DATA chunks with the U flag 0 in the order of their Stream Sequence Numbers, and holds a message that arrives out of order. |
| [SCTP-F-UNORDERED-DELIVERY](#sctp-f-unordered-delivery) | A sender sets the U flag of every DATA chunk of an unordered user message, does not increase the Stream Sequence Number for it, and the receiver ignores that number and delivers the message at once after reassembly. |
| [SCTP-F-FRAGMENTATION](#sctp-f-fragmentation) | A sender fragments a user message that does not fit the PMTU into DATA chunks with consecutive TSNs, one Stream Sequence Number, and the B and E bits of the first and the last fragment; the receiver reassembles the message before it delivers it. |
| [SCTP-F-BUNDLING](#sctp-f-bundling) | A sender bundles chunks into a packet no larger than the PMTU, with the control chunks first and the DATA chunks in increasing TSN order, never bundles an INIT, INIT ACK or SHUTDOWN COMPLETE chunk, and never puts a partial chunk in a packet. |
| [SCTP-F-ABORT](#sctp-f-abort) | An endpoint that aborts an association sends an ABORT chunk with the Verification Tag of its peer and no DATA chunk, never answers an ABORT chunk, and the receiver removes the association. |
| [SCTP-F-SHUTDOWN](#sctp-f-shutdown) | An endpoint closes an association gracefully: when all its data is acknowledged it sends a SHUTDOWN chunk, the peer sends its own outstanding data and then a SHUTDOWN ACK chunk, and the first endpoint answers with a SHUTDOWN COMPLETE chunk. |
| [SCTP-F-ERROR-CAUSES](#sctp-f-error-causes) | An ERROR chunk, or an ABORT chunk, carries error causes, each a Cause Code, a Cause Length and its specific information, for the thirteen conditions of §3.3.10. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [SCTP-F-PACKET-FORMAT](#sctp-f-packet-format) | mandatory | §3, §3.1, §3.2, §3.2.1 | RFC9260-PKT-3, PKT-6, PKT-9, CHK-11, CHK-14, CHK-19, CHK-20, CHK-21, PAR-7, PAR-11, PAR-12, PAR-13 |
| [SCTP-F-UNRECOGNIZED-TYPES](#sctp-f-unrecognized-types) | mandatory | §3.2, §3.2.1, §3.2.2, §3.3.3.1, §3.3.10.6, §3.3.10.8 | RFC9260-CHK-6, CHK-7, CHK-8, CHK-9, PAR-16, PAR-17, PAR-18, PAR-19, PAR-23, INITACK-56 |
| [SCTP-F-CHECKSUM](#sctp-f-checksum) | mandatory | §3.1, §6.8 | RFC9260-CRC-1, CRC-3, CRC-4, CRC-5, CRC-8, PKT-17 |
| [SCTP-F-DATA-CHUNK](#sctp-f-data-chunk) | mandatory | §3.3.1, §6.2 | RFC9260-DATA-1, DATA-2, DATA-13, DATA-21, DATA-25, DATA-26, DATA-27, DATA-28 |
| [SCTP-F-INIT-CHUNK](#sctp-f-init-chunk) | mandatory | §3.3.2, §3.3.2.1 | RFC9260-INIT-2, INIT-6, INIT-15, INIT-20, INIT-27, INIT-32, INIT-39, INIT-57 |
| [SCTP-F-INIT-ACK-CHUNK](#sctp-f-init-ack-chunk) | mandatory | §3.3.3, §3.3.3.1 | RFC9260-INITACK-4, INITACK-8, INITACK-13, INITACK-14, INITACK-20, INITACK-28, INITACK-29, INITACK-35, INITACK-50, INITACK-51, INITACK-54 |
| [SCTP-F-SETUP-VALIDATION](#sctp-f-setup-validation) | mandatory | §3.3.2, §3.3.3, §5.1, §5.1.2 | RFC9260-INIT-7, INIT-17, INIT-21, INIT-28, INIT-34, INIT-58, INITACK-9, INITACK-15, INITACK-21, INITACK-30, INITACK-37, ASSOC-30, ADDR-2 |
| [SCTP-F-ASSOCIATION-SETUP](#sctp-f-association-setup) | mandatory | §3.3.11, §3.3.12, §4, §5.1, §5.1.3, §5.1.5, §5.1.6 | RFC9260-ASSOC-1, ASSOC-6, ASSOC-10, ASSOC-11, ASSOC-12, ASSOC-17, ASSOC-23, ASSOC-24, ASSOC-32, ASSOC-34, COOKIE-3, COOKIE-10, COOKIE-15, SCOOK-13, SCOOK-30, PAR-27 |
| [SCTP-F-STATE-COOKIE](#sctp-f-state-cookie) | mandatory | §3.3.2.1.3, §3.3.10.3, §5.1.3, §5.1.5, §5.2.6 | RFC9260-SCOOK-2, SCOOK-20, SCOOK-22, SCOOK-23, SCOOK-25, STATE-16, STATE-17, ASSOC-13 |
| [SCTP-F-SETUP-TIMERS](#sctp-f-setup-timers) | mandatory | §4, §5.1, §5.1.6 | RFC9260-STATE-18, STATE-19, STATE-20, STATE-21, SCOOK-15, SCOOK-16, SCOOK-33 |
| [SCTP-F-DUPLICATE-SETUP](#sctp-f-duplicate-setup) | mandatory | §5.2 to §5.2.5 | RFC9260-DUP-2, DUP-3, DUP-4, DUP-6, DUP-7, DUP-13, DUP-15, DUP-16, DUP-17, DUP-18, DUP-21, DUP-22, DUP-23, DUP-25, DUP-27, DUP-32, DUP-44, DUP-48, DUP-49, DUP-50 |
| [SCTP-F-VERIFICATION-TAGS](#sctp-f-verification-tags) | mandatory | §3.1, §5.3.1 | RFC9260-PKT-12, PKT-13, PKT-14, TAG-3, TAG-4 |
| [SCTP-F-STREAMS](#sctp-f-streams) | mandatory | §3.3.2, §3.3.3, §5.1.1, §6.5 | RFC9260-ASSOC-35, ASSOC-36, ASSOC-39, INITACK-29, SEQ-1, SEQ-6, SEQ-7, SEQ-8 |
| [SCTP-F-ADDRESSES](#sctp-f-addresses) | mandatory | §3.3.2.1, §3.3.3, §5.1.2 | RFC9260-INIT-44, INIT-49, INITACK-49, ADDR-1, ADDR-5, ADDR-7, ADDR-9, ADDR-12 |
| [SCTP-F-PATH-VERIFICATION](#sctp-f-path-verification) | mandatory | §3.3.5, §3.3.6, §5.4 | RFC9260-HB-11, HB-12, HB-18, TAG-17, TAG-21, TAG-23 |
| [SCTP-F-DATA-TRANSFER](#sctp-f-data-transfer) | mandatory | §6, §6.1 | RFC9260-XMIT-1, XMIT-3, XMIT-6, XMIT-20, XMIT-21, XMIT-25, XMIT-32, XMIT-35, XMIT-46, XMIT-47, XMIT-48, XMIT-51, XMIT-52 |
| [SCTP-F-ACKNOWLEDGEMENT](#sctp-f-acknowledgement) | mandatory | §3.3.4, §5.1, §6.2, §6.2.1 | RFC9260-ACK-1, ACK-2, ACK-4, ACK-5, ACK-17, ACK-20, ACK-22, ACK-25, SACK-3, SACK-10 |
| [SCTP-F-GAP-REPORTS](#sctp-f-gap-reports) | mandatory | §3.3.4, §6.7 | RFC9260-GAP-5, GAP-6, GAP-7, GAP-9, GAP-10, SACK-24 |
| [SCTP-F-RETRANSMISSION-TIMER](#sctp-f-retransmission-timer) | mandatory | §6.3 | RFC9260-RTO-4, RTO-5, RTO-6, RTO-9, RTO-12, RTO-14, RTO-17, RTO-19, RTO-20, RTO-23 |
| [SCTP-F-MULTIHOMING](#sctp-f-multihoming) | optional | §6.4, §6.4.1 | RFC9260-MH-2, MH-3, MH-8, MH-13 |
| [SCTP-F-ORDERED-DELIVERY](#sctp-f-ordered-delivery) | mandatory | §6.5, §6.6 | RFC9260-SEQ-10, SEQ-11 |
| [SCTP-F-UNORDERED-DELIVERY](#sctp-f-unordered-delivery) | mandatory | §3.3.1, §6.6 | RFC9260-SEQ-9, SEQ-16, DATA-6, DATA-7, DATA-8 |
| [SCTP-F-FRAGMENTATION](#sctp-f-fragmentation) | mandatory | §3.3.1, §6.1, §6.9 | RFC9260-FRAG-2, FRAG-3, FRAG-11, FRAG-15, FRAG-18, FRAG-19, DATA-18, DATA-33, XMIT-11 |
| [SCTP-F-BUNDLING](#sctp-f-bundling) | mandatory | §3, §6.1, §6.10 | RFC9260-BUND-1, BUND-3, BUND-4, BUND-6, BUND-7, BUND-10, PKT-1, XMIT-16 |
| [SCTP-F-ABORT](#sctp-f-abort) | mandatory | §3.3.7, §3.3.10.12, §4, §9, §9.1 | RFC9260-TERM-6, TERM-7, TERM-8, TERM-10, TERM-12, ABORT-3, ABORT-7, ABORT-12 |
| [SCTP-F-SHUTDOWN](#sctp-f-shutdown) | mandatory | §3.3.8, §3.3.9, §3.3.13, §4, §9, §9.2 | RFC9260-SHUT-1, SHUT-10, SHUT-14, SHUT-20, SHUTP-15, SHUTP-16, SHUTP-17, SHUTP-18, SHUTP-19, SHUTP-20, SHUTP-24, SHUTP-28, STATE-22, STATE-23, STATE-24, STATE-25 |
| [SCTP-F-ERROR-CAUSES](#sctp-f-error-causes) | mandatory | §3.3.10 | RFC9260-ERR-7, ERR-11 |

## SCTP-F-PACKET-FORMAT

**An SCTP packet is a common header — source port, destination port, Verification Tag, checksum — followed by chunks; each chunk and each parameter is a type, a length and a value, padded with zero octets to a multiple of 4.**

- **Sources** — RFC 9260 §3, §3.1, §3.2, §3.2.1.
- **Level** — mandatory (reason: keyword). RFC9260-PKT-3 has the strength "must": "All integer fields in an SCTP packet MUST be transmitted in network byte order, unless otherwise stated." (`rfc9260.txt:858-859`).
- **Description** — Every integer field is in network byte order. A port is never 0. The Chunk Length and the Parameter Length count their own header and value, not the final padding.
- **Checks** — core: RFC9260-PKT-3, PKT-6, PKT-9, CHK-11, CHK-14, CHK-19, CHK-20, CHK-21, PAR-7, PAR-11, PAR-12, PAR-13. Supporting: RFC9260-PKT-4, PKT-5, PKT-7, PKT-8, PKT-10, PKT-11, PKT-12, PKT-13, PKT-14, PKT-15, PKT-16, PKT-17, CHK-1, CHK-2, CHK-3, CHK-4, CHK-10, CHK-12, CHK-13, CHK-15, CHK-16, CHK-17, CHK-18, CHK-22, PAR-1, PAR-2, PAR-3, PAR-4, PAR-5, PAR-6, PAR-8, PAR-9, PAR-10, PAR-14, PAR-22.

## SCTP-F-UNRECOGNIZED-TYPES

**The upper two bits of an unrecognized chunk type or parameter type tell the receiver to stop or skip, and whether to report it; the reports travel in an INIT ACK or an ERROR chunk.**

- **Sources** — RFC 9260 §3.2, §3.2.1, §3.2.2, §3.3.3.1, §3.3.10.6, §3.3.10.8.
- **Level** — mandatory (reason: keyword). RFC9260-PAR-23 has the strength "must": "If the receiver of an INIT chunk detects unrecognized parameters and has to report them according to Section 3.2.1, it MUST put the" (`rfc9260.txt:1133-1134`).
- **Description** — A receiver of an INIT chunk reports its unrecognized parameters in the INIT ACK chunk; a receiver of an INIT ACK chunk reports them in an ERROR chunk with the COOKIE ECHO chunk.
- **Checks** — core: RFC9260-CHK-6, CHK-7, CHK-8, CHK-9, PAR-16, PAR-17, PAR-18, PAR-19, PAR-23, INITACK-56. Supporting: RFC9260-CHK-5, PAR-15, PAR-20, PAR-21, PAR-24, PAR-25, PAR-26, INIT-11, INITACK-6, INITACK-45, INITACK-55, INITACK-57, ERR-31, ERR-32, ERR-33, ERR-36, ERR-37, ERR-38, ERR-39.

## SCTP-F-CHECKSUM

**The sender puts the CRC32c of the whole packet, computed with the Checksum field set to 0, into the Checksum field; the receiver computes it again and treats a packet with another value as invalid.**

- **Sources** — RFC 9260 §3.1, §6.8.
- **Level** — mandatory (reason: keyword). RFC9260-CRC-1 has the strength "must": "When sending an SCTP packet, the endpoint MUST strengthen the data integrity of the transmission by including the CRC32c checksum value calculated on the packet…" (`rfc9260.txt:4310-4312`).
- **Description** — The default handling of an invalid packet is a silent discard.
- **Checks** — core: RFC9260-CRC-1, CRC-3, CRC-4, CRC-5, CRC-8, PKT-17. Supporting: RFC9260-CRC-2, CRC-6, CRC-7, CRC-9, CRC-10, PKT-16.

## SCTP-F-DATA-CHUNK

**A DATA chunk has the type 0, the flags I, U, B and E, a length of 16 plus the user data, a TSN, a Stream Identifier, a Stream Sequence Number and a Payload Protocol Identifier, and carries at least one octet of user data.**

- **Sources** — RFC 9260 §3.3.1, §6.2.
- **Level** — mandatory (reason: keyword). RFC9260-DATA-13 has the strength "must": "A DATA chunk with a User Data field of length L will have the Length field set to (16 + L) (indicating 16 + L bytes) where L MUST be greater than 0." (`rfc9260.txt:1214-1216`).
- **Description** — The TSNs of the DATA chunks of a sender are strictly sequential, and the Payload Protocol Identifier passes unchanged.
- **Checks** — core: RFC9260-DATA-1, DATA-2, DATA-13, DATA-21, DATA-25, DATA-26, DATA-27, DATA-28. Supporting: RFC9260-DATA-3, DATA-4, DATA-11, DATA-12, DATA-14, DATA-15, DATA-16, DATA-17, DATA-19, DATA-20, DATA-22, DATA-23, DATA-24, DATA-34, ACK-43.

## SCTP-F-INIT-CHUNK

**An INIT chunk carries the Initiate Tag (not 0), a_rwnd (at least 1500), the Number of Outbound Streams and of Inbound Streams (not 0), the Initial TSN, and then its parameters; it holds no Host Name Address parameter.**

- **Sources** — RFC 9260 §3.3.2, §3.3.2.1.
- **Level** — mandatory (reason: keyword). RFC9260-INIT-2 has the strength "must": "The following parameters are specified for the INIT chunk. Unless otherwise noted, each parameter MUST only be included once in the INIT chunk." (`rfc9260.txt:1306-1308`).
- **Description** — The Supported Address Types parameter lists the address types that the sender supports. The Initial TSN is random.
- **Checks** — core: RFC9260-INIT-2, INIT-6, INIT-15, INIT-20, INIT-27, INIT-32, INIT-39, INIT-57. Supporting: RFC9260-INIT-1, INIT-3, INIT-4, INIT-5, INIT-9, INIT-13, INIT-14, INIT-16, INIT-18, INIT-19, INIT-24, INIT-25, INIT-26, INIT-31, INIT-33, INIT-37, INIT-38, INIT-56, INIT-60, INIT-61, INIT-62, INIT-63, INIT-64, INIT-65, INIT-66.

## SCTP-F-INIT-ACK-CHUNK

**An INIT ACK chunk carries the same fixed fields as an INIT chunk, with a Number of Outbound Streams not above the MIS of the INIT chunk, and the State Cookie as a mandatory parameter.**

- **Sources** — RFC 9260 §3.3.3, §3.3.3.1.
- **Level** — mandatory (reason: keyword). RFC9260-INITACK-13 has the strength "must": "Initiate Tag parameter. This value MUST be placed into the Verification Tag field of every SCTP packet that the receiver of the INIT ACK chunk transmits within …" (`rfc9260.txt:1654-1656`).
- **Description** — The receiver of the INIT ACK chunk uses its Initiate Tag as the Verification Tag of every later packet.
- **Checks** — core: RFC9260-INITACK-4, INITACK-8, INITACK-13, INITACK-14, INITACK-20, INITACK-28, INITACK-29, INITACK-35, INITACK-50, INITACK-51, INITACK-54. Supporting: RFC9260-INITACK-1, INITACK-2, INITACK-3, INITACK-5, INITACK-7, INITACK-11, INITACK-12, INITACK-18, INITACK-19, INITACK-24, INITACK-25, INITACK-26, INITACK-27, INITACK-33, INITACK-34, INITACK-36, INITACK-40, INITACK-41, INITACK-42, INITACK-43, INITACK-52, INITACK-53.

## SCTP-F-SETUP-VALIDATION

**The receiver of an INIT or INIT ACK chunk with an invalid field — an Initiate Tag of 0, an a_rwnd below 1500, a stream count of 0, a Host Name Address — discards it or answers with an ABORT chunk, and changes no existing association.**

- **Sources** — RFC 9260 §3.3.2, §3.3.3, §5.1, §5.1.2.
- **Level** — mandatory (reason: keyword). RFC9260-INIT-7 has the strength "must": "The receiver of an INIT chunk containing a Host Name Address parameter MUST send an ABORT chunk" (`rfc9260.txt:1351-1352`).
- **Description** — An ABORT chunk in answer to an invalid INIT chunk carries the Initiate Tag of that chunk as its Verification Tag.
- **Checks** — core: RFC9260-INIT-7, INIT-17, INIT-21, INIT-28, INIT-34, INIT-58, INITACK-9, INITACK-15, INITACK-21, INITACK-30, INITACK-37, ASSOC-30, ADDR-2. Supporting: RFC9260-INIT-8, INIT-12, INIT-22, INIT-23, INIT-29, INIT-30, INIT-35, INIT-36, INIT-59, INITACK-10, INITACK-16, INITACK-17, INITACK-22, INITACK-23, INITACK-31, INITACK-32, INITACK-38, INITACK-39, INITACK-46, ADDR-3, ADDR-4, ASSOC-28, ASSOC-29, ASSOC-31.

## SCTP-F-ASSOCIATION-SETUP

**Endpoint A sends an INIT chunk, endpoint Z answers with an INIT ACK chunk that holds a State Cookie, A returns the cookie in a COOKIE ECHO chunk, and Z answers with a COOKIE ACK chunk; no DATA chunk precedes the COOKIE ECHO chunk, and the first DATA chunk is acknowledged at once.**

- **Sources** — RFC 9260 §3.3.11, §3.3.12, §4, §5.1, §5.1.3, §5.1.5, §5.1.6.
- **Level** — mandatory (reason: keyword). RFC9260-ASSOC-17 has the strength "must not": "until the COOKIE ACK chunk is returned, the sender MUST NOT send any other packets to the peer." (`rfc9260.txt:2772-2773`).
- **Description** — INIT and INIT ACK chunks travel alone. The COOKIE ECHO chunk holds the exact cookie of the INIT ACK chunk; DATA chunks may follow it in the same packet, and DATA or SACK chunks may follow the COOKIE ACK chunk.
- **Checks** — core: RFC9260-ASSOC-1, ASSOC-6, ASSOC-10, ASSOC-11, ASSOC-12, ASSOC-17, ASSOC-23, ASSOC-24, ASSOC-32, ASSOC-34, COOKIE-3, COOKIE-10, COOKIE-15, SCOOK-13, SCOOK-30, PAR-27. Supporting: RFC9260-ASSOC-2, ASSOC-3, ASSOC-4, ASSOC-5, ASSOC-9, ASSOC-13, ASSOC-14, ASSOC-15, ASSOC-16, ASSOC-18, ASSOC-19, ASSOC-20, ASSOC-21, ASSOC-22, ASSOC-33, STATE-3, STATE-4, STATE-5, STATE-6, STATE-7, COOKIE-1, COOKIE-2, COOKIE-4, COOKIE-5, COOKIE-6, COOKIE-7, COOKIE-8, COOKIE-9, COOKIE-11, COOKIE-12, COOKIE-13, COOKIE-14, COOKIE-16, COOKIE-17, COOKIE-18, SCOOK-1, SCOOK-14, SCOOK-26, SCOOK-27, SCOOK-28, SCOOK-29, INIT-10, INITACK-44, XMIT-2.

## SCTP-F-STATE-COOKIE

**The State Cookie holds all the state of the association and a MAC; the receiver of a COOKIE ECHO chunk checks the MAC, the ports, the tag and the lifespan, discards a cookie that fails, and reports an expired one with a Stale Cookie error.**

- **Sources** — RFC 9260 §3.3.2.1.3, §3.3.10.3, §5.1.3, §5.1.5, §5.2.6.
- **Level** — mandatory (reason: keyword). RFC9260-SCOOK-2 has the strength "must": "the State Cookie parameter of the INIT ACK chunk. Inside this State Cookie, the sender MUST include a MAC (see [RFC2104] for an example) to provide integrity pr…" (`rfc9260.txt:2927-2929`).
- **Description** — The sender of the INIT ACK chunk keeps no state for the association until the cookie comes back. A Cookie Preservative parameter can ask for a longer lifespan.
- **Checks** — core: RFC9260-SCOOK-2, SCOOK-20, SCOOK-22, SCOOK-23, SCOOK-25, STATE-16, STATE-17, ASSOC-13. Supporting: RFC9260-SCOOK-3, SCOOK-4, SCOOK-5, SCOOK-6, SCOOK-7, SCOOK-8, SCOOK-9, SCOOK-10, SCOOK-11, SCOOK-12, SCOOK-18, SCOOK-19, SCOOK-21, SCOOK-24, SCOOK-31, INIT-50, INIT-51, INIT-52, INIT-53, INIT-54, INIT-55, ERR-21, ERR-22, ERR-23, ERR-24, ERR-25, DUP-56, DUP-57, DUP-58, DUP-59, DUP-60, DUP-61, DUP-62, DUP-63.

## SCTP-F-SETUP-TIMERS

**The T1-init and T1-cookie timers repeat the INIT and the COOKIE ECHO chunks by the rules of the retransmission timer, until an answer arrives or Max.Init.Retransmits is reached.**

- **Sources** — RFC 9260 §4, §5.1, §5.1.6.
- **Level** — mandatory (reason: keyword). RFC9260-STATE-18 has the strength "must": "2) If the T1-init timer expires, the endpoint MUST retransmit the INIT chunk and restart the T1-init timer. The endpoint stays in the COOKIE-WAIT state. This MU…" (`rfc9260.txt:2684-2686`).
- **Description** — With several addresses of the peer, the retransmissions of INIT and COOKIE ECHO chunks use all of them.
- **Checks** — core: RFC9260-STATE-18, STATE-19, STATE-20, STATE-21, SCOOK-15, SCOOK-16, SCOOK-33. Supporting: RFC9260-SCOOK-17, SCOOK-32, ASSOC-8, ASSOC-14, ASSOC-21, ASSOC-25, ASSOC-26, ASSOC-27.

## SCTP-F-DUPLICATE-SETUP

**An endpoint that gets an INIT, INIT ACK, COOKIE ECHO or COOKIE ACK chunk that it does not expect handles it by the rules of §5.2: a collision of two INIT chunks, a restart of the peer, and the cases of Table 12.**

- **Sources** — RFC 9260 §5.2 to §5.2.5.
- **Level** — mandatory (reason: keyword). RFC9260-DUP-2 has the strength "must": "Upon receipt of an INIT chunk in the COOKIE-WAIT state, an endpoint MUST respond with an INIT ACK chunk using the same parameters it sent in its original INIT c…" (`rfc9260.txt:3119-3121`).
- **Description** — The Tie-Tags in the TCB and in the State Cookie tell the cases apart.
- **Checks** — core: RFC9260-DUP-2, DUP-3, DUP-4, DUP-6, DUP-7, DUP-13, DUP-15, DUP-16, DUP-17, DUP-18, DUP-21, DUP-22, DUP-23, DUP-25, DUP-27, DUP-32, DUP-44, DUP-48, DUP-49, DUP-50. Supporting: RFC9260-DUP-1, DUP-5, DUP-8, DUP-9, DUP-10, DUP-11, DUP-12, DUP-14, DUP-19, DUP-20, DUP-24, DUP-26, DUP-28, DUP-29, DUP-30, DUP-31, DUP-33, DUP-34, DUP-35, DUP-36, DUP-37, DUP-38, DUP-39, DUP-40, DUP-41, DUP-42, DUP-43, DUP-45, DUP-46, DUP-47, DUP-51, DUP-52, DUP-53, DUP-54, DUP-55.

## SCTP-F-VERIFICATION-TAGS

**Each packet carries the Initiate Tag of its receiver as the Verification Tag, except a packet with an INIT chunk (tag 0) and the cases with the T bit; the tag does not change during the association, and a new association gets a new random tag.**

- **Sources** — RFC 9260 §3.1, §5.3.1.
- **Level** — mandatory (reason: keyword). RFC9260-PKT-12 has the strength "must": "validate the sender of this packet. On transmit, the value of the Verification Tag MUST be set to the value of the Initiate Tag received from the peer endpoint …" (`rfc9260.txt:888-891`).
- **Description** — The Initiate Tag is random, from 1 to 2^32 - 1.
- **Checks** — core: RFC9260-PKT-12, PKT-13, PKT-14, TAG-3, TAG-4. Supporting: RFC9260-PKT-10, PKT-11, PKT-15, TAG-1, TAG-2, ASSOC-7, INITACK-11, INITACK-12.

## SCTP-F-STREAMS

**Each endpoint uses the smaller of its own number of outbound streams and the MIS of its peer; every DATA chunk carries a valid Stream Identifier, and the Stream Sequence Number of each stream starts at 0 and increases by 1 for each ordered message.**

- **Sources** — RFC 9260 §3.3.2, §3.3.3, §5.1.1, §6.5.
- **Level** — mandatory (reason: keyword). RFC9260-ASSOC-35 has the strength "must": "In the INIT and INIT ACK chunks, the sender of the chunk MUST indicate the number of outbound streams (OS) it wishes to have in the association, as well as the …" (`rfc9260.txt:2834-2837`).
- **Description** — A DATA chunk with an invalid Stream Identifier is acknowledged, reported in an ERROR chunk and discarded.
- **Checks** — core: RFC9260-ASSOC-35, ASSOC-36, ASSOC-39, INITACK-29, SEQ-1, SEQ-6, SEQ-7, SEQ-8. Supporting: RFC9260-ASSOC-37, ASSOC-38, INIT-26, INIT-31, INIT-33, INITACK-26, INITACK-27, INITACK-34, INITACK-36, SEQ-2, SEQ-3, SEQ-4, SEQ-5.

## SCTP-F-ADDRESSES

**The IP Address parameters of an INIT or INIT ACK chunk, with the source port, are the transport addresses of its sender; without them, the source address of the datagram is the only one; the receiver uses only these addresses as destinations.**

- **Sources** — RFC 9260 §3.3.2.1, §3.3.3, §5.1.2.
- **Level** — mandatory (reason: keyword). RFC9260-INIT-44 has the strength "must not": "A sender MUST NOT use an IPv4-mapped IPv6 address [RFC4291] but" (`rfc9260.txt:1470`).
- **Description** — An endpoint of one address family uses the addresses of that family, and ignores the others with no error.
- **Checks** — core: RFC9260-INIT-44, INIT-49, INITACK-49, ADDR-1, ADDR-5, ADDR-7, ADDR-9, ADDR-12. Supporting: RFC9260-INIT-4, INIT-40, INIT-41, INIT-42, INIT-43, INIT-45, INIT-46, INIT-47, INIT-48, INITACK-5, INITACK-47, INITACK-48, ADDR-6, ADDR-8, ADDR-10, ADDR-11, ADDR-13, ADDR-14, ADDR-15, ADDR-16.

## SCTP-F-PATH-VERIFICATION

**An endpoint probes each UNCONFIRMED address of its peer with HEARTBEAT chunks that carry a random nonce, sends no other chunk to it until a HEARTBEAT ACK chunk returns the nonce, and answers each HEARTBEAT chunk with a HEARTBEAT ACK chunk that returns its Heartbeat Information.**

- **Sources** — RFC 9260 §3.3.5, §3.3.6, §5.4.
- **Level** — mandatory (reason: keyword). RFC9260-HB-11 has the strength "must": "Section 5.4). When a HEARTBEAT chunk is being used for path verification purposes, it MUST include a random nonce of length 64 bits or longer ([RFC4086] provide…" (`rfc9260.txt:2008-2011`).
- **Description** — The addresses that the user gives, and the one that the INIT ACK chunk went to, are CONFIRMED from the start.
- **Checks** — core: RFC9260-HB-11, HB-12, HB-18, TAG-17, TAG-21, TAG-23. Supporting: RFC9260-TAG-5, TAG-6, TAG-7, TAG-8, TAG-9, TAG-10, TAG-11, TAG-12, TAG-13, TAG-14, TAG-15, TAG-16, TAG-18, TAG-19, TAG-20, TAG-22, HB-1, HB-2, HB-3, HB-4, HB-5, HB-6, HB-7, HB-8, HB-9, HB-10, HB-13, HB-14, HB-15, HB-16, HB-17, HB-19.

## SCTP-F-DATA-TRANSFER

**An endpoint sends and accepts DATA chunks only in the states of an established association, sends no new data beyond the window of its peer or the congestion window, sends the retransmissions first, and limits a burst.**

- **Sources** — RFC 9260 §6, §6.1.
- **Level** — mandatory (reason: keyword). RFC9260-XMIT-1 has the strength "must": "Data transmission MUST only happen in the ESTABLISHED, SHUTDOWN- PENDING, and SHUTDOWN-RECEIVED states. The only exception to this is" (`rfc9260.txt:3494-3495`).
- **Description** — Zero window probing keeps an association alive when the peer has no buffer space. The I bit asks the peer for a SACK chunk without delay.
- **Checks** — core: RFC9260-XMIT-1, XMIT-3, XMIT-6, XMIT-20, XMIT-21, XMIT-25, XMIT-32, XMIT-35, XMIT-46, XMIT-47, XMIT-48, XMIT-51, XMIT-52. Supporting: RFC9260-XMIT-4, XMIT-5, XMIT-7, XMIT-8, XMIT-9, XMIT-10, XMIT-18, XMIT-19, XMIT-22, XMIT-23, XMIT-24, XMIT-26, XMIT-27, XMIT-28, XMIT-29, XMIT-30, XMIT-31, XMIT-33, XMIT-34, XMIT-36, XMIT-37, XMIT-38, XMIT-39, XMIT-40, XMIT-45, XMIT-49, XMIT-50, XMIT-53, XMIT-54.

## SCTP-F-ACKNOWLEDGEMENT

**The data receiver acknowledges each valid DATA chunk in a SACK chunk whose Cumulative TSN Ack is the last TSN received in sequence, at least for every second packet and within 200 ms, and with its current a_rwnd.**

- **Sources** — RFC 9260 §3.3.4, §5.1, §6.2, §6.2.1.
- **Level** — mandatory (reason: keyword). RFC9260-ACK-1 has the strength "must": "The SCTP endpoint MUST always acknowledge the reception of each valid DATA chunk when the DATA chunk received is inside its receive window." (`rfc9260.txt:3696-3697`).
- **Description** — A packet of only duplicate DATA chunks gets an immediate SACK chunk with the duplicates. The data sender computes the window of its peer from each SACK chunk.
- **Checks** — core: RFC9260-ACK-1, ACK-2, ACK-4, ACK-5, ACK-17, ACK-20, ACK-22, ACK-25, SACK-3, SACK-10. Supporting: RFC9260-ACK-3, ACK-6, ACK-7, ACK-8, ACK-9, ACK-10, ACK-11, ACK-12, ACK-13, ACK-14, ACK-15, ACK-16, ACK-18, ACK-19, ACK-21, ACK-23, ACK-24, ACK-26, ACK-27, ACK-28, ACK-29, ACK-30, ACK-31, ACK-32, ACK-33, ACK-34, ACK-35, ACK-36, ACK-37, ACK-38, ACK-39, ACK-40, ACK-41, ACK-42, SACK-1, SACK-2, SACK-4, SACK-8, SACK-9, SACK-11, SACK-12, SACK-13, SACK-14, SACK-15, SACK-16, SACK-17, SACK-18, SACK-25, SACK-26, SACK-27, SACK-28, SACKP-1, SACKP-2, SACKP-3, SACKP-4, SACKP-5, SACKP-6, SACKP-7, SACKP-8, SACKP-9, SACKP-10, SACKP-11, ASSOC-33.

## SCTP-F-GAP-REPORTS

**A data receiver that finds a gap in the TSNs sends a SACK chunk at once, with Gap Ack Blocks relative to the Cumulative TSN Ack, and the data sender counts the missing reports for each outstanding DATA chunk.**

- **Sources** — RFC 9260 §3.3.4, §6.7.
- **Level** — mandatory (reason: keyword). RFC9260-GAP-5 has the strength "must": "Upon the reception of a SACK chunk, the endpoint MUST remove all DATA chunks that have been acknowledged by the SACK chunk's Cumulative TSN Ack from its transmi…" (`rfc9260.txt:4272-4274`).
- **Description** — Only the Gap Ack Blocks that fit the PMTU go into the one SACK chunk, from the lowest TSN up.
- **Checks** — core: RFC9260-GAP-5, GAP-6, GAP-7, GAP-9, GAP-10, SACK-24. Supporting: RFC9260-GAP-1, GAP-2, GAP-3, GAP-4, GAP-8, SACK-5, SACK-6, SACK-7, SACK-19, SACK-20, SACK-21, SACK-22, SACK-23.

## SCTP-F-RETRANSMISSION-TIMER

**Each destination address has an RTO from the RTT measurements by the rules C1 to C7, and a T3-rtx timer by the rules R1 to R4; at its expiry the endpoint doubles the RTO and retransmits by the rules E1 to E4.**

- **Sources** — RFC 9260 §6.3.
- **Level** — mandatory (reason: only path). §6.3 gives the one timer for the delivery of data without feedback, "An SCTP endpoint uses a retransmission timer T3-rtx to ensure data delivery in the absence of any feedback from its peer".
- **Description** — No RTT measurement comes from a retransmitted chunk (Karn).
- **Checks** — core: RFC9260-RTO-4, RTO-5, RTO-6, RTO-9, RTO-12, RTO-14, RTO-17, RTO-19, RTO-20, RTO-23. Supporting: RFC9260-RTO-1, RTO-2, RTO-3, RTO-7, RTO-8, RTO-10, RTO-11, RTO-13, RTO-15, RTO-16, RTO-18, RTO-21, RTO-22, RTO-24, RTO-25, RTO-26, RTO-27, RTO-28, RTO-29, RTO-30, RTO-31.

## SCTP-F-MULTIHOMING

**An endpoint sends to the primary path of a multi-homed peer, answers a control chunk to the address it came from, and sends a retransmission to another active address.**

- **Sources** — RFC 9260 §6.4, §6.4.1.
- **Level** — optional (reason: keyword). Every core statement has the strength should or may; RFC9260-MH-2 has "should".
- **Description** — The choice of the address of a SACK chunk depends on the implementation, but stays with the source of the DATA chunks.
- **Checks** — core: RFC9260-MH-2, MH-3, MH-8, MH-13. Supporting: RFC9260-MH-1, MH-4, MH-5, MH-6, MH-7, MH-9, MH-10, MH-11, MH-12, MH-14, MH-15.

## SCTP-F-ORDERED-DELIVERY

**Within a stream, the receiver delivers the user messages of the DATA chunks with the U flag 0 in the order of their Stream Sequence Numbers, and holds a message that arrives out of order.**

- **Sources** — RFC 9260 §6.5, §6.6.
- **Level** — mandatory (reason: keyword). RFC9260-SEQ-10 has the strength "must": "Within a stream, an endpoint MUST deliver DATA chunks received with the U flag set to 0 to the upper layer according to the order of their Stream Sequence Numbe…" (`rfc9260.txt:4219-4221`).
- **Description** — The Stream Sequence Number of each stream is independent of the other streams.
- **Checks** — core: RFC9260-SEQ-10, SEQ-11.

## SCTP-F-UNORDERED-DELIVERY

**A sender sets the U flag of every DATA chunk of an unordered user message, does not increase the Stream Sequence Number for it, and the receiver ignores that number and delivers the message at once after reassembly.**

- **Sources** — RFC 9260 §3.3.1, §6.6.
- **Level** — mandatory (reason: keyword). RFC9260-SEQ-9 has the strength "must not": "Stream Sequence Number MUST be set to 0. For unordered user messages, the Stream Sequence Number MUST NOT be changed." (`rfc9260.txt:4214-4215`).
- **Description** — An unordered DATA chunk may go to the head of the outbound queue.
- **Checks** — core: RFC9260-SEQ-9, SEQ-16, DATA-6, DATA-7, DATA-8. Supporting: RFC9260-SEQ-12, SEQ-13, SEQ-14, SEQ-15, SEQ-17, DATA-5.

## SCTP-F-FRAGMENTATION

**A sender fragments a user message that does not fit the PMTU into DATA chunks with consecutive TSNs, one Stream Sequence Number, and the B and E bits of the first and the last fragment; the receiver reassembles the message before it delivers it.**

- **Sources** — RFC 9260 §3.3.1, §6.1, §6.9.
- **Level** — mandatory (reason: keyword). RFC9260-FRAG-2 has the strength "must": "An endpoint MAY support fragmentation when sending DATA chunks, but it MUST support reassembly when receiving DATA chunks. If an" (`rfc9260.txt:4348-4349`).
- **Description** — The size of each DATA chunk counts the SCTP header, the DATA chunk headers and a bundled SACK chunk.
- **Checks** — core: RFC9260-FRAG-2, FRAG-3, FRAG-11, FRAG-15, FRAG-18, FRAG-19, DATA-18, DATA-33, XMIT-11. Supporting: RFC9260-FRAG-1, FRAG-4, FRAG-5, FRAG-6, FRAG-7, FRAG-8, FRAG-9, FRAG-10, FRAG-12, FRAG-13, FRAG-14, FRAG-16, FRAG-17, FRAG-20, FRAG-21, DATA-9, DATA-10, DATA-29, DATA-30, DATA-31, DATA-32, XMIT-12, XMIT-13, XMIT-17.

## SCTP-F-BUNDLING

**A sender bundles chunks into a packet no larger than the PMTU, with the control chunks first and the DATA chunks in increasing TSN order, never bundles an INIT, INIT ACK or SHUTDOWN COMPLETE chunk, and never puts a partial chunk in a packet.**

- **Sources** — RFC 9260 §3, §6.1, §6.10.
- **Level** — mandatory (reason: keyword). RFC9260-BUND-1 has the strength "must": "An endpoint bundles chunks by simply including multiple chunks in one outbound SCTP packet. The total size of the resultant SCTP packet MUST be less that or equ…" (`rfc9260.txt:4415-4417`).
- **Description** — A sender bundles a SACK chunk for unacknowledged received data before it sends a DATA chunk.
- **Checks** — core: RFC9260-BUND-1, BUND-3, BUND-4, BUND-6, BUND-7, BUND-10, PKT-1, XMIT-16. Supporting: RFC9260-BUND-2, BUND-5, BUND-8, BUND-9, PKT-2, XMIT-14, XMIT-15, XMIT-41, XMIT-42, XMIT-43, XMIT-44.

## SCTP-F-ABORT

**An endpoint that aborts an association sends an ABORT chunk with the Verification Tag of its peer and no DATA chunk, never answers an ABORT chunk, and the receiver removes the association.**

- **Sources** — RFC 9260 §3.3.7, §3.3.10.12, §4, §9, §9.1.
- **Level** — mandatory (reason: keyword). RFC9260-TERM-6 has the strength "must": "When an endpoint decides to abort an existing association, it MUST send an ABORT chunk to its peer endpoint. The sender MUST fill in" (`rfc9260.txt:5127-5128`).
- **Description** — An abort by the user carries a User-Initiated Abort error cause. The data pending at both ends is not delivered.
- **Checks** — core: RFC9260-TERM-6, TERM-7, TERM-8, TERM-10, TERM-12, ABORT-3, ABORT-7, ABORT-12. Supporting: RFC9260-TERM-1, TERM-2, TERM-9, TERM-11, TERM-13, TERM-14, ABORT-1, ABORT-2, ABORT-4, ABORT-5, ABORT-6, ABORT-8, ABORT-9, ABORT-10, ABORT-11, ABORT-13, ABORT-14, ABORT-15, ABORT-16, STATE-1, STATE-2, ERR-49, ERR-50, ERR-51.

## SCTP-F-SHUTDOWN

**An endpoint closes an association gracefully: when all its data is acknowledged it sends a SHUTDOWN chunk, the peer sends its own outstanding data and then a SHUTDOWN ACK chunk, and the first endpoint answers with a SHUTDOWN COMPLETE chunk.**

- **Sources** — RFC 9260 §3.3.8, §3.3.9, §3.3.13, §4, §9, §9.2.
- **Level** — mandatory (reason: keyword). RFC9260-SHUT-1 has the strength "must": "An endpoint in an association MUST use this chunk to initiate a graceful close of the association with its peer. This chunk has the" (`rfc9260.txt:2100-2101`).
- **Description** — In the shutdown states an endpoint accepts no new data from its user. The T2-shutdown timer repeats the SHUTDOWN and SHUTDOWN ACK chunks.
- **Checks** — core: RFC9260-SHUT-1, SHUT-10, SHUT-14, SHUT-20, SHUTP-15, SHUTP-16, SHUTP-17, SHUTP-18, SHUTP-19, SHUTP-20, SHUTP-24, SHUTP-28, STATE-22, STATE-23, STATE-24, STATE-25. Supporting: RFC9260-TERM-3, TERM-4, TERM-5, SHUTP-1, SHUTP-2, SHUTP-3, SHUTP-4, SHUTP-5, SHUTP-6, SHUTP-7, SHUTP-8, SHUTP-9, SHUTP-10, SHUTP-11, SHUTP-12, SHUTP-13, SHUTP-14, SHUTP-21, SHUTP-22, SHUTP-23, SHUTP-25, SHUTP-26, SHUTP-27, SHUTP-29, SHUTP-30, SHUTP-31, SHUTP-32, SHUTP-33, SHUTP-34, SHUTP-35, SHUTP-36, SHUTP-37, SHUTP-38, SHUTP-39, SHUTP-40, SHUT-2, SHUT-3, SHUT-4, SHUT-5, SHUT-6, SHUT-7, SHUT-8, SHUT-9, SHUT-11, SHUT-12, SHUT-13, SHUT-15, SHUT-16, SHUT-17, SHUT-18, SHUT-19, SHUT-21, STATE-8, STATE-9, STATE-10, STATE-11, STATE-12, STATE-13, STATE-14, STATE-15.

## SCTP-F-ERROR-CAUSES

**An ERROR chunk, or an ABORT chunk, carries error causes, each a Cause Code, a Cause Length and its specific information, for the thirteen conditions of §3.3.10.**

- **Sources** — RFC 9260 §3.3.10.
- **Level** — mandatory (reason: only path). §3.3.10 gives the one format of an error cause, "Error causes are defined as variable-length parameters using the format described in Section 3.2.1".
- **Description** — An Operation Error is not fatal in itself.
- **Checks** — core: RFC9260-ERR-7, ERR-11. Supporting: RFC9260-ERR-1, ERR-2, ERR-3, ERR-4, ERR-5, ERR-6, ERR-8, ERR-9, ERR-10, ERR-12, ERR-13, ERR-14, ERR-15, ERR-16, ERR-17, ERR-18, ERR-19, ERR-20, ERR-26, ERR-27, ERR-28, ERR-29, ERR-30, ERR-34, ERR-35, ERR-40, ERR-41, ERR-42, ERR-43, ERR-44, ERR-45, ERR-46, ERR-47, ERR-48, ERR-52, ERR-53, ERR-54.

## Coverage of the catalog entries

Every one of the 854 entries of the catalog is in at least one feature above, as core or as supporting.
