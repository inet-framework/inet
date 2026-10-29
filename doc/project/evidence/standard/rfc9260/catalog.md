# RFC 9260 (Stream Control Transmission Protocol) — catalog of checkable statements

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `RFC9260-*` · **Stands on:** [standards.md](../../protocol/sctp/standards.md), [derive-tests-from-a-standard.md](../../../guide/derive-tests-from-a-standard.md)

This document is the step 3 artifact of the standards test workflow for RFC 9260, Stream Control Transmission Protocol, of June 2022, the base document of SCTP. The catalog comes from the RFC text only. It contains no simulation model names and no code references.

Source, in the `standards` project beside the INET tree:

- [`standards/RFC/rfc9260.txt`](../../../../../../standards/RFC/rfc9260.txt) — Stream Control Transmission Protocol, June 2022. Downloaded 2026-09-23 from <https://www.rfc-editor.org/rfc/rfc9260.txt>.

The family of documents and the in-scope set are in [`standards.md`](../../protocol/sctp/standards.md). The features these statements build are in [`features.md`](../../protocol/sctp/features.md).

The state of the workflow — which statement a check targets, which test carries it, and what the run said — is **not** in this document. It lives in the coverage ledger, [`sctp/coverage.md`](../../model/sctp/coverage.md). Keeping it out is deliberate: this catalog states what the standard says, so a new test or a new run must never force an edit here.

Quotes are verbatim. A reference such as `rfc9260.txt:1300-1303` points to lines of that file.

The catalog holds the sections of the in-scope set of level 2: §3 (the packet and the chunk formats), §4 (the state diagram), §5 (association initialization), §6 (user data transfer) and §9 (termination). Five agents drafted the entries in five line ranges, and the drafts were merged; the areas below keep the order of the document.

## How to read an entry

- **ID** — `RFC9260-AREA-n`. The ID is stable forever. New entries go at the end of an area.
- **Quote** — the verbatim sentence, with a line reference into the text. Where the text gives a value only in a figure, the quote is the line of the figure.
- **Strength** — the word the document uses. RFC 9260 uses the keywords of RFC 2119 and RFC 8174 in capitals; the entry records `must`, `must not`, `should`, `should not` or `may` for them (`must` for REQUIRED and SHALL, `should` for RECOMMENDED), and `description` for a normative sentence with no keyword. An entry with two keywords names what each one covers. A step of a numbered procedure that states an action is an entry of its own.
- **Class** — how a test can observe the statement: `wire` (a field of a chunk on a link, or the presence or absence of a packet or a chunk), `end-to-end` (what an endpoint accepts, delivers to its user or discards, seen in what it sends or delivers afterwards), `error-signal` (an ERROR or ABORT chunk with an error cause, or an ICMP message), `internal` (state inside an endpoint: the TCB, a timer, a counter), `encoding` (the exact bit layout, sizes, alignment, byte order, padding).
- **Check idea** — one or two sentences, still without implementation names.

## Index

| ID | Statement |
| --- | --- |
| [RFC9260-PKT-1](#rfc9260-pkt-1) | An endpoint never bundles an INIT, INIT ACK or SHUTDOWN COMPLETE chunk with another chunk. |
| [RFC9260-PKT-2](#rfc9260-pkt-2) | An endpoint may bundle all other chunks into one SCTP packet, up to the PMTU. |
| [RFC9260-PKT-3](#rfc9260-pkt-3) | A sender transmits every integer field of an SCTP packet in network byte order, unless the text says otherwise. |
| [RFC9260-PKT-4](#rfc9260-pkt-4) | The Source Port Number field is 16 bits wide. |
| [RFC9260-PKT-5](#rfc9260-pkt-5) | The receiver uses the Source Port Number, with other values, to find the association of the packet. |
| [RFC9260-PKT-6](#rfc9260-pkt-6) | A sender never uses the Source Port Number 0. |
| [RFC9260-PKT-7](#rfc9260-pkt-7) | The Destination Port Number field is 16 bits wide. |
| [RFC9260-PKT-8](#rfc9260-pkt-8) | The receiving host uses the Destination Port Number to deliver the packet to the correct endpoint. |
| [RFC9260-PKT-9](#rfc9260-pkt-9) | A sender never uses the Destination Port Number 0. |
| [RFC9260-PKT-10](#rfc9260-pkt-10) | The Verification Tag field is 32 bits wide. |
| [RFC9260-PKT-11](#rfc9260-pkt-11) | The receiver of a packet uses the Verification Tag to validate the sender. |
| [RFC9260-PKT-12](#rfc9260-pkt-12) | A sender sets the Verification Tag to the Initiate Tag that it received from the peer endpoint. |
| [RFC9260-PKT-13](#rfc9260-pkt-13) | A packet that carries an INIT chunk has a Verification Tag of 0. |
| [RFC9260-PKT-14](#rfc9260-pkt-14) | A packet that carries a SHUTDOWN COMPLETE chunk with the T bit set has the Verification Tag of the packet with the SHUTDOWN ACK chunk. |
| [RFC9260-PKT-15](#rfc9260-pkt-15) | A packet that carries an ABORT chunk may have the Verification Tag of the packet that caused the ABORT chunk. |
| [RFC9260-PKT-16](#rfc9260-pkt-16) | The Checksum field is 32 bits wide. |
| [RFC9260-PKT-17](#rfc9260-pkt-17) | The Checksum field holds the CRC32c checksum of the SCTP packet. |
| [RFC9260-CHK-1](#rfc9260-chk-1) | Each chunk has a Chunk Type, a Chunk Flags, a Chunk Length and a Chunk Value field. |
| [RFC9260-CHK-2](#rfc9260-chk-2) | The Chunk Type field is 8 bits wide and identifies the type of information in the Chunk Value. |
| [RFC9260-CHK-3](#rfc9260-chk-3) | A Chunk Type takes a value from 0 to 254, and the value 255 is reserved. |
| [RFC9260-CHK-4](#rfc9260-chk-4) | The Chunk Types 12 (ECNE) and 13 (CWR) are reserved for future ECN use. |
| [RFC9260-CHK-5](#rfc9260-chk-5) | The highest-order 2 bits of the Chunk Type tell the processing endpoint what to do with an unrecognized Chunk Type. |
| [RFC9260-CHK-6](#rfc9260-chk-6) | For an unrecognized Chunk Type with bits 00, the receiver stops processing the packet and discards that chunk and all further chunks. |
| [RFC9260-CHK-7](#rfc9260-chk-7) | For an unrecognized Chunk Type with bits 01, the receiver stops processing, discards that chunk and all further chunks, and reports the chunk in an ERROR chunk. |
| [RFC9260-CHK-8](#rfc9260-chk-8) | For an unrecognized Chunk Type with bits 10, the receiver skips the chunk and continues processing. |
| [RFC9260-CHK-9](#rfc9260-chk-9) | For an unrecognized Chunk Type with bits 11, the receiver skips the chunk, continues processing, and reports the chunk in an ERROR chunk. |
| [RFC9260-CHK-10](#rfc9260-chk-10) | The Chunk Flags field is 8 bits wide. |
| [RFC9260-CHK-11](#rfc9260-chk-11) | Unless the chunk type says otherwise, a sender sets the Chunk Flags to 0. |
| [RFC9260-CHK-12](#rfc9260-chk-12) | Unless the chunk type says otherwise, a receiver ignores the Chunk Flags. |
| [RFC9260-CHK-13](#rfc9260-chk-13) | The Chunk Length field is 16 bits wide. |
| [RFC9260-CHK-14](#rfc9260-chk-14) | The Chunk Length is the size of the chunk in bytes, including the Chunk Type, Chunk Flags, Chunk Length and Chunk Value fields. |
| [RFC9260-CHK-15](#rfc9260-chk-15) | A chunk with an empty Chunk Value has a Chunk Length of 4. |
| [RFC9260-CHK-16](#rfc9260-chk-16) | The Chunk Length does not count chunk padding, but it counts the padding of every variable-length parameter except the last parameter. |
| [RFC9260-CHK-17](#rfc9260-chk-17) | A robust receiver accepts a chunk whether or not the Chunk Length includes the final padding. |
| [RFC9260-CHK-18](#rfc9260-chk-18) | The Chunk Value field has variable length and carries the information of the chunk; its format depends on the Chunk Type. |
| [RFC9260-CHK-19](#rfc9260-chk-19) | The total length of a chunk is a multiple of 4 bytes. |
| [RFC9260-CHK-20](#rfc9260-chk-20) | A sender pads a chunk with all-zero bytes, and the padding is not part of the Chunk Length. |
| [RFC9260-CHK-21](#rfc9260-chk-21) | A sender never pads a chunk with more than 3 bytes. |
| [RFC9260-CHK-22](#rfc9260-chk-22) | The receiver ignores the padding bytes of a chunk. |
| [RFC9260-PAR-1](#rfc9260-par-1) | A control chunk has a chunk-type-specific header of required fields, followed by zero or more parameters in Type-Length-Value format. |
| [RFC9260-PAR-2](#rfc9260-par-2) | The Parameter Type field is 16 bits wide and identifies the type of the parameter. |
| [RFC9260-PAR-3](#rfc9260-par-3) | A Parameter Type takes a value from 0 to 65534. |
| [RFC9260-PAR-4](#rfc9260-par-4) | The Parameter Type value 65535 is reserved for IETF-defined extensions. |
| [RFC9260-PAR-5](#rfc9260-par-5) | Parameter Type values not defined in the chunk descriptions are reserved for the IETF. |
| [RFC9260-PAR-6](#rfc9260-par-6) | The Parameter Length field is 16 bits wide. |
| [RFC9260-PAR-7](#rfc9260-par-7) | The Parameter Length is the size of the parameter in bytes, including the Type, Length and Value fields. |
| [RFC9260-PAR-8](#rfc9260-par-8) | A parameter with an empty Parameter Value has a Parameter Length of 4. |
| [RFC9260-PAR-9](#rfc9260-par-9) | The Parameter Length does not include padding bytes. |
| [RFC9260-PAR-10](#rfc9260-par-10) | The Parameter Value field has variable length and carries the information of the parameter. |
| [RFC9260-PAR-11](#rfc9260-par-11) | The total length of a parameter is a multiple of 4 bytes. |
| [RFC9260-PAR-12](#rfc9260-par-12) | A sender pads a parameter at its end with all-zero bytes, and the Parameter Length does not count the padding. |
| [RFC9260-PAR-13](#rfc9260-par-13) | A sender never pads a parameter with more than 3 bytes. |
| [RFC9260-PAR-14](#rfc9260-par-14) | The receiver ignores the padding bytes of a parameter. |
| [RFC9260-PAR-15](#rfc9260-par-15) | The highest-order 2 bits of the Parameter Type tell the processing endpoint what to do with an unrecognized Parameter Type. |
| [RFC9260-PAR-16](#rfc9260-par-16) | For an unrecognized parameter with bits 00, the receiver stops processing that parameter and all further parameters in the chunk. |
| [RFC9260-PAR-17](#rfc9260-par-17) | For an unrecognized parameter with bits 01, the receiver stops processing the parameters and reports the unrecognized parameter. |
| [RFC9260-PAR-18](#rfc9260-par-18) | For an unrecognized parameter with bits 10, the receiver skips the parameter and continues processing. |
| [RFC9260-PAR-19](#rfc9260-par-19) | For an unrecognized parameter with bits 11, the receiver skips the parameter, continues processing, and reports the unrecognized parameter. |
| [RFC9260-PAR-20](#rfc9260-par-20) | When a receiver gets an INIT or INIT ACK chunk, it sends an INIT ACK or COOKIE ECHO chunk respectively, in all four unrecognized-parameter cases. |
| [RFC9260-PAR-21](#rfc9260-par-21) | In the 00 and 01 cases, the receiver cancels the processing of the parameters after the unknown one, but it does not undo processing already done. |
| [RFC9260-PAR-22](#rfc9260-par-22) | Parameter types are unique across all chunks, and a type value is never reused with a different meaning in another chunk. |
| [RFC9260-PAR-23](#rfc9260-par-23) | The receiver of an INIT chunk puts the unrecognized parameters to be reported into the INIT ACK chunk that it sends in response. |
| [RFC9260-PAR-24](#rfc9260-par-24) | If the receiver of an INIT chunk does not establish an association, it does not put an Unrecognized Parameters error cause into an ABORT chunk. |
| [RFC9260-PAR-25](#rfc9260-par-25) | The receiver of another chunk, for example an INIT ACK chunk, bundles the ERROR chunk with the Unrecognized Parameters error cause into the response chunk. |
| [RFC9260-PAR-26](#rfc9260-par-26) | If the receiver of an INIT ACK chunk cannot bundle the ERROR chunk, it may send the ERROR chunk separately, but not before it has received the COOKIE ACK chunk. |
| [RFC9260-PAR-27](#rfc9260-par-27) | A sender puts a COOKIE ECHO chunk first in every packet that carries it. |
| [RFC9260-DATA-1](#rfc9260-data-1) | A sender uses the DATA chunk format of the RFC, with Chunk Type 0. |
| [RFC9260-DATA-2](#rfc9260-data-2) | The Res field is 4 bits wide, and a sender sets all its bits to 0. |
| [RFC9260-DATA-3](#rfc9260-data-3) | A receiver ignores the Res bits of a DATA chunk. |
| [RFC9260-DATA-4](#rfc9260-data-4) | The I bit is 1 bit wide, and the sender may set it when it can benefit from a SACK chunk sent without delay. |
| [RFC9260-DATA-5](#rfc9260-data-5) | The U bit is 1 bit wide. If the U bit is 1, the DATA chunk is unordered and has no Stream Sequence Number. |
| [RFC9260-DATA-6](#rfc9260-data-6) | The receiver ignores the Stream Sequence Number field of a DATA chunk with the U bit set. |
| [RFC9260-DATA-7](#rfc9260-data-7) | After reassembly, the receiver dispatches unordered DATA chunks to the upper layer with no attempt to reorder. |
| [RFC9260-DATA-8](#rfc9260-data-8) | If an unordered user message is fragmented, the sender sets the U bit to 1 in every fragment. |
| [RFC9260-DATA-9](#rfc9260-data-9) | The B bit is 1 bit wide. If it is set, the DATA chunk is the first fragment of a user message. |
| [RFC9260-DATA-10](#rfc9260-data-10) | The E bit is 1 bit wide. If it is set, the DATA chunk is the last fragment of a user message. |
| [RFC9260-DATA-11](#rfc9260-data-11) | The Length field of a DATA chunk is 16 bits wide. |
| [RFC9260-DATA-12](#rfc9260-data-12) | The Length counts the chunk from the Type field to the end of the User Data, without padding. One byte of user data gives a Length of 17. |
| [RFC9260-DATA-13](#rfc9260-data-13) | The Length of a DATA chunk is 16 plus the length L of the User Data, and L is greater than 0. |
| [RFC9260-DATA-14](#rfc9260-data-14) | The TSN field is 32 bits wide and holds the TSN of the DATA chunk, from 0 to 4294967295. |
| [RFC9260-DATA-15](#rfc9260-data-15) | The TSN wraps back to 0 after 4294967295. |
| [RFC9260-DATA-16](#rfc9260-data-16) | The Stream Identifier S field is 16 bits wide and identifies the stream of the user data. |
| [RFC9260-DATA-17](#rfc9260-data-17) | The Stream Sequence Number n field is 16 bits wide, holds the number of the user data within the stream, and ranges from 0 to 65535. |
| [RFC9260-DATA-18](#rfc9260-data-18) | When SCTP fragments a user message, the sender carries the same Stream Sequence Number in every fragment. |
| [RFC9260-DATA-19](#rfc9260-data-19) | The Payload Protocol Identifier field is 32 bits wide and carries the identifier that the upper layer gave to SCTP, which SCTP sends to its peer. |
| [RFC9260-DATA-20](#rfc9260-data-20) | SCTP does not use the Payload Protocol Identifier itself. |
| [RFC9260-DATA-21](#rfc9260-data-21) | The sender includes the Payload Protocol Identifier in every fragment of a user message. |
| [RFC9260-DATA-22](#rfc9260-data-22) | SCTP does not change the Payload Protocol Identifier, and the upper layer does the byte-order conversion. |
| [RFC9260-DATA-23](#rfc9260-data-23) | The Payload Protocol Identifier 0 means that the upper layer gave no identifier. |
| [RFC9260-DATA-24](#rfc9260-data-24) | The User Data field has variable length and holds the payload user data. |
| [RFC9260-DATA-25](#rfc9260-data-25) | The sender pads the end of the User Data to a 4-byte boundary with all-zero bytes. |
| [RFC9260-DATA-26](#rfc9260-data-26) | The sender does not include the padding of the User Data in the Length field. |
| [RFC9260-DATA-27](#rfc9260-data-27) | A sender never adds more than 3 bytes of padding to the User Data. |
| [RFC9260-DATA-28](#rfc9260-data-28) | A sender sets both the B and E bits to 1 in a DATA chunk of an unfragmented user message. |
| [RFC9260-DATA-29](#rfc9260-data-29) | A DATA chunk with B set to 0 and E set to 0 is a middle fragment of a multi-fragment user message. |
| [RFC9260-DATA-30](#rfc9260-data-30) | A DATA chunk with B set to 1 and E set to 0 is the first piece of a fragmented user message. |
| [RFC9260-DATA-31](#rfc9260-data-31) | A DATA chunk with B set to 0 and E set to 1 is the last piece of a fragmented user message. |
| [RFC9260-DATA-32](#rfc9260-data-32) | The receiver uses the TSNs to reassemble a fragmented user message. |
| [RFC9260-DATA-33](#rfc9260-data-33) | The TSNs of the fragments of one user message are strictly sequential. |
| [RFC9260-DATA-34](#rfc9260-data-34) | The TSNs of the DATA chunks that a sender sends are strictly sequential. |
| [RFC9260-INIT-1](#rfc9260-init-1) | The INIT chunk has Chunk Type 1. |
| [RFC9260-INIT-2](#rfc9260-init-2) | A sender includes each parameter only once in an INIT chunk, unless the text says otherwise. |
| [RFC9260-INIT-3](#rfc9260-init-3) | The five fixed-length fields of the INIT chunk (Initiate Tag, a_rwnd, Number of Outbound Streams, Number of Inbound Streams, Initial TSN) are mandatory. |
| [RFC9260-INIT-4](#rfc9260-init-4) | An INIT chunk can hold several IPv4 and IPv6 address parameters in any combination. |
| [RFC9260-INIT-5](#rfc9260-init-5) | The Reserved for ECN Capable parameter has the type value 32768 (0x8000) and is reserved for future ECN use. |
| [RFC9260-INIT-6](#rfc9260-init-6) | A sender never puts a Host Name Address parameter in an INIT chunk. |
| [RFC9260-INIT-7](#rfc9260-init-7) | The receiver of an INIT chunk with a Host Name Address parameter sends an ABORT chunk. |
| [RFC9260-INIT-8](#rfc9260-init-8) | The receiver of an INIT chunk with a Host Name Address parameter may include an Unresolvable Address error cause in the ABORT chunk. |
| [RFC9260-INIT-9](#rfc9260-init-9) | A Supported Address Types parameter lists all address types that the sender supports; without it, the sender supports any address type. |
| [RFC9260-INIT-10](#rfc9260-init-10) | If an INIT chunk has all its mandatory parameters, the receiver processes it and sends an INIT ACK chunk. |
| [RFC9260-INIT-11](#rfc9260-init-11) | The receiver of an INIT chunk may bundle an ERROR chunk with the COOKIE ACK chunk later. |
| [RFC9260-INIT-12](#rfc9260-init-12) | A restrictive receiver may send an ABORT chunk in response to an INIT chunk. |
| [RFC9260-INIT-13](#rfc9260-init-13) | The sender sets all bits of the Chunk Flags of an INIT chunk to 0, and the receiver ignores them. |
| [RFC9260-INIT-14](#rfc9260-init-14) | The Initiate Tag field is 32 bits wide. |
| [RFC9260-INIT-15](#rfc9260-init-15) | The receiver of an INIT chunk records the Initiate Tag and uses it as the Verification Tag of every packet that it sends in the association. |
| [RFC9260-INIT-16](#rfc9260-init-16) | The Initiate Tag has any value except 0. |
| [RFC9260-INIT-17](#rfc9260-init-17) | The receiver discards a packet with an INIT chunk that has an Initiate Tag of 0, with no reply. |
| [RFC9260-INIT-18](#rfc9260-init-18) | The Advertised Receiver Window Credit (a_rwnd) field is 32 bits wide. |
| [RFC9260-INIT-19](#rfc9260-init-19) | The a_rwnd is the buffer space in bytes that the sender of the INIT chunk reserved for the association. |
| [RFC9260-INIT-20](#rfc9260-init-20) | A sender never puts an a_rwnd smaller than 1500 in an INIT chunk. |
| [RFC9260-INIT-21](#rfc9260-init-21) | The receiver of an INIT chunk with an a_rwnd smaller than 1500 discards the packet. |
| [RFC9260-INIT-22](#rfc9260-init-22) | The receiver of an INIT chunk with an a_rwnd smaller than 1500 sends a packet with an ABORT chunk, with the Initiate Tag as the Verification Tag. |
| [RFC9260-INIT-23](#rfc9260-init-23) | The receiver of an INIT chunk with an a_rwnd smaller than 1500 does not change the state of any existing association. |
| [RFC9260-INIT-24](#rfc9260-init-24) | During the life of the association, the sender does not reduce the dedicated buffer space. |
| [RFC9260-INIT-25](#rfc9260-init-25) | An endpoint may change the a_rwnd value that it sends in SACK chunks. |
| [RFC9260-INIT-26](#rfc9260-init-26) | The Number of Outbound Streams (OS) field is 16 bits wide and holds the number of outbound streams that the sender wishes to create. |
| [RFC9260-INIT-27](#rfc9260-init-27) | A sender never uses the OS value 0. |
| [RFC9260-INIT-28](#rfc9260-init-28) | The receiver of an INIT chunk with OS 0 discards the packet. |
| [RFC9260-INIT-29](#rfc9260-init-29) | The receiver of an INIT chunk with OS 0 sends a packet with an ABORT chunk, with the Initiate Tag as the Verification Tag. |
| [RFC9260-INIT-30](#rfc9260-init-30) | The receiver of an INIT chunk with OS 0 does not change the state of any existing association. |
| [RFC9260-INIT-31](#rfc9260-init-31) | The Number of Inbound Streams (MIS) field is 16 bits wide and holds the maximum number of streams that the sender allows the peer to create. |
| [RFC9260-INIT-32](#rfc9260-init-32) | A sender never uses the MIS value 0. |
| [RFC9260-INIT-33](#rfc9260-init-33) | The two endpoints use the smaller of the requested and the offered number of streams, with no negotiation. |
| [RFC9260-INIT-34](#rfc9260-init-34) | The receiver of an INIT chunk with MIS 0 discards the packet. |
| [RFC9260-INIT-35](#rfc9260-init-35) | The receiver of an INIT chunk with MIS 0 sends a packet with an ABORT chunk, with the Initiate Tag as the Verification Tag. |
| [RFC9260-INIT-36](#rfc9260-init-36) | The receiver of an INIT chunk with MIS 0 does not change the state of any existing association. |
| [RFC9260-INIT-37](#rfc9260-init-37) | The Initial TSN (I-TSN) field is 32 bits wide and holds the first TSN that the sender of the INIT chunk uses. |
| [RFC9260-INIT-38](#rfc9260-init-38) | The sender sets the Initial TSN to a random value between 0 and 4294967295. |
| [RFC9260-INIT-39](#rfc9260-init-39) | A sender places all Type-Length-Value fields of an INIT chunk after its fixed-length fields. |
| [RFC9260-INIT-40](#rfc9260-init-40) | The IPv4 Address parameter has Type 5 and Length 8. |
| [RFC9260-INIT-41](#rfc9260-init-41) | The IPv4 Address field is 32 bits wide, binary encoded, and holds an IPv4 address of the sending endpoint. |
| [RFC9260-INIT-42](#rfc9260-init-42) | The IPv6 Address parameter has Type 6 and Length 20. |
| [RFC9260-INIT-43](#rfc9260-init-43) | The IPv6 Address field is 128 bits wide, binary encoded, and holds an IPv6 address of the sending endpoint. |
| [RFC9260-INIT-44](#rfc9260-init-44) | A sender never uses an IPv4-mapped IPv6 address in an IPv6 Address parameter. |
| [RFC9260-INIT-45](#rfc9260-init-45) | A sender uses an IPv4 Address parameter for an IPv4 address. |
| [RFC9260-INIT-46](#rfc9260-init-46) | An address in an IP Address parameter can be the source address of datagrams from the sender of the INIT chunk, and the destination address of datagrams from its receiver, in the association. |
| [RFC9260-INIT-47](#rfc9260-init-47) | An INIT chunk can hold more than one IP Address parameter, of the same or of different address types, when the sender is multi-homed. |
| [RFC9260-INIT-48](#rfc9260-init-48) | If the INIT chunk has at least one IP Address parameter, the receiver can use the source address of the datagram and the listed addresses as destinations. |
| [RFC9260-INIT-49](#rfc9260-init-49) | If the INIT chunk has no IP Address parameter, the receiver uses the source address of the datagram as its only destination address. |
| [RFC9260-INIT-50](#rfc9260-init-50) | The Cookie Preservative parameter has Type 9. |
| [RFC9260-INIT-51](#rfc9260-init-51) | The sender of an INIT chunk uses the Cookie Preservative parameter to suggest a longer life span for the State Cookie. |
| [RFC9260-INIT-52](#rfc9260-init-52) | The Cookie Preservative parameter has Length 8. |
| [RFC9260-INIT-53](#rfc9260-init-53) | The Suggested Cookie Life-Span Increment field is 32 bits wide and holds a number of milliseconds to add to the default cookie life span. |
| [RFC9260-INIT-54](#rfc9260-init-54) | The sender may add the Cookie Preservative parameter to an INIT chunk when it retries after a failure from a stale cookie. |
| [RFC9260-INIT-55](#rfc9260-init-55) | The receiver may ignore the suggested increase of the cookie life span. |
| [RFC9260-INIT-56](#rfc9260-init-56) | The Host Name Address parameter has Type 11. |
| [RFC9260-INIT-57](#rfc9260-init-57) | The sender of an INIT or INIT ACK chunk never includes a Host Name Address parameter. |
| [RFC9260-INIT-58](#rfc9260-init-58) | The receiver of an INIT or INIT ACK chunk with a Host Name Address parameter sends an ABORT chunk. |
| [RFC9260-INIT-59](#rfc9260-init-59) | The receiver of such a chunk may include an Unresolvable Address error cause in the ABORT chunk. |
| [RFC9260-INIT-60](#rfc9260-init-60) | The Host Name field is variable in length and holds a host name in host name syntax. |
| [RFC9260-INIT-61](#rfc9260-init-61) | The sender includes at least one null terminator in the Host Name string and counts it in the length. |
| [RFC9260-INIT-62](#rfc9260-init-62) | The Supported Address Types parameter has Type 12. |
| [RFC9260-INIT-63](#rfc9260-init-63) | The sender of the INIT chunk uses the Supported Address Types parameter to list all address types that it supports. |
| [RFC9260-INIT-64](#rfc9260-init-64) | The Address Type field is 16 bits wide and holds the type value of the address parameter, for example 5 for IPv4 and 6 for IPv6. |
| [RFC9260-INIT-65](#rfc9260-init-65) | A sender never uses the Host Name Address type value when it sends a Supported Address Types parameter. |
| [RFC9260-INIT-66](#rfc9260-init-66) | The receiver ignores the Host Name Address type value in a received Supported Address Types parameter. |
| [RFC9260-INITACK-1](#rfc9260-initack-1) | The Chunk Type of an INIT ACK chunk is 2. |
| [RFC9260-INITACK-2](#rfc9260-initack-2) | The sender sets all bits of the Chunk Flags field of an INIT ACK chunk to 0, and the receiver ignores them. |
| [RFC9260-INITACK-3](#rfc9260-initack-3) | The Initiate Tag, a_rwnd, Number of Outbound Streams, Number of Inbound Streams and Initial TSN fields are mandatory in an INIT ACK chunk. |
| [RFC9260-INITACK-4](#rfc9260-initack-4) | An INIT ACK chunk carries the State Cookie parameter as a mandatory parameter of type 7. |
| [RFC9260-INITACK-5](#rfc9260-initack-5) | An INIT ACK chunk may carry IPv4 Address parameters (type 5) and IPv6 Address parameters (type 6), in any number and combination. |
| [RFC9260-INITACK-6](#rfc9260-initack-6) | An INIT ACK chunk may carry an Unrecognized Parameter parameter of type 8. |
| [RFC9260-INITACK-7](#rfc9260-initack-7) | Type 32768 (0x8000) is reserved for the ECN Capable parameter, which is optional in an INIT ACK chunk. |
| [RFC9260-INITACK-8](#rfc9260-initack-8) | An INIT ACK chunk does not carry a Host Name Address parameter (type 11, deprecated). |
| [RFC9260-INITACK-9](#rfc9260-initack-9) | The receiver of an INIT ACK chunk that holds a Host Name Address parameter sends an ABORT chunk. |
| [RFC9260-INITACK-10](#rfc9260-initack-10) | That ABORT chunk may include an Unresolvable Address error cause. |
| [RFC9260-INITACK-11](#rfc9260-initack-11) | The Initiate Tag field is 32 bits wide. |
| [RFC9260-INITACK-12](#rfc9260-initack-12) | The receiver of an INIT ACK chunk records the value of the Initiate Tag. |
| [RFC9260-INITACK-13](#rfc9260-initack-13) | The receiver of an INIT ACK chunk puts the Initiate Tag into the Verification Tag of every packet that it sends in this association. |
| [RFC9260-INITACK-14](#rfc9260-initack-14) | The sender of an INIT ACK chunk never sets the Initiate Tag to 0. |
| [RFC9260-INITACK-15](#rfc9260-initack-15) | An endpoint in the COOKIE-WAIT state that receives an INIT ACK chunk with Initiate Tag 0 destroys the TCB. |
| [RFC9260-INITACK-16](#rfc9260-initack-16) | That endpoint sends an ABORT chunk with the T bit set. |
| [RFC9260-INITACK-17](#rfc9260-initack-17) | An endpoint in a state other than CLOSED or COOKIE-WAIT discards an INIT ACK chunk with Initiate Tag 0 without a reply. |
| [RFC9260-INITACK-18](#rfc9260-initack-18) | The a_rwnd field of an INIT ACK chunk is 32 bits wide. |
| [RFC9260-INITACK-19](#rfc9260-initack-19) | The a_rwnd value is the buffer space in bytes that the sender of the INIT ACK chunk reserved for the association. |
| [RFC9260-INITACK-20](#rfc9260-initack-20) | The sender of an INIT ACK chunk never sets a_rwnd below 1500. |
| [RFC9260-INITACK-21](#rfc9260-initack-21) | The receiver of an INIT ACK chunk with a_rwnd below 1500 discards the packet. |
| [RFC9260-INITACK-22](#rfc9260-initack-22) | That receiver sends a packet with an ABORT chunk, and uses the Initiate Tag as the Verification Tag. |
| [RFC9260-INITACK-23](#rfc9260-initack-23) | That receiver does not change the state of any existing association. |
| [RFC9260-INITACK-24](#rfc9260-initack-24) | The sender of an INIT ACK chunk does not reduce the buffer space of the association during its life. |
| [RFC9260-INITACK-25](#rfc9260-initack-25) | An endpoint may change the a_rwnd value that it sends in SACK chunks. |
| [RFC9260-INITACK-26](#rfc9260-initack-26) | The Number of Outbound Streams field is 16 bits wide. |
| [RFC9260-INITACK-27](#rfc9260-initack-27) | The Number of Outbound Streams is the number of outbound streams that the sender of the INIT ACK chunk wishes to create. |
| [RFC9260-INITACK-28](#rfc9260-initack-28) | The sender of an INIT ACK chunk never sets Number of Outbound Streams to 0. |
| [RFC9260-INITACK-29](#rfc9260-initack-29) | The Number of Outbound Streams never exceeds the MIS value of the INIT chunk. |
| [RFC9260-INITACK-30](#rfc9260-initack-30) | An endpoint in the COOKIE-WAIT state that receives an INIT ACK chunk with OS 0 destroys the TCB. |
| [RFC9260-INITACK-31](#rfc9260-initack-31) | That endpoint sends an ABORT chunk. |
| [RFC9260-INITACK-32](#rfc9260-initack-32) | An endpoint in a state other than CLOSED or COOKIE-WAIT discards an INIT ACK chunk with OS 0 without a reply. |
| [RFC9260-INITACK-33](#rfc9260-initack-33) | The Number of Inbound Streams field is 16 bits wide. |
| [RFC9260-INITACK-34](#rfc9260-initack-34) | The Number of Inbound Streams is the maximum number of streams that the sender of the INIT ACK chunk allows the peer to create. |
| [RFC9260-INITACK-35](#rfc9260-initack-35) | The sender of an INIT ACK chunk never sets Number of Inbound Streams to 0. |
| [RFC9260-INITACK-36](#rfc9260-initack-36) | The endpoints do not negotiate the number of streams. Each endpoint uses the minimum of the requested and the offered number. |
| [RFC9260-INITACK-37](#rfc9260-initack-37) | An endpoint in the COOKIE-WAIT state that receives an INIT ACK chunk with MIS 0 destroys the TCB. |
| [RFC9260-INITACK-38](#rfc9260-initack-38) | That endpoint sends an ABORT chunk. |
| [RFC9260-INITACK-39](#rfc9260-initack-39) | An endpoint in a state other than CLOSED or COOKIE-WAIT discards an INIT ACK chunk with MIS 0 without a reply. |
| [RFC9260-INITACK-40](#rfc9260-initack-40) | The Initial TSN field is 32 bits wide. |
| [RFC9260-INITACK-41](#rfc9260-initack-41) | The Initial TSN is the TSN that the sender of the INIT ACK chunk uses first. |
| [RFC9260-INITACK-42](#rfc9260-initack-42) | The sender sets the Initial TSN to a random value from 0 to 4294967295. |
| [RFC9260-INITACK-43](#rfc9260-initack-43) | An implementation is prepared to receive an INIT ACK chunk that is larger than 1500 bytes. |
| [RFC9260-INITACK-44](#rfc9260-initack-44) | The receiver of an INIT ACK chunk with all mandatory parameters processes it and sends a COOKIE ECHO chunk. |
| [RFC9260-INITACK-45](#rfc9260-initack-45) | The receiver of the INIT ACK chunk may bundle an ERROR chunk with the COOKIE ECHO chunk. |
| [RFC9260-INITACK-46](#rfc9260-initack-46) | A restrictive implementation may send an ABORT chunk in response to the INIT ACK chunk. |
| [RFC9260-INITACK-47](#rfc9260-initack-47) | Each IP Address parameter in an INIT ACK chunk, with the source port, is a valid transport address of the sender for the life of the association. |
| [RFC9260-INITACK-48](#rfc9260-initack-48) | If the INIT ACK chunk has at least one IP Address parameter, the receiver may use the source address of the datagram and the listed addresses as destinations. |
| [RFC9260-INITACK-49](#rfc9260-initack-49) | If the INIT ACK chunk has no IP Address parameter, the receiver uses the source address of the datagram as the only destination address. |
| [RFC9260-INITACK-50](#rfc9260-initack-50) | Any Type-Length-Value field in an INIT ACK chunk comes after the fixed-length fields. |
| [RFC9260-INITACK-51](#rfc9260-initack-51) | An INIT ACK chunk does not hold a Host Name Address parameter. |
| [RFC9260-INITACK-52](#rfc9260-initack-52) | The State Cookie parameter has type 7. |
| [RFC9260-INITACK-53](#rfc9260-initack-53) | The Cookie field of the State Cookie parameter has variable length. |
| [RFC9260-INITACK-54](#rfc9260-initack-54) | The Cookie holds all state and parameter information that the sender needs to create the association, and a Message Authentication Code. |
| [RFC9260-INITACK-55](#rfc9260-initack-55) | The Unrecognized Parameter parameter has type 8. |
| [RFC9260-INITACK-56](#rfc9260-initack-56) | The sender returns this parameter to the originator of an INIT chunk that holds an unrecognized parameter whose type says that it is reported. |
| [RFC9260-INITACK-57](#rfc9260-initack-57) | The Parameter Value field holds the unrecognized parameter copied from the INIT chunk with its type, length and value. |
| [RFC9260-SACK-1](#rfc9260-sack-1) | The SACK chunk acknowledges received DATA chunks and tells the peer about gaps in the received TSNs. |
| [RFC9260-SACK-2](#rfc9260-sack-2) | The Chunk Type of a SACK chunk is 3. |
| [RFC9260-SACK-3](#rfc9260-sack-3) | A SACK chunk holds the Cumulative TSN Ack, a_rwnd, Number of Gap Ack Blocks and Number of Duplicate TSNs fields. |
| [RFC9260-SACK-4](#rfc9260-sack-4) | The Cumulative TSN Ack acknowledges all TSNs less than or equal to its value. |
| [RFC9260-SACK-5](#rfc9260-sack-5) | A Gap Ack Block acknowledges a subsequence of TSNs that the receiver got after a break in the sequence. |
| [RFC9260-SACK-6](#rfc9260-sack-6) | The Gap Ack Blocks are isolated. The TSN before and the TSN after each block are not received. |
| [RFC9260-SACK-7](#rfc9260-sack-7) | All TSNs in Gap Ack Blocks are greater than the Cumulative TSN Ack. |
| [RFC9260-SACK-8](#rfc9260-sack-8) | The Chunk Flags field of a SACK chunk is 8 bits wide. The sender sets it to 0, and the receiver ignores it. |
| [RFC9260-SACK-9](#rfc9260-sack-9) | The Cumulative TSN Ack field is 32 bits wide. |
| [RFC9260-SACK-10](#rfc9260-sack-10) | The Cumulative TSN Ack is the largest TSN such that it and all smaller TSNs are received and the next one is not. |
| [RFC9260-SACK-11](#rfc9260-sack-11) | If no DATA chunk is received, the Cumulative TSN Ack is the Initial TSN of the peer minus one. |
| [RFC9260-SACK-12](#rfc9260-sack-12) | The a_rwnd field of a SACK chunk is 32 bits wide. |
| [RFC9260-SACK-13](#rfc9260-sack-13) | The a_rwnd tells the updated receive buffer space in bytes of the sender of the SACK chunk. |
| [RFC9260-SACK-14](#rfc9260-sack-14) | The Number of Gap Ack Blocks field is 16 bits wide. |
| [RFC9260-SACK-15](#rfc9260-sack-15) | The Number of Gap Ack Blocks is the number of Gap Ack Blocks in the SACK chunk. |
| [RFC9260-SACK-16](#rfc9260-sack-16) | The Number of Duplicate TSNs field is 16 bits wide. |
| [RFC9260-SACK-17](#rfc9260-sack-17) | The Number of Duplicate TSNs is the number of duplicate TSNs that the endpoint received. The list of duplicates follows the Gap Ack Block list. |
| [RFC9260-SACK-18](#rfc9260-sack-18) | The Gap Ack Block fields repeat once per block, up to the Number of Gap Ack Blocks. |
| [RFC9260-SACK-19](#rfc9260-sack-19) | All DATA chunks with TSN from Cumulative TSN Ack plus Start to Cumulative TSN Ack plus End are assumed received. |
| [RFC9260-SACK-20](#rfc9260-sack-20) | The Gap Ack Block Start field is 16 bits wide. |
| [RFC9260-SACK-21](#rfc9260-sack-21) | The Start field is an offset from the Cumulative TSN Ack. The sum is the lowest received TSN of the block. |
| [RFC9260-SACK-22](#rfc9260-sack-22) | The Gap Ack Block End field is 16 bits wide. |
| [RFC9260-SACK-23](#rfc9260-sack-23) | The End field is an offset from the Cumulative TSN Ack. The sum is the highest received TSN of the block. |
| [RFC9260-SACK-24](#rfc9260-sack-24) | For the received TSNs 10, 11, 12, 14, 15 and 17 and a_rwnd 4660, the parameter part of the SACK chunk has fixed values. |
| [RFC9260-SACK-25](#rfc9260-sack-25) | The Duplicate TSN field is 32 bits wide. |
| [RFC9260-SACK-26](#rfc9260-sack-26) | The receiver adds each duplicate TSN to the list of duplicates before it sends the SACK chunk. |
| [RFC9260-SACK-27](#rfc9260-sack-27) | The duplicate count restarts at zero after each SACK chunk. |
| [RFC9260-SACK-28](#rfc9260-sack-28) | A TSN received three times is listed twice. One more copy after the SACK chunk is listed once in the next SACK chunk. |
| [RFC9260-HB-1](#rfc9260-hb-1) | An endpoint sends a HEARTBEAT chunk to probe the reachability of a destination transport address of the association. |
| [RFC9260-HB-2](#rfc9260-hb-2) | The Heartbeat Information is a variable-length opaque structure that only the sender understands. |
| [RFC9260-HB-3](#rfc9260-hb-3) | The Chunk Type of a HEARTBEAT chunk is 4. |
| [RFC9260-HB-4](#rfc9260-hb-4) | The sender sets the Chunk Flags of a HEARTBEAT chunk (8 bits) to 0, and the receiver ignores them. |
| [RFC9260-HB-5](#rfc9260-hb-5) | The Heartbeat Length field is 16 bits wide. |
| [RFC9260-HB-6](#rfc9260-hb-6) | The sender sets Heartbeat Length to the size of the chunk in bytes, with the chunk header and the Heartbeat Information. |
| [RFC9260-HB-7](#rfc9260-hb-7) | The Heartbeat Information field is a variable-length parameter in the format of Section 3.2.1. |
| [RFC9260-HB-8](#rfc9260-hb-8) | The Heartbeat Info parameter is mandatory in a HEARTBEAT chunk and has type 1. |
| [RFC9260-HB-9](#rfc9260-hb-9) | The Sender-Specific Heartbeat Info includes the current time and the destination transport address of the HEARTBEAT chunk. |
| [RFC9260-HB-10](#rfc9260-hb-10) | The receiver reflects the Sender-Specific Heartbeat Info in the HEARTBEAT ACK chunk. |
| [RFC9260-HB-11](#rfc9260-hb-11) | A HEARTBEAT chunk that is used for path verification includes a random nonce of at least 64 bits. |
| [RFC9260-HB-12](#rfc9260-hb-12) | An endpoint answers a HEARTBEAT chunk with a HEARTBEAT ACK chunk. |
| [RFC9260-HB-13](#rfc9260-hb-13) | The packet with the HEARTBEAT ACK chunk goes to the source IP address of the datagram that held the HEARTBEAT chunk. |
| [RFC9260-HB-14](#rfc9260-hb-14) | The Chunk Type of a HEARTBEAT ACK chunk is 5. |
| [RFC9260-HB-15](#rfc9260-hb-15) | The sender sets the Chunk Flags of a HEARTBEAT ACK chunk (8 bits) to 0, and the receiver ignores them. |
| [RFC9260-HB-16](#rfc9260-hb-16) | The Heartbeat Ack Length field is 16 bits wide. |
| [RFC9260-HB-17](#rfc9260-hb-17) | The sender sets Heartbeat Ack Length to the size of the chunk in bytes, with the chunk header and the Heartbeat Information. |
| [RFC9260-HB-18](#rfc9260-hb-18) | The Heartbeat Information of a HEARTBEAT ACK chunk is the Heartbeat Info parameter of the HEARTBEAT chunk that it answers. |
| [RFC9260-HB-19](#rfc9260-hb-19) | The Heartbeat Info parameter is mandatory in a HEARTBEAT ACK chunk and has type 1. |
| [RFC9260-ABORT-1](#rfc9260-abort-1) | The sender of an ABORT chunk uses it to close the association. |
| [RFC9260-ABORT-2](#rfc9260-abort-2) | An ABORT chunk may hold error causes that tell the reason of the abort. |
| [RFC9260-ABORT-3](#rfc9260-abort-3) | The sender does not bundle DATA chunks with an ABORT chunk. |
| [RFC9260-ABORT-4](#rfc9260-abort-4) | The sender may bundle control chunks other than INIT, INIT ACK and SHUTDOWN COMPLETE with an ABORT chunk, and places them before the ABORT chunk. |
| [RFC9260-ABORT-5](#rfc9260-abort-5) | The receiver ignores control chunks that follow an ABORT chunk in the packet. |
| [RFC9260-ABORT-6](#rfc9260-abort-6) | An endpoint that receives an ABORT chunk with a format error, or with no TCB found, discards it silently. |
| [RFC9260-ABORT-7](#rfc9260-abort-7) | An endpoint that receives an ABORT chunk never answers it with an ABORT chunk. |
| [RFC9260-ABORT-8](#rfc9260-abort-8) | The Chunk Type of an ABORT chunk is 6. |
| [RFC9260-ABORT-9](#rfc9260-abort-9) | The Chunk Flags field of an ABORT chunk is 8 bits wide: 7 reserved bits and the T bit. |
| [RFC9260-ABORT-10](#rfc9260-abort-10) | The sender sets the 7 reserved bits to 0, and the receiver ignores them. |
| [RFC9260-ABORT-11](#rfc9260-abort-11) | The sender sets the T bit to 0 if the Verification Tag is the one the peer expects. |
| [RFC9260-ABORT-12](#rfc9260-abort-12) | The sender sets the T bit to 1 if it reflects the Verification Tag. |
| [RFC9260-ABORT-13](#rfc9260-abort-13) | Reflecting means that the sent Verification Tag equals the received one. |
| [RFC9260-ABORT-14](#rfc9260-abort-14) | The Length field of an ABORT chunk is 16 bits wide. |
| [RFC9260-ABORT-15](#rfc9260-abort-15) | The sender sets Length to the size of the chunk in bytes, with the chunk header and all error causes. |
| [RFC9260-ABORT-16](#rfc9260-abort-16) | An ABORT chunk holds zero or more error causes. |
| [RFC9260-SHUT-1](#rfc9260-shut-1) | An endpoint uses the SHUTDOWN chunk to start a graceful close of the association. |
| [RFC9260-SHUT-2](#rfc9260-shut-2) | The Chunk Type of a SHUTDOWN chunk is 7. |
| [RFC9260-SHUT-3](#rfc9260-shut-3) | The sender sets the Chunk Flags of a SHUTDOWN chunk (8 bits) to 0, and the receiver ignores them. |
| [RFC9260-SHUT-4](#rfc9260-shut-4) | The Length field of a SHUTDOWN chunk is 16 bits wide and has the value 8. |
| [RFC9260-SHUT-5](#rfc9260-shut-5) | The Cumulative TSN Ack field of a SHUTDOWN chunk is 32 bits wide. |
| [RFC9260-SHUT-6](#rfc9260-shut-6) | The Cumulative TSN Ack of a SHUTDOWN chunk is the largest TSN such that it and all smaller TSNs are received. |
| [RFC9260-SHUT-7](#rfc9260-shut-7) | A SHUTDOWN chunk has no Gap Ack Blocks, so it cannot acknowledge TSNs that arrive out of order. |
| [RFC9260-SHUT-8](#rfc9260-shut-8) | The receiver of a SHUTDOWN chunk does not take the lack of a Gap Ack Block as a renege. |
| [RFC9260-SHUT-9](#rfc9260-shut-9) | The sender of a SHUTDOWN chunk may bundle a SACK chunk to show gaps in the received TSNs. |
| [RFC9260-SHUT-10](#rfc9260-shut-10) | An endpoint uses the SHUTDOWN ACK chunk to acknowledge a SHUTDOWN chunk at the end of the shutdown process. |
| [RFC9260-SHUT-11](#rfc9260-shut-11) | The SHUTDOWN ACK chunk has no parameters. |
| [RFC9260-SHUT-12](#rfc9260-shut-12) | The Chunk Type of a SHUTDOWN ACK chunk is 8 and its Length is 4. |
| [RFC9260-SHUT-13](#rfc9260-shut-13) | The sender sets the Chunk Flags of a SHUTDOWN ACK chunk (8 bits) to 0, and the receiver ignores them. |
| [RFC9260-SHUT-14](#rfc9260-shut-14) | An endpoint uses the SHUTDOWN COMPLETE chunk to acknowledge a SHUTDOWN ACK chunk at the end of the shutdown process. |
| [RFC9260-SHUT-15](#rfc9260-shut-15) | The SHUTDOWN COMPLETE chunk has no parameters. |
| [RFC9260-SHUT-16](#rfc9260-shut-16) | The Chunk Type of a SHUTDOWN COMPLETE chunk is 14 and its Length is 4. |
| [RFC9260-SHUT-17](#rfc9260-shut-17) | The Chunk Flags field of a SHUTDOWN COMPLETE chunk is 8 bits wide: 7 reserved bits and the T bit. |
| [RFC9260-SHUT-18](#rfc9260-shut-18) | The sender sets the 7 reserved bits to 0, and the receiver ignores them. |
| [RFC9260-SHUT-19](#rfc9260-shut-19) | The sender sets the T bit to 0 if the Verification Tag is the one the peer expects. |
| [RFC9260-SHUT-20](#rfc9260-shut-20) | The sender sets the T bit to 1 if it reflects the Verification Tag. |
| [RFC9260-SHUT-21](#rfc9260-shut-21) | Reflecting means that the sent Verification Tag equals the received one. |
| [RFC9260-ERR-1](#rfc9260-err-1) | An endpoint sends an ERROR chunk to tell its peer about certain error conditions. |
| [RFC9260-ERR-2](#rfc9260-err-2) | An ERROR chunk holds one or more error causes. |
| [RFC9260-ERR-3](#rfc9260-err-3) | An Operation Error is not fatal in itself, but the corresponding error cause may go in an ABORT chunk to report a fatal condition. |
| [RFC9260-ERR-4](#rfc9260-err-4) | The Chunk Type of an ERROR chunk is 9. |
| [RFC9260-ERR-5](#rfc9260-err-5) | The sender sets the Chunk Flags of an ERROR chunk (8 bits) to 0, and the receiver ignores them. |
| [RFC9260-ERR-6](#rfc9260-err-6) | The Length field of an ERROR chunk is 16 bits wide. |
| [RFC9260-ERR-7](#rfc9260-err-7) | The sender sets Length to the size of the chunk in bytes, with the chunk header and all error causes. |
| [RFC9260-ERR-8](#rfc9260-err-8) | An error cause has the format of a variable-length parameter: Cause Code, Cause Length and Cause-Specific Information. |
| [RFC9260-ERR-9](#rfc9260-err-9) | The Cause Code field is 16 bits wide and defines the type of the error condition. |
| [RFC9260-ERR-10](#rfc9260-err-10) | The Cause Length field is 16 bits wide. |
| [RFC9260-ERR-11](#rfc9260-err-11) | The sender sets Cause Length to the size of the error cause in bytes, with the Cause Code, Cause Length and Cause-Specific Information. |
| [RFC9260-ERR-12](#rfc9260-err-12) | The Cause-Specific Information field has variable length and carries the details of the error. |
| [RFC9260-ERR-13](#rfc9260-err-13) | The Invalid Stream Identifier cause tells that the endpoint received a DATA chunk on a nonexistent stream. |
| [RFC9260-ERR-14](#rfc9260-err-14) | The Cause Code of Invalid Stream Identifier is 1 and the Cause Length is 8. |
| [RFC9260-ERR-15](#rfc9260-err-15) | The Stream Identifier field is 16 bits wide and holds the Stream Identifier of the DATA chunk received in error. |
| [RFC9260-ERR-16](#rfc9260-err-16) | The Reserved field is 16 bits wide. The sender sets it to 0, and the receiver ignores it. |
| [RFC9260-ERR-17](#rfc9260-err-17) | The Missing Mandatory Parameter cause tells that one or more mandatory TLV parameters are missing in a received INIT or INIT ACK chunk. |
| [RFC9260-ERR-18](#rfc9260-err-18) | The Cause Code of Missing Mandatory Parameter is 2 and the Cause Length is 8 plus N times 2. |
| [RFC9260-ERR-19](#rfc9260-err-19) | The Number of missing params field is 32 bits wide and holds the number of parameter types in the cause. |
| [RFC9260-ERR-20](#rfc9260-err-20) | Each Missing Param Type field is 16 bits wide and holds the number of a missing mandatory parameter. |
| [RFC9260-ERR-21](#rfc9260-err-21) | The Stale Cookie cause tells that a valid State Cookie has expired. |
| [RFC9260-ERR-22](#rfc9260-err-22) | The Cause Code of Stale Cookie is 3 and the Cause Length is 8. |
| [RFC9260-ERR-23](#rfc9260-err-23) | The Measure of Staleness field is 32 bits wide. It holds the difference, rounded up in microseconds, between the current time and the expiry time of the cookie. |
| [RFC9260-ERR-24](#rfc9260-err-24) | The sender of this cause may report how long past expiry the cookie is, with a non-zero value. |
| [RFC9260-ERR-25](#rfc9260-err-25) | If the sender does not report the staleness, it sets the field to 0. |
| [RFC9260-ERR-26](#rfc9260-err-26) | The Out of Resource cause tells that the sender is out of resource. It is usually sent with or within an ABORT chunk. |
| [RFC9260-ERR-27](#rfc9260-err-27) | The Cause Code of Out of Resource is 4 and the Cause Length is 4. |
| [RFC9260-ERR-28](#rfc9260-err-28) | The Unresolvable Address cause tells that the sender cannot resolve an address parameter, for example for an unsupported address type. It is usually sent with or within an ABORT chunk. |
| [RFC9260-ERR-29](#rfc9260-err-29) | The Cause Code of Unresolvable Address is 5. |
| [RFC9260-ERR-30](#rfc9260-err-30) | The Unresolvable Address field has variable length and holds the complete TLV of the address or host name parameter that cannot be resolved. |
| [RFC9260-ERR-31](#rfc9260-err-31) | The Unrecognized Chunk Type cause goes to the originator of a chunk that the receiver does not understand, when the upper bits of the Chunk Type are 01 or 11. |
| [RFC9260-ERR-32](#rfc9260-err-32) | The Cause Code of Unrecognized Chunk Type is 6. |
| [RFC9260-ERR-33](#rfc9260-err-33) | The Unrecognized Chunk field has variable length and holds the unrecognized chunk with its Chunk Type, Chunk Flags and Chunk Length. |
| [RFC9260-ERR-34](#rfc9260-err-34) | The Invalid Mandatory Parameter cause goes to the originator of an INIT or INIT ACK chunk that has a mandatory parameter with an invalid value. |
| [RFC9260-ERR-35](#rfc9260-err-35) | The Cause Code of Invalid Mandatory Parameter is 7 and the Cause Length is 4. |
| [RFC9260-ERR-36](#rfc9260-err-36) | The Unrecognized Parameters cause goes to the originator of an INIT ACK chunk when the receiver does not recognize one or more optional TLV parameters. |
| [RFC9260-ERR-37](#rfc9260-err-37) | The Cause Code of Unrecognized Parameters is 8. |
| [RFC9260-ERR-38](#rfc9260-err-38) | The Unrecognized Parameters field has variable length and holds the unrecognized parameters copied from the INIT ACK chunk with their TLV. |
| [RFC9260-ERR-39](#rfc9260-err-39) | This cause is normally in an ERROR chunk bundled with the COOKIE ECHO chunk, when the sender wishes to report unrecognized parameters. |
| [RFC9260-ERR-40](#rfc9260-err-40) | The No User Data cause goes to the originator of a DATA chunk that has no user data. |
| [RFC9260-ERR-41](#rfc9260-err-41) | The Cause Code of No User Data is 9 and the Cause Length is 8. |
| [RFC9260-ERR-42](#rfc9260-err-42) | The TSN field is 32 bits wide and holds the TSN of the DATA chunk that has no user data. |
| [RFC9260-ERR-43](#rfc9260-err-43) | This cause is normally returned in an ABORT chunk. |
| [RFC9260-ERR-44](#rfc9260-err-44) | The Cookie Received While Shutting Down cause tells that a COOKIE ECHO chunk arrived in the SHUTDOWN-ACK-SENT state. It is usually in an ERROR chunk bundled with the retransmitted SHUTDOWN ACK chunk. |
| [RFC9260-ERR-45](#rfc9260-err-45) | The Cause Code of Cookie Received While Shutting Down is 10 and the Cause Length is 4. |
| [RFC9260-ERR-46](#rfc9260-err-46) | The Restart of an Association with New Addresses cause tells that an INIT chunk on an existing association added addresses. It lists the new addresses and is normally part of an ABORT chunk that refuses the INIT chunk. |
| [RFC9260-ERR-47](#rfc9260-err-47) | The Cause Code of Restart of an Association with New Addresses is 11. |
| [RFC9260-ERR-48](#rfc9260-err-48) | Each New Address TLV is an exact copy of the new TLV from the INIT chunk, with Parameter Type and Parameter Length. |
| [RFC9260-ERR-49](#rfc9260-err-49) | The User-Initiated Abort cause may be in an ABORT chunk that the sender sends because of an upper-layer request. |
| [RFC9260-ERR-50](#rfc9260-err-50) | The upper layer can give an Upper Layer Abort Reason that SCTP carries unchanged. The peer may deliver it to its upper layer. |
| [RFC9260-ERR-51](#rfc9260-err-51) | The Cause Code of User-Initiated Abort is 12. |
| [RFC9260-ERR-52](#rfc9260-err-52) | The Protocol Violation cause may be in an ABORT chunk that the sender sends because it detects a protocol violation of the peer that no other cause covers. |
| [RFC9260-ERR-53](#rfc9260-err-53) | An implementation may add information about the kind of protocol violation. |
| [RFC9260-ERR-54](#rfc9260-err-54) | The Cause Code of Protocol Violation is 13. |
| [RFC9260-COOKIE-1](#rfc9260-cookie-1) | The COOKIE ECHO chunk is used only during the initialization of an association. |
| [RFC9260-COOKIE-2](#rfc9260-cookie-2) | The initiator sends the COOKIE ECHO chunk to its peer to complete the initialization. |
| [RFC9260-COOKIE-3](#rfc9260-cookie-3) | The COOKIE ECHO chunk comes before any DATA chunk that the sender sends in the association. |
| [RFC9260-COOKIE-4](#rfc9260-cookie-4) | The sender may bundle the COOKIE ECHO chunk with one or more DATA chunks in one packet. |
| [RFC9260-COOKIE-5](#rfc9260-cookie-5) | The Chunk Type of a COOKIE ECHO chunk is 10. |
| [RFC9260-COOKIE-6](#rfc9260-cookie-6) | The sender sets the Chunk Flags of a COOKIE ECHO chunk (8 bits) to 0, and the receiver ignores them. |
| [RFC9260-COOKIE-7](#rfc9260-cookie-7) | The Length field of a COOKIE ECHO chunk is 16 bits wide. |
| [RFC9260-COOKIE-8](#rfc9260-cookie-8) | The sender sets Length to the size of the chunk in bytes: the 4 bytes of the chunk header and the size of the cookie. |
| [RFC9260-COOKIE-9](#rfc9260-cookie-9) | The Cookie field has variable size. |
| [RFC9260-COOKIE-10](#rfc9260-cookie-10) | The Cookie field holds the exact cookie from the State Cookie parameter of the INIT ACK chunk. |
| [RFC9260-COOKIE-11](#rfc9260-cookie-11) | An implementation makes the cookie as small as possible. |
| [RFC9260-COOKIE-12](#rfc9260-cookie-12) | The data of the State Cookie value is the chunk value of the COOKIE ECHO chunk. The COOKIE ECHO chunk has no State Cookie parameter. |
| [RFC9260-COOKIE-13](#rfc9260-cookie-13) | The COOKIE ACK chunk is used only during the initialization of an association. |
| [RFC9260-COOKIE-14](#rfc9260-cookie-14) | The receiver of a COOKIE ECHO chunk sends a COOKIE ACK chunk to acknowledge it. |
| [RFC9260-COOKIE-15](#rfc9260-cookie-15) | The COOKIE ACK chunk comes before any DATA or SACK chunk that the sender sends in the association. |
| [RFC9260-COOKIE-16](#rfc9260-cookie-16) | The sender may bundle the COOKIE ACK chunk with DATA chunks or SACK chunks in one packet. |
| [RFC9260-COOKIE-17](#rfc9260-cookie-17) | The Chunk Type of a COOKIE ACK chunk is 11 and its Length is 4. |
| [RFC9260-COOKIE-18](#rfc9260-cookie-18) | The sender sets the Chunk Flags of a COOKIE ACK chunk (8 bits) to 0, and the receiver ignores them. |
| [RFC9260-STATE-1](#rfc9260-state-1) | In any state, an endpoint that receives an ABORT chunk deletes its TCB and goes to CLOSED. |
| [RFC9260-STATE-2](#rfc9260-state-2) | In any state, an endpoint that gets an [ABORT] user primitive sends an ABORT chunk, deletes its TCB and goes to CLOSED. |
| [RFC9260-STATE-3](#rfc9260-state-3) | In the CLOSED state, an endpoint that receives an INIT chunk generates a State Cookie, sends an INIT ACK chunk and stays in CLOSED. |
| [RFC9260-STATE-4](#rfc9260-state-4) | In the CLOSED state, an [ASSOCIATE] primitive makes the endpoint create a TCB, send an INIT chunk, start the T1-init timer and enter COOKIE-WAIT. |
| [RFC9260-STATE-5](#rfc9260-state-5) | In the CLOSED state, an endpoint that receives a valid COOKIE ECHO chunk creates a TCB, sends a COOKIE ACK chunk and enters ESTABLISHED. |
| [RFC9260-STATE-6](#rfc9260-state-6) | In the COOKIE-WAIT state, an endpoint that receives an INIT ACK chunk sends a COOKIE ECHO chunk, stops the T1-init timer, starts the T1-cookie timer and enters COOKIE-ECHOED. |
| [RFC9260-STATE-7](#rfc9260-state-7) | In the COOKIE-ECHOED state, an endpoint that receives a COOKIE ACK chunk stops the T1-cookie timer and enters ESTABLISHED. |
| [RFC9260-STATE-8](#rfc9260-state-8) | In the ESTABLISHED state, a [SHUTDOWN] primitive makes the endpoint check its outstanding DATA chunks and enter SHUTDOWN-PENDING. |
| [RFC9260-STATE-9](#rfc9260-state-9) | In the SHUTDOWN-PENDING state, an endpoint with no more outstanding DATA chunks sends a SHUTDOWN chunk, starts the T2-shutdown timer and enters SHUTDOWN-SENT. |
| [RFC9260-STATE-10](#rfc9260-state-10) | In the ESTABLISHED state, an endpoint that receives a SHUTDOWN chunk checks its outstanding DATA chunks and enters SHUTDOWN-RECEIVED. |
| [RFC9260-STATE-11](#rfc9260-state-11) | In the SHUTDOWN-SENT state, an endpoint that receives a SHUTDOWN ACK chunk stops the T2-shutdown timer, sends a SHUTDOWN COMPLETE chunk, deletes its TCB and goes to CLOSED. |
| [RFC9260-STATE-12](#rfc9260-state-12) | In the SHUTDOWN-SENT state, an endpoint that receives a SHUTDOWN chunk sends a SHUTDOWN ACK chunk, starts the T2-shutdown timer and enters SHUTDOWN-ACK-SENT. |
| [RFC9260-STATE-13](#rfc9260-state-13) | In the SHUTDOWN-RECEIVED state, an endpoint with no more outstanding DATA chunks sends a SHUTDOWN ACK chunk, starts the T2-shutdown timer and enters SHUTDOWN-ACK-SENT. |
| [RFC9260-STATE-14](#rfc9260-state-14) | In the SHUTDOWN-ACK-SENT state, an endpoint that receives a SHUTDOWN COMPLETE chunk stops the T2-shutdown timer, deletes its TCB and goes to CLOSED (case A). |
| [RFC9260-STATE-15](#rfc9260-state-15) | In the SHUTDOWN-ACK-SENT state, an endpoint that receives a SHUTDOWN ACK chunk stops the T2-shutdown timer, sends a SHUTDOWN COMPLETE chunk, deletes its TCB and goes to CLOSED (case B). |
| [RFC9260-STATE-16](#rfc9260-state-16) | A receiver silently discards a packet with a COOKIE ECHO chunk whose State Cookie fails the integrity check. |
| [RFC9260-STATE-17](#rfc9260-state-17) | A receiver sends an ERROR chunk when the State Cookie in a COOKIE ECHO chunk is expired, and stays in CLOSED. |
| [RFC9260-STATE-18](#rfc9260-state-18) | When the T1-init timer expires in COOKIE-WAIT, the endpoint retransmits the INIT chunk, restarts the timer and stays in COOKIE-WAIT. |
| [RFC9260-STATE-19](#rfc9260-state-19) | After Max.Init.Retransmits repeats, the endpoint aborts the initialization and reports the error to the SCTP user. |
| [RFC9260-STATE-20](#rfc9260-state-20) | When the T1-cookie timer expires in COOKIE-ECHOED, the endpoint retransmits the COOKIE ECHO chunk, restarts the timer and stays in COOKIE-ECHOED. |
| [RFC9260-STATE-21](#rfc9260-state-21) | After Max.Init.Retransmits repeats of the COOKIE ECHO chunk, the endpoint aborts the initialization and reports the error to the SCTP user. |
| [RFC9260-STATE-22](#rfc9260-state-22) | In the SHUTDOWN-SENT state, the endpoint acknowledges received DATA chunks without delay. |
| [RFC9260-STATE-23](#rfc9260-state-23) | In the SHUTDOWN-RECEIVED state, the endpoint does not accept new send requests from its SCTP user. |
| [RFC9260-STATE-24](#rfc9260-state-24) | In the SHUTDOWN-RECEIVED state, the endpoint transmits or retransmits queued data and leaves the state when all queued data is transmitted. |
| [RFC9260-STATE-25](#rfc9260-state-25) | In the SHUTDOWN-ACK-SENT state, the endpoint does not accept new send requests from its SCTP user. |
| [RFC9260-ASSOC-1](#rfc9260-assoc-1) | Two endpoints complete the initialization process before the first data transmission. |
| [RFC9260-ASSOC-2](#rfc9260-assoc-2) | The SCTP user uses the ASSOCIATE primitive to initialize an association to another endpoint. |
| [RFC9260-ASSOC-3](#rfc9260-assoc-3) | An association can open implicitly when the initiating endpoint sends first user data. The initiating endpoint then assumes default values for the INIT parameters. |
| [RFC9260-ASSOC-4](#rfc9260-assoc-4) | After the association is established, unidirectional streams are open for data transfer on both ends. |
| [RFC9260-ASSOC-5](#rfc9260-assoc-5) | Endpoint A builds a TCB and sends an INIT chunk to endpoint Z. |
| [RFC9260-ASSOC-6](#rfc9260-assoc-6) | Endpoint A puts its Verification Tag Tag_A in the Initiate Tag field of the INIT chunk. |
| [RFC9260-ASSOC-7](#rfc9260-assoc-7) | Endpoint A selects Tag_A as a random number in the range 1 to 4294967295. |
| [RFC9260-ASSOC-8](#rfc9260-assoc-8) | After it sends the INIT chunk, endpoint A starts the T1-init timer and enters COOKIE-WAIT. |
| [RFC9260-ASSOC-9](#rfc9260-assoc-9) | Endpoint Z responds immediately to an INIT chunk with an INIT ACK chunk. |
| [RFC9260-ASSOC-10](#rfc9260-assoc-10) | The destination IP address of the INIT ACK chunk is the source IP address of the INIT chunk that it answers. |
| [RFC9260-ASSOC-11](#rfc9260-assoc-11) | Endpoint Z sets the Verification Tag of the INIT ACK packet to Tag_A and puts its own tag Tag_Z in the Initiate Tag field. |
| [RFC9260-ASSOC-12](#rfc9260-assoc-12) | Endpoint Z generates a State Cookie and sends it with the INIT ACK chunk. |
| [RFC9260-ASSOC-13](#rfc9260-assoc-13) | After endpoint Z sends an INIT ACK chunk with a State Cookie, it allocates no resources and keeps no state for the new association. |
| [RFC9260-ASSOC-14](#rfc9260-assoc-14) | When endpoint A receives the INIT ACK chunk, it stops the T1-init timer and leaves COOKIE-WAIT. |
| [RFC9260-ASSOC-15](#rfc9260-assoc-15) | Endpoint A sends the State Cookie from the INIT ACK chunk in a COOKIE ECHO chunk, starts the T1-cookie timer and enters COOKIE-ECHOED. |
| [RFC9260-ASSOC-16](#rfc9260-assoc-16) | Endpoint A may bundle pending DATA chunks with the COOKIE ECHO chunk. The COOKIE ECHO chunk is the first chunk in the packet. |
| [RFC9260-ASSOC-17](#rfc9260-assoc-17) | Until the COOKIE ACK chunk arrives, the sender sends no other packets to the peer. |
| [RFC9260-ASSOC-18](#rfc9260-assoc-18) | Endpoint Z replies to a COOKIE ECHO chunk with a COOKIE ACK chunk after it builds a TCB and enters ESTABLISHED. |
| [RFC9260-ASSOC-19](#rfc9260-assoc-19) | A COOKIE ACK chunk may be bundled with pending DATA or SACK chunks, but the COOKIE ACK chunk is the first chunk in the packet. |
| [RFC9260-ASSOC-20](#rfc9260-assoc-20) | An implementation can send the COMMUNICATION UP notification to its user when it receives a valid COOKIE ECHO chunk. |
| [RFC9260-ASSOC-21](#rfc9260-assoc-21) | On receipt of the COOKIE ACK chunk, endpoint A moves from COOKIE-ECHOED to ESTABLISHED and stops the T1-cookie timer. |
| [RFC9260-ASSOC-22](#rfc9260-assoc-22) | Endpoint A can notify its upper layer with a COMMUNICATION UP notification when the association is established. |
| [RFC9260-ASSOC-23](#rfc9260-assoc-23) | An INIT or INIT ACK chunk is not bundled with any other chunk. It is the only chunk in its packet. |
| [RFC9260-ASSOC-24](#rfc9260-assoc-24) | An endpoint sends the INIT ACK chunk to the IP address from which it received the INIT chunk. |
| [RFC9260-ASSOC-25](#rfc9260-assoc-25) | The T1-init and T1-cookie timers follow the same rules as the retransmission timer in Section 6.3. |
| [RFC9260-ASSOC-26](#rfc9260-assoc-26) | If the application gives several peer addresses, the endpoint keeps a T1-init and a T1-cookie timer for each peer address. |
| [RFC9260-ASSOC-27](#rfc9260-assoc-27) | Retransmissions of INIT and COOKIE ECHO chunks use all addresses of the peer, as retransmissions of DATA chunks do. |
| [RFC9260-ASSOC-28](#rfc9260-assoc-28) | An endpoint that decides not to establish an association responds to the INIT, INIT ACK or COOKIE ECHO chunk with an ABORT chunk. |
| [RFC9260-ASSOC-29](#rfc9260-assoc-29) | The ABORT chunk holds an error cause that names the reason, for example the type of the missing mandatory parameter. |
| [RFC9260-ASSOC-30](#rfc9260-assoc-30) | The Verification Tag of the packet with this ABORT chunk equals the Initiate Tag of the INIT or INIT ACK chunk that it answers. |
| [RFC9260-ASSOC-31](#rfc9260-assoc-31) | A COOKIE ECHO chunk that fails the integrity check is not an invalid mandatory parameter and gets the special handling of Section 5.1.5. |
| [RFC9260-ASSOC-32](#rfc9260-assoc-32) | After the first DATA chunk of an association, the endpoint responds at once with a SACK chunk. |
| [RFC9260-ASSOC-33](#rfc9260-assoc-33) | The endpoint sends later acknowledgements as Section 6.2 describes. |
| [RFC9260-ASSOC-34](#rfc9260-assoc-34) | When it creates the TCB, each endpoint sets its Cumulative TSN Ack Point to its transmitted Initial TSN minus one. |
| [RFC9260-ASSOC-35](#rfc9260-assoc-35) | The sender of an INIT or INIT ACK chunk states the number of outbound streams it wants and the maximum inbound streams it accepts. |
| [RFC9260-ASSOC-36](#rfc9260-assoc-36) | If the peer MIS is less than the local OS, the endpoint uses MIS outbound streams. |
| [RFC9260-ASSOC-37](#rfc9260-assoc-37) | The endpoint can report a shortage of streams to its upper layer. |
| [RFC9260-ASSOC-38](#rfc9260-assoc-38) | The upper layer can abort the association if the shortage of streams is not acceptable. |
| [RFC9260-ASSOC-39](#rfc9260-assoc-39) | After initialization, the valid outbound stream identifier range of an endpoint is 0 to min(local OS, remote MIS) minus 1. |
| [RFC9260-ADDR-1](#rfc9260-addr-1) | If the received INIT or INIT ACK chunk has no address parameters, the endpoint records the source IP address and the SCTP source port as the only destination transport address of the peer. |
| [RFC9260-ADDR-2](#rfc9260-addr-2) | If the INIT or INIT ACK chunk has a Host Name Address parameter, the endpoint sends an ABORT chunk at once. |
| [RFC9260-ADDR-3](#rfc9260-addr-3) | The ABORT chunk can include an Unresolvable Address error cause. |
| [RFC9260-ADDR-4](#rfc9260-addr-4) | The endpoint sends this ABORT chunk to the source IP address of the last packet from the peer. |
| [RFC9260-ADDR-5](#rfc9260-addr-5) | If the chunk has only IPv4 or IPv6 addresses, the receiver records the transport addresses from the chunk and the source IP address of the packet, each combined with the SCTP source port. |
| [RFC9260-ADDR-6](#rfc9260-addr-6) | The receiver uses only these transport addresses as destinations for later packets. |
| [RFC9260-ADDR-7](#rfc9260-addr-7) | An INIT or INIT ACK chunk belongs to an existing or forming association if any valid address parameter in it identifies an existing TCB. |
| [RFC9260-ADDR-8](#rfc9260-addr-8) | After the endpoint derives all transport addresses, it selects one of them as the initial primary path. |
| [RFC9260-ADDR-9](#rfc9260-addr-9) | The packet with the INIT ACK chunk goes to the source address of the packet with the INIT chunk. |
| [RFC9260-ADDR-10](#rfc9260-addr-10) | The sender of an INIT chunk can include a Supported Address Types parameter to say which address types it accepts. |
| [RFC9260-ADDR-11](#rfc9260-addr-11) | If the receiver of an INIT ACK chunk cannot resolve an address parameter, it can abort and start again with a Supported Address Types parameter in the new INIT chunk. |
| [RFC9260-ADDR-12](#rfc9260-addr-12) | An endpoint that supports only IPv4 or only IPv6 uses all addresses of the supported family from the INIT or INIT ACK chunk. |
| [RFC9260-ADDR-13](#rfc9260-addr-13) | The endpoint can ignore the addresses of the other family. |
| [RFC9260-ADDR-14](#rfc9260-addr-14) | The endpoint does not respond with any error indication to such a mix of address families. |
| [RFC9260-ADDR-15](#rfc9260-addr-15) | The receiver of an INIT chunk treats an address family as supported when the sender does not list it but uses it as source family or lists addresses of it. |
| [RFC9260-ADDR-16](#rfc9260-addr-16) | The receiver of this INIT chunk does not respond with any error indication. |
| [RFC9260-SCOOK-1](#rfc9260-scook-1) | The sender of an INIT ACK chunk creates a State Cookie and sends it in the State Cookie parameter of the INIT ACK chunk. |
| [RFC9260-SCOOK-2](#rfc9260-scook-2) | The State Cookie holds a MAC that protects its integrity. |
| [RFC9260-SCOOK-3](#rfc9260-scook-3) | The State Cookie holds a creation timestamp, its lifespan, and all information needed to establish the association, including the port numbers and the Verification Tags. |
| [RFC9260-SCOOK-4](#rfc9260-scook-4) | The method that generates the MAC is a private matter of the receiver of the INIT chunk. |
| [RFC9260-SCOOK-5](#rfc9260-scook-5) | The use of a MAC is mandatory to prevent denial-of-service attacks. |
| [RFC9260-SCOOK-6](#rfc9260-scook-6) | The endpoint uses a MAC with acceptable security properties. |
| [RFC9260-SCOOK-7](#rfc9260-scook-7) | The secret key is random. |
| [RFC9260-SCOOK-8](#rfc9260-scook-8) | The secret key has an appropriate size. |
| [RFC9260-SCOOK-9](#rfc9260-scook-9) | The endpoint changes the secret key reasonably often, for example each hour. |
| [RFC9260-SCOOK-10](#rfc9260-scook-10) | The timestamp in the State Cookie can select the key that verifies the MAC. |
| [RFC9260-SCOOK-11](#rfc9260-scook-11) | If the State Cookie is not encrypted, it holds no information that is not meant to be shared. |
| [RFC9260-SCOOK-12](#rfc9260-scook-12) | An implementation makes the State Cookie as small as possible. |
| [RFC9260-SCOOK-13](#rfc9260-scook-13) | An endpoint in COOKIE-WAIT that receives an INIT ACK chunk with a State Cookie parameter sends at once a COOKIE ECHO chunk with that State Cookie. |
| [RFC9260-SCOOK-14](#rfc9260-scook-14) | The sender can add pending DATA chunks after the COOKIE ECHO chunk in the packet. |
| [RFC9260-SCOOK-15](#rfc9260-scook-15) | The endpoint starts the T1-cookie timer after it sends the COOKIE ECHO chunk. |
| [RFC9260-SCOOK-16](#rfc9260-scook-16) | When the T1-cookie timer expires, the endpoint retransmits the COOKIE ECHO chunk and restarts the timer. |
| [RFC9260-SCOOK-17](#rfc9260-scook-17) | The endpoint repeats this until it gets a COOKIE ACK chunk or reaches Max.Init.Retransmits. Then the peer is unreachable and the association enters CLOSED. |
| [RFC9260-SCOOK-18](#rfc9260-scook-18) | The receiver of a COOKIE ECHO chunk computes a MAC over the information in the State Cookie with the secret key. |
| [RFC9260-SCOOK-19](#rfc9260-scook-19) | The timestamp in the State Cookie can determine which secret key is used. |
| [RFC9260-SCOOK-20](#rfc9260-scook-20) | If the secret key is not available any more, the receiver silently discards the packet with the COOKIE ECHO chunk. |
| [RFC9260-SCOOK-21](#rfc9260-scook-21) | The receiver authenticates the State Cookie as one that it generated, by comparing the computed MAC with the MAC in the cookie. |
| [RFC9260-SCOOK-22](#rfc9260-scook-22) | If the MAC comparison fails, the receiver silently discards the packet, including the COOKIE ECHO chunk and any DATA chunks. |
| [RFC9260-SCOOK-23](#rfc9260-scook-23) | If the port numbers or the Verification Tag in the cookie do not match the common header of the packet, the receiver silently discards the packet. |
| [RFC9260-SCOOK-24](#rfc9260-scook-24) | If the elapsed time is longer than the lifespan, the receiver discards the packet, including the COOKIE ECHO chunk and any attached DATA chunks. |
| [RFC9260-SCOOK-25](#rfc9260-scook-25) | In the same case, the endpoint sends an ERROR chunk with a Stale Cookie error cause to the peer. |
| [RFC9260-SCOOK-26](#rfc9260-scook-26) | If the State Cookie is valid, the receiver creates an association to the sender with the cookie information and enters ESTABLISHED. |
| [RFC9260-SCOOK-27](#rfc9260-scook-27) | The receiver sends a COOKIE ACK chunk to the peer to acknowledge the COOKIE ECHO chunk. |
| [RFC9260-SCOOK-28](#rfc9260-scook-28) | The COOKIE ACK chunk can be bundled with an outbound DATA or SACK chunk, but it is the first chunk in the packet. |
| [RFC9260-SCOOK-29](#rfc9260-scook-29) | The receiver acknowledges at once, with a SACK chunk, any DATA chunk that is bundled with the COOKIE ECHO chunk. Later acknowledgements follow Section 6.2. |
| [RFC9260-SCOOK-30](#rfc9260-scook-30) | If the SACK chunk is bundled with the COOKIE ACK chunk, the COOKIE ACK chunk comes first in the packet. |
| [RFC9260-SCOOK-31](#rfc9260-scook-31) | If a COOKIE ECHO chunk arrives from a peer with an existing association, the receiver follows the procedures of Section 5.2. |
| [RFC9260-SCOOK-32](#rfc9260-scook-32) | If the T1-init timer expires after an INIT or COOKIE ECHO chunk, the endpoint retransmits the same chunk with the same Initiate Tag or State Cookie and restarts the timer. After Max.Init.Retransmits repeats it reports the failure and enters CLOSED. |
| [RFC9260-SCOOK-33](#rfc9260-scook-33) | When it retransmits the INIT chunk, the endpoint uses the timer value rules of Section 6.3. |
| [RFC9260-DUP-1](#rfc9260-dup-1) | An endpoint that gets a setup chunk during an association treats it as a duplicate and processes it by the rules of Section 5.2. |
| [RFC9260-DUP-2](#rfc9260-dup-2) | In COOKIE-WAIT, an endpoint that receives an INIT chunk responds with an INIT ACK chunk with the parameters of its own INIT chunk, including the same Initiate Tag. |
| [RFC9260-DUP-3](#rfc9260-dup-3) | The INIT ACK packet goes only to an address that the upper layer passed in the request to initialize the association. |
| [RFC9260-DUP-4](#rfc9260-dup-4) | The INIT ACK packet goes only to an address that the incoming INIT chunk reports. |
| [RFC9260-DUP-5](#rfc9260-dup-5) | The INIT ACK packet goes to the source address of the packet with the received INIT chunk. |
| [RFC9260-DUP-6](#rfc9260-dup-6) | In COOKIE-ECHOED, an endpoint that receives an INIT chunk responds with an INIT ACK chunk with the parameters of its own INIT chunk, if no new address was added. |
| [RFC9260-DUP-7](#rfc9260-dup-7) | If the INIT chunk shows that a new address was added to the forming association, the endpoint discards the whole INIT chunk. |
| [RFC9260-DUP-8](#rfc9260-dup-8) | In this case the endpoint does not change the state of the existing association. |
| [RFC9260-DUP-9](#rfc9260-dup-9) | The endpoint sends an ABORT chunk in response to an INIT chunk with a new address. |
| [RFC9260-DUP-10](#rfc9260-dup-10) | The ABORT chunk can include a Restart of an Association with New Addresses error cause. |
| [RFC9260-DUP-11](#rfc9260-dup-11) | The error cause lists the addresses that were added to the restarting association. |
| [RFC9260-DUP-12](#rfc9260-dup-12) | When the endpoint responds in either state, the INIT ACK chunk combines the original parameters with those from the new INIT chunk. |
| [RFC9260-DUP-13](#rfc9260-dup-13) | The endpoint generates a State Cookie with the INIT ACK chunk, calculated with the parameters of its own INIT chunk. |
| [RFC9260-DUP-14](#rfc9260-dup-14) | After the INIT ACK chunk, the endpoint does not change its state, keeps the T1-init timer running and does not destroy the TCB. |
| [RFC9260-DUP-15](#rfc9260-dup-15) | An endpoint in COOKIE-ECHOED populates its Tie-Tags in the TCB and in the State Cookie. |
| [RFC9260-DUP-16](#rfc9260-dup-16) | On an unexpected INIT chunk for an association, the endpoint generates an INIT ACK chunk with a State Cookie. |
| [RFC9260-DUP-17](#rfc9260-dup-17) | Before it responds, the endpoint checks if the unexpected INIT chunk adds new addresses to the association. |
| [RFC9260-DUP-18](#rfc9260-dup-18) | If the INIT chunk adds new addresses, the endpoint responds with an ABORT chunk whose Verification Tag is the Initiate Tag of the INIT chunk. |
| [RFC9260-DUP-19](#rfc9260-dup-19) | The error cause of the ABORT chunk can be Restart of an Association with New Addresses. |
| [RFC9260-DUP-20](#rfc9260-dup-20) | The error cause lists the addresses that were added to the restarting association. |
| [RFC9260-DUP-21](#rfc9260-dup-21) | If no new addresses are added, the endpoint copies its current Tie-Tags to a reserved place in the State Cookie and in the TCB. |
| [RFC9260-DUP-22](#rfc9260-dup-22) | The packet with the INIT ACK chunk carries a Verification Tag equal to the Initiate Tag of the unexpected INIT chunk. |
| [RFC9260-DUP-23](#rfc9260-dup-23) | The INIT ACK chunk holds a new, randomly generated Initiate Tag. |
| [RFC9260-DUP-24](#rfc9260-dup-24) | The endpoint copies other parameters, for example the number of outbound streams, from the existing association into the INIT ACK chunk and the cookie. |
| [RFC9260-DUP-25](#rfc9260-dup-25) | After it sends the INIT ACK or ABORT chunk, the endpoint takes no further action. The existing association, its state and its TCB do not change. |
| [RFC9260-DUP-26](#rfc9260-dup-26) | The Tie-Tags are random values other than 0 only when a TCB exists and the association is not in COOKIE-WAIT or SHUTDOWN-ACK-SENT. |
| [RFC9260-DUP-27](#rfc9260-dup-27) | For an INIT chunk to an endpoint in CLOSED, the Tie-Tags are 0, which shows that no previous TCB existed. |
| [RFC9260-DUP-28](#rfc9260-dup-28) | An endpoint in a state other than COOKIE-WAIT or CLOSED discards a received INIT ACK chunk. |
| [RFC9260-DUP-29](#rfc9260-dup-29) | For a COOKIE ECHO chunk with an existing TCB, the endpoint computes a MAC as in step 1 of Section 5.1.5. |
| [RFC9260-DUP-30](#rfc9260-dup-30) | The endpoint authenticates the State Cookie as in step 2 of Section 5.1.5. |
| [RFC9260-DUP-31](#rfc9260-dup-31) | If the cookie is older than its lifespan and its tags do not match the current tags, the endpoint discards the packet, including the COOKIE ECHO chunk and any DATA chunks. |
| [RFC9260-DUP-32](#rfc9260-dup-32) | In this case the endpoint also sends an ERROR chunk with a Stale Cookie error cause to the peer. |
| [RFC9260-DUP-33](#rfc9260-dup-33) | If both Verification Tags in the cookie match the tags of the association, the endpoint takes the cookie as valid, even if the lifespan is exceeded. |
| [RFC9260-DUP-34](#rfc9260-dup-34) | If the State Cookie is valid, the endpoint unpacks the TCB into a temporary TCB. |
| [RFC9260-DUP-35](#rfc9260-dup-35) | The endpoint takes the action of Table 12 for case X X M M: action A. |
| [RFC9260-DUP-36](#rfc9260-dup-36) | For case M X A A, the endpoint takes action B. |
| [RFC9260-DUP-37](#rfc9260-dup-37) | For case M 0 A A, the endpoint takes action B. |
| [RFC9260-DUP-38](#rfc9260-dup-38) | For case X M 0 0, the endpoint takes action C. |
| [RFC9260-DUP-39](#rfc9260-dup-39) | For case M M A A, the endpoint takes action D. |
| [RFC9260-DUP-40](#rfc9260-dup-40) | For any case not shown in Table 12, the endpoint silently discards the cookie. |
| [RFC9260-DUP-41](#rfc9260-dup-41) | In action A, the endpoint treats the existing session as if it received an ABORT chunk followed by a new COOKIE ECHO chunk. |
| [RFC9260-DUP-42](#rfc9260-dup-42) | In action A, the endpoint can keep SCTP DATA chunks. This is an implementation-specific option. |
| [RFC9260-DUP-43](#rfc9260-dup-43) | In action A, the endpoint sends a RESTART notification to its upper layer, not a COMMUNICATION LOST notification. |
| [RFC9260-DUP-44](#rfc9260-dup-44) | In action A, the endpoint resets all congestion control parameters for this peer, for example cwnd and ssthresh, to their initial values. |
| [RFC9260-DUP-45](#rfc9260-dup-45) | After action A, the endpoint enters ESTABLISHED. |
| [RFC9260-DUP-46](#rfc9260-dup-46) | In SHUTDOWN-ACK-SENT, an endpoint that sees a peer restart does not set up a new association. It resends the SHUTDOWN ACK chunk and sends an ERROR chunk with a Cookie Received While Shutting Down error cause. |
| [RFC9260-DUP-47](#rfc9260-dup-47) | In action B, the endpoint stays in or enters ESTABLISHED. |
| [RFC9260-DUP-48](#rfc9260-dup-48) | In action B, the endpoint updates the Verification Tag of its peer from the State Cookie. |
| [RFC9260-DUP-49](#rfc9260-dup-49) | In action B, the endpoint stops any T1-init or T1-cookie timers that run. |
| [RFC9260-DUP-50](#rfc9260-dup-50) | In action B, the endpoint sends a COOKIE ACK chunk. |
| [RFC9260-DUP-51](#rfc9260-dup-51) | In action C, the endpoint silently discards the cookie. |
| [RFC9260-DUP-52](#rfc9260-dup-52) | In action C, the endpoint does not change state and leaves its timers running. |
| [RFC9260-DUP-53](#rfc9260-dup-53) | In action D, an endpoint in COOKIE-ECHOED enters ESTABLISHED. |
| [RFC9260-DUP-54](#rfc9260-dup-54) | In action D, the endpoint stops a running T1-cookie timer and sends a COOKIE ACK chunk. |
| [RFC9260-DUP-55](#rfc9260-dup-55) | In any state other than COOKIE-ECHOED, an endpoint silently discards a received COOKIE ACK chunk. |
| [RFC9260-DUP-56](#rfc9260-dup-56) | When an endpoint processes an ERROR chunk with a Stale Cookie error cause, it first checks if the association is in COOKIE-ECHOED. |
| [RFC9260-DUP-57](#rfc9260-dup-57) | If the association is not in COOKIE-ECHOED, the endpoint silently discards the ERROR chunk. |
| [RFC9260-DUP-58](#rfc9260-dup-58) | In COOKIE-ECHOED, the endpoint can choose one of three alternatives. |
| [RFC9260-DUP-59](#rfc9260-dup-59) | The first alternative: the endpoint sends a new INIT chunk to get a new State Cookie and tries the setup again. |
| [RFC9260-DUP-60](#rfc9260-dup-60) | The second alternative: the endpoint discards the TCB and reports to its upper layer that it cannot set up the association. |
| [RFC9260-DUP-61](#rfc9260-dup-61) | The third alternative: the endpoint sends a new INIT chunk with a Cookie Preservative parameter that asks to extend the life time of the State Cookie. |
| [RFC9260-DUP-62](#rfc9260-dup-62) | The time extension uses the RTT measured on the previous COOKIE ECHO and ERROR chunk exchange. |
| [RFC9260-DUP-63](#rfc9260-dup-63) | The time extension adds no more than 1 second beyond the measured RTT. |
| [RFC9260-TAG-1](#rfc9260-tag-1) | Initiate Tag values are selected from the range 1 to 2^32 - 1. |
| [RFC9260-TAG-2](#rfc9260-tag-2) | The Initiate Tag value is randomized to protect against off-path attacks. |
| [RFC9260-TAG-3](#rfc9260-tag-3) | The Verification Tag that an endpoint uses in an association does not change during the life time of the association. |
| [RFC9260-TAG-4](#rfc9260-tag-4) | The endpoint uses a new Verification Tag each time it tears down and sets up again an association to the same peer. |
| [RFC9260-TAG-5](#rfc9260-tag-5) | Addresses that the upper layer gives to the sender of the INIT chunk are CONFIRMED. |
| [RFC9260-TAG-6](#rfc9260-tag-6) | For the receiver of the COOKIE ECHO chunk, the only CONFIRMED address is the address to which the INIT ACK packet was sent. |
| [RFC9260-TAG-7](#rfc9260-tag-7) | All other addresses are UNCONFIRMED and are probed for verification. |
| [RFC9260-TAG-8](#rfc9260-tag-8) | To probe an address, the endpoint sends HEARTBEAT chunks with a 64-bit random nonce and a path indicator in the Heartbeat Info parameter. |
| [RFC9260-TAG-9](#rfc9260-tag-9) | When a HEARTBEAT ACK chunk arrives with the nonce that was sent to the indicated address, that address is CONFIRMED and usable for data transfer. |
| [RFC9260-TAG-10](#rfc9260-tag-10) | The probing starts when the association moves to ESTABLISHED and ends when all paths are confirmed. |
| [RFC9260-TAG-11](#rfc9260-tag-11) | In each RTO, the endpoint can send a probe on an active UNCONFIRMED path. |
| [RFC9260-TAG-12](#rfc9260-tag-12) | If the path becomes inactive during probing, the probe rate drops to the normal HEARTBEAT rate. |
| [RFC9260-TAG-13](#rfc9260-tag-13) | At the RTO expiry, the error counter of a path that was probed but not CONFIRMED increases by one and goes to path failure detection. |
| [RFC9260-TAG-14](#rfc9260-tag-14) | When it probes UNCONFIRMED addresses, the endpoint does not increment the association error count. |
| [RFC9260-TAG-15](#rfc9260-tag-15) | The number of packets with HEARTBEAT chunks sent at each RTO is limited by the HB.Max.Burst parameter. |
| [RFC9260-TAG-16](#rfc9260-tag-16) | When a path is confirmed, the endpoint can give an indication to the upper layer. |
| [RFC9260-TAG-17](#rfc9260-tag-17) | An endpoint sends no chunk to an UNCONFIRMED address, except in the cases that follow. |
| [RFC9260-TAG-18](#rfc9260-tag-18) | A HEARTBEAT chunk with a nonce can go to an UNCONFIRMED address. |
| [RFC9260-TAG-19](#rfc9260-tag-19) | A HEARTBEAT ACK chunk can go to an UNCONFIRMED address. |
| [RFC9260-TAG-20](#rfc9260-tag-20) | A COOKIE ACK chunk can go to an UNCONFIRMED address, but it is bundled with a HEARTBEAT chunk with a nonce. |
| [RFC9260-TAG-21](#rfc9260-tag-21) | An implementation that does not support bundling does not send a COOKIE ACK chunk to an UNCONFIRMED address. |
| [RFC9260-TAG-22](#rfc9260-tag-22) | A COOKIE ECHO chunk can go to an UNCONFIRMED address, but it is bundled with a HEARTBEAT chunk with a nonce, and the packet does not exceed the PMTU. |
| [RFC9260-TAG-23](#rfc9260-tag-23) | If bundling is not supported or the packet would exceed the PMTU, the implementation does not send a COOKIE ECHO chunk to an UNCONFIRMED address. |
| [RFC9260-XMIT-1](#rfc9260-xmit-1) | An endpoint sends user data only in the ESTABLISHED, SHUTDOWN-PENDING and SHUTDOWN-RECEIVED states. |
| [RFC9260-XMIT-2](#rfc9260-xmit-2) | An endpoint in the COOKIE-WAIT state may bundle DATA chunks with its outbound COOKIE ECHO chunk. |
| [RFC9260-XMIT-3](#rfc9260-xmit-3) | An endpoint accepts DATA chunks only in the ESTABLISHED, SHUTDOWN-PENDING and SHUTDOWN-SENT states. |
| [RFC9260-XMIT-4](#rfc9260-xmit-4) | An endpoint in the CLOSED state treats a received DATA chunk as out of the blue and handles it by the rules of Section 8.4. |
| [RFC9260-XMIT-5](#rfc9260-xmit-5) | An endpoint in any other state discards a received DATA chunk. |
| [RFC9260-XMIT-6](#rfc9260-xmit-6) | An endpoint processes a received SACK chunk in the ESTABLISHED, SHUTDOWN-PENDING and SHUTDOWN-RECEIVED states. |
| [RFC9260-XMIT-7](#rfc9260-xmit-7) | An endpoint in the COOKIE-ECHOED state may process an incoming SACK chunk. |
| [RFC9260-XMIT-8](#rfc9260-xmit-8) | An endpoint in the CLOSED state treats a received SACK chunk as out of the blue and processes it by the rules of Section 8.4. |
| [RFC9260-XMIT-9](#rfc9260-xmit-9) | An endpoint in any other state discards a received SACK chunk. |
| [RFC9260-XMIT-10](#rfc9260-xmit-10) | The data receiver sends SACK chunks. |
| [RFC9260-XMIT-11](#rfc9260-xmit-11) | An endpoint fragments a large user message into multiple DATA chunks. |
| [RFC9260-XMIT-12](#rfc9260-xmit-12) | The size of each DATA chunk is smaller than or equal to the Association Maximum DATA Chunk Size. |
| [RFC9260-XMIT-13](#rfc9260-xmit-13) | The data receiver normally reassembles a fragmented message from DATA chunks before it delivers the message to the user. |
| [RFC9260-XMIT-14](#rfc9260-xmit-14) | The sender may bundle multiple DATA and control chunks into one SCTP packet if the packet does not exceed the current PMTU. |
| [RFC9260-XMIT-15](#rfc9260-xmit-15) | The receiver unbundles a packet into the original chunks. |
| [RFC9260-XMIT-16](#rfc9260-xmit-16) | The sender puts control chunks before DATA chunks in a packet. |
| [RFC9260-XMIT-17](#rfc9260-xmit-17) | The data sender may implement fragmentation and bundling. |
| [RFC9260-XMIT-18](#rfc9260-xmit-18) | The data receiver properly receives and processes bundled and fragmented data. |
| [RFC9260-XMIT-19](#rfc9260-xmit-19) | An implementation may have one retransmission timer for each DATA chunk instead of one for each destination transport address. |
| [RFC9260-XMIT-20](#rfc9260-xmit-20) | The data sender applies the general rules A to E for the transmission and retransmission of DATA chunks. |
| [RFC9260-XMIT-21](#rfc9260-xmit-21) | Rule A: The data sender does not send new data when the rwnd of its peer is smaller than the next DATA chunk, except for zero window probes. |
| [RFC9260-XMIT-22](#rfc9260-xmit-22) | A zero window probe is a DATA chunk that the sender sends when the receiver has no buffer space. |
| [RFC9260-XMIT-23](#rfc9260-xmit-23) | The sender sends a zero window probe only when the cwnd allows it. |
| [RFC9260-XMIT-24](#rfc9260-xmit-24) | The sender sends a zero window probe only when all outstanding DATA chunks are cumulatively acknowledged and no DATA chunks are in flight. |
| [RFC9260-XMIT-25](#rfc9260-xmit-25) | Every sender supports zero window probing. |
| [RFC9260-XMIT-26](#rfc9260-xmit-26) | Unacknowledged zero window probes do not increment the error counter of the association or of a destination transport address, while SACK chunks keep arriving. |
| [RFC9260-XMIT-27](#rfc9260-xmit-27) | The sender sends the first zero window probe after 1 RTO when it detects that the receiver closed its window. |
| [RFC9260-XMIT-28](#rfc9260-xmit-28) | The sender increases the interval between zero window probes exponentially. |
| [RFC9260-XMIT-29](#rfc9260-xmit-29) | The sender adjusts the cwnd according to Section 7.2.1 during zero window probing. |
| [RFC9260-XMIT-30](#rfc9260-xmit-30) | Zero window probing does not affect the calculation of cwnd. |
| [RFC9260-XMIT-31](#rfc9260-xmit-31) | The sender has an algorithm that avoids silly window syndrome when it sends new DATA chunks. |
| [RFC9260-XMIT-32](#rfc9260-xmit-32) | Rule B: The sender does not send new data to a transport address that has cwnd + (PMDCS - 1) or more bytes of data outstanding. |
| [RFC9260-XMIT-33](#rfc9260-xmit-33) | If data is available and the flightsize is below cwnd, the sender exceeds cwnd by up to PMDCS - 1 bytes on a new transmission. |
| [RFC9260-XMIT-34](#rfc9260-xmit-34) | The breach of cwnd is one packet only. |
| [RFC9260-XMIT-35](#rfc9260-xmit-35) | Rule C: Before it sends new DATA chunks, the sender first sends the DATA chunks that are marked for retransmission, within the current cwnd. |
| [RFC9260-XMIT-36](#rfc9260-xmit-36) | Rule D: The sender uses the parameter Max.Burst to limit the number of packets that it sends at one time. |
| [RFC9260-XMIT-37](#rfc9260-xmit-37) | The sender may apply the Max.Burst limit by setting cwnd = flightsize + Max.Burst * PMDCS when this value is below cwnd. |
| [RFC9260-XMIT-38](#rfc9260-xmit-38) | The sender may apply the Max.Burst limit by limiting the number of packets that its output routine emits. |
| [RFC9260-XMIT-39](#rfc9260-xmit-39) | The sender does not change the cwnd permanently when it applies the Max.Burst limit. |
| [RFC9260-XMIT-40](#rfc9260-xmit-40) | Rule E: The sender sends as many new DATA chunks as rules A and B allow. |
| [RFC9260-XMIT-41](#rfc9260-xmit-41) | The sender may bundle multiple DATA chunks that are committed for transmission into one packet. |
| [RFC9260-XMIT-42](#rfc9260-xmit-42) | The sender may bundle retransmitted DATA chunks with new DATA chunks if the packet does not exceed the PMTU. |
| [RFC9260-XMIT-43](#rfc9260-xmit-43) | A request of the ULP for no bundling only turns off bundling delays. It does not stop all bundling. |
| [RFC9260-XMIT-44](#rfc9260-xmit-44) | Before a sender transmits a DATA chunk, it bundles a SACK chunk for any unacknowledged received DATA chunks, if the packet does not exceed the PMTU. |
| [RFC9260-XMIT-45](#rfc9260-xmit-45) | When the window is full, the sender may still accept send requests from its upper layer. |
| [RFC9260-XMIT-46](#rfc9260-xmit-46) | When the window is full, the sender transmits no more DATA chunks until acknowledgements and rules A and B allow it again. |
| [RFC9260-XMIT-47](#rfc9260-xmit-47) | The sender starts the T3-rtx timer of an address at a transmission or retransmission to that address if the timer is not running. |
| [RFC9260-XMIT-48](#rfc9260-xmit-48) | The sender restarts a running T3-rtx timer if the earliest outstanding DATA chunk sent to that address is retransmitted. |
| [RFC9260-XMIT-49](#rfc9260-xmit-49) | The data sender does not restart a running T3-rtx timer in any other case. |
| [RFC9260-XMIT-50](#rfc9260-xmit-50) | When the sender starts or restarts the T3-rtx timer, it adjusts the timer value according to the timer rules of Sections 6.3.2 and 6.3.3. |
| [RFC9260-XMIT-51](#rfc9260-xmit-51) | The data sender does not use a TSN that is more than 2^31 - 1 above the beginning TSN of the current send window. |
| [RFC9260-XMIT-52](#rfc9260-xmit-52) | For each stream, the data sender has no more than 2^16 - 1 ordered user messages in the current send window. |
| [RFC9260-XMIT-53](#rfc9260-xmit-53) | A sender that benefits from an immediate SACK chunk may set the I bit in the DATA chunk header. |
| [RFC9260-XMIT-54](#rfc9260-xmit-54) | The receiver ignores the reason why the sender set the I bit. |
| [RFC9260-ACK-1](#rfc9260-ack-1) | The endpoint acknowledges each valid DATA chunk that arrives inside its receive window. |
| [RFC9260-ACK-2](#rfc9260-ack-2) | When its advertised window is 0, the receiver drops a new DATA chunk with a TSN larger than the largest TSN received so far. |
| [RFC9260-ACK-3](#rfc9260-ack-3) | When the window is 0 and a new DATA chunk has a TSN smaller than the largest TSN received so far, the receiver drops the largest TSN it holds for reordering and accepts the new chunk. |
| [RFC9260-ACK-4](#rfc9260-ack-4) | When the receiver drops a DATA chunk for lack of window, it immediately sends a SACK chunk with the current receive window that shows only the DATA chunks accepted so far. |
| [RFC9260-ACK-5](#rfc9260-ack-5) | The SACK chunk does not include a dropped DATA chunk. |
| [RFC9260-ACK-6](#rfc9260-ack-6) | The receiver has an algorithm that advertises its receive window so that it avoids silly window syndrome. |
| [RFC9260-ACK-7](#rfc9260-ack-7) | The receiver follows the delayed acknowledgement guidelines of Section 4.2 of RFC 5681. |
| [RFC9260-ACK-8](#rfc9260-ack-8) | The receiver generates an acknowledgement for at least every second packet, not every second DATA chunk. |
| [RFC9260-ACK-9](#rfc9260-ack-9) | The receiver generates an acknowledgement within 200 ms of the arrival of any unacknowledged DATA chunk. |
| [RFC9260-ACK-10](#rfc9260-ack-10) | An SCTP transmitter is never more aggressive in sending SACK chunks than the rules allow. |
| [RFC9260-ACK-11](#rfc9260-ack-11) | The receiver sends no more than one SACK chunk for every incoming packet, other than to update the offered window. |
| [RFC9260-ACK-12](#rfc9260-ack-12) | When the window opens up, the receiver sends additional SACK chunks to update the window even if no new data arrives. |
| [RFC9260-ACK-13](#rfc9260-ack-13) | The receiver avoids sending a large number of window updates, in particular large bursts of them. |
| [RFC9260-ACK-14](#rfc9260-ack-14) | The administrator may configure the maximum delay for generating an acknowledgement. |
| [RFC9260-ACK-15](#rfc9260-ack-15) | An implementation does not allow SACK.Delay to be configured above 500 ms. |
| [RFC9260-ACK-16](#rfc9260-ack-16) | An implementation may lower SACK.Delay below 500 ms. It does not raise it above 500 ms. |
| [RFC9260-ACK-17](#rfc9260-ack-17) | The receiver sends acknowledgements in SACK chunks. |
| [RFC9260-ACK-18](#rfc9260-ack-18) | After the ULP requests a shutdown, the endpoint may acknowledge DATA in the SHUTDOWN chunk. |
| [RFC9260-ACK-19](#rfc9260-ack-19) | One SACK chunk can acknowledge multiple DATA chunks. |
| [RFC9260-ACK-20](#rfc9260-ack-20) | The endpoint fills the Cumulative TSN Ack field with the latest sequential TSN of a valid DATA chunk that it received. |
| [RFC9260-ACK-21](#rfc9260-ack-21) | The Gap Ack Block fields report the received DATA chunks with a TSN greater than the Cumulative TSN Ack. |
| [RFC9260-ACK-22](#rfc9260-ack-22) | The endpoint reports as many Gap Ack Blocks as fit in one SACK chunk without a packet larger than the PMTU. |
| [RFC9260-ACK-23](#rfc9260-ack-23) | The endpoint uses a SACK chunk, not a SHUTDOWN chunk, to acknowledge DATA chunks that arrive out of order. |
| [RFC9260-ACK-24](#rfc9260-ack-24) | When a packet has a DATA chunk with the I bit set, the receiver does not delay the SACK chunk and responds immediately. |
| [RFC9260-ACK-25](#rfc9260-ack-25) | When a packet has only duplicate DATA chunks, the endpoint immediately sends a SACK chunk. |
| [RFC9260-ACK-26](#rfc9260-ack-26) | When a packet has duplicate DATA chunks bundled with new DATA chunks, the endpoint may immediately send a SACK chunk. |
| [RFC9260-ACK-27](#rfc9260-ack-27) | The SACK chunk reports the duplicate TSNs as duplicate. |
| [RFC9260-ACK-28](#rfc9260-ack-28) | An endpoint that receives a SACK chunk may use the duplicate TSN information to find out whether SACK chunk loss occurs. |
| [RFC9260-ACK-29](#rfc9260-ack-29) | The data receiver is responsible for the maintenance of its receive buffers. |
| [RFC9260-ACK-30](#rfc9260-ack-30) | The data receiver notifies the data sender in a timely way of changes in its ability to receive data. |
| [RFC9260-ACK-31](#rfc9260-ack-31) | At the start of the association, the endpoint tells the peer its receive buffer space in the INIT or INIT ACK chunk and sets a_rwnd to this value. |
| [RFC9260-ACK-32](#rfc9260-ack-32) | When DATA chunks are received and buffered, the receiver decrements a_rwnd by the number of bytes buffered. |
| [RFC9260-ACK-33](#rfc9260-ack-33) | When DATA chunks are delivered to the ULP, the receiver increments a_rwnd by the number of bytes delivered. |
| [RFC9260-ACK-34](#rfc9260-ack-34) | The data receiver does not increment a_rwnd unless it released bytes from its receive buffer, for example not for fragments in a reassembly queue. |
| [RFC9260-ACK-35](#rfc9260-ack-35) | When it sends a SACK chunk, the data receiver places the current value of a_rwnd in the a_rwnd field. |
| [RFC9260-ACK-36](#rfc9260-ack-36) | The data receiver takes into account that the data sender does not retransmit DATA chunks that the Cumulative TSN Ack acknowledges. |
| [RFC9260-ACK-37](#rfc9260-ack-37) | The data receiver may drop DATA chunks that it received but did not release to the ULP, even if it acknowledged them in Gap Ack Blocks. |
| [RFC9260-ACK-38](#rfc9260-ack-38) | After it drops DATA chunks, the data receiver does not include them in Gap Ack Blocks until they are received again. |
| [RFC9260-ACK-39](#rfc9260-ack-39) | The endpoint accounts for dropped data when it calculates a_rwnd. |
| [RFC9260-ACK-40](#rfc9260-ack-40) | An endpoint does not revoke a SACK chunk and discard data, except in extreme circumstances such as lack of buffer space. |
| [RFC9260-ACK-41](#rfc9260-ack-41) | The data receiver takes into account that dropping acknowledged data can cause suboptimal retransmission by the data sender. |
| [RFC9260-ACK-42](#rfc9260-ack-42) | An endpoint that receives a DATA chunk with no user data (Length field 16) sends an ABORT chunk with a "No User Data" error cause. |
| [RFC9260-ACK-43](#rfc9260-ack-43) | An endpoint does not send a DATA chunk with no user data part. |
| [RFC9260-SACKP-1](#rfc9260-sackp-1) | Each SACK chunk carries an a_rwnd value that is the receive buffer space left at the data receiver when it sent the chunk. |
| [RFC9260-SACKP-2](#rfc9260-sackp-2) | The endpoint calculates the rwnd from the a_rwnd, the Cumulative TSN Ack and the Gap Ack Blocks of a received SACK chunk by the rules A to D. |
| [RFC9260-SACKP-3](#rfc9260-sackp-3) | Rule A: At the start of the association, the endpoint sets rwnd to the a_rwnd that the peer sent in its INIT or INIT ACK chunk. |
| [RFC9260-SACKP-4](#rfc9260-sackp-4) | Rule B: Whenever a DATA chunk is transmitted or retransmitted, the endpoint subtracts the data size of the chunk from the rwnd of the peer. |
| [RFC9260-SACKP-5](#rfc9260-sackp-5) | Rule C: Whenever a DATA chunk is marked for retransmission, the endpoint adds the data size of the chunk to the rwnd. |
| [RFC9260-SACKP-6](#rfc9260-sackp-6) | Rule D: The endpoint applies steps i to iv every time a SACK chunk arrives. |
| [RFC9260-SACKP-7](#rfc9260-sackp-7) | Rule D i: The endpoint drops a SACK chunk whose Cumulative TSN Ack is less than the Cumulative TSN Ack Point. |
| [RFC9260-SACKP-8](#rfc9260-sackp-8) | Rule D ii: The endpoint sets rwnd to the new a_rwnd minus the bytes still outstanding after the Cumulative TSN Ack and the Gap Ack Blocks. |
| [RFC9260-SACKP-9](#rfc9260-sackp-9) | Rule D iii: When a SACK chunk misses a TSN that a Gap Ack Block acknowledged earlier, the endpoint counts one miss indication towards Fast Retransmit. |
| [RFC9260-SACKP-10](#rfc9260-sackp-10) | Rule D iii: In that case the endpoint starts T3-rtx for the destination address of the original transmission, if no retransmit timer runs there. |
| [RFC9260-SACKP-11](#rfc9260-sackp-11) | Rule D iv: When the Cumulative TSN Ack matches or exceeds the Fast Recovery exit point, the endpoint exits Fast Recovery. |
| [RFC9260-RTO-1](#rfc9260-rto-1) | An endpoint uses the retransmission timer T3-rtx to ensure data delivery without feedback from its peer. The duration of the timer is the RTO. |
| [RFC9260-RTO-2](#rfc9260-rto-2) | An endpoint calculates a separate RTO for each destination transport address of a multi-homed peer. |
| [RFC9260-RTO-3](#rfc9260-rto-3) | An endpoint keeps the state variables SRTT and RTTVAR for each destination transport address. |
| [RFC9260-RTO-4](#rfc9260-rto-4) | Rule C1: Until an RTT measurement is made for a destination transport address, the RTO is RTO.Initial. |
| [RFC9260-RTO-5](#rfc9260-rto-5) | Rule C2: At the first RTT measurement R, the endpoint sets SRTT = R, RTTVAR = R/2 and RTO = SRTT + 4 * RTTVAR. |
| [RFC9260-RTO-6](#rfc9260-rto-6) | Rule C3: At a new RTT measurement R', the endpoint sets RTTVAR = (1 - RTO.Beta) * RTTVAR + RTO.Beta * |SRTT - R'| and SRTT = (1 - RTO.Alpha) * SRTT + RTO.Alpha * R'. |
| [RFC9260-RTO-7](#rfc9260-rto-7) | The update of RTTVAR uses the value of SRTT from before the update of SRTT. |
| [RFC9260-RTO-8](#rfc9260-rto-8) | After the computation of rule C3, the endpoint sets RTO = SRTT + 4 * RTTVAR. |
| [RFC9260-RTO-9](#rfc9260-rto-9) | Rule C4: When data is in flight and rule C5 allows it, the endpoint makes a new RTT measurement each round trip. |
| [RFC9260-RTO-10](#rfc9260-rto-10) | Rule C4: The endpoint makes new RTT measurements no more than once per round trip for a destination transport address. |
| [RFC9260-RTO-11](#rfc9260-rto-11) | Rule C4: If the endpoint measures more often, it adjusts RTO.Alpha and RTO.Beta so that SRTT and RTTVAR change at about the same rate per round trip. |
| [RFC9260-RTO-12](#rfc9260-rto-12) | Rule C5 (Karn's algorithm): The endpoint makes no RTT measurement from a chunk that was retransmitted. |
| [RFC9260-RTO-13](#rfc9260-rto-13) | Rule C5: The endpoint makes an RTT measurement from a DATA chunk with TSN r only if no DATA chunk with a TSN up to r was retransmitted since the first send of r. |
| [RFC9260-RTO-14](#rfc9260-rto-14) | Rule C6: When the RTO is computed, a value below RTO.Min is rounded up to RTO.Min. |
| [RFC9260-RTO-15](#rfc9260-rto-15) | Rule C7: The endpoint may put a maximum on the RTO, provided that the maximum is at least RTO.Max. |
| [RFC9260-RTO-16](#rfc9260-rto-16) | Rule G1: When RTTVAR is computed and RTTVAR is 0, the endpoint sets RTTVAR to the clock granularity G. |
| [RFC9260-RTO-17](#rfc9260-rto-17) | Rule R1: When a DATA chunk is sent to an address, including a retransmission, the endpoint starts the T3-rtx timer if it is not running, to expire after the RTO of that address. |
| [RFC9260-RTO-18](#rfc9260-rto-18) | Rule R1: The RTO for this timer is the RTO after any doubling by earlier T3-rtx expirations on that address. |
| [RFC9260-RTO-19](#rfc9260-rto-19) | Rule R2: When all outstanding data sent to an address is acknowledged, the endpoint turns off the T3-rtx timer of that address. |
| [RFC9260-RTO-20](#rfc9260-rto-20) | Rule R3: When a SACK chunk acknowledges the DATA chunk with the earliest outstanding TSN for an address, the endpoint restarts the T3-rtx timer with the current RTO if data is still outstanding there. |
| [RFC9260-RTO-21](#rfc9260-rto-21) | Rule R4: When a SACK chunk misses a TSN that a Gap Ack Block acknowledged earlier, the endpoint starts the T3-rtx timer for the original destination address, if it is not running. |
| [RFC9260-RTO-22](#rfc9260-rto-22) | Rule E1: When T3-rtx expires for a destination address, the endpoint adjusts the ssthresh of that address by Section 7.2.3 and sets cwnd = PMDCS. |
| [RFC9260-RTO-23](#rfc9260-rto-23) | Rule E2: When T3-rtx expires, the endpoint doubles the RTO of that address. |
| [RFC9260-RTO-24](#rfc9260-rto-24) | Rule E2: The endpoint may use RTO.Max as an upper bound for the doubling. |
| [RFC9260-RTO-25](#rfc9260-rto-25) | Rule E3: After T3-rtx expires, the endpoint bundles the earliest outstanding DATA chunks that fit in one packet within the PMTU, and retransmits them in one packet. |
| [RFC9260-RTO-26](#rfc9260-rto-26) | Rule E4: The endpoint starts T3-rtx on the address of the retransmission if rule R1 indicates to do so. |
| [RFC9260-RTO-27](#rfc9260-rto-27) | Rule E4: The RTO for this timer is that of the address to which the retransmission is sent. |
| [RFC9260-RTO-28](#rfc9260-rto-28) | After a retransmission, a new RTT measurement triggers rule C3 and the RTO, which can collapse back down after doubling. |
| [RFC9260-RTO-29](#rfc9260-rto-29) | DATA chunks that did not fit in the retransmission packet are marked for retransmission and are sent as soon as the cwnd allows. |
| [RFC9260-RTO-30](#rfc9260-rto-30) | Rule F1: When the endpoint switches to a different destination transport address, it leaves the current retransmission timers running. |
| [RFC9260-RTO-31](#rfc9260-rto-31) | Rule F1: When the endpoint sends DATA chunks to the new address, it starts the timer for that address with its RTO if rule R1 indicates to do so. |
| [RFC9260-MH-1](#rfc9260-mh-1) | The upper layer of an endpoint selects one destination address of a multi-homed peer as the primary path. |
| [RFC9260-MH-2](#rfc9260-mh-2) | By default, an endpoint sends to the primary path. |
| [RFC9260-MH-3](#rfc9260-mh-3) | An endpoint sends a reply chunk to the address from which it received the control chunk. |
| [RFC9260-MH-4](#rfc9260-mh-4) | The choice of the destination address for a packet with a SACK chunk depends on the implementation. |
| [RFC9260-MH-5](#rfc9260-mh-5) | An endpoint does not change the destination address of a SACK chunk when the DATA chunks come from the same source address. |
| [RFC9260-MH-6](#rfc9260-mh-6) | A SACK chunk that acknowledges DATA chunks from several source addresses may go to any of those addresses. |
| [RFC9260-MH-7](#rfc9260-mh-7) | The receiver of a duplicate DATA chunk may send the SACK chunk to a different address of the multi-homed peer. |
| [RFC9260-MH-8](#rfc9260-mh-8) | An endpoint retransmits a timed-out chunk to an active address that differs from the last address used for the chunk. |
| [RFC9260-MH-9](#rfc9260-mh-9) | An endpoint sends a fast retransmission to the address that received the original data. |
| [RFC9260-MH-10](#rfc9260-mh-10) | If the primary path changed after the original transmission, the fast retransmission may go to the new primary path. |
| [RFC9260-MH-11](#rfc9260-mh-11) | A retransmission does not change the total outstanding data count. |
| [RFC9260-MH-12](#rfc9260-mh-12) | If a DATA chunk is retransmitted to another address, the outstanding data counts of the new and of the old address change. |
| [RFC9260-MH-13](#rfc9260-mh-13) | When the primary path is inactive, an endpoint sends data to an alternate active address if one exists. |
| [RFC9260-MH-14](#rfc9260-mh-14) | A multi-homed endpoint considers each source-destination address pair when it selects a retransmission path. |
| [RFC9260-MH-15](#rfc9260-mh-15) | An endpoint retransmits timed-out data on the source-destination pair that is most different from the original pair. |
| [RFC9260-SEQ-1](#rfc9260-seq-1) | Every DATA chunk carries a valid Stream Identifier. |
| [RFC9260-SEQ-2](#rfc9260-seq-2) | The receiver of a DATA chunk with an invalid Stream Identifier acknowledges the chunk in the normal way. |
| [RFC9260-SEQ-3](#rfc9260-seq-3) | The receiver of a DATA chunk with an invalid Stream Identifier immediately sends an ERROR chunk with cause "Invalid Stream Identifier". |
| [RFC9260-SEQ-4](#rfc9260-seq-4) | The receiver of a DATA chunk with an invalid Stream Identifier discards the chunk. |
| [RFC9260-SEQ-5](#rfc9260-seq-5) | The endpoint may bundle the ERROR chunk and the SACK chunk in one packet. |
| [RFC9260-SEQ-6](#rfc9260-seq-6) | The Stream Sequence Number of every outgoing stream starts at 0 when the association is established. |
| [RFC9260-SEQ-7](#rfc9260-seq-7) | The Stream Sequence Number of an outgoing stream increases by 1 for each ordered user message. |
| [RFC9260-SEQ-8](#rfc9260-seq-8) | After the Stream Sequence Number 65535, the next Stream Sequence Number is 0. |
| [RFC9260-SEQ-9](#rfc9260-seq-9) | An unordered user message does not change the Stream Sequence Number. |
| [RFC9260-SEQ-10](#rfc9260-seq-10) | Within a stream, the receiver delivers DATA chunks with the U flag 0 in the order of their Stream Sequence Number. |
| [RFC9260-SEQ-11](#rfc9260-seq-11) | The receiver holds out-of-order DATA chunks from delivery until they are reordered. |
| [RFC9260-SEQ-12](#rfc9260-seq-12) | The sender sets the U flag of a DATA chunk to 1 to show that no ordered delivery is required. |
| [RFC9260-SEQ-13](#rfc9260-seq-13) | The receiver of a DATA chunk with the U flag 1 skips the ordering and delivers the data at once, after reassembly. |
| [RFC9260-SEQ-14](#rfc9260-seq-14) | When the sender of an unordered DATA chunk uses the outbound queue, it may place the chunk at the head of the queue. |
| [RFC9260-SEQ-15](#rfc9260-seq-15) | The sender may put any value in the Stream Sequence Number of a DATA chunk with the U flag 1. |
| [RFC9260-SEQ-16](#rfc9260-seq-16) | The receiver ignores the Stream Sequence Number of a DATA chunk with the U flag 1. |
| [RFC9260-SEQ-17](#rfc9260-seq-17) | An endpoint does not increase its Stream Sequence Number when it sends a DATA chunk with the U flag 1. |
| [RFC9260-GAP-1](#rfc9260-gap-1) | On detection of a gap in the received TSNs, the endpoint sends a SACK chunk with Gap Ack Blocks at once. |
| [RFC9260-GAP-2](#rfc9260-gap-2) | The data receiver sends a SACK chunk after each packet that does not fill the gap. |
| [RFC9260-GAP-3](#rfc9260-gap-3) | One SACK chunk can report several gaps. |
| [RFC9260-GAP-4](#rfc9260-gap-4) | When the peer is multi-homed, the endpoint sends the SACK chunk to the address from which the last DATA chunk came. |
| [RFC9260-GAP-5](#rfc9260-gap-5) | On receipt of a SACK chunk, the endpoint removes the DATA chunks that the Cumulative TSN Ack acknowledges from its transmit queue. |
| [RFC9260-GAP-6](#rfc9260-gap-6) | The sender treats DATA chunks below the highest acknowledged TSN and outside the Gap Ack Blocks as missing. |
| [RFC9260-GAP-7](#rfc9260-gap-7) | The data sender records the number of missing reports for each outstanding DATA chunk. |
| [RFC9260-GAP-8](#rfc9260-gap-8) | The number of Gap Ack Blocks in one SACK chunk is limited by the current PMTU. |
| [RFC9260-GAP-9](#rfc9260-gap-9) | When the Gap Ack Blocks do not fit the PMTU, the endpoint sends only one SACK chunk. |
| [RFC9260-GAP-10](#rfc9260-gap-10) | The single SACK chunk reports the Gap Ack Blocks from the lowest to the highest TSN within the PMTU and leaves the highest TSNs unacknowledged. |
| [RFC9260-CRC-1](#rfc9260-crc-1) | When it sends a packet, the endpoint includes a CRC32c checksum calculated on the packet. |
| [RFC9260-CRC-2](#rfc9260-crc-2) | Step 1 of the transmitter: fill in the proper Verification Tag and set the checksum field to 0. |
| [RFC9260-CRC-3](#rfc9260-crc-3) | Step 2 of the transmitter: calculate the CRC32c checksum of the whole packet, with the common header and all chunks. |
| [RFC9260-CRC-4](#rfc9260-crc-4) | Step 3 of the transmitter: put the result in the checksum field and leave the other bits unchanged. |
| [RFC9260-CRC-5](#rfc9260-crc-5) | The receiver checks the CRC32c checksum first when it receives an SCTP packet. |
| [RFC9260-CRC-6](#rfc9260-crc-6) | Step 1 of the receiver: store the received CRC32c value aside. |
| [RFC9260-CRC-7](#rfc9260-crc-7) | Step 2 of the receiver: replace the 32 bits of the checksum field with 0 and calculate the CRC32c of the whole received packet. |
| [RFC9260-CRC-8](#rfc9260-crc-8) | Step 3 of the receiver: compare the calculated and the received checksum. If they differ, the receiver treats the packet as invalid. |
| [RFC9260-CRC-9](#rfc9260-crc-9) | The default handling of an invalid SCTP packet is to discard it silently. |
| [RFC9260-CRC-10](#rfc9260-crc-10) | A hardware implementation permits alternative verification of the CRC in software. |
| [RFC9260-FRAG-1](#rfc9260-frag-1) | An endpoint may support fragmentation when it sends DATA chunks. |
| [RFC9260-FRAG-2](#rfc9260-frag-2) | An endpoint supports reassembly when it receives DATA chunks. |
| [RFC9260-FRAG-3](#rfc9260-frag-3) | An endpoint that supports fragmentation fragments a user message that would make the packet larger than the PMTU. |
| [RFC9260-FRAG-4](#rfc9260-frag-4) | An endpoint without fragmentation returns an error to its upper layer when a message would exceed the PMTU. |
| [RFC9260-FRAG-5](#rfc9260-frag-5) | An endpoint without fragmentation does not try to send such a message. |
| [RFC9260-FRAG-6](#rfc9260-frag-6) | An implementation may let the upper layer disable fragmentation. |
| [RFC9260-FRAG-7](#rfc9260-frag-7) | With fragmentation disabled, the implementation rejects calls that would send packets larger than the PMTU. |
| [RFC9260-FRAG-8](#rfc9260-frag-8) | When the peer is multi-homed, the endpoint chooses a DATA chunk size not larger than the AMDCS. |
| [RFC9260-FRAG-9](#rfc9260-frag-9) | A fragmented user message is not fragmented again. |
| [RFC9260-FRAG-10](#rfc9260-frag-10) | If the PMTU is reduced, IP fragmentation is used for the already fragmented message. |
| [RFC9260-FRAG-11](#rfc9260-frag-11) | When it decides where to fragment, the implementation counts the SCTP packet header and the DATA chunk headers. |
| [RFC9260-FRAG-12](#rfc9260-frag-12) | The implementation also counts the space for a bundled SACK chunk. |
| [RFC9260-FRAG-13](#rfc9260-frag-13) | Step 1: the data sender breaks the user message into a series of DATA chunks. |
| [RFC9260-FRAG-14](#rfc9260-frag-14) | The data sender chooses a DATA chunk size not larger than the AMDCS. |
| [RFC9260-FRAG-15](#rfc9260-frag-15) | Step 2: the transmitter assigns a separate TSN, in sequence, to each DATA chunk of the series. |
| [RFC9260-FRAG-16](#rfc9260-frag-16) | The transmitter assigns the same Stream Sequence Number to all DATA chunks of the series. |
| [RFC9260-FRAG-17](#rfc9260-frag-17) | For unordered delivery, the U flag of every DATA chunk of the message is 1. |
| [RFC9260-FRAG-18](#rfc9260-frag-18) | Step 3: the B/E bits are 10 in the first DATA chunk, 01 in the last, and 00 in all others. |
| [RFC9260-FRAG-19](#rfc9260-frag-19) | The receiver recognizes fragments by the B/E bits and queues them for reassembly. |
| [RFC9260-FRAG-20](#rfc9260-frag-20) | The receiver passes the reassembled message to the stream for reordering and dispatch. |
| [RFC9260-FRAG-21](#rfc9260-frag-21) | If the data receiver runs out of buffer space during reassembly, it delivers part of the message through partial delivery. |
| [RFC9260-BUND-1](#rfc9260-bund-1) | The total size of a packet with bundled chunks is not larger than the current PMTU. |
| [RFC9260-BUND-2](#rfc9260-bund-2) | When the peer is multi-homed, the sender chooses a packet size not larger than the PMTU of the current primary path. |
| [RFC9260-BUND-3](#rfc9260-bund-3) | When an endpoint bundles control chunks with DATA chunks, the control chunks come first in the packet. |
| [RFC9260-BUND-4](#rfc9260-bund-4) | The transmitter sends the DATA chunks of a packet in increasing order of TSN. |
| [RFC9260-BUND-5](#rfc9260-bund-5) | DATA chunks cannot be bundled with SHUTDOWN or SHUTDOWN ACK chunks. |
| [RFC9260-BUND-6](#rfc9260-bund-6) | An endpoint does not place a partial chunk in a packet. |
| [RFC9260-BUND-7](#rfc9260-bund-7) | An endpoint processes received chunks in their order in the packet. |
| [RFC9260-BUND-8](#rfc9260-bund-8) | The receiver uses the Chunk Length to find the end of a chunk, with chunks ending on a 4-byte boundary. |
| [RFC9260-BUND-9](#rfc9260-bund-9) | If the receiver detects a partial chunk, it drops the chunk. |
| [RFC9260-BUND-10](#rfc9260-bund-10) | An endpoint does not bundle INIT, INIT ACK or SHUTDOWN COMPLETE chunks with other chunks. |
| [RFC9260-TERM-1](#rfc9260-term-1) | An endpoint terminates its association when it exits from service. |
| [RFC9260-TERM-2](#rfc9260-term-2) | An abort discards the data pending at both ends and does not deliver it to the peer. |
| [RFC9260-TERM-3](#rfc9260-term-3) | A shutdown is a graceful close in which both endpoints deliver all queued data. |
| [RFC9260-TERM-4](#rfc9260-term-4) | SCTP has no half-open state: after a shutdown, one side does not continue to send while the other is closed. |
| [RFC9260-TERM-5](#rfc9260-term-5) | After a shutdown, each endpoint stops accepting new data from its user and delivers only the data in queue at the time of sending or receiving the SHUTDOWN chunk. |
| [RFC9260-TERM-6](#rfc9260-term-6) | An endpoint that aborts an association sends an ABORT chunk to its peer. |
| [RFC9260-TERM-7](#rfc9260-term-7) | The sender of an ABORT chunk puts the Verification Tag of the peer in the packet. |
| [RFC9260-TERM-8](#rfc9260-term-8) | The sender does not bundle a DATA chunk with the ABORT chunk. |
| [RFC9260-TERM-9](#rfc9260-term-9) | When the upper layer requests the abort, the ABORT chunk holds a "User-Initiated Abort" error cause. |
| [RFC9260-TERM-10](#rfc9260-term-10) | An endpoint does not respond to a packet that contains an ABORT chunk. |
| [RFC9260-TERM-11](#rfc9260-term-11) | An endpoint that receives an ABORT chunk applies the special Verification Tag check rules. |
| [RFC9260-TERM-12](#rfc9260-term-12) | After the tag check, the receiver of an ABORT chunk removes the association from its record. |
| [RFC9260-TERM-13](#rfc9260-term-13) | The receiver of an ABORT chunk reports the termination to its upper layer. |
| [RFC9260-TERM-14](#rfc9260-term-14) | If the ABORT chunk holds a "User-Initiated Abort" cause, the Upper Layer Abort Reason goes to the upper layer. |
| [RFC9260-SHUTP-1](#rfc9260-shutp-1) | The upper layer closes an association gracefully with the SHUTDOWN primitive, and the outstanding DATA chunks of the peer are delivered first. |
| [RFC9260-SHUTP-2](#rfc9260-shutp-2) | On the SHUTDOWN primitive, the endpoint enters SHUTDOWN-PENDING and stays there until all outstanding data is acknowledged. |
| [RFC9260-SHUTP-3](#rfc9260-shutp-3) | In SHUTDOWN-PENDING the endpoint accepts no new data from its upper layer but retransmits data to fill gaps. |
| [RFC9260-SHUTP-4](#rfc9260-shutp-4) | When all outstanding data is acknowledged, the endpoint sends a SHUTDOWN chunk with the last sequential TSN received from the peer as Cumulative TSN Ack. |
| [RFC9260-SHUTP-5](#rfc9260-shutp-5) | After it sends the SHUTDOWN chunk, the endpoint starts the T2-shutdown timer and enters SHUTDOWN-SENT. |
| [RFC9260-SHUTP-6](#rfc9260-shutp-6) | When the T2-shutdown timer expires, the endpoint resends the SHUTDOWN chunk with the updated last sequential TSN. |
| [RFC9260-SHUTP-7](#rfc9260-shutp-7) | The timer value of T2-shutdown follows the rules of Section 6.3. |
| [RFC9260-SHUTP-8](#rfc9260-shutp-8) | To show gaps in the TSNs, the endpoint may bundle a SACK chunk with the SHUTDOWN chunk. |
| [RFC9260-SHUTP-9](#rfc9260-shutp-9) | An endpoint limits the retransmissions of the SHUTDOWN chunk to Association.Max.Retrans. |
| [RFC9260-SHUTP-10](#rfc9260-shutp-10) | When the threshold is exceeded, the endpoint destroys the TCB and reports the peer unreachable, and the association enters CLOSED. |
| [RFC9260-SHUTP-11](#rfc9260-shutp-11) | The reception of any packet from the peer clears the retransmission count and restarts the T2-shutdown timer. |
| [RFC9260-SHUTP-12](#rfc9260-shutp-12) | On a SHUTDOWN chunk, the peer endpoint enters the SHUTDOWN-RECEIVED state. |
| [RFC9260-SHUTP-13](#rfc9260-shutp-13) | On a SHUTDOWN chunk, the peer endpoint stops accepting new data from its SCTP user. |
| [RFC9260-SHUTP-14](#rfc9260-shutp-14) | On a SHUTDOWN chunk, the peer endpoint checks the Cumulative TSN Ack to verify that all its outstanding DATA chunks were received. |
| [RFC9260-SHUTP-15](#rfc9260-shutp-15) | In SHUTDOWN-RECEIVED the endpoint ignores shutdown requests from its upper layer. |
| [RFC9260-SHUTP-16](#rfc9260-shutp-16) | In SHUTDOWN-RECEIVED the endpoint continues to respond to SHUTDOWN chunks from its peer. |
| [RFC9260-SHUTP-17](#rfc9260-shutp-17) | If DATA chunks are outstanding, the SHUTDOWN chunk receiver continues the normal data transmission until they are acknowledged. |
| [RFC9260-SHUTP-18](#rfc9260-shutp-18) | The SHUTDOWN chunk receiver does not accept new data from its SCTP user. |
| [RFC9260-SHUTP-19](#rfc9260-shutp-19) | In SHUTDOWN-SENT the endpoint responds to each packet with DATA chunks with a SHUTDOWN chunk and restarts the T2-shutdown timer. |
| [RFC9260-SHUTP-20](#rfc9260-shutp-20) | If the SHUTDOWN chunk cannot acknowledge all received DATA chunks, because of gaps or duplicate TSNs, the endpoint also sends a SACK chunk. |
| [RFC9260-SHUTP-21](#rfc9260-shutp-21) | The sender of the SHUTDOWN chunk may start an overall guard timer T5-shutdown-guard. |
| [RFC9260-SHUTP-22](#rfc9260-shutp-22) | When the T5-shutdown-guard timer expires, the sender aborts the association with an ABORT chunk. |
| [RFC9260-SHUTP-23](#rfc9260-shutp-23) | The T5-shutdown-guard timer is set to 5 times RTO.Max. |
| [RFC9260-SHUTP-24](#rfc9260-shutp-24) | A SHUTDOWN chunk receiver with no outstanding data sends a SHUTDOWN ACK chunk, starts its own T2-shutdown timer and enters SHUTDOWN-ACK-SENT. |
| [RFC9260-SHUTP-25](#rfc9260-shutp-25) | When the T2-shutdown timer expires, the endpoint resends the SHUTDOWN ACK chunk. |
| [RFC9260-SHUTP-26](#rfc9260-shutp-26) | The sender of the SHUTDOWN ACK chunk limits its retransmissions to Association.Max.Retrans. |
| [RFC9260-SHUTP-27](#rfc9260-shutp-27) | When the threshold is exceeded, the sender of the SHUTDOWN ACK chunk destroys the TCB and reports the peer unreachable. |
| [RFC9260-SHUTP-28](#rfc9260-shutp-28) | On a SHUTDOWN ACK chunk, the sender of the SHUTDOWN chunk stops T2-shutdown, sends a SHUTDOWN COMPLETE chunk and removes the association. |
| [RFC9260-SHUTP-29](#rfc9260-shutp-29) | On a SHUTDOWN COMPLETE chunk, the endpoint discards the chunk if it is not in SHUTDOWN-ACK-SENT. |
| [RFC9260-SHUTP-30](#rfc9260-shutp-30) | In SHUTDOWN-ACK-SENT, a SHUTDOWN COMPLETE chunk stops the T2-shutdown timer and removes the association, which enters CLOSED. |
| [RFC9260-SHUTP-31](#rfc9260-shutp-31) | An endpoint ensures that all its outstanding DATA chunks are acknowledged before it starts the shutdown procedure. |
| [RFC9260-SHUTP-32](#rfc9260-shutp-32) | An endpoint rejects a new data request in SHUTDOWN-PENDING, SHUTDOWN-SENT, SHUTDOWN-RECEIVED and SHUTDOWN-ACK-SENT. |
| [RFC9260-SHUTP-33](#rfc9260-shutp-33) | In SHUTDOWN-ACK-SENT, an INIT chunk with addresses of the association is discarded and the SHUTDOWN ACK chunk is retransmitted. |
| [RFC9260-SHUTP-34](#rfc9260-shutp-34) | An INIT chunk with the same IP addresses but a different port number starts a separate association. |
| [RFC9260-SHUTP-35](#rfc9260-shutp-35) | The sender of an INIT or COOKIE ECHO chunk answers a SHUTDOWN ACK chunk with a stand-alone SHUTDOWN COMPLETE chunk, with the Verification Tag of the received packet. |
| [RFC9260-SHUTP-36](#rfc9260-shutp-36) | The packet with the SHUTDOWN ACK chunk is an OOTB packet, and the sender of the INIT chunk lets T1-init run and stays in COOKIE-WAIT or COOKIE-ECHOED. |
| [RFC9260-SHUTP-37](#rfc9260-shutp-37) | The normal expiry of the T1-init timer retransmits the INIT or COOKIE ECHO chunk and so starts a new association. |
| [RFC9260-SHUTP-38](#rfc9260-shutp-38) | A SHUTDOWN chunk in COOKIE-WAIT or COOKIE-ECHOED is silently discarded. |
| [RFC9260-SHUTP-39](#rfc9260-shutp-39) | In SHUTDOWN-SENT, a SHUTDOWN chunk from the peer causes a SHUTDOWN ACK chunk, the state SHUTDOWN-ACK-SENT, and a restart of the T2-shutdown timer. |
| [RFC9260-SHUTP-40](#rfc9260-shutp-40) | In SHUTDOWN-ACK-SENT, a SHUTDOWN ACK chunk stops the T2-shutdown timer, causes a SHUTDOWN COMPLETE chunk and removes the association. |

## PKT: The SCTP packet and its common header

### RFC9260-PKT-1

**An endpoint never bundles an INIT, INIT ACK or SHUTDOWN COMPLETE chunk with another chunk.**

> "INIT, INIT ACK, and SHUTDOWN COMPLETE chunks MUST NOT be bundled with
> any other chunk into an SCTP packet." — §3, `rfc9260.txt:849-850`

- Strength: must not. Class: wire.
- Check idea: Trigger endpoint A to send an INIT chunk, an INIT ACK chunk and a SHUTDOWN COMPLETE chunk, each while other chunks wait to be sent. Check that each of these chunks is alone in its SCTP packet.

### RFC9260-PKT-2

**An endpoint may bundle all other chunks into one SCTP packet, up to the PMTU.**

> "All other chunks MAY be bundled
> to form an SCTP packet that does not exceed the PMTU." — §3, `rfc9260.txt:850-851`

- Strength: may. Class: wire.
- Check idea: Send several small user messages at once. Check that a packet can carry more than one chunk and that no packet is larger than the PMTU.

### RFC9260-PKT-3

**A sender transmits every integer field of an SCTP packet in network byte order, unless the text says otherwise.**

> "All integer fields in an SCTP packet MUST be transmitted in network
> byte order, unless otherwise stated." — §3, `rfc9260.txt:858-859`

- Strength: must. Class: encoding.
- Check idea: Capture a packet and decode a multi-byte field, for example the TSN. Check that the most significant byte comes first.

### RFC9260-PKT-4

**The Source Port Number field is 16 bits wide.**

> "Source Port Number: 16 bits (unsigned integer)" — §3.1, `rfc9260.txt:873`

- Strength: description. Class: encoding.
- Check idea: Capture a packet and check that the Source Port Number occupies the first 16 bits of the common header.

### RFC9260-PKT-5

**The receiver uses the Source Port Number, with other values, to find the association of the packet.**

> "This is the SCTP sender's port number.  It can be used by the
> receiver in combination with the source IP address, the SCTP
> Destination Port Number, and possibly the destination IP address
> to identify the association to which this packet belongs.  The" — §3.1, `rfc9260.txt:874-877`

- Strength: description. Class: end-to-end.
- Check idea: Open two associations that differ only in the source port of endpoint A. Check that endpoint Z delivers the data of each association to the correct association.

### RFC9260-PKT-6

**A sender never uses the Source Port Number 0.**

> "Source Port Number 0 MUST NOT be used." — §3.1, `rfc9260.txt:878`

- Strength: must not. Class: wire.
- Check idea: Capture the packets of an association. Check that no packet has a Source Port Number of 0.

### RFC9260-PKT-7

**The Destination Port Number field is 16 bits wide.**

> "Destination Port Number: 16 bits (unsigned integer)" — §3.1, `rfc9260.txt:880`

- Strength: description. Class: encoding.
- Check idea: Capture a packet and check that the Destination Port Number occupies bits 16 to 31 of the common header.

### RFC9260-PKT-8

**The receiving host uses the Destination Port Number to deliver the packet to the correct endpoint.**

> "This is the SCTP port number to which this packet is destined.
> The receiving host will use this port number to de-multiplex the
> SCTP packet to the correct receiving endpoint/application.  The" — §3.1, `rfc9260.txt:881-883`

- Strength: description. Class: end-to-end.
- Check idea: Bind two endpoints to two ports on one host. Send a packet to each port. Check that each endpoint receives only the packets for its own port.

### RFC9260-PKT-9

**A sender never uses the Destination Port Number 0.**

> "Destination Port Number 0 MUST NOT be used." — §3.1, `rfc9260.txt:884`

- Strength: must not. Class: wire.
- Check idea: Capture the packets of an association. Check that no packet has a Destination Port Number of 0.

### RFC9260-PKT-10

**The Verification Tag field is 32 bits wide.**

> "Verification Tag: 32 bits (unsigned integer)" — §3.1, `rfc9260.txt:886`

- Strength: description. Class: encoding.
- Check idea: Capture a packet and check that the Verification Tag occupies bits 32 to 63 of the common header.

### RFC9260-PKT-11

**The receiver of a packet uses the Verification Tag to validate the sender.**

> "The receiver of an SCTP packet uses the Verification Tag to
> validate the sender of this packet.  On transmit, the value of the" — §3.1, `rfc9260.txt:887-888`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with a wrong Verification Tag to endpoint Z. Check that endpoint Z does not accept the packet in the association.

### RFC9260-PKT-12

**A sender sets the Verification Tag to the Initiate Tag that it received from the peer endpoint.**

> "validate the sender of this packet.  On transmit, the value of the
> Verification Tag MUST be set to the value of the Initiate Tag
> received from the peer endpoint during the association
> initialization, with the following exceptions:" — §3.1, `rfc9260.txt:888-891`

- Strength: must. Class: wire.
- Check idea: Complete an association. Check that every packet from endpoint A carries the Initiate Tag that endpoint Z sent in its INIT or INIT ACK chunk, except for the listed exceptions.

### RFC9260-PKT-13

**A packet that carries an INIT chunk has a Verification Tag of 0.**

> "*  A packet containing an INIT chunk MUST have a zero Verification
> Tag." — §3.1, `rfc9260.txt:893-894`

- Strength: must. Class: wire.
- Check idea: Start an association. Check that the Verification Tag of the packet with the INIT chunk is 0.

### RFC9260-PKT-14

**A packet that carries a SHUTDOWN COMPLETE chunk with the T bit set has the Verification Tag of the packet with the SHUTDOWN ACK chunk.**

> "*  A packet containing a SHUTDOWN COMPLETE chunk with the T bit
> set MUST have the Verification Tag copied from the packet with
> the SHUTDOWN ACK chunk." — §3.1, `rfc9260.txt:896-898`

- Strength: must. Class: wire.
- Check idea: Send a SHUTDOWN ACK chunk to an endpoint that has no association. Check that the SHUTDOWN COMPLETE chunk has the T bit set and the Verification Tag of the received packet.

### RFC9260-PKT-15

**A packet that carries an ABORT chunk may have the Verification Tag of the packet that caused the ABORT chunk.**

> "*  A packet containing an ABORT chunk MAY have the Verification
> Tag copied from the packet that caused the ABORT chunk to be
> sent.  For details, see Sections 8.4 and 8.5." — §3.1, `rfc9260.txt:900-902`

- Strength: may. Class: wire.
- Check idea: Send a packet that causes an ABORT chunk in reply. Check that the Verification Tag of the reply is the Verification Tag of the packet that caused it, when the reflected form is used.

### RFC9260-PKT-16

**The Checksum field is 32 bits wide.**

> "Checksum: 32 bits (unsigned integer)" — §3.1, `rfc9260.txt:904`

- Strength: description. Class: encoding.
- Check idea: Capture a packet and check that the Checksum occupies bits 64 to 95 of the common header.

### RFC9260-PKT-17

**The Checksum field holds the CRC32c checksum of the SCTP packet.**

> "This field contains the checksum of the SCTP packet.  Its
> calculation is discussed in Section 6.8.  SCTP uses the CRC32c
> algorithm as described in Appendix A for calculating the checksum." — §3.1, `rfc9260.txt:905-907`

- Strength: description. Class: wire.
- Check idea: Capture a packet. Compute the CRC32c of the packet with the Checksum field set to 0. Check that the result equals the Checksum field.

## CHK: Chunk field descriptions

### RFC9260-CHK-1

**Each chunk has a Chunk Type, a Chunk Flags, a Chunk Length and a Chunk Value field.**

> "transmitted in the SCTP packet.  Each chunk is formatted with a Chunk
> Type field, a Chunk Flags field, a Chunk Length field, and a Chunk
> Value field." — §3.2, `rfc9260.txt:912-914`

- Strength: description. Class: encoding.
- Check idea: Capture a chunk. Check that the first 4 bytes hold the Chunk Type (1 byte), the Chunk Flags (1 byte) and the Chunk Length (2 bytes), followed by the Chunk Value.

### RFC9260-CHK-2

**The Chunk Type field is 8 bits wide and identifies the type of information in the Chunk Value.**

> "Chunk Type: 8 bits (unsigned integer)
> This field identifies the type of information contained in the" — §3.2, `rfc9260.txt:926-927`

- Strength: description. Class: encoding.
- Check idea: Capture chunks of different types. Check that byte 0 of each chunk is its type value.

### RFC9260-CHK-3

**A Chunk Type takes a value from 0 to 254, and the value 255 is reserved.**

> "This field identifies the type of information contained in the
> Chunk Value field.  It takes a value from 0 to 254.  The value of
> 255 is reserved for future use as an extension field." — §3.2, `rfc9260.txt:927-929`

- Strength: description. Class: encoding.
- Check idea: Capture all chunks of an association. Check that no chunk has the Chunk Type 255.

### RFC9260-CHK-4

**The Chunk Types 12 (ECNE) and 13 (CWR) are reserved for future ECN use.**

> "Note: The ECNE and CWR chunk types are reserved for future use of
> Explicit Congestion Notification (ECN)." — §3.2, `rfc9260.txt:994-995`

- Strength: description. Class: wire.
- Check idea: Capture all chunks of an association. Check that no chunk has the Chunk Type 12 or 13.

### RFC9260-CHK-5

**The highest-order 2 bits of the Chunk Type tell the processing endpoint what to do with an unrecognized Chunk Type.**

> "Chunk Types are encoded such that the highest-order 2 bits specify
> the action that is taken if the processing endpoint does not
> recognize the Chunk Type." — §3.2, `rfc9260.txt:997-999`

- Strength: description. Class: encoding.
- Check idea: Send a chunk with an unassigned Chunk Type for each of the four values of the two bits. Check the action of the receiver in each case (see the next four entries).

### RFC9260-CHK-6

**For an unrecognized Chunk Type with bits 00, the receiver stops processing the packet and discards that chunk and all further chunks.**

> "| 00 | Stop processing this SCTP packet and discard the |
> |    | unrecognized chunk and all further chunks.       |" — §3.2, `rfc9260.txt:1002-1003`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with an unrecognized chunk with bits 00, followed by a DATA chunk. Check that endpoint Z discards both chunks and sends no reply for them.

### RFC9260-CHK-7

**For an unrecognized Chunk Type with bits 01, the receiver stops processing, discards that chunk and all further chunks, and reports the chunk in an ERROR chunk.**

> "| 01 | Stop processing this SCTP packet, discard the    |
> |    | unrecognized chunk and all further chunks, and   |
> |    | report the unrecognized chunk in an ERROR chunk  |
> |    | using the 'Unrecognized Chunk Type' error cause. |" — §3.2, `rfc9260.txt:1005-1008`

- Strength: description. Class: error-signal.
- Check idea: Send a packet with an unrecognized chunk with bits 01, followed by a DATA chunk. Check that endpoint Z discards both chunks and sends an ERROR chunk with the Unrecognized Chunk Type error cause.

### RFC9260-CHK-8

**For an unrecognized Chunk Type with bits 10, the receiver skips the chunk and continues processing.**

> "| 10 | Skip this chunk and continue processing.         |" — §3.2, `rfc9260.txt:1010`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with an unrecognized chunk with bits 10, followed by a DATA chunk. Check that endpoint Z processes the DATA chunk and sends no ERROR chunk.

### RFC9260-CHK-9

**For an unrecognized Chunk Type with bits 11, the receiver skips the chunk, continues processing, and reports the chunk in an ERROR chunk.**

> "| 11 | Skip this chunk and continue processing, but     |
> |    | report it in an ERROR chunk using the            |
> |    | 'Unrecognized Chunk Type' error cause.           |" — §3.2, `rfc9260.txt:1012-1014`

- Strength: description. Class: error-signal.
- Check idea: Send a packet with an unrecognized chunk with bits 11, followed by a DATA chunk. Check that endpoint Z processes the DATA chunk and sends an ERROR chunk with the Unrecognized Chunk Type error cause.

### RFC9260-CHK-10

**The Chunk Flags field is 8 bits wide.**

> "Chunk Flags: 8 bits" — §3.2, `rfc9260.txt:1019`

- Strength: description. Class: encoding.
- Check idea: Capture a chunk and check that byte 1 of the chunk is the Chunk Flags field.

### RFC9260-CHK-11

**Unless the chunk type says otherwise, a sender sets the Chunk Flags to 0.**

> "The usage of these bits depends on the Chunk Type, as given by the
> Chunk Type field.  Unless otherwise specified, they are set to 0
> on transmit and are ignored on receipt." — §3.2, `rfc9260.txt:1020-1022`

- Strength: description. Class: wire.
- Check idea: Capture chunks whose type defines no flags. Check that the Chunk Flags field is 0.

### RFC9260-CHK-12

**Unless the chunk type says otherwise, a receiver ignores the Chunk Flags.**

> "Unless otherwise specified, they are set to 0
> on transmit and are ignored on receipt." — §3.2, `rfc9260.txt:1021-1022`

- Strength: description. Class: end-to-end.
- Check idea: Send a valid chunk whose type defines no flags, with all flag bits set to 1. Check that endpoint Z handles the chunk as if the flags were 0.

### RFC9260-CHK-13

**The Chunk Length field is 16 bits wide.**

> "Chunk Length: 16 bits (unsigned integer)" — §3.2, `rfc9260.txt:1024`

- Strength: description. Class: encoding.
- Check idea: Capture a chunk and check that bytes 2 and 3 of the chunk are the Chunk Length.

### RFC9260-CHK-14

**The Chunk Length is the size of the chunk in bytes, including the Chunk Type, Chunk Flags, Chunk Length and Chunk Value fields.**

> "This value represents the size of the chunk in bytes, including
> the Chunk Type, Chunk Flags, Chunk Length, and Chunk Value fields." — §3.2, `rfc9260.txt:1025-1026`

- Strength: description. Class: wire.
- Check idea: Capture chunks with a Chunk Value. Check that the Chunk Length equals 4 plus the length of the Chunk Value.

### RFC9260-CHK-15

**A chunk with an empty Chunk Value has a Chunk Length of 4.**

> "Therefore, if the Chunk Value field is zero-length, the Length
> field will be set to 4." — §3.2, `rfc9260.txt:1027-1028`

- Strength: description. Class: wire.
- Check idea: Capture a COOKIE ACK chunk. Check that its Chunk Length is 4.

### RFC9260-CHK-16

**The Chunk Length does not count chunk padding, but it counts the padding of every variable-length parameter except the last parameter.**

> "The Chunk Length field does not count any
> chunk padding.  However, it does include any padding of variable-
> length parameters other than the last parameter in the chunk." — §3.2, `rfc9260.txt:1028-1030`

- Strength: description. Class: wire.
- Check idea: Capture a chunk with two parameters that need padding. Check that the Chunk Length counts the padding of the first parameter and not the padding of the last parameter.

### RFC9260-CHK-17

**A robust receiver accepts a chunk whether or not the Chunk Length includes the final padding.**

> "Note: A robust implementation is expected to accept the chunk
> whether or not the final padding has been included in the Chunk
> Length." — §3.2, `rfc9260.txt:1032-1034`

- Strength: description. Class: end-to-end.
- Check idea: Send a chunk whose Chunk Length includes the final padding. Check that endpoint Z accepts the chunk. Send the same chunk without the padding in the length. Check that endpoint Z accepts it too.

### RFC9260-CHK-18

**The Chunk Value field has variable length and carries the information of the chunk; its format depends on the Chunk Type.**

> "Chunk Value: variable length
> The Chunk Value field contains the actual information to be
> transferred in the chunk.  The usage and format of this field is
> dependent on the Chunk Type." — §3.2, `rfc9260.txt:1036-1039`

- Strength: description. Class: encoding.
- Check idea: Capture chunks of different types. Check that the bytes after the first 4 bytes follow the format of the Chunk Type.

### RFC9260-CHK-19

**The total length of a chunk is a multiple of 4 bytes.**

> "The total length of a chunk (including Type, Length, and Value
> fields) MUST be a multiple of 4 bytes." — §3.2, `rfc9260.txt:1041-1042`

- Strength: must. Class: encoding.
- Check idea: Capture all chunks of an association, bundled and not bundled. Check that every chunk, including its padding, starts on a 4-byte boundary and has a length that is a multiple of 4.

### RFC9260-CHK-20

**A sender pads a chunk with all-zero bytes, and the padding is not part of the Chunk Length.**

> "If the length of the chunk is
> not a multiple of 4 bytes, the sender MUST pad the chunk with all
> zero bytes, and this padding is not included in the Chunk Length
> field." — §3.2, `rfc9260.txt:1042-1045`

- Strength: must. Class: wire.
- Check idea: Send a user message of a size that is not a multiple of 4. Check that the padding bytes are 0 and that the Chunk Length does not count them.

### RFC9260-CHK-21

**A sender never pads a chunk with more than 3 bytes.**

> "The sender MUST NOT pad with more than 3 bytes." — §3.2, `rfc9260.txt:1045`

- Strength: must not. Class: wire.
- Check idea: Capture chunks of all sizes. Check that no chunk has more than 3 padding bytes.

### RFC9260-CHK-22

**The receiver ignores the padding bytes of a chunk.**

> "The receiver
> MUST ignore the padding bytes." — §3.2, `rfc9260.txt:1045-1046`

- Strength: must. Class: end-to-end.
- Check idea: Send a DATA chunk with non-zero padding bytes. Check that endpoint Z delivers the user data unchanged and accepts the chunk.

## PAR: Optional and variable-length parameters, unrecognized parameters

### RFC9260-PAR-1

**A control chunk has a chunk-type-specific header of required fields, followed by zero or more parameters in Type-Length-Value format.**

> "Chunk values of SCTP control chunks consist of a chunk-type-specific
> header of required fields, followed by zero or more parameters.  The
> optional and variable-length parameters contained in a chunk are
> defined in a Type-Length-Value format, as shown below." — §3.2.1, `rfc9260.txt:1054-1057`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk. Check that the fixed fields come first and that each parameter that follows has a Type, a Length and a Value.

### RFC9260-PAR-2

**The Parameter Type field is 16 bits wide and identifies the type of the parameter.**

> "Parameter Type: 16 bits (unsigned integer)
> The Type field is a 16-bit identifier of the type of parameter." — §3.2.1, `rfc9260.txt:1069-1070`

- Strength: description. Class: encoding.
- Check idea: Capture a parameter. Check that bytes 0 and 1 of the parameter hold the type value.

### RFC9260-PAR-3

**A Parameter Type takes a value from 0 to 65534.**

> "The Type field is a 16-bit identifier of the type of parameter.
> It takes a value of 0 to 65534." — §3.2.1, `rfc9260.txt:1070-1071`

- Strength: description. Class: encoding.
- Check idea: Capture the parameters of all chunks of an association. Check that no parameter has the type 65535.

### RFC9260-PAR-4

**The Parameter Type value 65535 is reserved for IETF-defined extensions.**

> "The value of 65535 is reserved for IETF-defined extensions." — §3.2.1, `rfc9260.txt:1073`

- Strength: description. Class: encoding.
- Check idea: Capture the parameters of all chunks of an association. Check that no parameter has the type 65535.

### RFC9260-PAR-5

**Parameter Type values not defined in the chunk descriptions are reserved for the IETF.**

> "Values other than those defined in specific SCTP chunk
> descriptions are reserved for use by IETF." — §3.2.1, `rfc9260.txt:1074-1075`

- Strength: description. Class: encoding.
- Check idea: Capture the parameters of an association. Check that each type value is one that the chunk descriptions define.

### RFC9260-PAR-6

**The Parameter Length field is 16 bits wide.**

> "Parameter Length: 16 bits (unsigned integer)" — §3.2.1, `rfc9260.txt:1077`

- Strength: description. Class: encoding.
- Check idea: Capture a parameter. Check that bytes 2 and 3 of the parameter hold the length.

### RFC9260-PAR-7

**The Parameter Length is the size of the parameter in bytes, including the Type, Length and Value fields.**

> "The Parameter Length field contains the size of the parameter in
> bytes, including the Parameter Type, Parameter Length, and
> Parameter Value fields.  Thus, a parameter with a zero-length" — §3.2.1, `rfc9260.txt:1078-1080`

- Strength: description. Class: wire.
- Check idea: Capture parameters. Check that the Parameter Length equals 4 plus the length of the Parameter Value.

### RFC9260-PAR-8

**A parameter with an empty Parameter Value has a Parameter Length of 4.**

> "Parameter Value fields.  Thus, a parameter with a zero-length
> Parameter Value field would have a Parameter Length field of 4." — §3.2.1, `rfc9260.txt:1080-1081`

- Strength: description. Class: wire.
- Check idea: Capture a parameter with no value. Check that its Parameter Length is 4.

### RFC9260-PAR-9

**The Parameter Length does not include padding bytes.**

> "The Parameter Length does not include any padding bytes." — §3.2.1, `rfc9260.txt:1082`

- Strength: description. Class: wire.
- Check idea: Capture a parameter whose value length is not a multiple of 4. Check that the Parameter Length does not count the padding.

### RFC9260-PAR-10

**The Parameter Value field has variable length and carries the information of the parameter.**

> "Parameter Value: variable length
> The Parameter Value field contains the actual information to be
> transferred in the parameter." — §3.2.1, `rfc9260.txt:1084-1086`

- Strength: description. Class: encoding.
- Check idea: Capture parameters of different types. Check that the bytes after the first 4 bytes follow the format of the type.

### RFC9260-PAR-11

**The total length of a parameter is a multiple of 4 bytes.**

> "The total length of a parameter (including Parameter Type, Parameter
> Length, and Parameter Value fields) MUST be a multiple of 4 bytes." — §3.2.1, `rfc9260.txt:1088-1089`

- Strength: must. Class: encoding.
- Check idea: Capture all parameters. Check that every parameter, including its padding, has a length that is a multiple of 4.

### RFC9260-PAR-12

**A sender pads a parameter at its end with all-zero bytes, and the Parameter Length does not count the padding.**

> "If the length of the parameter is not a multiple of 4 bytes, the
> sender pads the parameter at the end (i.e., after the Parameter Value
> field) with all zero bytes.  The length of the padding is not
> included in the Parameter Length field." — §3.2.1, `rfc9260.txt:1090-1093`

- Strength: description. Class: wire.
- Check idea: Capture a parameter with an odd value length. Check that the padding bytes are 0 and are not in the Parameter Length.

### RFC9260-PAR-13

**A sender never pads a parameter with more than 3 bytes.**

> "A sender MUST NOT pad with
> more than 3 bytes." — §3.2.1, `rfc9260.txt:1093-1094`

- Strength: must not. Class: wire.
- Check idea: Capture all parameters. Check that no parameter has more than 3 padding bytes.

### RFC9260-PAR-14

**The receiver ignores the padding bytes of a parameter.**

> "The receiver MUST ignore the padding bytes." — §3.2.1, `rfc9260.txt:1094`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT chunk with a parameter whose padding bytes are not zero. Check that endpoint Z accepts the parameter and replies as for a normal INIT chunk.

### RFC9260-PAR-15

**The highest-order 2 bits of the Parameter Type tell the processing endpoint what to do with an unrecognized Parameter Type.**

> "The Parameter Types are encoded such that the highest-order 2 bits
> specify the action that is taken if the processing endpoint does not
> recognize the Parameter Type." — §3.2.1, `rfc9260.txt:1096-1098`

- Strength: description. Class: encoding.
- Check idea: Send an INIT chunk with an unrecognized parameter for each of the four values of the two bits. Check the action of the receiver in each case (see the next four entries).

### RFC9260-PAR-16

**For an unrecognized parameter with bits 00, the receiver stops processing that parameter and all further parameters in the chunk.**

> "| 00 | Stop processing this parameter and do not process any  |
> |    | further parameters within this chunk.                  |" — §3.2.1, `rfc9260.txt:1101-1102`

- Strength: description. Class: end-to-end.
- Check idea: Send an INIT chunk with an unrecognized parameter with bits 00, followed by a known parameter. Check that endpoint Z does not process the known parameter, and that it reports nothing about the unknown parameter.

### RFC9260-PAR-17

**For an unrecognized parameter with bits 01, the receiver stops processing the parameters and reports the unrecognized parameter.**

> "| 01 | Stop processing this parameter, do not process any     |
> |    | further parameters within this chunk, and report the   |
> |    | unrecognized parameter, as described in Section 3.2.2. |" — §3.2.1, `rfc9260.txt:1104-1106`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with an unrecognized parameter with bits 01, followed by a known parameter. Check that endpoint Z does not process the known parameter, and that its INIT ACK chunk reports the unrecognized parameter.

### RFC9260-PAR-18

**For an unrecognized parameter with bits 10, the receiver skips the parameter and continues processing.**

> "| 10 | Skip this parameter and continue processing.           |" — §3.2.1, `rfc9260.txt:1108`

- Strength: description. Class: end-to-end.
- Check idea: Send an INIT chunk with an unrecognized parameter with bits 10, followed by a known parameter. Check that endpoint Z processes the known parameter and reports nothing.

### RFC9260-PAR-19

**For an unrecognized parameter with bits 11, the receiver skips the parameter, continues processing, and reports the unrecognized parameter.**

> "| 11 | Skip this parameter and continue processing, but       |
> |    | report the unrecognized parameter, as described in     |
> |    | Section 3.2.2.                                         |" — §3.2.1, `rfc9260.txt:1110-1112`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with an unrecognized parameter with bits 11, followed by a known parameter. Check that endpoint Z processes the known parameter, and that its INIT ACK chunk reports the unrecognized parameter.

### RFC9260-PAR-20

**When a receiver gets an INIT or INIT ACK chunk, it sends an INIT ACK or COOKIE ECHO chunk respectively, in all four unrecognized-parameter cases.**

> "Please note that, when an INIT or INIT ACK chunk is received, in all
> four cases, an INIT ACK or COOKIE ECHO chunk is sent in response,
> respectively." — §3.2.1, `rfc9260.txt:1117-1119`

- Strength: description. Class: wire.
- Check idea: Send an INIT chunk with an unrecognized parameter of each of the four kinds. Check that endpoint Z always replies with an INIT ACK chunk. Repeat with an INIT ACK chunk and check for a COOKIE ECHO chunk.

### RFC9260-PAR-21

**In the 00 and 01 cases, the receiver cancels the processing of the parameters after the unknown one, but it does not undo processing already done.**

> "In the 00 or 01 case, the processing of the parameters
> after the unknown parameter is canceled, but no processing already
> done is rolled back." — §3.2.1, `rfc9260.txt:1119-1121`

- Strength: description. Class: internal.
- Check idea: Send an INIT chunk with a known parameter, then an unrecognized parameter with bits 00, then another known parameter. Check that the effect of the first parameter remains and that the last parameter has no effect.

### RFC9260-PAR-22

**Parameter types are unique across all chunks, and a type value is never reused with a different meaning in another chunk.**

> "Parameter types MUST be unique across all
> chunks.  For example, the parameter type '5' is used to represent an
> IPv4 address (see Section 3.3.2.1.1).  The value '5' then is reserved
> across all chunks to represent an IPv4 address and MUST NOT be reused
> with a different meaning in any other chunk." — §3.2.1, `rfc9260.txt:1125-1129`

- Strength: must. Class: encoding.
- Check idea: Collect the parameters of all chunks in captured traffic. Check that each type value always has the same meaning.

### RFC9260-PAR-23

**The receiver of an INIT chunk puts the unrecognized parameters to be reported into the INIT ACK chunk that it sends in response.**

> "If the receiver of an INIT chunk detects unrecognized parameters and
> has to report them according to Section 3.2.1, it MUST put the" — §3.2.2, `rfc9260.txt:1133-1134` and
> "parameter(s) in the INIT ACK chunk sent in
> response to the INIT chunk." — §3.2.2, `rfc9260.txt:1135-1136`

- Strength: must. Class: error-signal.
- Check idea: Send an INIT chunk with an unrecognized parameter with bits 01 or 11. Check that the INIT ACK chunk from endpoint Z holds an Unrecognized Parameter parameter with the unrecognized parameter.

### RFC9260-PAR-24

**If the receiver of an INIT chunk does not establish an association, it does not put an Unrecognized Parameters error cause into an ABORT chunk.**

> "Note that, if the receiver of the INIT
> chunk is not going to establish an association (e.g., due to lack of
> resources), an" — §3.2.2, `rfc9260.txt:1136-1138` and
> "error cause would not be
> included with any ABORT chunk being sent to the sender of the INIT
> chunk." — §3.2.2, `rfc9260.txt:1138-1140`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with an unrecognized parameter to an endpoint that cannot accept the association, for example for lack of resources. Check that the ABORT chunk has no Unrecognized Parameters error cause.

### RFC9260-PAR-25

**The receiver of another chunk, for example an INIT ACK chunk, bundles the ERROR chunk with the Unrecognized Parameters error cause into the response chunk.**

> "If the receiver of any other chunk (e.g., INIT ACK) detects
> unrecognized parameters and has to report them according to
> Section 3.2.1, it SHOULD bundle the ERROR chunk containing the" — §3.2.2, `rfc9260.txt:1142-1144` and
> "error cause with the chunk sent in response
> (e.g., COOKIE ECHO)." — §3.2.2, `rfc9260.txt:1145-1146`

- Strength: should. Class: wire.
- Check idea: Send an INIT ACK chunk with an unrecognized parameter with bits 01 or 11. Check that the COOKIE ECHO chunk of endpoint A and an ERROR chunk with the error cause are in one packet.

### RFC9260-PAR-26

**If the receiver of an INIT ACK chunk cannot bundle the ERROR chunk, it may send the ERROR chunk separately, but not before it has received the COOKIE ACK chunk.**

> "(e.g., COOKIE ECHO).  If the receiver of an INIT ACK chunk cannot
> bundle the COOKIE ECHO chunk with the ERROR chunk, the ERROR chunk
> MAY be sent separately but not before the COOKIE ACK chunk has been
> received." — §3.2.2, `rfc9260.txt:1146-1149`

- Strength: may. Class: wire.
- Check idea: Send an INIT ACK chunk with an unrecognized parameter, with a PMTU too small for the bundle. Check that endpoint A sends the ERROR chunk only after it receives the COOKIE ACK chunk.

### RFC9260-PAR-27

**A sender puts a COOKIE ECHO chunk first in every packet that carries it.**

> "Any time a COOKIE ECHO chunk is sent in a packet, it MUST be the
> first chunk." — §3.2.2, `rfc9260.txt:1151-1152`

- Strength: must. Class: wire.
- Check idea: Capture all packets with a COOKIE ECHO chunk, bundled and not bundled. Check that the COOKIE ECHO chunk is the first chunk of each packet.

## DATA: The DATA chunk

### RFC9260-DATA-1

**A sender uses the DATA chunk format of the RFC, with Chunk Type 0.**

> "3.3.1.  Payload Data (DATA) (0)" — §3.3.1, `rfc9260.txt:1158` and
> "The following format MUST be used for the DATA chunk:" — §3.3.1, `rfc9260.txt:1160`

- Strength: must. Class: encoding.
- Check idea: Capture a DATA chunk. Check that byte 0 is 0 and that the fields follow the format in the RFC.

### RFC9260-DATA-2

**The Res field is 4 bits wide, and a sender sets all its bits to 0.**

> "Res: 4 bits
> All set to 0 on transmit and ignored on receipt." — §3.3.1, `rfc9260.txt:1178-1179`

- Strength: description. Class: wire.
- Check idea: Capture DATA chunks. Check that the 4 reserved flag bits are 0.

### RFC9260-DATA-3

**A receiver ignores the Res bits of a DATA chunk.**

> "All set to 0 on transmit and ignored on receipt." — §3.3.1, `rfc9260.txt:1179`

- Strength: description. Class: end-to-end.
- Check idea: Send a DATA chunk with the Res bits set to 1. Check that endpoint Z handles the chunk as normal.

### RFC9260-DATA-4

**The I bit is 1 bit wide, and the sender may set it when it can benefit from a SACK chunk sent without delay.**

> "I bit: 1 bit
> The (I)mmediate bit MAY be set by the sender whenever the sender
> of a DATA chunk can benefit from the corresponding SACK chunk
> being sent back without delay.  See Section 4 of [RFC7053] for a
> discussion of the benefits." — §3.3.1, `rfc9260.txt:1181-1185`

- Strength: may. Class: wire.
- Check idea: Send a DATA chunk with the I bit set to 1 to a receiver that delays its SACK chunks. Check that the receiver sends a SACK chunk without delay.

### RFC9260-DATA-5

**The U bit is 1 bit wide. If the U bit is 1, the DATA chunk is unordered and has no Stream Sequence Number.**

> "The (U)nordered bit, if set to 1, indicates that this is an
> unordered DATA chunk, and there is no Stream Sequence Number
> assigned to this DATA chunk." — §3.3.1, `rfc9260.txt:1187-1190`

- Strength: description. Class: wire.
- Check idea: Send an unordered user message. Check that the DATA chunk has the U bit set to 1.

### RFC9260-DATA-6

**The receiver ignores the Stream Sequence Number field of a DATA chunk with the U bit set.**

> "Therefore, the receiver MUST ignore
> the Stream Sequence Number field." — §3.3.1, `rfc9260.txt:1190-1191`

- Strength: must. Class: end-to-end.
- Check idea: Send unordered DATA chunks with arbitrary Stream Sequence Numbers. Check that endpoint Z delivers them with no influence from these numbers.

### RFC9260-DATA-7

**After reassembly, the receiver dispatches unordered DATA chunks to the upper layer with no attempt to reorder.**

> "After reassembly (if necessary), unordered DATA chunks MUST be
> dispatched to the upper layer by the receiver without any attempt
> to reorder." — §3.3.1, `rfc9260.txt:1193-1195`

- Strength: must. Class: end-to-end.
- Check idea: Send two unordered messages so that the second arrives first. Check that endpoint Z delivers the second message first.

### RFC9260-DATA-8

**If an unordered user message is fragmented, the sender sets the U bit to 1 in every fragment.**

> "If an unordered user message is fragmented, each fragment of the
> message MUST have its U bit set to 1." — §3.3.1, `rfc9260.txt:1197-1198`

- Strength: must. Class: wire.
- Check idea: Send a large unordered message. Check that every DATA chunk of the message has the U bit set to 1.

### RFC9260-DATA-9

**The B bit is 1 bit wide. If it is set, the DATA chunk is the first fragment of a user message.**

> "B bit: 1 bit
> The (B)eginning fragment bit, if set, indicates the first fragment
> of a user message." — §3.3.1, `rfc9260.txt:1200-1202`

- Strength: description. Class: wire.
- Check idea: Send a fragmented message. Check that the first DATA chunk has the B bit set.

### RFC9260-DATA-10

**The E bit is 1 bit wide. If it is set, the DATA chunk is the last fragment of a user message.**

> "E bit: 1 bit
> The (E)nding fragment bit, if set, indicates the last fragment of
> a user message." — §3.3.1, `rfc9260.txt:1204-1206`

- Strength: description. Class: wire.
- Check idea: Send a fragmented message. Check that the last DATA chunk has the E bit set.

### RFC9260-DATA-11

**The Length field of a DATA chunk is 16 bits wide.**

> "Length: 16 bits (unsigned integer)" — §3.3.1, `rfc9260.txt:1208`

- Strength: description. Class: encoding.
- Check idea: Capture a DATA chunk. Check that bytes 2 and 3 are the Length.

### RFC9260-DATA-12

**The Length counts the chunk from the Type field to the end of the User Data, without padding. One byte of user data gives a Length of 17.**

> "This field indicates the length of the DATA chunk in bytes from
> the beginning of the type field to the end of the User Data field
> excluding any padding.  A DATA chunk with one byte of user data
> will have the Length field set to 17 (indicating 17 bytes)." — §3.3.1, `rfc9260.txt:1209-1212`

- Strength: description. Class: wire.
- Check idea: Send a message of 1 byte. Check that the Length of the DATA chunk is 17.

### RFC9260-DATA-13

**The Length of a DATA chunk is 16 plus the length L of the User Data, and L is greater than 0.**

> "A DATA chunk with a User Data field of length L will have the
> Length field set to (16 + L) (indicating 16 + L bytes) where L
> MUST be greater than 0." — §3.3.1, `rfc9260.txt:1214-1216`

- Strength: must. Class: wire.
- Check idea: Send messages of different sizes. Check that the Length is 16 plus the user data size, and that no DATA chunk has empty User Data.

### RFC9260-DATA-14

**The TSN field is 32 bits wide and holds the TSN of the DATA chunk, from 0 to 4294967295.**

> "TSN: 32 bits (unsigned integer)
> This value represents the TSN for this DATA chunk.  The valid
> range of TSN is from 0 to 4294967295 (2^32 - 1).  TSN wraps back" — §3.3.1, `rfc9260.txt:1218-1220`

- Strength: description. Class: encoding.
- Check idea: Capture DATA chunks. Check that bytes 4 to 7 hold the TSN.

### RFC9260-DATA-15

**The TSN wraps back to 0 after 4294967295.**

> "range of TSN is from 0 to 4294967295 (2^32 - 1).  TSN wraps back
> to 0 after reaching 4294967295." — §3.3.1, `rfc9260.txt:1220-1221`

- Strength: description. Class: wire.
- Check idea: Start an association with an Initial TSN near 4294967295 and send several chunks. Check that the TSN after 4294967295 is 0.

### RFC9260-DATA-16

**The Stream Identifier S field is 16 bits wide and identifies the stream of the user data.**

> "Stream Identifier S: 16 bits (unsigned integer)
> Identifies the stream to which the following user data belongs." — §3.3.1, `rfc9260.txt:1223-1224`

- Strength: description. Class: wire.
- Check idea: Send messages on different streams. Check that bytes 8 and 9 of each DATA chunk hold the stream number.

### RFC9260-DATA-17

**The Stream Sequence Number n field is 16 bits wide, holds the number of the user data within the stream, and ranges from 0 to 65535.**

> "Stream Sequence Number n: 16 bits (unsigned integer)
> This value represents the Stream Sequence Number of the following
> user data within the stream S.  Valid range is 0 to 65535." — §3.3.1, `rfc9260.txt:1226-1228`

- Strength: description. Class: wire.
- Check idea: Send several ordered messages on one stream. Check that bytes 10 and 11 hold increasing numbers.

### RFC9260-DATA-18

**When SCTP fragments a user message, the sender carries the same Stream Sequence Number in every fragment.**

> "When a user message is fragmented by SCTP for transport, the same
> Stream Sequence Number MUST be carried in each of the fragments of
> the message." — §3.3.1, `rfc9260.txt:1230-1232`

- Strength: must. Class: wire.
- Check idea: Send a large ordered message. Check that all DATA chunks of the message have the same Stream Sequence Number.

### RFC9260-DATA-19

**The Payload Protocol Identifier field is 32 bits wide and carries the identifier that the upper layer gave to SCTP, which SCTP sends to its peer.**

> "Payload Protocol Identifier: 32 bits (unsigned integer)
> This value represents an application (or upper layer) specified
> protocol identifier.  This value is passed to SCTP by its upper
> layer and sent to its peer.  This identifier is not used by SCTP" — §3.3.1, `rfc9260.txt:1234-1237`

- Strength: description. Class: wire.
- Check idea: Send a message with a chosen Payload Protocol Identifier. Check that the DATA chunk carries the value and that endpoint Z hands it to its upper layer.

### RFC9260-DATA-20

**SCTP does not use the Payload Protocol Identifier itself.**

> "This identifier is not used by SCTP
> but can be used by certain network entities, as well as by the
> peer application," — §3.3.1, `rfc9260.txt:1237-1239`

- Strength: description. Class: end-to-end.
- Check idea: Send messages with different Payload Protocol Identifiers. Check that the handling of the messages by SCTP does not depend on the value.

### RFC9260-DATA-21

**The sender includes the Payload Protocol Identifier in every fragment of a user message.**

> "carried in this DATA chunk.  This field MUST be sent even in
> fragmented DATA chunks (to make sure it is available for agents in
> the middle of the network).  Note that this field is not touched" — §3.3.1, `rfc9260.txt:1240-1242`

- Strength: must. Class: wire.
- Check idea: Send a large message with a chosen Payload Protocol Identifier. Check that every DATA chunk of the message carries it.

### RFC9260-DATA-22

**SCTP does not change the Payload Protocol Identifier, and the upper layer does the byte-order conversion.**

> "the middle of the network).  Note that this field is not touched
> by an SCTP implementation; the upper layer is responsible for the
> host to network byte order conversion of this field." — §3.3.1, `rfc9260.txt:1242-1244`

- Strength: description. Class: end-to-end.
- Check idea: Send a message with a chosen Payload Protocol Identifier. Check that the delivered value at endpoint Z is the same value, with no conversion.

### RFC9260-DATA-23

**The Payload Protocol Identifier 0 means that the upper layer gave no identifier.**

> "The value 0 indicates that no application identifier is specified
> by the upper layer for this payload data." — §3.3.1, `rfc9260.txt:1246-1247`

- Strength: description. Class: wire.
- Check idea: Send a message with no Payload Protocol Identifier. Check that the DATA chunk carries 0.

### RFC9260-DATA-24

**The User Data field has variable length and holds the payload user data.**

> "User Data: variable length
>    This is the payload user data." — §3.3.1, `rfc9260.txt:1249-1250`

- Strength: description. Class: wire.
- Check idea: Send a message with known content. Check that the User Data field of the DATA chunk equals the content.

### RFC9260-DATA-25

**The sender pads the end of the User Data to a 4-byte boundary with all-zero bytes.**

> "This is the payload user data.  The implementation MUST pad the
> end of the data to a 4-byte boundary with all zero bytes.  Any" — §3.3.1, `rfc9260.txt:1250-1251`

- Strength: must. Class: wire.
- Check idea: Send a message of 5 bytes. Check that the chunk has 3 padding bytes with value 0.

### RFC9260-DATA-26

**The sender does not include the padding of the User Data in the Length field.**

> "padding MUST NOT be included in the Length field.  A sender MUST" — §3.3.1, `rfc9260.txt:1252`

- Strength: must not. Class: wire.
- Check idea: Send a message of 5 bytes. Check that the Length is 21 and not 24.

### RFC9260-DATA-27

**A sender never adds more than 3 bytes of padding to the User Data.**

> "A sender MUST
> never add more than 3 bytes of padding." — §3.3.1, `rfc9260.txt:1252-1253`

- Strength: must. Class: wire.
- Check idea: Send messages of all sizes modulo 4. Check that no DATA chunk has more than 3 padding bytes.

### RFC9260-DATA-28

**A sender sets both the B and E bits to 1 in a DATA chunk of an unfragmented user message.**

> "An unfragmented user message MUST have both the B and E bits set to
> 1." — §3.3.1, `rfc9260.txt:1255-1256`

- Strength: must. Class: wire.
- Check idea: Send a message that fits in one chunk. Check that the DATA chunk has the B and E bits set to 1.

### RFC9260-DATA-29

**A DATA chunk with B set to 0 and E set to 0 is a middle fragment of a multi-fragment user message.**

> "Setting both B and E bits to 0 indicates a middle fragment of a
> multi-fragment user message" — §3.3.1, `rfc9260.txt:1256-1257`

- Strength: description. Class: wire.
- Check idea: Send a message that needs three fragments. Check that the second DATA chunk has the B and E bits set to 0.

### RFC9260-DATA-30

**A DATA chunk with B set to 1 and E set to 0 is the first piece of a fragmented user message.**

> "| 1 | 0 |  First piece of a fragmented user message |" — §3.3.1, `rfc9260.txt:1262`

- Strength: description. Class: wire.
- Check idea: Send a message that needs three fragments. Check that the first DATA chunk has B set to 1 and E set to 0.

### RFC9260-DATA-31

**A DATA chunk with B set to 0 and E set to 1 is the last piece of a fragmented user message.**

> "| 0 | 1 |  Last piece of a fragmented user message  |" — §3.3.1, `rfc9260.txt:1266`

- Strength: description. Class: wire.
- Check idea: Send a message that needs three fragments. Check that the last DATA chunk has B set to 0 and E set to 1.

### RFC9260-DATA-32

**The receiver uses the TSNs to reassemble a fragmented user message.**

> "When a user message is fragmented into multiple chunks, the TSNs are
> used by the receiver to reassemble the message.  This means that the" — §3.3.1, `rfc9260.txt:1273-1274`

- Strength: description. Class: end-to-end.
- Check idea: Deliver the fragments of a message with a gap in the TSNs. Check that endpoint Z delivers the message only after all fragments arrive.

### RFC9260-DATA-33

**The TSNs of the fragments of one user message are strictly sequential.**

> "This means that the
> TSNs for each fragment of a fragmented user message MUST be strictly
> sequential." — §3.3.1, `rfc9260.txt:1274-1276`

- Strength: must. Class: wire.
- Check idea: Send a large message. Check that the TSNs of its DATA chunks increase by 1 with no gap.

### RFC9260-DATA-34

**The TSNs of the DATA chunks that a sender sends are strictly sequential.**

> "The TSNs of DATA chunks sent SHOULD be strictly sequential." — §3.3.1, `rfc9260.txt:1278`

- Strength: should. Class: wire.
- Check idea: Send several messages. Check that the TSNs of all DATA chunks, in the order of first transmission, increase by 1.

## INIT: The INIT chunk and its parameters

### RFC9260-INIT-1

**The INIT chunk has Chunk Type 1.**

> "3.3.2.  Initiation (INIT) (1)" — §3.3.2, `rfc9260.txt:1283`

- Strength: description. Class: encoding.
- Check idea: Start an association. Check that byte 0 of the first chunk of endpoint A is 1.

### RFC9260-INIT-2

**A sender includes each parameter only once in an INIT chunk, unless the text says otherwise.**

> "The following parameters are specified for the INIT chunk.  Unless
> otherwise noted, each parameter MUST only be included once in the
> INIT chunk." — §3.3.2, `rfc9260.txt:1306-1308`

- Strength: must. Class: wire.
- Check idea: Capture the INIT chunk of endpoint A. Check that no parameter type appears twice, except the IP address parameters.

### RFC9260-INIT-3

**The five fixed-length fields of the INIT chunk (Initiate Tag, a_rwnd, Number of Outbound Streams, Number of Inbound Streams, Initial TSN) are mandatory.**

> "| Initiate Tag                      | Mandatory |
> +-----------------------------------+-----------+
> | Advertised Receiver Window Credit | Mandatory |
> +-----------------------------------+-----------+
> | Number of Outbound Streams        | Mandatory |
> +-----------------------------------+-----------+
> | Number of Inbound Streams         | Mandatory |
> +-----------------------------------+-----------+
> | Initial TSN                       | Mandatory |" — §3.3.2, `rfc9260.txt:1313-1321`

- Strength: description. Class: wire.
- Check idea: Capture the INIT chunk of endpoint A. Check that it holds all five fields in that order.

### RFC9260-INIT-4

**An INIT chunk can hold several IPv4 and IPv6 address parameters in any combination.**

> "Note 1: The INIT chunks can contain multiple addresses that can be
> IPv4 and/or IPv6 in any combination." — §3.3.2, `rfc9260.txt:1344-1345`

- Strength: description. Class: wire.
- Check idea: Start an association from a multi-homed endpoint A with IPv4 and IPv6 addresses. Check that the INIT chunk holds the address parameters of all addresses.

### RFC9260-INIT-5

**The Reserved for ECN Capable parameter has the type value 32768 (0x8000) and is reserved for future ECN use.**

> "| Reserved for ECN Capable (Note 2) | Optional   | 32768 (0x8000) |" — §3.3.2, `rfc9260.txt:1335` and
> "Note 2: The ECN Capable field is reserved for future use of Explicit
> Congestion Notification." — §3.3.2, `rfc9260.txt:1347-1348`

- Strength: description. Class: encoding.
- Check idea: Capture INIT chunks. Check that no INIT chunk holds a parameter of type 0x8000.

### RFC9260-INIT-6

**A sender never puts a Host Name Address parameter in an INIT chunk.**

> "An INIT chunk MUST NOT contain the Host Name Address
>    parameter." — §3.3.2, `rfc9260.txt:1350-1351`

- Strength: must not. Class: wire.
- Check idea: Capture the INIT chunk of endpoint A. Check that it holds no parameter of type 11.

### RFC9260-INIT-7

**The receiver of an INIT chunk with a Host Name Address parameter sends an ABORT chunk.**

> "The receiver of an INIT chunk containing a Host Name
> Address parameter MUST send an ABORT chunk" — §3.3.2, `rfc9260.txt:1351-1352`

- Strength: must. Class: wire.
- Check idea: Send an INIT chunk with a Host Name Address parameter. Check that endpoint Z replies with an ABORT chunk.

### RFC9260-INIT-8

**The receiver of an INIT chunk with a Host Name Address parameter may include an Unresolvable Address error cause in the ABORT chunk.**

> "and MAY include an" — §3.3.2, `rfc9260.txt:1352`

- Strength: may. Class: error-signal.
- Check idea: Send an INIT chunk with a Host Name Address parameter. Check whether the ABORT chunk holds an Unresolvable Address error cause.

### RFC9260-INIT-9

**A Supported Address Types parameter lists all address types that the sender supports; without it, the sender supports any address type.**

> "Note 4: This parameter, when present, specifies all the address types
> the sending endpoint can support.  The absence of this parameter
> indicates that the sending endpoint can support any address type." — §3.3.2, `rfc9260.txt:1355-1357`

- Strength: description. Class: wire.
- Check idea: Capture INIT chunks with and without the parameter. Check that the list matches the address types of the sender.

### RFC9260-INIT-10

**If an INIT chunk has all its mandatory parameters, the receiver processes it and sends an INIT ACK chunk.**

> "If an INIT chunk is received with all mandatory parameters that are
> specified for the INIT chunk, then the receiver SHOULD process the
> INIT chunk and send back an INIT ACK.  The receiver of the INIT chunk" — §3.3.2, `rfc9260.txt:1359-1361`

- Strength: should. Class: wire.
- Check idea: Send a valid INIT chunk to endpoint Z. Check that endpoint Z sends an INIT ACK chunk.

### RFC9260-INIT-11

**The receiver of an INIT chunk may bundle an ERROR chunk with the COOKIE ACK chunk later.**

> "MAY bundle an ERROR chunk with the COOKIE ACK chunk later.  However," — §3.3.2, `rfc9260.txt:1362`

- Strength: may. Class: wire.
- Check idea: Send an INIT chunk with an error condition to endpoint Z and complete the association. Check whether the ERROR chunk is bundled with the COOKIE ACK chunk.

### RFC9260-INIT-12

**A restrictive receiver may send an ABORT chunk in response to an INIT chunk.**

> "restrictive implementations MAY send back an ABORT chunk in response
> to the INIT chunk." — §3.3.2, `rfc9260.txt:1363-1364`

- Strength: may. Class: wire.
- Check idea: Send an INIT chunk to an endpoint that is restrictive. Check whether the reply is an ABORT chunk instead of an INIT ACK chunk.

### RFC9260-INIT-13

**The sender sets all bits of the Chunk Flags of an INIT chunk to 0, and the receiver ignores them.**

> "The Chunk Flags field in INIT chunks is reserved, and all bits in it
> SHOULD be set to 0 by the sender and ignored by the receiver." — §3.3.2, `rfc9260.txt:1366-1367`

- Strength: should. Class: wire.
- Check idea: Capture the INIT chunk of endpoint A and check that the flags are 0. Send an INIT chunk with non-zero flags and check that endpoint Z handles it as normal.

### RFC9260-INIT-14

**The Initiate Tag field is 32 bits wide.**

> "Initiate Tag: 32 bits (unsigned integer)" — §3.3.2, `rfc9260.txt:1369`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk. Check that bytes 4 to 7 hold the Initiate Tag.

### RFC9260-INIT-15

**The receiver of an INIT chunk records the Initiate Tag and uses it as the Verification Tag of every packet that it sends in the association.**

> "The receiver of the INIT chunk (the responding end) records the
> value of the Initiate Tag parameter.  This value MUST be placed
> into the Verification Tag field of every SCTP packet that the
> receiver of the INIT chunk transmits within this association." — §3.3.2, `rfc9260.txt:1370-1373`

- Strength: must. Class: wire.
- Check idea: Complete an association. Check that every packet from endpoint Z carries the Initiate Tag of the INIT chunk of endpoint A.

### RFC9260-INIT-16

**The Initiate Tag has any value except 0.**

> "The Initiate Tag is allowed to have any value except 0.  See" — §3.3.2, `rfc9260.txt:1375`

- Strength: description. Class: wire.
- Check idea: Start many associations. Check that the Initiate Tag in each INIT chunk and INIT ACK chunk is not 0.

### RFC9260-INIT-17

**The receiver discards a packet with an INIT chunk that has an Initiate Tag of 0, with no reply.**

> "If the value of the Initiate Tag in a received INIT chunk is found
> to be 0, the receiver MUST silently discard the packet." — §3.3.2, `rfc9260.txt:1378-1379`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT chunk with an Initiate Tag of 0. Check that endpoint Z sends no packet and creates no association.

### RFC9260-INIT-18

**The Advertised Receiver Window Credit (a_rwnd) field is 32 bits wide.**

> "Advertised Receiver Window Credit (a_rwnd): 32 bits (unsigned
> integer)" — §3.3.2, `rfc9260.txt:1381-1382`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk. Check that bytes 8 to 11 hold the a_rwnd.

### RFC9260-INIT-19

**The a_rwnd is the buffer space in bytes that the sender of the INIT chunk reserved for the association.**

> "This value represents the dedicated buffer space, in number of
> bytes, the sender of the INIT chunk has reserved in association
> with this window." — §3.3.2, `rfc9260.txt:1383-1385`

- Strength: description. Class: wire.
- Check idea: Open an association with a known receive buffer size. Check that the a_rwnd in the INIT chunk equals that size.

### RFC9260-INIT-20

**A sender never puts an a_rwnd smaller than 1500 in an INIT chunk.**

> "The Advertised Receiver Window Credit MUST NOT be smaller than
> 1500." — §3.3.2, `rfc9260.txt:1387-1388`

- Strength: must not. Class: wire.
- Check idea: Capture the INIT chunks of endpoint A with different buffer settings. Check that the a_rwnd is at least 1500.

### RFC9260-INIT-21

**The receiver of an INIT chunk with an a_rwnd smaller than 1500 discards the packet.**

> "A receiver of an INIT chunk with the a_rwnd value set to a value
> smaller than 1500 MUST discard the packet," — §3.3.2, `rfc9260.txt:1390-1391`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT chunk with an a_rwnd of 1499. Check that endpoint Z creates no association and no INIT ACK chunk.

### RFC9260-INIT-22

**The receiver of an INIT chunk with an a_rwnd smaller than 1500 sends a packet with an ABORT chunk, with the Initiate Tag as the Verification Tag.**

> "SHOULD send a packet in
> response containing an ABORT chunk and using the Initiate Tag as
> the Verification Tag," — §3.3.2, `rfc9260.txt:1391-1393`

- Strength: should. Class: wire.
- Check idea: Send an INIT chunk with an a_rwnd of 1499. Check that endpoint Z replies with an ABORT chunk whose Verification Tag equals the Initiate Tag of the INIT chunk.

### RFC9260-INIT-23

**The receiver of an INIT chunk with an a_rwnd smaller than 1500 does not change the state of any existing association.**

> "and MUST NOT change the state of any existing association." — §3.3.2, `rfc9260.txt:1393-1394`

- Strength: must not. Class: internal.
- Check idea: Set up an association between endpoint A and endpoint Z. Send an INIT chunk with an a_rwnd of 1499 from the same addresses. Check that the existing association continues unchanged.

### RFC9260-INIT-24

**During the life of the association, the sender does not reduce the dedicated buffer space.**

> "During the life of the association, this buffer space SHOULD NOT
> be reduced (i.e., dedicated buffers ought not to be taken away
> from this association);" — §3.3.2, `rfc9260.txt:1396-1398`

- Strength: should not. Class: internal.
- Check idea: Run an association for a long time. Check that the receiver never takes away buffer space, so the maximum a_rwnd that it sends stays the same.

### RFC9260-INIT-25

**An endpoint may change the a_rwnd value that it sends in SACK chunks.**

> "however, an endpoint MAY change the value
> of a_rwnd it sends in SACK chunks." — §3.3.2, `rfc9260.txt:1398-1399`

- Strength: may. Class: wire.
- Check idea: Fill the receive buffer of endpoint Z. Check that the a_rwnd in its SACK chunks differs from the a_rwnd in its INIT or INIT ACK chunk.

### RFC9260-INIT-26

**The Number of Outbound Streams (OS) field is 16 bits wide and holds the number of outbound streams that the sender wishes to create.**

> "Number of Outbound Streams (OS): 16 bits (unsigned integer)
> Defines the number of outbound streams the sender of this INIT
> chunk wishes to create in this association.  The value of 0 MUST" — §3.3.2, `rfc9260.txt:1401-1403`

- Strength: description. Class: wire.
- Check idea: Open an association with a known number of outbound streams. Check that bytes 12 and 13 of the INIT chunk hold that number.

### RFC9260-INIT-27

**A sender never uses the OS value 0.**

> "The value of 0 MUST
> NOT be used." — §3.3.2, `rfc9260.txt:1403-1404`

- Strength: must not. Class: wire.
- Check idea: Capture the INIT chunks of endpoint A. Check that the OS value is greater than 0.

### RFC9260-INIT-28

**The receiver of an INIT chunk with OS 0 discards the packet.**

> "A receiver of an INIT chunk with the OS value set to 0 MUST
> discard the packet," — §3.3.2, `rfc9260.txt:1406-1407`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT chunk with OS 0. Check that endpoint Z creates no association and no INIT ACK chunk.

### RFC9260-INIT-29

**The receiver of an INIT chunk with OS 0 sends a packet with an ABORT chunk, with the Initiate Tag as the Verification Tag.**

> "SHOULD send a packet in response containing an
> ABORT chunk and using the Initiate Tag as the Verification Tag," — §3.3.2, `rfc9260.txt:1407-1408`

- Strength: should. Class: wire.
- Check idea: Send an INIT chunk with OS 0. Check that endpoint Z replies with an ABORT chunk whose Verification Tag equals the Initiate Tag.

### RFC9260-INIT-30

**The receiver of an INIT chunk with OS 0 does not change the state of any existing association.**

> "and MUST NOT change the state of any existing association." — §3.3.2, `rfc9260.txt:1409`

- Strength: must not. Class: internal.
- Check idea: Set up an association. Send an INIT chunk with OS 0 from the same addresses. Check that the existing association continues unchanged.

### RFC9260-INIT-31

**The Number of Inbound Streams (MIS) field is 16 bits wide and holds the maximum number of streams that the sender allows the peer to create.**

> "Number of Inbound Streams (MIS): 16 bits (unsigned integer)
> Defines the maximum number of streams the sender of this INIT
> chunk allows the peer end to create in this association.  The" — §3.3.2, `rfc9260.txt:1411-1413`

- Strength: description. Class: wire.
- Check idea: Open an association with a known limit of inbound streams. Check that bytes 14 and 15 of the INIT chunk hold that limit.

### RFC9260-INIT-32

**A sender never uses the MIS value 0.**

> "The
> value 0 MUST NOT be used." — §3.3.2, `rfc9260.txt:1413-1414`

- Strength: must not. Class: wire.
- Check idea: Capture the INIT chunks of endpoint A. Check that the MIS value is greater than 0.

### RFC9260-INIT-33

**The two endpoints use the smaller of the requested and the offered number of streams, with no negotiation.**

> "Note: There is no negotiation of the actual number of streams;
> instead, the two endpoints will use the min(requested, offered)." — §3.3.2, `rfc9260.txt:1416-1417`

- Strength: description. Class: internal.
- Check idea: Let endpoint A request 10 outbound streams and endpoint Z allow 5 inbound streams. Check that endpoint A can use only streams 0 to 4.

### RFC9260-INIT-34

**The receiver of an INIT chunk with MIS 0 discards the packet.**

> "A receiver of an INIT chunk with the MIS value set to 0 MUST
> discard the packet," — §3.3.2, `rfc9260.txt:1420-1421`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT chunk with MIS 0. Check that endpoint Z creates no association and no INIT ACK chunk.

### RFC9260-INIT-35

**The receiver of an INIT chunk with MIS 0 sends a packet with an ABORT chunk, with the Initiate Tag as the Verification Tag.**

> "SHOULD send a packet in response containing an
> ABORT chunk and using the Initiate Tag as the Verification Tag," — §3.3.2, `rfc9260.txt:1421-1422`

- Strength: should. Class: wire.
- Check idea: Send an INIT chunk with MIS 0. Check that endpoint Z replies with an ABORT chunk whose Verification Tag equals the Initiate Tag.

### RFC9260-INIT-36

**The receiver of an INIT chunk with MIS 0 does not change the state of any existing association.**

> "and MUST NOT change the state of any existing association." — §3.3.2, `rfc9260.txt:1423`

- Strength: must not. Class: internal.
- Check idea: Set up an association. Send an INIT chunk with MIS 0 from the same addresses. Check that the existing association continues unchanged.

### RFC9260-INIT-37

**The Initial TSN (I-TSN) field is 32 bits wide and holds the first TSN that the sender of the INIT chunk uses.**

> "Initial TSN (I-TSN): 32 bits (unsigned integer)
> Defines the TSN that the sender of the INIT chunk will use
> initially.  The valid range is from 0 to 4294967295 and the" — §3.3.2, `rfc9260.txt:1425-1427`

- Strength: description. Class: wire.
- Check idea: Capture the INIT chunk and the first DATA chunk of endpoint A. Check that the TSN of the first DATA chunk equals the Initial TSN.

### RFC9260-INIT-38

**The sender sets the Initial TSN to a random value between 0 and 4294967295.**

> "the
> Initial TSN SHOULD be set to a random value in that range." — §3.3.2, `rfc9260.txt:1427-1428`

- Strength: should. Class: wire.
- Check idea: Start many associations. Check that the Initial TSN values are spread over the range and do not repeat in a pattern.

### RFC9260-INIT-39

**A sender places all Type-Length-Value fields of an INIT chunk after its fixed-length fields.**

> "The following parameters follow the Type-Length-Value format as
> defined in Section 3.2.1.  Any Type-Length-Value fields MUST be
> placed after the fixed-length fields." — §3.3.2.1, `rfc9260.txt:1434-1437`

- Strength: must. Class: encoding.
- Check idea: Capture the INIT chunk of endpoint A. Check that all parameters start after byte 20 of the chunk.

### RFC9260-INIT-40

**The IPv4 Address parameter has Type 5 and Length 8.**

> "3.3.2.1.1.  IPv4 Address (5)" — §3.3.2.1.1, `rfc9260.txt:1439` and
> "|           Type = 5            |          Length = 8           |" — §3.3.2.1.1, `rfc9260.txt:1444`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk from an IPv4 endpoint. Check that the parameter has type 5 and length 8.

### RFC9260-INIT-41

**The IPv4 Address field is 32 bits wide, binary encoded, and holds an IPv4 address of the sending endpoint.**

> "IPv4 Address: 32 bits (unsigned integer)
> Contains an IPv4 address of the sending endpoint.  It is binary
> encoded." — §3.3.2.1.1, `rfc9260.txt:1449-1451`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk from endpoint A with a known IPv4 address. Check that the field holds that address in binary form.

### RFC9260-INIT-42

**The IPv6 Address parameter has Type 6 and Length 20.**

> "3.3.2.1.2.  IPv6 Address (6)" — §3.3.2.1.2, `rfc9260.txt:1453` and
> "|           Type = 6            |          Length = 20          |" — §3.3.2.1.2, `rfc9260.txt:1458`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk from an IPv6 endpoint. Check that the parameter has type 6 and length 20.

### RFC9260-INIT-43

**The IPv6 Address field is 128 bits wide, binary encoded, and holds an IPv6 address of the sending endpoint.**

> "IPv6 Address: 128 bits (unsigned integer)
> Contains an IPv6 [RFC8200] address of the sending endpoint.  It is
> binary encoded." — §3.3.2.1.2, `rfc9260.txt:1466-1468`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk from endpoint A with a known IPv6 address. Check that the field holds that address in binary form.

### RFC9260-INIT-44

**A sender never uses an IPv4-mapped IPv6 address in an IPv6 Address parameter.**

> "A sender MUST NOT use an IPv4-mapped IPv6 address [RFC4291] but" — §3.3.2.1.2, `rfc9260.txt:1470`

- Strength: must not. Class: wire.
- Check idea: Start an association on an IPv4 address from a dual-stack endpoint. Check that the INIT chunk holds no IPv6 Address parameter with an IPv4-mapped address.

### RFC9260-INIT-45

**A sender uses an IPv4 Address parameter for an IPv4 address.**

> "but
> SHOULD instead use an IPv4 Address parameter for an IPv4 address." — §3.3.2.1.2, `rfc9260.txt:1470-1471`

- Strength: should. Class: wire.
- Check idea: Start an association on an IPv4 address from a dual-stack endpoint. Check that the INIT chunk holds an IPv4 Address parameter for it.

### RFC9260-INIT-46

**An address in an IP Address parameter can be the source address of datagrams from the sender of the INIT chunk, and the destination address of datagrams from its receiver, in the association.**

> "Combined with the Source Port Number in the SCTP common header, the
> value passed in an IPv4 or IPv6 Address parameter indicates a
> transport address the sender of the INIT chunk will support for the
> association being initiated.  That is, during the life time of this
> association, this IP address can appear in the source address field
> of an IP datagram sent from the sender of the INIT chunk and can be
> used as a destination address of an IP datagram sent from the
> receiver of the INIT chunk." — §3.3.2.1.2, `rfc9260.txt:1473-1480`

- Strength: description. Class: end-to-end.
- Check idea: Send an INIT chunk with two address parameters. Check that endpoint Z can send datagrams to both addresses and accepts datagrams from both as source addresses.

### RFC9260-INIT-47

**An INIT chunk can hold more than one IP Address parameter, of the same or of different address types, when the sender is multi-homed.**

> "More than one IP Address parameter can be included in an INIT chunk
> when the sender of the INIT chunk is multi-homed.  Moreover, a multi-
> homed endpoint might have access to different types of network; thus,
> more than one address type can be present in one INIT chunk, i.e.,
> IPv4 and IPv6 addresses are allowed in the same INIT chunk." — §3.3.2.1.2, `rfc9260.txt:1482-1486`

- Strength: description. Class: wire.
- Check idea: Start an association from a multi-homed endpoint A. Check that the INIT chunk holds one address parameter for each address.

### RFC9260-INIT-48

**If the INIT chunk has at least one IP Address parameter, the receiver can use the source address of the datagram and the listed addresses as destinations.**

> "If the INIT chunk contains at least one IP Address parameter, then
> the source address of the IP datagram containing the INIT chunk and
> any additional address(es) provided within the INIT can be used as
> destinations by the endpoint receiving the INIT chunk.  If the INIT" — §3.3.2.1.2, `rfc9260.txt:1488-1491`

- Strength: description. Class: end-to-end.
- Check idea: Send an INIT chunk with one address parameter. Check that endpoint Z can send to the source address and to the listed address.

### RFC9260-INIT-49

**If the INIT chunk has no IP Address parameter, the receiver uses the source address of the datagram as its only destination address.**

> "If the INIT
> chunk does not contain any IP Address parameters, the endpoint
> receiving the INIT chunk MUST use the source address associated with
> the received IP datagram as its sole destination address for the
> association." — §3.3.2.1.2, `rfc9260.txt:1491-1495`

- Strength: must. Class: wire.
- Check idea: Send an INIT chunk with no address parameter. Check that all packets from endpoint Z go to the source address of the INIT datagram.

### RFC9260-INIT-50

**The Cookie Preservative parameter has Type 9.**

> "3.3.2.1.3.  Cookie Preservative (9)" — §3.3.2.1.3, `rfc9260.txt:1501`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk with a Cookie Preservative parameter. Check that its type is 9.

### RFC9260-INIT-51

**The sender of an INIT chunk uses the Cookie Preservative parameter to suggest a longer life span for the State Cookie.**

> "The sender of the INIT chunk uses this parameter to suggest to the
> receiver of the INIT chunk a longer life span for the State Cookie." — §3.3.2.1.3, `rfc9260.txt:1503-1504`

- Strength: description. Class: wire.
- Check idea: Retry an association after a stale cookie error. Check that the INIT chunk of endpoint A holds the Cookie Preservative parameter.

### RFC9260-INIT-52

**The Cookie Preservative parameter has Length 8.**

> "|           Type = 9            |          Length = 8           |" — §3.3.2.1.3, `rfc9260.txt:1509`

- Strength: description. Class: encoding.
- Check idea: Capture the parameter. Check that its length is 8.

### RFC9260-INIT-53

**The Suggested Cookie Life-Span Increment field is 32 bits wide and holds a number of milliseconds to add to the default cookie life span.**

> "Suggested Cookie Life-Span Increment: 32 bits (unsigned integer)
> This parameter indicates to the receiver how much increment in
> milliseconds the sender wishes the receiver to add to its default
> cookie life span." — §3.3.2.1.3, `rfc9260.txt:1514-1517`

- Strength: description. Class: encoding.
- Check idea: Capture the parameter. Check that bytes 4 to 7 hold the increment in milliseconds.

### RFC9260-INIT-54

**The sender may add the Cookie Preservative parameter to an INIT chunk when it retries after a failure from a stale cookie.**

> "This optional parameter MAY be added to the INIT chunk by the
> sender when it reattempts establishing an association with a peer
> to which its previous attempt of establishing the association
> failed due to a stale cookie operation error.  The receiver MAY" — §3.3.2.1.3, `rfc9260.txt:1519-1522`

- Strength: may. Class: wire.
- Check idea: Let the first attempt fail with a Stale Cookie error. Check whether the next INIT chunk holds a Cookie Preservative parameter.

### RFC9260-INIT-55

**The receiver may ignore the suggested increase of the cookie life span.**

> "failed due to a stale cookie operation error.  The receiver MAY
> choose to ignore the suggested cookie life span increase for its
> own security reasons." — §3.3.2.1.3, `rfc9260.txt:1522-1524`

- Strength: may. Class: internal.
- Check idea: Send an INIT chunk with a large increment. Wait longer than the default life span and send the COOKIE ECHO chunk. Check whether the cookie is still valid or not.

### RFC9260-INIT-56

**The Host Name Address parameter has Type 11.**

> "3.3.2.1.4.  Host Name Address (11)" — §3.3.2.1.4, `rfc9260.txt:1526`

- Strength: description. Class: encoding.
- Check idea: Send an INIT chunk with a parameter of type 11 (see the entries on its use).

### RFC9260-INIT-57

**The sender of an INIT or INIT ACK chunk never includes a Host Name Address parameter.**

> "The sender of an INIT chunk or INIT ACK chunk MUST NOT include this
> parameter.  The usage of the Host Name Address parameter is" — §3.3.2.1.4, `rfc9260.txt:1528-1529`

- Strength: must not. Class: wire.
- Check idea: Capture the INIT and INIT ACK chunks of an association. Check that none of them holds a parameter of type 11.

### RFC9260-INIT-58

**The receiver of an INIT or INIT ACK chunk with a Host Name Address parameter sends an ABORT chunk.**

> "The receiver of an INIT chunk or an INIT ACK containing
> a Host Name Address parameter MUST send an ABORT chunk" — §3.3.2.1.4, `rfc9260.txt:1530-1531`

- Strength: must. Class: wire.
- Check idea: Send an INIT chunk, and then an INIT ACK chunk, each with a Host Name Address parameter. Check that the receiver replies with an ABORT chunk each time.

### RFC9260-INIT-59

**The receiver of such a chunk may include an Unresolvable Address error cause in the ABORT chunk.**

> "and MAY
> include" — §3.3.2.1.4, `rfc9260.txt:1531-1532`

- Strength: may. Class: error-signal.
- Check idea: Send an INIT chunk with a Host Name Address parameter. Check whether the ABORT chunk holds an Unresolvable Address error cause.

### RFC9260-INIT-60

**The Host Name field is variable in length and holds a host name in host name syntax.**

> "Host Name: variable length
> This field contains a host name in "host name syntax" per" — §3.3.2.1.4, `rfc9260.txt:1543-1544`

- Strength: description. Class: encoding.
- Check idea: Capture a Host Name Address parameter. Check that the value is a host name string.

### RFC9260-INIT-61

**The sender includes at least one null terminator in the Host Name string and counts it in the length.**

> "At least one null terminator is included in the Host Name string
> and MUST be included in the length." — §3.3.2.1.4, `rfc9260.txt:1548-1549`

- Strength: must. Class: encoding.
- Check idea: Capture a Host Name Address parameter. Check that the string ends with a null byte and that the Length counts it.

### RFC9260-INIT-62

**The Supported Address Types parameter has Type 12.**

> "3.3.2.1.5.  Supported Address Types (12)" — §3.3.2.1.5, `rfc9260.txt:1551`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT chunk with this parameter. Check that its type is 12.

### RFC9260-INIT-63

**The sender of the INIT chunk uses the Supported Address Types parameter to list all address types that it supports.**

> "The sender of the INIT chunk uses this parameter to list all the
> address types it can support." — §3.3.2.1.5, `rfc9260.txt:1553-1554`

- Strength: description. Class: wire.
- Check idea: Start an association from an endpoint that supports IPv4 and IPv6. Check that the parameter lists type 5 and type 6.

### RFC9260-INIT-64

**The Address Type field is 16 bits wide and holds the type value of the address parameter, for example 5 for IPv4 and 6 for IPv6.**

> "Address Type: 16 bits (unsigned integer)
> This is filled with the type value of the corresponding address
> TLV (e.g., 5 for indicating IPv4, and 6 for indicating IPv6).  The" — §3.3.2.1.5, `rfc9260.txt:1566-1568`

- Strength: description. Class: encoding.
- Check idea: Capture the parameter. Check that each 16-bit field holds an address parameter type value.

### RFC9260-INIT-65

**A sender never uses the Host Name Address type value when it sends a Supported Address Types parameter.**

> "The
> value indicating the Host Name Address parameter MUST NOT be used
> when sending this parameter" — §3.3.2.1.5, `rfc9260.txt:1568-1570`

- Strength: must not. Class: wire.
- Check idea: Capture the Supported Address Types parameters of endpoint A. Check that none lists the value 11.

### RFC9260-INIT-66

**The receiver ignores the Host Name Address type value in a received Supported Address Types parameter.**

> "and MUST be ignored when receiving
> this parameter." — §3.3.2.1.5, `rfc9260.txt:1570-1571`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT chunk with a Supported Address Types parameter that lists the value 11. Check that endpoint Z does not abort and replies with an INIT ACK chunk.

## INITACK: The INIT ACK chunk and its parameters

### RFC9260-INITACK-1

**The Chunk Type of an INIT ACK chunk is 2.**

> "Type = 2" — §3.3.3, `rfc9260.txt:1581`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that the Chunk Type field is 2.

### RFC9260-INITACK-2

**The sender sets all bits of the Chunk Flags field of an INIT ACK chunk to 0, and the receiver ignores them.**

> "The Chunk Flags field in INIT ACK chunks is reserved, and all bits in
> it SHOULD be set to 0 by the sender and ignored by the receiver." — §3.3.3, `rfc9260.txt:1649-1650`

- Strength: should. Class: wire.
- Check idea: Capture an INIT ACK chunk and check that the Chunk Flags are 0. Send an INIT ACK chunk with non-zero flags; check that the receiver handles it as normal.

### RFC9260-INITACK-3

**The Initiate Tag, a_rwnd, Number of Outbound Streams, Number of Inbound Streams and Initial TSN fields are mandatory in an INIT ACK chunk.**

> "| Initiate Tag                      | Mandatory |
> +-----------------------------------+-----------+
> | Advertised Receiver Window Credit | Mandatory |
> +-----------------------------------+-----------+
> | Number of Outbound Streams        | Mandatory |
> +-----------------------------------+-----------+
> | Number of Inbound Streams         | Mandatory |
> +-----------------------------------+-----------+
> | Initial TSN                       | Mandatory |" — §3.3.3, `rfc9260.txt:1603-1611`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that all five fixed-length fields are present in this order.

### RFC9260-INITACK-4

**An INIT ACK chunk carries the State Cookie parameter as a mandatory parameter of type 7.**

> "| State Cookie                      | Mandatory  | 7              |" — §3.3.3, `rfc9260.txt:1623`

- Strength: description. Class: wire.
- Check idea: Capture an INIT ACK chunk. Check that it holds one State Cookie parameter with type 7.

### RFC9260-INITACK-5

**An INIT ACK chunk may carry IPv4 Address parameters (type 5) and IPv6 Address parameters (type 6), in any number and combination.**

> "| IPv4 Address (Note 1)             | Optional   | 5              |
> +-----------------------------------+------------+----------------+
> | IPv6 Address (Note 1)             | Optional   | 6              |" — §3.3.3, `rfc9260.txt:1625-1627`
> and
> "Note 1: The INIT ACK chunks can contain any number of IP Address
> parameters that can be IPv4 and/or IPv6 in any combination." — §3.3.3, `rfc9260.txt:1638-1639`

- Strength: description. Class: wire.
- Check idea: Make endpoint Z multi-homed with IPv4 and IPv6 addresses. Check that its INIT ACK chunk lists them in IPv4 and IPv6 Address parameters with types 5 and 6.

### RFC9260-INITACK-6

**An INIT ACK chunk may carry an Unrecognized Parameter parameter of type 8.**

> "| Unrecognized Parameter            | Optional   | 8              |" — §3.3.3, `rfc9260.txt:1629`

- Strength: description. Class: wire.
- Check idea: Send an INIT chunk that holds an unrecognized parameter. Check that the INIT ACK chunk holds an Unrecognized Parameter parameter with type 8.

### RFC9260-INITACK-7

**Type 32768 (0x8000) is reserved for the ECN Capable parameter, which is optional in an INIT ACK chunk.**

> "| Reserved for ECN Capable (Note 2) | Optional   | 32768 (0x8000) |" — §3.3.3, `rfc9260.txt:1631`
> and
> "Note 2: The ECN Capable field is reserved for future use of Explicit
> Congestion Notification." — §3.3.3, `rfc9260.txt:1641-1642`

- Strength: description. Class: encoding.
- Check idea: Send an INIT chunk with parameter type 0x8000. Check that the association is set up as for an unrecognized skippable parameter of that type, or that the type is recognized.

### RFC9260-INITACK-8

**An INIT ACK chunk does not carry a Host Name Address parameter (type 11, deprecated).**

> "| Host Name Address (Note 3)        | Deprecated | 11             |" — §3.3.3, `rfc9260.txt:1633`
> and
> "Note 3: An INIT ACK chunk MUST NOT contain the Host Name Address
> parameter.  The receiver of INIT ACK chunks containing a Host Name" — §3.3.3, `rfc9260.txt:1644-1645`

- Strength: must not. Class: wire.
- Check idea: Capture the INIT ACK chunks of an endpoint. Check that none holds a parameter of type 11.

### RFC9260-INITACK-9

**The receiver of an INIT ACK chunk that holds a Host Name Address parameter sends an ABORT chunk.**

> "parameter.  The receiver of INIT ACK chunks containing a Host Name
> Address parameter MUST send an ABORT chunk and MAY include an" — §3.3.3, `rfc9260.txt:1645-1646`

- Strength: must. Class: wire.
- Check idea: Send an INIT ACK chunk with a Host Name Address parameter to endpoint A in the COOKIE-WAIT state. Check that endpoint A sends an ABORT chunk.

### RFC9260-INITACK-10

**That ABORT chunk may include an Unresolvable Address error cause.**

> "Address parameter MUST send an ABORT chunk and MAY include an
> "Unresolvable Address" error cause." — §3.3.3, `rfc9260.txt:1646-1647`

- Strength: may. Class: error-signal.
- Check idea: Send an INIT ACK chunk with a Host Name Address parameter. If the ABORT chunk holds error causes, check that the cause is Unresolvable Address.

### RFC9260-INITACK-11

**The Initiate Tag field is 32 bits wide.**

> "Initiate Tag: 32 bits (unsigned integer)" — §3.3.3, `rfc9260.txt:1652`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that the Initiate Tag field is 4 octets long.

### RFC9260-INITACK-12

**The receiver of an INIT ACK chunk records the value of the Initiate Tag.**

> "The receiver of the INIT ACK chunk records the value of the
> Initiate Tag parameter.  This value MUST be placed into the" — §3.3.3, `rfc9260.txt:1653-1654`

- Strength: description. Class: internal.
- Check idea: Send an INIT ACK chunk with a known Initiate Tag. Check the Verification Tag of the next packets of the receiver.

### RFC9260-INITACK-13

**The receiver of an INIT ACK chunk puts the Initiate Tag into the Verification Tag of every packet that it sends in this association.**

> "Initiate Tag parameter.  This value MUST be placed into the
> Verification Tag field of every SCTP packet that the receiver of
> the INIT ACK chunk transmits within this association." — §3.3.3, `rfc9260.txt:1654-1656`

- Strength: must. Class: wire.
- Check idea: Send an INIT ACK chunk with Initiate Tag X. Check that every later packet of the receiver in this association has the Verification Tag X.

### RFC9260-INITACK-14

**The sender of an INIT ACK chunk never sets the Initiate Tag to 0.**

> "The Initiate Tag MUST NOT take the value 0.  See Section 5.3.1 for" — §3.3.3, `rfc9260.txt:1658`

- Strength: must not. Class: wire.
- Check idea: Capture many INIT ACK chunks. Check that no Initiate Tag is 0.

### RFC9260-INITACK-15

**An endpoint in the COOKIE-WAIT state that receives an INIT ACK chunk with Initiate Tag 0 destroys the TCB.**

> "If an endpoint in the COOKIE-WAIT state receives an INIT ACK chunk
> with the Initiate Tag set to 0, it MUST destroy the TCB and SHOULD" — §3.3.3, `rfc9260.txt:1661-1662`

- Strength: must. Class: internal.
- Check idea: Send an INIT ACK chunk with Initiate Tag 0 to endpoint A in the COOKIE-WAIT state. Check that A has no association afterwards and sends no COOKIE ECHO chunk.

### RFC9260-INITACK-16

**That endpoint sends an ABORT chunk with the T bit set.**

> "with the Initiate Tag set to 0, it MUST destroy the TCB and SHOULD
> send an ABORT chunk with the T bit set.  If such an INIT ACK chunk" — §3.3.3, `rfc9260.txt:1662-1663`

- Strength: should. Class: wire.
- Check idea: Do the same stimulus. Check that endpoint A sends an ABORT chunk with the T bit set.

### RFC9260-INITACK-17

**An endpoint in a state other than CLOSED or COOKIE-WAIT discards an INIT ACK chunk with Initiate Tag 0 without a reply.**

> "send an ABORT chunk with the T bit set.  If such an INIT ACK chunk
> is received in any state other than CLOSED or COOKIE-WAIT, it
> SHOULD be discarded silently (see Section 5.2.3)." — §3.3.3, `rfc9260.txt:1663-1665`

- Strength: should. Class: end-to-end.
- Check idea: Send this INIT ACK chunk to endpoint A in the ESTABLISHED state. Check that A sends no packet and keeps the association.

### RFC9260-INITACK-18

**The a_rwnd field of an INIT ACK chunk is 32 bits wide.**

> "Advertised Receiver Window Credit (a_rwnd): 32 bits (unsigned
> integer)" — §3.3.3, `rfc9260.txt:1667-1668`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that the a_rwnd field is 4 octets long.

### RFC9260-INITACK-19

**The a_rwnd value is the buffer space in bytes that the sender of the INIT ACK chunk reserved for the association.**

> "This value represents the dedicated buffer space, in number of
> bytes, the sender of the INIT ACK chunk has reserved in
> association with this window." — §3.3.3, `rfc9260.txt:1669-1671`

- Strength: description. Class: internal.
- Check idea: Set a receive buffer of known size on endpoint Z. Check that the a_rwnd in its INIT ACK chunk matches it.

### RFC9260-INITACK-20

**The sender of an INIT ACK chunk never sets a_rwnd below 1500.**

> "The Advertised Receiver Window Credit MUST NOT be smaller than
> 1500." — §3.3.3, `rfc9260.txt:1673-1674`

- Strength: must not. Class: wire.
- Check idea: Capture INIT ACK chunks with a small receive buffer on endpoint Z. Check that a_rwnd is at least 1500.

### RFC9260-INITACK-21

**The receiver of an INIT ACK chunk with a_rwnd below 1500 discards the packet.**

> "A receiver of an INIT ACK chunk with the a_rwnd value set to a
> value smaller than 1500 MUST discard the packet, SHOULD send a" — §3.3.3, `rfc9260.txt:1676-1677`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT ACK chunk with a_rwnd 1499. Check that the receiver does not send a COOKIE ECHO chunk.

### RFC9260-INITACK-22

**That receiver sends a packet with an ABORT chunk, and uses the Initiate Tag as the Verification Tag.**

> "value smaller than 1500 MUST discard the packet, SHOULD send a
> packet in response containing an ABORT chunk and using the
> Initiate Tag as the Verification Tag, and MUST NOT change the" — §3.3.3, `rfc9260.txt:1677-1679`

- Strength: should. Class: wire.
- Check idea: Do the same stimulus. Check that an ABORT chunk comes back with the Initiate Tag of the INIT ACK chunk as Verification Tag.

### RFC9260-INITACK-23

**That receiver does not change the state of any existing association.**

> "Initiate Tag as the Verification Tag, and MUST NOT change the
> state of any existing association." — §3.3.3, `rfc9260.txt:1679-1680`

- Strength: must not. Class: internal.
- Check idea: Keep an association between the same endpoints. Send the bad INIT ACK chunk. Check that the association still works.

### RFC9260-INITACK-24

**The sender of an INIT ACK chunk does not reduce the buffer space of the association during its life.**

> "During the life of the association, this buffer space SHOULD NOT
> be reduced (i.e., dedicated buffers ought not to be taken away
> from this association); however, an endpoint MAY change the value" — §3.3.3, `rfc9260.txt:1682-1684`

- Strength: should not. Class: internal.
- Check idea: Observe the a_rwnd of an association over a long time while the application reads all data. Check that the buffer space does not shrink.

### RFC9260-INITACK-25

**An endpoint may change the a_rwnd value that it sends in SACK chunks.**

> "from this association); however, an endpoint MAY change the value
> of a_rwnd it sends in SACK chunks." — §3.3.3, `rfc9260.txt:1684-1685`

- Strength: may. Class: wire.
- Check idea: Fill and empty the receive buffer. Check that the a_rwnd of the SACK chunks changes.

### RFC9260-INITACK-26

**The Number of Outbound Streams field is 16 bits wide.**

> "Number of Outbound Streams (OS): 16 bits (unsigned integer)" — §3.3.3, `rfc9260.txt:1687`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that the field is 2 octets long.

### RFC9260-INITACK-27

**The Number of Outbound Streams is the number of outbound streams that the sender of the INIT ACK chunk wishes to create.**

> "Defines the number of outbound streams the sender of this INIT ACK
> chunk wishes to create in this association.  The value of 0 MUST" — §3.3.3, `rfc9260.txt:1688-1689`

- Strength: description. Class: wire.
- Check idea: Configure endpoint Z with N outbound streams. Check that its INIT ACK chunk holds N.

### RFC9260-INITACK-28

**The sender of an INIT ACK chunk never sets Number of Outbound Streams to 0.**

> "chunk wishes to create in this association.  The value of 0 MUST
> NOT be used, and the value MUST NOT be greater than the MIS value" — §3.3.3, `rfc9260.txt:1689-1690`

- Strength: must not. Class: wire.
- Check idea: Capture INIT ACK chunks. Check that the value is never 0.

### RFC9260-INITACK-29

**The Number of Outbound Streams never exceeds the MIS value of the INIT chunk.**

> "NOT be used, and the value MUST NOT be greater than the MIS value
> sent in the INIT chunk." — §3.3.3, `rfc9260.txt:1690-1691`

- Strength: must not. Class: wire.
- Check idea: Send an INIT chunk with MIS M. Check that the INIT ACK chunk holds Number of Outbound Streams not greater than M.

### RFC9260-INITACK-30

**An endpoint in the COOKIE-WAIT state that receives an INIT ACK chunk with OS 0 destroys the TCB.**

> "If an endpoint in the COOKIE-WAIT state receives an INIT ACK chunk
> with the OS value set to 0, it MUST destroy the TCB and SHOULD" — §3.3.3, `rfc9260.txt:1693-1694`

- Strength: must. Class: internal.
- Check idea: Send this INIT ACK chunk to endpoint A in the COOKIE-WAIT state. Check that A has no association afterwards.

### RFC9260-INITACK-31

**That endpoint sends an ABORT chunk.**

> "with the OS value set to 0, it MUST destroy the TCB and SHOULD
> send an ABORT chunk.  If such an INIT ACK chunk is received in any" — §3.3.3, `rfc9260.txt:1694-1695`

- Strength: should. Class: wire.
- Check idea: Do the same stimulus. Check that endpoint A sends an ABORT chunk.

### RFC9260-INITACK-32

**An endpoint in a state other than CLOSED or COOKIE-WAIT discards an INIT ACK chunk with OS 0 without a reply.**

> "send an ABORT chunk.  If such an INIT ACK chunk is received in any
> state other than CLOSED or COOKIE-WAIT, it SHOULD be discarded
> silently (see Section 5.2.3)." — §3.3.3, `rfc9260.txt:1695-1697`

- Strength: should. Class: end-to-end.
- Check idea: Send this INIT ACK chunk to endpoint A in the ESTABLISHED state. Check that A sends no packet and keeps the association.

### RFC9260-INITACK-33

**The Number of Inbound Streams field is 16 bits wide.**

> "Number of Inbound Streams (MIS): 16 bits (unsigned integer)" — §3.3.3, `rfc9260.txt:1699`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that the field is 2 octets long.

### RFC9260-INITACK-34

**The Number of Inbound Streams is the maximum number of streams that the sender of the INIT ACK chunk allows the peer to create.**

> "Defines the maximum number of streams the sender of this INIT ACK
> chunk allows the peer end to create in this association.  The" — §3.3.3, `rfc9260.txt:1700-1701`

- Strength: description. Class: wire.
- Check idea: Configure endpoint Z with a maximum of M inbound streams. Check that its INIT ACK chunk holds M.

### RFC9260-INITACK-35

**The sender of an INIT ACK chunk never sets Number of Inbound Streams to 0.**

> "chunk allows the peer end to create in this association.  The
> value 0 MUST NOT be used." — §3.3.3, `rfc9260.txt:1701-1702`

- Strength: must not. Class: wire.
- Check idea: Capture INIT ACK chunks. Check that the value is never 0.

### RFC9260-INITACK-36

**The endpoints do not negotiate the number of streams. Each endpoint uses the minimum of the requested and the offered number.**

> "Note: There is no negotiation of the actual number of streams, but
> instead the two endpoints will use the min(requested, offered).
> See Section 5.1.1 for details." — §3.3.3, `rfc9260.txt:1704-1706`

- Strength: description. Class: internal.
- Check idea: Request 10 streams from an endpoint that offers 5. Check that streams 0 to 4 work and stream 5 is invalid.

### RFC9260-INITACK-37

**An endpoint in the COOKIE-WAIT state that receives an INIT ACK chunk with MIS 0 destroys the TCB.**

> "If an endpoint in the COOKIE-WAIT state receives an INIT ACK chunk
> with the MIS value set to 0, it MUST destroy the TCB and SHOULD" — §3.3.3, `rfc9260.txt:1708-1709`

- Strength: must. Class: internal.
- Check idea: Send this INIT ACK chunk to endpoint A in the COOKIE-WAIT state. Check that A has no association afterwards.

### RFC9260-INITACK-38

**That endpoint sends an ABORT chunk.**

> "with the MIS value set to 0, it MUST destroy the TCB and SHOULD
> send an ABORT chunk.  If such an INIT ACK chunk is received in any" — §3.3.3, `rfc9260.txt:1709-1710`

- Strength: should. Class: wire.
- Check idea: Do the same stimulus. Check that endpoint A sends an ABORT chunk.

### RFC9260-INITACK-39

**An endpoint in a state other than CLOSED or COOKIE-WAIT discards an INIT ACK chunk with MIS 0 without a reply.**

> "send an ABORT chunk.  If such an INIT ACK chunk is received in any
> state other than CLOSED or COOKIE-WAIT, it SHOULD be discarded
> silently (see Section 5.2.3)." — §3.3.3, `rfc9260.txt:1710-1712`

- Strength: should. Class: end-to-end.
- Check idea: Send this INIT ACK chunk to endpoint A in the ESTABLISHED state. Check that A sends no packet and keeps the association.

### RFC9260-INITACK-40

**The Initial TSN field is 32 bits wide.**

> "Initial TSN (I-TSN): 32 bits (unsigned integer)" — §3.3.3, `rfc9260.txt:1714`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that the field is 4 octets long.

### RFC9260-INITACK-41

**The Initial TSN is the TSN that the sender of the INIT ACK chunk uses first.**

> "Defines the TSN that the sender of the INIT ACK chunk will use
> initially.  The valid range is from 0 to 4294967295 and the" — §3.3.3, `rfc9260.txt:1715-1716`

- Strength: description. Class: wire.
- Check idea: Complete the setup. Check that the first DATA chunk of endpoint Z carries the TSN of its INIT ACK chunk.

### RFC9260-INITACK-42

**The sender sets the Initial TSN to a random value from 0 to 4294967295.**

> "initially.  The valid range is from 0 to 4294967295 and the
> Initial TSN SHOULD be set to a random value in that range.  The" — §3.3.3, `rfc9260.txt:1716-1717`

- Strength: should. Class: wire.
- Check idea: Capture the Initial TSN of many INIT ACK chunks. Check that the values are spread over the range.

### RFC9260-INITACK-43

**An implementation is prepared to receive an INIT ACK chunk that is larger than 1500 bytes.**

> "Implementation Note: An implementation MUST be prepared to receive an
> INIT ACK chunk that is quite large (more than 1500 bytes) due to the
> variable size of the State Cookie and the variable address list.  For" — §3.3.3, `rfc9260.txt:1721-1723`

- Strength: must. Class: end-to-end.
- Check idea: Send an INIT ACK chunk with a large cookie and many addresses, over 8000 bytes. Check that the receiver sends a COOKIE ECHO chunk.

### RFC9260-INITACK-44

**The receiver of an INIT ACK chunk with all mandatory parameters processes it and sends a COOKIE ECHO chunk.**

> "If an INIT ACK chunk is received with all mandatory parameters that
> are specified for the INIT ACK chunk, then the receiver SHOULD
> process the INIT ACK chunk and send back a COOKIE ECHO chunk.  The" — §3.3.3, `rfc9260.txt:1728-1730`

- Strength: should. Class: wire.
- Check idea: Send a valid INIT ACK chunk to endpoint A in the COOKIE-WAIT state. Check that A sends a COOKIE ECHO chunk.

### RFC9260-INITACK-45

**The receiver of the INIT ACK chunk may bundle an ERROR chunk with the COOKIE ECHO chunk.**

> "process the INIT ACK chunk and send back a COOKIE ECHO chunk.  The
> receiver of the INIT ACK chunk MAY bundle an ERROR chunk with the
> COOKIE ECHO chunk.  However, restrictive implementations MAY send" — §3.3.3, `rfc9260.txt:1730-1732`

- Strength: may. Class: wire.
- Check idea: Send an INIT ACK chunk with an unrecognized parameter that must be reported. Check that the COOKIE ECHO chunk may carry an ERROR chunk in the same packet.

### RFC9260-INITACK-46

**A restrictive implementation may send an ABORT chunk in response to the INIT ACK chunk.**

> "COOKIE ECHO chunk.  However, restrictive implementations MAY send
> back an ABORT chunk in response to the INIT ACK chunk." — §3.3.3, `rfc9260.txt:1732-1733`

- Strength: may. Class: wire.
- Check idea: Send an INIT ACK chunk that the receiver finds unacceptable. If the receiver sends an ABORT chunk, check that it is the only reply.

### RFC9260-INITACK-47

**Each IP Address parameter in an INIT ACK chunk, with the source port, is a valid transport address of the sender for the life of the association.**

> "In combination with the Source Port Number carried in the SCTP common
> header, each IP Address parameter in the INIT ACK chunk indicates to
> the receiver of the INIT ACK chunk a valid transport address
> supported by the sender of the INIT ACK chunk for the life time of
> the association being initiated." — §3.3.3, `rfc9260.txt:1735-1739`

- Strength: description. Class: internal.
- Check idea: Send an INIT ACK chunk with address parameters. Check that the receiver sends later packets to each of these addresses when it needs them.

### RFC9260-INITACK-48

**If the INIT ACK chunk has at least one IP Address parameter, the receiver may use the source address of the datagram and the listed addresses as destinations.**

> "If the INIT ACK chunk contains at least one IP Address parameter,
> then the source address of the IP datagram containing the INIT ACK
> chunk and any additional address(es) provided within the INIT ACK
> chunk MAY be used as destinations by the receiver of the INIT ACK
> chunk.  If the INIT ACK chunk does not contain any IP Address" — §3.3.3, `rfc9260.txt:1741-1745`

- Strength: may. Class: internal.
- Check idea: Send an INIT ACK chunk with one address parameter from a different source address. Check that the receiver may send to both addresses.

### RFC9260-INITACK-49

**If the INIT ACK chunk has no IP Address parameter, the receiver uses the source address of the datagram as the only destination address.**

> "chunk.  If the INIT ACK chunk does not contain any IP Address
> parameters, the receiver of the INIT ACK chunk MUST use the source
> address associated with the received IP datagram as its sole
> destination address for the association." — §3.3.3, `rfc9260.txt:1745-1748`

- Strength: must. Class: wire.
- Check idea: Send an INIT ACK chunk with no address parameter. Check that all later packets of the receiver go to the source address of the INIT ACK datagram.

### RFC9260-INITACK-50

**Any Type-Length-Value field in an INIT ACK chunk comes after the fixed-length fields.**

> "be included in an INIT ACK chunk.  Any Type-Length-Value fields MUST
> be placed after the fixed-length fields.  (The fixed-length fields
> are defined in the previous section.)" — §3.3.3.1, `rfc9260.txt:1762-1764`

- Strength: must. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that all parameters follow the five fixed fields.

### RFC9260-INITACK-51

**An INIT ACK chunk does not hold a Host Name Address parameter.**

> "IPv6 Address parameter is described in Section 3.3.2.1.2.  The Host
> Name Address parameter is described in Section 3.3.2.1.4 and MUST NOT
> be included in an INIT ACK chunk.  Any Type-Length-Value fields MUST" — §3.3.3.1, `rfc9260.txt:1760-1762`

- Strength: must not. Class: wire.
- Check idea: Capture the INIT ACK chunks of an endpoint. Check that none holds a Host Name Address parameter.

### RFC9260-INITACK-52

**The State Cookie parameter has type 7.**

> "Type = 7" — §3.3.3.1.1, `rfc9260.txt:1771`

- Strength: description. Class: encoding.
- Check idea: Capture an INIT ACK chunk. Check that the type of the State Cookie parameter is 7.

### RFC9260-INITACK-53

**The Cookie field of the State Cookie parameter has variable length.**

> "Cookie: variable length" — §3.3.3.1.1, `rfc9260.txt:1777`

- Strength: description. Class: encoding.
- Check idea: Capture two INIT ACK chunks with different address lists. Check that the cookie length follows the Length field of the parameter.

### RFC9260-INITACK-54

**The Cookie holds all state and parameter information that the sender needs to create the association, and a Message Authentication Code.**

> "This parameter value MUST contain all the necessary state and
> parameter information required for the sender of this INIT ACK
> chunk to create the association, along with a Message
> Authentication Code (MAC).  See Section 5.1.3 for details on State" — §3.3.3.1.1, `rfc9260.txt:1778-1781`

- Strength: must. Class: wire.
- Check idea: Capture a State Cookie. Check that the sender can build the association from the echoed cookie alone, and that a changed cookie is rejected.

### RFC9260-INITACK-55

**The Unrecognized Parameter parameter has type 8.**

> "Type = 8" — §3.3.3.1.2, `rfc9260.txt:1793`

- Strength: description. Class: encoding.
- Check idea: Send an INIT chunk with an unrecognized parameter to be reported. Check that the type of the reply parameter is 8.

### RFC9260-INITACK-56

**The sender returns this parameter to the originator of an INIT chunk that holds an unrecognized parameter whose type says that it is reported.**

> "This parameter is returned to the originator of the INIT chunk when
> the INIT chunk contains an unrecognized parameter that has a type
> that indicates it SHOULD be reported to the sender." — §3.3.3.1.2, `rfc9260.txt:1786-1788`

- Strength: should. Class: wire.
- Check idea: Send an INIT chunk with an unrecognized parameter with the upper bits 11. Check that the INIT ACK chunk holds an Unrecognized Parameter parameter.

### RFC9260-INITACK-57

**The Parameter Value field holds the unrecognized parameter copied from the INIT chunk with its type, length and value.**

> "The Parameter Value field will contain an unrecognized parameter
> copied from the INIT chunk complete with Parameter Type, Length,
> and Value fields." — §3.3.3.1.2, `rfc9260.txt:1800-1802`

- Strength: description. Class: wire.
- Check idea: Do the same stimulus. Check that the value is an exact copy of the unrecognized parameter.

## SACK: The SACK chunk

### RFC9260-SACK-1

**The SACK chunk acknowledges received DATA chunks and tells the peer about gaps in the received TSNs.**

> "This chunk is sent to the peer endpoint to acknowledge received DATA
> chunks and to inform the peer endpoint of gaps in the received
> subsequences of DATA chunks as represented by their TSNs." — §3.3.4, `rfc9260.txt:1806-1808`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with a gap. Check that the SACK chunk reports the received TSNs and the gap.

### RFC9260-SACK-2

**The Chunk Type of a SACK chunk is 3.**

> "Type = 3" — §3.3.4, `rfc9260.txt:1835`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the Chunk Type is 3.

### RFC9260-SACK-3

**A SACK chunk holds the Cumulative TSN Ack, a_rwnd, Number of Gap Ack Blocks and Number of Duplicate TSNs fields.**

> "The SACK chunk MUST contain the Cumulative TSN Ack, Advertised
> Receiver Window Credit (a_rwnd), Number of Gap Ack Blocks, and Number
> of Duplicate TSNs fields." — §3.3.4, `rfc9260.txt:1810-1812`

- Strength: must. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the four fields are present, in this order, after the chunk header.

### RFC9260-SACK-4

**The Cumulative TSN Ack acknowledges all TSNs less than or equal to its value.**

> "By definition, the value of the Cumulative TSN Ack parameter is the
> last TSN received before a break in the sequence of received TSNs
> occurs; the next TSN value following this one has not yet been
> received at the endpoint sending the SACK chunk.  This parameter
> therefore acknowledges receipt of all TSNs less than or equal to its
> value." — §3.3.4, `rfc9260.txt:1814-1819`

- Strength: description. Class: end-to-end.
- Check idea: Send DATA chunks with TSN 1 to 5 and TSN 7. Check that the SACK chunk has Cumulative TSN Ack 5.

### RFC9260-SACK-5

**A Gap Ack Block acknowledges a subsequence of TSNs that the receiver got after a break in the sequence.**

> "The SACK chunk also contains zero or more Gap Ack Blocks.  Each Gap
> Ack Block acknowledges a subsequence of TSNs received following a
> break in the sequence of received TSNs.  The Gap Ack Blocks SHOULD be" — §3.3.4, `rfc9260.txt:1824-1826`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with a gap. Check that a Gap Ack Block covers the TSNs after the gap.

### RFC9260-SACK-6

**The Gap Ack Blocks are isolated. The TSN before and the TSN after each block are not received.**

> "break in the sequence of received TSNs.  The Gap Ack Blocks SHOULD be
> isolated.  This means that the TSN just before each Gap Ack Block and
> the TSN just after each Gap Ack Block have not been received.  By
> definition, all TSNs acknowledged by Gap Ack Blocks are greater than" — §3.3.4, `rfc9260.txt:1826-1829`

- Strength: should. Class: wire.
- Check idea: Send DATA chunks with two gaps. Check that no two Gap Ack Blocks are adjacent.

### RFC9260-SACK-7

**All TSNs in Gap Ack Blocks are greater than the Cumulative TSN Ack.**

> "definition, all TSNs acknowledged by Gap Ack Blocks are greater than
> the value of the Cumulative TSN Ack." — §3.3.4, `rfc9260.txt:1829-1830`

- Strength: description. Class: wire.
- Check idea: Capture a SACK chunk with Gap Ack Blocks. Check that every acknowledged TSN is above the Cumulative TSN Ack.

### RFC9260-SACK-8

**The Chunk Flags field of a SACK chunk is 8 bits wide. The sender sets it to 0, and the receiver ignores it.**

> "Chunk Flags: 8 bits
> All set to 0 on transmit and ignored on receipt." — §3.3.4, `rfc9260.txt:1860-1861`

- Strength: description. Class: wire.
- Check idea: Capture a SACK chunk. Check that the flags are 0. Send a SACK chunk with non-zero flags; check that the receiver handles it as normal.

### RFC9260-SACK-9

**The Cumulative TSN Ack field is 32 bits wide.**

> "Cumulative TSN Ack: 32 bits (unsigned integer)" — §3.3.4, `rfc9260.txt:1863`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the field is 4 octets long.

### RFC9260-SACK-10

**The Cumulative TSN Ack is the largest TSN such that it and all smaller TSNs are received and the next one is not.**

> "The largest TSN, such that all TSNs smaller than or equal to it
> have been received and the next one has not been received.  In the
> case where no DATA chunk has been received, this value is set to" — §3.3.4, `rfc9260.txt:1864-1866`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with TSN 1 to 5 and TSN 7. Check that the value is 5.

### RFC9260-SACK-11

**If no DATA chunk is received, the Cumulative TSN Ack is the Initial TSN of the peer minus one.**

> "case where no DATA chunk has been received, this value is set to
> the peer's Initial TSN minus one." — §3.3.4, `rfc9260.txt:1866-1867`

- Strength: description. Class: wire.
- Check idea: Complete the setup, then request a SACK chunk before any DATA arrives. Check that the value is the Initial TSN of the peer minus one.

### RFC9260-SACK-12

**The a_rwnd field of a SACK chunk is 32 bits wide.**

> "Advertised Receiver Window Credit (a_rwnd): 32 bits (unsigned
> integer)" — §3.3.4, `rfc9260.txt:1869-1870`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the field is 4 octets long.

### RFC9260-SACK-13

**The a_rwnd tells the updated receive buffer space in bytes of the sender of the SACK chunk.**

> "This field indicates the updated receive buffer space in bytes of
> the sender of this SACK chunk; see Section 6.2.1 for details." — §3.3.4, `rfc9260.txt:1871-1872`

- Strength: description. Class: wire.
- Check idea: Leave data in the receive buffer. Check that a_rwnd drops by the size of the data in the next SACK chunk.

### RFC9260-SACK-14

**The Number of Gap Ack Blocks field is 16 bits wide.**

> "Number of Gap Ack Blocks: 16 bits (unsigned integer)" — §3.3.4, `rfc9260.txt:1874`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the field is 2 octets long.

### RFC9260-SACK-15

**The Number of Gap Ack Blocks is the number of Gap Ack Blocks in the SACK chunk.**

> "Indicates the number of Gap Ack Blocks included in this SACK
> chunk." — §3.3.4, `rfc9260.txt:1875-1876`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with two gaps. Check that the field holds 2 and two blocks follow.

### RFC9260-SACK-16

**The Number of Duplicate TSNs field is 16 bits wide.**

> "Number of Duplicate TSNs: 16 bit" — §3.3.4, `rfc9260.txt:1878`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the field is 2 octets long.

### RFC9260-SACK-17

**The Number of Duplicate TSNs is the number of duplicate TSNs that the endpoint received. The list of duplicates follows the Gap Ack Block list.**

> "This field contains the number of duplicate TSNs the endpoint has
> received.  Each duplicate TSN is listed following the Gap Ack
> Block list." — §3.3.4, `rfc9260.txt:1879-1881`

- Strength: description. Class: wire.
- Check idea: Send one DATA chunk twice. Check that the SACK chunk lists the duplicate after the Gap Ack Blocks.

### RFC9260-SACK-18

**The Gap Ack Block fields repeat once per block, up to the Number of Gap Ack Blocks.**

> "These fields contain the Gap Ack Blocks.  They are repeated for
> each Gap Ack Block up to the number of Gap Ack Blocks defined in
> the Number of Gap Ack Blocks field.  All DATA chunks with TSNs" — §3.3.4, `rfc9260.txt:1884-1886`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk with N blocks. Check that exactly N Start and End pairs follow the fixed fields.

### RFC9260-SACK-19

**All DATA chunks with TSN from Cumulative TSN Ack plus Start to Cumulative TSN Ack plus End are assumed received.**

> "the Number of Gap Ack Blocks field.  All DATA chunks with TSNs
> greater than or equal to (Cumulative TSN Ack + Gap Ack Block
> Start) and less than or equal to (Cumulative TSN Ack + Gap Ack
> Block End) of each Gap Ack Block are assumed to have been received
> correctly." — §3.3.4, `rfc9260.txt:1886-1890`

- Strength: description. Class: end-to-end.
- Check idea: Send DATA chunks with a gap. Check that the data sender treats the TSNs in each block as acknowledged.

### RFC9260-SACK-20

**The Gap Ack Block Start field is 16 bits wide.**

> "Gap Ack Block Start: 16 bits (unsigned integer)" — §3.3.4, `rfc9260.txt:1892`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the field is 2 octets long.

### RFC9260-SACK-21

**The Start field is an offset from the Cumulative TSN Ack. The sum is the lowest received TSN of the block.**

> "Indicates the Start offset TSN for this Gap Ack Block.  To
> calculate the actual TSN number, the Cumulative TSN Ack is added
> to this offset number.  This calculated TSN identifies the lowest
> TSN in this Gap Ack Block that has been received." — §3.3.4, `rfc9260.txt:1893-1896`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with a gap. Check that Cumulative TSN Ack plus Start is the first TSN after the gap.

### RFC9260-SACK-22

**The Gap Ack Block End field is 16 bits wide.**

> "Gap Ack Block End: 16 bits (unsigned integer)" — §3.3.4, `rfc9260.txt:1898`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk. Check that the field is 2 octets long.

### RFC9260-SACK-23

**The End field is an offset from the Cumulative TSN Ack. The sum is the highest received TSN of the block.**

> "Indicates the End offset TSN for this Gap Ack Block.  To calculate
> the actual TSN number, the Cumulative TSN Ack is added to this
> offset number.  This calculated TSN identifies the highest TSN in
> this Gap Ack Block that has been received." — §3.3.4, `rfc9260.txt:1899-1902`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with a gap. Check that Cumulative TSN Ack plus End is the last TSN of the block.

### RFC9260-SACK-24

**For the received TSNs 10, 11, 12, 14, 15 and 17 and a_rwnd 4660, the parameter part of the SACK chunk has fixed values.**

> "Then, the parameter part of the SACK chunk MUST be constructed as
> follows (assuming the new a_rwnd is set to 4660 by the sender):" — §3.3.4, `rfc9260.txt:1926-1927`

- Strength: must. Class: wire.
- Check idea: Send DATA chunks with TSN 10, 11, 12, 14, 15 and 17. Check for Cumulative TSN Ack 12, two blocks (2,3) and (5,5), and no duplicates.

### RFC9260-SACK-25

**The Duplicate TSN field is 32 bits wide.**

> "Duplicate TSN: 32 bits (unsigned integer)" — §3.3.4, `rfc9260.txt:1941`

- Strength: description. Class: encoding.
- Check idea: Capture a SACK chunk with a duplicate. Check that the field is 4 octets long.

### RFC9260-SACK-26

**The receiver adds each duplicate TSN to the list of duplicates before it sends the SACK chunk.**

> "Every time a receiver gets a
> duplicate TSN (before sending the SACK chunk), it adds it to the
> list of duplicates." — §3.3.4, `rfc9260.txt:1943-1945`

- Strength: description. Class: wire.
- Check idea: Send DATA chunk with TSN T twice. Check that the next SACK chunk lists T as a duplicate.

### RFC9260-SACK-27

**The duplicate count restarts at zero after each SACK chunk.**

> "list of duplicates.  The duplicate count is reinitialized to zero
> after sending each SACK chunk." — §3.3.4, `rfc9260.txt:1945-1946`

- Strength: description. Class: internal.
- Check idea: Send a duplicate, wait for the SACK chunk, then send DATA chunks with no duplicate. Check that the next SACK chunk has no duplicate.

### RFC9260-SACK-28

**A TSN received three times is listed twice. One more copy after the SACK chunk is listed once in the next SACK chunk.**

> "For example, if a receiver were to get the TSN 19 three times, it
> would list 19 twice in the outbound SACK chunk.  After sending the
> SACK chunk, if it received yet one more TSN 19, it would list 19
> as a duplicate once in the next outgoing SACK chunk." — §3.3.4, `rfc9260.txt:1948-1951`

- Strength: description. Class: wire.
- Check idea: Send TSN 19 three times. Check that the SACK chunk lists 19 twice. Send it once more. Check that the next SACK chunk lists 19 once.

## HB: HEARTBEAT and HEARTBEAT ACK

### RFC9260-HB-1

**An endpoint sends a HEARTBEAT chunk to probe the reachability of a destination transport address of the association.**

> "An endpoint SHOULD send a HEARTBEAT (HB) chunk to its peer endpoint
> to probe the reachability of a particular destination transport
> address defined in the present association." — §3.3.5, `rfc9260.txt:1955-1957`

- Strength: should. Class: wire.
- Check idea: Leave an idle association open. Check that endpoint A sends HEARTBEAT chunks to each destination address.

### RFC9260-HB-2

**The Heartbeat Information is a variable-length opaque structure that only the sender understands.**

> "The parameter field contains the Heartbeat Information, which is a
> variable-length opaque data structure understood only by the sender." — §3.3.5, `rfc9260.txt:1959-1960`

- Strength: description. Class: wire.
- Check idea: Send a HEARTBEAT chunk with arbitrary information. Check that the receiver accepts it and reflects it unchanged.

### RFC9260-HB-3

**The Chunk Type of a HEARTBEAT chunk is 4.**

> "Type = 4" — §3.3.5, `rfc9260.txt:1965`

- Strength: description. Class: encoding.
- Check idea: Capture a HEARTBEAT chunk. Check that the Chunk Type is 4.

### RFC9260-HB-4

**The sender sets the Chunk Flags of a HEARTBEAT chunk (8 bits) to 0, and the receiver ignores them.**

> "Chunk Flags: 8 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.5, `rfc9260.txt:1972-1973`

- Strength: description. Class: wire.
- Check idea: Capture a HEARTBEAT chunk. Check that the flags are 0. Send one with non-zero flags; check that the receiver replies as normal.

### RFC9260-HB-5

**The Heartbeat Length field is 16 bits wide.**

> "Heartbeat Length: 16 bits (unsigned integer)" — §3.3.5, `rfc9260.txt:1975`

- Strength: description. Class: encoding.
- Check idea: Capture a HEARTBEAT chunk. Check that the field is 2 octets long.

### RFC9260-HB-6

**The sender sets Heartbeat Length to the size of the chunk in bytes, with the chunk header and the Heartbeat Information.**

> "Set to the size of the chunk in bytes, including the chunk header
> and the Heartbeat Information field." — §3.3.5, `rfc9260.txt:1976-1977`

- Strength: description. Class: wire.
- Check idea: Capture a HEARTBEAT chunk. Check that the length equals the chunk size.

### RFC9260-HB-7

**The Heartbeat Information field is a variable-length parameter in the format of Section 3.2.1.**

> "Heartbeat Information: variable length
> Defined as a variable-length parameter using the format described
> in Section 3.2.1, that is:" — §3.3.5, `rfc9260.txt:1979-1981`

- Strength: description. Class: encoding.
- Check idea: Capture a HEARTBEAT chunk. Check that the information has the type, length and value layout of a parameter.

### RFC9260-HB-8

**The Heartbeat Info parameter is mandatory in a HEARTBEAT chunk and has type 1.**

> "| Heartbeat Info      | Mandatory | 1          |" — §3.3.5, `rfc9260.txt:1986`
> and
> "Heartbeat Info Type = 1" — §3.3.5, `rfc9260.txt:1995`

- Strength: description. Class: encoding.
- Check idea: Capture a HEARTBEAT chunk. Check that it holds one parameter with type 1.

### RFC9260-HB-9

**The Sender-Specific Heartbeat Info includes the current time and the destination transport address of the HEARTBEAT chunk.**

> "The Sender-Specific Heartbeat Info field SHOULD include
> information about the sender's current time when this HEARTBEAT
> chunk is sent and the destination transport address to which this
> HEARTBEAT chunk is sent (see Section 8.3).  This information is" — §3.3.5, `rfc9260.txt:2001-2004`

- Strength: should. Class: wire.
- Check idea: Capture HEARTBEAT chunks to two addresses. Check that the info differs by address and by time.

### RFC9260-HB-10

**The receiver reflects the Sender-Specific Heartbeat Info in the HEARTBEAT ACK chunk.**

> "HEARTBEAT chunk is sent (see Section 8.3).  This information is
> simply reflected back by the receiver in the HEARTBEAT ACK chunk
> (see Section 3.3.6).  Note also that the HEARTBEAT chunk is both" — §3.3.5, `rfc9260.txt:2004-2006`

- Strength: description. Class: wire.
- Check idea: Send a HEARTBEAT chunk with known info. Check that the HEARTBEAT ACK chunk holds the same info.

### RFC9260-HB-11

**A HEARTBEAT chunk that is used for path verification includes a random nonce of at least 64 bits.**

> "Section 5.4).  When a HEARTBEAT chunk is being used for path
> verification purposes, it MUST include a random nonce of length 64
> bits or longer ([RFC4086] provides some information on randomness
> guidelines)." — §3.3.5, `rfc9260.txt:2008-2011`

- Strength: must. Class: wire.
- Check idea: Start an association with an additional address. Check that the HEARTBEAT chunk for path verification holds a nonce of 8 octets or more, and that the nonces differ.

### RFC9260-HB-12

**An endpoint answers a HEARTBEAT chunk with a HEARTBEAT ACK chunk.**

> "An endpoint MUST send this chunk to its peer endpoint as a response
> to a HEARTBEAT chunk (see Section 8.3).  A packet containing the" — §3.3.6, `rfc9260.txt:2015-2016`

- Strength: must. Class: wire.
- Check idea: Send a HEARTBEAT chunk to endpoint Z. Check that Z sends a HEARTBEAT ACK chunk.

### RFC9260-HB-13

**The packet with the HEARTBEAT ACK chunk goes to the source IP address of the datagram that held the HEARTBEAT chunk.**

> "to a HEARTBEAT chunk (see Section 8.3).  A packet containing the
> HEARTBEAT ACK chunk is always sent to the source IP address of the IP
> datagram containing the HEARTBEAT chunk to which this HEARTBEAT ACK
> chunk is responding." — §3.3.6, `rfc9260.txt:2016-2019`

- Strength: description. Class: wire.
- Check idea: Send HEARTBEAT chunks from two source addresses. Check that each HEARTBEAT ACK chunk goes to the matching source address.

### RFC9260-HB-14

**The Chunk Type of a HEARTBEAT ACK chunk is 5.**

> "Type = 5" — §3.3.6, `rfc9260.txt:2026`

- Strength: description. Class: encoding.
- Check idea: Capture a HEARTBEAT ACK chunk. Check that the Chunk Type is 5.

### RFC9260-HB-15

**The sender sets the Chunk Flags of a HEARTBEAT ACK chunk (8 bits) to 0, and the receiver ignores them.**

> "Chunk Flags: 8 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.6, `rfc9260.txt:2033-2034`

- Strength: description. Class: wire.
- Check idea: Capture a HEARTBEAT ACK chunk. Check that the flags are 0. Send one with non-zero flags; check that the receiver handles it as normal.

### RFC9260-HB-16

**The Heartbeat Ack Length field is 16 bits wide.**

> "Heartbeat Ack Length: 16 bits (unsigned integer)" — §3.3.6, `rfc9260.txt:2036`

- Strength: description. Class: encoding.
- Check idea: Capture a HEARTBEAT ACK chunk. Check that the field is 2 octets long.

### RFC9260-HB-17

**The sender sets Heartbeat Ack Length to the size of the chunk in bytes, with the chunk header and the Heartbeat Information.**

> "Set to the size of the chunk in bytes, including the chunk header
> and the Heartbeat Information field." — §3.3.6, `rfc9260.txt:2037-2038`

- Strength: description. Class: wire.
- Check idea: Capture a HEARTBEAT ACK chunk. Check that the length equals the chunk size.

### RFC9260-HB-18

**The Heartbeat Information of a HEARTBEAT ACK chunk is the Heartbeat Info parameter of the HEARTBEAT chunk that it answers.**

> "This field MUST contain the Heartbeat Info parameter (as defined
> in Section 3.3.5) of the Heartbeat Request to which this Heartbeat
> Acknowledgement is responding." — §3.3.6, `rfc9260.txt:2041-2043`

- Strength: must. Class: wire.
- Check idea: Send a HEARTBEAT chunk with known info. Check that the HEARTBEAT ACK chunk holds the same Heartbeat Info parameter.

### RFC9260-HB-19

**The Heartbeat Info parameter is mandatory in a HEARTBEAT ACK chunk and has type 1.**

> "| Heartbeat Info      | Mandatory | 1          |" — §3.3.6, `rfc9260.txt:2048`

- Strength: description. Class: encoding.
- Check idea: Capture a HEARTBEAT ACK chunk. Check that it holds one parameter with type 1.

## ABORT: The ABORT chunk

### RFC9260-ABORT-1

**The sender of an ABORT chunk uses it to close the association.**

> "The ABORT chunk is sent to the peer of an association to close the
> association.  The ABORT chunk MAY contain error causes to inform the" — §3.3.7, `rfc9260.txt:2056-2057`

- Strength: description. Class: wire.
- Check idea: Abort an association at endpoint A. Check that A sends an ABORT chunk.

### RFC9260-ABORT-2

**An ABORT chunk may hold error causes that tell the reason of the abort.**

> "association.  The ABORT chunk MAY contain error causes to inform the
> receiver about the reason of the abort.  DATA chunks MUST NOT be" — §3.3.7, `rfc9260.txt:2057-2058`

- Strength: may. Class: error-signal.
- Check idea: Abort an association with a reason. Check that the ABORT chunk may hold error causes.

### RFC9260-ABORT-3

**The sender does not bundle DATA chunks with an ABORT chunk.**

> "receiver about the reason of the abort.  DATA chunks MUST NOT be
> bundled with ABORT chunks.  Control chunks (except for INIT, INIT" — §3.3.7, `rfc9260.txt:2058-2059`

- Strength: must not. Class: wire.
- Check idea: Abort an association that has queued data. Check that no packet holds both a DATA chunk and an ABORT chunk.

### RFC9260-ABORT-4

**The sender may bundle control chunks other than INIT, INIT ACK and SHUTDOWN COMPLETE with an ABORT chunk, and places them before the ABORT chunk.**

> "bundled with ABORT chunks.  Control chunks (except for INIT, INIT
> ACK, and SHUTDOWN COMPLETE) MAY be bundled with an ABORT chunk, but
> they MUST be placed before the ABORT chunk in the SCTP packet;" — §3.3.7, `rfc9260.txt:2059-2061`

- Strength: may (bundle), must (order). Class: wire.
- Check idea: Abort an association with a pending control chunk. If a packet holds both, check that the control chunk comes first.

### RFC9260-ABORT-5

**The receiver ignores control chunks that follow an ABORT chunk in the packet.**

> "they MUST be placed before the ABORT chunk in the SCTP packet;
> otherwise, they will be ignored by the receiver." — §3.3.7, `rfc9260.txt:2061-2062`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with an ABORT chunk then a control chunk. Check that the receiver ignores the second chunk.

### RFC9260-ABORT-6

**An endpoint that receives an ABORT chunk with a format error, or with no TCB found, discards it silently.**

> "If an endpoint receives an ABORT chunk with a format error or no TCB
> is found, it MUST silently discard it.  Moreover, under any" — §3.3.7, `rfc9260.txt:2064-2065`

- Strength: must. Class: end-to-end.
- Check idea: Send a malformed ABORT chunk, and an ABORT chunk for an unknown association. Check that endpoint A sends no packet and keeps its associations.

### RFC9260-ABORT-7

**An endpoint that receives an ABORT chunk never answers it with an ABORT chunk.**

> "is found, it MUST silently discard it.  Moreover, under any
> circumstances, an endpoint that receives an ABORT chunk MUST NOT
> respond to that ABORT chunk by sending an ABORT chunk of its own." — §3.3.7, `rfc9260.txt:2065-2067`

- Strength: must not. Class: wire.
- Check idea: Send a valid ABORT chunk to endpoint A. Check that A sends no ABORT chunk.

### RFC9260-ABORT-8

**The Chunk Type of an ABORT chunk is 6.**

> "Type = 6" — §3.3.7, `rfc9260.txt:2072`

- Strength: description. Class: encoding.
- Check idea: Capture an ABORT chunk. Check that the Chunk Type is 6.

### RFC9260-ABORT-9

**The Chunk Flags field of an ABORT chunk is 8 bits wide: 7 reserved bits and the T bit.**

> "Chunk Flags: 8 bits
> Reserved: 7 bits" — §3.3.7, `rfc9260.txt:2079-2080`

- Strength: description. Class: encoding.
- Check idea: Capture an ABORT chunk. Check that the flags octet holds 7 reserved bits and the T bit as the lowest bit.

### RFC9260-ABORT-10

**The sender sets the 7 reserved bits to 0, and the receiver ignores them.**

> "Reserved: 7 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.7, `rfc9260.txt:2080-2081`

- Strength: description. Class: wire.
- Check idea: Capture an ABORT chunk. Check that the reserved bits are 0. Send one with the reserved bits set; check that it is handled as normal.

### RFC9260-ABORT-11

**The sender sets the T bit to 0 if the Verification Tag is the one the peer expects.**

> "T bit: 1 bit
> The T bit is set to 0 if the sender filled in the Verification
> Tag expected by the peer.  If the Verification Tag is" — §3.3.7, `rfc9260.txt:2083-2085`

- Strength: description. Class: wire.
- Check idea: Abort an association. Check that the ABORT chunk has the T bit 0 and the tag of the peer.

### RFC9260-ABORT-12

**The sender sets the T bit to 1 if it reflects the Verification Tag.**

> "Tag expected by the peer.  If the Verification Tag is
> reflected, the T bit MUST be set to 1.  Reflecting means that" — §3.3.7, `rfc9260.txt:2085-2086`

- Strength: must. Class: wire.
- Check idea: Send a packet with an unknown tag that needs an ABORT chunk reply. Check that the reply has the T bit 1 and the received tag.

### RFC9260-ABORT-13

**Reflecting means that the sent Verification Tag equals the received one.**

> "reflected, the T bit MUST be set to 1.  Reflecting means that
> the sent Verification Tag is the same as the received one." — §3.3.7, `rfc9260.txt:2086-2087`

- Strength: description. Class: wire.
- Check idea: Do the same stimulus. Check that the Verification Tag of the reply equals the Verification Tag of the received packet.

### RFC9260-ABORT-14

**The Length field of an ABORT chunk is 16 bits wide.**

> "Length: 16 bits (unsigned integer)" — §3.3.7, `rfc9260.txt:2089`

- Strength: description. Class: encoding.
- Check idea: Capture an ABORT chunk. Check that the field is 2 octets long.

### RFC9260-ABORT-15

**The sender sets Length to the size of the chunk in bytes, with the chunk header and all error causes.**

> "Set to the size of the chunk in bytes, including the chunk header
> and all the Error Cause fields present." — §3.3.7, `rfc9260.txt:2090-2091`

- Strength: description. Class: wire.
- Check idea: Capture an ABORT chunk with two error causes. Check that the length covers the header and both causes.

### RFC9260-ABORT-16

**An ABORT chunk holds zero or more error causes.**

> "zero or more Error Causes" — §3.3.7, `rfc9260.txt:2075`

- Strength: description. Class: encoding.
- Check idea: Capture an ABORT chunk with and without causes. Check that both forms are well formed.

## SHUT: SHUTDOWN, SHUTDOWN ACK and SHUTDOWN COMPLETE

### RFC9260-SHUT-1

**An endpoint uses the SHUTDOWN chunk to start a graceful close of the association.**

> "An endpoint in an association MUST use this chunk to initiate a
> graceful close of the association with its peer.  This chunk has the" — §3.3.8, `rfc9260.txt:2100-2101`

- Strength: must. Class: wire.
- Check idea: Request a graceful close at endpoint A. Check that A sends a SHUTDOWN chunk.

### RFC9260-SHUT-2

**The Chunk Type of a SHUTDOWN chunk is 7.**

> "Type = 7" — §3.3.8, `rfc9260.txt:2107`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN chunk. Check that the Chunk Type is 7.

### RFC9260-SHUT-3

**The sender sets the Chunk Flags of a SHUTDOWN chunk (8 bits) to 0, and the receiver ignores them.**

> "Chunk Flags: 8 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.8, `rfc9260.txt:2112-2113`

- Strength: description. Class: wire.
- Check idea: Capture a SHUTDOWN chunk. Check that the flags are 0. Send one with non-zero flags; check that it is handled as normal.

### RFC9260-SHUT-4

**The Length field of a SHUTDOWN chunk is 16 bits wide and has the value 8.**

> "Length = 8" — §3.3.8, `rfc9260.txt:2107`
> and
> "Length: 16 bits (unsigned integer)
> Indicates the length of the parameter.  Set to 8." — §3.3.8, `rfc9260.txt:2115-2116`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN chunk. Check that the length is 8 and the chunk has 8 octets.

### RFC9260-SHUT-5

**The Cumulative TSN Ack field of a SHUTDOWN chunk is 32 bits wide.**

> "Cumulative TSN Ack: 32 bits (unsigned integer)" — §3.3.8, `rfc9260.txt:2118`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN chunk. Check that the field is 4 octets long.

### RFC9260-SHUT-6

**The Cumulative TSN Ack of a SHUTDOWN chunk is the largest TSN such that it and all smaller TSNs are received.**

> "The largest TSN, such that all TSNs smaller than or equal to it
> have been received and the next one has not been received." — §3.3.8, `rfc9260.txt:2119-2120`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with TSN 1 to 5, then trigger a SHUTDOWN chunk. Check that the value is 5.

### RFC9260-SHUT-7

**A SHUTDOWN chunk has no Gap Ack Blocks, so it cannot acknowledge TSNs that arrive out of order.**

> "Note: Since the SHUTDOWN chunk does not contain Gap Ack Blocks, it
> cannot be used to acknowledge TSNs received out of order." — §3.3.8, `rfc9260.txt:2122-2124`

- Strength: description. Class: wire.
- Check idea: Receive data with a gap, then shut down. Check that the SHUTDOWN chunk acknowledges only up to the gap.

### RFC9260-SHUT-8

**The receiver of a SHUTDOWN chunk does not take the lack of a Gap Ack Block as a renege.**

> "Since the SHUTDOWN chunk does not contain Gap Ack Blocks, the
> receiver of the SHUTDOWN chunk MUST NOT interpret the lack of a Gap
> Ack Block as a renege.  (See Section 6.2 for information on
> reneging.)" — §3.3.8, `rfc9260.txt:2127-2130`

- Strength: must not. Class: end-to-end.
- Check idea: Send a SACK chunk with a Gap Ack Block, then a SHUTDOWN chunk with a lower Cumulative TSN Ack. Check that the data sender keeps the chunk as outstanding and not as reneged.

### RFC9260-SHUT-9

**The sender of a SHUTDOWN chunk may bundle a SACK chunk to show gaps in the received TSNs.**

> "The sender of the SHUTDOWN chunk MAY bundle a SACK chunk to indicate
> any gaps in the received TSNs." — §3.3.8, `rfc9260.txt:2132-2133`

- Strength: may. Class: wire.
- Check idea: Receive data with a gap, then shut down. If a SACK chunk is bundled, check that it shows the gap.

### RFC9260-SHUT-10

**An endpoint uses the SHUTDOWN ACK chunk to acknowledge a SHUTDOWN chunk at the end of the shutdown process.**

> "This chunk MUST be used to acknowledge the receipt of the SHUTDOWN
> chunk at the completion of the shutdown process; see Section 9.2 for" — §3.3.9, `rfc9260.txt:2137-2138`

- Strength: must. Class: wire.
- Check idea: Send a SHUTDOWN chunk with no outstanding data. Check that the endpoint sends a SHUTDOWN ACK chunk.

### RFC9260-SHUT-11

**The SHUTDOWN ACK chunk has no parameters.**

> "The SHUTDOWN ACK chunk has no parameters." — §3.3.9, `rfc9260.txt:2141`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN ACK chunk. Check that its length is 4.

### RFC9260-SHUT-12

**The Chunk Type of a SHUTDOWN ACK chunk is 8 and its Length is 4.**

> "Type = 8    |  Chunk Flags  |          Length = 4" — §3.3.9, `rfc9260.txt:2146`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN ACK chunk. Check that the type is 8 and the length is 4.

### RFC9260-SHUT-13

**The sender sets the Chunk Flags of a SHUTDOWN ACK chunk (8 bits) to 0, and the receiver ignores them.**

> "Chunk Flags: 8 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.9, `rfc9260.txt:2149-2150`

- Strength: description. Class: wire.
- Check idea: Capture a SHUTDOWN ACK chunk. Check that the flags are 0. Send one with non-zero flags; check that it is handled as normal.

### RFC9260-SHUT-14

**An endpoint uses the SHUTDOWN COMPLETE chunk to acknowledge a SHUTDOWN ACK chunk at the end of the shutdown process.**

> "This chunk MUST be used to acknowledge the receipt of the SHUTDOWN
> ACK chunk at the completion of the shutdown process; see Section 9.2
> for details." — §3.3.13, `rfc9260.txt:2532-2534`

- Strength: must. Class: wire.
- Check idea: Send a SHUTDOWN ACK chunk to an endpoint in the SHUTDOWN-SENT state. Check that it sends a SHUTDOWN COMPLETE chunk.

### RFC9260-SHUT-15

**The SHUTDOWN COMPLETE chunk has no parameters.**

> "The SHUTDOWN COMPLETE chunk has no parameters." — §3.3.13, `rfc9260.txt:2536`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN COMPLETE chunk. Check that its length is 4.

### RFC9260-SHUT-16

**The Chunk Type of a SHUTDOWN COMPLETE chunk is 14 and its Length is 4.**

> "Type = 14   |  Reserved   |T|          Length = 4" — §3.3.13, `rfc9260.txt:2541`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN COMPLETE chunk. Check that the type is 14 and the length is 4.

### RFC9260-SHUT-17

**The Chunk Flags field of a SHUTDOWN COMPLETE chunk is 8 bits wide: 7 reserved bits and the T bit.**

> "Chunk Flags: 8 bits
> Reserved: 7 bits" — §3.3.13, `rfc9260.txt:2544-2545`

- Strength: description. Class: encoding.
- Check idea: Capture a SHUTDOWN COMPLETE chunk. Check that the flags octet holds 7 reserved bits and the T bit as the lowest bit.

### RFC9260-SHUT-18

**The sender sets the 7 reserved bits to 0, and the receiver ignores them.**

> "Reserved: 7 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.13, `rfc9260.txt:2545-2546`

- Strength: description. Class: wire.
- Check idea: Capture a SHUTDOWN COMPLETE chunk. Check that the reserved bits are 0. Send one with these bits set; check that it is handled as normal.

### RFC9260-SHUT-19

**The sender sets the T bit to 0 if the Verification Tag is the one the peer expects.**

> "T bit: 1 bit
> The T bit is set to 0 if the sender filled in the Verification
> Tag expected by the peer.  If the Verification Tag is" — §3.3.13, `rfc9260.txt:2548-2550`

- Strength: description. Class: wire.
- Check idea: Complete a graceful shutdown. Check that the SHUTDOWN COMPLETE chunk has T bit 0 and the tag of the peer.

### RFC9260-SHUT-20

**The sender sets the T bit to 1 if it reflects the Verification Tag.**

> "Tag expected by the peer.  If the Verification Tag is
> reflected, the T bit MUST be set to 1.  Reflecting means that" — §3.3.13, `rfc9260.txt:2550-2551`

- Strength: must. Class: wire.
- Check idea: Send a SHUTDOWN ACK chunk for an unknown association. Check that the SHUTDOWN COMPLETE reply has the T bit 1 and the received tag.

### RFC9260-SHUT-21

**Reflecting means that the sent Verification Tag equals the received one.**

> "reflected, the T bit MUST be set to 1.  Reflecting means that
> the sent Verification Tag is the same as the received one." — §3.3.13, `rfc9260.txt:2551-2552`

- Strength: description. Class: wire.
- Check idea: Do the same stimulus. Check that the Verification Tag of the reply equals the Verification Tag of the received packet.

## ERR: The ERROR chunk and the error causes

### RFC9260-ERR-1

**An endpoint sends an ERROR chunk to tell its peer about certain error conditions.**

> "An endpoint sends this chunk to its peer endpoint to notify it of
> certain error conditions.  It contains one or more error causes.  An" — §3.3.10, `rfc9260.txt:2154-2155`

- Strength: description. Class: wire.
- Check idea: Send a DATA chunk for a nonexistent stream. Check that endpoint A sends an ERROR chunk.

### RFC9260-ERR-2

**An ERROR chunk holds one or more error causes.**

> "It contains one or more error causes." — §3.3.10, `rfc9260.txt:2155`
> and
> "one or more Error Causes" — §3.3.10, `rfc9260.txt:2166`

- Strength: description. Class: encoding.
- Check idea: Capture an ERROR chunk. Check that it holds at least one error cause.

### RFC9260-ERR-3

**An Operation Error is not fatal in itself, but the corresponding error cause may go in an ABORT chunk to report a fatal condition.**

> "certain error conditions.  It contains one or more error causes.  An
> Operation Error is not considered fatal in and of itself, but the
> corresponding error cause MAY be used with an ABORT chunk to report a
> fatal condition.  An ERROR chunk has the following format:" — §3.3.10, `rfc9260.txt:2155-2158`

- Strength: may. Class: error-signal.
- Check idea: Trigger a fatal condition. Check that the ABORT chunk may carry the same cause as the ERROR chunk would.

### RFC9260-ERR-4

**The Chunk Type of an ERROR chunk is 9.**

> "Type = 9" — §3.3.10, `rfc9260.txt:2163`

- Strength: description. Class: encoding.
- Check idea: Capture an ERROR chunk. Check that the Chunk Type is 9.

### RFC9260-ERR-5

**The sender sets the Chunk Flags of an ERROR chunk (8 bits) to 0, and the receiver ignores them.**

> "Chunk Flags: 8 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.10, `rfc9260.txt:2170-2171`

- Strength: description. Class: wire.
- Check idea: Capture an ERROR chunk. Check that the flags are 0. Send one with non-zero flags; check that it is handled as normal.

### RFC9260-ERR-6

**The Length field of an ERROR chunk is 16 bits wide.**

> "Length: 16 bits (unsigned integer)" — §3.3.10, `rfc9260.txt:2173`

- Strength: description. Class: encoding.
- Check idea: Capture an ERROR chunk. Check that the field is 2 octets long.

### RFC9260-ERR-7

**The sender sets Length to the size of the chunk in bytes, with the chunk header and all error causes.**

> "Set to the size of the chunk in bytes, including the chunk header
> and all the Error Cause fields present." — §3.3.10, `rfc9260.txt:2174-2175`

- Strength: description. Class: wire.
- Check idea: Capture an ERROR chunk with two causes. Check that the length covers the header and both causes.

### RFC9260-ERR-8

**An error cause has the format of a variable-length parameter: Cause Code, Cause Length and Cause-Specific Information.**

> "Error causes are defined as variable-length parameters using the
> format described in Section 3.2.1, that is:" — §3.3.10, `rfc9260.txt:2177-2178`
> and
> "|          Cause Code           |         Cause Length          |
> +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
> /                  Cause-Specific Information                   /" — §3.3.10, `rfc9260.txt:2183-2185`

- Strength: description. Class: encoding.
- Check idea: Capture an error cause. Check that it has this layout and is padded to a multiple of 4 octets in the chunk.

### RFC9260-ERR-9

**The Cause Code field is 16 bits wide and defines the type of the error condition.**

> "Cause Code: 16 bits (unsigned integer)
> Defines the type of error conditions being reported." — §3.3.10, `rfc9260.txt:2189-2190`

- Strength: description. Class: encoding.
- Check idea: Capture an error cause. Check that the code is 2 octets long and has a value from 1 to 13.

### RFC9260-ERR-10

**The Cause Length field is 16 bits wide.**

> "Cause Length: 16 bits (unsigned integer)" — §3.3.10, `rfc9260.txt:2224`

- Strength: description. Class: encoding.
- Check idea: Capture an error cause. Check that the field is 2 octets long.

### RFC9260-ERR-11

**The sender sets Cause Length to the size of the error cause in bytes, with the Cause Code, Cause Length and Cause-Specific Information.**

> "Set to the size of the parameter in bytes, including the Cause
> Code, Cause Length, and Cause-Specific Information fields." — §3.3.10, `rfc9260.txt:2225-2226`

- Strength: description. Class: wire.
- Check idea: Capture an error cause. Check that the length equals the size of the cause without padding.

### RFC9260-ERR-12

**The Cause-Specific Information field has variable length and carries the details of the error.**

> "Cause-Specific Information: variable length
> This field carries the details of the error condition." — §3.3.10, `rfc9260.txt:2228-2229`

- Strength: description. Class: encoding.
- Check idea: Capture error causes of different types. Check that the details follow the Cause Length field.

### RFC9260-ERR-13

**The Invalid Stream Identifier cause tells that the endpoint received a DATA chunk on a nonexistent stream.**

> "Indicates that the endpoint received a DATA chunk sent using a
> nonexistent stream." — §3.3.10.1, `rfc9260.txt:2237-2238`

- Strength: description. Class: error-signal.
- Check idea: Send a DATA chunk with a Stream Identifier above the maximum. Check that the reply holds this cause.

### RFC9260-ERR-14

**The Cause Code of Invalid Stream Identifier is 1 and the Cause Length is 8.**

> "Cause Code = 1         |       Cause Length = 8" — §3.3.10.1, `rfc9260.txt:2243`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 1 and the length is 8.

### RFC9260-ERR-15

**The Stream Identifier field is 16 bits wide and holds the Stream Identifier of the DATA chunk received in error.**

> "Stream Identifier: 16 bits (unsigned integer)
> Contains the Stream Identifier of the DATA chunk received in
> error." — §3.3.10.1, `rfc9260.txt:2248-2250`

- Strength: description. Class: error-signal.
- Check idea: Send a DATA chunk with Stream Identifier S on a nonexistent stream. Check that the cause holds S.

### RFC9260-ERR-16

**The Reserved field is 16 bits wide. The sender sets it to 0, and the receiver ignores it.**

> "Reserved: 16 bits
> This field is reserved.  It is set to all 0's on transmit and
> ignored on receipt." — §3.3.10.1, `rfc9260.txt:2252-2254`

- Strength: description. Class: wire.
- Check idea: Capture this cause. Check that the field is 0. Send it with a non-zero field; check that it is handled as normal.

### RFC9260-ERR-17

**The Missing Mandatory Parameter cause tells that one or more mandatory TLV parameters are missing in a received INIT or INIT ACK chunk.**

> "Indicates that one or more mandatory TLV parameters are missing in a
> received INIT or INIT ACK chunk." — §3.3.10.2, `rfc9260.txt:2258-2259`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with no mandatory parameter. Check that the reply holds this cause.

### RFC9260-ERR-18

**The Cause Code of Missing Mandatory Parameter is 2 and the Cause Length is 8 plus N times 2.**

> "Cause Code = 2         |   Cause Length = 8 + N * 2" — §3.3.10.2, `rfc9260.txt:2264`

- Strength: description. Class: encoding.
- Check idea: Capture this cause with N missing parameters. Check that the code is 2 and the length is 8 + 2N.

### RFC9260-ERR-19

**The Number of missing params field is 32 bits wide and holds the number of parameter types in the cause.**

> "Number of Missing params: 32 bits (unsigned integer)
> This field contains the number of parameters contained in the
> Cause-Specific Information field." — §3.3.10.2, `rfc9260.txt:2273-2275`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the field is 4 octets long and equals the number of type fields.

### RFC9260-ERR-20

**Each Missing Param Type field is 16 bits wide and holds the number of a missing mandatory parameter.**

> "Missing Param Type: 16 bits (unsigned integer)
> Each field will contain the missing mandatory parameter number." — §3.3.10.2, `rfc9260.txt:2277-2278`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with parameter type T missing. Check that the cause lists T.

### RFC9260-ERR-21

**The Stale Cookie cause tells that a valid State Cookie has expired.**

> "Indicates the receipt of a valid State Cookie that has expired." — §3.3.10.3, `rfc9260.txt:2282`

- Strength: description. Class: error-signal.
- Check idea: Return a COOKIE ECHO chunk after the cookie lifetime. Check that the reply holds this cause.

### RFC9260-ERR-22

**The Cause Code of Stale Cookie is 3 and the Cause Length is 8.**

> "Cause Code = 3         |       Cause Length = 8" — §3.3.10.3, `rfc9260.txt:2287`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 3 and the length is 8.

### RFC9260-ERR-23

**The Measure of Staleness field is 32 bits wide. It holds the difference, rounded up in microseconds, between the current time and the expiry time of the cookie.**

> "Measure of Staleness: 32 bits (unsigned integer)
> This field contains the difference, rounded up in microseconds,
> between the current time and the time the State Cookie expired." — §3.3.10.3, `rfc9260.txt:2292-2294`

- Strength: description. Class: error-signal.
- Check idea: Return a cookie a known time after its expiry. Check that the field matches that time in microseconds.

### RFC9260-ERR-24

**The sender of this cause may report how long past expiry the cookie is, with a non-zero value.**

> "The sender of this error cause MAY choose to report how long past
> expiration the State Cookie is by including a non-zero value in
> the Measure of Staleness field.  If the sender does not wish to" — §3.3.10.3, `rfc9260.txt:2296-2298`

- Strength: may. Class: error-signal.
- Check idea: Return an expired cookie. Check that the field is a non-zero time or 0.

### RFC9260-ERR-25

**If the sender does not report the staleness, it sets the field to 0.**

> "the Measure of Staleness field.  If the sender does not wish to
> provide the Measure of Staleness, it SHOULD set this field to the
> value of zero." — §3.3.10.3, `rfc9260.txt:2298-2300`

- Strength: should. Class: error-signal.
- Check idea: Return an expired cookie to an endpoint that does not report staleness. Check that the field is 0.

### RFC9260-ERR-26

**The Out of Resource cause tells that the sender is out of resource. It is usually sent with or within an ABORT chunk.**

> "Indicates that the sender is out of resource.  This is usually sent
> in combination with or within an ABORT chunk." — §3.3.10.4, `rfc9260.txt:2304-2305`

- Strength: description. Class: error-signal.
- Check idea: Exhaust the resources of endpoint Z, then send an INIT chunk. Check that the reply holds this cause.

### RFC9260-ERR-27

**The Cause Code of Out of Resource is 4 and the Cause Length is 4.**

> "Cause Code = 4         |       Cause Length = 4" — §3.3.10.4, `rfc9260.txt:2310`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 4 and the length is 4.

### RFC9260-ERR-28

**The Unresolvable Address cause tells that the sender cannot resolve an address parameter, for example for an unsupported address type. It is usually sent with or within an ABORT chunk.**

> "Indicates that the sender is not able to resolve the specified
> address parameter (e.g., type of address is not supported by the
> sender).  This is usually sent in combination with or within an ABORT
> chunk." — §3.3.10.5, `rfc9260.txt:2315-2318`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with an address of an unsupported type. Check that the reply holds this cause.

### RFC9260-ERR-29

**The Cause Code of Unresolvable Address is 5.**

> "Cause Code = 5" — §3.3.10.5, `rfc9260.txt:2323`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 5.

### RFC9260-ERR-30

**The Unresolvable Address field has variable length and holds the complete TLV of the address or host name parameter that cannot be resolved.**

> "Unresolvable Address: variable length
> The Unresolvable Address field contains the complete Type, Length,
> and Value of the address parameter (or Host Name parameter) that
> contains the unresolvable address or host name." — §3.3.10.5, `rfc9260.txt:2329-2332`

- Strength: description. Class: error-signal.
- Check idea: Do the same stimulus. Check that the field is an exact copy of the address parameter.

### RFC9260-ERR-31

**The Unrecognized Chunk Type cause goes to the originator of a chunk that the receiver does not understand, when the upper bits of the Chunk Type are 01 or 11.**

> "This error cause is returned to the originator of the chunk if the
> receiver does not understand the chunk and the upper bits of the
> 'Chunk Type' are set to 01 or 11." — §3.3.10.6, `rfc9260.txt:2336-2338`

- Strength: description. Class: error-signal.
- Check idea: Send a chunk of an unknown type with upper bits 01. Check that an ERROR chunk with this cause comes back.

### RFC9260-ERR-32

**The Cause Code of Unrecognized Chunk Type is 6.**

> "Cause Code = 6" — §3.3.10.6, `rfc9260.txt:2343`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 6.

### RFC9260-ERR-33

**The Unrecognized Chunk field has variable length and holds the unrecognized chunk with its Chunk Type, Chunk Flags and Chunk Length.**

> "Unrecognized Chunk: variable length
> The Unrecognized Chunk field contains the unrecognized chunk from
> the SCTP packet complete with Chunk Type, Chunk Flags, and Chunk
> Length." — §3.3.10.6, `rfc9260.txt:2349-2352`

- Strength: description. Class: error-signal.
- Check idea: Send an unknown chunk. Check that the cause holds an exact copy of it.

### RFC9260-ERR-34

**The Invalid Mandatory Parameter cause goes to the originator of an INIT or INIT ACK chunk that has a mandatory parameter with an invalid value.**

> "This error cause is returned to the originator of an INIT or INIT ACK
> chunk when one of the mandatory parameters is set to an invalid
> value." — §3.3.10.7, `rfc9260.txt:2356-2358`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with an invalid mandatory parameter. Check that the reply holds this cause.

### RFC9260-ERR-35

**The Cause Code of Invalid Mandatory Parameter is 7 and the Cause Length is 4.**

> "Cause Code = 7         |       Cause Length = 4" — §3.3.10.7, `rfc9260.txt:2363`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 7 and the length is 4.

### RFC9260-ERR-36

**The Unrecognized Parameters cause goes to the originator of an INIT ACK chunk when the receiver does not recognize one or more optional TLV parameters.**

> "This error cause is returned to the originator of the INIT ACK chunk
> if the receiver does not recognize one or more Optional TLV
> parameters in the INIT ACK chunk." — §3.3.10.8, `rfc9260.txt:2368-2370`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT ACK chunk with an unrecognized optional parameter that is reported. Check that an ERROR chunk with this cause comes back.

### RFC9260-ERR-37

**The Cause Code of Unrecognized Parameters is 8.**

> "Cause Code = 8" — §3.3.10.8, `rfc9260.txt:2375`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 8.

### RFC9260-ERR-38

**The Unrecognized Parameters field has variable length and holds the unrecognized parameters copied from the INIT ACK chunk with their TLV.**

> "Unrecognized Parameters: variable length
> The Unrecognized Parameters field contains the unrecognized
> parameters copied from the INIT ACK chunk complete with TLV.  This
> error cause is normally contained in an ERROR chunk bundled with" — §3.3.10.8, `rfc9260.txt:2381-2384`

- Strength: description. Class: error-signal.
- Check idea: Do the same stimulus. Check that the cause holds exact copies of the parameters.

### RFC9260-ERR-39

**This cause is normally in an ERROR chunk bundled with the COOKIE ECHO chunk, when the sender wishes to report unrecognized parameters.**

> "error cause is normally contained in an ERROR chunk bundled with
> the COOKIE ECHO chunk when responding to the INIT ACK chunk, when
> the sender of the COOKIE ECHO chunk wishes to report unrecognized
> parameters." — §3.3.10.8, `rfc9260.txt:2384-2387`

- Strength: description. Class: wire.
- Check idea: Do the same stimulus. Check that the ERROR chunk is in the same packet as the COOKIE ECHO chunk.

### RFC9260-ERR-40

**The No User Data cause goes to the originator of a DATA chunk that has no user data.**

> "This error cause is returned to the originator of a DATA chunk if a
> received DATA chunk has no user data." — §3.3.10.9, `rfc9260.txt:2391-2392`

- Strength: description. Class: error-signal.
- Check idea: Send a DATA chunk with an empty User Data field. Check that the reply holds this cause.

### RFC9260-ERR-41

**The Cause Code of No User Data is 9 and the Cause Length is 8.**

> "Cause Code = 9         |       Cause Length = 8" — §3.3.10.9, `rfc9260.txt:2397`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 9 and the length is 8.

### RFC9260-ERR-42

**The TSN field is 32 bits wide and holds the TSN of the DATA chunk that has no user data.**

> "TSN: 32 bits (unsigned integer)
> This parameter contains the TSN of the DATA chunk received with no
> User Data field." — §3.3.10.9, `rfc9260.txt:2402-2404`

- Strength: description. Class: error-signal.
- Check idea: Send a DATA chunk with TSN T and no data. Check that the cause holds T.

### RFC9260-ERR-43

**This cause is normally returned in an ABORT chunk.**

> "This cause code is normally returned in an ABORT chunk (see
> Section 6.2)." — §3.3.10.9, `rfc9260.txt:2406-2407`

- Strength: description. Class: wire.
- Check idea: Do the same stimulus. Check that the cause is in an ABORT chunk.

### RFC9260-ERR-44

**The Cookie Received While Shutting Down cause tells that a COOKIE ECHO chunk arrived in the SHUTDOWN-ACK-SENT state. It is usually in an ERROR chunk bundled with the retransmitted SHUTDOWN ACK chunk.**

> "A COOKIE ECHO chunk was received while the endpoint was in the
> SHUTDOWN-ACK-SENT state.  This error is usually returned in an ERROR
> chunk bundled with the retransmitted SHUTDOWN ACK chunk." — §3.3.10.10, `rfc9260.txt:2411-2413`

- Strength: description. Class: error-signal.
- Check idea: Send a COOKIE ECHO chunk to an endpoint in the SHUTDOWN-ACK-SENT state. Check that the reply holds this cause.

### RFC9260-ERR-45

**The Cause Code of Cookie Received While Shutting Down is 10 and the Cause Length is 4.**

> "Cause Code = 10        |       Cause Length = 4" — §3.3.10.10, `rfc9260.txt:2418`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 10 and the length is 4.

### RFC9260-ERR-46

**The Restart of an Association with New Addresses cause tells that an INIT chunk on an existing association added addresses. It lists the new addresses and is normally part of an ABORT chunk that refuses the INIT chunk.**

> "An INIT chunk was received on an existing association.  But the INIT
> chunk added addresses to the association that were previously not
> part of the association.  The new addresses are listed in the error
> cause.  This error cause is normally sent as part of an ABORT chunk
> refusing the INIT chunk (see Section 5.2)." — §3.3.10.11, `rfc9260.txt:2423-2427`

- Strength: description. Class: error-signal.
- Check idea: Send an INIT chunk with a new address to an existing association. Check that an ABORT chunk with this cause lists the new address.

### RFC9260-ERR-47

**The Cause Code of Restart of an Association with New Addresses is 11.**

> "Cause Code = 11" — §3.3.10.11, `rfc9260.txt:2432`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 11.

### RFC9260-ERR-48

**Each New Address TLV is an exact copy of the new TLV from the INIT chunk, with Parameter Type and Parameter Length.**

> "Note: Each New Address TLV is an exact copy of the TLV that was found
> in the INIT chunk that was new, including the Parameter Type and the
> Parameter Length." — §3.3.10.11, `rfc9260.txt:2438-2440`

- Strength: description. Class: error-signal.
- Check idea: Do the same stimulus. Check that each listed TLV equals the TLV of the INIT chunk.

### RFC9260-ERR-49

**The User-Initiated Abort cause may be in an ABORT chunk that the sender sends because of an upper-layer request.**

> "This error cause MAY be included in ABORT chunks that are sent
> because of an upper-layer request.  The upper layer can specify an" — §3.3.10.12, `rfc9260.txt:2444-2445`

- Strength: may. Class: error-signal.
- Check idea: Abort an association from the upper layer with a reason. Check that the ABORT chunk may hold this cause.

### RFC9260-ERR-50

**The upper layer can give an Upper Layer Abort Reason that SCTP carries unchanged. The peer may deliver it to its upper layer.**

> "because of an upper-layer request.  The upper layer can specify an
> Upper Layer Abort Reason that is transported by SCTP transparently
> and MAY be delivered to the upper-layer protocol at the peer." — §3.3.10.12, `rfc9260.txt:2445-2447`

- Strength: may. Class: end-to-end.
- Check idea: Abort with a known reason. Check that the reason bytes in the cause equal the given bytes.

### RFC9260-ERR-51

**The Cause Code of User-Initiated Abort is 12.**

> "Cause Code = 12" — §3.3.10.12, `rfc9260.txt:2452`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 12.

### RFC9260-ERR-52

**The Protocol Violation cause may be in an ABORT chunk that the sender sends because it detects a protocol violation of the peer that no other cause covers.**

> "This error cause MAY be included in ABORT chunks that are sent
> because an SCTP endpoint detects a protocol violation of the peer
> that is not covered by the error causes described in Sections
> 3.3.10.1 - 3.3.10.12.  An implementation MAY provide additional" — §3.3.10.13, `rfc9260.txt:2460-2463`

- Strength: may. Class: error-signal.
- Check idea: Send a protocol violation that has no own cause. Check that the ABORT chunk may hold this cause.

### RFC9260-ERR-53

**An implementation may add information about the kind of protocol violation.**

> "3.3.10.1 - 3.3.10.12.  An implementation MAY provide additional
> information specifying what kind of protocol violation has been
> detected." — §3.3.10.13, `rfc9260.txt:2463-2465`

- Strength: may. Class: error-signal.
- Check idea: Do the same stimulus. If the cause holds extra bytes, check that they are in the Additional Information field.

### RFC9260-ERR-54

**The Cause Code of Protocol Violation is 13.**

> "Cause Code = 13" — §3.3.10.13, `rfc9260.txt:2470`

- Strength: description. Class: encoding.
- Check idea: Capture this cause. Check that the code is 13.

## COOKIE: COOKIE ECHO and COOKIE ACK

### RFC9260-COOKIE-1

**The COOKIE ECHO chunk is used only during the initialization of an association.**

> "This chunk is used only during the initialization of an association." — §3.3.11, `rfc9260.txt:2478`

- Strength: description. Class: wire.
- Check idea: Capture a whole association life. Check that COOKIE ECHO chunks occur only in the setup.

### RFC9260-COOKIE-2

**The initiator sends the COOKIE ECHO chunk to its peer to complete the initialization.**

> "This chunk is used only during the initialization of an association.
> It is sent by the initiator of an association to its peer to complete
> the initialization process.  This chunk MUST precede any DATA chunk" — §3.3.11, `rfc9260.txt:2478-2480`

- Strength: description. Class: wire.
- Check idea: Send an INIT ACK chunk to endpoint A. Check that A sends a COOKIE ECHO chunk.

### RFC9260-COOKIE-3

**The COOKIE ECHO chunk comes before any DATA chunk that the sender sends in the association.**

> "the initialization process.  This chunk MUST precede any DATA chunk
> sent within the association but MAY be bundled with one or more DATA" — §3.3.11, `rfc9260.txt:2480-2481`

- Strength: must. Class: wire.
- Check idea: Queue data at the initiator. Check that the COOKIE ECHO chunk is in the first packet, before any DATA chunk.

### RFC9260-COOKIE-4

**The sender may bundle the COOKIE ECHO chunk with one or more DATA chunks in one packet.**

> "sent within the association but MAY be bundled with one or more DATA
> chunks in the same packet." — §3.3.11, `rfc9260.txt:2481-2482`

- Strength: may. Class: wire.
- Check idea: Queue small data at the initiator. If the first packet holds DATA chunks, check that the COOKIE ECHO chunk is first.

### RFC9260-COOKIE-5

**The Chunk Type of a COOKIE ECHO chunk is 10.**

> "Type = 10" — §3.3.11, `rfc9260.txt:2487`

- Strength: description. Class: encoding.
- Check idea: Capture a COOKIE ECHO chunk. Check that the Chunk Type is 10.

### RFC9260-COOKIE-6

**The sender sets the Chunk Flags of a COOKIE ECHO chunk (8 bits) to 0, and the receiver ignores them.**

> "Chunk Flags: 8 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.11, `rfc9260.txt:2493-2494`

- Strength: description. Class: wire.
- Check idea: Capture a COOKIE ECHO chunk. Check that the flags are 0. Send one with non-zero flags; check that it is handled as normal.

### RFC9260-COOKIE-7

**The Length field of a COOKIE ECHO chunk is 16 bits wide.**

> "Length: 16 bits (unsigned integer)" — §3.3.11, `rfc9260.txt:2496`

- Strength: description. Class: encoding.
- Check idea: Capture a COOKIE ECHO chunk. Check that the field is 2 octets long.

### RFC9260-COOKIE-8

**The sender sets Length to the size of the chunk in bytes: the 4 bytes of the chunk header and the size of the cookie.**

> "Set to the size of the chunk in bytes, including the 4 bytes of
> the chunk header and the size of the cookie." — §3.3.11, `rfc9260.txt:2497-2498`

- Strength: description. Class: wire.
- Check idea: Capture a COOKIE ECHO chunk. Check that the length is 4 plus the cookie size.

### RFC9260-COOKIE-9

**The Cookie field has variable size.**

> "Cookie: variable size" — §3.3.11, `rfc9260.txt:2500`

- Strength: description. Class: encoding.
- Check idea: Capture two COOKIE ECHO chunks with different cookies. Check that the cookie fills the chunk value.

### RFC9260-COOKIE-10

**The Cookie field holds the exact cookie from the State Cookie parameter of the INIT ACK chunk.**

> "This field MUST contain the exact cookie received in the State
> Cookie parameter from the previous INIT ACK chunk." — §3.3.11, `rfc9260.txt:2501-2502`

- Strength: must. Class: wire.
- Check idea: Capture an INIT ACK chunk and the next COOKIE ECHO chunk. Check that the cookie bytes are equal.

### RFC9260-COOKIE-11

**An implementation makes the cookie as small as possible.**

> "An implementation SHOULD make the cookie as small as possible to
> ensure interoperability." — §3.3.11, `rfc9260.txt:2504-2505`

- Strength: should. Class: wire.
- Check idea: Capture the State Cookie of an endpoint. Check that its size has no unused padding and is far below the path MTU.

### RFC9260-COOKIE-12

**The data of the State Cookie value is the chunk value of the COOKIE ECHO chunk. The COOKIE ECHO chunk has no State Cookie parameter.**

> "Note: A Cookie Echo does not contain a State Cookie parameter;
> instead, the data within the State Cookie's Parameter Value
> becomes the data within the Cookie Echo's Chunk Value.  This
> allows an implementation to change only the first 2 bytes of the
> State Cookie parameter to become a COOKIE ECHO chunk." — §3.3.11, `rfc9260.txt:2507-2511`

- Strength: description. Class: encoding.
- Check idea: Compare the INIT ACK parameter and the COOKIE ECHO chunk. Check that the chunk value equals the parameter value, with the other type and the same length field rule.

### RFC9260-COOKIE-13

**The COOKIE ACK chunk is used only during the initialization of an association.**

> "This chunk is used only during the initialization of an association." — §3.3.12, `rfc9260.txt:2515`

- Strength: description. Class: wire.
- Check idea: Capture a whole association life. Check that COOKIE ACK chunks occur only in the setup.

### RFC9260-COOKIE-14

**The receiver of a COOKIE ECHO chunk sends a COOKIE ACK chunk to acknowledge it.**

> "It is used to acknowledge the receipt of a COOKIE ECHO chunk.  This" — §3.3.12, `rfc9260.txt:2516`

- Strength: description. Class: wire.
- Check idea: Send a valid COOKIE ECHO chunk to endpoint Z. Check that Z sends a COOKIE ACK chunk.

### RFC9260-COOKIE-15

**The COOKIE ACK chunk comes before any DATA or SACK chunk that the sender sends in the association.**

> "chunk MUST precede any DATA or SACK chunk sent within the association
> but MAY be bundled with one or more DATA chunks or SACK chunk's in" — §3.3.12, `rfc9260.txt:2517-2518`

- Strength: must. Class: wire.
- Check idea: Send a COOKIE ECHO chunk with a DATA chunk. Check that the COOKIE ACK chunk is before the SACK chunk and any DATA chunk.

### RFC9260-COOKIE-16

**The sender may bundle the COOKIE ACK chunk with DATA chunks or SACK chunks in one packet.**

> "but MAY be bundled with one or more DATA chunks or SACK chunk's in
> the same SCTP packet." — §3.3.12, `rfc9260.txt:2518-2519`

- Strength: may. Class: wire.
- Check idea: Do the same stimulus. If the reply packet holds more chunks, check that the COOKIE ACK chunk is first.

### RFC9260-COOKIE-17

**The Chunk Type of a COOKIE ACK chunk is 11 and its Length is 4.**

> "Type = 11   |  Chunk Flags  |          Length = 4" — §3.3.12, `rfc9260.txt:2524`

- Strength: description. Class: encoding.
- Check idea: Capture a COOKIE ACK chunk. Check that the type is 11 and the length is 4.

### RFC9260-COOKIE-18

**The sender sets the Chunk Flags of a COOKIE ACK chunk (8 bits) to 0, and the receiver ignores them.**

> "Chunk Flags: 8 bits
> Set to 0 on transmit and ignored on receipt." — §3.3.12, `rfc9260.txt:2527-2528`

- Strength: description. Class: wire.
- Check idea: Capture a COOKIE ACK chunk. Check that the flags are 0. Send one with non-zero flags; check that it is handled as normal.

## STATE: The association state diagram

### RFC9260-STATE-1

**In any state, an endpoint that receives an ABORT chunk deletes its TCB and goes to CLOSED.**

> "(from any state)" — §4, `rfc9260.txt:2582-2586`
> and "receive ABORT" — §4, `rfc9260.txt:2582-2586`
> and "delete TCB" — §4, `rfc9260.txt:2582-2586`

- Strength: description. Class: internal.
- Check idea: Endpoint A holds an association in a given state. Endpoint Z sends an ABORT chunk. Check that endpoint A deletes the TCB and the association does not exist.

### RFC9260-STATE-2

**In any state, an endpoint that gets an [ABORT] user primitive sends an ABORT chunk, deletes its TCB and goes to CLOSED.**

> "(from any state)" — §4, `rfc9260.txt:2582-2586`
> and "[ABORT]" — §4, `rfc9260.txt:2582-2586`
> and "send ABORT" — §4, `rfc9260.txt:2582-2586`
> and "delete TCB" — §4, `rfc9260.txt:2582-2586`

- Strength: description. Class: wire.
- Check idea: Endpoint A holds an association in a given state. The user of endpoint A requests ABORT. Check that endpoint A sends an ABORT chunk and the association does not exist afterwards.

### RFC9260-STATE-3

**In the CLOSED state, an endpoint that receives an INIT chunk generates a State Cookie, sends an INIT ACK chunk and stays in CLOSED.**

> "receive INIT" — §4, `rfc9260.txt:2582-2587`
> and "generate State Cookie" — §4, `rfc9260.txt:2582-2587`
> and "send INIT ACK" — §4, `rfc9260.txt:2582-2587`

- Strength: description. Class: wire.
- Check idea: Endpoint Z has no association. Endpoint A sends an INIT chunk. Check that endpoint Z sends an INIT ACK chunk with a State Cookie and keeps no state for the association.

### RFC9260-STATE-4

**In the CLOSED state, an [ASSOCIATE] primitive makes the endpoint create a TCB, send an INIT chunk, start the T1-init timer and enter COOKIE-WAIT.**

> "[ASSOCIATE]" — §4, `rfc9260.txt:2590-2598`
> and "create TCB" — §4, `rfc9260.txt:2590-2598`
> and "send INIT" — §4, `rfc9260.txt:2590-2598`
> and "start T1-init timer" — §4, `rfc9260.txt:2590-2598`

- Strength: description. Class: wire.
- Check idea: Endpoint A has no association. The user of endpoint A requests ASSOCIATE. Check that endpoint A sends an INIT chunk and that the T1-init timer retransmits it if no answer comes.

### RFC9260-STATE-5

**In the CLOSED state, an endpoint that receives a valid COOKIE ECHO chunk creates a TCB, sends a COOKIE ACK chunk and enters ESTABLISHED.**

> "receive valid" — §4, `rfc9260.txt:2594-2598`
> and "COOKIE ECHO" — §4, `rfc9260.txt:2594-2598`
> and "create TCB" — §4, `rfc9260.txt:2594-2598`
> and "send COOKIE ACK" — §4, `rfc9260.txt:2594-2598`

- Strength: description. Class: wire.
- Check idea: Endpoint Z has no association. Endpoint A sends a COOKIE ECHO chunk with a valid State Cookie. Check that endpoint Z sends a COOKIE ACK chunk and accepts DATA chunks.

### RFC9260-STATE-6

**In the COOKIE-WAIT state, an endpoint that receives an INIT ACK chunk sends a COOKIE ECHO chunk, stops the T1-init timer, starts the T1-cookie timer and enters COOKIE-ECHOED.**

> "receive INIT ACK" — §4, `rfc9260.txt:2600-2607`
> and "send COOKIE ECHO" — §4, `rfc9260.txt:2600-2607`
> and "stop T1-init timer" — §4, `rfc9260.txt:2600-2607`
> and "start T1-cookie timer" — §4, `rfc9260.txt:2600-2607`
> and "COOKIE-ECHOED" — §4, `rfc9260.txt:2600-2607`

- Strength: description. Class: wire.
- Check idea: Endpoint A has sent an INIT chunk. Endpoint Z answers with an INIT ACK chunk. Check that endpoint A sends a COOKIE ECHO chunk and does not retransmit the INIT chunk afterwards.

### RFC9260-STATE-7

**In the COOKIE-ECHOED state, an endpoint that receives a COOKIE ACK chunk stops the T1-cookie timer and enters ESTABLISHED.**

> "receive COOKIE ACK" — §4, `rfc9260.txt:2610-2615`
> and "stop T1-cookie timer" — §4, `rfc9260.txt:2610-2615`
> and "ESTABLISHED" — §4, `rfc9260.txt:2610-2615`

- Strength: description. Class: internal.
- Check idea: Endpoint A has sent a COOKIE ECHO chunk. Endpoint Z sends a COOKIE ACK chunk. Check that endpoint A does not retransmit the COOKIE ECHO chunk and sends user data.

### RFC9260-STATE-8

**In the ESTABLISHED state, a [SHUTDOWN] primitive makes the endpoint check its outstanding DATA chunks and enter SHUTDOWN-PENDING.**

> "[SHUTDOWN]" — §4, `rfc9260.txt:2620-2626`
> and "check outstanding" — §4, `rfc9260.txt:2620-2626`
> and "SHUTDOWN-PENDING" — §4, `rfc9260.txt:2620-2626`

- Strength: description. Class: internal.
- Check idea: Endpoint A holds an association with outstanding DATA chunks. The user of endpoint A requests SHUTDOWN. Check that endpoint A does not send a SHUTDOWN chunk until all DATA chunks are acknowledged.

### RFC9260-STATE-9

**In the SHUTDOWN-PENDING state, an endpoint with no more outstanding DATA chunks sends a SHUTDOWN chunk, starts the T2-shutdown timer and enters SHUTDOWN-SENT.**

> "No more outstanding" — §4, `rfc9260.txt:2630-2636`
> and "send SHUTDOWN" — §4, `rfc9260.txt:2630-2636`
> and "start T2-shutdown timer" — §4, `rfc9260.txt:2630-2636`
> and "SHUTDOWN-SENT" — §4, `rfc9260.txt:2630-2636`

- Strength: description. Class: wire.
- Check idea: Endpoint A is in SHUTDOWN-PENDING. Endpoint Z acknowledges the last DATA chunk. Check that endpoint A sends a SHUTDOWN chunk and retransmits it when the T2-shutdown timer expires.

### RFC9260-STATE-10

**In the ESTABLISHED state, an endpoint that receives a SHUTDOWN chunk checks its outstanding DATA chunks and enters SHUTDOWN-RECEIVED.**

> "receive SHUTDOWN" — §4, `rfc9260.txt:2626-2636`
> and "check outstanding" — §4, `rfc9260.txt:2626-2636`
> and "SHUTDOWN-RECEIVED" — §4, `rfc9260.txt:2626-2636`

- Strength: description. Class: internal.
- Check idea: Endpoint Z holds an association. Endpoint A sends a SHUTDOWN chunk. Check that endpoint Z stops accepting new send requests and sends its queued data.

### RFC9260-STATE-11

**In the SHUTDOWN-SENT state, an endpoint that receives a SHUTDOWN ACK chunk stops the T2-shutdown timer, sends a SHUTDOWN COMPLETE chunk, deletes its TCB and goes to CLOSED.**

> "receive SHUTDOWN ACK" — §4, `rfc9260.txt:2639-2643`
> and "stop T2-shutdown timer" — §4, `rfc9260.txt:2639-2643`
> and "send SHUTDOWN COMPLETE" — §4, `rfc9260.txt:2639-2643`
> and "delete TCB" — §4, `rfc9260.txt:2639-2643`

- Strength: description. Class: wire.
- Check idea: Endpoint A has sent a SHUTDOWN chunk. Endpoint Z sends a SHUTDOWN ACK chunk. Check that endpoint A sends a SHUTDOWN COMPLETE chunk and the association does not exist.

### RFC9260-STATE-12

**In the SHUTDOWN-SENT state, an endpoint that receives a SHUTDOWN chunk sends a SHUTDOWN ACK chunk, starts the T2-shutdown timer and enters SHUTDOWN-ACK-SENT.**

> "receive SHUTDOWN" — §4, `rfc9260.txt:2647-2650`
> and "send SHUTDOWN ACK" — §4, `rfc9260.txt:2647-2650`
> and "start T2-shutdown timer" — §4, `rfc9260.txt:2647-2650`

- Strength: description. Class: wire.
- Check idea: Endpoint A has sent a SHUTDOWN chunk. Endpoint Z sends a SHUTDOWN chunk too. Check that endpoint A sends a SHUTDOWN ACK chunk and retransmits it when the T2-shutdown timer expires.

### RFC9260-STATE-13

**In the SHUTDOWN-RECEIVED state, an endpoint with no more outstanding DATA chunks sends a SHUTDOWN ACK chunk, starts the T2-shutdown timer and enters SHUTDOWN-ACK-SENT.**

> "No more outstanding" — §4, `rfc9260.txt:2644-2647`
> and "send SHUTDOWN ACK" — §4, `rfc9260.txt:2644-2647`
> and "start T2-shutdown timer" — §4, `rfc9260.txt:2644-2647`

- Strength: description. Class: wire.
- Check idea: Endpoint Z has received a SHUTDOWN chunk. Endpoint Z sends and gets acknowledged all queued data. Check that endpoint Z then sends a SHUTDOWN ACK chunk.

### RFC9260-STATE-14

**In the SHUTDOWN-ACK-SENT state, an endpoint that receives a SHUTDOWN COMPLETE chunk stops the T2-shutdown timer, deletes its TCB and goes to CLOSED (case A).**

> "receive SHUTDOWN COMPLETE" — §4, `rfc9260.txt:2657-2661`
> and "stop T2-shutdown timer" — §4, `rfc9260.txt:2657-2661`
> and "delete TCB" — §4, `rfc9260.txt:2657-2661`

- Strength: description. Class: internal.
- Check idea: Endpoint Z has sent a SHUTDOWN ACK chunk. Endpoint A sends a SHUTDOWN COMPLETE chunk. Check that endpoint Z does not retransmit the SHUTDOWN ACK chunk and the association does not exist.

### RFC9260-STATE-15

**In the SHUTDOWN-ACK-SENT state, an endpoint that receives a SHUTDOWN ACK chunk stops the T2-shutdown timer, sends a SHUTDOWN COMPLETE chunk, deletes its TCB and goes to CLOSED (case B).**

> "receive SHUTDOWN ACK" — §4, `rfc9260.txt:2663-2668`
> and "stop T2-shutdown timer" — §4, `rfc9260.txt:2663-2668`
> and "send SHUTDOWN COMPLETE" — §4, `rfc9260.txt:2663-2668`
> and "delete TCB" — §4, `rfc9260.txt:2663-2668`

- Strength: description. Class: wire.
- Check idea: Endpoint Z has sent a SHUTDOWN ACK chunk. Endpoint A sends a SHUTDOWN ACK chunk. Check that endpoint Z sends a SHUTDOWN COMPLETE chunk and the association does not exist.

### RFC9260-STATE-16

**A receiver silently discards a packet with a COOKIE ECHO chunk whose State Cookie fails the integrity check.**

> "1)  If the State Cookie in the received COOKIE ECHO chunk is invalid
>     (i.e., failed to pass the integrity check), the receiver MUST
>     silently discard the packet.  Or, if the received State Cookie is" — §4, `rfc9260.txt:2678-2680`

- Strength: must. Class: end-to-end.
- Check idea: Endpoint A sends a COOKIE ECHO chunk with a State Cookie that has a changed byte. Check that endpoint Z sends no chunk in reply and creates no association.

### RFC9260-STATE-17

**A receiver sends an ERROR chunk when the State Cookie in a COOKIE ECHO chunk is expired, and stays in CLOSED.**

> "silently discard the packet.  Or, if the received State Cookie is
> expired (see Section 5.1.5), the receiver MUST send back an ERROR
> chunk.  In either case, the receiver stays in the CLOSED state." — §4, `rfc9260.txt:2680-2682`

- Strength: must. Class: error-signal.
- Check idea: Endpoint A sends a COOKIE ECHO chunk after the cookie lifespan. Check that endpoint Z sends an ERROR chunk and has no association.

### RFC9260-STATE-18

**When the T1-init timer expires in COOKIE-WAIT, the endpoint retransmits the INIT chunk, restarts the timer and stays in COOKIE-WAIT.**

> "2)  If the T1-init timer expires, the endpoint MUST retransmit the
>     INIT chunk and restart the T1-init timer.  The endpoint stays in
>     the COOKIE-WAIT state.  This MUST be repeated up to" — §4, `rfc9260.txt:2684-2686`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends an INIT chunk and gets no answer. Check that endpoint A sends the INIT chunk again at each T1-init expiry.

### RFC9260-STATE-19

**After Max.Init.Retransmits repeats, the endpoint aborts the initialization and reports the error to the SCTP user.**

> "the COOKIE-WAIT state.  This MUST be repeated up to
> 'Max.Init.Retransmits' times.  After that, the endpoint MUST
> abort the initialization process and report the error to the SCTP
> user." — §4, `rfc9260.txt:2686-2689`

- Strength: must. Class: error-signal.
- Check idea: Endpoint Z never answers an INIT chunk. Check that endpoint A stops after Max.Init.Retransmits retransmissions and reports failure to its user.

### RFC9260-STATE-20

**When the T1-cookie timer expires in COOKIE-ECHOED, the endpoint retransmits the COOKIE ECHO chunk, restarts the timer and stays in COOKIE-ECHOED.**

> "3)  If the T1-cookie timer expires, the endpoint MUST retransmit
>     COOKIE ECHO chunk and restart the T1-cookie timer.  The endpoint
>     stays in the COOKIE-ECHOED state.  This MUST be repeated up to" — §4, `rfc9260.txt:2691-2693`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends a COOKIE ECHO chunk and gets no COOKIE ACK chunk. Check that endpoint A sends the COOKIE ECHO chunk again at each T1-cookie expiry.

### RFC9260-STATE-21

**After Max.Init.Retransmits repeats of the COOKIE ECHO chunk, the endpoint aborts the initialization and reports the error to the SCTP user.**

> "stays in the COOKIE-ECHOED state.  This MUST be repeated up to
> 'Max.Init.Retransmits' times.  After that, the endpoint MUST
> abort the initialization process and report the error to the SCTP
> user." — §4, `rfc9260.txt:2693-2696`

- Strength: must. Class: error-signal.
- Check idea: Endpoint Z never sends a COOKIE ACK chunk. Check that endpoint A stops after Max.Init.Retransmits retransmissions and reports failure to its user.

### RFC9260-STATE-22

**In the SHUTDOWN-SENT state, the endpoint acknowledges received DATA chunks without delay.**

> "4)  In the SHUTDOWN-SENT state, the endpoint MUST acknowledge any
>     received DATA chunks without delay." — §4, `rfc9260.txt:2698-2699`

- Strength: must. Class: wire.
- Check idea: Endpoint A is in SHUTDOWN-SENT. Endpoint Z sends a DATA chunk. Check that endpoint A sends a SACK chunk at once, with no delayed-SACK wait.

### RFC9260-STATE-23

**In the SHUTDOWN-RECEIVED state, the endpoint does not accept new send requests from its SCTP user.**

> "5)  In the SHUTDOWN-RECEIVED state, the endpoint MUST NOT accept any
>     new send requests from its SCTP user." — §4, `rfc9260.txt:2701-2702`

- Strength: must not. Class: end-to-end.
- Check idea: Endpoint Z is in SHUTDOWN-RECEIVED. The user of endpoint Z requests a new send. Check that endpoint Z rejects the request and sends no new DATA chunk.

### RFC9260-STATE-24

**In the SHUTDOWN-RECEIVED state, the endpoint transmits or retransmits queued data and leaves the state when all queued data is transmitted.**

> "6)  In the SHUTDOWN-RECEIVED state, the endpoint MUST transmit or
>     retransmit data and leave this state when all data in queue is
>     transmitted." — §4, `rfc9260.txt:2704-2706`

- Strength: must. Class: wire.
- Check idea: Endpoint Z is in SHUTDOWN-RECEIVED with queued data. Check that endpoint Z sends and retransmits the data and then sends a SHUTDOWN ACK chunk.

### RFC9260-STATE-25

**In the SHUTDOWN-ACK-SENT state, the endpoint does not accept new send requests from its SCTP user.**

> "7)  In the SHUTDOWN-ACK-SENT state, the endpoint MUST NOT accept any
>     new send requests from its SCTP user." — §4, `rfc9260.txt:2708-2709`

- Strength: must not. Class: end-to-end.
- Check idea: Endpoint Z is in SHUTDOWN-ACK-SENT. The user of endpoint Z requests a new send. Check that endpoint Z rejects the request and sends no DATA chunk.

## ASSOC: Normal establishment of an association, and stream parameters

### RFC9260-ASSOC-1

**Two endpoints complete the initialization process before the first data transmission.**

> "Before the first data transmission can take place from one SCTP
> endpoint ("A") to another SCTP endpoint ("Z"), the two endpoints MUST
> complete an initialization process in order to set up an SCTP
> association between them." — §5, `rfc9260.txt:2716-2719`

- Strength: must. Class: wire.
- Check idea: Endpoint A wants to send data to endpoint Z. Check that no DATA chunk leaves endpoint A before the INIT, INIT ACK, COOKIE ECHO and COOKIE ACK exchange is complete.

### RFC9260-ASSOC-2

**The SCTP user uses the ASSOCIATE primitive to initialize an association to another endpoint.**

> "The SCTP user at an endpoint can use the ASSOCIATE primitive to
> initialize an SCTP association to another SCTP endpoint." — §5, `rfc9260.txt:2721-2722`

- Strength: description. Class: internal.
- Check idea: The user of endpoint A requests ASSOCIATE to endpoint Z. Check that endpoint A sends an INIT chunk to endpoint Z.

### RFC9260-ASSOC-3

**An association can open implicitly when the initiating endpoint sends first user data. The initiating endpoint then assumes default values for the INIT parameters.**

> "Implementation Note: From an SCTP user's point of view, an
> association might be implicitly opened, without an ASSOCIATE
> primitive (see Section 11.1.2) being invoked, by the initiating
> endpoint's sending of the first user data to the destination
> endpoint.  The initiating SCTP will assume default values for all
> mandatory and optional parameters for the INIT/INIT ACK chunk." — §5, `rfc9260.txt:2724-2729`

- Strength: description. Class: wire.
- Check idea: The user of endpoint A sends data with no ASSOCIATE request. Check that endpoint A sends an INIT chunk with default parameter values.

### RFC9260-ASSOC-4

**After the association is established, unidirectional streams are open for data transfer on both ends.**

> "Once the association is established, unidirectional streams are open
> for data transfer on both ends (see Section 5.1.1)." — §5, `rfc9260.txt:2731-2732`

- Strength: description. Class: internal.
- Check idea: Establish an association. Check that each endpoint sends DATA chunks on the streams in its outbound range.

### RFC9260-ASSOC-5

**Endpoint A builds a TCB and sends an INIT chunk to endpoint Z.**

> "A)  "A" first builds a TCB and sends an INIT chunk to "Z".  In the
>     INIT chunk, "A" MUST provide its Verification Tag (Tag_A) in the" — §5.1, `rfc9260.txt:2740-2741`

- Strength: description. Class: wire.
- Check idea: The user of endpoint A requests ASSOCIATE. Check that endpoint A sends one INIT chunk in a packet of its own.

### RFC9260-ASSOC-6

**Endpoint A puts its Verification Tag Tag_A in the Initiate Tag field of the INIT chunk.**

> "INIT chunk, "A" MUST provide its Verification Tag (Tag_A) in the
> Initiate Tag field.  Tag_A SHOULD be a random number in the range" — §5.1, `rfc9260.txt:2741-2742`

- Strength: must. Class: wire.
- Check idea: Observe the INIT chunk of endpoint A. Check that the Initiate Tag is not 0 and equals the tag that endpoint A expects in later packets.

### RFC9260-ASSOC-7

**Endpoint A selects Tag_A as a random number in the range 1 to 4294967295.**

> "Initiate Tag field.  Tag_A SHOULD be a random number in the range
> of 1 to 4294967295 (see Section 5.3.1 for Tag value selection)." — §5.1, `rfc9260.txt:2742-2743`

- Strength: should. Class: wire.
- Check idea: Start many associations at endpoint A. Check that every Initiate Tag is in the range 1 to 4294967295 and that the values vary.

### RFC9260-ASSOC-8

**After it sends the INIT chunk, endpoint A starts the T1-init timer and enters COOKIE-WAIT.**

> "After sending the INIT chunk, "A" starts the T1-init timer and
> enters the COOKIE-WAIT state." — §5.1, `rfc9260.txt:2744-2745`

- Strength: description. Class: internal.
- Check idea: Endpoint Z does not answer. Check that endpoint A retransmits the INIT chunk when the T1-init timer expires.

### RFC9260-ASSOC-9

**Endpoint Z responds immediately to an INIT chunk with an INIT ACK chunk.**

> "B)  "Z" responds immediately with an INIT ACK chunk.  The destination" — §5.1, `rfc9260.txt:2747`

- Strength: description. Class: wire.
- Check idea: Endpoint A sends a valid INIT chunk. Check that endpoint Z sends an INIT ACK chunk with no delay.

### RFC9260-ASSOC-10

**The destination IP address of the INIT ACK chunk is the source IP address of the INIT chunk that it answers.**

> "B)  "Z" responds immediately with an INIT ACK chunk.  The destination
>     IP address of the INIT ACK chunk MUST be set to the source IP
>     address of the INIT chunk to which this INIT ACK chunk is
>     responding.  In the response, besides filling in other" — §5.1, `rfc9260.txt:2747-2750`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends an INIT chunk from one of its addresses. Check that the INIT ACK packet has this address as destination.

### RFC9260-ASSOC-11

**Endpoint Z sets the Verification Tag of the INIT ACK packet to Tag_A and puts its own tag Tag_Z in the Initiate Tag field.**

> "responding.  In the response, besides filling in other
> parameters, "Z" MUST set the Verification Tag field to Tag_A and
> also provide its own Verification Tag (Tag_Z) in the Initiate Tag
> field." — §5.1, `rfc9260.txt:2750-2753`

- Strength: must. Class: wire.
- Check idea: Observe the INIT ACK chunk. Check that the Verification Tag equals the Initiate Tag of the INIT chunk and the Initiate Tag is Tag_Z.

### RFC9260-ASSOC-12

**Endpoint Z generates a State Cookie and sends it with the INIT ACK chunk.**

> "Moreover, "Z" MUST generate and send along with the INIT ACK
> chunk a State Cookie.  See Section 5.1.3 for State Cookie
> generation." — §5.1, `rfc9260.txt:2755-2757`

- Strength: must. Class: wire.
- Check idea: Observe the INIT ACK chunk. Check that it holds a State Cookie parameter.

### RFC9260-ASSOC-13

**After endpoint Z sends an INIT ACK chunk with a State Cookie, it allocates no resources and keeps no state for the new association.**

> "After sending an INIT ACK chunk with the State Cookie parameter,
> "Z" MUST NOT allocate any resources or keep any states for the
> new association.  Otherwise, "Z" will be vulnerable to resource
> attacks." — §5.1, `rfc9260.txt:2759-2762`

- Strength: must not. Class: internal.
- Check idea: Endpoint A sends an INIT chunk and does not continue. Check that endpoint Z holds no TCB for the association.

### RFC9260-ASSOC-14

**When endpoint A receives the INIT ACK chunk, it stops the T1-init timer and leaves COOKIE-WAIT.**

> "C)  Upon reception of the INIT ACK chunk from "Z", "A" stops the
>     T1-init timer and leaves the COOKIE-WAIT state.  "A" then sends" — §5.1, `rfc9260.txt:2764-2765`

- Strength: description. Class: internal.
- Check idea: Endpoint Z sends an INIT ACK chunk. Check that endpoint A does not retransmit the INIT chunk afterwards.

### RFC9260-ASSOC-15

**Endpoint A sends the State Cookie from the INIT ACK chunk in a COOKIE ECHO chunk, starts the T1-cookie timer and enters COOKIE-ECHOED.**

> "T1-init timer and leaves the COOKIE-WAIT state.  "A" then sends
> the State Cookie received in the INIT ACK chunk in a COOKIE ECHO
> chunk, starts the T1-cookie timer, and enters the COOKIE-ECHOED
> state." — §5.1, `rfc9260.txt:2765-2768`

- Strength: description. Class: wire.
- Check idea: Observe the COOKIE ECHO chunk. Check that its cookie is the State Cookie of the INIT ACK chunk and that it is retransmitted at T1-cookie expiry.

### RFC9260-ASSOC-16

**Endpoint A may bundle pending DATA chunks with the COOKIE ECHO chunk. The COOKIE ECHO chunk is the first chunk in the packet.**

> "The COOKIE ECHO chunk MAY be bundled with any pending outbound
> DATA chunks, but it MUST be the first chunk in the packet and,
> until the COOKIE ACK chunk is returned, the sender MUST NOT send" — §5.1, `rfc9260.txt:2770-2772`

- Strength: may. Class: wire.
- Check idea: The user of endpoint A has pending data. Check that a packet with the COOKIE ECHO chunk, if bundled, holds the COOKIE ECHO chunk first.

### RFC9260-ASSOC-17

**Until the COOKIE ACK chunk arrives, the sender sends no other packets to the peer.**

> "until the COOKIE ACK chunk is returned, the sender MUST NOT send
> any other packets to the peer." — §5.1, `rfc9260.txt:2772-2773`

- Strength: must not. Class: wire.
- Check idea: Endpoint Z delays the COOKIE ACK chunk. Check that endpoint A sends only COOKIE ECHO retransmissions and no other packet.

### RFC9260-ASSOC-18

**Endpoint Z replies to a COOKIE ECHO chunk with a COOKIE ACK chunk after it builds a TCB and enters ESTABLISHED.**

> "D)  Upon reception of the COOKIE ECHO chunk, endpoint "Z" replies
>     with a COOKIE ACK chunk after building a TCB and moving to the
>     ESTABLISHED state.  A COOKIE ACK chunk MAY be bundled with any" — §5.1, `rfc9260.txt:2775-2777`

- Strength: description. Class: wire.
- Check idea: Endpoint A sends a valid COOKIE ECHO chunk. Check that endpoint Z sends a COOKIE ACK chunk and then accepts DATA chunks.

### RFC9260-ASSOC-19

**A COOKIE ACK chunk may be bundled with pending DATA or SACK chunks, but the COOKIE ACK chunk is the first chunk in the packet.**

> "ESTABLISHED state.  A COOKIE ACK chunk MAY be bundled with any
> pending DATA chunks (and/or SACK chunks), but the COOKIE ACK
> chunk MUST be the first chunk in the packet." — §5.1, `rfc9260.txt:2777-2779`

- Strength: may. Class: wire.
- Check idea: Endpoint Z has pending data. Check that every packet with a COOKIE ACK chunk and other chunks holds the COOKIE ACK chunk first.

### RFC9260-ASSOC-20

**An implementation can send the COMMUNICATION UP notification to its user when it receives a valid COOKIE ECHO chunk.**

> "Implementation Note: An implementation can choose to send the
> COMMUNICATION UP notification to the SCTP user upon reception of
> a valid COOKIE ECHO chunk." — §5.1, `rfc9260.txt:2781-2783`

- Strength: description. Class: internal.
- Check idea: Endpoint A sends a valid COOKIE ECHO chunk. Check when the user of endpoint Z gets COMMUNICATION UP.

### RFC9260-ASSOC-21

**On receipt of the COOKIE ACK chunk, endpoint A moves from COOKIE-ECHOED to ESTABLISHED and stops the T1-cookie timer.**

> "E)  Upon reception of the COOKIE ACK chunk, endpoint "A" moves from
>     the COOKIE-ECHOED state to the ESTABLISHED state, stopping the
>     T1-cookie timer.  It can also notify its ULP about the successful" — §5.1, `rfc9260.txt:2785-2787`

- Strength: description. Class: internal.
- Check idea: Endpoint Z sends a COOKIE ACK chunk. Check that endpoint A sends no COOKIE ECHO retransmission and accepts user data.

### RFC9260-ASSOC-22

**Endpoint A can notify its upper layer with a COMMUNICATION UP notification when the association is established.**

> "T1-cookie timer.  It can also notify its ULP about the successful
> establishment of the association with a COMMUNICATION UP
> notification (see Section 11)." — §5.1, `rfc9260.txt:2787-2789`

- Strength: description. Class: internal.
- Check idea: Complete the setup. Check that the user of endpoint A gets COMMUNICATION UP.

### RFC9260-ASSOC-23

**An INIT or INIT ACK chunk is not bundled with any other chunk. It is the only chunk in its packet.**

> "An INIT or INIT ACK chunk MUST NOT be bundled with any other chunk.
> They MUST be the only chunks present in the SCTP packets that carry
> them." — §5.1, `rfc9260.txt:2791-2793`

- Strength: must not. Class: wire.
- Check idea: Observe all INIT and INIT ACK packets. Check that each holds exactly one chunk.

### RFC9260-ASSOC-24

**An endpoint sends the INIT ACK chunk to the IP address from which it received the INIT chunk.**

> "An endpoint MUST send the INIT ACK chunk to the IP address from which
> it received the INIT chunk." — §5.1, `rfc9260.txt:2795-2796`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends an INIT chunk from one of several addresses. Check that the INIT ACK packet goes to that address.

### RFC9260-ASSOC-25

**The T1-init and T1-cookie timers follow the same rules as the retransmission timer in Section 6.3.**

> "The T1-init timer and T1-cookie timer SHOULD follow the same rules
> given in Section 6.3.  If the application provided multiple IP" — §5.1, `rfc9260.txt:2798-2799`

- Strength: should. Class: wire.
- Check idea: Endpoint Z does not answer. Check that the INIT retransmission interval doubles as the RTO rules require.

### RFC9260-ASSOC-26

**If the application gives several peer addresses, the endpoint keeps a T1-init and a T1-cookie timer for each peer address.**

> "given in Section 6.3.  If the application provided multiple IP
> addresses of the peer, there SHOULD be a T1-init and T1-cookie timer
> for each address of the peer.  Retransmissions of INIT chunks and" — §5.1, `rfc9260.txt:2799-2801`

- Strength: should. Class: internal.
- Check idea: Give endpoint A several addresses of endpoint Z. Check that endpoint A runs a separate timer for each address.

### RFC9260-ASSOC-27

**Retransmissions of INIT and COOKIE ECHO chunks use all addresses of the peer, as retransmissions of DATA chunks do.**

> "for each address of the peer.  Retransmissions of INIT chunks and
> COOKIE ECHO chunks SHOULD use all addresses of the peer similar to
> retransmissions of DATA chunks." — §5.1, `rfc9260.txt:2801-2803`

- Strength: should. Class: wire.
- Check idea: Endpoint Z does not answer. Check that the retransmitted INIT chunks go to different addresses of endpoint Z.

### RFC9260-ASSOC-28

**An endpoint that decides not to establish an association responds to the INIT, INIT ACK or COOKIE ECHO chunk with an ABORT chunk.**

> "If an endpoint receives an INIT, INIT ACK, or COOKIE ECHO chunk but
> decides not to establish the new association due to missing mandatory
> parameters in the received INIT or INIT ACK chunk, invalid parameter
> values, or lack of local resources, it SHOULD respond with an ABORT" — §5.1, `rfc9260.txt:2805-2808`

- Strength: should. Class: wire.
- Check idea: Endpoint A sends an INIT chunk with a missing mandatory parameter. Check that endpoint Z sends an ABORT chunk.

### RFC9260-ASSOC-29

**The ABORT chunk holds an error cause that names the reason, for example the type of the missing mandatory parameter.**

> "values, or lack of local resources, it SHOULD respond with an ABORT
> chunk.  It SHOULD also specify the cause of abort, such as the type
> of the missing mandatory parameters, etc., by including an error
> cause in the ABORT chunk.  The Verification Tag field in the common" — §5.1, `rfc9260.txt:2808-2811`

- Strength: should. Class: error-signal.
- Check idea: Endpoint A sends an INIT chunk with a missing mandatory parameter. Check that the ABORT chunk has a Missing Mandatory Parameter error cause.

### RFC9260-ASSOC-30

**The Verification Tag of the packet with this ABORT chunk equals the Initiate Tag of the INIT or INIT ACK chunk that it answers.**

> "cause in the ABORT chunk.  The Verification Tag field in the common
> header of the outbound SCTP packet containing the ABORT chunk MUST be
> set to the Initiate Tag value of the received INIT or INIT ACK chunk
> this ABORT chunk is responding to." — §5.1, `rfc9260.txt:2811-2814`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends a rejected INIT chunk. Check that the ABORT packet has the Initiate Tag of that INIT chunk as Verification Tag.

### RFC9260-ASSOC-31

**A COOKIE ECHO chunk that fails the integrity check is not an invalid mandatory parameter and gets the special handling of Section 5.1.5.**

> "Note that a COOKIE ECHO chunk that does not pass the integrity check
> is not considered an 'invalid mandatory parameter' and requires
> special handling; see Section 5.1.5." — §5.1, `rfc9260.txt:2816-2818`

- Strength: description. Class: end-to-end.
- Check idea: Endpoint A sends a COOKIE ECHO chunk with a bad MAC. Check that endpoint Z sends no ABORT chunk.

### RFC9260-ASSOC-32

**After the first DATA chunk of an association, the endpoint responds at once with a SACK chunk.**

> "After the reception of the first DATA chunk in an association, the
> endpoint MUST immediately respond with a SACK chunk to acknowledge
> the DATA chunk.  Subsequent acknowledgements SHOULD be done as" — §5.1, `rfc9260.txt:2820-2822`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends the first DATA chunk. Check that endpoint Z sends a SACK chunk at once.

### RFC9260-ASSOC-33

**The endpoint sends later acknowledgements as Section 6.2 describes.**

> "the DATA chunk.  Subsequent acknowledgements SHOULD be done as
> described in Section 6.2." — §5.1, `rfc9260.txt:2822-2823`

- Strength: should. Class: wire.
- Check idea: Endpoint A sends more DATA chunks. Check that endpoint Z acknowledges as the delayed-SACK rules require.

### RFC9260-ASSOC-34

**When it creates the TCB, each endpoint sets its Cumulative TSN Ack Point to its transmitted Initial TSN minus one.**

> "When the TCB is created, each endpoint MUST set its internal
> Cumulative TSN Ack Point to the value of its transmitted Initial TSN
> minus one." — §5.1, `rfc9260.txt:2825-2827`

- Strength: must. Class: internal.
- Check idea: Establish an association. Check that the first SACK chunk of the peer after the first DATA chunk acknowledges the Initial TSN.

### RFC9260-ASSOC-35

**The sender of an INIT or INIT ACK chunk states the number of outbound streams it wants and the maximum inbound streams it accepts.**

> "In the INIT and INIT ACK chunks, the sender of the chunk MUST
> indicate the number of outbound streams (OS) it wishes to have in the
> association, as well as the maximum inbound streams (MIS) it will
> accept from the other endpoint." — §5.1.1, `rfc9260.txt:2834-2837`

- Strength: must. Class: wire.
- Check idea: Observe the INIT and INIT ACK chunks. Check that each carries the Number of Outbound Streams and Number of Inbound Streams fields.

### RFC9260-ASSOC-36

**If the peer MIS is less than the local OS, the endpoint uses MIS outbound streams.**

> "After receiving the stream configuration information from the other
> side, each endpoint MUST perform the following check: If the peer's
> MIS is less than the endpoint's OS, meaning that the peer is
> incapable of supporting all the outbound streams the endpoint wants
> to configure, the endpoint MUST use MIS outbound streams and MAY
> report any shortage to the upper layer.  The upper layer can then" — §5.1.1, `rfc9260.txt:2839-2844`

- Strength: must. Class: internal.
- Check idea: Endpoint Z advertises a MIS lower than the OS of endpoint A. Check that endpoint A sends on no stream above MIS minus 1.

### RFC9260-ASSOC-37

**The endpoint can report a shortage of streams to its upper layer.**

> "to configure, the endpoint MUST use MIS outbound streams and MAY
> report any shortage to the upper layer.  The upper layer can then" — §5.1.1, `rfc9260.txt:2843-2844`

- Strength: may. Class: internal.
- Check idea: Run the case with MIS less than OS. Check whether the user of endpoint A gets a report.

### RFC9260-ASSOC-38

**The upper layer can abort the association if the shortage of streams is not acceptable.**

> "report any shortage to the upper layer.  The upper layer can then
> choose to abort the association if the resource shortage is
> unacceptable." — §5.1.1, `rfc9260.txt:2844-2846`

- Strength: description. Class: internal.
- Check idea: Run the case with MIS less than OS. The user of endpoint A requests ABORT. Check that endpoint A sends an ABORT chunk.

### RFC9260-ASSOC-39

**After initialization, the valid outbound stream identifier range of an endpoint is 0 to min(local OS, remote MIS) minus 1.**

> "After the association is initialized, the valid outbound stream
> identifier range for either endpoint MUST be 0 to min(local OS,
> remote MIS) - 1." — §5.1.1, `rfc9260.txt:2848-2850`

- Strength: must. Class: internal.
- Check idea: The user of endpoint A sends on a stream equal to min(OS, MIS). Check that endpoint A rejects the request. Send on min(OS, MIS) minus 1 and check that it accepts.

## ADDR: Address parameters

### RFC9260-ADDR-1

**If the received INIT or INIT ACK chunk has no address parameters, the endpoint records the source IP address and the SCTP source port as the only destination transport address of the peer.**

> "A)  If there are no address parameters present in the received INIT
>     or INIT ACK chunk, the endpoint MUST take the source IP address
>     from which the chunk arrives and record it, in combination with
>     the SCTP Source Port Number, as the only destination transport
>     address for this peer." — §5.1.2, `rfc9260.txt:2858-2862`

- Strength: must. Class: internal.
- Check idea: Endpoint A sends an INIT chunk with no address parameters. Check that endpoint Z sends all later packets to the source address and port of the INIT packet.

### RFC9260-ADDR-2

**If the INIT or INIT ACK chunk has a Host Name Address parameter, the endpoint sends an ABORT chunk at once.**

> "B)  If there is a Host Name Address parameter present in the received
>     INIT or INIT ACK chunk, the endpoint MUST immediately send an
>     ABORT chunk and MAY include an "Unresolvable Address" error cause" — §5.1.2, `rfc9260.txt:2864-2866`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends an INIT chunk with a Host Name Address parameter. Check that endpoint Z sends an ABORT chunk and no INIT ACK chunk.

### RFC9260-ADDR-3

**The ABORT chunk can include an Unresolvable Address error cause.**

> "ABORT chunk and MAY include an "Unresolvable Address" error cause
> to its peer.  The ABORT chunk SHOULD be sent to the source IP" — §5.1.2, `rfc9260.txt:2866-2867`

- Strength: may. Class: error-signal.
- Check idea: Repeat the Host Name Address case. Check whether the ABORT chunk holds an Unresolvable Address error cause.

### RFC9260-ADDR-4

**The endpoint sends this ABORT chunk to the source IP address of the last packet from the peer.**

> "to its peer.  The ABORT chunk SHOULD be sent to the source IP
> address from which the last peer packet was received." — §5.1.2, `rfc9260.txt:2867-2868`

- Strength: should. Class: wire.
- Check idea: Repeat the Host Name Address case. Check that the ABORT packet goes to the source address of the INIT packet.

### RFC9260-ADDR-5

**If the chunk has only IPv4 or IPv6 addresses, the receiver records the transport addresses from the chunk and the source IP address of the packet, each combined with the SCTP source port.**

> "C)  If there are only IPv4/IPv6 addresses present in the received
>     INIT or INIT ACK chunk, the receiver MUST derive and record all
>     the transport addresses from the received chunk AND the source IP
>     address that sent the INIT or INIT ACK chunk.  The transport
>     addresses are derived by the combination of SCTP Source Port
>     Number (from the common header) and the IP Address parameter(s)
>     carried in the INIT or INIT ACK chunk and the source IP address
>     of the IP datagram.  The receiver SHOULD use only these transport" — §5.1.2, `rfc9260.txt:2870-2877`

- Strength: must. Class: internal.
- Check idea: Endpoint A sends an INIT chunk with two address parameters from a third source address. Check that endpoint Z can send packets to all three addresses.

### RFC9260-ADDR-6

**The receiver uses only these transport addresses as destinations for later packets.**

> "of the IP datagram.  The receiver SHOULD use only these transport
> addresses as destination transport addresses when sending
> subsequent packets to its peer." — §5.1.2, `rfc9260.txt:2877-2879`

- Strength: should. Class: wire.
- Check idea: Endpoint A sends an INIT chunk with address parameters. Check that endpoint Z sends no packet to an address outside the recorded set.

### RFC9260-ADDR-7

**An INIT or INIT ACK chunk belongs to an existing or forming association if any valid address parameter in it identifies an existing TCB.**

> "D)  An INIT or INIT ACK chunk MUST be treated as belonging to an
>     already established association (or one in the process of being
>     established) if the use of any of the valid address parameters
>     contained within the chunk would identify an existing TCB." — §5.1.2, `rfc9260.txt:2881-2884`

- Strength: must. Class: internal.
- Check idea: Endpoint A holds an association with endpoint Z. Send an INIT chunk with a new port pair but one known address. Check that endpoint Z handles it as for an existing association.

### RFC9260-ADDR-8

**After the endpoint derives all transport addresses, it selects one of them as the initial primary path.**

> "After all transport addresses are derived from the INIT or INIT ACK
> chunk using the above rules, the endpoint selects one of the
> transport addresses as the initial primary path." — §5.1.2, `rfc9260.txt:2892-2894`

- Strength: description. Class: internal.
- Check idea: Complete a setup with several addresses. Check that endpoint A sends the first DATA chunk to one address of the derived set.

### RFC9260-ADDR-9

**The packet with the INIT ACK chunk goes to the source address of the packet with the INIT chunk.**

> "The packet containing the INIT ACK chunk MUST be sent to the source
> address of the packet containing the INIT chunk." — §5.1.2, `rfc9260.txt:2896-2897`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends an INIT chunk with several address parameters. Check that the INIT ACK packet goes to the source address of the INIT packet.

### RFC9260-ADDR-10

**The sender of an INIT chunk can include a Supported Address Types parameter to say which address types it accepts.**

> "The sender of INIT chunks MAY include a 'Supported Address Types'
> parameter in the INIT chunk to indicate what types of addresses are
> acceptable." — §5.1.2, `rfc9260.txt:2899-2901`

- Strength: may. Class: wire.
- Check idea: Observe the INIT chunk of an endpoint. Check whether the Supported Address Types parameter is present.

### RFC9260-ADDR-11

**If the receiver of an INIT ACK chunk cannot resolve an address parameter, it can abort and start again with a Supported Address Types parameter in the new INIT chunk.**

> "Implementation Note: In the case that the receiver of an INIT ACK
> chunk fails to resolve the address parameter due to an unsupported
> type, it can abort the initiation process and then attempt a
> reinitiation by using a 'Supported Address Types' parameter in the
> new INIT chunk to indicate what types of address it prefers." — §5.1.2, `rfc9260.txt:2903-2907`

- Strength: description. Class: internal.
- Check idea: Endpoint Z sends an INIT ACK chunk with an address type that endpoint A does not support. Check that endpoint A may send a new INIT chunk with a Supported Address Types parameter.

### RFC9260-ADDR-12

**An endpoint that supports only IPv4 or only IPv6 uses all addresses of the supported family from the INIT or INIT ACK chunk.**

> "If an SCTP endpoint that only supports either IPv4 or IPv6 receives
> IPv4 and IPv6 addresses in an INIT or INIT ACK chunk from its peer,
> it MUST use all the addresses belonging to the supported address" — §5.1.2, `rfc9260.txt:2909-2911`

- Strength: must. Class: internal.
- Check idea: Endpoint Z supports only IPv4. Endpoint A sends an INIT chunk with IPv4 and IPv6 addresses. Check that endpoint Z uses every IPv4 address.

### RFC9260-ADDR-13

**The endpoint can ignore the addresses of the other family.**

> "family.  The other addresses MAY be ignored.  The endpoint SHOULD NOT" — §5.1.2, `rfc9260.txt:2912`

- Strength: may. Class: internal.
- Check idea: Run the same case. Check that endpoint Z sends no packet to an IPv6 address.

### RFC9260-ADDR-14

**The endpoint does not respond with any error indication to such a mix of address families.**

> "family.  The other addresses MAY be ignored.  The endpoint SHOULD NOT
> respond with any kind of error indication." — §5.1.2, `rfc9260.txt:2912-2913`

- Strength: should not. Class: error-signal.
- Check idea: Run the same case. Check that endpoint Z sends no ERROR or ABORT chunk.

### RFC9260-ADDR-15

**The receiver of an INIT chunk treats an address family as supported when the sender does not list it but uses it as source family or lists addresses of it.**

> "If an SCTP endpoint lists in the 'Supported Address Types' parameter
> either IPv4 or IPv6 but uses the other family for sending the packet
> containing the INIT chunk, or if it also lists addresses of the other
> family in the INIT chunk, then the address family that is not listed
> in the 'Supported Address Types' parameter SHOULD also be considered
> as supported by the receiver of the INIT chunk.  The receiver of the" — §5.1.2, `rfc9260.txt:2915-2920`

- Strength: should. Class: internal.
- Check idea: Endpoint A lists only IPv4 in the Supported Address Types parameter but lists IPv6 addresses. Check that endpoint Z uses the IPv6 addresses.

### RFC9260-ADDR-16

**The receiver of this INIT chunk does not respond with any error indication.**

> "as supported by the receiver of the INIT chunk.  The receiver of the
> INIT chunk SHOULD NOT respond with any kind of error indication." — §5.1.2, `rfc9260.txt:2920-2921`

- Strength: should not. Class: error-signal.
- Check idea: Run the same case. Check that endpoint Z sends no ERROR or ABORT chunk.

## SCOOK: Generating, processing and authenticating the State Cookie

### RFC9260-SCOOK-1

**The sender of an INIT ACK chunk creates a State Cookie and sends it in the State Cookie parameter of the INIT ACK chunk.**

> "When sending an INIT ACK chunk as a response to an INIT chunk, the
> sender of the INIT ACK chunk creates a State Cookie and sends it in
> the State Cookie parameter of the INIT ACK chunk.  Inside this State" — §5.1.3, `rfc9260.txt:2925-2927`

- Strength: description. Class: wire.
- Check idea: Endpoint A sends an INIT chunk. Check that the INIT ACK chunk holds a State Cookie parameter.

### RFC9260-SCOOK-2

**The State Cookie holds a MAC that protects its integrity.**

> "the State Cookie parameter of the INIT ACK chunk.  Inside this State
> Cookie, the sender MUST include a MAC (see [RFC2104] for an example)
> to provide integrity protection on the State Cookie.  The State" — §5.1.3, `rfc9260.txt:2927-2929`

- Strength: must. Class: encoding.
- Check idea: Endpoint A changes one byte of a State Cookie and echoes it. Check that endpoint Z does not accept it.

### RFC9260-SCOOK-3

**The State Cookie holds a creation timestamp, its lifespan, and all information needed to establish the association, including the port numbers and the Verification Tags.**

> "to provide integrity protection on the State Cookie.  The State
> Cookie SHOULD also contain a timestamp on when the State Cookie is
> created and the lifespan of the State Cookie, along with all the
> information necessary for it to establish the association, including
> the port numbers and the Verification Tags." — §5.1.3, `rfc9260.txt:2929-2933`

- Strength: should. Class: encoding.
- Check idea: Endpoint A echoes a State Cookie after its lifespan. Check that endpoint Z sees it as stale. Echo it from other ports and check that endpoint Z rejects it.

### RFC9260-SCOOK-4

**The method that generates the MAC is a private matter of the receiver of the INIT chunk.**

> "The method used to generate the MAC is strictly a private matter for
> the receiver of the INIT chunk.  The use of a MAC is mandatory to" — §5.1.3, `rfc9260.txt:2935-2936`

- Strength: description. Class: internal.
- Check idea: Observe two endpoints that use different MAC methods. Check that the setup works with each, since endpoint A does not interpret the cookie.

### RFC9260-SCOOK-5

**The use of a MAC is mandatory to prevent denial-of-service attacks.**

> "the receiver of the INIT chunk.  The use of a MAC is mandatory to
> prevent denial-of-service attacks.  MAC algorithms can have different" — §5.1.3, `rfc9260.txt:2936-2937`

- Strength: description. Class: internal.
- Check idea: Endpoint A sends a COOKIE ECHO chunk with a forged cookie. Check that endpoint Z creates no association.

### RFC9260-SCOOK-6

**The endpoint uses a MAC with acceptable security properties.**

> "attacks.  A MAC with acceptable security properties SHOULD be used." — §5.1.3, `rfc9260.txt:2940`

- Strength: should. Class: internal.
- Check idea: Review the MAC method of the endpoint. Check that it is a standard keyed MAC.

### RFC9260-SCOOK-7

**The secret key is random.**

> "The secret key SHOULD be random ([RFC4086] provides some information
> on randomness guidelines).  The secret keys need to have an" — §5.1.3, `rfc9260.txt:2941-2942`

- Strength: should. Class: internal.
- Check idea: Review the key generation of the endpoint. Check that two endpoint runs use different keys.

### RFC9260-SCOOK-8

**The secret key has an appropriate size.**

> "on randomness guidelines).  The secret keys need to have an
> appropriate size.  The secret key SHOULD be changed reasonably" — §5.1.3, `rfc9260.txt:2942-2943`

- Strength: description. Class: internal.
- Check idea: Review the key of the endpoint. Check that its size suits the MAC method.

### RFC9260-SCOOK-9

**The endpoint changes the secret key reasonably often, for example each hour.**

> "appropriate size.  The secret key SHOULD be changed reasonably
> frequently (e.g., hourly), and the timestamp in the State Cookie MAY" — §5.1.3, `rfc9260.txt:2943-2944`

- Strength: should. Class: internal.
- Check idea: Run an endpoint for more than the key interval. Check that cookies from the start no longer pass the MAC check unless the old key is kept.

### RFC9260-SCOOK-10

**The timestamp in the State Cookie can select the key that verifies the MAC.**

> "frequently (e.g., hourly), and the timestamp in the State Cookie MAY
> be used to determine which key is used to verify the MAC." — §5.1.3, `rfc9260.txt:2944-2945`

- Strength: may. Class: internal.
- Check idea: Echo a cookie that was made under the old key. Check that endpoint Z verifies it under that key.

### RFC9260-SCOOK-11

**If the State Cookie is not encrypted, it holds no information that is not meant to be shared.**

> "If the State Cookie is not encrypted, it MUST NOT contain information
> that is not being envisioned to be shared." — §5.1.3, `rfc9260.txt:2947-2948`

- Strength: must not. Class: encoding.
- Check idea: Read a State Cookie in an INIT ACK chunk. Check that it holds no secret key and no private data.

### RFC9260-SCOOK-12

**An implementation makes the State Cookie as small as possible.**

> "An implementation SHOULD make the cookie as small as possible to
> ensure interoperability." — §5.1.3, `rfc9260.txt:2950-2951`

- Strength: should. Class: encoding.
- Check idea: Observe the State Cookie size. Check that it is small enough for the INIT ACK packet to fit the PMTU.

### RFC9260-SCOOK-13

**An endpoint in COOKIE-WAIT that receives an INIT ACK chunk with a State Cookie parameter sends at once a COOKIE ECHO chunk with that State Cookie.**

> "When an endpoint (in the COOKIE-WAIT state) receives an INIT ACK
> chunk with a State Cookie parameter, it MUST immediately send a
> COOKIE ECHO chunk to its peer with the received State Cookie.  The" — §5.1.4, `rfc9260.txt:2955-2957`

- Strength: must. Class: wire.
- Check idea: Endpoint Z sends an INIT ACK chunk. Check that endpoint A sends a COOKIE ECHO chunk with the same cookie at once.

### RFC9260-SCOOK-14

**The sender can add pending DATA chunks after the COOKIE ECHO chunk in the packet.**

> "sender MAY also add any pending DATA chunks to the packet after the
> COOKIE ECHO chunk." — §5.1.4, `rfc9260.txt:2958-2959`

- Strength: may. Class: wire.
- Check idea: The user of endpoint A has pending data. Check that a bundled DATA chunk follows the COOKIE ECHO chunk.

### RFC9260-SCOOK-15

**The endpoint starts the T1-cookie timer after it sends the COOKIE ECHO chunk.**

> "The endpoint MUST also start the T1-cookie timer after sending the" — §5.1.4, `rfc9260.txt:2961`

- Strength: must. Class: internal.
- Check idea: Endpoint Z sends no COOKIE ACK chunk. Check that endpoint A retransmits the COOKIE ECHO chunk.

### RFC9260-SCOOK-16

**When the T1-cookie timer expires, the endpoint retransmits the COOKIE ECHO chunk and restarts the timer.**

> "The endpoint MUST also start the T1-cookie timer after sending the
> COOKIE ECHO chunk.  If the timer expires, the endpoint MUST
> retransmit the COOKIE ECHO chunk and restart the T1-cookie timer." — §5.1.4, `rfc9260.txt:2961-2963`

- Strength: must. Class: wire.
- Check idea: Endpoint Z sends no COOKIE ACK chunk. Check that endpoint A sends the COOKIE ECHO chunk at each T1-cookie expiry.

### RFC9260-SCOOK-17

**The endpoint repeats this until it gets a COOKIE ACK chunk or reaches Max.Init.Retransmits. Then the peer is unreachable and the association enters CLOSED.**

> "retransmit the COOKIE ECHO chunk and restart the T1-cookie timer.
> This is repeated until either a COOKIE ACK chunk is received or
> 'Max.Init.Retransmits' (see Section 16) is reached, causing the peer
> endpoint to be marked unreachable (and thus the association enters
> the CLOSED state)." — §5.1.4, `rfc9260.txt:2963-2967`

- Strength: description. Class: internal.
- Check idea: Endpoint Z never sends a COOKIE ACK chunk. Check that endpoint A stops after Max.Init.Retransmits retransmissions and has no association.

### RFC9260-SCOOK-18

**The receiver of a COOKIE ECHO chunk computes a MAC over the information in the State Cookie with the secret key.**

> "1)  Compute a MAC using the information carried in the State Cookie
>     and the secret key.  The timestamp in the State Cookie MAY be
>     used to determine which secret key to use.  If secrets are kept
>     only for a limited amount of time and the secret key to use is" — §5.1.5, `rfc9260.txt:2974-2977`

- Strength: description. Class: internal.
- Check idea: Endpoint A echoes a valid cookie. Check that endpoint Z accepts it, and does not accept it after one byte changes.

### RFC9260-SCOOK-19

**The timestamp in the State Cookie can determine which secret key is used.**

> "used to determine which secret key to use.  If secrets are kept" — §5.1.5, `rfc9260.txt:2976`

- Strength: may. Class: internal.
- Check idea: Echo a cookie made under an older key that is still kept. Check that endpoint Z accepts it.

### RFC9260-SCOOK-20

**If the secret key is not available any more, the receiver silently discards the packet with the COOKIE ECHO chunk.**

> "only for a limited amount of time and the secret key to use is
> not available anymore, the packet containing the COOKIE ECHO
> chunk MUST be silently discarded.  [RFC2104] can be used as a
> guideline for generating the MAC." — §5.1.5, `rfc9260.txt:2977-2980`

- Strength: must. Class: end-to-end.
- Check idea: Echo a cookie whose key the endpoint has dropped. Check that endpoint Z sends no chunk in reply.

### RFC9260-SCOOK-21

**The receiver authenticates the State Cookie as one that it generated, by comparing the computed MAC with the MAC in the cookie.**

> "2)  Authenticate the State Cookie as one that it previously generated
>     by comparing the computed MAC against the one carried in the
>     State Cookie.  If this comparison fails, the SCTP packet," — §5.1.5, `rfc9260.txt:2982-2984`

- Strength: description. Class: internal.
- Check idea: Echo a cookie with a changed MAC. Check that endpoint Z rejects it.

### RFC9260-SCOOK-22

**If the MAC comparison fails, the receiver silently discards the packet, including the COOKIE ECHO chunk and any DATA chunks.**

> "State Cookie.  If this comparison fails, the SCTP packet,
> including the COOKIE ECHO chunk and any DATA chunks, MUST be
> silently discarded." — §5.1.5, `rfc9260.txt:2984-2986`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with a bad cookie and a bundled DATA chunk. Check that endpoint Z sends no chunk in reply and delivers no data.

### RFC9260-SCOOK-23

**If the port numbers or the Verification Tag in the cookie do not match the common header of the packet, the receiver silently discards the packet.**

> "3)  Compare the port numbers and the Verification Tag contained
>     within the COOKIE ECHO chunk to the actual port numbers and the
>     Verification Tag within the SCTP common header of the received
>     packet.  If these values do not match, the packet MUST be
>     silently discarded." — §5.1.5, `rfc9260.txt:2988-2992`

- Strength: must. Class: end-to-end.
- Check idea: Echo a valid cookie from a different source port. Check that endpoint Z sends no chunk in reply.

### RFC9260-SCOOK-24

**If the elapsed time is longer than the lifespan, the receiver discards the packet, including the COOKIE ECHO chunk and any attached DATA chunks.**

> "4)  Compare the creation timestamp in the State Cookie to the current
>     local time.  If the elapsed time is longer than the lifespan
>     carried in the State Cookie, then the packet, including the
>     COOKIE ECHO chunk and any attached DATA chunks, SHOULD be
>     discarded, and the endpoint MUST transmit an ERROR chunk with a" — §5.1.5, `rfc9260.txt:2994-2998`

- Strength: should. Class: end-to-end.
- Check idea: Echo a cookie after its lifespan with a bundled DATA chunk. Check that endpoint Z delivers no data and creates no association.

### RFC9260-SCOOK-25

**In the same case, the endpoint sends an ERROR chunk with a Stale Cookie error cause to the peer.**

> "discarded, and the endpoint MUST transmit an ERROR chunk with a
> "Stale Cookie" error cause to the peer endpoint." — §5.1.5, `rfc9260.txt:2998-2999`

- Strength: must. Class: error-signal.
- Check idea: Echo a cookie after its lifespan. Check that endpoint Z sends an ERROR chunk with a Stale Cookie error cause.

### RFC9260-SCOOK-26

**If the State Cookie is valid, the receiver creates an association to the sender with the cookie information and enters ESTABLISHED.**

> "5)  If the State Cookie is valid, create an association to the sender
>     of the COOKIE ECHO chunk with the information in the State Cookie
>     carried in the COOKIE ECHO chunk and enter the ESTABLISHED state." — §5.1.5, `rfc9260.txt:3001-3003`

- Strength: description. Class: internal.
- Check idea: Echo a valid cookie. Check that endpoint Z accepts DATA chunks on the association.

### RFC9260-SCOOK-27

**The receiver sends a COOKIE ACK chunk to the peer to acknowledge the COOKIE ECHO chunk.**

> "6)  Send a COOKIE ACK chunk to the peer acknowledging receipt of the
>     COOKIE ECHO chunk.  The COOKIE ACK chunk MAY be bundled with an" — §5.1.5, `rfc9260.txt:3005-3006`

- Strength: description. Class: wire.
- Check idea: Echo a valid cookie. Check that endpoint Z sends a COOKIE ACK chunk.

### RFC9260-SCOOK-28

**The COOKIE ACK chunk can be bundled with an outbound DATA or SACK chunk, but it is the first chunk in the packet.**

> "COOKIE ECHO chunk.  The COOKIE ACK chunk MAY be bundled with an
> outbound DATA chunk or SACK chunk; however, the COOKIE ACK chunk
> MUST be the first chunk in the SCTP packet." — §5.1.5, `rfc9260.txt:3006-3008`

- Strength: may. Class: wire.
- Check idea: Echo a valid cookie with a bundled DATA chunk. Check that any packet with the COOKIE ACK chunk holds it first.

### RFC9260-SCOOK-29

**The receiver acknowledges at once, with a SACK chunk, any DATA chunk that is bundled with the COOKIE ECHO chunk. Later acknowledgements follow Section 6.2.**

> "7)  Immediately acknowledge any DATA chunk bundled with the COOKIE
>     ECHO chunk with a SACK chunk (subsequent DATA chunk
>     acknowledgement SHOULD follow the rules defined in Section 6.2)." — §5.1.5, `rfc9260.txt:3010-3012`

- Strength: description. Class: wire.
- Check idea: Echo a valid cookie with a bundled DATA chunk. Check that endpoint Z sends a SACK chunk for it at once.

### RFC9260-SCOOK-30

**If the SACK chunk is bundled with the COOKIE ACK chunk, the COOKIE ACK chunk comes first in the packet.**

> "As mentioned in step 6, if the SACK chunk is bundled with the
> COOKIE ACK chunk, the COOKIE ACK chunk MUST appear first in the
> SCTP packet." — §5.1.5, `rfc9260.txt:3013-3015`

- Strength: must. Class: wire.
- Check idea: Echo a valid cookie with a bundled DATA chunk. Check that in a bundled packet the COOKIE ACK chunk precedes the SACK chunk.

### RFC9260-SCOOK-31

**If a COOKIE ECHO chunk arrives from a peer with an existing association, the receiver follows the procedures of Section 5.2.**

> "If a COOKIE ECHO chunk is received from an endpoint with which the
> receiver of the COOKIE ECHO chunk has an existing association, the
> procedures in Section 5.2 SHOULD be followed." — §5.1.5, `rfc9260.txt:3017-3019`

- Strength: should. Class: end-to-end.
- Check idea: Send a COOKIE ECHO chunk on an established association. Check that endpoint Z acts as Section 5.2.4 requires.

### RFC9260-SCOOK-32

**If the T1-init timer expires after an INIT or COOKIE ECHO chunk, the endpoint retransmits the same chunk with the same Initiate Tag or State Cookie and restarts the timer. After Max.Init.Retransmits repeats it reports the failure and enters CLOSED.**

> "If the T1-init timer expires at "A" after the INIT or COOKIE ECHO
> chunks are sent, the same INIT or COOKIE ECHO chunk with the same
> Initiate Tag (i.e., Tag_A) or State Cookie is retransmitted and the
> timer is restarted.  This is repeated 'Max.Init.Retransmits' times
> before "A" considers "Z" unreachable and reports the failure to its
> upper layer (and thus the association enters the CLOSED state)." — §5.1.6, `rfc9260.txt:3068-3073`

- Strength: description. Class: wire.
- Check idea: Endpoint Z does not answer. Check that each retransmitted chunk equals the first one and that endpoint A stops after Max.Init.Retransmits.

### RFC9260-SCOOK-33

**When it retransmits the INIT chunk, the endpoint uses the timer value rules of Section 6.3.**

> "When retransmitting the INIT chunk, the endpoint MUST follow the
> rules defined in Section 6.3 to determine the proper timer value." — §5.1.6, `rfc9260.txt:3075-3076`

- Strength: must. Class: internal.
- Check idea: Endpoint Z does not answer. Check that the interval between INIT retransmissions follows the RTO doubling rule.

## DUP: Duplicate or unexpected INIT, INIT ACK, COOKIE ECHO and COOKIE ACK chunks, and the Stale Cookie error

### RFC9260-DUP-1

**An endpoint that gets a setup chunk during an association treats it as a duplicate and processes it by the rules of Section 5.2.**

> "During the life time of an association (in one of the possible
> states), an endpoint can receive from its peer endpoint one of the
> setup chunks (INIT, INIT ACK, COOKIE ECHO, or COOKIE ACK).  The
> receiver treats such a setup chunk as a duplicate and process it as
> described in this section." — §5.2, `rfc9260.txt:3081-3085`

- Strength: description. Class: end-to-end.
- Check idea: Send an INIT chunk on an established association. Check that endpoint Z follows the rules of Section 5.2.2.

### RFC9260-DUP-2

**In COOKIE-WAIT, an endpoint that receives an INIT chunk responds with an INIT ACK chunk with the parameters of its own INIT chunk, including the same Initiate Tag.**

> "Upon receipt of an INIT chunk in the COOKIE-WAIT state, an endpoint
> MUST respond with an INIT ACK chunk using the same parameters it sent
> in its original INIT chunk (including its Initiate Tag, unchanged)." — §5.2.1, `rfc9260.txt:3119-3121`

- Strength: must. Class: wire.
- Check idea: Endpoint A is in COOKIE-WAIT. Endpoint Z sends an INIT chunk. Check that the INIT ACK chunk from endpoint A holds the Initiate Tag of its original INIT chunk.

### RFC9260-DUP-3

**The INIT ACK packet goes only to an address that the upper layer passed in the request to initialize the association.**

> "1)  The packet containing the INIT ACK chunk MUST only be sent to an
>     address passed by the upper layer in the request to initialize
>     the association." — §5.2.1, `rfc9260.txt:3124-3126`

- Strength: must. Class: wire.
- Check idea: Run the collision case. Check that the INIT ACK packet goes to an address that the user of endpoint A gave.

### RFC9260-DUP-4

**The INIT ACK packet goes only to an address that the incoming INIT chunk reports.**

> "2)  The packet containing the INIT ACK chunk MUST only be sent to an
>     address reported in the incoming INIT chunk." — §5.2.1, `rfc9260.txt:3128-3129`

- Strength: must. Class: wire.
- Check idea: Run the collision case. Check that the INIT ACK packet goes to an address in the incoming INIT chunk.

### RFC9260-DUP-5

**The INIT ACK packet goes to the source address of the packet with the received INIT chunk.**

> "3)  The packet containing the INIT ACK chunk SHOULD be sent to the
>     source address of the received packet containing the INIT chunk." — §5.2.1, `rfc9260.txt:3131-3132`

- Strength: should. Class: wire.
- Check idea: Run the collision case. Check that the INIT ACK packet goes to the source address of the INIT packet.

### RFC9260-DUP-6

**In COOKIE-ECHOED, an endpoint that receives an INIT chunk responds with an INIT ACK chunk with the parameters of its own INIT chunk, if no new address was added.**

> "Upon receipt of an INIT chunk in the COOKIE-ECHOED state, an endpoint
> MUST respond with an INIT ACK chunk using the same parameters it sent
> in its original INIT chunk (including its Initiate Tag, unchanged),
> provided that no new address has been added to the forming" — §5.2.1, `rfc9260.txt:3134-3137`

- Strength: must. Class: wire.
- Check idea: Endpoint A is in COOKIE-ECHOED. Endpoint Z sends an INIT chunk with the same addresses. Check that the INIT ACK chunk holds the original Initiate Tag of endpoint A.

### RFC9260-DUP-7

**If the INIT chunk shows that a new address was added to the forming association, the endpoint discards the whole INIT chunk.**

> "provided that no new address has been added to the forming
> association.  If the INIT chunk indicates that a new address has been
> added to the association, then the entire INIT chunk MUST be
> discarded, and the state of the existing association SHOULD NOT be" — §5.2.1, `rfc9260.txt:3137-3140`

- Strength: must. Class: end-to-end.
- Check idea: Endpoint A is in COOKIE-ECHOED. Endpoint Z sends an INIT chunk with a new address. Check that endpoint A sends no INIT ACK chunk.

### RFC9260-DUP-8

**In this case the endpoint does not change the state of the existing association.**

> "added to the association, then the entire INIT chunk MUST be
> discarded, and the state of the existing association SHOULD NOT be
> changed.  An ABORT chunk SHOULD be sent in a response that MAY" — §5.2.1, `rfc9260.txt:3139-3141`

- Strength: should not. Class: internal.
- Check idea: Run the new-address case. Check that endpoint A stays in COOKIE-ECHOED and keeps its timer.

### RFC9260-DUP-9

**The endpoint sends an ABORT chunk in response to an INIT chunk with a new address.**

> "changed.  An ABORT chunk SHOULD be sent in a response that MAY
> include the "Restart of an Association with New Addresses" error" — §5.2.1, `rfc9260.txt:3141-3142`

- Strength: should. Class: wire.
- Check idea: Run the new-address case. Check that endpoint A sends an ABORT chunk.

### RFC9260-DUP-10

**The ABORT chunk can include a Restart of an Association with New Addresses error cause.**

> "changed.  An ABORT chunk SHOULD be sent in a response that MAY
> include the "Restart of an Association with New Addresses" error
> cause.  The error SHOULD list the addresses that were added to the" — §5.2.1, `rfc9260.txt:3141-3143`

- Strength: may. Class: error-signal.
- Check idea: Run the new-address case. Check whether the ABORT chunk holds this error cause.

### RFC9260-DUP-11

**The error cause lists the addresses that were added to the restarting association.**

> "cause.  The error SHOULD list the addresses that were added to the
> restarting association." — §5.2.1, `rfc9260.txt:3143-3144`

- Strength: should. Class: error-signal.
- Check idea: Run the new-address case. Check that the error cause lists the new addresses.

### RFC9260-DUP-12

**When the endpoint responds in either state, the INIT ACK chunk combines the original parameters with those from the new INIT chunk.**

> "When responding in either state (COOKIE-WAIT or COOKIE-ECHOED) with
> an INIT ACK chunk, the original parameters are combined with those
> from the newly received INIT chunk.  The endpoint MUST also generate" — §5.2.1, `rfc9260.txt:3146-3148`

- Strength: description. Class: wire.
- Check idea: Run the collision case. Check that the INIT ACK chunk holds the original parameters and reflects the peer INIT chunk.

### RFC9260-DUP-13

**The endpoint generates a State Cookie with the INIT ACK chunk, calculated with the parameters of its own INIT chunk.**

> "from the newly received INIT chunk.  The endpoint MUST also generate
> a State Cookie with the INIT ACK chunk.  The endpoint uses the
> parameters sent in its INIT chunk to calculate the State Cookie." — §5.2.1, `rfc9260.txt:3148-3150`

- Strength: must. Class: wire.
- Check idea: Run the collision case. Check that the INIT ACK chunk holds a State Cookie parameter.

### RFC9260-DUP-14

**After the INIT ACK chunk, the endpoint does not change its state, keeps the T1-init timer running and does not destroy the TCB.**

> "After that, the endpoint MUST NOT change its state, the T1-init timer
> MUST be left running, and the corresponding TCB MUST NOT be
> destroyed.  The normal procedures for handling State Cookies when a" — §5.2.1, `rfc9260.txt:3152-3154`

- Strength: must not. Class: internal.
- Check idea: Run the collision case. Check that endpoint A stays in its state and still retransmits the INIT chunk at the T1-init expiry.

### RFC9260-DUP-15

**An endpoint in COOKIE-ECHOED populates its Tie-Tags in the TCB and in the State Cookie.**

> "For an endpoint that is in the COOKIE-ECHOED state, it MUST populate
> its Tie-Tags within both the association TCB and inside the State
> Cookie (see Section 5.2.2 for a description of the Tie-Tags)." — §5.2.1, `rfc9260.txt:3158-3160`

- Strength: must. Class: internal.
- Check idea: Run the collision case in COOKIE-ECHOED. Check that the cookie of endpoint A carries nonzero Tie-Tags equal to the tags in its TCB.

### RFC9260-DUP-16

**On an unexpected INIT chunk for an association, the endpoint generates an INIT ACK chunk with a State Cookie.**

> "Unless otherwise stated, upon receipt of an unexpected INIT chunk for
> this association, the endpoint MUST generate an INIT ACK chunk with a
> State Cookie.  Before responding, the endpoint MUST check to see if" — §5.2.2, `rfc9260.txt:3165-3167`

- Strength: must. Class: wire.
- Check idea: Endpoint A sends an INIT chunk on an established association. Check that endpoint Z sends an INIT ACK chunk with a State Cookie.

### RFC9260-DUP-17

**Before it responds, the endpoint checks if the unexpected INIT chunk adds new addresses to the association.**

> "State Cookie.  Before responding, the endpoint MUST check to see if
> the unexpected INIT chunk adds new addresses to the association.  If
> new addresses are added to the association, the endpoint MUST respond
> with an ABORT chunk, copying the 'Initiate Tag' of the unexpected" — §5.2.2, `rfc9260.txt:3167-3170`

- Strength: must. Class: internal.
- Check idea: Send an INIT chunk with a new address. Check that endpoint Z answers with an ABORT chunk, not an INIT ACK chunk.

### RFC9260-DUP-18

**If the INIT chunk adds new addresses, the endpoint responds with an ABORT chunk whose Verification Tag is the Initiate Tag of the INIT chunk.**

> "new addresses are added to the association, the endpoint MUST respond
> with an ABORT chunk, copying the 'Initiate Tag' of the unexpected
> INIT chunk into the 'Verification Tag' of the outbound packet
> carrying the ABORT chunk.  In the ABORT chunk, the error cause MAY be" — §5.2.2, `rfc9260.txt:3169-3172`

- Strength: must. Class: wire.
- Check idea: Send an INIT chunk with a new address. Check that the ABORT packet has the Initiate Tag of the INIT chunk as Verification Tag.

### RFC9260-DUP-19

**The error cause of the ABORT chunk can be Restart of an Association with New Addresses.**

> "carrying the ABORT chunk.  In the ABORT chunk, the error cause MAY be
> set to "Restart of an Association with New Addresses".  The error
> SHOULD list the addresses that were added to the restarting" — §5.2.2, `rfc9260.txt:3172-3174`

- Strength: may. Class: error-signal.
- Check idea: Send an INIT chunk with a new address. Check whether the ABORT chunk holds this error cause.

### RFC9260-DUP-20

**The error cause lists the addresses that were added to the restarting association.**

> "SHOULD list the addresses that were added to the restarting
> association.  If no new addresses are added, when responding to the" — §5.2.2, `rfc9260.txt:3174-3175`

- Strength: should. Class: error-signal.
- Check idea: Send an INIT chunk with a new address. Check that the error cause lists these addresses.

### RFC9260-DUP-21

**If no new addresses are added, the endpoint copies its current Tie-Tags to a reserved place in the State Cookie and in the TCB.**

> "association.  If no new addresses are added, when responding to the
> INIT chunk in the outbound INIT ACK chunk, the endpoint MUST copy its
> current Tie-Tags to a reserved place within the State Cookie and the
> association's TCB.  We refer to these locations inside the cookie as" — §5.2.2, `rfc9260.txt:3175-3178`

- Strength: must. Class: internal.
- Check idea: Send an INIT chunk with the known addresses. Check that the cookie holds the Tie-Tags that equal the current tags of the association.

### RFC9260-DUP-22

**The packet with the INIT ACK chunk carries a Verification Tag equal to the Initiate Tag of the unexpected INIT chunk.**

> "within an association's TCB as the Local Tag and Peer's Tag. The
> outbound SCTP packet containing this INIT ACK chunk MUST carry a
> Verification Tag value equal to the Initiate Tag found in the
> unexpected INIT chunk.  And the INIT ACK chunk MUST contain a new" — §5.2.2, `rfc9260.txt:3180-3183`

- Strength: must. Class: wire.
- Check idea: Send an unexpected INIT chunk. Check that the INIT ACK packet has the Initiate Tag of the INIT chunk as Verification Tag.

### RFC9260-DUP-23

**The INIT ACK chunk holds a new, randomly generated Initiate Tag.**

> "unexpected INIT chunk.  And the INIT ACK chunk MUST contain a new
> Initiate Tag (randomly generated; see Section 5.3.1).  Other" — §5.2.2, `rfc9260.txt:3183-3184`

- Strength: must. Class: wire.
- Check idea: Send an unexpected INIT chunk. Check that the Initiate Tag of the INIT ACK chunk differs from the current tag of the association.

### RFC9260-DUP-24

**The endpoint copies other parameters, for example the number of outbound streams, from the existing association into the INIT ACK chunk and the cookie.**

> "Initiate Tag (randomly generated; see Section 5.3.1).  Other
> parameters for the endpoint SHOULD be copied from the existing
> parameters of the association (e.g., number of outbound streams) into
> the INIT ACK chunk and cookie." — §5.2.2, `rfc9260.txt:3184-3187`

- Strength: should. Class: wire.
- Check idea: Send an unexpected INIT chunk. Check that the INIT ACK chunk shows the stream numbers of the existing association.

### RFC9260-DUP-25

**After it sends the INIT ACK or ABORT chunk, the endpoint takes no further action. The existing association, its state and its TCB do not change.**

> "After sending the INIT ACK or ABORT chunk, the endpoint MUST take no
> further actions, i.e., the existing association, including its
> current state, and the corresponding TCB MUST NOT be changed." — §5.2.2, `rfc9260.txt:3189-3191`

- Strength: must. Class: internal.
- Check idea: Send an unexpected INIT chunk. Check that the association continues to carry data with the old tags.

### RFC9260-DUP-26

**The Tie-Tags are random values other than 0 only when a TCB exists and the association is not in COOKIE-WAIT or SHUTDOWN-ACK-SENT.**

> "Only when a TCB exists and the association is not in a COOKIE-WAIT or
> SHUTDOWN-ACK-SENT state are the Tie-Tags populated with a random
> value other than 0.  For a normal association INIT chunk (i.e., the" — §5.2.2, `rfc9260.txt:3193-3195`

- Strength: description. Class: encoding.
- Check idea: Send an unexpected INIT chunk to an established association. Check that the cookie holds nonzero Tie-Tags.

### RFC9260-DUP-27

**For an INIT chunk to an endpoint in CLOSED, the Tie-Tags are 0, which shows that no previous TCB existed.**

> "value other than 0.  For a normal association INIT chunk (i.e., the
> endpoint is in the CLOSED state), the Tie-Tags MUST be set to 0
> (indicating that no previous TCB existed)." — §5.2.2, `rfc9260.txt:3195-3197`

- Strength: must. Class: encoding.
- Check idea: Send an INIT chunk to an endpoint with no association. Check that the cookie holds Tie-Tags of 0.

### RFC9260-DUP-28

**An endpoint in a state other than COOKIE-WAIT or CLOSED discards a received INIT ACK chunk.**

> "If an INIT ACK chunk is received by an endpoint in any state other
> than the COOKIE-WAIT or CLOSED state, the endpoint SHOULD discard the
> INIT ACK chunk.  An unexpected INIT ACK chunk usually indicates the" — §5.2.3, `rfc9260.txt:3201-3203`

- Strength: should. Class: end-to-end.
- Check idea: Send an INIT ACK chunk to an established endpoint. Check that it sends no chunk in reply and keeps its state.

### RFC9260-DUP-29

**For a COOKIE ECHO chunk with an existing TCB, the endpoint computes a MAC as in step 1 of Section 5.1.5.**

> "1)  Compute a MAC as described in step 1 of Section 5.1.5." — §5.2.4, `rfc9260.txt:3212`

- Strength: description. Class: internal.
- Check idea: Echo a cookie with a bad MAC on an established association. Check that endpoint Z does not accept it.

### RFC9260-DUP-30

**The endpoint authenticates the State Cookie as in step 2 of Section 5.1.5.**

> "2)  Authenticate the State Cookie as described in step 2 of
>     Section 5.1.5 (this is case C or D above)." — §5.2.4, `rfc9260.txt:3214-3215`

- Strength: description. Class: internal.
- Check idea: Echo a forged cookie on an established association. Check that endpoint Z discards it.

### RFC9260-DUP-31

**If the cookie is older than its lifespan and its tags do not match the current tags, the endpoint discards the packet, including the COOKIE ECHO chunk and any DATA chunks.**

> "3)  Compare the timestamp in the State Cookie to the current time.
>     If the State Cookie is older than the lifespan carried in the
>     State Cookie and the Verification Tags contained in the State
>     Cookie do not match the current association's Verification Tags,
>     the packet, including the COOKIE ECHO chunk and any DATA chunks,
>     SHOULD be discarded.  The endpoint also MUST transmit an ERROR" — §5.2.4, `rfc9260.txt:3217-3222`

- Strength: should. Class: end-to-end.
- Check idea: Echo an old cookie with other tags on an established association. Check that endpoint Z delivers no data from the packet.

### RFC9260-DUP-32

**In this case the endpoint also sends an ERROR chunk with a Stale Cookie error cause to the peer.**

> "SHOULD be discarded.  The endpoint also MUST transmit an ERROR
> chunk with a "Stale Cookie" error cause to the peer endpoint
> (this is case C or D in Section 5.2)." — §5.2.4, `rfc9260.txt:3222-3224`

- Strength: must. Class: error-signal.
- Check idea: Echo an old cookie with other tags. Check that endpoint Z sends an ERROR chunk with a Stale Cookie error cause.

### RFC9260-DUP-33

**If both Verification Tags in the cookie match the tags of the association, the endpoint takes the cookie as valid, even if the lifespan is exceeded.**

> "If both Verification Tags in the State Cookie match the
> Verification Tags of the current association, consider the State
> Cookie valid (this is case E in Section 5.2), even if the
> lifespan is exceeded." — §5.2.4, `rfc9260.txt:3226-3229`

- Strength: description. Class: internal.
- Check idea: Echo an old cookie with the current tags. Check that endpoint Z does not send a Stale Cookie error.

### RFC9260-DUP-34

**If the State Cookie is valid, the endpoint unpacks the TCB into a temporary TCB.**

> "4)  If the State Cookie proves to be valid, unpack the TCB into a
>     temporary TCB." — §5.2.4, `rfc9260.txt:3231-3232`

- Strength: description. Class: internal.
- Check idea: Echo a valid cookie on an established association. Check that the association of endpoint Z does not change before the table action.

### RFC9260-DUP-35

**The endpoint takes the action of Table 12 for case X X M M: action A.**

> "5)  Refer to Table 12 to determine the correct action to be taken." — §5.2.4, `rfc9260.txt:3234`
> and "| Local Tag | Peer's Tag | Local-Tie-Tag | Peer's-Tie-Tag | Action |" — §5.2.4, `rfc9260.txt:3237`
> and "|     X     |     X      |       M       |       M        |  (A)   |" — §5.2.4, `rfc9260.txt:3239`

- Strength: description. Class: internal.
- Check idea: Echo a cookie with tags that do not match, and Tie-Tags that match. Check that endpoint Z acts as for a restart of the peer.

### RFC9260-DUP-36

**For case M X A A, the endpoint takes action B.**

> "| Local Tag | Peer's Tag | Local-Tie-Tag | Peer's-Tie-Tag | Action |" — §5.2.4, `rfc9260.txt:3237`
> and "|     M     |     X      |       A       |       A        |  (B)   |" — §5.2.4, `rfc9260.txt:3241`

- Strength: description. Class: internal.
- Check idea: Echo a cookie whose local tag matches and peer tag does not. Check that endpoint Z takes action B.

### RFC9260-DUP-37

**For case M 0 A A, the endpoint takes action B.**

> "| Local Tag | Peer's Tag | Local-Tie-Tag | Peer's-Tie-Tag | Action |" — §5.2.4, `rfc9260.txt:3237`
> and "|     M     |     0      |       A       |       A        |  (B)   |" — §5.2.4, `rfc9260.txt:3243`

- Strength: description. Class: internal.
- Check idea: Echo a cookie whose local tag matches and whose peer tag is not yet known. Check that endpoint Z takes action B.

### RFC9260-DUP-38

**For case X M 0 0, the endpoint takes action C.**

> "| Local Tag | Peer's Tag | Local-Tie-Tag | Peer's-Tie-Tag | Action |" — §5.2.4, `rfc9260.txt:3237`
> and "|     X     |     M      |       0       |       0        |  (C)   |" — §5.2.4, `rfc9260.txt:3245`

- Strength: description. Class: internal.
- Check idea: Echo a cookie whose peer tag matches, whose local tag does not match and whose Tie-Tags are 0. Check that endpoint Z takes action C.

### RFC9260-DUP-39

**For case M M A A, the endpoint takes action D.**

> "| Local Tag | Peer's Tag | Local-Tie-Tag | Peer's-Tie-Tag | Action |" — §5.2.4, `rfc9260.txt:3237`
> and "|     M     |     M      |       A       |       A        |  (D)   |" — §5.2.4, `rfc9260.txt:3247`

- Strength: description. Class: internal.
- Check idea: Echo a cookie whose tags both match. Check that endpoint Z takes action D.

### RFC9260-DUP-40

**For any case not shown in Table 12, the endpoint silently discards the cookie.**

> "For any case not shown in Table 12, the cookie SHOULD be silently
> discarded." — §5.2.4, `rfc9260.txt:3259-3260`

- Strength: should. Class: end-to-end.
- Check idea: Echo a cookie whose tags and Tie-Tags fit no row of Table 12. Check that endpoint Z sends no chunk in reply.

### RFC9260-DUP-41

**In action A, the endpoint treats the existing session as if it received an ABORT chunk followed by a new COOKIE ECHO chunk.**

> "A)  In this case, the peer might have restarted.  When the endpoint
>     recognizes this potential 'restart', the existing session is
>     treated the same as if it received an ABORT chunk followed by a
>     new COOKIE ECHO chunk with the following exceptions:" — §5.2.4, `rfc9260.txt:3264-3267`

- Strength: description. Class: internal.
- Check idea: Echo a cookie from a restarted peer. Check that endpoint Z resets the association and sets it up again.

### RFC9260-DUP-42

**In action A, the endpoint can keep SCTP DATA chunks. This is an implementation-specific option.**

> "*  Any SCTP DATA chunks MAY be retained (this is an
>    implementation-specific option)." — §5.2.4, `rfc9260.txt:3269-3270`

- Strength: may. Class: internal.
- Check idea: Echo a cookie from a restarted peer while DATA chunks are queued. Check whether endpoint Z keeps them.

### RFC9260-DUP-43

**In action A, the endpoint sends a RESTART notification to its upper layer, not a COMMUNICATION LOST notification.**

> "*  A RESTART notification SHOULD be sent to the ULP instead of a
>    COMMUNICATION LOST notification." — §5.2.4, `rfc9260.txt:3272-3273`

- Strength: should. Class: internal.
- Check idea: Echo a cookie from a restarted peer. Check that the user of endpoint Z gets RESTART.

### RFC9260-DUP-44

**In action A, the endpoint resets all congestion control parameters for this peer, for example cwnd and ssthresh, to their initial values.**

> "All the congestion control parameters (e.g., cwnd, ssthresh)
> related to this peer MUST be reset to their initial values (see
> Section 6.2.1)." — §5.2.4, `rfc9260.txt:3275-3277`

- Strength: must. Class: internal.
- Check idea: Restart a peer after endpoint Z has grown cwnd. Check that cwnd of endpoint Z returns to its initial value.

### RFC9260-DUP-45

**After action A, the endpoint enters ESTABLISHED.**

> "After this, the endpoint enters the ESTABLISHED state." — §5.2.4, `rfc9260.txt:3279`

- Strength: description. Class: internal.
- Check idea: Restart a peer. Check that endpoint Z accepts DATA chunks afterwards.

### RFC9260-DUP-46

**In SHUTDOWN-ACK-SENT, an endpoint that sees a peer restart does not set up a new association. It resends the SHUTDOWN ACK chunk and sends an ERROR chunk with a Cookie Received While Shutting Down error cause.**

> "If the endpoint is in the SHUTDOWN-ACK-SENT state and recognizes
> that the peer has restarted (Action A), it MUST NOT set up a new
> association but instead resend the SHUTDOWN ACK chunk and send an
> ERROR chunk with a "Cookie Received While Shutting Down" error
> cause to its peer." — §5.2.4, `rfc9260.txt:3281-3285`

- Strength: must not. Class: error-signal.
- Check idea: Endpoint Z is in SHUTDOWN-ACK-SENT. Echo a cookie that fits action A. Check that endpoint Z resends the SHUTDOWN ACK chunk and sends this ERROR chunk.

### RFC9260-DUP-47

**In action B, the endpoint stays in or enters ESTABLISHED.**

> "endpoint SHOULD stay in or enter the ESTABLISHED state, but it
> MUST update its peer's Verification Tag from the State Cookie," — §5.2.4, `rfc9260.txt:3292-3293`

- Strength: should. Class: internal.
- Check idea: Echo a cookie that fits action B. Check that endpoint Z is in ESTABLISHED afterwards.

### RFC9260-DUP-48

**In action B, the endpoint updates the Verification Tag of its peer from the State Cookie.**

> "MUST update its peer's Verification Tag from the State Cookie," — §5.2.4, `rfc9260.txt:3293`

- Strength: must. Class: internal.
- Check idea: Echo a cookie that fits action B. Check that endpoint Z sends packets with the peer tag from the cookie.

### RFC9260-DUP-49

**In action B, the endpoint stops any T1-init or T1-cookie timers that run.**

> "stop any T1-init or T1-cookie timers that might be running, and" — §5.2.4, `rfc9260.txt:3294`

- Strength: must. Class: internal.
- Check idea: Echo a cookie that fits action B while endpoint Z has a T1 timer. Check that endpoint Z sends no retransmission.

### RFC9260-DUP-50

**In action B, the endpoint sends a COOKIE ACK chunk.**

> "send a COOKIE ACK chunk." — §5.2.4, `rfc9260.txt:3295`

- Strength: must. Class: wire.
- Check idea: Echo a cookie that fits action B. Check that endpoint Z sends a COOKIE ACK chunk.

### RFC9260-DUP-51

**In action C, the endpoint silently discards the cookie.**

> "with the peer's same tag but a new tag of its own.  The cookie
> SHOULD be silently discarded.  The endpoint SHOULD NOT change" — §5.2.4, `rfc9260.txt:3300-3301`

- Strength: should. Class: end-to-end.
- Check idea: Echo a late cookie that fits action C. Check that endpoint Z sends no chunk in reply.

### RFC9260-DUP-52

**In action C, the endpoint does not change state and leaves its timers running.**

> "SHOULD be silently discarded.  The endpoint SHOULD NOT change
> states and SHOULD leave any timers running." — §5.2.4, `rfc9260.txt:3301-3302`

- Strength: should not. Class: internal.
- Check idea: Echo a late cookie that fits action C. Check that endpoint Z keeps its state and its timers.

### RFC9260-DUP-53

**In action D, an endpoint in COOKIE-ECHOED enters ESTABLISHED.**

> "D)  When both local and remote tags match, the endpoint SHOULD enter
>     the ESTABLISHED state if it is in the COOKIE-ECHOED state.  It" — §5.2.4, `rfc9260.txt:3304-3305`

- Strength: should. Class: internal.
- Check idea: Echo a cookie whose tags both match to an endpoint in COOKIE-ECHOED. Check that it is in ESTABLISHED afterwards.

### RFC9260-DUP-54

**In action D, the endpoint stops a running T1-cookie timer and sends a COOKIE ACK chunk.**

> "SHOULD stop any T1-cookie timer that is running and send a COOKIE
> ACK chunk." — §5.2.4, `rfc9260.txt:3306-3307`

- Strength: should. Class: wire.
- Check idea: Run the action D case. Check that the endpoint sends a COOKIE ACK chunk and does not retransmit the COOKIE ECHO chunk.

### RFC9260-DUP-55

**In any state other than COOKIE-ECHOED, an endpoint silently discards a received COOKIE ACK chunk.**

> "At any state other than COOKIE-ECHOED, an endpoint SHOULD silently
> discard a received COOKIE ACK chunk." — §5.2.5, `rfc9260.txt:3362-3363`

- Strength: should. Class: end-to-end.
- Check idea: Send a COOKIE ACK chunk to an established endpoint. Check that it sends no chunk in reply and keeps its state.

### RFC9260-DUP-56

**When an endpoint processes an ERROR chunk with a Stale Cookie error cause, it first checks if the association is in COOKIE-ECHOED.**

> "When processing an ERROR chunk with a "Stale Cookie" error cause, an
> endpoint SHOULD first examine if an association is in the process of
> being set up, i.e., the association is in the COOKIE-ECHOED state." — §5.2.6, `rfc9260.txt:3379-3381`

- Strength: should. Class: internal.
- Check idea: Send a Stale Cookie ERROR chunk in different states. Check that only an endpoint in COOKIE-ECHOED acts on it.

### RFC9260-DUP-57

**If the association is not in COOKIE-ECHOED, the endpoint silently discards the ERROR chunk.**

> "being set up, i.e., the association is in the COOKIE-ECHOED state.
> In all cases, if the association is not in the COOKIE-ECHOED state,
> the ERROR chunk SHOULD be silently discarded." — §5.2.6, `rfc9260.txt:3381-3383`

- Strength: should. Class: end-to-end.
- Check idea: Send a Stale Cookie ERROR chunk to an established endpoint. Check that it sends no chunk in reply and keeps its state.

### RFC9260-DUP-58

**In COOKIE-ECHOED, the endpoint can choose one of three alternatives.**

> "If the association is in the COOKIE-ECHOED state, the endpoint MAY
> elect one of the following three alternatives." — §5.2.6, `rfc9260.txt:3385-3386`

- Strength: may. Class: internal.
- Check idea: Send a Stale Cookie ERROR chunk to endpoint A in COOKIE-ECHOED. Check that endpoint A does one of the three actions.

### RFC9260-DUP-59

**The first alternative: the endpoint sends a new INIT chunk to get a new State Cookie and tries the setup again.**

> "1)  Send a new INIT chunk to the endpoint to generate a new State
>     Cookie and reattempt the setup procedure." — §5.2.6, `rfc9260.txt:3388-3389`

- Strength: may. Class: wire.
- Check idea: Send a Stale Cookie ERROR chunk to endpoint A in COOKIE-ECHOED. Check for a new INIT chunk.

### RFC9260-DUP-60

**The second alternative: the endpoint discards the TCB and reports to its upper layer that it cannot set up the association.**

> "2)  Discard the TCB and report to the upper layer the inability to
>     set up the association." — §5.2.6, `rfc9260.txt:3391-3392`

- Strength: may. Class: internal.
- Check idea: Send a Stale Cookie ERROR chunk to endpoint A in COOKIE-ECHOED. Check that the user gets a failure report and the association does not exist.

### RFC9260-DUP-61

**The third alternative: the endpoint sends a new INIT chunk with a Cookie Preservative parameter that asks to extend the life time of the State Cookie.**

> "3)  Send a new INIT chunk to the endpoint, adding a Cookie
>     Preservative parameter requesting an extension to the life time
>     of the State Cookie.  When calculating the time extension, an" — §5.2.6, `rfc9260.txt:3394-3396`

- Strength: may. Class: wire.
- Check idea: Send a Stale Cookie ERROR chunk to endpoint A in COOKIE-ECHOED. Check for a new INIT chunk with a Cookie Preservative parameter.

### RFC9260-DUP-62

**The time extension uses the RTT measured on the previous COOKIE ECHO and ERROR chunk exchange.**

> "of the State Cookie.  When calculating the time extension, an
> implementation SHOULD use the RTT information measured based on
> the previous COOKIE ECHO/ERROR chunk exchange and SHOULD add no" — §5.2.6, `rfc9260.txt:3396-3398`

- Strength: should. Class: encoding.
- Check idea: Send a Stale Cookie ERROR chunk after a known RTT. Check that the Suggested Cookie Life-Span Increment is based on that RTT.

### RFC9260-DUP-63

**The time extension adds no more than 1 second beyond the measured RTT.**

> "the previous COOKIE ECHO/ERROR chunk exchange and SHOULD add no
> more than 1 second beyond the measured RTT, due to long State" — §5.2.6, `rfc9260.txt:3398-3399`

- Strength: should. Class: encoding.
- Check idea: Run the same case. Check that the increment is at most the RTT plus 1 second.

## TAG: Selection of the tag value, and path verification

### RFC9260-TAG-1

**Initiate Tag values are selected from the range 1 to 2^32 - 1.**

> "Initiate Tag values SHOULD be selected from the range of 1 to 2^32 -
> 1.  It is very important that the Initiate Tag value be randomized to" — §5.3.1, `rfc9260.txt:3407-3408`

- Strength: should. Class: wire.
- Check idea: Start many associations. Check that every Initiate Tag is in the range 1 to 4294967295.

### RFC9260-TAG-2

**The Initiate Tag value is randomized to protect against off-path attacks.**

> "1.  It is very important that the Initiate Tag value be randomized to
> help protect against off-path attacks.  The methods described in
> [RFC4086] can be used for the Initiate Tag randomization.  Careful" — §5.3.1, `rfc9260.txt:3408-3410`

- Strength: description. Class: wire.
- Check idea: Start many associations. Check that the Initiate Tag values are not predictable from earlier values.

### RFC9260-TAG-3

**The Verification Tag that an endpoint uses in an association does not change during the life time of the association.**

> "Moreover, the Verification Tag value used by either endpoint in a
> given association MUST NOT change during the life time of an
> association.  A new Verification Tag value MUST be used each time the" — §5.3.1, `rfc9260.txt:3415-3417`

- Strength: must not. Class: wire.
- Check idea: Observe all packets of one association. Check that each endpoint uses the same Verification Tag in all of its packets.

### RFC9260-TAG-4

**The endpoint uses a new Verification Tag each time it tears down and sets up again an association to the same peer.**

> "association.  A new Verification Tag value MUST be used each time the
> endpoint tears down and then reestablishes an association to the same
> peer." — §5.3.1, `rfc9260.txt:3417-3419`

- Strength: must. Class: wire.
- Check idea: Close an association and open a new one between the same endpoints. Check that the Initiate Tag of the new association differs from the old one.

### RFC9260-TAG-5

**Addresses that the upper layer gives to the sender of the INIT chunk are CONFIRMED.**

> "1)  Any addresses passed to the sender of the INIT chunk by its upper
>     layer in the request to initialize an association are
>     automatically considered to be CONFIRMED." — §5.4, `rfc9260.txt:3429-3431`

- Strength: description. Class: internal.
- Check idea: The user of endpoint A gives two addresses of endpoint Z. Check that endpoint A sends data to both without a HEARTBEAT probe.

### RFC9260-TAG-6

**For the receiver of the COOKIE ECHO chunk, the only CONFIRMED address is the address to which the INIT ACK packet was sent.**

> "2)  For the receiver of the COOKIE ECHO chunk, the only CONFIRMED
>     address is the address to which the packet containing the INIT
>     ACK chunk was sent." — §5.4, `rfc9260.txt:3433-3435`

- Strength: description. Class: internal.
- Check idea: Endpoint A lists several addresses in its INIT chunk. Check that endpoint Z sends only HEARTBEAT chunks to the other addresses.

### RFC9260-TAG-7

**All other addresses are UNCONFIRMED and are probed for verification.**

> "3)  All other addresses not covered by rules 1 and 2 are considered
>     UNCONFIRMED and are subject to probing for verification." — §5.4, `rfc9260.txt:3437-3438`

- Strength: description. Class: internal.
- Check idea: Run the same case. Check that endpoint Z sends HEARTBEAT chunks to each of the other addresses.

### RFC9260-TAG-8

**To probe an address, the endpoint sends HEARTBEAT chunks with a 64-bit random nonce and a path indicator in the Heartbeat Info parameter.**

> "To probe an address for verification, an endpoint will send HEARTBEAT
> chunks including a 64-bit random nonce and a path indicator (to
> identify the address that the HEARTBEAT chunk is sent to) within the
> Heartbeat Info parameter." — §5.4, `rfc9260.txt:3440-3443`

- Strength: description. Class: wire.
- Check idea: Observe the probe. Check that the Heartbeat Info parameter holds a 64-bit nonce and the path indicator.

### RFC9260-TAG-9

**When a HEARTBEAT ACK chunk arrives with the nonce that was sent to the indicated address, that address is CONFIRMED and usable for data transfer.**

> "Upon receipt of the HEARTBEAT ACK chunk, a verification is made that
> the nonce included in the Heartbeat Info parameter is the one sent to
> the address indicated inside the Heartbeat Info parameter.  When this
> match occurs, the address that the original HEARTBEAT was sent to is
> now considered CONFIRMED and available for normal data transfer." — §5.4, `rfc9260.txt:3445-3449`

- Strength: description. Class: internal.
- Check idea: Endpoint A returns the HEARTBEAT ACK chunk with the right nonce. Check that endpoint Z then sends DATA chunks to that address.

### RFC9260-TAG-10

**The probing starts when the association moves to ESTABLISHED and ends when all paths are confirmed.**

> "These probing procedures are started when an association moves to the
> ESTABLISHED state and are ended when all paths are confirmed." — §5.4, `rfc9260.txt:3451-3452`

- Strength: description. Class: internal.
- Check idea: Establish an association with UNCONFIRMED addresses. Check that HEARTBEAT probes start and end as the text states.

### RFC9260-TAG-11

**In each RTO, the endpoint can send a probe on an active UNCONFIRMED path.**

> "In each RTO, a probe MAY be sent on an active UNCONFIRMED path in an
> attempt to move it to the CONFIRMED state.  If during this probing" — §5.4, `rfc9260.txt:3454-3455`

- Strength: may. Class: wire.
- Check idea: Leave an address UNCONFIRMED. Check that probes appear at most once in each RTO per path.

### RFC9260-TAG-12

**If the path becomes inactive during probing, the probe rate drops to the normal HEARTBEAT rate.**

> "attempt to move it to the CONFIRMED state.  If during this probing
> the path becomes inactive, this rate is lowered to the normal
> HEARTBEAT rate.  At the expiration of the RTO timer, the error" — §5.4, `rfc9260.txt:3455-3457`

- Strength: description. Class: internal.
- Check idea: Make an UNCONFIRMED path inactive. Check that the probe rate drops to the normal HEARTBEAT interval.

### RFC9260-TAG-13

**At the RTO expiry, the error counter of a path that was probed but not CONFIRMED increases by one and goes to path failure detection.**

> "HEARTBEAT rate.  At the expiration of the RTO timer, the error
> counter of any path that was probed but not CONFIRMED is incremented
> by one and subjected to path failure detection, as defined in
> Section 8.2.  When probing UNCONFIRMED addresses, however, the" — §5.4, `rfc9260.txt:3457-3460`

- Strength: description. Class: internal.
- Check idea: Let a probe go unanswered. Check that the path error counter increases by one at each RTO expiry.

### RFC9260-TAG-14

**When it probes UNCONFIRMED addresses, the endpoint does not increment the association error count.**

> "Section 8.2.  When probing UNCONFIRMED addresses, however, the
> association overall error count is not incremented." — §5.4, `rfc9260.txt:3460-3461`

- Strength: description. Class: internal.
- Check idea: Let probes to an UNCONFIRMED address go unanswered. Check that the association error count does not change.

### RFC9260-TAG-15

**The number of packets with HEARTBEAT chunks sent at each RTO is limited by the HB.Max.Burst parameter.**

> "The number of packets containing HEARTBEAT chunks sent at each RTO
> SHOULD be limited by the 'HB.Max.Burst' parameter.  It is an" — §5.4, `rfc9260.txt:3463-3464`

- Strength: should. Class: wire.
- Check idea: Leave many addresses UNCONFIRMED. Check that no more than HB.Max.Burst probe packets leave at one RTO.

### RFC9260-TAG-16

**When a path is confirmed, the endpoint can give an indication to the upper layer.**

> "Whenever a path is confirmed, an indication MAY be given to the upper
> layer." — §5.4, `rfc9260.txt:3468-3469`

- Strength: may. Class: internal.
- Check idea: Confirm a path. Check whether the user gets an indication.

### RFC9260-TAG-17

**An endpoint sends no chunk to an UNCONFIRMED address, except in the cases that follow.**

> "An endpoint MUST NOT send any chunks to an UNCONFIRMED address, with
> the following exceptions:" — §5.4, `rfc9260.txt:3471-3472`

- Strength: must not. Class: wire.
- Check idea: Leave an address UNCONFIRMED. Check that no chunk other than the allowed ones goes to this address.

### RFC9260-TAG-18

**A HEARTBEAT chunk with a nonce can go to an UNCONFIRMED address.**

> "*  A HEARTBEAT chunk including a nonce MAY be sent to an UNCONFIRMED
>    address." — §5.4, `rfc9260.txt:3474-3475`

- Strength: may. Class: wire.
- Check idea: Leave an address UNCONFIRMED. Check that a HEARTBEAT chunk with a nonce may go to it.

### RFC9260-TAG-19

**A HEARTBEAT ACK chunk can go to an UNCONFIRMED address.**

> "*  A HEARTBEAT ACK chunk MAY be sent to an UNCONFIRMED address." — §5.4, `rfc9260.txt:3477`

- Strength: may. Class: wire.
- Check idea: Send a HEARTBEAT chunk from an UNCONFIRMED address. Check that the HEARTBEAT ACK chunk goes back to it.

### RFC9260-TAG-20

**A COOKIE ACK chunk can go to an UNCONFIRMED address, but it is bundled with a HEARTBEAT chunk with a nonce.**

> "*  A COOKIE ACK chunk MAY be sent to an UNCONFIRMED address, but it
>    MUST be bundled with a HEARTBEAT chunk including a nonce.  An" — §5.4, `rfc9260.txt:3479-3480`

- Strength: may. Class: wire.
- Check idea: Echo a cookie from an UNCONFIRMED address. Check that a COOKIE ACK packet to this address also holds a HEARTBEAT chunk with a nonce.

### RFC9260-TAG-21

**An implementation that does not support bundling does not send a COOKIE ACK chunk to an UNCONFIRMED address.**

> "implementation that does not support bundling MUST NOT send a
> COOKIE ACK chunk to an UNCONFIRMED address." — §5.4, `rfc9260.txt:3481-3482`

- Strength: must not. Class: wire.
- Check idea: Use an endpoint without bundling. Echo a cookie from an UNCONFIRMED address. Check that no COOKIE ACK chunk goes to this address.

### RFC9260-TAG-22

**A COOKIE ECHO chunk can go to an UNCONFIRMED address, but it is bundled with a HEARTBEAT chunk with a nonce, and the packet does not exceed the PMTU.**

> "*  A COOKIE ECHO chunk MAY be sent to an UNCONFIRMED address, but it
>    MUST be bundled with a HEARTBEAT chunk including a nonce, and the
>    size of the SCTP packet MUST NOT exceed the PMTU.  If the" — §5.4, `rfc9260.txt:3484-3486`

- Strength: may. Class: wire.
- Check idea: Endpoint A sends a COOKIE ECHO chunk to an UNCONFIRMED address. Check that the packet also holds a HEARTBEAT chunk and is not larger than the PMTU.

### RFC9260-TAG-23

**If bundling is not supported or the packet would exceed the PMTU, the implementation does not send a COOKIE ECHO chunk to an UNCONFIRMED address.**

> "implementation does not support bundling or if the bundled COOKIE
> ECHO chunk plus HEARTBEAT chunk (including nonce) would result in
> an SCTP packet larger than the PMTU, then the implementation MUST
> NOT send a COOKIE ECHO chunk to an UNCONFIRMED address." — §5.4, `rfc9260.txt:3487-3490`

- Strength: must not. Class: wire.
- Check idea: Use a PMTU that is too small for both chunks. Check that no COOKIE ECHO chunk goes to the UNCONFIRMED address.

## XMIT: User data transfer, and the transmission of DATA chunks

### RFC9260-XMIT-1

**An endpoint sends user data only in the ESTABLISHED, SHUTDOWN-PENDING and SHUTDOWN-RECEIVED states.**

> "Data transmission MUST only happen in the ESTABLISHED, SHUTDOWN-
> PENDING, and SHUTDOWN-RECEIVED states.  The only exception to this is" — §6, `rfc9260.txt:3494-3495`

- Strength: must. Class: wire.
- Check idea: Put endpoint A in each state in turn and give it user data. Observe that DATA chunks leave only in the three named states.

### RFC9260-XMIT-2

**An endpoint in the COOKIE-WAIT state may bundle DATA chunks with its outbound COOKIE ECHO chunk.**

> "PENDING, and SHUTDOWN-RECEIVED states.  The only exception to this is
> that DATA chunks are allowed to be bundled with an outbound COOKIE
> ECHO chunk when in the COOKIE-WAIT state." — §6, `rfc9260.txt:3495-3497`

- Strength: description. Class: wire.
- Check idea: Give endpoint A user data while it is in the COOKIE-WAIT state. Observe the packet that carries the COOKIE ECHO chunk and check for bundled DATA chunks.

### RFC9260-XMIT-3

**An endpoint accepts DATA chunks only in the ESTABLISHED, SHUTDOWN-PENDING and SHUTDOWN-SENT states.**

> "DATA chunks MUST only be received according to the rules below in
> ESTABLISHED, SHUTDOWN-PENDING, and SHUTDOWN-SENT states.  A DATA" — §6, `rfc9260.txt:3499-3500`

- Strength: must. Class: end-to-end.
- Check idea: Send a DATA chunk to endpoint Z in each state. Observe that Z accepts and delivers the data only in the three named states.

### RFC9260-XMIT-4

**An endpoint in the CLOSED state treats a received DATA chunk as out of the blue and handles it by the rules of Section 8.4.**

> "ESTABLISHED, SHUTDOWN-PENDING, and SHUTDOWN-SENT states.  A DATA
> chunk received in CLOSED is out of the blue and SHOULD be handled per
> Section 8.4.  A DATA chunk received in any other state SHOULD be" — §6, `rfc9260.txt:3500-3502`

- Strength: should. Class: wire.
- Check idea: Send a DATA chunk to an endpoint with no association. Observe the response required by the out-of-the-blue rules, for example an ABORT chunk.

### RFC9260-XMIT-5

**An endpoint in any other state discards a received DATA chunk.**

> "Section 8.4.  A DATA chunk received in any other state SHOULD be
> discarded." — §6, `rfc9260.txt:3502-3503`

- Strength: should. Class: end-to-end.
- Check idea: Send a DATA chunk to an endpoint in a state not listed for DATA reception, for example COOKIE-WAIT. Observe that the endpoint discards the chunk and delivers no data.

### RFC9260-XMIT-6

**An endpoint processes a received SACK chunk in the ESTABLISHED, SHUTDOWN-PENDING and SHUTDOWN-RECEIVED states.**

> "A SACK chunk MUST be processed in ESTABLISHED, SHUTDOWN-PENDING, and
> SHUTDOWN-RECEIVED states.  An incoming SACK chunk MAY be processed in" — §6, `rfc9260.txt:3505-3506`

- Strength: must. Class: internal.
- Check idea: Send a SACK chunk to endpoint A in each of the three states while A has outstanding DATA chunks. Observe that A treats the acknowledged chunks as acknowledged and stops their retransmission.

### RFC9260-XMIT-7

**An endpoint in the COOKIE-ECHOED state may process an incoming SACK chunk.**

> "SHUTDOWN-RECEIVED states.  An incoming SACK chunk MAY be processed in
> COOKIE-ECHOED.  A SACK chunk in the CLOSED state is out of the blue" — §6, `rfc9260.txt:3506-3507`

- Strength: may. Class: internal.
- Check idea: Send a SACK chunk to endpoint A in the COOKIE-ECHOED state while A has outstanding DATA chunks. Observe whether A treats the chunks as acknowledged.

### RFC9260-XMIT-8

**An endpoint in the CLOSED state treats a received SACK chunk as out of the blue and processes it by the rules of Section 8.4.**

> "COOKIE-ECHOED.  A SACK chunk in the CLOSED state is out of the blue
> and SHOULD be processed according to the rules in Section 8.4.  A" — §6, `rfc9260.txt:3507-3508`

- Strength: should. Class: wire.
- Check idea: Send a SACK chunk to an endpoint with no association. Observe the response required by the out-of-the-blue rules.

### RFC9260-XMIT-9

**An endpoint in any other state discards a received SACK chunk.**

> "and SHOULD be processed according to the rules in Section 8.4.  A
> SACK chunk received in any other state SHOULD be discarded." — §6, `rfc9260.txt:3508-3509`

- Strength: should. Class: end-to-end.
- Check idea: Send a SACK chunk to an endpoint in a state not listed for SACK processing, for example SHUTDOWN-ACK-SENT. Observe that the endpoint discards the chunk and its state does not change.

### RFC9260-XMIT-10

**The data receiver sends SACK chunks.**

> "endpoint that receives a DATA chunk.  A data receiver will transmit
> SACK chunks." — §6, `rfc9260.txt:3517-3518`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks to endpoint Z. Observe that Z, as the data receiver, answers with SACK chunks.

### RFC9260-XMIT-11

**An endpoint fragments a large user message into multiple DATA chunks.**

> "1)  When converting user messages into DATA chunks, an endpoint MUST
> fragment large user messages into multiple DATA chunks.  The size
> of each DATA chunk SHOULD be smaller than or equal to the" — §6, `rfc9260.txt:3543-3545`

- Strength: must. Class: wire.
- Check idea: Give endpoint A a user message larger than one DATA chunk can carry. Observe that A sends the message in several DATA chunks.

### RFC9260-XMIT-12

**The size of each DATA chunk is smaller than or equal to the Association Maximum DATA Chunk Size.**

> "of each DATA chunk SHOULD be smaller than or equal to the
> Association Maximum DATA Chunk Size (AMDCS).  The data receiver" — §6, `rfc9260.txt:3545-3546`

- Strength: should. Class: wire.
- Check idea: Send user messages of many sizes. Check that no DATA chunk exceeds the AMDCS of the association.

### RFC9260-XMIT-13

**The data receiver normally reassembles a fragmented message from DATA chunks before it delivers the message to the user.**

> "Association Maximum DATA Chunk Size (AMDCS).  The data receiver
> will normally reassemble the fragmented message from DATA chunks
> before delivery to the user (see Section 6.9 for details)." — §6, `rfc9260.txt:3546-3548`

- Strength: description. Class: end-to-end.
- Check idea: Send a fragmented message to endpoint Z. Observe that Z delivers the message to its user once, after all fragments arrive.

### RFC9260-XMIT-14

**The sender may bundle multiple DATA and control chunks into one SCTP packet if the packet does not exceed the current PMTU.**

> "2)  Multiple DATA and control chunks MAY be bundled by the sender
> into a single SCTP packet for transmission, as long as the final
> size of the SCTP packet does not exceed the current PMTU.  The" — §6, `rfc9260.txt:3550-3552`

- Strength: may. Class: wire.
- Check idea: Give endpoint A several small messages at the same time. Observe any packet that holds more than one chunk and check that its size is not above the PMTU.

### RFC9260-XMIT-15

**The receiver unbundles a packet into the original chunks.**

> "size of the SCTP packet does not exceed the current PMTU.  The
> receiver will unbundle the packet back into the original chunks." — §6, `rfc9260.txt:3552-3553`

- Strength: description. Class: end-to-end.
- Check idea: Send endpoint Z a packet that holds several chunks. Observe that Z processes each chunk, for example it delivers each DATA chunk.

### RFC9260-XMIT-16

**The sender puts control chunks before DATA chunks in a packet.**

> "receiver will unbundle the packet back into the original chunks.
> Control chunks MUST come before DATA chunks in the packet." — §6, `rfc9260.txt:3553-3554`

- Strength: must. Class: wire.
- Check idea: Cause endpoint A to send a control chunk and DATA chunks in one packet. Check that every control chunk comes before the first DATA chunk.

### RFC9260-XMIT-17

**The data sender may implement fragmentation and bundling.**

> "The fragmentation and bundling mechanisms, as detailed in Sections
> 6.9 and 6.10, are OPTIONAL to implement by the data sender, but they
> MUST be implemented by the data receiver, i.e., an endpoint MUST" — §6, `rfc9260.txt:3556-3558`

- Strength: may. Class: internal.
- Check idea: This statement allows an endpoint without these functions. A test needs no stimulus.

### RFC9260-XMIT-18

**The data receiver properly receives and processes bundled and fragmented data.**

> "MUST be implemented by the data receiver, i.e., an endpoint MUST
> properly receive and process bundled or fragmented data." — §6, `rfc9260.txt:3558-3559`

- Strength: must. Class: end-to-end.
- Check idea: Send endpoint Z bundled packets and fragmented messages. Observe that Z delivers every message complete and in order.

### RFC9260-XMIT-19

**An implementation may have one retransmission timer for each DATA chunk instead of one for each destination transport address.**

> "This document is specified as if there is a single retransmission
> timer per destination transport address, but implementations MAY have
> a retransmission timer for each DATA chunk." — §6.1, `rfc9260.txt:3568-3570`

- Strength: may. Class: internal.
- Check idea: This statement allows a design choice. A test needs no stimulus.

### RFC9260-XMIT-20

**The data sender applies the general rules A to E for the transmission and retransmission of DATA chunks.**

> "The following general rules MUST be applied by the data sender for
> transmission and/or retransmission of outbound DATA chunks:" — §6.1, `rfc9260.txt:3572-3573`

- Strength: must. Class: wire.
- Check idea: Send data under varied window and loss conditions. Check each of the rules A to E that follow.

### RFC9260-XMIT-21

**Rule A: The data sender does not send new data when the rwnd of its peer is smaller than the next DATA chunk, except for zero window probes.**

> "A)  At any given time, the data sender MUST NOT transmit new data to
> any destination transport address if its peer's rwnd indicates
> that the peer has no buffer space (i.e., rwnd is smaller than the
> size of the next DATA chunk; see Section 6.2.1), except for zero
> window probes." — §6.1, `rfc9260.txt:3575-3579`

- Strength: must not. Class: wire.
- Check idea: Let endpoint Z advertise an a_rwnd smaller than the next DATA chunk. Observe that endpoint A sends no new DATA chunk other than a zero window probe.

### RFC9260-XMIT-22

**A zero window probe is a DATA chunk that the sender sends when the receiver has no buffer space.**

> "A zero window probe is a DATA chunk sent when the receiver has no
> buffer space.  This rule allows the sender to probe for a change" — §6.1, `rfc9260.txt:3581-3582`

- Strength: description. Class: wire.
- Check idea: Let endpoint Z advertise a zero window. Observe the DATA chunk that endpoint A sends and treat it as the probe.

### RFC9260-XMIT-23

**The sender sends a zero window probe only when the cwnd allows it.**

> "zero window probe MUST only be sent when the cwnd allows (see
> rule B below).  A zero window probe SHOULD only be sent when all" — §6.1, `rfc9260.txt:3585-3586`

- Strength: must. Class: wire.
- Check idea: Close the receive window of endpoint Z and fill the cwnd of endpoint A. Observe that A sends no probe until the cwnd allows it.

### RFC9260-XMIT-24

**The sender sends a zero window probe only when all outstanding DATA chunks are cumulatively acknowledged and no DATA chunks are in flight.**

> "rule B below).  A zero window probe SHOULD only be sent when all
> outstanding DATA chunks have been cumulatively acknowledged and
> no DATA chunks are in flight.  Senders MUST support zero window" — §6.1, `rfc9260.txt:3586-3588`

- Strength: should. Class: wire.
- Check idea: Close the receive window of endpoint Z while A has outstanding DATA chunks. Observe that A sends no probe until all outstanding chunks are acknowledged.

### RFC9260-XMIT-25

**Every sender supports zero window probing.**

> "no DATA chunks are in flight.  Senders MUST support zero window
> probing." — §6.1, `rfc9260.txt:3588-3589`

- Strength: must. Class: wire.
- Check idea: Let endpoint Z advertise a zero window and then lose the SACK chunk that reopens it. Observe that endpoint A sends a probe and so learns that the window reopened.

### RFC9260-XMIT-26

**Unacknowledged zero window probes do not increment the error counter of the association or of a destination transport address, while SACK chunks keep arriving.**

> "If the sender continues to receive SACK chunks from the peer
> while doing zero window probing, the unacknowledged window probes
> SHOULD NOT increment the error counter for the association or any
> destination transport address.  This is because the receiver" — §6.1, `rfc9260.txt:3591-3594`

- Strength: should not. Class: internal.
- Check idea: Keep the window of endpoint Z closed for a long time while Z sends SACK chunks. Observe that A does not report path failure or association failure.

### RFC9260-XMIT-27

**The sender sends the first zero window probe after 1 RTO when it detects that the receiver closed its window.**

> "The sender SHOULD send the first zero window probe after 1 RTO
> when it detects that the receiver has closed its window and" — §6.1, `rfc9260.txt:3597-3598`

- Strength: should. Class: wire.
- Check idea: Let endpoint Z close its window. Measure the time from the detection until the first probe and compare it with 1 RTO.

### RFC9260-XMIT-28

**The sender increases the interval between zero window probes exponentially.**

> "when it detects that the receiver has closed its window and
> SHOULD increase the probe interval exponentially afterwards." — §6.1, `rfc9260.txt:3598-3599`

- Strength: should. Class: wire.
- Check idea: Keep the window of endpoint Z closed. Measure the times between successive probes. Check that each interval is larger than the one before, by a constant factor.

### RFC9260-XMIT-29

**The sender adjusts the cwnd according to Section 7.2.1 during zero window probing.**

> "Also note that the cwnd SHOULD be adjusted according to
> Section 7.2.1.  Zero window probing does not affect the" — §6.1, `rfc9260.txt:3600-3601`

- Strength: should. Class: internal.
- Check idea: Send zero window probes and observe the cwnd of endpoint A. Compare it with the rules of Section 7.2.1.

### RFC9260-XMIT-30

**Zero window probing does not affect the calculation of cwnd.**

> "Section 7.2.1.  Zero window probing does not affect the
> calculation of cwnd." — §6.1, `rfc9260.txt:3601-3602`

- Strength: description. Class: internal.
- Check idea: Send zero window probes. Check that the sending of a probe does not change the cwnd.

### RFC9260-XMIT-31

**The sender has an algorithm that avoids silly window syndrome when it sends new DATA chunks.**

> "The sender MUST also have an algorithm for sending new DATA
> chunks to avoid silly window syndrome (SWS) as described in
> [RFC1122].  The algorithm can be similar to the one described in
> Section 4.2.3.4 of [RFC1122]." — §6.1, `rfc9260.txt:3604-3607`

- Strength: must. Class: wire.
- Check idea: Let endpoint Z advertise a small receive window. Observe that endpoint A does not send many tiny DATA chunks.

### RFC9260-XMIT-32

**Rule B: The sender does not send new data to a transport address that has cwnd + (PMDCS - 1) or more bytes of data outstanding.**

> "B)  At any given time, the sender MUST NOT transmit new data to a
> given transport address if it has cwnd + (PMDCS - 1) or more
> bytes of data outstanding to that transport address.  If data is" — §6.1, `rfc9260.txt:3609-3611`

- Strength: must not. Class: wire.
- Check idea: Fill the cwnd of a path of endpoint A. Observe that A sends no new DATA chunk while the outstanding bytes are cwnd + (PMDCS - 1) or more.

### RFC9260-XMIT-33

**If data is available and the flightsize is below cwnd, the sender exceeds cwnd by up to PMDCS - 1 bytes on a new transmission.**

> "bytes of data outstanding to that transport address.  If data is
> available, the sender SHOULD exceed cwnd by up to (PMDCS - 1)
> bytes on a new data transmission if the flightsize does not
> currently reach cwnd.  The breach of cwnd MUST constitute one" — §6.1, `rfc9260.txt:3611-3614`

- Strength: should. Class: wire.
- Check idea: Make the flightsize slightly smaller than cwnd. Observe that endpoint A sends a packet that takes the outstanding bytes above cwnd by up to PMDCS - 1 bytes.

### RFC9260-XMIT-34

**The breach of cwnd is one packet only.**

> "currently reach cwnd.  The breach of cwnd MUST constitute one
> packet only." — §6.1, `rfc9260.txt:3614-3615`

- Strength: must. Class: wire.
- Check idea: Make the flightsize slightly smaller than cwnd. Check that A exceeds the cwnd by one packet and then stops.

### RFC9260-XMIT-35

**Rule C: Before it sends new DATA chunks, the sender first sends the DATA chunks that are marked for retransmission, within the current cwnd.**

> "C)  When the time comes for the sender to transmit, before sending
> new DATA chunks, the sender MUST first transmit any DATA chunks
> that are marked for retransmission (limited by the current cwnd)." — §6.1, `rfc9260.txt:3617-3619`

- Strength: must. Class: wire.
- Check idea: Mark DATA chunks for retransmission while endpoint A also has new data. Observe that A sends the marked chunks before any new chunk.

### RFC9260-XMIT-36

**Rule D: The sender uses the parameter Max.Burst to limit the number of packets that it sends at one time.**

> "D)  When the time comes for the sender to transmit new DATA chunks,
> the protocol parameter 'Max.Burst' SHOULD be used to limit the" — §6.1, `rfc9260.txt:3621-3622`

- Strength: should. Class: wire.
- Check idea: Open the window of endpoint A so that it could send many packets. Count the packets in one burst and compare the count with Max.Burst.

### RFC9260-XMIT-37

**The sender may apply the Max.Burst limit by setting cwnd = flightsize + Max.Burst * PMDCS when this value is below cwnd.**

> "number of packets sent.  The limit MAY be applied by adjusting
> cwnd temporarily, as follows:
> 
> if ((flightsize + Max.Burst * PMDCS) < cwnd)
> cwnd = flightsize + Max.Burst * PMDCS" — §6.1, `rfc9260.txt:3623-3627`

- Strength: may. Class: internal.
- Check idea: Run the burst test above. Check that the number of packets in the burst equals Max.Burst.

### RFC9260-XMIT-38

**The sender may apply the Max.Burst limit by limiting the number of packets that its output routine emits.**

> "Or, it MAY be applied by strictly limiting the number of packets
> emitted by the output routine.  When calculating the number of
> packets to transmit, and particularly when using the formula" — §6.1, `rfc9260.txt:3629-3631`

- Strength: may. Class: wire.
- Check idea: Run the burst test above. Check that the number of packets in the burst equals Max.Burst.

### RFC9260-XMIT-39

**The sender does not change the cwnd permanently when it applies the Max.Burst limit.**

> "packets to transmit, and particularly when using the formula
> above, cwnd SHOULD NOT be changed permanently." — §6.1, `rfc9260.txt:3631-3632`

- Strength: should not. Class: internal.
- Check idea: Apply the Max.Burst limit and then compare the cwnd with the value before the burst. Check that the limit left it unchanged.

### RFC9260-XMIT-40

**Rule E: The sender sends as many new DATA chunks as rules A and B allow.**

> "E)  Then, the sender can send as many new DATA chunks as rule A and
> rule B allow." — §6.1, `rfc9260.txt:3634-3635`

- Strength: description. Class: wire.
- Check idea: Open the windows of endpoint A. Check that A sends new DATA chunks until rule A or rule B stops it.

### RFC9260-XMIT-41

**The sender may bundle multiple DATA chunks that are committed for transmission into one packet.**

> "Multiple DATA chunks committed for transmission MAY be bundled in a
> single packet.  Furthermore, DATA chunks being retransmitted MAY be" — §6.1, `rfc9260.txt:3637-3638`

- Strength: may. Class: wire.
- Check idea: Give endpoint A several small messages at once. Observe whether they share a packet.

### RFC9260-XMIT-42

**The sender may bundle retransmitted DATA chunks with new DATA chunks if the packet does not exceed the PMTU.**

> "single packet.  Furthermore, DATA chunks being retransmitted MAY be
> bundled with new DATA chunks, as long as the resulting SCTP packet
> size does not exceed the PMTU.  A ULP can request that no bundling is" — §6.1, `rfc9260.txt:3638-3640`

- Strength: may. Class: wire.
- Check idea: Mark a DATA chunk for retransmission while new data waits. Observe whether one packet holds both and check its size against the PMTU.

### RFC9260-XMIT-43

**A request of the ULP for no bundling only turns off bundling delays. It does not stop all bundling.**

> "size does not exceed the PMTU.  A ULP can request that no bundling is
> performed, but this only turns off any delays that an SCTP
> implementation might be using to increase bundling efficiency.  It
> does not in itself stop all bundling from occurring (i.e., in case of
> congestion or retransmission)." — §6.1, `rfc9260.txt:3640-3644`

- Strength: description. Class: wire.
- Check idea: Ask for no bundling and then cause congestion or a retransmission. Observe that bundling still occurs in these cases.

### RFC9260-XMIT-44

**Before a sender transmits a DATA chunk, it bundles a SACK chunk for any unacknowledged received DATA chunks, if the packet does not exceed the PMTU.**

> "Before an endpoint transmits a DATA chunk, if any received DATA
> chunks have not been acknowledged (e.g., due to delayed ack), the
> sender SHOULD create a SACK chunk and bundle it with the outbound
> DATA chunk, as long as the size of the final SCTP packet does not
> exceed the current PMTU.  See Section 6.2." — §6.1, `rfc9260.txt:3646-3650`

- Strength: should. Class: wire.
- Check idea: Send DATA to endpoint A so that its acknowledgement is delayed. Then give A data to send. Observe a SACK chunk bundled with the outbound DATA chunk.

### RFC9260-XMIT-45

**When the window is full, the sender may still accept send requests from its upper layer.**

> "When the window is full (i.e., transmission is disallowed by rule A
> and/or rule B), the sender MAY still accept send requests from its
> upper layer but MUST transmit no more DATA chunks until some or all" — §6.1, `rfc9260.txt:3652-3654`

- Strength: may. Class: internal.
- Check idea: Fill the window of endpoint A and issue another send request. Observe whether A accepts the request.

### RFC9260-XMIT-46

**When the window is full, the sender transmits no more DATA chunks until acknowledgements and rules A and B allow it again.**

> "upper layer but MUST transmit no more DATA chunks until some or all
> of the outstanding DATA chunks are acknowledged and transmission is
> allowed by rule A and rule B again." — §6.1, `rfc9260.txt:3654-3656`

- Strength: must. Class: wire.
- Check idea: Fill the window of endpoint A and keep it full. Observe that A sends no DATA chunk until a SACK chunk opens the window.

### RFC9260-XMIT-47

**The sender starts the T3-rtx timer of an address at a transmission or retransmission to that address if the timer is not running.**

> "Whenever a transmission or retransmission is made to any address, if
> the T3-rtx timer of that address is not currently running, the sender
> MUST start that timer.  If the timer for that address is already" — §6.1, `rfc9260.txt:3658-3660`

- Strength: must. Class: internal.
- Check idea: Send a DATA chunk to an address whose T3-rtx timer is stopped. Observe that the timer runs after the transmission.

### RFC9260-XMIT-48

**The sender restarts a running T3-rtx timer if the earliest outstanding DATA chunk sent to that address is retransmitted.**

> "MUST start that timer.  If the timer for that address is already
> running, the sender MUST restart the timer if the earliest (i.e.,
> lowest TSN) outstanding DATA chunk sent to that address is being
> retransmitted.  Otherwise, the data sender MUST NOT restart the" — §6.1, `rfc9260.txt:3660-3663`

- Strength: must. Class: internal.
- Check idea: Retransmit the outstanding DATA chunk with the lowest TSN of an address while its timer runs. Observe that the timer restarts.

### RFC9260-XMIT-49

**The data sender does not restart a running T3-rtx timer in any other case.**

> "retransmitted.  Otherwise, the data sender MUST NOT restart the
> timer." — §6.1, `rfc9260.txt:3663-3664`

- Strength: must not. Class: internal.
- Check idea: Send a new DATA chunk to an address whose T3-rtx timer runs. Observe that the timer does not restart.

### RFC9260-XMIT-50

**When the sender starts or restarts the T3-rtx timer, it adjusts the timer value according to the timer rules of Sections 6.3.2 and 6.3.3.**

> "When starting or restarting the T3-rtx timer, the timer value SHOULD
> be adjusted according to the timer rules defined in Sections 6.3.2
> and 6.3.3." — §6.1, `rfc9260.txt:3666-3668`

- Strength: should. Class: internal.
- Check idea: Start the timer after one or more expirations. Check that the timer value is the RTO of the address after any doubling.

### RFC9260-XMIT-51

**The data sender does not use a TSN that is more than 2^31 - 1 above the beginning TSN of the current send window.**

> "The data sender MUST NOT use a TSN that is more than 2^31 - 1 above
> the beginning TSN of the current send window." — §6.1, `rfc9260.txt:3670-3671`

- Strength: must not. Class: wire.
- Check idea: Fill the send window of endpoint A with many outstanding chunks. Check that no TSN is more than 2^31 - 1 above the lowest outstanding TSN.

### RFC9260-XMIT-52

**For each stream, the data sender has no more than 2^16 - 1 ordered user messages in the current send window.**

> "For each stream, the data sender MUST NOT have more than 2^16 - 1
> ordered user messages in the current send window." — §6.1, `rfc9260.txt:3673-3674`

- Strength: must not. Class: wire.
- Check idea: Send a very large number of small ordered messages on one stream without acknowledgement. Check that the messages in the send window number at most 2^16 - 1.

### RFC9260-XMIT-53

**A sender that benefits from an immediate SACK chunk may set the I bit in the DATA chunk header.**

> "Whenever the sender of a DATA chunk can benefit from the
> corresponding SACK chunk being sent back without delay, the sender
> MAY set the I bit in the DATA chunk header.  Please note that why the" — §6.1, `rfc9260.txt:3676-3678`

- Strength: may. Class: wire.
- Check idea: Ask the sender to set the I bit on a DATA chunk. Check the I bit in the DATA chunk header on the link.

### RFC9260-XMIT-54

**The receiver ignores the reason why the sender set the I bit.**

> "MAY set the I bit in the DATA chunk header.  Please note that why the
> sender has set the I bit is irrelevant to the receiver." — §6.1, `rfc9260.txt:3678-3679`

- Strength: description. Class: end-to-end.
- Check idea: Send DATA chunks with the I bit set in different situations. Check that endpoint Z reacts to the bit in the same way every time.

## ACK: Acknowledgement on reception of DATA chunks

### RFC9260-ACK-1

**The endpoint acknowledges each valid DATA chunk that arrives inside its receive window.**

> "The SCTP endpoint MUST always acknowledge the reception of each valid
> DATA chunk when the DATA chunk received is inside its receive window." — §6.2, `rfc9260.txt:3696-3697`

- Strength: must. Class: wire.
- Check idea: Send valid DATA chunks to endpoint Z inside its window. Observe that every TSN is acknowledged by a SACK chunk.

### RFC9260-ACK-2

**When its advertised window is 0, the receiver drops a new DATA chunk with a TSN larger than the largest TSN received so far.**

> "When the receiver's advertised window is 0, the receiver MUST drop
> any new incoming DATA chunk with a TSN larger than the largest TSN
> received so far.  Also, if the new incoming DATA chunk holds a TSN" — §6.2, `rfc9260.txt:3699-3701`

- Strength: must. Class: end-to-end.
- Check idea: Close the window of endpoint Z and send a DATA chunk with a new, higher TSN. Observe that Z drops it and does not deliver it.

### RFC9260-ACK-3

**When the window is 0 and a new DATA chunk has a TSN smaller than the largest TSN received so far, the receiver drops the largest TSN it holds for reordering and accepts the new chunk.**

> "received so far.  Also, if the new incoming DATA chunk holds a TSN
> value less than the largest TSN received so far, then the receiver
> SHOULD drop the largest TSN held for reordering and accept the new
> incoming DATA chunk.  In either case, if such a DATA chunk is" — §6.2, `rfc9260.txt:3701-3704`

- Strength: should. Class: end-to-end.
- Check idea: Close the window of endpoint Z while it holds out-of-order data. Send a DATA chunk with a TSN lower than the highest held TSN. Observe that Z accepts it and drops the highest one.

### RFC9260-ACK-4

**When the receiver drops a DATA chunk for lack of window, it immediately sends a SACK chunk with the current receive window that shows only the DATA chunks accepted so far.**

> "incoming DATA chunk.  In either case, if such a DATA chunk is
> dropped, the receiver MUST immediately send back a SACK chunk with
> the current receive window showing only DATA chunks received and
> accepted so far.  The dropped DATA chunk(s) MUST NOT be included in" — §6.2, `rfc9260.txt:3704-3707`

- Strength: must. Class: wire.
- Check idea: Make endpoint Z drop a DATA chunk with a closed window. Observe an immediate SACK chunk with the current a_rwnd.

### RFC9260-ACK-5

**The SACK chunk does not include a dropped DATA chunk.**

> "accepted so far.  The dropped DATA chunk(s) MUST NOT be included in
> the SACK chunk, as they were not accepted.  The receiver MUST also" — §6.2, `rfc9260.txt:3707-3708`

- Strength: must not. Class: wire.
- Check idea: Check the SACK chunk that follows a drop. Verify that the dropped TSN is neither under the Cumulative TSN Ack nor in a Gap Ack Block.

### RFC9260-ACK-6

**The receiver has an algorithm that advertises its receive window so that it avoids silly window syndrome.**

> "the SACK chunk, as they were not accepted.  The receiver MUST also
> have an algorithm for advertising its receive window to avoid
> receiver silly window syndrome (SWS), as described in [RFC1122].  The
> algorithm can be similar to the one described in Section 4.2.3.3 of
> [RFC1122]." — §6.2, `rfc9260.txt:3708-3712`

- Strength: must. Class: wire.
- Check idea: Let endpoint Z deliver small amounts of data to its user. Observe that Z does not advertise tiny window increases.

### RFC9260-ACK-7

**The receiver follows the delayed acknowledgement guidelines of Section 4.2 of RFC 5681.**

> "The guidelines on the delayed acknowledgement algorithm specified in
> Section 4.2 of [RFC5681] SHOULD be followed.  Specifically, an" — §6.2, `rfc9260.txt:3714-3715`

- Strength: should. Class: wire.
- Check idea: Send DATA chunks to endpoint Z at different rates. Check the timing of the SACK chunks against the rules that follow.

### RFC9260-ACK-8

**The receiver generates an acknowledgement for at least every second packet, not every second DATA chunk.**

> "acknowledgement SHOULD be generated for at least every second packet
> (not every second DATA chunk) received and SHOULD be generated within" — §6.2, `rfc9260.txt:3716-3717`

- Strength: should. Class: wire.
- Check idea: Send packets with one DATA chunk each, then packets with several chunks. Count the packets between SACK chunks. Check that at least every second packet triggers a SACK chunk.

### RFC9260-ACK-9

**The receiver generates an acknowledgement within 200 ms of the arrival of any unacknowledged DATA chunk.**

> "(not every second DATA chunk) received and SHOULD be generated within
> 200 ms of the arrival of any unacknowledged DATA chunk.  In some" — §6.2, `rfc9260.txt:3717-3718`

- Strength: should. Class: wire.
- Check idea: Send one DATA chunk to endpoint Z and measure the time until the SACK chunk. Check that it is at most 200 ms.

### RFC9260-ACK-10

**An SCTP transmitter is never more aggressive in sending SACK chunks than the rules allow.**

> "However, an SCTP transmitter MUST NOT be more aggressive in sending
> SACK chunks than the following algorithms allow." — §6.2, `rfc9260.txt:3721-3722`

- Strength: must not. Class: wire.
- Check idea: Send DATA chunks to endpoint Z at many rates. Check that Z never sends SACK chunks more often than the rules of this section allow.

### RFC9260-ACK-11

**The receiver sends no more than one SACK chunk for every incoming packet, other than to update the offered window.**

> "An SCTP receiver MUST NOT generate more than one SACK chunk for every
> incoming packet, other than to update the offered window as the
> receiving application consumes new data.  When the window opens up," — §6.2, `rfc9260.txt:3724-3726`

- Strength: must not. Class: wire.
- Check idea: Send single packets to endpoint Z and count the SACK chunks. Check that each packet causes at most one SACK chunk, apart from window updates.

### RFC9260-ACK-12

**When the window opens up, the receiver sends additional SACK chunks to update the window even if no new data arrives.**

> "receiving application consumes new data.  When the window opens up,
> an SCTP receiver SHOULD send additional SACK chunks to update the
> window even if no new data is received.  The receiver MUST avoid" — §6.2, `rfc9260.txt:3726-3728`

- Strength: should. Class: wire.
- Check idea: Close the window of endpoint Z. Let Z's user consume the data. Observe a SACK chunk that carries the larger a_rwnd without new data.

### RFC9260-ACK-13

**The receiver avoids sending a large number of window updates, in particular large bursts of them.**

> "window even if no new data is received.  The receiver MUST avoid
> sending a large number of window updates -- in particular, large
> bursts of them.  One way to achieve this is to send a window update" — §6.2, `rfc9260.txt:3728-3730`

- Strength: must. Class: wire.
- Check idea: Let the user of endpoint Z consume data in small steps. Count the window update SACK chunks. Check that no burst of updates occurs.

### RFC9260-ACK-14

**The administrator may configure the maximum delay for generating an acknowledgement.**

> "Implementation Note: The maximum delay for generating an
> acknowledgement MAY be configured by the SCTP administrator, either
> statically or dynamically, in order to meet the specific timing
> requirement of the protocol being carried." — §6.2, `rfc9260.txt:3734-3737`

- Strength: may. Class: internal.
- Check idea: Set a lower maximum delay and send one DATA chunk. Check that the SACK delay follows the new value.

### RFC9260-ACK-15

**An implementation does not allow SACK.Delay to be configured above 500 ms.**

> "An implementation MUST NOT allow the maximum delay (protocol
> parameter 'SACK.Delay') to be configured to be more than 500 ms.  In" — §6.2, `rfc9260.txt:3739-3740`

- Strength: must not. Class: internal.
- Check idea: Try to set SACK.Delay above 500 ms. Check that the implementation refuses the value or limits it to 500 ms.

### RFC9260-ACK-16

**An implementation may lower SACK.Delay below 500 ms. It does not raise it above 500 ms.**

> "other words, an implementation MAY lower the value of 'SACK.Delay'
> below 500 ms but MUST NOT raise it above 500 ms." — §6.2, `rfc9260.txt:3741-3742`

- Strength: may (lowering), must not (raising). Class: internal.
- Check idea: Set SACK.Delay below 500 ms and check the delay of the SACK chunk. Then try a value above 500 ms and check that it is not used.

### RFC9260-ACK-17

**The receiver sends acknowledgements in SACK chunks.**

> "Acknowledgements MUST be sent in SACK chunks unless shutdown was
> requested by the ULP, in which case an endpoint MAY send an" — §6.2, `rfc9260.txt:3744-3745`

- Strength: must. Class: wire.
- Check idea: Send DATA chunks to endpoint Z with no shutdown requested. Check that every acknowledgement is a SACK chunk.

### RFC9260-ACK-18

**After the ULP requests a shutdown, the endpoint may acknowledge DATA in the SHUTDOWN chunk.**

> "requested by the ULP, in which case an endpoint MAY send an
> acknowledgement in the SHUTDOWN chunk.  A SACK chunk can acknowledge" — §6.2, `rfc9260.txt:3745-3746`

- Strength: may. Class: wire.
- Check idea: Let the user of endpoint Z request a shutdown after it received DATA. Observe whether the SHUTDOWN chunk carries the acknowledgement.

### RFC9260-ACK-19

**One SACK chunk can acknowledge multiple DATA chunks.**

> "acknowledgement in the SHUTDOWN chunk.  A SACK chunk can acknowledge
> the reception of multiple DATA chunks.  See Section 3.3.4 for SACK" — §6.2, `rfc9260.txt:3746-3747`

- Strength: description. Class: wire.
- Check idea: Send several DATA chunks in one packet. Observe one SACK chunk that acknowledges all of them.

### RFC9260-ACK-20

**The endpoint fills the Cumulative TSN Ack field with the latest sequential TSN of a valid DATA chunk that it received.**

> "chunk format.  In particular, the SCTP endpoint MUST fill in the
> Cumulative TSN Ack field to indicate the latest sequential TSN (of a
> valid DATA chunk) it has received.  Any received DATA chunks with TSN" — §6.2, `rfc9260.txt:3748-3750`

- Strength: must. Class: wire.
- Check idea: Send DATA chunks with TSNs 1, 2 and 4. Check that the Cumulative TSN Ack of the SACK chunk is 2.

### RFC9260-ACK-21

**The Gap Ack Block fields report the received DATA chunks with a TSN greater than the Cumulative TSN Ack.**

> "valid DATA chunk) it has received.  Any received DATA chunks with TSN
> greater than the value in the Cumulative TSN Ack field are reported
> in the Gap Ack Block fields.  The SCTP endpoint MUST report as many" — §6.2, `rfc9260.txt:3750-3752`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks with TSNs 1, 2 and 4. Check that the SACK chunk reports TSN 4 in a Gap Ack Block.

### RFC9260-ACK-22

**The endpoint reports as many Gap Ack Blocks as fit in one SACK chunk without a packet larger than the PMTU.**

> "in the Gap Ack Block fields.  The SCTP endpoint MUST report as many
> Gap Ack Blocks as can fit in a single SACK chunk such that the size
> of the SCTP packet does not exceed the current PMTU." — §6.2, `rfc9260.txt:3752-3754`

- Strength: must. Class: wire.
- Check idea: Create many gaps in the received TSNs, more than fit in one packet. Check that the SACK chunk holds as many blocks as the PMTU allows.

### RFC9260-ACK-23

**The endpoint uses a SACK chunk, not a SHUTDOWN chunk, to acknowledge DATA chunks that arrive out of order.**

> "The SHUTDOWN chunk does not contain Gap Ack Block fields.  Therefore,
> the endpoint SHOULD use a SACK chunk instead of the SHUTDOWN chunk to
> acknowledge DATA chunks received out of order." — §6.2, `rfc9260.txt:3756-3758`

- Strength: should. Class: wire.
- Check idea: Send DATA chunks out of order to endpoint Z and then let Z's user request a shutdown. Check that a SACK chunk reports the gap.

### RFC9260-ACK-24

**When a packet has a DATA chunk with the I bit set, the receiver does not delay the SACK chunk and responds immediately.**

> "Upon receipt of an SCTP packet containing a DATA chunk with the I bit
> set, the receiver SHOULD NOT delay the sending of the corresponding
> SACK chunk, i.e., the receiver SHOULD immediately respond with the
> corresponding SACK chunk." — §6.2, `rfc9260.txt:3760-3763`

- Strength: should not (delay), should (respond immediately). Class: wire.
- Check idea: Send a DATA chunk with the I bit set to endpoint Z. Check that the SACK chunk follows without the usual delay.

### RFC9260-ACK-25

**When a packet has only duplicate DATA chunks, the endpoint immediately sends a SACK chunk.**

> "When a packet arrives with duplicate DATA chunk(s) and with no new
> DATA chunk(s), the endpoint MUST immediately send a SACK chunk with
> no delay.  If a packet arrives with duplicate DATA chunk(s) bundled" — §6.2, `rfc9260.txt:3765-3767`

- Strength: must. Class: wire.
- Check idea: Send a DATA chunk twice. After the duplicate arrives, observe an immediate SACK chunk.

### RFC9260-ACK-26

**When a packet has duplicate DATA chunks bundled with new DATA chunks, the endpoint may immediately send a SACK chunk.**

> "no delay.  If a packet arrives with duplicate DATA chunk(s) bundled
> with new DATA chunks, the endpoint MAY immediately send a SACK chunk." — §6.2, `rfc9260.txt:3767-3768`

- Strength: may. Class: wire.
- Check idea: Send a packet with one duplicate and one new DATA chunk. Observe whether a SACK chunk follows without delay.

### RFC9260-ACK-27

**The SACK chunk reports the duplicate TSNs as duplicate.**

> "original SACK chunk was lost and the peer's RTO has expired.  The
> duplicate TSN number(s) SHOULD be reported in the SACK chunk as
> duplicate." — §6.2, `rfc9260.txt:3770-3772`

- Strength: should. Class: wire.
- Check idea: Send a DATA chunk twice. Check that the SACK chunk lists the TSN in a Duplicate TSN field.

### RFC9260-ACK-28

**An endpoint that receives a SACK chunk may use the duplicate TSN information to find out whether SACK chunk loss occurs.**

> "When an endpoint receives a SACK chunk, it MAY use the duplicate TSN
> information to determine if SACK chunk loss is occurring.  Further
> use of this data is for future study." — §6.2, `rfc9260.txt:3774-3776`

- Strength: may. Class: internal.
- Check idea: This statement allows an optional use of the information. A test needs no stimulus.

### RFC9260-ACK-29

**The data receiver is responsible for the maintenance of its receive buffers.**

> "The data receiver is responsible for maintaining its receive buffers." — §6.2, `rfc9260.txt:3778`

- Strength: description. Class: internal.
- Check idea: Fill the receive buffers of endpoint Z. Check that Z alone advertises the window.

### RFC9260-ACK-30

**The data receiver notifies the data sender in a timely way of changes in its ability to receive data.**

> "The data receiver SHOULD notify the data sender in a timely manner of
> changes in its ability to receive data.  How an implementation" — §6.2, `rfc9260.txt:3779-3780`

- Strength: should. Class: wire.
- Check idea: Change the free buffer space of endpoint Z. Observe a SACK chunk with the new a_rwnd without undue delay.

### RFC9260-ACK-31

**At the start of the association, the endpoint tells the peer its receive buffer space in the INIT or INIT ACK chunk and sets a_rwnd to this value.**

> "A)  At initialization of the association, the endpoint tells the peer
> how much receive buffer space it has allocated to the association
> in the INIT or INIT ACK chunk.  The endpoint sets a_rwnd to this
> value." — §6.2, `rfc9260.txt:3786-3789`

- Strength: description. Class: wire.
- Check idea: Observe the Advertised Receiver Window Credit in the INIT or INIT ACK chunk. Check that the first a_rwnd in a SACK chunk is consistent with it.

### RFC9260-ACK-32

**When DATA chunks are received and buffered, the receiver decrements a_rwnd by the number of bytes buffered.**

> "B)  As DATA chunks are received and buffered, decrement a_rwnd by the
> number of bytes received and buffered.  This is, in effect,
> closing rwnd at the data sender and restricting the amount of
> data it can transmit." — §6.2, `rfc9260.txt:3791-3794`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks to endpoint Z that its user does not read. Check that the a_rwnd in the SACK chunk falls by the bytes received.

### RFC9260-ACK-33

**When DATA chunks are delivered to the ULP, the receiver increments a_rwnd by the number of bytes delivered.**

> "C)  As DATA chunks are delivered to the ULP and released from the
> receive buffers, increment a_rwnd by the number of bytes
> delivered to the upper layer.  This is, in effect, opening up
> rwnd on the data sender and allowing it to send more data.  The" — §6.2, `rfc9260.txt:3796-3799`

- Strength: description. Class: wire.
- Check idea: Let the user of endpoint Z read buffered data. Check that the a_rwnd in the next SACK chunk rises by the bytes delivered.

### RFC9260-ACK-34

**The data receiver does not increment a_rwnd unless it released bytes from its receive buffer, for example not for fragments in a reassembly queue.**

> "rwnd on the data sender and allowing it to send more data.  The
> data receiver SHOULD NOT increment a_rwnd unless it has released
> bytes from its receive buffer.  For example, if the receiver is
> holding fragmented DATA chunks in a reassembly queue, it SHOULD
> NOT increment a_rwnd." — §6.2, `rfc9260.txt:3799-3803`

- Strength: should not. Class: wire.
- Check idea: Send only some fragments of a fragmented message. Check that the a_rwnd does not rise.

### RFC9260-ACK-35

**When it sends a SACK chunk, the data receiver places the current value of a_rwnd in the a_rwnd field.**

> "D)  When sending a SACK chunk, the data receiver SHOULD place the
> current value of a_rwnd into the a_rwnd field.  The data receiver" — §6.2, `rfc9260.txt:3805-3806`

- Strength: should. Class: wire.
- Check idea: Compare the a_rwnd field of a SACK chunk with the free buffer space of endpoint Z at that time.

### RFC9260-ACK-36

**The data receiver takes into account that the data sender does not retransmit DATA chunks that the Cumulative TSN Ack acknowledges.**

> "current value of a_rwnd into the a_rwnd field.  The data receiver
> SHOULD take into account that the data sender will not retransmit
> DATA chunks that are acked via the Cumulative TSN Ack (i.e., will
> drop from its retransmit queue)." — §6.2, `rfc9260.txt:3806-3809`

- Strength: should. Class: wire.
- Check idea: Send DATA chunks that move the Cumulative TSN Ack forward. Check that the a_rwnd in the SACK chunk reflects the space the data sender no longer needs to retransmit.

### RFC9260-ACK-37

**The data receiver may drop DATA chunks that it received but did not release to the ULP, even if it acknowledged them in Gap Ack Blocks.**

> "Under certain circumstances, the data receiver MAY drop DATA chunks
> that it has received but has not released from its receive buffers
> (i.e., delivered to the ULP).  These DATA chunks might have been
> acked in Gap Ack Blocks.  For example, the data receiver might be
> holding data in its receive buffers while reassembling a fragmented
> user message from its peer when it runs out of receive buffer space.
> It MAY drop these DATA chunks even though it has acknowledged them in" — §6.2, `rfc9260.txt:3811-3817`

- Strength: may. Class: end-to-end.
- Check idea: Fill the receive buffers of endpoint Z with out-of-order and fragmented data. Observe whether Z drops chunks it acknowledged in a gap block.

### RFC9260-ACK-38

**After it drops DATA chunks, the data receiver does not include them in Gap Ack Blocks until they are received again.**

> "Gap Ack Blocks.  If a data receiver drops DATA chunks, it MUST NOT
> include them in Gap Ack Blocks in subsequent SACK chunks until they
> are received again via retransmission.  In addition, the endpoint" — §6.2, `rfc9260.txt:3818-3820`

- Strength: must not. Class: wire.
- Check idea: Make endpoint Z drop acknowledged chunks. Check that later SACK chunks leave their TSNs out of the Gap Ack Blocks until retransmission.

### RFC9260-ACK-39

**The endpoint accounts for dropped data when it calculates a_rwnd.**

> "are received again via retransmission.  In addition, the endpoint
> SHOULD take into account the dropped data when calculating its
> a_rwnd." — §6.2, `rfc9260.txt:3820-3822`

- Strength: should. Class: wire.
- Check idea: Make endpoint Z drop acknowledged chunks. Check that the a_rwnd reflects the freed space.

### RFC9260-ACK-40

**An endpoint does not revoke a SACK chunk and discard data, except in extreme circumstances such as lack of buffer space.**

> "An endpoint SHOULD NOT revoke a SACK chunk and discard data.  Only in
> extreme circumstances might an endpoint use this procedure (such as
> out of buffer space).  The data receiver SHOULD take into account" — §6.2, `rfc9260.txt:3824-3826`

- Strength: should not. Class: end-to-end.
- Check idea: Send out-of-order data to endpoint Z with ample buffer space. Check that Z keeps all data that it acknowledged.

### RFC9260-ACK-41

**The data receiver takes into account that dropping acknowledged data can cause suboptimal retransmission by the data sender.**

> "out of buffer space).  The data receiver SHOULD take into account
> that dropping data that has been acked in Gap Ack Blocks can result
> in suboptimal retransmission strategies in the data sender and thus
> in suboptimal performance." — §6.2, `rfc9260.txt:3826-3829`

- Strength: should. Class: internal.
- Check idea: This statement advises on a design trade-off. A test needs no stimulus.

### RFC9260-ACK-42

**An endpoint that receives a DATA chunk with no user data (Length field 16) sends an ABORT chunk with a "No User Data" error cause.**

> "If an endpoint receives a DATA chunk with no user data (i.e., the
> Length field is set to 16), it SHOULD send an ABORT chunk with a "No
> User Data" error cause." — §6.2, `rfc9260.txt:3859-3861`

- Strength: should. Class: error-signal.
- Check idea: Send endpoint Z a DATA chunk with the Length field set to 16. Observe an ABORT chunk with the No User Data error cause.

### RFC9260-ACK-43

**An endpoint does not send a DATA chunk with no user data part.**

> "An endpoint SHOULD NOT send a DATA chunk with no user data part.
> This avoids the need to be able to return a zero-length user message" — §6.2, `rfc9260.txt:3863-3864`

- Strength: should not. Class: wire.
- Check idea: Send user messages of many sizes, including empty ones, through endpoint A. Check that no DATA chunk has a Length field of 16.

## SACKP: Processing a received SACK chunk

### RFC9260-SACKP-1

**Each SACK chunk carries an a_rwnd value that is the receive buffer space left at the data receiver when it sent the chunk.**

> "Each SACK chunk an endpoint receives contains an a_rwnd value.  This
> value represents the amount of buffer space the data receiver, at the
> time of transmitting the SACK chunk, has left of its total receive
> buffer space (as specified in the INIT/INIT ACK chunk).  Using" — §6.2.1, `rfc9260.txt:3870-3873`

- Strength: description. Class: wire.
- Check idea: Send DATA chunks to endpoint Z. Check that the a_rwnd of each SACK chunk equals the buffer space left at that time.

### RFC9260-SACKP-2

**The endpoint calculates the rwnd from the a_rwnd, the Cumulative TSN Ack and the Gap Ack Blocks of a received SACK chunk by the rules A to D.**

> "An endpoint SHOULD use the following rules to calculate the rwnd,
> using the a_rwnd value, the Cumulative TSN Ack, and Gap Ack Blocks in
> a received SACK chunk." — §6.2.1, `rfc9260.txt:3888-3890`

- Strength: should. Class: internal.
- Check idea: Send endpoint A SACK chunks with known values. Check the rwnd of A against rules A to D.

### RFC9260-SACKP-3

**Rule A: At the start of the association, the endpoint sets rwnd to the a_rwnd that the peer sent in its INIT or INIT ACK chunk.**

> "A)  At the establishment of the association, the endpoint initializes
> the rwnd to the Advertised Receiver Window Credit (a_rwnd) the
> peer specified in the INIT or INIT ACK chunk." — §6.2.1, `rfc9260.txt:3892-3894`

- Strength: description. Class: internal.
- Check idea: Set up an association with a known a_rwnd in the INIT or INIT ACK chunk. Check that the amount of data endpoint A sends first matches this value.

### RFC9260-SACKP-4

**Rule B: Whenever a DATA chunk is transmitted or retransmitted, the endpoint subtracts the data size of the chunk from the rwnd of the peer.**

> "B)  Any time a DATA chunk is transmitted (or retransmitted) to a
> peer, the endpoint subtracts the data size of the chunk from the
> rwnd of that peer." — §6.2.1, `rfc9260.txt:3896-3898`

- Strength: description. Class: internal.
- Check idea: Send DATA chunks to a peer that advertises a known a_rwnd. Check that the sender stops when the sum of the data sizes reaches the rwnd.

### RFC9260-SACKP-5

**Rule C: Whenever a DATA chunk is marked for retransmission, the endpoint adds the data size of the chunk to the rwnd.**

> "C)  Any time a DATA chunk is marked for retransmission, either via
> T3-rtx timer expiration (Section 6.3.3) or via Fast Retransmit
> (Section 7.2.4), add the data size of those chunks to the rwnd." — §6.2.1, `rfc9260.txt:3900-3902`

- Strength: description. Class: internal.
- Check idea: Cause a T3-rtx expiration or a Fast Retransmit. Check that the sender can send the retransmission although the earlier transmission used the window.

### RFC9260-SACKP-6

**Rule D: The endpoint applies steps i to iv every time a SACK chunk arrives.**

> "D)  Any time a SACK chunk arrives, the endpoint performs the
> following:" — §6.2.1, `rfc9260.txt:3904-3905`

- Strength: description. Class: internal.
- Check idea: Send endpoint A SACK chunks and check the effect of each step that follows.

### RFC9260-SACKP-7

**Rule D i: The endpoint drops a SACK chunk whose Cumulative TSN Ack is less than the Cumulative TSN Ack Point.**

> "i)    If Cumulative TSN Ack is less than the Cumulative TSN Ack
> Point, then drop the SACK chunk.  Since Cumulative TSN Ack" — §6.2.1, `rfc9260.txt:3907-3908`

- Strength: description. Class: end-to-end.
- Check idea: Send endpoint A a SACK chunk with a Cumulative TSN Ack below the Cumulative TSN Ack Point. Check that A ignores its a_rwnd and acknowledgements.

### RFC9260-SACKP-8

**Rule D ii: The endpoint sets rwnd to the new a_rwnd minus the bytes still outstanding after the Cumulative TSN Ack and the Gap Ack Blocks.**

> "ii)   Set rwnd equal to the newly received a_rwnd minus the
> number of bytes still outstanding after processing the
> Cumulative TSN Ack and the Gap Ack Blocks." — §6.2.1, `rfc9260.txt:3913-3915`

- Strength: description. Class: internal.
- Check idea: Send a SACK chunk with a known a_rwnd, a Cumulative TSN Ack and a Gap Ack Block. Check that the amount A sends next equals a_rwnd minus the outstanding bytes.

### RFC9260-SACKP-9

**Rule D iii: When a SACK chunk misses a TSN that a Gap Ack Block acknowledged earlier, the endpoint counts one miss indication towards Fast Retransmit.**

> "iii)  If the SACK chunk is missing a TSN that was previously
> acknowledged via a Gap Ack Block (e.g., the data receiver
> reneged on the data), then consider the corresponding DATA
> that might be possibly missing: Count one miss indication
> towards Fast Retransmit as described in Section 7.2.4, and" — §6.2.1, `rfc9260.txt:3917-3921`

- Strength: description. Class: internal.
- Check idea: Acknowledge a TSN in a Gap Ack Block and then send a SACK chunk that omits it. Check that the miss counter of the chunk is one higher.

### RFC9260-SACKP-10

**Rule D iii: In that case the endpoint starts T3-rtx for the destination address of the original transmission, if no retransmit timer runs there.**

> "towards Fast Retransmit as described in Section 7.2.4, and
> if no retransmit timer is running for the destination
> address to which the DATA chunk was originally transmitted,
> then T3-rtx is started for that destination address." — §6.2.1, `rfc9260.txt:3921-3924`

- Strength: description. Class: internal.
- Check idea: Repeat the revoked-gap test with the T3-rtx timer stopped. Check that the timer runs for the original destination address.

### RFC9260-SACKP-11

**Rule D iv: When the Cumulative TSN Ack matches or exceeds the Fast Recovery exit point, the endpoint exits Fast Recovery.**

> "iv)   If the Cumulative TSN Ack matches or exceeds the Fast
> Recovery exit point (Section 7.2.4), Fast Recovery is
> exited." — §6.2.1, `rfc9260.txt:3926-3928`

- Strength: description. Class: internal.
- Check idea: Enter Fast Recovery and then send a SACK chunk that reaches the exit point. Check that Fast Recovery ends.

## RTO: The retransmission timer: RTO calculation, timer rules, T3-rtx expiration

### RFC9260-RTO-1

**An endpoint uses the retransmission timer T3-rtx to ensure data delivery without feedback from its peer. The duration of the timer is the RTO.**

> "An SCTP endpoint uses a retransmission timer T3-rtx to ensure data
> delivery in the absence of any feedback from its peer.  The duration
> of this timer is referred to as RTO (retransmission timeout)." — §6.3, `rfc9260.txt:3932-3934`

- Strength: description. Class: internal.
- Check idea: Send a DATA chunk and drop all replies. Measure the time until the retransmission and compare it with the RTO.

### RFC9260-RTO-2

**An endpoint calculates a separate RTO for each destination transport address of a multi-homed peer.**

> "When an endpoint's peer is multi-homed, the endpoint will calculate a
> separate RTO for each different destination transport address of its
> peer endpoint." — §6.3, `rfc9260.txt:3936-3938`

- Strength: description. Class: internal.
- Check idea: Make the round-trip times to two addresses of a peer differ. Check that the T3-rtx durations differ and follow the path times.

### RFC9260-RTO-3

**An endpoint keeps the state variables SRTT and RTTVAR for each destination transport address.**

> "manages its retransmission timer.  To compute the current RTO, an
> endpoint maintains two state variables per destination transport
> address: SRTT (smoothed round-trip time) and RTTVAR (round-trip time
> variation)." — §6.3, `rfc9260.txt:3941-3944`

- Strength: description. Class: internal.
- Check idea: Make the round-trip times to two addresses differ. Check that the RTO values of the addresses stay independent.

### RFC9260-RTO-4

**Rule C1: Until an RTT measurement is made for a destination transport address, the RTO is RTO.Initial.**

> "C1)  Until an RTT measurement has been made for a packet sent to the
> given destination transport address, set RTO to the protocol
> parameter 'RTO.Initial'." — §6.3.1, `rfc9260.txt:3951-3953`

- Strength: description. Class: internal.
- Check idea: Send the first DATA chunk to a new address and drop it. Measure the time of the T3-rtx expiration. Compare it with RTO.Initial.

### RFC9260-RTO-5

**Rule C2: At the first RTT measurement R, the endpoint sets SRTT = R, RTTVAR = R/2 and RTO = SRTT + 4 * RTTVAR.**

> "C2)  When the first RTT measurement R is made, perform:
> 
> SRTT = R
> RTTVAR = R/2
> RTO = SRTT + 4 * RTTVAR" — §6.3.1, `rfc9260.txt:3955-3959`

- Strength: description. Class: internal.
- Check idea: Delay the first acknowledgement by a known time R. Then lose a DATA chunk and measure the RTO. It is 3 * R, subject to rules C6 and G1.

### RFC9260-RTO-6

**Rule C3: At a new RTT measurement R', the endpoint sets RTTVAR = (1 - RTO.Beta) * RTTVAR + RTO.Beta * |SRTT - R'| and SRTT = (1 - RTO.Alpha) * SRTT + RTO.Alpha * R'.**

> "C3)  When a new RTT measurement R' is made, perform:
> 
> RTTVAR = (1 - RTO.Beta) * RTTVAR + RTO.Beta * |SRTT - R'|
> SRTT = (1 - RTO.Alpha) * SRTT + RTO.Alpha * R'" — §6.3.1, `rfc9260.txt:3961-3964`

- Strength: description. Class: internal.
- Check idea: Give the sender a series of acknowledgements with known delays. Compute SRTT and RTTVAR by the formulas. Compare the resulting RTO with the measured T3-rtx duration.

### RFC9260-RTO-7

**The update of RTTVAR uses the value of SRTT from before the update of SRTT.**

> "Note: The value of SRTT used in the update to RTTVAR is its
> value before updating SRTT itself using the second assignment." — §6.3.1, `rfc9260.txt:3966-3967`

- Strength: description. Class: internal.
- Check idea: Use the series of known delays from the C3 test. Check that the computed RTTVAR uses the old SRTT.

### RFC9260-RTO-8

**After the computation of rule C3, the endpoint sets RTO = SRTT + 4 * RTTVAR.**

> "After the computation, update:
> 
> RTO = SRTT + 4 * RTTVAR" — §6.3.1, `rfc9260.txt:3969-3971`

- Strength: description. Class: internal.
- Check idea: Use the series of known delays from the C3 test. Check the RTO after each measurement.

### RFC9260-RTO-9

**Rule C4: When data is in flight and rule C5 allows it, the endpoint makes a new RTT measurement each round trip.**

> "C4)  When data is in flight and when allowed by rule C5 below, a new
> RTT measurement MUST be made each round trip.  Furthermore, new
> RTT measurements SHOULD be made no more than once per round trip" — §6.3.1, `rfc9260.txt:3973-3975`

- Strength: must. Class: internal.
- Check idea: Send a steady flow of data without retransmission. Check that the RTO follows a measurement from each round trip.

### RFC9260-RTO-10

**Rule C4: The endpoint makes new RTT measurements no more than once per round trip for a destination transport address.**

> "RTT measurements SHOULD be made no more than once per round trip
> for a given destination transport address.  There are two" — §6.3.1, `rfc9260.txt:3975-3976`

- Strength: should. Class: internal.
- Check idea: Send many DATA chunks in one round trip. Check that the RTO changes only once per round trip.

### RFC9260-RTO-11

**Rule C4: If the endpoint measures more often, it adjusts RTO.Alpha and RTO.Beta so that SRTT and RTTVAR change at about the same rate per round trip.**

> "significant benefit [ALLMAN99]; second, if measurements are made
> more often, then the values of 'RTO.Alpha' and 'RTO.Beta' in
> rule C3 above SHOULD be adjusted so that SRTT and RTTVAR still
> adjust to changes at roughly the same rate (in terms of how many
> round trips it takes them to reflect new values) as they would
> if making only one measurement per round trip and using
> 'RTO.Alpha' and 'RTO.Beta' as given in rule C3.  However, the" — §6.3.1, `rfc9260.txt:3979-3985`

- Strength: should. Class: internal.
- Check idea: This rule applies only when an endpoint measures more than once per round trip. A test checks the rate of change of the RTO per round trip.

### RFC9260-RTO-12

**Rule C5 (Karn's algorithm): The endpoint makes no RTT measurement from a chunk that was retransmitted.**

> "C5)  Karn's algorithm: RTT measurements MUST NOT be made using chunks
> that were retransmitted (and thus for which it is ambiguous
> whether the reply was for the first instance of the chunk or for
> a later instance)." — §6.3.1, `rfc9260.txt:3988-3991`

- Strength: must not. Class: internal.
- Check idea: Retransmit a DATA chunk and acknowledge it late. Check that the RTO does not use this acknowledgement as a measurement.

### RFC9260-RTO-13

**Rule C5: The endpoint makes an RTT measurement from a DATA chunk with TSN r only if no DATA chunk with a TSN up to r was retransmitted since the first send of r.**

> "RTT measurements SHOULD only be made using a DATA chunk with TSN
> r if no DATA chunk with TSN less than or equal to r was
> retransmitted since the DATA chunk with TSN r was sent first." — §6.3.1, `rfc9260.txt:3993-3995`

- Strength: should. Class: internal.
- Check idea: Retransmit a chunk with a low TSN and then acknowledge a later chunk. Check that the later chunk gives no RTT measurement.

### RFC9260-RTO-14

**Rule C6: When the RTO is computed, a value below RTO.Min is rounded up to RTO.Min.**

> "C6)  Whenever RTO is computed, if it is less than 'RTO.Min' seconds,
> then it is rounded up to 'RTO.Min' seconds.  The reason for this" — §6.3.1, `rfc9260.txt:3997-3998`

- Strength: description. Class: internal.
- Check idea: Use very short round-trip times. Check that the T3-rtx duration is not below RTO.Min.

### RFC9260-RTO-15

**Rule C7: The endpoint may put a maximum on the RTO, provided that the maximum is at least RTO.Max.**

> "C7)  A maximum value MAY be placed on RTO, provided it is at least
> 'RTO.Max' seconds." — §6.3.1, `rfc9260.txt:4002-4003`

- Strength: may. Class: internal.
- Check idea: Cause repeated T3-rtx expirations. Check that the RTO does not exceed the chosen maximum, and that this maximum is not below RTO.Max.

### RFC9260-RTO-16

**Rule G1: When RTTVAR is computed and RTTVAR is 0, the endpoint sets RTTVAR to the clock granularity G.**

> "There is no requirement for the clock granularity G used for
> computing RTT measurements and the different state variables, other
> than:
> 
> G1)  Whenever RTTVAR is computed, if RTTVAR == 0, then adjust RTTVAR
> = G." — §6.3.1, `rfc9260.txt:4005-4010`

- Strength: description. Class: internal.
- Check idea: Use a constant round-trip time so that RTTVAR becomes 0. Check that RTTVAR becomes G and the RTO is SRTT + 4 * G.

### RFC9260-RTO-17

**Rule R1: When a DATA chunk is sent to an address, including a retransmission, the endpoint starts the T3-rtx timer if it is not running, to expire after the RTO of that address.**

> "R1)  Every time a DATA chunk is sent to any address (including a
> retransmission), if the T3-rtx timer of that address is not
> running, start it running so that it will expire after the RTO
> of that address.  The RTO used here is that obtained after any" — §6.3.2, `rfc9260.txt:4022-4025`

- Strength: description. Class: internal.
- Check idea: Send a DATA chunk to an address with the timer stopped. Check that the timer expires after the RTO of that address.

### RFC9260-RTO-18

**Rule R1: The RTO for this timer is the RTO after any doubling by earlier T3-rtx expirations on that address.**

> "of that address.  The RTO used here is that obtained after any
> doubling due to previous T3-rtx timer expirations on the
> corresponding destination address as discussed in rule E2 below." — §6.3.2, `rfc9260.txt:4025-4027`

- Strength: description. Class: internal.
- Check idea: Let the timer expire twice and then send a DATA chunk. Check that the new timer is four times the base RTO.

### RFC9260-RTO-19

**Rule R2: When all outstanding data sent to an address is acknowledged, the endpoint turns off the T3-rtx timer of that address.**

> "R2)  Whenever all outstanding data sent to an address have been
> acknowledged, turn off the T3-rtx timer of that address." — §6.3.2, `rfc9260.txt:4029-4030`

- Strength: description. Class: internal.
- Check idea: Acknowledge all outstanding data of an address. Check that no retransmission occurs.

### RFC9260-RTO-20

**Rule R3: When a SACK chunk acknowledges the DATA chunk with the earliest outstanding TSN for an address, the endpoint restarts the T3-rtx timer with the current RTO if data is still outstanding there.**

> "R3)  Whenever a SACK chunk is received that acknowledges the DATA
> chunk with the earliest outstanding TSN for that address,
> restart the T3-rtx timer for that address with its current RTO
> (if there is still outstanding data on that address)." — §6.3.2, `rfc9260.txt:4032-4035`

- Strength: description. Class: internal.
- Check idea: Acknowledge the earliest outstanding chunk of an address while other chunks stay outstanding. Check that the timer restarts from the acknowledgement time.

### RFC9260-RTO-21

**Rule R4: When a SACK chunk misses a TSN that a Gap Ack Block acknowledged earlier, the endpoint starts the T3-rtx timer for the original destination address, if it is not running.**

> "R4)  Whenever a SACK chunk is received missing a TSN that was
> previously acknowledged via a Gap Ack Block, start the T3-rtx
> for the destination address to which the DATA chunk was
> originally transmitted if it is not already running." — §6.3.2, `rfc9260.txt:4037-4040`

- Strength: description. Class: internal.
- Check idea: Revoke a gap-acknowledged TSN in a later SACK chunk with the timer stopped. Check that the timer runs for the original address.

### RFC9260-RTO-22

**Rule E1: When T3-rtx expires for a destination address, the endpoint adjusts the ssthresh of that address by Section 7.2.3 and sets cwnd = PMDCS.**

> "E1)  For the destination address for which the timer expires, adjust
> its ssthresh with rules defined in Section 7.2.3 and set cwnd =
> PMDCS." — §6.3.3, `rfc9260.txt:4071-4073`

- Strength: description. Class: internal.
- Check idea: Let the T3-rtx timer expire. Check that the ssthresh follows Section 7.2.3 and the cwnd is PMDCS.

### RFC9260-RTO-23

**Rule E2: When T3-rtx expires, the endpoint doubles the RTO of that address.**

> "E2)  For the destination address for which the timer expires, set RTO
> = RTO * 2 ("back off the timer").  The maximum value discussed
> in rule C7 above ('RTO.Max') MAY be used to provide an upper" — §6.3.3, `rfc9260.txt:4075-4077`

- Strength: description. Class: internal.
- Check idea: Let the T3-rtx timer expire twice. Check that the second timeout is twice the first.

### RFC9260-RTO-24

**Rule E2: The endpoint may use RTO.Max as an upper bound for the doubling.**

> "in rule C7 above ('RTO.Max') MAY be used to provide an upper
> bound to this doubling operation." — §6.3.3, `rfc9260.txt:4077-4078`

- Strength: may. Class: internal.
- Check idea: Let the T3-rtx timer expire many times. Check that the timeout stops at the upper bound.

### RFC9260-RTO-25

**Rule E3: After T3-rtx expires, the endpoint bundles the earliest outstanding DATA chunks that fit in one packet within the PMTU, and retransmits them in one packet.**

> "E3)  Determine how many of the earliest (i.e., lowest TSN)
> outstanding DATA chunks for the address for which the T3-rtx has
> expired will fit into a single SCTP packet, subject to the PMTU
> corresponding to the destination transport address to which the
> retransmission is being sent (this might be different from the
> address for which the timer expires; see Section 6.4).  Call
> this value K.  Bundle and retransmit those K DATA chunks in a
> single packet to the destination endpoint." — §6.3.3, `rfc9260.txt:4080-4087`

- Strength: description. Class: wire.
- Check idea: Let the T3-rtx timer expire with many outstanding chunks. Observe one retransmitted packet that holds the K lowest TSNs that fit the PMTU.

### RFC9260-RTO-26

**Rule E4: The endpoint starts T3-rtx on the address of the retransmission if rule R1 indicates to do so.**

> "E4)  Start the retransmission timer T3-rtx on the destination address
> to which the retransmission is sent if rule R1 above indicates
> to do so.  The RTO to be used for starting T3-rtx SHOULD be the" — §6.3.3, `rfc9260.txt:4089-4091`

- Strength: description. Class: internal.
- Check idea: Retransmit to an address whose timer is stopped. Check that the timer runs after the retransmission.

### RFC9260-RTO-27

**Rule E4: The RTO for this timer is that of the address to which the retransmission is sent.**

> "to do so.  The RTO to be used for starting T3-rtx SHOULD be the
> one for the destination address to which the retransmission is
> sent, which, when the receiver is multi-homed, might be
> different from the destination address for which the timer
> expired (see Section 6.4 below)." — §6.3.3, `rfc9260.txt:4091-4095`

- Strength: should. Class: internal.
- Check idea: Retransmit to an address other than the one that expired. Check that the timer uses the RTO of the new address.

### RFC9260-RTO-28

**After a retransmission, a new RTT measurement triggers rule C3 and the RTO, which can collapse back down after doubling.**

> "After retransmitting, once a new RTT measurement is obtained (which
> can happen only when new data has been sent and acknowledged, per
> rule C5, or for a measurement made from a HEARTBEAT chunk; see
> Section 8.3), the computation in rule C3 is performed, including the
> computation of RTO, which might result in "collapsing" RTO back down
> after it has been subject to doubling (rule E2)." — §6.3.3, `rfc9260.txt:4097-4102`

- Strength: description. Class: internal.
- Check idea: Let the timer expire, then acknowledge new data. Check that the RTO returns to the value of rule C3.

### RFC9260-RTO-29

**DATA chunks that did not fit in the retransmission packet are marked for retransmission and are sent as soon as the cwnd allows.**

> "Any DATA chunks that were sent to the address for which the T3-rtx
> timer expired but did not fit in an SCTP packet of size smaller than
> or equal to the PMTU (rule E3 above) SHOULD be marked for
> retransmission and sent as soon as cwnd allows (normally, when a SACK
> chunk arrives)." — §6.3.3, `rfc9260.txt:4104-4108`

- Strength: should. Class: wire.
- Check idea: Let the timer expire with more chunks than fit in one packet. Observe that the remaining chunks leave when a SACK chunk opens the cwnd.

### RFC9260-RTO-30

**Rule F1: When the endpoint switches to a different destination transport address, it leaves the current retransmission timers running.**

> "F1)  Whenever an endpoint switches from the current destination
> transport address to a different one, the current retransmission
> timers are left running.  As soon as the endpoint transmits a" — §6.3.3, `rfc9260.txt:4113-4115`

- Strength: description. Class: internal.
- Check idea: Switch the destination address of an association while timers run. Check that the old timers still expire.

### RFC9260-RTO-31

**Rule F1: When the endpoint sends DATA chunks to the new address, it starts the timer for that address with its RTO if rule R1 indicates to do so.**

> "timers are left running.  As soon as the endpoint transmits a
> packet containing DATA chunk(s) to the new transport address,
> start the timer on that transport address, using the RTO value
> of the destination address to which the data is being sent, if
> rule R1 indicates to do so." — §6.3.3, `rfc9260.txt:4115-4119`

- Strength: description. Class: internal.
- Check idea: Send DATA chunks to the new address. Check that its timer runs with the RTO of that address.

## MH: Multi-homed endpoints

### RFC9260-MH-1

**The upper layer of an endpoint selects one destination address of a multi-homed peer as the primary path.**

> "Moreover, the ULP of an endpoint selects one of the multiple
> destination addresses of a multi-homed peer endpoint as the primary
> path (see Sections 5.1.2 and 11.1 for details)." — §6.4, `rfc9260.txt:4127-4129`

- Strength: description. Class: internal.
- Check idea: Set up an association with a multi-homed peer. Select one peer address as primary path. Check that the endpoint sends new data to that address.

### RFC9260-MH-2

**By default, an endpoint sends to the primary path.**

> "By default, an endpoint SHOULD always transmit to the primary path,
> unless the SCTP user explicitly specifies the destination transport
> address (and possibly source transport address) to use." — §6.4, `rfc9260.txt:4131-4133`

- Strength: should. Class: wire.
- Check idea: Send user data with no explicit destination to a multi-homed peer. Check that every packet goes to the primary path address.

### RFC9260-MH-3

**An endpoint sends a reply chunk to the address from which it received the control chunk.**

> "An endpoint SHOULD transmit reply chunks (e.g., INIT ACK, COOKIE ACK,
> and HEARTBEAT ACK) in response to control chunks to the same
> destination transport address from which it received the control
> chunk to which it is replying." — §6.4, `rfc9260.txt:4135-4138`

- Strength: should. Class: wire.
- Check idea: Send an INIT chunk, a HEARTBEAT chunk and a COOKIE ECHO chunk from different source addresses of a multi-homed peer. Check that the INIT ACK, HEARTBEAT ACK and COOKIE ACK chunks go to the source address of the request.

### RFC9260-MH-4

**The choice of the destination address for a packet with a SACK chunk depends on the implementation.**

> "The selection of the destination transport address for packets
> containing SACK chunks is implementation dependent.  However, an" — §6.4, `rfc9260.txt:4140-4141`

- Strength: description. Class: wire.
- Check idea: No check of a fixed address. Observe which address the endpoint uses and compare it with the next rule.

### RFC9260-MH-5

**An endpoint does not change the destination address of a SACK chunk when the DATA chunks come from the same source address.**

> "containing SACK chunks is implementation dependent.  However, an
> endpoint SHOULD NOT vary the destination transport address of a SACK
> chunk when it receives DATA chunks coming from the same source
> address." — §6.4, `rfc9260.txt:4141-4144`

- Strength: should not. Class: wire.
- Check idea: Send a series of DATA chunks from one source address of a multi-homed peer. Check that all SACK chunks go to that same address.

### RFC9260-MH-6

**A SACK chunk that acknowledges DATA chunks from several source addresses may go to any of those addresses.**

> "When acknowledging multiple DATA chunks received in packets from
> different source addresses in a single SACK chunk, the SACK chunk MAY
> be transmitted to one of the destination transport addresses from
> which the DATA or control chunks being acknowledged were received." — §6.4, `rfc9260.txt:4146-4149`

- Strength: may. Class: wire.
- Check idea: Send DATA chunks from two source addresses so that one SACK chunk acknowledges both. Check that the SACK chunk goes to one of the two addresses.

### RFC9260-MH-7

**The receiver of a duplicate DATA chunk may send the SACK chunk to a different address of the multi-homed peer.**

> "When a receiver of a duplicate DATA chunk sends a SACK chunk to a
> multi-homed endpoint, it MAY be beneficial to vary the destination
> address and not use the source address of the DATA chunk.  The reason
> is that receiving a duplicate from a multi-homed endpoint might
> indicate that the return path (as specified in the source address of
> the DATA chunk) for the SACK chunk is broken." — §6.4, `rfc9260.txt:4151-4156`

- Strength: may. Class: wire.
- Check idea: Send a duplicate DATA chunk from one address of a multi-homed peer. Observe the destination address of the SACK chunk. It may differ from the source address of the DATA chunk.

### RFC9260-MH-8

**An endpoint retransmits a timed-out chunk to an active address that differs from the last address used for the chunk.**

> "Furthermore, when its peer is multi-homed, an endpoint SHOULD try to
> retransmit a chunk that timed out to an active destination transport
> address that is different from the last destination address to which
> the chunk was sent." — §6.4, `rfc9260.txt:4158-4161`

- Strength: should. Class: wire.
- Check idea: Make the T3-rtx timer expire for a DATA chunk sent to a multi-homed peer. Check that the retransmission goes to another active address.

### RFC9260-MH-9

**An endpoint sends a fast retransmission to the address that received the original data.**

> "When its peer is multi-homed, an endpoint SHOULD send fast
> retransmissions to the same destination transport address to which
> the original data was sent.  If the primary path has been changed and" — §6.4, `rfc9260.txt:4163-4165`

- Strength: should. Class: wire.
- Check idea: Cause a fast retransmit of a DATA chunk to a multi-homed peer. Check that the retransmission goes to the address of the original transmission.

### RFC9260-MH-10

**If the primary path changed after the original transmission, the fast retransmission may go to the new primary path.**

> "the original data was sent.  If the primary path has been changed and
> the original data was sent to the old primary path before the Fast
> Retransmit, the implementation MAY send it to the new primary path." — §6.4, `rfc9260.txt:4165-4167`

- Strength: may. Class: wire.
- Check idea: Send a DATA chunk to the old primary path. Change the primary path. Cause a fast retransmit. Check that the retransmission goes to the old or the new primary path.

### RFC9260-MH-11

**A retransmission does not change the total outstanding data count.**

> "Retransmissions do not affect the total outstanding data count.
> However, if the DATA chunk is retransmitted onto a different" — §6.4, `rfc9260.txt:4169-4170`

- Strength: description. Class: internal.
- Check idea: Retransmit a DATA chunk. Check that the total outstanding data count of the association stays the same.

### RFC9260-MH-12

**If a DATA chunk is retransmitted to another address, the outstanding data counts of the new and of the old address change.**

> "However, if the DATA chunk is retransmitted onto a different
> destination address, both the outstanding data counts on the new
> destination address and the old destination address to which the data
> chunk was last sent is adjusted accordingly." — §6.4, `rfc9260.txt:4170-4173`

- Strength: description. Class: internal.
- Check idea: Retransmit a DATA chunk to a different address. Check that the outstanding data count of the old address goes down and the count of the new address goes up by the chunk size.

### RFC9260-MH-13

**When the primary path is inactive, an endpoint sends data to an alternate active address if one exists.**

> "When there is outbound data to send and the primary path becomes
> inactive (e.g., due to failures) or where the SCTP user explicitly
> requests to send data to an inactive destination transport address
> before reporting an error to its ULP, the SCTP endpoint SHOULD try to
> send the data to an alternate active destination transport address if
> one exists." — §6.4.1, `rfc9260.txt:4181-4186`

- Strength: should. Class: wire.
- Check idea: Make the primary path inactive. Give the endpoint data to send. Check that it sends the data to another active address of the peer.

### RFC9260-MH-14

**A multi-homed endpoint considers each source-destination address pair when it selects a retransmission path.**

> "When retransmitting data that timed out, if the endpoint is multi-
> homed, it needs to consider each source-destination address pair in
> its retransmission selection policy.  When retransmitting timed-out" — §6.4.1, `rfc9260.txt:4188-4190`

- Strength: description. Class: internal.
- Check idea: Retransmit timed-out data from a multi-homed endpoint to a multi-homed peer. Observe the source and destination address pair of the retransmission.

### RFC9260-MH-15

**An endpoint retransmits timed-out data on the source-destination pair that is most different from the original pair.**

> "its retransmission selection policy.  When retransmitting timed-out
> data, the endpoint SHOULD attempt to pick the most divergent source-
> destination pair from the original source-destination pair to which
> the packet was transmitted." — §6.4.1, `rfc9260.txt:4190-4193`

- Strength: should. Class: wire.
- Check idea: Cause a timeout of data sent from a multi-homed endpoint to a multi-homed peer. Check that the retransmission uses a source and destination address that differ from the original pair.

## SEQ: Stream Identifier, Stream Sequence Number, ordered and unordered delivery

### RFC9260-SEQ-1

**Every DATA chunk carries a valid Stream Identifier.**

> "Every DATA chunk MUST carry a valid stream identifier.  If an" — §6.5, `rfc9260.txt:4201`

- Strength: must. Class: wire.
- Check idea: Send user data on several streams. Check that the Stream Identifier of each DATA chunk is below the number of streams of the association.

### RFC9260-SEQ-2

**The receiver of a DATA chunk with an invalid Stream Identifier acknowledges the chunk in the normal way.**

> "endpoint receives a DATA chunk with an invalid stream identifier, it
> SHOULD acknowledge the reception of the DATA chunk following the
> normal procedure, immediately send an ERROR chunk with cause set to" — §6.5, `rfc9260.txt:4202-4204`

- Strength: should. Class: wire.
- Check idea: Send a DATA chunk with an invalid Stream Identifier. Check that the TSN of the chunk is covered by the Cumulative TSN Ack of the next SACK chunk.

### RFC9260-SEQ-3

**The receiver of a DATA chunk with an invalid Stream Identifier immediately sends an ERROR chunk with cause "Invalid Stream Identifier".**

> "normal procedure, immediately send an ERROR chunk with cause set to
> "Invalid Stream Identifier" (see Section 3.3.10), and discard the" — §6.5, `rfc9260.txt:4204-4205`

- Strength: should. Class: error-signal.
- Check idea: Send a DATA chunk with an invalid Stream Identifier. Check for an ERROR chunk with the cause Invalid Stream Identifier.

### RFC9260-SEQ-4

**The receiver of a DATA chunk with an invalid Stream Identifier discards the chunk.**

> ""Invalid Stream Identifier" (see Section 3.3.10), and discard the
> DATA chunk.  The endpoint MAY bundle the ERROR chunk and the SACK" — §6.5, `rfc9260.txt:4205-4206`

- Strength: should. Class: end-to-end.
- Check idea: Send a DATA chunk with an invalid Stream Identifier. Check that the receiver does not deliver the data to its user.

### RFC9260-SEQ-5

**The endpoint may bundle the ERROR chunk and the SACK chunk in one packet.**

> "DATA chunk.  The endpoint MAY bundle the ERROR chunk and the SACK
> chunk in the same packet." — §6.5, `rfc9260.txt:4206-4207`

- Strength: may. Class: wire.
- Check idea: Send a DATA chunk with an invalid Stream Identifier. Observe whether the ERROR chunk and the SACK chunk arrive in one packet.

### RFC9260-SEQ-6

**The Stream Sequence Number of every outgoing stream starts at 0 when the association is established.**

> "The Stream Sequence Number in all the outgoing streams MUST start
> from 0 when the association is established.  The Stream Sequence" — §6.5, `rfc9260.txt:4209-4210`

- Strength: must. Class: wire.
- Check idea: Establish an association. Send one ordered message on each stream. Check that the Stream Sequence Number of the first DATA chunk of each stream is 0.

### RFC9260-SEQ-7

**The Stream Sequence Number of an outgoing stream increases by 1 for each ordered user message.**

> "from 0 when the association is established.  The Stream Sequence
> Number of an outgoing stream MUST be incremented by 1 for each
> ordered user message sent on that outgoing stream.  In particular," — §6.5, `rfc9260.txt:4210-4212`

- Strength: must. Class: wire.
- Check idea: Send several ordered messages on one stream. Check that the Stream Sequence Number increases by 1 for each message.

### RFC9260-SEQ-8

**After the Stream Sequence Number 65535, the next Stream Sequence Number is 0.**

> "ordered user message sent on that outgoing stream.  In particular,
> when the Stream Sequence Number reaches the value 65535, the next
> Stream Sequence Number MUST be set to 0.  For unordered user" — §6.5, `rfc9260.txt:4212-4214`

- Strength: must. Class: wire.
- Check idea: Send 65537 ordered messages on one stream. Check that the message after Stream Sequence Number 65535 has Stream Sequence Number 0.

### RFC9260-SEQ-9

**An unordered user message does not change the Stream Sequence Number.**

> "Stream Sequence Number MUST be set to 0.  For unordered user
> messages, the Stream Sequence Number MUST NOT be changed." — §6.5, `rfc9260.txt:4214-4215`

- Strength: must not. Class: wire.
- Check idea: Send ordered, unordered and ordered messages on one stream. Check that the two ordered messages have consecutive Stream Sequence Numbers.

### RFC9260-SEQ-10

**Within a stream, the receiver delivers DATA chunks with the U flag 0 in the order of their Stream Sequence Number.**

> "Within a stream, an endpoint MUST deliver DATA chunks received with
> the U flag set to 0 to the upper layer according to the order of
> their Stream Sequence Number.  If DATA chunks arrive out of order of" — §6.6, `rfc9260.txt:4219-4221`

- Strength: must. Class: end-to-end.
- Check idea: Send ordered messages on one stream in swapped order. Check that the receiver delivers them in Stream Sequence Number order.

### RFC9260-SEQ-11

**The receiver holds out-of-order DATA chunks from delivery until they are reordered.**

> "their Stream Sequence Number.  If DATA chunks arrive out of order of
> their Stream Sequence Number, the endpoint MUST hold the received
> DATA chunks from delivery to the ULP until they are reordered." — §6.6, `rfc9260.txt:4221-4223`

- Strength: must. Class: end-to-end.
- Check idea: Lose the first of two ordered messages. Check that the receiver does not deliver the second message before the first one arrives.

### RFC9260-SEQ-12

**The sender sets the U flag of a DATA chunk to 1 to show that no ordered delivery is required.**

> "However, an SCTP endpoint can indicate that no ordered delivery is
> required for a particular DATA chunk transmitted within the stream by
> setting the U flag of the DATA chunk to 1." — §6.6, `rfc9260.txt:4225-4227`

- Strength: description. Class: wire.
- Check idea: Send a message as unordered. Check that the U flag of its DATA chunk is 1.

### RFC9260-SEQ-13

**The receiver of a DATA chunk with the U flag 1 skips the ordering and delivers the data at once, after reassembly.**

> "When an endpoint receives a DATA chunk with the U flag set to 1, it
> bypasses the ordering mechanism and immediately deliver the data to
> the upper layer (after reassembly if the user data is fragmented by
> the data sender)." — §6.6, `rfc9260.txt:4229-4232`

- Strength: description. Class: end-to-end.
- Check idea: Lose an ordered message. Send an unordered message after it. Check that the receiver delivers the unordered message at once.

### RFC9260-SEQ-14

**When the sender of an unordered DATA chunk uses the outbound queue, it may place the chunk at the head of the queue.**

> "Implementation Note: When sending an unordered DATA chunk, an
> implementation MAY choose to place the DATA chunk in an outbound
> packet that is at the head of the outbound transmission queue if
> possible." — §6.6, `rfc9260.txt:4239-4242`

- Strength: may. Class: wire.
- Check idea: Queue ordered data and send an unordered message. Observe whether the unordered DATA chunk leaves before the queued chunks.

### RFC9260-SEQ-15

**The sender may put any value in the Stream Sequence Number of a DATA chunk with the U flag 1.**

> "The 'Stream Sequence Number' field in a DATA chunk with U flag set to
> 1 has no significance.  The sender can fill the 'Stream Sequence
> Number' with arbitrary value, but the receiver MUST ignore the field." — §6.6, `rfc9260.txt:4244-4246`

- Strength: description. Class: wire.
- Check idea: Send unordered messages. Check that the Stream Sequence Number field has no required value.

### RFC9260-SEQ-16

**The receiver ignores the Stream Sequence Number of a DATA chunk with the U flag 1.**

> "The 'Stream Sequence Number' field in a DATA chunk with U flag set to
> 1 has no significance.  The sender can fill the 'Stream Sequence
> Number' with arbitrary value, but the receiver MUST ignore the field." — §6.6, `rfc9260.txt:4244-4246`

- Strength: must. Class: end-to-end.
- Check idea: Send an unordered DATA chunk with an arbitrary Stream Sequence Number. Check that the receiver delivers it and that later ordered delivery does not change.

### RFC9260-SEQ-17

**An endpoint does not increase its Stream Sequence Number when it sends a DATA chunk with the U flag 1.**

> "Note: When transmitting ordered and unordered data, an endpoint does
> not increment its Stream Sequence Number when transmitting a DATA
> chunk with U flag set to 1." — §6.6, `rfc9260.txt:4248-4250`

- Strength: description. Class: wire.
- Check idea: Send an unordered message between two ordered messages of one stream. Check that the ordered messages have consecutive Stream Sequence Numbers.

## GAP: Reporting gaps in received DATA TSNs

### RFC9260-GAP-1

**On detection of a gap in the received TSNs, the endpoint sends a SACK chunk with Gap Ack Blocks at once.**

> "Upon the reception of a new DATA chunk, an endpoint examines the
> continuity of the TSNs received.  If the endpoint detects a gap in
> the received DATA chunk sequence, it SHOULD send a SACK chunk with
> Gap Ack Blocks immediately.  The data receiver continues sending a" — §6.7, `rfc9260.txt:4254-4257`

- Strength: should. Class: wire.
- Check idea: Send DATA chunks with one TSN missing. Check that the receiver sends a SACK chunk with a Gap Ack Block at once, not after the delayed-ack timer.

### RFC9260-GAP-2

**The data receiver sends a SACK chunk after each packet that does not fill the gap.**

> "Gap Ack Blocks immediately.  The data receiver continues sending a
> SACK chunk after receipt of each SCTP packet that does not fill the
> gap." — §6.7, `rfc9260.txt:4257-4259`

- Strength: description. Class: wire.
- Check idea: Keep one TSN missing. Send several more packets with DATA chunks. Check that each packet causes a SACK chunk.

### RFC9260-GAP-3

**One SACK chunk can report several gaps.**

> "Multiple gaps can be reported in one single SACK chunk (see
> Section 3.3.4)." — §6.7, `rfc9260.txt:4265-4266`

- Strength: description. Class: wire.
- Check idea: Create two separate gaps in the received TSNs. Check that one SACK chunk holds two Gap Ack Blocks.

### RFC9260-GAP-4

**When the peer is multi-homed, the endpoint sends the SACK chunk to the address from which the last DATA chunk came.**

> "When its peer is multi-homed, the SCTP endpoint SHOULD always try to
> send the SACK chunk to the same destination address from which the
> last DATA chunk was received." — §6.7, `rfc9260.txt:4268-4270`

- Strength: should. Class: wire.
- Check idea: Send DATA chunks from different source addresses of a multi-homed peer. Check that each SACK chunk goes to the source address of the last DATA chunk received.

### RFC9260-GAP-5

**On receipt of a SACK chunk, the endpoint removes the DATA chunks that the Cumulative TSN Ack acknowledges from its transmit queue.**

> "Upon the reception of a SACK chunk, the endpoint MUST remove all DATA
> chunks that have been acknowledged by the SACK chunk's Cumulative TSN
> Ack from its transmit queue.  All DATA chunks with TSNs not included" — §6.7, `rfc9260.txt:4272-4274`

- Strength: must. Class: internal.
- Check idea: Send DATA chunks and return a SACK chunk with a Cumulative TSN Ack. Check that the endpoint does not retransmit the acknowledged chunks.

### RFC9260-GAP-6

**The sender treats DATA chunks below the highest acknowledged TSN and outside the Gap Ack Blocks as missing.**

> "Ack from its transmit queue.  All DATA chunks with TSNs not included
> in the Gap Ack Blocks that are smaller than the highest-acknowledged
> TSN reported in the SACK chunk MUST be treated as "missing" by the
> sending endpoint.  The number of "missing" reports for each" — §6.7, `rfc9260.txt:4274-4277`

- Strength: must. Class: internal.
- Check idea: Return a SACK chunk with a Gap Ack Block that leaves one TSN uncovered. Check that the sender counts that TSN as missing and not as acknowledged.

### RFC9260-GAP-7

**The data sender records the number of missing reports for each outstanding DATA chunk.**

> "sending endpoint.  The number of "missing" reports for each
> outstanding DATA chunk MUST be recorded by the data sender to make
> retransmission decisions.  See Section 7.2.4 for details." — §6.7, `rfc9260.txt:4277-4279`

- Strength: must. Class: internal.
- Check idea: Return several SACK chunks that report the same TSN as missing. Check that the third report triggers a fast retransmit of that chunk.

### RFC9260-GAP-8

**The number of Gap Ack Blocks in one SACK chunk is limited by the current PMTU.**

> "The maximum number of Gap Ack Blocks that can be reported within a
> single SACK chunk is limited by the current PMTU.  When a single SACK" — §6.7, `rfc9260.txt:4300-4301`

- Strength: description. Class: encoding.
- Check idea: Create more gaps than fit in one packet. Check that the SACK chunk is not larger than the PMTU.

### RFC9260-GAP-9

**When the Gap Ack Blocks do not fit the PMTU, the endpoint sends only one SACK chunk.**

> "single SACK chunk is limited by the current PMTU.  When a single SACK
> chunk cannot cover all the Gap Ack Blocks needed to be reported due
> to the PMTU limitation, the endpoint MUST send only one SACK chunk." — §6.7, `rfc9260.txt:4301-4303`

- Strength: must. Class: wire.
- Check idea: Create more gaps than fit in one packet. Check that the endpoint sends one SACK chunk, and no second SACK chunk for the rest.

### RFC9260-GAP-10

**The single SACK chunk reports the Gap Ack Blocks from the lowest to the highest TSN within the PMTU and leaves the highest TSNs unacknowledged.**

> "to the PMTU limitation, the endpoint MUST send only one SACK chunk.
> This single SACK chunk MUST report the Gap Ack Blocks from the lowest
> to highest TSNs, within the size limit set by the PMTU, and leave the
> remaining highest TSN numbers unacknowledged." — §6.7, `rfc9260.txt:4303-4306`

- Strength: must. Class: wire.
- Check idea: Create more gaps than fit in one packet. Check that the SACK chunk holds the lowest Gap Ack Blocks and leaves out the blocks with the highest TSNs.

## CRC: The CRC32c checksum

### RFC9260-CRC-1

**When it sends a packet, the endpoint includes a CRC32c checksum calculated on the packet.**

> "When sending an SCTP packet, the endpoint MUST strengthen the data
> integrity of the transmission by including the CRC32c checksum value
> calculated on the packet, as described below." — §6.8, `rfc9260.txt:4310-4312`

- Strength: must. Class: wire.
- Check idea: Capture packets of an association. Check that the checksum field of each packet holds the CRC32c value of the packet.

### RFC9260-CRC-2

**Step 1 of the transmitter: fill in the proper Verification Tag and set the checksum field to 0.**

> "and one or more control or DATA chunks), the transmitter MUST:
> 
> 1)  fill in the proper Verification Tag in the SCTP common header and
> initialize the checksum field to 0," — §6.8, `rfc9260.txt:4315-4318`

- Strength: must. Class: internal.
- Check idea: Build a packet. Check that the checksum is calculated with the checksum field set to 0 and with the proper Verification Tag in the common header.

### RFC9260-CRC-3

**Step 2 of the transmitter: calculate the CRC32c checksum of the whole packet, with the common header and all chunks.**

> "2)  calculate the CRC32c checksum of the whole packet, including the
> SCTP common header and all the chunks (refer to Appendix A for
> details of the CRC32c algorithm), and" — §6.8, `rfc9260.txt:4320-4322`

- Strength: must. Class: wire.
- Check idea: Capture a packet with several chunks. Calculate the CRC32c of the whole packet with a zero checksum field. Compare it with the checksum in the packet.

### RFC9260-CRC-4

**Step 3 of the transmitter: put the result in the checksum field and leave the other bits unchanged.**

> "3)  put the resultant value into the checksum field in the common
> header and leave the rest of the bits unchanged." — §6.8, `rfc9260.txt:4324-4325`

- Strength: must. Class: wire.
- Check idea: Capture a packet. Check that the checksum field holds the calculated value and that all other bits are as constructed.

### RFC9260-CRC-5

**The receiver checks the CRC32c checksum first when it receives an SCTP packet.**

> "When an SCTP packet is received, the receiver MUST first check the
> CRC32c checksum as follows:" — §6.8, `rfc9260.txt:4327-4328`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with a wrong checksum that holds a valid chunk. Check that the receiver does not process the chunk.

### RFC9260-CRC-6

**Step 1 of the receiver: store the received CRC32c value aside.**

> "1)  Store the received CRC32c checksum value aside." — §6.8, `rfc9260.txt:4330`

- Strength: description. Class: internal.
- Check idea: Send a packet with a valid checksum. Check that the receiver accepts it, which needs the stored value for the comparison.

### RFC9260-CRC-7

**Step 2 of the receiver: replace the 32 bits of the checksum field with 0 and calculate the CRC32c of the whole received packet.**

> "2)  Replace the 32 bits of the checksum field in the received SCTP
> packet with 0 and calculate a CRC32c checksum value of the whole
> received packet." — §6.8, `rfc9260.txt:4332-4334`

- Strength: description. Class: internal.
- Check idea: Send a packet with a valid checksum. Check that the receiver accepts it, which needs the calculation with a zero checksum field.

### RFC9260-CRC-8

**Step 3 of the receiver: compare the calculated and the received checksum. If they differ, the receiver treats the packet as invalid.**

> "3)  Verify that the calculated CRC32c checksum is the same as the
> received CRC32c checksum.  If it is not, the receiver MUST treat
> the packet as an invalid SCTP packet." — §6.8, `rfc9260.txt:4336-4338`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with one changed bit. Check that the receiver treats the packet as invalid and does not process it.

### RFC9260-CRC-9

**The default handling of an invalid SCTP packet is to discard it silently.**

> "The default procedure for handling invalid SCTP packets is to
> silently discard them." — §6.8, `rfc9260.txt:4340-4341`

- Strength: description. Class: wire.
- Check idea: Send a packet with a wrong checksum. Check that the receiver sends no response of any kind.

### RFC9260-CRC-10

**A hardware implementation permits alternative verification of the CRC in software.**

> "Any hardware implementation SHOULD permit alternative verification of
> the CRC in software." — §6.8, `rfc9260.txt:4343-4344`

- Strength: should. Class: internal.
- Check idea: Not testable on a link. Review that an implementation with hardware CRC offers software verification.

## FRAG: Fragmentation and reassembly

### RFC9260-FRAG-1

**An endpoint may support fragmentation when it sends DATA chunks.**

> "An endpoint MAY support fragmentation when sending DATA chunks, but
> it MUST support reassembly when receiving DATA chunks.  If an" — §6.9, `rfc9260.txt:4348-4349`

- Strength: may. Class: wire.
- Check idea: Send a user message larger than the PMTU. Observe whether the endpoint sends it in several DATA chunks.

### RFC9260-FRAG-2

**An endpoint supports reassembly when it receives DATA chunks.**

> "An endpoint MAY support fragmentation when sending DATA chunks, but
> it MUST support reassembly when receiving DATA chunks.  If an" — §6.9, `rfc9260.txt:4348-4349`

- Strength: must. Class: end-to-end.
- Check idea: Send a fragmented user message. Check that the receiver delivers the complete message.

### RFC9260-FRAG-3

**An endpoint that supports fragmentation fragments a user message that would make the packet larger than the PMTU.**

> "endpoint supports fragmentation, it MUST fragment a user message if
> the size of the user message to be sent causes the outbound SCTP
> packet size to exceed the current PMTU.  An endpoint that does not" — §6.9, `rfc9260.txt:4350-4352`

- Strength: must. Class: wire.
- Check idea: Send a user message larger than the PMTU. Check that no packet is larger than the PMTU and that the message is in several DATA chunks.

### RFC9260-FRAG-4

**An endpoint without fragmentation returns an error to its upper layer when a message would exceed the PMTU.**

> "packet size to exceed the current PMTU.  An endpoint that does not
> support fragmentation and is requested to send a user message such
> that the outbound SCTP packet size would exceed the current PMTU MUST
> return an error to its upper layer and MUST NOT attempt to send the
> user message." — §6.9, `rfc9260.txt:4352-4356`

- Strength: must. Class: internal.
- Check idea: Disable fragmentation. Request a send of a message larger than the PMTU. Check that the endpoint reports an error to its user.

### RFC9260-FRAG-5

**An endpoint without fragmentation does not try to send such a message.**

> "packet size to exceed the current PMTU.  An endpoint that does not
> support fragmentation and is requested to send a user message such
> that the outbound SCTP packet size would exceed the current PMTU MUST
> return an error to its upper layer and MUST NOT attempt to send the
> user message." — §6.9, `rfc9260.txt:4352-4356`

- Strength: must not. Class: wire.
- Check idea: Disable fragmentation. Request a send of a message larger than the PMTU. Check that no DATA chunk of the message leaves the endpoint.

### RFC9260-FRAG-6

**An implementation may let the upper layer disable fragmentation.**

> "An SCTP implementation MAY provide a mechanism to the upper layer
> that disables fragmentation when sending DATA chunks.  When" — §6.9, `rfc9260.txt:4358-4359`

- Strength: may. Class: internal.
- Check idea: Look for a way to disable fragmentation at the upper layer. This is an interface option.

### RFC9260-FRAG-7

**With fragmentation disabled, the implementation rejects calls that would send packets larger than the PMTU.**

> "that disables fragmentation when sending DATA chunks.  When
> fragmentation of DATA chunks is disabled, the SCTP implementation
> MUST behave in the same way an implementation that does not support
> fragmentation, i.e., it rejects calls that would result in sending
> SCTP packets that exceed the current PMTU." — §6.9, `rfc9260.txt:4359-4363`

- Strength: must. Class: internal.
- Check idea: Disable fragmentation. Request a send of a message larger than the PMTU. Check that the request is rejected and nothing is sent.

### RFC9260-FRAG-8

**When the peer is multi-homed, the endpoint chooses a DATA chunk size not larger than the AMDCS.**

> "If its peer is multi-homed, the endpoint SHOULD choose a DATA chunk
> size smaller than or equal to the AMDCS." — §6.9, `rfc9260.txt:4368-4369`

- Strength: should. Class: wire.
- Check idea: Set up an association with a multi-homed peer. Send a large message. Check that no DATA chunk is larger than the AMDCS.

### RFC9260-FRAG-9

**A fragmented user message is not fragmented again.**

> "Once a user message is fragmented, it cannot be re-fragmented." — §6.9, `rfc9260.txt:4371`

- Strength: description. Class: wire.
- Check idea: Reduce the PMTU after the first transmission of fragments. Check that the retransmission has the same DATA chunk boundaries.

### RFC9260-FRAG-10

**If the PMTU is reduced, IP fragmentation is used for the already fragmented message.**

> "Once a user message is fragmented, it cannot be re-fragmented.
> Instead, if the PMTU has been reduced, then IP fragmentation MUST be
> used.  Therefore, an SCTP association can fail if IP fragmentation is" — §6.9, `rfc9260.txt:4371-4373`

- Strength: must. Class: wire.
- Check idea: Reduce the PMTU after the transmission of a fragmented message. Retransmit it. Check that IP fragments carry the retransmitted packet.

### RFC9260-FRAG-11

**When it decides where to fragment, the implementation counts the SCTP packet header and the DATA chunk headers.**

> "When determining when to fragment, the SCTP implementation MUST take
> into account the SCTP packet header as well as the DATA chunk
> header(s).  The implementation MUST also take into account the space" — §6.9, `rfc9260.txt:4377-4379`

- Strength: must. Class: wire.
- Check idea: Send a message whose size is near the PMTU. Check that the packet with the common header and all DATA chunk headers is not larger than the PMTU.

### RFC9260-FRAG-12

**The implementation also counts the space for a bundled SACK chunk.**

> "header(s).  The implementation MUST also take into account the space
> required for a SACK chunk if bundling a SACK chunk with the DATA
> chunk." — §6.9, `rfc9260.txt:4379-4381`

- Strength: must. Class: wire.
- Check idea: Send a large message while a SACK chunk is bundled. Check that the packet is not larger than the PMTU.

### RFC9260-FRAG-13

**Step 1: the data sender breaks the user message into a series of DATA chunks.**

> "1)  The data sender MUST break the user message into a series of DATA
> chunks.  The sender SHOULD choose a size of DATA chunks that is" — §6.9, `rfc9260.txt:4385-4386`

- Strength: must. Class: wire.
- Check idea: Send a user message larger than one DATA chunk. Check that it leaves as a series of DATA chunks.

### RFC9260-FRAG-14

**The data sender chooses a DATA chunk size not larger than the AMDCS.**

> "chunks.  The sender SHOULD choose a size of DATA chunks that is
> smaller than or equal to the AMDCS." — §6.9, `rfc9260.txt:4386-4387`

- Strength: should. Class: wire.
- Check idea: Send a large message. Check that no DATA chunk is larger than the AMDCS.

### RFC9260-FRAG-15

**Step 2: the transmitter assigns a separate TSN, in sequence, to each DATA chunk of the series.**

> "2)  The transmitter MUST then assign, in sequence, a separate TSN to
> each of the DATA chunks in the series.  The transmitter assigns" — §6.9, `rfc9260.txt:4389-4390`

- Strength: must. Class: wire.
- Check idea: Send a fragmented message. Check that the TSNs of its DATA chunks are consecutive.

### RFC9260-FRAG-16

**The transmitter assigns the same Stream Sequence Number to all DATA chunks of the series.**

> "each of the DATA chunks in the series.  The transmitter assigns
> the same Stream Sequence Number to each of the DATA chunks.  If" — §6.9, `rfc9260.txt:4390-4391`

- Strength: description. Class: wire.
- Check idea: Send a fragmented ordered message. Check that all its DATA chunks carry the same Stream Sequence Number.

### RFC9260-FRAG-17

**For unordered delivery, the U flag of every DATA chunk of the message is 1.**

> "the same Stream Sequence Number to each of the DATA chunks.  If
> the user indicates that the user message is to be delivered using
> unordered delivery, then the U flag of each DATA chunk of the
> user message MUST be set to 1." — §6.9, `rfc9260.txt:4391-4394`

- Strength: must. Class: wire.
- Check idea: Send a fragmented unordered message. Check that the U flag is 1 in every DATA chunk of it.

### RFC9260-FRAG-18

**Step 3: the B/E bits are 10 in the first DATA chunk, 01 in the last, and 00 in all others.**

> "3)  The transmitter MUST also set the B/E bits of the first DATA
> chunk in the series to 10, the B/E bits of the last DATA chunk in
> the series to 01, and the B/E bits of all other DATA chunks in
> the series to 00." — §6.9, `rfc9260.txt:4396-4399`

- Strength: must. Class: wire.
- Check idea: Send a message in three or more fragments. Check the B/E bits of the first, the middle and the last DATA chunk.

### RFC9260-FRAG-19

**The receiver recognizes fragments by the B/E bits and queues them for reassembly.**

> "An endpoint MUST recognize fragmented DATA chunks by examining the B/
> E bits in each of the received DATA chunks and queue the fragmented
> DATA chunks for reassembly.  Once the user message is reassembled," — §6.9, `rfc9260.txt:4401-4403`

- Strength: must. Class: end-to-end.
- Check idea: Send the fragments of a message in swapped order. Check that the receiver delivers the complete message.

### RFC9260-FRAG-20

**The receiver passes the reassembled message to the stream for reordering and dispatch.**

> "DATA chunks for reassembly.  Once the user message is reassembled,
> SCTP passes the reassembled user message to the specific stream for
> possible reordering and final dispatching." — §6.9, `rfc9260.txt:4403-4405`

- Strength: description. Class: end-to-end.
- Check idea: Send two ordered messages, the first one fragmented and its last fragment late. Check that the receiver delivers the messages in order.

### RFC9260-FRAG-21

**If the data receiver runs out of buffer space during reassembly, it delivers part of the message through partial delivery.**

> "If the data receiver runs out of buffer space while still waiting for
> more fragments to complete the reassembly of the message, it SHOULD
> dispatch part of its inbound message through a partial delivery API
> (see Section 11), freeing some of its receive buffer space so that
> the rest of the message can be received." — §6.9, `rfc9260.txt:4407-4411`

- Strength: should. Class: end-to-end.
- Check idea: Fill the receive buffer with fragments of one message. Check that the receiver delivers a part of the message to its user.

## BUND: Bundling

### RFC9260-BUND-1

**The total size of a packet with bundled chunks is not larger than the current PMTU.**

> "An endpoint bundles chunks by simply including multiple chunks in one
> outbound SCTP packet.  The total size of the resultant SCTP packet
> MUST be less that or equal to the current PMTU." — §6.10, `rfc9260.txt:4415-4417`

- Strength: must. Class: wire.
- Check idea: Cause bundling of chunks. Check that no packet is larger than the PMTU.

### RFC9260-BUND-2

**When the peer is multi-homed, the sender chooses a packet size not larger than the PMTU of the current primary path.**

> "If its peer endpoint is multi-homed, the sending endpoint SHOULD
> choose a size no larger than the PMTU of the current primary path." — §6.10, `rfc9260.txt:4419-4420`

- Strength: should. Class: wire.
- Check idea: Set up an association with a multi-homed peer. Check that no packet is larger than the PMTU of the primary path.

### RFC9260-BUND-3

**When an endpoint bundles control chunks with DATA chunks, the control chunks come first in the packet.**

> "When bundling control chunks with DATA chunks, an endpoint MUST place
> control chunks first in the outbound SCTP packet.  The transmitter" — §6.10, `rfc9260.txt:4422-4423`

- Strength: must. Class: wire.
- Check idea: Bundle a SACK chunk with DATA chunks. Check that the SACK chunk is before the first DATA chunk.

### RFC9260-BUND-4

**The transmitter sends the DATA chunks of a packet in increasing order of TSN.**

> "control chunks first in the outbound SCTP packet.  The transmitter
> MUST transmit DATA chunks within an SCTP packet in increasing order
> of TSN." — §6.10, `rfc9260.txt:4423-4425`

- Strength: must. Class: wire.
- Check idea: Send a packet with several DATA chunks. Check that the TSNs increase along the packet.

### RFC9260-BUND-5

**DATA chunks cannot be bundled with SHUTDOWN or SHUTDOWN ACK chunks.**

> "Note: Since control chunks are placed first in a packet and since
> DATA chunks are transmitted before SHUTDOWN or SHUTDOWN ACK chunks,
> DATA chunks cannot be bundled with SHUTDOWN or SHUTDOWN ACK chunks." — §6.10, `rfc9260.txt:4427-4429`

- Strength: description. Class: wire.
- Check idea: Shut down an association with data in queue. Check that no packet holds a DATA chunk and a SHUTDOWN or SHUTDOWN ACK chunk.

### RFC9260-BUND-6

**An endpoint does not place a partial chunk in a packet.**

> "Partial chunks MUST NOT be placed in an SCTP packet.  A partial chunk
> is a chunk that is not completely contained in the SCTP packet; i.e.,
> the SCTP packet is too short to contain all the bytes of the chunk as
> indicated by the chunk length." — §6.10, `rfc9260.txt:4431-4434`

- Strength: must not. Class: wire.
- Check idea: Send many chunks. Check that every chunk is completely in its packet, as its Chunk Length says.

### RFC9260-BUND-7

**An endpoint processes received chunks in their order in the packet.**

> "An endpoint MUST process received chunks in their order in the" — §6.10, `rfc9260.txt:4436`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet with a DATA chunk and then a SHUTDOWN chunk. Check that the endpoint processes them in this order.

### RFC9260-BUND-8

**The receiver uses the Chunk Length to find the end of a chunk, with chunks ending on a 4-byte boundary.**

> "packet.  The receiver uses the Chunk Length field to determine the
> end of a chunk and beginning of the next chunk, taking account of the
> fact that all chunks end on a 4-byte boundary.  If the receiver
> detects a partial chunk, it MUST drop the chunk." — §6.10, `rfc9260.txt:4437-4440`

- Strength: description. Class: end-to-end.
- Check idea: Send a packet with chunks that need padding. Check that the receiver processes each chunk.

### RFC9260-BUND-9

**If the receiver detects a partial chunk, it drops the chunk.**

> "fact that all chunks end on a 4-byte boundary.  If the receiver
> detects a partial chunk, it MUST drop the chunk." — §6.10, `rfc9260.txt:4439-4440`

- Strength: must. Class: end-to-end.
- Check idea: Send a packet whose last chunk is shorter than its Chunk Length. Check that the receiver does not process that chunk.

### RFC9260-BUND-10

**An endpoint does not bundle INIT, INIT ACK or SHUTDOWN COMPLETE chunks with other chunks.**

> "An endpoint MUST NOT bundle INIT, INIT ACK, or SHUTDOWN COMPLETE
> chunks with any other chunks." — §6.10, `rfc9260.txt:4442-4443`

- Strength: must not. Class: wire.
- Check idea: Capture the packets that carry INIT, INIT ACK and SHUTDOWN COMPLETE chunks. Check that each packet holds only that chunk.

## TERM: Termination and abort of an association

### RFC9260-TERM-1

**An endpoint terminates its association when it exits from service.**

> "An endpoint SHOULD terminate its association when it exits from
> service.  An association can be terminated by either abort or" — §9, `rfc9260.txt:5112-5113`

- Strength: should. Class: wire.
- Check idea: Close an endpoint that has an association. Check that it sends an ABORT or SHUTDOWN chunk.

### RFC9260-TERM-2

**An abort discards the data pending at both ends and does not deliver it to the peer.**

> "service.  An association can be terminated by either abort or
> shutdown.  An abort of an association is abortive by definition in
> that any data pending on either end of the association is discarded
> and not delivered to the peer.  A shutdown of an association is" — §9, `rfc9260.txt:5113-5116`

- Strength: description. Class: end-to-end.
- Check idea: Queue data. Abort the association. Check that the peer does not receive the pending data.

### RFC9260-TERM-3

**A shutdown is a graceful close in which both endpoints deliver all queued data.**

> "and not delivered to the peer.  A shutdown of an association is
> considered a graceful close where all data in queue by either
> endpoint is delivered to the respective peers.  However, in the case" — §9, `rfc9260.txt:5116-5118`

- Strength: description. Class: end-to-end.
- Check idea: Queue data at both endpoints. Shut down the association. Check that the user data arrives at both peers.

### RFC9260-TERM-4

**SCTP has no half-open state: after a shutdown, one side does not continue to send while the other is closed.**

> "endpoint is delivered to the respective peers.  However, in the case
> of a shutdown, SCTP does not support a half-open state (like TCP),
> wherein one side might continue sending data while the other end is
> closed.  When either endpoint performs a shutdown, the association on" — §9, `rfc9260.txt:5118-5121`

- Strength: description. Class: end-to-end.
- Check idea: Shut down at endpoint A. Check that endpoint Z sends no data from new user requests.

### RFC9260-TERM-5

**After a shutdown, each endpoint stops accepting new data from its user and delivers only the data in queue at the time of sending or receiving the SHUTDOWN chunk.**

> "closed.  When either endpoint performs a shutdown, the association on
> each peer will stop accepting new data from its user and only deliver
> data in queue at the time of sending or receiving the SHUTDOWN chunk." — §9, `rfc9260.txt:5121-5123`

- Strength: description. Class: end-to-end.
- Check idea: Shut down an association. Request new sends at both endpoints. Check that the new data is not sent.

### RFC9260-TERM-6

**An endpoint that aborts an association sends an ABORT chunk to its peer.**

> "When an endpoint decides to abort an existing association, it MUST
> send an ABORT chunk to its peer endpoint.  The sender MUST fill in" — §9.1, `rfc9260.txt:5127-5128`

- Strength: must. Class: wire.
- Check idea: Abort an association at endpoint A. Check that endpoint A sends an ABORT chunk.

### RFC9260-TERM-7

**The sender of an ABORT chunk puts the Verification Tag of the peer in the packet.**

> "send an ABORT chunk to its peer endpoint.  The sender MUST fill in
> the peer's Verification Tag in the outbound packet and MUST NOT" — §9.1, `rfc9260.txt:5128-5129`

- Strength: must. Class: wire.
- Check idea: Abort an association. Check that the Verification Tag of the packet is the Initiate Tag of the peer.

### RFC9260-TERM-8

**The sender does not bundle a DATA chunk with the ABORT chunk.**

> "the peer's Verification Tag in the outbound packet and MUST NOT
> bundle any DATA chunk with the ABORT chunk.  If the association is" — §9.1, `rfc9260.txt:5129-5130`

- Strength: must not. Class: wire.
- Check idea: Queue data and abort the association. Check that no packet holds a DATA chunk and an ABORT chunk.

### RFC9260-TERM-9

**When the upper layer requests the abort, the ABORT chunk holds a "User-Initiated Abort" error cause.**

> "bundle any DATA chunk with the ABORT chunk.  If the association is
> aborted on request of the upper layer, a "User-Initiated Abort" error
> cause (see Section 3.3.10.12) SHOULD be present in the ABORT chunk." — §9.1, `rfc9260.txt:5130-5132`

- Strength: should. Class: error-signal.
- Check idea: Abort an association at the request of the user. Check that the ABORT chunk holds a User-Initiated Abort cause.

### RFC9260-TERM-10

**An endpoint does not respond to a packet that contains an ABORT chunk.**

> "An endpoint MUST NOT respond to any received packet that contains an
> ABORT chunk (also see Section 8.4)." — §9.1, `rfc9260.txt:5134-5135`

- Strength: must not. Class: wire.
- Check idea: Send a packet with an ABORT chunk. Check that the endpoint sends no packet in reply.

### RFC9260-TERM-11

**An endpoint that receives an ABORT chunk applies the special Verification Tag check rules.**

> "An endpoint receiving an ABORT chunk MUST apply the special
> Verification Tag check rules described in Section 8.5.1." — §9.1, `rfc9260.txt:5137-5138`

- Strength: must. Class: end-to-end.
- Check idea: Send ABORT chunks with a correct and with a wrong Verification Tag. Check that only the correct one ends the association.

### RFC9260-TERM-12

**After the tag check, the receiver of an ABORT chunk removes the association from its record.**

> "After checking the Verification Tag, the receiving endpoint MUST
> remove the association from its record and SHOULD report the" — §9.1, `rfc9260.txt:5140-5141`

- Strength: must. Class: internal.
- Check idea: Send an ABORT chunk with a correct tag. Check that the association is gone, so that a DATA chunk gets no SACK chunk.

### RFC9260-TERM-13

**The receiver of an ABORT chunk reports the termination to its upper layer.**

> "remove the association from its record and SHOULD report the
> termination to its upper layer.  If a "User-Initiated Abort" error" — §9.1, `rfc9260.txt:5141-5142`

- Strength: should. Class: internal.
- Check idea: Send an ABORT chunk with a correct tag. Check that the upper layer gets a termination notice.

### RFC9260-TERM-14

**If the ABORT chunk holds a "User-Initiated Abort" cause, the Upper Layer Abort Reason goes to the upper layer.**

> "termination to its upper layer.  If a "User-Initiated Abort" error
> cause is present in the ABORT chunk, the Upper Layer Abort Reason
> SHOULD be made available to the upper layer." — §9.1, `rfc9260.txt:5142-5144`

- Strength: should. Class: internal.
- Check idea: Send an ABORT chunk with a User-Initiated Abort cause. Check that the upper layer gets the abort reason.

## SHUTP: Shutdown of an association

### RFC9260-SHUTP-1

**The upper layer closes an association gracefully with the SHUTDOWN primitive, and the outstanding DATA chunks of the peer are delivered first.**

> "Using the SHUTDOWN primitive (see Section 11.1), the upper layer of
> an endpoint in an association can gracefully close the association.
> This will allow all outstanding DATA chunks from the peer of the
> shutdown initiator to be delivered before the association terminates." — §9.2, `rfc9260.txt:5148-5151`

- Strength: description. Class: end-to-end.
- Check idea: Shut down an association while the peer has data in transit. Check that the shutdown initiator receives all of it before the association ends.

### RFC9260-SHUTP-2

**On the SHUTDOWN primitive, the endpoint enters SHUTDOWN-PENDING and stays there until all outstanding data is acknowledged.**

> "Upon receipt of the SHUTDOWN primitive from its upper layer, the
> endpoint enters the SHUTDOWN-PENDING state and remains there until
> all outstanding data has been acknowledged by its peer.  The endpoint" — §9.2, `rfc9260.txt:5153-5155`

- Strength: description. Class: internal.
- Check idea: Request a shutdown with unacknowledged data outstanding. Check that no SHUTDOWN chunk is sent before the last acknowledgement.

### RFC9260-SHUTP-3

**In SHUTDOWN-PENDING the endpoint accepts no new data from its upper layer but retransmits data to fill gaps.**

> "all outstanding data has been acknowledged by its peer.  The endpoint
> accepts no new data from its upper layer but retransmits data to the
> peer endpoint if necessary to fill gaps." — §9.2, `rfc9260.txt:5155-5157`

- Strength: description. Class: wire.
- Check idea: Request a shutdown with a lost DATA chunk. Check that the endpoint retransmits the chunk and does not send new user data.

### RFC9260-SHUTP-4

**When all outstanding data is acknowledged, the endpoint sends a SHUTDOWN chunk with the last sequential TSN received from the peer as Cumulative TSN Ack.**

> "Once all its outstanding data has been acknowledged, the endpoint
> sends a SHUTDOWN chunk to its peer, including in the Cumulative TSN
> Ack field the last sequential TSN it has received from the peer.  It" — §9.2, `rfc9260.txt:5159-5161`

- Strength: description. Class: wire.
- Check idea: Complete the data transfer and request a shutdown. Check that the SHUTDOWN chunk holds the last sequential TSN received from the peer.

### RFC9260-SHUTP-5

**After it sends the SHUTDOWN chunk, the endpoint starts the T2-shutdown timer and enters SHUTDOWN-SENT.**

> "SHOULD then start the T2-shutdown timer and enter the SHUTDOWN-SENT
> state.  If the timer expires, the endpoint MUST resend the SHUTDOWN" — §9.2, `rfc9260.txt:5162-5163`

- Strength: should. Class: internal.
- Check idea: Send a SHUTDOWN chunk. Check that the endpoint resends it after the T2-shutdown timer expires.

### RFC9260-SHUTP-6

**When the T2-shutdown timer expires, the endpoint resends the SHUTDOWN chunk with the updated last sequential TSN.**

> "state.  If the timer expires, the endpoint MUST resend the SHUTDOWN
> chunk with the updated last sequential TSN received from its peer." — §9.2, `rfc9260.txt:5163-5164`

- Strength: must. Class: wire.
- Check idea: Do not answer the SHUTDOWN chunk. Check that it is sent again with the current Cumulative TSN Ack.

### RFC9260-SHUTP-7

**The timer value of T2-shutdown follows the rules of Section 6.3.**

> "The rules in Section 6.3 MUST be followed to determine the proper
> timer value for T2-shutdown.  To indicate any gaps in TSN, the" — §9.2, `rfc9260.txt:5166-5167`

- Strength: must. Class: internal.
- Check idea: Do not answer a series of SHUTDOWN chunks. Check that the intervals double as the RTO rules say.

### RFC9260-SHUTP-8

**To show gaps in the TSNs, the endpoint may bundle a SACK chunk with the SHUTDOWN chunk.**

> "timer value for T2-shutdown.  To indicate any gaps in TSN, the
> endpoint MAY also bundle a SACK chunk with the SHUTDOWN chunk in the
> same SCTP packet." — §9.2, `rfc9260.txt:5167-5169`

- Strength: may. Class: wire.
- Check idea: Shut down with a gap in the received TSNs. Observe whether a SACK chunk is in the packet with the SHUTDOWN chunk.

### RFC9260-SHUTP-9

**An endpoint limits the retransmissions of the SHUTDOWN chunk to Association.Max.Retrans.**

> "An endpoint SHOULD limit the number of retransmissions of the
> SHUTDOWN chunk to the protocol parameter 'Association.Max.Retrans'." — §9.2, `rfc9260.txt:5171-5172`

- Strength: should. Class: wire.
- Check idea: Do not answer the SHUTDOWN chunk. Count the retransmissions. Check that they stop at the limit.

### RFC9260-SHUTP-10

**When the threshold is exceeded, the endpoint destroys the TCB and reports the peer unreachable, and the association enters CLOSED.**

> "SHUTDOWN chunk to the protocol parameter 'Association.Max.Retrans'.
> If this threshold is exceeded, the endpoint SHOULD destroy the TCB
> and SHOULD report the peer endpoint unreachable to the upper layer
> (and thus the association enters the CLOSED state).  The reception of" — §9.2, `rfc9260.txt:5172-5175`

- Strength: should. Class: internal.
- Check idea: Do not answer the SHUTDOWN chunk until the limit is exceeded. Check that the user gets a peer unreachable report and the association is CLOSED.

### RFC9260-SHUTP-11

**The reception of any packet from the peer clears the retransmission count and restarts the T2-shutdown timer.**

> "(and thus the association enters the CLOSED state).  The reception of
> any packet from its peer (i.e., as the peer sends all of its queued
> DATA chunks) SHOULD clear the endpoint's retransmission count and
> restart the T2-shutdown timer, giving its peer ample opportunity to
> transmit all of its queued DATA chunks that have not yet been sent." — §9.2, `rfc9260.txt:5175-5179`

- Strength: should. Class: internal.
- Check idea: Send a packet from the peer while the T2-shutdown timer runs. Check that the retransmission count restarts and the timer restarts.

### RFC9260-SHUTP-12

**On a SHUTDOWN chunk, the peer endpoint enters the SHUTDOWN-RECEIVED state.**

> "Upon reception of the SHUTDOWN chunk, the peer endpoint does the
> following:" — §9.2, `rfc9260.txt:5181-5182` and
> "*  enter the SHUTDOWN-RECEIVED state," — §9.2, `rfc9260.txt:5184`

- Strength: description. Class: internal.
- Check idea: Send a SHUTDOWN chunk. Check that the endpoint behaves as in SHUTDOWN-RECEIVED.

### RFC9260-SHUTP-13

**On a SHUTDOWN chunk, the peer endpoint stops accepting new data from its SCTP user.**

> "Upon reception of the SHUTDOWN chunk, the peer endpoint does the
> following:" — §9.2, `rfc9260.txt:5181-5182` and
> "*  stop accepting new data from its SCTP user, and" — §9.2, `rfc9260.txt:5186`

- Strength: description. Class: end-to-end.
- Check idea: Send a SHUTDOWN chunk. Request a send at the user of the receiver. Check that no new DATA chunk is sent.

### RFC9260-SHUTP-14

**On a SHUTDOWN chunk, the peer endpoint checks the Cumulative TSN Ack to verify that all its outstanding DATA chunks were received.**

> "Upon reception of the SHUTDOWN chunk, the peer endpoint does the
> following:" — §9.2, `rfc9260.txt:5181-5182` and
> "*  verify, by checking the Cumulative TSN Ack field of the chunk,
> that all its outstanding DATA chunks have been received by the
> SHUTDOWN chunk sender." — §9.2, `rfc9260.txt:5188-5190`

- Strength: description. Class: internal.
- Check idea: Send a SHUTDOWN chunk with a Cumulative TSN Ack below the outstanding TSNs. Check that the receiver keeps its data outstanding and retransmits it.

### RFC9260-SHUTP-15

**In SHUTDOWN-RECEIVED the endpoint ignores shutdown requests from its upper layer.**

> "Once an endpoint has reached the SHUTDOWN-RECEIVED state, it MUST
> ignore ULP shutdown requests but MUST continue responding to SHUTDOWN" — §9.2, `rfc9260.txt:5192-5193`

- Strength: must. Class: internal.
- Check idea: Reach SHUTDOWN-RECEIVED. Request a shutdown at the upper layer. Check that this causes no extra chunk.

### RFC9260-SHUTP-16

**In SHUTDOWN-RECEIVED the endpoint continues to respond to SHUTDOWN chunks from its peer.**

> "ignore ULP shutdown requests but MUST continue responding to SHUTDOWN
> chunks from its peer." — §9.2, `rfc9260.txt:5193-5194`

- Strength: must. Class: wire.
- Check idea: Reach SHUTDOWN-RECEIVED. Send another SHUTDOWN chunk. Check that the endpoint responds.

### RFC9260-SHUTP-17

**If DATA chunks are outstanding, the SHUTDOWN chunk receiver continues the normal data transmission until they are acknowledged.**

> "If there are still outstanding DATA chunks left, the SHUTDOWN chunk
> receiver MUST continue to follow normal data transmission procedures
> defined in Section 6, until all outstanding DATA chunks are" — §9.2, `rfc9260.txt:5196-5198`

- Strength: must. Class: wire.
- Check idea: Send a SHUTDOWN chunk to an endpoint with outstanding data and a lost chunk. Check that it retransmits the chunk and processes SACK chunks normally.

### RFC9260-SHUTP-18

**The SHUTDOWN chunk receiver does not accept new data from its SCTP user.**

> "acknowledged; however, the SHUTDOWN chunk receiver MUST NOT accept
> new data from its SCTP user." — §9.2, `rfc9260.txt:5199-5200`

- Strength: must not. Class: end-to-end.
- Check idea: Send a SHUTDOWN chunk. Request a send at the receiver. Check that no new DATA chunk is sent.

### RFC9260-SHUTP-19

**In SHUTDOWN-SENT the endpoint responds to each packet with DATA chunks with a SHUTDOWN chunk and restarts the T2-shutdown timer.**

> "While in the SHUTDOWN-SENT state, the SHUTDOWN chunk sender MUST
> immediately respond to each received packet containing one or more
> DATA chunks with a SHUTDOWN chunk and restart the T2-shutdown timer." — §9.2, `rfc9260.txt:5202-5204`

- Strength: must. Class: wire.
- Check idea: In SHUTDOWN-SENT, send a packet with a DATA chunk. Check that a SHUTDOWN chunk comes at once and the timer restarts.

### RFC9260-SHUTP-20

**If the SHUTDOWN chunk cannot acknowledge all received DATA chunks, because of gaps or duplicate TSNs, the endpoint also sends a SACK chunk.**

> "If a SHUTDOWN chunk by itself cannot acknowledge all of the received
> DATA chunks (i.e., there are TSNs that can be acknowledged that are
> larger than the cumulative TSN and thus gaps exist in the TSN
> sequence) or if duplicate TSNs have been received, then a SACK chunk
> MUST also be sent." — §9.2, `rfc9260.txt:5205-5209`

- Strength: must. Class: wire.
- Check idea: In SHUTDOWN-SENT, send DATA chunks with a gap, and a duplicate TSN. Check that a SACK chunk comes with the SHUTDOWN chunk.

### RFC9260-SHUTP-21

**The sender of the SHUTDOWN chunk may start an overall guard timer T5-shutdown-guard.**

> "The sender of the SHUTDOWN chunk MAY also start an overall guard
> timer T5-shutdown-guard to bound the overall time for the shutdown" — §9.2, `rfc9260.txt:5211-5212`

- Strength: may. Class: internal.
- Check idea: Observe whether a guard timer limits the shutdown sequence.

### RFC9260-SHUTP-22

**When the T5-shutdown-guard timer expires, the sender aborts the association with an ABORT chunk.**

> "sequence.  At the expiration of this timer, the sender SHOULD abort
> the association by sending an ABORT chunk.  If the T5-shutdown-guard" — §9.2, `rfc9260.txt:5213-5214`

- Strength: should. Class: wire.
- Check idea: If a guard timer is used, hold the shutdown open. Check that the endpoint sends an ABORT chunk at expiry.

### RFC9260-SHUTP-23

**The T5-shutdown-guard timer is set to 5 times RTO.Max.**

> "the association by sending an ABORT chunk.  If the T5-shutdown-guard
> timer is used, it SHOULD be set to the RECOMMENDED value of 5 times
> 'RTO.Max'." — §9.2, `rfc9260.txt:5214-5216`

- Strength: should. Class: internal.
- Check idea: Measure the time from the SHUTDOWN chunk to the ABORT chunk. Check that it is 5 times RTO.Max.

### RFC9260-SHUTP-24

**A SHUTDOWN chunk receiver with no outstanding data sends a SHUTDOWN ACK chunk, starts its own T2-shutdown timer and enters SHUTDOWN-ACK-SENT.**

> "If the receiver of the SHUTDOWN chunk has no more outstanding DATA
> chunks, the SHUTDOWN chunk receiver MUST send a SHUTDOWN ACK chunk
> and start a T2-shutdown timer of its own, entering the SHUTDOWN-ACK-" — §9.2, `rfc9260.txt:5218-5220`

- Strength: must. Class: wire.
- Check idea: Send a SHUTDOWN chunk to an endpoint with no outstanding data. Check for a SHUTDOWN ACK chunk and for its retransmission on timer expiry.

### RFC9260-SHUTP-25

**When the T2-shutdown timer expires, the endpoint resends the SHUTDOWN ACK chunk.**

> "and start a T2-shutdown timer of its own, entering the SHUTDOWN-ACK-
> SENT state.  If the timer expires, the endpoint MUST resend the
> SHUTDOWN ACK chunk." — §9.2, `rfc9260.txt:5220-5222`

- Strength: must. Class: wire.
- Check idea: Do not answer the SHUTDOWN ACK chunk. Check that it is sent again.

### RFC9260-SHUTP-26

**The sender of the SHUTDOWN ACK chunk limits its retransmissions to Association.Max.Retrans.**

> "The sender of the SHUTDOWN ACK chunk SHOULD limit the number of
> retransmissions of the SHUTDOWN ACK chunk to the protocol parameter
> 'Association.Max.Retrans'.  If this threshold is exceeded, the" — §9.2, `rfc9260.txt:5224-5226`

- Strength: should. Class: wire.
- Check idea: Do not answer the SHUTDOWN ACK chunk. Count the retransmissions. Check that they stop at the limit.

### RFC9260-SHUTP-27

**When the threshold is exceeded, the sender of the SHUTDOWN ACK chunk destroys the TCB and reports the peer unreachable.**

> "'Association.Max.Retrans'.  If this threshold is exceeded, the
> endpoint SHOULD destroy the TCB and SHOULD report the peer endpoint
> unreachable to the upper layer (and thus the association enters the
> CLOSED state)." — §9.2, `rfc9260.txt:5226-5229`

- Strength: should. Class: internal.
- Check idea: Do not answer the SHUTDOWN ACK chunk until the limit is exceeded. Check that the user gets a peer unreachable report and the association is CLOSED.

### RFC9260-SHUTP-28

**On a SHUTDOWN ACK chunk, the sender of the SHUTDOWN chunk stops T2-shutdown, sends a SHUTDOWN COMPLETE chunk and removes the association.**

> "Upon the receipt of the SHUTDOWN ACK chunk, the sender of the
> SHUTDOWN chunk MUST stop the T2-shutdown timer, send a SHUTDOWN
> COMPLETE chunk to its peer, and remove all record of the association." — §9.2, `rfc9260.txt:5231-5233`

- Strength: must. Class: wire.
- Check idea: In SHUTDOWN-SENT, send a SHUTDOWN ACK chunk. Check for a SHUTDOWN COMPLETE chunk, no further SHUTDOWN chunk and no association.

### RFC9260-SHUTP-29

**On a SHUTDOWN COMPLETE chunk, the endpoint discards the chunk if it is not in SHUTDOWN-ACK-SENT.**

> "Upon reception of the SHUTDOWN COMPLETE chunk, the endpoint verifies
> that it is in the SHUTDOWN-ACK-SENT state; if it is not, the chunk
> SHOULD be discarded.  If the endpoint is in the SHUTDOWN-ACK-SENT" — §9.2, `rfc9260.txt:5235-5237`

- Strength: should. Class: end-to-end.
- Check idea: Send a SHUTDOWN COMPLETE chunk to an endpoint in another state. Check that the association stays.

### RFC9260-SHUTP-30

**In SHUTDOWN-ACK-SENT, a SHUTDOWN COMPLETE chunk stops the T2-shutdown timer and removes the association, which enters CLOSED.**

> "SHOULD be discarded.  If the endpoint is in the SHUTDOWN-ACK-SENT
> state, the endpoint SHOULD stop the T2-shutdown timer and remove all
> knowledge of the association (and thus the association enters the
> CLOSED state)." — §9.2, `rfc9260.txt:5237-5240`

- Strength: should. Class: internal.
- Check idea: Send a SHUTDOWN COMPLETE chunk in SHUTDOWN-ACK-SENT. Check that no SHUTDOWN ACK chunk is retransmitted and the association is CLOSED.

### RFC9260-SHUTP-31

**An endpoint ensures that all its outstanding DATA chunks are acknowledged before it starts the shutdown procedure.**

> "An endpoint SHOULD ensure that all its outstanding DATA chunks have
> been acknowledged before initiating the shutdown procedure." — §9.2, `rfc9260.txt:5242-5243`

- Strength: should. Class: wire.
- Check idea: Request a shutdown with outstanding data. Check that the SHUTDOWN chunk comes after the last acknowledgement.

### RFC9260-SHUTP-32

**An endpoint rejects a new data request in SHUTDOWN-PENDING, SHUTDOWN-SENT, SHUTDOWN-RECEIVED and SHUTDOWN-ACK-SENT.**

> "An endpoint SHOULD reject any new data request from its upper layer
> if it is in the SHUTDOWN-PENDING, SHUTDOWN-SENT, SHUTDOWN-RECEIVED,
> or SHUTDOWN-ACK-SENT state." — §9.2, `rfc9260.txt:5245-5247`

- Strength: should. Class: internal.
- Check idea: In each of the four states, request a send. Check that the request is rejected.

### RFC9260-SHUTP-33

**In SHUTDOWN-ACK-SENT, an INIT chunk with addresses of the association is discarded and the SHUTDOWN ACK chunk is retransmitted.**

> "If an endpoint is in the SHUTDOWN-ACK-SENT state and receives an INIT
> chunk (e.g., if the SHUTDOWN COMPLETE chunk was lost) with source and
> destination transport addresses (either in the IP addresses or in the
> INIT chunk) that belong to this association, it SHOULD discard the
> INIT chunk and retransmit the SHUTDOWN ACK chunk." — §9.2, `rfc9260.txt:5249-5253`

- Strength: should. Class: wire.
- Check idea: In SHUTDOWN-ACK-SENT, send an INIT chunk with addresses of the association. Check that there is no INIT ACK chunk and the SHUTDOWN ACK chunk is sent again.

### RFC9260-SHUTP-34

**An INIT chunk with the same IP addresses but a different port number starts a separate association.**

> "Note: Receipt of a packet containing an INIT chunk with the same
> source and destination IP addresses as used in transport addresses
> assigned to an endpoint but with a different port number indicates
> the initialization of a separate association." — §9.2, `rfc9260.txt:5255-5258`

- Strength: description. Class: wire.
- Check idea: Send an INIT chunk with the same addresses and another port. Check that the endpoint answers with an INIT ACK chunk for a new association.

### RFC9260-SHUTP-35

**The sender of an INIT or COOKIE ECHO chunk answers a SHUTDOWN ACK chunk with a stand-alone SHUTDOWN COMPLETE chunk, with the Verification Tag of the received packet.**

> "The sender of the INIT or COOKIE ECHO chunk SHOULD respond to the
> receipt of a SHUTDOWN ACK chunk with a stand-alone SHUTDOWN COMPLETE
> chunk in an SCTP packet with the Verification Tag field of its common
> header set to the same tag that was received in the packet containing
> the SHUTDOWN ACK chunk.  This is considered an OOTB packet as defined" — §9.2, `rfc9260.txt:5260-5264`

- Strength: should. Class: wire.
- Check idea: In COOKIE-WAIT or COOKIE-ECHOED, send a SHUTDOWN ACK chunk. Check for a packet with only a SHUTDOWN COMPLETE chunk and the same Verification Tag as the received packet.

### RFC9260-SHUTP-36

**The packet with the SHUTDOWN ACK chunk is an OOTB packet, and the sender of the INIT chunk lets T1-init run and stays in COOKIE-WAIT or COOKIE-ECHOED.**

> "the SHUTDOWN ACK chunk.  This is considered an OOTB packet as defined
> in Section 8.4.  The sender of the INIT chunk lets T1-init continue
> running and remains in the COOKIE-WAIT or COOKIE-ECHOED state." — §9.2, `rfc9260.txt:5264-5266`

- Strength: description. Class: internal.
- Check idea: Send a SHUTDOWN ACK chunk in COOKIE-WAIT. Check that the state does not change and the T1-init timer keeps running.

### RFC9260-SHUTP-37

**The normal expiry of the T1-init timer retransmits the INIT or COOKIE ECHO chunk and so starts a new association.**

> "running and remains in the COOKIE-WAIT or COOKIE-ECHOED state.
> Normal T1-init timer expiration will cause the INIT or COOKIE chunk
> to be retransmitted and thus start a new association." — §9.2, `rfc9260.txt:5266-5268`

- Strength: description. Class: wire.
- Check idea: After the SHUTDOWN ACK chunk, wait for the T1-init timer to expire. Check that the INIT or COOKIE ECHO chunk is sent again.

### RFC9260-SHUTP-38

**A SHUTDOWN chunk in COOKIE-WAIT or COOKIE-ECHOED is silently discarded.**

> "If a SHUTDOWN chunk is received in the COOKIE-WAIT or COOKIE ECHOED
> state, the SHUTDOWN chunk SHOULD be silently discarded." — §9.2, `rfc9260.txt:5270-5271`

- Strength: should. Class: wire.
- Check idea: Send a SHUTDOWN chunk in COOKIE-WAIT and in COOKIE-ECHOED. Check that the endpoint sends no response and stays in its state.

### RFC9260-SHUTP-39

**In SHUTDOWN-SENT, a SHUTDOWN chunk from the peer causes a SHUTDOWN ACK chunk, the state SHUTDOWN-ACK-SENT, and a restart of the T2-shutdown timer.**

> "If an endpoint is in the SHUTDOWN-SENT state and receives a SHUTDOWN
> chunk from its peer, the endpoint SHOULD respond immediately with a
> SHUTDOWN ACK chunk to its peer and move into the SHUTDOWN-ACK-SENT
> state, restarting its T2-shutdown timer." — §9.2, `rfc9260.txt:5273-5276`

- Strength: should. Class: wire.
- Check idea: In SHUTDOWN-SENT, send a SHUTDOWN chunk. Check for an immediate SHUTDOWN ACK chunk and for its retransmission on timer expiry.

### RFC9260-SHUTP-40

**In SHUTDOWN-ACK-SENT, a SHUTDOWN ACK chunk stops the T2-shutdown timer, causes a SHUTDOWN COMPLETE chunk and removes the association.**

> "If an endpoint is in the SHUTDOWN-ACK-SENT state and receives a
> SHUTDOWN ACK, it MUST stop the T2-shutdown timer, send a SHUTDOWN
> COMPLETE chunk to its peer, and remove all record of the association." — §9.2, `rfc9260.txt:5278-5280`

- Strength: must. Class: wire.
- Check idea: In SHUTDOWN-ACK-SENT, send a SHUTDOWN ACK chunk. Check for a SHUTDOWN COMPLETE chunk, no retransmission and no association.

## What the catalog leaves out

**Sections outside the in-scope set of level 2**, by the standards map: §1 and §2 (introduction and conventions; the serial number arithmetic of §1.6 is a tool that the in-scope sections use), §7 (congestion control, level 4), §8 (fault management: the path and endpoint failure detection and the heartbeat timer at level 4, the validity checks of an out-of-the-blue packet and of the Verification Tag at level 3), §10 (ICMP handling, level 3), §11 (the interface with the upper layer, not observable on the wire), §12 to §17 (security, network management, the parameters of a TCB, IANA, the suggested parameter values), and Appendix A (the CRC32c algorithm, which §6.8 names).

**Parts of the in-scope sections that state no behavior of an endpoint**: the headings, the figures, the tables that repeat the fields, the examples, the rationale, and the notes. "May" in plain English is not a keyword. The parts, by line:

- 830-833: Introduction of the packet format: a packet is a common header and chunks.
- 835-847: Figure of the packet format; its fields are in the entries from the text.
- 854-856: Pointer to fragmentation; the fragmentation rules are in the FRAG area of another draft.
- 861-872: Section title and figure of the common header; the fields are in the PKT entries.
- 909-925: Section title and figure of the chunk format.
- 931-993: Table 1 of chunk type values: the type value of each chunk is an entry of that chunk (DATA 0, INIT 1 here); unassigned ranges and extension values are assignments, not behavior of an endpoint (reserved 12 and 13 are in CHK).
- 1001-1017: Table 2 frame and rule lines; the four rows are in entries.
- 1048-1050: Pointers to Section 3.3 and Section 15.1.
- 1052-1053, 1058-1068: Section title and figure of the parameter format.
- 1099-1115: Table 3 frame lines; the four rows are in entries.
- 1123-1124: Pointer: the parameters are in the chunk sections, and the extension rules are in Section 15.3.
- 1131-1132, 1154-1157, 1161-1177: Section titles, introduction and the DATA chunk figure.
- 1182-1185 (last sentence, see RFC 7053): Pointer to RFC 7053; the I bit rule is in the I bit entry.
- 1259-1271: Table 4 of the B and E bits; the rows are in entries.
- 1280-1281: Note about RFC 8260 (head of line blocking); about another protocol extension.
- 1284-1288, 1289-1305: Statement of purpose of the INIT chunk and the figure of the INIT chunk.
- 1310-1342: Frames and rows of Table 5 and Table 6; the type values are in the entries of the parameters (IPv4 5, IPv6 6, Cookie Preservative 9, Host Name Address 11, Supported Address Types 12, ECN Capable 0x8000).
- 1429-1430: Remark that RFC 4086 methods can be used for the random Initial TSN; informative.
- 1432-1433: Section title.
- 1441-1448, 1455-1465: Figures of the IPv4 and IPv6 Address parameters.
- 1497-1499: Note about NAT; explanation.
- 1506-1513: Figure of the Cookie Preservative parameter.
- 1529: Remark that the Host Name Address parameter is deprecated; definition with no extra behavior (the MUST NOT is in an entry).
- 1534-1542: Figure of the Host Name Address parameter.
- 1545-1546: The resolution method of host names is out of scope of SCTP.
- 1556-1565: Figure of the Supported Address Types parameter.
- 1573-1576, 1578-1598, 1600-1602, 1612-1622, 1624, 1628, 1630, 1632, 1634, 1636: section title, introduction, chunk figure, and table frames. The fields and rows are in the INITACK entries. The Chunk Length field of every chunk is in the chunk-field area of draft A (§3.2).
- 1659: tail of the Initiate Tag sentence, a pointer to Section 5.3.1 (selection of the tag, draft C).
- 1718-1719: "The methods described in [RFC4086] can be used for the Initial TSN randomization." Informative.
- 1724-1726: example of a large INIT ACK chunk (1000 IPv4 addresses). Explanation of the implementation note.
- 1750-1753, 1755-1759: pointers to Section 3.2.1 and to the address parameters. No own behavior; the parameter fields are in draft A (§3.3.2).
- 1766-1775, 1782, 1784, 1790-1799: section titles, figures, and pointer to Section 5.1.3 (State Cookie, draft C).
- 1804, 1821-1822: SACK section title and a pointer to Section 6.2.1 (a_rwnd handling, draft D).
- 1832-1858, 1883: SACK figure and the field-list heading.
- 1904-1924, 1929-1939: setup, data and result table of the Gap Ack Block example. The result is in the SACK example entry.
- 1942: first line of the Duplicate TSN text, covered by the width entry (1941) and the entries after it.
- 1953, 1962-1970, 1983-1985, 1987, 1989-1990, 1992-1994, 1996-1999, 2007: HEARTBEAT title, figures, table frame, and the note that the HEARTBEAT chunk serves for path verification (Section 5.4, draft C).
- 2013, 2021, 2023-2031, 2040, 2045-2047, 2049, 2051-2052: HEARTBEAT ACK title, a restatement that the field is opaque, figure, and table frame.
- 2054, 2069-2077, 2093, 2095-2096: ABORT title, figure, and pointers to Section 3.3.10 and Section 8.5.1 (verification rules, draft C and later).
- 2098, 2102-2110, 2125, 2135, 2139, 2143-2145, 2147: SHUTDOWN and SHUTDOWN ACK titles, figures, and the second half of the SHUTDOWN note (the renege rule is in the entry for 2127-2130). Section 9.2 (shutdown procedure) is in draft E.
- 2152, 2160-2168, 2180-2187, 2192-2222: ERROR title, figures, and Table 11. The cause code values are in the entry of each cause.
- 2231-2233, 2235, 2240-2246, 2256, 2261-2271, 2280, 2284-2290: pointers to Section 15.4 (IANA, out of range), titles, and figures of the causes.
- 2302, 2307-2309, 2311, 2313, 2320-2327, 2334, 2340-2347, 2354, 2360-2364, 2366, 2372-2379, 2389, 2394-2400, 2409, 2415-2419, 2421, 2429-2436, 2442, 2449-2451, 2453-2456, 2458, 2467-2474: titles and figures of the causes. Cause-Specific field names there are in the entries of each cause.
- 2476, 2484-2486, 2488-2491, 2513, 2521-2523, 2525: COOKIE ECHO and COOKIE ACK titles and figures.
- 2530, 2538-2540, 2542, 2554-2555: SHUTDOWN COMPLETE title and figure, and the pointer to Section 8.5.1.
- 2557-2575, 2577-2580: Section 4 introduction and the note on chunk and parameter names; explanation of the events that change the state and of the labels (A) and (B).
- 2582-2674: Figure 3, the state diagram. Its transitions are entries STATE-1 to STATE-15, which quote the labels of the figure; the figure itself is not an entry.
- 2676, 3122, 3262: lead-in lines ("The following applies:", "When responding, the following rules MUST be applied:", "Action:") of lists whose items are entries; the MUST of line 3122 is carried by the rules 1 to 3 that follow (entries DUP-3 to DUP-5) and by the sentence in 3119-3121.
- 2714-2719 (heading), 2734-2738, 2832, 2852-2856, 2923, 2953, 2969, 3078-3079, 3112-3113, 3199, 3206, 3360, 3403, 3405: section headings and the introduction line of Section 5.1 (2736-2738 "The initialization process consists of the following steps"); structure only.
- 3287-3291, 3297-3299: the explanation of how cases B and C of Table 12 arise; the rules are in the sentences after them.
- 2711-2712: definition of the CLOSED state as "association not created"; it states no behavior beyond the transitions above.
- 2829-2830: Implementation Note on the key (addresses and port) to find a TCB; an implementation hint with no observable behavior.
- 2886-2890: Implementation Note that an endpoint can need to list all possible source addresses in its INIT chunk; an implementation hint.
- 2935 to 2940 rationale (2937-2940 "MAC algorithms can have different performances ... cookie flooding attacks"): rationale only; the SHOULD in line 2940 is an entry.
- 2971-2972: introduction of the steps of Section 5.1.5; the steps are entries.
- 3021-3066: Section 5.1.6 text and Figure 4, the setup example; informative.
- 3087-3090: Note on why a setup chunk is processed as part of the current association; explanation.
- 3092-3110: list of scenarios (A to E) that cause duplicate chunks, and the sentence that the rules apply in order; explanation of causes.
- 3115-3117: explanation that an INIT chunk in COOKIE-WAIT or COOKIE-ECHOED means an initialization collision.
- 3155-3156: sentence that the normal State Cookie procedures resolve the duplicate INIT chunks; explanation of the result.
- 3162-3164 and 3208-3210: section headings and the introduction of the rules of Section 5.2.4; the rules are entries.
- 3178-3180: definition of the names Peer's-Tie-Tag, Local-Tie-Tag, Local Tag and Peer's Tag; a naming definition.
- 3203-3204: remark that an unexpected INIT ACK chunk usually shows an old or duplicate INIT chunk; explanation.
- 3236-3248 (header and rows other than the five row entries) and 3250-3257: Table 12 caption and legend; the five rows are entries the five consecutive entries that begin with "The endpoint takes the action of Table 12" and "For case", the legend defines X, M, 0 and A.
- 3309-3310: Note that the "peer's Verification Tag" is the tag from the Initiate Tag field; a definition.
- 3312-3358: Section 5.2.4.1 and Figure 5, the restart example; informative.
- 3365-3377: Section 5.2.6 introduction and the list of causes (A to C) of a Stale Cookie error; explanation of possible events.
- 3399-3401: reason for the 1 second limit (replay attack); rationale.
- 3410-3413: sentences on RFC 4086 methods and on the need for careful tag selection; rationale and a pointer.
- 3421-3427: Section 5.4 introduction (the exchange of address lists and the risk of a misbehaving peer); rationale.
- 3465-3466: "It is an implementation decision as to how to distribute packets containing HEARTBEAT chunks"; leaves the choice to the implementation, with no rule to check.
- `rfc9260.txt:3492-3492`: Section heading.
- `rfc9260.txt:3541-3541`: Lead-in line of the numbered list.
- `rfc9260.txt:3561-3561`: Section heading.
- `rfc9260.txt:3583-3584`: Rationale of zero window probing: explanation.
- `rfc9260.txt:3595-3596`: Pointer to Section 6.2 and reason for the error counter rule: explanation.
- `rfc9260.txt:3694-3694`: Section heading.
- `rfc9260.txt:3868-3868`: Section heading.
- `rfc9260.txt:3930-3930`: Section heading.
- `rfc9260.txt:3562-3566`: Section 6.1 introduction and the statement that zero window probing is required: explanation; the rules are in rule A.
- `rfc9260.txt:3511-3514`: Introduction of the data transfer figure: explanation.
- `rfc9260.txt:3515-3517`: Definition of the terms data sender and data receiver: terms only (the SACK sentence is an entry).
- `rfc9260.txt:3520-3539`: Figure 6, the flow of user messages: figure.
- `rfc9260.txt:3681-3692`: The list of reasons for the I bit (application request, SHUTDOWN-PENDING, full window): examples.
- `rfc9260.txt:3719-3720`: Remark that a transmitter can be more conservative: explanation.
- `rfc9260.txt:3730-3732`: One way to limit window updates (a quarter of the receive buffer): example.
- `rfc9260.txt:3769-3770`: Remark about the usual cause of duplicate DATA chunks: explanation.
- `rfc9260.txt:3780-3784`: How receive buffers are managed and the assumption behind the sender strategy: explanation.
- `rfc9260.txt:3831-3857`: Figure 7, the delayed acknowledgement example: figure.
- `rfc9260.txt:3864-3866`: Reason for the ban on empty DATA chunks (zero-length messages in the API): rationale.
- `rfc9260.txt:3874-3886`: Why a SACK chunk can arrive out of order and why the data sender uses heuristics: explanation.
- `rfc9260.txt:3908-3911`: Reason why a lower Cumulative TSN Ack shows an out-of-order SACK chunk: rationale.
- `rfc9260.txt:3940-3940`: Remark that the RTO calculation follows TCP: explanation.
- `rfc9260.txt:3946-3949`: Heading and introduction of the RTO rules.
- `rfc9260.txt:3977-3979`: First reason for one measurement per round trip: rationale.
- `rfc9260.txt:3985-3986`: Remark that the adjustments are a research issue: explanation.
- `rfc9260.txt:3998-4000`: Reason for RTO.Min: rationale.
- `rfc9260.txt:4012-4016`: Experience with clock granularity and the pointer to Section 16: informative; the values are out of range.
- `rfc9260.txt:4018-4020`: Introduction of the timer rules.
- `rfc9260.txt:4042-4064`: Figure 8, the timer rule example: figure.
- `rfc9260.txt:4066-4069`: Introduction of rules E1 to E4: the rules are entries.
- `rfc9260.txt:4110-4111`: Introduction of rule F1.
- 4123-4125: definition of a multi-homed endpoint, no behavior.
- 4177-4179: introduction of 6.4.1, explanation of why addresses become inactive.
- 4195-4197: note that the rules for the most divergent pair are an implementation decision, no rule.
- 4234-4237: explanation of out-of-band use and unordered streams, no new rule.
- 4261-4263: explanation that the data sender can calculate missing chunks; the rule is in the entries on SACK processing.
- 4281-4298: example and Figure 9, a figure.
- 4365-4366: implementation note that SEND returns an error, covered by RFC9260-FRAG-4 and RFC9260-FRAG-7.
- 4373-4375: consequence of IP fragmentation and a reference to Section 7.3, explanation.
