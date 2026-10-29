# BGP-4 — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the gaps, the traps of the mockup and of the tools, and the repairs in the order to do them.

The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). What follows is what BGP-4 added, in one pass: level 2 on 2026-10-29, over RFC 4271, RFC 4760, RFC 5492, RFC 6793 and RFC 8212. The gaps themselves are in [`results.md`](results.md#the-model-gaps). The paths below are in `src/inet/routing/bgpv4/`.

## Model quirks

### The BGP Identifier is the address of the connection, and the collision code depends on it

For IPv4, `sendOpenMessage` writes the local address of the socket as BGP Identifier (`BgpSession.cc:165`). The collision code compares the same addresses: the interface address of an external session, or the internal address, against the address of the peer (`BgpRouter.cc:384-389`). So the two ends of a collision agree, and the gap stays invisible inside the model. A repair of gap 1 must change the comparison in the same change. With the router ID in the OPEN message, a speaker knows the identifier of its peer only from that message, so the decision moves to the receipt of the OPEN message, which is also the repair of gap 3.

### The Hold Time of the peer goes only to the log

A session keeps its configured Hold Time (`BgpSession.cc:52`), and the Hold Time of the received OPEN message goes only to `EV_INFO` (`BgpRouter.cc:1234`). The comment "sets the HoldTimer according to the negotiated value" stands above code that has no negotiated value (`BgpFsm.cc:323`). The level 4 checks of the HoldTimer and of the KeepaliveTimer will fail for the same reason.

### The collision is decided when the TCP connection arrives

The model compares the identifiers when the connection of the peer arrives, before an OPEN message, and keeps the connection of the speaker with the higher address (`BgpRouter.cc:374-413`). The speaker that loses moves its session to the connection of its peer, but its OPEN message went on its own connection, so the new connection carries none. Its peer stays in OpenSent on that connection, takes the KEEPALIVE message as an error, and resets the connection.

### An FSM error is a TCP reset

Each error path of the Finite State Machine keeps the NOTIFICATION message as a comment, "TODO- sends the NOTIFICATION with the Error Code Finite State Machine Error", and then aborts the TCP connection (`BgpFsm.cc:240-250`). A KEEPALIVE message in OpenSent takes this path (`BgpFsm.cc:329-335`). A peer sees only the reset.

### The next hop reads the session of the event

`updateSendProcess` chooses the next hop by the type of the session that it gets as `sessionIndex` (`BgpRouter.cc:756`, `810-812`). For a new route, that is the session that the route came from (`BgpRouter.cc:1034`). When a session comes up, it is the new session itself (`BgpFsm.cc:458-472`, `BgpSession.h:125`). So the next hop of one route can differ with the order of the events. The AS_PATH reads the session that the message goes to, a few lines above (`BgpRouter.cc:779`), and is correct.

### The IPv6 code does what the IPv4 code does not

For IPv6, the BGP Identifier is the router ID (`BgpSession.cc:165`), and an unspecified next hop becomes the own address on the link (`BgpRouter.cc:819-820`). The IPv4 code has neither step. A repair of gaps 1 and 7 can follow the IPv6 code.

### A route with the next hop 0.0.0.0 works by proxy ARP

The model takes an unspecified next hop as reachable (`BgpRouter.cc:1445-1446`), and installs the route with the interface of the session and no gateway (`BgpRouter.cc:1001`, `1016-1018`). The router then sends the datagrams for the route on that link to their destination address. The next router answers by proxy ARP, which INET enables on every interface by default (`src/inet/networklayer/arp/ipv4/Arp.ned:45`). So the routes of the check pass despite gap 7. A mockup without proxy ARP shows the effect of gap 7 on the datagrams.

### An internal session waits for the external sessions

The model confirms the TCP connection of an internal session only when every external session of the speaker is up (`BgpRouter.cc:501-505`). In the mockup, R2 accepts the connection of R1 at 6 s, resets it at 7 s, and opens its own connection later. RFC 4271 has no such rule. It changes the order of the events, and with it the next hop of gap 8.

## Scenario quirks

### An external session starts with an offset, so a collision needs the offset 0

An external session starts at `startDelay` plus its session ID, and its second router adds `ExternalPeerStartDelayOffset`, 0.5 seconds by default (`BgpConfigReader.cc:130`, `Bgp.ned:67`). So R2 starts 0.5 seconds before R3, and its first connection attempt meets no listener. The check of a collision sets the offset to 0, so that R2 and R3 open a connection to each other at the same time.

### The checks of RFC 4271 take the default of the model as an explicit policy

RFC 8212 makes an external session without a policy carry no route. The model has deny rules only, and its default accepts and advertises every route, so the checks of RFC 4271 take that default as the explicit policy of the mockup. A repair of gap 10 adds a default that carries no route: the mockup of the checks of RFC 4271 must then configure a policy that accepts every route.

### R1 needs a route to L2

The configurator adds no routes (`addStaticRoutes = false`). R2 keeps the NEXT_HOP of R3 for the routes of AS 65002 toward R1, and the model installs a route only with a reachable next hop (`BgpRouter.cc:1016`), so R1 has one static route to L2 through R2.

### Each test has a clock

BGP is silent between the first UPDATE messages and the first periodic KEEPALIVE messages at 60 seconds. The tester has no plain time step, so H1 sends a datagram named Clock to R1 every second from 25 seconds on, and the last step of each test judges on the first Clock datagram after the end of the procedure.

## Tooling quirks

### A BGP message is in the TCP stream, not in a segment

One TCP segment can carry several BGP messages, and one message can come in more than one segment. `BgpChecks.h` puts the stream of each connection together again by the sequence numbers, and cuts it into messages by the Length field of each header. The payload of a segment ends at the length that the IP header gives; see the shared quirk [a declared FCS has no serializer](../ipv4/notes.md#a-declared-fcs-has-no-serializer-decode-a-frame-up-to-the-length-of-its-ip-header).

### A heading with an underscore has two anchors

The link gate removes an underscore of a heading as an emphasis mark, and GitHub keeps it. So the checks of AS_PATH, NEXT_HOP and LOCAL_PREF have headings without the attribute names, and the gaps of results.md too.

### The ledger reads the statements of a test from its steps

`gen-bgp-ledger.py` takes the statements of each observation from the `judge(k, "...")` steps of the test file. It refuses a target of a check that no step names, a step that names a statement outside its check, and a violated observation without a note. A covered statement of a failing test takes its FAIL, unless an observation that held decides it.

### The exploration test

`mkexplore.py <scenario> [until]` writes `tests/protocol/bgp/ZzExplore.test`, which prints every TCP segment and every BGP message at the MACs of the speakers, decoded from the octets; `explore.sh` runs it. The scenarios are `base`, `fast`, `collision`, `hold0`, `overlap` and `v6`. Never commit it, and delete it after use: a clean tree is the condition of the run record.

### The worktree takes the build of a pass with the same src tree

Every pass of wave 2 starts at the same commit, so the `src/` trees are the same. `/var/tmp/claude-wave2/clone-build.sh` gives a new worktree the build of an earlier one, and the run record names it.

## Follow-ups, in the order I would do them

1. **Gap 4**: add the NOTIFICATION message, and send it on each error path of the FSM and on the connection that loses a collision. Every check of level 3 needs it.
2. **Gaps 3 and 1**, in one change: decide a collision on the receipt of an OPEN message, by the BGP Identifiers of the OPEN messages, and make the BGP Identifier the router ID also for IPv4. Then run `Rfc4271Collision` and `Rfc4271OpenMessage`.
3. **Gap 2**: use the smaller of the two Hold Times, and start no KeepaliveTimer for the Hold Time 0. Then run `Rfc4271Keepalive`.
4. **Gaps 7 and 8**: choose the next hop by the session that the UPDATE message goes to, and give an originated IPv4 route the own address, as the IPv6 code does. Then run `Rfc4271NextHop` and `Rfc4760Multiprotocol`, and a mockup in which a route from an external peer arrives after the internal session is up.
5. **Gap 6**: originate a route with an empty AS path, and prepend the own AS number only toward an external peer. Then run `Rfc4271AsPath`.
6. **Gap 5**: add the attributes in ascending order of type code. Then run `Rfc4271MandatoryAttributes`.
7. **Gaps 9 and 10**: only if the model is to claim RFC 6793 and RFC 8212. Then remove the declarations of `Rfc6793FourOctetAs` and `Rfc8212DefaultPolicy`, and give the mockup an explicit policy.
8. Write the checks of the 31 `owed` statements of [`coverage.md`](coverage.md#the-coverage-debt-the-checks-this-pass-owes).
9. Start level 3: crafted and changed messages, routes that change, sessions that stop, and connections that fail.

Every repair changes the messages of the BGP examples, so their fingerprints change in the same change.
