# IPv6 tunnel — feature map

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** `IPV6TUNNEL-F-*` · **Stands on:** [standards.md](standards.md), [rfc2473/catalog.md](../../standard/rfc2473/catalog.md)

Step 4 artifact of the standards test workflow. The catalog is flat, fine-grained, and per document. This document is the high-level view above it: the capabilities that the in-scope set of [`standards.md`](standards.md#in-scope-set) defines, the requirement level of each, and the cross reference into the catalog.

The map reads in two directions:

- **Down** — which checks tell whether a feature works. A `core` check is one the feature cannot work without. A `supporting` check is a detail or an edge case.
- **Up** — which features the simulation model supports. Step 7 writes the answer into [`coverage.md`](../../model/ipv6tunnel/coverage.md), and step 8 compares it with the claims of the model in [`conformance.md`](../../model/ipv6tunnel/conformance.md).

The feature list comes from the standard text only. The support of each feature — what the run actually showed — is **not** in this document. It lives in the coverage ledger, [`coverage.md`](../../model/ipv6tunnel/coverage.md).

## How this map decides the level

The rule of the guide: `mandatory` when any core statement says `must` or `shall`, or when the mechanism is the only path the document gives to a state or an outcome; `optional` when every core statement says `may` or `should`; `unstated` otherwise.

One refinement, which the earlier maps state too: **a conditional keyword does not raise the level of a feature.** A rule that holds "if" a node does an optional thing takes the level of that thing.

A second refinement matters more here than in most maps: **RFC 2473 writes almost every rule without a keyword.** It adopts the keywords of RFC 2119 (`rfc2473.txt:101-103`), and then uses them only in lower case, in few sentences. Where a feature is the only way that the document gives to do something — the one encapsulation, the one decapsulation, the one value of a field — the level is `mandatory` by the "only path" rule of the guide, and the feature says so.

## Index

| ID | Feature |
| --- | --- |
| [IPV6TUNNEL-F-ENCAPSULATION](#ipv6tunnel-f-encapsulation) | The tunnel entry-point node prepends a tunnel IPv6 header to an original packet that it forwards onto the tunnel, with an address of its own as the source and the exit-point address as the destination, and sends the tunnel packet towards the exit point. |
| [IPV6TUNNEL-F-ORIGINAL-HOP-LIMIT](#ipv6tunnel-f-original-hop-limit) | The entry point forwards an original packet by the rules of its protocol, so an IPv6 original packet leaves the entry point with a Hop Limit one lower. |
| [IPV6TUNNEL-F-TUNNEL-HOP-LIMIT](#ipv6tunnel-f-tunnel-hop-limit) | The entry point sets the Hop Limit of the tunnel header to the tunnel hop limit, independently of the original packet, so that the tunnel counts as one hop for the original packet; the default is 64 at a router and the advertised hop limit at a host. |
| [IPV6TUNNEL-F-TRAFFIC-CLASS](#ipv6tunnel-f-traffic-class) | The entry point sets the Traffic Class of the tunnel header to the configured tunnel Traffic Class, zero by default, or copies the Traffic Class of the original header when the configuration says so. |
| [IPV6TUNNEL-F-FLOW-LABEL](#ipv6tunnel-f-flow-label) | The entry point sets the Flow Label of the tunnel header to the configured tunnel Flow Label, zero by default. |
| [IPV6TUNNEL-F-INTERMEDIATE-NODE](#ipv6tunnel-f-intermediate-node) | A node inside the tunnel processes a tunnel packet by the IPv6 rules, by its tunnel header, and does not fragment it. |
| [IPV6TUNNEL-F-DECAPSULATION](#ipv6tunnel-f-decapsulation) | The exit point processes the tunnel headers, removes them, and passes the original packet to the protocol that the Next Header names, which forwards the original packet towards its destination or delivers it. |
| [IPV6TUNNEL-F-NESTED-ENCAPSULATION](#ipv6tunnel-f-nested-encapsulation) | When a hop of a tunnel is itself a tunnel, the inner entry point encapsulates the tunnel packet as an original packet, and a node that is the exit point of both tunnels decapsulates twice. |
| [IPV6TUNNEL-F-ENCAPSULATION-LIMIT](#ipv6tunnel-f-encapsulation-limit) | Every entry point looks for a Tunnel Encapsulation Limit option in a packet that enters the tunnel: it discards a packet whose limit is zero and reports a Parameter Problem to the previous entry point, and it adds an option with a limit one lower to a packet whose limit is higher. |
| [IPV6TUNNEL-F-ENCAPSULATION-LIMIT-OPTION](#ipv6tunnel-f-encapsulation-limit-option) | An entry point that is configured with an encapsulation limit adds, to each packet that has no option, a Destination Options header with a Tunnel Encapsulation Limit option of the configured limit. |
| [IPV6TUNNEL-F-LOOPBACK-AVOIDANCE](#ipv6tunnel-f-loopback-avoidance) | An entry point does not encapsulate tunnel packets that it sends to itself; to avoid this, it rejects a tunnel whose entry point and exit point are the same node. |
| [IPV6TUNNEL-F-ROUTING-LOOP-CONTROL](#ipv6tunnel-f-routing-loop-control) | The Hop Limit of the original packet and the encapsulation limit together bound the number of hops of a packet through nested tunnels that form a routing loop. |
| [IPV6TUNNEL-F-TUNNEL-MTU](#ipv6tunnel-f-tunnel-mtu) | The tunnel MTU is the Path MTU from the entry point to the exit point less the size of the tunnel headers; the entry point discovers the Path MTU, and a Packet Too Big from inside the tunnel adjusts it. |
| [IPV6TUNNEL-F-FRAGMENTATION](#ipv6tunnel-f-fragmentation) | The entry point fragments a tunnel packet that exceeds the Path MTU when its IPv6 original packet is not larger than the IPv6 minimum link MTU, and the exit point reassembles the fragments before it decapsulates. |
| [IPV6TUNNEL-F-PACKET-TOO-BIG](#ipv6tunnel-f-packet-too-big) | The entry point discards an IPv6 original packet that exceeds both the tunnel MTU and the IPv6 minimum link MTU, and sends the source of the packet a Packet Too Big with the larger of the two as the MTU. |
| [IPV6TUNNEL-F-ERROR-RELAY](#ipv6tunnel-f-error-relay) | A node inside the tunnel reports an error to the entry point, and the entry point relays the report to the source of the original packet as an ICMPv6 message of type 1 and code 3 that carries the original packet. |
| [IPV6TUNNEL-F-IPV4-ORIGINAL](#ipv6tunnel-f-ipv4-original) | The entry point tunnels an IPv4 original packet: it lowers its TTL by one, fragments the tunnel packet or reports a too-big packet by the DF bit, and relays the errors from inside the tunnel to the source as ICMPv4 messages. |
| [IPV6TUNNEL-F-EXTENSION-HEADERS](#ipv6tunnel-f-extension-headers) | An entry point can add other extension headers to the tunnel header by configuration; they appear in the recommended order, and the nodes of the tunnel process them by the IPv6 rules. |
| [IPV6TUNNEL-F-SECURE-TUNNEL](#ipv6tunnel-f-secure-tunnel) | A secure tunnel adds security headers to the tunnel headers at the entry point, and the exit point processes them and removes them with the tunnel headers, independently of the security of the original packet. |

## Summary table

| Feature | Level | Sources | Core checks |
| --- | --- | --- | --- |
| [IPV6TUNNEL-F-ENCAPSULATION](#ipv6tunnel-f-encapsulation) | mandatory | §3, §3.1, §3.4, §5, §6.1, §6.2 | RFC2473-ENC-1, ENC-2, ENC-6, ENC-7, ENC-8, HDR-1, HDR-2, HDR-5, HDR-6, HDR-7, HDR-12, HDR-13, STATE-3, STATE-5, TUN-1, TUN-3, ENG-7, ENG-8 |
| [IPV6TUNNEL-F-ORIGINAL-HOP-LIMIT](#ipv6tunnel-f-original-hop-limit) | mandatory | §3.1, §4.1.3 | RFC2473-ENC-3, ENC-4, LOOP-5 |
| [IPV6TUNNEL-F-TUNNEL-HOP-LIMIT](#ipv6tunnel-f-tunnel-hop-limit) | mandatory | §5, §6.3 | RFC2473-HDR-10, HDR-11, STATE-7, STATE-8, STATE-10, STATE-11 |
| [IPV6TUNNEL-F-TRAFFIC-CLASS](#ipv6tunnel-f-traffic-class) | unstated | §5, §6.4 | RFC2473-HDR-3, STATE-12 |
| [IPV6TUNNEL-F-FLOW-LABEL](#ipv6tunnel-f-flow-label) | unstated | §5, §6.5 | RFC2473-HDR-4, STATE-14, STATE-15 |
| [IPV6TUNNEL-F-INTERMEDIATE-NODE](#ipv6tunnel-f-intermediate-node) | mandatory | §3.2, §7 | RFC2473-PROC-1, SIZE-3 |
| [IPV6TUNNEL-F-DECAPSULATION](#ipv6tunnel-f-decapsulation) | mandatory | §3, §3.3, §3.4, §7 | RFC2473-DEC-1, DEC-3, DEC-4, DEC-5, DEC-6, TUN-2, ENG-12, ENG-13 |
| [IPV6TUNNEL-F-NESTED-ENCAPSULATION](#ipv6tunnel-f-nested-encapsulation) | mandatory | §3.4, §4 | RFC2473-NEST-1, NEST-2, NEST-3, ENG-2, ENG-5, ENG-9, ENG-14 |
| [IPV6TUNNEL-F-ENCAPSULATION-LIMIT](#ipv6tunnel-f-encapsulation-limit) | mandatory | §4.1, §4.1.1, §8.1 | RFC2473-LIM-12, LIM-13, LIM-14, LIM-16, LIM-17, LIM-18, LIM-19, LIM-20, LIM-21, LIM-24, LIM-25 |
| [IPV6TUNNEL-F-ENCAPSULATION-LIMIT-OPTION](#ipv6tunnel-f-encapsulation-limit-option) | optional | §4.1.1, §5.1, §6.6 | RFC2473-LIM-1, LIM-22, LIM-23, EXT-2, STATE-19 |
| [IPV6TUNNEL-F-LOOPBACK-AVOIDANCE](#ipv6tunnel-f-loopback-avoidance) | mandatory | §4.1, §4.1.2, Appendix A | RFC2473-LOOP-1 |
| [IPV6TUNNEL-F-ROUTING-LOOP-CONTROL](#ipv6tunnel-f-routing-loop-control) | optional | §4.1.3 | RFC2473-LOOP-4 |
| [IPV6TUNNEL-F-TUNNEL-MTU](#ipv6tunnel-f-tunnel-mtu) | mandatory | §2, §6.7, §8.1 | RFC2473-TERM-2, STATE-20, STATE-21, ICMP-9 |
| [IPV6TUNNEL-F-FRAGMENTATION](#ipv6tunnel-f-fragmentation) | mandatory | §7, §7.1 | RFC2473-SIZE-2, SIZE-5, SIZE-9, SIZE-10 |
| [IPV6TUNNEL-F-PACKET-TOO-BIG](#ipv6tunnel-f-packet-too-big) | mandatory | §7.1, §8.1, §8.2 | RFC2473-SIZE-6, SIZE-7, SIZE-8, ICMP-16, ICMP-17, ICMP-18, ICMP-19 |
| [IPV6TUNNEL-F-ERROR-RELAY](#ipv6tunnel-f-error-relay) | mandatory | §8, §8.1, §8.2, §8.4 | RFC2473-ERR-3, ERR-4, ERR-7, ERR-11, ERR-13, ERR-14, ERR-15, ICMP-1, ICMP-2, ICMP-3, ICMP-5, ICMP-8, ICMP-11, ICMP-12, ICMP-13, ICMP-14, ICMP-15 |
| [IPV6TUNNEL-F-IPV4-ORIGINAL](#ipv6tunnel-f-ipv4-original) | unstated | §3.1, §7.2, §8, §8.3 | RFC2473-ENC-5, SIZE-11, SIZE-12, SIZE-13, SIZE-14, SIZE-15, ERR-16, ERR-17, ERR-18, ICMP-20, ICMP-21, ICMP-22, ICMP-23, ICMP-24, ICMP-25, ICMP-26, ICMP-27, ICMP-28 |
| [IPV6TUNNEL-F-EXTENSION-HEADERS](#ipv6tunnel-f-extension-headers) | optional | §3.1, §3.2, §5, §5.1 | RFC2473-EXT-1, ENC-9, PROC-2, PROC-3, PROC-4 |
| [IPV6TUNNEL-F-SECURE-TUNNEL](#ipv6tunnel-f-secure-tunnel) | unstated | §9 | RFC2473-SEC-1, SEC-2, SEC-3 |

## IPV6TUNNEL-F-ENCAPSULATION

**The tunnel entry-point node prepends a tunnel IPv6 header to an original packet that it forwards onto the tunnel, with an address of its own as the source and the exit-point address as the destination, and sends the tunnel packet towards the exit point.**

- **Sources** — RFC 2473 §3, §3.1, §3.4, §5, §6.1, §6.2.
- **Level** — mandatory (reason: only path). §3.1 gives the one way to put a packet into an IPv6 tunnel: "IPv6 encapsulation consists of prepending to the original packet an IPv6 header" (`rfc2473.txt:294-295`).
- **Description** — The Version is 6. The Payload Length counts the original packet and the prepended extension headers. The Next Header names the protocol of what follows: 41 for an IPv6 original packet with no tunnel extension header. A tunnel carries packets in one direction, and two tunnels give both directions. The source of an original packet can be the entry point itself.
- **Checks** — core: RFC2473-ENC-1, ENC-2, ENC-6, ENC-7, ENC-8, HDR-1, HDR-2, HDR-5, HDR-6, HDR-7, HDR-12, HDR-13, STATE-3, STATE-5, TUN-1, TUN-3, ENG-7, ENG-8. Supporting: RFC2473-INTRO-1, INTRO-2, TERM-1, TUN-4, TUN-5, TUN-6, ENC-10, ENG-4, ENG-6, ENG-10, ENG-15, STATE-1, STATE-2, STATE-4, STATE-6, SIZE-1.

## IPV6TUNNEL-F-ORIGINAL-HOP-LIMIT

**The entry point forwards an original packet by the rules of its protocol, so an IPv6 original packet leaves the entry point with a Hop Limit one lower.**

- **Sources** — RFC 2473 §3.1, §4.1.3.
- **Level** — mandatory (reason: only path). It is the one treatment of the original Hop Limit that the document gives: "the IPv6 original header hop limit is decremented by one" (`rfc2473.txt:303-304`).
- **Description** — Each encapsulation of the original packet counts as a forwarding operation of the original packet; a nested encapsulation does not.
- **Checks** — core: RFC2473-ENC-3, ENC-4, LOOP-5. Supporting: RFC2473-LOOP-6.

## IPV6TUNNEL-F-TUNNEL-HOP-LIMIT

**The entry point sets the Hop Limit of the tunnel header to the tunnel hop limit, independently of the original packet, so that the tunnel counts as one hop for the original packet; the default is 64 at a router and the advertised hop limit at a host.**

- **Sources** — RFC 2473 §5, §6.3.
- **Level** — mandatory (reason: only path). §6.3 gives the one model of the hop limit in a tunnel, the "single-hop virtual link" (`rfc2473.txt:1047-1050`), and the one value of the field, "The tunnel hop limit is copied into the hop limit field of the tunnel IPv6 header" (`rfc2473.txt:1082-1084`). RFC2473-STATE-7 has the strength should: it names how an implementation makes the tunnel one hop.
- **Description** — The tunnel hop limit is a configured value. It is high enough for the tunnel packets to reach the exit point, and low enough that a routing loop inside the tunnel ends quickly.
- **Checks** — core: RFC2473-HDR-10, HDR-11, STATE-7, STATE-8, STATE-10, STATE-11. Supporting: RFC2473-STATE-9.

## IPV6TUNNEL-F-TRAFFIC-CLASS

**The entry point sets the Traffic Class of the tunnel header to the configured tunnel Traffic Class, zero by default, or copies the Traffic Class of the original header when the configuration says so.**

- **Sources** — RFC 2473 §5, §6.4.
- **Level** — unstated (reason: no keyword, and the document gives two ways that the configuration chooses from: "the traffic class can be set to that of either the original packet or a pre-configured value", `rfc2473.txt:873-875`).
- **Description** — The default value of the tunnel Traffic Class is zero.
- **Checks** — core: RFC2473-HDR-3, STATE-12. Supporting: RFC2473-STATE-13.

## IPV6TUNNEL-F-FLOW-LABEL

**The entry point sets the Flow Label of the tunnel header to the configured tunnel Flow Label, zero by default.**

- **Sources** — RFC 2473 §5, §6.5.
- **Level** — unstated (reason: no keyword: "the flow label can be set to a pre-configured value. The typical value is zero", `rfc2473.txt:879-881`).
- **Description** — The default value of the tunnel Flow Label is zero.
- **Checks** — core: RFC2473-HDR-4, STATE-14, STATE-15.

## IPV6TUNNEL-F-INTERMEDIATE-NODE

**A node inside the tunnel processes a tunnel packet by the IPv6 rules, by its tunnel header, and does not fragment it.**

- **Sources** — RFC 2473 §3.2, §7.
- **Level** — mandatory (reason: keyword). RFC2473-SIZE-3 has the strength "must not (lower case)": a tunnel intermediate node "must not fragment a packet undergoing forwarding" (`rfc2473.txt:1145-1147`).
- **Description** — For a node inside the tunnel, the tunnel packet is an ordinary IPv6 packet from the entry point to the exit point.
- **Checks** — core: RFC2473-PROC-1, SIZE-3.

## IPV6TUNNEL-F-DECAPSULATION

**The exit point processes the tunnel headers, removes them, and passes the original packet to the protocol that the Next Header names, which forwards the original packet towards its destination or delivers it.**

- **Sources** — RFC 2473 §3, §3.3, §3.4, §7.
- **Level** — mandatory (reason: only path). §3.3 gives the one treatment of a tunnel packet at the exit point: "the tunnel protocol engine discards the tunnel headers and passes the resulting original packet to the Internet or lower layer protocol identified by that value" (`rfc2473.txt:388-390`).
- **Description** — The extension headers of the tunnel packet are processed in the strict left-to-right order. An original packet for the exit point itself goes to its upper layer, and an original packet for another node goes onto a link towards it. The exit point and the destination of the original packet can be the same node.
- **Checks** — core: RFC2473-DEC-1, DEC-3, DEC-4, DEC-5, DEC-6, TUN-2, ENG-12, ENG-13. Supporting: RFC2473-DEC-2, DEC-7, ENG-1, ENG-3, ENG-11, SIZE-4.

## IPV6TUNNEL-F-NESTED-ENCAPSULATION

**When a hop of a tunnel is itself a tunnel, the inner entry point encapsulates the tunnel packet as an original packet, and a node that is the exit point of both tunnels decapsulates twice.**

- **Sources** — RFC 2473 §3.4, §4.
- **Level** — mandatory (reason: only path). It is the one treatment of a tunnel packet that enters another tunnel: "The "inner tunnel entry-point node" treats the receiving tunnel packets as original packets and performs encapsulation" (`rfc2473.txt:595-596`).
- **Description** — A node can be the entry point of an outer tunnel and of an inner tunnel, or the exit point of both. Each encapsulation adds the size of the tunnel headers, so nested encapsulation can make fragmentation necessary.
- **Checks** — core: RFC2473-NEST-1, NEST-2, NEST-3, ENG-2, ENG-5, ENG-9, ENG-14. Supporting: RFC2473-NEST-4, NEST-5, NEST-6, NEST-7.

## IPV6TUNNEL-F-ENCAPSULATION-LIMIT

**Every entry point looks for a Tunnel Encapsulation Limit option in a packet that enters the tunnel: it discards a packet whose limit is zero and reports a Parameter Problem to the previous entry point, and it adds an option with a limit one lower to a packet whose limit is higher.**

- **Sources** — RFC 2473 §4.1, §4.1.1, §8.1.
- **Level** — mandatory (reason: keyword). "A tunnel entry-point node is required to execute the following procedure for every packet entering a tunnel at that node" (`rfc2473.txt:736-737`), and RFC2473-LIM-13 and LIM-20 have the strength "must (lower case)".
- **Description** — The search for the option goes left to right and stops at the option, at another IPv6 header, at a non-extension header, or at a header that cannot be parsed. A packet without an option enters the tunnel without one, unless the tunnel has a configured limit. The exit point removes the option with the tunnel headers.
- **Checks** — core: RFC2473-LIM-12, LIM-13, LIM-14, LIM-16, LIM-17, LIM-18, LIM-19, LIM-20, LIM-21, LIM-24, LIM-25. Supporting: RFC2473-TERM-3, NEST-8, NEST-9, LIM-4, LIM-5, LIM-11, LIM-15, LOOP-7, ICMP-6.

## IPV6TUNNEL-F-ENCAPSULATION-LIMIT-OPTION

**An entry point that is configured with an encapsulation limit adds, to each packet that has no option, a Destination Options header with a Tunnel Encapsulation Limit option of the configured limit.**

- **Sources** — RFC 2473 §4.1.1, §5.1, §6.6.
- **Level** — optional (reason: keyword). "A tunnel entry-point node may be configured to include a Tunnel Encapsulation Limit option" (`rfc2473.txt:681-683`). The "must (lower case)" of RFC2473-LIM-22 holds only for an entry point with a configured limit, so it does not raise the level.
- **Description** — The option has the Option Type 4, the Opt Data Len 1 and one octet of limit. When it is the only option, a PadN option of one octet follows it, the Hdr Ext Len is 0, and the Next Header of the Destination Options header names the original packet. The recommended default limit is 4.
- **Checks** — core: RFC2473-LIM-1, LIM-22, LIM-23, EXT-2, STATE-19. Supporting: RFC2473-LIM-2, LIM-3, LIM-6, LIM-7, LIM-8, LIM-9, LIM-10, HDR-9, EXT-3, EXT-4, EXT-5, EXT-6, EXT-7, EXT-8, EXT-9, EXT-10, EXT-11, STATE-16, STATE-17, STATE-18.

## IPV6TUNNEL-F-LOOPBACK-AVOIDANCE

**An entry point does not encapsulate tunnel packets that it sends to itself; to avoid this, it rejects a tunnel whose entry point and exit point are the same node.**

- **Sources** — RFC 2473 §4.1, §4.1.2, Appendix A.
- **Level** — mandatory (reason: keyword). "A particular case of encapsulation which must be avoided is the loopback encapsulation" (`rfc2473.txt:806-807`). The two means that §4.1.2 names have the strength should ("recommended").
- **Description** — Loopback encapsulation can give an infinite processing loop in the entry point. The recommended means are a check of the tunnel configuration and a check of each packet against the address pair of the tunnel.
- **Checks** — core: RFC2473-LOOP-1. Supporting: RFC2473-LOOP-2, LOOP-3, LIM-26, APP-1.

## IPV6TUNNEL-F-ROUTING-LOOP-CONTROL

**The Hop Limit of the original packet and the encapsulation limit together bound the number of hops of a packet through nested tunnels that form a routing loop.**

- **Sources** — RFC 2473 §4.1.3.
- **Level** — optional (reason: keyword). The hops "should be controlled by two mechanisms used together" (`rfc2473.txt:833-836`).
- **Description** — A routing loop from an inner tunnel to an outer tunnel makes nested encapsulation recursive. The tunnel hop limit cannot stop it, because each nested encapsulation adds a header with a new hop limit.
- **Checks** — core: RFC2473-LOOP-4. Supporting: RFC2473-LOOP-5, LOOP-6, LOOP-7.

## IPV6TUNNEL-F-TUNNEL-MTU

**The tunnel MTU is the Path MTU from the entry point to the exit point less the size of the tunnel headers; the entry point discovers the Path MTU, and a Packet Too Big from inside the tunnel adjusts it.**

- **Sources** — RFC 2473 §2, §6.7, §8.1.
- **Level** — mandatory (reason: only path). "The tunnel MTU is set dynamically to the Path MTU between the tunnel entry-point and the tunnel exit-point nodes, minus the size of the tunnel headers" (`rfc2473.txt:1116-1118`), and "The tunnel entry-point node performs Path MTU discovery" (`rfc2473.txt:1127-1129`).
- **Description** — The tunnel MTU of a nested tunnel is the tunnel MTU of the outer tunnel less the nested tunnel headers.
- **Checks** — core: RFC2473-TERM-2, STATE-20, STATE-21, ICMP-9. Supporting: RFC2473-STATE-22.

## IPV6TUNNEL-F-FRAGMENTATION

**The entry point fragments a tunnel packet that exceeds the Path MTU when its IPv6 original packet is not larger than the IPv6 minimum link MTU, and the exit point reassembles the fragments before it decapsulates.**

- **Sources** — RFC 2473 §7, §7.1.
- **Level** — mandatory (reason: keyword). "a tunnel entry-point node must support fragmentation of tunnel IPv6 packets" (`rfc2473.txt:1141-1143`).
- **Description** — A tunnel packet starts at the entry point, so the entry point fragments it as any source of an IPv6 packet does. Each fragment fits the Path MTU to the exit point.
- **Checks** — core: RFC2473-SIZE-2, SIZE-5, SIZE-9, SIZE-10.

## IPV6TUNNEL-F-PACKET-TOO-BIG

**The entry point discards an IPv6 original packet that exceeds both the tunnel MTU and the IPv6 minimum link MTU, and sends the source of the packet a Packet Too Big with the larger of the two as the MTU.**

- **Sources** — RFC 2473 §7.1, §8.1, §8.2.
- **Level** — mandatory (reason: only path). §7.1 (a) is the one treatment of such a packet: "the entry-point node discards the packet and sends an ICMPv6 "Packet Too Big" message to the source address of the original packet" (`rfc2473.txt:1183-1186`).
- **Description** — When the Packet Too Big comes from inside the tunnel, the message to the source has the type 2, the code 0, and the MTU of the tunnel message less the tunnel headers. The source of an original packet that is not larger than the minimum link MTU gets no Packet Too Big.
- **Checks** — core: RFC2473-SIZE-6, SIZE-7, SIZE-8, ICMP-16, ICMP-17, ICMP-18, ICMP-19. Supporting: RFC2473-ICMP-10.

## IPV6TUNNEL-F-ERROR-RELAY

**A node inside the tunnel reports an error to the entry point, and the entry point relays the report to the source of the original packet as an ICMPv6 message of type 1 and code 3 that carries the original packet.**

- **Sources** — RFC 2473 §8, §8.1, §8.2, §8.4.
- **Level** — mandatory (reason: keyword). "the tunnel entry point node must relay the ICMP message received from inside the tunnel to the source of that original IPv6 packet" (`rfc2473.txt:1258-1261`).
- **Description** — The report from inside the tunnel carries the tunnel packet. The entry point takes the original packet out of it. The relayed message has an address of the outgoing interface of the entry point as its source and the source of the original packet as its destination. A hop limit exceeded, an unreachable node, and a Parameter Problem about a zero encapsulation limit all become "unreachable node" with "address unreachable". With nested tunnels, each entry point relays the message to the one before it.
- **Checks** — core: RFC2473-ERR-3, ERR-4, ERR-7, ERR-11, ERR-13, ERR-14, ERR-15, ICMP-1, ICMP-2, ICMP-3, ICMP-5, ICMP-8, ICMP-11, ICMP-12, ICMP-13, ICMP-14, ICMP-15. Supporting: RFC2473-ERR-1, ERR-2, ERR-5, ERR-6, ERR-8, ERR-9, ERR-10, ERR-12, ICMP-4, ICMP-7, ICMP-29, ICMP-30.

## IPV6TUNNEL-F-IPV4-ORIGINAL

**The entry point tunnels an IPv4 original packet: it lowers its TTL by one, fragments the tunnel packet or reports a too-big packet by the DF bit, and relays the errors from inside the tunnel to the source as ICMPv4 messages.**

- **Sources** — RFC 2473 §3.1, §7.2, §8, §8.3.
- **Level** — unstated (reason: no keyword, and the rules hold for an IPv4 original packet, which the document describes as a specific case: "specific mechanisms for tunneling IPv6 and IPv4 packets are also described herein", `rfc2473.txt:97-99`).
- **Description** — A too-big IPv4 original packet with the DF bit set gets an ICMPv4 Destination Unreachable with the code "packet too big" and the tunnel MTU; one with the DF bit clear is tunneled, and the tunnel packet is fragmented. A relayed error becomes the type 3 with the code 1, or the code 4 for a packet too big.
- **Checks** — core: RFC2473-ENC-5, SIZE-11, SIZE-12, SIZE-13, SIZE-14, SIZE-15, ERR-16, ERR-17, ERR-18, ICMP-20, ICMP-21, ICMP-22, ICMP-23, ICMP-24, ICMP-25, ICMP-26, ICMP-27, ICMP-28.

## IPV6TUNNEL-F-EXTENSION-HEADERS

**An entry point can add other extension headers to the tunnel header by configuration; they appear in the recommended order, and the nodes of the tunnel process them by the IPv6 rules.**

- **Sources** — RFC 2473 §3.1, §3.2, §5, §5.1.
- **Level** — optional (reason: keyword). "a tunnel entry-point node may append to the tunnel IPv6 main header one or more IPv6 extension headers" (`rfc2473.txt:941-944`), and RFC2473-ENC-9 has the strength "should (lower case)".
- **Description** — Each node in the tunnel processes a Hop-by-Hop Options header, a Routing header selects the nodes of the tunnel, and the exit point processes a Destination Options header.
- **Checks** — core: RFC2473-EXT-1, ENC-9, PROC-2, PROC-3, PROC-4. Supporting: RFC2473-HDR-8.

## IPV6TUNNEL-F-SECURE-TUNNEL

**A secure tunnel adds security headers to the tunnel headers at the entry point, and the exit point processes them and removes them with the tunnel headers, independently of the security of the original packet.**

- **Sources** — RFC 2473 §9.
- **Level** — unstated (reason: no keyword; §9 describes a possibility, "An IPv6 tunnel can be secured", `rfc2473.txt:1667`). RFC2473-SEC-5 has the strength "may (lower case)".
- **Description** — Each inner tunnel of nested tunnels can have security services of its own.
- **Checks** — core: RFC2473-SEC-1, SEC-2, SEC-3. Supporting: RFC2473-SEC-4, SEC-5.

## Coverage of the catalog entries

Every one of the 204 entries of the catalog is in at least one feature above, as core or as supporting.
