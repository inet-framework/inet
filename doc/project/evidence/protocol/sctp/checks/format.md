# SCTP — English check procedures: the packet format

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc9260/catalog.md](../../../standard/rfc9260/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The common header and the chunk layout

Checks: **RFC9260-PKT-3**, **PKT-12**, **CHK-19**, **CHK-20**, **PAR-11** (must), **PKT-6**, **PKT-9**, **CHK-21**, **PAR-13** (must not), **CHK-11**, **CHK-14**, **CHK-15**, **PAR-7**, **PAR-8**, **PAR-9**, **PAR-12** (description); covers **RFC9260-PKT-4**, **PKT-5**, **PKT-7**, **PKT-8**, **PKT-10**, **PKT-11**, **CHK-1**, **CHK-2**, **CHK-3**, **CHK-10**, **CHK-13**, **CHK-16**, **CHK-18**, **PAR-1**, **PAR-2**, **PAR-3**, **PAR-6**, **PAR-10** (description), **PAR-22** (must).

### Requirement

RFC 9260 §3, §3.1, §3.2 and §3.2.1: an SCTP packet is a common header of 12 octets — Source Port Number, Destination Port Number, Verification Tag, Checksum — and a sequence of chunks, all integer fields in network byte order. No port is 0. The Verification Tag is the Initiate Tag of the receiver. Each chunk is a Chunk Type, Chunk Flags, a Chunk Length and a value; the Chunk Length counts the header and the value, not the padding, and is 4 for an empty value. Each chunk is padded with zero octets to a multiple of 4, with no more than 3 octets of padding. A parameter follows the same rules with its Parameter Type and Parameter Length. A chunk type without flags has the Chunk Flags 0.

### Scenario constants

- The mockup, with no change: 5 messages, and the echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the SCTP packets of A and of Z on L1, until the association ends.

### Expected observations

1. On L1, packets of the association in both directions: INIT, INIT ACK, COOKIE ECHO, COOKIE ACK, DATA, SACK, SHUTDOWN, SHUTDOWN ACK and SHUTDOWN COMPLETE chunks. This confirms the stimulus.
2. In every packet, the Source Port Number and the Destination Port Number are not 0, and they are the ports of the association: the port of A and 6666 (RFC9260-PKT-6, PKT-9).
3. In every packet without an INIT chunk, the Verification Tag is the Initiate Tag that the receiver of the packet sent in its INIT or INIT ACK chunk (RFC9260-PKT-12).
4. In every packet, the chunks fill the packet exactly: each Chunk Length, read in network byte order, is at least 4, and the next chunk starts at the next multiple of 4 octets (RFC9260-PKT-3, CHK-14, CHK-19).
5. In every packet, the padding after a chunk is 0, 1, 2 or 3 octets, all of them zero; a COOKIE ACK, a SHUTDOWN ACK and a SHUTDOWN COMPLETE chunk have the Chunk Length 4 (RFC9260-CHK-15, CHK-20, CHK-21).
6. In every INIT and INIT ACK chunk, the parameters fill the chunk in the same way: each Parameter Length is at least 4, and each parameter is padded with zero octets to a multiple of 4, with no more than 3 octets (RFC9260-PAR-7, PAR-8, PAR-9, PAR-11, PAR-12, PAR-13).
7. In every INIT, INIT ACK, SACK, COOKIE ECHO, COOKIE ACK, HEARTBEAT, HEARTBEAT ACK, SHUTDOWN and SHUTDOWN ACK chunk, the Chunk Flags are 0 (RFC9260-CHK-11).

## The CRC32c checksum

Checks: **RFC9260-CRC-1**, **CRC-2**, **CRC-3**, **CRC-4** (must), **PKT-17** (description); covers **RFC9260-PKT-16** (description).

### Requirement

RFC 9260 §6.8 and Appendix A: the sender of every SCTP packet sets the Checksum field to 0, calculates the CRC32c of the whole packet — the common header and all chunks — and puts the result into the Checksum field. The CRC32c uses the reflected polynomial 0x82F63B78, an initial value of all ones, and a final complement. The sample code of Appendix A swaps the four octets of the computed value before it places the value in network byte order, so the first octet of the field is the low-order octet of the computed value.

### Scenario constants

- The mockup, with no change: 5 messages, and the echo.

### Size or value arithmetic

- For a computed value `0xbc02b81e`, the field holds the octets `1e b8 02 bc`, in this order.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the SCTP packets of A and of Z on L1, and calculate the CRC32c of each one with the Checksum field set to 0.

### Expected observations

1. On L1, packets of the association in both directions. This confirms the stimulus.
2. In every packet of A and of Z, the four octets of the Checksum field are the octets of the calculated CRC32c, low-order octet first (RFC9260-CRC-1, CRC-2, CRC-3, CRC-4, PKT-17).

## The DATA chunk

Checks: **RFC9260-DATA-1**, **DATA-13**, **DATA-25**, **DATA-27**, **DATA-28** (must), **DATA-2**, **DATA-14**, **DATA-19**, **DATA-23** (description), **DATA-26** (must not), **DATA-34** (should); covers **RFC9260-DATA-3**, **DATA-11**, **DATA-12**, **DATA-15**, **DATA-20**, **DATA-22**, **DATA-24** (description), **ACK-43** (should not).

### Requirement

RFC 9260 §3.3.1: a DATA chunk has the Chunk Type 0 and the flags Res (4 bits, set to 0), I, U, B and E. Its Length is 16 plus the length of the user data, which is greater than 0, and the padding to a multiple of 4 is not in the Length. The chunk of an unfragmented message has B and E set. The TSN, the Stream Identifier, the Stream Sequence Number and the Payload Protocol Identifier follow; the identifier 0 means that the user gave none. The TSNs of the DATA chunks of a sender are strictly sequential.

### Scenario constants

- The mockup, but the user of A sends 5 messages of 101 octets each, so that each DATA chunk needs 3 octets of padding. No echo.

### Size or value arithmetic

- Each DATA chunk has the Length 16 + 101 = 117, and takes 120 octets in the packet.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the SCTP packets of A on L1.

### Expected observations

1. On L1, from A, five DATA chunks with 101 octets of user data each. This confirms the stimulus.
2. In each DATA chunk, the Chunk Type is 0, the four Res bits are 0, and the B and E bits are 1 (RFC9260-DATA-1, DATA-2, DATA-28).
3. Each DATA chunk has the Length 117, followed by 3 padding octets of 0 (RFC9260-DATA-13, DATA-25, DATA-26, DATA-27).
4. The Payload Protocol Identifier of each DATA chunk is 0 (RFC9260-DATA-19, DATA-23).
5. The TSNs of the five DATA chunks are consecutive, in the order of transmission (RFC9260-DATA-14, DATA-34).
