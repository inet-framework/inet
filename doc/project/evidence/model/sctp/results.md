# SCTP — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/sctp/checks.md), [features.md](../../protocol/sctp/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the SCTP level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 11:28 +0100
- INET: branch `topic/standards-tests-sctp-level2`, commit `1698afdcd0`, tree clean
- Trees: src `23691e83dc`, tests/protocol `a18e22b363`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`; only IDE project files under `ui/` differ from the commit)
- Build: debug. The src tree is the one of the IPv6 tunnel pass, so the worktree took that build: `out/` hard-linked, the generated files copied, and the times set so that `make` compiles nothing. The tools of `omnetpp-6.x` (`opp_msgtool` and others) are coverage builds whose libraries are missing, so the build ran them with the release libraries under the coverage names on `LD_LIBRARY_PATH`; the generated code is the same.
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/sctp$'`

23 tests: 18 PASS, 5 FAIL, 2 of them declared expected.

## Verdicts

One row per test. The check sections are in [`checks/`](../../protocol/sctp/checks); the statements are those of the `Checks:` line of each section. A test ends at its first failure, so where a rule with the keyword should shares a check with rules with the keyword must, or where one rule could hide the verdict of another, each has a test of its own: three checks have two tests each. Inside a test, a rule for every packet is collected first and judged at the end, so the report of a failure names every observation that failed.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc9260CommonHeader` | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | PASS | — |
| `Rfc9260Checksum` | [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | PASS | — |
| `Rfc9260DataChunk` | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | PASS | — |
| `Rfc9260InitChunk` | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | PASS | — |
| `Rfc9260InitAckChunk` | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | PASS | — |
| `Rfc9260CookieEchoCookieAck` | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | FAIL at observation 3 | defect, [gap 1](#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long) |
| `Rfc9260FirstDataChunk` | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | PASS | — |
| `Rfc9260NewTagsForNewAssociation` | [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | PASS | — |
| `Rfc9260RandomInitialTsn` | [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | FAIL at observation 4 | defect, [gap 2](#gap-2-defect--the-initial-tsns-are-constants) |
| `Rfc9260NumberOfStreams` | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | PASS | — |
| `Rfc9260MultihomedAddresses` | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | PASS | — |
| `Rfc9260PathVerification` | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | PASS | — |
| `Rfc9260Acknowledgement` | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | PASS | — |
| `Rfc9260OrderedDelivery` | [Ordered delivery in one stream](../../protocol/sctp/checks/transfer.md#ordered-delivery-in-one-stream) | PASS | — |
| `Rfc9260UnorderedDelivery` | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | FAIL at observation 2 | defect, [gap 3](#gap-3-defect--an-unordered-message-is-sent-ordered) |
| `Rfc9260SeveralStreams` | [Several streams](../../protocol/sctp/checks/transfer.md#several-streams) | PASS | — |
| `Rfc9260Fragmentation` | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | PASS | — |
| `Rfc9260Bundling` | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | PASS | — |
| `Rfc9260GracefulShutdown` | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | PASS | — |
| `Rfc9260ShutdownOutstandingData` | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | PASS | — |
| `Rfc9260ShutdownChunkForData` | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | FAIL at observation 4, declared expected | unimplemented feature, [gap 4](#gap-4-unimplemented-feature--no-shutdown-chunk-in-answer-to-data-in-shutdown-sent) |
| `Rfc9260UserAbort` | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | PASS | — |
| `Rfc9260UserAbortCause` | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | FAIL at observation 5, declared expected | unimplemented feature, [gap 5](#gap-5-unimplemented-feature--no-user-initiated-abort-error-cause) |

## The class of every failure

Three failures are of the class **defect** of [the guide](../../../guide/derive-tests-from-a-standard.md#the-class-of-a-failure-and-when-to-declare-it-expected): the model has code for the behavior and gets it wrong. The COOKIE ECHO chunk carries the cookie, but with the wrong length ([gap 1](#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long)). The INIT and INIT ACK chunks carry an Initial TSN, but a constant one ([gap 2](#gap-2-defect--the-initial-tsns-are-constants)). The association has queues, chunk flags and a command for unordered messages, but an unordered send of the user arrives as an ordered one ([gap 3](#gap-3-defect--an-unordered-message-is-sent-ordered)). None of the three declares a result.

Two failures are **unimplemented features**: the model has no code for the behavior. No code sends a SHUTDOWN chunk in answer to DATA in the SHUTDOWN-SENT state ([gap 4](#gap-4-unimplemented-feature--no-shutdown-chunk-in-answer-to-data-in-shutdown-sent)), and the model has no User-Initiated Abort error cause ([gap 5](#gap-5-unimplemented-feature--no-user-initiated-abort-error-cause)). Each test declares `%# expected-result: FAIL` and names the reason in its description.

No failure of this run is a test error or a misread of the specification. Four test errors of the first runs were repaired before this run: a pointer into a decoded packet that the next statement had destroyed, a path prefix that the tester does not match, a static function of a test that hid a helper of the same name, and a lambda parameter that a local variable redefined; see [`notes.md`](notes.md#tooling-quirks). One scenario was corrected: the user of A in the check of the number of streams sends on the streams of the association only, as the check says; see [`notes.md`](notes.md#the-client-picks-the-stream-from-its-own-parameter).

## The model gaps

The code that each gap cites is that of this run, src `23691e83dc`.

### Gap 1 (defect) — the COOKIE ECHO chunk is 4 octets too long

- **Test**: `Rfc9260CookieEchoCookieAck`, observation 3: the State Cookie parameter of the INIT ACK chunk of Z holds a cookie of 76 octets, and the COOKIE ECHO chunk of A has the Length 84, with 80 octets of value: the cookie and 4 octets after it. RFC 9260 §3.3.11 gives the value of the COOKIE ECHO chunk as the cookie exactly as the INIT ACK chunk carried it. The other observations of the check hold: the test found no violation of them.
- **Statements**: RFC9260-COOKIE-5, COOKIE-6, COOKIE-8, COOKIE-10, and the covered COOKIE-12.
- **The code**: `SctpAssociation::sendInitAck` gives the cookie the length `SCTP_COOKIE_LENGTH + 4`, 80 octets, which is the length of the State Cookie parameter with its header ([`SctpAssociationUtil.cc:853`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)). `SctpAssociation::sendCookieEcho` adds the 4 octets of the chunk header to that length ([`SctpAssociationUtil.cc:978-981`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)). The serializer writes the 76 octets of the cookie after the chunk header and the Length 84 ([`SctpHeaderSerializer.cc:645-671`](../../../../../src/inet/transportlayer/sctp/SctpHeaderSerializer.cc)), so 4 octets that are not part of the cookie follow it.
- **Scope**: every association that an INET endpoint starts. The INET peer accepts the cookie, so the association comes up. A peer that compares the echoed value with the cookie that it sent finds a different value. The branch for a cookie that the INIT ACK chunk carried as octets gets the length right ([`SctpAssociationUtil.cc:973-976`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)).

### Gap 2 (defect) — the Initial TSNs are constants

- **Test**: `Rfc9260RandomInitialTsn`, observation 4: two associations of A to Z, one after the other, have the Initial TSNs 1000 and 1000 in the INIT chunks, and 2000 and 2000 in the INIT ACK chunks. RFC 9260 §3.3.2 and §3.3.3 say that the sender should set the Initial TSN to a random value. Two random 32-bit values are the same with a probability of 2^-32.
- **Statements**: RFC9260-INIT-38, INITACK-42.
- **The code**: `SctpAssociation::sendInit` sets the Initial TSN to 1000 ([`SctpAssociationUtil.cc:587`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)), and `SctpAssociation::sendInitAck` sets it to 2000 ([`SctpAssociationUtil.cc:802`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)). The Initiate Tags beside them come from the random number generator ([`SctpAssociationUtil.cc:578`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc), [`:799`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)), so the code knows how to draw a random value.
- **Scope**: every association. Every association of the model has the same TSNs, which the random value of §3.3.2 is to prevent. The tags are random and new for each association (`Rfc9260NewTagsForNewAssociation` passes), so the Verification Tag still protects the association.

### Gap 3 (defect) — an unordered message is sent ordered

- **Test**: `Rfc9260UnorderedDelivery`, observation 2: the user of A sends 2 messages of 3000 octets unordered (`ordered = false`), and every DATA chunk of them, in each fragment, has the U flag 0; the first has the TSN 1000 and the B/E bits 10. Z echoes the two messages, so the data arrives, but as ordered messages.
- **Statements**: RFC9260-DATA-5, DATA-8, FRAG-17, SEQ-12, and every covered statement of the unordered delivery, which the run cannot reach.
- **The code**: `SctpClient::sendRequest` gives the order of a message only by the message kind, `SCTP_C_SEND_UNORDERED` ([`SctpClient.cc:379-385`](../../../../../src/inet/applications/sctpapp/SctpClient.cc)). The association maps that kind and `SCTP_C_SEND_ORDERED` both to the event `SCTP_E_SEND` ([`SctpAssociationBase.cc:970-974`](../../../../../src/inet/transportlayer/sctp/SctpAssociationBase.cc)), and `SctpAssociation::process_SEND` reads the order from the field `sendUnordered` of the `SctpSendReq` tag ([`SctpAssociationEventProc.cc:154`](../../../../../src/inet/transportlayer/sctp/SctpAssociationEventProc.cc)), which `SctpClient` never sets. The rest of the path exists: the unordered stream queues, the U flag of a DATA chunk ([`SctpAssociationUtil.cc:2092-2097`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)), and the flag in the serializer ([`SctpHeaderSerializer.cc:147`](../../../../../src/inet/transportlayer/sctp/SctpHeaderSerializer.cc)).
- **Scope**: every unordered message of `SctpClient`, and of any application that sets only the message kind. `SctpNatServer` and `NetPerfMeter` set the field of the tag ([`SctpNatServer.cc:173`](../../../../../src/inet/applications/sctpapp/SctpNatServer.cc), [`NetPerfMeter.cc:948`](../../../../../src/inet/applications/netperfmeter/NetPerfMeter.cc)); this pass did not run them. A repair can either set the field in `SctpClient`, or let the association take the order from the kind that it accepts.

### Gap 4 (unimplemented feature) — no SHUTDOWN chunk in answer to DATA in SHUTDOWN-SENT

- **Test**: `Rfc9260ShutdownChunkForData`, observation 4: A sends its SHUTDOWN chunk while Z still has the echo of the fifth message to send. Z sends that DATA chunk, and the next packet of A holds a SACK chunk only. RFC 9260 §9.2 says that the sender of the SHUTDOWN chunk responds to each packet with DATA chunks with a SHUTDOWN chunk, and restarts T2-shutdown.
- **Statements**: RFC9260-SHUTP-19. The other observations of the check hold in `Rfc9260ShutdownOutstandingData`: Z waits for the acknowledgement of its DATA chunks before its SHUTDOWN ACK chunk, and A acknowledges the DATA chunk at once.
- **The code**: none. In the SHUTDOWN-SENT state, the receive path sends the SACK chunk at once ([`SctpAssociationRcvMessage.cc:476-483`](../../../../../src/inet/transportlayer/sctp/SctpAssociationRcvMessage.cc)) and nothing else. A SHUTDOWN chunk goes out only when the user closes the association ([`SctpAssociationEventProc.cc:418`](../../../../../src/inet/transportlayer/sctp/SctpAssociationEventProc.cc)), when the outstanding data are acknowledged ([`SctpAssociationBase.cc:1730`](../../../../../src/inet/transportlayer/sctp/SctpAssociationBase.cc)), and when T2-shutdown expires ([`SctpAssociationRcvMessage.cc:3567-3568`](../../../../../src/inet/transportlayer/sctp/SctpAssociationRcvMessage.cc)).
- **Scope**: a shutdown with outstanding data of the peer. The shutdown still ends: the SACK chunk lets the peer send its SHUTDOWN ACK chunk. If the SHUTDOWN chunk is lost, the peer learns of the shutdown only when T2-shutdown expires.

### Gap 5 (unimplemented feature) — no User-Initiated Abort error cause

- **Test**: `Rfc9260UserAbortCause`, observation 5: the user of A aborts the association at 1.55 s, and the ABORT chunk of A has the Length 4 and no error cause. RFC 9260 §9.1 says that the ABORT chunk of a user abort should carry the User-Initiated Abort error cause, Cause Code 12 (§3.3.10.12).
- **Statements**: RFC9260-TERM-9, ERR-51. The other observations of the check hold in `Rfc9260UserAbort`: the ABORT chunk has the tag of Z and no DATA chunk beside it, and Z sends nothing after it.
- **The code**: none. The list of error causes of the model has the Cause Codes 1, 9, 177 and 261 only ([`SctpAssociation.h:180-185`](../../../../../src/inet/transportlayer/sctp/SctpAssociation.h)). `SctpAssociation::process_ABORT` calls `sendAbort` ([`SctpAssociationEventProc.cc:429-437`](../../../../../src/inet/transportlayer/sctp/SctpAssociationEventProc.cc)), which builds the chunk with the fixed length of an empty ABORT chunk ([`SctpAssociationUtil.cc:1158-1171`](../../../../../src/inet/transportlayer/sctp/SctpAssociationUtil.cc)).
- **Scope**: every abort by the user. The peer cannot tell a user abort from an abort for another reason; the upper-layer reason of §3.3.10.12 cannot travel.

## What the model does well

- **The wire format** holds in every packet of the base exchange: the common header, the ports, the Verification Tag of the receiver, chunk lengths and padding in steps of 4 octets with zero octets, the parameters of the INIT and INIT ACK chunks in the same layout, and Chunk Flags 0 for every chunk type without flags.
- **The CRC32c** in the Checksum field is right in every packet, with the octet order of the sample code of RFC 9260 Appendix A, when the parameter `checksumMode` is `computed`.
- **The setup** is the four-way handshake of §5.1: an INIT chunk with the tag 0 in its packet, an INIT ACK chunk alone in its packet to the source of the INIT chunk, a COOKIE ECHO chunk with the tag of Z, a COOKIE ACK chunk, and a SACK chunk at once for the first DATA chunk. The Initiate Tags are random and new for each association, and every packet of an association keeps its tag.
- **The streams** follow the minimum of OS and MIS, and each stream has its own Stream Sequence Numbers from 0.
- **Fragmentation and reassembly** work: a message of 3000 octets travels in fragments of 1452, 1452 and 96 octets with the B and E bits, consecutive TSNs and one SSN, and every packet stays within the MTU of 1500 octets. Bundling puts the control chunks before the DATA chunks, and the INIT, INIT ACK and SHUTDOWN COMPLETE chunks alone.
- **The acknowledgement** has the right Cumulative TSN Ack, a SACK chunk for at most two packets with DATA chunks, and an a_rwnd that never exceeds the one of the setup.
- **Multi-homing**: both addresses of each endpoint travel in the INIT and INIT ACK chunks, the DATA chunks use the primary path, and HEARTBEAT chunks with a Heartbeat Info parameter of at least 12 octets confirm the second path before any other chunk uses it; each HEARTBEAT ACK chunk goes to the source of its HEARTBEAT chunk.
- **The shutdown and the abort**: the SHUTDOWN, SHUTDOWN ACK and SHUTDOWN COMPLETE chunks have the right fields and order, a SHUTDOWN chunk waits until all data are acknowledged, the peer with outstanding data waits for their acknowledgement, and the ABORT chunk has the tag of the peer and no DATA chunk.

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **A message on a stream outside the association stops the run.** With OS 3 at A and MIS 2 at Z, `SctpClient` sends its third message on stream 2, and the association throws "Stream with id 2 not found" ([`SctpAssociationEventProc.cc:163`](../../../../../src/inet/transportlayer/sctp/SctpAssociationEventProc.cc)). The client takes the number of streams from its own parameter `outboundStreams`, and not from the number that the association uses ([`SctpClient.cc:346-366`](../../../../../src/inet/applications/sctpapp/SctpClient.cc)). No invalid Stream Identifier reaches the wire, so no check of this pass fails on it; the answer of the SEND primitive to an invalid stream belongs to the interface with the user of §11, which the standards map puts at level 5.
- **The checksum is declared by default.** The parameter `checksumMode` has the default `declared` ([`Sctp.ned:23`](../../../../../src/inet/transportlayer/sctp/Sctp.ned)), and every test of this pass sets `computed`. With the default, the Checksum field holds no CRC32c.
- **The last fragment of a large message waits.** In the exploration, the third fragment of a 3000-octet message left 100 ms after the first two, which is the think time of the user. The model has Nagle's algorithm on by default (`nagleEnabled = true`, [`Sctp.ned:52`](../../../../../src/inet/transportlayer/sctp/Sctp.ned)). RFC 9260 §6.1 lets a sender delay a small chunk to bundle it, so no check fails on it.
- **The three facts that the level 1 pass named** were checked. The congestion control that the identifier `RFC4960` names is in §7, outside the in-scope sections; this pass did not check it, and the name stays one generation behind. The I bit is base material: the catalog holds it in §3.3.1 and §6 (RFC9260-DATA-4, XMIT-53, XMIT-54, ACK-24), and the parameter `sackNow` of the model sets it; the four statements are `owed`. NR-SACK and CMT are outside level 2, and no check of this pass touches them.

## Sharpening candidates for the next pass

- Write the checks of the 15 `owed` statements: a run with `sackNow = true` for the I bit, a long association for the counters that wrap, and a mockup with IPv6 for the address rules.
- After the repair of gap 3, run the unordered check again; its covered statements on the receiver then get a verdict.
- At level 3, the faults of the closing list: a crafted chunk or parameter, a duplicate setup chunk, a changed State Cookie, a lost DATA chunk, a changed checksum, and a failed path.
