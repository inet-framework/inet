# AODV — model claims

> **Kind:** report · **Status:** snapshot 2026-10-29 · **Seal:** none · **Owns:** — · **Stands on:** [standards.md](../../protocol/aodv/standards.md), [coverage.md](coverage.md)

Step 8 artifact of the standards test workflow. Part 1 records what the model intends: which standards it claims to implement, mapped onto the standards map. Part 2, the conformance matrix, compares the claim with the support of each feature that the level 2 run measured.

Run record of the level 2 pass:

- Date: 2026-10-29 14:46 +0100
- INET: branch `topic/standards-tests-aodv-level2`, commit `4aecd631a1`, tree clean
- Trees: src `23691e83dc`, tests/protocol `9b359ab57b`
- OMNeT++: 6.4.0, commit `cf58891643` (`omnetpp-6.x`)
- Build: debug, the build of the IPv6 tunnel pass, cloned through the BGP pass; the src trees are the same
- Compiler: Ubuntu clang version 23.0.0 (++20260325083105+68994554ea12-1~exp1~20260325203127.404)
- Platform: Ubuntu 26.04.1 LTS, Linux 7.0.0-38-generic x86_64
- Command: `opp_run_protocol_tests -p inet -m debug -w '^tests/protocol/aodv$'`

The claims of part 1 were read on 2026-09-23 at `e360ca980e`, src `16dc528e10`, in the level 1 pass. The level 2 pass checked each cited line again at the commit of its run: every cited line holds the same text, and the grep finds the same 10 lines of the model that cite RFC 3561 or RFC 5148. The facts 1 to 3 below are about local repair, the actions after reboot and several interfaces, which the standards map puts at level 5, so this pass does not test them.

## Part 1 — the claims

Every place in the model that names a standard of the AODV family:

| Claim | Where | What it says |
| --- | --- | --- |
| RFC 3561 | [`Aodv.ned:26-27`](../../../../../src/inet/routing/aodv/Aodv.ned) | "This implementation is based on RFC 3561. For more information, you may refer to the following link: ...". This is the documentation comment of the module, which the module reference publishes. |
| RFC 3561 §6.6.3 | [`Aodv.ned:37`](../../../../../src/inet/routing/aodv/Aodv.ned) | The `askGratuitousRREP` parameter: "See RFC 3561: 6.6.3". |
| RFC 3561 §6.9 | [`Aodv.ned:38`](../../../../../src/inet/routing/aodv/Aodv.ned) | The `useHelloMessages` parameter: "See RFC 3561: 6.9". |
| RFC 3561 §6.12 | [`Aodv.ned:39`](../../../../../src/inet/routing/aodv/Aodv.ned) | The `useLocalRepair` parameter: "See RFC 3561: 6.12 *not implemented yet*". |
| RFC 3561 §5.1 | [`Aodv.ned:40`](../../../../../src/inet/routing/aodv/Aodv.ned) | The `destinationOnlyFlag` parameter: "See RFC 3561: 5.1". |
| RFC 5148 | [`Aodv.ned:45`](../../../../../src/inet/routing/aodv/Aodv.ned) | The `maxPeriodicJitter` parameter carries the bound of RFC 5148 §5.4 verbatim, unlabeled: "It MUST NOT be negative; it MUST NOT be greater than MESSAGE_INTERVAL/2; it SHOULD NOT be greater than MESSAGE_INTERVAL/4." |
| RFC 5148 | [`Aodv.ned:48-54`](../../../../../src/inet/routing/aodv/Aodv.ned) | The `maxJitter` and `jitter` parameters, above a comment labeled "RFC 5148:" that quotes the MAXJITTER advice of §5.4. |
| RFC 3561 §6.1 | [`Aodv.h:112`](../../../../../src/inet/routing/aodv/Aodv.h) | The `sequenceNum` field: "it helps to prevent loops in the routes (RFC 3561 6.1 p11.)". |
| RFC 3561, AODV Terminology | [`Aodv.cc:1247`](../../../../../src/inet/routing/aodv/Aodv.cc) | "it means invalid, see 3. AODV Terminology p.3. in RFC 3561". |
| RFC 5148 | [`Aodv.cc:1292`, `Aodv.cc:1369`](../../../../../src/inet/routing/aodv/Aodv.cc) | Two comments labeled "RFC 5148:" above the jitter computation for a forwarded and a generated message. |
| RFC 3561 | [`ch-adhoc-routing.rst:58`](../../../../../doc/src/users-guide/ch-adhoc-routing.rst) | "The :ned:`Aodv` module type implements AODV, based on RFC 3561." The user's guide repeats the claim of the NED documentation. |

Every citation names RFC 3561 or RFC 5148. No comment, parameter, `.msg` field or line of the user's guide names any other document.

Mapped onto the standards map, [`standards.md`](../../protocol/aodv/standards.md#document-list):

| Document | In the in-scope set | Claimed | Note |
| --- | --- | --- | --- |
| RFC 3561 | yes, `base` | **yes**, in the published documentation and at the level of clauses | The module documentation, the user's guide, and per-parameter comments that name §5.1, §6.1, §6.6.3, §6.9 and §6.12. |
| RFC 5148 | yes, `companion` | **yes**, in four source comments | No documentation comment of the `Aodv` module names RFC 5148; the citations sit next to the `maxJitter`/`jitter`/`periodicJitter` parameters and the forwarding code, where a reader of the module reference does not see them. |

**The finding of the survey.** Both documents of the in-scope set are current: neither RFC 3561 nor RFC 5148 has an `obsoleted_by` or `updated_by` entry in the register ([`standards.md`](../../protocol/aodv/standards.md#document-list)), so AODV carries none of the obsolete-citation headline that RIP, ARP and RTP each show in this wave. The two documents the model names are the two documents that govern today.

The headline of this survey is a different kind of gap: a citation that reads as a refusal but that the workflow's own rule for a claim does not let a later pass treat as one.

`Aodv.ned:39` documents `useLocalRepair` as "*not implemented yet*", and the code at `Aodv.cc:1100` carries only `// TODO Implement: local repair` at the point the mechanism would run — no branch, no partial state machine, nothing beyond the switch and the comment. Read in isolation, this looks like the third row of [the claim principle](../../../guide/derive-tests-from-a-standard.md#principle-a-claimed-feature-gets-a-test): a stated limitation, so a check that fails would declare the failure expected. The guide's own rule says otherwise. The comment gives no reason the mechanism cannot be built and no argument that it is not needed — it is the "TODO implement X" row of the guide's table, a plain promise, and the guide names exactly this shape as the giveaway that settles it: **"if the parameter... the behavior needs is already there and carries a placeholder value, the mechanism is claimed whatever the comment says."** `useLocalRepair` is that parameter. Local repair is therefore a **claim**: a level 2 or 3 check of it that fails is a defect, not a statement the model declined in words. RFC 3561 itself marks the mechanism `MAY` (`rfc3561.txt:1410`), so the standard would not have penalized a true refusal; the model chose to expose the switch anyway, and that choice is what makes it a claim.

For the level 2 pass, four facts from the code (the guide permits this look to decide the claim question, and the pass must check each one):

1. **Local repair is a claim, not a declared refusal.** See the finding above. A check of RFC 3561 §6.12 that fails is a **defect**.
2. **Actions after reboot (§6.13) is the same shape.** `Aodv.cc:1581` carries a bare `// TODO Implement: Actions After Reboot`, followed by a paraphrase of the MUST/SHOULD text of §6.13. No reason is given. A related check that fails is a defect, not a declared expected failure.
3. **The model assumes one interface throughout.** `Aodv.cc:808` and `Aodv.cc:1060` each carry a bare `// TODO Implement: support for multiple interfaces` / `// TODO IMPLEMENT: multiple interfaces`, and `Aodv.cc:1321` adds `// FIXME Drop the queued datagrams.` at a related point. RFC 3561 §6.14 states the multi-interface behavior as description, not as a `MAY`; the model's own TODOs are bare, so this is a claim by the same rule, and a check that needs a second interface meets an unfinished mechanism, not an unclaimed one.
4. **The claimed status of both documents is below Internet Standard.** RFC 3561 is Experimental and RFC 5148 is Informational ([`standards.md`](../../protocol/aodv/standards.md#document-list)). A later pass states a `MUST` of RFC 3561 as an AODV-interoperability requirement, not as an IETF-wide one.

## Part 2 — the conformance matrix

The matrix of [the guide](../../../guide/derive-tests-from-a-standard.md#step-8--extract-the-model-claims-and-cross-check-conformancemd), feature by feature. A feature is claimed when the claims of part 1 cover its governing document, and no stated limit of the model leaves it out. The model claims RFC 3561 in its module documentation and in the user's guide, and RFC 5148 in its parameter comments and source comments. The one stated limit, "*not implemented yet*" for local repair (`Aodv.ned:39`), is about §6.12, outside the in-scope set, and part 1 counts it as a claim all the same. So every feature is in the claim. The support comes from the ledger, [`coverage.md`](coverage.md#feature-support), of the run of 2026-10-29 14:46 +0100 at `4aecd631a1`.

| Feature | Level | Claimed | Support | Verdict |
| --- | --- | --- | --- | --- |
| [AODV-F-TRANSPORT](../../protocol/aodv/features.md#aodv-f-transport) | mandatory | yes | supported | `confirmed` |
| [AODV-F-RREQ-MESSAGE](../../protocol/aodv/features.md#aodv-f-rreq-message) | mandatory | yes | supported | `confirmed` |
| [AODV-F-RREP-MESSAGE](../../protocol/aodv/features.md#aodv-f-rrep-message) | mandatory | yes | supported | `confirmed` |
| [AODV-F-RERR-MESSAGE](../../protocol/aodv/features.md#aodv-f-rerr-message) | mandatory | yes | partial | `partial` |
| [AODV-F-RREP-ACK](../../protocol/aodv/features.md#aodv-f-rrep-ack) | mandatory | yes | not supported | `defect` |
| [AODV-F-SUBNET-ROUTES](../../protocol/aodv/features.md#aodv-f-subnet-routes) | mandatory | yes | untested | `unverified` |
| [AODV-F-SEQUENCE-NUMBERS](../../protocol/aodv/features.md#aodv-f-sequence-numbers) | mandatory | yes | partial | `partial` |
| [AODV-F-ROUTE-TABLE](../../protocol/aodv/features.md#aodv-f-route-table) | mandatory | yes | partial | `partial` |
| [AODV-F-ROUTE-LIFETIME](../../protocol/aodv/features.md#aodv-f-route-lifetime) | mandatory | yes | untested | `unverified` |
| [AODV-F-ROUTE-REQUEST-GENERATION](../../protocol/aodv/features.md#aodv-f-route-request-generation) | mandatory | yes | partial | `partial` |
| [AODV-F-ROUTE-DISCOVERY-RETRIES](../../protocol/aodv/features.md#aodv-f-route-discovery-retries) | mandatory | yes | partial | `partial` |
| [AODV-F-DATA-BUFFERING](../../protocol/aodv/features.md#aodv-f-data-buffering) | optional | yes | supported | `confirmed` |
| [AODV-F-EXPANDING-RING-SEARCH](../../protocol/aodv/features.md#aodv-f-expanding-ring-search) | optional | yes | supported | `confirmed` |
| [AODV-F-RATE-LIMITS](../../protocol/aodv/features.md#aodv-f-rate-limits) | optional | yes | untested | `unverified` |
| [AODV-F-REQUEST-PROCESSING](../../protocol/aodv/features.md#aodv-f-request-processing) | mandatory | yes | partial | `partial` |
| [AODV-F-REPLY-BY-DESTINATION](../../protocol/aodv/features.md#aodv-f-reply-by-destination) | mandatory | yes | supported | `confirmed` |
| [AODV-F-REPLY-BY-INTERMEDIATE](../../protocol/aodv/features.md#aodv-f-reply-by-intermediate) | unstated | yes | supported | `confirmed` |
| [AODV-F-GRATUITOUS-RREP](../../protocol/aodv/features.md#aodv-f-gratuitous-rrep) | mandatory | yes | supported | `confirmed` |
| [AODV-F-REPLY-PROCESSING](../../protocol/aodv/features.md#aodv-f-reply-processing) | mandatory | yes | partial | `partial` |
| [AODV-F-ROUTE-ERROR](../../protocol/aodv/features.md#aodv-f-route-error) | mandatory | yes | partial | `partial` |
| [AODV-F-JITTER-PERIODIC](../../protocol/aodv/features.md#aodv-f-jitter-periodic) | optional | yes | untested | `unverified` |
| [AODV-F-JITTER-TRIGGERED](../../protocol/aodv/features.md#aodv-f-jitter-triggered) | optional | yes | untested | `unverified` |
| [AODV-F-JITTER-FORWARDING](../../protocol/aodv/features.md#aodv-f-jitter-forwarding) | optional | yes | untested | `unverified` |
| [AODV-F-MAXJITTER](../../protocol/aodv/features.md#aodv-f-maxjitter) | mandatory | yes | untested | `unverified` |

24 features: 8 `confirmed`, 8 `partial`, 7 `unverified`, 1 `defect`.

- **The `defect` row is AODV-F-RREP-ACK**, a mandatory feature that the model claims and does not support: the originator does not acknowledge a RREP with the A flag ([gap 2](results.md#gap-2-defect--the-originator-of-a-rreq-does-not-acknowledge-a-rrep-with-the-a-flag) of [`results.md`](results.md#the-model-gaps)). The word `defect` of this matrix means a claimed mandatory feature without support, whatever the class of its failures.
- **The `partial` rows**: 4 of them failed a core statement: AODV-F-RERR-MESSAGE, AODV-F-ROUTE-TABLE, AODV-F-REQUEST-PROCESSING, AODV-F-ROUTE-ERROR. The others failed nothing: some of their core statements need level 3 or 4, or are owed.
- **The `unverified` rows are features whose core rules all need a timer, the jitter of RFC 5148, or a mechanism of level 5**: they wait for the levels 4 and 5.
- **Two `confirmed` rows hold a gap in a supporting statement**: the expanding ring search ([gap 3](results.md#gap-3-defect--the-first-rreq-after-a-route-loss-has-the-ttl-of-a-new-search)) and the gratuitous RREP ([gap 5](results.md#gap-5-defect--the-lifetime-of-a-gratuitous-rrep-is-the-absolute-expiry-time-of-the-route)).
