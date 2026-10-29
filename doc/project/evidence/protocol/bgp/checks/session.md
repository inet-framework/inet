# BGP-4 — English check procedures: the session

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc4271/catalog.md](../../../standard/rfc4271/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The TCP connection

Checks: **RFC4271-OPS-4**, **OPS-5**, **IDLE-3**, **CONN-9**, **ACTV-10**, **CONN-12**, **TCPEV-11** (description), **FSMD-3** (must); covers **RFC4271-OPS-6**, **FSMD-2**, **FSMD-9**, **FSMD-11**, **TCPEV-3**, **TCPEV-9**, **TCPEV-10**, **IDLE-1**, **ADMEV-1**, **ADMEV-6**, **TCPEV-7** (description), **ADMEV-7**, **TCPEV-2**, **TCPEV-6** (should).

### Requirement

RFC 4271 §3, §8.2.1 and §8.2.2: BGP runs over TCP. A speaker listens on TCP port 179, and connects to port 179 of each of its peers: a start in the state Idle makes it open the TCP connection. When the connection is complete, in the state Connect or Active, the speaker sends its OPEN message. When its connection attempt fails, the speaker goes to Active, and accepts the connection that its peer opens.

### Scenario constants

- The mockup, but R2 starts the session over L2 half a second before R3: the first connection attempt of R2 meets no listener at R3 and fails, and R3 then opens its connection before the ConnectRetryTimer of R2 expires.

### Procedure

1. Build the mockup, with the start of R2 before that of R3.
2. Start the speakers.
3. Observe the TCP segments and the BGP messages on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, TCP SYN segments of the speakers, and on L2 a TCP reset from R3 that answers the first SYN segment of R2. This confirms the stimulus.
2. Every TCP connection that carries BGP messages has the port 179 at one end, at a speaker of the session (RFC4271-OPS-4, OPS-5, FSMD-3).
3. Each speaker sends a TCP SYN segment to port 179 of each of its peers: R1 to R2, R2 to R1 and R3, R3 to R2 and R4, and R4 to R3 (RFC4271-FSMD-3, IDLE-3).
4. On every TCP connection that carries BGP messages, the first data of each side is its OPEN message (RFC4271-CONN-9, ACTV-10).
5. On L2, after its failed attempt, R2 accepts the connection that R3 opens, and the session comes up on it: both send their OPEN messages on that connection (RFC4271-CONN-12, TCPEV-11).

## The exchange of OPEN and KEEPALIVE messages

Checks: **RFC4271-OPEN-2**, **OSENT-9**, **OCONF-14**, **ESTAB-1** (description), **UPDH-1** (may); covers **RFC4271-OSENT-1**, **OSENT-11**, **OCONF-1**, **MSGEV-1**, **MSGEV-13**, **MSGEV-14**, **ESTAB-15**, **FSMD-7**, **CONN-14**, **ACTV-14** (description).

### Requirement

RFC 4271 §4.2, §8.2.2 and §9: a speaker in OpenSent that receives an acceptable OPEN message answers it with a KEEPALIVE message and goes to OpenConfirm. In OpenConfirm, the KEEPALIVE message of the peer takes the session to Established. Only in Established do the speakers exchange UPDATE messages.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the BGP messages on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On every TCP connection that carries UPDATE messages, the OPEN messages of both sides. This confirms the stimulus.
2. On every such connection, each speaker sends a KEEPALIVE message after the OPEN message of its peer and before its first UPDATE message (RFC4271-OPEN-2, OSENT-9).
3. On every such connection, no speaker sends an UPDATE message before its peer has sent its KEEPALIVE message (RFC4271-OCONF-14, ESTAB-1, UPDH-1).

## A connection collision

Checks: **RFC4271-COLL-1**, **COLL-4**, **FSMD-1** (must), **COLL-3**, **COLL-8**, **COLL-9**, **FSMD-12**, **COLL-12** (description); covers **RFC4271-COLL-2**, **COLL-6**, **COLL-7**, **COLL-11**, **FSMD-13**, **OCONF-11**, **OSENT-13**, **OSENT-15**, **OCONF-13**, **MSGEV-7**, **MSGEV-10** (description), **FSMD-14**, **MSGEV-9** (should), **MSGEV-8** (may).

### Requirement

RFC 4271 §6.8 and §8.2.1.2: two speakers that open a connection to each other at the same time create a collision. On the receipt of an OPEN message, a speaker examines its connections in OpenConfirm; of the two connections it keeps the one that the speaker with the higher BGP Identifier opened, and closes the other with a NOTIFICATION message with the Error Code Cease. Each peer has one Finite State Machine, so only one connection of the pair stays.

### Scenario constants

- The mockup, but R2 and R3 start the external session over L2 at the same time, so that each opens a TCP connection to the other before the other connection is complete.

### Procedure

1. Build the mockup, with the same start time for R2 and R3.
2. Start the speakers.
3. Observe the TCP segments and the BGP messages on L2, until 30 seconds.

### Expected observations

1. On L2, two TCP connections between R2 and R3, one opened by each, and an OPEN message on each. This confirms the stimulus.
2. After the OPEN messages, only one of the two connections carries KEEPALIVE and UPDATE messages, and the other closes (RFC4271-COLL-1, COLL-4, FSMD-1, FSMD-12).
3. The connection that stays is the one that the speaker with the higher BGP Identifier, from the OPEN messages, opened (RFC4271-COLL-3, COLL-8, COLL-9).
4. Before the other connection closes, the speaker that closes it sends on it a NOTIFICATION message with the Error Code 6, Cease (RFC4271-COLL-12).
