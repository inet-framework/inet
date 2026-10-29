# SCTP level 2 — catalog, feature map, checks and tests for RFC 9260

**Status:** in progress. Started 2026-10-29 on `topic/standards-tests-sctp-level2`, from `master` at `3e51de989f`, the base of the IPv6 tunnel pass. Worktree: `/home/levy/workspace/inet-standards-tests-sctp-level2`.

The second pass of wave 2 ([`standards-tests-wave2.md`](../pending/standards-tests-wave2.md) on `master`). It follows [`derive-tests-from-a-standard.md`](../../doc/project/guide/derive-tests-from-a-standard.md), steps 2 to 9, at **level 2, Core**. The level 1 pass of wave 0 wrote the standards map and part 1 of the conformance document; this pass starts from them.

The user's decision of 2026-10-29: the pass writes the tests and repairs nothing. A test of a feature that the model does not implement declares `%# expected-result: FAIL`; a test that fails on a defect declares nothing.

Commit group: `sctp-standards-tests`. Gates before the last commit: `check-links.sh`, `check-seals.sh`, and `check-commits.sh` and `check-classification.sh` on `origin/master..HEAD`. The pass delivers every output of the section "What a pass delivers" of the guide.

## Steps

1. [x] **Plan** — this file.
2. [x] **Step 2, the standards map** — `protocol/sctp/standards.md`: target level 2, and the levels inside the in-scope sections.
3. [x] **Step 3, the catalog** — `standard/rfc9260/catalog.md`; every quote checked against its lines. 854 entries in 30 areas.
4. [x] **Step 4, the feature map** — `protocol/sctp/features.md` (`SCTP-F-*`). With step 3 in one commit. 27 features: 26 mandatory and 1 optional (multi-homing, whose rules are all should); every entry is placed.
5. [x] **Step 5, the checks** — `protocol/sctp/checks.md` and `protocol/sctp/checks/*.md`, with the closing list of the statements without a check. 20 checks in 5 files; 406 statements are in a check, and the other 448 are in the closing list, in 17 groups of what a check would need, most of them a fault (level 3) or a timer (level 4).
6. [x] **Step 6, the tests** — `tests/protocol/sctp/Rfc9260*.test` and the helper header `SctpChecks.h`. 23 tests for the 20 checks. First full run: 18 PASS, 2 FAIL declared expected (unimplemented features), 3 FAIL (defects).
7. [ ] **Steps 7 to 9, and the ledger** — `model/sctp/results.md`, `conformance.md` part 2, `categories.md`, `coverage.md`, from one fresh run.
8. [ ] **Notes** — `model/sctp/notes.md`.
9. [ ] Gates, then move this plan to `plan/done/`.

Working scripts: `audit/sctp-level2/` in `inet-master` (outside git), with a `README.md` that says what each one does.

## Decisions and facts found on the way

- **The worktree takes the build of the IPv6 tunnel pass.** Both branches start at `3e51de989f`, so the `src/` trees are the same. `/var/tmp/claude-wave2/clone-build.sh` hard-links `out/`, copies the generated files, and sets their times in epoch seconds: generated files, objects, library, all newer than every source. `make MODE=debug` then compiles nothing, and the library has no undefined `inet::` symbol.
- **The levels inside the in-scope sections follow the toolset rule.** The level 1 map gave level 2 the sections §3, §4, §5, §6 and §9. Inside them, a rule that needs a malformed, unexpected or lost packet is level 3: an unrecognized chunk or parameter type (§3.2), an INIT or INIT ACK with an invalid field (§3.3.2, §3.3.3), a duplicate or unexpected setup chunk (§5.2), a State Cookie that fails its check, a gap after a lost DATA chunk (§6.7), a checksum that the receiver finds wrong (§6.8), the failover after a path failure (§6.4.1). A rule of a timer is level 4: T1-init and T1-cookie, T3-rtx and the RTO (§6.3), T2-shutdown and T5-shutdown-guard, the delay of an acknowledgement (§6.2), zero window probing (§6.1). The catalog holds them; the checks of level 2 leave them to the closing list.
- **The catalog holds the in-scope sections**: 854 entries in 30 areas. Five agents drafted it in five line ranges with one brief; a script merged the drafts and checked every quote against its lines.
- **A check sees a delivery through an echo.** The tester observes the standard packet signals only, and the SCTP module and its server emit none for a delivery to the user. In the mockup the user of Z sends each message back at once, so the DATA chunks of Z on the link show what the user of Z received, and in which order.
- **The exploration** (`mkexplore.py`, never committed) showed, before any check: a complete four-way handshake, DATA with SACK, and a graceful shutdown; the Initial TSNs 1000 and 2000 in every run; the CRC32c in the Checksum field with its octets in the reverse order of the computed value; DATA chunks of an unordered user message with the U bit clear and increasing Stream Sequence Numbers; a 3000-octet message in three fragments with one SSN, whose last fragment waits 100 ms; both addresses of each side in INIT and INIT ACK when the endpoints have two, and HEARTBEAT chunks at the start of such an association.
- **A test collects, then judges.** A rule for every packet is a guard that records the first violation of each observation with its values, and never matches. The last step prints all violations and then judges the observations in order. So the report of a failure shows every observation that failed, and not only the first one.
- **The tester matches whole path components.** `on("hostA.eth")` does not match `hostA.eth[0].mac`, so a multi-homed test has one collector for each interface of each host.
- **The user of A sends over the streams of the association.** SctpClient picks the stream from its own `outboundStreams` parameter, and not from the number that the association uses. With OS 3 and MIS 2, a message on stream 2 stops the simulation (`Stream with id 2 not found`). That is a rule of the user interface, §11, which is in the closing list. The test of the number of streams sets `streamRequestRatio = "1 1 0"`, so the user sends on the streams 0 and 1 only, as the check says.
- **The five failures, by the classification question of the guide.** Three are defects, because code exists for the behavior: the COOKIE ECHO chunk has the Length 84 and 4 octets after the cookie, because the cookie length holds the parameter header (`SctpAssociationUtil.cc:853`); the Initial TSNs are the constants 1000 and 2000 (`SctpAssociationUtil.cc:587`, `:802`), while the Initiate Tag is random; the kind `SCTP_C_SEND_UNORDERED` of a user message has the effect of an ordered send, because the association reads the flag from `SctpSendReq`, which SctpClient does not set. Two are unimplemented features: no code sends a SHUTDOWN chunk in answer to DATA in SHUTDOWN-SENT, and the model has no User-Initiated Abort error cause.
