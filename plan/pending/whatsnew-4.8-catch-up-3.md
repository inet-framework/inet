# The INET 4.8 release notes after the master of 2026-12-20, wrapped and in the order of importance

## Summary

The themes of the 4.8 release notes cover the commits up to 593f579f0c ([plan/done/whatsnew-4.8-catch-up-2.md](../done/whatsnew-4.8-catch-up-2.md)). Since then, `master` has 449 more commits, up to 936d07182b. They add 86 small entry files, they change two entries that the themes took in, and they make three sentences of the themes wrong. This plan folds the new entries into the themes and corrects the wrong sentences.

## Facts

- The branch `topic/whatsnew-4.8` is rebased onto `origin/master` 936d07182b. Two conflicts: `master` changed `fixes/tcp-window-scale-auto.txt` and `fixes/tcp-tahoe-westwood-one-fast-retransmit.txt`, which the branch removed. The rebase keeps the removal, and the themes take the new text.
- 68 of the new entries are TCP fixes. Most of them repair features that are not in `v4.7.0`: CUBIC, RACK, PRR, the tail loss probe, AccECN, TCP_CORK, zero-copy, TCP_NOTSENT_LOWAT, STATUS, Fast Open, and the receive buffer with windowAutoTuning (`git grep` of the parameters in `v4.7.0` finds none of them).
- `resendSynAckForRepeatedSyn` is now false by default, so a repeated SYN gets the plain ACK, as in INET 4.7 (commit 2239744d72). No text is needed.
- 20 commits of IEEE 802.11 by Miguel González-López have no entry, and several change fingerprints of models that INET 4.7 has: the receive start delay of legacy OFDM, the rate of RTS, ACK and CTS, A-MSDU only to an HT peer, the PLCP headers of DSSS and FHSS, the Duration fields, the refusal of an unauthenticated association, and repairs of crashes.
- 12 new entries repair module paths (`interfaceTableModule`), the StreamRedundancyConfigurator, StationaryMobility and GeoMapCanvasVisualizer. These modules are in INET 4.7.
- Sentences of the themes that are wrong now:
  - "The automatic window scale represents the whole window": Tcp now takes the shift count of Linux.
  - "The band does not enable 40 MHz HT operation": the dimensional packet radio can use HT40 on the mapped 5 GHz band and on 2.4 GHz.
  - The ac paragraph says that the HT operation stays at 20 MHz; that holds for ac interfaces only.

## Decisions

- **V-1** As before (U-1), a repair of a feature that no release has yet gets no text of its own.
- **V-2** The IEEE 802.11 repairs without an entry get text, because they change results of models that INET 4.7 has. All of them credit Miguel González-López.
- **V-3** (the owner, 2026-12-20) `WHATSNEW` stays plain text wrapped at 80 columns, as its older sections are. `whatsnew.py release` and `preview` wrap the text; the entry files keep one line for each paragraph, as `doc/whatsnew/README.md` asks. A line with a deeper indent (a table or a configuration line) stays as it is.
- **V-4** (the owner, 2026-12-20) The entries of each list are in the order of importance, as in the older sections: the most important protocols first, then the less important ones, then the infrastructure, then examples, tutorials and showcases, then documentation; the bug fixes are the last list. This replaces the order by file name of RR-WHATSNEW-FILE (owner choice of 2026-10-20). A new file `doc/whatsnew/order.txt` lists the entries in that order. An entry that it does not list comes after the listed ones, by file name, so a pull request that adds an entry needs no change of `order.txt`; `check` reports a line that names no entry file. The release empties the list.

## Steps

1. [x] IEEE 802.11: HT, frames on the wire, channel access, rates, fixes, examples. Commit.
2. [x] TCP: fixes, model rework. Commit.
3. [x] The other fixes: link layer, applications, mobility and visualizers, protocol elements. Commit.
4. [x] The changed results and the introduction. Commit.
5. [x] The corrections of the review. Commit.
6. [ ] `whatsnew.py` wraps the text (V-3), with tests. Commit.
7. [ ] `whatsnew.py` takes the order of `doc/whatsnew/order.txt` (V-4), with tests, the README and the rule RR-WHATSNEW-FILE. Commit.
8. [ ] The section of the version in development in `WHATSNEW` wrapped, and `order.txt` for 4.8. Commit.
9. [ ] Check: `whatsnew.py check`, the enforcement tests, a trial release, `check-pull-request.sh`. Move this plan to `plan/done/`.
