# OSPFv2 — English check procedures: the Hello protocol and the election

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2328/catalog.md](../../../standard/rfc2328/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Hello packets on a broadcast network

Checks: **RFC2328-HELLO-2**, **HELLO-3**, **HELLO-5**, **HELLO-11**, **HELLOF-6**, **HELLOF-8**, **HELLOF-9**, **HELLOF-11**, **HELLOF-16**, **IFACE-22** (description), **HELLO-8**, **HELLO-10**, **OPT-2** (should); covers **RFC2328-HELLO-1**, **HELLOF-1**, **HELLOF-3**, **HELLOF-7**, **IFACE-15**, **IFACE-16**, **ADJ-1**, **ADJ-2**, **ADJ-4**, **ADJ-35**, **NBST-9**, **NBST-36**, **RHELLO-9**, **RHELLO-14**, **OPT-1**, **OPT-5**, **NBST-1**, **NBST-5**, **NBST-8**, **NBST-18**, **NBST-20**, **NBST-37**, **RHELLO-7**, **RHELLO-10**, **RHELLO-11**, **NBR-1**, **NBR-3**, **NBR-10**, **NBR-11**, **NBR-14**, **IFACE-1**, **IFACE-3**, **IFACE-23**, **IFACE-26**, **HELLOF-2**, **HELLOF-5**, **HELLO-7**, **OPT-4**, **IFACE-6**, **IFACE-8**, **IFACE-12**, **OPT-6**, **OPT-7**, **OPT-8**, **OPT-9** (description), **RHELLO-15**, **RHELLO-12** (should), **IFACE-5** (may).

### Requirement

RFC 2328 §9.5, §10.5, A.2 and A.3.2: a router sends Hello packets out each interface to a broadcast network. A Hello packet holds the network mask of the interface, its HelloInterval, the Options, the Router Priority of the router, the RouterDeadInterval, the Designated Router and Backup Designated Router that the router sees, and the Router IDs of the routers from which it received a Hello packet within RouterDeadInterval. In an area that is not a stub area the E-bit of the Options is set; the router sets the other, unrecognized bits to 0.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R1, R2, R3 and R5 on L1, from 50 seconds to 90 seconds.

### Expected observations

1. On L1, Hello packets from R1, R2, R3 and R5. This confirms the stimulus.
2. Every Hello packet has the Network Mask 255.255.255.0, the HelloInterval 10 and the RouterDeadInterval 40 (RFC2328-HELLO-3, HELLO-5, HELLOF-6, HELLOF-8, HELLOF-11).
3. Every Hello packet has the Router Priority of its sender: 1 for R1 and R3, 2 for R2, 0 for R5 (RFC2328-HELLO-2, HELLOF-9, IFACE-22).
4. Every Hello packet has the Options 0x02: the E-bit 1, and every other bit 0 (RFC2328-HELLO-8, HELLO-10, OPT-2).
5. The Neighbor list of every Hello packet holds the Router IDs of the three other routers of L1, and nothing else (RFC2328-HELLOF-16).
6. The Neighbor list of every Hello packet has three entries, one for each of the other routers of L1, by its Router ID or by its address: the router keeps a neighbor for each router that it hears (RFC2328-HELLO-11, RHELLO-9, RHELLO-14).

## Hello packets on a point-to-point network

Checks: **RFC2328-HELLOF-13**, **HELLOF-15**, **IFST-12** (description); covers **RFC2328-HELLO-5**, **HELLOF-16**, **SEND-16**, **HELLO-1**, **IFST-11**, **RHELLO-13**, **RHELLO-8**, **IFACE-2** (description).

### Requirement

RFC 2328 §8.1, §9.3, §9.5 and A.3.2: on a point-to-point network a router sends its Hello packets to AllSPFRouters. No Designated Router exists on such a network, so the Designated Router and Backup Designated Router fields are 0.0.0.0. The Network Mask field holds the mask of the interface, and the Neighbor list holds the router at the other end once the router hears it.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R3 and R4 on L2, from 10 seconds to 90 seconds.

### Expected observations

1. On L2, Hello packets from R3 and R4. This confirms the stimulus.
2. Every Hello packet goes to 224.0.0.5 (RFC2328-SEND-16, IFST-12).
3. Every Hello packet has the Designated Router 0.0.0.0 and the Backup Designated Router 0.0.0.0 (RFC2328-HELLOF-13, HELLOF-15).
4. Every Hello packet has the Network Mask 255.255.255.252 (RFC2328-HELLO-5).
5. The Neighbor list of the Hello packets of R3 holds 10.0.3.1, and that of R4 holds 10.0.2.1 (RFC2328-HELLOF-16).

## The election of the Designated Router

Checks: **RFC2328-IFST-10** (must not (is not allowed)), **DR-3**, **DR-7**, **DR-9**, **DR-15**, **IFACE-21**, **HELLOF-12**, **HELLOF-14**, **HELLO-12**, **IFST-45** (description); covers **RFC2328-DR-1**, **DR-2**, **DR-5**, **DR-6**, **DR-8**, **IFACE-20**, **IFACE-30**, **IFACE-34**, **IFST-42**, **IFST-22**, **ADJ-30**, **ADJ-44**, **ADJ-48**, **HELLOF-10**, **HELLOF-13**, **HELLOF-15**, **IFACE-28**, **IFACE-31**, **IFST-1**, **IFST-9**, **IFST-13**, **IFST-15**, **IFST-20**, **IFST-27**, **IFST-28**, **IFST-41**, **IFST-46**, **DR-4**, **DR-10**, **DR-14**, **IFACE-19**, **IFACE-25**, **IFACE-27**, **NBR-17**, **NBR-18**, **RHELLO-17**, **RHELLO-18**, **RHELLO-19**, **RHELLO-20**, **RHELLO-21**, **ADJ-3**, **ADJ-5**, **ADJ-36**, **ADJ-37**, **ADJ-39**, **IFST-39**, **IFACE-9**, **IFST-30**, **NBST-31** (description), **DR-11** (should), **RFC2328-RHELLO-15** (should).

### Requirement

RFC 2328 §9.1, §9.3, §9.4 and A.3.2: an interface to a broadcast network stays in the state Waiting for RouterDeadInterval, and elects no Designated Router and no Backup Designated Router in that state. Then the router elects them from the routers with a Router Priority above 0: with no router that declares itself Backup Designated Router, the one with the highest priority, and of equal priorities the one with the highest Router ID; with no router that declares itself Designated Router, the newly elected Backup Designated Router becomes Designated Router. A router with the Router Priority 0 is never elected. The calculating router never elects itself as both. The Hello packets name the two routers by their IP interface addresses, with 0.0.0.0 for a role not yet selected.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R1, R2, R3 and R5 on L1, until 90 seconds.

### Expected observations

1. On L1, Hello packets of the four routers before 39 seconds and after 55 seconds. This confirms the stimulus.
2. Every Hello packet on L1 before 39 seconds has the Designated Router 0.0.0.0 and the Backup Designated Router 0.0.0.0 (RFC2328-IFST-10, HELLO-12).
3. Every Hello packet on L1 after 55 seconds names R2, 10.0.1.2, as Designated Router (RFC2328-DR-9, HELLOF-12, IFST-45).
4. Every Hello packet on L1 after 55 seconds names R3, 10.0.1.3, as Backup Designated Router (RFC2328-DR-7, HELLOF-14).
5. No Hello packet names R5, 10.0.1.4, as Designated Router or as Backup Designated Router (RFC2328-DR-3, IFACE-21).
6. No router names itself as both Designated Router and Backup Designated Router in a Hello packet (RFC2328-DR-15).

### Notes

- From 40 to 55 seconds the routers that run the election before R2 declares itself can name R2 in both fields; §9.4 allows this for a router other than the calculating one, so observation 3 and 4 start at 55 seconds.

## A router alone on its network

Checks: **RFC2328-DR-16** (description); covers **RFC2328-HELLOF-13**, **HELLOF-15**, **IFST-45** (description).

### Requirement

RFC 2328 §9.4: when the calculating router is the only eligible router on its network, it selects itself as Designated Router, and there is no Backup Designated Router.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R4 on L3, from 50 seconds to 90 seconds.

### Expected observations

1. On L3, Hello packets from R4 with no neighbor in their Neighbor list. This confirms the stimulus.
2. Every Hello packet names R4, 10.0.3.1, as Designated Router, and 0.0.0.0 as Backup Designated Router (RFC2328-DR-16).

## A router that joins after the election

Checks: **RFC2328-ADJ-38**, **IFST-28** (description); covers **RFC2328-IFST-41**, **IFST-46**, **NBST-38**, **RHELLO-9**, **RHELLO-14**, **RHELLO-19**, **ADJW-2** (description).

### Requirement

RFC 2328 §7.3, §9.2, §9.4 and §10.5: a router whose interface comes up on a network that already has a Designated Router accepts that Designated Router, whatever its own Router Priority. When a neighbor reaches the state 2-Way, and when a bidirectional neighbor starts to declare itself Designated Router or Backup Designated Router in its Hello packets, the router schedules the interface event NeighborChange, and calculates the two routers again. A router with the Router Priority 0 is not eligible, so its interface goes to the state DR Other at once, but it still calculates the Designated Router and the Backup Designated Router from the Hello packets of its neighbors, and then becomes adjacent to them.

### Scenario constants

- The mockup, but R5 starts OSPF at 60 seconds, after the election of R2 and R3.

### Procedure

1. Build the mockup.
2. Start the routers; start R5 at 60 seconds.
3. Observe the Hello and Database Description packets of R5 on L1, from 60 seconds to 90 seconds.

### Expected observations

1. On L1, Hello packets of R5 after 60 seconds, and Hello packets of R2 that name R2, 10.0.1.2, as Designated Router. This confirms the stimulus.
2. Every Hello packet of R5 after 75 seconds names R2, 10.0.1.2, as Designated Router, and R3, 10.0.1.3, as Backup Designated Router (RFC2328-ADJ-38, IFST-28).
3. R5 sends Database Description packets to R2 and to R3 before 90 seconds: it becomes adjacent to them (RFC2328-ADJW-2).

## Hello packets on an NBMA network

Checks: **RFC2328-HELLO-20**, **HELLO-21**, **HELLO-23**, **HELLO-24**, **DR-12**, **FLOOD-74** (must), **HELLO-18** (description); covers **RFC2328-ADJ-7**, **ADJ-8**, **HELLO-19**, **IFACE-24** (description), **RHELLO-22** (may).

### Requirement

RFC 2328 §9.5.1, §9.4 and §13.3: on an NBMA network the router sends each Hello packet as a unicast to one neighbor, and its eligibility decides the neighbors that it sends to. An eligible router sends Hello packets to all neighbors that are also eligible, and the Designated Router and the Backup Designated Router also send them to all other neighbors from the moment of their election. A router that is not eligible sends Hello packets to the Designated Router and to the Backup Designated Router, and it answers a Hello packet of any other eligible neighbor. A Link State Update packet goes as a separate unicast to each adjacent neighbor.

### Scenario constants

- The mockup, but L1 is an NBMA network: each of R1, R2, R3 and R5 has the other three routers of L1 as configured neighbors, each with its Router Priority. R1 configures R5 with the Router Priority 1, so that R1 sends Hello packets to R5 until a Hello packet of R5 shows the Router Priority 0. The election gives R2 and R3, as on the broadcast L1.

### Procedure

1. Build the mockup, with an NBMA L1.
2. Start the routers.
3. Observe the Hello and Link State Update packets on L1, until 90 seconds.

### Expected observations

1. On L1, Hello packets of R1, R2, R3 and R5, a Hello packet of R1 to R5, and from 55 seconds on, Hello packets of R2 that name R2, 10.0.1.2, as Designated Router and R3, 10.0.1.3, as Backup Designated Router. This confirms the stimulus.
2. Every Hello packet on L1 goes to the address of one router of L1 (RFC2328-HELLO-18, IFACE-24).
3. From 55 seconds to 90 seconds, each of R1, R2 and R3 sends Hello packets to each of the other two (RFC2328-HELLO-20, ADJ-7).
4. From 55 seconds to 90 seconds, R2 and R3, the Designated Router and the Backup Designated Router, send Hello packets to R5 (RFC2328-HELLO-21, DR-12, ADJ-8).
5. From 55 seconds to 90 seconds, R5 sends Hello packets to R2 and to R3 (RFC2328-HELLO-23).
6. After each Hello packet of R1 to R5, R5 sends a Hello packet to R1 before the next Hello packet of R1 to R5, and before 90 seconds (RFC2328-HELLO-24, HELLO-19, RHELLO-22).
7. Every Link State Update packet on L1 goes to the address of one router of L1 (RFC2328-FLOOD-74).
