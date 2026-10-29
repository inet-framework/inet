# IPv6 tunnel — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc2473/catalog.md](../../standard/rfc2473/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockup, the rules every check obeys, the index, and the statements that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to.

## Common mockup

**The path.** Host A on link L1, the tunnel entry-point node B, the intermediate node I, the tunnel exit-point node C, and host D on link L4. B, I and C are IPv6 routers. Every link is an Ethernet link with an MTU of 1500 octets, unless a check gives a link another MTU.

| Link | Prefix | Addresses |
| --- | --- | --- |
| L1 | 2001:db8:1::/64 | A 2001:db8:1::a, B 2001:db8:1::b |
| L2 | 2001:db8:2::/64 | B 2001:db8:2::b, I 2001:db8:2::1 |
| L3 | 2001:db8:3::/64 | I 2001:db8:3::1, C 2001:db8:3::c |
| L4 | 2001:db8:4::/64 | C 2001:db8:4::c, D 2001:db8:4::d |

```
  A          B                I                C          D
  |        |   |            |   |            |   |        |
  +---L1---+   +-----L2-----+   +-----L3-----+   +---L4---+
               <=============== tunnel T ===============>
```

**The routes.** Each node has the routes below, and no other. They are configured by hand; no routing protocol runs.

- A: L1 on-link, and a default route via B. D: L4 on-link, and a default route via C.
- B: L1 and L2 on-link; L3 and L4 via I; and the tunnel route, which sends the packets to D (2001:db8:4::d) into the tunnel T.
- I: L2 and L3 on-link; L1 via B; L4 via C.
- C: L3 and L4 on-link; L1 and L2 via I.

**The tunnel T.** An IPv6 tunnel from B to C. The tunnel entry-point node address is 2001:db8:2::b, an address of the interface of B on L2. The tunnel exit-point node address is 2001:db8:3::c, the address of C on L3. Unless a check says otherwise, no tunnel hop limit, no tunnel Traffic Class, no tunnel Flow Label and no tunnel encapsulation limit is configured, and the tunnel has no extension header. The packets to D enter the tunnel, and every other packet goes by the other routes.

**The flows.** A flow is a stream of UDP datagrams from an application of A to an application of D. "Flow 2000" goes from port 1000 of A to port 2000 of D; "flow 2001" from port 1001 to port 2001, and so on. Unless a check says otherwise, a flow carries 100 octets of payload in each datagram, one datagram each second from 1 second to 5 seconds, with the Hop Limit 40 at A, and observation lasts 10 seconds. D has an application on the port of each flow. Each datagram carries its sequence number in its payload; "the same datagram" on two links is the datagram with the same flow and the same sequence number.

**The sizes.** A datagram of flow 2000 is an IPv6 packet of 148 octets: the IPv6 header of 40 octets, the UDP header of 8 octets and the payload of 100 octets. Its tunnel packet is 188 octets: the tunnel header of 40 octets and the original packet of 148 octets.

## Rules every check obeys

- **An observation names the link and the sender.** "On L2, from B" means the frames that B sends onto L2, as they leave B. The headers are read from the frame, and the fields of a header from its octets, in the order of transmission.
- **The headers of a tunnel packet are counted from the outside.** "The tunnel header" is the first IPv6 header of a tunnel packet. "The original header" is the IPv6 header of the original packet, after the tunnel header and after any extension header of the tunnel.
- **Delivered and discarded are seen at the receiving application.** A datagram is delivered when the application of D on its port receives it, with the payload that A sent. A datagram that the path discards never reaches that application.
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs — the tunnel packet on the link, the size of the original packet, the error from inside the tunnel — before the observation that checks the rule. A configuration that voids the stimulus then fails the check instead of passing it.
- **The fields of a header come last** in a check that also observes delivery, so that a wrong field does not keep the delivery from a verdict; a check never puts two rules into one observation when one could hide the other.
- **The other packets of the nodes are not part of an observation.** Neighbor Discovery and other control messages travel on the links too; an observation names the flow, or the ICMPv6 message, that it is about.
- **A configuration that a check names is the configuration of the tunnel**, as RFC 2473 §6 describes it: the tunnel state variables of the entry point. Where the check needs a value of a variable, the scenario constants give it.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The tunnel header](checks/encapsulation.md#the-tunnel-header) | `checks/encapsulation.md` | RFC2473-ENC-1, ENC-2, ENC-6, ENC-7, ENC-8, HDR-1, HDR-2, HDR-5, HDR-6, HDR-7, HDR-12, HDR-13, STATE-3, STATE-5, TUN-1, TUN-3, ENG-8, LIM-24; covers RFC2473-INTRO-1, INTRO-2, TERM-1, ENG-4, ENG-6, ENG-10, ENG-15, STATE-1, STATE-4, SIZE-1 |
| [The original Hop Limit at the entry point](checks/encapsulation.md#the-original-hop-limit-at-the-entry-point) | `checks/encapsulation.md` | RFC2473-ENC-3, ENC-4, LOOP-5 |
| [The tunnel hop limit](checks/encapsulation.md#the-tunnel-hop-limit) | `checks/encapsulation.md` | RFC2473-STATE-7, STATE-11, HDR-10, HDR-11, STATE-10 |
| [The tunnel as one hop](checks/encapsulation.md#the-tunnel-as-one-hop) | `checks/encapsulation.md` | RFC2473-STATE-8 |
| [The Traffic Class and the Flow Label of the tunnel header](checks/encapsulation.md#the-traffic-class-and-the-flow-label-of-the-tunnel-header) | `checks/encapsulation.md` | RFC2473-HDR-3, STATE-12, HDR-4, STATE-14, STATE-15 |
| [The entry point as the source](checks/encapsulation.md#the-entry-point-as-the-source) | `checks/encapsulation.md` | RFC2473-ENC-10, ENG-7 |
| [Processing inside the tunnel](checks/tunnel.md#processing-inside-the-tunnel) | `checks/tunnel.md` | RFC2473-PROC-1; covers RFC2473-SIZE-1 |
| [Decapsulation at the exit point](checks/tunnel.md#decapsulation-at-the-exit-point) | `checks/tunnel.md` | RFC2473-DEC-1, DEC-3, DEC-4, DEC-5, DEC-6, TUN-2, ENG-13; covers RFC2473-DEC-2, ENG-1, ENG-3, ENG-11, SIZE-4 |
| [The exit point as the destination](checks/tunnel.md#the-exit-point-as-the-destination) | `checks/tunnel.md` | RFC2473-DEC-7, ENG-12 |
| [A tunnel in one direction](checks/tunnel.md#a-tunnel-in-one-direction) | `checks/tunnel.md` | RFC2473-TUN-5, TUN-6 |
| [Nested encapsulation](checks/nesting.md#nested-encapsulation) | `checks/nesting.md` | RFC2473-NEST-1, NEST-2, NEST-3, ENG-2, ENG-5, ENG-9, ENG-14, LOOP-6; covers RFC2473-NEST-4, NEST-5 |
| [The encapsulation limit of a nested tunnel](checks/nesting.md#the-encapsulation-limit-of-a-nested-tunnel) | `checks/nesting.md` | RFC2473-LIM-1, LIM-2, LIM-6, LIM-7, LIM-8, LIM-9, LIM-10, LIM-12, LIM-14, LIM-21, LIM-23, LIM-25, HDR-9, EXT-2, EXT-3, EXT-4, EXT-5, EXT-6, EXT-7, EXT-8, EXT-9, EXT-10, EXT-11, STATE-19, LIM-13, LIM-20, LIM-22; covers RFC2473-TERM-3, NEST-8, NEST-9, LIM-4, LIM-11, LIM-15, LOOP-7, STATE-16, STATE-17 |
| [An encapsulation limit of zero](checks/nesting.md#an-encapsulation-limit-of-zero) | `checks/nesting.md` | RFC2473-LIM-16, LIM-17, LIM-18, LIM-19, ICMP-6, ICMP-7; covers RFC2473-LIM-5, ICMP-14, ICMP-15 |
| [Loopback encapsulation](checks/nesting.md#loopback-encapsulation) | `checks/nesting.md` | RFC2473-LOOP-1; covers RFC2473-LOOP-2, LOOP-3, LIM-26 |
| [A tunnel packet too big for the first link](checks/size.md#a-tunnel-packet-too-big-for-the-first-link) | `checks/size.md` | RFC2473-SIZE-2, SIZE-5, SIZE-9, SIZE-10; covers RFC2473-NEST-6, SIZE-4 |
| [An original packet too big for the tunnel](checks/size.md#an-original-packet-too-big-for-the-tunnel) | `checks/size.md` | RFC2473-SIZE-6, SIZE-7, SIZE-8, STATE-20, TERM-2 |
| [The tunnel MTU after a Packet Too Big from inside the tunnel](checks/size.md#the-tunnel-mtu-after-a-packet-too-big-from-inside-the-tunnel) | `checks/size.md` | RFC2473-STATE-21, ICMP-9, ICMP-16, ICMP-17, ICMP-18, ICMP-19, ICMP-10, SIZE-3 |
| [An error inside the tunnel](checks/errors.md#an-error-inside-the-tunnel) | `checks/errors.md` | RFC2473-ERR-3, ERR-4, ERR-11, ERR-13, ERR-14, ERR-15, ICMP-1, ICMP-2, ICMP-3, ICMP-5, ICMP-8, ICMP-11, ICMP-12, ICMP-13, ICMP-14, ICMP-15, ERR-7; covers RFC2473-ERR-1, ERR-2, ERR-5, ERR-6, ERR-8, ERR-9, ERR-10, ERR-12 |

## Statements this pass wrote no check for

Level 2 asks for a core check of every mandatory feature. The checks above give one to every mandatory feature. The statements below have no check in this pass. This section says **what a check would need**. It says nothing about the simulation model: whether the absence of a check is acceptable is a judgment about what the model claims, and that judgment lives in the coverage ledger.

**An IPv4 original packet**, a mockup of its own: IPv4 hosts on both sides of the tunnel, entry and exit points with IPv4 and IPv6, and an IPv6 path between them; then the TTL of the original packet at the entry point, a too-big IPv4 original packet with and without the DF bit, and the ICMPv4 message that relays an error from inside the tunnel — RFC2473-ENC-5, SIZE-11 to SIZE-15, ERR-16 to ERR-18, ICMP-20 to ICMP-28.

**Tunnel extension headers of a configuration**, level 5 by the standards map: a configuration of the entry point that adds a Hop-by-Hop Options header, a Routing header or another header to the tunnel header, their order, their processing by the nodes of the tunnel, and the other headers beside the Destination Options header of the encapsulation limit — RFC2473-EXT-1, ENC-9, PROC-2 to PROC-4, HDR-8, LIM-3.

**A Traffic Class copied by configuration**, level 5 by the standards map: a tunnel whose configured Traffic Class says "copy from the original header" — RFC2473-STATE-13.

**An exit point with an anycast or a multicast address**, level 5 by the standards map: a group of exit points behind one address — RFC2473-TUN-4.

**A secure tunnel**, level 5 by the standards map: the security headers of the IPsec documents in the tunnel headers, at the entry point and at the exit point — RFC2473-SEC-1 to SEC-5.

**A routing loop through nested tunnels**, an optional control of §4.1.3: an inner tunnel whose packets enter an outer tunnel from which they have not exited, and the two mechanisms that bound the hops; also the check of Appendix A that a packet to encapsulate does not start at the entry point — RFC2473-LOOP-4, APP-1.

**Fragmentation and Path MTU in nested tunnels**: an inner tunnel with a smaller MTU inside an outer tunnel, the doubled number of fragments, and the tunnel MTU of the nested tunnel — RFC2473-NEST-7, STATE-22.

**An error relayed through nested tunnels**: an error inside an inner tunnel that the inner entry point relays to the outer entry point, which relays it to the source — RFC2473-ICMP-29, ICMP-30.

**Advice to the operator, which no observation can fail**: the validation of the entry-point address at configuration time, the configuration of the tunnel addresses outside autoconfiguration, the recommended range of the tunnel hop limit, the recommended default encapsulation limit of 4, and the reconfiguration of a tunnel with an unreachable node — RFC2473-STATE-2, STATE-6, STATE-9, STATE-18, ICMP-4.
