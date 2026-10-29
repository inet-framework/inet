# IPv6 tunnel — English check procedures: nested tunnels and their limits

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2473/catalog.md](../../../standard/rfc2473/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

The checks of this file add an inner tunnel to the path:

- **The inner tunnel from I.** An IPv6 tunnel from I to C, with the entry-point node address 2001:db8:3::1 and the exit-point node address 2001:db8:4::c, an address of C. A tunnel route of I sends the packets to 2001:db8:3::c, the exit point of T, into it. The packets to 2001:db8:4::c go by the route of L4, so the tunnel packets of the inner tunnel do not enter the inner tunnel again. C is the exit point of both tunnels.
- **The inner tunnel from B.** An IPv6 tunnel from B to I, with the entry-point node address 2001:db8:2::b and the exit-point node address 2001:db8:2::1. A tunnel route of B sends the packets to 2001:db8:3::c into it. B is the entry point of both tunnels.

## Nested encapsulation

Checks: **RFC2473-NEST-1**, **NEST-2**, **NEST-3**, **ENG-2**, **ENG-5**, **ENG-9**, **ENG-14**, **LOOP-6** (description); covers **RFC2473-NEST-4**, **NEST-5** (description).

### Requirement

RFC 2473 §3.4 and §4: when a hop of a tunnel is a tunnel, the entry point of the inner tunnel treats the tunnel packets that it receives as original packets and encapsulates them. The result is a tunnel packet of the inner tunnel and a nested tunnel packet of the outer tunnel. A node can be the entry point of both tunnels (path 8 of Fig. 5) or the exit point of both (path 7); the exit point of both decapsulates twice. A nested encapsulation does not lower the Hop Limit of the original packet (§4.1.3 (a)).

### Scenario constants

- Two runs. Run 1: the path, the tunnel T and the inner tunnel from I. Run 2: the path, the tunnel T and the inner tunnel from B.
- Flow 2000, whose datagrams leave A with the Hop Limit 40.

### Size or value arithmetic

- Run 1, on L3: the inner tunnel header (40), the tunnel header of T (40), and the original packet (148): 228 octets. Run 2, on L2: the same three parts. The original Hop Limit on L4 is 38, as without the inner tunnel: B and C forward the original packet, and the nested encapsulation does not count.

### Procedure

1. Build the path, and configure the routes and the tunnels of the run.
2. Start flow 2000 at A.
3. Observe the frames of B on L2, of I on L3 and of C on L4, and the datagrams that D delivers.

### Expected observations

1. Run 1: on L2, from B, tunnel packets of T that carry the datagrams of flow 2000. Run 2: on L2, from B, packets with three IPv6 headers that carry them. This confirms the stimulus.
2. Run 1: on L3, from I, packets with three IPv6 headers: the first from 2001:db8:3::1 to 2001:db8:4::c with the Next Header 41, the second from 2001:db8:2::b to 2001:db8:3::c with the Next Header 41, the third the original header (RFC2473-NEST-1, NEST-2, NEST-3, ENG-9).
3. Run 2: on L2, from B, the first IPv6 header is from 2001:db8:2::b to 2001:db8:2::1 with the Next Header 41, the second from 2001:db8:2::b to 2001:db8:3::c with the Next Header 41, the third the original header (RFC2473-ENG-5); and on L3, from I, the packets have two IPv6 headers, the tunnel header of T and the original header (RFC2473-NEST-3).
4. On L4, from C, the datagrams of flow 2000 with one IPv6 header, and D delivers the five datagrams (RFC2473-ENG-2, ENG-14).
5. On L4, the Hop Limit of each datagram is 38 (RFC2473-LOOP-6).

## The encapsulation limit of a nested tunnel

Checks: **RFC2473-LIM-1** (may (lower case)), **LIM-2**, **LIM-6**, **LIM-7**, **LIM-8**, **LIM-9**, **LIM-10**, **LIM-12**, **LIM-14**, **LIM-21**, **LIM-23**, **LIM-25**, **HDR-9**, **EXT-2**, **EXT-3**, **EXT-4**, **EXT-5**, **EXT-6**, **EXT-7**, **EXT-8**, **EXT-9**, **EXT-10**, **EXT-11**, **STATE-19** (description), **LIM-13**, **LIM-20**, **LIM-22** (must (lower case)); covers **RFC2473-TERM-3**, **NEST-8**, **NEST-9**, **LIM-4**, **LIM-11**, **LIM-15**, **LOOP-7**, **STATE-16**, **STATE-17** (description).

### Requirement

RFC 2473 §4.1.1, §5.1 and §6.6: an entry point configured with an encapsulation limit puts, between the tunnel header and the original header, a Destination Options header with a Tunnel Encapsulation Limit option of the configured limit. Every entry point examines the packets that enter its tunnel, left to right, for such an option; when it finds one with a limit that is not zero, it adds an option of its own, with a limit one less. The exit point removes the option with the tunnel headers.

### Scenario constants

- Run 1 of [Nested encapsulation](#nested-encapsulation): the path, the tunnel T and the inner tunnel from I. The tunnel T has the encapsulation limit 1; the inner tunnel has none.
- Flow 2000.

### Size or value arithmetic

- The Destination Options header with the option alone is 8 octets (§5.1): the Next Header (1), the Hdr Ext Len 0 (1), the option of type 4 with the length 1 and the limit (3), and a PadN option of type 1 with the length 1 and one zero octet (3). Its octets, for the limit L: `41, 0, 4, 1, L, 1, 1, 0`.
- On L2 the tunnel packet is 40 + 8 + 148 = 196 octets, and the tunnel header has the Payload Length 156.

### Procedure

1. Build the path, and configure the routes, the tunnels and the encapsulation limit of T.
2. Start flow 2000 at A.
3. Observe the frames of B on L2, of I on L3 and of C on L4, and the datagrams that D delivers.

### Expected observations

1. On L2, from B, tunnel packets of T that carry the datagrams of flow 2000, whose tunnel header has the Next Header 60, followed by a Destination Options header. This confirms the stimulus.
2. The octets of that Destination Options header are `41, 0, 4, 1, 1, 1, 1, 0`: a Tunnel Encapsulation Limit option with the limit 1, then a PadN option (RFC2473-LIM-1, LIM-2, LIM-6 to LIM-10, LIM-22, LIM-23, HDR-9, EXT-2 to EXT-11, STATE-19).
3. On L3, from I, the inner tunnel header has the Next Header 60, and the Destination Options header that follows it holds a Tunnel Encapsulation Limit option with the limit 0, one less than the limit in the packet from B (RFC2473-LIM-12, LIM-13, LIM-14, LIM-20, LIM-21).
4. On L4, from C, the datagrams of flow 2000 with one IPv6 header and no Destination Options header, and D delivers the five datagrams (RFC2473-LIM-25).

### Notes

- In observation 3 the search of I stops at the Destination Options header with the option, the first of the stop conditions of §4.1.1 (a). A header that cannot be parsed, the fourth condition, needs a crafted packet: level 3.

## An encapsulation limit of zero

Checks: **RFC2473-LIM-16**, **LIM-17**, **LIM-18**, **LIM-19**, **ICMP-6**, **ICMP-7** (description); covers **RFC2473-LIM-5** (may not (lower case)), **ICMP-14**, **ICMP-15** (description).

### Requirement

RFC 2473 §4.1.1 (b) and §8.1 to §8.2: when an entry point finds a Tunnel Encapsulation Limit option with the limit zero in a packet that enters its tunnel, it discards the packet. It sends an ICMPv6 Parameter Problem with the Code 0 to the source of the packet, the previous entry point, and the Pointer points to the third octet of the option, the octet with the limit. The previous entry point relays the problem to the source of the original packet, as an "unreachable node" with "address unreachable".

### Scenario constants

- As [The encapsulation limit of a nested tunnel](#the-encapsulation-limit-of-a-nested-tunnel), but the tunnel T has the encapsulation limit 0.
- Flow 2000.

### Size or value arithmetic

- The Pointer counts from the first octet of the packet in error, the tunnel packet of T: the tunnel header (octets 0 to 39), then the Next Header (40) and the Hdr Ext Len (41) of the Destination Options header, then the option type (42), the option length (43) and the limit (44). The Pointer is 44.

### Procedure

1. Build the path, and configure the routes, the tunnels and the encapsulation limit of T.
2. Start flow 2000 at A.
3. Observe the frames of B on L1 and L2, and of I on L2 and L3, and the datagrams that D delivers.

### Expected observations

1. On L2, from B, tunnel packets of T that carry the datagrams of flow 2000 with a Tunnel Encapsulation Limit option of the limit 0. This confirms the stimulus.
2. On L3, from I, no packet of flow 2000, and D delivers no datagram of flow 2000 (RFC2473-LIM-16).
3. On L2, from I, an ICMPv6 Parameter Problem to 2001:db8:2::b with the Code 0 (RFC2473-LIM-17, LIM-18, ICMP-6).
4. Its Pointer is 44 (RFC2473-LIM-19).
5. On L1, from B, an ICMPv6 message to 2001:db8:1::a with the Type 1 and the Code 3 (RFC2473-ICMP-7, ICMP-14, ICMP-15).

### Notes

- §8.1 calls a Parameter Problem about an option "with a Tun Encap Lim field value set to one" the sign of too many encapsulations (`rfc2473.txt:1508-1510`), but §4.1.1 (b), §8.2 and §8.3 speak of the value zero (`rfc2473.txt:758-767`, `rfc2473.txt:1577-1579`). The check follows the procedure of §4.1.1 (b), the value zero.

## Loopback encapsulation

Checks: **RFC2473-LOOP-1** (must (lower case)); covers **RFC2473-LOOP-2**, **LOOP-3** (should (lower case "recommended")), **LIM-26** (should (lower case)).

### Requirement

RFC 2473 §4.1.2: loopback encapsulation must be avoided. It takes place when an entry point encapsulates tunnel packets that it originates and that are destined to itself, and it can give an infinite processing loop in the entry point. The recommended means: reject the configuration of a tunnel whose entry point and exit point addresses belong to the same node, and reject the encapsulation of a packet whose tunnel address pair equals its own address pair.

### Scenario constants

- The path and the tunnel T, but the exit-point node address of T is 2001:db8:2::b, an address of B itself.
- Flow 2000, whose datagrams leave A with the Hop Limit 40.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of A on L1, and the packets that B puts into the tunnel T.

### Expected observations

1. On L1, from A, the datagrams of flow 2000. This confirms the stimulus.
2. B puts no datagram of flow 2000 into the tunnel T more than once (RFC2473-LOOP-1).

### Notes

- A node that rejects the configuration of T passes observation 2, because it puts no packet into T at all; so does a node that rejects the encapsulation of the looped packet. A node with neither means puts the same datagram into T again after each decapsulation.
