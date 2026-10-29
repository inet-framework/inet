# SCTP — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc9260/catalog.md](../../standard/rfc9260/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockup, the rules every check obeys, the index, and the statements that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to.

## Common mockup

**The endpoints.** Endpoint A and endpoint Z, two hosts with two Ethernet links between them, L1 and L2. Every link has an MTU of 1500 octets. Unless a check makes an endpoint multi-homed, each endpoint uses only its address on L1.

| Link | Prefix | Addresses |
| --- | --- | --- |
| L1 | 10.0.1.0/24 | A 10.0.1.1, Z 10.0.1.2 |
| L2 | 10.0.2.0/24 | A 10.0.2.1, Z 10.0.2.2 |

```
   A                                Z
   +--------------- L1 -------------+
   +--------------- L2 -------------+
```

**The users.** The user of A opens an association to port 6666 of Z at 1 second, from a port that A chooses. It sends its user messages on stream 0, ordered, one each 0.1 second, and shuts the association down when it has sent the last one. Unless a check says otherwise, it sends 5 messages of 100 octets each, with the Payload Protocol Identifier 0. The user of Z accepts the association, and sends each message that it receives back to A at once, on the same kind of delivery (ordered or unordered): **the echo**. A check that does not want the echo says so.

**The sizes.** A DATA chunk with a message of 100 octets is 116 octets: the chunk header of 4 octets, the TSN, the Stream Identifier, the Stream Sequence Number and the Payload Protocol Identifier, 12 octets together, and the user data. An SCTP packet adds a common header of 12 octets.

## Rules every check obeys

- **An observation names the link and the sender.** "On L1, from A" means the SCTP packets that A sends onto L1, as they leave A. The common header and the chunks are read from the octets of the packet, in the order of transmission, by the formats of RFC 9260 §3.
- **The association is the one of the two users.** An observation is about the packets of that association, with the ports of A and of Z; other packets of the endpoints are not part of it.
- **A delivery to the user of Z is seen in the echo.** The user of Z sends back each message that it receives at once, so the DATA chunks of Z show what the user of Z received, in the order in which it received them. A check without the echo sees the delivery only in the SACK chunks of Z.
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs — the chunk on the link, the size of the message, the second address — before the observation that checks the rule. A configuration that voids the stimulus then fails the check instead of passing it.
- **The fields of a chunk come last** in a check that also observes a sequence, so that a wrong field does not keep the sequence from a verdict; a check never puts two rules into one observation when one could hide the other.
- **A rule for "every packet" or "every chunk" holds for the whole observation**, 10 seconds unless a check says otherwise.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The common header and the chunk layout](checks/format.md#the-common-header-and-the-chunk-layout) | `checks/format.md` | RFC9260-PKT-3, PKT-12, CHK-19, CHK-20, PAR-11, PKT-6, PKT-9, CHK-21, PAR-13, CHK-11, CHK-14, CHK-15, PAR-7, PAR-8, PAR-9, PAR-12; covers RFC9260-PKT-4, PKT-5, PKT-7, PKT-8, PKT-10, PKT-11, CHK-1, CHK-2, CHK-3, CHK-10, CHK-13, CHK-16, CHK-18, PAR-1, PAR-2, PAR-3, PAR-6, PAR-10, PAR-22 |
| [The CRC32c checksum](checks/format.md#the-crc32c-checksum) | `checks/format.md` | RFC9260-CRC-1, CRC-2, CRC-3, CRC-4, PKT-17; covers RFC9260-PKT-16 |
| [The DATA chunk](checks/format.md#the-data-chunk) | `checks/format.md` | RFC9260-DATA-1, DATA-13, DATA-25, DATA-27, DATA-28, DATA-2, DATA-14, DATA-19, DATA-23, DATA-26, DATA-34; covers RFC9260-DATA-3, DATA-11, DATA-12, DATA-15, DATA-20, DATA-22, DATA-24, ACK-43 |
| [The INIT chunk](checks/setup.md#the-init-chunk) | `checks/setup.md` | RFC9260-INIT-1, INIT-3, INIT-16, INIT-37, INIT-40, INIT-41, INIT-62, INIT-63, INIT-64, ASSOC-5, INIT-2, INIT-39, PKT-13, ASSOC-6, INIT-6, INIT-20, INIT-27, INIT-32, INIT-57, INIT-65, INIT-13, INIT-45, ASSOC-7, TAG-1; covers RFC9260-INIT-4, INIT-5, INIT-9, INIT-14, INIT-18, INIT-19, INIT-26, INIT-31, INIT-33, INIT-42, INIT-43, INIT-46, INIT-47, INIT-48, INIT-56, INIT-60, INIT-24, INIT-25, INIT-49, INIT-61 |
| [The INIT ACK chunk](checks/setup.md#the-init-ack-chunk) | `checks/setup.md` | RFC9260-INITACK-1, INITACK-3, INITACK-4, INITACK-41, INITACK-52, ASSOC-9, INITACK-2, INITACK-8, INITACK-14, INITACK-20, INITACK-28, INITACK-29, INITACK-35, INITACK-51, ASSOC-23, INITACK-50, ASSOC-10, ASSOC-11, ASSOC-12, ASSOC-24, ADDR-9, INIT-15; covers RFC9260-INITACK-5, INITACK-7, INITACK-11, INITACK-12, INITACK-18, INITACK-19, INITACK-26, INITACK-27, INITACK-33, INITACK-34, INITACK-40, INITACK-47, INITACK-53, SCOOK-1, INITACK-43, INITACK-49, INITACK-54, INITACK-44, INIT-10, INITACK-48 |
| [The COOKIE ECHO and the COOKIE ACK chunks](checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `checks/setup.md` | RFC9260-COOKIE-3, COOKIE-10, COOKIE-15, PAR-27, SCOOK-13, SCOOK-30, INITACK-13, COOKIE-5, COOKIE-6, COOKIE-8, COOKIE-14, COOKIE-17, COOKIE-18, SCOOK-27, ASSOC-15, ASSOC-18, STATE-5, STATE-6; covers RFC9260-COOKIE-1, COOKIE-2, COOKIE-7, COOKIE-9, COOKIE-12, COOKIE-13, ASSOC-20, SCOOK-26, SCOOK-29, STATE-3, STATE-4, STATE-7, XMIT-2, COOKIE-4, COOKIE-16, ASSOC-16, ASSOC-19, SCOOK-14, SCOOK-28, COOKIE-11 |
| [The first DATA chunk of the association](checks/setup.md#the-first-data-chunk-of-the-association) | `checks/setup.md` | RFC9260-ASSOC-1, ASSOC-32, XMIT-1, ASSOC-17; covers RFC9260-ASSOC-4, ASSOC-33, XMIT-3 |
| [The tags and the Initial TSNs of two associations](checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | `checks/setup.md` | RFC9260-TAG-3, TAG-4, INIT-38, INITACK-42; covers RFC9260-TAG-2 |
| [The number of streams](checks/setup.md#the-number-of-streams) | `checks/setup.md` | RFC9260-ASSOC-35, ASSOC-36, ASSOC-39, SEQ-1, INITACK-36; covers RFC9260-INIT-26, INIT-31, INIT-33, INITACK-26, INITACK-27, INITACK-34, ASSOC-38, ASSOC-37 |
| [The addresses of a multi-homed endpoint](checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `checks/multihoming.md` | RFC9260-INIT-47, ADDR-8, ADDR-5, ADDR-6, MH-2, MH-3; covers RFC9260-INITACK-5, MH-1, MH-4, MH-11, MH-12, ADDR-7, ADDR-10, MH-6, MH-5 |
| [Path verification](checks/multihoming.md#path-verification) | `checks/multihoming.md` | RFC9260-TAG-8, HB-3, HB-4, HB-6, HB-8, HB-13, HB-14, HB-15, HB-17, HB-19, TAG-17, HB-11, HB-12, HB-18; covers RFC9260-TAG-5, TAG-6, TAG-7, TAG-9, TAG-10, HB-2, HB-5, HB-7, HB-10, HB-16, TAG-11, TAG-18, TAG-19, TAG-20, TAG-22, HB-1, HB-9 |
| [The acknowledgement of DATA chunks](checks/transfer.md#the-acknowledgement-of-data-chunks) | `checks/transfer.md` | RFC9260-ACK-1, ACK-17, ACK-20, SACK-3, ACK-8, ACK-35, ACK-11, SACK-2, SACK-8, SACK-10, SACK-15, SACK-17, XMIT-10; covers RFC9260-SACK-1, SACK-4, SACK-9, SACK-12, SACK-13, SACK-14, SACK-16, ACK-19, ACK-31, ACK-32, ACK-33, SACKP-1, ASSOC-33 |
| [Ordered delivery in one stream](checks/transfer.md#ordered-delivery-in-one-stream) | `checks/transfer.md` | RFC9260-SEQ-10, SEQ-7, DATA-16, DATA-17; covers RFC9260-SEQ-11, ASSOC-4 |
| [Unordered delivery](checks/transfer.md#unordered-delivery) | `checks/transfer.md` | RFC9260-DATA-5, SEQ-12, DATA-8, FRAG-17; covers RFC9260-SEQ-13, SEQ-15, SEQ-17, SEQ-16, DATA-6, DATA-7, SEQ-9, SEQ-14 |
| [Several streams](checks/transfer.md#several-streams) | `checks/transfer.md` | RFC9260-SEQ-6; covers RFC9260-ASSOC-39 |
| [Fragmentation and reassembly](checks/transfer.md#fragmentation-and-reassembly) | `checks/transfer.md` | RFC9260-FRAG-3, FRAG-11, FRAG-13, FRAG-15, FRAG-18, FRAG-19, DATA-18, DATA-21, DATA-33, XMIT-11, FRAG-16, FRAG-20, DATA-9, DATA-10, DATA-29, DATA-30, DATA-31, XMIT-12; covers RFC9260-FRAG-1, XMIT-17, FRAG-2, FRAG-12, XMIT-18, FRAG-9, DATA-32, XMIT-13, FRAG-14 |
| [Bundling](checks/transfer.md#bundling) | `checks/transfer.md` | RFC9260-BUND-1, BUND-3, BUND-4, XMIT-16, BUND-6, BUND-10, PKT-1, XMIT-44; covers RFC9260-PKT-2, XMIT-14, XMIT-41, XMIT-42, BUND-2, BUND-5, XMIT-15, XMIT-43 |
| [A graceful shutdown](checks/termination.md#a-graceful-shutdown) | `checks/termination.md` | RFC9260-SHUT-1, SHUT-10, SHUT-14, SHUTP-24, SHUTP-28, ASSOC-34, SHUT-2, SHUT-3, SHUT-4, SHUT-6, SHUT-12, SHUT-13, SHUT-16, SHUT-18, SHUT-19, SHUTP-4, STATE-9, STATE-11, STATE-13, SACK-11, SHUTP-31; covers RFC9260-SHUT-5, SHUT-7, SHUT-11, SHUT-15, SHUT-17, SHUT-21, SHUTP-1, SHUTP-2, SHUTP-12, SHUTP-14, STATE-8, STATE-10, STATE-14, TERM-3, TERM-4, SHUTP-30 |
| [A shutdown with outstanding data](checks/termination.md#a-shutdown-with-outstanding-data) | `checks/termination.md` | RFC9260-SHUTP-17, SHUTP-19, STATE-22, STATE-24; covers RFC9260-SHUTP-13, TERM-5, STATE-12, STATE-15, SHUTP-16, SHUTP-18, STATE-23, STATE-25, ACK-18 |
| [An abort by the user](checks/termination.md#an-abort-by-the-user) | `checks/termination.md` | RFC9260-TERM-6, TERM-7, TERM-8, TERM-10, ABORT-3, ABORT-7, TERM-9, ABORT-8, ABORT-10, ABORT-11, ABORT-15, STATE-2, ERR-51; covers RFC9260-ABORT-1, ABORT-9, ABORT-14, ABORT-16, TERM-2, STATE-1, ABORT-2, ERR-49, TERM-1, TERM-12 |

## Statements this pass wrote no check for

Level 2 asks for a core check of every mandatory feature of the normal path. The statements below have no check in this pass. This section says **what a check would need**. It says nothing about the simulation model: whether the absence of a check is acceptable is a judgment about what the model claims, and that judgment lives in the coverage ledger.

**A chunk or a parameter of an unknown type, or a malformed packet**, level 3: a crafted chunk or parameter whose type the receiver does not know, with each of the four values of the upper two bits, in a packet, in an INIT and in an INIT ACK chunk, and the reports that it causes; and a packet with a partial chunk, or with chunks in an order that matters to the receiver — RFC9260-CHK-4 to CHK-9, CHK-12, CHK-17, CHK-22, PAR-4, PAR-5, PAR-14 to PAR-21, PAR-23 to PAR-26, INIT-11, INITACK-6, INITACK-45, INITACK-55 to INITACK-57, ERR-31 to ERR-33, ERR-36 to ERR-39, ABORT-5, BUND-7 to BUND-9.

**An INIT or INIT ACK chunk with an invalid field**, level 3: a crafted INIT or INIT ACK chunk with an Initiate Tag of 0, an a_rwnd below 1500, a stream count of 0, a Host Name Address parameter or a Supported Address Types parameter with the Host Name type, at an endpoint with and without an association — RFC9260-INIT-7, INIT-8, INIT-12, INIT-17, INIT-21 to INIT-23, INIT-28 to INIT-30, INIT-34 to INIT-36, INIT-58, INIT-59, INIT-66, INITACK-9, INITACK-10, INITACK-15 to INITACK-17, INITACK-21 to INITACK-23, INITACK-30 to INITACK-32, INITACK-37 to INITACK-39, INITACK-46, ADDR-2 to ADDR-4, ASSOC-28 to ASSOC-31.

**A duplicate or unexpected setup chunk**, level 3: an INIT, INIT ACK, COOKIE ECHO or COOKIE ACK chunk that the receiver does not expect — a collision of two INIT chunks, a restart of the peer with or without new addresses, the cases of Table 12 — an INIT or a SHUTDOWN chunk during a shutdown, and a shutdown that both endpoints start at the same time; each needs a crafted chunk, a peer that restarts, or two users in step — RFC9260-DUP-1 to DUP-55, SHUTP-33 to SHUTP-40.

**A State Cookie that fails its check, or that is too old**, level 3 and 4: a COOKIE ECHO chunk with a changed cookie, with ports or a tag that do not match, with an unknown key, or after the lifespan of the cookie; the Stale Cookie error and the three answers to it, with the Cookie Preservative parameter; and the content of the cookie, which only its creator can read — RFC9260-SCOOK-2 to SCOOK-12, SCOOK-18 to SCOOK-25, SCOOK-31, STATE-16, STATE-17, ASSOC-13, INIT-50 to INIT-55, ERR-21 to ERR-25, DUP-56 to DUP-63.

**A lost or duplicated DATA chunk**, level 3: a DATA chunk that the link loses or repeats, so that the receiver sees a gap or a duplicate; the Gap Ack Blocks and the duplicate TSNs of the SACK chunk, the missing reports at the sender, the SACK chunk that the shutdown sends for a gap, and the receiver that drops data it acknowledged — RFC9260-SACK-5 to SACK-7, SACK-18 to SACK-28, GAP-1 to GAP-7, ACK-21, ACK-23, ACK-25 to ACK-28, ACK-37 to ACK-41, SACKP-9 to SACKP-11, SHUT-8, SHUT-9, SHUTP-3, SHUTP-8, SHUTP-20, MH-7, MH-9, MH-10.

**A packet with a wrong checksum**, level 3: a packet whose Checksum field a node changes on the way; the receiver checks it first and discards the packet — RFC9260-CRC-5 to CRC-10.

**A timer**, level 4: the T1-init and T1-cookie timers and their retransmissions, the RTO and the T3-rtx timer, the T2-shutdown and T5-shutdown-guard timers with their retransmission limits, the delay of an acknowledgement, and the probe rate of a path; each needs a lost answer and a tolerance in time — RFC9260-STATE-18 to STATE-21, ASSOC-8, ASSOC-14, ASSOC-21, ASSOC-25 to ASSOC-27, SCOOK-15 to SCOOK-17, SCOOK-32, SCOOK-33, RTO-1 to RTO-31, XMIT-19, XMIT-47 to XMIT-50, SHUTP-5 to SHUTP-7, SHUTP-9 to SHUTP-11, SHUTP-21 to SHUTP-23, SHUTP-25 to SHUTP-27, ACK-7, ACK-9, ACK-14 to ACK-16, TAG-12 to TAG-16.

**A receiver window that closes, and the congestion window**, level 4: a data receiver that holds its data, so that its window closes and opens again; the window rules of the sender, zero window probing, the silly window avoidance, the congestion window and the burst limit, and the window that the sender computes from each SACK chunk — RFC9260-XMIT-20 to XMIT-40, XMIT-45, XMIT-46, ACK-2 to ACK-6, ACK-10, ACK-12, ACK-13, ACK-29, ACK-30, ACK-34, ACK-36, SACKP-2 to SACKP-8, INITACK-24, INITACK-25.

**A chunk in a state that does not accept it**, level 3: a DATA or SACK chunk to an endpoint in CLOSED or in another state that does not accept it, a DATA chunk with no user data or with an invalid Stream Identifier, an ABORT chunk with a format error, and a SHUTDOWN COMPLETE chunk outside SHUTDOWN-ACK-SENT; each needs a crafted chunk — RFC9260-XMIT-4 to XMIT-9, ACK-42, ABORT-6, SHUTP-29, SEQ-2 to SEQ-5.

**The error causes of a fault**, level 3: the ERROR chunk and the error causes that a fault produces — invalid stream, missing or invalid parameter, out of resource, unresolvable address, no user data, a cookie during the shutdown, a restart with new addresses, a protocol violation; each needs the fault that the cause reports — RFC9260-ERR-1 to ERR-20, ERR-26 to ERR-30, ERR-34, ERR-35, ERR-40 to ERR-48, ERR-50, ERR-52 to ERR-54.

**A path that fails**, level 3: a multi-homed association whose primary path stops working; the retransmission to another active address and the choice of the address pair, and the rules for a COOKIE ACK or COOKIE ECHO chunk to an UNCONFIRMED address without bundling — RFC9260-MH-8, MH-13 to MH-15, TAG-21, TAG-23.

**The I bit**, an optional mechanism: a sender that sets the I bit of a DATA chunk, and a receiver that answers it with a SACK chunk at once — RFC9260-DATA-4, XMIT-53, XMIT-54, ACK-24.

**The upper layer**, the interface with the user (§11), which is not on the wire: the ASSOCIATE primitive, an implicit setup, the notifications, the error for a message that is too large without fragmentation, the partial delivery of a large message, the reason of an abort that the peer delivers, and a new request of the user during a shutdown — RFC9260-ASSOC-2, ASSOC-3, ASSOC-22, FRAG-4 to FRAG-7, FRAG-21, TERM-13, TERM-14, SHUTP-15, SHUTP-32.

**A smaller PMTU, or too many Gap Ack Blocks**, level 3: a path whose MTU drops during the association, a multi-homed peer whose paths have different MTUs, and a SACK chunk with more Gap Ack Blocks than one packet holds — RFC9260-FRAG-8, FRAG-10, GAP-8 to GAP-10, ACK-22.

**A counter that wraps**, a long association: 65536 ordered messages in one stream, or more than 2^31 TSNs or 2^16 messages in the send window — RFC9260-SEQ-8, XMIT-51, XMIT-52.

**A reflected Verification Tag**, level 3: a packet for which the sender has no TCB, so that it reflects the Verification Tag of the received packet and sets the T bit in an ABORT or SHUTDOWN COMPLETE chunk, and the special tag rules of the receiver of such a chunk — RFC9260-PKT-14, PKT-15, ABORT-4, ABORT-12, ABORT-13, SHUT-20, TERM-11.

**An IPv6 address, or a mix of address families**, a mockup with IPv6, or with an endpoint of one address family and a peer of two: an IPv4-mapped IPv6 address, the address types of the other family, and the absence of an error indication for them; and a peer whose INIT chunk holds no address parameter — RFC9260-INIT-44, ADDR-1, ADDR-11 to ADDR-16.
