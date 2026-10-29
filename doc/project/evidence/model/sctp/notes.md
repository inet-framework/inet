# SCTP — quirks and follow-ups

> **Kind:** reference · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [coverage.md](coverage.md)

What this document is for. The workflow's artifacts each answer one question: what the standard says, what a run showed, what the model claims. This one holds what a person learned while doing the work and would otherwise have to learn again — the behaviors of the model behind the gaps, the traps of the mockup and of the tools, and the repairs in the order to do them.

The tooling quirks that apply to every protocol are in [`ipv4/notes.md`](../ipv4/notes.md#tooling-quirks). What follows is what SCTP added, in one pass: level 2 on 2026-10-29, over RFC 9260. The gaps themselves are in [`results.md`](results.md#the-model-gaps).

## Model quirks

### The association takes the order of a message from the request tag, not from the kind

A user message reaches the association with a message kind and a `SctpSendReq` tag. The association accepts the kinds `SCTP_C_SEND_ORDERED` and `SCTP_C_SEND_UNORDERED`, and maps both to one event ([SctpAssociationBase.cc:970-974](../../../../../src/inet/transportlayer/sctp/SctpAssociationBase.cc#L970)). The order comes from the field `sendUnordered` of the tag ([SctpAssociationEventProc.cc:154](../../../../../src/inet/transportlayer/sctp/SctpAssociationEventProc.cc#L154)). `SctpClient` sets only the kind, so its parameter `ordered = false` has no effect (gap 3). An application that sets the field of the tag, such as `SctpNatServer` or `NetPerfMeter`, gets the unordered path.

### The cookie length holds the header of its parameter

The State Cookie of the model is an object with a length of 80 octets, the 76 octets of the cookie and the 4 octets of the parameter header ([SctpAssociationUtil.cc:853](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc#L853)). The INIT ACK chunk writes the parameter right, because the serializer writes its own header. The COOKIE ECHO chunk adds its chunk header to the 80 octets, and the serializer writes only the 76 octets of the cookie into the 84 octets of the chunk (gap 1). Inside the simulation the chunk objects travel, not their octets, so the peer never sees the 4 extra octets; only the octets on the wire show them.

### The Initial TSNs are always 1000 and 2000

The initiator starts at the TSN 1000 and the responder at 2000, in every association of every run (gap 2). A check can therefore predict the TSNs, but the tests of this pass learn them from the INIT and INIT ACK chunks, so that a repair of gap 2 changes no test.

### In SHUTDOWN-SENT, the endpoint only acknowledges

An endpoint that has sent its SHUTDOWN chunk acknowledges each DATA chunk of the peer at once, with a SACK chunk alone ([SctpAssociationRcvMessage.cc:476-483](../../../../../src/inet/transportlayer/sctp/SctpAssociationRcvMessage.cc#L476)). It sends no SHUTDOWN chunk with it (gap 4), and sends one again only when T2-shutdown expires.

### A user abort carries no error cause

The ABORT chunk of a user abort has the length of an empty ABORT chunk, and the model has no User-Initiated Abort cause (gap 5). The only error causes of the model are 1, 9, 177 and 261 ([SctpAssociation.h:180-185](../../../../../src/inet/transportlayer/sctp/SctpAssociation.h#L180)).

### The client picks the stream from its own parameter

`SctpClient` sends its messages over the streams 0 to `outboundStreams` - 1 of its own parameter, weighted by `streamRequestRatio` ([SctpClient.cc:346-366](../../../../../src/inet/applications/sctpapp/SctpClient.cc#L346)). It does not use the number of streams of the association, the minimum of its OS and the MIS of the peer. With OS 3 and a MIS of 2 at the peer, the third message goes to stream 2, and the association stops the run with "Stream with id 2 not found" ([SctpAssociationEventProc.cc:163](../../../../../src/inet/transportlayer/sctp/SctpAssociationEventProc.cc#L163)). The check of the number of streams therefore sets `streamRequestRatio = "1 1 0"`, so the user sends on the streams 0 and 1 only, as the check says.

### The checksum is declared unless a test asks for it

The parameter `checksumMode` of `Sctp` has the default `declared` ([Sctp.ned:23](../../../../../src/inet/transportlayer/sctp/Sctp.ned#L23)); then the Checksum field holds no CRC32c. Every test of this pass sets `**.sctp.checksumMode = "computed"`, because the common rules of the checks read every field from the octets.

### The delays of the sender and of the receiver

The receiver delays a SACK chunk by up to 200 ms (`sackPeriod`), or sends it after the second packet with DATA chunks. With no echo, the SACK chunk for the last DATA chunk of a series therefore comes 200 ms after it. The sender has Nagle's algorithm on by default (`nagleEnabled`), and the last, small fragment of a 3000-octet message left 100 ms after the others in the exploration. Both delays are inside the rules of RFC 9260, and the windows of the tests allow for them.

### How `SctpClient` ends an association

The client shuts its association down gracefully after its last message when `waitToClose` is 0 ([SctpClient.cc:410-422](../../../../../src/inet/applications/sctpapp/SctpClient.cc#L410)). At `stopTime`, it aborts the association ([SctpClient.cc:444-449](../../../../../src/inet/applications/sctpapp/SctpClient.cc#L444)). The abort check uses the second way: a large `numRequestsPerSession`, so that the client still sends when `stopTime` comes.

## Scenario quirks

### A delivery shows in the echo of Z

The tester observes only the standard packet signals, and neither the SCTP module nor `SctpServer` emits one for a delivery to the user. In the mockup, `SctpServer` has `echo = true` and sends each message back at once, so the DATA chunks of Z show what the user of Z received, in which order. A check that must see only the SACK chunks of Z sets `echo = false`.

### Two associations need two users

`SctpClient` opens one association. The check of two associations gives A two applications, `app[0]` from 1 s and `app[1]` from 3 s, each with 2 messages; the server of Z accepts both on port 6666.

### The multi-homed mockup

The two hosts have two Ethernet links, and in the multi-homed checks each user lists both addresses of its host in `localAddress`. The connect address, 10.0.1.2, is the primary path. Every check observes both links, because a HEARTBEAT chunk to the second address goes out on the second link.

### Express mode and a CPU limit in every test

Every test has `cmdenv-express-mode = true` and `cpu-time-limit = 60s`, as in the IPv6 tunnel pass. No SCTP scenario of this pass looped, but the limit costs nothing. The tester prints its verdict with `std::cout`, so express mode keeps it.

## Tooling quirks

### Collect every violation, then judge

A rule for every packet is a `never` guard whose filter calls a collector of the test and returns false. The collector records the first violation of each observation, with the values that it found. The last step prints every violation and then judges the observations in order. The first failing judgement still ends the test, but the report holds every observation that failed. A collector that a guard and a step both call counts each packet once, by its id (`firstTime(p)` in `SctpChecks.h`). Two tests that share collectors split their observations: `Rfc9260ShutdownOutstandingData` removes the observation of `Rfc9260ShutdownChunkForData` before it prints. See [`ipv4/notes.md`](../ipv4/notes.md#collect-every-violation-then-judge-at-the-end).

### The tester matches whole path components

`on("hostA.eth")` does not match `hostA.eth[0].mac`, because the tester compares whole components of the module path. A multi-homed check needs one collector for each interface of each host. See [`ipv4/notes.md`](../ipv4/notes.md#on-matches-whole-components-of-the-module-path).

### A function of `%global` hides a helper of the same name

`opp_test` puts the `%global` part of a test into a namespace of its own, and name lookup stops at the first namespace that has the name. A collector `collect(const Packet *, char)` in a test therefore hid `collect(int, bool, std::string)` of `SctpChecks.h`, and the compiler found no match. The collectors of a test have other names (`collectSide`). See [`ipv4/notes.md`](../ipv4/notes.md#a-function-of-global-hides-a-helper-with-the-same-name).

### Keep a decoded packet while a pointer into it lives

`sctpOf(p)` returns the decoded packet as a value, and `chunkOf` returns a pointer into it. `auto s = chunkOf(sctpOf(p), SCTP_SACK)` keeps a pointer into a temporary that the statement destroys, and a later read gives any value. Keep the decoded packet in a variable first: `auto w = sctpOf(p); auto s = chunkOf(w, SCTP_SACK);`. A copy in one statement, `auto c = *chunkOf(sctpOf(p), ...)`, is safe.

### The generator writes each assertion on one line

`sctpcore.py` puts each assertion into a lambda on one line, with the parameter `ctx`, so that an assertion can name a chunk `c`. A `//` comment in an assertion removes the end of the lambda; use `/* */`.

### A received packet may have the id of the sent one

The collector of the TSNs that Z receives keeps its own set of packet ids, apart from `firstTime(p)`: the packet that Z receives may be the object that A sent, with its id, and the collectors of A have seen it.

### The worktree takes the build of a pass with the same src tree

The SCTP and IPv6 tunnel branches start from the same commit, so `/var/tmp/claude-wave2/clone-build.sh` gives the SCTP worktree the build of the tunnel worktree: it hard-links `out/`, copies the generated files, and sets their times so that `make` compiles nothing. The tools of `omnetpp-6.x` (`opp_msgtool` and others) are coverage builds whose libraries are missing; the build runs them with the release libraries under the coverage names on `LD_LIBRARY_PATH` (`/var/tmp/claude-standards-fixes/libfix`, from the wave 1 repairs).

### The exploration dump

`mkexplore.py <scenario>` writes `ZzExplore.test`, whose guards print every SCTP packet of both hosts with its chunks decoded from the octets; `explore.sh` runs it. Never commit `ZzExplore.test`. The scenarios of this pass are in the script: base, unordered, streams, big, multihomed, noecho.

## Follow-ups, in the order I would do them

1. **An unordered send travels unordered** (gap 3). Let `SctpClient` set the field `sendUnordered` of its `SctpSendReq`, or let the association take the order from the kind that it accepts. Run again: `Rfc9260UnorderedDelivery`; its covered statements on the receiver then get a verdict.
2. **The COOKIE ECHO chunk has the Length 4 plus the cookie** (gap 1). The length of the cookie object is the length of the cookie, without the parameter header; or the COOKIE ECHO chunk subtracts it. The size of a COOKIE ECHO packet changes, so fingerprint tests with SCTP change too. Run again: `Rfc9260CookieEchoCookieAck`.
3. **The Initial TSN is random** (gap 2), drawn like the Initiate Tag. Every TSN of every SCTP run changes, so fingerprint tests with SCTP change too. Run again: `Rfc9260RandomInitialTsn`.
4. **A SHUTDOWN chunk answers DATA in SHUTDOWN-SENT** (gap 4), bundled with the SACK chunk, and T2-shutdown restarts. Run again: `Rfc9260ShutdownChunkForData`, and remove its declaration.
5. **A user abort carries the User-Initiated Abort cause** (gap 5): the Cause Code 12, with the reason of the user if it gives one. Run again: `Rfc9260UserAbortCause`, and remove its declaration.
6. **`SctpClient` uses the streams of the association**: the number of outbound streams from the notification of the established association, not from its own parameter. See [the client picks the stream from its own parameter](#the-client-picks-the-stream-from-its-own-parameter).
7. **The 15 owed statements**: a run with `sackNow = true` for the I bit, a long association for the counters that wrap, and a mockup with IPv6 for the address rules.
8. **Level 3 and 4**: the faults and the timers of the closing list of [`checks.md`](../../protocol/sctp/checks.md#statements-this-pass-wrote-no-check-for).
