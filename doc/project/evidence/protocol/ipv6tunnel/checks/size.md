# IPv6 tunnel — English check procedures: packet size and the tunnel MTU

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2473/catalog.md](../../../standard/rfc2473/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

The IPv6 minimum link MTU is 1280 octets. With a Path MTU of 1280 from B to C, the tunnel MTU is 1280 − 40 = 1240 octets.

## A tunnel packet too big for the first link

Checks: **RFC2473-SIZE-2** (must (lower case)), **SIZE-5**, **SIZE-9**, **SIZE-10** (description); covers **RFC2473-NEST-6** (may (lower case)), **SIZE-4** (description).

### Requirement

RFC 2473 §7 and §7.1 (b): a tunnel packet starts at the entry point, so the entry point must support its fragmentation. When an IPv6 original packet that is not larger than the IPv6 minimum link MTU exceeds the tunnel MTU, the entry point encapsulates it and fragments the tunnel packet into fragments that do not exceed the Path MTU to the exit point. The exit point reassembles the fragments into the tunnel packet before it finds the original packet in it.

### Scenario constants

- The path and the tunnel T, but L2 has the MTU 1280. The Path MTU from B to C is 1280, and the tunnel MTU is 1240.
- Flow 2000 with 1232 octets of payload in each datagram.

### Size or value arithmetic

- The original packet: 40 + 8 + 1232 = 1280 octets, not larger than the minimum link MTU, and larger than the tunnel MTU. The tunnel packet: 1320 octets, larger than the Path MTU, so it travels in two fragments.

### Procedure

1. Build the path, configure the MTU of L2, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of A on L1, of B on L2 and of C on L4, and the datagrams that D delivers.

### Expected observations

1. On L1, from A, the datagrams of flow 2000, each an IPv6 packet of 1280 octets. This confirms the stimulus.
2. On L2, from B, fragments of the tunnel packets: IPv6 packets from 2001:db8:2::b to 2001:db8:3::c with a Fragment header, none of them larger than 1280 octets (RFC2473-SIZE-2, SIZE-9, SIZE-10).
3. On L4, from C, the datagrams of flow 2000, each an IPv6 packet of 1280 octets with one IPv6 header, and D delivers the five datagrams with 1232 octets of payload (RFC2473-SIZE-5).

## An original packet too big for the tunnel

Checks: **RFC2473-SIZE-6**, **SIZE-7**, **SIZE-8**, **STATE-20**, **TERM-2** (description).

### Requirement

RFC 2473 §2, §6.7 and §7.1 (a): the tunnel MTU is the Path MTU between the entry point and the exit point, less the size of the tunnel headers. When an IPv6 original packet exceeds the tunnel MTU and is larger than the IPv6 minimum link MTU, the entry point discards it and sends an ICMPv6 Packet Too Big to the source of the original packet, with the MTU field set to the larger of the tunnel MTU and the minimum link MTU.

### Scenario constants

- The path and the tunnel T, but L2 has the MTU 1280, so the tunnel MTU is 1240.
- Flow 2001 with 1352 octets of payload in each datagram.

### Size or value arithmetic

- The original packet: 40 + 8 + 1352 = 1400 octets, larger than the tunnel MTU and the minimum link MTU. The MTU field: max(1240, 1280) = 1280.

### Procedure

1. Build the path, configure the MTU of L2, and configure the routes and the tunnel T.
2. Start flow 2001 at A.
3. Observe the frames of A and of B on L1 and of B on L2, and the datagrams that D delivers.

### Expected observations

1. On L1, from A, the datagrams of flow 2001, each an IPv6 packet of 1400 octets. This confirms the stimulus.
2. On L2, from B, no tunnel packet and no fragment that carries a datagram of flow 2001, and D delivers no datagram of flow 2001 (RFC2473-SIZE-6, STATE-20, TERM-2).
3. On L1, from B, an ICMPv6 Packet Too Big to 2001:db8:1::a with the Code 0, which carries a datagram of flow 2001 (RFC2473-SIZE-7).
4. Its MTU field is 1280 (RFC2473-SIZE-8).

## The tunnel MTU after a Packet Too Big from inside the tunnel

Checks: **RFC2473-STATE-21**, **ICMP-9**, **ICMP-16**, **ICMP-17**, **ICMP-18**, **ICMP-19** (description), **ICMP-10** (should (lower case), for the MTU size that the source of the original packet uses), **SIZE-3** (must not (lower case)).

### Requirement

RFC 2473 §6.7, §7, §8.1 and §8.2: the entry point performs Path MTU discovery on the path to the exit point. A node inside the tunnel does not fragment a tunnel packet that it forwards, and reports a packet too big for its next link to the entry point. The entry point uses the Packet Too Big to set the tunnel MTU, and relays it to the source of the original packet: Type 2, Code 0, and the MTU of the tunnel message less the tunnel headers, when the original packet is larger than the minimum link MTU. An IPv6 original packet of at most the minimum link MTU then travels in fragments of the tunnel packet.

### Scenario constants

- Two runs. In both, the path and the tunnel T, but L3 has the MTU 1280: the first tunnel packet that is too big leaves B, and I reports it.
- Run 1: flow 2001 with 1352 octets of payload: original packets of 1400 octets, tunnel packets of 1440 octets.
- Run 2: flow 2000 with 1232 octets of payload: original packets of 1280 octets, tunnel packets of 1320 octets.

### Size or value arithmetic

- I reports the MTU 1280. The tunnel MTU after the report is 1280 − 40 = 1240. For the relayed message, §8.2 gives the MTU 1280 − 40 = 1240, and §7.1, which §8.2 names, gives max(1240, 1280) = 1280.

### Procedure

1. Build the path, configure the MTU of L3, and configure the routes and the tunnel T.
2. Start the flow of the run at A.
3. Observe the frames of B on L1 and L2, of I on L2 and L3, and the datagrams that D delivers.

### Expected observations

1. On L2, from B, the first tunnel packet of the flow, larger than 1280 octets; on L2, from I, an ICMPv6 Packet Too Big to 2001:db8:2::b with the MTU 1280, which carries that tunnel packet. This confirms the stimulus.
2. On L3, from I, no fragment of a tunnel packet of the flow (RFC2473-SIZE-3).
3. Run 1: on L1, from B, an ICMPv6 Packet Too Big to 2001:db8:1::a with the Type 2 and the Code 0, which carries a datagram of flow 2001 (RFC2473-ICMP-10, ICMP-16, ICMP-17, ICMP-19).
4. Run 1: its MTU field is 1240 or 1280 (RFC2473-ICMP-18).
5. Run 1: after that message, B sends no tunnel packet larger than 1280 octets on L2 (RFC2473-STATE-21, ICMP-9).
6. Run 2: after the report of I, the tunnel packets of flow 2000 leave B in fragments, none larger than 1280 octets, and D delivers the datagrams that follow the first (RFC2473-STATE-21, ICMP-9).
7. Run 2: on L1, from B, no Packet Too Big to 2001:db8:1::a, because the original packets are not larger than the minimum link MTU (RFC2473-ICMP-19).

### Notes

- Observation 4 accepts both values, because §8.2 and §7.1 give different ones for this case.
- The first datagram of the flow is lost at I in both runs: the entry point learns the Path MTU from its loss.
