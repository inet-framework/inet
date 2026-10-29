# SCTP — coverage ledger

> **Kind:** ledger · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [standards.md](../../protocol/sctp/standards.md), [rfc9260/catalog.md](../../standard/rfc9260/catalog.md), [features.md](../../protocol/sctp/features.md), [checks.md](../../protocol/sctp/checks.md), [conformance.md](conformance.md)

The single place that holds the changing state of the SCTP workflow. Every other artifact of this protocol states what a standard says and never changes again unless the standard changes. This one changes on every pass.

**No step edits an artifact of an earlier step. Steps 5, 6 and 7 record their outcome here.**

State of the ledger, from this run:

- Date: 2026-10-29 11:28 +0100
- INET: branch `topic/standards-tests-sctp-level2`, commit `1698afdcd0`, tree clean
- Trees: src `23691e83dc`, tests/protocol `a18e22b363`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass with the same src tree; Ubuntu clang 23.0.0, Ubuntu 26.04.1 LTS
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/sctp$'`
- Suite: 23 tests, 18 PASS, 2 FAIL (expected), 3 FAIL (unexpected), so the suite reports FAIL
- Target level: 2

The analysis of every failure is in [`results.md`](results.md#the-model-gaps).

## Statement coverage

`Status` is the state of the workflow, not of the standard:

| Status | Means |
| --- | --- |
| `selected` | a check targets it |
| `covered` | a selected check establishes it as a side effect |
| `owed` | the model claims the behavior and **no check exists yet**; the note names what a check would need |
| `later` | it needs a level above 2: a crafted, lost, repeated or changed packet, or a failed path (level 3); a timer or a window over time (level 4); the interface with the user (level 5, by the standards map) |
| `no check` | the model does not claim the behavior, or it is advice that no observation can fail, so [the third principle](../../../guide/derive-tests-from-a-standard.md#principle-a-claimed-feature-gets-a-test) asks for no test |

A verdict belongs to the test. Where a test fails at a later observation and the observation of a statement held, the row says PASS and names the observation in the note; where a failure kept a test from the observation a statement needs, the row says FAIL and names the observation that stopped it. Where two tests carry one check, a covered statement takes the verdict of the test that establishes it.

| Status | RFC 9260 |
| --- | --- |
| `selected` | 215 |
| `covered` | 191 |
| `owed` | 15 |
| `later` | 433 |
| `no check` | 0 |
| all | 854 |

| Statement | Status | Check | Test | Verdict | Note |
| --- | --- | --- | --- | --- | --- |
| [RFC9260-PKT-1](../../standard/rfc9260/catalog.md#rfc9260-pkt-1) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-PKT-2](../../standard/rfc9260/catalog.md#rfc9260-pkt-2) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-PKT-3](../../standard/rfc9260/catalog.md#rfc9260-pkt-3) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-4](../../standard/rfc9260/catalog.md#rfc9260-pkt-4) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-5](../../standard/rfc9260/catalog.md#rfc9260-pkt-5) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-6](../../standard/rfc9260/catalog.md#rfc9260-pkt-6) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-7](../../standard/rfc9260/catalog.md#rfc9260-pkt-7) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-8](../../standard/rfc9260/catalog.md#rfc9260-pkt-8) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-9](../../standard/rfc9260/catalog.md#rfc9260-pkt-9) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-10](../../standard/rfc9260/catalog.md#rfc9260-pkt-10) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-11](../../standard/rfc9260/catalog.md#rfc9260-pkt-11) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-12](../../standard/rfc9260/catalog.md#rfc9260-pkt-12) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PKT-13](../../standard/rfc9260/catalog.md#rfc9260-pkt-13) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-PKT-14](../../standard/rfc9260/catalog.md#rfc9260-pkt-14) | later | — | — | — | level 3: a packet for which the receiver has no association |
| [RFC9260-PKT-15](../../standard/rfc9260/catalog.md#rfc9260-pkt-15) | later | — | — | — | level 3: a packet for which the receiver has no association |
| [RFC9260-PKT-16](../../standard/rfc9260/catalog.md#rfc9260-pkt-16) | covered | [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | `Rfc9260Checksum` | PASS |  |
| [RFC9260-PKT-17](../../standard/rfc9260/catalog.md#rfc9260-pkt-17) | selected | [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | `Rfc9260Checksum` | PASS |  |
| [RFC9260-CHK-1](../../standard/rfc9260/catalog.md#rfc9260-chk-1) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-2](../../standard/rfc9260/catalog.md#rfc9260-chk-2) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-3](../../standard/rfc9260/catalog.md#rfc9260-chk-3) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-4](../../standard/rfc9260/catalog.md#rfc9260-chk-4) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-5](../../standard/rfc9260/catalog.md#rfc9260-chk-5) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-6](../../standard/rfc9260/catalog.md#rfc9260-chk-6) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-7](../../standard/rfc9260/catalog.md#rfc9260-chk-7) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-8](../../standard/rfc9260/catalog.md#rfc9260-chk-8) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-9](../../standard/rfc9260/catalog.md#rfc9260-chk-9) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-10](../../standard/rfc9260/catalog.md#rfc9260-chk-10) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-11](../../standard/rfc9260/catalog.md#rfc9260-chk-11) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-12](../../standard/rfc9260/catalog.md#rfc9260-chk-12) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-13](../../standard/rfc9260/catalog.md#rfc9260-chk-13) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-14](../../standard/rfc9260/catalog.md#rfc9260-chk-14) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-15](../../standard/rfc9260/catalog.md#rfc9260-chk-15) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-16](../../standard/rfc9260/catalog.md#rfc9260-chk-16) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-17](../../standard/rfc9260/catalog.md#rfc9260-chk-17) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-CHK-18](../../standard/rfc9260/catalog.md#rfc9260-chk-18) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-19](../../standard/rfc9260/catalog.md#rfc9260-chk-19) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-20](../../standard/rfc9260/catalog.md#rfc9260-chk-20) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-21](../../standard/rfc9260/catalog.md#rfc9260-chk-21) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-CHK-22](../../standard/rfc9260/catalog.md#rfc9260-chk-22) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-1](../../standard/rfc9260/catalog.md#rfc9260-par-1) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-2](../../standard/rfc9260/catalog.md#rfc9260-par-2) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-3](../../standard/rfc9260/catalog.md#rfc9260-par-3) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-4](../../standard/rfc9260/catalog.md#rfc9260-par-4) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-5](../../standard/rfc9260/catalog.md#rfc9260-par-5) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-6](../../standard/rfc9260/catalog.md#rfc9260-par-6) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-7](../../standard/rfc9260/catalog.md#rfc9260-par-7) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-8](../../standard/rfc9260/catalog.md#rfc9260-par-8) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-9](../../standard/rfc9260/catalog.md#rfc9260-par-9) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-10](../../standard/rfc9260/catalog.md#rfc9260-par-10) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-11](../../standard/rfc9260/catalog.md#rfc9260-par-11) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-12](../../standard/rfc9260/catalog.md#rfc9260-par-12) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-13](../../standard/rfc9260/catalog.md#rfc9260-par-13) | selected | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-14](../../standard/rfc9260/catalog.md#rfc9260-par-14) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-15](../../standard/rfc9260/catalog.md#rfc9260-par-15) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-16](../../standard/rfc9260/catalog.md#rfc9260-par-16) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-17](../../standard/rfc9260/catalog.md#rfc9260-par-17) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-18](../../standard/rfc9260/catalog.md#rfc9260-par-18) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-19](../../standard/rfc9260/catalog.md#rfc9260-par-19) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-20](../../standard/rfc9260/catalog.md#rfc9260-par-20) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-21](../../standard/rfc9260/catalog.md#rfc9260-par-21) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-22](../../standard/rfc9260/catalog.md#rfc9260-par-22) | covered | [The common header and the chunk layout](../../protocol/sctp/checks/format.md#the-common-header-and-the-chunk-layout) | `Rfc9260CommonHeader` | PASS |  |
| [RFC9260-PAR-23](../../standard/rfc9260/catalog.md#rfc9260-par-23) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-24](../../standard/rfc9260/catalog.md#rfc9260-par-24) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-25](../../standard/rfc9260/catalog.md#rfc9260-par-25) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-26](../../standard/rfc9260/catalog.md#rfc9260-par-26) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-PAR-27](../../standard/rfc9260/catalog.md#rfc9260-par-27) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-DATA-1](../../standard/rfc9260/catalog.md#rfc9260-data-1) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-2](../../standard/rfc9260/catalog.md#rfc9260-data-2) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-3](../../standard/rfc9260/catalog.md#rfc9260-data-3) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-4](../../standard/rfc9260/catalog.md#rfc9260-data-4) | owed | — | — | — | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-DATA-5](../../standard/rfc9260/catalog.md#rfc9260-data-5) | selected | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-DATA-6](../../standard/rfc9260/catalog.md#rfc9260-data-6) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-DATA-7](../../standard/rfc9260/catalog.md#rfc9260-data-7) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-DATA-8](../../standard/rfc9260/catalog.md#rfc9260-data-8) | selected | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-DATA-9](../../standard/rfc9260/catalog.md#rfc9260-data-9) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-10](../../standard/rfc9260/catalog.md#rfc9260-data-10) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-11](../../standard/rfc9260/catalog.md#rfc9260-data-11) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-12](../../standard/rfc9260/catalog.md#rfc9260-data-12) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-13](../../standard/rfc9260/catalog.md#rfc9260-data-13) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-14](../../standard/rfc9260/catalog.md#rfc9260-data-14) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-15](../../standard/rfc9260/catalog.md#rfc9260-data-15) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-16](../../standard/rfc9260/catalog.md#rfc9260-data-16) | selected | [Ordered delivery in one stream](../../protocol/sctp/checks/transfer.md#ordered-delivery-in-one-stream) | `Rfc9260OrderedDelivery` | PASS |  |
| [RFC9260-DATA-17](../../standard/rfc9260/catalog.md#rfc9260-data-17) | selected | [Ordered delivery in one stream](../../protocol/sctp/checks/transfer.md#ordered-delivery-in-one-stream) | `Rfc9260OrderedDelivery` | PASS |  |
| [RFC9260-DATA-18](../../standard/rfc9260/catalog.md#rfc9260-data-18) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-19](../../standard/rfc9260/catalog.md#rfc9260-data-19) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-20](../../standard/rfc9260/catalog.md#rfc9260-data-20) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-21](../../standard/rfc9260/catalog.md#rfc9260-data-21) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-22](../../standard/rfc9260/catalog.md#rfc9260-data-22) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-23](../../standard/rfc9260/catalog.md#rfc9260-data-23) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-24](../../standard/rfc9260/catalog.md#rfc9260-data-24) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-25](../../standard/rfc9260/catalog.md#rfc9260-data-25) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-26](../../standard/rfc9260/catalog.md#rfc9260-data-26) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-27](../../standard/rfc9260/catalog.md#rfc9260-data-27) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-28](../../standard/rfc9260/catalog.md#rfc9260-data-28) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-DATA-29](../../standard/rfc9260/catalog.md#rfc9260-data-29) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-30](../../standard/rfc9260/catalog.md#rfc9260-data-30) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-31](../../standard/rfc9260/catalog.md#rfc9260-data-31) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-32](../../standard/rfc9260/catalog.md#rfc9260-data-32) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-33](../../standard/rfc9260/catalog.md#rfc9260-data-33) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-DATA-34](../../standard/rfc9260/catalog.md#rfc9260-data-34) | selected | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-INIT-1](../../standard/rfc9260/catalog.md#rfc9260-init-1) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-2](../../standard/rfc9260/catalog.md#rfc9260-init-2) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-3](../../standard/rfc9260/catalog.md#rfc9260-init-3) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-4](../../standard/rfc9260/catalog.md#rfc9260-init-4) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-5](../../standard/rfc9260/catalog.md#rfc9260-init-5) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-6](../../standard/rfc9260/catalog.md#rfc9260-init-6) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-7](../../standard/rfc9260/catalog.md#rfc9260-init-7) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-8](../../standard/rfc9260/catalog.md#rfc9260-init-8) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-9](../../standard/rfc9260/catalog.md#rfc9260-init-9) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-10](../../standard/rfc9260/catalog.md#rfc9260-init-10) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INIT-11](../../standard/rfc9260/catalog.md#rfc9260-init-11) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-INIT-12](../../standard/rfc9260/catalog.md#rfc9260-init-12) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-13](../../standard/rfc9260/catalog.md#rfc9260-init-13) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-14](../../standard/rfc9260/catalog.md#rfc9260-init-14) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-15](../../standard/rfc9260/catalog.md#rfc9260-init-15) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INIT-16](../../standard/rfc9260/catalog.md#rfc9260-init-16) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-17](../../standard/rfc9260/catalog.md#rfc9260-init-17) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-18](../../standard/rfc9260/catalog.md#rfc9260-init-18) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-19](../../standard/rfc9260/catalog.md#rfc9260-init-19) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-20](../../standard/rfc9260/catalog.md#rfc9260-init-20) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-21](../../standard/rfc9260/catalog.md#rfc9260-init-21) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-22](../../standard/rfc9260/catalog.md#rfc9260-init-22) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-23](../../standard/rfc9260/catalog.md#rfc9260-init-23) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-24](../../standard/rfc9260/catalog.md#rfc9260-init-24) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-25](../../standard/rfc9260/catalog.md#rfc9260-init-25) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-26](../../standard/rfc9260/catalog.md#rfc9260-init-26) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-27](../../standard/rfc9260/catalog.md#rfc9260-init-27) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-28](../../standard/rfc9260/catalog.md#rfc9260-init-28) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-29](../../standard/rfc9260/catalog.md#rfc9260-init-29) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-30](../../standard/rfc9260/catalog.md#rfc9260-init-30) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-31](../../standard/rfc9260/catalog.md#rfc9260-init-31) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-32](../../standard/rfc9260/catalog.md#rfc9260-init-32) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-33](../../standard/rfc9260/catalog.md#rfc9260-init-33) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-34](../../standard/rfc9260/catalog.md#rfc9260-init-34) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-35](../../standard/rfc9260/catalog.md#rfc9260-init-35) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-36](../../standard/rfc9260/catalog.md#rfc9260-init-36) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-37](../../standard/rfc9260/catalog.md#rfc9260-init-37) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-38](../../standard/rfc9260/catalog.md#rfc9260-init-38) | selected | [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | `Rfc9260RandomInitialTsn` | FAIL | observation 4: the Initial TSNs are 1000 and 1000 for A, and 2000 and 2000 for Z, [gap 2](results.md#gap-2-defect--the-initial-tsns-are-constants) |
| [RFC9260-INIT-39](../../standard/rfc9260/catalog.md#rfc9260-init-39) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-40](../../standard/rfc9260/catalog.md#rfc9260-init-40) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-41](../../standard/rfc9260/catalog.md#rfc9260-init-41) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-42](../../standard/rfc9260/catalog.md#rfc9260-init-42) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-43](../../standard/rfc9260/catalog.md#rfc9260-init-43) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-44](../../standard/rfc9260/catalog.md#rfc9260-init-44) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-INIT-45](../../standard/rfc9260/catalog.md#rfc9260-init-45) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-46](../../standard/rfc9260/catalog.md#rfc9260-init-46) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-47](../../standard/rfc9260/catalog.md#rfc9260-init-47) | selected | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-INIT-48](../../standard/rfc9260/catalog.md#rfc9260-init-48) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-49](../../standard/rfc9260/catalog.md#rfc9260-init-49) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-50](../../standard/rfc9260/catalog.md#rfc9260-init-50) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-INIT-51](../../standard/rfc9260/catalog.md#rfc9260-init-51) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-INIT-52](../../standard/rfc9260/catalog.md#rfc9260-init-52) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-INIT-53](../../standard/rfc9260/catalog.md#rfc9260-init-53) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-INIT-54](../../standard/rfc9260/catalog.md#rfc9260-init-54) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-INIT-55](../../standard/rfc9260/catalog.md#rfc9260-init-55) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-INIT-56](../../standard/rfc9260/catalog.md#rfc9260-init-56) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-57](../../standard/rfc9260/catalog.md#rfc9260-init-57) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-58](../../standard/rfc9260/catalog.md#rfc9260-init-58) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-59](../../standard/rfc9260/catalog.md#rfc9260-init-59) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INIT-60](../../standard/rfc9260/catalog.md#rfc9260-init-60) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-61](../../standard/rfc9260/catalog.md#rfc9260-init-61) | covered | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-62](../../standard/rfc9260/catalog.md#rfc9260-init-62) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-63](../../standard/rfc9260/catalog.md#rfc9260-init-63) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-64](../../standard/rfc9260/catalog.md#rfc9260-init-64) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-65](../../standard/rfc9260/catalog.md#rfc9260-init-65) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-INIT-66](../../standard/rfc9260/catalog.md#rfc9260-init-66) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-1](../../standard/rfc9260/catalog.md#rfc9260-initack-1) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-2](../../standard/rfc9260/catalog.md#rfc9260-initack-2) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-3](../../standard/rfc9260/catalog.md#rfc9260-initack-3) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-4](../../standard/rfc9260/catalog.md#rfc9260-initack-4) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-5](../../standard/rfc9260/catalog.md#rfc9260-initack-5) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-6](../../standard/rfc9260/catalog.md#rfc9260-initack-6) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-INITACK-7](../../standard/rfc9260/catalog.md#rfc9260-initack-7) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-8](../../standard/rfc9260/catalog.md#rfc9260-initack-8) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-9](../../standard/rfc9260/catalog.md#rfc9260-initack-9) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-10](../../standard/rfc9260/catalog.md#rfc9260-initack-10) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-11](../../standard/rfc9260/catalog.md#rfc9260-initack-11) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-12](../../standard/rfc9260/catalog.md#rfc9260-initack-12) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-13](../../standard/rfc9260/catalog.md#rfc9260-initack-13) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-INITACK-14](../../standard/rfc9260/catalog.md#rfc9260-initack-14) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-15](../../standard/rfc9260/catalog.md#rfc9260-initack-15) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-16](../../standard/rfc9260/catalog.md#rfc9260-initack-16) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-17](../../standard/rfc9260/catalog.md#rfc9260-initack-17) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-18](../../standard/rfc9260/catalog.md#rfc9260-initack-18) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-19](../../standard/rfc9260/catalog.md#rfc9260-initack-19) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-20](../../standard/rfc9260/catalog.md#rfc9260-initack-20) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-21](../../standard/rfc9260/catalog.md#rfc9260-initack-21) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-22](../../standard/rfc9260/catalog.md#rfc9260-initack-22) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-23](../../standard/rfc9260/catalog.md#rfc9260-initack-23) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-24](../../standard/rfc9260/catalog.md#rfc9260-initack-24) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-INITACK-25](../../standard/rfc9260/catalog.md#rfc9260-initack-25) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-INITACK-26](../../standard/rfc9260/catalog.md#rfc9260-initack-26) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-27](../../standard/rfc9260/catalog.md#rfc9260-initack-27) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-28](../../standard/rfc9260/catalog.md#rfc9260-initack-28) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-29](../../standard/rfc9260/catalog.md#rfc9260-initack-29) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-30](../../standard/rfc9260/catalog.md#rfc9260-initack-30) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-31](../../standard/rfc9260/catalog.md#rfc9260-initack-31) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-32](../../standard/rfc9260/catalog.md#rfc9260-initack-32) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-33](../../standard/rfc9260/catalog.md#rfc9260-initack-33) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-34](../../standard/rfc9260/catalog.md#rfc9260-initack-34) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-35](../../standard/rfc9260/catalog.md#rfc9260-initack-35) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-36](../../standard/rfc9260/catalog.md#rfc9260-initack-36) | selected | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | `Rfc9260NumberOfStreams` | PASS |  |
| [RFC9260-INITACK-37](../../standard/rfc9260/catalog.md#rfc9260-initack-37) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-38](../../standard/rfc9260/catalog.md#rfc9260-initack-38) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-39](../../standard/rfc9260/catalog.md#rfc9260-initack-39) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-40](../../standard/rfc9260/catalog.md#rfc9260-initack-40) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-41](../../standard/rfc9260/catalog.md#rfc9260-initack-41) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-42](../../standard/rfc9260/catalog.md#rfc9260-initack-42) | selected | [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | `Rfc9260RandomInitialTsn` | FAIL | observation 4: the Initial TSNs are 1000 and 1000 for A, and 2000 and 2000 for Z, [gap 2](results.md#gap-2-defect--the-initial-tsns-are-constants) |
| [RFC9260-INITACK-43](../../standard/rfc9260/catalog.md#rfc9260-initack-43) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-44](../../standard/rfc9260/catalog.md#rfc9260-initack-44) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-45](../../standard/rfc9260/catalog.md#rfc9260-initack-45) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-INITACK-46](../../standard/rfc9260/catalog.md#rfc9260-initack-46) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-INITACK-47](../../standard/rfc9260/catalog.md#rfc9260-initack-47) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-48](../../standard/rfc9260/catalog.md#rfc9260-initack-48) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-49](../../standard/rfc9260/catalog.md#rfc9260-initack-49) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-50](../../standard/rfc9260/catalog.md#rfc9260-initack-50) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-51](../../standard/rfc9260/catalog.md#rfc9260-initack-51) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-52](../../standard/rfc9260/catalog.md#rfc9260-initack-52) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-53](../../standard/rfc9260/catalog.md#rfc9260-initack-53) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-54](../../standard/rfc9260/catalog.md#rfc9260-initack-54) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-INITACK-55](../../standard/rfc9260/catalog.md#rfc9260-initack-55) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-INITACK-56](../../standard/rfc9260/catalog.md#rfc9260-initack-56) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-INITACK-57](../../standard/rfc9260/catalog.md#rfc9260-initack-57) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-SACK-1](../../standard/rfc9260/catalog.md#rfc9260-sack-1) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-2](../../standard/rfc9260/catalog.md#rfc9260-sack-2) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-3](../../standard/rfc9260/catalog.md#rfc9260-sack-3) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-4](../../standard/rfc9260/catalog.md#rfc9260-sack-4) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-5](../../standard/rfc9260/catalog.md#rfc9260-sack-5) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-6](../../standard/rfc9260/catalog.md#rfc9260-sack-6) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-7](../../standard/rfc9260/catalog.md#rfc9260-sack-7) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-8](../../standard/rfc9260/catalog.md#rfc9260-sack-8) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-9](../../standard/rfc9260/catalog.md#rfc9260-sack-9) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-10](../../standard/rfc9260/catalog.md#rfc9260-sack-10) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-11](../../standard/rfc9260/catalog.md#rfc9260-sack-11) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SACK-12](../../standard/rfc9260/catalog.md#rfc9260-sack-12) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-13](../../standard/rfc9260/catalog.md#rfc9260-sack-13) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-14](../../standard/rfc9260/catalog.md#rfc9260-sack-14) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-15](../../standard/rfc9260/catalog.md#rfc9260-sack-15) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-16](../../standard/rfc9260/catalog.md#rfc9260-sack-16) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-17](../../standard/rfc9260/catalog.md#rfc9260-sack-17) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACK-18](../../standard/rfc9260/catalog.md#rfc9260-sack-18) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-19](../../standard/rfc9260/catalog.md#rfc9260-sack-19) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-20](../../standard/rfc9260/catalog.md#rfc9260-sack-20) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-21](../../standard/rfc9260/catalog.md#rfc9260-sack-21) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-22](../../standard/rfc9260/catalog.md#rfc9260-sack-22) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-23](../../standard/rfc9260/catalog.md#rfc9260-sack-23) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-24](../../standard/rfc9260/catalog.md#rfc9260-sack-24) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-25](../../standard/rfc9260/catalog.md#rfc9260-sack-25) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-26](../../standard/rfc9260/catalog.md#rfc9260-sack-26) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-27](../../standard/rfc9260/catalog.md#rfc9260-sack-27) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACK-28](../../standard/rfc9260/catalog.md#rfc9260-sack-28) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-HB-1](../../standard/rfc9260/catalog.md#rfc9260-hb-1) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-2](../../standard/rfc9260/catalog.md#rfc9260-hb-2) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-3](../../standard/rfc9260/catalog.md#rfc9260-hb-3) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-4](../../standard/rfc9260/catalog.md#rfc9260-hb-4) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-5](../../standard/rfc9260/catalog.md#rfc9260-hb-5) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-6](../../standard/rfc9260/catalog.md#rfc9260-hb-6) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-7](../../standard/rfc9260/catalog.md#rfc9260-hb-7) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-8](../../standard/rfc9260/catalog.md#rfc9260-hb-8) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-9](../../standard/rfc9260/catalog.md#rfc9260-hb-9) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-10](../../standard/rfc9260/catalog.md#rfc9260-hb-10) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-11](../../standard/rfc9260/catalog.md#rfc9260-hb-11) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-12](../../standard/rfc9260/catalog.md#rfc9260-hb-12) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-13](../../standard/rfc9260/catalog.md#rfc9260-hb-13) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-14](../../standard/rfc9260/catalog.md#rfc9260-hb-14) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-15](../../standard/rfc9260/catalog.md#rfc9260-hb-15) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-16](../../standard/rfc9260/catalog.md#rfc9260-hb-16) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-17](../../standard/rfc9260/catalog.md#rfc9260-hb-17) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-18](../../standard/rfc9260/catalog.md#rfc9260-hb-18) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-HB-19](../../standard/rfc9260/catalog.md#rfc9260-hb-19) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-ABORT-1](../../standard/rfc9260/catalog.md#rfc9260-abort-1) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-2](../../standard/rfc9260/catalog.md#rfc9260-abort-2) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-3](../../standard/rfc9260/catalog.md#rfc9260-abort-3) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-4](../../standard/rfc9260/catalog.md#rfc9260-abort-4) | later | — | — | — | level 3: a packet for which the receiver has no association |
| [RFC9260-ABORT-5](../../standard/rfc9260/catalog.md#rfc9260-abort-5) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ABORT-6](../../standard/rfc9260/catalog.md#rfc9260-abort-6) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-ABORT-7](../../standard/rfc9260/catalog.md#rfc9260-abort-7) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-8](../../standard/rfc9260/catalog.md#rfc9260-abort-8) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-9](../../standard/rfc9260/catalog.md#rfc9260-abort-9) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-10](../../standard/rfc9260/catalog.md#rfc9260-abort-10) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-11](../../standard/rfc9260/catalog.md#rfc9260-abort-11) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-12](../../standard/rfc9260/catalog.md#rfc9260-abort-12) | later | — | — | — | level 3: a packet for which the receiver has no association |
| [RFC9260-ABORT-13](../../standard/rfc9260/catalog.md#rfc9260-abort-13) | later | — | — | — | level 3: a packet for which the receiver has no association |
| [RFC9260-ABORT-14](../../standard/rfc9260/catalog.md#rfc9260-abort-14) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-15](../../standard/rfc9260/catalog.md#rfc9260-abort-15) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ABORT-16](../../standard/rfc9260/catalog.md#rfc9260-abort-16) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-SHUT-1](../../standard/rfc9260/catalog.md#rfc9260-shut-1) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-2](../../standard/rfc9260/catalog.md#rfc9260-shut-2) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-3](../../standard/rfc9260/catalog.md#rfc9260-shut-3) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-4](../../standard/rfc9260/catalog.md#rfc9260-shut-4) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-5](../../standard/rfc9260/catalog.md#rfc9260-shut-5) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-6](../../standard/rfc9260/catalog.md#rfc9260-shut-6) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-7](../../standard/rfc9260/catalog.md#rfc9260-shut-7) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-8](../../standard/rfc9260/catalog.md#rfc9260-shut-8) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SHUT-9](../../standard/rfc9260/catalog.md#rfc9260-shut-9) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SHUT-10](../../standard/rfc9260/catalog.md#rfc9260-shut-10) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-11](../../standard/rfc9260/catalog.md#rfc9260-shut-11) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-12](../../standard/rfc9260/catalog.md#rfc9260-shut-12) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-13](../../standard/rfc9260/catalog.md#rfc9260-shut-13) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-14](../../standard/rfc9260/catalog.md#rfc9260-shut-14) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-15](../../standard/rfc9260/catalog.md#rfc9260-shut-15) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-16](../../standard/rfc9260/catalog.md#rfc9260-shut-16) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-17](../../standard/rfc9260/catalog.md#rfc9260-shut-17) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-18](../../standard/rfc9260/catalog.md#rfc9260-shut-18) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-19](../../standard/rfc9260/catalog.md#rfc9260-shut-19) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUT-20](../../standard/rfc9260/catalog.md#rfc9260-shut-20) | later | — | — | — | level 3: a packet for which the receiver has no association |
| [RFC9260-SHUT-21](../../standard/rfc9260/catalog.md#rfc9260-shut-21) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-ERR-1](../../standard/rfc9260/catalog.md#rfc9260-err-1) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-2](../../standard/rfc9260/catalog.md#rfc9260-err-2) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-3](../../standard/rfc9260/catalog.md#rfc9260-err-3) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-4](../../standard/rfc9260/catalog.md#rfc9260-err-4) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-5](../../standard/rfc9260/catalog.md#rfc9260-err-5) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-6](../../standard/rfc9260/catalog.md#rfc9260-err-6) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-7](../../standard/rfc9260/catalog.md#rfc9260-err-7) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-8](../../standard/rfc9260/catalog.md#rfc9260-err-8) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-9](../../standard/rfc9260/catalog.md#rfc9260-err-9) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-10](../../standard/rfc9260/catalog.md#rfc9260-err-10) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-11](../../standard/rfc9260/catalog.md#rfc9260-err-11) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-12](../../standard/rfc9260/catalog.md#rfc9260-err-12) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-13](../../standard/rfc9260/catalog.md#rfc9260-err-13) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-14](../../standard/rfc9260/catalog.md#rfc9260-err-14) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-15](../../standard/rfc9260/catalog.md#rfc9260-err-15) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-16](../../standard/rfc9260/catalog.md#rfc9260-err-16) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-17](../../standard/rfc9260/catalog.md#rfc9260-err-17) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-18](../../standard/rfc9260/catalog.md#rfc9260-err-18) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-19](../../standard/rfc9260/catalog.md#rfc9260-err-19) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-20](../../standard/rfc9260/catalog.md#rfc9260-err-20) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-21](../../standard/rfc9260/catalog.md#rfc9260-err-21) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-ERR-22](../../standard/rfc9260/catalog.md#rfc9260-err-22) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-ERR-23](../../standard/rfc9260/catalog.md#rfc9260-err-23) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-ERR-24](../../standard/rfc9260/catalog.md#rfc9260-err-24) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-ERR-25](../../standard/rfc9260/catalog.md#rfc9260-err-25) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-ERR-26](../../standard/rfc9260/catalog.md#rfc9260-err-26) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-27](../../standard/rfc9260/catalog.md#rfc9260-err-27) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-28](../../standard/rfc9260/catalog.md#rfc9260-err-28) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-29](../../standard/rfc9260/catalog.md#rfc9260-err-29) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-30](../../standard/rfc9260/catalog.md#rfc9260-err-30) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-31](../../standard/rfc9260/catalog.md#rfc9260-err-31) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ERR-32](../../standard/rfc9260/catalog.md#rfc9260-err-32) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ERR-33](../../standard/rfc9260/catalog.md#rfc9260-err-33) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ERR-34](../../standard/rfc9260/catalog.md#rfc9260-err-34) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-35](../../standard/rfc9260/catalog.md#rfc9260-err-35) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-36](../../standard/rfc9260/catalog.md#rfc9260-err-36) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ERR-37](../../standard/rfc9260/catalog.md#rfc9260-err-37) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ERR-38](../../standard/rfc9260/catalog.md#rfc9260-err-38) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ERR-39](../../standard/rfc9260/catalog.md#rfc9260-err-39) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-ERR-40](../../standard/rfc9260/catalog.md#rfc9260-err-40) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-41](../../standard/rfc9260/catalog.md#rfc9260-err-41) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-42](../../standard/rfc9260/catalog.md#rfc9260-err-42) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-43](../../standard/rfc9260/catalog.md#rfc9260-err-43) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-44](../../standard/rfc9260/catalog.md#rfc9260-err-44) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-45](../../standard/rfc9260/catalog.md#rfc9260-err-45) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-46](../../standard/rfc9260/catalog.md#rfc9260-err-46) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-47](../../standard/rfc9260/catalog.md#rfc9260-err-47) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-48](../../standard/rfc9260/catalog.md#rfc9260-err-48) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-49](../../standard/rfc9260/catalog.md#rfc9260-err-49) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-ERR-50](../../standard/rfc9260/catalog.md#rfc9260-err-50) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-51](../../standard/rfc9260/catalog.md#rfc9260-err-51) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbortCause` | FAIL (expected) | observation 5: the ABORT chunk holds no error cause, [gap 5](results.md#gap-5-unimplemented-feature--no-user-initiated-abort-error-cause) |
| [RFC9260-ERR-52](../../standard/rfc9260/catalog.md#rfc9260-err-52) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-53](../../standard/rfc9260/catalog.md#rfc9260-err-53) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-ERR-54](../../standard/rfc9260/catalog.md#rfc9260-err-54) | later | — | — | — | level 3: the fault that each error cause reports |
| [RFC9260-COOKIE-1](../../standard/rfc9260/catalog.md#rfc9260-cookie-1) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-2](../../standard/rfc9260/catalog.md#rfc9260-cookie-2) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-3](../../standard/rfc9260/catalog.md#rfc9260-cookie-3) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-4](../../standard/rfc9260/catalog.md#rfc9260-cookie-4) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-5](../../standard/rfc9260/catalog.md#rfc9260-cookie-5) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | FAIL | observation 3: the COOKIE ECHO chunk has the Length 84 and 4 octets after the cookie of 76 octets, [gap 1](results.md#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long) |
| [RFC9260-COOKIE-6](../../standard/rfc9260/catalog.md#rfc9260-cookie-6) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | FAIL | observation 3: the COOKIE ECHO chunk has the Length 84 and 4 octets after the cookie of 76 octets, [gap 1](results.md#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long) |
| [RFC9260-COOKIE-7](../../standard/rfc9260/catalog.md#rfc9260-cookie-7) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-8](../../standard/rfc9260/catalog.md#rfc9260-cookie-8) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | FAIL | observation 3: the COOKIE ECHO chunk has the Length 84 and 4 octets after the cookie of 76 octets, [gap 1](results.md#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long) |
| [RFC9260-COOKIE-9](../../standard/rfc9260/catalog.md#rfc9260-cookie-9) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-10](../../standard/rfc9260/catalog.md#rfc9260-cookie-10) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | FAIL | observation 3: the COOKIE ECHO chunk has the Length 84 and 4 octets after the cookie of 76 octets, [gap 1](results.md#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long) |
| [RFC9260-COOKIE-11](../../standard/rfc9260/catalog.md#rfc9260-cookie-11) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-12](../../standard/rfc9260/catalog.md#rfc9260-cookie-12) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | FAIL | observation 3: the COOKIE ECHO chunk has the Length 84 and 4 octets after the cookie of 76 octets, [gap 1](results.md#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long) |
| [RFC9260-COOKIE-13](../../standard/rfc9260/catalog.md#rfc9260-cookie-13) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-14](../../standard/rfc9260/catalog.md#rfc9260-cookie-14) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-15](../../standard/rfc9260/catalog.md#rfc9260-cookie-15) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-16](../../standard/rfc9260/catalog.md#rfc9260-cookie-16) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-17](../../standard/rfc9260/catalog.md#rfc9260-cookie-17) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-COOKIE-18](../../standard/rfc9260/catalog.md#rfc9260-cookie-18) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-STATE-1](../../standard/rfc9260/catalog.md#rfc9260-state-1) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-STATE-2](../../standard/rfc9260/catalog.md#rfc9260-state-2) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-STATE-3](../../standard/rfc9260/catalog.md#rfc9260-state-3) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-STATE-4](../../standard/rfc9260/catalog.md#rfc9260-state-4) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-STATE-5](../../standard/rfc9260/catalog.md#rfc9260-state-5) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-STATE-6](../../standard/rfc9260/catalog.md#rfc9260-state-6) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-STATE-7](../../standard/rfc9260/catalog.md#rfc9260-state-7) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-STATE-8](../../standard/rfc9260/catalog.md#rfc9260-state-8) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-STATE-9](../../standard/rfc9260/catalog.md#rfc9260-state-9) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-STATE-10](../../standard/rfc9260/catalog.md#rfc9260-state-10) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-STATE-11](../../standard/rfc9260/catalog.md#rfc9260-state-11) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-STATE-12](../../standard/rfc9260/catalog.md#rfc9260-state-12) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-STATE-13](../../standard/rfc9260/catalog.md#rfc9260-state-13) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-STATE-14](../../standard/rfc9260/catalog.md#rfc9260-state-14) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-STATE-15](../../standard/rfc9260/catalog.md#rfc9260-state-15) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-STATE-16](../../standard/rfc9260/catalog.md#rfc9260-state-16) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-STATE-17](../../standard/rfc9260/catalog.md#rfc9260-state-17) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-STATE-18](../../standard/rfc9260/catalog.md#rfc9260-state-18) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-STATE-19](../../standard/rfc9260/catalog.md#rfc9260-state-19) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-STATE-20](../../standard/rfc9260/catalog.md#rfc9260-state-20) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-STATE-21](../../standard/rfc9260/catalog.md#rfc9260-state-21) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-STATE-22](../../standard/rfc9260/catalog.md#rfc9260-state-22) | selected | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-STATE-23](../../standard/rfc9260/catalog.md#rfc9260-state-23) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-STATE-24](../../standard/rfc9260/catalog.md#rfc9260-state-24) | selected | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-STATE-25](../../standard/rfc9260/catalog.md#rfc9260-state-25) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-ASSOC-1](../../standard/rfc9260/catalog.md#rfc9260-assoc-1) | selected | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | `Rfc9260FirstDataChunk` | PASS |  |
| [RFC9260-ASSOC-2](../../standard/rfc9260/catalog.md#rfc9260-assoc-2) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-ASSOC-3](../../standard/rfc9260/catalog.md#rfc9260-assoc-3) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-ASSOC-4](../../standard/rfc9260/catalog.md#rfc9260-assoc-4) | covered | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | `Rfc9260FirstDataChunk` | PASS |  |
| [RFC9260-ASSOC-5](../../standard/rfc9260/catalog.md#rfc9260-assoc-5) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-ASSOC-6](../../standard/rfc9260/catalog.md#rfc9260-assoc-6) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-ASSOC-7](../../standard/rfc9260/catalog.md#rfc9260-assoc-7) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-ASSOC-8](../../standard/rfc9260/catalog.md#rfc9260-assoc-8) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ASSOC-9](../../standard/rfc9260/catalog.md#rfc9260-assoc-9) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-ASSOC-10](../../standard/rfc9260/catalog.md#rfc9260-assoc-10) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-ASSOC-11](../../standard/rfc9260/catalog.md#rfc9260-assoc-11) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-ASSOC-12](../../standard/rfc9260/catalog.md#rfc9260-assoc-12) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-ASSOC-13](../../standard/rfc9260/catalog.md#rfc9260-assoc-13) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-ASSOC-14](../../standard/rfc9260/catalog.md#rfc9260-assoc-14) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ASSOC-15](../../standard/rfc9260/catalog.md#rfc9260-assoc-15) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-ASSOC-16](../../standard/rfc9260/catalog.md#rfc9260-assoc-16) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-ASSOC-17](../../standard/rfc9260/catalog.md#rfc9260-assoc-17) | selected | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | `Rfc9260FirstDataChunk` | PASS |  |
| [RFC9260-ASSOC-18](../../standard/rfc9260/catalog.md#rfc9260-assoc-18) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-ASSOC-19](../../standard/rfc9260/catalog.md#rfc9260-assoc-19) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-ASSOC-20](../../standard/rfc9260/catalog.md#rfc9260-assoc-20) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-ASSOC-21](../../standard/rfc9260/catalog.md#rfc9260-assoc-21) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ASSOC-22](../../standard/rfc9260/catalog.md#rfc9260-assoc-22) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-ASSOC-23](../../standard/rfc9260/catalog.md#rfc9260-assoc-23) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-ASSOC-24](../../standard/rfc9260/catalog.md#rfc9260-assoc-24) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-ASSOC-25](../../standard/rfc9260/catalog.md#rfc9260-assoc-25) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ASSOC-26](../../standard/rfc9260/catalog.md#rfc9260-assoc-26) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ASSOC-27](../../standard/rfc9260/catalog.md#rfc9260-assoc-27) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ASSOC-28](../../standard/rfc9260/catalog.md#rfc9260-assoc-28) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-ASSOC-29](../../standard/rfc9260/catalog.md#rfc9260-assoc-29) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-ASSOC-30](../../standard/rfc9260/catalog.md#rfc9260-assoc-30) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-ASSOC-31](../../standard/rfc9260/catalog.md#rfc9260-assoc-31) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-ASSOC-32](../../standard/rfc9260/catalog.md#rfc9260-assoc-32) | selected | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | `Rfc9260FirstDataChunk` | PASS |  |
| [RFC9260-ASSOC-33](../../standard/rfc9260/catalog.md#rfc9260-assoc-33) | covered | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | `Rfc9260FirstDataChunk` | PASS |  |
| [RFC9260-ASSOC-34](../../standard/rfc9260/catalog.md#rfc9260-assoc-34) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-ASSOC-35](../../standard/rfc9260/catalog.md#rfc9260-assoc-35) | selected | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | `Rfc9260NumberOfStreams` | PASS |  |
| [RFC9260-ASSOC-36](../../standard/rfc9260/catalog.md#rfc9260-assoc-36) | selected | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | `Rfc9260NumberOfStreams` | PASS |  |
| [RFC9260-ASSOC-37](../../standard/rfc9260/catalog.md#rfc9260-assoc-37) | covered | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | `Rfc9260NumberOfStreams` | PASS |  |
| [RFC9260-ASSOC-38](../../standard/rfc9260/catalog.md#rfc9260-assoc-38) | covered | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | `Rfc9260NumberOfStreams` | PASS |  |
| [RFC9260-ASSOC-39](../../standard/rfc9260/catalog.md#rfc9260-assoc-39) | selected | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | `Rfc9260NumberOfStreams` | PASS |  |
| [RFC9260-ADDR-1](../../standard/rfc9260/catalog.md#rfc9260-addr-1) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-2](../../standard/rfc9260/catalog.md#rfc9260-addr-2) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-ADDR-3](../../standard/rfc9260/catalog.md#rfc9260-addr-3) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-ADDR-4](../../standard/rfc9260/catalog.md#rfc9260-addr-4) | later | — | — | — | level 3: a crafted INIT or INIT ACK chunk |
| [RFC9260-ADDR-5](../../standard/rfc9260/catalog.md#rfc9260-addr-5) | selected | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-ADDR-6](../../standard/rfc9260/catalog.md#rfc9260-addr-6) | selected | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-ADDR-7](../../standard/rfc9260/catalog.md#rfc9260-addr-7) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-ADDR-8](../../standard/rfc9260/catalog.md#rfc9260-addr-8) | selected | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-ADDR-9](../../standard/rfc9260/catalog.md#rfc9260-addr-9) | selected | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-ADDR-10](../../standard/rfc9260/catalog.md#rfc9260-addr-10) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-ADDR-11](../../standard/rfc9260/catalog.md#rfc9260-addr-11) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-12](../../standard/rfc9260/catalog.md#rfc9260-addr-12) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-13](../../standard/rfc9260/catalog.md#rfc9260-addr-13) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-14](../../standard/rfc9260/catalog.md#rfc9260-addr-14) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-15](../../standard/rfc9260/catalog.md#rfc9260-addr-15) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-16](../../standard/rfc9260/catalog.md#rfc9260-addr-16) | owed | — | — | — | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-SCOOK-1](../../standard/rfc9260/catalog.md#rfc9260-scook-1) | covered | [The INIT ACK chunk](../../protocol/sctp/checks/setup.md#the-init-ack-chunk) | `Rfc9260InitAckChunk` | PASS |  |
| [RFC9260-SCOOK-2](../../standard/rfc9260/catalog.md#rfc9260-scook-2) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-3](../../standard/rfc9260/catalog.md#rfc9260-scook-3) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-4](../../standard/rfc9260/catalog.md#rfc9260-scook-4) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-5](../../standard/rfc9260/catalog.md#rfc9260-scook-5) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-6](../../standard/rfc9260/catalog.md#rfc9260-scook-6) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-7](../../standard/rfc9260/catalog.md#rfc9260-scook-7) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-8](../../standard/rfc9260/catalog.md#rfc9260-scook-8) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-9](../../standard/rfc9260/catalog.md#rfc9260-scook-9) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-10](../../standard/rfc9260/catalog.md#rfc9260-scook-10) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-11](../../standard/rfc9260/catalog.md#rfc9260-scook-11) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-12](../../standard/rfc9260/catalog.md#rfc9260-scook-12) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-13](../../standard/rfc9260/catalog.md#rfc9260-scook-13) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-SCOOK-14](../../standard/rfc9260/catalog.md#rfc9260-scook-14) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-SCOOK-15](../../standard/rfc9260/catalog.md#rfc9260-scook-15) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SCOOK-16](../../standard/rfc9260/catalog.md#rfc9260-scook-16) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SCOOK-17](../../standard/rfc9260/catalog.md#rfc9260-scook-17) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SCOOK-18](../../standard/rfc9260/catalog.md#rfc9260-scook-18) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-19](../../standard/rfc9260/catalog.md#rfc9260-scook-19) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-20](../../standard/rfc9260/catalog.md#rfc9260-scook-20) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-21](../../standard/rfc9260/catalog.md#rfc9260-scook-21) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-22](../../standard/rfc9260/catalog.md#rfc9260-scook-22) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-23](../../standard/rfc9260/catalog.md#rfc9260-scook-23) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-24](../../standard/rfc9260/catalog.md#rfc9260-scook-24) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-25](../../standard/rfc9260/catalog.md#rfc9260-scook-25) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-26](../../standard/rfc9260/catalog.md#rfc9260-scook-26) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-SCOOK-27](../../standard/rfc9260/catalog.md#rfc9260-scook-27) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-SCOOK-28](../../standard/rfc9260/catalog.md#rfc9260-scook-28) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-SCOOK-29](../../standard/rfc9260/catalog.md#rfc9260-scook-29) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-SCOOK-30](../../standard/rfc9260/catalog.md#rfc9260-scook-30) | selected | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-SCOOK-31](../../standard/rfc9260/catalog.md#rfc9260-scook-31) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-SCOOK-32](../../standard/rfc9260/catalog.md#rfc9260-scook-32) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SCOOK-33](../../standard/rfc9260/catalog.md#rfc9260-scook-33) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-DUP-1](../../standard/rfc9260/catalog.md#rfc9260-dup-1) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-2](../../standard/rfc9260/catalog.md#rfc9260-dup-2) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-3](../../standard/rfc9260/catalog.md#rfc9260-dup-3) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-4](../../standard/rfc9260/catalog.md#rfc9260-dup-4) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-5](../../standard/rfc9260/catalog.md#rfc9260-dup-5) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-6](../../standard/rfc9260/catalog.md#rfc9260-dup-6) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-7](../../standard/rfc9260/catalog.md#rfc9260-dup-7) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-8](../../standard/rfc9260/catalog.md#rfc9260-dup-8) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-9](../../standard/rfc9260/catalog.md#rfc9260-dup-9) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-10](../../standard/rfc9260/catalog.md#rfc9260-dup-10) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-11](../../standard/rfc9260/catalog.md#rfc9260-dup-11) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-12](../../standard/rfc9260/catalog.md#rfc9260-dup-12) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-13](../../standard/rfc9260/catalog.md#rfc9260-dup-13) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-14](../../standard/rfc9260/catalog.md#rfc9260-dup-14) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-15](../../standard/rfc9260/catalog.md#rfc9260-dup-15) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-16](../../standard/rfc9260/catalog.md#rfc9260-dup-16) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-17](../../standard/rfc9260/catalog.md#rfc9260-dup-17) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-18](../../standard/rfc9260/catalog.md#rfc9260-dup-18) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-19](../../standard/rfc9260/catalog.md#rfc9260-dup-19) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-20](../../standard/rfc9260/catalog.md#rfc9260-dup-20) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-21](../../standard/rfc9260/catalog.md#rfc9260-dup-21) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-22](../../standard/rfc9260/catalog.md#rfc9260-dup-22) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-23](../../standard/rfc9260/catalog.md#rfc9260-dup-23) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-24](../../standard/rfc9260/catalog.md#rfc9260-dup-24) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-25](../../standard/rfc9260/catalog.md#rfc9260-dup-25) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-26](../../standard/rfc9260/catalog.md#rfc9260-dup-26) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-27](../../standard/rfc9260/catalog.md#rfc9260-dup-27) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-28](../../standard/rfc9260/catalog.md#rfc9260-dup-28) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-29](../../standard/rfc9260/catalog.md#rfc9260-dup-29) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-30](../../standard/rfc9260/catalog.md#rfc9260-dup-30) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-31](../../standard/rfc9260/catalog.md#rfc9260-dup-31) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-32](../../standard/rfc9260/catalog.md#rfc9260-dup-32) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-33](../../standard/rfc9260/catalog.md#rfc9260-dup-33) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-34](../../standard/rfc9260/catalog.md#rfc9260-dup-34) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-35](../../standard/rfc9260/catalog.md#rfc9260-dup-35) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-36](../../standard/rfc9260/catalog.md#rfc9260-dup-36) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-37](../../standard/rfc9260/catalog.md#rfc9260-dup-37) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-38](../../standard/rfc9260/catalog.md#rfc9260-dup-38) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-39](../../standard/rfc9260/catalog.md#rfc9260-dup-39) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-40](../../standard/rfc9260/catalog.md#rfc9260-dup-40) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-41](../../standard/rfc9260/catalog.md#rfc9260-dup-41) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-42](../../standard/rfc9260/catalog.md#rfc9260-dup-42) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-43](../../standard/rfc9260/catalog.md#rfc9260-dup-43) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-44](../../standard/rfc9260/catalog.md#rfc9260-dup-44) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-45](../../standard/rfc9260/catalog.md#rfc9260-dup-45) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-46](../../standard/rfc9260/catalog.md#rfc9260-dup-46) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-47](../../standard/rfc9260/catalog.md#rfc9260-dup-47) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-48](../../standard/rfc9260/catalog.md#rfc9260-dup-48) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-49](../../standard/rfc9260/catalog.md#rfc9260-dup-49) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-50](../../standard/rfc9260/catalog.md#rfc9260-dup-50) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-51](../../standard/rfc9260/catalog.md#rfc9260-dup-51) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-52](../../standard/rfc9260/catalog.md#rfc9260-dup-52) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-53](../../standard/rfc9260/catalog.md#rfc9260-dup-53) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-54](../../standard/rfc9260/catalog.md#rfc9260-dup-54) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-55](../../standard/rfc9260/catalog.md#rfc9260-dup-55) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-DUP-56](../../standard/rfc9260/catalog.md#rfc9260-dup-56) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-DUP-57](../../standard/rfc9260/catalog.md#rfc9260-dup-57) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-DUP-58](../../standard/rfc9260/catalog.md#rfc9260-dup-58) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-DUP-59](../../standard/rfc9260/catalog.md#rfc9260-dup-59) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-DUP-60](../../standard/rfc9260/catalog.md#rfc9260-dup-60) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-DUP-61](../../standard/rfc9260/catalog.md#rfc9260-dup-61) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-DUP-62](../../standard/rfc9260/catalog.md#rfc9260-dup-62) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-DUP-63](../../standard/rfc9260/catalog.md#rfc9260-dup-63) | later | — | — | — | level 3 and 4: a changed cookie, or one older than its lifespan |
| [RFC9260-TAG-1](../../standard/rfc9260/catalog.md#rfc9260-tag-1) | selected | [The INIT chunk](../../protocol/sctp/checks/setup.md#the-init-chunk) | `Rfc9260InitChunk` | PASS |  |
| [RFC9260-TAG-2](../../standard/rfc9260/catalog.md#rfc9260-tag-2) | covered | [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | `Rfc9260NewTagsForNewAssociation` | PASS |  |
| [RFC9260-TAG-3](../../standard/rfc9260/catalog.md#rfc9260-tag-3) | selected | [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | `Rfc9260NewTagsForNewAssociation` | PASS |  |
| [RFC9260-TAG-4](../../standard/rfc9260/catalog.md#rfc9260-tag-4) | selected | [The tags and the Initial TSNs of two associations](../../protocol/sctp/checks/setup.md#the-tags-and-the-initial-tsns-of-two-associations) | `Rfc9260NewTagsForNewAssociation` | PASS |  |
| [RFC9260-TAG-5](../../standard/rfc9260/catalog.md#rfc9260-tag-5) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-6](../../standard/rfc9260/catalog.md#rfc9260-tag-6) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-7](../../standard/rfc9260/catalog.md#rfc9260-tag-7) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-8](../../standard/rfc9260/catalog.md#rfc9260-tag-8) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-9](../../standard/rfc9260/catalog.md#rfc9260-tag-9) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-10](../../standard/rfc9260/catalog.md#rfc9260-tag-10) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-11](../../standard/rfc9260/catalog.md#rfc9260-tag-11) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-12](../../standard/rfc9260/catalog.md#rfc9260-tag-12) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-TAG-13](../../standard/rfc9260/catalog.md#rfc9260-tag-13) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-TAG-14](../../standard/rfc9260/catalog.md#rfc9260-tag-14) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-TAG-15](../../standard/rfc9260/catalog.md#rfc9260-tag-15) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-TAG-16](../../standard/rfc9260/catalog.md#rfc9260-tag-16) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-TAG-17](../../standard/rfc9260/catalog.md#rfc9260-tag-17) | selected | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-18](../../standard/rfc9260/catalog.md#rfc9260-tag-18) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-19](../../standard/rfc9260/catalog.md#rfc9260-tag-19) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-20](../../standard/rfc9260/catalog.md#rfc9260-tag-20) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-21](../../standard/rfc9260/catalog.md#rfc9260-tag-21) | later | — | — | — | level 3: a primary path that stops working |
| [RFC9260-TAG-22](../../standard/rfc9260/catalog.md#rfc9260-tag-22) | covered | [Path verification](../../protocol/sctp/checks/multihoming.md#path-verification) | `Rfc9260PathVerification` | PASS |  |
| [RFC9260-TAG-23](../../standard/rfc9260/catalog.md#rfc9260-tag-23) | later | — | — | — | level 3: a primary path that stops working |
| [RFC9260-XMIT-1](../../standard/rfc9260/catalog.md#rfc9260-xmit-1) | selected | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | `Rfc9260FirstDataChunk` | PASS |  |
| [RFC9260-XMIT-2](../../standard/rfc9260/catalog.md#rfc9260-xmit-2) | covered | [The COOKIE ECHO and the COOKIE ACK chunks](../../protocol/sctp/checks/setup.md#the-cookie-echo-and-the-cookie-ack-chunks) | `Rfc9260CookieEchoCookieAck` | PASS | observations 2, 4, 5 and 6 held: the test found no violation of them, and the association came up |
| [RFC9260-XMIT-3](../../standard/rfc9260/catalog.md#rfc9260-xmit-3) | covered | [The first DATA chunk of the association](../../protocol/sctp/checks/setup.md#the-first-data-chunk-of-the-association) | `Rfc9260FirstDataChunk` | PASS |  |
| [RFC9260-XMIT-4](../../standard/rfc9260/catalog.md#rfc9260-xmit-4) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-XMIT-5](../../standard/rfc9260/catalog.md#rfc9260-xmit-5) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-XMIT-6](../../standard/rfc9260/catalog.md#rfc9260-xmit-6) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-XMIT-7](../../standard/rfc9260/catalog.md#rfc9260-xmit-7) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-XMIT-8](../../standard/rfc9260/catalog.md#rfc9260-xmit-8) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-XMIT-9](../../standard/rfc9260/catalog.md#rfc9260-xmit-9) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-XMIT-10](../../standard/rfc9260/catalog.md#rfc9260-xmit-10) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-XMIT-11](../../standard/rfc9260/catalog.md#rfc9260-xmit-11) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-XMIT-12](../../standard/rfc9260/catalog.md#rfc9260-xmit-12) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-XMIT-13](../../standard/rfc9260/catalog.md#rfc9260-xmit-13) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-XMIT-14](../../standard/rfc9260/catalog.md#rfc9260-xmit-14) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-XMIT-15](../../standard/rfc9260/catalog.md#rfc9260-xmit-15) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-XMIT-16](../../standard/rfc9260/catalog.md#rfc9260-xmit-16) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-XMIT-17](../../standard/rfc9260/catalog.md#rfc9260-xmit-17) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-XMIT-18](../../standard/rfc9260/catalog.md#rfc9260-xmit-18) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-XMIT-19](../../standard/rfc9260/catalog.md#rfc9260-xmit-19) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-XMIT-20](../../standard/rfc9260/catalog.md#rfc9260-xmit-20) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-21](../../standard/rfc9260/catalog.md#rfc9260-xmit-21) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-22](../../standard/rfc9260/catalog.md#rfc9260-xmit-22) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-23](../../standard/rfc9260/catalog.md#rfc9260-xmit-23) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-24](../../standard/rfc9260/catalog.md#rfc9260-xmit-24) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-25](../../standard/rfc9260/catalog.md#rfc9260-xmit-25) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-26](../../standard/rfc9260/catalog.md#rfc9260-xmit-26) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-27](../../standard/rfc9260/catalog.md#rfc9260-xmit-27) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-28](../../standard/rfc9260/catalog.md#rfc9260-xmit-28) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-29](../../standard/rfc9260/catalog.md#rfc9260-xmit-29) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-30](../../standard/rfc9260/catalog.md#rfc9260-xmit-30) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-31](../../standard/rfc9260/catalog.md#rfc9260-xmit-31) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-32](../../standard/rfc9260/catalog.md#rfc9260-xmit-32) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-33](../../standard/rfc9260/catalog.md#rfc9260-xmit-33) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-34](../../standard/rfc9260/catalog.md#rfc9260-xmit-34) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-35](../../standard/rfc9260/catalog.md#rfc9260-xmit-35) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-36](../../standard/rfc9260/catalog.md#rfc9260-xmit-36) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-37](../../standard/rfc9260/catalog.md#rfc9260-xmit-37) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-38](../../standard/rfc9260/catalog.md#rfc9260-xmit-38) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-39](../../standard/rfc9260/catalog.md#rfc9260-xmit-39) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-40](../../standard/rfc9260/catalog.md#rfc9260-xmit-40) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-41](../../standard/rfc9260/catalog.md#rfc9260-xmit-41) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-XMIT-42](../../standard/rfc9260/catalog.md#rfc9260-xmit-42) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-XMIT-43](../../standard/rfc9260/catalog.md#rfc9260-xmit-43) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-XMIT-44](../../standard/rfc9260/catalog.md#rfc9260-xmit-44) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-XMIT-45](../../standard/rfc9260/catalog.md#rfc9260-xmit-45) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-46](../../standard/rfc9260/catalog.md#rfc9260-xmit-46) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-XMIT-47](../../standard/rfc9260/catalog.md#rfc9260-xmit-47) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-XMIT-48](../../standard/rfc9260/catalog.md#rfc9260-xmit-48) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-XMIT-49](../../standard/rfc9260/catalog.md#rfc9260-xmit-49) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-XMIT-50](../../standard/rfc9260/catalog.md#rfc9260-xmit-50) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-XMIT-51](../../standard/rfc9260/catalog.md#rfc9260-xmit-51) | owed | — | — | — | a long association: 65536 messages in one stream, or more than 2^31 TSNs |
| [RFC9260-XMIT-52](../../standard/rfc9260/catalog.md#rfc9260-xmit-52) | owed | — | — | — | a long association: 65536 messages in one stream, or more than 2^31 TSNs |
| [RFC9260-XMIT-53](../../standard/rfc9260/catalog.md#rfc9260-xmit-53) | owed | — | — | — | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-XMIT-54](../../standard/rfc9260/catalog.md#rfc9260-xmit-54) | owed | — | — | — | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-ACK-1](../../standard/rfc9260/catalog.md#rfc9260-ack-1) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-2](../../standard/rfc9260/catalog.md#rfc9260-ack-2) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-3](../../standard/rfc9260/catalog.md#rfc9260-ack-3) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-4](../../standard/rfc9260/catalog.md#rfc9260-ack-4) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-5](../../standard/rfc9260/catalog.md#rfc9260-ack-5) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-6](../../standard/rfc9260/catalog.md#rfc9260-ack-6) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-7](../../standard/rfc9260/catalog.md#rfc9260-ack-7) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ACK-8](../../standard/rfc9260/catalog.md#rfc9260-ack-8) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-9](../../standard/rfc9260/catalog.md#rfc9260-ack-9) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ACK-10](../../standard/rfc9260/catalog.md#rfc9260-ack-10) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-11](../../standard/rfc9260/catalog.md#rfc9260-ack-11) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-12](../../standard/rfc9260/catalog.md#rfc9260-ack-12) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-13](../../standard/rfc9260/catalog.md#rfc9260-ack-13) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-14](../../standard/rfc9260/catalog.md#rfc9260-ack-14) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ACK-15](../../standard/rfc9260/catalog.md#rfc9260-ack-15) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ACK-16](../../standard/rfc9260/catalog.md#rfc9260-ack-16) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-ACK-17](../../standard/rfc9260/catalog.md#rfc9260-ack-17) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-18](../../standard/rfc9260/catalog.md#rfc9260-ack-18) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-ACK-19](../../standard/rfc9260/catalog.md#rfc9260-ack-19) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-20](../../standard/rfc9260/catalog.md#rfc9260-ack-20) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-21](../../standard/rfc9260/catalog.md#rfc9260-ack-21) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-22](../../standard/rfc9260/catalog.md#rfc9260-ack-22) | later | — | — | — | level 3: a path MTU that drops, or a loss pattern with many gaps |
| [RFC9260-ACK-23](../../standard/rfc9260/catalog.md#rfc9260-ack-23) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-24](../../standard/rfc9260/catalog.md#rfc9260-ack-24) | owed | — | — | — | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-ACK-25](../../standard/rfc9260/catalog.md#rfc9260-ack-25) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-26](../../standard/rfc9260/catalog.md#rfc9260-ack-26) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-27](../../standard/rfc9260/catalog.md#rfc9260-ack-27) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-28](../../standard/rfc9260/catalog.md#rfc9260-ack-28) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-29](../../standard/rfc9260/catalog.md#rfc9260-ack-29) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-30](../../standard/rfc9260/catalog.md#rfc9260-ack-30) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-31](../../standard/rfc9260/catalog.md#rfc9260-ack-31) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-32](../../standard/rfc9260/catalog.md#rfc9260-ack-32) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-33](../../standard/rfc9260/catalog.md#rfc9260-ack-33) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-34](../../standard/rfc9260/catalog.md#rfc9260-ack-34) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-35](../../standard/rfc9260/catalog.md#rfc9260-ack-35) | selected | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-ACK-36](../../standard/rfc9260/catalog.md#rfc9260-ack-36) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-ACK-37](../../standard/rfc9260/catalog.md#rfc9260-ack-37) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-38](../../standard/rfc9260/catalog.md#rfc9260-ack-38) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-39](../../standard/rfc9260/catalog.md#rfc9260-ack-39) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-40](../../standard/rfc9260/catalog.md#rfc9260-ack-40) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-41](../../standard/rfc9260/catalog.md#rfc9260-ack-41) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-ACK-42](../../standard/rfc9260/catalog.md#rfc9260-ack-42) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-ACK-43](../../standard/rfc9260/catalog.md#rfc9260-ack-43) | covered | [The DATA chunk](../../protocol/sctp/checks/format.md#the-data-chunk) | `Rfc9260DataChunk` | PASS |  |
| [RFC9260-SACKP-1](../../standard/rfc9260/catalog.md#rfc9260-sackp-1) | covered | [The acknowledgement of DATA chunks](../../protocol/sctp/checks/transfer.md#the-acknowledgement-of-data-chunks) | `Rfc9260Acknowledgement` | PASS |  |
| [RFC9260-SACKP-2](../../standard/rfc9260/catalog.md#rfc9260-sackp-2) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-SACKP-3](../../standard/rfc9260/catalog.md#rfc9260-sackp-3) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-SACKP-4](../../standard/rfc9260/catalog.md#rfc9260-sackp-4) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-SACKP-5](../../standard/rfc9260/catalog.md#rfc9260-sackp-5) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-SACKP-6](../../standard/rfc9260/catalog.md#rfc9260-sackp-6) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-SACKP-7](../../standard/rfc9260/catalog.md#rfc9260-sackp-7) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-SACKP-8](../../standard/rfc9260/catalog.md#rfc9260-sackp-8) | later | — | — | — | level 4: a receiver window that closes, and the congestion window over time |
| [RFC9260-SACKP-9](../../standard/rfc9260/catalog.md#rfc9260-sackp-9) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACKP-10](../../standard/rfc9260/catalog.md#rfc9260-sackp-10) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SACKP-11](../../standard/rfc9260/catalog.md#rfc9260-sackp-11) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-RTO-1](../../standard/rfc9260/catalog.md#rfc9260-rto-1) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-2](../../standard/rfc9260/catalog.md#rfc9260-rto-2) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-3](../../standard/rfc9260/catalog.md#rfc9260-rto-3) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-4](../../standard/rfc9260/catalog.md#rfc9260-rto-4) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-5](../../standard/rfc9260/catalog.md#rfc9260-rto-5) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-6](../../standard/rfc9260/catalog.md#rfc9260-rto-6) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-7](../../standard/rfc9260/catalog.md#rfc9260-rto-7) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-8](../../standard/rfc9260/catalog.md#rfc9260-rto-8) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-9](../../standard/rfc9260/catalog.md#rfc9260-rto-9) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-10](../../standard/rfc9260/catalog.md#rfc9260-rto-10) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-11](../../standard/rfc9260/catalog.md#rfc9260-rto-11) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-12](../../standard/rfc9260/catalog.md#rfc9260-rto-12) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-13](../../standard/rfc9260/catalog.md#rfc9260-rto-13) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-14](../../standard/rfc9260/catalog.md#rfc9260-rto-14) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-15](../../standard/rfc9260/catalog.md#rfc9260-rto-15) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-16](../../standard/rfc9260/catalog.md#rfc9260-rto-16) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-17](../../standard/rfc9260/catalog.md#rfc9260-rto-17) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-18](../../standard/rfc9260/catalog.md#rfc9260-rto-18) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-19](../../standard/rfc9260/catalog.md#rfc9260-rto-19) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-20](../../standard/rfc9260/catalog.md#rfc9260-rto-20) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-21](../../standard/rfc9260/catalog.md#rfc9260-rto-21) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-22](../../standard/rfc9260/catalog.md#rfc9260-rto-22) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-23](../../standard/rfc9260/catalog.md#rfc9260-rto-23) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-24](../../standard/rfc9260/catalog.md#rfc9260-rto-24) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-25](../../standard/rfc9260/catalog.md#rfc9260-rto-25) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-26](../../standard/rfc9260/catalog.md#rfc9260-rto-26) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-27](../../standard/rfc9260/catalog.md#rfc9260-rto-27) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-28](../../standard/rfc9260/catalog.md#rfc9260-rto-28) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-29](../../standard/rfc9260/catalog.md#rfc9260-rto-29) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-30](../../standard/rfc9260/catalog.md#rfc9260-rto-30) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-RTO-31](../../standard/rfc9260/catalog.md#rfc9260-rto-31) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-MH-1](../../standard/rfc9260/catalog.md#rfc9260-mh-1) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-2](../../standard/rfc9260/catalog.md#rfc9260-mh-2) | selected | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-3](../../standard/rfc9260/catalog.md#rfc9260-mh-3) | selected | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-4](../../standard/rfc9260/catalog.md#rfc9260-mh-4) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-5](../../standard/rfc9260/catalog.md#rfc9260-mh-5) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-6](../../standard/rfc9260/catalog.md#rfc9260-mh-6) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-7](../../standard/rfc9260/catalog.md#rfc9260-mh-7) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-MH-8](../../standard/rfc9260/catalog.md#rfc9260-mh-8) | later | — | — | — | level 3: a primary path that stops working |
| [RFC9260-MH-9](../../standard/rfc9260/catalog.md#rfc9260-mh-9) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-MH-10](../../standard/rfc9260/catalog.md#rfc9260-mh-10) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-MH-11](../../standard/rfc9260/catalog.md#rfc9260-mh-11) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-12](../../standard/rfc9260/catalog.md#rfc9260-mh-12) | covered | [The addresses of a multi-homed endpoint](../../protocol/sctp/checks/multihoming.md#the-addresses-of-a-multi-homed-endpoint) | `Rfc9260MultihomedAddresses` | PASS |  |
| [RFC9260-MH-13](../../standard/rfc9260/catalog.md#rfc9260-mh-13) | later | — | — | — | level 3: a primary path that stops working |
| [RFC9260-MH-14](../../standard/rfc9260/catalog.md#rfc9260-mh-14) | later | — | — | — | level 3: a primary path that stops working |
| [RFC9260-MH-15](../../standard/rfc9260/catalog.md#rfc9260-mh-15) | later | — | — | — | level 3: a primary path that stops working |
| [RFC9260-SEQ-1](../../standard/rfc9260/catalog.md#rfc9260-seq-1) | selected | [The number of streams](../../protocol/sctp/checks/setup.md#the-number-of-streams) | `Rfc9260NumberOfStreams` | PASS |  |
| [RFC9260-SEQ-2](../../standard/rfc9260/catalog.md#rfc9260-seq-2) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-SEQ-3](../../standard/rfc9260/catalog.md#rfc9260-seq-3) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-SEQ-4](../../standard/rfc9260/catalog.md#rfc9260-seq-4) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-SEQ-5](../../standard/rfc9260/catalog.md#rfc9260-seq-5) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-SEQ-6](../../standard/rfc9260/catalog.md#rfc9260-seq-6) | selected | [Several streams](../../protocol/sctp/checks/transfer.md#several-streams) | `Rfc9260SeveralStreams` | PASS |  |
| [RFC9260-SEQ-7](../../standard/rfc9260/catalog.md#rfc9260-seq-7) | selected | [Ordered delivery in one stream](../../protocol/sctp/checks/transfer.md#ordered-delivery-in-one-stream) | `Rfc9260OrderedDelivery` | PASS |  |
| [RFC9260-SEQ-8](../../standard/rfc9260/catalog.md#rfc9260-seq-8) | owed | — | — | — | a long association: 65536 messages in one stream, or more than 2^31 TSNs |
| [RFC9260-SEQ-9](../../standard/rfc9260/catalog.md#rfc9260-seq-9) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-SEQ-10](../../standard/rfc9260/catalog.md#rfc9260-seq-10) | selected | [Ordered delivery in one stream](../../protocol/sctp/checks/transfer.md#ordered-delivery-in-one-stream) | `Rfc9260OrderedDelivery` | PASS |  |
| [RFC9260-SEQ-11](../../standard/rfc9260/catalog.md#rfc9260-seq-11) | covered | [Ordered delivery in one stream](../../protocol/sctp/checks/transfer.md#ordered-delivery-in-one-stream) | `Rfc9260OrderedDelivery` | PASS |  |
| [RFC9260-SEQ-12](../../standard/rfc9260/catalog.md#rfc9260-seq-12) | selected | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-SEQ-13](../../standard/rfc9260/catalog.md#rfc9260-seq-13) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-SEQ-14](../../standard/rfc9260/catalog.md#rfc9260-seq-14) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-SEQ-15](../../standard/rfc9260/catalog.md#rfc9260-seq-15) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-SEQ-16](../../standard/rfc9260/catalog.md#rfc9260-seq-16) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-SEQ-17](../../standard/rfc9260/catalog.md#rfc9260-seq-17) | covered | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-GAP-1](../../standard/rfc9260/catalog.md#rfc9260-gap-1) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-GAP-2](../../standard/rfc9260/catalog.md#rfc9260-gap-2) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-GAP-3](../../standard/rfc9260/catalog.md#rfc9260-gap-3) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-GAP-4](../../standard/rfc9260/catalog.md#rfc9260-gap-4) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-GAP-5](../../standard/rfc9260/catalog.md#rfc9260-gap-5) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-GAP-6](../../standard/rfc9260/catalog.md#rfc9260-gap-6) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-GAP-7](../../standard/rfc9260/catalog.md#rfc9260-gap-7) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-GAP-8](../../standard/rfc9260/catalog.md#rfc9260-gap-8) | later | — | — | — | level 3: a path MTU that drops, or a loss pattern with many gaps |
| [RFC9260-GAP-9](../../standard/rfc9260/catalog.md#rfc9260-gap-9) | later | — | — | — | level 3: a path MTU that drops, or a loss pattern with many gaps |
| [RFC9260-GAP-10](../../standard/rfc9260/catalog.md#rfc9260-gap-10) | later | — | — | — | level 3: a path MTU that drops, or a loss pattern with many gaps |
| [RFC9260-CRC-1](../../standard/rfc9260/catalog.md#rfc9260-crc-1) | selected | [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | `Rfc9260Checksum` | PASS |  |
| [RFC9260-CRC-2](../../standard/rfc9260/catalog.md#rfc9260-crc-2) | selected | [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | `Rfc9260Checksum` | PASS |  |
| [RFC9260-CRC-3](../../standard/rfc9260/catalog.md#rfc9260-crc-3) | selected | [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | `Rfc9260Checksum` | PASS |  |
| [RFC9260-CRC-4](../../standard/rfc9260/catalog.md#rfc9260-crc-4) | selected | [The CRC32c checksum](../../protocol/sctp/checks/format.md#the-crc32c-checksum) | `Rfc9260Checksum` | PASS |  |
| [RFC9260-CRC-5](../../standard/rfc9260/catalog.md#rfc9260-crc-5) | later | — | — | — | level 3: a Checksum field that a node changes on the way |
| [RFC9260-CRC-6](../../standard/rfc9260/catalog.md#rfc9260-crc-6) | later | — | — | — | level 3: a Checksum field that a node changes on the way |
| [RFC9260-CRC-7](../../standard/rfc9260/catalog.md#rfc9260-crc-7) | later | — | — | — | level 3: a Checksum field that a node changes on the way |
| [RFC9260-CRC-8](../../standard/rfc9260/catalog.md#rfc9260-crc-8) | later | — | — | — | level 3: a Checksum field that a node changes on the way |
| [RFC9260-CRC-9](../../standard/rfc9260/catalog.md#rfc9260-crc-9) | later | — | — | — | level 3: a Checksum field that a node changes on the way |
| [RFC9260-CRC-10](../../standard/rfc9260/catalog.md#rfc9260-crc-10) | later | — | — | — | level 3: a Checksum field that a node changes on the way |
| [RFC9260-FRAG-1](../../standard/rfc9260/catalog.md#rfc9260-frag-1) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-2](../../standard/rfc9260/catalog.md#rfc9260-frag-2) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-3](../../standard/rfc9260/catalog.md#rfc9260-frag-3) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-4](../../standard/rfc9260/catalog.md#rfc9260-frag-4) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-FRAG-5](../../standard/rfc9260/catalog.md#rfc9260-frag-5) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-FRAG-6](../../standard/rfc9260/catalog.md#rfc9260-frag-6) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-FRAG-7](../../standard/rfc9260/catalog.md#rfc9260-frag-7) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-FRAG-8](../../standard/rfc9260/catalog.md#rfc9260-frag-8) | later | — | — | — | level 3: a path MTU that drops, or a loss pattern with many gaps |
| [RFC9260-FRAG-9](../../standard/rfc9260/catalog.md#rfc9260-frag-9) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-10](../../standard/rfc9260/catalog.md#rfc9260-frag-10) | later | — | — | — | level 3: a path MTU that drops, or a loss pattern with many gaps |
| [RFC9260-FRAG-11](../../standard/rfc9260/catalog.md#rfc9260-frag-11) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-12](../../standard/rfc9260/catalog.md#rfc9260-frag-12) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-13](../../standard/rfc9260/catalog.md#rfc9260-frag-13) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-14](../../standard/rfc9260/catalog.md#rfc9260-frag-14) | covered | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-15](../../standard/rfc9260/catalog.md#rfc9260-frag-15) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-16](../../standard/rfc9260/catalog.md#rfc9260-frag-16) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-17](../../standard/rfc9260/catalog.md#rfc9260-frag-17) | selected | [Unordered delivery](../../protocol/sctp/checks/transfer.md#unordered-delivery) | `Rfc9260UnorderedDelivery` | FAIL | observation 2: every DATA chunk of the unordered messages has the U flag 0, [gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered); so no unordered delivery is observed |
| [RFC9260-FRAG-18](../../standard/rfc9260/catalog.md#rfc9260-frag-18) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-19](../../standard/rfc9260/catalog.md#rfc9260-frag-19) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-20](../../standard/rfc9260/catalog.md#rfc9260-frag-20) | selected | [Fragmentation and reassembly](../../protocol/sctp/checks/transfer.md#fragmentation-and-reassembly) | `Rfc9260Fragmentation` | PASS |  |
| [RFC9260-FRAG-21](../../standard/rfc9260/catalog.md#rfc9260-frag-21) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-BUND-1](../../standard/rfc9260/catalog.md#rfc9260-bund-1) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-BUND-2](../../standard/rfc9260/catalog.md#rfc9260-bund-2) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-BUND-3](../../standard/rfc9260/catalog.md#rfc9260-bund-3) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-BUND-4](../../standard/rfc9260/catalog.md#rfc9260-bund-4) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-BUND-5](../../standard/rfc9260/catalog.md#rfc9260-bund-5) | covered | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-BUND-6](../../standard/rfc9260/catalog.md#rfc9260-bund-6) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-BUND-7](../../standard/rfc9260/catalog.md#rfc9260-bund-7) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-BUND-8](../../standard/rfc9260/catalog.md#rfc9260-bund-8) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-BUND-9](../../standard/rfc9260/catalog.md#rfc9260-bund-9) | later | — | — | — | level 3: a crafted chunk, parameter or packet |
| [RFC9260-BUND-10](../../standard/rfc9260/catalog.md#rfc9260-bund-10) | selected | [Bundling](../../protocol/sctp/checks/transfer.md#bundling) | `Rfc9260Bundling` | PASS |  |
| [RFC9260-TERM-1](../../standard/rfc9260/catalog.md#rfc9260-term-1) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-TERM-2](../../standard/rfc9260/catalog.md#rfc9260-term-2) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-TERM-3](../../standard/rfc9260/catalog.md#rfc9260-term-3) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-TERM-4](../../standard/rfc9260/catalog.md#rfc9260-term-4) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-TERM-5](../../standard/rfc9260/catalog.md#rfc9260-term-5) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-TERM-6](../../standard/rfc9260/catalog.md#rfc9260-term-6) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-TERM-7](../../standard/rfc9260/catalog.md#rfc9260-term-7) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-TERM-8](../../standard/rfc9260/catalog.md#rfc9260-term-8) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-TERM-9](../../standard/rfc9260/catalog.md#rfc9260-term-9) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbortCause` | FAIL (expected) | observation 5: the ABORT chunk holds no error cause, [gap 5](results.md#gap-5-unimplemented-feature--no-user-initiated-abort-error-cause) |
| [RFC9260-TERM-10](../../standard/rfc9260/catalog.md#rfc9260-term-10) | selected | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-TERM-11](../../standard/rfc9260/catalog.md#rfc9260-term-11) | later | — | — | — | level 3: a packet for which the receiver has no association |
| [RFC9260-TERM-12](../../standard/rfc9260/catalog.md#rfc9260-term-12) | covered | [An abort by the user](../../protocol/sctp/checks/termination.md#an-abort-by-the-user) | `Rfc9260UserAbort` | PASS |  |
| [RFC9260-TERM-13](../../standard/rfc9260/catalog.md#rfc9260-term-13) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-TERM-14](../../standard/rfc9260/catalog.md#rfc9260-term-14) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-SHUTP-1](../../standard/rfc9260/catalog.md#rfc9260-shutp-1) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-2](../../standard/rfc9260/catalog.md#rfc9260-shutp-2) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-3](../../standard/rfc9260/catalog.md#rfc9260-shutp-3) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SHUTP-4](../../standard/rfc9260/catalog.md#rfc9260-shutp-4) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-5](../../standard/rfc9260/catalog.md#rfc9260-shutp-5) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-6](../../standard/rfc9260/catalog.md#rfc9260-shutp-6) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-7](../../standard/rfc9260/catalog.md#rfc9260-shutp-7) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-8](../../standard/rfc9260/catalog.md#rfc9260-shutp-8) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SHUTP-9](../../standard/rfc9260/catalog.md#rfc9260-shutp-9) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-10](../../standard/rfc9260/catalog.md#rfc9260-shutp-10) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-11](../../standard/rfc9260/catalog.md#rfc9260-shutp-11) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-12](../../standard/rfc9260/catalog.md#rfc9260-shutp-12) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-13](../../standard/rfc9260/catalog.md#rfc9260-shutp-13) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-SHUTP-14](../../standard/rfc9260/catalog.md#rfc9260-shutp-14) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-15](../../standard/rfc9260/catalog.md#rfc9260-shutp-15) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-SHUTP-16](../../standard/rfc9260/catalog.md#rfc9260-shutp-16) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-SHUTP-17](../../standard/rfc9260/catalog.md#rfc9260-shutp-17) | selected | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-SHUTP-18](../../standard/rfc9260/catalog.md#rfc9260-shutp-18) | covered | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownOutstandingData` | PASS |  |
| [RFC9260-SHUTP-19](../../standard/rfc9260/catalog.md#rfc9260-shutp-19) | selected | [A shutdown with outstanding data](../../protocol/sctp/checks/termination.md#a-shutdown-with-outstanding-data) | `Rfc9260ShutdownChunkForData` | FAIL (expected) | observation 4: A answers a packet with DATA chunks in SHUTDOWN-SENT with a SACK chunk only, [gap 4](results.md#gap-4-unimplemented-feature--no-shutdown-chunk-in-answer-to-data-in-shutdown-sent) |
| [RFC9260-SHUTP-20](../../standard/rfc9260/catalog.md#rfc9260-shutp-20) | later | — | — | — | level 3: a DATA chunk that the link loses or repeats |
| [RFC9260-SHUTP-21](../../standard/rfc9260/catalog.md#rfc9260-shutp-21) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-22](../../standard/rfc9260/catalog.md#rfc9260-shutp-22) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-23](../../standard/rfc9260/catalog.md#rfc9260-shutp-23) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-24](../../standard/rfc9260/catalog.md#rfc9260-shutp-24) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-25](../../standard/rfc9260/catalog.md#rfc9260-shutp-25) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-26](../../standard/rfc9260/catalog.md#rfc9260-shutp-26) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-27](../../standard/rfc9260/catalog.md#rfc9260-shutp-27) | later | — | — | — | level 4: a lost answer and a tolerance in time |
| [RFC9260-SHUTP-28](../../standard/rfc9260/catalog.md#rfc9260-shutp-28) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-29](../../standard/rfc9260/catalog.md#rfc9260-shutp-29) | later | — | — | — | level 3: a crafted chunk |
| [RFC9260-SHUTP-30](../../standard/rfc9260/catalog.md#rfc9260-shutp-30) | covered | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-31](../../standard/rfc9260/catalog.md#rfc9260-shutp-31) | selected | [A graceful shutdown](../../protocol/sctp/checks/termination.md#a-graceful-shutdown) | `Rfc9260GracefulShutdown` | PASS |  |
| [RFC9260-SHUTP-32](../../standard/rfc9260/catalog.md#rfc9260-shutp-32) | later | — | — | — | level 5 by the standards map: the interface with the user, §11, which the wire does not show |
| [RFC9260-SHUTP-33](../../standard/rfc9260/catalog.md#rfc9260-shutp-33) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-SHUTP-34](../../standard/rfc9260/catalog.md#rfc9260-shutp-34) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-SHUTP-35](../../standard/rfc9260/catalog.md#rfc9260-shutp-35) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-SHUTP-36](../../standard/rfc9260/catalog.md#rfc9260-shutp-36) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-SHUTP-37](../../standard/rfc9260/catalog.md#rfc9260-shutp-37) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-SHUTP-38](../../standard/rfc9260/catalog.md#rfc9260-shutp-38) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-SHUTP-39](../../standard/rfc9260/catalog.md#rfc9260-shutp-39) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |
| [RFC9260-SHUTP-40](../../standard/rfc9260/catalog.md#rfc9260-shutp-40) | later | — | — | — | level 3: a crafted setup chunk, a peer that restarts, or two users in step |

## The coverage debt: the checks this pass owes

15 statements are `owed`: the model claims the behavior, and no check of this pass reaches it. Each one is a normal exchange that needs only observation, but a mockup or a run that this pass did not build: the I bit, which the parameter `sackNow` of the model sets; a counter that wraps, which needs a long association; and an IPv6 address, which needs a mockup with IPv6.

| Statement | Strength | What a check needs |
| --- | --- | --- |
| [RFC9260-DATA-4](../../standard/rfc9260/catalog.md#rfc9260-data-4) | may | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-INIT-44](../../standard/rfc9260/catalog.md#rfc9260-init-44) | must not | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-1](../../standard/rfc9260/catalog.md#rfc9260-addr-1) | must | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-11](../../standard/rfc9260/catalog.md#rfc9260-addr-11) | description | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-12](../../standard/rfc9260/catalog.md#rfc9260-addr-12) | must | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-13](../../standard/rfc9260/catalog.md#rfc9260-addr-13) | may | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-14](../../standard/rfc9260/catalog.md#rfc9260-addr-14) | should not | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-15](../../standard/rfc9260/catalog.md#rfc9260-addr-15) | should | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-ADDR-16](../../standard/rfc9260/catalog.md#rfc9260-addr-16) | should not | a mockup with IPv6, which the model claims: it writes IPv6 Address parameters (`SctpHeaderSerializer.cc:56`) |
| [RFC9260-XMIT-51](../../standard/rfc9260/catalog.md#rfc9260-xmit-51) | must not | a long association: 65536 messages in one stream, or more than 2^31 TSNs |
| [RFC9260-XMIT-52](../../standard/rfc9260/catalog.md#rfc9260-xmit-52) | must not | a long association: 65536 messages in one stream, or more than 2^31 TSNs |
| [RFC9260-XMIT-53](../../standard/rfc9260/catalog.md#rfc9260-xmit-53) | may | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-XMIT-54](../../standard/rfc9260/catalog.md#rfc9260-xmit-54) | description | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-ACK-24](../../standard/rfc9260/catalog.md#rfc9260-ack-24) | should not (delay), should (respond immediately) | a run with the parameter `sackNow` of the model, which sets the I bit (`Sctp.ned:97`) |
| [RFC9260-SEQ-8](../../standard/rfc9260/catalog.md#rfc9260-seq-8) | must | a long association: 65536 messages in one stream, or more than 2^31 TSNs |

The 433 `later` statements are not debt of this level. Most need a fault that only a level 3 tool makes: a crafted, lost, repeated or changed packet, or a path that fails. Others need a timer or a window over time, which is level 4, or the interface with the user, which the standards map puts at level 5.

## Feature support

The rule of the guide: `supported` when every core statement passed, `partial` when some passed and some failed or have no check, `not supported` when every core statement that ran failed, `untested` when no core statement has a check.

| Feature | Level | Support | Why |
| --- | --- | --- | --- |
| [SCTP-F-PACKET-FORMAT](../../protocol/sctp/features.md#sctp-f-packet-format) | mandatory | supported | every core statement passed |
| [SCTP-F-UNRECOGNIZED-TYPES](../../protocol/sctp/features.md#sctp-f-unrecognized-types) | mandatory | untested | no core statement has a check: later |
| [SCTP-F-CHECKSUM](../../protocol/sctp/features.md#sctp-f-checksum) | mandatory | partial | 4 core statements passed, 0 failed, 2 have no check |
| [SCTP-F-DATA-CHUNK](../../protocol/sctp/features.md#sctp-f-data-chunk) | mandatory | supported | every core statement passed |
| [SCTP-F-INIT-CHUNK](../../protocol/sctp/features.md#sctp-f-init-chunk) | mandatory | supported | every core statement passed |
| [SCTP-F-INIT-ACK-CHUNK](../../protocol/sctp/features.md#sctp-f-init-ack-chunk) | mandatory | supported | every core statement passed |
| [SCTP-F-SETUP-VALIDATION](../../protocol/sctp/features.md#sctp-f-setup-validation) | mandatory | untested | no core statement has a check: later |
| [SCTP-F-ASSOCIATION-SETUP](../../protocol/sctp/features.md#sctp-f-association-setup) | mandatory | partial | 15 core statements passed, 1 failed |
| [SCTP-F-STATE-COOKIE](../../protocol/sctp/features.md#sctp-f-state-cookie) | mandatory | untested | no core statement has a check: later |
| [SCTP-F-SETUP-TIMERS](../../protocol/sctp/features.md#sctp-f-setup-timers) | mandatory | untested | no core statement has a check: later |
| [SCTP-F-DUPLICATE-SETUP](../../protocol/sctp/features.md#sctp-f-duplicate-setup) | mandatory | untested | no core statement has a check: later |
| [SCTP-F-VERIFICATION-TAGS](../../protocol/sctp/features.md#sctp-f-verification-tags) | mandatory | partial | 4 core statements passed, 0 failed, 1 has no check |
| [SCTP-F-STREAMS](../../protocol/sctp/features.md#sctp-f-streams) | mandatory | partial | 7 core statements passed, 0 failed, 1 has no check |
| [SCTP-F-ADDRESSES](../../protocol/sctp/features.md#sctp-f-addresses) | mandatory | partial | 5 core statements passed, 0 failed, 3 have no check |
| [SCTP-F-PATH-VERIFICATION](../../protocol/sctp/features.md#sctp-f-path-verification) | mandatory | partial | 4 core statements passed, 0 failed, 2 have no check |
| [SCTP-F-DATA-TRANSFER](../../protocol/sctp/features.md#sctp-f-data-transfer) | mandatory | partial | 2 core statements passed, 0 failed, 11 have no check |
| [SCTP-F-ACKNOWLEDGEMENT](../../protocol/sctp/features.md#sctp-f-acknowledgement) | mandatory | partial | 5 core statements passed, 0 failed, 5 have no check |
| [SCTP-F-GAP-REPORTS](../../protocol/sctp/features.md#sctp-f-gap-reports) | mandatory | untested | no core statement has a check: later |
| [SCTP-F-RETRANSMISSION-TIMER](../../protocol/sctp/features.md#sctp-f-retransmission-timer) | mandatory | untested | no core statement has a check: later |
| [SCTP-F-MULTIHOMING](../../protocol/sctp/features.md#sctp-f-multihoming) | optional | partial | 2 core statements passed, 0 failed, 2 have no check |
| [SCTP-F-ORDERED-DELIVERY](../../protocol/sctp/features.md#sctp-f-ordered-delivery) | mandatory | supported | every core statement passed |
| [SCTP-F-UNORDERED-DELIVERY](../../protocol/sctp/features.md#sctp-f-unordered-delivery) | mandatory | not supported | every core statement that ran failed (5) |
| [SCTP-F-FRAGMENTATION](../../protocol/sctp/features.md#sctp-f-fragmentation) | mandatory | supported | every core statement passed |
| [SCTP-F-BUNDLING](../../protocol/sctp/features.md#sctp-f-bundling) | mandatory | partial | 7 core statements passed, 0 failed, 1 has no check |
| [SCTP-F-ABORT](../../protocol/sctp/features.md#sctp-f-abort) | mandatory | partial | 7 core statements passed, 0 failed, 1 has no check |
| [SCTP-F-SHUTDOWN](../../protocol/sctp/features.md#sctp-f-shutdown) | mandatory | partial | 12 core statements passed, 1 failed, 3 have no check |
| [SCTP-F-ERROR-CAUSES](../../protocol/sctp/features.md#sctp-f-error-causes) | mandatory | untested | no core statement has a check: later |

- **SCTP-F-UNORDERED-DELIVERY is not supported**: every DATA chunk of an unordered user message has the U flag 0, so no message travels unordered ([gap 3](results.md#gap-3-defect--an-unordered-message-is-sent-ordered)).
- **SCTP-F-ASSOCIATION-SETUP is partial by its cookie**: the four-way handshake works, and the COOKIE ECHO chunk carries 4 octets more than the cookie ([gap 1](results.md#gap-1-defect--the-cookie-echo-chunk-is-4-octets-too-long)).
- **SCTP-F-SHUTDOWN is partial by one rule**: the graceful shutdown works, also with outstanding data, but no SHUTDOWN chunk answers DATA in the SHUTDOWN-SENT state ([gap 4](results.md#gap-4-unimplemented-feature--no-shutdown-chunk-in-answer-to-data-in-shutdown-sent)).
- **Two gaps are outside the core of a feature**: the Initial TSN, which is not random ([gap 2](results.md#gap-2-defect--the-initial-tsns-are-constants)), is a should of SCTP-F-INIT-CHUNK, and the User-Initiated Abort error cause ([gap 5](results.md#gap-5-unimplemented-feature--no-user-initiated-abort-error-cause)) is a should of SCTP-F-ABORT. Both features keep the support of their core.
- **The other partial features failed nothing**: every core statement that ran passed, and the others need level 3 or 4, or are owed.
- **The 8 untested features are mandatory, and every core rule of them needs a level 3 or level 4 tool**: an unknown chunk or parameter type, an invalid INIT or INIT ACK chunk, a changed or old State Cookie, the setup timers, a duplicate setup chunk, a lost DATA chunk for the gap reports, the retransmission timer, and the faults that the error causes report.

## Achieved level

**Level 2, reached, for the normal path.** Target: level 2, from [`standards.md`](../../protocol/sctp/standards.md#target-level).

| Half of the criterion | State | Evidence |
| --- | --- | --- |
| Every normal-path mandatory mechanism of the base document appears as a feature | holds | the catalog holds every normative statement of the in-scope sections of RFC 9260, 854 entries; the feature map has 27 features and places every entry |
| Every mandatory feature has a core check that ran and has a verdict | holds for the normal path | 18 of the 26 mandatory features have core checks that ran: 23 tests, 18 PASS, 2 FAIL (expected), 3 FAIL. The 8 others have core rules only for a fault or a timer, which are not mechanisms of the normal path |

| Level | State | What it needs |
| --- | --- | --- |
| 1, Survey | **reached** | — |
| 2, Core | **reached**, for the normal path | the 15 `owed` statements are the debt of the level; see [the coverage debt](#the-coverage-debt-the-checks-this-pass-owes) |
| 3, Edge | not started | a crafted chunk or parameter, an invalid INIT or INIT ACK chunk, a duplicate setup chunk, a changed State Cookie, a lost or repeated DATA chunk, a changed checksum, a failed path, and an out-of-the-blue packet |
| 4, Dynamics | not started | the setup, retransmission and shutdown timers, the delayed acknowledgement, the receiver window and the congestion window |
| 5, Complete | not started | the extensions RFC 3758, RFC 5061, RFC 4895 and RFC 6525, and the interface with the user of §11 |

## Pass log

| Pass | Date | Level | Scope | Result |
| --- | --- | --- | --- | --- |
| 1 | 2026-09-23 | **1, reached** | RFC 9260 downloaded; the standards map; the claims of the model | no run; RFC 9260 is claimed nowhere; RFC 4960 is claimed pervasively, including as an enum identifier in the parameter surface; RFC 2960 is claimed once, two generations behind |
| 2 | 2026-10-29 | **2, reached, for the normal path** | the catalog of RFC 9260 §3 to §6 and §9 (854 entries); 27 features; 20 checks; 23 tests; the conformance matrix | 18 PASS, 5 FAIL, 2 of them declared expected; five gaps of the model: three defects and two unimplemented features; 15 statements owed |

## Out of scope

The parts of RFC 9260 that state no behavior of an endpoint, and the sections outside the in-scope set, are listed at the end of the catalog: [what the catalog leaves out](../../standard/rfc9260/catalog.md#what-the-catalog-leaves-out).
