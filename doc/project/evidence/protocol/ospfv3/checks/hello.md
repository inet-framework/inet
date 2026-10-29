# OSPFv3 — English check procedures: the Hello protocol and the election

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc5340/catalog.md](../../../standard/rfc5340/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Hello packets

Checks: **RFC5340-PROC-16**, **PROC-20** (must), **PROC-17**, **HELLOF-6**, **HELLOF-7**, **HELLOF-9**, **HELLOF-10**, **HELLOF-11**, **HELLOF-16**, **OPT-2**, **PROC-51** (description), **PROC-23**, **OPT-3** (should); covers **RFC5340-STRUCT-8**, **STRUCT-10**, **PROC-15**, **PROC-52**, **PROC-53**, **HELLOF-1**, **HELLOF-2**, **HELLOF-3**, **HELLOF-5**, **OPT-1**, **OPT-6**, **OPT-9**, **PROC-50**, **RFC2328-HELLO-11**, **HELLO-2**, **HELLO-3**, **RFC5340-STRUCT-28**, **PROC-44**, **PROC-46**, **OPT-10**, **OPT-11**, **PROC-22** (description), **OPT-7** (should (set to 0, ignore), may (reassigned later)), **STRUCT-9** (may), **ENC-9** (should).

### Requirement

RFC 5340 §4.2.1.1, §4.2.2.1, A.2 and A.3.2: a router sends Hello packets out each interface, with the Interface ID of the interface, its Router Priority, its 24-bit Options, the HelloInterval and the RouterDeadInterval of the interface, the Designated Router and the Backup Designated Router, and the Router IDs of the routers from which it received a Hello packet within RouterDeadInterval. The Hello packet has no Network Mask field. The E-bit is set in an area that is not a stub area, and the router clears the unrecognized bits. A receiver identifies its neighbors by Router ID.

### Scenario constants

- The mockup, with no change.

### Size or value arithmetic

- A Hello packet is 16 octets of header, 20 octets of fixed fields, and 4 octets for each neighbor: 36 + 4n octets.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R1, R2, R3 and R5 on L1, from 60 seconds to 90 seconds.

### Expected observations

1. On L1, Hello packets from R1, R2, R3 and R5. This confirms the stimulus.
2. Every Hello packet has the length 36 + 4n octets for its n neighbors: it holds no Network Mask (RFC5340-PROC-17).
3. All Hello packets of one router on L1 carry the same Interface ID (RFC5340-PROC-16, HELLOF-6).
4. Every Hello packet has the HelloInterval 10, the RouterDeadInterval 40, and the Router Priority of its sender: 1 for R1 and R3, 2 for R2, 0 for R5 (RFC5340-HELLOF-7, HELLOF-10, HELLOF-11).
5. Every Hello packet has the Options 0x000013: V6, E and R set, every other bit 0 (RFC5340-PROC-20, PROC-23, HELLOF-9, OPT-2, OPT-3).
6. The Neighbor list of every Hello packet holds the Router IDs of the three other routers of L1, and nothing else (RFC5340-HELLOF-16, PROC-51).

## The election of the Designated Router

Checks: **RFC5340-STRUCT-24**, **PROC-18**, **PROC-19**, **HELLOF-12**, **HELLOF-14**, **HELLOF-13**, **HELLOF-15** (description); covers **RFC5340-STRUCT-23**, **STRUCT-29**, **STRUCT-30**, **PROC-54**, **HELLOF-8**, **RFC2328-DR-3**, **DR-7**, **DR-9**, **DR-15**, **IFST-45**, **IFACE-21** (description), **IFST-10** (must not (is not allowed)), **RFC2328-DR-5** (description), **RFC2328-DR-6** (description), **RFC2328-DR-8** (description).

### Requirement

RFC 5340 §4.1.2, §4.2.1.1 and A.3.2: the election of the Designated Router and the Backup Designated Router is that of RFC 2328 §9.4. The Hello packet names them by Router ID, with 0.0.0.0 for a role that is not yet chosen. With the mockup, the interfaces to L1 elect no router in the state Waiting, and then elect R2 and R3.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R1, R2, R3 and R5 on L1, until 90 seconds.

### Expected observations

1. On L1, Hello packets of the four routers before 39 seconds and after 65 seconds. This confirms the stimulus.
2. Every Hello packet on L1 before 39 seconds has the Designated Router ID 0.0.0.0 and the Backup Designated Router ID 0.0.0.0 (RFC5340-PROC-19, HELLOF-13, HELLOF-15).
3. Every Hello packet on L1 after 65 seconds names R2, 2.2.2.2, as Designated Router (RFC5340-STRUCT-24, PROC-18, HELLOF-12).
4. Every Hello packet on L1 after 65 seconds names R3, 3.3.3.3, as Backup Designated Router (RFC5340-HELLOF-14).
5. No Hello packet names R5, 5.5.5.5, as Designated Router or as Backup Designated Router, and no router names itself in both fields.
