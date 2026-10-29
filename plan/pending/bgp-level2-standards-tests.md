# BGP-4 level 2 — catalogs, feature map, checks and tests for RFC 4271 and its companions

**Status:** in progress. Started 2026-10-29 on `topic/standards-tests-bgp-level2`, from `master` at `3e51de989f`, the base of the earlier passes of wave 2. Worktree: `/home/levy/workspace/inet-standards-tests-bgp-level2`.

The fourth pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**, for BGP-4: RFC 4271, and the documents of the in-scope set beside it, RFC 4760, RFC 5492, RFC 6793 §3 and §4, and RFC 8212 §3. The level 1 pass of wave 0 wrote the standards map and part 1 of the conformance document; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing. Decision D4 of the wave decides each behavior by its code: where a class, a field or a function for a BGP behavior exists, the model claims the behavior, and a failure is a plain defect. Only a behavior with no code is an unimplemented feature.

Commit group: `bgp-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide.

## Steps

1. [x] **Plan** — this file.
2. [x] **Step 2, the standards map** — `protocol/bgp/standards.md`: target level 2, and the corrected in-scope set of RFC 4271 §5 (item 4 of the wave plan): NEXT_HOP, LOCAL_PREF and ATOMIC_AGGREGATE are in; MULTI_EXIT_DISC and AGGREGATOR go to level 5, with the aggregation of §9.2.2.2; the timers of §9.2.1 go to level 4.
3. [x] **Step 3, the catalogs** — `standard/rfc4271/catalog.md`, `standard/rfc4760/catalog.md`, `standard/rfc5492/catalog.md`, `standard/rfc6793/catalog.md` and `standard/rfc8212/catalog.md`; drafts by Sonnet agents, one line range each; every quote checked against its lines. 521 entries of RFC 4271 in 32 areas, 64 of RFC 4760, 36 of RFC 5492, 40 of RFC 6793 and 3 of RFC 8212.
4. [x] **Step 4, the feature map** — `protocol/bgp/features.md` (`BGP-F-*`). With step 3 in one commit. 27 features, 25 mandatory and 2 optional (the optional path attributes, and the optional session attributes of the Finite State Machine); each entry is in exactly one feature.
5. [x] **Step 5, the checks** — `protocol/bgp/checks.md` and its `checks/*.md`, with the closing list. 16 checks in 5 files; 278 statements are in a check, and the other 386 in the closing list, in 11 groups. One check uses an IPv6 mockup, for the multiprotocol extensions and the capabilities.
6. [x] **Step 6, the tests** — `tests/protocol/bgp/`, with a helper header that reads the BGP messages from the payload of the TCP segments. 16 tests for the 16 checks; first full run 7 PASS, 2 FAIL declared expected (unimplemented), 7 FAIL.
7. [ ] **Steps 7 to 9, and the ledger** — `model/bgp/`: `results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run.
8. [ ] **Notes** — `model/bgp/notes.md`.
9. [ ] Gates, then move this plan to `plan/done/`.

Working scripts: `audit/bgp-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the OSPF pass.** All passes of wave 2 start at `3e51de989f`, so the `src/` trees are the same, and `/var/tmp/claude-wave2/clone-build.sh` gives this worktree that build.
- **The quote checker accepts the straight double quotes of the source inside a quote.** RFC 4271 puts terms in double quotes ("timer", "version error"), and the checker of the earlier passes split a quote at every double quote, so two drafts cut their quotes short. A fragment now runs to the quote mark that its reference follows.
- **The exploration reads the BGP messages from the TCP payload** (`mkexplore.py`, never committed). The payload of a segment ends at the length that the IP header gives: the declared Ethernet FCS after it has no serializer, and a filter that throws is a non-match. The exploration showed, before any check: OPEN messages with no Optional Parameters, a BGP Identifier that is the address of the connection and so differs between the sessions of one router, the NEXT_HOP 0.0.0.0 for a network that a router originates, also toward an external peer, LOCAL_PREF only toward the internal peer, and the AS_PATH prepended only toward external peers.
- **A heading with an underscore has two anchors.** The link gate removes the underscore as an emphasis mark, and GitHub keeps it, so the checks of the AS_PATH, the NEXT_HOP and LOCAL_PREF have headings without the attribute names.
- **The checks of RFC 4271 take an explicit policy that accepts every route.** RFC 8212 makes an external session without a policy carry no route, so the common mockup gives each external session an explicit policy that accepts and advertises every route, and the check of RFC 8212 removes it.
- **Each test has a clock.** BGP is silent between the first UPDATE messages and the KEEPALIVE messages at 60 seconds, so H1 sends a datagram named Clock to R1 every second from 25 seconds on, and the last step judges on the first one after the end of the procedure.
- **The model sends an OPEN message only on the connection that it opened, in a collision.** The stimulus of the collision check therefore asks for an OPEN message on each connection, not from both sides on each, so that the rules of the collision get a verdict.
- **An external session starts at `startDelay` plus its session ID, and its second router adds `ExternalPeerStartDelayOffset`.** So R2 starts 0.5 seconds before R3, its first connection attempt meets no listener, and an offset of 0 for R3 gives the collision.
