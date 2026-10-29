# OSPFv3 — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc5340/catalog.md](../../standard/rfc5340/catalog.md), [rfc2328/catalog.md](../../standard/rfc2328/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockup, the rules every check obeys, the index, and the statements of RFC 5340 that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to. Where RFC 5340 keeps a procedure of RFC 2328, a check names the RFC 2328 entries as covered statements; the checks of those entries for IPv4 are in [`ospfv2/checks.md`](../ospfv2/checks.md).

## Common mockup

**The routers and the links.** Five routers, R1 to R5, in one area, the backbone 0.0.0.0, with the topology of the [OSPFv2 mockup](../ospfv2/checks.md#common-mockup) and no host. L1 is a broadcast network with four routers; L2 is a broadcast network with R3 and R4; L3 is a broadcast network with R4 only, a stub link. One check makes L2 a point-to-point network instead. Every link has an MTU of 1500 octets. Each interface has a link-local address and the global address of the table.

| Link | Type | Prefix | Global addresses |
| --- | --- | --- | --- |
| L1 | broadcast | 2001:db8:1::/64 | R1 ::1, R2 ::2, R3 ::3, R5 ::4 |
| L2 | broadcast | 2001:db8:2::/64 | R3 ::1, R4 ::2 |
| L3 | broadcast | 2001:db8:3::/64 | R4 ::1 |

**The configuration of the routers.** The Router IDs are R1 1.1.1.1, R2 2.2.2.2, R3 3.3.3.3, R4 4.4.4.4 and R5 5.5.5.5. The Router Priority on L1 is 1 for R1, 2 for R2, 1 for R3 and 0 for R5; on L2 it is 1 for R3 and R4, and on L3 1 for R4. The interface output cost is 1 on L1 and L3 and 2 on L2. On every interface, HelloInterval is 10 seconds and RouterDeadInterval 40 seconds, and the Instance ID is 0. Every router takes part in IPv6 routing, and no router has an external route. Every router starts OSPF at 0 seconds, unless a check says otherwise.

**What the configuration gives.** The election of RFC 2328 §9.4 gives R2 as Designated Router of L1 and R3 as Backup Designated Router: R2 has the highest Router Priority, and R3 has a higher Router ID than R1, with the same priority. R5 is never eligible. On L2 the election gives R4 as Designated Router, with the higher Router ID, and R3 as Backup Designated Router. R4 is alone on L3. The Options that a router sets are V6, E and R: the bits 0x000013 of the 24-bit field.

## Rules every check obeys

- **An observation names the link and the sender.** "On L1, from R1" means the IPv6 packets that R1 sends onto L1, as they leave R1. The IPv6 header, the OSPF packet header, the body of each packet type and each LSA are read from the octets, in the order of transmission, by the formats of RFC 5340 Appendix A.
- **An OSPF packet is an IPv6 packet with the Next Header 89.** An observation of OSPF packets is about those packets only.
- **The Interface ID of an interface is the one that the router puts in its Hello packets on that link.** A check compares the other places that hold an Interface ID with that value.
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs before the observation that checks the rule.
- **The fields of a packet come last** in a check that also observes a sequence, so that a wrong field does not keep the sequence from a verdict.
- **A rule for "every packet" holds for the whole observation**, until 90 seconds unless a check says otherwise.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The packet header](checks/packets.md#the-packet-header) | `checks/packets.md` | RFC5340-PROC-5, PROC-7, PROC-8, PROC-9, PROC-10, PROC-11, PKT-2, PKT-3, PKT-4, PKT-5, PKT-6, PKT-9, PKT-14, PKT-16, STRUCT-14; covers RFC5340-PROC-3, PROC-4, PROC-6, PKT-1, PKT-7, PKT-10, PKT-11, PKT-12, PKT-13, STRUCT-13 |
| [The encapsulation](checks/packets.md#the-encapsulation) | `checks/packets.md` | RFC5340-PROC-1, STRUCT-18, ENC-8, ENC-10, PROC-13, ENC-7, ENC-15; covers RFC5340-ENC-1, ENC-12, PROC-12, PROC-2, ENC-11, ENC-14, RFC2328-SEND-17, RFC5340-ENC-6 |
| [Hello packets](checks/hello.md#hello-packets) | `checks/hello.md` | RFC5340-PROC-16, PROC-20, PROC-17, HELLOF-6, HELLOF-7, HELLOF-9, HELLOF-10, HELLOF-11, HELLOF-16, OPT-2, PROC-51, PROC-23, OPT-3; covers RFC5340-STRUCT-8, STRUCT-10, PROC-15, PROC-52, PROC-53, HELLOF-1, HELLOF-2, HELLOF-3, HELLOF-5, OPT-1, OPT-6, OPT-9, PROC-50, RFC2328-HELLO-11, HELLO-2, HELLO-3, RFC5340-STRUCT-28, PROC-44, PROC-46, OPT-10, OPT-11, PROC-22, OPT-7, STRUCT-9, ENC-9 |
| [The election of the Designated Router](checks/hello.md#the-election-of-the-designated-router) | `checks/hello.md` | RFC5340-STRUCT-24, PROC-18, PROC-19, HELLOF-12, HELLOF-14, HELLOF-13, HELLOF-15; covers RFC5340-STRUCT-23, STRUCT-29, STRUCT-30, PROC-54, HELLOF-8, RFC2328-DR-3, DR-7, DR-9, DR-15, IFST-45, IFACE-21, IFST-10, RFC2328-DR-5, RFC2328-DR-6, RFC2328-DR-8 |
| [Adjacencies on a broadcast network](checks/adjacency.md#adjacencies-on-a-broadcast-network) | `checks/adjacency.md` | RFC5340-STRUCT-32, STRUCT-31; covers RFC5340-STRUCT-25, RFC2328-ADJW-2, ADJW-4, ADJ-53, NBST-38, IFST-14, IFST-16, ADJW-6 |
| [The database exchange](checks/adjacency.md#the-database-exchange) | `checks/adjacency.md` | RFC5340-DDF-7, DDF-8, DDF-9, DDF-10, DDF-11, DDF-13, DDF-14, DDF-15, DDF-16, PROC-25, LSRF-7, LSRF-8, LSRF-9, LSRF-5, LSRF-6, PROC-27; covers RFC5340-DDF-1, DDF-2, DDF-4, DDF-5, DDF-6, DDF-18, DDF-19, LSRF-1, LSRF-2, PROC-48, RFC2328-RDD-11, RDD-12, RDD-30, SDD-8, SDD-12, SDD-14, SDD-16, NBST-41, NBST-52, RFC5340-LSRF-3, LSRF-10, PROC-14, RFC2328-RDD-34, RFC5340-PROC-26, RFC2328-RLSR-3, RFC5340-DDF-3, LSRF-4, RFC2328-NBST-39 |
| [The LSA header](checks/lsa.md#the-lsa-header) | `checks/lsa.md` | RFC5340-LSA-7, LSAH-5, LSAH-8, LSAH-10, LSAH-13, LSAH-14, LSAH-24, LSAH-25, LSAH-31, LSAH-32, LSA-3, ORIG-1; covers RFC5340-LSA-2, LSAH-1, LSAH-2, LSAH-4, LSAH-6, LSAH-7, LSAH-9, LSAH-23, LSA-1, LSA-4, LSA-8, LSA-13, PFX-1, PFX-2, PFX-3, PFX-4, RLSA-1, NLSA-1, LINK-1, IAP-1, RFC2328-LSA-50, LSA-51, LSA-52, LSA-7, RFC5340-SELF-1, STRUCT-1, STRUCT-4, ORIG-3, RFC2328-LSA-8 |
| [The LS checksum](checks/lsa.md#the-ls-checksum) | `checks/lsa.md` | RFC5340-LSAH-12; covers RFC2328-LSA-57, LSA-58, LSA-59 |
| [The Router-LSA](checks/lsa.md#the-router-lsa) | `checks/lsa.md` | RFC5340-RLSA-7, RLSA-11, RLSA-13, RLSA-14, RLSA-18, RLSAF-9, RLSAF-15, RLSAF-17, RLSAF-19, RLSAF-22, RLSAF-23, RLSAF-24, RLSAF-26, STRUCT-27, RLSA-9, ORIG-12, ORIG-16; covers RFC5340-RLSA-2, RLSA-4, RLSA-5, RLSA-10, RLSAF-1, RLSAF-2, RLSAF-3, RLSAF-11, RLSAF-12, RLSAF-16, RLSAF-25, RLSAF-27, STRUCT-21, LSA-5, RLSAF-20, RLSA-6, ORIG-13, ORIG-18, ORIG-17, STRUCT-26, RLSA-3, RLSAF-13 |
| [The Network-LSA](checks/lsa.md#the-network-lsa) | `checks/lsa.md` | RFC5340-NLSA-4, NLSA-6, NLSA-7, NLSA-9, NLSAF-7, NLSAF-8, NLSAF-9, STRUCT-11, LSA-11; covers RFC5340-NLSA-1, NLSA-2, NLSA-3, NLSA-5, NLSAF-1, NLSAF-2, NLSAF-3, NLSAF-4, NLSAF-5, NLSAF-6, NLSAF-10, LSAH-9, LINK-8, RFC2328-NLSA-3, NLSA-4, RFC5340-ORIG-11, ORIG-6, ORIG-7 |
| [The Link-LSA](checks/lsa.md#the-link-lsa) | `checks/lsa.md` | RFC5340-LINK-2, LINK-3, LINK-5, LINK-6, LINK-7, LINK-9, LINK-10, LINKF-8, LINKF-11, LINKF-12, LINKF-14, LSA-12, PFX-10, PFX-11, PFX-13, PFX-14; covers RFC5340-LINK-1, LINK-11, LINK-12, LINKF-1, LINKF-2, LINKF-4, LINKF-5, LINKF-6, LINKF-7, LINKF-9, LINKF-10, LINKF-13, STRUCT-20, PFX-9, PFX-12, PFX-16, LSA-6, PFX-20 |
| [The Intra-Area-Prefix-LSA](checks/lsa.md#the-intra-area-prefix-lsa) | `checks/lsa.md` | RFC5340-IAP-8, IAP-10, IAP-11, IAP-16, IAP-19, IAP-20, IAP-25, IAPF-6, IAPF-7, IAPF-11, IAP-22, IAP-13; covers RFC5340-IAP-1, IAP-2, IAP-3, IAP-4, IAP-6, IAP-7, IAP-9, IAP-14, IAP-17, IAP-28, IAP-33, IAPF-1, IAPF-2, IAPF-3, IAPF-5, IAPF-10, IAPF-12, LSA-9, LSA-10, NLSA-8, ORIG-10, IAP-31, IAPF-4, PFX-5, IAPF-8, IAPF-9, IAP-5 |
| [The flooding scope](checks/flooding.md#the-flooding-scope) | `checks/flooding.md` | RFC5340-LSAH-19, LSAH-20, FLOOD-16, FLOOD-17, LINKF-3, LINK-13, FLOOD-9; covers RFC5340-LSAH-18, FLOOD-10, FLOOD-13, FLOOD-1, STRUCT-5, STRUCT-17, LSA-16, LSA-17, RLSA-2, NLSA-2, IAP-2, FLOOD-25, FLOOD-26, RFC2328-FLOOD-53, RFC5340-ORIG-2, PFX-7, RLSAF-4, FLOOD-3 |
| [Flooding and acknowledgment](checks/flooding.md#flooding-and-acknowledgment) | `checks/flooding.md` | RFC5340-FLOOD-5, LSAKF-7, LSUF-4, FLOOD-28; covers RFC5340-FLOOD-27, FLOOD-32, FLOOD-33, RFC2328-LSACK-1, RFC5340-ENC-13, FLOOD-2, LSUF-1, LSUF-2, LSUF-7, LSUF-8, LSUF-9, LSAKF-1, LSAKF-2, LSAKF-3, LSAKF-4, LSAKF-8, LSAKF-9, ENC-11, ENC-14, RFC2328-FLOOD-66, LSACK-4, LSACK-18, FLOOD-63, RFC5340-LSUF-5, LSAKF-5, FLOOD-4, FLOOD-8, RFC2328-SEND-19, SEND-20, RFC2328-FLOOD-72, FLOOD-73, RFC5340-LSUF-3, LSAKF-6, RFC2328-FLOOD-2, RFC2328-FLOOD-50 |
| [The routes of the area](checks/flooding.md#the-routes-of-the-area) | `checks/flooding.md` | RFC5340-SPF-2, SPF-21, SPF-23, SPF-27, SPF-31, SPF-30, SPF-4, SPF-13; covers RFC5340-SPF-1, SPF-5, SPF-7, SPF-8, SPF-9, SPF-10, SPF-11, SPF-12, SPF-16, SPF-18, SPF-20, SPF-26, SPF-29, RT-1, RT-3, RT-4, RT-7, RT-9, RT-10, RT-11, RFC2328-SPF-27, SPF-30, SPF-56, SPF-57, RFC5340-SPF-3, PFX-8, RLSAF-28, RT-8, SPF-17, SPF-28, RFC2328-NBST-51 |
| [The point-to-point network](checks/flooding.md#the-point-to-point-network) | `checks/flooding.md` | RFC5340-RLSA-12, RLSAF-18; covers RFC5340-RLSA-7, RLSA-11, RLSAF-23, RLSAF-24, RLSAF-26, RFC2328-SEND-16, ADJW-1 |

## Statements this pass wrote no check for

The statements of RFC 5340 below are in no check of this pass. Each group says what a check would need.

**A malformed, mismatched or unexpected packet**, level 3: a crafted or changed packet — a wrong IPv6 destination or Next Header, a wrong version, checksum, Area ID or Instance ID, a packet of another instance, a Hello packet with other intervals, a reserved field that is not 0, a Database Description packet of a restarted router; an LSA of an unknown LS type with the U-bit 0 or 1, an LSA with the reserved flooding scope, an older or newer instance of an LSA, and an LSA of a router that is not reachable — RFC5340-PROC-29 to PROC-43, PROC-45, PROC-47, PROC-49, PKT-15, PKT-17, HELLOF-4, OPT-4, STRUCT-6, STRUCT-16, LSA-14, LSAH-3, LSAH-11, LSAH-15 to LSAH-17, LSAH-22, DDF-17, FLOOD-7, FLOOD-11, FLOOD-12, FLOOD-18 to FLOOD-24, FUT-1, FUT-2.

**A timer**, level 4: the retransmission of LSAs after RxmtInterval, in unicast Link State Update packets — RFC5340-LSUF-6.

**An interface, a prefix or a neighbor that comes or goes**, level 3: an interface whose state or Interface ID changes, a prefix that is added to a link or deleted from it, a neighbor whose Interface ID changes, a second router that appears on a link with one router, and an interface that goes down, which the Router-LSA then no longer describes — RFC5340-ORIG-4, ORIG-5, ORIG-8, ORIG-9, RLSA-8, IAP-21, IAP-32.

**NBMA and Point-to-MultiPoint networks**, a mockup with an NBMA network or a Point-to-MultiPoint network: the Hello packets on an NBMA network, a separate link description for each neighbor of a Point-to-MultiPoint interface, and the global addresses of such an interface as /128 prefixes — RFC5340-PROC-24, RLSA-17, IAP-24.

**Prefixes with options, host routes, and several Router-LSAs of one router**, a mockup with prefixes that have the NU-bit or the LA-bit, duplicate prefixes on one link, hosts attached to a router, a router that takes no part in IPv6 routing, and a router that originates several Router-LSAs for one area — RFC5340-IAP-12, IAP-15, IAP-23, IAP-26, SPF-22, PFX-17 to PFX-19, RLSAF-5 to RLSAF-8, SPF-14, OPT-5.

**Virtual links, several areas, NSSA areas and external routes**, level 5 by the standards map: a second area with an area border router, a virtual link through a transit area, a stub or NSSA area, and an AS boundary router: the LSAs with AS scope, the Inter-Area-Prefix-LSAs, Inter-Area-Router-LSAs, AS-External-LSAs and NSSA-LSAs, the bits V, E, B and Nt, and the routes from them — RFC5340-STRUCT-2, STRUCT-3, STRUCT-7, STRUCT-12, STRUCT-19, PROC-21, RT-2, RT-5, RT-6, LSA-15, ORIG-14, ORIG-15, RLSA-15, RLSA-16, LINK-4, IAP-27, FUT-3, FLOOD-6, FLOOD-14, FLOOD-15, FLOOD-29 to FLOOD-31, SPF-19, PKT-8, DDF-12, OPT-8, PFX-6, PFX-15, PFX-21, PFX-22, LSAH-21, LSAH-26 to LSAH-30, RLSAF-10, RLSAF-14, RLSAF-21, ENC-5.

**IP security**, level 5: the IP Authentication Header and the Encapsulating Security Payload of RFC 4552, on which OSPFv3 relies — RFC5340-STRUCT-22.

**The size of OSPF packets**, a database whose description is larger than the MTU, so that the router splits its packets and IPv6 fragments them — RFC5340-ENC-2 to ENC-4.

**Rules for the implementer, and options that the mockup does not configure**, no observation can fail: the reason for a non-zero Instance ID, the lookup of an LSA, the use of the bits V6 and R inside the calculation, an alternative algorithm that must give the same tree, the spread of prefixes over several LSAs, the suppression of Link-LSAs and the DSCP of OSPFv3 packets when the network manager configures them — RFC5340-STRUCT-15, LSA-18, ORIG-19, SPF-6, SPF-15, SPF-24, SPF-25, LINK-14, ENC-16, IAP-18, IAP-29, IAP-30, PROC-28.
