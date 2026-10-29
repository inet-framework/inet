# DiffServ — model claims

> **Kind:** report · **Status:** snapshot 2026-10-29 · **Seal:** none · **Owns:** — · **Stands on:** [standards.md](../../protocol/diffserv/standards.md), [coverage.md](coverage.md)

Step 8 artifact of the standards test workflow. Part 1 records what the model intends: which standards it claims to implement, mapped onto the standards map. Part 2, the conformance matrix, compares the claim with the support of each feature that the level 2 run measured.

Run record of the level 2 pass:

- Date: 2026-10-29 15:08 +0100
- INET: branch `topic/standards-tests-diffserv-level2`, commit `89911e2d14`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9654c0052f`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned through the BGP and AODV passes; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/diffserv$'`

The claims of part 1 were read on 2026-09-23 at `e360ca980e`, src `16dc528e10`, in the level 1 pass. Two commits changed the DiffServ model after that read, `8869bb5384` and `8e112293d5`, both refactors. The level 2 pass checked each cited line again at the commit of its run: every cited line holds the same text, and the grep finds the same 10 lines that cite a document. The headline of part 1 stays: `Dscp.msg:36` cites the obsolete RFC 2598 for EF, and the check of the recommended codepoints found the codepoint of EF that RFC 3246 gives, 101110.

## Part 1 — the claims

Every place in the model that names a standard of the DiffServ family, found with `grep -rn -E 'RFC ?[0-9]{3,4}|draft-' src/inet/networklayer/diffserv --include=*.ned --include=*.cc --include=*.h --include=*.msg` (the generated `Dscp_m.h`/`Dscp_m.cc` excluded), plus the user's guide:

| Claim | Where | What it says |
| --- | --- | --- |
| RFC 2597, RFC 3246 | [`DiffservQueue.ned:19`](../../../../../src/inet/networklayer/diffserv/DiffservQueue.ned) | "This is an example queue that can be used in interfaces of DS core and edge nodes to support the AFxy (RFC 2597) and EF (RFC 3246) PHBs." |
| RFC 2597 | [`AFxyQueue.ned:16`](../../../../../src/inet/networklayer/diffserv/AFxyQueue.ned) | "one class of the Assured Forwarding PHB group (RFC 2597)." |
| RFC 2697 | [`SingleRateThreeColorMeter.ned:13`](../../../../../src/inet/networklayer/diffserv/SingleRateThreeColorMeter.ned), [`SingleRateThreeColorMeter.h:22`](../../../../../src/inet/networklayer/diffserv/SingleRateThreeColorMeter.h) | "Implements a Single Rate Three Color Meter (RFC 2697)." / "See RFC 2697." |
| RFC 2698 | [`TwoRateThreeColorMeter.ned:13`](../../../../../src/inet/networklayer/diffserv/TwoRateThreeColorMeter.ned), [`TwoRateThreeColorMeter.h:22`](../../../../../src/inet/networklayer/diffserv/TwoRateThreeColorMeter.h) | "Implements a Two Rate Three Color Meter (RFC 2698)." / "See RFC 2698." |
| RFC 2475, RFC 3290 | [`MultiFieldClassifier.ned:21`](../../../../../src/inet/networklayer/diffserv/MultiFieldClassifier.ned) | "See RFC 2475 2.3.1, RFC 3290 4.2.2", above the filter-list classifier. |
| RFC 2597 | [`Dscp.msg:19`](../../../../../src/inet/networklayer/diffserv/Dscp.msg) | "Assured Forwarding, RFC 2597", above the six `DSCP_AFxy` enum values. |
| RFC 2598 | [`Dscp.msg:36`](../../../../../src/inet/networklayer/diffserv/Dscp.msg) | "Expedited Forwarding, RFC 2598", above `DSCP_EF`. |
| RFC 2474 | [`Dscp.msg:39`](../../../../../src/inet/networklayer/diffserv/Dscp.msg) | "Class Selector Code Points, RFC 2474", above the seven `DSCP_CSn` enum values. |
| RFC 2474, RFC 2475, RFC 2597, RFC 2697, RFC 2698, RFC 3246, RFC 3290 | [`ch-diffserv.rst:64-79`](../../../../../doc/src/users-guide/ch-diffserv.rst) | The "Implemented Standards" section: "The implementation follows these RFCs:", then one bullet per document, each with its title, at lines 66, 69, 71, 73, 75, 77 and 79. |
| RFC 2475, RFC 3290 | [`ch-diffserv.rst:350`](../../../../../doc/src/users-guide/ch-diffserv.rst) | "More information about classifiers can be found in RFC 2475 and RFC 3290." |

Mapped onto the standards map, [`standards.md`](../../protocol/diffserv/standards.md#document-list):

| Document | In the in-scope set | Claimed | Note |
| --- | --- | --- | --- |
| RFC 2474 | yes, `base` | **yes**, in the user's guide list and in `Dscp.msg` | `ch-diffserv.rst:66`, `Dscp.msg:39`. Current, not superseded. |
| RFC 2475 | yes, `base` | **yes**, in the user's guide list, twice, and in `MultiFieldClassifier.ned` | `ch-diffserv.rst:69,350`, `MultiFieldClassifier.ned:21`. |
| RFC 2597 | yes, `base` | **yes**, in the user's guide list and in two modules | `ch-diffserv.rst:71`, `DiffservQueue.ned:19`, `AFxyQueue.ned:16`, `Dscp.msg:19`. |
| RFC 3246 | yes, `base` | **yes**, in the user's guide list and in `DiffservQueue.ned` | `ch-diffserv.rst:77`, `DiffservQueue.ned:19`. Current, not superseded — and see the inconsistency below. |
| RFC 2697 | yes, `base` | **yes**, in the user's guide list and in the meter module | `ch-diffserv.rst:73`, `SingleRateThreeColorMeter.ned:13`, `.h:22`. |
| RFC 2698 | yes, `base` | **yes**, in the user's guide list and in the meter module | `ch-diffserv.rst:75`, `TwoRateThreeColorMeter.ned:13`, `.h:22`. |
| RFC 3260 | yes, `updates` | **no** | Nothing names it, although the model's own EF citation (RFC 3246) already reflects the correction RFC 3260 records. |
| RFC 2598 | no, obsoleted | **yes**, in one place | [`Dscp.msg:36`](../../../../../src/inet/networklayer/diffserv/Dscp.msg): "Expedited Forwarding, RFC 2598". **An obsolete claim.** |
| RFC 3290 | no, level 5 | **yes**, in the user's guide list, twice, and in `MultiFieldClassifier.ned` | `ch-diffserv.rst:79,350`, `MultiFieldClassifier.ned:21`. A claimed document outside the in-scope set. |
| RFC 4115 | no, level 5 | no | Nothing names it; the model implements only RFC 2698's algorithm. |
| RFC 3168 | no, level 5 | no | Nothing names it; the DiffServ modules read and write the six-bit DSCP field only (see `standards.md`'s override table). |

**The finding of the survey.** The model's claim is broad and mostly accurate: the user's guide states outright, under a heading of its own, "The implementation follows these RFCs" and lists seven documents, and six of the seven name the current, governing text. The seventh citation, RFC 3290, points at a document this pass places at level 5 (a management and configuration model, not a per-hop-behavior rule), so it is a scope gap for a later pass, not a verdict. The headline finding is internal, not against the register: `Dscp.msg:36` cites RFC 2598 for the Expedited Forwarding code point, and RFC 2598 is obsolete — RFC 3246 obsoletes it, and the model's own `DiffservQueue.ned:19` and the user's guide's own list (`ch-diffserv.rst:77`) already cite RFC 3246 for the same PHB. The model contains two claims about the same per-hop behavior, one current and one obsolete, two files apart. RFC 2597 for the Assured Forwarding code points (`Dscp.msg:19`) and RFC 2474 for the Class Selector code points (`Dscp.msg:39`) are both current, so the inconsistency is confined to the one EF row.

For the level 2 pass, facts from the code (the guide permits this look to decide the claim question, and the pass must check each one):

1. **The EF citation conflict decides which text a check of `DSCP_EF` targets.** RFC 3246 §2 (`rfc3246.txt:151`) is the governing text by the register; a check of the EF code point or PHB targets RFC 3246, and the RFC 2598 citation at `Dscp.msg:36` is a documentation correction for a later pass, not a second, competing requirement.
2. **No `TODO` or `FIXME` exists inside the DiffServ `.cc` files themselves** (confirmed by a direct search of `src/inet/networklayer/diffserv/*.cc`); the `cRuntimeError` throws that do exist are input-validation guards on malformed configuration (an out-of-range DSCP, a missing filter field), not missing behavior. Every claimed mechanism — the two classifiers, the three meters, the marker, and the two PHB queues — has a complete implementation to check against.
3. **DiffServ has no dissector and no serializer**, and needs none: the DSCP value is a field of the IPv4 or IPv6 header, already reachable once a packet is dissected as `ipv4` or `ipv6`. A level 2 check observes the DSCP value before and after a classifier, a marker, or a meter, on the same node; it does not observe a link between two DiffServ peers, because the family defines none.

## Part 2 — the conformance matrix

The matrix of [the guide](../../../guide/derive-tests-from-a-standard.md#step-8--extract-the-model-claims-and-cross-check-conformancemd), feature by feature. A feature is claimed when the claims of part 1 cover its governing document, and no stated limit of the model leaves it out. The user's guide claims RFC 2474, RFC 2475, RFC 2597, RFC 2697, RFC 2698 and RFC 3246 under the heading "Implemented Standards", and the model states no limit. RFC 3260 is not claimed, so its one feature of its own, the incompatibility with the TOS octet, is out of claim; the clarifications of RFC 3260 in the features of RFC 2474 count with RFC 2474. The support comes from the ledger, [`coverage.md`](coverage.md#feature-support), of the run of 2026-10-29 15:08 +0100 at `89911e2d14`.

| Feature | Level | Claimed | Support | Verdict |
| --- | --- | --- | --- | --- |
| [DIFFSERV-F-DS-FIELD](../../protocol/diffserv/features.md#diffserv-f-ds-field) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-PHB-SELECTION](../../protocol/diffserv/features.md#diffserv-f-phb-selection) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-RECOMMENDED-CODEPOINTS](../../protocol/diffserv/features.md#diffserv-f-recommended-codepoints) | optional | yes | supported | `confirmed` |
| [DIFFSERV-F-CLASS-SELECTOR-PHB](../../protocol/diffserv/features.md#diffserv-f-class-selector-phb) | mandatory | yes | untested | `unverified` |
| [DIFFSERV-F-UNKNOWN-CODEPOINTS](../../protocol/diffserv/features.md#diffserv-f-unknown-codepoints) | mandatory | yes | untested | `unverified` |
| [DIFFSERV-F-DOMAIN-BOUNDARY](../../protocol/diffserv/features.md#diffserv-f-domain-boundary) | unstated | yes | partial | `partial` |
| [DIFFSERV-F-TOS-COMPATIBILITY](../../protocol/diffserv/features.md#diffserv-f-tos-compatibility) | unstated | no | untested | `out of claim` |
| [DIFFSERV-F-CLASSIFIER](../../protocol/diffserv/features.md#diffserv-f-classifier) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-TRAFFIC-PROFILE](../../protocol/diffserv/features.md#diffserv-f-traffic-profile) | optional | yes | supported | `confirmed` |
| [DIFFSERV-F-TRAFFIC-CONDITIONER](../../protocol/diffserv/features.md#diffserv-f-traffic-conditioner) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-MARKER](../../protocol/diffserv/features.md#diffserv-f-marker) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-SHAPER-AND-DROPPER](../../protocol/diffserv/features.md#diffserv-f-shaper-and-dropper) | optional | yes | untested | `unverified` |
| [DIFFSERV-F-SRTCM](../../protocol/diffserv/features.md#diffserv-f-srtcm) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-SRTCM-COLOR-AWARE](../../protocol/diffserv/features.md#diffserv-f-srtcm-color-aware) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-TRTCM](../../protocol/diffserv/features.md#diffserv-f-trtcm) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-TRTCM-COLOR-AWARE](../../protocol/diffserv/features.md#diffserv-f-trtcm-color-aware) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-AF-CLASSES](../../protocol/diffserv/features.md#diffserv-f-af-classes) | mandatory | yes | untested | `unverified` |
| [DIFFSERV-F-AF-DROP-PRECEDENCE](../../protocol/diffserv/features.md#diffserv-f-af-drop-precedence) | mandatory | yes | partial | `partial` |
| [DIFFSERV-F-AF-QUEUE-MANAGEMENT](../../protocol/diffserv/features.md#diffserv-f-af-queue-management) | mandatory | yes | untested | `unverified` |
| [DIFFSERV-F-MICROFLOW-ORDER](../../protocol/diffserv/features.md#diffserv-f-microflow-order) | mandatory | yes | supported | `confirmed` |
| [DIFFSERV-F-EF-SERVICE-RATE](../../protocol/diffserv/features.md#diffserv-f-ef-service-rate) | mandatory | yes | untested | `unverified` |
| [DIFFSERV-F-EF-LOSS-AND-LIMITS](../../protocol/diffserv/features.md#diffserv-f-ef-loss-and-limits) | mandatory | yes | untested | `unverified` |
| [DIFFSERV-F-EF-MARKING](../../protocol/diffserv/features.md#diffserv-f-ef-marking) | optional | yes | untested | `unverified` |

23 features: 12 `confirmed`, 8 `unverified`, 2 `partial`, 1 `out of claim`.

- **No row is `defect`**: no claimed mandatory feature failed a statement.
- **The `partial` rows failed nothing**: none of them failed a core statement. Their other core statements need level 4, or are rules for the operator.
- **The `unverified` rows are features whose core rules all need a fault or a load over time**: they wait for the levels 3 and 4.
- **The `out of claim` row is DIFFSERV-F-TOS-COMPATIBILITY**, the feature of RFC 3260 §7, which the model does not claim and which states no behavior that a node can fail.
