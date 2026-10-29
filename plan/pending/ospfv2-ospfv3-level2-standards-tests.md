# OSPFv2 and OSPFv3 level 2 — catalogs, feature maps, checks and tests for RFC 2328 and RFC 5340

**Status:** in progress. Started 2026-10-29 on `topic/standards-tests-ospfv2-ospfv3-level2`, from `master` at `3e51de989f`, the base of the IPv6 tunnel and SCTP passes. Worktree: `/home/levy/workspace/inet-standards-tests-ospfv2-ospfv3-level2`.

The third pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**, for two protocols in one pass, as the IGMP and MLD pass did: OSPFv2 over RFC 2328, and OSPFv3 over RFC 5340 with the clauses of RFC 2328 that it points at. The level 1 pass of wave 0 wrote the two standards maps and part 1 of the two conformance documents; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing.

Commit group: `ospfv2-ospfv3-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide, for each of the two protocols.

## Steps

1. [x] **Plan** — this file.
2. [x] **Step 2, the standards maps** — `protocol/ospfv2/standards.md` and `protocol/ospfv3/standards.md`: target level 2, and the levels inside the in-scope sections. The OSPFv2 map adds §12.4, Appendix A.1 and Appendix A.2 to the in-scope set.
3. [x] **Step 3, the catalogs** — `standard/rfc2328/catalog.md` and `standard/rfc5340/catalog.md`; every quote checked against its lines. 954 entries of RFC 2328 in 39 areas, 501 entries of RFC 5340 in 27 areas.
4. [x] **Step 4, the feature maps** — `protocol/ospfv2/features.md` (`OSPFV2-F-*`) and `protocol/ospfv3/features.md` (`OSPFV3-F-*`). With step 3 in one commit. 29 OSPFv2 features and 21 OSPFv3 features, all mandatory; each entry is in exactly one feature. Where RFC 5340 keeps a procedure of RFC 2328, an OSPFv3 feature names RFC 2328 entries as core statements.
5. [x] **Step 5, the checks** — `protocol/ospfv2/checks.md`, `protocol/ospfv3/checks.md` and their `checks/*.md`, with the closing lists. OSPFv2: 20 checks in 5 files; 554 statements are in a check, and the other 400 in the closing list, in 11 groups. OSPFv3: 15 checks in 5 files; 375 statements are in a check, and the other 126 in 9 groups. An OSPFv3 check names the RFC 2328 entries of a procedure that RFC 5340 keeps as covered statements.
6. [ ] **Step 6, the tests** — `tests/protocol/ospfv2/Rfc2328*.test` and `tests/protocol/ospfv3/Rfc5340*.test`, with their helper headers.
7. [ ] **Steps 7 to 9, and the ledgers** — `model/ospfv2/` and `model/ospfv3/`: `results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run.
8. [ ] **Notes** — `model/ospfv2/notes.md` and `model/ospfv3/notes.md`.
9. [ ] Gates, then move this plan to `plan/done/`.

Working scripts: `audit/ospf-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the SCTP pass.** All three branches start at `3e51de989f`, so the `src/` trees are the same, and `/var/tmp/claude-wave2/clone-build.sh` gives this worktree that build.
- **RFC 2328 writes its keywords in lower case.** It predates the capital keywords of RFC 2119, as RFC 2453 does; the catalog records the word as written, as the RIP catalog does. RFC 5340 uses the capital keywords of RFC 2119.
- **The catalogs come from 11 drafts with one brief**: 8 line ranges of RFC 2328 and 3 of RFC 5340.
- **The exploration** (`mkexplore.py`, never committed) showed, before any check: Hello packets every 10 s with the E-bit and the TTL 1; the adjacencies, the database exchange and the flooding complete in a few milliseconds; a Designated Router after the Wait timer of 40 s; and IP TOS 0 on every OSPF packet. It also showed candidates for findings, to confirm with the checks: every LS checksum fails the Fletcher test, because the model computes the LS checksum of OSPFv2 with the Internet checksum (`Ospfv2Checksum.cc:59-68`), while the OSPFv3 code uses the Fletcher checksum; the routers on the LAN form adjacencies with all neighbors while the interface is still in state Waiting; from 40 s to 50 s two routers name the same router as Designated Router and as Backup Designated Router; a router originates several instances of its Router-LSA within one millisecond; and two routers send an empty Link State Update packet every 5 s.
- **The mockups.** OSPFv2: five routers and two hosts — a broadcast network L1 with R1, R2, R3, R5 and H1, a point-to-point network L2 from R3 to R4, and a stub network L3 from R4 to H2. The Router Priorities give R2 as Designated Router and R3 as Backup Designated Router; R5, with the priority 0, and R1 are the two routers that are neither, so a check sees that they do not become adjacent. OSPFv3: the same routers and links with IPv6 and no host. A late start of R4 or R5 at 60 seconds gives the checks of the database exchange and of the flooding a complete database of L1 and a new LSA after the election.
- **Two routers may name one router as both Designated Router and Backup Designated Router after the first election.** The exploration showed it from 40 s to 50 s; RFC 2328 §9.4 allows it for a router other than the calculating one, so the check of the election starts its observations after 55 seconds (65 seconds for OSPFv3).
