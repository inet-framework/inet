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
5. The Neighbor list of every Hello packet holds the Router IDs of the three other routers of L1, and nothing else (RFC2328-HELLO-11, HELLOF-16).

## Hello packets on a point-to-point network

Checks: **RFC2328-HELLOF-13**, **HELLOF-15**, **IFST-12** (description); covers **RFC2328-HELLO-5**, **SEND-16**, **HELLO-1**, **IFST-11**, **RHELLO-13**, **RHELLO-8**, **IFACE-2** (description).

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
5. The Neighbor list of the Hello packets of R3 holds 10.0.3.1, and that of R4 holds 10.0.2.1.

## The election of the Designated Router

Checks: **RFC2328-IFST-10** (must not (is not allowed)), **DR-3**, **DR-7**, **DR-9**, **DR-15**, **IFACE-21**, **HELLOF-12**, **HELLOF-14**, **HELLO-12**, **IFST-45** (description); covers **RFC2328-DR-1**, **DR-2**, **DR-5**, **DR-6**, **DR-8**, **IFACE-20**, **IFACE-30**, **IFACE-34**, **IFST-42**, **IFST-22**, **ADJ-30**, **ADJ-44**, **ADJ-48**, **HELLOF-10**, **HELLOF-13**, **HELLOF-15**, **IFACE-28**, **IFACE-31**, **IFST-1**, **IFST-9**, **IFST-13**, **IFST-15**, **IFST-20**, **IFST-27**, **IFST-28**, **IFST-41**, **IFST-46**, **DR-4**, **DR-10**, **DR-14**, **IFACE-19**, **IFACE-25**, **IFACE-27**, **NBR-17**, **NBR-18**, **RHELLO-17**, **RHELLO-18**, **RHELLO-19**, **RHELLO-20**, **RHELLO-21**, **ADJ-3**, **ADJ-5**, **ADJ-36**, **ADJ-37**, **ADJ-39**, **IFST-39**, **IFACE-9**, **IFST-30**, **NBST-31** (description), **DR-11** (should).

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
