# The INET 4.8 release notes after the master of 2026-12-20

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

## Steps

1. [ ] IEEE 802.11: HT, frames on the wire, channel access, rates, fixes, examples. Commit.
2. [ ] TCP: fixes, model rework. Commit.
3. [ ] The other fixes: link layer, applications, mobility and visualizers, protocol elements. Commit.
4. [ ] The changed results and the introduction. Commit.
5. [ ] Check: `whatsnew.py check`, a review against the source, `check-pull-request.sh`. Move this plan to `plan/done/`.
