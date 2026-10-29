# SCTP checks — category decisions

> **Kind:** decision · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [results.md](results.md), [test-anatomy.md](../../../design/test-anatomy.md)

Step 9 artifact of the standards test workflow. For each check, this document records the category the check belongs to, confirmed after the run, and the reason. The categories and what each can establish are in [test-anatomy.md](../../../design/test-anatomy.md#the-categories); the rule that the category must match the claim is [TR-CAT-MATCH](../../../rule/testing.md#tr-cat-match).

## The decision, per check

All 20 checks of this pass are **protocol tests**, and their 23 tests are all in `tests/protocol/sctp/`. For the classes `wire`, `encoding`, `end-to-end` and `error-signal`, the prediction that step 3 made from the observation class held. For the class `internal`, it held too: each internal statement of a check is a value of the endpoint that shows in a packet on the link — the CRC32c that the sender computes, the number of streams that it uses, the addresses that it lists, the Cumulative TSN Ack of its SHUTDOWN chunk. A delivery to the user, which the tester cannot see, shows in the echo of the user of Z.

| Check | Observation class of its statements | Category | Reason |
| --- | --- | --- | --- |
| [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | encoding, wire | protocol test | The octets of every packet of an association, in both directions. |
| [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | internal, wire | protocol test | The Checksum field of every packet, against the CRC32c of its octets. |
| [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | encoding, wire | protocol test | The fields and the padding of the DATA chunks on the link. |
| [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | encoding, wire | protocol test | The fields and the parameters of one INIT chunk. |
| [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | encoding, wire | protocol test | The INIT ACK chunk and its packet, against the INIT chunk before it. |
| [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | encoding, wire | protocol test | The value of the COOKIE ECHO chunk against the State Cookie of the INIT ACK chunk, and the order of the chunks. |
| [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | wire | protocol test | The order of the packets of the setup, and the answer to the first DATA chunk. |
| [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | wire | protocol test | The tags and the TSNs of two associations on one link. |
| [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | internal, wire | protocol test | The stream counts of the setup, and the Stream Identifiers of the DATA chunks. |
| [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | internal, wire | protocol test | The address parameters of the setup, and the destinations of the packets on two links. |
| [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | encoding, wire | protocol test | The HEARTBEAT and HEARTBEAT ACK chunks on two links, and the order of the chunks to an unconfirmed address. |
| [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | encoding, wire | protocol test | The SACK chunks of Z against the DATA chunks that Z received. |
| [Ordered delivery in one stream](../../protocol/sctp/checks/transfer.md#ordered-delivery-in-one-stream) | end-to-end, wire | protocol test | The Stream Sequence Numbers on the link, and the messages that the echo of Z returns. |
| [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | wire | protocol test | The U flag of every fragment, and the echo of the two messages. |
| [Several streams](../../protocol/sctp/checks/transfer.md#several-streams) | wire | protocol test | The Stream Sequence Numbers of three streams on one link. |
| [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | end-to-end, wire | protocol test | The fragments on the link, their sizes, and the echo of the reassembled messages. |
| [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | wire | protocol test | The order and the size of the chunks in every packet. |
| [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | encoding, internal, wire | protocol test | The chunks of the shutdown, and the silence after it. |
| [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | wire | protocol test | The packets of both endpoints from the SHUTDOWN chunk on. |
| [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | encoding, error-signal, wire | protocol test | The ABORT chunk and its error causes, and the silence of the peer after it. |

## The statements that belong in another suite

| Statements | Category | Why |
| --- | --- | --- |
| the interface with the user of §11: the notifications, the answer of the SEND primitive to a message that it cannot send, the partial delivery of a large message (the group "The upper layer" of the closing list) | a module test, or a protocol test with an observer of the application, at level 5 | the result shows in the application and not on a link; the tester sees only the packet signals |
| the timers of §4, §5, §6.3 and §9, and the windows of §6.1 (the groups "A timer" and "A receiver window that closes" of the closing list) | a protocol test at level 4 | a value that changes over time, which a check measures with a tolerance |

## A category this pass did not need

No check needs a module test: every checked behavior shows in a packet on a link, or in the echo of the user of Z. No check needs a fingerprint test: the pass locks behaviors to the standard, not trajectories to a reference run.
