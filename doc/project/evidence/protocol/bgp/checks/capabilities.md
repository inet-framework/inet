# BGP-4 — English check procedures: the capabilities and the other address families

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../checks.md), [rfc4760/catalog.md](../../../standard/rfc4760/catalog.md), [rfc5492/catalog.md](../../../standard/rfc5492/catalog.md), [rfc6793/catalog.md](../../../standard/rfc6793/catalog.md)

The common mockup, the rules and the index are in [`checks.md`](../checks.md). The procedures come from the specification only. They name no simulation model and no code.

## Routes of another address family

Checks: **RFC4760-MPREACH-1**, **MPREACH-5**, **MPCAP-2**, **MPCAP-3**, **MPCAP-4**, **RFC5492-CAPPAR-1**, **CAPPAR-3** (description), **RFC4760-MPREACH-13**, **MPREACH-19**, **MPREACH-20**, **MPCAP-9** (must), **MPREACH-17**, **MPCAP-1**, **RFC5492-CAPPAR-12** (should), **RFC4760-MPREACH-21**, **MPREACH-23** (should not), **RFC5492-CAPOV-3** (may); covers **RFC4760-MPINTRO-3**, **MPINTRO-5**, **MPREACH-2**, **MPREACH-3**, **MPREACH-4**, **MPREACH-6**, **MPREACH-11**, **MPREACH-12**, **MPREACH-15**, **MPCAP-5**, **MPCAP-7**, **NLRI-1**, **NLRI-2**, **NLRI-3**, **NLRI-5**, **SAFI-2**, **RFC5492-CAPPAR-2**, **CAPPAR-4**, **CAPPAR-5**, **CAPPAR-6**, **CAPPAR-7**, **CAPOV-4**, **CAPOV-5**, **RFC4760-MPINTRO-1**, **MPINTRO-2**, **MPREACH-8**, **MPREACH-9**, **MPREACH-16**, **MPREACH-18**, **SAFI-1** (description), **MPCAP-6**, **RFC5492-CAPPAR-13** (should), **CAPOV-6** (may), **RFC4760-MPREACH-7**, **MPREACH-10** (must), **RFC5492-CAPPAR-8** (should not).

### Requirement

RFC 4760 §3 and §8, and RFC 5492 §3 and §4: speakers that carry IPv6 routes advertise the Multiprotocol Extensions capability, code 1, with the AFI 2 and the SAFI 1, in one Capabilities Optional Parameter, type 2, of their OPEN messages, and exchange IPv6 routes only when both advertised it. An UPDATE message carries IPv6 routes in MP_REACH_NLRI, type code 14, an optional non-transitive attribute with the AFI, the SAFI, the length and the address of the next hop, a Reserved octet of zero, and the NLRI. Such an UPDATE message holds ORIGIN and AS_PATH, LOCAL_PREF toward an internal peer, and no NEXT_HOP attribute. The next hop follows the rules of NEXT_HOP.

### Scenario constants

- The IPv6 mockup of [`checks.md`](../checks.md#the-ipv6-mockup): the topology and the sessions of the mockup, with IPv6 addresses only.

### Procedure

1. Build the IPv6 mockup.
2. Start the speakers.
3. Observe the BGP messages on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, OPEN messages and UPDATE messages with IPv6 routes. This confirms the stimulus.
2. Every OPEN message holds exactly one Capabilities Optional Parameter, type 2, made of whole capabilities, each with a code, a length and a value of that length (RFC5492-CAPOV-3, CAPPAR-1, CAPPAR-3, CAPPAR-12).
3. That parameter holds the Multiprotocol Extensions capability: the code 1, the length 4, the AFI 2, a Reserved octet of zero and the SAFI 1 (RFC4760-MPCAP-1, MPCAP-2, MPCAP-3, MPCAP-4).
4. Every UPDATE message with IPv6 routes holds them in MP_REACH_NLRI: the type code 14, the Optional bit 1 and the Transitive bit 0, the AFI 2, the SAFI 1, a Reserved octet of zero, and whole IPv6 prefixes (RFC4760-MPREACH-1, MPREACH-5, MPREACH-13).
5. The next hop in MP_REACH_NLRI on L2 and L3 is a global IPv6 address of the sender on that link, 16 octets, with an optional link-local address after it in 32 octets (RFC4760-MPREACH-17).
6. Every UPDATE message with MP_REACH_NLRI holds ORIGIN and AS_PATH, LOCAL_PREF on L1 only, and no NEXT_HOP attribute (RFC4760-MPREACH-19, MPREACH-20, MPREACH-21).
7. The UPDATE messages of R2 to R1 hold the IPv6 routes of N3 and N4: both speakers of each session advertised the capability, and the routes cross the sessions (RFC4760-MPCAP-9).
8. No UPDATE message holds one IPv6 prefix in more than one of its MP_REACH_NLRI and MP_UNREACH_NLRI attributes (RFC4760-MPREACH-23).

## The four-octet AS number capability

Checks: **RFC6793-AS4NEW-1**, **AS4NEW-2** (must); covers **RFC6793-AS4EXT-1**, **AS4EXT-2**, **AS4EXT-3** (description).

### Requirement

RFC 6793 §3 and §4.1: a speaker that supports four-octet AS numbers advertises the capability, code 65, length 4, with its own AS number in four octets, to its internal and external peers in a Capabilities Optional Parameter of its OPEN messages.

### Scenario constants

- The mockup, with no change.

### Procedure

1. Build the mockup.
2. Start the speakers.
3. Observe the OPEN messages on L1, L2 and L3, until 30 seconds.

### Expected observations

1. On L1, L2 and L3, an OPEN message from each speaker of each session. This confirms the stimulus.
2. Every OPEN message holds the four-octet AS number capability, code 65, length 4, with the AS number of its sender in four octets (RFC6793-AS4NEW-1, AS4NEW-2).
