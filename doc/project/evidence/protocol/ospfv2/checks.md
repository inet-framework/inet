# OSPFv2 — English check procedures

> **Kind:** procedure · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [rfc2328/catalog.md](../../standard/rfc2328/catalog.md), [features.md](features.md)

Step 5 artifact of the standards test workflow. The procedures come from the specification only. They name no simulation model and no code. This file holds the common mockup, the rules every check obeys, the index, and the statements that no check of this pass reaches. The checks themselves live in one file per feature group under [`checks/`](checks); the section names are the anchors that the coverage ledger links to.

## Common mockup

**The routers and the links.** Five routers, R1 to R5, and two hosts, H1 and H2, in one area, the backbone 0.0.0.0. L1 is a broadcast network with four routers and a host; L2 is a point-to-point network; L3 is a broadcast network with one router and a host, a stub network. Every link has an MTU of 1500 octets. The hosts run no OSPF.

| Link | Type | Prefix | Addresses |
| --- | --- | --- | --- |
| L1 | broadcast | 10.0.1.0/24 | R1 10.0.1.1, R2 10.0.1.2, R3 10.0.1.3, R5 10.0.1.4, H1 10.0.1.5 |
| L2 | point-to-point | 10.0.2.0/30 | R3 10.0.2.1, R4 10.0.2.2 |
| L3 | broadcast | 10.0.3.0/24 | R4 10.0.3.1, H2 10.0.3.2 |

```
   H1     R1     R2     R5
   |      |      |      |
   +------+--L1--+------+------+
                               |
                               R3 ---L2--- R4 ---L3--- H2
```

**The configuration of the routers.** Each router has as its Router ID its highest interface address: R1 10.0.1.1, R2 10.0.1.2, R3 10.0.2.1, R4 10.0.3.1, R5 10.0.1.4. The Router Priority on L1 is 1 for R1, 2 for R2, 1 for R3 and 0 for R5; on L3 it is 1 for R4. The interface output cost is 1 on L1 and L3 and 2 on L2. On every interface, HelloInterval is 10 seconds, RouterDeadInterval 40 seconds, RxmtInterval 5 seconds and InfTransDelay 1 second, and the authentication type is Null (AuType 0). Every router starts OSPF at 0 seconds, unless a check says otherwise.

**The hosts.** H1 sends its datagrams to destinations outside L1 through R1, and H2 sends its datagrams through R4. A host sends a datagram only where a check says so.

**What the configuration gives.** The interfaces to L1 leave the state Waiting after RouterDeadInterval, at 40 seconds. The election of §9.4 then gives R2 as Designated Router of L1 and R3 as Backup Designated Router: R2 has the highest Router Priority, and R3 has a higher Router ID than R1, with the same priority. R5, with the Router Priority 0, is never eligible, and R1 and R5 are the two routers that are neither. R4 is alone on L3, so it is the Designated Router of L3, with no Backup Designated Router.

## Rules every check obeys

- **An observation names the link and the sender.** "On L1, from R1" means the IP datagrams that R1 sends onto L1, as they leave R1. The IPv4 header, the OSPF packet header, the body of each packet type and each LSA are read from the octets, in the order of transmission, by the formats of RFC 2328 Appendix A.
- **An OSPF packet is an IP datagram with the protocol number 89.** An observation of OSPF packets is about those datagrams only.
- **A delivery to a host is seen in what the host receives.** A route of a router shows in the link onto which the router forwards a datagram, and in the router or host that receives it there.
- **One observation confirms the stimulus.** Each procedure has an observation that shows the situation the rule needs — the packet on the link, the election, the late start of a router — before the observation that checks the rule. A configuration that voids the stimulus then fails the check instead of passing it.
- **The fields of a packet come last** in a check that also observes a sequence, so that a wrong field does not keep the sequence from a verdict; a check never puts two rules into one observation when one could hide the other.
- **A rule for "every packet" holds for the whole observation**, until 90 seconds unless a check says otherwise.

## Index

| Check | File | Statements |
| --- | --- | --- |
| [The packet header](checks/packets.md#the-packet-header) | `checks/packets.md` | RFC2328-SEND-5, SEND-7, SEND-8, SEND-9, SEND-10, PKT-2, PKT-3, PKT-4, PKT-5, PKT-6, PKT-8, PKT-9, PKT-11, IFACE-4; covers RFC2328-SEND-4, SEND-6, PKT-1, PKT-12, IFACE-14, AREA-6, AREA-7, STRUCT-1 |
| [The encapsulation](checks/packets.md#the-encapsulation) | `checks/packets.md` | RFC2328-ENC-7, ENC-15, ENC-16, ENC-17, SEND-16, SEND-17, SEND-18, ENC-10, SEND-23; covers RFC2328-ENC-1, ENC-8, ENC-12, IFACE-10, SEND-3, SEND-2, NBR-12, ENC-6 |
| [Hello packets on a broadcast network](checks/hello.md#hello-packets-on-a-broadcast-network) | `checks/hello.md` | RFC2328-HELLO-2, HELLO-3, HELLO-5, HELLO-11, HELLOF-6, HELLOF-8, HELLOF-9, HELLOF-11, HELLOF-16, IFACE-22, HELLO-8, HELLO-10, OPT-2; covers RFC2328-HELLO-1, HELLOF-1, HELLOF-3, HELLOF-7, IFACE-15, IFACE-16, ADJ-1, ADJ-2, ADJ-4, ADJ-35, NBST-9, NBST-36, RHELLO-9, RHELLO-14, OPT-1, OPT-5, NBST-1, NBST-5, NBST-8, NBST-18, NBST-20, NBST-37, RHELLO-7, RHELLO-10, RHELLO-11, NBR-1, NBR-3, NBR-10, NBR-11, NBR-14, IFACE-1, IFACE-3, IFACE-23, IFACE-26, HELLOF-2, HELLOF-5, HELLO-7, OPT-4, IFACE-6, IFACE-8, IFACE-12, OPT-6, OPT-7, OPT-8, OPT-9, RHELLO-15, RHELLO-12, IFACE-5 |
| [Hello packets on a point-to-point network](checks/hello.md#hello-packets-on-a-point-to-point-network) | `checks/hello.md` | RFC2328-HELLOF-13, HELLOF-15, IFST-12; covers RFC2328-HELLO-5, SEND-16, HELLO-1, IFST-11, RHELLO-13, RHELLO-8, IFACE-2 |
| [The election of the Designated Router](checks/hello.md#the-election-of-the-designated-router) | `checks/hello.md` | RFC2328-IFST-10, DR-3, DR-7, DR-9, DR-15, IFACE-21, HELLOF-12, HELLOF-14, HELLO-12, IFST-45; covers RFC2328-DR-1, DR-2, DR-5, DR-6, DR-8, IFACE-20, IFACE-30, IFACE-34, IFST-42, IFST-22, ADJ-30, ADJ-44, ADJ-48, HELLOF-10, HELLOF-13, HELLOF-15, IFACE-28, IFACE-31, IFST-1, IFST-9, IFST-13, IFST-15, IFST-20, IFST-27, IFST-28, IFST-41, IFST-46, DR-4, DR-10, DR-14, IFACE-19, IFACE-25, IFACE-27, NBR-17, NBR-18, RHELLO-17, RHELLO-18, RHELLO-19, RHELLO-20, RHELLO-21, ADJ-3, ADJ-5, ADJ-36, ADJ-37, ADJ-39, IFST-39, IFACE-9, IFST-30, NBST-31, DR-11 |
| [A router alone on its network](checks/hello.md#a-router-alone-on-its-network) | `checks/hello.md` | RFC2328-DR-16; covers RFC2328-HELLOF-13, HELLOF-15, IFST-45 |
| [Adjacencies on a broadcast network](checks/adjacency.md#adjacencies-on-a-broadcast-network) | `checks/adjacency.md` | RFC2328-ADJW-2, ADJW-4, ADJ-53, IFST-14, IFST-16, IFST-18, NBST-38, ADJW-6; covers RFC2328-ADJ-34, ADJ-45, IFACE-32, ADJW-3, NBST-55, NBST-10, NBST-56, NBST-57, NBST-11, NBST-2, ADJ-50, ADJ-13, ADJ-11, NBST-3, NBST-15, ADJ-29, NBST-25 |
| [The adjacency on a point-to-point network](checks/adjacency.md#the-adjacency-on-a-point-to-point-network) | `checks/adjacency.md` | RFC2328-ADJW-1, ADJ-52, IFST-11; covers RFC2328-NBST-39, ADJ-12, ADJ-14, IFST-40, ADJW-5 |
| [The negotiation of the master and the slave](checks/adjacency.md#the-negotiation-of-the-master-and-the-slave) | `checks/adjacency.md` | RFC2328-NBST-41, SDD-8, DDF-10, DDF-12, RDD-11, RDD-12, NBST-42, NBST-44; covers RFC2328-NBST-39, NBR-7, ADJ-17, DDF-4, RDD-13, DDF-9, NBR-8, NBR-9, NBST-21, DDF-1, DDF-2, RDD-9, NBST-40, RDD-1, RDD-6, RDD-7, NBR-5, NBR-6 |
| [The exchange of the database descriptions](checks/adjacency.md#the-exchange-of-the-database-descriptions) | `checks/adjacency.md` | RFC2328-SDD-10, SDD-12, SDD-14, SDD-16, RDD-30, ADJ-19, DDF-11, DDF-16, SDD-1, DDF-6, SDD-11, NBST-49, RDD-34, SDD-6, SDD-7; covers RFC2328-ADJ-15, ADJ-18, ADJ-20, ADJ-23, ADJ-24, RDD-33, DDF-5, DDF-13, DDF-15, SDD-3, NBST-12, NBST-45, RDD-31, RDD-35, NBST-22, SDD-13, SDD-17, RDD-36, NBR-15, NBR-20, DDF-8, LSAH-2, LSAH-8, LSAH-9, ADJ-16, LSDB-5, RDD-19, RDD-20, RDD-21, RDD-22, RDD-32, SDD-4, NBST-13, NBST-50, DDF-3 |
| [The request of LSAs](checks/adjacency.md#the-request-of-lsas) | `checks/adjacency.md` | RFC2328-ADJ-25, NBST-52, SLSR-1, LSRF-5, NBST-53, RLSR-3; covers RFC2328-SLSR-2, LSRF-1, LSRF-6, LSUF-1, NBST-16, NBST-51, NBST-54, ADJ-27, RDD-29, NBST-24, NBR-21, SLSR-5, LSRF-3, SLSR-4, RLSR-1, LSRF-2, LSRF-4, LSUF-3, NBST-14 |
| [The LSA header](checks/lsa.md#the-lsa-header) | `checks/lsa.md` | RFC2328-LSA-7, LSA-32, LSA-33, LSA-42, LSA-43, LSA-50, LSA-51, LSA-52, LSAH-12, LSAH-16, LSAH-19, LSA-8, LSA-20, ORIG-15; covers RFC2328-LSA-2, LSA-27, LSA-28, LSAH-7, LSAH-10, LSAH-11, LSAH-13, LSAH-15, LSAH-17, LSA-3, LSA-24, LSA-47, LSA-49, ORIG-7, IFACE-17, ORIG-1, ORIG-12, LSAH-1, LSA-1, LSA-4, LSA-31, LSA-44, LSAH-5, ORIG-5, ORIG-6, ORIG-8, LSDB-1, LSDB-2, LSDB-3, LSDB-6, LSDB-9, LSDB-12, LSUF-6, LSUF-7, AREA-1, AREA-2, AREA-3, AREA-4, AREA-13, AREA-14, STRUCT-4, LSDB-4, FLOOD-69, LSA-5, LSAH-4, LSA-6 |
| [The LS checksum](checks/lsa.md#the-ls-checksum) | `checks/lsa.md` | RFC2328-LSA-57, LSA-58, LSA-59, LSAH-18; covers RFC2328-LSA-56, LSA-61, ORIG-7 |
| [The Router-LSA of a router on a point-to-point network](checks/lsa.md#the-router-lsa-of-a-router-on-a-point-to-point-network) | `checks/lsa.md` | RFC2328-RLSA-12, RLSA-17, RLSA-31, RLSA-37, RLSA-38, RLSAF-6, RLSAF-23, RLSA-14, RLSA-18, RLSA-42, RLSA-32, RLSA-33, RLSA-35, RLSA-36, RLSA-21, RLSAF-3, RLSAF-11; covers RFC2328-RLSA-1, RLSA-2, RLSA-11, RLSA-16, RLSA-20, RLSA-30, RLSAF-1, RLSAF-4, RLSAF-10, RLSAF-12, RLSAF-13, RLSAF-15, RLSAF-17, RLSAF-19, RLSAF-21, RLSAF-24, ADJ-28, NBST-17, ORIG-20, RLSA-10, RLSA-22, RLSA-3, RLSA-24, RLSA-28, RLSAF-2, RLSAF-5, RLSAF-14, RLSAF-16, RLSAF-18, RLSAF-22, IFACE-35, NBST-4, RLSA-4, RLSA-5, RLSA-23 |
| [The Router-LSA of a router on a broadcast network](checks/lsa.md#the-router-lsa-of-a-router-on-a-broadcast-network) | `checks/lsa.md` | RFC2328-RLSA-13, RLSA-39, RLSA-40, RLSA-41; covers RFC2328-RLSA-27, RLSAF-19, ORIG-16, RLSAF-17, IFST-37, ORIG-17 |
| [The Network-LSA](checks/lsa.md#the-network-lsa) | `checks/lsa.md` | RFC2328-NLSA-3, NLSA-4, NLSA-6, NLSA-7, NLSA-8, NLSAF-7, NLSAF-8, LSAH-14, IFST-19; covers RFC2328-NLSA-1, NLSA-2, NLSAF-1, NLSAF-3, NLSAF-4, NLSAF-5, NLSAF-9, NLSAF-10, NLSAF-11, ADJ-31, ADJ-32, IFACE-29, ORIG-2, LSAH-3, NLSAF-6, NLSA-5, NLSA-9, NLSAF-2, ADJ-47, ADJ-33, NBST-32, ORIG-18, ORIG-21 |
| [Flooding of an LSA that the Backup Designated Router receives](checks/flooding.md#flooding-of-an-lsa-that-the-backup-designated-router-receives) | `checks/flooding.md` | RFC2328-FLOOD-72, FLOOD-66, FLOOD-63, FLOOD-53, ADJ-40, SEND-19, FLOOD-50; covers RFC2328-FLOOD-68, FLOOD-12, FLOOD-69, FLOOD-6, FLOOD-55, FLOOD-48, FLOOD-49, FLOOD-14, FLOOD-17, FLOOD-58, FLOOD-64, FLOOD-71, LSUF-2, LSUF-4, SEND-2, FLOOD-57, FLOOD-65, FLOOD-4, FLOOD-16, FLOOD-18, FLOOD-59, FLOOD-51, ENC-11, ENC-14, IFACE-17, FLOOD-1 |
| [Flooding of an LSA of a router that is not the Designated Router](checks/flooding.md#flooding-of-an-lsa-of-a-router-that-is-not-the-designated-router) | `checks/flooding.md` | RFC2328-FLOOD-73, ORIG-21, FLOOD-67, SEND-20, FLOOD-68; covers RFC2328-FLOOD-53, FLOOD-58, ORIG-1, NLSA-6, ORIG-20, IFST-17, ADJ-49, FLOOD-50, FLOOD-15 |
| [The acknowledgment of LSAs](checks/flooding.md#the-acknowledgment-of-lsas) | `checks/flooding.md` | RFC2328-LSACK-1, LSACK-16, LSACK-4, LSACK-12, LSACK-18, LSAKF-6, RACK-3, RXMT-2; covers RFC2328-LSACK-2, LSACK-5, LSACK-17, LSAKF-1, LSAKF-3, LSAKF-5, FLOOD-3, FLOOD-20, RXMT-1, LSAKF-2, LSAKF-4, LSACK-10, NBR-19, LSACK-3, FLOOD-2 |
| [The routes of the area](checks/flooding.md#the-routes-of-the-area) | `checks/flooding.md` | RFC2328-SPF-4, SPF-38, SPF-43, SPF-44, SPF-47, SPF-56, SPF-57, SPF-61, SPF-59; covers RFC2328-SPF-13, SPF-17, SPF-27, SPF-30, SPF-52, LSAH-6, AREA-16, SPF-25, SPF-62, SPF-21, SPF-23, SPF-48, SPF-3, SPF-14, SPF-15, SPF-16, SPF-18, SPF-19, SPF-26, SPF-31, SPF-32, SPF-41, SPF-42, SPF-49, SPF-53, SPF-55, LSDB-10, STRUCT-13, SPF-51, SPF-1 |

## Statements this pass wrote no check for

The statements below are in no check of this pass. Each group says what a check would need.

**A malformed, mismatched or unexpected packet**, level 3: a crafted or changed packet — a wrong IP destination, protocol, version, Area ID or source network; a Hello packet with another network mask, HelloInterval, RouterDeadInterval or E-bit; a Database Description packet out of sequence, duplicated or with changed options; a request for an LSA that the router does not have; an LSA with a wrong checksum, an unknown type, an older or newer instance, or a self-originated instance that the router does not expect; a duplicate LSA and a questionable acknowledgment — RFC2328-RECV-1 to RECV-13, RECV-19, RECV-25 to RECV-29, RHELLO-1 to RHELLO-6, RHELLO-16, HELLO-4, HELLO-9, HELLOF-4, NBR-16, RDD-2 to RDD-5, RDD-8, RDD-10, RDD-14 to RDD-18, RDD-23 to RDD-28, RLSR-2, RLSR-4, RLSR-5, NBST-23, NBST-26, NBST-59 to NBST-61, SDD-5, SDD-18, OPT-3, FLOOD-5, FLOOD-7 to FLOOD-11, FLOOD-21 to FLOOD-38, FLOOD-56, FLOOD-60 to FLOOD-62, SELF-1 to SELF-7, LSA-14 to LSA-19, LSA-48, LSA-60, LSA-62, LSA-63, LSACK-7 to LSACK-9, LSACK-11, LSACK-13 to LSACK-15, RACK-1, RACK-2, RACK-4, ENC-9, ENC-13.

**A timer**, level 4: the period of the Hello packets, the Inactivity Timer and RouterDeadInterval, the retransmission of Database Description, Link State Request and Link State Update packets after RxmtInterval, the delayed acknowledgment, MinLSInterval and MinLSArrival, LSRefreshTime, and the aging of the database to MaxAge; each needs a tolerance in time, and some a lost packet — RFC2328-HELLO-13, IFACE-18, NBR-4, NBST-29, NBST-43, NBST-64, SDD-9, SDD-15, SDD-19, SDD-20, SLSR-3, ADJ-21, ADJ-22, ADJ-26, LSA-9 to LSA-13, LSA-53 to LSA-55, ORIG-10, ORIG-11, ORIG-13, ORIG-14, RXMT-3 to RXMT-10, LSACK-6, FLOOD-13, FLOOD-19, FLOOD-70, SEND-21, SEND-22, LSUF-5, SPF-2, IFACE-37, NBST-48.

**A router, an interface or a neighbor that goes down, or a new Router ID**, level 3: an interface that fails, loops back or comes back, a neighbor that stops or restarts, a Designated Router that fails so that the Backup Designated Router takes over, a router that stops being Designated Router and flushes its Network-LSA, a changed Router ID, and the new routes after such a change — RFC2328-STRUCT-2, STRUCT-3, IFST-2 to IFST-8, IFST-29, IFST-31 to IFST-36, IFST-38, IFST-47 to IFST-51, NBST-27, NBST-28, NBST-30, NBST-58, NBST-62, NBST-63, NBST-65 to NBST-67, ADJ-41 to ADJ-43, ADJ-46, IFACE-33, NLSA-10 to NLSA-14, ORIG-9, ORIG-19, RLSA-25, RLSA-26, LSDB-13, LSDB-14, FLOOD-39 to FLOOD-44, DDF-14.

**A router that joins after the election**, a normal exchange that this pass did not build: a router with a Router Priority above 0 that comes up on L1 after the election, sees the Backup Designated Router in the state Waiting, and accepts the Designated Router whatever its own priority — RFC2328-IFST-23 to IFST-26, IFST-44, ADJ-38.

**NBMA, Point-to-MultiPoint and unnumbered point-to-point networks**, a mockup with an NBMA network, a Point-to-MultiPoint network or an unnumbered point-to-point network: the Hello packets as unicasts to configured or found neighbors and at PollInterval, the election on an NBMA network, the Router-LSA links of such interfaces, and the next hops over them — RFC2328-ADJ-6 to ADJ-10, HELLO-6, HELLO-15 to HELLO-26, IFACE-11, IFACE-13, IFACE-24, IFST-43, DR-12, DR-13, NBST-6, NBST-7, NBST-19, NBST-34, NBST-35, RHELLO-22, RLSA-19, RLSA-34, RLSA-45 to RLSA-47, RLSAF-20, SEND-24, SPF-58, LSACK-19, FLOOD-74, NBR-13.

**Paths of equal cost, parallel links and host routes**, a mockup with two paths of equal cost to one destination, so that a router keeps several next hops and chooses network vertices first; two routers with two networks in common, with an adjacency on each; and a router with configured host routes, which its Router-LSA lists as host links — RFC2328-SPF-28, SPF-29, SPF-33, SPF-45, SPF-46, SPF-54, RLSA-29, ADJ-51.

**Virtual links, several areas and external routes**, level 5 by the standards map: a second area with an area border router, a virtual link through a transit area, a stub area, and an AS boundary router with external routes; the Summary-LSAs and AS-external-LSAs, the bits V, E and B, and the inter-area and external routes — RFC2328-STRUCT-5 to STRUCT-12, AREA-5, AREA-8 to AREA-12, AREA-15, AREA-17 to AREA-23, RECV-14 to RECV-18, PKT-7, SEND-26, IFST-21, HELLO-14, NBST-46, NBST-47, SDD-2, DDF-7, ENC-5, FLOOD-45 to FLOOD-47, FLOOD-52, FLOOD-54, ORIG-3, ORIG-4, ORIG-22 to ORIG-29, RLSA-6 to RLSA-9, RLSA-15, RLSA-43, RLSA-44, RLSAF-7 to RLSAF-9, SPF-5 to SPF-12, SPF-20, SPF-22, SPF-35 to SPF-37, SPF-60, LSA-21 to LSA-23, LSA-25, LSA-26, LSA-29, LSA-30, LSA-34 to LSA-41, LSA-45, LSA-46, LSDB-7.

**Authentication**, level 5 by the standards map: the authentication types of Appendix D, with a key on each interface, and the receiver that discards a packet that fails — RFC2328-SEND-11 to SEND-15, RECV-20 to RECV-24, IFACE-38 to IFACE-44, PKT-10.

**TOS metrics**, level 5: the TOS-specific metrics of a Router-LSA, which RFC 2328 keeps only for backward compatibility — RFC2328-RLSAF-25 to RLSAF-28.

**The precedence and the size of OSPF packets**, a router under load, so that its OSPF packets go before data traffic (level 4); and a database whose description is larger than the MTU, so that the router splits its packets and IP fragments them — RFC2328-ENC-2 to ENC-4, ENC-18, SEND-1.

**Rules for the implementer and the network manager**, no observation can fail: a configuration that the network manager must make the same on all routers, a cost that the manager must keep above 0, the identity of an LSA in the database, an alternative algorithm that must give the same tree, and the order of steps inside one calculation — RFC2328-IFACE-7, IFACE-36, NBR-2, LSDB-8, LSDB-11, SPF-24, SPF-34, SPF-39, SPF-40, SPF-50, SEND-25, NBST-33.
