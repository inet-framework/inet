# OSPFv3 — English check procedures: the adjacencies and the database exchange

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc5340/catalog.md](../../../standard/rfc5340/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Adjacencies on a broadcast network

Checks: **RFC5340-STRUCT-32**, **STRUCT-31** (description); covers **RFC5340-STRUCT-25**, **RFC2328-ADJW-2**, **ADJW-4**, **ADJ-53**, **NBST-38**, **IFST-14**, **IFST-16** (description), **ADJW-6** (should).

### Requirement

RFC 5340 §4.1.3: the neighbor state machine and the decision on an adjacency are those of RFC 2328 §10.1 to §10.4. On a broadcast network a router becomes adjacent only to the Designated Router and the Backup Designated Router, and while no Designated Router exists no router is either of them.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Database Description packets on L1, until 90 seconds.

### Expected observations

1. On L1, Database Description packets between R1 and R2, R1 and R3, R5 and R2, and R5 and R3. This confirms the stimulus.
2. No Database Description packet goes from R1 to R5, or from R5 to R1 (RFC5340-STRUCT-32).
3. No Database Description packet appears on L1 before 39 seconds, while the interfaces are in the state Waiting (RFC5340-STRUCT-31).

## The database exchange

Checks: **RFC5340-DDF-7**, **DDF-8**, **DDF-9**, **DDF-10**, **DDF-11**, **DDF-13**, **DDF-14**, **DDF-15**, **DDF-16**, **PROC-25**, **LSRF-7**, **LSRF-8**, **LSRF-9**, **LSRF-5**, **LSRF-6** (description), **PROC-27** (should); covers **RFC5340-DDF-1**, **DDF-2**, **DDF-4**, **DDF-5**, **DDF-6**, **DDF-18**, **DDF-19**, **LSRF-1**, **LSRF-2**, **PROC-48**, **RFC2328-RDD-11**, **RDD-12**, **RDD-30**, **SDD-8**, **SDD-12**, **SDD-14**, **SDD-16**, **NBST-41**, **NBST-52**, **RFC5340-LSRF-3**, **LSRF-10**, **PROC-14** (description), **RFC2328-RDD-34**, **RFC5340-PROC-26** (must), **RFC2328-RLSR-3** (should), **RFC5340-DDF-3**, **LSRF-4** (may), **RFC2328-NBST-39** (description).

### Requirement

RFC 5340 §4.2.1.2, §4.2.2, A.3.3 and A.3.4: the routers exchange Database Description and Link State Request packets as RFC 2328 §10.6 to §10.9 say. A Database Description packet has a reserved octet, the 24-bit Options, the Interface MTU, a reserved octet, the I, M and MS bits and the DD sequence number, then LSA headers. The router clears the unrecognized Options bits. A Link State Request names an LSA by a 16-bit field of zeros, the 16-bit LS type, the Link State ID and the Advertising Router.

### Scenario constants

- The mockup, with no change. The exchange on L2 starts after the election on L2. R4 has the higher Router ID, 4.4.4.4, so R4 is the master and R3 the slave.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Database Description, Link State Request and Link State Update packets of R3 and R4 on L2, until 90 seconds.

### Expected observations

1. On L2, Database Description packets of R3 with LSA headers, and a Link State Request packet of R4. This confirms the stimulus.
2. The first Database Description packet of each router has the I, M and MS bits set and no LSA header; R3 then answers with MS 0 and the DD sequence number of R4, and every later packet of R4 has MS 1 (RFC5340-DDF-8, DDF-9, DDF-13, DDF-15, PROC-25; RFC2328-NBST-39, SDD-8, RDD-12).
3. Every Database Description packet of R3 after the negotiation has the DD sequence number of the last packet of R4, and every packet of R4 after the negotiation has the number of the one before it plus 1 (RFC5340-DDF-16; RFC2328-RDD-34).
4. The last Database Description packet of each router has M 0 (RFC5340-DDF-14).
5. Every Database Description packet has the two reserved octets 0 and the Interface MTU 1500 (RFC5340-DDF-7, DDF-11).
6. Every request of a Link State Request packet of R4 is 12 octets: 16 bits of zeros, the 16-bit LS type, the Link State ID and the Advertising Router, and it names an LSA whose header R3 sent (RFC5340-LSRF-7, LSRF-9, LSRF-5).
7. After each Link State Request packet of R4, R3 sends a Link State Update packet that holds, for each request, an LSA with the Link State ID and the Advertising Router of the request (RFC5340-LSRF-6).
8. Every Database Description packet has the Options 0x000013 (RFC5340-DDF-10).
9. No Database Description packet sets an Options bit that RFC 5340 A.2 does not define: the Options are within 0x00003F (RFC5340-PROC-27).
10. The Link State ID and the Advertising Router of every request of R4 are those of an LSA header that R3 sent (RFC5340-LSRF-8).
