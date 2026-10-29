# OSPFv2 — English check procedures: the packets

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2328/catalog.md](../../../standard/rfc2328/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The packet header

Checks: **RFC2328-SEND-5**, **SEND-7**, **SEND-8**, **SEND-9**, **SEND-10**, **PKT-2**, **PKT-3**, **PKT-4**, **PKT-5**, **PKT-6**, **PKT-8**, **PKT-9**, **PKT-11**, **IFACE-4** (description); covers **RFC2328-SEND-4**, **SEND-6**, **PKT-1**, **PKT-12**, **IFACE-14**, **AREA-6**, **AREA-7**, **STRUCT-1** (description).

### Requirement

RFC 2328 §8.1 and A.3.1: every OSPF packet starts with a header of 24 octets. The Version field is 2, the Type field is 1 to 5 by the packet type, the Packet length field is the length of the OSPF packet with the header, the Router ID field is the Router ID of the sender, and the Area ID field is the area of the interface, here 0.0.0.0. The Checksum field is the 16-bit one's complement of the one's complement sum of the packet without the 64-bit Authentication field. The AuType field gives the authentication procedure, here Null (0).

### Scenario constants

- The mockup, with no change.

### Size or value arithmetic

- With the right checksum, the one's complement sum of the 16-bit words of the packet, without the octets 16 to 23, is 0xFFFF.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the OSPF packets of every router on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the three links, OSPF packets of the five types: Hello, Database Description, Link State Request, Link State Update and Link State Acknowledgment. This confirms the stimulus.
2. In every packet, the Version field is 2 (RFC2328-SEND-5, PKT-2).
3. In every packet, the Type field is from 1 to 5, and it names the type of the body that follows the header (RFC2328-PKT-3).
4. In every packet, the Packet length field is the number of octets of the OSPF packet, header included (RFC2328-SEND-7, PKT-4).
5. In every packet, the Router ID field is the Router ID of the sending router (RFC2328-SEND-8, PKT-5).
6. In every packet, the Area ID field is 0.0.0.0 (RFC2328-SEND-9, PKT-6, IFACE-4).
7. In every packet, the AuType field is 0 (RFC2328-PKT-11).
8. In every packet, the checksum is right: the one's complement sum of the packet without the Authentication field is 0xFFFF (RFC2328-SEND-10, PKT-8, PKT-9).

## The encapsulation

Checks: **RFC2328-ENC-7** (must), **ENC-15**, **ENC-16**, **ENC-17**, **SEND-16**, **SEND-17**, **SEND-18**, **ENC-10** (description), **SEND-23** (should); covers **RFC2328-ENC-1**, **ENC-8**, **ENC-12**, **IFACE-10**, **SEND-3**, **SEND-2**, **NBR-12** (description), **ENC-6** (must not (never)).

### Requirement

RFC 2328 §8.1 and A.1: an OSPF packet travels directly in IP, with the protocol number 89. A router sends its Hello packets to AllSPFRouters, 224.0.0.5. On a point-to-point network it sends every OSPF packet to AllSPFRouters; on a broadcast network it sends the Database Description and Link State Request packets to the IP address of the neighbor. The IP source address is the address of the sending interface. A packet to an OSPF multicast address has the TTL 1. OSPF packets have the TOS value 0000 and the IP precedence Internetwork Control.

### Scenario constants

- The mockup, with no change.

### Size or value arithmetic

- The IP precedence Internetwork Control is 110 in binary. With the TOS value 0000, the Type of Service octet of the IPv4 header is 0xC0.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the OSPF packets of every router on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the three links, OSPF packets of the five types, and on L1 Database Description packets. This confirms the stimulus.
2. Every OSPF packet has the IP protocol number 89 (RFC2328-ENC-15).
3. Every OSPF packet to 224.0.0.5 or 224.0.0.6 has the TTL 1 (RFC2328-ENC-7).
4. Every Hello packet goes to 224.0.0.5 (RFC2328-ENC-10, SEND-18).
5. Every OSPF packet on L2 goes to 224.0.0.5 (RFC2328-SEND-16).
6. Every Database Description packet and every Link State Request packet on L1 goes to the IP address of the neighbor on L1 (RFC2328-SEND-17).
7. The IP source address of every OSPF packet is the address of the interface that sends it (RFC2328-SEND-23).
8. In every OSPF packet, the TOS bits of the Type of Service octet are 0000 (RFC2328-ENC-16).
9. In every OSPF packet, the precedence bits of the Type of Service octet are 110, Internetwork Control, so the octet is 0xC0 (RFC2328-ENC-17).

### Notes

- Observation 8 is a test of its own, so that its verdict and the verdicts of the other observations do not hide one another.
