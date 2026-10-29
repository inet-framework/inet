# AODV level 2 — catalogs, feature map, checks and tests for RFC 3561 and RFC 5148

**Status:** done. Started and finished 2026-10-29 on `topic/standards-tests-aodv-level2`, from `master` at `3e51de989f`, the base of the earlier passes of wave 2. Worktree: `/home/levy/workspace/inet-standards-tests-aodv-level2`.

The fifth pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**, for AODV: RFC 3561 §5, §6.1 to §6.7 and §6.11, and RFC 5148 §5. The level 1 pass of wave 0 wrote the standards map and part 1 of the conformance document; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing. Part 1 of the conformance document decides the claim of local repair, of the actions after reboot and of several interfaces: each has a bare `// TODO`, so each is a claim, and a failure is a defect.

Commit group: `aodv-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide.

## Steps

1. [x] **Plan** — this file.
2. [x] **Step 2, the standards map** — `protocol/aodv/standards.md`: target level 2, and the corrected in-scope set: §6.2, the route table entries and the precursor lists, is in, because §6.5 to §6.7 update a route table entry by its rules.
3. [x] **Step 3, the catalogs** — `standard/rfc3561/catalog.md` and `standard/rfc5148/catalog.md`; drafts by Sonnet agents, one line range each; every quote checked against its lines. 198 entries of RFC 3561 in 14 areas, and 48 of RFC 5148 in 5 areas.
4. [x] **Step 4, the feature map** — `protocol/aodv/features.md` (`AODV-F-*`). With step 3 in one commit. 24 features: 17 mandatory, 6 optional and 1 unstated (the reply of an intermediate node); each entry is in exactly one feature. RFC 3561 writes few keywords, so the "only path" reason decides most levels, and the expanding ring search takes the "should" of the sentence that governs it.
5. [x] **Step 5, the checks** — `protocol/aodv/checks.md` and its `checks/*.md`, with the closing list. 15 checks in 4 files; 143 statements are in a check, and the other 103 in the closing list, in 7 groups. The mockup is a chain of four nodes with a unit disk radio; a fifth node E reaches only B, and a node that moves out of range breaks a link.
6. [x] **Step 6, the tests** — `tests/protocol/aodv/`, with a wireless mockup and a helper header that reads the AODV messages from the UDP payload. 15 tests for the 15 checks; first full run 9 PASS, 6 FAIL, all at the observations that the exploration predicted, and all defects, so no test declares a result.
7. [x] **Steps 7 to 9, and the ledger** — `model/aodv/`: `results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run. The run of record, at `4aecd631a1`: 15 tests, 9 PASS, 6 FAIL, none declared expected. Six gaps, all defects. The ledger places 246 statements: 92 selected, 51 covered, 2 owed, 98 later, 3 no check. The matrix: 8 `confirmed`, 8 `partial`, 7 `unverified`, 1 `defect` (the RREP-ACK). Level 2 reached for the normal path.
8. [x] **Notes** — `model/aodv/notes.md`, and one shared tooling quirk in `ipv4/notes.md`: the tester sees only the packet signals of the protocol layers.
9. [x] Gates, then move this plan to `plan/done/`. The four gates pass on the series over `origin/master` (links, seals, commits, classification), and so does `check-pull-request.sh`; the link gate reports the 18 broken links of `master`, in the Wi-Fi documents, and none of this pass.

Working scripts: `audit/aodv-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the BGP pass.** All passes of wave 2 start at `3e51de989f`, so the `src/` trees are the same, and `/var/tmp/claude-wave2/clone-build.sh` gives this worktree that build.
- **A node that moves out of range is level 2.** The standards map puts a fault at level 3, but a node that leaves the range of its neighbor is the normal operation of an ad hoc network. So the checks of the RERR use a node that moves at a constant speed, and no node stops.
- **The link layer reports a link break.** Without Hello messages (§6.9 is level 4), a node detects a link break by the acknowledgment of its unicast frames (§6.10). The mockup uses a link layer that acknowledges each unicast frame and reports a frame without acknowledgment.
- **The exploration reads the AODV messages from the UDP payload** (`mkexplore.py`, never committed). It showed, before any check: the expanding ring search with the TTLs 2, 4, 6 and 35; a forwarded RREQ that loses its U flag; a RERR that names the unreachable neighbor twice, by broadcast, also with one precursor; a first RREQ after a route loss with TTL_START; a RREP with the A flag that the originator does not acknowledge; and a gratuitous RREP whose Lifetime is the absolute expiry time of the route.
- **An ini line that changes the mockup goes first.** The first line of an ini file that matches a parameter wins, so the lines of a scenario come before the common ones. And `**.mobility` also matches the mobility submodule of each antenna; the common lines name `*.*.mobility`.
- **The tester sees only the packet signals of the protocol layers.** It subscribes to `packetSentToLower` and its siblings, not to `packetSent` of an application. So the tests take the datagrams of A where UDP sends them to IP, before the IP layer holds them for a route, and the last step judges on the first one after the end of the procedure.
- **A covered statement belongs to the check whose observation shows it.** The reverse route of a RREQ was first a covered statement of the processing of a RREQ, whose test fails at the U flag, so the creation of a route took a FAIL that no observation decided. The reply of the destination uses the reverse route, and its test passes, so the statements moved to that check before the run of record.
