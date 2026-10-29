# DiffServ — run results and model analysis

> **Kind:** what · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [checks.md](../../protocol/diffserv/checks.md), [features.md](../../protocol/diffserv/features.md), [coverage.md](coverage.md)

Step 7 artifact of the standards test workflow for the DiffServ level 2 pass. This is the first document of the pass that may name the simulation model and reference code, and it does both: the verdicts of the run, the class of every failure, and where the model implements, or fails to implement, each checked behavior.

## Run record

- Date: 2026-10-29 15:08 +0100
- INET: branch `topic/standards-tests-diffserv-level2`, commit `89911e2d14`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9654c0052f`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned through the BGP and AODV passes; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/diffserv$'`

8 tests: 8 PASS, 0 FAIL, none declared expected.

## Verdicts

One row per test, one test per check. The check sections are in [`checks/`](../../protocol/diffserv/checks); the statements are those of the `Checks:` line of each section. Each test reads the DS field from the octets of the IPv4 header of each datagram. Inside a test, a rule for every packet is collected first and judged at the end, so the report of a failure names every observation that failed. Where an observation would judge the statements of several fields or colors, it is divided, so that one wrong value does not hide the verdict of another.

| Test | Check | Verdict | Class |
| --- | --- | --- | --- |
| `Rfc2597RecommendedCodepoints` | [The recommended codepoints](../../protocol/diffserv/checks/codepoints.md#the-recommended-codepoints) | PASS | — |
| `Rfc2474PhbSelection` | [The selection of the PHB by the DSCP](../../protocol/diffserv/checks/codepoints.md#the-selection-of-the-phb-by-the-dscp) | PASS | — |
| `Rfc2475MfClassifier` | [The MF classifier](../../protocol/diffserv/checks/conditioning.md#the-mf-classifier) | PASS | — |
| `Rfc2697SrTcmColorBlind` | [The srTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-blind-mode) | PASS | — |
| `Rfc2697SrTcmColorAware` | [The srTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-srtcm-in-color-aware-mode) | PASS | — |
| `Rfc2698TrTcmColorBlind` | [The trTCM in Color-Blind mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-blind-mode) | PASS | — |
| `Rfc2698TrTcmColorAware` | [The trTCM in Color-Aware mode](../../protocol/diffserv/checks/meters.md#the-trtcm-in-color-aware-mode) | PASS | — |
| `Rfc2597AfMicroflowOrder` | [The order of an AF microflow](../../protocol/diffserv/checks/phb.md#the-order-of-an-af-microflow) | PASS | — |

## The class of every failure

The run has no failure, so no test declares a result and no failure needs a class. Each check of this pass observes a mechanism that the model claims and implements in full: part 1 of [`conformance.md`](conformance.md#part-1--the-claims) found no `TODO` in the DiffServ code, and the run agrees.

A test that passes proves something only if it can fail. Before the run of record, three changes of the expected algorithms made the tests of the meters fail at the expected observations: a smaller CBS of the srTCM, a smaller PBS of the trTCM, and the second meter of a Color-Aware check computed in Color-Blind mode.

No failure of this run is a test error or a misread of the specification. The first runs found two problems of the tests, and the pass corrected them before this run:

- The serializer of the IPv4 header throws without a computed checksum, and a filter that throws is a non-match, so the first runs recorded no packet. The mockup sets the checksum mode of IPv4 to computed.
- A helper of the test header had the name `at`, which hides the step `at(t)` of the tester. The helper is `atPlace`.

## The model gaps

The run found no gap of the model at level 2.

## What the model does well

Every check of these behaviors passed:

- **The codepoints**: the markers write the recommended codepoints of AF11 to AF43, EF and the Class Selectors into the six high bits of the DS field ([`Dscp.msg:17-46`](../../../../../src/inet/networklayer/diffserv/Dscp.msg)), and keep the CU bits.
- **The selection of the PHB**: the BA classifier matches the whole DSCP and ignores the CU bits ([`BehaviorAggregateClassifier.cc:59`](../../../../../src/inet/networklayer/diffserv/BehaviorAggregateClassifier.cc)), and the MF classifier matches combinations of the destination address, the protocol and the port.
- **The srTCM and the trTCM**: in Color-Blind and in Color-Aware mode, each packet gets the color of the algorithm of RFC 2697 and RFC 2698, also where a comparison falls on the boundary of a token bucket ([`SingleRateThreeColorMeter.cc:77-111`](../../../../../src/inet/networklayer/diffserv/SingleRateThreeColorMeter.cc), [`TwoRateThreeColorMeter.cc:78-114`](../../../../../src/inet/networklayer/diffserv/TwoRateThreeColorMeter.cc)).
- **The order of an AF microflow**: the AF class keeps one queue for its three drop precedences, so a microflow with all three arrives in the order of its sends ([`AFxyQueue.ned:83-93`](../../../../../src/inet/networklayer/diffserv/AFxyQueue.ned)).

## Other findings

These findings are outside the checks of this pass. `notes.md` keeps them as follow-ups.

- **The meters count tokens in bits and truncate each update to whole bits.** RFC 2697 and RFC 2698 count octets and update the buckets CIR times per second. With the rates and the intervals of the checks, every update gives a whole number of bits, so the colors agree; a rate whose update over an interval is not a whole number of bits loses less than one bit for each packet. A check of it needs a long stream and a tolerance, which is level 4.
- **The Color-Aware mode reads a color that a meter of the same node wrote.** The color of a packet is a parameter of the packet inside the node ([`DiffservUtil.cc:191-203`](../../../../../src/inet/networklayer/diffserv/DiffservUtil.cc)), not its DSCP, so a meter in Color-Aware mode treats a packet that another node precolored as green. RFC 2697 and RFC 2698 leave the coding of the precolor open, so no check fails on it.
- **The EF codepoint cites RFC 2598.** Part 1 records it; the codepoint itself is the one of RFC 3246.

## Sharpening candidates for the next pass

- At level 3, a packet with an unknown codepoint at a node with a configured mapping, a fragment at an MF classifier, and the parameters of a meter that the RFCs forbid.
- At level 4, the rate and the delay of EF against its equations, the forwarding resources of the AF classes, and the loss of each drop precedence under congestion.
