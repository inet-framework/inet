# BGP-4 — English check procedures: the path attributes

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc4271/catalog.md](../../../standard/rfc4271/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The mandatory path attributes

Checks: **RFC4271-ATTR-2**, **ATTR-18** (must), **ATTR-15** (should), **ATTR-17**, **ATTR-20**, **UPD-30**, **UPD-32**, **ORIGIN-2** (description), **ORIGIN-3** (should not); covers **RFC4271-ATTR-1**, **ATTR-4** (must), **ATTR-3** (may), **UPD-31**, **UPD-33**, **ORIGIN-1**, **UPD-36**, **UPD-43**, **UPD-44** (description).

### Requirement

RFC 4271 §4.3, §5 and §5.1.1: every UPDATE message with NLRI holds the well-known mandatory attributes ORIGIN, AS_PATH and NEXT_HOP, toward internal and external peers. An attribute type appears at most once in a message, and the sender should order the attributes by their type codes. The speaker that originates a route sets its ORIGIN, 0 for IGP, and no other speaker changes it.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the UPDATE messages of both speakers on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, UPDATE messages with NLRI for N1, N3 and N4. This confirms the stimulus.
2. Every UPDATE message with NLRI holds ORIGIN, AS_PATH and NEXT_HOP (RFC4271-ATTR-2, ATTR-18, ATTR-20).
3. No UPDATE message holds two attributes of one type (RFC4271-ATTR-17).
4. The attributes of every UPDATE message are in ascending order of their type codes (RFC4271-ATTR-15).
5. The ORIGIN of N1 in the UPDATE messages of R1, of N3 in those of R3, and of N4 in those of R4 is 0, IGP: each originator has the network on an interface (RFC4271-UPD-30, UPD-32, ORIGIN-2).
6. Every UPDATE message for N1, N3 or N4 has the ORIGIN that the originator of the prefix gave it (RFC4271-ORIGIN-3).

## The AS path

Checks: **RFC4271-UPD-40**, **UPD-42**, **ASPATH-4**, **ASPATH-5**, **ASPATH-8**, **ASPATH-9**, **ASPATH-10** (description), **ASPATH-3** (must not); covers **RFC4271-ASPATH-1**, **ASPATH-2**, **UPD-37**, **UPD-38**, **UPD-41** (description).

### Requirement

RFC 4271 §4.3 and §5.1.2: a speaker does not change the AS_PATH of a route that it sends to an internal peer. Toward an external peer, it prepends its own AS number to the first AS_SEQUENCE, or creates an AS_SEQUENCE with its own AS number when the AS_PATH is empty. A speaker that originates a route sends it with an empty AS_PATH to its internal peers, and with its own AS number alone to its external peers. Each AS_PATH segment has a type, 2 for AS_SEQUENCE, a count of AS numbers, and 2 octets for each AS number.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the UPDATE messages for N1, N3 and N4 on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, UPDATE messages for N1, N3 and N4. This confirms the stimulus.
2. The UPDATE messages of R1 to R2 for N1 have an empty AS_PATH (RFC4271-ASPATH-10).
3. The UPDATE messages of R3 to R2 for N3, and of R4 to R3 for N4, have one AS_SEQUENCE with the AS number of the originator alone: (65002) and (65003) (RFC4271-ASPATH-8, ASPATH-9).
4. The UPDATE messages of R3 to R2 for N4 have the AS_PATH (65002 65003), those of R2 to R3 for N1 have (65001), and those of R3 to R4 for N1 have (65002 65001): each sender prepends its own AS number to the AS_PATH that it received (RFC4271-ASPATH-4, ASPATH-5).
5. The UPDATE messages of R2 to R1 for N3 and N4 have the AS_PATH that R2 received from R3: (65002) and (65002 65003) (RFC4271-ASPATH-3).
6. Every AS_PATH segment has the type 2, AS_SEQUENCE, and a count that matches its AS numbers of 2 octets each, up to the end of the attribute (RFC4271-UPD-40, UPD-42).

## The next hop

Checks: **RFC4271-UPD-45**, **NHOP-3**, **NHOP-4**, **NHOP-8** (should), **NHOP-2** (should not), **NHOP-12** (must not); covers **RFC4271-NHOP-1** (should), **UPD-43**, **UPD-44** (description), **NHOP-13** (must not).

### Requirement

RFC 4271 §4.3 and §5.1.3: the NEXT_HOP is the unicast IP address of the router to use as next hop. Toward an external peer on a common link, a speaker by default sends the address of its interface of the connection. Toward an internal peer, it keeps the NEXT_HOP of a route that it learned from an external peer; for a route that it originates, it sends the address of its interface toward the network, or, for a network on an interface of its own, its own address that the internal peer uses. No speaker sends a route to a peer with an address of that peer as NEXT_HOP.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the UPDATE messages for N1, N3 and N4 on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, UPDATE messages for N1, N3 and N4. This confirms the stimulus.
2. The NEXT_HOP of every UPDATE message on L2 and L3 is the address of the sender on that link: 10.0.23.1 from R2 and 10.0.23.2 from R3 on L2, 10.0.34.1 from R3 and 10.0.34.2 from R4 on L3 (RFC4271-NHOP-8).
3. The NEXT_HOP of the UPDATE messages of R2 to R1 for N3 and N4 is 10.0.23.2, the NEXT_HOP that R2 received from R3 (RFC4271-NHOP-2).
4. The NEXT_HOP of the UPDATE messages of R1 to R2 for N1 is 10.0.12.1, the address of R1 on L1: N1 is on an interface of R1 (RFC4271-NHOP-3, NHOP-4).
5. No UPDATE message has an address of its receiver as NEXT_HOP (RFC4271-NHOP-12).
6. The NEXT_HOP of every UPDATE message is a unicast address of 4 octets; 0.0.0.0 is not one (RFC4271-UPD-45).

## The local preference

Checks: **RFC4271-LPREF-1** (must), **LPREF-5** (must not), **UPD-49**, **UPD-50** (description); covers **RFC4271-LPREF-2** (must), **UPD-51**, **ATTR-22** (description).

### Requirement

RFC 4271 §4.3 and §5.1.5: a speaker includes LOCAL_PREF, type code 5 with a value of 4 octets, in every UPDATE message that it sends to an internal peer, and in no UPDATE message to an external peer.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the UPDATE messages on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, UPDATE messages with NLRI from R1 and R2, and on L2 and L3 UPDATE messages with NLRI. This confirms the stimulus.
2. Every UPDATE message with NLRI on L1 holds LOCAL_PREF, with a value of 4 octets (RFC4271-LPREF-1, UPD-49, UPD-50).
3. No UPDATE message on L2 or L3 holds LOCAL_PREF (RFC4271-LPREF-5).
