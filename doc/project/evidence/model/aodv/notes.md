# AODV — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the gaps, the traps of the mockup and of the tools, and the repairs in the order to do them.

The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). What follows is what AODV added, in one pass: level 2 on 2026-10-29, over RFC 3561 and RFC 5148. The gaps themselves are in [`results.md`](results.md#the-model-gaps). The paths below are in `src/inet/routing/aodv/`.

## Model quirks

### The route to the neighbor is also a route through the neighbor

The route entry of a neighbor has the neighbor as its next hop. So a loop over "the routes whose next hop is the lost neighbor" finds the route to the neighbor too, and `handleLinkBreakSendRERR` lists the neighbor once by itself and once by its route (`Aodv.cc:1140-1171`). A repair of gap 1 must skip the route of the neighbor in the loop, or skip the first entry.

### Only a node that forwards a RREP sends a RREP-ACK

`sendRREP` sets the A flag when the originator is one hop away (`Aodv.cc:421-432`), but only the branch of `handleRREP` that forwards the RREP answers the A flag (`Aodv.cc:736-740`). So every RREP with the A flag goes to a node that never answers it, and the sender puts the originator on its blacklist when its timer expires (`Aodv.cc:1742-1754`). The blacklist then drops the RREQs of the originator for `blacklistTimeout`, which a check of level 3 can see.

### The TTL of a new search is computed and then dropped

`ensureRouteForDatagram` passes the hop count of the invalid route plus `ttlIncrement` (`Aodv.cc:291-292`), but `sendRREQ` uses the argument only when a wait timer exists (`Aodv.cc:370-374`). The timer of the old discovery is gone, so a new discovery always starts at `ttlStart` (`Aodv.cc:387-394`). The later TTLs are correct: they grow from the TTL before them.

### A forwarder always clears the U flag

`handleRREQ` clears the U flag of every RREQ that it forwards (`Aodv.cc:1039`), also when it knows no sequence number of the destination. The destination and the intermediate nodes of the model compare the sequence number so that a 0 has no effect, so the gap shows only on the air.

### The gratuitous RREP takes the expiry time, not the remaining time

`createGratuitousRREP` copies `getLifeTime()` of the route entry, which is an absolute simulation time, into the Lifetime (`Aodv.cc:609`). The RREP of an intermediate node subtracts the current time (`Aodv.cc:573`). The two functions sit next to each other; a repair can copy the subtraction.

### The RERR of a link break ignores the precursor lists

The route entries keep precursor lists (`AodvRouteData.h:21`), and `handleRERR` reads them to decide whether to send a RERR of its own (`Aodv.cc:1254`). But `handleLinkBreakSendRERR` always broadcasts (`Aodv.cc:1194-1195`), and `sendRERRWhenNoRouteToForward` too, with a `// TODO` (`Aodv.cc:1676`). So a check that a RERR goes only to the precursors fails, while the check that a node without precursors sends no RERR passes.

### The originator increments its sequence number for each RREQ

Each attempt of one route discovery has a new Originator Sequence Number as well as a new RREQ ID. RFC 3561 asks for one increment before a route discovery; the extra increments are not forbidden, so no check fails on them.

## Scenario quirks

### A unit disk radio and an acknowledging link layer give a clean chain

The mockup uses a radio with a fixed range of 250 m and no interference, and a link layer that acknowledges each unicast frame. So each node reaches only its neighbors in the chain, every frame in range arrives, and a frame without an acknowledgment is a link break. Without Hello messages, which are level 4, the link layer is how a node detects a link break.

### A node that moves out of range breaks a link without a fault

C moves at 25 m/s at a right angle to the chain, so it leaves the range of B and D at 6 seconds. In the check of a new route, the constraint area of C ends at 420 m, so C turns back and is again in range at 11.6 seconds. No node stops, so the checks stay at level 2.

### Two frames at the same instant are a collision

When the applications of A and E send at the same instant, B receives one frame and loses the other, and the sender of the lost frame reports a link break. The checks with E start its application at 5.5 seconds, between the datagrams of A.

### The lines of a scenario go first

The first line of an ini file that matches a parameter wins, so the lines that a scenario adds come before the common lines. And `**.mobility` also matches the mobility submodule of each antenna, which then has no position: the common lines name `*.*.mobility`.

## Tooling quirks

### The tester sees no signal of an application

The tester subscribes to the packet signals of the protocol layers, not to `packetSent` of an application; see the shared quirk [the tester sees only the packet signals of the protocol layers](../ipv4/notes.md#the-tester-sees-only-the-packet-signals-of-the-protocol-layers). The tests take the datagrams of A where UDP sends them to IP, before the IP layer holds them for a route, and the last step judges on the first one after the end of the procedure.

### The AODV messages are in the UDP payload

`AodvChecks.h` serializes the payload of each UDP datagram to or from port 654, up to the length that the IP header gives, and decodes it by RFC 3561 §5. The flags and the reserved bits share octets, so a check that reads a field reads its bits from the octets, not from the chunk.

### The ledger reads the statements of a test from its steps

`gen-aodv-ledger.py` takes the statements of each observation from the `judge(k, "...")` steps of the test file. A covered statement of a failing test takes its FAIL, unless an observation that held decides it. So a covered statement belongs to the check whose observation shows it: the reverse route of a RREQ is a covered statement of the reply of the destination, which uses it, not of the processing of a RREQ.

### The exploration test

`mkexplore.py <scenario> [until]` writes `tests/protocol/aodv/ZzExplore.test`, which prints every AODV message and every data datagram that a node sends, decoded from the octets; `explore.sh` runs it. The scenarios are `base`, `move`, `bounce`, `neighbor`, `unreach`, `burst`, `second`, `grat2` and `donly2`. Never commit it, and delete it after use: a clean tree is the condition of the run record.

### The worktree takes the build of a pass with the same src tree

Every pass of wave 2 starts at the same commit, so the `src/` trees are the same. `/var/tmp/claude-wave2/clone-build.sh` gives a new worktree the build of an earlier one, and the run record names it.

## Follow-ups, in the order I would do them

1. **Gap 1**: list each unreachable destination once. Then run `Rfc3561RerrMessage`.
2. **Gap 6**: send the RERR of a link break to the precursors, by unicast when there is one. Then run `Rfc3561RouteError`, and check that the RERR still reaches every node that uses the lost routes.
3. **Gap 2**: send a RREP-ACK from the originator too. Then run `Rfc3561RrepAck`, and a check of level 3 that the blacklist stays empty.
4. **Gap 3**: start a new discovery for an invalid route at its hop count plus TTL_INCREMENT. Then run `Rfc3561NewRouteAfterLoss`.
5. **Gaps 4 and 5**: keep the U flag when the forwarder knows no sequence number, and give the gratuitous RREP the remaining lifetime. Then run `Rfc3561RreqProcessing` and `Rfc3561GratuitousRrep`.
6. Write the checks of the 2 `owed` statements of [`coverage.md`](coverage.md#the-coverage-debt-the-checks-this-pass-owes): a mockup with two paths of different lengths.
7. Start level 3: crafted messages with old or wrapped sequence numbers, a data packet without a route, and a link that works in one direction only.

Every repair changes the messages of the AODV examples, so their fingerprints change in the same change.
