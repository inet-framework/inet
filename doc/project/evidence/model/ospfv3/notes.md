# OSPFv3 — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the gaps, the traps of the mockup and of the tools, and the repairs in the order to do them.

OSPFv3 ran as the twin of OSPFv2, in one pass: level 2 on 2026-10-29, over RFC 5340 and the clauses of RFC 2328 that it keeps. The notes of OSPFv2, [`ospfv2/notes.md`](../ospfv2/notes.md), hold the quirks that the two share, and this document holds only what OSPFv3 added. The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). The gaps themselves are in [`results.md`](results.md#the-model-gaps).

## Model quirks

### A point-to-point link stops the calculation of the routes

The shortest-path calculation leaves `joiningVertexType` unset for a point-to-point link ([`Ospfv3Area.cc:2028-2039`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)), so a Router-LSA goes into the branch of a Network-LSA, and `check_and_cast` stops the run at the first calculation after the adjacency, at 20 s in the mockup. This is gap 1. It is why L2 of the mockup is a broadcast network, and only the check "The point-to-point network" has a point-to-point L2.

### The adjacency decision before the election

`Ospfv3Neighbor::needAdjacency` returns true before the election for each neighbor that names no Designated Router ([`Ospfv3Neighbor.cc:124-125`](../../../../../src/inet/routing/ospfv3/neighbor/Ospfv3Neighbor.cc)). Every neighbor names none before the election, so every pair of routers on L1 starts an exchange at once. This is gap 2. The OSPFv2 model has a different code with the same effect.

### The state Backup is in a comment

The flooding sends to FF02::5 in the state DR, and the state Backup is in a comment: "I don't think that this is ok" ([`Ospfv3Interface.cc:883-888`](../../../../../src/inet/routing/ospfv3/interface/Ospfv3Interface.cc)). This is gap 3. RFC 2328 §13.3 gives the Backup Designated Router the same destination as the Designated Router.

### Only the Hello packets set their Options

The Hello packet sets V6, E and R ([`Ospfv3Interface.cc:259-262`](../../../../../src/inet/routing/ospfv3/interface/Ospfv3Interface.cc)). The Database Description packet sets only E, the Router-LSA never gets the Options that `originateRouterLSA` declares, and the Link-LSA gets empty Options. This is gap 4. The Network-LSA has the comment "TODO - LSA Options for NetworkLSA is not set" ([`Ospfv3Area.cc:980-981`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)); its empty Options agree with the rule of RFC 5340 only because the Link-LSAs have empty Options too. Repair the two in one change.

### The serializer encodes the LS type only in the LSA header

The model stores a function code, for example 1 for a Router-LSA, and the serializer adds the U-bit and the flooding scope only in an LSA header ([`Ospfv3PacketSerializer.cc:107`](../../../../../src/inet/routing/ospfv3/Ospfv3PacketSerializer.cc)). A Link State Request and the Referenced LS Type of an Intra-Area-Prefix-LSA carry the function code alone (`:443`, `:356`). This is gap 5. Two INET routers agree, because the deserializer reads the same fields the same way. A test that finds its stimulus by such a field compares the function code, `& 0x1FFF`, so that the exact value is judged in an observation of its own.

### The cost of an interface goes nowhere

The configuration reads `InterfaceCost` into the interface ([`Ospfv3Process.cc:472-473`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Process.cc)), and the LSAs use the constant `METRIC`, 10, instead ([`Ospfv3Common.h:12`](../../../../../src/inet/routing/ospfv3/Ospfv3Common.h)). This is gap 6. The routes of the mockup stay right, because each destination has only one path.

### The Intra-Area-Prefix-LSA of a router

The reference to the Router-LSA copies its Link State ID, where RFC 5340 gives 0 ([`Ospfv3Area.cc:1374`](../../../../../src/inet/routing/ospfv3/process/Ospfv3Area.cc)); this is gap 7. The origination leaves out a transit link with a full neighbor, but the change to the state Full originates no new Intra-Area-Prefix-LSA ([`Ospfv3NeighborState.cc:24-40`](../../../../../src/inet/routing/ospfv3/neighbor/Ospfv3NeighborState.cc)), so the first instance, with the prefix of L1, stays; this is gap 8.

### A router that starts late forms no adjacency for 40 seconds

In the exploration, R4 started at 60 s on a broadcast L2 and formed no adjacency before 100 s. No check of this pass starts a router late, so the cause is open. The checks of the flooding use the election as their stimulus, as the OSPFv2 checks do.

### The checksum is declared unless a test asks for it

The parameter `checksumMode` has the default `declared` (`Ospfv3.ned:24`). Every test of this pass sets `computed`.

## Scenario quirks

### The configuration is two XML strings for each router

The OSPFv3 model takes its configuration from `ospfv3RoutingConfig` and `ospfv3IntConfig` of `ospf.ospfv3Splitter`, and the address of each interface from the tag `Ipv6Address` of the interface configuration. `ospfcore.py` writes both (`v3_ini`), with the type of L2 as a parameter.

### The collectors learn the Interface IDs from the Hello packets

The Interface IDs and the link-local addresses are values of the model, not of the mockup. The collectors take them from the Hello packets of each router, and compare the Router-LSAs, the Network-LSAs, the Link-LSAs and the Intra-Area-Prefix-LSAs with them.

### Observe after 65 seconds

As in OSPFv2, two routers can name one router in two roles for a short time after the first election. The OSPFv3 checks of L1 observe after 65 s, with a margin after that time. On L2 the election gives R4, with the higher Router ID, as Designated Router, and R3 as Backup Designated Router.

## Tooling quirks

The helper header `Ospfv3Checks.h` reads the OSPFv3 packets and LSAs from their octets, and computes the checksum over the IPv6 pseudo-header and the Fletcher LS checksum. It takes the IPv6 header as the first chunk of that type in the packet; the OSPF packets of the model have no extension header, and their Next Header is 89 (`Rfc5340Encapsulation` passes). The other tooling quirks of the pass are in [`ospfv2/notes.md`](../ospfv2/notes.md#tooling-quirks).

## Follow-ups, in the order I would do them

1. **Gap 1**: set the type of the vertex for a point-to-point link. Then run `Rfc5340PointToPoint`; its observations get a verdict for the first time. A point-to-point L2 for the whole mockup is then possible again.
2. **Gap 5**: encode the LS type of a Link State Request and the Referenced LS Type as the LSA header does. Then run `Rfc5340DatabaseExchange` and `Rfc5340IntraAreaPrefixLsa`.
3. **Gap 4**: set the Options of the Database Description packets and of the Router-LSA and the Link-LSA, and the Options of the Network-LSA as the OR of the Link-LSAs, in one change. Then run `Rfc5340DatabaseExchange`, `Rfc5340RouterLsa`, `Rfc5340LinkLsa` and `Rfc5340NetworkLsa`.
4. **Gap 6**: use the cost of the interface as the metric, and 0 for the prefixes of a network. Then run `Rfc5340RouterLsa` and `Rfc5340IntraAreaPrefixLsa`.
5. **Gaps 7 and 8**: refer to the Router-LSA with the Link State ID 0, and originate a new Intra-Area-Prefix-LSA when a link becomes a transit link. Then run `Rfc5340IntraAreaPrefixLsa`.
6. **Gaps 2 and 3**: decide on an adjacency as RFC 2328 §10.4 says, and let the Backup Designated Router flood to FF02::5. Then run `Rfc5340AdjacencyBroadcast` and `Rfc5340FloodingAcknowledgment`, and the fingerprint tests of the OSPFv3 examples.
7. Write the checks of the 20 `owed` statements of [`coverage.md`](coverage.md#the-coverage-debt-the-checks-this-pass-owes).
8. Start level 3: crafted packets, and interfaces, prefixes and neighbors that come or go.

Every repair changes the packets of the OSPFv3 examples, so their fingerprints change in the same change.
