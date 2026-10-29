# OSPFv3 — English check procedures: the LSAs

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc5340/catalog.md](../../../standard/rfc5340/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## The LSA header

Checks: **RFC5340-LSA-7**, **LSAH-5**, **LSAH-8**, **LSAH-10**, **LSAH-13**, **LSAH-14**, **LSAH-24**, **LSAH-25**, **LSAH-31**, **LSAH-32**, **LSA-3**, **ORIG-1** (description); covers **RFC5340-LSA-2**, **LSAH-1**, **LSAH-2**, **LSAH-4**, **LSAH-6**, **LSAH-7**, **LSAH-9**, **LSAH-23**, **LSA-1**, **LSA-4**, **LSA-8**, **LSA-13**, **PFX-1**, **PFX-2**, **PFX-3**, **PFX-4**, **RLSA-1**, **NLSA-1**, **LINK-1**, **IAP-1**, **RFC2328-LSA-50**, **LSA-51**, **LSA-52**, **LSA-7**, **RFC5340-SELF-1**, **STRUCT-1**, **STRUCT-4**, **ORIG-3** (description), **RFC2328-LSA-8** (must).

### Requirement

RFC 5340 §4.4.1, §4.4.3 and A.4.2: every LSA starts with a header of 20 octets: LS age, a 16-bit LS type, Link State ID, Advertising Router, LS sequence number, LS checksum and length. The LS type holds the U, S2 and S1 bits and the function code: 0x2001 for a Router-LSA, 0x2002 for a Network-LSA, 0x0008 for a Link-LSA and 0x2009 for an Intra-Area-Prefix-LSA. The Advertising Router is the Router ID of the originator. The sequence numbers start at 0x80000001 and grow by 1 with each new instance.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe every LSA in the Link State Update packets on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the links, Link State Update packets with Router-LSAs, a Network-LSA, Link-LSAs and Intra-Area-Prefix-LSAs. This confirms the stimulus.
2. Every LSA has one of the LS types 0x2001, 0x2002, 0x0008 and 0x2009, and its length field is the number of its octets (RFC5340-LSA-7, LSAH-5, LSAH-13, LSAH-14, LSAH-24, LSAH-25, LSAH-31, LSAH-32).
3. The Advertising Router of every LSA is the Router ID of a router of the mockup (RFC5340-LSAH-8, LSA-3).
4. For each LSA, the first instance on the links has the LS sequence number 0x80000001, and each later instance the number of the one before it plus 1 (RFC5340-LSAH-10, ORIG-1).

## The LS checksum

Checks: **RFC5340-LSAH-12** (description); covers **RFC2328-LSA-57**, **LSA-58**, **LSA-59** (description).

### Requirement

RFC 5340 A.4.2: the LS checksum is the Fletcher checksum of the whole LSA except the LS age, as in RFC 2328 §12.1.7.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe every LSA in the Link State Update packets on L1, L2 and L3, until 90 seconds.

### Expected observations

1. On the links, Link State Update packets with LSAs. This confirms the stimulus.
2. For every LSA, the two Fletcher sums over its octets from the third one to the end are 0, and the LS checksum is not 0 (RFC5340-LSAH-12).

## The Router-LSA

Checks: **RFC5340-RLSA-7**, **RLSA-11**, **RLSA-13**, **RLSA-14**, **RLSA-18**, **RLSAF-9**, **RLSAF-15**, **RLSAF-17**, **RLSAF-19**, **RLSAF-22**, **RLSAF-23**, **RLSAF-24**, **RLSAF-26**, **STRUCT-27**, **RLSA-9** (description), **ORIG-12**, **ORIG-16** (should); covers **RFC5340-RLSA-2**, **RLSA-4**, **RLSA-5**, **RLSA-10**, **RLSAF-1**, **RLSAF-2**, **RLSAF-3**, **RLSAF-11**, **RLSAF-12**, **RLSAF-16**, **RLSAF-25**, **RLSAF-27**, **STRUCT-21**, **LSA-5**, **RLSAF-20** (description), **RLSA-6**, **ORIG-13**, **ORIG-18**, **ORIG-17** (should), **STRUCT-26** (must), **RLSA-3** (may), **RLSAF-13** (should (set to 0, ignore), may (reassigned later)).

### Requirement

RFC 5340 §4.4.3.1, §4.4.3.2 and A.4.3: a Router-LSA has a flags byte, the 24-bit Options of the router, and a link description of 16 octets for each interface with a full adjacency: the Type, an octet of zeros, the Metric, the Interface ID, the Neighbor Interface ID and the Neighbor Router ID. A point-to-point interface with a fully adjacent neighbor gives a Type 1 link with the Interface ID of the neighbor and its Router ID. A broadcast interface that is fully adjacent to the Designated Router gives a Type 2 link with the Interface ID and the Router ID of the Designated Router. The Metric is the output cost of the interface. An interface without full adjacencies, and a stub link, give no link description. The router sets the V6-bit and the R-bit of its Options, and the E-bit in an area that is not a stub area.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets on L1 and L2 and the Router-LSAs of R1 and R4 in the Link State Update packets, until 90 seconds.

### Expected observations

1. On L2 the Router-LSA of R4 after 65 seconds, and on L1 the Router-LSA of R1 after 65 seconds. This confirms the stimulus.
2. The last Router-LSA of R4 has exactly one link description: Type 2, the Interface ID of R4 on L2, and as the Neighbor Interface ID and the Neighbor Router ID those of R4 itself, the Designated Router of L2; L3, with no neighbor, gives no link (RFC5340-RLSA-7, RLSA-9, RLSA-18, RLSAF-17, RLSAF-23, RLSAF-24, RLSAF-26, STRUCT-27).
3. The last Router-LSA of R1 has exactly one link description: Type 2, the Interface ID of R1 on L1, the Interface ID of R2 on L1 and the Neighbor Router ID 2.2.2.2 (RFC5340-RLSA-13, RLSA-14, RLSAF-19, STRUCT-26).
4. The flags byte of every Router-LSA is 0 (RFC5340-RLSAF-9).
5. The link description of the last Router-LSA of R4 has the Metric 2, the cost of its interface to L2 (RFC5340-RLSA-11).
6. The link description of the last Router-LSA of R1 has the Metric 1, the cost of its interface to L1 (RFC5340-RLSAF-22).
7. The Options of every Router-LSA are 0x000013: V6, E and R set (RFC5340-RLSAF-15, ORIG-12, ORIG-16).

## The Network-LSA

Checks: **RFC5340-NLSA-4**, **NLSA-6**, **NLSA-7**, **NLSA-9**, **NLSAF-7**, **NLSAF-8**, **NLSAF-9**, **STRUCT-11**, **LSA-11** (description); covers **RFC5340-NLSA-1**, **NLSA-2**, **NLSA-3**, **NLSA-5**, **NLSAF-1**, **NLSAF-2**, **NLSAF-3**, **NLSAF-4**, **NLSAF-5**, **NLSAF-6**, **NLSAF-10**, **LSAH-9**, **LINK-8**, **RFC2328-NLSA-3**, **NLSA-4**, **RFC5340-ORIG-11** (description), **ORIG-6**, **ORIG-7** (may).

### Requirement

RFC 5340 §4.4.3.3 and A.4.4: the Designated Router of a transit link originates a Network-LSA with its Interface ID on the link as the Link State ID. The body is an octet of zeros, the 24-bit Options — the logical OR of the Options of the Link-LSAs of the fully adjacent routers — and the Router IDs of the Designated Router and of each router fully adjacent to it. It carries no network mask.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R2 on L1 and the Network-LSAs in the Link State Update packets, until 90 seconds.

### Expected observations

1. On L1, a Network-LSA after 40 seconds. This confirms the stimulus.
2. On L1, no router other than R2 originates a Network-LSA, and every Network-LSA of R2 has the Interface ID of R2 on L1 as its Link State ID (RFC5340-NLSA-4, NLSA-6, STRUCT-11, LSA-11).
3. Every Network-LSA of R2 has the octet of zeros before its Options (RFC5340-NLSA-7, NLSAF-7).
4. The last Network-LSA of R2 lists 2.2.2.2, 1.1.1.1, 3.3.3.3 and 5.5.5.5, each once, and nothing else (RFC5340-NLSAF-8, NLSAF-9).
5. The Options of the last Network-LSA of R2 are the logical OR of the Options of the last Link-LSAs for L1 of R1, R3 and R5, the routers fully adjacent to R2 (RFC5340-NLSA-9).

## The Link-LSA

Checks: **RFC5340-LINK-2**, **LINK-3**, **LINK-5**, **LINK-6**, **LINK-7**, **LINK-9**, **LINK-10**, **LINKF-8**, **LINKF-11**, **LINKF-12**, **LINKF-14**, **LSA-12**, **PFX-10**, **PFX-11**, **PFX-13**, **PFX-14** (description); covers **RFC5340-LINK-1**, **LINK-11**, **LINK-12**, **LINKF-1**, **LINKF-2**, **LINKF-4**, **LINKF-5**, **LINKF-6**, **LINKF-7**, **LINKF-9**, **LINKF-10**, **LINKF-13**, **STRUCT-20**, **PFX-9**, **PFX-12**, **PFX-16**, **LSA-6** (description), **PFX-20** (should (set to 0, ignore), may (reassigned later)).

### Requirement

RFC 5340 §4.4.3.8, A.4.1 and A.4.9: each router originates a Link-LSA for each attached link with two or more routers, with link-local flooding scope. Its Link State ID is the Interface ID of the router on the link. The body holds the Router Priority of the interface, the 24-bit Options of the router, the link-local address of the router on the link, the number of prefixes, and each IPv6 prefix of the link as PrefixLength, PrefixOptions, 16 bits of zeros and the Address Prefix in ((PrefixLength + 31) / 32) words.

### Scenario constants

- The mockup, with no change.

### Size or value arithmetic

- The prefix 2001:db8:1::/64 takes 2 words of Address Prefix, so the Link-LSA with one prefix is 20 + 24 + 4 + 8 = 56 octets.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets on L1 and the Link-LSAs in the Link State Update packets on L1, until 90 seconds.

### Expected observations

1. On L1, Link-LSAs of R1, R2, R3 and R5. This confirms the stimulus.
2. Every Link-LSA of a router on L1 has the Interface ID of the router on L1 as its Link State ID (RFC5340-LINK-5, LSA-12).
3. Every Link-LSA has the Router Priority of its originator on L1 (RFC5340-LINK-6, LINKF-8).
4. The link-local address in every Link-LSA is the IPv6 source address of the Hello packets of its originator on L1 (RFC5340-LINK-9, LINKF-11).
5. Every Link-LSA of L1 holds one prefix: the PrefixLength 64, 16 bits of zeros and the Address Prefix 2001:db8:1:: in 2 words, and its # prefixes field is 1 (RFC5340-LINK-10, LINKF-12, LINKF-14, PFX-10, PFX-11, PFX-13, PFX-14).
6. Each of R1, R2, R3 and R5 originates a Link-LSA for L1, and no Link-LSA of L1 appears on L2 (RFC5340-LINK-2, LINK-3).
7. Every Link-LSA has the Options 0x000013 (RFC5340-LINK-7).

## The Intra-Area-Prefix-LSA

Checks: **RFC5340-IAP-8**, **IAP-10**, **IAP-11**, **IAP-16**, **IAP-19**, **IAP-20**, **IAP-25**, **IAPF-6**, **IAPF-7**, **IAPF-11**, **IAP-22** (description), **IAP-13** (should not); covers **RFC5340-IAP-1**, **IAP-2**, **IAP-3**, **IAP-4**, **IAP-6**, **IAP-7**, **IAP-9**, **IAP-14**, **IAP-17**, **IAP-28**, **IAP-33**, **IAPF-1**, **IAPF-2**, **IAPF-3**, **IAPF-5**, **IAPF-10**, **IAPF-12**, **LSA-9**, **LSA-10**, **NLSA-8**, **ORIG-10**, **IAP-31**, **IAPF-4**, **PFX-5** (description), **IAPF-8**, **IAPF-9** (should), **IAP-5** (may).

### Requirement

RFC 5340 §4.4.3.9 and A.4.10: the prefixes of the area travel in Intra-Area-Prefix-LSAs. The Designated Router of a transit link originates one that refers to its Network-LSA — Referenced LS Type 0x2002, the Interface ID of the Designated Router as the Referenced Link State ID, and its Router ID as the Referenced Advertising Router — with the prefixes of the Link-LSAs of the link, without link-local addresses, each with the Metric 0. A router originates one that refers to its Router-LSA — Referenced LS Type 0x2001, the Referenced Link State ID 0, its Router ID — with the prefixes of its other interfaces, each with the output cost of the interface; it leaves out the prefixes of an interface that its Router-LSA describes as a Type 2 link.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the routers.
3. Observe the Hello packets of R2 on L1 and the Intra-Area-Prefix-LSAs in the Link State Update packets, until 90 seconds.

### Expected observations

1. On the links, Intra-Area-Prefix-LSAs of R2 and of R4 after 65 seconds. This confirms the stimulus.
2. The last Intra-Area-Prefix-LSA of R2 that refers to its Network-LSA has the Referenced LS Type 0x2002, the Interface ID of R2 on L1 as the Referenced Link State ID, and 2.2.2.2 as the Referenced Advertising Router (RFC5340-IAP-10, IAPF-7).
3. It holds exactly one prefix, 2001:db8:1::/64, and no link-local prefix (RFC5340-IAP-11, IAP-13, IAPF-11).
4. The last Intra-Area-Prefix-LSA of R4 that refers to its Router-LSA has the Referenced LS Type 0x2001, the Referenced Link State ID 0 and the Referenced Advertising Router 4.4.4.4 (RFC5340-IAP-20).
5. The last Router-LSA of R1 reports L1 as a Type 2 link, and the last Intra-Area-Prefix-LSA of R1 that refers to its Router-LSA does not hold 2001:db8:1::/64, the prefix of L1 (RFC5340-IAP-22). An earlier instance can hold it: before R1 is fully adjacent on L1, its Router-LSA does not report L1 as a Type 2 link.
6. The # prefixes field of every Intra-Area-Prefix-LSA is the number of prefixes that it holds (RFC5340-IAPF-6).
7. R2 originates an Intra-Area-Prefix-LSA whose Referenced Link State ID and Referenced Advertising Router are the Interface ID of R2 on L1 and 2.2.2.2: one for the prefixes of L1 (RFC5340-IAP-8).
8. The prefix of the last such Intra-Area-Prefix-LSA of R2 has the Metric 0 (RFC5340-IAP-16).
9. The last Intra-Area-Prefix-LSA of R4 that refers to its Router-LSA holds 2001:db8:3::/64, the prefix of its stub link L3, and no other prefix (RFC5340-IAP-19).
10. In that Intra-Area-Prefix-LSA of R4, 2001:db8:3::/64 has the Metric 1, the cost of the interface to L3 (RFC5340-IAP-25).
