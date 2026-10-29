# OSPFv2 — English check procedures: the flooding and the routes

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2328/catalog.md](../../../standard/rfc2328/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Flooding of an LSA that the Backup Designated Router receives

Checks: **RFC2328-FLOOD-72** (should), **FLOOD-66**, **FLOOD-63**, **FLOOD-53**, **ADJ-40**, **SEND-19** (description), **FLOOD-50** (must); covers **RFC2328-FLOOD-68**, **FLOOD-12**, **FLOOD-69**, **FLOOD-6**, **FLOOD-55**, **FLOOD-48**, **FLOOD-49** (must), **FLOOD-14**, **FLOOD-17**, **FLOOD-58**, **FLOOD-64**, **FLOOD-71**, **LSUF-2**, **LSUF-4**, **SEND-2**, **FLOOD-57**, **FLOOD-65**, **FLOOD-4**, **FLOOD-16**, **FLOOD-18**, **FLOOD-59**, **FLOOD-51**, **ENC-11**, **ENC-14**, **IFACE-17** (description), **FLOOD-1** (may).

### Requirement

RFC 2328 §13 and §13.3: a router floods a new LSA out each interface of its area, to its adjacent neighbors, but not back to the neighbor from which it received the LSA. On a broadcast network the Designated Router and the Backup Designated Router send their Link State Update packets to AllSPFRouters. When a router received the LSA on a broadcast interface from the Designated Router or the Backup Designated Router, it does not flood the LSA back out that interface, because the other routers of the network received it already.

### Scenario constants

- The mockup, but R4 starts OSPF at 60 seconds. R3, the Backup Designated Router of L1, then receives the Router-LSA of R4 on L2, and originates a new Router-LSA with its link to R4.

### Procedure

1. Build the mockup.
2. Start the routers; start R4 at 60 seconds.
3. Observe the Link State Update packets on L1 and L2, from 60 seconds to 90 seconds.

### Expected observations

1. On L1, from R3, a Link State Update packet with the Router-LSA of R4. This confirms the stimulus.
2. Every Link State Update packet on L1 from R2 or R3 that is not a retransmission goes to 224.0.0.5 (RFC2328-FLOOD-72, ADJ-40, SEND-19).
3. No router other than R3 sends the Router-LSA of R4 onto L1 in a Link State Update packet to 224.0.0.5 or 224.0.0.6 (RFC2328-FLOOD-66).
4. R3 does not send the Router-LSA of R4 back onto L2 (RFC2328-FLOOD-63).
5. R3 sends its own new Router-LSA, with the link to R4, onto L1 and onto L2 (RFC2328-FLOOD-50, FLOOD-53, FLOOD-68).

## Flooding of an LSA of a router that is not the Designated Router

Checks: **RFC2328-FLOOD-73**, **ORIG-21** (should), **FLOOD-67**, **SEND-20** (description), **FLOOD-68** (must); covers **RFC2328-FLOOD-53**, **FLOOD-58**, **ORIG-1**, **NLSA-6**, **ORIG-20**, **IFST-17**, **ADJ-49** (description), **FLOOD-50** (must), **FLOOD-15** (should).

### Requirement

RFC 2328 §12.4 and §13.3: on a broadcast network a router that is neither the Designated Router nor the Backup Designated Router sends its Link State Update packets to AllDRouters, 224.0.0.6. The Designated Router floods an LSA that it received from such a router back out the same interface, to AllSPFRouters. The Backup Designated Router does not flood an LSA back out the interface on which it received it. When a neighbor becomes fully adjacent, the Designated Router originates a new Network-LSA.

### Scenario constants

- The mockup, but R5 starts OSPF at 60 seconds. R5, with the Router Priority 0, then becomes adjacent to R2 and R3 and originates its Router-LSA.

### Procedure

1. Build the mockup.
2. Start the routers; start R5 at 60 seconds.
3. Observe the Link State Update packets on L1 and L2, from 60 seconds to 90 seconds.

### Expected observations

1. On L1, from R5, a Link State Update packet with the Router-LSA of R5. This confirms the stimulus.
2. Every Link State Update packet on L1 from R5 or R1 that is not a retransmission goes to 224.0.0.6 (RFC2328-FLOOD-73, SEND-20).
3. R2 sends the Router-LSA of R5 back onto L1, in a Link State Update packet to 224.0.0.5 (RFC2328-FLOOD-68).
4. R3 does not send the Router-LSA of R5 back onto L1 in a Link State Update packet to 224.0.0.5 or 224.0.0.6, and it sends the LSA onto L2 (RFC2328-FLOOD-67).
5. R2 sends a new Network-LSA that lists 10.0.1.4, the Router ID of R5 (RFC2328-ORIG-21).

## The acknowledgment of LSAs

Checks: **RFC2328-LSACK-1**, **LSACK-16** (must), **LSACK-4**, **LSACK-12**, **LSACK-18**, **LSAKF-6**, **RACK-3**, **RXMT-2** (description); covers **RFC2328-LSACK-2**, **LSACK-5**, **LSACK-17**, **LSAKF-1**, **LSAKF-3**, **LSAKF-5**, **FLOOD-3**, **FLOOD-20**, **RXMT-1**, **LSAKF-2**, **LSAKF-4**, **LSACK-10**, **NBR-19** (description), **LSACK-3** (may), **FLOOD-2** (must).

### Requirement

RFC 2328 §13.5, §13.6, §13.7 and A.3.6: a router acknowledges each new LSA that it receives in a Link State Update packet. For an LSA that it does not flood back out the receiving interface, it sends a delayed acknowledgment, as a Link State Acknowledgment packet out that interface: on a broadcast network to AllSPFRouters in the state DR or Backup, and to AllDRouters in other states; a router in the state Backup acknowledges so only an LSA that came from the Designated Router. The acknowledgment holds the header of the LSA. The sender of the LSA then removes it from the retransmission list of the neighbor, and retransmits it no more.

### Scenario constants

- The mockup, but R4 starts OSPF at 60 seconds. R3 then floods the Router-LSA of R4 onto L1.

### Procedure

1. Build the mockup.
2. Start the routers; start R4 at 60 seconds.
3. Observe the Link State Update and Link State Acknowledgment packets on L1 and L2, from 60 seconds to 90 seconds.

### Expected observations

1. On L1, from R3, a Link State Update packet with the Router-LSA of R4. This confirms the stimulus.
2. R1, R2 and R5 each send onto L1 a Link State Acknowledgment packet with the header of that instance of the Router-LSA of R4 (RFC2328-LSACK-1, LSACK-4, LSACK-12, LSACK-16).
3. The acknowledgments of R1 and R5 go to 224.0.0.6, and that of R2 goes to 224.0.0.5 (RFC2328-LSACK-18).
4. The LSA header in each acknowledgment has the LS type, the Link State ID, the Advertising Router, the LS sequence number and the LS checksum of the instance that R3 flooded (RFC2328-LSAKF-6).
5. After the acknowledgment of a router, R3 sends that instance to that router no more, until 90 seconds (RFC2328-RACK-3, RXMT-2).

## The routes of the area

Checks: **RFC2328-SPF-4**, **SPF-38**, **SPF-43**, **SPF-44**, **SPF-47**, **SPF-56**, **SPF-57**, **SPF-61** (description), **SPF-59** (must (required)); covers **RFC2328-SPF-13**, **SPF-17**, **SPF-27**, **SPF-30**, **SPF-52**, **LSAH-6**, **AREA-16**, **SPF-25**, **SPF-62**, **SPF-21**, **SPF-23**, **SPF-48**, **SPF-3**, **SPF-14**, **SPF-15**, **SPF-16**, **SPF-18**, **SPF-19**, **SPF-26**, **SPF-31**, **SPF-32**, **SPF-41**, **SPF-42**, **SPF-49**, **SPF-53**, **SPF-55**, **LSDB-10**, **STRUCT-13** (description), **SPF-51**, **SPF-1** (must).

### Requirement

RFC 2328 §16.1 and §16.1.1: each router calculates the shortest-path tree of its area from the Router-LSAs and the Network-LSAs, with itself as the root, and then adds the stub networks. A route to a network of the area goes through the next hops of the shortest path: a router on a shared network is reached at its interface address on that network, and a directly connected network or a router over a point-to-point interface needs no next hop address.

### Scenario constants

- The mockup, but H1 sends a UDP datagram of 100 octets to H2, 10.0.3.2, every 5 seconds from 70 seconds on, through R1. The shortest path from R1 to L3 is R1, L1, R3, L2, R4, L3, with the cost 1 + 2 + 1 = 4.

### Procedure

1. Build the mockup.
2. Start the routers, and start the datagrams of H1 at 70 seconds.
3. Observe the datagrams to 10.0.3.2 on L1, L2 and L3, from 70 seconds to 90 seconds.

### Expected observations

1. On L1, from H1, datagrams to 10.0.3.2. This confirms the stimulus.
2. R1 sends each datagram onto L1, and R3 receives it from L1 (RFC2328-SPF-4, SPF-56, SPF-57, SPF-61).
3. R3 sends each datagram onto L2 (RFC2328-SPF-59, SPF-38).
4. R4 sends each datagram onto L3, and H2 receives it (RFC2328-SPF-43, SPF-44, SPF-47).
