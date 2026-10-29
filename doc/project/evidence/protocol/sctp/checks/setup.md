# SCTP — English check procedures: the setup of an association

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc9260/catalog.md](../../../standard/rfc9260/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The INIT chunk

Checks: **RFC9260-INIT-1**, **INIT-3**, **INIT-16**, **INIT-37**, **INIT-40**, **INIT-41**, **INIT-62**, **INIT-63**, **INIT-64**, **ASSOC-5** (description), **INIT-2**, **INIT-39**, **PKT-13**, **ASSOC-6** (must), **INIT-6**, **INIT-20**, **INIT-27**, **INIT-32**, **INIT-57**, **INIT-65** (must not), **INIT-13**, **INIT-45**, **ASSOC-7**, **TAG-1** (should); covers **RFC9260-INIT-4**, **INIT-5**, **INIT-9**, **INIT-14**, **INIT-18**, **INIT-19**, **INIT-26**, **INIT-31**, **INIT-33**, **INIT-42**, **INIT-43**, **INIT-46**, **INIT-47**, **INIT-48**, **INIT-56**, **INIT-60** (description), **INIT-24** (should not), **INIT-25** (may), **INIT-49**, **INIT-61** (must).

### Requirement

RFC 9260 §3.3.2, §3.3.2.1 and §5.1: endpoint A starts the association with an INIT chunk, in a packet with the Verification Tag 0. The INIT chunk has the Chunk Type 1 and the Chunk Flags 0, and its fixed fields come first: the Initiate Tag, a random number from 1 to 2^32 - 1 that A uses as its Verification Tag; the a_rwnd, at least 1500; the Number of Outbound Streams and the Number of Inbound Streams, not 0; and the Initial TSN. The parameters follow, each one once: an IPv4 address of A goes in an IPv4 Address parameter (Type 5, Length 8), and a Supported Address Types parameter (Type 12), if present, lists the address types of A and never the Host Name Address type. An INIT chunk holds no Host Name Address parameter.

### Scenario constants

- The mockup, with no change. The user of A asks for 1 outbound stream and allows 17 inbound streams.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the first SCTP packet of A on L1.

### Expected observations

1. On L1, from A, a packet with an INIT chunk. This confirms the stimulus.
2. The Verification Tag of the packet is 0 (RFC9260-PKT-13).
3. The chunk has the Chunk Type 1 and the Chunk Flags 0 (RFC9260-INIT-1, INIT-13, ASSOC-5).
4. The Initiate Tag is not 0, the a_rwnd is at least 1500, the Number of Outbound Streams is 1 and the Number of Inbound Streams is 17 (RFC9260-INIT-3, INIT-16, INIT-20, INIT-27, INIT-32, INIT-37, ASSOC-6, ASSOC-7, TAG-1).
5. After the 16 octets of fixed fields, the chunk holds only parameters, none of them twice and none of the Type 11 (Host Name Address) (RFC9260-INIT-2, INIT-6, INIT-39, INIT-57).
6. An IPv4 Address parameter of Type 5 and Length 8 holds 10.0.1.1 (RFC9260-INIT-40, INIT-41, INIT-45).
7. If a Supported Address Types parameter (Type 12) is present, it lists the type 5 and not the type 11 (RFC9260-INIT-62, INIT-63, INIT-64, INIT-65).

## The INIT ACK chunk

Checks: **RFC9260-INITACK-1**, **INITACK-3**, **INITACK-4**, **INITACK-41**, **INITACK-52**, **ASSOC-9** (description), **INITACK-2** (should), **INITACK-8**, **INITACK-14**, **INITACK-20**, **INITACK-28**, **INITACK-29**, **INITACK-35**, **INITACK-51**, **ASSOC-23** (must not), **INITACK-50**, **ASSOC-10**, **ASSOC-11**, **ASSOC-12**, **ASSOC-24**, **ADDR-9**, **INIT-15** (must); covers **RFC9260-INITACK-5**, **INITACK-7**, **INITACK-11**, **INITACK-12**, **INITACK-18**, **INITACK-19**, **INITACK-26**, **INITACK-27**, **INITACK-33**, **INITACK-34**, **INITACK-40**, **INITACK-47**, **INITACK-53**, **SCOOK-1** (description), **INITACK-43**, **INITACK-49**, **INITACK-54** (must), **INITACK-44**, **INIT-10** (should), **INITACK-48** (may).

### Requirement

RFC 9260 §3.3.3 and §5.1: endpoint Z answers the INIT chunk at once with an INIT ACK chunk, alone in its packet, sent to the source address of the INIT chunk, with the Initiate Tag of A as the Verification Tag. The INIT ACK chunk has the Chunk Type 2 and the Chunk Flags 0, the fixed fields of an INIT chunk — an Initiate Tag that is not 0, an a_rwnd of at least 1500, a Number of Outbound Streams that is not 0 and not above the Number of Inbound Streams of the INIT chunk, a Number of Inbound Streams that is not 0, an Initial TSN — and then the parameters, among them the mandatory State Cookie parameter (Type 7) and no Host Name Address parameter.

### Scenario constants

- The mockup, with no change. The user of Z asks for 1 outbound stream and allows 17 inbound streams.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packet with the INIT chunk of A and the packet that Z sends in answer, on L1.

### Expected observations

1. On L1, from Z, a packet with an INIT ACK chunk after the INIT chunk of A. This confirms the stimulus.
2. The INIT ACK chunk is the only chunk of its packet, and the packet goes to 10.0.1.1, the source address of the INIT chunk (RFC9260-ASSOC-9, ASSOC-10, ASSOC-23, ASSOC-24, ADDR-9).
3. The Verification Tag of the packet is the Initiate Tag of the INIT chunk (RFC9260-ASSOC-11, INIT-15).
4. The chunk has the Chunk Type 2 and the Chunk Flags 0 (RFC9260-INITACK-1, INITACK-2).
5. The Initiate Tag is not 0, the a_rwnd is at least 1500, the Number of Outbound Streams is not 0 and not above 17, the Number of Inbound Streams is not 0, and an Initial TSN follows (RFC9260-INITACK-3, INITACK-14, INITACK-20, INITACK-28, INITACK-29, INITACK-35, INITACK-41).
6. After the fixed fields, the chunk holds only parameters; one of them is a State Cookie parameter of Type 7, and none is of the Type 11 (RFC9260-INITACK-4, INITACK-8, INITACK-50, INITACK-51, INITACK-52, ASSOC-12).

## The COOKIE ECHO and the COOKIE ACK chunks

Checks: **RFC9260-COOKIE-3**, **COOKIE-10**, **COOKIE-15**, **PAR-27**, **SCOOK-13**, **SCOOK-30**, **INITACK-13** (must), **COOKIE-5**, **COOKIE-6**, **COOKIE-8**, **COOKIE-14**, **COOKIE-17**, **COOKIE-18**, **SCOOK-27**, **ASSOC-15**, **ASSOC-18**, **STATE-5**, **STATE-6** (description); covers **RFC9260-COOKIE-1**, **COOKIE-2**, **COOKIE-7**, **COOKIE-9**, **COOKIE-12**, **COOKIE-13**, **ASSOC-20**, **SCOOK-26**, **SCOOK-29**, **STATE-3**, **STATE-4**, **STATE-7**, **XMIT-2** (description), **COOKIE-4**, **COOKIE-16**, **ASSOC-16**, **ASSOC-19**, **SCOOK-14**, **SCOOK-28** (may), **COOKIE-11** (should).

### Requirement

RFC 9260 §3.3.11, §3.3.12, §5.1 and §5.1.5: after the INIT ACK chunk, endpoint A sends at once a COOKIE ECHO chunk with the Verification Tag of Z, as the first chunk of its packet. The COOKIE ECHO chunk has the Chunk Type 10, the Chunk Flags 0, a Length of 4 plus the cookie, and the exact cookie of the State Cookie parameter. No DATA chunk of A comes before it. Endpoint Z answers with a COOKIE ACK chunk of the Chunk Type 11, the Chunk Flags 0 and the Length 4, as the first chunk of its packet, before any DATA or SACK chunk of Z.

### Scenario constants

- The mockup, with no change: 5 messages, and the echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1, from the INIT ACK chunk on.

### Expected observations

1. On L1, from A, a packet with a COOKIE ECHO chunk after the INIT ACK chunk of Z. This confirms the stimulus.
2. The COOKIE ECHO chunk is the first chunk of its packet, and the Verification Tag of the packet is the Initiate Tag of the INIT ACK chunk (RFC9260-PAR-27, SCOOK-13, ASSOC-15, STATE-6, INITACK-13).
3. The COOKIE ECHO chunk has the Chunk Type 10 and the Chunk Flags 0, and its value is the value of the State Cookie parameter of the INIT ACK chunk, octet for octet, with the Length 4 plus that size (RFC9260-COOKIE-5, COOKIE-6, COOKIE-8, COOKIE-10).
4. No DATA chunk of A comes before the COOKIE ECHO chunk (RFC9260-COOKIE-3).
5. On L1, from Z, a COOKIE ACK chunk with the Chunk Type 11, the Chunk Flags 0 and the Length 4 (RFC9260-COOKIE-14, COOKIE-17, COOKIE-18, ASSOC-18, SCOOK-27, STATE-5).
6. The COOKIE ACK chunk is the first chunk of its packet, and no DATA or SACK chunk of Z comes before it (RFC9260-COOKIE-15, SCOOK-30).

## The first DATA chunk of the association

Checks: **RFC9260-ASSOC-1**, **ASSOC-32**, **XMIT-1** (must), **ASSOC-17** (must not); covers **RFC9260-ASSOC-4** (description), **ASSOC-33** (should), **XMIT-3** (must).

### Requirement

RFC 9260 §5.1 and §6: data travels only in an established association: no DATA chunk precedes the initialization, and until the COOKIE ACK chunk arrives, endpoint A sends no packet other than the COOKIE ECHO chunk, with DATA chunks bundled in it at most. After the first DATA chunk of the association, endpoint Z answers at once with a SACK chunk.

### Scenario constants

- The mockup, with no change: 5 messages. No echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1, from the INIT chunk to the first SACK chunk.

### Expected observations

1. On L1, from A, the DATA chunk of the first message. This confirms the stimulus.
2. Before the COOKIE ACK chunk of Z, A sends no packet other than the INIT and the COOKIE ECHO packets, and no DATA chunk outside the COOKIE ECHO packet (RFC9260-ASSOC-1, ASSOC-17, XMIT-1).
3. The next packet of Z after the first DATA chunk of A holds a SACK chunk whose Cumulative TSN Ack is the TSN of that DATA chunk (RFC9260-ASSOC-32).

## The tags and the Initial TSNs of two associations

Checks: **RFC9260-TAG-3** (must not), **TAG-4** (must), **INIT-38**, **INITACK-42** (should); covers **RFC9260-TAG-2** (description).

### Requirement

RFC 9260 §3.3.2, §3.3.3 and §5.3.1: an endpoint uses a new Verification Tag each time it sets up an association to the same peer again, and the tag does not change during the life of the association. The Initial TSN of an INIT or INIT ACK chunk is set to a random value.

### Scenario constants

- The mockup, but A has two users, each with an association to port 6666 of Z, from two ports of A: the first opens its association at 1 second, the second at 3 seconds, and each sends 2 messages and shuts its association down. No echo.

### Size or value arithmetic

- Two random 32-bit values are the same with a probability of 2^-32. Two equal values therefore show a value that is not random.

### Procedure

1. Build the mockup, and configure the users.
2. Start the two associations at A.
3. Observe the packets of A and of Z on L1.

### Expected observations

1. On L1, from A, two INIT chunks, and from Z, two INIT ACK chunks. This confirms the stimulus.
2. The Initiate Tags of the two INIT chunks differ, and the Initiate Tags of the two INIT ACK chunks differ (RFC9260-TAG-4).
3. Within each association, every packet of A has the same Verification Tag, and so has every packet of Z after the INIT ACK chunk (RFC9260-TAG-3).
4. The Initial TSNs of the two INIT chunks differ, and the Initial TSNs of the two INIT ACK chunks differ (RFC9260-INIT-38, INITACK-42).

### Notes

- Observations 2 and 4 are two tests: observation 2 is a rule with the keyword MUST, observation 4 one with SHOULD.

## The number of streams

Checks: **RFC9260-ASSOC-35**, **ASSOC-36**, **ASSOC-39**, **SEQ-1** (must), **INITACK-36** (description); covers **RFC9260-INIT-26**, **INIT-31**, **INIT-33**, **INITACK-26**, **INITACK-27**, **INITACK-34**, **ASSOC-38** (description), **ASSOC-37** (may).

### Requirement

RFC 9260 §5.1.1 and §6.5: in its INIT or INIT ACK chunk, each endpoint states the number of outbound streams that it wants and the maximum number of inbound streams that it allows. The endpoints do not negotiate: if the MIS of the peer is smaller than its own OS, an endpoint uses MIS outbound streams, and its valid Stream Identifiers are 0 to min(OS, MIS of the peer) - 1. Every DATA chunk carries a valid Stream Identifier.

### Scenario constants

- The mockup, but the user of A asks for 3 outbound streams and sends 6 messages over all the streams of the association, one stream after the other; the user of Z allows only 2 inbound streams. No echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the INIT and INIT ACK chunks, and the DATA chunks of A, on L1.

### Expected observations

1. On L1, the INIT chunk of A with the Number of Outbound Streams 3, the INIT ACK chunk of Z with the Number of Inbound Streams 2, and DATA chunks of A. This confirms the stimulus.
2. Every DATA chunk of A has the Stream Identifier 0 or 1 (RFC9260-ASSOC-35, ASSOC-36, ASSOC-39, INITACK-36, SEQ-1).
