# OSPFv2 — English check procedures: the LSAs

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc2328/catalog.md](../../../standard/rfc2328/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The LSA header

Checks: **RFC2328-LSA-7**, **LSA-32**, **LSA-33**, **LSA-42**, **LSA-43**, **LSA-50**, **LSA-52**, **LSAH-12**, **LSAH-16**, **LSAH-19** (description), **LSA-8** (must), **LSA-20**, **ORIG-15** (should); covers **RFC2328-LSA-2**, **LSA-27**, **LSA-28**, **LSAH-7**, **LSAH-10**, **LSAH-11**, **LSAH-13**, **LSAH-15**, **LSAH-17**, **LSA-3**, **LSA-24**, **LSA-47**, **LSA-49**, **ORIG-7**, **IFACE-17**, **ORIG-1**, **ORIG-12**, **LSAH-1**, **LSA-1**, **LSA-4**, **LSA-31**, **LSA-44**, **LSAH-5**, **ORIG-5**, **ORIG-6**, **ORIG-8**, **LSDB-1**, **LSDB-2**, **LSDB-3**, **LSDB-6**, **LSDB-9**, **LSDB-12**, **LSUF-6**, **LSUF-7**, **AREA-1**, **AREA-2**, **AREA-3**, **AREA-4**, **AREA-13**, **AREA-14**, **STRUCT-4**, **LSDB-4** (description), **FLOOD-69**, **LSA-5** (must), **LSAH-4** (may), **LSA-6** (should).

### Requirement

RFC 2328 §12.1, §12.4 and A.4.1: every LSA starts with a header of 20 octets. A Router-LSA has the LS type 1 and the Router ID of its originator as both the Link State ID and the Advertising Router. A Network-LSA has the LS type 2, the IP interface address of the Designated Router as the Link State ID, and the Router ID of the Designated Router as the Advertising Router. The smallest LS sequence number is 0x80000001 (InitialSequenceNumber), and each new instance has the next number. The originator gives a new instance the LS age 0, and each hop of the flooding adds InfTransDelay. The length field holds the length of the LSA with its header. In an area that is not a stub area the E-bit of the Options is set. A router originates a new instance only when the contents of the LSA change.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe every LSA in the Link State Update packets on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the links, Link State Update packets with the Router-LSAs of the five routers and a Network-LSA. This confirms the stimulus.
2. Every LSA has the LS type 1 or 2, and its length field is the number of its octets (RFC2328-LSAH-12, LSAH-19).
3. Every Router-LSA has its Advertising Router as its Link State ID, and that is the Router ID of a router of the mockup (RFC2328-LSA-32, LSA-42, LSA-43).
4. Every Network-LSA has the Link State ID 10.0.1.2 and the Advertising Router 10.0.1.2: the interface address and the Router ID of R2, the Designated Router of L1 (RFC2328-LSA-33, LSAH-16).
5. For each LSA, every instance on the links has an LS sequence number of at least 0x80000001, and each later instance a larger number than the instance before it (RFC2328-LSA-50, LSA-52).
6. In a Link State Update packet from the originator of an LSA, the LSA has the LS age InfTransDelay, 1; in a Link State Update packet from another router it has an LS age of at least 2 (RFC2328-LSA-7, LSA-8).
7. Every LSA has the E-bit set in its Options (RFC2328-LSA-20).
8. Two successive instances of the same LSA differ in their contents after the LS sequence number and the LS checksum: in their Options, their length or their body (RFC2328-ORIG-15).

### Notes

- Observation 8 is a test of its own: ORIG-15 has the word "should", and the other observations state rules without it.

## The LS checksum

Checks: **RFC2328-LSA-57**, **LSA-58**, **LSA-59**, **LSAH-18** (description); covers **RFC2328-LSA-56**, **LSA-61**, **ORIG-7** (description).

### Requirement

RFC 2328 §12.1.7 and A.4.1: the LS checksum is the Fletcher checksum of the ISO connectionless datagrams (RFC 905 Annex B), over the whole LSA except the LS age field. Its value is never 0, and its calculation is not optional.

### Scenario constants

- The mockup, with no change.

### Size or value arithmetic

- With the right checksum, the two Fletcher sums over the octets of the LSA from its third octet to its end, the checksum included, are both 0 modulo 255.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe every LSA in the Link State Update packets on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the links, Link State Update packets with LSAs. This confirms the stimulus.
2. For every LSA, the two Fletcher sums over its octets from the third one to the end are 0 (RFC2328-LSA-57, LSA-58, LSAH-18).
3. No LSA has the LS checksum 0: the router calculates the checksum of every LSA (RFC2328-LSA-59, LSA-61).

## The Router-LSA of a router on a point-to-point network

Checks: **RFC2328-RLSA-12**, **RLSA-17**, **RLSA-31**, **RLSA-37**, **RLSA-38**, **RLSAF-6**, **RLSAF-23**, **RLSA-14**, **RLSA-18**, **RLSA-42** (description), **RLSA-32**, **RLSA-33**, **RLSA-35**, **RLSA-36** (should), **RLSA-21**, **RLSAF-3**, **RLSAF-11** (must); covers **RFC2328-RLSA-1**, **RLSA-2**, **RLSA-11**, **RLSA-16**, **RLSA-20**, **RLSA-30**, **RLSAF-1**, **RLSAF-4**, **RLSAF-10**, **RLSAF-12**, **RLSAF-13**, **RLSAF-15**, **RLSAF-17**, **RLSAF-19**, **RLSAF-21**, **RLSAF-24**, **ADJ-28**, **NBST-17**, **ORIG-20**, **RLSA-10**, **RLSA-22**, **RLSA-3**, **RLSA-24**, **RLSA-28**, **RLSAF-2**, **RLSAF-5**, **RLSAF-14**, **RLSAF-16**, **RLSAF-18**, **RLSAF-22**, **IFACE-35**, **NBST-4**, **RLSA-4**, **RLSA-5** (description), **RLSA-23** (should).

### Requirement

RFC 2328 §12.4.1, §12.4.1.1, §12.4.1.2 and A.4.2: a router describes all its links to the area in one Router-LSA. For a numbered point-to-point interface with a fully adjacent neighbor it adds a Type 1 link with the Router ID of the neighbor as the Link ID, its own interface address as the Link Data, and the output cost of the interface. While the interface is in the state Point-to-Point it also adds a Type 3 link: either the neighbor address with the mask 0xffffffff, or the subnet with its mask, with the output cost. For a broadcast interface with no adjacent router, it adds a Type 3 link with the network number, the network mask and the output cost. The flags byte holds the bits V, E and B, all 0 for a router in one area with no external routes, and the next octet is 0. The # links field counts the links, and each link has a # TOS field 0 when it has no TOS metrics. Only a stub link can have the cost 0.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Router-LSAs of R4 in the Link State Update packets on L2, until 90 seconds.

### Expected observations

1. On L2, from R4, a Router-LSA of R4 after a Database Description packet of R3: the adjacency of L2. This confirms the stimulus.
2. The last instance of the Router-LSA of R4 has the flags byte 0 and the next octet 0 (RFC2328-RLSAF-6).
3. It has a Type 1 link with the Link ID 10.0.2.1, the Router ID of R3, the Link Data 10.0.2.2 and the metric 2 (RFC2328-RLSA-12, RLSA-17, RLSA-31, RLSA-32, RLSA-33, RLSA-35).
4. It has a Type 3 link for L2: the Link ID 10.0.2.1 with the Link Data 255.255.255.255, or the Link ID 10.0.2.0 with the Link Data 255.255.255.252, and the metric 2 (RFC2328-RLSA-36, RLSA-37, RLSA-38).
5. It has a Type 3 link for L3 with the Link ID 10.0.3.0, the Link Data 255.255.255.0 and the metric 1 (RFC2328-RLSA-14, RLSA-18, RLSA-42).
6. It has no other link, its # links field is 3, every # TOS field is 0, and no link has the metric 0 (RFC2328-RLSAF-3, RLSAF-11, RLSAF-23, RLSA-21).

## The Router-LSA of a router on a broadcast network

Checks: **RFC2328-RLSA-13**, **RLSA-39**, **RLSA-40**, **RLSA-41** (description); covers **RFC2328-RLSA-27**, **RLSAF-19**, **ORIG-16**, **RLSAF-17** (description), **IFST-37** (may), **ORIG-17** (should).

### Requirement

RFC 2328 §12.4.1.2: for an interface to a broadcast network in the state Waiting, the router adds one Type 3 link with the network number, the network mask and the output cost. When a Designated Router exists and the router is fully adjacent to it, the router adds instead one Type 2 link with the IP interface address of the Designated Router as the Link ID, its own interface address as the Link Data, and the output cost.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Router-LSAs of R1 in the Link State Update packets on L1, until 90 seconds.

### Expected observations

1. On L1, Router-LSAs of R1 before 39 seconds and after 50 seconds. This confirms the stimulus.
2. Every Router-LSA of R1 before 39 seconds has exactly one link: a Type 3 link with the Link ID 10.0.1.0, the Link Data 255.255.255.0 and the metric 1 (RFC2328-RLSA-39, RLSA-40).
3. The last Router-LSA of R1 has exactly one link: a Type 2 link with the Link ID 10.0.1.2, the address of R2, the Link Data 10.0.1.1 and the metric 1 (RFC2328-RLSA-13, RLSA-41).

## The Router-LSA of a router on a Point-to-MultiPoint network

Checks: **RFC2328-RLSA-45**, **RLSA-46**, **RLSA-47**, **HELLO-15**, **ADJ-9** (description); covers **RFC2328-ADJ-10** (may).

### Requirement

RFC 2328 §9.5, §10.4 and §12.4.1.4: on a Point-to-MultiPoint network the router sends a separate Hello packet to each neighbor, and becomes adjacent to each neighbor, with no election. For a Point-to-MultiPoint interface, the Router-LSA has a single Type 3 link with the address of the interface as Link ID, 0xffffffff as Link Data and the cost 0, and a Type 1 link for each fully adjacent neighbor, with the Router ID of the neighbor as Link ID, the address of the interface as Link Data and the output cost of the interface.

### Scenario constants

- The mockup, but L1 is a Point-to-MultiPoint network: each of R1, R2, R3 and R5 has the other three routers of L1 as configured neighbors.

### Procedure

1. Build the mockup, with a Point-to-MultiPoint L1.
2. Start the routers.
3. Observe the Hello packets on L1 and the Router-LSAs of R1 in the Link State Update packets on L1, until 90 seconds.

### Expected observations

1. On L1, Hello packets of R1, R2, R3 and R5, and a Router-LSA of R1. This confirms the stimulus.
2. Every Hello packet on L1 goes to the address of one router of L1, and each of R1, R2, R3 and R5 sends Hello packets to each of the other three (RFC2328-HELLO-15, ADJ-9, ADJ-10).
3. The last Router-LSA of R1 has exactly one Type 3 link for L1: the Link ID 10.0.1.1, the Link Data 255.255.255.255 and the Metric 0 (RFC2328-RLSA-45, RLSA-46).
4. The last Router-LSA of R1 has one Type 1 link for each of R2, R3 and R5, and no other Type 1 link: the Router ID of the neighbor as Link ID, 10.0.1.1 as Link Data and the Metric 1 (RFC2328-RLSA-47).

## The Network-LSA

Checks: **RFC2328-NLSA-3**, **NLSA-4**, **NLSA-6**, **NLSA-7**, **NLSA-8**, **NLSAF-7**, **NLSAF-8**, **LSAH-14** (description), **IFST-19** (must); covers **RFC2328-NLSA-1**, **NLSA-2**, **NLSAF-1**, **NLSAF-3**, **NLSAF-4**, **NLSAF-5**, **NLSAF-9**, **NLSAF-10**, **NLSAF-11**, **ADJ-31**, **ADJ-32**, **IFACE-29**, **ORIG-2**, **LSAH-3**, **NLSAF-6**, **NLSA-5**, **NLSA-9**, **NLSAF-2**, **ADJ-47**, **ADJ-33**, **NBST-32** (description), **ORIG-18**, **ORIG-21** (should).

### Requirement

RFC 2328 §12.4.2 and A.4.3: the Designated Router of a transit broadcast network originates one Network-LSA, once it is fully adjacent to at least one other router. Its Link State ID is the IP interface address of the Designated Router, its Network Mask the mask of the network, and its Attached Router fields the Router IDs of the Designated Router itself and of each router fully adjacent to it.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Network-LSAs in the Link State Update packets on L1 and L2, until 90 seconds.

### Expected observations

1. On L1, a Network-LSA after 40 seconds. This confirms the stimulus.
2. Every Network-LSA has the Advertising Router 10.0.1.2, and no Network-LSA appears before 39 seconds (RFC2328-NLSA-3, NLSA-4, IFST-19).
3. Every Network-LSA has the Link State ID 10.0.1.2 and the Network Mask 255.255.255.0 (RFC2328-NLSA-8, NLSAF-7, LSAH-14).
4. The last instance of the Network-LSA lists the Router IDs 10.0.1.2, 10.0.1.1, 10.0.2.1 and 10.0.1.4: R2 itself and the three routers fully adjacent to it, each once (RFC2328-NLSA-6, NLSA-7, NLSAF-8).
