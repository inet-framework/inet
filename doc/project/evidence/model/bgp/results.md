# BGP-4 — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/bgp/checks.md), [features.md](../../protocol/bgp/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the BGP-4 level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 14:02 +0100
- INET: branch `topic/standards-tests-bgp-level2`, commit `3df7df20cb`, tree clean
- Trees: src `23691e83dc`, tests/protocol `fe6ce69a9d`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/bgp$'`

16 tests: 7 PASS, 9 FAIL, 2 of them declared expected.

## Verdicts

One row per test, one test per check. The check sections are in [`checks/`](../../protocol/bgp/checks); the statements are those of the `Checks:` line of each section. Each test reads the BGP messages from the payload of the TCP segments, and puts the stream of each connection together again by the sequence numbers. Inside a test, a rule for every message is collected first and judged at the end, so the report of a failure names every observation that failed. Where an observation would judge the statements of several fields, it is divided, so that one wrong field does not hide the verdict of another.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc4271MessageHeader` | [The message header](../../protocol/bgp/checks/messages.md#the-message-header) | PASS | — |
| `Rfc4271OpenMessage` | [The OPEN message](../../protocol/bgp/checks/messages.md#the-open-message) | FAIL at observation 7 | defect, [gap 1](#gap-1-defect--a-speaker-gives-each-session-the-address-of-its-interface-as-bgp-identifier) |
| `Rfc4271UpdateMessage` | [The UPDATE message](../../protocol/bgp/checks/messages.md#the-update-message) | PASS | — |
| `Rfc4271Keepalive` | [The KEEPALIVE messages](../../protocol/bgp/checks/messages.md#the-keepalive-messages) | FAIL at observation 2 | defect, [gap 2](#gap-2-defect--a-speaker-keeps-its-own-hold-time-and-sends-keepalive-messages-on-a-session-with-the-hold-time-0) |
| `Rfc4271TcpConnection` | [The TCP connection](../../protocol/bgp/checks/session.md#the-tcp-connection) | PASS | — |
| `Rfc4271OpenKeepaliveExchange` | [The exchange of OPEN and KEEPALIVE messages](../../protocol/bgp/checks/session.md#the-exchange-of-open-and-keepalive-messages) | PASS | — |
| `Rfc4271Collision` | [A connection collision](../../protocol/bgp/checks/session.md#a-connection-collision) | FAIL at observations 2, 3, 4 | defect, [gap 3](#gap-3-defect--a-connection-collision-closes-both-connections), [gap 4](#gap-4-defect--no-notification-message) |
| `Rfc4271MandatoryAttributes` | [The mandatory path attributes](../../protocol/bgp/checks/attributes.md#the-mandatory-path-attributes) | FAIL at observation 4 | defect, [gap 5](#gap-5-defect--the-path-attributes-are-not-in-ascending-order-of-type-code) |
| `Rfc4271AsPath` | [The AS path](../../protocol/bgp/checks/attributes.md#the-as-path) | FAIL at observation 2 | defect, [gap 6](#gap-6-defect--a-route-that-a-speaker-originates-has-its-own-as-number-in-the-as-path-toward-an-internal-peer) |
| `Rfc4271NextHop` | [The next hop](../../protocol/bgp/checks/attributes.md#the-next-hop) | FAIL at observations 2, 4, 6 | defect, [gap 7](#gap-7-defect--the-next-hop-of-a-route-that-a-speaker-originates-is-0000), [gap 8](#gap-8-defect--a-speaker-sends-to-an-external-peer-the-next-hop-of-an-internal-peer) |
| `Rfc4271LocalPref` | [The local preference](../../protocol/bgp/checks/attributes.md#the-local-preference) | PASS | — |
| `Rfc4271Routes` | [The routes of the autonomous systems](../../protocol/bgp/checks/routes.md#the-routes-of-the-autonomous-systems) | PASS | — |
| `Rfc4271OverlappingRoutes` | [Overlapping routes](../../protocol/bgp/checks/routes.md#overlapping-routes) | PASS | — |
| `Rfc8212DefaultPolicy` | [The default policy of an external session](../../protocol/bgp/checks/routes.md#the-default-policy-of-an-external-session) | FAIL at observations 2, 3, declared expected | unimplemented feature, [gap 10](#gap-10-unimplemented-feature--no-default-policy-for-an-external-session) |
| `Rfc4760Multiprotocol` | [Routes of another address family](../../protocol/bgp/checks/capabilities.md#routes-of-another-address-family) | FAIL at observation 5 | defect, [gap 8](#gap-8-defect--a-speaker-sends-to-an-external-peer-the-next-hop-of-an-internal-peer) |
| `Rfc6793FourOctetAs` | [The four-octet AS number capability](../../protocol/bgp/checks/capabilities.md#the-four-octet-as-number-capability) | FAIL at observation 2, declared expected | unimplemented feature, [gap 9](#gap-9-unimplemented-feature--no-four-octet-as-number-capability) |

## The class of every failure

Seven failures are of the class **defect** of [the guide](../../../guide/derive-tests-from-a-standard.md#the-class-of-a-failure-and-when-to-declare-it-expected): the model has code for the behavior and gets it wrong. The OPEN message carries a BGP Identifier, but each session of a speaker gets another one ([gap 1](#gap-1-defect--a-speaker-gives-each-session-the-address-of-its-interface-as-bgp-identifier)). The model has a Hold Time and a KeepaliveTimer, but it never uses the Hold Time of its peer ([gap 2](#gap-2-defect--a-speaker-keeps-its-own-hold-time-and-sends-keepalive-messages-on-a-session-with-the-hold-time-0)). The model names and does the collision detection of §6.8, but a collision closes both connections ([gap 3](#gap-3-defect--a-connection-collision-closes-both-connections)). The type code of the NOTIFICATION message and a send function exist, but the function is a bare `// TODO`, so the model sends no NOTIFICATION message ([gap 4](#gap-4-defect--no-notification-message)). The model sends the mandatory attributes, but not in ascending order of type code ([gap 5](#gap-5-defect--the-path-attributes-are-not-in-ascending-order-of-type-code)). The model builds the AS_PATH for each kind of peer, but a route that a speaker originates keeps its own AS number toward an internal peer ([gap 6](#gap-6-defect--a-route-that-a-speaker-originates-has-its-own-as-number-in-the-as-path-toward-an-internal-peer)). And the model chooses a next hop for each UPDATE message, but an originated route gets 0.0.0.0 ([gap 7](#gap-7-defect--the-next-hop-of-a-route-that-a-speaker-originates-is-0000)), and the choice reads the session of the event, not the session that the UPDATE message goes to ([gap 8](#gap-8-defect--a-speaker-sends-to-an-external-peer-the-next-hop-of-an-internal-peer)). None of these tests declares a result.

Gap 4 is a defect and not an unimplemented feature by the decision D4 of the wave: where a class, a field or a function for a BGP behavior exists, the model claims the behavior. The `__TODO` file says "NOTIFICATION message is not implemented", but the guide counts a bare `// TODO` as a promise, and a promise as a claim.

Two failures are an **unimplemented feature**: the model has no four-octet AS number capability ([gap 9](#gap-9-unimplemented-feature--no-four-octet-as-number-capability)), and no default policy for an external session ([gap 10](#gap-10-unimplemented-feature--no-default-policy-for-an-external-session)). The model does not claim RFC 6793 or RFC 8212, and no code exists for either behavior. Both tests declare `%# expected-result: FAIL` and name the reason in their description.

No failure of this run is a test error or a misread of the specification. The first runs found some, and the pass corrected the tool and the checks before this run:

- The helper that reads the BGP messages serialized the whole frame, and the declared Ethernet FCS after the payload has no serializer. The helper now stops at the length that the IP header gives.
- The stimulus of the collision check asked for the OPEN messages of both speakers on each connection. The model sends an OPEN message only on the connection that it opened, so no rule of the collision got a verdict. The stimulus now asks for an OPEN message on each connection.
- The observation of the connection that stays counted a connection that a speaker closed later. It now asks for a connection that stays open and carries KEEPALIVE or UPDATE messages.

## The model gaps

The code that each gap cites is that of this run, src `23691e83dc`. The paths are below `src/inet/routing/bgpv4/`.

### Gap 1 (defect) — a speaker gives each session the address of its interface as BGP Identifier

- **Test**: `Rfc4271OpenMessage`, observation 7: R2 sends the BGP Identifier 10.0.12.2 to R1 and 10.0.23.1 to R3. RFC 4271 §4.2 sets the BGP Identifier at startup, the same for every local interface and every peer. The other observations of the OPEN message held.
- **Statements**: RFC4271-OPEN-12.
- **The code**: `BgpSession::sendOpenMessage` sets the BGP Identifier to the local address of the socket of the session for IPv4, and to the router ID only for IPv6 ([`BgpSession.cc:165`](../../../../../src/inet/routing/bgpv4/BgpSession.cc)). The comment of the collision code depends on it: "The BGP Identifier is the connection's local address" ([`BgpRouter.cc:375-376`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). The parameter `routerId` exists, and its comment cites RFC 4271 ([`Bgp.ned:56`](../../../../../src/inet/routing/bgpv4/Bgp.ned)).
- **Scope**: every IPv4 speaker with more than one session. A peer that compares the BGP Identifiers of two sessions, for example in a collision or in the last step of the Decision Process, sees two speakers. Within the model, the collision code compares the same addresses, so the two ends agree.

### Gap 2 (defect) — a speaker keeps its own Hold Time and sends KEEPALIVE messages on a session with the Hold Time 0

- **Test**: `Rfc4271Keepalive`, observation 2: R3 proposes the Hold Time 0 in its OPEN message to R2, and R2 proposes 180 seconds. R2 sends a second KEEPALIVE message on L2 at 62.5 s. RFC 4271 §4.4 sends no periodic KEEPALIVE message when the negotiated Hold Time is 0. Observation 3 held: R3 and R4, with the Hold Time 0 of their own, send no periodic KEEPALIVE message.
- **Statements**: RFC4271-KA-5.
- **The code**: the Hold Time of a session is the configured value ([`BgpSession.cc:52`](../../../../../src/inet/routing/bgpv4/BgpSession.cc)). The Hold Time of the received OPEN message goes only to the log ([`BgpRouter.cc:1234`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). On the OPEN message of the peer, the FSM starts the KeepaliveTimer with no test of the Hold Time ([`BgpFsm.cc:315-322`](../../../../../src/inet/routing/bgpv4/BgpFsm.cc)), and in Established it restarts the timer while its own Hold Time is not 0 ([`BgpFsm.cc:535-537`](../../../../../src/inet/routing/bgpv4/BgpFsm.cc)). The comment "sets the HoldTimer according to the negotiated value" stands above code that has no negotiated value.
- **Scope**: every session whose two speakers have different Hold Times. With the Hold Time 0 on one side, the other side sends KEEPALIVE messages that the rule forbids. With two values above 0, the speaker with the larger value keeps a HoldTimer that is too long, and sends its KEEPALIVE messages too rarely for its peer: RFC4271-OPEN-6 is a timer rule of level 4.

### Gap 3 (defect) — a connection collision closes both connections

- **Test**: `Rfc4271Collision`. R2 and R3 open a connection to each other at the same time, at 2 s, and each sends its OPEN message on the connection that it opened. Observation 2: both connections close, and no session comes up on L2 before the end of the check. Observation 3: the connection that R3, with the higher BGP Identifier 10.0.23.2, opened carries no UPDATE message. RFC 4271 §6.8 keeps one connection, the one that the speaker with the higher BGP Identifier opened, and decides on the receipt of an OPEN message.
- **Statements**: RFC4271-COLL-1, COLL-4, FSMD-1, FSMD-12, COLL-3, COLL-8, COLL-9.
- **The code**: the model decides the collision when the TCP connection of the peer arrives, before an OPEN message ([`BgpRouter.cc:374-403`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). R3 wins and resets the connection of R2. R2 loses: it resets its own connection and moves its session to the connection of R3 ([`BgpRouter.cc:405-413`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). The session is in OpenSent, and it sent its OPEN message on its own connection, so it sends none on the connection of R3. It gets the OPEN message of R3 on that connection, and sends a KEEPALIVE message. R3, in OpenSent on the same connection, takes the KEEPALIVE message as an error and resets the connection ([`BgpFsm.cc:329-335`](../../../../../src/inet/routing/bgpv4/BgpFsm.cc), [`BgpFsm.cc:240-250`](../../../../../src/inet/routing/bgpv4/BgpFsm.cc)).
- **Scope**: every collision. The model does not make one by default: the second router of an external session starts 0.5 seconds later, by the parameter `ExternalPeerStartDelayOffset` ([`Bgp.ned:67`](../../../../../src/inet/routing/bgpv4/Bgp.ned)), so its first connection attempt meets no listener. With an offset of 0, the session comes up only after a retry.

### Gap 4 (defect) — no NOTIFICATION message

- **Test**: `Rfc4271Collision`, observation 4: R2 and R3 close the connections of the collision with a TCP reset, and send no NOTIFICATION message with the Error Code 6, Cease. RFC 4271 §6.8 closes the connection that loses with that NOTIFICATION message.
- **Statements**: RFC4271-COLL-12.
- **The code**: `BgpSession::sendNotificationMessage` is declared ([`BgpSession.h:88`](../../../../../src/inet/routing/bgpv4/BgpSession.h)) and defined with a bare `// TODO` and commented-out code ([`BgpSession.cc:323-338`](../../../../../src/inet/routing/bgpv4/BgpSession.cc)), and nothing calls it. The type code exists ([`BgpHeader.msg:41`](../../../../../src/inet/routing/bgpv4/bgpmessage/BgpHeader.msg)), but no message class. The collision code closes a connection with `abort()` ([`BgpRouter.cc:395`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc), [`BgpRouter.cc:411`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), and the error paths of the FSM keep the step as a comment: "TODO- sends the NOTIFICATION with the Error Code Finite State Machine Error" ([`BgpFsm.cc:245`](../../../../../src/inet/routing/bgpv4/BgpFsm.cc)).
- **Scope**: every error and every stop of a session. A peer learns of the error only from the TCP reset, without the Error Code and the Error Subcode. The checks of level 3 that expect a NOTIFICATION message will fail for this reason.

### Gap 5 (defect) — the path attributes are not in ascending order of type code

- **Test**: `Rfc4271MandatoryAttributes`, observation 4: the UPDATE messages of R3 on L2 hold the attributes in the order AS_PATH, NEXT_HOP, ORIGIN, the type codes 2 3 1. RFC 4271 §5 asks the sender to order the attributes by ascending type code. The other observations held: each UPDATE message with NLRI has ORIGIN, AS_PATH and NEXT_HOP once, with the correct flags.
- **Statements**: RFC4271-ATTR-15.
- **The code**: `BgpRouter::updateSendProcess` adds the attributes in the order AS_PATH ([`BgpRouter.cc:775`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), LOCAL_PREF toward an internal peer ([`BgpRouter.cc:803`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), NEXT_HOP ([`BgpRouter.cc:844`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)) and ORIGIN ([`BgpRouter.cc:848`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), and `BgpSession::sendUpdateMessage` writes them in that order ([`BgpSession.cc:213-217`](../../../../../src/inet/routing/bgpv4/BgpSession.cc)). For IPv6, ORIGIN comes after AS_PATH and LOCAL_PREF, and MP_REACH_NLRI last ([`BgpRouter.cc:824`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc), [`BgpRouter.cc:838`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)).
- **Scope**: every UPDATE message with NLRI. The rule has the keyword should, and RFC 4271 asks the receiver to accept any order, so a peer that follows the standard accepts these messages.

### Gap 6 (defect) — a route that a speaker originates has its own AS number in the AS path toward an internal peer

- **Test**: `Rfc4271AsPath`, observation 2: R1 originates N1 and sends it to its internal peer R2 with the AS_PATH (65001). RFC 4271 §5.1.2 gives an empty AS_PATH to internal peers for an originated route. The other observations held: toward an external peer, the speaker puts its own AS number first in an AS_SEQUENCE, and toward an internal peer it passes a learned AS_PATH unchanged.
- **Statements**: RFC4271-ASPATH-10.
- **The code**: `BgpRouter::addToAdvertiseList` puts the own AS number into the route entry of each network that the speaker originates ([`BgpRouter.cc:257`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). Toward an internal peer, `updateSendProcess` copies the AS path of the entry ([`BgpRouter.cc:796-800`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). Toward an external peer, it does not prepend the own AS number when it is already first ([`BgpRouter.cc:779-794`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), so there the result is correct.
- **Scope**: every route that a speaker originates, toward each internal peer. The internal peers see a path of length 1 where the rule gives 0, and they send the route on to external peers with the correct AS_PATH. The extra AS number changes the Decision Process of an internal peer that compares the lengths of two paths.

### Gap 7 (defect) — the next hop of a route that a speaker originates is 0.0.0.0

- **Test**: `Rfc4271NextHop`, observation 4: R1 originates N1 and sends it to its internal peer R2 with the NEXT_HOP 0.0.0.0. RFC 4271 §5.1.3 gives the address of the interface through which the network is reachable, or the own address of the speaker; that is 10.0.12.1 on L1. Observation 6: 0.0.0.0 is not the address of a router. Observation 2 shows the result two hops later: R2 sends N1 to its external peer R3 with the NEXT_HOP 0.0.0.0.
- **Statements**: RFC4271-NHOP-3, NHOP-4, UPD-45, and NHOP-8 with [gap 8](#gap-8-defect--a-speaker-sends-to-an-external-peer-the-next-hop-of-an-internal-peer).
- **The code**: the route entry of an originated network comes from the connected route of the routing table ([`BgpRouter.cc:256`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), which has no gateway. Toward an internal peer, `updateSendProcess` takes the next hop of the entry ([`BgpRouter.cc:810-812`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)) and writes it into NEXT_HOP ([`BgpRouter.cc:845`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). For IPv6, the code replaces an unspecified next hop with the own address on the link ([`BgpRouter.cc:819-820`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), with the comment "a router uses itself as the next hop for the networks it originates"; the IPv4 path has no such step.
- **Scope**: every IPv4 network that a speaker originates, toward internal peers, and from them on. The model takes the unspecified next hop as reachable ([`BgpRouter.cc:1445-1446`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), and installs the route with the interface of the session and no gateway ([`BgpRouter.cc:1001`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc), [`BgpRouter.cc:1016-1018`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). A router then sends the datagrams for the network to their destination address on that link. The next router answers the ARP request by proxy ARP, which INET enables on every interface by default ([`Arp.ned:45`](../../../../../src/inet/networklayer/arp/ipv4/Arp.ned)), so the datagrams of H4 to H1 arrive. Without proxy ARP, R3 gets no answer to its ARP request for H1 on L2.

### Gap 8 (defect) — a speaker sends to an external peer the next hop of an internal peer

- **Test**: `Rfc4760Multiprotocol`, observation 5: R2 sends 2001:db8:1::/64, which it got from R1, to its external peer R3 with the next hop 2001:db8:12::1, the address of R1. RFC 4271 §5.1.3, which RFC 4760 §3 applies to MP_REACH_NLRI, gives the address of the interface of the connection to a one-hop external peer: 2001:db8:23::1. `Rfc4271NextHop`, observation 2: the IPv4 NEXT_HOP of the same route is 0.0.0.0, the value that R2 got from R1 ([gap 7](#gap-7-defect--the-next-hop-of-a-route-that-a-speaker-originates-is-0000)).
- **Statements**: RFC4760-MPREACH-17, RFC4271-NHOP-8.
- **The code**: `updateSendProcess` takes the type of the session that it gets as `sessionIndex` ([`BgpRouter.cc:756`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), and uses the own address on the link only when that session is external, or when `nextHopSelf` is set ([`BgpRouter.cc:810-812`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). For a new route, `sessionIndex` is the session that the route came from ([`BgpRouter.cc:1034`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). When a session comes up, it is the new session itself, the one that the UPDATE messages go to ([`BgpFsm.cc:458-472`](../../../../../src/inet/routing/bgpv4/BgpFsm.cc), [`BgpSession.h:125`](../../../../../src/inet/routing/bgpv4/BgpSession.h)). So the next hop depends on which came first, the route or the session. R2 got the route of R1 after its session to R3 was up, and sends the next hop of R1 to R3. The type of the session that the UPDATE message goes to decides the AS_PATH a few lines above ([`BgpRouter.cc:779`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), but not the next hop.
- **Scope**: every route that a speaker gets from an internal peer while its session to an external peer is up: the external peer gets the next hop that the internal peer sent, an address that is not on a common link with it. The same choice gives the opposite error for a route from an external peer that arrives while a session to an internal peer is up: the internal peer gets the own address of the speaker, where RFC4271-NHOP-2 keeps the NEXT_HOP unchanged. In this run, R2 got the routes of R3 before its session to R1 came up, so observation 3 of `Rfc4271NextHop`, the check of NHOP-2, held.

### Gap 9 (unimplemented feature) — no four-octet AS number capability

- **Test**: `Rfc6793FourOctetAs`, observation 2: the OPEN messages of R1 hold no capability with the code 65. RFC 6793 §4.1 makes a speaker that supports four-octet AS numbers advertise the capability with its AS number. The test declares `%# expected-result: FAIL`.
- **Statements**: RFC6793-AS4NEW-1, AS4NEW-2.
- **The code**: no code names the capability. The AS number is an `unsigned short` ([`BgpCommon.h:21`](../../../../../src/inet/routing/bgpv4/BgpCommon.h)), and the AS fields of the messages have two octets ([`BgpHeader.msg:31,128,225`](../../../../../src/inet/routing/bgpv4/bgpmessage/BgpHeader.msg)). Part 1 of [`conformance.md`](conformance.md#part-1--the-claims) records that nothing names RFC 6793.
- **Scope**: every session with a speaker that sends four-octet AS numbers. The model can talk to it only with two-octet AS numbers, as an OLD speaker of RFC 6793, without AS4_PATH.

### Gap 10 (unimplemented feature) — no default policy for an external session

- **Test**: `Rfc8212DefaultPolicy`. The mockup has no deny rule. Observation 2: R2 sends N1 to its external peer R3. Observation 3: R2 sends N3, which it got from its external peer R3, to R1. RFC 8212 §3 makes the routes of an external peer ineligible, and sends no route to an external peer, when no explicit policy is applied. The test declares `%# expected-result: FAIL`.
- **Statements**: RFC8212-EBGP-3, EBGP-2.
- **The code**: the configuration has deny rules only: `DenyRouteIN`, `DenyRouteOUT`, `DenyASIN` and `DenyASOUT` ([`BgpRouter.cc:266-292`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). The Decision Process drops a route only when a deny rule names it ([`BgpRouter.cc:705`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)), and the update-send process the same ([`BgpRouter.cc:742`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). With no rule, every route passes.
- **Scope**: every external session. The checks of RFC 4271 take this default as the explicit policy of the mockup, which accepts and advertises every route.

## What the model does well

Every check of these behaviors passed:

- **The TCP connection**: each speaker connects to TCP port 179 of its peer and listens on port 179.
- **The message header**: the Marker of all ones, a Length from 19 to 4096 that agrees with the message, and a known Type.
- **The OPEN message**: the Version 4, the AS number of the sender, a Hold Time of 0 or at least 3 seconds, and an Optional Parameters Length that agrees with the parameters.
- **The UPDATE message**: the Withdrawn Routes Length, the Total Path Attribute Length, and the prefixes in the fewest octets.
- **The exchange of OPEN and KEEPALIVE messages**: an OPEN message first, a KEEPALIVE message as the answer, and UPDATE messages only in Established.
- **The routes**: each autonomous system gets the routes of the others, and the data of H1 reach H4; overlapping routes, a /16 and a /24, both go on.
- **LOCAL_PREF**: in each UPDATE message to an internal peer, and in none to an external peer.
- **The IPv6 routes**: the multiprotocol capability with AFI 2 and SAFI 1 in the OPEN message, and MP_REACH_NLRI with a next hop of 16 octets.

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **An internal session waits for the external sessions.** R2 accepts the TCP connection of R1 at 6 s, resets it at 7 s, and opens its own connection later. The model confirms an internal connection only when every external session of the speaker is up ([`BgpRouter.cc:501-505`](../../../../../src/inet/routing/bgpv4/BgpRouter.cc)). RFC 4271 has no such rule; a check of it is a level 3 check of a connection that fails.
- **Each prefix is in an UPDATE message of its own.** RFC 4271 lets one UPDATE message carry several prefixes with the same attributes. The rule has no keyword, so no check fails on it.
- **The IPv6 sessions do better than the IPv4 sessions.** The BGP Identifier of an IPv6 speaker is the router ID, the same on each session, and the next hop of an originated IPv6 route is the own address. [gap 1](#gap-1-defect--a-speaker-gives-each-session-the-address-of-its-interface-as-bgp-identifier) and [gap 7](#gap-7-defect--the-next-hop-of-a-route-that-a-speaker-originates-is-0000) are of the IPv4 code only.
- **The parameter `ExternalPeerStartDelayOffset` hides [gap 3](#gap-3-defect--a-connection-collision-closes-both-connections).** Its default of 0.5 seconds keeps the two routers of an external session from a collision.

## Sharpening candidates for the next pass

- Write the checks of the 31 `owed` statements: two paths to one destination, a third speaker in one autonomous system, a multihop external session and a third-party next hop, and the routes of OSPF or RIP.
- After the repair of [gap 4](#gap-4-defect--no-notification-message), the checks of level 3 can expect the NOTIFICATION messages and their Error Codes.
- At level 3, the faults of the closing list: a crafted or changed message, a route that changes, a session that stops, and a connection that fails.
- At level 4, the Hold Time of RFC4271-OPEN-6, the KeepaliveTimer and the ConnectRetryTimer.
