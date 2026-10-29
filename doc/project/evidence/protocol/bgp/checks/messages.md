# BGP-4 — English check procedures: the messages

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc4271/catalog.md](../../../standard/rfc4271/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The message header

Checks: **RFC4271-HDR-2**, **HDR-6**, **HDR-8**, **HDR-11** (must), **HDR-7**, **HDR-12**, **HDR-13**, **HDR-14**, **HDR-16**, **KA-6** (description); covers **RFC4271-HDR-1**, **HDR-3**, **HDR-4**, **HDR-5**, **HDR-10**, **OPS-4** (description), **HDR-9** (may).

### Requirement

RFC 4271 §4.1 and §4.4: every BGP message starts with a header of 19 octets. The Marker is 16 octets of all ones, the Length of 2 octets gives the length of the whole message, between 19 and 4096 octets and no larger than the content needs, and the Type of 1 octet is 1 for OPEN, 2 for UPDATE, 3 for NOTIFICATION and 4 for KEEPALIVE. A KEEPALIVE message is the header alone.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the BGP messages of both speakers on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, OPEN, KEEPALIVE and UPDATE messages from both speakers of each session. This confirms the stimulus.
2. The Marker of every message is 16 octets of all ones (RFC4271-HDR-6).
3. The Length of every message is the number of its octets, header included, and is between 19 and 4096 (RFC4271-HDR-2, HDR-7, HDR-8).
4. Every message ends where its content ends: an OPEN message after its Optional Parameters, an UPDATE message after its last whole prefix, and a KEEPALIVE message after its header of 19 octets (RFC4271-HDR-11, KA-6).
5. The Type of every message is 1, 2 or 4, and the fields after the header are those of that type (RFC4271-HDR-12, HDR-13, HDR-14, HDR-16).

## The OPEN message

Checks: **RFC4271-OPEN-1**, **OPEN-3**, **OPEN-4**, **OPEN-5**, **OPEN-10**, **OPEN-11**, **OPEN-12**, **OPEN-13**, **OPEN-14**, **OPEN-19** (description), **OPEN-7** (must); covers **RFC4271-OPEN-15**, **OPEN-16**, **OPEN-17**, **OPEN-18**, **OPS-6** (description).

### Requirement

RFC 4271 §4.2: the first message of each side of a new connection is an OPEN message. It holds the Version 4, the AS number of the sender, the Hold Time that the sender proposes, 0 or at least 3 seconds, the BGP Identifier of the sender, and the Optional Parameters with their total length. The BGP Identifier is an IP address of the sender, set at startup, and the same for every local interface and every BGP peer.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the TCP connections and the BGP messages on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, an OPEN message from each speaker of each session. This confirms the stimulus.
2. On every TCP connection that carries BGP messages, the first message of each side is an OPEN message (RFC4271-OPEN-1).
3. Every OPEN message has the Version 4 (RFC4271-OPEN-3).
4. The My Autonomous System field of every OPEN message is the AS number of its sender: 65001 for R1 and R2, 65002 for R3, and 65003 for R4 (RFC4271-OPEN-4).
5. The Hold Time of every OPEN message is 180, the configured Hold Time of its sender (RFC4271-OPEN-5, OPEN-7).
6. The BGP Identifier of every OPEN message is an IPv4 address of an interface of its sender (RFC4271-OPEN-10, OPEN-11).
7. Each speaker sends the same BGP Identifier in every OPEN message, on all its sessions: R2 on L1 and L2, and R3 on L2 and L3 (RFC4271-OPEN-12).
8. The Optional Parameters Length of every OPEN message is the length of its Optional Parameters, which are whole parameters, and the message is 29 octets plus that length (RFC4271-OPEN-13, OPEN-14, OPEN-19).

## The UPDATE message

Checks: **RFC4271-UPD-5**, **UPD-7**, **UPD-8**, **UPD-12**, **UPD-14**, **UPD-17**, **UPD-27**, **UPD-28**, **UPD-59**, **UPD-60**, **UPD-61**, **UPD-62** (description), **UPD-20**, **UPD-22**, **UPD-24** (must), **UPD-70** (should not); covers **RFC4271-UPD-1**, **UPD-2**, **UPD-4**, **UPD-6**, **UPD-9**, **UPD-10**, **UPD-13**, **UPD-15**, **UPD-16**, **UPD-18**, **UPD-19**, **UPD-21**, **UPD-23**, **UPD-26**, **UPD-29**, **UPD-58**, **UPD-64**, **UPD-65**, **UPD-66**, **UPD-69**, **OPS-13**, **OPS-14** (description).

### Requirement

RFC 4271 §4.3: an UPDATE message holds the Withdrawn Routes Length and the Withdrawn Routes, the Total Path Attribute Length and the Path Attributes, and the NLRI in the rest of the message. Each prefix is a length in bits, at most 32, and the fewest octets that hold it. Each path attribute has a flags octet, a type code, a length of one octet, or of two octets with the Extended Length bit, and its value. A well-known attribute has the Optional bit 0, the Transitive bit 1 and the Partial bit 0, and the sender sets the four low-order bits of the flags to zero. An UPDATE message does not hold one prefix both in the Withdrawn Routes and in the NLRI.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the UPDATE messages of both speakers on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, UPDATE messages with NLRI. This confirms the stimulus.
2. The Withdrawn Routes Length of every UPDATE message is the number of octets of its Withdrawn Routes, which are whole prefixes, and is 0 when the message withdraws no route (RFC4271-UPD-5, UPD-7, UPD-8).
3. The Total Path Attribute Length of every UPDATE message is the number of octets of its Path Attributes, which are whole attributes by their lengths, and is not 0 in a message with NLRI (RFC4271-UPD-12, UPD-14, UPD-17, UPD-27, UPD-28).
4. The NLRI of every UPDATE message fills the rest of the message with whole prefixes, each with a length of at most 32 and the fewest octets that hold that length (RFC4271-UPD-59, UPD-60, UPD-61, UPD-62).
5. Every ORIGIN, AS_PATH, NEXT_HOP and LOCAL_PREF attribute has the Optional bit 0, the Transitive bit 1 and the Partial bit 0 (RFC4271-UPD-20, UPD-22).
6. The four low-order bits of the flags of every path attribute are 0 (RFC4271-UPD-24).
7. No UPDATE message holds a prefix both in the Withdrawn Routes and in the NLRI (RFC4271-UPD-70).

## The KEEPALIVE messages

Checks: **RFC4271-KA-3**, **KA-5** (must not); covers **RFC4271-KA-1**, **OPS-10**, **OSENT-10** (description), **KA-4** (may).

### Requirement

RFC 4271 §4.4 and §8.2.2: a speaker sends KEEPALIVE messages often enough that the Hold Timer of its peer does not expire, but at most one in each second. When the Hold Time of a session is zero, the speakers send no periodic KEEPALIVE message: after the KEEPALIVE message that confirms the OPEN message, none follows.

### Scenario constants

- The mockup, but R3 and R4 have the Hold Time 0, so the sessions over L2 and L3 have the Hold Time 0. R1 and R2 keep the Hold Time 180.

### Procedure

1. Build the mockup, with the Hold Time 0 for R3 and R4.
2. Start the speakers.
3. Observe the BGP messages on L1, L2 and L3, until 100 seconds.

### Expected observations

1. On L2 and L3, OPEN messages with the Hold Time 0 from R3 and R4, and the KEEPALIVE message of each speaker that confirms the OPEN message of its peer. This confirms the stimulus.
2. On L2 and L3, after the KEEPALIVE message that confirms the OPEN message, no speaker sends another KEEPALIVE message until 100 seconds (RFC4271-KA-5).
3. On every connection, two KEEPALIVE messages of one speaker are at least 1 second apart (RFC4271-KA-3).
