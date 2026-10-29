# BGP-4 — English check procedures: the routes

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc4271/catalog.md](../../../standard/rfc4271/catalog.md), [rfc8212/catalog.md](../../../standard/rfc8212/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The routes of the autonomous systems

Checks: **RFC4271-OPS-23**, **DEC-25**, **DEC-28**, **UPDH-10**, **UPDH-11**, **USEND-3** (must), **DEC-24**, **OPS-2**, **DEC-62** (description), **USEND-4** (should not); covers **RFC4271-OPS-8**, **OPS-22**, **DEC-9**, **DEC-10**, **NHOP-15**, **DEC-67**, **USEND-1**, **OPS-1**, **OPS-7**, **OPS-27**, **NHOP-16**, **DEC-34**, **DEC-36** (description), **DEC-21**, **DEC-30**, **USEND-6**, **UPDH-8** (must), **NHOP-14**, **NHOP-17**, **NHOP-18**, **DEC-35** (should), **ORIGR-1**, **ORIGR-3** (may).

### Requirement

RFC 4271 §3, §9.1 and §9.2: a speaker puts each new route from a peer into its Adj-RIB-In, and runs the Decision Process: for each destination it selects the route with the highest preference among those with a resolvable NEXT_HOP, installs it in the Loc-RIB and in the routing table, with the next hop from its NEXT_HOP, and advertises it to its peers by its policy. So the datagrams to a destination follow the routes that the speakers advertise.

### Scenario constants

- The mockup, but H1 sends a UDP datagram to H4 and one to H3 every 5 seconds from 20 seconds on, and H4 sends a UDP datagram to H1 every 5 seconds from 20 seconds on.

### Procedure

1. Build the mockup.
2. Start the speakers, and start the datagrams at 20 seconds.
3. Observe the UPDATE messages and the datagrams on L1, L2 and L3, and the arrival of the datagrams at H1, H3 and H4, until 40 seconds.

### Expected observations

1. On N1, the datagrams of H1, and on N4 the datagrams of H4. This confirms the stimulus.
2. The datagrams of H1 to H4 cross L1, L2 and L3, and arrive at H4; those of H1 to H3 cross L1 and L2, and arrive at H3 (RFC4271-OPS-23, DEC-24, DEC-25, DEC-28, UPDH-10, UPDH-11).
3. The datagrams of H4 to H1 cross L3, L2 and L1, and arrive at H1 (RFC4271-USEND-3, OPS-2, DEC-62).
4. On no connection does a speaker send an UPDATE message for a prefix that repeats the path attributes of its earlier UPDATE message for that prefix (RFC4271-USEND-4).

## Overlapping routes

Checks: **RFC4271-OVL-1**, **OVL-2** (must), **OVL-4** (should not); covers **RFC4271-OPS-3**, **DEC-62** (description).

### Requirement

RFC 4271 §9.1.4: a speaker that receives a less specific and a more specific route considers both by its policy, installs both or their aggregate, and does not de-aggregate a route. The datagrams to an address of the more specific route then follow that route.

### Scenario constants

- The mockup, but R3 also originates 192.168.0.0/16, a less specific prefix than N4, with N3 as its destination; and H1 sends a UDP datagram to H4 every 5 seconds from 20 seconds on.

### Procedure

1. Build the mockup, with the second network of R3.
2. Start the speakers, and start the datagrams at 20 seconds.
3. Observe the UPDATE messages on L1, L2 and L3, the datagrams on L3 and N3, and their arrival at H4, until 40 seconds.

### Expected observations

1. On L2, UPDATE messages of R3 for 192.168.0.0/16 and for N4. This confirms the stimulus.
2. R2 sends both prefixes to R1, and the datagrams of H1 to H4 arrive at H4 over L3, and not on N3 (RFC4271-OVL-1, OVL-2).
3. Every prefix in the NLRI of every UPDATE message is one that a speaker originates: N1, N3, N4 or 192.168.0.0/16. No speaker sends a more specific part of a route (RFC4271-OVL-4).

## The default policy of an external session

Checks: **RFC8212-EBGP-2**, **EBGP-3** (must not); covers **RFC8212-EBGP-1** (may).

### Requirement

RFC 8212 §3: when no explicit import policy is applied to an external session, the routes in its Adj-RIB-In are not eligible for the Decision Process; when no explicit export policy is applied to it, the speaker adds no route to its Adj-RIB-Out. With no policy, an external session carries no route in either direction.

### Scenario constants

- The mockup, but no external session has an explicit import or export policy.

### Procedure

1. Build the mockup, with no policy on L2 and L3.
2. Start the speakers.
3. Observe the UPDATE messages on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L2 and L3, the sessions reach Established: KEEPALIVE messages of both speakers after their OPEN messages. This confirms the stimulus.
2. No UPDATE message on L2 or L3 holds NLRI (RFC8212-EBGP-3).
3. No UPDATE message on L1 holds N3 or N4, the routes that R2 could have only from its external peer R3 (RFC8212-EBGP-2).
