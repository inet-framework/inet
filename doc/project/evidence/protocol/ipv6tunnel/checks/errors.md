# IPv6 tunnel — English check procedures: errors inside the tunnel

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2473/catalog.md](../../../standard/rfc2473/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## An error inside the tunnel

Checks: **RFC2473-ERR-3**, **ERR-4**, **ERR-11**, **ERR-13**, **ERR-14**, **ERR-15**, **ICMP-1**, **ICMP-2**, **ICMP-3**, **ICMP-5**, **ICMP-8**, **ICMP-11**, **ICMP-12**, **ICMP-13**, **ICMP-14**, **ICMP-15** (description), **ERR-7** (must (lower case)); covers **RFC2473-ERR-1**, **ERR-2**, **ERR-5**, **ERR-6**, **ERR-8**, **ERR-9**, **ERR-10**, **ERR-12** (description).

### Requirement

RFC 2473 §8, §8.1 and §8.2: a node inside the tunnel reports an error to the source of the tunnel packet, the entry point, with the tunnel packet, which holds the original packet, as the ICMP payload. The entry point must relay the report to the source of the original packet. It takes the original packet out of the tunnel packet, and builds an ICMPv6 message with the original packet as its payload. The source of the message is a valid unicast address of the outgoing interface, and its destination is the source of the original packet. For a hop limit exceeded and for an unreachable node inside the tunnel, the message has the Type 1, "unreachable node", and the Code 3, "address unreachable".

### Scenario constants

- Two runs.
- Run 1, an unreachable node: the path and the tunnel T, but the exit-point node address of T is 2001:db8:4::c, an address of C on L4, and I has no route to L4. I cannot forward the tunnel packets.
- Run 2, a hop limit exceeded: the path and the tunnel T, with the tunnel hop limit 1. I receives the tunnel packets with the Hop Limit 1 and cannot forward them.
- Flow 2000.

### Procedure

1. Build the path, and configure the routes and the tunnel T of the run.
2. Start flow 2000 at A.
3. Observe the frames of B on L1 and L2, and of I on L2.

### Expected observations

1. On L2, from B, tunnel packets of T that carry the datagrams of flow 2000; run 2: their tunnel header has the Hop Limit 1. This confirms the stimulus.
2. On L2, from I, an ICMPv6 error message to 2001:db8:2::b that carries a tunnel packet of flow 2000, with its tunnel header and its original header: run 1 a Destination Unreachable, run 2 a Time Exceeded (RFC2473-ERR-3, ERR-4, ICMP-1, ICMP-3).
3. On L1, from B, an ICMPv6 message to 2001:db8:1::a with the Type 1 and the Code 3 (RFC2473-ERR-7, ERR-15, ICMP-2, ICMP-5, ICMP-8, ICMP-11, ICMP-14, ICMP-15).
4. Its Source Address is 2001:db8:1::b, the address of B on L1, the outgoing interface, and its Destination Address is 2001:db8:1::a, the source of the original packet (RFC2473-ERR-14, ICMP-12, ICMP-13).
5. Its payload starts with the original header, from 2001:db8:1::a to 2001:db8:4::d, and holds no tunnel header (RFC2473-ERR-11, ERR-13).

### Notes

- The report of I (observation 2) is the IPv6 rule for a node that cannot forward a packet; RFC 2473 §8 only says where it goes. The relay of B (observations 3 to 5) is the rule of RFC 2473.
- Run 2 needs a configured tunnel hop limit, a value of the tunnel state of §6.3.
