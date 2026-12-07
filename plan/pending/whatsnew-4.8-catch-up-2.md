# The INET 4.8 release notes after the master of 2026-12-07

## Summary

The themes of the 4.8 release notes ([plan/done/whatsnew-4.8.md](../done/whatsnew-4.8.md), [plan/done/whatsnew-4.8-catch-up.md](../done/whatsnew-4.8-catch-up.md)) cover the commits up to c7e7cdaabd. Since then, `master` has 543 more commits, up to 593f579f0c. They add 63 entry files and two sections of the migration guide, and they make some sentences of the themes wrong. This plan folds the new entries into the themes and corrects the wrong sentences.

## Facts

- The branch `topic/whatsnew-4.8` is rebased onto `origin/master` 593f579f0c. One conflict: `master` changed `incompatible/tcp-rfc-defaults-linuxtcp-and-legacytcp.txt`, which the branch merged into `tcp-model-rework.txt`.
- 98 of the new commits change `src/`. 23 of them change no release note. I read the 23: they are parts of a series that has an entry, refactorings, comments, log texts, or repairs whose message says that they need no release note.
- `git grep` in `v4.7.0` finds no CUBIC, RACK, PRR or tail loss probe. Their repairs change nothing for a user of INET 4.7.
- Sentences of the themes that are wrong now:
  - `increasedIWEnabled` and `ecnWillingness` are removed, not deprecated.
  - `LegacyTcp` keeps the old values of the changed defaults, and its documentation says that it is no copy of INET 4.7.
  - Multiple protection, and HCF with Basic Block Ack, now check the complete exchange against the TXOP. A zero TXOP limit permits the successive fragments of one packet.
  - The contention window belongs to the EDCAF, and the results of the Basic Block Ack demonstrations changed.
  - The baseline pins are in commit trailers, not in `inet.opp`, and the fingerprint store has fewer runs than the CSV files had.
  - `tests/protocol` has about 1450 files, and 746 TCP tests.

## Decisions

- **U-1** A repair of a feature that is new in 4.8 (CUBIC, RACK, PRR, tail loss probe, zero-limit Basic Block Ack) gets no text of its own. The theme states the final behavior.
- **U-2** The channel access theme is written again, shorter and with the current rules, because most of its sentences about the TXOP changed.
- **U-3** The credits stay: Miguel González-López wrote all the new IEEE 802.11 entries. Nobody else who is external has a new entry.

## Steps

1. [ ] IEEE 802.11: channel access, Block Ack, HT, frames on the wire, fixes. Commit.
2. [ ] TCP: model rework, fixes. Commit.
3. [ ] The other themes: queueing, QUIC, VLAN, obstacle loss, visualizers, examples. Commit.
4. [ ] The changed results, the test tools, the test suites and the introduction. Commit.
5. [ ] Check: `whatsnew.py check`, a review of the new text against the source, `check-pull-request.sh`. Move this plan to `plan/done/`.
