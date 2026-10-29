# IPv6 tunnel — English check procedures: encapsulation at the entry point

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2473/catalog.md](../../../standard/rfc2473/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The tunnel header

Checks: **RFC2473-ENC-1**, **ENC-2**, **ENC-6**, **ENC-7**, **ENC-8**, **HDR-1**, **HDR-2**, **HDR-5**, **HDR-6**, **HDR-7**, **HDR-12**, **HDR-13**, **STATE-3**, **STATE-5**, **TUN-1**, **TUN-3**, **ENG-8**, **LIM-24** (description); covers **RFC2473-INTRO-1**, **INTRO-2**, **TERM-1**, **ENG-4**, **ENG-6**, **ENG-10**, **ENG-15**, **STATE-1**, **STATE-4**, **SIZE-1** (description).

### Requirement

RFC 2473 §3.1, §5, §6.1 and §6.2: an entry point that forwards an original packet onto the tunnel prepends a tunnel IPv6 header to it. The Version is 6. The Source Address is the tunnel entry-point node address, an address of the outgoing interface, and the Destination Address is the tunnel exit-point node address. The Payload Length is the length of the original packet plus the tunnel extension headers. The Next Header is 41 for an IPv6 original packet when no tunnel extension header follows. A tunnel without a configured encapsulation limit adds no Tunnel Encapsulation Limit option (§4.1.1 (e)). The entry point sends the tunnel packet towards the exit point.

### Scenario constants

- The path and the tunnel T, with no change. Flow 2000.

### Size or value arithmetic

- The original packet: 40 + 8 + 100 = 148 octets. The tunnel header has no extension header, so its Payload Length is 148.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of A on L1 and of B on L2.

### Expected observations

1. On L2, from B, tunnel packets that carry the datagrams of flow 2000. This confirms the stimulus.
2. In each, the tunnel header has the Version 6, the Source Address 2001:db8:2::b and the Destination Address 2001:db8:3::c (RFC2473-ENC-6, ENC-7, HDR-2, HDR-12, HDR-13, STATE-3, STATE-5, TUN-3).
3. The Next Header of the tunnel header is 41, and the original header follows the tunnel header directly: no extension header, and no Tunnel Encapsulation Limit option (RFC2473-HDR-6, HDR-7, LIM-24).
4. The Payload Length of the tunnel header is 148, the length of the original packet (RFC2473-HDR-5).
5. The original packet is the datagram that A sent: the Source Address 2001:db8:1::a, the Destination Address 2001:db8:4::d, and the UDP datagram of 108 octets with the payload of A (RFC2473-ENC-1, ENC-2, ENC-8, HDR-1, TUN-1, ENG-8).

### Notes

- The Hop Limit of the original header is the subject of [The original Hop Limit at the entry point](#the-original-hop-limit-at-the-entry-point), and the Hop Limit, the Traffic Class and the Flow Label of the tunnel header are the subjects of the checks after it.

## The original Hop Limit at the entry point

Checks: **RFC2473-ENC-3**, **ENC-4**, **LOOP-5** (description).

### Requirement

RFC 2473 §3.1 and §4.1.3: the entry point processes the original packet by the forwarding rules of its protocol. For an IPv6 original packet, the Hop Limit of the original header is decremented by one. Each encapsulation of the original packet counts as a forwarding operation.

### Scenario constants

- The path and the tunnel T, with no change. Flow 2000, whose datagrams leave A with the Hop Limit 40.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of A on L1 and of B on L2.

### Expected observations

1. On L1, from A, the datagrams of flow 2000 with the Hop Limit 40; on L2, from B, tunnel packets that carry them. This confirms the stimulus.
2. In each tunnel packet on L2, the Hop Limit of the original header is 39, one less than on L1 (RFC2473-ENC-3, ENC-4, LOOP-5).

## The tunnel hop limit

Checks: **RFC2473-STATE-7** (should (lower case)), **STATE-11**, **HDR-10**, **HDR-11**, **STATE-10** (description).

### Requirement

RFC 2473 §5 and §6.3: the entry point sets the Hop Limit of the tunnel header to the tunnel hop limit, independently of the Hop Limit of the original header, and copies it into the tunnel header of each packet that it encapsulates. With no configured value, the default for a router is the default IPv6 Hop Limit of the Assigned Numbers, 64.

### Scenario constants

- The path and the tunnel T, with no change: no tunnel hop limit is configured, and B is a router.
- Flow 2000, whose datagrams leave A with the Hop Limit 40, and flow 2001, whose datagrams leave A with the Hop Limit 200.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flows 2000 and 2001 at A.
3. Observe the frames of B on L2.

### Expected observations

1. On L2, from B, tunnel packets that carry the datagrams of flows 2000 and 2001, with the original Hop Limits 39 and 199. This confirms the stimulus.
2. The Hop Limit of the tunnel header is the same in every tunnel packet of both flows (RFC2473-STATE-7, STATE-11, HDR-10).
3. The Hop Limit of the tunnel header is 64 (RFC2473-HDR-11, STATE-10).

### Notes

- Observation 2 holds for any tunnel hop limit, and observation 3 names the default value. A model that sets another fixed value passes observation 2 and fails observation 3, so the two are two tests.
- RFC 2473 names the value "64 at the time of writing this document"; the default Hop Limit of the IANA register is still 64.

## The tunnel as one hop

Checks: **RFC2473-STATE-8** (description).

### Requirement

RFC 2473 §6.3: the tunnel is a "single-hop virtual link". The passage of the original packet through the tunnel is like the passage over a link of one hop, whatever the number of hops inside the tunnel, so the tunnel hides its hops from the original packet.

### Scenario constants

- The path and the tunnel T, with no change. Flow 2000, whose datagrams leave A with the Hop Limit 40.

### Size or value arithmetic

- B forwards the original packet onto the tunnel, and C forwards it onto L4: two forwarding operations. I forwards only the tunnel packet. On L4 the Hop Limit of the original packet is 40 − 2 = 38. Without the tunnel, it would be 40 − 3 = 37.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of C on L4.

### Expected observations

1. On L4, from C, the datagrams of flow 2000. This confirms the stimulus.
2. The Hop Limit of each datagram on L4 is 38 (RFC2473-STATE-8).

## The Traffic Class and the Flow Label of the tunnel header

Checks: **RFC2473-HDR-3**, **STATE-12**, **HDR-4**, **STATE-14**, **STATE-15** (description).

### Requirement

RFC 2473 §5, §6.4 and §6.5: the entry point sets the Traffic Class of the tunnel header to the configured tunnel Traffic Class, whose default value is zero, and the Flow Label to the configured tunnel Flow Label, whose default value is zero.

### Scenario constants

- The path and the tunnel T, with no change: no tunnel Traffic Class and no tunnel Flow Label is configured.
- Flow 2000, whose datagrams leave A with the Traffic Class 184 (the DSCP 46 and the ECN field 0) and the Flow Label 0.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2000 at A.
3. Observe the frames of A on L1 and of B on L2.

### Expected observations

1. On L1, from A, the datagrams of flow 2000 with the Traffic Class 184; on L2, from B, tunnel packets that carry them. This confirms the stimulus.
2. The Traffic Class of the tunnel header is 0 (RFC2473-HDR-3, STATE-12).
3. The Flow Label of the tunnel header is 0 (RFC2473-HDR-4, STATE-14, STATE-15).

### Notes

- The original Traffic Class is not zero, so that observation 2 can fail: a tunnel that copies the Traffic Class by default writes 184.
- A tunnel whose configuration says "copy the Traffic Class" is in the closing list of [`checks.md`](../checks.md#statements-this-pass-wrote-no-check-for).

## The entry point as the source

Checks: **RFC2473-ENC-10**, **ENG-7** (description).

### Requirement

RFC 2473 §3.1 and §3.4: a source of original packets and the entry point can be the same node. An original packet that the entry point itself sends undergoes encapsulation (path 4 of Fig. 5).

### Scenario constants

- The path and the tunnel T, with no change. A does not send. B has an application that sends "flow 2005": UDP datagrams from port 1005 of B to port 2005 of D, with 100 octets of payload, one each second from 1 second to 5 seconds.

### Procedure

1. Build the path, and configure the routes and the tunnel T.
2. Start flow 2005 at B.
3. Observe the frames of B on L2, and the datagrams that D delivers.

### Expected observations

1. On L2, from B, tunnel packets from 2001:db8:2::b to 2001:db8:3::c that carry the datagrams of flow 2005 from B (RFC2473-ENC-10, ENG-7). This confirms the stimulus.
2. D delivers the five datagrams of flow 2005 (RFC2473-ENC-10).

### Notes

- The check does not observe the Hop Limit of the original packet. §3.1 lowers the Hop Limit of a packet that the entry point forwards, and §4.1.3 counts "each encapsulation of the original packet" as a forwarding operation; the text does not settle whether this holds for a packet that the entry point itself sends.
