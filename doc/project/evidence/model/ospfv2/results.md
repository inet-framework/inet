# OSPFv2 — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/ospfv2/checks.md), [features.md](../../protocol/ospfv2/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the OSPFv2 level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 13:12 +0100
- INET: branch `topic/standards-tests-ospfv2-ospfv3-level2`, commit `a2b1a6d5af`, tree clean
- Trees: src `23691e83dc`, tests/protocol `8e9520b46e`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/ospfv2$'`

25 tests: 14 PASS, 11 FAIL, 1 of them declared expected.

## Verdicts

One row per test. The check sections are in [`checks/`](../../protocol/ospfv2/checks); the statements are those of the `Checks:` line of each section. Inside a test, a rule for every packet is collected first and judged at the end, so the report of a failure names every observation that failed. Where an observation would judge the statements of several fields, it is divided, so that one wrong field does not hide the verdict of another. Two checks have two tests each: the precedence of the packets has a declared result of its own, and the new instance of an LSA is a rule with the keyword should.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc2328PacketHeader` | [The packet header](../../protocol/ospfv2/checks/packets.md#the-packet-header) | PASS | — |
| `Rfc2328Encapsulation` | [The encapsulation](../../protocol/ospfv2/checks/packets.md#the-encapsulation) | FAIL at observation 5 | defect, [gap 3](#gap-3-defect--a-retransmission-on-a-point-to-point-network-goes-to-the-address-of-the-neighbor) |
| `Rfc2328Precedence` | [The encapsulation](../../protocol/ospfv2/checks/packets.md#the-encapsulation) | FAIL at observation 9, declared expected | unimplemented feature, [gap 8](#gap-8-unimplemented-feature--no-ip-precedence-for-ospf-packets) |
| `Rfc2328HelloBroadcast` | [Hello packets on a broadcast network](../../protocol/ospfv2/checks/hello.md#hello-packets-on-a-broadcast-network) | FAIL at observation 5 | defect, [gap 1](#gap-1-defect--the-neighbor-list-of-a-hello-packet-holds-ip-addresses) |
| `Rfc2328HelloPointToPoint` | [Hello packets on a point-to-point network](../../protocol/ospfv2/checks/hello.md#hello-packets-on-a-point-to-point-network) | FAIL at observation 5 | defect, [gap 1](#gap-1-defect--the-neighbor-list-of-a-hello-packet-holds-ip-addresses) |
| `Rfc2328Election` | [The election of the Designated Router](../../protocol/ospfv2/checks/hello.md#the-election-of-the-designated-router) | PASS | — |
| `Rfc2328AloneOnNetwork` | [A router alone on its network](../../protocol/ospfv2/checks/hello.md#a-router-alone-on-its-network) | PASS | — |
| `Rfc2328AdjacencyBroadcast` | [Adjacencies on a broadcast network](../../protocol/ospfv2/checks/adjacency.md#adjacencies-on-a-broadcast-network) | FAIL at observations 2, 4 | defect, [gap 2](#gap-2-defect--routers-that-are-neither-designated-router-nor-backup-designated-router-become-adjacent) |
| `Rfc2328AdjacencyPointToPoint` | [The adjacency on a point-to-point network](../../protocol/ospfv2/checks/adjacency.md#the-adjacency-on-a-point-to-point-network) | PASS | — |
| `Rfc2328MasterSlave` | [The negotiation of the master and the slave](../../protocol/ospfv2/checks/adjacency.md#the-negotiation-of-the-master-and-the-slave) | PASS | — |
| `Rfc2328DatabaseDescription` | [The exchange of the database descriptions](../../protocol/ospfv2/checks/adjacency.md#the-exchange-of-the-database-descriptions) | PASS | — |
| `Rfc2328LinkStateRequest` | [The request of LSAs](../../protocol/ospfv2/checks/adjacency.md#the-request-of-lsas) | PASS | — |
| `Rfc2328LsaHeader` | [The LSA header](../../protocol/ospfv2/checks/lsa.md#the-lsa-header) | PASS | — |
| `Rfc2328LsaContentChange` | [The LSA header](../../protocol/ospfv2/checks/lsa.md#the-lsa-header) | FAIL at observation 8 | defect, [gap 6](#gap-6-defect--a-new-instance-of-an-lsa-with-the-same-contents) |
| `Rfc2328LsChecksum` | [The LS checksum](../../protocol/ospfv2/checks/lsa.md#the-ls-checksum) | FAIL at observation 2 | defect, [gap 5](#gap-5-defect--the-ls-checksum-is-the-internet-checksum) |
| `Rfc2328RouterLsaPointToPoint` | [The Router-LSA of a router on a point-to-point network](../../protocol/ospfv2/checks/lsa.md#the-router-lsa-of-a-router-on-a-point-to-point-network) | PASS | — |
| `Rfc2328RouterLsaBroadcast` | [The Router-LSA of a router on a broadcast network](../../protocol/ospfv2/checks/lsa.md#the-router-lsa-of-a-router-on-a-broadcast-network) | PASS | — |
| `Rfc2328NetworkLsa` | [The Network-LSA](../../protocol/ospfv2/checks/lsa.md#the-network-lsa) | PASS | — |
| `Rfc2328FloodingFromBackup` | [Flooding of an LSA that the Backup Designated Router receives](../../protocol/ospfv2/checks/flooding.md#flooding-of-an-lsa-that-the-backup-designated-router-receives) | PASS | — |
| `Rfc2328FloodingFromOther` | [Flooding of an LSA of a router that is not the Designated Router](../../protocol/ospfv2/checks/flooding.md#flooding-of-an-lsa-of-a-router-that-is-not-the-designated-router) | FAIL at observation 2 | defect, [gap 4](#gap-4-defect--a-router-floods-to-allspfrouters-while-it-knows-no-designated-router) |
| `Rfc2328JoinAfterElection` | [A router that joins after the election](../../protocol/ospfv2/checks/hello.md#a-router-that-joins-after-the-election) | FAIL at observations 2, 3 | defect, [gap 7](#gap-7-defect--a-router-that-joins-after-the-election-never-accepts-the-designated-router) |
| `Rfc2328Acknowledgment` | [The acknowledgment of LSAs](../../protocol/ospfv2/checks/flooding.md#the-acknowledgment-of-lsas) | PASS | — |
| `Rfc2328Routes` | [The routes of the area](../../protocol/ospfv2/checks/flooding.md#the-routes-of-the-area) | PASS | — |
| `Rfc2328NbmaHello` | [Hello packets on an NBMA network](../../protocol/ospfv2/checks/hello.md#hello-packets-on-an-nbma-network) | FAIL: the run stops | defect, [gap 9](#gap-9-defect--an-nbma-or-point-to-multipoint-network-stops-the-run) |
| `Rfc2328PointToMultiPointRouterLsa` | [The Router-LSA of a router on a Point-to-MultiPoint network](../../protocol/ospfv2/checks/lsa.md#the-router-lsa-of-a-router-on-a-point-to-multipoint-network) | FAIL: the run stops | defect, [gap 9](#gap-9-defect--an-nbma-or-point-to-multipoint-network-stops-the-run) |

## The class of every failure

Ten failures are of the class **defect** of [the guide](../../../guide/derive-tests-from-a-standard.md#the-class-of-a-failure-and-when-to-declare-it-expected): the model has code for the behavior and gets it wrong. The Hello packet has a Neighbor list, but with the addresses of the neighbors ([gap 1](#gap-1-defect--the-neighbor-list-of-a-hello-packet-holds-ip-addresses)). The model decides on each adjacency, but it becomes adjacent to routers that are neither Designated Router nor Backup Designated Router ([gap 2](#gap-2-defect--routers-that-are-neither-designated-router-nor-backup-designated-router-become-adjacent)). The retransmission of a Link State Update packet exists, but on a point-to-point network it goes to the address of the neighbor ([gap 3](#gap-3-defect--a-retransmission-on-a-point-to-point-network-goes-to-the-address-of-the-neighbor)). The flooding chooses a destination by the interface state, but a router that knows no Designated Router uses AllSPFRouters ([gap 4](#gap-4-defect--a-router-floods-to-allspfrouters-while-it-knows-no-designated-router)). The LSAs carry a computed LS checksum, but with the wrong algorithm ([gap 5](#gap-5-defect--the-ls-checksum-is-the-internet-checksum)). The model compares the contents of a new instance of an LSA with the old one, but floods it in each case ([gap 6](#gap-6-defect--a-new-instance-of-an-lsa-with-the-same-contents)). The model has the event NeighborChange and the election, but a router that joins after the election never accepts the Designated Router ([gap 7](#gap-7-defect--a-router-that-joins-after-the-election-never-accepts-the-designated-router)). And the model has NBMA and Point-to-MultiPoint interfaces, but the first flooding on them stops the run ([gap 9](#gap-9-defect--an-nbma-or-point-to-multipoint-network-stops-the-run)). None of these tests declares a result.

One failure is an **unimplemented feature**: the model has no code that sets the IP precedence of its OSPF packets ([gap 8](#gap-8-unimplemented-feature--no-ip-precedence-for-ospf-packets)). The test declares `%# expected-result: FAIL` and names the reason in its description.

No failure of this run is a test error or a misread of the specification. The first runs found some, and the pass corrected the checks and the tests before this run:

- RFC 2328 §10.7 lets a router answer a request in several Link State Update packets, and the first instance of an LSA has the sequence number 0x80000001 only when MinLSInterval holds. The two checks ask only for what the text gives, and the rule of the first instance moved to the timers of level 4.
- An observation that judged the statements of several fields reported only its first violation, so one wrong field hid the verdicts of the other fields. Such observations are divided: the TOS bits and the precedence, and the Neighbor list as Router IDs and as a list of the routers.
- The router that joins late misses the event NeighborChange of §9.2, when a neighbor reaches the state 2-Way. Its check names that event, and the adjacency check judges the adjacencies to the Designated Router and to the Backup Designated Router with the observation that sees them.
- The flooding check of a router that is not the Designated Router takes the election as its stimulus: a router that starts late forms no adjacency in this model ([gap 7](#gap-7-defect--a-router-that-joins-after-the-election-never-accepts-the-designated-router)).

## The model gaps

The code that each gap cites is that of this run, src `23691e83dc`. The paths are below `src/inet/routing/ospfv2/`.

### Gap 1 (defect) — the Neighbor list of a Hello packet holds IP addresses

- **Test**: `Rfc2328HelloBroadcast`, observation 5: the Neighbor list of R1 on L1 holds 10.0.1.2, 10.0.1.3 and 10.0.1.4, the addresses of the other routers on L1. RFC 2328 A.3.2 gives the Router IDs of the neighbors: 10.0.1.2, 10.0.2.1 and 10.0.1.4. Only the entry of R3 differs, because only R3 has a Router ID that is not its address on L1. Observation 6 held: the list names each other router once. `Rfc2328HelloPointToPoint`, observation 5: the Neighbor list of R3 on L2 holds 10.0.2.2, the address of R4, and not its Router ID 10.0.3.1.
- **Statements**: RFC2328-HELLOF-16.
- **The code**: `Ospfv2Interface::sendHelloPacket` adds `neighbor->getAddress()` of each neighbor in the state Init or higher to the list ([`Ospfv2Interface.cc:198-201`](../../../../../src/inet/routing/ospfv2/interface/Ospfv2Interface.cc)). The Designated Router and the Backup Designated Router fields above it hold interface addresses, which is right for those two fields.
- **Scope**: every Hello packet of a router that has a neighbor whose Router ID is not its interface address. A peer that looks for its own Router ID in the list does not find it, so it does not see bidirectional communication. Two INET routers work together, because the receiver compares the list with its interface address: `HelloHandler::processPacket` looks for `interfaceAddress` ([`HelloHandler.cc:262-267`](../../../../../src/inet/routing/ospfv2/messagehandler/HelloHandler.cc)).

### Gap 2 (defect) — routers that are neither Designated Router nor Backup Designated Router become adjacent

- **Test**: `Rfc2328AdjacencyBroadcast`, observation 2: R1 sends a Database Description packet to R5 at 0.097 s. Neither of the two is Designated Router or Backup Designated Router, so RFC 2328 §10.4 keeps the two in the state 2-Way. Observation 4: that packet goes out while the interfaces of L1 are in the state Waiting, before any election. Observation 3 held: R2 and R3 exchange Database Description packets with each of the other three routers.
- **Statements**: RFC2328-ADJW-4, ADJ-53, NBST-38, ADJW-6.
- **The code**: `Neighbor::needAdjacency` ([`Ospfv2Neighbor.cc:378-402`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc)) returns true when the neighbor names the same Designated Router as the router itself, or the same Backup Designated Router ([`Ospfv2Neighbor.cc:390-395`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc)). Two routers that agree on the election always do that: before the election both name 0.0.0.0, and after it both name R2. RFC 2328 §10.4 asks whether the router or the neighbor **is** the Designated Router or the Backup Designated Router.
- **Scope**: every broadcast network with more than one router that is neither Designated Router nor Backup Designated Router. Each pair of them exchanges its databases and floods to each other, which the Designated Router is to prevent. The routes stay right, because the databases are the same.

### Gap 3 (defect) — a retransmission on a point-to-point network goes to the address of the neighbor

- **Test**: `Rfc2328Encapsulation`, observation 5: R3 sends a Link State Update packet on L2 to 10.0.2.2, the address of R4. RFC 2328 §8.1 sends every OSPF packet on a physical point-to-point network to AllSPFRouters; §13.6 asks for the unicast of a retransmission only on multi-access networks. The observations 2, 3, 4, 6, 7 and 8 held.
- **Statements**: RFC2328-SEND-16.
- **The code**: `Neighbor::retransmitUpdatePacket` ([`Ospfv2Neighbor.cc:609-680`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc)) sends to `neighborIPAddress` for every network type ([`Ospfv2Neighbor.cc:679`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc)). The other senders of the same class choose AllSPFRouters on a point-to-point network ([`Ospfv2Neighbor.cc:240-244`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc), [`Ospfv2Neighbor.cc:255-259`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc), [`Ospfv2Neighbor.cc:370-374`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc)).
- **Scope**: each retransmission on a point-to-point network. The neighbor receives it, because its address is the destination; an unnumbered link has no such address.

### Gap 4 (defect) — a router floods to AllSPFRouters while it knows no Designated Router

- **Test**: `Rfc2328FloodingFromOther`, observation 2: R1 sends a Link State Update packet onto L1 to AllSPFRouters at 0.097 s, in the state Waiting, when it knows no Designated Router. RFC 2328 §13.3 sends it to AllSPFRouters only from the states DR and Backup, and to AllDRouters in the other states. The observations 3, 4 and 5 held: R2, the Designated Router, floods the LSA back onto L1, R3 floods it only onto L2, and R2 lists R1 in its Network-LSA.
- **Statements**: RFC2328-FLOOD-73, SEND-20.
- **The code**: `Ospfv2Interface::floodLsa` sends to AllSPFRouters when the state is DR or Backup, **or** when `designatedRouter` is `NULL_DESIGNATEDROUTERID` ([`Ospfv2Interface.cc:403-406`](../../../../../src/inet/routing/ospfv2/interface/Ospfv2Interface.cc)).
- **Scope**: the floodings of a broadcast network before its first election, and after a loss of its Designated Router. The packets reach every router of the network, also the routers that §13.3 does not address. The adjacencies of [gap 2](#gap-2-defect--routers-that-are-neither-designated-router-nor-backup-designated-router-become-adjacent) make these floodings early: without them, a router in the state Waiting has no adjacency to flood to.

### Gap 5 (defect) — the LS checksum is the Internet checksum

- **Test**: `Rfc2328LsChecksum`, observation 2: the Router-LSA of R1 has the LS checksum 23252, and the Fletcher sums over its octets 3 to 36 are not 0. RFC 2328 §12.1.7 gives the Fletcher checksum of ISO 8473 over the LSA without the LS age. Observation 3 held: no LS checksum is 0.
- **Statements**: RFC2328-LSA-57, LSA-58, LSAH-18.
- **The code**: `setLsaChecksum` sets the LS age to 0 and computes `internetChecksum` over the serialized LSA ([`Ospfv2Checksum.cc:49-72`](../../../../../src/inet/routing/ospfv2/Ospfv2Checksum.cc), line 66), and `setLsaHeaderChecksum` does the same ([`Ospfv2Checksum.cc:76-98`](../../../../../src/inet/routing/ospfv2/Ospfv2Checksum.cc), line 92). The OSPFv3 model computes the Fletcher checksum ([`Ospfv3Checksum.cc:71`](../../../../../src/inet/routing/ospfv3/Ospfv3Checksum.cc)).
- **Scope**: every LSA, when the parameter `checksumMode` is `computed`; with the default `declared`, the field holds no checksum at all. A peer that checks the LS checksum discards every LSA of the model. The model itself does not check it: part 1 of [`conformance.md`](conformance.md#part-1--the-claims) records the stubs that always accept.

### Gap 6 (defect) — a new instance of an LSA with the same contents

- **Test**: `Rfc2328LsaContentChange`, observation 8: R5 originates a new instance of its Router-LSA with the same Options, length and body as the instance before it. RFC 2328 §12.4 originates a new instance on such an event only if the contents change. The test `Rfc2328LsaHeader` of the same check passes.
- **Statements**: RFC2328-ORIG-15.
- **The code**: `RouterLsa::update` finds whether the new contents differ ([`RouterLsa.cc:13-25`](../../../../../src/inet/routing/ospfv2/router/RouterLsa.cc)) and returns the answer. Its callers use the answer only to decide on a new calculation of the routes, and flood the new instance with the next sequence number in each case: `NeighborState::updateLsa` ([`Ospfv2NeighborState.cc:39-45`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2NeighborState.cc)), the change of an interface state ([`Ospfv2InterfaceState.cc:55-61`](../../../../../src/inet/routing/ospfv2/interface/Ospfv2InterfaceState.cc)) and the Hello handler ([`HelloHandler.cc:308-314`](../../../../../src/inet/routing/ospfv2/messagehandler/HelloHandler.cc)).
- **Scope**: each change of a neighbor state, of an interface state, or of a claim of a neighbor. The network carries more Link State Update packets and acknowledgments than it needs, and the sequence numbers of the LSAs grow faster.

### Gap 7 (defect) — a router that joins after the election never accepts the Designated Router

- **Test**: `Rfc2328JoinAfterElection`, observation 2: R5, with the Router Priority 0, starts at 60 s, after the election of R2 and R3. At 80 s its Hello packets still name the Designated Router 0.0.0.0 and the Backup Designated Router 0.0.0.0. Observation 3: R5 sends no Database Description packet to R2 or R3, so it becomes adjacent to nobody. RFC 2328 §9.2 gives the event NeighborChange when a neighbor reaches the state 2-Way, and the calculation of §9.4 then accepts the Designated Router that the neighbors declare.
- **Statements**: RFC2328-ADJ-38, IFST-28, ADJW-2.
- **The code**: `NeighborStateInit::processEvent` handles the event 2-WayReceived, but gives the interface no event NeighborChange ([`Ospfv2NeighborStateInit.cc:41-56`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2NeighborStateInit.cc)). The Hello handler gives NeighborChange only when a neighbor changes its Router Priority or its claim to be Designated Router or Backup Designated Router ([`HelloHandler.cc:93-160`](../../../../../src/inet/routing/ospfv2/messagehandler/HelloHandler.cc), [`HelloHandler.cc:276-278`](../../../../../src/inet/routing/ospfv2/messagehandler/HelloHandler.cc)). The first Hello packet of R2 brings its claim while R2 is still in the state Init at R5, so the calculation finds no Designated Router. The later Hello packets do not change the claim, so R5 never calculates again.
- **Scope**: a router that comes up on a network with a Designated Router and goes to the state DR Other at once, which is each router with the Router Priority 0. An eligible router waits for RouterDeadInterval in the state Waiting before it calculates, and its neighbors are in the state 2-Way by then; no check of this pass covers it, see the owed group of [`coverage.md`](coverage.md#the-coverage-debt-the-checks-this-pass-owes).

### Gap 8 (unimplemented feature) — no IP precedence for OSPF packets

- **Test**: `Rfc2328Precedence`, observation 9: the Hello packet of R4 on L3 has the Type of Service octet 0. RFC 2328 A.1 sends OSPF packets with the precedence Internetwork Control, which gives 0xC0. Observation 8 of `Rfc2328Encapsulation` held: the TOS bits are 0000.
- **Statements**: RFC2328-ENC-17.
- **The code**: none. `MessageHandler::sendPacket` gives each packet the protocol, the interface, the destination and the hop limit, and no request for a Type of Service ([`MessageHandler.cc:304-320`](../../../../../src/inet/routing/ospfv2/messagehandler/MessageHandler.cc)). The IPv4 layer takes such a request from a protocol ([`Ipv4.cc:1077`](../../../../../src/inet/networklayer/ipv4/Ipv4.cc)).
- **Scope**: every OSPF packet. Routers and switches that queue by precedence do not give the OSPF packets priority over data traffic, which RFC 2328 §4.3 asks for.

### Gap 9 (defect) — an NBMA or Point-to-MultiPoint network stops the run

- **Test**: `Rfc2328NbmaHello`: with L1 as an NBMA network, the run stops at 0.09 s with the error "send()/sendDelayed(): Cannot send message (inet::Packet)OSPF_LSUpdPacket, it is currently in scheduled-events" in the process of R1. `Rfc2328PointToMultiPointRouterLsa`: with L1 as a Point-to-MultiPoint network, the run stops at 0.11 s with the same error in the process of R3. No observation of the two checks gets a verdict.
- **Statements**: RFC2328-HELLO-18, HELLO-20, HELLO-21, HELLO-23, HELLO-24, DR-12, FLOOD-74, RLSA-45, RLSA-46, RLSA-47, HELLO-15 and ADJ-9, and the covered statements of the two checks.
- **The code**: for an interface that is neither broadcast nor point-to-point, `Ospfv2Interface::floodLsa` sends one packet object, `updatePacket`, to each neighbor in the state Exchange or higher ([`Ospfv2Interface.cc:444-447`](../../../../../src/inet/routing/ospfv2/interface/Ospfv2Interface.cc)). The second send finds the packet already scheduled, and the simulation kernel stops the run. RFC 2328 §13.3 sends a separate Link State Update packet to each adjacent neighbor.
- **Scope**: every NBMA and Point-to-MultiPoint network with two neighbors in the state Exchange or higher, which is each such network with more than two routers. The model claims both network types in its configuration ([`Ospfv2ConfigReader.cc:103-104`](../../../../../src/inet/routing/ospfv2/Ospfv2ConfigReader.cc)).

## What the model does well

- **The packets**: every OSPF packet has the version 2, the right type and length, the Router ID and the Area ID of its sender, the Authentication Type 0, and a right packet checksum; it goes in an IP datagram with the protocol 89 and the TTL 1, from the address of the interface, with the TOS bits 0000. The Hello packets go to AllSPFRouters, and the Database Description and Link State Request packets to the address of the neighbor.
- **The Hello packets** have the network mask, the HelloInterval 10, the Router Priority of the sender, the RouterDeadInterval 40, and the Options with the E-bit; the list names each neighbor once.
- **The election** gives R2 as Designated Router and R3 as Backup Designated Router, never R5 with the Router Priority 0, and a router alone on its network becomes Designated Router.
- **The adjacencies** on a point-to-point network form at once, and the Designated Router and the Backup Designated Router become adjacent to every other router of L1.
- **The database exchange**: the negotiation of the master and the slave, the DD sequence numbers, the flags I, M and MS, the requests of the LSAs that a router does not have, and the answers to them.
- **The LSAs**: the LSA header, the Router-LSA of a router on a broadcast and on a point-to-point network, and the Network-LSA of the Designated Router hold the right fields.
- **The flooding**: the Backup Designated Router does not flood an LSA back onto the network it came from, the Designated Router does, the acknowledgments follow the rules, and the routes of H1 to H2 follow the shortest path.

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **Two routers send an empty Link State Update packet every 5 seconds.** The exploration showed it on L1, with no LSA in the packet. The interval is RxmtInterval, so a check of it is level 4.
- **A router originates several instances of its Router-LSA within one millisecond.** The exploration showed it at the start of the adjacencies. MinLSInterval keeps two instances 5 seconds apart, which is level 4; gap 6 is one cause.
- **The two validation stubs of part 1 stay.** The authentication and the check of the LS checksum always accept ([`conformance.md`](conformance.md#part-1--the-claims), facts 1 and 2). A check of them needs a crafted packet, which is level 3.
- **The Router-LSA of R1 on a Point-to-MultiPoint network has two equal Type 3 links.** Before the run stopped, the exploration showed the link 10.0.1.1, 255.255.255.255, metric 0 twice. The check of RFC2328-RLSA-46 cannot judge it, because the run stops first ([gap 9](#gap-9-defect--an-nbma-or-point-to-multipoint-network-stops-the-run)).
- **The checksum is declared by default.** The parameter `checksumMode` has the default `declared` (`Ospfv2.ned:146`), and every test of this pass sets `computed`.

## Sharpening candidates for the next pass

- Write the checks of the 34 `owed` statements: an eligible router that joins after the election, an unnumbered point-to-point network, a neighbor that is down on an NBMA network, paths of equal cost, parallel links and host routes, and a database larger than the MTU.
- After the repair of gap 9, run the checks of the NBMA and Point-to-MultiPoint networks again; their observations then get a verdict.
- At level 3, the faults of the closing list: a crafted or changed packet, a router, an interface or a neighbor that goes down, and a new Router ID.
