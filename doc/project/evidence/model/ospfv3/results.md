# OSPFv3 — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/ospfv3/checks.md), [features.md](../../protocol/ospfv3/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the OSPFv3 level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 13:12 +0100
- INET: branch `topic/standards-tests-ospfv2-ospfv3-level2`, commit `a2b1a6d5af`, tree clean
- Trees: src `23691e83dc`, tests/protocol `8e9520b46e`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/ospfv3$'`

16 tests: 9 PASS, 7 FAIL, none declared expected.

## Verdicts

One row per test, one test per check. The check sections are in [`checks/`](../../protocol/ospfv3/checks); the statements are those of the `Checks:` line of each section. Inside a test, a rule for every packet is collected first and judged at the end, so the report of a failure names every observation that failed. Where an observation would judge the statements of several fields, it is divided, so that one wrong field does not hide the verdict of another.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc5340PacketHeader` | [The packet header](../../protocol/ospfv3/checks/packets.md#the-packet-header) | PASS | — |
| `Rfc5340Encapsulation` | [The encapsulation](../../protocol/ospfv3/checks/packets.md#the-encapsulation) | PASS | — |
| `Rfc5340Hello` | [Hello packets](../../protocol/ospfv3/checks/hello.md#hello-packets) | PASS | — |
| `Rfc5340Election` | [The election of the Designated Router](../../protocol/ospfv3/checks/hello.md#the-election-of-the-designated-router) | PASS | — |
| `Rfc5340AdjacencyBroadcast` | [Adjacencies on a broadcast network](../../protocol/ospfv3/checks/adjacency.md#adjacencies-on-a-broadcast-network) | FAIL at observations 2, 3 | defect, [gap 2](#gap-2-defect--routers-become-adjacent-in-the-state-waiting-also-when-neither-is-designated-router-or-backup-designated-router) |
| `Rfc5340DatabaseExchange` | [The database exchange](../../protocol/ospfv3/checks/adjacency.md#the-database-exchange) | FAIL at observations 6, 8 | defect, [gap 4](#gap-4-defect--the-options-of-the-database-description-packets-and-of-the-lsas), [gap 5](#gap-5-defect--the-link-state-request-and-the-intra-area-prefix-lsa-give-the-function-code-as-the-ls-type) |
| `Rfc5340LsaHeader` | [The LSA header](../../protocol/ospfv3/checks/lsa.md#the-lsa-header) | PASS | — |
| `Rfc5340LsChecksum` | [The LS checksum](../../protocol/ospfv3/checks/lsa.md#the-ls-checksum) | PASS | — |
| `Rfc5340RouterLsa` | [The Router-LSA](../../protocol/ospfv3/checks/lsa.md#the-router-lsa) | FAIL at observations 5, 6, 7 | defect, [gap 4](#gap-4-defect--the-options-of-the-database-description-packets-and-of-the-lsas), [gap 6](#gap-6-defect--every-metric-is-10) |
| `Rfc5340NetworkLsa` | [The Network-LSA](../../protocol/ospfv3/checks/lsa.md#the-network-lsa) | PASS | — |
| `Rfc5340LinkLsa` | [The Link-LSA](../../protocol/ospfv3/checks/lsa.md#the-link-lsa) | FAIL at observation 7 | defect, [gap 4](#gap-4-defect--the-options-of-the-database-description-packets-and-of-the-lsas) |
| `Rfc5340IntraAreaPrefixLsa` | [The Intra-Area-Prefix-LSA](../../protocol/ospfv3/checks/lsa.md#the-intra-area-prefix-lsa) | FAIL at observations 2, 4, 5, 8, 10 | defect, [gap 5](#gap-5-defect--the-link-state-request-and-the-intra-area-prefix-lsa-give-the-function-code-as-the-ls-type), [gap 6](#gap-6-defect--every-metric-is-10), [gap 7](#gap-7-defect--the-intra-area-prefix-lsa-of-a-router-refers-to-its-router-lsa-with-its-link-state-id), [gap 8](#gap-8-defect--the-intra-area-prefix-lsa-of-a-router-keeps-the-prefix-of-a-transit-link) |
| `Rfc5340FloodingScope` | [The flooding scope](../../protocol/ospfv3/checks/flooding.md#the-flooding-scope) | PASS | — |
| `Rfc5340FloodingAcknowledgment` | [Flooding and acknowledgment](../../protocol/ospfv3/checks/flooding.md#flooding-and-acknowledgment) | FAIL at observation 2 | defect, [gap 3](#gap-3-defect--the-backup-designated-router-floods-to-alldrouters) |
| `Rfc5340Routes` | [The routes of the area](../../protocol/ospfv3/checks/flooding.md#the-routes-of-the-area) | PASS | — |
| `Rfc5340PointToPoint` | [The point-to-point network](../../protocol/ospfv3/checks/flooding.md#the-point-to-point-network) | FAIL: the run stops | defect, [gap 1](#gap-1-defect--a-point-to-point-network-stops-the-run) |

## The class of every failure

All seven failures are of the class **defect** of [the guide](../../../guide/derive-tests-from-a-standard.md#the-class-of-a-failure-and-when-to-declare-it-expected): the model has code for each behavior and gets it wrong. The shortest-path calculation has a branch for a point-to-point link, but it stops the run ([gap 1](#gap-1-defect--a-point-to-point-network-stops-the-run)). The model decides on each adjacency, but it becomes adjacent in the state Waiting ([gap 2](#gap-2-defect--routers-become-adjacent-in-the-state-waiting-also-when-neither-is-designated-router-or-backup-designated-router)). The flooding chooses a destination by the interface state, but treats the Backup Designated Router as any other router ([gap 3](#gap-3-defect--the-backup-designated-router-floods-to-alldrouters)). The packets and the LSAs have an Options field, but only the Hello packets set it right ([gap 4](#gap-4-defect--the-options-of-the-database-description-packets-and-of-the-lsas)). The serializer encodes the LS type of an LSA header, but not of a request or of a reference ([gap 5](#gap-5-defect--the-link-state-request-and-the-intra-area-prefix-lsa-give-the-function-code-as-the-ls-type)). The model reads the cost of each interface, but uses a constant ([gap 6](#gap-6-defect--every-metric-is-10)). The Intra-Area-Prefix-LSA refers to the Router-LSA, but with a wrong Link State ID ([gap 7](#gap-7-defect--the-intra-area-prefix-lsa-of-a-router-refers-to-its-router-lsa-with-its-link-state-id)), and it leaves out the prefix of a transit link, but only in an instance that the model does not send again ([gap 8](#gap-8-defect--the-intra-area-prefix-lsa-of-a-router-keeps-the-prefix-of-a-transit-link)). No test declares a result.

No failure of this run is a test error or a misread of the specification. The first runs found some, and the pass corrected the checks and the tests before this run:

- A point-to-point network stops every run ([gap 1](#gap-1-defect--a-point-to-point-network-stops-the-run)), so L2 of the mockup is a broadcast network, and one check keeps the point-to-point network. The LS age rule of a new instance and the Network-LSA check follow from that change.
- An observation that judged the statements of several fields reported only its first violation, so one wrong field hid the verdicts of the other fields. Such observations are divided: the Options and the other fields of the Database Description packets and of the LSAs, the metrics and the other fields of the Router-LSA and of the Intra-Area-Prefix-LSA, and the answer to a request and the LS type that the request names.
- RFC 5340 §4.4.3.9 skips the prefix of a link only while the Router-LSA reports the link as a Type 2 link, so the check examines the last instance of R1 and not every instance.
- RFC5340-LSUF-4 says only that a Link State Update packet is multicast; the destination by the role of the router is RFC 2328 §8.1, which the flooding check now names. The Options of the Network-LSA are the OR of the Options of the Link-LSAs that the check sees.
- No interface of the mockup goes down, so the rule that a Router-LSA does not describe an interface in the state Down moved to the closing list.

## The model gaps

The code that each gap cites is that of this run, src `23691e83dc`. The paths are below `src/inet/routing/ospfv3/`.

### Gap 1 (defect) — a point-to-point network stops the run

- **Test**: `Rfc5340PointToPoint`: with L2 as a point-to-point network, the run stops at 20 s with the error "check_and_cast(): Cannot cast (inet::ospfv3::RouterLSA*) to type 'inet::ospfv3::NetworkLSA *'" in the process of R3. No observation of the check gets a verdict.
- **Statements**: RFC5340-RLSA-12, RLSAF-18, RFC2328-SEND-16, and the covered statements of the check.
- **The code**: the shortest-path calculation sets `joiningVertexType` for a link to a transit network, but not for a point-to-point link ([`Ospfv3Area.cc:2028-2039`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)). The Router-LSA of the neighbor then goes into the branch of a Network-LSA, and `check_and_cast` stops the run ([`Ospfv3Area.cc:2105`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)).
- **Scope**: every OSPFv3 network with a point-to-point link: the first calculation of the routes after the adjacency stops the simulation.

### Gap 2 (defect) — routers become adjacent in the state Waiting, also when neither is Designated Router or Backup Designated Router

- **Test**: `Rfc5340AdjacencyBroadcast`, observation 2: R5 sends a Database Description packet to R1 at 15 s; neither of the two is Designated Router or Backup Designated Router, so RFC 2328 §10.4 keeps them in the state 2-Way. Observation 3: R2 sends a Database Description packet at 15 s, while the interfaces of L1 are in the state Waiting, before any election.
- **Statements**: RFC5340-STRUCT-32, STRUCT-31, and the RFC 2328 rules of the decision that the check covers.
- **The code**: `Ospfv3Neighbor::needAdjacency` ([`Ospfv3Neighbor.cc:111-130`](../../../../../src/inet/routing/ospfv3/neighbor/Ospfv3Neighbor.cc)) returns true before the election for each neighbor that names no Designated Router ([`Ospfv3Neighbor.cc:124-125`](../../../../../src/inet/routing/ospfv3/neighbor/Ospfv3Neighbor.cc)). Before the election, every neighbor names none.
- **Scope**: every broadcast network with more than one router that is neither Designated Router nor Backup Designated Router. The adjacencies that start in the state Waiting stay after the election.

### Gap 3 (defect) — the Backup Designated Router floods to AllDRouters

- **Test**: `Rfc5340FloodingAcknowledgment`, observation 2: R3, the Backup Designated Router of L1, sends a Link State Update packet onto L1 to FF02::6 at 65 s. RFC 2328 §8.1 and §13.3, which RFC 5340 keeps, send it to AllSPFRouters, FF02::5. The other observations held: R1 and R5 send to FF02::6, R2 floods the new LSA back, R3 does not, R5 acknowledges it, and the routes change.
- **Statements**: RFC2328-SEND-19, FLOOD-72, and the covered statements of the check that no observation decides.
- **The code**: `Ospfv3Interface::floodLSA` sends to FF02::5 in the state DR, and when no Designated Router exists. The state Backup is in a comment, "I don't think that this is ok" ([`Ospfv3Interface.cc:883-888`](../../../../../src/inet/routing/ospfv3/interface/Ospfv3Interface.cc)).
- **Scope**: every flooding of a Backup Designated Router onto its network. The routers that are neither Designated Router nor Backup Designated Router do not receive it.

### Gap 4 (defect) — the Options of the Database Description packets and of the LSAs

- **Test**: `Rfc5340DatabaseExchange`, observation 8: the Database Description packets of R3 on L2 have the Options 0x000002, the E-bit only. `Rfc5340RouterLsa`, observation 7: the Router-LSA of R4 has the Options 0. `Rfc5340LinkLsa`, observation 7: the Link-LSA of R1 for L1 has the Options 0. Every router of the mockup takes part in IPv6 routing with no restriction, so RFC 5340 A.2 gives V6, E and R, 0x000013. The Hello packets have 0x000013 (`Rfc5340Hello` passes).
- **Statements**: RFC5340-DDF-10, RLSAF-15, ORIG-12, ORIG-16, LINK-7.
- **The code**: the Hello packet sets R, V6 and E ([`Ospfv3Interface.cc:259-262`](../../../../../src/inet/routing/ospfv3/interface/Ospfv3Interface.cc)). The Database Description packet sets only E ([`Ospfv3Neighbor.cc:184-186`](../../../../../src/inet/routing/ospfv3/neighbor/Ospfv3Neighbor.cc)). `Ospfv3Area::originateRouterLSA` declares the Options and never puts them into the LSA ([`Ospfv3Area.cc:663`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)), and `Ospfv3Interface::originateLinkLSA` puts the empty Options into the Link-LSA ([`Ospfv3Interface.cc:1680-1681`](../../../../../src/inet/routing/ospfv3/interface/Ospfv3Interface.cc)).
- **Scope**: every Database Description packet, Router-LSA and Link-LSA. A peer that reads the bit V6 of a Router-LSA leaves the router out of its IPv6 calculation (RFC 5340 §4.8.1), and a peer that reads the bit R sees a router that does not forward. The INET routers do not read these bits.

### Gap 5 (defect) — the Link State Request and the Intra-Area-Prefix-LSA give the function code as the LS type

- **Test**: `Rfc5340DatabaseExchange`, observation 6: R4 requests the Router-LSA of R3 with the LS type 0x0001, and R3 described it with the LS type 0x2001. Observations 7 and 10 held: the request has the Link State ID and the Advertising Router of an LSA that R3 described, and R3 answers with that LSA. `Rfc5340IntraAreaPrefixLsa`, observation 2: the Intra-Area-Prefix-LSA of R2 for L1 has the Referenced LS Type 0x0002, where its Network-LSA has 0x2002; observation 4: the one of R4 for its Router-LSA has 0x0001, where the Router-LSA has 0x2001.
- **Statements**: RFC5340-LSRF-7, LSRF-9, LSRF-5, IAP-10, IAPF-7, IAP-20.
- **The code**: the serializer writes the LS type of an LSA header with `encodeLsType`, which adds the U-bit and the flooding scope to the function code ([`Ospfv3PacketSerializer.cc:107`](../../../../../src/inet/routing/ospfv3/Ospfv3PacketSerializer.cc)). It writes the LS type of a request ([`Ospfv3PacketSerializer.cc:443`](../../../../../src/inet/routing/ospfv3/Ospfv3PacketSerializer.cc)) and the Referenced LS Type ([`Ospfv3PacketSerializer.cc:356`](../../../../../src/inet/routing/ospfv3/Ospfv3PacketSerializer.cc)) as the function code alone.
- **Scope**: every Link State Request packet and every Intra-Area-Prefix-LSA. Two INET routers work together, because both sides use the same code. A peer that follows RFC 5340 finds no LSA of the LS type 0x0001 in its database, which RFC 2328 §10.7 treats as the event BadLSReq, and it cannot attach the prefixes of an Intra-Area-Prefix-LSA to a Router-LSA or a Network-LSA.

### Gap 6 (defect) — every metric is 10

- **Test**: `Rfc5340RouterLsa`, observations 5 and 6: the link of R4 to L2 has the Metric 10, where the cost of the interface is 2, and the link of R1 to L1 has the Metric 10, where the cost is 1. `Rfc5340IntraAreaPrefixLsa`, observation 8: the prefix of L1 in the Intra-Area-Prefix-LSA of R2 has the Metric 10, where RFC 5340 §4.4.3.9 gives 0; observation 10: the prefix of L3 in the one of R4 has the Metric 10, where the cost of the interface is 1.
- **Statements**: RFC5340-RLSA-11, RLSAF-22, IAP-16, IAP-25.
- **The code**: the configuration sets the cost of each interface ([`Ospfv3Process.cc:472-473`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Process.cc)). The link descriptions of the Router-LSA ([`Ospfv3Area.cc:699`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc), [`Ospfv3Area.cc:724`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)) and the prefixes of the Intra-Area-Prefix-LSAs ([`Ospfv3Area.cc:1399`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc), [`Ospfv3Area.cc:1420`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc), [`Ospfv3Area.cc:1504`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc), [`Ospfv3Area.cc:1522`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)) use the constant `METRIC` instead, which is 10 ([`Ospfv3Common.h:12`](../../../../../src/inet/routing/ospfv3/Ospfv3Common.h)).
- **Scope**: every OSPFv3 network whose costs are not all 10. The routes follow the number of links and not the configured costs; in the mockup the shortest path is the only path, so `Rfc5340Routes` passes.

### Gap 7 (defect) — the Intra-Area-Prefix-LSA of a router refers to its Router-LSA with its Link State ID

- **Test**: `Rfc5340IntraAreaPrefixLsa`, observation 4: the Intra-Area-Prefix-LSA of R4 for its Router-LSA has the Referenced Link State ID 4.4.4.4, the Link State ID of the Router-LSA. RFC 5340 §4.4.3.9 gives 0. Observation 9 held: the LSA holds the prefix of L3 and no other.
- **Statements**: RFC5340-IAP-20.
- **The code**: `Ospfv3Area::originateIntraAreaPrefixLSA` copies the Link State ID of the Router-LSA into the reference ([`Ospfv3Area.cc:1374`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)).
- **Scope**: every Intra-Area-Prefix-LSA that refers to a Router-LSA. A peer that follows RFC 5340 looks for the reference 0 and does not attach the prefixes.

### Gap 8 (defect) — the Intra-Area-Prefix-LSA of a router keeps the prefix of a transit link

- **Test**: `Rfc5340IntraAreaPrefixLsa`, observation 5: the last Intra-Area-Prefix-LSA of R1 for its Router-LSA, with the sequence number 0x80000001, holds 2001:db8:1::/64, the prefix of L1. The last Router-LSA of R1, with the sequence number 0x80000005, reports L1 as a Type 2 link, so RFC 5340 §4.4.3.9 leaves the prefix out: the Intra-Area-Prefix-LSA of the Designated Router carries it.
- **Statements**: RFC5340-IAP-22.
- **The code**: the origination leaves out a transit interface with a fully adjacent neighbor ([`Ospfv3Area.cc:1381-1382`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)), but no new origination follows when the adjacency becomes full. The change to the state Full originates a new Router-LSA and no new Intra-Area-Prefix-LSA ([`Ospfv3NeighborState.cc:24-40`](../../../../../src/inet/routing/ospfv3/neighbor/Ospfv3NeighborState.cc)), and the change of an interface state originates one only for a point-to-point interface or an area with a passive interface ([`Ospfv3InterfaceState.cc:105-112`](../../../../../src/inet/routing/ospfv3/interface/Ospfv3InterfaceState.cc)).
- **Scope**: every router on a broadcast network. The prefix of the network travels twice: in the Intra-Area-Prefix-LSA of the router and in that of the network.

## What the model does well

- **The packets**: every OSPFv3 packet has the version 3, the right type and length, the Router ID, the Area ID and the Instance ID 0, and a right checksum over the IPv6 pseudo-header; it goes in an IPv6 packet with the Next Header 89 and the Hop Limit 1, from the link-local address of the interface. The Hello packets go to FF02::5, and the Database Description and Link State Request packets to the link-local address of the neighbor.
- **The Hello packets** have the Interface ID, the Router Priority, the Options 0x000013, the HelloInterval and the RouterDeadInterval, and the Router IDs of the neighbors.
- **The election** gives R2 and R3 on L1, and R4 and R3 on L2.
- **The database exchange**: the negotiation of the master and the slave, the DD sequence numbers, the flags, the reserved fields and the Interface MTU, and the answers to the requests.
- **The LSAs**: the LSA header, the Fletcher LS checksum, the flooding scope of each LS type, the structure of the Router-LSA, the Network-LSA, the Link-LSA with its link-local address and prefix, and the prefixes of the Intra-Area-Prefix-LSAs.
- **The flooding and the routes**: the Designated Router floods a new LSA back onto its network, the other routers send to AllDRouters and acknowledge to AllDRouters, and the routes of the area follow the LSAs.

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **The Options of the Network-LSA are not set.** `Ospfv3Area.cc:980-981` has the comment "TODO - LSA Options for NetworkLSA is not set", and the Network-LSA gets empty Options. The check of RFC5340-NLSA-9 passes only because the Link-LSAs have empty Options too ([gap 4](#gap-4-defect--the-options-of-the-database-description-packets-and-of-the-lsas)): a repair of the Link-LSA alone makes the Network-LSA wrong.
- **A router that starts late forms no adjacency before 100 seconds.** In the exploration, R4 started at 60 s on a broadcast L2 and formed no adjacency until 100 s. No check of this pass starts a router late; the OSPFv2 counterpart is [gap 7 of the OSPFv2 results](../ospfv2/results.md#gap-7-defect--a-router-that-joins-after-the-election-never-accepts-the-designated-router).
- **The comment "multiarea configuration is not supported" is stale** (`Ospfv3Process.cc:429`), as part 1 of [`conformance.md`](conformance.md#part-1--the-claims) says: the loop below it adds every configured area.
- **The checksum is declared by default.** The parameter `checksumMode` has the default `declared` (`Ospfv3.ned:24`), and every test of this pass sets `computed`.

## Sharpening candidates for the next pass

- Write the checks of the 20 `owed` statements: NBMA and Point-to-MultiPoint networks, prefixes with options, hosts and several Router-LSAs of one router, and a database larger than the MTU.
- After the repair of gap 1, run the check of the point-to-point network again; its observations then get a verdict.
- At level 3, the faults of the closing list: a crafted or changed packet, and an interface, a prefix or a neighbor that comes or goes.
