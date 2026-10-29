# AODV — coverage ledger

> **Kind:** ledger · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [standards.md](../../protocol/aodv/standards.md), [rfc3561/catalog.md](../../standard/rfc3561/catalog.md), [rfc5148/catalog.md](../../standard/rfc5148/catalog.md), [features.md](../../protocol/aodv/features.md), [checks.md](../../protocol/aodv/checks.md), [conformance.md](conformance.md)

The single place that holds the changing state of the AODV workflow. Every other artifact of this protocol states what a standard says and never changes again unless the standard changes. This one changes on every pass.

**No step edits an artifact of an earlier step. Steps 5, 6 and 7 record their outcome here.**

State of the ledger, from this run:

- Date: 2026-10-29 14:46 +0100
- INET: branch `topic/standards-tests-aodv-level2`, commit `4aecd631a1`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9b359ab57b`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass with the same src tree; Ubuntu clang 23.0.0, Ubuntu 26.04.1 LTS
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/aodv$'`
- Suite: 15 tests, 9 PASS, 0 FAIL (expected), 6 FAIL (unexpected), so the suite reports FAIL
- Target level: 2

The analysis of every failure is in [`results.md`](results.md#the-model-gaps).

## Statement coverage

`Status` is the state of the workflow, not of the standard:

| Status | Means |
| --- | --- |
| `selected` | a check targets it |
| `covered` | a selected check establishes it as a side effect |
| `owed` | the model claims the behavior and **no check exists yet**; the note names what a check would need |
| `later` | it needs a level above 2: a crafted message, a data packet without a route, or a link that is not reliable (level 3); a timer, a rate limit or the jitter of RFC 5148 (level 4); subnets (level 5, by the standards map) |
| `no check` | the model does not claim the behavior, or it is a rule for the implementer or the network manager that no observation can fail, so [the third principle](../../../guide/derive-tests-from-a-standard.md#principle-a-claimed-feature-gets-a-test) asks for no test |

A verdict belongs to the test. Where a test fails at one observation and the observation of a statement held, the row says PASS and names the observation in the note. A covered statement of a test that failed takes the verdict of that test, and the note names the observations that failed, unless an observation that held decides the statement. Where two tests carry one check, a covered statement takes the verdict of the test that passed.

| Status | RFC 3561 | RFC 5148 | all |
| --- | --- | --- | --- |
| `selected` | 92 | 0 | 92 |
| `covered` | 51 | 0 | 51 |
| `owed` | 2 | 0 | 2 |
| `later` | 50 | 48 | 98 |
| `no check` | 3 | 0 | 3 |
| all | 198 | 48 | 246 |

| Statement | Status | Check | Test | Verdict | Note |
| --- | --- | --- | --- | --- | --- |
| [RFC3561-RREQ-1](../../standard/rfc3561/catalog.md#rfc3561-rreq-1) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-2](../../standard/rfc3561/catalog.md#rfc3561-rreq-2) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-3](../../standard/rfc3561/catalog.md#rfc3561-rreq-3) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-4](../../standard/rfc3561/catalog.md#rfc3561-rreq-4) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-RREQ-5](../../standard/rfc3561/catalog.md#rfc3561-rreq-5) | selected | [The destination only flag](../../protocol/aodv/checks/replies.md#the-destination-only-flag) | `Rfc3561DestinationOnly` | PASS |  |
| [RFC3561-RREQ-6](../../standard/rfc3561/catalog.md#rfc3561-rreq-6) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | FAIL | observation 7: B forwards the first RREQ of A without the U flag, and no node knows a sequence number of D, [gap 4](results.md#gap-4-defect--a-forwarded-rreq-loses-the-u-flag) |
| [RFC3561-RREQ-7](../../standard/rfc3561/catalog.md#rfc3561-rreq-7) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-8](../../standard/rfc3561/catalog.md#rfc3561-rreq-8) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-9](../../standard/rfc3561/catalog.md#rfc3561-rreq-9) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-10](../../standard/rfc3561/catalog.md#rfc3561-rreq-10) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-11](../../standard/rfc3561/catalog.md#rfc3561-rreq-11) | covered | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-12](../../standard/rfc3561/catalog.md#rfc3561-rreq-12) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREQ-13](../../standard/rfc3561/catalog.md#rfc3561-rreq-13) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-RREP-1](../../standard/rfc3561/catalog.md#rfc3561-rrep-1) | selected | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-2](../../standard/rfc3561/catalog.md#rfc3561-rrep-2) | selected | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-3](../../standard/rfc3561/catalog.md#rfc3561-rrep-3) | selected | [The RREP-ACK message](../../protocol/aodv/checks/messages.md#the-rrep-ack-message) | `Rfc3561RrepAck` | FAIL | observation 2: A sends no RREP-ACK to B after the RREP of B with the A flag at 1.003 s, [gap 2](results.md#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag) |
| [RFC3561-RREP-4](../../standard/rfc3561/catalog.md#rfc3561-rrep-4) | selected | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-5](../../standard/rfc3561/catalog.md#rfc3561-rrep-5) | covered | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-6](../../standard/rfc3561/catalog.md#rfc3561-rrep-6) | selected | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-7](../../standard/rfc3561/catalog.md#rfc3561-rrep-7) | selected | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-8](../../standard/rfc3561/catalog.md#rfc3561-rrep-8) | covered | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-9](../../standard/rfc3561/catalog.md#rfc3561-rrep-9) | selected | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-10](../../standard/rfc3561/catalog.md#rfc3561-rrep-10) | selected | [The RREP message](../../protocol/aodv/checks/messages.md#the-rrep-message) | `Rfc3561RrepMessage` | PASS |  |
| [RFC3561-RREP-11](../../standard/rfc3561/catalog.md#rfc3561-rrep-11) | later | — | — | — | level 5 by the standards map: subnets and aggregated networks, §7 |
| [RFC3561-RREP-12](../../standard/rfc3561/catalog.md#rfc3561-rrep-12) | later | — | — | — | level 5 by the standards map: subnets and aggregated networks, §7 |
| [RFC3561-RREP-13](../../standard/rfc3561/catalog.md#rfc3561-rrep-13) | later | — | — | — | level 5 by the standards map: subnets and aggregated networks, §7 |
| [RFC3561-RREP-14](../../standard/rfc3561/catalog.md#rfc3561-rrep-14) | later | — | — | — | level 3: a data packet for a destination without an active route, or a link that has errors or works in one direction only |
| [RFC3561-RREP-15](../../standard/rfc3561/catalog.md#rfc3561-rrep-15) | covered | [The RREP-ACK message](../../protocol/aodv/checks/messages.md#the-rrep-ack-message) | `Rfc3561RrepAck` | FAIL | the test failed at observation 2, [gap 2](results.md#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag); no observation of the check decides this covered statement on its own |
| [RFC3561-RERR-1](../../standard/rfc3561/catalog.md#rfc3561-rerr-1) | selected | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | `Rfc3561RerrMessage` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-RERR-2](../../standard/rfc3561/catalog.md#rfc3561-rerr-2) | selected | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | `Rfc3561RerrMessage` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-RERR-3](../../standard/rfc3561/catalog.md#rfc3561-rerr-3) | selected | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | `Rfc3561RerrMessage` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-RERR-4](../../standard/rfc3561/catalog.md#rfc3561-rerr-4) | selected | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | `Rfc3561RerrMessage` | FAIL | observation 4: the RERR of B at 6.10 s has the DestCount 3 and names C twice and D once, [gap 1](results.md#gap-1-defect--a-rerr-names-the-unreachable-neighbor-twice) |
| [RFC3561-RERR-5](../../standard/rfc3561/catalog.md#rfc3561-rerr-5) | selected | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | `Rfc3561RerrMessage` | PASS | observation 5 held: the test found no violation of it |
| [RFC3561-RERR-6](../../standard/rfc3561/catalog.md#rfc3561-rerr-6) | covered | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | `Rfc3561RerrMessage` | FAIL | the test failed at observation 4, [gap 1](results.md#gap-1-defect--a-rerr-names-the-unreachable-neighbor-twice); no observation of the check decides this covered statement on its own |
| [RFC3561-RERR-7](../../standard/rfc3561/catalog.md#rfc3561-rerr-7) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-RACK-1](../../standard/rfc3561/catalog.md#rfc3561-rack-1) | selected | [The RREP-ACK message](../../protocol/aodv/checks/messages.md#the-rrep-ack-message) | `Rfc3561RrepAck` | FAIL | observation 2: A sends no RREP-ACK to B after the RREP of B with the A flag at 1.003 s, [gap 2](results.md#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag) |
| [RFC3561-RACK-2](../../standard/rfc3561/catalog.md#rfc3561-rack-2) | covered | [The RREP-ACK message](../../protocol/aodv/checks/messages.md#the-rrep-ack-message) | `Rfc3561RrepAck` | FAIL | the test failed at observation 2, [gap 2](results.md#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag); no observation of the check decides this covered statement on its own |
| [RFC3561-RACK-3](../../standard/rfc3561/catalog.md#rfc3561-rack-3) | covered | [The RREP-ACK message](../../protocol/aodv/checks/messages.md#the-rrep-ack-message) | `Rfc3561RrepAck` | FAIL | the test failed at observation 2, [gap 2](results.md#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag); no observation of the check decides this covered statement on its own |
| [RFC3561-SEQ-1](../../standard/rfc3561/catalog.md#rfc3561-seq-1) | no check | — | — | — | a rule for the implementer, or a value that the text leaves to the configuration, which no observation can fail |
| [RFC3561-SEQ-2](../../standard/rfc3561/catalog.md#rfc3561-seq-2) | selected | [The RREQ message](../../protocol/aodv/checks/messages.md#the-rreq-message) | `Rfc3561RreqMessage` | PASS |  |
| [RFC3561-SEQ-3](../../standard/rfc3561/catalog.md#rfc3561-seq-3) | covered | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-SEQ-4](../../standard/rfc3561/catalog.md#rfc3561-seq-4) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-SEQ-5](../../standard/rfc3561/catalog.md#rfc3561-seq-5) | covered | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-SEQ-6](../../standard/rfc3561/catalog.md#rfc3561-seq-6) | covered | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | FAIL | the test failed at observation 2, [gap 3](results.md#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search); no observation of the check decides this covered statement on its own |
| [RFC3561-SEQ-7](../../standard/rfc3561/catalog.md#rfc3561-seq-7) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-SEQ-8](../../standard/rfc3561/catalog.md#rfc3561-seq-8) | selected | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | PASS | observation 5 held: the test found no violation of it |
| [RFC3561-SEQ-9](../../standard/rfc3561/catalog.md#rfc3561-seq-9) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-SEQ-10](../../standard/rfc3561/catalog.md#rfc3561-seq-10) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-SEQ-11](../../standard/rfc3561/catalog.md#rfc3561-seq-11) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-SEQ-12](../../standard/rfc3561/catalog.md#rfc3561-seq-12) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-SEQ-13](../../standard/rfc3561/catalog.md#rfc3561-seq-13) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-SEQ-14](../../standard/rfc3561/catalog.md#rfc3561-seq-14) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-SEQ-15](../../standard/rfc3561/catalog.md#rfc3561-seq-15) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-SEQ-16](../../standard/rfc3561/catalog.md#rfc3561-seq-16) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 6 held: the test found no violation of it |
| [RFC3561-SEQ-17](../../standard/rfc3561/catalog.md#rfc3561-seq-17) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-SEQ-18](../../standard/rfc3561/catalog.md#rfc3561-seq-18) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-RTE-1](../../standard/rfc3561/catalog.md#rfc3561-rte-1) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-RTE-2](../../standard/rfc3561/catalog.md#rfc3561-rte-2) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-RTE-3](../../standard/rfc3561/catalog.md#rfc3561-rte-3) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-RTE-4](../../standard/rfc3561/catalog.md#rfc3561-rte-4) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-RTE-5](../../standard/rfc3561/catalog.md#rfc3561-rte-5) | owed | — | — | — | a mockup with two paths of different lengths to one destination, which the model claims: it updates a route with an equal sequence number and a smaller hop count (`Aodv.cc:696`, `Aodv.cc:945`) |
| [RFC3561-RTE-6](../../standard/rfc3561/catalog.md#rfc3561-rte-6) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-RTE-7](../../standard/rfc3561/catalog.md#rfc3561-rte-7) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-RTE-8](../../standard/rfc3561/catalog.md#rfc3561-rte-8) | selected | [The buffer of data packets](../../protocol/aodv/checks/discovery.md#the-buffer-of-data-packets) | `Rfc3561DataBuffer` | PASS |  |
| [RFC3561-RTE-9](../../standard/rfc3561/catalog.md#rfc3561-rte-9) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-RTE-10](../../standard/rfc3561/catalog.md#rfc3561-rte-10) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-RTE-11](../../standard/rfc3561/catalog.md#rfc3561-rte-11) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-RTE-12](../../standard/rfc3561/catalog.md#rfc3561-rte-12) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-RTE-13](../../standard/rfc3561/catalog.md#rfc3561-rte-13) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-RTE-14](../../standard/rfc3561/catalog.md#rfc3561-rte-14) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-ERR-1](../../standard/rfc3561/catalog.md#rfc3561-err-1) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-ERR-2](../../standard/rfc3561/catalog.md#rfc3561-err-2) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-ERR-3](../../standard/rfc3561/catalog.md#rfc3561-err-3) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-ERR-4](../../standard/rfc3561/catalog.md#rfc3561-err-4) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-ERR-5](../../standard/rfc3561/catalog.md#rfc3561-err-5) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-ERR-6](../../standard/rfc3561/catalog.md#rfc3561-err-6) | later | — | — | — | level 3: a data packet for a destination without an active route, or a link that has errors or works in one direction only |
| [RFC3561-ERR-7](../../standard/rfc3561/catalog.md#rfc3561-err-7) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 7 held: the test found no violation of it |
| [RFC3561-ERR-8](../../standard/rfc3561/catalog.md#rfc3561-err-8) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-ERR-9](../../standard/rfc3561/catalog.md#rfc3561-err-9) | later | — | — | — | level 5 by the standards map: subnets and aggregated networks, §7 |
| [RFC3561-ERR-10](../../standard/rfc3561/catalog.md#rfc3561-err-10) | later | — | — | — | level 3: a data packet for a destination without an active route, or a link that has errors or works in one direction only |
| [RFC3561-ERR-11](../../standard/rfc3561/catalog.md#rfc3561-err-11) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-ERR-12](../../standard/rfc3561/catalog.md#rfc3561-err-12) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 8 held: the test found no violation of it |
| [RFC3561-ERR-13](../../standard/rfc3561/catalog.md#rfc3561-err-13) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 4 held: the test found no violation of it |
| [RFC3561-ERR-14](../../standard/rfc3561/catalog.md#rfc3561-err-14) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | observation 5: B sends the RERR to 255.255.255.255 with the IP TTL 1, where A is the only neighbor in the precursor lists, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it) |
| [RFC3561-ERR-15](../../standard/rfc3561/catalog.md#rfc3561-err-15) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | observation 5: B sends the RERR to 255.255.255.255 with the IP TTL 1, where A is the only neighbor in the precursor lists, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it) |
| [RFC3561-ERR-16](../../standard/rfc3561/catalog.md#rfc3561-err-16) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-ERR-17](../../standard/rfc3561/catalog.md#rfc3561-err-17) | selected | [The RERR message](../../protocol/aodv/checks/messages.md#the-rerr-message) | `Rfc3561RerrMessage` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-ERR-18](../../standard/rfc3561/catalog.md#rfc3561-err-18) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-ERR-19](../../standard/rfc3561/catalog.md#rfc3561-err-19) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 6 held: the test found no violation of it |
| [RFC3561-ERR-20](../../standard/rfc3561/catalog.md#rfc3561-err-20) | selected | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | PASS | observation 7 held: the test found no violation of it |
| [RFC3561-ERR-21](../../standard/rfc3561/catalog.md#rfc3561-err-21) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-ERR-22](../../standard/rfc3561/catalog.md#rfc3561-err-22) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-ERR-23](../../standard/rfc3561/catalog.md#rfc3561-err-23) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-ERR-24](../../standard/rfc3561/catalog.md#rfc3561-err-24) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-1](../../standard/rfc3561/catalog.md#rfc3561-gen-1) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-2](../../standard/rfc3561/catalog.md#rfc3561-gen-2) | selected | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | PASS | observation 4 held: the test found no violation of it |
| [RFC3561-GEN-3](../../standard/rfc3561/catalog.md#rfc3561-gen-3) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-4](../../standard/rfc3561/catalog.md#rfc3561-gen-4) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-5](../../standard/rfc3561/catalog.md#rfc3561-gen-5) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-6](../../standard/rfc3561/catalog.md#rfc3561-gen-6) | covered | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-7](../../standard/rfc3561/catalog.md#rfc3561-gen-7) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-8](../../standard/rfc3561/catalog.md#rfc3561-gen-8) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-9](../../standard/rfc3561/catalog.md#rfc3561-gen-9) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-10](../../standard/rfc3561/catalog.md#rfc3561-gen-10) | covered | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | FAIL | the test failed at observation 8, [gap 5](results.md#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route); no observation of the check decides this covered statement on its own |
| [RFC3561-GEN-11](../../standard/rfc3561/catalog.md#rfc3561-gen-11) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-GEN-12](../../standard/rfc3561/catalog.md#rfc3561-gen-12) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-13](../../standard/rfc3561/catalog.md#rfc3561-gen-13) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-14](../../standard/rfc3561/catalog.md#rfc3561-gen-14) | selected | [The origination of a RREQ](../../protocol/aodv/checks/discovery.md#the-origination-of-a-rreq) | `Rfc3561RreqOrigination` | PASS |  |
| [RFC3561-GEN-15](../../standard/rfc3561/catalog.md#rfc3561-gen-15) | covered | [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | `Rfc3561ExpandingRingSearch` | PASS |  |
| [RFC3561-GEN-16](../../standard/rfc3561/catalog.md#rfc3561-gen-16) | selected | [The buffer of data packets](../../protocol/aodv/checks/discovery.md#the-buffer-of-data-packets) | `Rfc3561DataBuffer` | PASS |  |
| [RFC3561-GEN-17](../../standard/rfc3561/catalog.md#rfc3561-gen-17) | selected | [The buffer of data packets](../../protocol/aodv/checks/discovery.md#the-buffer-of-data-packets) | `Rfc3561DataBuffer` | PASS |  |
| [RFC3561-GEN-18](../../standard/rfc3561/catalog.md#rfc3561-gen-18) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-19](../../standard/rfc3561/catalog.md#rfc3561-gen-19) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-20](../../standard/rfc3561/catalog.md#rfc3561-gen-20) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-21](../../standard/rfc3561/catalog.md#rfc3561-gen-21) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-22](../../standard/rfc3561/catalog.md#rfc3561-gen-22) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-23](../../standard/rfc3561/catalog.md#rfc3561-gen-23) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-GEN-24](../../standard/rfc3561/catalog.md#rfc3561-gen-24) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-DISS-1](../../standard/rfc3561/catalog.md#rfc3561-diss-1) | selected | [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | `Rfc3561ExpandingRingSearch` | PASS |  |
| [RFC3561-DISS-2](../../standard/rfc3561/catalog.md#rfc3561-diss-2) | selected | [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | `Rfc3561ExpandingRingSearch` | PASS |  |
| [RFC3561-DISS-3](../../standard/rfc3561/catalog.md#rfc3561-diss-3) | covered | [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | `Rfc3561ExpandingRingSearch` | PASS |  |
| [RFC3561-DISS-4](../../standard/rfc3561/catalog.md#rfc3561-diss-4) | selected | [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | `Rfc3561ExpandingRingSearch` | PASS |  |
| [RFC3561-DISS-5](../../standard/rfc3561/catalog.md#rfc3561-diss-5) | selected | [The expanding ring search](../../protocol/aodv/checks/discovery.md#the-expanding-ring-search) | `Rfc3561ExpandingRingSearch` | PASS |  |
| [RFC3561-DISS-6](../../standard/rfc3561/catalog.md#rfc3561-diss-6) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-DISS-7](../../standard/rfc3561/catalog.md#rfc3561-diss-7) | no check | — | — | — | a rule for the implementer, or a value that the text leaves to the configuration, which no observation can fail |
| [RFC3561-DISS-8](../../standard/rfc3561/catalog.md#rfc3561-diss-8) | covered | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | FAIL | the test failed at observation 2, [gap 3](results.md#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search); no observation of the check decides this covered statement on its own |
| [RFC3561-DISS-9](../../standard/rfc3561/catalog.md#rfc3561-diss-9) | selected | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | FAIL | observation 2: the first RREQ of A after the RERR of B has the IP TTL 2, TTL_START, where the last hop count 3 plus TTL_INCREMENT gives 5, [gap 3](results.md#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search) |
| [RFC3561-DISS-10](../../standard/rfc3561/catalog.md#rfc3561-diss-10) | selected | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-DISS-11](../../standard/rfc3561/catalog.md#rfc3561-diss-11) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-DISS-12](../../standard/rfc3561/catalog.md#rfc3561-diss-12) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-DISS-13](../../standard/rfc3561/catalog.md#rfc3561-diss-13) | no check | — | — | — | a rule for the implementer, or a value that the text leaves to the configuration, which no observation can fail |
| [RFC3561-DISS-14](../../standard/rfc3561/catalog.md#rfc3561-diss-14) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-FWD-1](../../standard/rfc3561/catalog.md#rfc3561-fwd-1) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-2](../../standard/rfc3561/catalog.md#rfc3561-fwd-2) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-FWD-3](../../standard/rfc3561/catalog.md#rfc3561-fwd-3) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | PASS | observation 2 held: the test found no violation of it |
| [RFC3561-FWD-4](../../standard/rfc3561/catalog.md#rfc3561-fwd-4) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | PASS | observation 5 held: the test found no violation of it |
| [RFC3561-FWD-5](../../standard/rfc3561/catalog.md#rfc3561-fwd-5) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-6](../../standard/rfc3561/catalog.md#rfc3561-fwd-6) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-7](../../standard/rfc3561/catalog.md#rfc3561-fwd-7) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-8](../../standard/rfc3561/catalog.md#rfc3561-fwd-8) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-9](../../standard/rfc3561/catalog.md#rfc3561-fwd-9) | selected | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-10](../../standard/rfc3561/catalog.md#rfc3561-fwd-10) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-11](../../standard/rfc3561/catalog.md#rfc3561-fwd-11) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-FWD-12](../../standard/rfc3561/catalog.md#rfc3561-fwd-12) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-FWD-13](../../standard/rfc3561/catalog.md#rfc3561-fwd-13) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-FWD-14](../../standard/rfc3561/catalog.md#rfc3561-fwd-14) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-FWD-15](../../standard/rfc3561/catalog.md#rfc3561-fwd-15) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | PASS | observation 5 held: the test found no violation of it |
| [RFC3561-FWD-16](../../standard/rfc3561/catalog.md#rfc3561-fwd-16) | selected | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | PASS | observation 6 held: the test found no violation of it |
| [RFC3561-FWD-17](../../standard/rfc3561/catalog.md#rfc3561-fwd-17) | covered | [The processing of a RREQ](../../protocol/aodv/checks/discovery.md#the-processing-of-a-rreq) | `Rfc3561RreqProcessing` | FAIL | the test failed at observation 7, [gap 4](results.md#gap-4-defect--a-forwarded-rreq-loses-the-u-flag); no observation of the check decides this covered statement on its own |
| [RFC3561-FWD-18](../../standard/rfc3561/catalog.md#rfc3561-fwd-18) | selected | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-FWD-19](../../standard/rfc3561/catalog.md#rfc3561-fwd-19) | covered | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | FAIL | the test failed at observation 8, [gap 5](results.md#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route); no observation of the check decides this covered statement on its own |
| [RFC3561-FWD-20](../../standard/rfc3561/catalog.md#rfc3561-fwd-20) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-REPD-1](../../standard/rfc3561/catalog.md#rfc3561-repd-1) | selected | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-REPD-2](../../standard/rfc3561/catalog.md#rfc3561-repd-2) | selected | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-REPD-3](../../standard/rfc3561/catalog.md#rfc3561-repd-3) | selected | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-REPD-4](../../standard/rfc3561/catalog.md#rfc3561-repd-4) | selected | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-REPD-5](../../standard/rfc3561/catalog.md#rfc3561-repd-5) | selected | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-REPD-6](../../standard/rfc3561/catalog.md#rfc3561-repd-6) | selected | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | PASS | observation 5 held: the test found no violation of it |
| [RFC3561-REPD-7](../../standard/rfc3561/catalog.md#rfc3561-repd-7) | covered | [A new route after a route loss](../../protocol/aodv/checks/discovery.md#a-new-route-after-a-route-loss) | `Rfc3561NewRouteAfterLoss` | FAIL | the test failed at observation 2, [gap 3](results.md#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search); no observation of the check decides this covered statement on its own |
| [RFC3561-REPD-8](../../standard/rfc3561/catalog.md#rfc3561-repd-8) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-REPD-9](../../standard/rfc3561/catalog.md#rfc3561-repd-9) | selected | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-REPD-10](../../standard/rfc3561/catalog.md#rfc3561-repd-10) | selected | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-REPD-11](../../standard/rfc3561/catalog.md#rfc3561-repd-11) | covered | [The reply of the destination](../../protocol/aodv/checks/replies.md#the-reply-of-the-destination) | `Rfc3561DestinationReply` | PASS |  |
| [RFC3561-REPI-1](../../standard/rfc3561/catalog.md#rfc3561-repi-1) | selected | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-REPI-2](../../standard/rfc3561/catalog.md#rfc3561-repi-2) | covered | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-REPI-3](../../standard/rfc3561/catalog.md#rfc3561-repi-3) | covered | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-REPI-4](../../standard/rfc3561/catalog.md#rfc3561-repi-4) | selected | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-REPI-5](../../standard/rfc3561/catalog.md#rfc3561-repi-5) | selected | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-GRAT-1](../../standard/rfc3561/catalog.md#rfc3561-grat-1) | selected | [The reply of an intermediate node](../../protocol/aodv/checks/replies.md#the-reply-of-an-intermediate-node) | `Rfc3561IntermediateReply` | PASS |  |
| [RFC3561-GRAT-2](../../standard/rfc3561/catalog.md#rfc3561-grat-2) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-GRAT-3](../../standard/rfc3561/catalog.md#rfc3561-grat-3) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 4 held: the test found no violation of it |
| [RFC3561-GRAT-4](../../standard/rfc3561/catalog.md#rfc3561-grat-4) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 5 held: the test found no violation of it |
| [RFC3561-GRAT-5](../../standard/rfc3561/catalog.md#rfc3561-grat-5) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 6 held: the test found no violation of it |
| [RFC3561-GRAT-6](../../standard/rfc3561/catalog.md#rfc3561-grat-6) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 7 held: the test found no violation of it |
| [RFC3561-GRAT-7](../../standard/rfc3561/catalog.md#rfc3561-grat-7) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | FAIL | observation 8: the gratuitous RREP of B at 5.505 s has the Lifetime 11024 ms, the time at which the route of B to E expires, where the remaining lifetime is at most 5520 ms, [gap 5](results.md#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route) |
| [RFC3561-GRAT-8](../../standard/rfc3561/catalog.md#rfc3561-grat-8) | selected | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | PASS | observation 3 held: the test found no violation of it |
| [RFC3561-GRAT-9](../../standard/rfc3561/catalog.md#rfc3561-grat-9) | covered | [The gratuitous RREP](../../protocol/aodv/checks/replies.md#the-gratuitous-rrep) | `Rfc3561GratuitousRrep` | FAIL | the test failed at observation 8, [gap 5](results.md#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route); no observation of the check decides this covered statement on its own |
| [RFC3561-RECV-1](../../standard/rfc3561/catalog.md#rfc3561-recv-1) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-2](../../standard/rfc3561/catalog.md#rfc3561-recv-2) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-3](../../standard/rfc3561/catalog.md#rfc3561-recv-3) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-4](../../standard/rfc3561/catalog.md#rfc3561-recv-4) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-5](../../standard/rfc3561/catalog.md#rfc3561-recv-5) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-RECV-6](../../standard/rfc3561/catalog.md#rfc3561-recv-6) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-RECV-7](../../standard/rfc3561/catalog.md#rfc3561-recv-7) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-RECV-8](../../standard/rfc3561/catalog.md#rfc3561-recv-8) | later | — | — | — | level 3: a crafted message with an older, an equal or a wrapped sequence number |
| [RFC3561-RECV-9](../../standard/rfc3561/catalog.md#rfc3561-recv-9) | owed | — | — | — | a mockup with two paths of different lengths to one destination, which the model claims: it updates a route with an equal sequence number and a smaller hop count (`Aodv.cc:696`, `Aodv.cc:945`) |
| [RFC3561-RECV-10](../../standard/rfc3561/catalog.md#rfc3561-recv-10) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-11](../../standard/rfc3561/catalog.md#rfc3561-recv-11) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-12](../../standard/rfc3561/catalog.md#rfc3561-recv-12) | selected | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-13](../../standard/rfc3561/catalog.md#rfc3561-recv-13) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-14](../../standard/rfc3561/catalog.md#rfc3561-recv-14) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-RECV-15](../../standard/rfc3561/catalog.md#rfc3561-recv-15) | covered | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-16](../../standard/rfc3561/catalog.md#rfc3561-recv-16) | selected | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-17](../../standard/rfc3561/catalog.md#rfc3561-recv-17) | selected | [The processing of a RREP](../../protocol/aodv/checks/replies.md#the-processing-of-a-rrep) | `Rfc3561RrepProcessing` | PASS |  |
| [RFC3561-RECV-18](../../standard/rfc3561/catalog.md#rfc3561-recv-18) | later | — | — | — | level 3: a data packet for a destination without an active route, or a link that has errors or works in one direction only |
| [RFC3561-RECV-19](../../standard/rfc3561/catalog.md#rfc3561-recv-19) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC3561-RECV-20](../../standard/rfc3561/catalog.md#rfc3561-recv-20) | later | — | — | — | level 4: a value over time, with a tolerance |
| [RFC3561-RECV-21](../../standard/rfc3561/catalog.md#rfc3561-recv-21) | covered | [A route error after a link break](../../protocol/aodv/checks/errors.md#a-route-error-after-a-link-break) | `Rfc3561RouteError` | FAIL | the test failed at observation 5, [gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it); no observation of the check decides this covered statement on its own |
| [RFC5148-JIT-1](../../standard/rfc5148/catalog.md#rfc5148-jit-1) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JIT-2](../../standard/rfc5148/catalog.md#rfc5148-jit-2) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JIT-3](../../standard/rfc5148/catalog.md#rfc5148-jit-3) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JIT-4](../../standard/rfc5148/catalog.md#rfc5148-jit-4) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JIT-5](../../standard/rfc5148/catalog.md#rfc5148-jit-5) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JIT-6](../../standard/rfc5148/catalog.md#rfc5148-jit-6) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JIT-7](../../standard/rfc5148/catalog.md#rfc5148-jit-7) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JIT-8](../../standard/rfc5148/catalog.md#rfc5148-jit-8) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JPER-1](../../standard/rfc5148/catalog.md#rfc5148-jper-1) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JPER-2](../../standard/rfc5148/catalog.md#rfc5148-jper-2) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JPER-3](../../standard/rfc5148/catalog.md#rfc5148-jper-3) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JPER-4](../../standard/rfc5148/catalog.md#rfc5148-jper-4) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JPER-5](../../standard/rfc5148/catalog.md#rfc5148-jper-5) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JPER-6](../../standard/rfc5148/catalog.md#rfc5148-jper-6) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-1](../../standard/rfc5148/catalog.md#rfc5148-jtrg-1) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-2](../../standard/rfc5148/catalog.md#rfc5148-jtrg-2) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-3](../../standard/rfc5148/catalog.md#rfc5148-jtrg-3) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-4](../../standard/rfc5148/catalog.md#rfc5148-jtrg-4) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-5](../../standard/rfc5148/catalog.md#rfc5148-jtrg-5) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-6](../../standard/rfc5148/catalog.md#rfc5148-jtrg-6) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-7](../../standard/rfc5148/catalog.md#rfc5148-jtrg-7) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-8](../../standard/rfc5148/catalog.md#rfc5148-jtrg-8) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-9](../../standard/rfc5148/catalog.md#rfc5148-jtrg-9) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-10](../../standard/rfc5148/catalog.md#rfc5148-jtrg-10) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-11](../../standard/rfc5148/catalog.md#rfc5148-jtrg-11) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-12](../../standard/rfc5148/catalog.md#rfc5148-jtrg-12) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-13](../../standard/rfc5148/catalog.md#rfc5148-jtrg-13) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JTRG-14](../../standard/rfc5148/catalog.md#rfc5148-jtrg-14) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-1](../../standard/rfc5148/catalog.md#rfc5148-jfwd-1) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-2](../../standard/rfc5148/catalog.md#rfc5148-jfwd-2) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-3](../../standard/rfc5148/catalog.md#rfc5148-jfwd-3) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-4](../../standard/rfc5148/catalog.md#rfc5148-jfwd-4) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-5](../../standard/rfc5148/catalog.md#rfc5148-jfwd-5) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-6](../../standard/rfc5148/catalog.md#rfc5148-jfwd-6) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-7](../../standard/rfc5148/catalog.md#rfc5148-jfwd-7) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-8](../../standard/rfc5148/catalog.md#rfc5148-jfwd-8) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-9](../../standard/rfc5148/catalog.md#rfc5148-jfwd-9) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JFWD-10](../../standard/rfc5148/catalog.md#rfc5148-jfwd-10) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-1](../../standard/rfc5148/catalog.md#rfc5148-jmax-1) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-2](../../standard/rfc5148/catalog.md#rfc5148-jmax-2) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-3](../../standard/rfc5148/catalog.md#rfc5148-jmax-3) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-4](../../standard/rfc5148/catalog.md#rfc5148-jmax-4) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-5](../../standard/rfc5148/catalog.md#rfc5148-jmax-5) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-6](../../standard/rfc5148/catalog.md#rfc5148-jmax-6) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-7](../../standard/rfc5148/catalog.md#rfc5148-jmax-7) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-8](../../standard/rfc5148/catalog.md#rfc5148-jmax-8) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-9](../../standard/rfc5148/catalog.md#rfc5148-jmax-9) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |
| [RFC5148-JMAX-10](../../standard/rfc5148/catalog.md#rfc5148-jmax-10) | later | — | — | — | level 4: the random delays of RFC 5148, with a tolerance |

## The coverage debt: the checks this pass owes

2 statements are `owed`: the model claims the behavior, and no check of this pass reaches it. Both need only observation, but a mockup that this pass did not build: two paths of different lengths to one destination.

| Statement | Strength | Group | What a check needs |
| --- | --- | --- | --- |
| [RFC3561-RTE-5](../../standard/rfc3561/catalog.md#rfc3561-rte-5) | description | Two paths of different lengths to one destination | a mockup with two paths of different lengths to one destination, which the model claims: it updates a route with an equal sequence number and a smaller hop count (`Aodv.cc:696`, `Aodv.cc:945`) |
| [RFC3561-RECV-9](../../standard/rfc3561/catalog.md#rfc3561-recv-9) | description | Two paths of different lengths to one destination | a mockup with two paths of different lengths to one destination, which the model claims: it updates a route with an equal sequence number and a smaller hop count (`Aodv.cc:696`, `Aodv.cc:945`) |

The 98 `later` statements are not debt of this level. Most need a timer or the jitter of RFC 5148, which is level 4. Others need a crafted message with an older or a wrapped sequence number, a data packet without a route, or a link that is not reliable, which is level 3, or subnets, which the standards map puts at level 5.

## Feature support

The rule of the guide: `supported` when every core statement passed, `partial` when some passed and some failed or have no verdict, `not supported` when every core statement that ran failed, `untested` when no core statement has a verdict.

| Feature | Level | Support | Why |
| --- | --- | --- | --- |
| [AODV-F-TRANSPORT](../../protocol/aodv/features.md#aodv-f-transport) | mandatory | supported | every core statement passed |
| [AODV-F-RREQ-MESSAGE](../../protocol/aodv/features.md#aodv-f-rreq-message) | mandatory | supported | every core statement passed |
| [AODV-F-RREP-MESSAGE](../../protocol/aodv/features.md#aodv-f-rrep-message) | mandatory | supported | every core statement passed |
| [AODV-F-RERR-MESSAGE](../../protocol/aodv/features.md#aodv-f-rerr-message) | mandatory | partial | 2 core statements passed, 2 failed |
| [AODV-F-RREP-ACK](../../protocol/aodv/features.md#aodv-f-rrep-ack) | mandatory | not supported | every core statement that ran failed (2) |
| [AODV-F-SUBNET-ROUTES](../../protocol/aodv/features.md#aodv-f-subnet-routes) | mandatory | untested | no core statement has a verdict: later |
| [AODV-F-SEQUENCE-NUMBERS](../../protocol/aodv/features.md#aodv-f-sequence-numbers) | mandatory | partial | 2 core statements passed, 0 failed, 3 without a verdict: later |
| [AODV-F-ROUTE-TABLE](../../protocol/aodv/features.md#aodv-f-route-table) | mandatory | partial | 2 core statements passed, 1 failed, 3 without a verdict: later, owed |
| [AODV-F-ROUTE-LIFETIME](../../protocol/aodv/features.md#aodv-f-route-lifetime) | mandatory | untested | no core statement has a verdict: later |
| [AODV-F-ROUTE-REQUEST-GENERATION](../../protocol/aodv/features.md#aodv-f-route-request-generation) | mandatory | partial | 6 core statements passed, 0 failed, 1 without a verdict: later |
| [AODV-F-ROUTE-DISCOVERY-RETRIES](../../protocol/aodv/features.md#aodv-f-route-discovery-retries) | mandatory | partial | 1 core statements passed, 0 failed, 2 without a verdict: later |
| [AODV-F-DATA-BUFFERING](../../protocol/aodv/features.md#aodv-f-data-buffering) | optional | supported | every core statement passed |
| [AODV-F-EXPANDING-RING-SEARCH](../../protocol/aodv/features.md#aodv-f-expanding-ring-search) | optional | supported | every core statement passed |
| [AODV-F-RATE-LIMITS](../../protocol/aodv/features.md#aodv-f-rate-limits) | optional | untested | no core statement has a verdict: later |
| [AODV-F-REQUEST-PROCESSING](../../protocol/aodv/features.md#aodv-f-request-processing) | mandatory | partial | 9 core statements passed, 1 failed |
| [AODV-F-REPLY-BY-DESTINATION](../../protocol/aodv/features.md#aodv-f-reply-by-destination) | mandatory | supported | every core statement passed |
| [AODV-F-REPLY-BY-INTERMEDIATE](../../protocol/aodv/features.md#aodv-f-reply-by-intermediate) | unstated | supported | every core statement passed |
| [AODV-F-GRATUITOUS-RREP](../../protocol/aodv/features.md#aodv-f-gratuitous-rrep) | mandatory | supported | every core statement passed |
| [AODV-F-REPLY-PROCESSING](../../protocol/aodv/features.md#aodv-f-reply-processing) | mandatory | partial | 8 core statements passed, 0 failed, 3 without a verdict: later, owed |
| [AODV-F-ROUTE-ERROR](../../protocol/aodv/features.md#aodv-f-route-error) | mandatory | partial | 7 core statements passed, 2 failed |
| [AODV-F-JITTER-PERIODIC](../../protocol/aodv/features.md#aodv-f-jitter-periodic) | optional | untested | no core statement has a verdict: later |
| [AODV-F-JITTER-TRIGGERED](../../protocol/aodv/features.md#aodv-f-jitter-triggered) | optional | untested | no core statement has a verdict: later |
| [AODV-F-JITTER-FORWARDING](../../protocol/aodv/features.md#aodv-f-jitter-forwarding) | optional | untested | no core statement has a verdict: later |
| [AODV-F-MAXJITTER](../../protocol/aodv/features.md#aodv-f-maxjitter) | mandatory | untested | no core statement has a verdict: later |

- **AODV-F-RREP-ACK is not supported**: the originator of a RREQ sends no RREP-ACK for a RREP with the A flag ([gap 2](results.md#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag)). RACK-2, the Type of the RREP-ACK, takes the FAIL of the same test, because no RREP-ACK is on the air.
- **AODV-F-RERR-MESSAGE is partial**: a RERR names the unreachable neighbor twice, so its DestCount is larger than the number of unreachable destinations ([gap 1](results.md#gap-1-defect--a-rerr-names-the-unreachable-neighbor-twice)). RERR-6, a covered statement of the same test, takes its FAIL.
- **AODV-F-ROUTE-ERROR is partial**: a RERR is a broadcast also when only one neighbor needs it ([gap 6](results.md#gap-6-defect--a-rerr-is-a-broadcast-also-when-only-one-neighbor-needs-it)). ERR-11, a covered statement of the same test, takes its FAIL. The same test makes AODV-F-ROUTE-TABLE partial by RTE-12, the precursor list, which no observation decides.
- **AODV-F-REQUEST-PROCESSING is partial by one covered statement**, FWD-17, of the failing test of the processing of a RREQ, which fails at the U flag ([gap 4](results.md#gap-4-defect--a-forwarded-rreq-loses-the-u-flag)). The U flag is a supporting statement of AODV-F-RREQ-MESSAGE, which its core statements keep supported.
- **Two supported features have a failing supporting statement**: AODV-F-EXPANDING-RING-SEARCH, whose first RREQ after a route loss starts at TTL_START ([gap 3](results.md#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search)), and AODV-F-GRATUITOUS-RREP, whose Lifetime is the absolute expiry time of the route ([gap 5](results.md#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route)). Their core statements passed.
- **The other partial features failed nothing**: every core statement that ran passed, and the others need level 3 or 4, or are owed.
- **The 3 untested mandatory features have core rules only for a timer or a mechanism of level 5**: the lifetimes of the routes, the bounds of MAXJITTER, and the subnets. The four untested optional features are the jitter and the rate limits, which are level 4.

## Achieved level

**Level 2, reached, for the normal path.** Target: level 2, from [`standards.md`](../../protocol/aodv/standards.md#target-level).

| Half of the criterion | State | Evidence |
| --- | --- | --- |
| Every normal-path mandatory mechanism of the base document appears as a feature | holds | the catalogs hold every normative statement of the in-scope set, 246 entries; the feature map has 24 features and places every entry |
| Every mandatory feature has a core check that ran and has a verdict | holds for the normal path | 14 of the 17 mandatory features have core checks that ran: 15 tests, 9 PASS, 0 FAIL (expected), 6 FAIL. The 3 others have core rules only for a timer or a mechanism of level 5, which are not mechanisms of the normal path |

| Level | State | What it needs |
| --- | --- | --- |
| 1, Survey | **reached** | — |
| 2, Core | **reached**, for the normal path | the 2 `owed` statements are the debt of the level; see [the coverage debt](#the-coverage-debt-the-checks-this-pass-owes) |
| 3, Edge | not started | crafted messages with old or wrapped sequence numbers, a data packet without a route, a link that works in one direction only (§6.8), and a node that stops or restarts |
| 4, Dynamics | not started | the waits for a RREP and their backoff, the lifetimes of the routes, the rate limits, the Hello messages and the local connectivity (§6.9, §6.10), and the jitter of RFC 5148 |
| 5, Complete | not started | local repair (§6.12), the actions after reboot (§6.13), several interfaces (§6.14), subnets and aggregated networks (§7), and other networks (§8) |

## Pass log

| Pass | Date | Level | Scope | Result |
| --- | --- | --- | --- | --- |
| 1 | 2026-09-23 | **1, reached** | RFC 3561 and RFC 5148 downloaded; the standards map; the claims of the model | no run; no obsolete claim; one claim (local repair) reads as a refusal but is a claim by the guide's own rule, because the switch already exists |
| 2 | 2026-10-29 | **2, reached, for the normal path** | the catalogs of RFC 3561 §5, §6 with §6.1 to §6.7 and §6.11, and of RFC 5148 §5 (246 entries); 24 features; 15 checks; 15 tests; the conformance matrix | 9 PASS, 6 FAIL, none declared expected; six gaps of the model, all defects; 2 statements owed |

## Out of scope

The parts of the two documents that state no behavior of a node, and the sections outside the in-scope set, are listed at the end of each catalog: [RFC 3561](../../standard/rfc3561/catalog.md#what-the-catalog-leaves-out), [RFC 5148](../../standard/rfc5148/catalog.md#what-the-catalog-leaves-out).
