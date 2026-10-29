# DiffServ — coverage ledger

> **Kind:** ledger · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [standards.md](../../protocol/diffserv/standards.md), [rfc2474/catalog.md](../../standard/rfc2474/catalog.md), [rfc2475/catalog.md](../../standard/rfc2475/catalog.md), [rfc2597/catalog.md](../../standard/rfc2597/catalog.md), [rfc3246/catalog.md](../../standard/rfc3246/catalog.md), [rfc2697/catalog.md](../../standard/rfc2697/catalog.md), [rfc2698/catalog.md](../../standard/rfc2698/catalog.md), [rfc3260/catalog.md](../../standard/rfc3260/catalog.md), [features.md](../../protocol/diffserv/features.md), [checks.md](../../protocol/diffserv/checks.md), [conformance.md](conformance.md)

The single place that holds the changing state of the DiffServ workflow. Every other artifact of this protocol states what a standard says and never changes again unless the standard changes. This one changes on every pass.

**No step edits an artifact of an earlier step. Steps 5, 6 and 7 record their outcome here.**

State of the ledger, from this run:

- Date: 2026-10-29 15:08 +0100
- INET: branch `topic/standards-tests-diffserv-level2`, commit `89911e2d14`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9654c0052f`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass with the same src tree; Ubuntu clang 23.0.0, Ubuntu 26.04.1 LTS
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/diffserv$'`
- Suite: 8 tests, 8 PASS, 0 FAIL (expected), 0 FAIL (unexpected), so the suite reports FAIL
- Target level: 2

The analysis of every failure is in [`results.md`](results.md#the-model-gaps).

## Statement coverage

`Status` is the state of the workflow, not of the standard:

| Status | Means |
| --- | --- |
| `selected` | a check targets it |
| `covered` | a selected check establishes it as a side effect |
| `owed` | the model claims the behavior and **no check exists yet**; the note names what a check would need |
| `later` | it needs a level above 2: an unknown codepoint, a fragment or a configuration that the RFCs forbid (level 3); a load over time, measured with a tolerance (level 4) |
| `no check` | the model does not claim the behavior, or it is a rule for the implementer or the network manager that no observation can fail, so [the third principle](../../../guide/derive-tests-from-a-standard.md#principle-a-claimed-feature-gets-a-test) asks for no test |

A verdict belongs to the test. Where a test fails at one observation and the observation of a statement held, the row says PASS and names the observation in the note. A covered statement of a test that failed takes the verdict of that test, and the note names the observations that failed, unless an observation that held decides the statement. Where two tests carry one check, a covered statement takes the verdict of the test that passed.

| Status | RFC 2474 | RFC 2475 | RFC 2597 | RFC 3246 | RFC 2697 | RFC 2698 | RFC 3260 | all |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| `selected` | 5 | 11 | 14 | 1 | 14 | 11 | 2 | 58 |
| `covered` | 8 | 7 | 3 | 0 | 5 | 5 | 4 | 32 |
| `owed` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `later` | 5 | 10 | 23 | 44 | 2 | 3 | 0 | 87 |
| `no check` | 8 | 6 | 3 | 13 | 1 | 1 | 7 | 39 |
| all | 26 | 34 | 43 | 58 | 22 | 20 | 13 | 216 |

| Statement | Status | Check | Test | Verdict | Note |
| --- | --- | --- | --- | --- | --- |
| [RFC2474-DSF-1](../../standard/rfc2474/catalog.md#rfc2474-dsf-1) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2474-DSF-2](../../standard/rfc2474/catalog.md#rfc2474-dsf-2) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2474-DSF-3](../../standard/rfc2474/catalog.md#rfc2474-dsf-3) | selected | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2474-DSF-4](../../standard/rfc2474/catalog.md#rfc2474-dsf-4) | selected | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2474-DSF-5](../../standard/rfc2474/catalog.md#rfc2474-dsf-5) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2474-DSF-6](../../standard/rfc2474/catalog.md#rfc2474-dsf-6) | selected | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2474-DSF-7](../../standard/rfc2474/catalog.md#rfc2474-dsf-7) | selected | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2474-DSF-8](../../standard/rfc2474/catalog.md#rfc2474-dsf-8) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2474-DSF-9](../../standard/rfc2474/catalog.md#rfc2474-dsf-9) | covered | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2474-DSF-10](../../standard/rfc2474/catalog.md#rfc2474-dsf-10) | covered | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2474-DSF-11](../../standard/rfc2474/catalog.md#rfc2474-dsf-11) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2474-DSF-12](../../standard/rfc2474/catalog.md#rfc2474-dsf-12) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2474-DSF-13](../../standard/rfc2474/catalog.md#rfc2474-dsf-13) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2474-DSF-14](../../standard/rfc2474/catalog.md#rfc2474-dsf-14) | covered | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2474-DSF-15](../../standard/rfc2474/catalog.md#rfc2474-dsf-15) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2474-DSF-16](../../standard/rfc2474/catalog.md#rfc2474-dsf-16) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2474-DSF-17](../../standard/rfc2474/catalog.md#rfc2474-dsf-17) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2474-DSF-18](../../standard/rfc2474/catalog.md#rfc2474-dsf-18) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2474-DSF-19](../../standard/rfc2474/catalog.md#rfc2474-dsf-19) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC2474-DSF-20](../../standard/rfc2474/catalog.md#rfc2474-dsf-20) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC2474-DSF-21](../../standard/rfc2474/catalog.md#rfc2474-dsf-21) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC2474-DSF-22](../../standard/rfc2474/catalog.md#rfc2474-dsf-22) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC2474-DSF-23](../../standard/rfc2474/catalog.md#rfc2474-dsf-23) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2474-CS-1](../../standard/rfc2474/catalog.md#rfc2474-cs-1) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2474-CS-2](../../standard/rfc2474/catalog.md#rfc2474-cs-2) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2474-CS-3](../../standard/rfc2474/catalog.md#rfc2474-cs-3) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-CLS-1](../../standard/rfc2475/catalog.md#rfc2475-cls-1) | covered | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2475-CLS-2](../../standard/rfc2475/catalog.md#rfc2475-cls-2) | selected | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2475-CLS-3](../../standard/rfc2475/catalog.md#rfc2475-cls-3) | selected | [The MF classifier](../../protocol/diffserv/checks/conditioning.md#the-mf-classifier) | `Rfc2475MfClassifier` | PASS |  |
| [RFC2475-CLS-4](../../standard/rfc2475/catalog.md#rfc2475-cls-4) | covered | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2475-CLS-5](../../standard/rfc2475/catalog.md#rfc2475-cls-5) | covered | [The MF classifier](../../protocol/diffserv/checks/conditioning.md#the-mf-classifier) | `Rfc2475MfClassifier` | PASS |  |
| [RFC2475-CLS-6](../../standard/rfc2475/catalog.md#rfc2475-cls-6) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2475-CLS-7](../../standard/rfc2475/catalog.md#rfc2475-cls-7) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2475-PROF-1](../../standard/rfc2475/catalog.md#rfc2475-prof-1) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2475-PROF-2](../../standard/rfc2475/catalog.md#rfc2475-prof-2) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2475-PROF-3](../../standard/rfc2475/catalog.md#rfc2475-prof-3) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-PROF-4](../../standard/rfc2475/catalog.md#rfc2475-prof-4) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2475-PROF-5](../../standard/rfc2475/catalog.md#rfc2475-prof-5) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-PROF-6](../../standard/rfc2475/catalog.md#rfc2475-prof-6) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-PROF-7](../../standard/rfc2475/catalog.md#rfc2475-prof-7) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC2475-PROF-8](../../standard/rfc2475/catalog.md#rfc2475-prof-8) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC2475-PROF-9](../../standard/rfc2475/catalog.md#rfc2475-prof-9) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-PROF-10](../../standard/rfc2475/catalog.md#rfc2475-prof-10) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC2475-PROF-11](../../standard/rfc2475/catalog.md#rfc2475-prof-11) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2475-COND-1](../../standard/rfc2475/catalog.md#rfc2475-cond-1) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2475-COND-2](../../standard/rfc2475/catalog.md#rfc2475-cond-2) | selected | [The MF classifier](../../protocol/diffserv/checks/conditioning.md#the-mf-classifier) | `Rfc2475MfClassifier` | PASS |  |
| [RFC2475-COND-3](../../standard/rfc2475/catalog.md#rfc2475-cond-3) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2475-COND-4](../../standard/rfc2475/catalog.md#rfc2475-cond-4) | covered | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2475-COND-5](../../standard/rfc2475/catalog.md#rfc2475-cond-5) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2475-COND-6](../../standard/rfc2475/catalog.md#rfc2475-cond-6) | covered | [The MF classifier](../../protocol/diffserv/checks/conditioning.md#the-mf-classifier) | `Rfc2475MfClassifier` | PASS |  |
| [RFC2475-COND-7](../../standard/rfc2475/catalog.md#rfc2475-cond-7) | selected | [The MF classifier](../../protocol/diffserv/checks/conditioning.md#the-mf-classifier) | `Rfc2475MfClassifier` | PASS |  |
| [RFC2475-METER-1](../../standard/rfc2475/catalog.md#rfc2475-meter-1) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2475-METER-2](../../standard/rfc2475/catalog.md#rfc2475-meter-2) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2475-MARK-1](../../standard/rfc2475/catalog.md#rfc2475-mark-1) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2475-MARK-2](../../standard/rfc2475/catalog.md#rfc2475-mark-2) | covered | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2475-MARK-3](../../standard/rfc2475/catalog.md#rfc2475-mark-3) | covered | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC2475-SHAPE-1](../../standard/rfc2475/catalog.md#rfc2475-shape-1) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-SHAPE-2](../../standard/rfc2475/catalog.md#rfc2475-shape-2) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-DROP-1](../../standard/rfc2475/catalog.md#rfc2475-drop-1) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2475-DROP-2](../../standard/rfc2475/catalog.md#rfc2475-drop-2) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-1](../../standard/rfc2597/catalog.md#rfc2597-afg-1) | covered | [The order of an AF microflow](../../protocol/diffserv/checks/phb.md#the-order-of-an-af-microflow) | `Rfc2597AfMicroflowOrder` | PASS |  |
| [RFC2597-AFG-2](../../standard/rfc2597/catalog.md#rfc2597-afg-2) | covered | [The order of an AF microflow](../../protocol/diffserv/checks/phb.md#the-order-of-an-af-microflow) | `Rfc2597AfMicroflowOrder` | PASS |  |
| [RFC2597-AFG-3](../../standard/rfc2597/catalog.md#rfc2597-afg-3) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2597-AFG-4](../../standard/rfc2597/catalog.md#rfc2597-afg-4) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-5](../../standard/rfc2597/catalog.md#rfc2597-afg-5) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-6](../../standard/rfc2597/catalog.md#rfc2597-afg-6) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-7](../../standard/rfc2597/catalog.md#rfc2597-afg-7) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-8](../../standard/rfc2597/catalog.md#rfc2597-afg-8) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-9](../../standard/rfc2597/catalog.md#rfc2597-afg-9) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-10](../../standard/rfc2597/catalog.md#rfc2597-afg-10) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-11](../../standard/rfc2597/catalog.md#rfc2597-afg-11) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-12](../../standard/rfc2597/catalog.md#rfc2597-afg-12) | selected | [The order of an AF microflow](../../protocol/diffserv/checks/phb.md#the-order-of-an-af-microflow) | `Rfc2597AfMicroflowOrder` | PASS |  |
| [RFC2597-AFG-13](../../standard/rfc2597/catalog.md#rfc2597-afg-13) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-14](../../standard/rfc2597/catalog.md#rfc2597-afg-14) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-15](../../standard/rfc2597/catalog.md#rfc2597-afg-15) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-16](../../standard/rfc2597/catalog.md#rfc2597-afg-16) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-17](../../standard/rfc2597/catalog.md#rfc2597-afg-17) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFG-18](../../standard/rfc2597/catalog.md#rfc2597-afg-18) | selected | [The order of an AF microflow](../../protocol/diffserv/checks/phb.md#the-order-of-an-af-microflow) | `Rfc2597AfMicroflowOrder` | PASS |  |
| [RFC2597-AFG-19](../../standard/rfc2597/catalog.md#rfc2597-afg-19) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2597-AFG-20](../../standard/rfc2597/catalog.md#rfc2597-afg-20) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2597-AFQ-1](../../standard/rfc2597/catalog.md#rfc2597-afq-1) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-2](../../standard/rfc2597/catalog.md#rfc2597-afq-2) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-3](../../standard/rfc2597/catalog.md#rfc2597-afq-3) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-4](../../standard/rfc2597/catalog.md#rfc2597-afq-4) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-5](../../standard/rfc2597/catalog.md#rfc2597-afq-5) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-6](../../standard/rfc2597/catalog.md#rfc2597-afq-6) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-7](../../standard/rfc2597/catalog.md#rfc2597-afq-7) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-8](../../standard/rfc2597/catalog.md#rfc2597-afq-8) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-9](../../standard/rfc2597/catalog.md#rfc2597-afq-9) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFQ-10](../../standard/rfc2597/catalog.md#rfc2597-afq-10) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC2597-AFCP-1](../../standard/rfc2597/catalog.md#rfc2597-afcp-1) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-2](../../standard/rfc2597/catalog.md#rfc2597-afcp-2) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-3](../../standard/rfc2597/catalog.md#rfc2597-afcp-3) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-4](../../standard/rfc2597/catalog.md#rfc2597-afcp-4) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-5](../../standard/rfc2597/catalog.md#rfc2597-afcp-5) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-6](../../standard/rfc2597/catalog.md#rfc2597-afcp-6) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-7](../../standard/rfc2597/catalog.md#rfc2597-afcp-7) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-8](../../standard/rfc2597/catalog.md#rfc2597-afcp-8) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-9](../../standard/rfc2597/catalog.md#rfc2597-afcp-9) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-10](../../standard/rfc2597/catalog.md#rfc2597-afcp-10) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-11](../../standard/rfc2597/catalog.md#rfc2597-afcp-11) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-12](../../standard/rfc2597/catalog.md#rfc2597-afcp-12) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC2597-AFCP-13](../../standard/rfc2597/catalog.md#rfc2597-afcp-13) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC3246-EFI-1](../../standard/rfc3246/catalog.md#rfc3246-efi-1) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFI-2](../../standard/rfc3246/catalog.md#rfc3246-efi-2) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFI-3](../../standard/rfc3246/catalog.md#rfc3246-efi-3) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFI-4](../../standard/rfc3246/catalog.md#rfc3246-efi-4) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFI-5](../../standard/rfc3246/catalog.md#rfc3246-efi-5) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFI-6](../../standard/rfc3246/catalog.md#rfc3246-efi-6) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFI-7](../../standard/rfc3246/catalog.md#rfc3246-efi-7) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-1](../../standard/rfc3246/catalog.md#rfc3246-efd-1) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-2](../../standard/rfc3246/catalog.md#rfc3246-efd-2) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-3](../../standard/rfc3246/catalog.md#rfc3246-efd-3) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-4](../../standard/rfc3246/catalog.md#rfc3246-efd-4) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-5](../../standard/rfc3246/catalog.md#rfc3246-efd-5) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-6](../../standard/rfc3246/catalog.md#rfc3246-efd-6) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-7](../../standard/rfc3246/catalog.md#rfc3246-efd-7) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-8](../../standard/rfc3246/catalog.md#rfc3246-efd-8) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-9](../../standard/rfc3246/catalog.md#rfc3246-efd-9) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-10](../../standard/rfc3246/catalog.md#rfc3246-efd-10) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-11](../../standard/rfc3246/catalog.md#rfc3246-efd-11) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFD-12](../../standard/rfc3246/catalog.md#rfc3246-efd-12) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFD-13](../../standard/rfc3246/catalog.md#rfc3246-efd-13) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFD-14](../../standard/rfc3246/catalog.md#rfc3246-efd-14) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-15](../../standard/rfc3246/catalog.md#rfc3246-efd-15) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-16](../../standard/rfc3246/catalog.md#rfc3246-efd-16) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-17](../../standard/rfc3246/catalog.md#rfc3246-efd-17) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-18](../../standard/rfc3246/catalog.md#rfc3246-efd-18) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-19](../../standard/rfc3246/catalog.md#rfc3246-efd-19) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-20](../../standard/rfc3246/catalog.md#rfc3246-efd-20) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-21](../../standard/rfc3246/catalog.md#rfc3246-efd-21) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-22](../../standard/rfc3246/catalog.md#rfc3246-efd-22) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFD-23](../../standard/rfc3246/catalog.md#rfc3246-efd-23) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFD-24](../../standard/rfc3246/catalog.md#rfc3246-efd-24) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFD-25](../../standard/rfc3246/catalog.md#rfc3246-efd-25) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFD-26](../../standard/rfc3246/catalog.md#rfc3246-efd-26) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-1](../../standard/rfc3246/catalog.md#rfc3246-efm-1) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-2](../../standard/rfc3246/catalog.md#rfc3246-efm-2) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-3](../../standard/rfc3246/catalog.md#rfc3246-efm-3) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-4](../../standard/rfc3246/catalog.md#rfc3246-efm-4) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-5](../../standard/rfc3246/catalog.md#rfc3246-efm-5) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-6](../../standard/rfc3246/catalog.md#rfc3246-efm-6) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-7](../../standard/rfc3246/catalog.md#rfc3246-efm-7) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-8](../../standard/rfc3246/catalog.md#rfc3246-efm-8) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-9](../../standard/rfc3246/catalog.md#rfc3246-efm-9) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-10](../../standard/rfc3246/catalog.md#rfc3246-efm-10) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFM-11](../../standard/rfc3246/catalog.md#rfc3246-efm-11) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-12](../../standard/rfc3246/catalog.md#rfc3246-efm-12) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-13](../../standard/rfc3246/catalog.md#rfc3246-efm-13) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFM-14](../../standard/rfc3246/catalog.md#rfc3246-efm-14) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFM-15](../../standard/rfc3246/catalog.md#rfc3246-efm-15) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3246-EFM-16](../../standard/rfc3246/catalog.md#rfc3246-efm-16) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFO-1](../../standard/rfc3246/catalog.md#rfc3246-efo-1) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFO-2](../../standard/rfc3246/catalog.md#rfc3246-efo-2) | selected | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC3246-EFO-3](../../standard/rfc3246/catalog.md#rfc3246-efo-3) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC3246-EFO-4](../../standard/rfc3246/catalog.md#rfc3246-efo-4) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC3246-EFO-5](../../standard/rfc3246/catalog.md#rfc3246-efo-5) | no check | — | — | — | a rule for the operator of a DS domain, who configures its boundary nodes, or a behavior of a tunnel, which the DiffServ model does not claim; no observation of one node fails it |
| [RFC3246-EFO-6](../../standard/rfc3246/catalog.md#rfc3246-efo-6) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFO-7](../../standard/rfc3246/catalog.md#rfc3246-efo-7) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFO-8](../../standard/rfc3246/catalog.md#rfc3246-efo-8) | later | — | — | — | level 4: a load over time, and a measure with a tolerance |
| [RFC3246-EFO-9](../../standard/rfc3246/catalog.md#rfc3246-efo-9) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2697-SRCFG-1](../../standard/rfc2697/catalog.md#rfc2697-srcfg-1) | covered | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRCFG-2](../../standard/rfc2697/catalog.md#rfc2697-srcfg-2) | covered | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRCFG-3](../../standard/rfc2697/catalog.md#rfc2697-srcfg-3) | covered | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRCFG-4](../../standard/rfc2697/catalog.md#rfc2697-srcfg-4) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2697-SRCFG-5](../../standard/rfc2697/catalog.md#rfc2697-srcfg-5) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2697-SRMET-1](../../standard/rfc2697/catalog.md#rfc2697-srmet-1) | covered | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-2](../../standard/rfc2697/catalog.md#rfc2697-srmet-2) | covered | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-3](../../standard/rfc2697/catalog.md#rfc2697-srmet-3) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-4](../../standard/rfc2697/catalog.md#rfc2697-srmet-4) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-5](../../standard/rfc2697/catalog.md#rfc2697-srmet-5) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-6](../../standard/rfc2697/catalog.md#rfc2697-srmet-6) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-7](../../standard/rfc2697/catalog.md#rfc2697-srmet-7) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-8](../../standard/rfc2697/catalog.md#rfc2697-srmet-8) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-9](../../standard/rfc2697/catalog.md#rfc2697-srmet-9) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-10](../../standard/rfc2697/catalog.md#rfc2697-srmet-10) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-11](../../standard/rfc2697/catalog.md#rfc2697-srmet-11) | selected | [The srTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-aware-mode) | `Rfc2697SrTcmColorAware` | PASS |  |
| [RFC2697-SRMET-12](../../standard/rfc2697/catalog.md#rfc2697-srmet-12) | selected | [The srTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-aware-mode) | `Rfc2697SrTcmColorAware` | PASS |  |
| [RFC2697-SRMET-13](../../standard/rfc2697/catalog.md#rfc2697-srmet-13) | selected | [The srTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-aware-mode) | `Rfc2697SrTcmColorAware` | PASS |  |
| [RFC2697-SRMET-14](../../standard/rfc2697/catalog.md#rfc2697-srmet-14) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMET-15](../../standard/rfc2697/catalog.md#rfc2697-srmet-15) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2697-SRMRK-1](../../standard/rfc2697/catalog.md#rfc2697-srmrk-1) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2697-SRMRK-2](../../standard/rfc2697/catalog.md#rfc2697-srmrk-2) | selected | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | `Rfc2697SrTcmColorBlind` | PASS |  |
| [RFC2698-TRCFG-1](../../standard/rfc2698/catalog.md#rfc2698-trcfg-1) | covered | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRCFG-2](../../standard/rfc2698/catalog.md#rfc2698-trcfg-2) | covered | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRCFG-3](../../standard/rfc2698/catalog.md#rfc2698-trcfg-3) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2698-TRCFG-4](../../standard/rfc2698/catalog.md#rfc2698-trcfg-4) | covered | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRCFG-5](../../standard/rfc2698/catalog.md#rfc2698-trcfg-5) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2698-TRCFG-6](../../standard/rfc2698/catalog.md#rfc2698-trcfg-6) | later | — | — | — | level 3: an unknown codepoint, a fragment, or a configuration that the RFCs forbid |
| [RFC2698-TRMET-1](../../standard/rfc2698/catalog.md#rfc2698-trmet-1) | covered | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-2](../../standard/rfc2698/catalog.md#rfc2698-trmet-2) | covered | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-3](../../standard/rfc2698/catalog.md#rfc2698-trmet-3) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-4](../../standard/rfc2698/catalog.md#rfc2698-trmet-4) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-5](../../standard/rfc2698/catalog.md#rfc2698-trmet-5) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-6](../../standard/rfc2698/catalog.md#rfc2698-trmet-6) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-7](../../standard/rfc2698/catalog.md#rfc2698-trmet-7) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-8](../../standard/rfc2698/catalog.md#rfc2698-trmet-8) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMET-9](../../standard/rfc2698/catalog.md#rfc2698-trmet-9) | selected | [The trTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-aware-mode) | `Rfc2698TrTcmColorAware` | PASS |  |
| [RFC2698-TRMET-10](../../standard/rfc2698/catalog.md#rfc2698-trmet-10) | selected | [The trTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-aware-mode) | `Rfc2698TrTcmColorAware` | PASS |  |
| [RFC2698-TRMET-11](../../standard/rfc2698/catalog.md#rfc2698-trmet-11) | selected | [The trTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-aware-mode) | `Rfc2698TrTcmColorAware` | PASS |  |
| [RFC2698-TRMET-12](../../standard/rfc2698/catalog.md#rfc2698-trmet-12) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC2698-TRMRK-1](../../standard/rfc2698/catalog.md#rfc2698-trmrk-1) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC2698-TRMRK-2](../../standard/rfc2698/catalog.md#rfc2698-trmrk-2) | selected | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | `Rfc2698TrTcmColorBlind` | PASS |  |
| [RFC3260-DSFC-1](../../standard/rfc3260/catalog.md#rfc3260-dsfc-1) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC3260-DSFC-2](../../standard/rfc3260/catalog.md#rfc3260-dsfc-2) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC3260-DSFC-3](../../standard/rfc3260/catalog.md#rfc3260-dsfc-3) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3260-DSFC-4](../../standard/rfc3260/catalog.md#rfc3260-dsfc-4) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC3260-DSFC-5](../../standard/rfc3260/catalog.md#rfc3260-dsfc-5) | covered | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | `Rfc2597RecommendedCodepoints` | PASS |  |
| [RFC3260-DSFC-6](../../standard/rfc3260/catalog.md#rfc3260-dsfc-6) | selected | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC3260-DSFC-7](../../standard/rfc3260/catalog.md#rfc3260-dsfc-7) | selected | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | `Rfc2474PhbSelection` | PASS |  |
| [RFC3260-DSFC-8](../../standard/rfc3260/catalog.md#rfc3260-dsfc-8) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3260-DSFC-9](../../standard/rfc3260/catalog.md#rfc3260-dsfc-9) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3260-TOS-1](../../standard/rfc3260/catalog.md#rfc3260-tos-1) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3260-TOS-2](../../standard/rfc3260/catalog.md#rfc3260-tos-2) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3260-TOS-3](../../standard/rfc3260/catalog.md#rfc3260-tos-3) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |
| [RFC3260-TOS-4](../../standard/rfc3260/catalog.md#rfc3260-tos-4) | no check | — | — | — | a rule for the implementer, the operator or the authors of documents, or a choice that no observation can fail |

## The coverage debt: the checks this pass owes

No statement is `owed`: every claimed behavior that needs only observation has a check of this pass.

| Statement | Strength | Group | What a check needs |
| --- | --- | --- | --- |


The 87 `later` statements are not debt of this level. Most need a load over time and a measure with a tolerance, which is level 4: the service rate, the delay and the loss of EF, the forwarding resources of the AF classes, the loss of each drop precedence and the active queue management. Others need an unknown codepoint, a fragment or a forbidden configuration, which is level 3.

## Feature support

The rule of the guide: `supported` when every core statement passed, `partial` when some passed and some failed or have no verdict, `not supported` when every core statement that ran failed, `untested` when no core statement has a verdict.

| Feature | Level | Support | Why |
| --- | --- | --- | --- |
| [DIFFSERV-F-DS-FIELD](../../protocol/diffserv/features.md#diffserv-f-ds-field) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-PHB-SELECTION](../../protocol/diffserv/features.md#diffserv-f-phb-selection) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-RECOMMENDED-CODEPOINTS](../../protocol/diffserv/features.md#diffserv-f-recommended-codepoints) | optional | supported | every core statement passed |
| [DIFFSERV-F-CLASS-SELECTOR-PHB](../../protocol/diffserv/features.md#diffserv-f-class-selector-phb) | mandatory | untested | no core statement has a verdict: later |
| [DIFFSERV-F-UNKNOWN-CODEPOINTS](../../protocol/diffserv/features.md#diffserv-f-unknown-codepoints) | mandatory | untested | no core statement has a verdict: later |
| [DIFFSERV-F-DOMAIN-BOUNDARY](../../protocol/diffserv/features.md#diffserv-f-domain-boundary) | unstated | partial | 1 core statements passed, 0 failed, 1 without a verdict: no check |
| [DIFFSERV-F-TOS-COMPATIBILITY](../../protocol/diffserv/features.md#diffserv-f-tos-compatibility) | unstated | untested | no core statement has a verdict: no check |
| [DIFFSERV-F-CLASSIFIER](../../protocol/diffserv/features.md#diffserv-f-classifier) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-TRAFFIC-PROFILE](../../protocol/diffserv/features.md#diffserv-f-traffic-profile) | optional | supported | every core statement passed |
| [DIFFSERV-F-TRAFFIC-CONDITIONER](../../protocol/diffserv/features.md#diffserv-f-traffic-conditioner) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-MARKER](../../protocol/diffserv/features.md#diffserv-f-marker) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-SHAPER-AND-DROPPER](../../protocol/diffserv/features.md#diffserv-f-shaper-and-dropper) | optional | untested | no core statement has a verdict: later |
| [DIFFSERV-F-SRTCM](../../protocol/diffserv/features.md#diffserv-f-srtcm) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-SRTCM-COLOR-AWARE](../../protocol/diffserv/features.md#diffserv-f-srtcm-color-aware) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-TRTCM](../../protocol/diffserv/features.md#diffserv-f-trtcm) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-TRTCM-COLOR-AWARE](../../protocol/diffserv/features.md#diffserv-f-trtcm-color-aware) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-AF-CLASSES](../../protocol/diffserv/features.md#diffserv-f-af-classes) | mandatory | untested | no core statement has a verdict: later |
| [DIFFSERV-F-AF-DROP-PRECEDENCE](../../protocol/diffserv/features.md#diffserv-f-af-drop-precedence) | mandatory | partial | 1 core statements passed, 0 failed, 4 without a verdict: later |
| [DIFFSERV-F-AF-QUEUE-MANAGEMENT](../../protocol/diffserv/features.md#diffserv-f-af-queue-management) | mandatory | untested | no core statement has a verdict: later |
| [DIFFSERV-F-MICROFLOW-ORDER](../../protocol/diffserv/features.md#diffserv-f-microflow-order) | mandatory | supported | every core statement passed |
| [DIFFSERV-F-EF-SERVICE-RATE](../../protocol/diffserv/features.md#diffserv-f-ef-service-rate) | mandatory | untested | no core statement has a verdict: later |
| [DIFFSERV-F-EF-LOSS-AND-LIMITS](../../protocol/diffserv/features.md#diffserv-f-ef-loss-and-limits) | mandatory | untested | no core statement has a verdict: later |
| [DIFFSERV-F-EF-MARKING](../../protocol/diffserv/features.md#diffserv-f-ef-marking) | optional | untested | no core statement has a verdict: no check |

- **Every claimed feature with a check is supported**: the run found no failure. The two meters give each packet the color of the algorithm of RFC 2697 and RFC 2698, in Color-Blind and in Color-Aware mode, and the marker codes it as the drop precedence.
- **DIFFSERV-F-AF-DROP-PRECEDENCE is partial**: its one core statement of level 2, that an AF class accepts all three drop precedences, passed, and the four others are loss probabilities of level 4.
- **DIFFSERV-F-DOMAIN-BOUNDARY is partial**: a node may rewrite the DS field, which the check of the recommended codepoints covers, and the protection of a domain by its boundary nodes is a rule for the operator.
- **The 6 untested mandatory features have core rules only for a fault or a load over time**: the unknown codepoints, the Class Selector PHB requirements, the AF classes and their queue management, and the service rate and the limits of EF.

## Achieved level

**Level 2, reached, for the normal path.** Target: level 2, from [`standards.md`](../../protocol/diffserv/standards.md#target-level).

| Half of the criterion | State | Evidence |
| --- | --- | --- |
| Every normal-path mandatory mechanism of the base document appears as a feature | holds | the catalogs hold every normative statement of the in-scope set, 216 entries; the feature map has 23 features and places every entry |
| Every mandatory feature has a core check that ran and has a verdict | holds for the normal path | 11 of the 17 mandatory features have core checks that ran: 8 tests, 8 PASS, 0 FAIL (expected), 0 FAIL. The 6 others have core rules only for a fault or a load over time, which are not mechanisms of the normal path |

| Level | State | What it needs |
| --- | --- | --- |
| 1, Survey | **reached** | — |
| 2, Core | **reached**, for the normal path | no statement is owed |
| 3, Edge | not started | an unknown or improperly mapped codepoint (RFC 2474 §3, RFC 3260 §6), a fragment at an MF classifier, and a meter with parameters that the RFCs forbid |
| 4, Dynamics | not started | the service rate, the delay, the jitter and the loss of EF, the forwarding resources of the AF classes, the loss probability of each drop precedence, the active queue management, and the shaper and the dropper |
| 5, Complete | not started | RFC 3290 and RFC 4115, and the documents that `standards.md` places at level 5 |

## Pass log

| Pass | Date | Level | Scope | Result |
| --- | --- | --- | --- | --- |
| 1 | 2026-09-23 | **1, reached** | RFC 2474, RFC 2475, RFC 2597, RFC 3246, RFC 2697, RFC 2698, RFC 3260 downloaded; the standards map; the claims of the model | no run; one obsolete claim (RFC 2598, contradicted by the model's own RFC 3246 claim for the same PHB); one claimed document outside the in-scope set (RFC 3290) |
| 2 | 2026-10-29 | **2, reached, for the normal path** | the catalogs of the in-scope slices of RFC 2474, RFC 2475, RFC 2597, RFC 3246, RFC 2697, RFC 2698 and RFC 3260 (216 entries); 23 features; 8 checks; 8 tests; the conformance matrix | 8 PASS, no FAIL; no gap of the model at level 2; no statement owed |

## Out of scope

The parts of the seven documents that state no behavior of a node, and the sections outside the in-scope set, are listed at the end of each catalog: [RFC 2474](../../standard/rfc2474/catalog.md#what-the-catalog-leaves-out), [RFC 2475](../../standard/rfc2475/catalog.md#what-the-catalog-leaves-out), [RFC 2597](../../standard/rfc2597/catalog.md#what-the-catalog-leaves-out), [RFC 3246](../../standard/rfc3246/catalog.md#what-the-catalog-leaves-out), [RFC 2697](../../standard/rfc2697/catalog.md#what-the-catalog-leaves-out), [RFC 2698](../../standard/rfc2698/catalog.md#what-the-catalog-leaves-out), [RFC 3260](../../standard/rfc3260/catalog.md#what-the-catalog-leaves-out).
