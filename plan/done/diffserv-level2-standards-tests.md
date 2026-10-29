# DiffServ level 2 — catalogs, feature map, checks and tests for RFC 2474 and its family

**Status:** done. Started and finished 2026-10-29 on `topic/standards-tests-diffserv-level2`, from `master` at `3e51de989f`, the base of the earlier passes of wave 2. Worktree: `/home/levy/workspace/inet-standards-tests-diffserv-level2`.

The sixth pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**, for DiffServ: slices of RFC 2474, RFC 2475, RFC 2597, RFC 3246, RFC 2697, RFC 2698 and RFC 3260. The level 1 pass of wave 0 wrote the standards map and part 1 of the conformance document; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing. DiffServ has no message of its own, so the tests observe the DSCP and the fate of packets before and after a classifier, a meter, a marker and a queue. Two commits of the wave base changed the DiffServ model (`8869bb5384`, `8e112293d5`), so step 8 examines the citations of part 1 again.

Commit group: `diffserv-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide.

## Steps

1. [x] **Plan** — this file.
2. [x] **Step 2, the standards map** — `protocol/diffserv/standards.md`: target level 2, the toolset rule inside the in-scope sections, and the corrected row of RFC 3260: §4 and §7, with §6 at level 3.
3. [x] **Step 3, the catalogs** — one catalog for each of the seven documents; drafts by Sonnet agents, one line range each; every quote checked against its lines. 216 entries: 26 of RFC 2474, 34 of RFC 2475, 43 of RFC 2597, 58 of RFC 3246, 22 of RFC 2697, 20 of RFC 2698 and 13 of RFC 3260.
4. [x] **Step 4, the feature map** — `protocol/diffserv/features.md` (`DIFFSERV-F-*`). With step 3 in one commit. 23 features: 17 mandatory, 4 optional and 2 unstated; each entry is in exactly one feature. Three documents write no keyword, so the "only path" reason decides the level of the classifier, the marker and the two meters.
5. [x] **Step 5, the checks** — `protocol/diffserv/checks.md` and its `checks/*.md`, with the closing list. 8 checks in 4 files; 90 statements are in a check, and the other 126 in the closing list, in 4 groups. The mockup is H1 – R – H2 on point-to-point links, with a traffic conditioner of R for the packets from H1.
6. [x] **Step 6, the tests** — `tests/protocol/diffserv/`, with a helper header that reads the DS field from the octets of the IPv4 header. 8 tests for the 8 checks; first full run 8 PASS. Mutations of the expected algorithms (a smaller CBS of the srTCM, a smaller PBS of the trTCM, the second meter in Color-Blind mode) make the meter tests fail at the expected observations.
7. [x] **Steps 7 to 9, and the ledger** — `model/diffserv/`: `results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run. The run of record, at `89911e2d14`: 8 tests, 8 PASS. No gap of the model at level 2. The ledger places 216 statements: 58 selected, 32 covered, 87 later, 39 no check, none owed. The matrix: 12 `confirmed`, 2 `partial`, 8 `unverified`, 1 `out of claim` (RFC 3260 §7). Level 2 reached for the normal path.
8. [x] **Notes** — `model/diffserv/notes.md`, and two shared tooling quirks in `ipv4/notes.md`: the IPv4 header needs a computed checksum to serialize, and a helper with the name of a step of the tester hides the step.
9. [x] Gates, then move this plan to `plan/done/`. The four gates pass on the series over `origin/master` (links, seals, commits, classification), and so does `check-pull-request.sh`; the link gate reports the 18 broken links of `master`, in the Wi-Fi documents, and none of this pass.

Working scripts: `audit/diffserv-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the AODV pass.** All passes of wave 2 start at `3e51de989f`, so the `src/` trees are the same, and `/var/tmp/claude-wave2/clone-build.sh` gives this worktree that build.
- **A meter check computes the colors by the algorithm of the RFC.** The meters of RFC 2697 and RFC 2698 are deterministic for a known stream, so each check simulates the token buckets from the arrival time and the size of each packet, and compares the color with the codepoint that the marker writes. The check counts the updates of a bucket as whole numbers, from the arrival times in the integer ticks of the simulation time, so a comparison that falls on a boundary of a token bucket, such as Tc equal to B, has an exact answer.
- **The DS field is read from the octets of the IPv4 header.** The serializer of the IPv4 header needs a computed checksum, so the mockup sets the checksum mode of IPv4 to computed.
- **The exploration showed no deviation before the checks.** The colors of both meters, the recommended codepoints, the BA and MF classifiers, the CU bits and the order of an AF microflow all agreed with the RFCs in the exploration.
- **The name `at` is a function of the tester.** A helper of the test header with the name `at` hides the step `at(t)` of the tester, and the compiler reports an error in the program steps. The helper is `atPlace`.
