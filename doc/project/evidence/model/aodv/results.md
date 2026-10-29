# AODV — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/aodv/checks.md), [features.md](../../protocol/aodv/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the AODV level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 14:46 +0100
- INET: branch `topic/standards-tests-aodv-level2`, commit `4aecd631a1`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9b359ab57b`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned through the BGP pass; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/aodv$'`

15 tests: 9 PASS, 6 FAIL, none declared expected.

## Verdicts

One row per test, one test per check. The check sections are in [`checks/`](../../protocol/aodv/checks); the statements are those of the `Checks:` line of each section. Each test reads the AODV messages from the UDP payload of the datagrams that each node sends. Inside a test, a rule for every message is collected first and judged at the end, so the report of a failure names every observation that failed. Where an observation would judge the statements of several fields, it is divided, so that one wrong field does not hide the verdict of another.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc3561RreqMessage` | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | PASS | — |
| `Rfc3561RrepMessage` | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | PASS | — |
| `Rfc3561RerrMessage` | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | FAIL at observation 4 | defect, [gap 1](#gap-1-defect--a-rerr-names-the-unreachable-neighbor-twice) |
| `Rfc3561RrepAck` | [The RREP-ACK message](../../protocol/aodv/checks/messages.md#the-rrep-ack-message) | FAIL at observation 2 | defect, [gap 2](#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag) |
| `Rfc3561RreqOrigination` | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | PASS | — |
| `Rfc3561ExpandingRingSearch` | [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | PASS | — |
| `Rfc3561NewRouteAfterLoss` | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | FAIL at observation 2 | defect, [gap 3](#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search) |
| `Rfc3561RreqProcessing` | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | FAIL at observation 7 | defect, [gap 4](#gap-4-defect--a-forwarded-rreq-loses-the-u-flag) |
| `Rfc3561DataBuffer` | [The buffer of data packets](../../protocol/aodv/checks/discovery.md#the-buffer-of-data-packets) | PASS | — |
| `Rfc3561DestinationReply` | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | PASS | — |
| `Rfc3561RrepProcessing` | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | PASS | — |
| `Rfc3561IntermediateReply` | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | PASS | — |
| `Rfc3561DestinationOnly` | [The destination only flag](../../protocol/aodv/checks/replies.md#the-destination-only-flag) | PASS | — |
| `Rfc3561GratuitousRrep` | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | FAIL at observation 8 | defect, [gap 5](#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route) |
| `Rfc3561RouteError` | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | FAIL at observation 5 | defect, [gap 6](#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it) |

## The class of every failure

All six failures are of the class **defect** of [the guide](../../../guide/derive-tests-from-a-standard.md#the-class-of-a-failure-and-when-to-declare-it-expected): the model has code for the behavior and gets it wrong. The model lists the unreachable destinations of a link break, but it lists the neighbor twice ([gap 1](#gap-1-defect--a-rerr-names-the-unreachable-neighbor-twice)). It sets the A flag of a RREP and has a RREP-ACK message, but the originator of the RREQ never sends one ([gap 2](#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag)). It computes the TTL of a new search from the last hop count, but drops the value ([gap 3](#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search)). It forwards a RREQ by the rules of §6.5, but always clears the U flag ([gap 4](#gap-4-defect--a-forwarded-rreq-loses-the-u-flag)). It builds a gratuitous RREP, but gives it the absolute expiry time as Lifetime ([gap 5](#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route)). And it keeps a precursor list for each route, but sends a RERR of a link break by broadcast in every case ([gap 6](#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it)). None of these tests declares a result.

No failure is an unimplemented feature: each failing rule has code in the model. Part 1 of [`conformance.md`](conformance.md#part-1--the-claims) records the bare `// TODO` comments of local repair, the actions after reboot and several interfaces, which this pass does not test: the standards map puts them at level 5.

No failure of this run is a test error or a misread of the specification. The first runs found some, and the pass corrected the tool and the checks before this run:

- The tester sees only the packet signals of the protocol layers, so a step on the signal of an application never matched. The tests take the datagrams of A where UDP sends them to IP.
- The ini line of a scenario came after the common lines, and the first line that matches a parameter wins, so the node that was to move did not move. The lines of a scenario now come first.
- The reverse route that a node creates from a RREQ was a covered statement of the check of the processing of a RREQ, which fails at the U flag. The reply of the destination uses that reverse route, so its check now covers the statement.

## The model gaps

The code that each gap cites is that of this run, src `23691e83dc`. The paths are below `src/inet/routing/aodv/`.

### Gap 1 (defect) — a RERR names the unreachable neighbor twice

- **Test**: `Rfc3561RerrMessage`, observation 4: the RERR of B at 6.10 s, after C left, has the DestCount 3, and its list holds C, 10.0.0.3, twice and D, 10.0.0.4, once. RFC 3561 §5.3 makes the DestCount the number of unreachable destinations in the message. Observation 5 held: the destinations are C and D, and the check of the route error, which compares sets, passes its observation 3.
- **Statements**: RFC3561-RERR-4.
- **The code**: `Aodv::handleLinkBreakSendRERR` first adds the unreachable neighbor when its route is active ([`Aodv.cc:1140-1145`](../../../../../src/inet/routing/aodv/Aodv.cc)). Then it adds every active route whose next hop is the neighbor ([`Aodv.cc:1152-1171`](../../../../../src/inet/routing/aodv/Aodv.cc)). The route to the neighbor itself has the neighbor as next hop, so the loop adds it a second time.
- **Scope**: every RERR of a link break. A receiver that counts the destinations by the DestCount reads one pair too many; the model itself processes the pairs one by one, so the effect inside the model is only a longer message.

### Gap 2 (defect) — the originator of a RREQ does not acknowledge a RREP with the A flag

- **Test**: `Rfc3561RrepAck`, observation 2: A needs a route to B, its neighbor. B answers with a RREP with the A flag set at 1.003 s, and A sends no RREP-ACK. RFC 3561 §5.4 makes a node send a RREP-ACK in response to a RREP with the A flag.
- **Statements**: RFC3561-RACK-1, RREP-3.
- **The code**: `Aodv::sendRREP` sets the A flag when the next hop of the RREP is the originator itself, one hop away ([`Aodv.cc:421-432`](../../../../../src/inet/routing/aodv/Aodv.cc)). `Aodv::handleRREP` sends a RREP-ACK only in the branch of a node that forwards the RREP ([`Aodv.cc:736-740`](../../../../../src/inet/routing/aodv/Aodv.cc)). The branch of the originator completes the route discovery and sends nothing ([`Aodv.cc:765-776`](../../../../../src/inet/routing/aodv/Aodv.cc)). So the only RREPs with the A flag go to the only nodes that do not acknowledge them.
- **Scope**: every RREP of a node that is one hop from the originator: the destination or an intermediate node next to it. The sender waits for the RREP-ACK, then puts the originator on its blacklist and ignores its RREQs for a time ([`Aodv.cc:1742-1754`](../../../../../src/inet/routing/aodv/Aodv.cc)), which is a level 3 effect.

### Gap 3 (defect) — the first RREQ after a route loss has the TTL of a new search

- **Test**: `Rfc3561NewRouteAfterLoss`, observation 2: after the RERR of B for D, the first RREQ of A for D has the IP TTL 2, TTL_START. RFC 3561 §6.4 gives the last hop count to the destination plus TTL_INCREMENT: 3 + 2 = 5. Observations 3 to 5 held: the TTL grows by TTL_INCREMENT after it, the RREQ carries the sequence number of D from the RERR, and D answers with that sequence number.
- **Statements**: RFC3561-DISS-9.
- **The code**: for a route that is not active, `Aodv::ensureRouteForDatagram` computes the TTL of §6.4, the hop count plus `ttlIncrement` ([`Aodv.cc:291-292`](../../../../../src/inet/routing/aodv/Aodv.cc)). `Aodv::sendRREQ` uses that value only when a wait timer of an earlier discovery exists ([`Aodv.cc:370-374`](../../../../../src/inet/routing/aodv/Aodv.cc)). A new discovery has no timer, so the code sets `ttlStart` ([`Aodv.cc:387-394`](../../../../../src/inet/routing/aodv/Aodv.cc)).
- **Scope**: every route discovery after a route loss. The first RREQ does not reach a destination more than TTL_START hops away, so the discovery needs one or more extra rounds of the expanding ring search.

### Gap 4 (defect) — a forwarded RREQ loses the U flag

- **Test**: `Rfc3561RreqProcessing`, observation 7: B forwards the first RREQ of A, which has the U flag, without the U flag, and B knows no sequence number of D. RFC 3561 §6.5 changes the TTL, the Hop Count and the Destination Sequence Number of a forwarded RREQ, and the U flag tells that the destination sequence number is unknown (§5.1). The other observations of the forwarding held.
- **Statements**: RFC3561-RREQ-6.
- **The code**: `Aodv::handleRREQ` sets the Destination Sequence Number of the RREQ to the larger of the two values when the node has a route to the destination, and then clears the U flag in every case ([`Aodv.cc:1037-1039`](../../../../../src/inet/routing/aodv/Aodv.cc)).
- **Scope**: every forwarded RREQ for a destination that no node on the way knows. The nodes after the first hop see the Destination Sequence Number 0 as a known value. In the model, the destination and the intermediate nodes compare it so that the effect is small, but another implementation can take 0 for a valid sequence number.

### Gap 5 (defect) — the Lifetime of a gratuitous RREP is the absolute expiry time of the route

- **Test**: `Rfc3561GratuitousRrep`, observation 8: the gratuitous RREP that B sends toward D at 5.505 s has the Lifetime 11024 ms. That is the time at which the route of B to E expires, 11.024 s. The remaining lifetime of that route is 5520 ms. The other fields of the gratuitous RREP held.
- **Statements**: RFC3561-GRAT-7.
- **The code**: `Aodv::createGratuitousRREP` copies the expiry time of the route entry into the Lifetime ([`Aodv.cc:609`](../../../../../src/inet/routing/aodv/Aodv.cc)). The RREP of an intermediate node subtracts the current time ([`Aodv.cc:573`](../../../../../src/inet/routing/aodv/Aodv.cc)), as the text says.
- **Scope**: every gratuitous RREP. The destination keeps its route to the originator for the simulation time at which the route of the intermediate node expires, counted from now: too long by the time of the sending, 5.5 s in the check.

### Gap 6 (defect) — a RERR is a broadcast also when only one neighbor needs it

- **Test**: `Rfc3561RouteError`, observation 5: B sends its RERR to 255.255.255.255 with the IP TTL 1, and A is the only neighbor in the precursor lists of C and D. RFC 3561 §6.11 sends the RERR to the neighbors in the precursor lists, by unicast when only one neighbor needs it. The other observations held: the RERR comes after the first datagram that B cannot deliver, names C and D, increments the sequence number of D, and A starts a new route discovery and sends no RERR.
- **Statements**: RFC3561-ERR-14, ERR-15.
- **The code**: the route entries keep a precursor list ([`AodvRouteData.h:21`](../../../../../src/inet/routing/aodv/AodvRouteData.h)), and the processing of a received RERR reads it ([`Aodv.cc:1254`](../../../../../src/inet/routing/aodv/Aodv.cc)). But `Aodv::handleLinkBreakSendRERR` quotes the rule of §6.11 in a comment, and then broadcasts the RERR in every case ([`Aodv.cc:1194-1195`](../../../../../src/inet/routing/aodv/Aodv.cc)). The RERR for a data packet without a route has the same broadcast, with the comment "TODO unicast if there exists a route to the source" ([`Aodv.cc:1676`](../../../../../src/inet/routing/aodv/Aodv.cc)).
- **Scope**: every RERR of a link break. Every neighbor receives the RERR, also the neighbors that do not use the lost routes. A neighbor without an active route through the sender ignores it, so the routes stay correct.

## What the model does well

Every check of these behaviors passed:

- **The RREQ and the RREP messages**: the formats of §5.1 and §5.2, with the UDP port 654, the Type, the reserved bits, the Hop Count and the addresses.
- **The origination of a RREQ**: a broadcast when the first datagram comes, the U flag without a known sequence number, the Hop Count 0, the RREQ ID and the own sequence number incremented for each RREQ.
- **The expanding ring search**: the IP TTLs TTL_START, plus TTL_INCREMENT up to TTL_THRESHOLD, and then NET_DIAMETER.
- **The processing of a RREQ**: one copy of each RREQ, to 255.255.255.255, with the IP TTL less by one and the Hop Count plus one, and no copy of a RREQ with the IP TTL 1.
- **The buffer of data packets**: the datagrams that wait for a route arrive in the order of their sends.
- **The replies**: the RREP of the destination, with the Hop Count 0 and the Lifetime MY_ROUTE_TIMEOUT, back along the reverse route; the RREP of an intermediate node, with its known sequence number, hop count and remaining lifetime; the D flag, which keeps the intermediate node from an answer; and the gratuitous RREP, in all fields but the Lifetime.
- **The processing of a RREP**: a copy toward the originator with the Hop Count plus one, and the data on the forward route.

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **The A flag sends the originator to the blacklist.** The sender of a RREP with the A flag gets no RREP-ACK ([gap 2](#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag)), and its timer puts the originator on its blacklist ([`Aodv.cc:1742-1754`](../../../../../src/inet/routing/aodv/Aodv.cc)). A check of the blacklist is level 3.
- **Two frames at the same instant break a link.** In an early exploration, the applications of A and E sent at the same time, one frame got no acknowledgment, and A sent a RERR for a link that works. The checks start E at 5.5 seconds for this reason.
- **A RREP that a node unicasts has the IP TTL 255, and one that it forwards the IP TTL 100.** RFC 3561 gives no TTL for a RREP, so no check fails on it.
- **The originator increments its sequence number for each RREQ of one discovery.** The text asks for an increment before a route discovery; more increments are not forbidden.

## Sharpening candidates for the next pass

- Write the checks of the 2 `owed` statements: a mockup with two paths of different lengths to one destination.
- At level 3, the crafted messages with old or wrapped sequence numbers, the data packet without a route, and the link that works in one direction only.
- At level 4, the waits for a RREP and their binary exponential backoff, the lifetimes of the routes, the rate limits, and the jitter of RFC 5148.
