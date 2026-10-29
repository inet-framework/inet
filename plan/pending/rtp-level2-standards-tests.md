# RTP level 2 — catalogs, feature map, checks and tests for RFC 3550 and RFC 3551

**Status:** in progress. Started 2026-10-29 on `topic/standards-tests-rtp-level2`, from `master` at `3e51de989f`, the base of the earlier passes of wave 2. Worktree: `/home/levy/workspace/inet-standards-tests-rtp-level2`.

The seventh pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**, for RTP and RTCP: RFC 3550 §5, §6.1, §6.4 to §6.6, and the row of payload type 10 of RFC 3551 §6. The level 1 pass of wave 0 wrote the standards map and part 1 of the conformance document; this pass writes part 1 again first, because `8f1c13d673` removed the payload type 10 modules and the README lines that part 1 cites (item 3 of the wave plan).

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing. The checks get a payload from the one payload format that the model has, payload type 32: the rules of the header, SR, RR, SDES and BYE do not depend on the payload format. The maintainer note says that the model "crashes frequently" (`src/inet/transportlayer/rtp/__TODO`); a crash is a finding.

Commit group: `rtp-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide.

## Steps

1. [x] **Plan** — this file.
2. [x] **Part 1 again** — `model/rtp/conformance.md`: the claims of the model at `3e51de989f`, after the removal of payload type 10. Eight claims: RFC 1889 and RFC 1890 for the protocol and the profile, RFC 2250 four times for payload type 32, RFC 3550 once in a comment. The level 1 read had missed four of them, in the profile comments and its README.
3. [x] **Step 2, the standards map** — `protocol/rtp/standards.md`: target level 2, the payload of the checks, and the toolset rule inside the in-scope sections.
4. [x] **Step 3, the catalogs** — `standard/rfc3550/catalog.md` and `standard/rfc3551/catalog.md`; drafts by Sonnet agents, one line range each; every quote checked against its lines. 269 entries of RFC 3550 in 13 areas, and 12 of RFC 3551.
5. [x] **Step 4, the feature map** — `protocol/rtp/features.md` (`RTP-F-*`). With step 3 in one commit. 21 features, 17 mandatory and 4 optional; each entry is in exactly one feature. Payload type 10 is a feature of its own, which the model does not claim.
6. [x] **Step 5, the checks** — `protocol/rtp/checks.md` and its `checks/*.md`, with the closing list. Six checks in three files: the RTP header, the SR packet, the report block of an RR, the compound RTCP packet, the SDES packet and the CNAME, and the BYE packet. They name 118 statements; the closing list puts the other 163 into five groups, three of them for levels 3 to 5.
7. [ ] **Step 6, the tests** — `tests/protocol/rtp/`.
8. [ ] **Steps 7 to 9, and the ledger** — `model/rtp/`: `results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run.
9. [ ] **Notes** — `model/rtp/notes.md`.
10. [ ] Gates, then move this plan to `plan/done/`.

Working scripts: `audit/rtp-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the DiffServ pass.** All passes of wave 2 start at `3e51de989f`, so the `src/` trees are the same, and `/var/tmp/claude-wave2/clone-build.sh` gives this worktree that build.
- **The model runs, with a frame list in the test.** The test writes the frame list of payload type 32 into its work folder; the frame list must begin on its first line, because the sender reads the frame rate from it and a blank first line gives a frame rate of garbage and a stop of the run. The receiver needs `outputFileName` and the profile `autoOutputFileNames`.
- **The exploration showed four candidates before any check.** In the SR, the RTP timestamp lacks the random offset of the data timestamps (`RtpSenderInfo.cc:87`). In the report block, the fraction lost of the first interval counts from a highest sequence number of 0, the jitter stays 0 until the receiver learns the clock rate from two SRs, and LSR and DLSR stay 0 after an SR.
- **The model sends the minimum of RTCP.** Its SDES packet holds only the CNAME item, which the user gives as the parameter `commonName`, with no default; its BYE packet holds only the SSRC, with no reason. So the other SDES items and the reason of a BYE go to the group of level 5, and the format of the CNAME to the statements that no observation can fail.
