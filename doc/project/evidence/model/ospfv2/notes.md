# OSPFv2 — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the gaps, the traps of the mockup and of the tools, and the repairs in the order to do them.

The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). What follows is what OSPFv2 added, in one pass: level 2 on 2026-10-29, over RFC 2328, as the twin of the OSPFv3 pass; [`ospfv3/notes.md`](../ospfv3/notes.md) holds what OSPFv3 added. The gaps themselves are in [`results.md`](results.md#the-model-gaps).

## Model quirks

### The Neighbor list holds addresses, and the receiver looks for its address

`Ospfv2Interface::sendHelloPacket` lists the addresses of the neighbors ([`Ospfv2Interface.cc:198-201`](../../../../../src/inet/routing/ospfv2/interface/Ospfv2Interface.cc)), and `HelloHandler::processPacket` looks for the address of its own interface in a received list ([`HelloHandler.cc:262-267`](../../../../../src/inet/routing/ospfv2/messagehandler/HelloHandler.cc)). The two errors cancel each other between two INET routers, so every adjacency of the mockup comes up. A repair of gap 1 must change both sides in one change, or no INET router sees bidirectional communication again. The difference shows only for a router whose Router ID is not its interface address: R3 on L1, and R3 and R4 on L2.

### The adjacency decision compares the two views of the election

`Neighbor::needAdjacency` asks whether the neighbor names the same Designated Router or Backup Designated Router as the router itself ([`Ospfv2Neighbor.cc:390-395`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc)). Two routers that agree on the election always pass that test, before the election too, when both name 0.0.0.0. This is gap 2. It also makes gap 4 visible: without it, a router in the state Waiting has no adjacency, and no Link State Update packet to send.

### Only the retransmission ignores the network type

Every sender of `Neighbor` chooses AllSPFRouters on a point-to-point network, except `Neighbor::retransmitUpdatePacket` ([`Ospfv2Neighbor.cc:679`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2Neighbor.cc)). This is gap 3.

### `RouterLsa::update` knows when the contents differ, and the callers flood anyway

`RouterLsa::update` returns whether the new contents differ ([`RouterLsa.cc:13-25`](../../../../../src/inet/routing/ospfv2/router/RouterLsa.cc)). The three places that originate a new Router-LSA use the answer only for the new calculation of the routes, and flood in each case. This is gap 6. A repair puts the flooding, and the increment of the sequence number, under that answer.

### NeighborChange comes from the claims only

The model raises the interface event NeighborChange when a neighbor changes its Router Priority or its claim to a role ([`HelloHandler.cc:93-160`](../../../../../src/inet/routing/ospfv2/messagehandler/HelloHandler.cc)), but not when a neighbor reaches the state 2-Way ([`Ospfv2NeighborStateInit.cc:41-56`](../../../../../src/inet/routing/ospfv2/neighbor/Ospfv2NeighborStateInit.cc)). A router in the state Waiting does not need it, because it calculates at the end of the wait. A router that goes to the state DR Other at once, with the Router Priority 0, calculates on the first Hello packet of the Designated Router, when that neighbor is still in the state Init, and never again. This is gap 7.

### One packet object for every neighbor

On an interface that is neither broadcast nor point-to-point, `Ospfv2Interface::floodLsa` sends one `updatePacket` to each neighbor in the state Exchange or higher ([`Ospfv2Interface.cc:444-447`](../../../../../src/inet/routing/ospfv2/interface/Ospfv2Interface.cc)). The second send stops the run: "Cannot send message ..., it is currently in scheduled-events". This is gap 9. So no NBMA or Point-to-MultiPoint network with more than two routers can run.

### The precedence is a request that the model never makes

The IPv4 layer of INET takes a `TosReq` tag from a protocol ([`Ipv4.cc:1077`](../../../../../src/inet/networklayer/ipv4/Ipv4.cc)), and `MessageHandler::sendPacket` never adds one ([`MessageHandler.cc:304-320`](../../../../../src/inet/routing/ospfv2/messagehandler/MessageHandler.cc)). This is gap 8, the only unimplemented feature of the pass. A repair adds the tag with 0xC0 to every OSPF packet; then `Rfc2328Precedence` reports `PASS (unexpected)`, and its declaration goes.

### The validation stubs accept every packet and every LSA

The authentication and the check of the LS checksum always accept ([`conformance.md`](conformance.md#part-1--the-claims), facts 1 and 2). So the wrong LS checksum of gap 5 never hurts two INET routers. A check of the stubs needs a crafted packet, which is level 3.

### The election names one router twice for ten seconds

From 40 s to 50 s, after the first election, two routers name the same router as Designated Router and as Backup Designated Router. RFC 2328 §9.4 allows it for a router other than the calculating one, until the next Hello packets. The election check therefore observes after 55 s, and the other checks of L1 do the same.

### Two routers send an empty Link State Update packet every five seconds

The exploration showed it on L1: a Link State Update packet with no LSA, every RxmtInterval. No check of level 2 judges it; a check of the retransmissions at level 4 will meet it.

### The checksum is declared unless a test asks for it

The parameter `checksumMode` has the default `declared` (`Ospfv2.ned:146`): the packet checksum and the LS checksum hold no computed value. Every test of this pass sets `computed`.

## Scenario quirks

### The configurator needs the host and the interface name

The IPv4 configurator of the mockup sets the address of each interface with `hosts='X' names='ethN'`. The attribute `towards` did not select the interface.

### The Router ID is the highest interface address

The model takes the highest interface address as the Router ID. So R3 has the Router ID 10.0.2.1, its address on L2, and its address on L1 is 10.0.1.3. That difference is what shows gap 1; a mockup where every Router ID is the address on L1 hides it.

### A late start breaks the adjacency, so the checks use the election as their stimulus

A router with the Router Priority 0 that starts after the election never becomes adjacent (gap 7). The checks of the flooding therefore use the new LSAs after the election as their stimulus, and only the check "A router that joins after the election" starts a router late.

### NBMA and Point-to-MultiPoint networks come from the configuration only

L1 stays an Ethernet switch; the OSPF configuration makes it an NBMA or a Point-to-MultiPoint network, with the other three routers of L1 as configured neighbors (`ospfcore.py`, `l1='nbma'` or `'p2mp'`). For the Hello packet that R5 must answer (RFC2328-HELLO-24), R1 configures R5 with the Router Priority 1: R1 sends Hello packets to R5 until it learns the priority 0.

## Tooling quirks

### Two tests of one check erase the observations of each other

Two checks have two tests each, and both tests of a check use the same collectors. Each test erases the observations of the other test before it prints its violations (`violations().erase(k)`), so that its report names only its own observations.

### The ledger reads the statements of a test from its steps

`gen-ospf-ledger.py` takes the statements of each observation from the `judge(k, "...")` steps of the test file, and from the statements in parentheses at the end of a `require()` message. It refuses a target of a check that no step names, and a step that names a statement outside its check. These two refusals found a vacuous observation (an interface in the state Down, in a mockup where no interface goes down) and two observations whose statements the check did not list.

### The message of `collect()` is built also when its condition is false

A collector step computes its message before `collect()` looks at the condition. A message that reads the first element of a list must guard the empty list, or the step crashes when the list is empty.

### The exploration test

`mkexplore.py <scenario> [until]` writes `tests/protocol/ospfv2/ZzExplore.test`, which prints every OSPF packet that a router sends, decoded from its octets; `explore.sh` runs it. Never commit it, and delete it after use: a clean tree is the condition of the run record.

### The worktree takes the build of a pass with the same src tree

`/var/tmp/claude-wave2/clone-build.sh` gives a new worktree the build of another one with the same `src/` tree, so that `make` compiles nothing. The tools of `omnetpp-6.x` need the release libraries under the coverage names on `LD_LIBRARY_PATH`.

## Follow-ups, in the order I would do them

1. **Gap 9**: send a separate copy of the Link State Update packet to each neighbor. Then run `Rfc2328NbmaHello` and `Rfc2328PointToMultiPointRouterLsa` again: their observations get a verdict for the first time, and the second Type 3 link that the exploration showed may give a new finding.
2. **Gap 2**: decide on an adjacency by whether the router or the neighbor is the Designated Router or the Backup Designated Router. Then run `Rfc2328AdjacencyBroadcast` and `Rfc2328FloodingFromOther`, and the fingerprint tests of the OSPF examples.
3. **Gap 7**: raise NeighborChange when a neighbor reaches the state 2-Way. Then run `Rfc2328JoinAfterElection`.
4. **Gap 1**: list the Router IDs of the neighbors, and look for the own Router ID in a received list, in one change. Then run `Rfc2328HelloBroadcast` and `Rfc2328HelloPointToPoint`.
5. **Gap 5**: compute the LS checksum with the Fletcher checksum, as the OSPFv3 model does. Then run `Rfc2328LsChecksum`.
6. **Gaps 4, 3 and 6**: flood to AllDRouters without a Designated Router, retransmit to AllSPFRouters on a point-to-point network, and flood a new instance only when its contents differ. Then run `Rfc2328FloodingFromOther`, `Rfc2328Encapsulation` and `Rfc2328LsaContentChange`.
7. **Gap 8**: request the precedence Internetwork Control for every OSPF packet, and remove the declaration of `Rfc2328Precedence`.
8. Write the checks of the 34 `owed` statements of [`coverage.md`](coverage.md#the-coverage-debt-the-checks-this-pass-owes).
9. Start level 3: crafted packets, and routers, interfaces and neighbors that go down.

Every repair changes the packets of the OSPF examples, so their fingerprints change in the same change.
