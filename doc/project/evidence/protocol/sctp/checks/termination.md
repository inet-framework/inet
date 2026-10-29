# SCTP — English check procedures: the termination of an association

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc9260/catalog.md](../../../standard/rfc9260/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## A graceful shutdown

Checks: **RFC9260-SHUT-1**, **SHUT-10**, **SHUT-14**, **SHUTP-24**, **SHUTP-28**, **ASSOC-34** (must), **SHUT-2**, **SHUT-3**, **SHUT-4**, **SHUT-6**, **SHUT-12**, **SHUT-13**, **SHUT-16**, **SHUT-18**, **SHUT-19**, **SHUTP-4**, **STATE-9**, **STATE-11**, **STATE-13**, **SACK-11** (description), **SHUTP-31** (should); covers **RFC9260-SHUT-5**, **SHUT-7**, **SHUT-11**, **SHUT-15**, **SHUT-17**, **SHUT-21**, **SHUTP-1**, **SHUTP-2**, **SHUTP-12**, **SHUTP-14**, **STATE-8**, **STATE-10**, **STATE-14**, **TERM-3**, **TERM-4** (description), **SHUTP-30** (should).

### Requirement

RFC 9260 §3.3.8, §3.3.9, §3.3.13, §4 and §9.2: when the user of endpoint A shuts the association down and all its DATA chunks are acknowledged, A sends a SHUTDOWN chunk — Chunk Type 7, Chunk Flags 0, Length 8 — whose Cumulative TSN Ack is the last TSN that A received in sequence; with no DATA chunk from Z, that is the Initial TSN of Z minus 1. Endpoint Z, with no outstanding data, answers with a SHUTDOWN ACK chunk — Chunk Type 8, Chunk Flags 0, Length 4. A answers with a SHUTDOWN COMPLETE chunk — Chunk Type 14, Length 4, the reserved bits and the T bit 0 — with the Verification Tag of Z, and the association ends.

### Scenario constants

- The mockup, with no change: 5 messages. No echo, so that Z sends no DATA chunk.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1, until the association ends.

### Expected observations

1. On L1, from A, a SHUTDOWN chunk after the SACK chunk of Z that acknowledges the fifth DATA chunk. This confirms the stimulus, and shows that A sends the SHUTDOWN chunk only when all its DATA chunks are acknowledged (RFC9260-SHUTP-4, SHUTP-31, STATE-9).
2. The SHUTDOWN chunk has the Chunk Type 7, the Chunk Flags 0 and the Length 8, and its Cumulative TSN Ack is the Initial TSN of the INIT ACK chunk minus 1 (RFC9260-SHUT-1, SHUT-2, SHUT-3, SHUT-4, SHUT-6, ASSOC-34, SACK-11).
3. Z answers with a SHUTDOWN ACK chunk with the Chunk Type 8, the Chunk Flags 0 and the Length 4 (RFC9260-SHUTP-24, SHUT-10, SHUT-12, SHUT-13, STATE-13).
4. A answers with a SHUTDOWN COMPLETE chunk with the Chunk Type 14, the Length 4 and the Chunk Flags 0 (the T bit 0), in a packet with the Verification Tag of Z (RFC9260-SHUTP-28, SHUT-14, SHUT-16, SHUT-18, SHUT-19, STATE-11).
5. After the SHUTDOWN COMPLETE chunk, A and Z send no packet of the association.

## A shutdown with outstanding data

Checks: **RFC9260-SHUTP-17**, **SHUTP-19**, **STATE-22**, **STATE-24** (must); covers **RFC9260-SHUTP-13**, **TERM-5**, **STATE-12**, **STATE-15** (description), **SHUTP-16** (must), **SHUTP-18**, **STATE-23**, **STATE-25** (must not), **ACK-18** (may).

### Requirement

RFC 9260 §4 and §9.2: an endpoint that gets a SHUTDOWN chunk while it has outstanding DATA chunks continues the normal data transmission until all of them are acknowledged, and only then sends its SHUTDOWN ACK chunk. In the SHUTDOWN-SENT state, the sender of the SHUTDOWN chunk acknowledges the DATA chunks that it receives without delay, and responds to each packet with DATA chunks with a SHUTDOWN chunk.

### Scenario constants

- The mockup, with no change: 5 messages, and the echo. The user of A shuts the association down right after its fifth message, so the SHUTDOWN chunk of A reaches Z while the echo of the fifth message is not yet acknowledged.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1, from the SHUTDOWN chunk of A on.

### Expected observations

1. On L1, from Z, a DATA chunk after the SHUTDOWN chunk of A. This confirms the stimulus.
2. Z sends its SHUTDOWN ACK chunk only after a SACK chunk of A acknowledges all DATA chunks of Z (RFC9260-SHUTP-17, STATE-24).
3. The next packet of A after a packet of Z with DATA chunks holds a SACK chunk for them (RFC9260-STATE-22).
4. That packet of A also holds a SHUTDOWN chunk (RFC9260-SHUTP-19).

## An abort by the user

Checks: **RFC9260-TERM-6**, **TERM-7** (must), **TERM-8**, **TERM-10**, **ABORT-3**, **ABORT-7** (must not), **TERM-9** (should), **ABORT-8**, **ABORT-10**, **ABORT-11**, **ABORT-15**, **STATE-2**, **ERR-51** (description); covers **RFC9260-ABORT-1**, **ABORT-9**, **ABORT-14**, **ABORT-16**, **TERM-2**, **STATE-1** (description), **ABORT-2**, **ERR-49** (may), **TERM-1** (should), **TERM-12** (must).

### Requirement

RFC 9260 §3.3.7, §3.3.10.12, §4 and §9.1: when its user aborts the association, an endpoint sends an ABORT chunk — Chunk Type 6, the reserved bits 0, the T bit 0 because the Verification Tag is the one of the peer, a Length of 4 plus the error causes — with no DATA chunk in its packet. An abort that the user asks for carries a User-Initiated Abort error cause (Cause Code 12). No endpoint answers a packet with an ABORT chunk.

### Scenario constants

- The mockup, but the user of A sends a message each 0.1 second from 1 second on, and aborts the association at 1.55 seconds. No echo.

### Procedure

1. Build the mockup, and configure the users.
2. Start the association at A.
3. Observe the packets of A and of Z on L1, until 3 seconds.

### Expected observations

1. On L1, from A, a packet with an ABORT chunk after 1.55 seconds. This confirms the stimulus.
2. The packet has the Verification Tag of Z, and holds no DATA chunk (RFC9260-TERM-6, TERM-7, TERM-8, ABORT-3, STATE-2).
3. The ABORT chunk has the Chunk Type 6, the Chunk Flags 0 (the T bit 0), and a Length of 4 plus its error causes (RFC9260-ABORT-8, ABORT-10, ABORT-11, ABORT-15).
4. After the ABORT chunk, Z sends no packet of the association (RFC9260-TERM-10, ABORT-7).
5. The ABORT chunk holds an error cause with the Cause Code 12 (RFC9260-TERM-9, ERR-51).

### Notes

- Observation 5 is a test of its own: TERM-9 has the keyword SHOULD, and the other observations have MUST.
