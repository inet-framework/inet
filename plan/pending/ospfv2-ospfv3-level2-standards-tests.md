# OSPFv2 and OSPFv3 level 2 — catalogs, feature maps, checks and tests for RFC 2328 and RFC 5340

**Status:** in progress. Started 2026-10-29 on `topic/standards-tests-ospfv2-ospfv3-level2`, from `master` at `3e51de989f`, the base of the IPv6 tunnel and SCTP passes. Worktree: `/home/levy/workspace/inet-standards-tests-ospfv2-ospfv3-level2`.

The third pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**, for two protocols in one pass, as the IGMP and MLD pass did: OSPFv2 over RFC 2328, and OSPFv3 over RFC 5340 with the clauses of RFC 2328 that it points at. The level 1 pass of wave 0 wrote the two standards maps and part 1 of the two conformance documents; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing.

Commit group: `ospfv2-ospfv3-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide, for each of the two protocols.

## Steps

1. [ ] **Plan** — this file.
2. [ ] **Step 2, the standards maps** — `protocol/ospfv2/standards.md` and `protocol/ospfv3/standards.md`: target level 2, and the levels inside the in-scope sections.
3. [ ] **Step 3, the catalogs** — `standard/rfc2328/catalog.md` and `standard/rfc5340/catalog.md`; every quote checked against its lines.
4. [ ] **Step 4, the feature maps** — `protocol/ospfv2/features.md` (`OSPFV2-F-*`) and `protocol/ospfv3/features.md` (`OSPFV3-F-*`). With step 3 in one commit.
5. [ ] **Step 5, the checks** — `protocol/ospfv2/checks.md`, `protocol/ospfv3/checks.md` and their `checks/*.md`, with the closing lists.
6. [ ] **Step 6, the tests** — `tests/protocol/ospfv2/Rfc2328*.test` and `tests/protocol/ospfv3/Rfc5340*.test`, with their helper headers.
7. [ ] **Steps 7 to 9, and the ledgers** — `model/ospfv2/` and `model/ospfv3/`: `results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run.
8. [ ] **Notes** — `model/ospfv2/notes.md` and `model/ospfv3/notes.md`.
9. [ ] Gates, then move this plan to `plan/done/`.

Working scripts: `audit/ospf-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the SCTP pass.** All three branches start at `3e51de989f`, so the `src/` trees are the same, and `/var/tmp/claude-wave2/clone-build.sh` gives this worktree that build.
- **RFC 2328 writes its keywords in lower case.** It predates the capital keywords of RFC 2119, as RFC 2453 does; the catalog records the word as written, as the RIP catalog does. RFC 5340 uses the capital keywords of RFC 2119.
- **The catalogs come from 11 drafts with one brief**: 8 line ranges of RFC 2328 and 3 of RFC 5340.
