# SCTP — English check procedures: a multi-homed association

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc9260/catalog.md](../../../standard/rfc9260/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

The checks of this file make both endpoints multi-homed: A uses 10.0.1.1 and 10.0.2.1, and Z uses 10.0.1.2 and 10.0.2.2. The user of A gives 10.0.1.2 as the address of Z.

## The addresses of a multi-homed endpoint

Checks: **RFC9260-INIT-47**, **ADDR-8** (description), **ADDR-5** (must), **ADDR-6**, **MH-2**, **MH-3** (should); covers **RFC9260-INITACK-5**, **MH-1**, **MH-4**, **MH-11**, **MH-12** (description), **ADDR-7** (must), **ADDR-10**, **MH-6** (may), **MH-5** (should not).

### Requirement

RFC 9260 §3.3.2.1, §5.1.2 and §6.4: an INIT or INIT ACK chunk lists the addresses of its sender in IP Address parameters, and its receiver records the transport addresses from the chunk and uses only them as destinations. The endpoint selects one of them as its primary path, and by default sends to the primary path. An endpoint sends a reply to a control chunk to the address from which the control chunk came.

### Scenario constants

- The multi-homed mockup: 5 messages, and the echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1 and L2.

### Expected observations

1. On L1, the INIT chunk of A with the IPv4 Address parameters 10.0.1.1 and 10.0.2.1, and the INIT ACK chunk of Z with 10.0.1.2 and 10.0.2.2. This confirms the stimulus.
2. Every packet of A goes to 10.0.1.2 or 10.0.2.2, and every packet of Z goes to 10.0.1.1 or 10.0.2.1 (RFC9260-INIT-47, ADDR-5, ADDR-6).
3. Every DATA chunk of A goes to 10.0.1.2, the primary path that the user of A gave (RFC9260-ADDR-8, MH-2).
4. Every HEARTBEAT ACK chunk goes to the source address of the HEARTBEAT chunk that it answers (RFC9260-MH-3).

## Path verification

Checks: **RFC9260-TAG-8**, **HB-3**, **HB-4**, **HB-6**, **HB-8**, **HB-13**, **HB-14**, **HB-15**, **HB-17**, **HB-19** (description), **TAG-17** (must not), **HB-11**, **HB-12**, **HB-18** (must); covers **RFC9260-TAG-5**, **TAG-6**, **TAG-7**, **TAG-9**, **TAG-10**, **HB-2**, **HB-5**, **HB-7**, **HB-10**, **HB-16** (description), **TAG-11**, **TAG-18**, **TAG-19**, **TAG-20**, **TAG-22** (may), **HB-1**, **HB-9** (should).

### Requirement

RFC 9260 §3.3.5, §3.3.6 and §5.4: the addresses that the user of A gave are CONFIRMED for A; for Z, the only CONFIRMED address is the one to which it sent the INIT ACK chunk. Each endpoint probes every other address of its peer with HEARTBEAT chunks, whose Heartbeat Info parameter (Type 1) holds a random nonce of at least 64 bits, and sends no other chunk to that address until a HEARTBEAT ACK chunk returns the nonce. An endpoint answers a HEARTBEAT chunk with a HEARTBEAT ACK chunk that holds the Heartbeat Info parameter of the HEARTBEAT chunk, and sends it to the source address of the HEARTBEAT chunk. Both chunks have the Chunk Flags 0, and a Length of 4 plus the parameter.

### Scenario constants

- The multi-homed mockup: 5 messages, and the echo.

### Size or value arithmetic

- A Heartbeat Info parameter with a nonce of 64 bits has a Length of at least 12: 4 octets of header and 8 of nonce.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1 and L2.

### Expected observations

1. A HEARTBEAT chunk from A to 10.0.2.2, and one from Z to 10.0.2.1. This confirms the stimulus.
2. Each HEARTBEAT chunk has the Chunk Type 4, the Chunk Flags 0, and one Heartbeat Info parameter of Type 1 and a Length of at least 12; the chunk Length is 4 plus that parameter (RFC9260-HB-3, HB-4, HB-6, HB-8, HB-11, TAG-8).
3. Each HEARTBEAT chunk gets a HEARTBEAT ACK chunk, to the source address of the HEARTBEAT chunk (RFC9260-HB-12, HB-13).
4. Each HEARTBEAT ACK chunk has the Chunk Type 5, the Chunk Flags 0, and a Heartbeat Info parameter of Type 1 equal to that of the HEARTBEAT chunk, octet for octet (RFC9260-HB-14, HB-15, HB-17, HB-18, HB-19).
5. Before the HEARTBEAT ACK chunk that confirms 10.0.2.2, A sends no chunk other than a HEARTBEAT chunk to 10.0.2.2; and before the one that confirms 10.0.2.1, Z sends no chunk other than HEARTBEAT and HEARTBEAT ACK chunks to 10.0.2.1 (RFC9260-TAG-17).
