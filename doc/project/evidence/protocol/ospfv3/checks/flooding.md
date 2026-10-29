# OSPFv3 — English check procedures: the flooding and the routes

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc5340/catalog.md](../../../standard/rfc5340/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The flooding scope

Checks: **RFC5340-LSAH-19**, **LSAH-20**, **FLOOD-16**, **FLOOD-17**, **LINKF-3**, **LINK-13**, **FLOOD-9** (description); covers **RFC5340-LSAH-18**, **FLOOD-10**, **FLOOD-13**, **FLOOD-1**, **STRUCT-5**, **STRUCT-17**, **LSA-16**, **LSA-17**, **RLSA-2**, **NLSA-2**, **IAP-2**, **FLOOD-25**, **FLOOD-26**, **RFC2328-FLOOD-53**, **RFC5340-ORIG-2**, **PFX-7**, **RLSAF-4** (description), **FLOOD-3** (must).

### Requirement

RFC 5340 §4.5.2 and A.4.2.1: the S2 and S1 bits of the LS type give the flooding scope. A router floods an LSA with area scope out each interface that attaches to the area, and an LSA with link-local scope only on the link on which it originates or arrives: the other routers of a link receive a Link-LSA and do not flood it on other links.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the LSAs in the Link State Update packets on L1 and L2, until 90 seconds.

### Expected observations

1. On L2, Router-LSAs of the routers of L1, and on L1 the Router-LSA of R4. This confirms the stimulus.
2. Every LSA with area scope that a router of L1 originates — the Router-LSAs, the Network-LSA and the Intra-Area-Prefix-LSAs of R1, R2 and R5 — reaches L2, and every one of R4 reaches L1 (RFC5340-LSAH-20, FLOOD-16, FLOOD-9).
3. No Link-LSA of a router of L1 appears on L2, and no Link-LSA of R3 or R4 for L2 appears on L1 (RFC5340-LSAH-19, FLOOD-17, LINKF-3, LINK-13).

## Flooding and acknowledgment

Checks: **RFC5340-FLOOD-5**, **LSAKF-7**, **LSUF-4** (description), **FLOOD-28** (must); covers **RFC5340-FLOOD-27**, **FLOOD-32**, **FLOOD-33**, **RFC2328-LSACK-1**, **RFC5340-ENC-13** (must), **FLOOD-2**, **LSUF-1**, **LSUF-2**, **LSUF-7**, **LSUF-8**, **LSUF-9**, **LSAKF-1**, **LSAKF-2**, **LSAKF-3**, **LSAKF-4**, **LSAKF-8**, **LSAKF-9**, **ENC-11**, **ENC-14**, **RFC2328-FLOOD-66**, **LSACK-4**, **LSACK-18**, **FLOOD-63**, **RFC5340-LSUF-5**, **LSAKF-5**, **FLOOD-4**, **FLOOD-8**, **RFC2328-SEND-19**, **SEND-20** (description), **RFC2328-FLOOD-72**, **FLOOD-73** (should), **RFC5340-LSUF-3**, **LSAKF-6** (may), **RFC2328-FLOOD-2** (must), **RFC2328-FLOOD-50** (must).

### Requirement

RFC 5340 §4.5, A.3.5 and A.3.6: the flooding and its acknowledgment follow RFC 2328 §13. On a broadcast network the Designated Router and the Backup Designated Router send their Link State Update packets to AllSPFRouters, FF02::5, and the other routers to AllDRouters, FF02::6. The Designated Router floods an LSA of another router back onto the link, and the Backup Designated Router does not. A router acknowledges each new LSA with its LSA header, in a Link State Acknowledgment packet to AllDRouters when it is neither Designated Router nor Backup Designated Router. A changed Router-LSA starts a new calculation of the routes.

### Scenario constants

- The mockup, but R1 sends a UDP datagram to 2001:db8:3::1, the address of R4 on L3, every 5 seconds from 80 seconds on. After the election of L1, R1 becomes fully adjacent to R2 and originates a new Router-LSA with its Type 2 link to L1.

### Procedure

1. Build the mockup.
2. Start the routers, and start the datagrams of R1 at 80 seconds.
3. Observe the Link State Update and Link State Acknowledgment packets on L1, and the datagrams that R3 receives from L1, until 90 seconds.

### Expected observations

1. On L1, from R1, a Link State Update packet with a Router-LSA of R1 that has a Type 2 link. This confirms the stimulus.
2. After 65 seconds, every Link State Update packet on L1 from R2, the Designated Router, or R3, the Backup Designated Router, with a multicast destination goes to FF02::5 (RFC2328-SEND-19, FLOOD-72).
3. After 65 seconds, every Link State Update packet on L1 from R1 or R5 with a multicast destination goes to FF02::6 (RFC2328-SEND-20, FLOOD-73).
4. R2 sends that Router-LSA of R1 back onto L1 to FF02::5, and R3 does not send it onto L1 in a Link State Update packet to FF02::5 or FF02::6 (RFC5340-FLOOD-5; RFC2328-FLOOD-50).
5. R5 sends onto L1 a Link State Acknowledgment packet to FF02::6 with the header of that Router-LSA of R1 (RFC5340-LSAKF-7; RFC2328-SEND-20, FLOOD-2, LSACK-1).
6. R3 receives from L1 the datagrams of R1 for 2001:db8:3::1: the new LSAs changed the routes of R1 (RFC5340-FLOOD-28).
7. The first Link State Update packet of R1 with that Router-LSA goes to a multicast address (RFC5340-LSUF-4).

## The routes of the area

Checks: **RFC5340-SPF-2**, **SPF-21**, **SPF-23**, **SPF-27**, **SPF-31**, **SPF-30** (description), **SPF-4**, **SPF-13** (must); covers **RFC5340-SPF-1**, **SPF-5**, **SPF-7**, **SPF-8**, **SPF-9**, **SPF-10**, **SPF-11**, **SPF-12**, **SPF-16**, **SPF-18**, **SPF-20**, **SPF-26**, **SPF-29**, **RT-1**, **RT-3**, **RT-4**, **RT-7**, **RT-9**, **RT-10**, **RT-11**, **RFC2328-SPF-27**, **SPF-30**, **SPF-56**, **SPF-57**, **RFC5340-SPF-3**, **PFX-8**, **RLSAF-28**, **RT-8** (description), **SPF-17** (must), **SPF-28** (may), **RFC2328-NBST-51** (description).

### Requirement

RFC 5340 §4.8, §4.8.1 and §4.8.2: each router calculates the shortest-path tree of its area as RFC 2328 §16.1 does, from the Router-LSAs and the Network-LSAs, and then the routes to the prefixes of the Intra-Area-Prefix-LSAs, with the metric of the prefix added to the cost of the vertex that the Referenced fields name. For a router that shares a link, the next hop is the link-local address of that router from its Link-LSA for the link. A prefix of a directly connected network needs no next hop address.

### Scenario constants

- The mockup, but R1 sends a UDP datagram of 100 octets to 2001:db8:3::1, the address of R4 on L3, every 5 seconds from 70 seconds on. The shortest path from R1 to 2001:db8:3::/64 is R1, L1, R3, L2, R4, with the cost 1 + 2 + 1 = 4.

### Procedure

1. Build the mockup.
2. Start the routers, and start the datagrams of R1 at 70 seconds.
3. Observe the datagrams to 2001:db8:3::1 on L1 and L2, from 70 seconds to 90 seconds.

### Expected observations

1. On L1, from R1, datagrams to 2001:db8:3::1. This confirms the stimulus.
2. R1 sends each datagram onto L1, and R3 receives it from L1 (RFC5340-SPF-2, SPF-4, SPF-13, SPF-27).
3. R3 sends each datagram onto L2, and R4 receives it (RFC5340-SPF-21, SPF-23, SPF-30, SPF-31).

## The point-to-point network

Checks: **RFC5340-RLSA-12**, **RLSAF-18** (description); covers **RFC5340-RLSA-7**, **RLSA-11**, **RLSAF-23**, **RLSAF-24**, **RLSAF-26**, **RFC2328-SEND-16** (description), **ADJW-1** (must (always)).

### Requirement

RFC 5340 §4.4.3.2 and A.4.3, with RFC 2328 §8.1 and §10.4: on a point-to-point network the routers become adjacent with no election, and send every OSPF packet to AllSPFRouters. A point-to-point interface with a fully adjacent neighbor gives a Type 1 link description, with the Metric of the interface, the Interface ID of the interface, the Interface ID of the neighbor and the Router ID of the neighbor. The routes then go over the point-to-point network.

### Scenario constants

- The mockup, but L2 is a point-to-point network, and R1 sends a UDP datagram to 2001:db8:3::1 every 5 seconds from 70 seconds on.

### Procedure

1. Build the mockup, with a point-to-point L2.
2. Start the routers, and start the datagrams of R1 at 70 seconds.
3. Observe the OSPF packets on L2 and the datagrams to 2001:db8:3::1 on L1 and L2, until 90 seconds.

### Expected observations

1. On L2, Hello packets of R3 and R4 that list each other. This confirms the stimulus.
2. Every OSPF packet on L2 goes to FF02::5.
3. The last Router-LSA of R4 has exactly one link description: Type 1, Metric 2, the Interface ID of R4 on L2, the Interface ID of R3 on L2 and the Neighbor Router ID 3.3.3.3 (RFC5340-RLSA-12, RLSAF-18).
4. R3 sends the datagrams of R1 onto L2, and R4 receives them.

