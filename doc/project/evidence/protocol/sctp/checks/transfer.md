# SCTP — English check procedures: the transfer of user data

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc9260/catalog.md](../../../standard/rfc9260/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The acknowledgement of DATA chunks

Checks: **RFC9260-ACK-1**, **ACK-17**, **ACK-20**, **SACK-3** (must), **ACK-8**, **ACK-35** (should), **ACK-11** (must not), **SACK-2**, **SACK-8**, **SACK-10**, **SACK-15**, **SACK-17**, **XMIT-10** (description); covers **RFC9260-SACK-1**, **SACK-4**, **SACK-9**, **SACK-12**, **SACK-13**, **SACK-14**, **SACK-16**, **ACK-19**, **ACK-31**, **ACK-32**, **ACK-33**, **SACKP-1** (description), **ASSOC-33** (should).

### Requirement

RFC 9260 §3.3.4, §6.2: the data receiver acknowledges each valid DATA chunk in a SACK chunk. The SACK chunk has the Chunk Type 3 and the Chunk Flags 0; its Cumulative TSN Ack is the largest TSN up to which all TSNs arrived, its a_rwnd is the current receive buffer space, and its Number of Gap Ack Blocks and Number of Duplicate TSNs give the blocks and the duplicates that follow. The receiver acknowledges at least every second packet with DATA chunks, and sends no more than one SACK chunk for each incoming packet, other than to update its window.

### Scenario constants

- The mockup, with no change: 5 messages. No echo, so that Z sends only SACK chunks.

### Size or value arithmetic

- With no gap and no duplicate, a SACK chunk has the Length 16.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the DATA chunks of A and the SACK chunks of Z on L1.

### Expected observations

1. On L1, five DATA chunks from A, and SACK chunks from Z. This confirms the stimulus.
2. Each SACK chunk has the Chunk Type 3, the Chunk Flags 0, the Length 16 plus 4 octets for each Gap Ack Block and each duplicate TSN, and the Numbers of Gap Ack Blocks and of Duplicate TSNs 0 (RFC9260-SACK-2, SACK-3, SACK-8, SACK-15, SACK-17, ACK-17, XMIT-10).
3. The Cumulative TSN Ack of each SACK chunk is the TSN of the last DATA chunk of A that Z received before it (RFC9260-ACK-20, SACK-10).
4. Each DATA chunk of A is acknowledged: the last SACK chunk has the TSN of the fifth DATA chunk (RFC9260-ACK-1).
5. Z sends a SACK chunk after no more than two packets of A with DATA chunks, and no more SACK chunks than packets of A with DATA chunks (RFC9260-ACK-8, ACK-11).
6. The a_rwnd of each SACK chunk is not larger than the a_rwnd of the INIT ACK chunk of Z (RFC9260-ACK-35).

## Ordered delivery in one stream

Checks: **RFC9260-SEQ-10**, **SEQ-7** (must), **DATA-16**, **DATA-17** (description); covers **RFC9260-SEQ-11** (must), **ASSOC-4** (description).

### Requirement

RFC 9260 §3.3.1, §6.5 and §6.6: the Stream Sequence Number of each outgoing stream starts at 0 and increases by 1 for each ordered user message. Within a stream, the receiver delivers the ordered messages to its user in the order of their Stream Sequence Numbers, and holds a message that arrives out of order.

### Scenario constants

- The mockup, with no change: 5 messages on stream 0, and the echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the DATA chunks of A and of Z on L1.

### Expected observations

1. On L1, five DATA chunks of A. This confirms the stimulus.
2. The DATA chunks of A have the Stream Identifier 0 and the Stream Sequence Numbers 0, 1, 2, 3 and 4, in this order (RFC9260-SEQ-7, DATA-16, DATA-17).
3. Z echoes five messages: its user received each message of A once (RFC9260-SEQ-10).

### Notes

- With no loss on the link, the messages arrive in the order of their Stream Sequence Numbers, so observation 3 cannot see a reorder. A message that arrives out of order needs a lost or delayed DATA chunk: level 3.

## Unordered delivery

Checks: **RFC9260-DATA-5**, **SEQ-12** (description), **DATA-8**, **FRAG-17** (must); covers **RFC9260-SEQ-13**, **SEQ-15**, **SEQ-17** (description), **SEQ-16**, **DATA-6**, **DATA-7** (must), **SEQ-9** (must not), **SEQ-14** (may).

### Requirement

RFC 9260 §3.3.1, §6.6 and §6.9: the sender of an unordered user message sets the U flag to 1 in its DATA chunk, and in every fragment of the message when it is fragmented. The receiver ignores the Stream Sequence Number of such a chunk and delivers the message at once after reassembly.

### Scenario constants

- The mockup, but the user of A sends 2 messages of 3000 octets, unordered; each travels in fragments. The echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the DATA chunks of A and of Z on L1.

### Expected observations

1. On L1, the DATA chunks of A with the fragments of the two unordered messages. This confirms the stimulus.
2. Every DATA chunk of A has the U flag 1, in every fragment of both messages (RFC9260-DATA-5, DATA-8, FRAG-17, SEQ-12).
3. Z echoes the two messages: its DATA chunks carry two series of fragments of 3000 octets each (RFC9260-SEQ-13).

## Several streams

Checks: **RFC9260-SEQ-6** (must); covers **RFC9260-ASSOC-39** (must).

### Requirement

RFC 9260 §6.5: the Stream Sequence Number of each stream is its own: each one starts at 0 when the association is established, and increases by 1 for each ordered message of that stream.

### Scenario constants

- The mockup, but the users of A and of Z ask for 3 outbound streams and allow 3 inbound streams, and the user of A sends 6 messages over the 3 streams, one stream after the other. The echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the DATA chunks of A on L1.

### Expected observations

1. On L1, DATA chunks of A on the streams 0, 1 and 2. This confirms the stimulus.
2. In each stream, the Stream Sequence Numbers of the DATA chunks of A are 0 and then 1 (RFC9260-SEQ-6).

### Notes

- The wrap after 65535 (RFC9260-SEQ-8) needs 65536 messages in one stream; it is in the closing list of [`checks.md`](../checks.md#statements-this-pass-wrote-no-check-for).

## Fragmentation and reassembly

Checks: **RFC9260-FRAG-3**, **FRAG-11**, **FRAG-13**, **FRAG-15**, **FRAG-18**, **FRAG-19**, **DATA-18**, **DATA-21**, **DATA-33**, **XMIT-11** (must), **FRAG-16**, **FRAG-20**, **DATA-9**, **DATA-10**, **DATA-29**, **DATA-30**, **DATA-31** (description), **XMIT-12** (should); covers **RFC9260-FRAG-1**, **XMIT-17** (may), **FRAG-2**, **FRAG-12**, **XMIT-18** (must), **FRAG-9**, **DATA-32**, **XMIT-13** (description), **FRAG-14** (should).

### Requirement

RFC 9260 §3.3.1, §6.1 and §6.9: a sender fragments a user message that does not fit the PMTU into DATA chunks; it counts the SCTP common header and the DATA chunk headers when it chooses where to fragment. The fragments have consecutive TSNs, the same Stream Identifier, Stream Sequence Number and Payload Protocol Identifier, and the B/E bits 10 in the first, 00 in the middle ones and 01 in the last. The receiver recognizes the fragments by the B/E bits, reassembles the message and then delivers it.

### Scenario constants

- The mockup, but the user of A sends 2 messages of 3000 octets. The echo. The PMTU is 1500, so a packet holds at most 1500 - 20 - 12 = 1468 octets of chunks, and one DATA chunk at most 1468 - 16 = 1452 octets of user data.

### Size or value arithmetic

- A message of 3000 octets takes at least 3 DATA chunks: 1452 + 1452 + 96.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the DATA chunks of A and of Z on L1.

### Expected observations

1. On L1, from A, the first message in 3 or more DATA chunks. This confirms the stimulus.
2. Every packet of A is at most 1500 octets, with the IP header (RFC9260-FRAG-3, FRAG-11, XMIT-11, XMIT-12).
3. The DATA chunks of a message have consecutive TSNs, one Stream Identifier, one Stream Sequence Number and one Payload Protocol Identifier, and their user data adds up to 3000 octets (RFC9260-FRAG-13, FRAG-15, FRAG-16, DATA-18, DATA-21, DATA-33).
4. The first DATA chunk of a message has the B/E bits 10, the last one 01, and every other one 00 (RFC9260-FRAG-18, DATA-9, DATA-10, DATA-29, DATA-30, DATA-31).
5. Z echoes two messages of 3000 octets: each echo is again a series of fragments whose user data adds up to 3000 octets (RFC9260-FRAG-19, FRAG-20).

## Bundling

Checks: **RFC9260-BUND-1**, **BUND-3**, **BUND-4**, **XMIT-16** (must), **BUND-6**, **BUND-10**, **PKT-1** (must not), **XMIT-44** (should); covers **RFC9260-PKT-2**, **XMIT-14**, **XMIT-41**, **XMIT-42** (may), **BUND-2** (should), **BUND-5**, **XMIT-15**, **XMIT-43** (description).

### Requirement

RFC 9260 §3, §6.1 and §6.10: a sender can bundle several chunks into one packet, which is not larger than the PMTU. Control chunks come before the DATA chunks, the DATA chunks are in increasing TSN order, and no chunk is partial. INIT, INIT ACK and SHUTDOWN COMPLETE chunks are never bundled. Before a sender sends a DATA chunk, it bundles a SACK chunk for DATA that it received and has not acknowledged.

### Scenario constants

- The mockup, with no change: 5 messages, and the echo, so that Z has DATA chunks to send and DATA chunks to acknowledge.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1.

### Expected observations

1. On L1, from Z, a packet with a SACK chunk and a DATA chunk. This confirms the stimulus.
2. In every packet with control chunks and DATA chunks, all control chunks come before the first DATA chunk (RFC9260-BUND-3, XMIT-16, XMIT-44).
3. In every packet with several DATA chunks, their TSNs increase (RFC9260-BUND-4).
4. Every packet is at most 1500 octets, with the IP header, and its chunks fill it exactly (RFC9260-BUND-1, BUND-6).
5. Every INIT, INIT ACK and SHUTDOWN COMPLETE chunk is the only chunk of its packet (RFC9260-BUND-10, PKT-1).
