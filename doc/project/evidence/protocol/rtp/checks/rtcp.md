# RTP checks — the compound RTCP packet, SDES and BYE

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [../checks.md](../checks.md), [rfc3550/catalog.md](../../../standard/rfc3550/catalog.md)

The checks of the compound RTCP packet, RFC 3550 §6.1, of the SDES packet and the CNAME item, §6.5, and of the BYE packet, §6.6. The common mockup and the rules are in [`checks.md`](../checks.md).

## The compound RTCP packet

Checks: **RFC3550-RTCPF-5** (description), **RTCPF-8** (must (the report packet), should (the frequency of the statistics)), **RTCPF-10**, **RTCPF-14**, **RTCPF-15**, **RTCPF-18**, **RR-4**, **SR-5**, **SR-6** (must), **RTCPF-21** (should); covers **RFC3550-RTCPF-3**, **RTCPF-6**, **SR-4** (description), **RTCPF-4** (may (variable length), must (32-bit boundary)), **RTCPF-9**, **RTCPF-16** (must), **RTCPF-20**, **RTCPF-22** (may).

### Requirement

RFC 3550 §6.1, §6.4.1 and §6.4.2: a participant concatenates RTCP packets without separators into a compound RTCP packet, and sends every RTCP packet in a compound packet of at least two packets. The first packet is always a report packet, an SR or an RR, and an empty RR when the participant has sent or received no data. Each compound packet includes an SDES packet with a CNAME item. Padding is added only to the last packet of a compound packet. A BYE packet is the last packet that a participant sends with a given SSRC.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the end systems.
3. Observe the RTCP packets of A and B until 50 seconds.

### Expected observations

1. A and B send compound RTCP packets, before and after the data, and each sends a BYE when it leaves. This confirms the stimulus.
2. The lengths of the RTCP packets of each compound packet add up to its UDP payload (RFC3550-RTCPF-5).
3. Each compound packet holds at least two RTCP packets (RFC3550-RTCPF-10).
4. The first packet of each compound packet is an SR or an RR (RFC3550-RTCPF-8, RTCPF-14).
5. The first packet of each compound packet that a participant sends before it has sent or received data is an RR with no report block (RFC3550-RTCPF-15, RR-4).
6. Each compound packet holds an SDES packet with a CNAME item (RFC3550-RTCPF-18).
7. Only the last packet of a compound packet has the padding bit set (RFC3550-SR-5, SR-6).
8. A BYE packet is the last packet of its compound packet, and the participant sends no RTP or RTCP packet with that SSRC after it (RFC3550-RTCPF-21).

## The SDES packet and the CNAME

Checks: **RFC3550-SDES-3**, **SDES-4**, **SDES-7**, **SDES-8**, **SDES-19**, **CNAME-1** (description), **SDES-14**, **SDES-16**, **CNAME-2** (must), **CNAME-3** (should); covers **RFC3550-SDES-1**, **SDES-2**, **SDES-6**, **SDES-9**, **SDES-12**, **SDES-13**, **SDES-15**, **SDES-17**, **SDES-22** (description).

### Requirement

RFC 3550 §6.5 and §6.5.1: an SDES packet has the packet type 202 and a source count of its chunks. Each chunk starts on a 32-bit boundary, with the SSRC of its source, followed by items of a type, an octet count of the text, and the text. An end system sends one chunk with its own SSRC. The list of items of a chunk ends with a null octet, and null octets pad the chunk to the next 32-bit boundary. The CNAME item, of the type 1, binds the SSRC to a constant identifier of the participant, unique among the participants of the session.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the end systems.
3. Observe the RTP and RTCP packets of A and B until 50 seconds.

### Expected observations

1. A and B send SDES packets in their compound RTCP packets. This confirms the stimulus.
2. Every SDES packet has the packet type 202 and a source count equal to the number of chunks that its length holds (RFC3550-SDES-3, SDES-4).
3. The chunk of each SDES packet has the SSRC of its sender: of the RTP packets for A, and of the report packets for B (RFC3550-SDES-19).
4. The chunk holds a CNAME item of the type 1 (RFC3550-CNAME-1).
5. The CNAME of each participant is the same in all of its SDES packets (RFC3550-CNAME-2), and the CNAMEs of A and B differ (RFC3550-CNAME-3).
6. The CNAME item of A holds the text `a@example.org`, and that of B the text `b@example.org`: the octet count is the length of the text, and the text has no null octet at its end (RFC3550-SDES-8).
7. The items of each chunk end with a null octet, and the chunk, which starts on a 32-bit boundary, ends on one, padded with null octets (RFC3550-SDES-7, SDES-14, SDES-16).

## The BYE packet

Checks: **RFC3550-BYE-1**, **BYE-2**, **BYE-3**, **BYE-4** (description).

### Requirement

RFC 3550 §6.6: a BYE packet shows that one or more sources are no longer active. It has the version 2, the packet type 203, a source count of the SSRC or CSRC identifiers that it holds, and a length in 32-bit words minus one, as an SR has, and may end with a reason.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the end systems.
3. Observe the RTCP packets of A and B until 50 seconds.

### Expected observations

1. A and B each send a BYE when they leave the session. This confirms the stimulus.
2. Every BYE has the version 2 and the packet type 203 (RFC3550-BYE-2, BYE-3).
3. Every BYE has a source count equal to the number of its identifiers, and a length that agrees with the count and the reason (RFC3550-BYE-4).
4. The BYE of each participant names the SSRC of that participant (RFC3550-BYE-1).
