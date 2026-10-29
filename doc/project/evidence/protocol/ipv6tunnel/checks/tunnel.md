# IPv6 tunnel — English check procedures: inside the tunnel and at the exit point

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2473/catalog.md](../../../standard/rfc2473/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Processing inside the tunnel

Checks: **RFC2473-PROC-1** (description); covers **RFC2473-SIZE-1** (description).

### Requirement

RFC 2473 §3.2: the intermediate nodes in the tunnel process the tunnel packets according to the IPv6 protocol. For such a node, a tunnel packet is an IPv6 packet from the entry point to the exit point: it forwards the packet by the tunnel header and lowers the Hop Limit of the tunnel header, and it does not change the original packet.

### Scenario constants

- The path and the tunnel T, with no change. Flow 2000.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of B on L2 and of I on L3.

### Expected observations

1. On L3, from I, tunnel packets that carry the datagrams of flow 2000. This confirms the stimulus.
2. In each, the tunnel header has the same Source Address and Destination Address as on L2, and a Hop Limit one less than the tunnel header of the same datagram on L2 (RFC2473-PROC-1).
3. The original header has the same Hop Limit as in the tunnel packet of the same datagram on L2 (RFC2473-PROC-1).

## Decapsulation at the exit point

Checks: **RFC2473-DEC-1**, **DEC-3**, **DEC-4**, **DEC-5**, **DEC-6**, **TUN-2**, **ENG-13** (description); covers **RFC2473-DEC-2**, **ENG-1**, **ENG-3**, **ENG-11**, **SIZE-4** (description).

### Requirement

RFC 2473 §3, §3.3 and §3.4: a node that receives a tunnel packet for its exit-point address processes the tunnel headers in its IPv6 layer. When the Next Header has the value of the IPv6 tunnel protocol, the node discards the tunnel headers and passes the original packet to its IPv6 layer. An original packet for another node goes onto a link towards its destination.

### Scenario constants

- The path and the tunnel T, with no change. Flow 2000.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of I on L3 and of C on L4, and the datagrams that D delivers.

### Expected observations

1. On L3, from I, tunnel packets to 2001:db8:3::c that carry the datagrams of flow 2000. This confirms the stimulus.
2. On L4, from C, the datagrams of flow 2000 with one IPv6 header: the Source Address 2001:db8:1::a, the Destination Address 2001:db8:4::d, the Next Header 17 (RFC2473-DEC-1, DEC-3, DEC-4, DEC-5, DEC-6, ENG-13).
3. D delivers the five datagrams of flow 2000, each with 100 octets of payload (RFC2473-TUN-2).

## The exit point as the destination

Checks: **RFC2473-DEC-7**, **ENG-12** (description).

### Requirement

RFC 2473 §3.3 and §3.4: the exit point and the destination of the original packet can be the same node. A decapsulated original packet for the exit point goes to its upper layer (path 3 of Fig. 5).

### Scenario constants

- The path and the tunnel T, but the tunnel route of B sends the packets to 2001:db8:4::c, an address of C, into the tunnel, and not those to D.
- "Flow 2010": UDP datagrams from port 1010 of A to port 2010 of C (2001:db8:4::c), with 100 octets of payload, one each second from 1 second to 5 seconds. C has an application on port 2010.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2010 at A.
3. Observe the frames of B on L2 and of C on L4, and the datagrams that C delivers.

### Expected observations

1. On L2, from B, tunnel packets to 2001:db8:3::c that carry the datagrams of flow 2010. This confirms the stimulus.
2. C delivers the five datagrams of flow 2010 (RFC2473-DEC-7, ENG-12).
3. On L4, from C, no datagram of flow 2010 (RFC2473-ENG-12).

## A tunnel in one direction

Checks: **RFC2473-TUN-5**, **TUN-6** (description).

### Requirement

RFC 2473 §3: an IPv6 tunnel is a unidirectional mechanism: the tunnel packets travel in one direction, from the entry point to the exit point. Two tunnels in opposite directions give a bi-directional tunnel: the entry point of one is the exit point of the other.

### Scenario constants

- Two runs. Run 1: the path and the tunnel T, with no change. Run 2: also a tunnel T' from C to B, with the entry-point node address 2001:db8:3::c and the exit-point node address 2001:db8:2::b, and a tunnel route of C that sends the packets to A (2001:db8:1::a) into T'.
- Flow 2000, and D sends each datagram of flow 2000 back to A, from port 2000 to port 1000: the replies.

### Procedure

1. Build the path, and configure the routes and the tunnels of the run.
2. Start flow 2000 at A.
3. Observe the frames of C on L3, and the replies that A receives.

### Expected observations

1. On L3, from C, the replies of D. This confirms the stimulus.
2. Run 1: on L3, from C, each reply has one IPv6 header, from 2001:db8:4::d to 2001:db8:1::a: the tunnel T carries nothing from C to B (RFC2473-TUN-5).
3. Run 2: on L3, from C, each reply travels in a tunnel packet from 2001:db8:3::c to 2001:db8:2::b, and A receives the five replies (RFC2473-TUN-6).
