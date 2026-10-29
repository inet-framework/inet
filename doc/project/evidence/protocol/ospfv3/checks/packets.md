# OSPFv3 — English check procedures: the packets

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc5340/catalog.md](../../../standard/rfc5340/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The packet header

Checks: **RFC5340-PROC-5**, **PROC-7**, **PROC-8**, **PROC-9**, **PROC-10**, **PROC-11**, **PKT-2**, **PKT-3**, **PKT-4**, **PKT-5**, **PKT-6**, **PKT-9**, **PKT-14** (description), **PKT-16**, **STRUCT-14** (should); covers **RFC5340-PROC-3**, **PROC-4**, **PROC-6**, **PKT-1**, **PKT-7**, **PKT-10**, **PKT-11**, **PKT-12**, **PKT-13**, **STRUCT-13** (description).

### Requirement

RFC 5340 §4.2.1 and A.3.1: every OSPFv3 packet starts with a header of 16 octets. The Version field is 3, the Type field is 1 to 5 by the packet type, the Packet length field is the length of the OSPF packet with the header, the Router ID field is the Router ID of the sender, the Area ID field is the area of the interface, here 0.0.0.0, and the Instance ID field is the Instance ID of the interface, 0 by default. The Checksum field is the IPv6 upper-layer checksum over the IPv6 pseudo-header and the whole OSPF packet. The sender sets the reserved octet to 0.

### Scenario constants

- The mockup, with no change.

### Size or value arithmetic

- With the right checksum, the one's complement sum of the pseudo-header — the IPv6 source and destination addresses, the Packet length as a 32-bit value, and the Next Header 89 — and of the 16-bit words of the OSPF packet is 0xFFFF.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the OSPF packets of every router on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the links, OSPF packets of the five types. This confirms the stimulus.
2. In every packet, the Version field is 3, and the Type field is from 1 to 5 and names the type of the body (RFC5340-PROC-5, PKT-2, PKT-3).
3. In every packet, the Packet length field is the number of octets of the OSPF packet (RFC5340-PROC-7, PKT-4).
4. In every packet, the Router ID field is the Router ID of the sender, and the Area ID field is 0.0.0.0 (RFC5340-PROC-8, PROC-9, PKT-5, PKT-6).
5. In every packet, the Instance ID is 0 and the reserved octet is 0 (RFC5340-PROC-10, PKT-14, PKT-16, STRUCT-14).
6. In every packet, the checksum is right over the pseudo-header and the packet (RFC5340-PROC-11, PKT-9).

## The encapsulation

Checks: **RFC5340-PROC-1**, **STRUCT-18**, **ENC-8**, **ENC-10**, **PROC-13** (description), **ENC-7**, **ENC-15** (should); covers **RFC5340-ENC-1**, **ENC-12**, **PROC-12**, **PROC-2**, **ENC-11**, **ENC-14**, **RFC2328-SEND-16**, **SEND-17** (description), **RFC5340-ENC-6** (should (never forwarded)).

### Requirement

RFC 5340 §4.1.2, §4.2.1 and A.1: an OSPFv3 packet travels directly in IPv6, with the Next Header 89. The source address is a link-local address of the sending interface. A router sends its Hello packets to AllSPFRouters, FF02::5; it chooses the other destinations as RFC 2328 §8.1 says: on a point-to-point network AllSPFRouters, on a broadcast network the address of the neighbor for a Database Description or a Link State Request packet. A packet to an OSPF multicast address has the Hop Limit 1.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the OSPF packets of every router on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the links, OSPF packets of the five types, and on L1 Database Description packets. This confirms the stimulus.
2. Every OSPF packet has the Next Header 89 in its IPv6 header (RFC5340-PROC-1, ENC-15).
3. Every OSPF packet has a link-local source address (RFC5340-STRUCT-18).
4. Every Hello packet goes to FF02::5, and every OSPF packet on L2 goes to FF02::5 (RFC5340-ENC-8, ENC-10).
5. Every Database Description packet and every Link State Request packet on L1 goes to the link-local address of the neighbor (RFC5340-PROC-13).
6. Every OSPF packet to FF02::5 or FF02::6 has the Hop Limit 1 (RFC5340-ENC-7).
