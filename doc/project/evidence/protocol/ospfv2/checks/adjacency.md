# OSPFv2 — English check procedures: the adjacencies and the database exchange

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2328/catalog.md](../../../standard/rfc2328/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Adjacencies on a broadcast network

Checks: **RFC2328-ADJW-2**, **ADJW-4**, **ADJ-53**, **IFST-14**, **IFST-16**, **IFST-18**, **NBST-38** (description), **ADJW-6** (should); covers **RFC2328-ADJ-34**, **ADJ-45**, **IFACE-32**, **ADJW-3**, **NBST-55**, **NBST-10**, **NBST-56**, **NBST-57**, **NBST-11**, **NBST-2**, **ADJ-50**, **ADJ-13**, **ADJ-11**, **NBST-3**, **NBST-15**, **ADJ-29** (description), **NBST-25** (must).

### Requirement

RFC 2328 §7, §9.1 and §10.4: on a broadcast network a router becomes adjacent only to the Designated Router and the Backup Designated Router; the Designated Router and the Backup Designated Router become adjacent to all routers of the network. With a neighbor that is neither, and when the router itself is neither, the neighbor stays in the state 2-Way, and the two routers exchange no Database Description packets. While no Designated Router exists, no router is the Designated Router or the Backup Designated Router.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Database Description packets on L1, until 90 seconds.

### Expected observations

1. On L1, Database Description packets between R1 and R2, R1 and R3, R5 and R2, and R5 and R3. This confirms the stimulus.
2. No Database Description packet goes from R1 to R5, or from R5 to R1 (RFC2328-ADJW-4, ADJ-53, NBST-38).
3. R2 and R3 exchange Database Description packets with each of the other three routers (RFC2328-ADJW-2, IFST-14, IFST-16, IFST-18).
4. No Database Description packet appears on L1 before 39 seconds, while the interfaces are in the state Waiting and no router is the Designated Router or the Backup Designated Router (RFC2328-ADJW-6).

## The adjacency on a point-to-point network

Checks: **RFC2328-ADJW-1** (must (always)), **ADJ-52**, **IFST-11** (description); covers **RFC2328-NBST-39**, **ADJ-12**, **ADJ-14**, **IFST-40** (description), **ADJW-5** (should).

### Requirement

RFC 2328 §7, §9.3 and §10.4: routers on a point-to-point network always become adjacent. The interface goes to the state Point-to-point when it comes up, and the router tries to form an adjacency with the neighbor as soon as communication is bidirectional, with no wait for an election.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello and Database Description packets on L2, until 30 seconds.

### Expected observations

1. On L2, a Hello packet of R3 that lists R4 or a Hello packet of R4 that lists R3. This confirms the stimulus.
2. R3 and R4 exchange Database Description packets on L2 before 30 seconds (RFC2328-ADJW-1, ADJ-52, IFST-11).

## The negotiation of the master and the slave

Checks: **RFC2328-NBST-41**, **SDD-8**, **DDF-10**, **DDF-12**, **RDD-11**, **RDD-12** (description), **NBST-42** (should), **NBST-44** (must); covers **RFC2328-NBST-39**, **NBR-7**, **ADJ-17**, **DDF-4**, **RDD-13**, **DDF-9**, **NBR-8**, **NBR-9**, **NBST-21**, **DDF-1**, **DDF-2** (description), **RDD-9**, **NBST-40**, **RDD-1**, **RDD-6**, **RDD-7** (should), **NBR-5** (may (is allowed)), **NBR-6** (must (can only)).

### Requirement

RFC 2328 §10.3, §10.6, §10.8 and A.3.3: in the state ExStart each router declares itself master and sends empty Database Description packets with the I, M and MS bits set. The router whose Router ID is lower becomes the slave: when it receives such a packet from a neighbor with a higher Router ID, it sets itself slave, takes the DD sequence number of the master, and answers with MS 0. The MS bit is 1 in every packet of the master and 0 in every packet of the slave after the negotiation.

### Scenario constants

- The mockup, but R4 starts OSPF at 60 seconds, so that the exchange on L2 happens when the database of L1 is complete. R4 has the higher Router ID of the two, 10.0.3.1, so R4 is the master and R3 the slave.

### Procedure

1. Build the mockup.
2. Start the routers; start R4 at 60 seconds.
3. Observe the Database Description packets of R3 and R4 on L2, from 60 seconds to 90 seconds.

### Expected observations

1. On L2, Database Description packets from R3 and from R4. This confirms the stimulus.
2. The first Database Description packet of each router has the I, M and MS bits set, and no LSA header (RFC2328-NBST-41, NBST-42, SDD-8, DDF-10).
3. The first Database Description packet of R3 with MS 0 has the DD sequence number of a packet of R4 with the I bit set (RFC2328-RDD-11, RDD-12, NBST-44).
4. After the first packet of R3 with MS 0, every packet of R4 has MS 1, and every packet of R3 has MS 0 (RFC2328-DDF-12).

## The exchange of the database descriptions

Checks: **RFC2328-SDD-10**, **SDD-12**, **SDD-14**, **SDD-16**, **RDD-30**, **ADJ-19**, **DDF-11**, **DDF-16**, **SDD-1**, **DDF-6**, **SDD-11**, **NBST-49** (description), **RDD-34** (must), **SDD-6**, **SDD-7** (should); covers **RFC2328-ADJ-15**, **ADJ-18**, **ADJ-20**, **ADJ-23**, **ADJ-24**, **RDD-33**, **DDF-5**, **DDF-13**, **DDF-15**, **SDD-3**, **NBST-12**, **NBST-45**, **RDD-31**, **RDD-35**, **NBST-22**, **SDD-13**, **SDD-17**, **RDD-36**, **NBR-15**, **NBR-20**, **DDF-8**, **LSAH-2**, **LSAH-8**, **LSAH-9**, **ADJ-16**, **LSDB-5** (description), **RDD-19** (must), **RDD-20**, **RDD-21**, **RDD-22**, **RDD-32**, **SDD-4** (should), **NBST-13**, **NBST-50** (may (is allowed)), **DDF-3** (may).

### Requirement

RFC 2328 §10.3, §10.6, §10.8 and A.3.3: in the state Exchange the routers describe the whole area database in Database Description packets with LSA headers. The master sends a packet, the slave answers each one with a packet with the same DD sequence number, and the master then sends the next one with the number plus 1. The M bit is 1 while more packets follow. Every packet has the Interface MTU of the interface and the Options of the router, with the E-bit set in an area that is not a stub area.

### Scenario constants

- The mockup, but R4 starts OSPF at 60 seconds. At that time the database of R3 holds the Router-LSAs of R1, R2, R3 and R5 and the Network-LSA of R2; the database of R4 holds only its own Router-LSA.

### Procedure

1. Build the mockup.
2. Start the routers; start R4 at 60 seconds.
3. Observe the Database Description packets of R3 and R4 on L2, from 60 seconds to 90 seconds.

### Expected observations

1. On L2, Database Description packets of R3 with LSA headers. This confirms the stimulus.
2. Every Database Description packet of R3 after the negotiation has the DD sequence number of the last packet of R4 before it (RFC2328-ADJ-19, RDD-34, SDD-16).
3. Every Database Description packet of R4 after the negotiation has the DD sequence number of the previous one plus 1 (RFC2328-RDD-30, SDD-12, SDD-14).
4. The LSA headers in the packets of R3 name the Router-LSAs of R1, R2, R3 and R5 and the Network-LSA of R2, each one once (RFC2328-SDD-10, SDD-11, NBST-49, DDF-16).
5. The last Database Description packet of each router has M 0, and every earlier one of the master that more packets follow has M 1 (RFC2328-DDF-11).
6. Every Database Description packet has the Interface MTU 1500 and the Options 0x02: the E-bit set and every other bit 0 (RFC2328-SDD-1, DDF-6, SDD-6, SDD-7).

## The request of LSAs

Checks: **RFC2328-ADJ-25**, **NBST-52**, **SLSR-1**, **LSRF-5**, **NBST-53** (description), **RLSR-3** (should); covers **RFC2328-SLSR-2**, **LSRF-1**, **LSRF-6**, **LSUF-1**, **NBST-16**, **NBST-51**, **NBST-54**, **ADJ-27**, **RDD-29**, **NBST-24**, **NBR-21**, **SLSR-5**, **LSRF-3** (description), **SLSR-4**, **RLSR-1** (should), **LSRF-2**, **LSRF-4**, **LSUF-3**, **NBST-14** (may).

### Requirement

RFC 2328 §10.3, §10.7, §10.9 and A.3.4: when the database exchange ends and the router found LSAs of which the neighbor has more recent instances, the neighbor goes to the state Loading, and the router asks for those LSAs in Link State Request packets. Each request names an LSA by LS type, Link State ID and Advertising Router, four octets each. The neighbor answers with one or more Link State Update packets that hold the requested LSAs.

### Scenario constants

- The mockup, but R4 starts OSPF at 60 seconds, so that R4 has none of the LSAs of L1.

### Procedure

1. Build the mockup.
2. Start the routers; start R4 at 60 seconds.
3. Observe the Database Description, Link State Request and Link State Update packets of R3 and R4 on L2, from 60 seconds to 90 seconds.

### Expected observations

1. On L2, a Link State Request packet of R4. This confirms the stimulus.
2. The Link State Request packets of R4 ask, together, for each LSA whose header R3 sent in a Database Description packet, and for no other one (RFC2328-ADJ-25, NBST-52, NBST-53, SLSR-1).
3. Every request is 12 octets: the LS type, the Link State ID and the Advertising Router, in this order (RFC2328-LSRF-5).
4. After each Link State Request packet of R4, the Link State Update packets that R3 sends before the next request hold, together, each LSA that the request names (RFC2328-RLSR-3).
