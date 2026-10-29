# DiffServ level 2 — catalogs, feature map, checks and tests for RFC 2474 and its family

**Status:** in progress. Started 2026-10-29 on `topic/standards-tests-diffserv-level2`, from `master` at `3e51de989f`, the base of the earlier passes of wave 2. Worktree: `/home/levy/workspace/inet-standards-tests-diffserv-level2`.

The sixth pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**, for DiffServ: slices of RFC 2474, RFC 2475, RFC 2597, RFC 3246, RFC 2697, RFC 2698 and RFC 3260. The level 1 pass of wave 0 wrote the standards map and part 1 of the conformance document; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing. DiffServ has no message of its own, so the tests observe the DSCP and the fate of packets before and after a classifier, a meter, a marker and a queue. Two commits of the wave base changed the DiffServ model (`8869bb5384`, `8e112293d5`), so step 8 examines the citations of part 1 again.

Commit group: `diffserv-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide.

## Steps

1. [x] **Plan** — this file.
2. [x] **Step 2, the standards map** — `protocol/diffserv/standards.md`: target level 2, the toolset rule inside the in-scope sections, and the corrected row of RFC 3260: §4 and §7, with §6 at level 3.
3. [x] **Step 3, the catalogs** — one catalog for each of the seven documents; drafts by Sonnet agents, one line range each; every quote checked against its lines. 216 entries: 26 of RFC 2474, 34 of RFC 2475, 43 of RFC 2597, 58 of RFC 3246, 22 of RFC 2697, 20 of RFC 2698 and 13 of RFC 3260.
4. [x] **Step 4, the feature map** — `protocol/diffserv/features.md` (`DIFFSERV-F-*`). With step 3 in one commit. 23 features: 17 mandatory, 4 optional and 2 unstated; each entry is in exactly one feature. Three documents write no keyword, so the "only path" reason decides the level of the classifier, the marker and the two meters.
5. [ ] **Step 5, the checks** — `protocol/diffserv/checks.md` and its `checks/*.md`, with the closing list.
6. [ ] **Step 6, the tests** — `tests/protocol/diffserv/`.
7. [ ] **Steps 7 to 9, and the ledger** — `model/diffserv/`: `results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run.
8. [ ] **Notes** — `model/diffserv/notes.md`.
9. [ ] Gates, then move this plan to `plan/done/`.

Working scripts: `audit/diffserv-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the AODV pass.** All passes of wave 2 start at `3e51de989f`, so the `src/` trees are the same, and `/var/tmp/claude-wave2/clone-build.sh` gives this worktree that build.
