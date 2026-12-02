# Implementation plan: repair the defects of the baseline catch-up that are new since v4.7.0 or easy, outside IEEE 802.11

Checkout and revision: `/home/projectured/workspace/inet-cpp`, branch `inet-julia` at `4d3705af84`. That branch
is `master` `d8a58564ee` (2026-11-24) plus 4 commits; of them, only `b0d922e023` changes code
(`src/inet/common/ResultRecorders.cc`), and no repair of this plan touches that file. The facts of §2 were read from
`master` `d8a58564ee` through git. The untracked files `plan/evidence/ieee80211-chart-evolution/` and
`plan/pending/statistical-and-chart-baseline-catch-up.md` belong to other work.

Plan revision: 2026-11-24, second text: a simpler workflow and the charts of the progress (§9).

Approval: approved by the maintainer on 2026-11-24 ("I approve the plan. The workflow is a bit too much this way, keep
it simpler. I also need charts to see the progress."). The approval covers the scope of §8. The decisions D1 to D10
and the proposed answers to the three questions of §8 count as approved with the plan. The second text changes only
the view of §9.

On 2026-11-24 the maintainer asked for this plan: "I want to create a plan which fixes the non 802.11 related defects
that were added since inet version 4.7 or are easy to fix. [...] I want to be able to follow the implementation of the
plan in the IDE."

## Summary (closed on 2026-12-02)

The plan ran from 2026-11-24 to 2026-12-02. Its 28 changes repaired or closed 33 of the 36 entries in scope; the
maintainer approved the design (gate A) and the result (gate B) of each change, and the exact values of each re-record.
The maintainer closed the plan on 2026-12-02 ("Close the plan and create the new one. The NeumaierSum will be done by
omnet developers and inet will be fixed only after."). The three open entries in scope and the follow-ups go to
[baseline-catch-up-defect-repairs-follow-up.md](../pending/baseline-catch-up-defect-repairs-follow-up.md).

| Change | Entries | On master | Pull request | Baselines |
| --- | --- | --- | --- | --- |
| R1 | BD-5, BD-13, BD-16 | `519e772c16` | (push) | none |
| R2 | BD-21, BD-23 | `54234c9502`, `8411e13607`, `4f05735a09` | (push) | yes |
| R3 | BD-44 | `5ea3dcb616`, `2138b73fc5` | (push) | yes |
| R4 | BD-49 | `b3757616e3` | (push) | yes |
| R5 | BD-8, BD-39 | `9facdcab8b`, `8a687bf056` | (push) | statistics `0f47b1d8b9`, `bbd9999454` |
| R6 | BD-35 | closed with no change (BD-53 and BD-54 take the narrower faults) | | |
| R7 | BD-4 | `e5e54f2661` | (push) | yes |
| R8 | BD-7 | `bf536e41bb` | (push) | statistics `593ba94baa` |
| R9 | BD-14 | `bcf0735586` | #1508 | statistics `afc1807da3` |
| R10 | BD-32 | `2a2c1cdc28` | #1508 | statistics `76f97c7fa4` |
| R11 | BD-15 | `04ef5ba63b` | #1516 | |
| R12 | BD-24 | `e9b409eb00` | #1516 | statistics `c8f363cc0f` |
| R13 | BD-41 | `adfd99ce3b` | #1524 | statistics `0e445c8692` |
| R14 | BD-17 | `2239744d72` | #1551 | none (the SYN-ACK stays the default) |
| R15 | BD-18 | `6a44294ba4` | #1551 | none (the limit stays the default) |
| R16 | BD-3 | `c1d5ede7d9` | #1524 | statistics `e4bd529b61` |
| R17 | BD-10 | `3e44feca76` | #1541 | statistics `e07b15e02d` |
| R18 | BD-36 | `dfc4f042f4` | #1516 | statistics `44d06bde86` |
| R19 | BD-34 | `0249caa2e1`, `0f486ad30e` | #1548 | none |
| R20 | BD-6 | `5be047aed2` | #1546 | statistics `8160a3491c` |
| R21 | BD-9 | `1d91b3d965` | #1546 | none |
| R22 | BD-62 | `67e0ec8fed` | #1546 | none |
| R23 | BD-64 | `40bb5d810d` | #1558 | none |
| R24 | BD-65 | `3fb3df775e` | #1562 | statistics `8d309a29`, one fingerprint run |
| R25 | BD-66 | `582513d358` | #1562 | statistics `65f8800f` |
| R26 | BD-67 | `23e2f2b622` | #1551 | none |
| R27 | BD-68 | `40c9ac6c79` | #1551 | none |
| R28 | BD-69, BD-70 | `603f390519` | #1558 | statistics `a70dcd94` |

(push): before the merge queue of 2026-11-30, a change landed by a push of the maintainer; the steps of §6.2 give the
details of each landing.

**Open, moved to the follow-up plan:** BD-19 and BD-20 (the count of the bytes in flight of Linux, with no parameter;
they left R9 at its gate A for an analysis of their own), and BD-55 (`nclients` maps no random stream; found by R10).

**Follow-ups found by this plan, outside its scope:** OMNeT++ sums an infinite value as `nan` (`NeumaierSum`,
`src/common/statsum_t.h`), so the sum, the mean and the stddev of a vector with an `inf` sample are `nan` (R28); the
OMNeT++ developers repair it, and INET re-records after. The statistical comparison of `opp_repl` gives the error `NaN`
to a row that goes to `inf`, raises in `idxmax()` of pandas 3 when all errors are `NaN`, and counts a `nan` value as a
missing row (R28). The editor drew no y tick label in a low chart and no marker of a series with no line; a branch of
projectured-julia repairs both.

**Acceptance (§3).** Criteria 1 to 7 hold for the 33 entries that the plan repaired or closed; criterion 1 does not
hold for BD-19, BD-20 and BD-55, which the follow-up plan takes over with the agreement of the maintainer.

## 1. Problem and intended behavior

The baseline catch-up of 2026-11-12 to 2026-11-23 found 51 defects (BD-n) in the commits that moved a result. The plan
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) holds the 44 open entries, with the place, the fault, the
baselines, a proposed repair and a proposed check of each. The baselines of master hold the values of the open
defects.

This plan repairs a part of that list. An entry is in scope when both conditions are true:

1. It is not about the IEEE 802.11 model or an IEEE 802.11 example.
2. Its fault came into INET after v4.7.0 (the tag of 2026-07-07), or its repair is easy.

These terms have one meaning in this plan:

- **New since v4.7.0.** The faulty code comes from a commit that is not an ancestor of `v4.7.0`, or such a commit
  turned the faulty code on by default. `git merge-base --is-ancestor <commit> v4.7.0` decides it.
- **Easy.** The entry gives a repair of a known form in one place, with no open design question that only the
  maintainer can answer, and the cause is known. A wide but mechanical edit, or a wide but mechanical re-record of
  baselines, still counts as easy.
- **Change.** One repair of one entry, or of one group of entries that share a cause, with its own commits, its own
  classification and its own approvals (rule 2 of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) §2).
  The changes have the names R1 to R19.

The maintainer follows the work in the window of `omnet_ide`, while it runs (§9).

## 2. Current state and evidence

### 2.1 Verified facts

| Fact | Source |
| --- | --- |
| `v4.7.0` is `dfe270b21f`, 2026-07-07, an ancestor of `master`. The catch-up started at G `9ccb5c8e59` (2026-09-22), 558 commits after `v4.7.0`. | `git log -1 v4.7.0`; `git rev-list --count v4.7.0..9ccb5c8e59` |
| Of the 34 commits that the entries name as an origin or a cause, only `918c20d31c` (BD-38) and `4a63e09916` (BD-44) are ancestors of `v4.7.0`. | `git merge-base --is-ancestor <commit> v4.7.0` for each of the 34 commits |
| The faulty code of BD-24, BD-32, BD-33, BD-37, BD-39, BD-41, BD-44 and BD-49 is in `v4.7.0`. | `git grep` at `v4.7.0`: `netperfmeter.ned:41`, `TcpConnectionRcvSegment.cc:484-486`, `MediumLimitCache.ned:30`, `PassivePacketSource.cc:56`, `TcpTahoe.cc:113`, `quic/Statistics.cc:37`, `VlanReqMapper.cc:61`, `MaterialRegistry.cc:37-38` |
| No commit from `bc39ec7571` to `master` changes `src/inet/transportlayer/tcp`. | `git log bc39ec7571..master -- src/inet/transportlayer/tcp` is empty |
| BD-40 is repaired. `7beeb0dc88` (2026-11-04, "tcp: fix: TcpWestwood takes an RTT sample from each ACK of new data") reads the entry before `clearTo()`, and it is an ancestor of `bc39ec7571`. So the entry was stale when the list was written. | `TcpWestwood.cc:112` and `:136` on master; `tests/protocol/tcp/westwood-rtt-sample.md` |
| BD-33 is repaired for IEEE 802.11 only. `0cb56f4a6f` (2026-11-24) sets `mediumLimitCache.maxTransmissionDuration = default(35ms)` in `Ieee80211RadioMedium`. The generic default stays 10 ms, and `LMac`, `BMac` and `XMac` have the bit rate 19200 bps by default, so a frame of 10 bytes takes about 17 ms. | `Ieee80211RadioMedium.ned:29`, `MediumLimitCache.ned:30`, `LMac.ned:39` |
| BD-44 is still in `VlanReqMapper`. `6ccb36a0b8` (2026-11-02) added `Ieee8021adPolicy`, which removes the PCP request on an untagged port, but `VlanPolicyLayer` still uses `VlanReqMapper` by default. | `VlanReqMapper.cc:61`, `Ieee8021adPolicy.cc:290-296`, `VlanPolicyLayer.ned:53` |
| The other 26 entries of §2.2 are open on master, at the places that §2.2 names. | three code reads of 2026-11-24, checked by samples |
| No file of a repair is sealed. Only `common/packet/` and `common/INETDefs.h` are sealed. | [seal-list.md](../../doc/project/audit/seal-list.md) |
| The CI runs the statistical tests in Ubuntu 26.04.1 with clang 21.1.8. This machine has Ubuntu 26.04.1 with clang 23. Some rows (error rates, the z3 schedule of `gsandcs`) move between such environments. | `ghci-baseline-catch-up/evidence/HANDOVER.md` §6.2; the clang-23 example of [change-a-baseline.md](../../doc/project/guide/change-a-baseline.md) |
| The job copy of the CI, `/home/projectured/workspace/ghci-baseline-catch-up`, runs a command in the image `localhost/ghci-statistical:26.04-clang21` with `tools/prun.sh run`. Its `inet` is a worktree of `/home/projectured/workspace/inet-cpp-baseline-catch-up`. Its OMNeT++ build and its ccache were deleted on 2026-11-23. | `tools/prun.sh`, `tools/ghci.sh`; `podman images` |
| A `Plan:` line of a commit must name a file that exists in the tree of that commit. | [pull-request.md](../../doc/project/rule/pull-request.md), the rule of the `Plan:` line |

### 2.2 The entries in scope

27 entries in 21 changes. "Origin" says whether the fault is new since v4.7.0. "Easy" gives the size that the code read
found on master.

| Change | Entries | Area | Origin | Easy | Place on master |
| --- | --- | --- | --- | --- | --- |
| R1 | BD-5, BD-13, BD-16 | TCP comments | new (`b2313324ef`, `985edc2057`, `80357d0e09`) | yes: 1 to 4 lines each | `TcpConnection.h:599-607`, `TcpReno.h:42-45`, `Rfc5681CongestionControl.cc:100` |
| R2 | BD-21, BD-23 | TCP: the override timer of the sender SWS avoidance | new (`40b842fc88`, `6148d90738`) | no: needs the decision of the override interval | `TcpAlgorithmBase.cc:1006-1022`, `:751-757` |
| R3 | BD-44 | `VlanReqMapper` sends priority-tagged frames on untagged ports | older (`4a63e09916`, 2023) | yes: 3 to 6 lines | `VlanReqMapper.cc:61` |
| R4 | BD-49 | NaN constants of copper and aluminium | older | yes: 2 lines | `MaterialRegistry.cc:37-38` |
| R5 | BD-8, BD-39 | `TcpTahoe` and `TcpWestwood` at the third duplicate ACK | BD-8 new (`b1b214c002`); BD-39 older, shown by `07722bc21b` | yes: the guard of `TcpNewReno.cc:43-48`, 20 to 30 lines | `TcpTahoe.cc:99`, `:107`, `TcpWestwood.cc:211` |
| R6 | BD-35 | TCP: a loss that RACK found waits | new (default from `eca05a10b4`) | no: needs the place of the start | `Rfc6675Recovery.cc:554-555`, `:17-52` |
| R7 | BD-4 | TCP: a window update counts as a duplicate ACK | new (`45199ea23d`) | yes: 5 to 10 lines, with a change of `ITcpRecovery::isDuplicateAck` or a state variable | `TcpConnectionRcvSegment.cc:1726`, `Rfc5681Recovery.cc:46` |
| R8 | BD-7 | TCP: after an ECN-Echo at a cwnd of one MSS, new data leaves at once | new (`c875220148`) | no: needs the form of the hold | `TcpClassicAlgorithmBase.cc:199-210` |
| R9 | BD-14 (BD-19 and BD-20 left R9 at gate A, §6.3) | TCP: the fast retransmit of TcpReno after a timeout | new (`b2313324ef`, `5414ba0b34`, `958dee5cf3`) | yes: 33 lines in 3 files | `Rfc5681Recovery.cc`, `TcpReno.cc` |
| R10 | BD-32 | TCP: a data segment of 1 byte gets an ACK at once | new (default from `fce9274b35`) | yes: delete 3 lines | `TcpConnectionRcvSegment.cc:666-668` |
| R11 | BD-15 | TCP: the ACK of the SYN-ACK grows cwnd on the passive side | older; its form changed in `a653d3bfbc` | yes: 3 to 8 lines | `TcpConnectionRcvSegment.cc:750-756` |
| R12 | BD-24 | the queue length of the compound `REDQueue` becomes negative | older | yes, if the run confirms the cause of §2.4 | `netperfmeter.ned:41-43`, `CompoundPacketQueueBase.cc:51-80` |
| R13 | BD-41 | QUIC records two vectors with the same name | older | yes: 8 to 12 lines | `quic/Statistics.cc:34-37` |
| R14 | BD-17 | `~Tcp` answers a repeated SYN in SYN_RCVD with a SYN-ACK | new (`e8c4285dcd`) | no: a new parameter | `TcpConnectionRcvSegment.cc:202-239` |
| R15 | BD-18 | the slow start of `~Tcp` has the limit of Linux | new (`f7ff78102b`) | no: a new parameter | `Rfc5681CongestionControl.cc:57`, `TcpCubic.cc:165` |
| R16 | BD-3 | TCP does not record the initial cwnd and ssthresh | older | yes: 3 to 6 lines; it adds rows to many baselines | `TcpAlgorithmBase.cc:223`, `TcpClassicAlgorithmBase.cc:50` |
| R17 | BD-10 | the `unacked` vector keeps an old value during SACK recovery | new (`d6da042a42`) | yes: 2 to 6 lines | `Rfc6675Recovery.cc:140`, `:369` |
| R18 | BD-36 | `examples/inet/shutdownrestart` maps no random stream | older | yes: about 4 lines of ini | `examples/inet/shutdownrestart/omnetpp.ini:75-81`, `:108-113` |
| R19 | BD-34 | two deprecated alias parameters of `Tcp.ned` still act | new (`ed18cbd7ce`, `88d161714a`) | yes: mechanical, about 100 lines in about 80 files | `Tcp.ned:469`, `:497`, `TcpConnectionUtil.cc:1164-1202` |

| R20 | BD-6 | TCP: the lower limit of the ssthresh after a timeout uses `snd_mss` | new (`b2313324ef`) | yes: 1 line; it moves 6 fingerprint runs | `TcpClassicAlgorithmBase.h:66` |
| R21 | BD-9 | TCP: step (2) of RFC 6675 tests `isLost(snd_una + 1)` | new (`d6da042a42`) | yes: 1 line; it moves 1 fingerprint run | `Rfc6675Recovery.cc:332` |
| R22 | BD-62 | TCP: the end of a SACK recovery at the ACK of a FIN that went alone fails an assertion | older | yes: delete 1 line | `Rfc6675Recovery.cc:69` |
| R23 | BD-64 | TCP: `TcpCubic` grows cwnd in congestion avoidance for a flow that the application limits | new (`f7ff78102b` gated only slow start) | yes: the gate of slow start in `congestionAvoidance()` | `TcpCubic.cc:175` |
| R24 | BD-65 | TCP: the congestion avoidance of `TcpReno`, `TcpNewReno` and `DcTcp` grows a window that the sender does not use | older | no: the default, as for R15 | `Rfc5681CongestionControl.cc` |
| R25 | BD-66 | TCP: `cwndLimitedSlowStart` does not reach `TcpTahoe`, `TcpWestwood` and `TcpVegas` | older | yes: the same gate | `TcpTahoe.cc`, `TcpWestwood.cc`, `TcpVegas.cc` |
| R26 | BD-67 | TCP: `LegacyTcp` does not hold the defaults of INET 4.7 that its header names | new | no: its role | `LegacyTcp.ned` |
| R27 | BD-68 | TCP: R5 and R9 cite RFC 6582 section 6 for the guard of section 4 | new | yes: text only | comments, tests, documents |
| R28 | BD-69, BD-70 | TCP: the first `ssthresh` sample is the "infinite" 4294967295; two changes of ssthresh have no sample | new (R16); older | no: what to record | `TcpConnectionUtil.cc`, the algorithms, `TcpCubic.cc`, `TcpWestwood.cc` |

R20 and R21 were part of R1 until the revision of 2026-11-24 (§6.3, R1). R22 came at gate A of R20 on 2026-12-01
(§6.3, R20). R23 to R28 came from the review of the direction on 2026-12-01 (§6.4): the maintainer said "yes, we
should do them". BD-70 came at gate A of R28 on 2026-12-02 (§6.3, R28).

The entries of R2, R6, R8, R9, R14 and R15 are not easy. They are in scope because they are new since v4.7.0.

### 2.3 The entries left out

| Entries | Reason |
| --- | --- |
| BD-12, BD-25, BD-26, BD-27, BD-29, BD-30, BD-43 | the IEEE 802.11 model or an 802.11 showcase |
| BD-31 | the random streams of the 802.11 example `examples/wireless/lan80211`: the MAC backoff and the mobility share rng-0 |
| BD-11 | older than v4.7.0; the repair changes the window check of the central send path `TcpConnection::sendData()` (10 to 25 lines that `effectiveWin`, `bytesToSend` and the SWS check depend on) |
| BD-33, the part outside 802.11 | older than v4.7.0; needs a decision of the maintainer (a computed limit or a new default), and a new generic default moves the fingerprints of all wireless runs that do not use `Ieee80211RadioMedium` |
| BD-37 | older than v4.7.0; needs its own design (F1 of `plan/done/queueing-pure-queries.md`) |
| BD-38 | older than v4.7.0; a change of the BGP state machine of about 60 to 120 lines, and INET has no BGP protocol test yet |
| BD-46, BD-47 | older than v4.7.0; limits of the model, which need a decision of the maintainer |
| BD-48 | older than v4.7.0; needs a complex refractive index in `IMaterial` and moves the results of each example with reflection loss |
| BD-40 | repaired by `7beeb0dc88` (§2.1) |

BD-28 is an 802.11 entry. It is repaired by `d69fc0eaff` (2026-11-24).

### 2.4 Corrections to the entries

The code read of 2026-11-24 found these differences from the text of
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). Step 0 writes them into that plan.

- **BD-15.** A pure ACK of the SYN-ACK does not reach the algorithm: `TcpConnectionRcvSegment.cc:1858` skips
  `receivedAckForUnackedData()` in SYN_RCVD. The fault occurs only when the ACK of the SYN-ACK carries data
  (`:750-756`). The experiment of step 17 found it in `tcpapp`, so those runs have that case. R11 checks it first.
- **BD-18.** The limit is also in `TcpCubic.cc:165`. CUBIC is the algorithm of Linux, so R15 proposes to keep it
  there without the parameter.
- **BD-23.** The first interval is at least `minRexmitTimeout`: 1 s in `~Tcp` and 200 ms in `~LinuxTcp`.
- **BD-24.** The cause is found by a code read, not by a run. The upper layer pushes through the gate `in`, which is
  connected to `red.in`, so `CompoundPacketQueueBase::pushPacket()` does not run and the compound emits no
  `packetPushStarted`. The MAC pulls through the module, so the compound emits `packetPulled`. The statistic
  `queueLength` counts only the local signals of the compound (`CompoundPacketQueueBase.ned:33`), so it falls by one
  for each outgoing packet. `RedDropperQueue` (`RedMarkerQueue.ned:16`) has the same connection. Corrected by the run
  of R12 (2026-11-29, §6.3, R12): the network layer sends the packet as a message, and OMNeT++ delivers it through the
  gate `in` to the first submodule, so the compound sees it only as a hop of the path; each compound queue that gets
  its packets by message has the fault, mainly `EthernetQosQueue`.
- **BD-39.** The numbers of `inet-westwood` come from before `7beeb0dc88`, which changes the threshold of Westwood.
  R5 measures them again.
- **BD-47.** `computeObjectLoss()` takes no reflection at the second surface: the code is a comment, with
  `// TODO this returns NaN because n1 > n2` (`DielectricObstacleLoss.cc:116-121`). The entry stays out of scope.

## 3. Acceptance criteria

1. For each entry of §2.2, a test shows the fault before the repair and passes after it. If the test does not show
   the fault on the master of that day, the entry is closed with the result of the test (rule 3 of
   [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) §2).
2. Each change moves a recorded result only with a record of the reason for each group of moved values, in the
   commit that causes the move ([change-a-baseline.md](../../doc/project/guide/change-a-baseline.md)).
3. Each commit of a protocol repair has its protocol tests and its reviewer document
   ([TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol)).
4. The defaults of `~Tcp` follow the RFCs. A behavior that only Linux has gets a parameter, and `~LinuxTcp` sets it
   (rule 6 of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) §2). After R9, R14 and R15, `~LinuxTcp`
   behaves as before.
5. The gates of [run-the-gates.md](../../doc/project/guide/run-the-gates.md), "Before every push", pass for each
   change.
6. [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) names the commit that repairs each entry, and it closes
   BD-40.
7. The window of `omnet_ide` shows the state of each stage and each entry, the builds and the tests that run, and the
   evidence of each approval (§9).

## 4. Proposed design and reasons

The assistant proposed these decisions. The maintainer approved them with the plan on 2026-11-24.

- **D1. The places.** The code changes go into a new worktree, `/home/projectured/workspace/inet-cpp-defect-repairs`,
  on the branch `topic/baseline-catch-up-defect-repairs` from `master`. Reason: other sessions use the main checkout,
  and its branch `inet-julia` holds commits that are not on master.
- **D2. Where the plan lives.** This plan is committed now on `inet-julia`, the branch of the main checkout. Step 0
  copies that commit with `git cherry-pick` as the first commit of the topic branch, so the `Plan:` line of each
  repair names a file of its own tree. From then on, the plan changes only on the topic branch, in separate
  `plan: change:` commits. When the first change lands, master holds the same first commit, and a rebase of
  `inet-julia` drops its copy.
- **D3. One change at a time, with two approvals.** Each change goes through the cycle of §6.1. The maintainer
  approves its design before its code (gate A), and its result before it lands (gate B). The maintainer can approve
  the design of several prepared changes at once. Reason: rule 2 of
  [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) asks for an approval of each repair, and the values of
  a baseline need their own approval ([change-a-baseline.md](../../doc/project/guide/change-a-baseline.md) §2).
- **D4. The order.** R1 first: it moves no result, so it checks the cycle, the tools and the view of the editor at a
  low risk. Then the order of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) §3, from priority 1 to
  priority 6, with the groups of that section. The maintainer can change the order at each gate A.
- **D5. The detail of each commit comes at the preparation of its change.** This plan gives, for each change, the
  commit subjects, the place, the repair, the idea of the test and the expected baselines. The preparation of a change
  writes the items of [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol) for each of its commits
  into §6, before gate A. Reason: the master of that day decides the facts
  ([PLR-GROUNDED](../../doc/project/rule/planning.md#plr-grounded)), and 19 changes over several weeks see master move.
- **D6. The record of moved results runs in the image of the CI.** The assistant runs the fingerprint and statistical
  updates and the attribution run in the job copy of the CI, with `tools/prun.sh`, as tasks of the editor. The focused
  tests run in the worktree on this machine. Reason: this machine has clang 23 and the CI has clang 21 (§2.1). A value
  that this machine records can fail in the CI.
- **D7. The parameters of Linux.** R9, R14 and R15 follow the pattern of `dropSynData`: a `bool` in `Tcp.ned` under
  "Linux behaviors (no RFC)" with `default(false)`, an item in the header text of `Tcp.ned`, and
  `<name> = default(true)` in `LinuxTcp.ned`. Gate A of each change fixes the name.
- **D8. Who runs the processes.** The assistant of the `omnet_ide` window starts each build, test, update and
  attribution run as a task of the editor (§9), so the maintainer sees it, reads its log and can stop it. The
  assistant pushes nothing. The maintainer lands each change and pushes the baseline branch.
- **D9. Delegation.** Sonnet subagents do the mechanical parts: the sweep of R19, the search for the tests of a place,
  and the scan of a long log. The assistant writes each repair, each test and each record, and checks each result of a
  subagent. The `simulation-domain-expert` agent reviews the reasoning against the RFC of each TCP change that is not
  easy.
- **D10. Only the plan goes into git.** The plan is the record of the work: each step updates it. The evidence stays
  outside git: the files of the view (§9.3), the logs of the runs in the image of the CI, and the outputs of
  experiments. Their folder is `/home/projectured/workspace/ghci-baseline-catch-up/evidence/defect-repairs/`, beside
  the evidence of the catch-up, which is outside git too. Changed on 2026-11-24 by the maintainer: "I think we should
  not commit into the repository the evidence, that's just too much noise. It's enough if we have the plan to begin
  with and each step we update the plan as we go." No project rule asked for the evidence in git; the first text
  followed D6 of [ieee80211-chart-baseline-evolution.md](ieee80211-chart-baseline-evolution.md). The plan commits of
  that day were written again without the files, so no commit of this plan holds them.

## 5. Affected components and compatibility

| Component | Changes | Compatibility |
| --- | --- | --- |
| TCP (`src/inet/transportlayer/tcp`) | R1, R2, R5 to R11, R14 to R17, R19 | R9, R14 and R15 change the defaults of `~Tcp` to the RFC behavior; `~LinuxTcp` keeps its behavior. R19 removes `increasedIWEnabled` and `ecnWillingness`: an ini file that sets them gets the warning "configuration entry had no effect" at the end of the run, not an error (corrected at gate A of R19). Each gets a whatsnew entry in `doc/whatsnew/incompatible/`. |
| VLAN (`src/inet/linklayer/vlan`) | R3 | A bridge with default settings sends the frames of an untagged VLAN with no tag. |
| Environment (`src/inet/environment/common`) | R4 | Copper and aluminium get real values; no example uses them with `DielectricObstacleLoss`. |
| Queueing (`src/inet/queueing/queue`) and `examples/inet/netperfmeter` | R12 | Recorded statistics of a compound queue change; the behavior does not change. |
| QUIC (`src/inet/transportlayer/quic`) | R13 | A result file has one vector of each name. |
| `examples/inet/shutdownrestart` | R18 | The random values of the clients change once. |
| Fingerprints (`tests/fingerprint/store.json`), `statistics`, `inet.opp` | each change that moves a result | Re-recorded in the commit that causes the move. |
| [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) | step 0 and each gate B | The corrections of §2.4, the repair commit of each entry, BD-40 closed. |

No sealed file changes. No consumer outside INET changes.

## 6. Steps and future commits

### 6.1 The cycle of a change

1. **Re-check.** Rebase the topic branch on the master of that day. Read the place of each entry again, and run the
   check of the entry if the code changed. Record the result in the table (§9.2).
2. **Show the fault.** Write the test of the entry. Build in debug mode and run the test in the editor. It must fail.
   If it passes, record the result, close the entry and go to step 9.
3. **Prepare.** Write the commit entries of the change into §6.3: subject, files, the items 1 to 5 of
   [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol), the design decision and the expected
   baselines. Commit it as `plan: change: prepare R<n>`.
4. **Gate A.** Open the prepared entry in a tab, and ask the maintainer: "Do you approve the design of R<n>?"
5. **Repair.** Write the repair. Build in debug and release mode. Run the new test and the existing tests of the
   place in the editor (§9.2).
6. **Results.** Run the fingerprint tests and the statistical tests of the affected folders in the image of the CI
   (D6). For each group of moved values, write one line from the code change through the mechanism to the statistic,
   with its evidence. Re-record the fingerprints in the same commit. Record the statistics in the image of the CI,
   commit them to the branch `topic/baseline-catch-up-defect-repairs` of `statistics` with the record, and move the
   pin in `inet.opp` ([change-a-baseline.md](../../doc/project/guide/change-a-baseline.md)).
7. **Document.** Write the reviewer document beside the protocol test and the whatsnew entry.
8. **Gates.** Run "Before every push" of [run-the-gates.md](../../doc/project/guide/run-the-gates.md). Run
   `check-baseline-attribution.sh plan` and `run` in the job copy of the CI. Run all stored fingerprints with all features, as the
   workflow "Test: fingerprint" runs them. A gate runs the release mode, in the editor, on the worktree, which has
   `opp_featuretool enable all` since 2026-11-24 (the maintainer: "why don't you run the fingerprints just here?").
   The debug mode runs once when a change lands, in the image of the CI (`runs/fingerprints-in-ci-image.sh <label>
   debug` of the folder of D10), because the fingerprint verb of the editor has no mode and runs release only (the
   maintainer, 2026-11-24: "run only release fingerprint tests, they are faster and debug tests is enough when
   landing"). The image of the CI also runs a fingerprint whose result in the editor differs from the CI. Each run
   must pass, except a run that a marker declares as expected (the maintainer, 2026-11-24: "all should pass
   otherwise how can we create a PR?").
   **Correction (2026-11-25).** The fingerprint verb of the editor runs **debug**, not release: the fingerprint kind
   of omnet-julia defaults to `mode = "debug"`, as `opp_repl` does (`LegacyFingerprintTestTask.jl:401`), `inet.opp`
   names no mode for it, and the verb has no `mode` keyword. So the "release" gate runs of R2 in the editor were debug
   runs. The maintainer, 2026-11-25: "We should simply fix the runner to allow running both." omnet-julia gets the
   repair: the mode that the caller or the Runner gives is the mode of the runs and of the build, and debug stays the
   default, as in `opp_repl`. Then a gate runs release in the editor again. Until that repair lands, a gate runs the
   release fingerprints in the image of the CI (`runs/fingerprints-in-ci-image.sh <label>`). **2026-11-26:** the
   repair is on the main of omnet-julia (`edb2181eb` and `11b9281ac`): each start verb has a `mode` keyword, and an
   untouched Runner runs each kind in its own mode. After a restart of the editor, a gate runs
   `run_fingerprint_tests!(project; mode = "release")` in the editor.
9. **Gate B.** Open the reviewer document, the moved values and the commits of the change in tabs. Ask the
   maintainer: "Do you approve the result of R<n>?" After the approval, mark the change done in this plan, write the
   repair commit into [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md), and commit both as
   `plan: change: R<n> is repaired`. The maintainer lands the change.

### 6.2 The steps

- [x] **Step 0. Set up and correct the list.** Done on 2026-11-24; item 3 ends in R2 (below).
  1. Make the worktree and the branch of D1. Copy the plan commit (D2). Run `opp_checkout_test_baselines` in the
     worktree. **Done 2026-11-24.** The two plan commits of `inet-julia` are `cf630c7310` and `f19249ad58` on the
     topic branch. `opp_checkout_test_baselines` is not on the PATH of this machine, so `statistics` and `media` are
     clones with `--reference-if-able` of the clones of the main checkout, at the pins `9a67a652ff` and `cd94c731e7`.
  2. In the editor, open the worktree as a project with `open_simulation_project!`, and build it in debug and release
     mode as tasks. **2026-11-24:** the debug build is done in 4 min 22 s. The first release build stopped after 0.4 s,
     because it started with the debug build and the makefiles did not exist yet; it runs again alone. Start the two
     modes of a new tree one after the other: they also share the generated message files.
  3. In the job copy of the CI, run `tools/prun.sh build-omnetpp`, fetch the topic branch into
     `inet-cpp-baseline-catch-up`, and run one statistical test of `examples/inet/bulktransfer` at master. It must
     pass with the pin of master. **2026-11-24:** `ghci-baseline-catch-up/inet` is at the head of the topic branch,
     with `statistics` and `media` at the pins of master; the build of OMNeT++ in the image runs as a task. The build of OMNeT++
     passed in release mode, and in debug mode for the landing of R1. The statistical test of `bulktransfer` moves
     to R2, the first change that moves statistics (2026-11-24, after the maintainer asked whether the set-up was done).
  4. Write the corrections of §2.4 and the closure of BD-40 into
     [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). **Done 2026-11-24** in C2, which also records BD-28
     as repaired by `d69fc0eaff`.
  5. Make the view of §9 and save its files. **Done 2026-11-24.**
  - **C1: `plan: add: repair the defects of the baseline catch-up that are new since v4.7.0 or easy, outside IEEE 802.11`.**
    This plan. No dependency.
  - **C2: `plan: change: the defects of the baseline catch-up after the check of 2026-11-24`.** The corrections of
    §2.4 and the closure of BD-40. Depends on C1.
- [x] **Step 1. R1: TCP comments (BD-5, BD-13, BD-16).** Landed on master on 2026-11-24 as `519e772c16`. Check: no fingerprint changes, and the module tests of the
  places pass. Until the revision of 2026-11-24, R1 also held BD-6 and BD-9; they are R20 and R21 now.
  - `tcp: comment: each comment is above its function, and no comment describes a removed function` (BD-5, BD-13,
    BD-16).
- [x] **Step 2. R2: the override timer (BD-21, BD-23).** Landed on master on 2026-11-25 as `54234c9502`,
  `8411e13607` and `4f05735a09` (§6.3, R2). Gate A decides the override interval: a separate interval in
  the range 0.1 s to 1.0 s of RFC 9293 section 3.8.6.2.1, or the RTO with a documented reason. Test: a sender holds a
  small segment, and the peer sends data at intervals shorter than the RTO with no change of the window; the held
  segment leaves when the override timer expires. Baselines: `examples/inet/bulktransfer` `inet_inet_2b`.
  - `tcp: fix: a segment that does not change the window keeps the override timer running` (BD-21).
  - `tcp: change: the override timeout of the sender SWS avoidance <decision of gate A>` (BD-23).
- [x] **Step 3. R3: no priority tag on an untagged port (BD-44).** Landed on master on 2026-11-26 as C9 `5ea3dcb616` and C10 `2138b73fc5`, with R4 and R5 (§6.3, R3 and R5). Test: a protocol test in `tests/protocol/vlan`
  with `VlanReqMapper` and `forwardPcp = true`; the frame of an untagged VLAN leaves with no tag. Gate A decides
  whether `examples/ethernet/vlan`, `showcases/ethernet/sharedcore`, `tests/module/lib/vlan-access-trunk.ini` and
  `tests/module/EthernetUnknownEtherType_1.test` keep `forwardPcp = false`.
  - `linklayer.vlan: fix: VlanReqMapper asks for no 802.1Q tag when the VLAN leaves untagged`.
- [x] **Step 4. R4: the constants of copper and aluminium (BD-49).** Landed on master on 2026-11-26 as C11 `b3757616e3`, with R3 and R5 (§6.3, R4 and R5). Test: a module test with a copper object and
  `DielectricObstacleLoss`; the factor is a number from 0 to 1 in debug mode.
  - `environment: fix: copper and aluminium have their real resistivity and a relative permittivity and permeability of 1`.
- [x] **Step 5. R5: Tahoe and Westwood at the third duplicate ACK (BD-8, BD-39).** Landed on master on 2026-11-26 as C12
  `9facdcab8b` and C13 `8a687bf056`, with the `statistics` commits `0f47b1d8b9` and `bbd9999454` (§6.3, R5). Test: after a loss and a go-back,
  one fast retransmit occurs in each window; ssthresh equals max(FlightSize/2, 2*SMSS) with cwnd larger than the
  receiver window. Baselines: `examples/inet/tcpclientserver` `inet-tahoe` and `inet-westwood`.
  - `tcp: fix: TcpTahoe takes ssthresh from FlightSize, as RFC 5681 equation (4) says` (BD-8).
  - `tcp: fix: TcpTahoe and TcpWestwood start one fast retransmit in each window (RFC 6582 section 6)` (BD-39).
- [x] **Step 6. R6: RACK starts the recovery at an ACK with data (BD-35).** Closed on 2026-11-26 with no change: BD-35
  does not hold as written, and BD-53 and BD-54 take the narrower faults, outside this plan (§6.3, R6). Test: in a two-way transfer, a loss that
  RACK finds starts the recovery at that ACK. Baselines: `examples/inet/bulktransfer` (check R1 of step 50 of the
  catch-up).
  - `tcp: fix: a loss that RACK marks at an ACK with data starts the recovery (RFC 8985 section 6.2)`.
- [x] **Step 7. R7: a window update is no duplicate ACK (BD-4).** Landed on master on 2026-11-27 as C14
  `e5e54f2661` (§6.3, R7). It moves no baseline. Test: a peer sends three ACKs with the same number
  and a larger window during a transfer; the sender does not start a fast retransmit. Baselines:
  `examples/inet/bulktransfer` `inet__inet`, `inet_inet_2a`, `inet_inet_2b`.
  - `tcp: fix: condition (e) of a duplicate ACK compares the window before its update (RFC 5681)`.
- [x] **Step 8. R8: the ECN-Echo at a cwnd of one MSS (BD-7).** Landed on master on 2026-11-27 as C15 `bf536e41bb`, with
  the `statistics` commit `593ba94baa` (§6.3, R8). Gate A decides the
  form of the hold of new data.
  Test: an ECN-Echo arrives at a cwnd of one MSS; no new segment leaves before the timer expires. Baselines:
  `examples/inet/dctcp` `TcpRenoIncast`.
  - `tcp: fix: at an ECN-Echo with a cwnd of one MSS, new data waits for the retransmission timer (RFC 3168 section 6.1.2)`.
- [x] **Step 9. R9: TcpReno starts no fast retransmit in the recovery of a timeout (BD-14).** Landed on master on
  2026-11-28 as C16 `bcf0735586` through the pull request #1508, with the `statistics` commit `afc1807da3` (§6.3, R9 and
  R10). Gate A on 2026-11-27 revised the step (§6.3, R9): the cause of BD-14 is the missing guard of RFC 6582 section 6, not the count of the bytes
  in flight, so R9 repairs BD-14 alone, and BD-19 and BD-20 leave R9 for an analysis of their own. Test: a timeout,
  then three duplicate ACKs during the go-back; no fast retransmit before the ACK covers more than recover. Baselines:
  `examples/inet/tcpwindowscale` `WS_enabled`.
  - `tcp: fix: TcpReno starts no fast retransmit in the recovery of a timeout (RFC 6582 section 6)`.
- [x] **Step 10. R10: a data segment of 1 byte gets a delayed ACK (BD-32).** Landed on master on 2026-11-28
  as C17 `2a2c1cdc28` through the pull request #1508, with the `statistics` commit `76f97c7fa4` (§6.3, R10). It
  moves 11 fingerprint runs and 9 statistical tests of Telnet examples. Test: with delayed ACKs, a segment of 1
  byte in an open window gets a delayed ACK, and a zero-window probe still gets its ACK at once.
  - `tcp: fix: a data segment of 1 byte in an open window gets a delayed ACK (RFC 9293 SHLD-18)`.
- [x] **Step 11. R11: the SYN is no acknowledged data (BD-15).** Landed on master on 2026-11-30 as C19 `04ef5ba63b` through the pull request #1516; gate B approved on
  2026-11-29 (§6.3, R11). It moves no stored result, and it lands before R15 when the maintainer asks. First check §2.4
  with a run of `tcpapp`
  `BurstyTraffic`. Test: on the passive side, cwnd after the ACK of the SYN-ACK with data equals the initial window.
  Baselines: none on master (the plan expected `examples/inet/tcpapp` `BurstyTraffic`, `RequestResponseTraffic`).
  - `tcp: fix: the ACK of the SYN-ACK does not grow cwnd by the SYN`.
- [x] **Step 12. R12: the compound queue counts the packets that enter (BD-24).** Landed on master on 2026-11-30 as C20 `e9b409eb00` through the pull request #1516, with
  the `statistics` commit `c8f363cc0f`; gate B approved on 2026-11-30 (§6.3, R12). It lands when the maintainer asks.
  It moves 41 statistical tests and no fingerprint. First check the cause of §2.4 with a
  run of `TraceFile-Udp`. If the run does not confirm it, the entry leaves this plan by a revision
  ([PLR-REVISION](../../doc/project/rule/planning.md#plr-revision)). Test: a queueing test of a compound queue whose
  `in` is connected to a submodule; `queueLength` is the count of the packets in it. Baselines: `netperfmeter`
  `TraceFile-Tcp`, `TraceFile-Sctp`, `TraceFile-Udp`, and the users of `RedDropperQueue`.
  - `queueing: fix: a compound queue counts the packets that enter through its input gate`.
- [x] **Step 13. R13: one recorder for each QUIC signal name (BD-41).** Landed on master on 2026-11-30 as C21 `adfd99ce3b` through the pull request #1524, with
  the `statistics` commit `0e445c8692`; gate B approved on 2026-11-30 (§6.3, R13), with the landing. It moves 1
  statistical test and no fingerprint. Test: the result file of
  `examples/quic/dplpmtud` `DecreasingPmtuWithoutPtb` has one vector of each name. Check also whether the comparison of
  opp_repl has the problem of duplicate rows, and record the answer.
  - `quic: fix: a statistic entry adds its result recorders once for each signal name`.
- [x] **Step 14. R14: the SYN-ACK of Linux for a repeated SYN (BD-17).** Landed on master on 2026-12-02 as C29 `2239744d72` through the pull request #1551: a parameter, with
  the SYN-ACK kept as the default by the decision of the maintainer on 2026-12-01 after the review of the direction
  (§6.3, R14; §6.4); it moves no result. Test: a repeated SYN in SYN_RCVD gets an ACK
  from `~Tcp` and a SYN-ACK from `~LinuxTcp`. Baselines: `examples/bgpv4/BgpAndOspfv3`,
  `examples/manetrouting/multiradio` `MultiRadio`.
  - `tcp: add: a parameter for the SYN-ACK of Linux for a repeated SYN, set by LinuxTcp` (no result moves).
  - `tcp: change: ~Tcp answers a repeated SYN in SYN_RCVD with an ACK (RFC 9293)` (results move).
- [x] **Step 15. R15: the slow-start limit of Linux (BD-18).** Landed on master on 2026-12-02 as C31 `6a44294ba4` through the pull request #1551: a parameter, with the limit kept
  as the default by the decision of the maintainer on 2026-12-01 (§6.3, R15); it moves no result. Test: a sender that the application limits, in slow
  start, for each value of the parameter. Baselines: the 42 tests of step 18 of the catch-up and `DcTcpIncast`.
  - `tcp: add: a parameter for the slow-start limit of Linux tcp_is_cwnd_limited(), set by LinuxTcp` (no result moves).
  - `tcp: change: the slow start of ~Tcp grows cwnd with no limit of Linux (RFC 5681)` (results move).
- [x] **Step 16. R16: the initial cwnd and ssthresh are recorded (BD-3).** Landed on master on 2026-11-30 as C22 `c1d5ede7d9` through the pull request #1524, with the
  `statistics` commit `e4bd529b61`; gate B approved on 2026-11-30 (§6.3, R16), with the landing together with R13. It
  moves 85 statistical tests and no fingerprint. Test: the first samples of the two vectors
  have the time of the establishment. Baselines: many statistical tests get new rows; the record lists them.
  - `tcp: fix: a connection records its initial cwnd and ssthresh`.
- [x] **Step 17. R17: the `unacked` vector during SACK recovery (BD-10).** Landed on master on 2026-12-01 as C23 `3e44feca76` through the pull request #1541, with the
  `statistics` commit `e07b15e02d`; gate B approved on 2026-11-30 (§6.3, R17), with the landing after #1524. It moves
  23 statistical tests and no fingerprint. Test: the vector changes at each send of
  the recovery. Baselines: `examples/inet/bulktransfer` `inet_inet_2b`.
  - `tcp: fix: the sends of the RFC 6675 recovery record unacked`.
- [x] **Step 18. R18: a random stream for each client of `shutdownrestart` (BD-36).** Landed on master on 2026-11-30 as C18 `dfc4f042f4` through the pull request #1516,
  with the `statistics` commit `44d06bde86`; gate B approved on 2026-11-29 (§6.3, R18). It lands when the maintainer
  asks. The mapping covers each client application of the example, and BD-55 takes the same fault in `nclients`.
  Check: the experiment of step 52
  of the catch-up again. Baselines: the tests of `examples/inet/shutdownrestart`, re-recorded once.
  - `examples: fix: each TelnetApp of shutdownrestart draws from its own random stream`.
- [x] **Step 19. R19: the deprecated alias parameters go (BD-34).** Landed on master on 2026-12-01 as C27 `0249caa2e1` and C28 `0f486ad30e` through the pull request #1548;
  gate B approved on 2026-12-01 (§6.3, R19), with the landing in a pull request of its own. It moves no stored result.
  A Sonnet subagent changes each use to
  `initialWindow = "rfc3390"` and `tcpEcnMode = "rfc3168"`; the assistant checks each file. Check: no use of the old
  names remains, and the fingerprints do not change.
  - `tests: change: the tests and examples use initialWindow and tcpEcnMode` (no result moves).
  - `tcp: remove: the parameters increasedIWEnabled and ecnWillingness` (D-120 of 2026-10-15).
- [x] **Step 20. R20: the lower limit of the ssthresh after a timeout (BD-6).** Landed on master on 2026-12-01 as C24 `5be047aed2` through the pull request #1546, with the
  `statistics` commit `8160a3491c`; gate B approved on 2026-12-01 (§6.3, R20), with the landing together with R22. It
  moves 8 fingerprint runs and 7 statistical tests. The first attempt, the commit
  `74882daa4e`, is the patch `patches/0020-*.patch` of the folder of D10. It moves 6 fingerprint runs (§6.3, R1). The cycle of §6.1 explains each moved value, writes a protocol test of the
  ssthresh after a timeout with the TS option on each segment, and re-records the fingerprints and the statistics.
  - `tcp: change: the ssthresh after a timeout takes the lower limit 2*SMSS with the effective MSS (RFC 5681)`.
- [x] **Step 21. R21: step (2) of RFC 6675 at SND.UNA (BD-9).** Landed on master on 2026-12-01 as C26 `1d91b3d965` through the pull request #1546; gate B approved on
  2026-12-01 (§6.3, R21), with the landing in the pull request #1546 together with R20 and R22. It moves no stored
  result. The first attempt, the commit `38958b1fb8`, is the
  patch `patches/0021-*.patch` of the folder of D10. It moved the run 0 of
  `examples/inet/shutdownrestart` `TCP`, whose Telnet segments are 1 byte long, until R18 gave each client its own
  random stream; since R18 it moves no stored result (§6.3, R21, corrected at gate A on 2026-12-01). The cycle of
  §6.1 explains the move and writes a protocol test with a segment of 1 byte at SND.UNA.
  - `tcp: fix: step (2) of RFC 6675 tests IsLost(HighACK + 1) at SND.UNA`.
- [x] **Step 22. R22: the ACK of a FIN that went alone ends a SACK recovery (BD-62).** Landed on master on 2026-12-01 as C25 `67e0ec8fed` through the pull request #1546;
  gate B approved on 2026-12-01 (§6.3, "A finding of R20"), with the landing together with R20. It moves no stored
  result. Added at gate A of R20 on
  2026-12-01 (§6.3, "A finding of R20"). The repair deletes the discard of `Rfc6675Recovery::stepA()`. Test:
  `Rfc6675FinAckedInRecovery.test`, which fails in a debug build before the repair. Baselines: none is expected to move;
  the image of the CI checks it.
  - `tcp: fix: the ACK of a lone FIN ends a SACK recovery without a failed assertion`.
- [x] **Step 23. R23: the congestion avoidance of `TcpCubic` for a flow that the application limits (BD-64).** Landed on master on 2026-12-02 as `40bb5d810d` through the pull request #1558, with the shift of the epoch by each idle period and each hold; gate B approved on 2026-12-02 (§6.3, R23); it moves no result. RFC 9438
  section 5.8: "CUBIC does not increase the congestion window if a flow is application limited". Test: a sender that
  the application limits, in congestion avoidance, keeps cwnd. Baselines: the runs of `TcpCubic` and of `LinuxTcp`.
- [x] **Step 24. R24: the congestion avoidance of the Reno family and a window that the sender does not use (BD-65).**
  Landed on master on 2026-12-02 as `3fb3df775e` through the pull request #1562, with the parameter
  `cwndLimitedCongestionAvoidance` and the statistics `8d309a29`; gate B approved on 2026-12-02 (§6.3, R24 and R25).
  The default and the parameter follow the decision of R15. Test: a sender that the receive window limits, in
  congestion avoidance, for each value. Baselines: the runs of `Tcp` with such senders.
- [x] **Step 25. R25: `cwndLimitedSlowStart` in `TcpTahoe`, `TcpWestwood` and `TcpVegas` (BD-66).** Landed on
  master on 2026-12-02 as `582513d358` through the pull request #1562, with both parameters and the statistics `65f8800f`; gate B approved on 2026-12-02 (§6.3, R24 and R25). Test: the slow start
  of each with a sender that the application limits. Baselines: the runs of these algorithms.
- [x] **Step 26. R26: the role of `LegacyTcp` (BD-67).** Landed on master on 2026-12-02 as `23e2f2b622` through the pull request #1551 (§6.3, R26 and R27): the maintainer
  chose the old values of the changed defaults; the header says it. It moves no result. The maintainer chooses: the defaults of INET 4.7, or the old
  value of each changed default; the header of `LegacyTcp.ned` says it. Baselines: the module tests, which select it.
- [x] **Step 27. R27: the citation of RFC 6582 (BD-68).** Landed on master on 2026-12-02 as `40c9ac6c79` through the pull request #1551 (§6.3, R26 and R27). Section 4 and step 4 of section 3.2 in place of section 6, in
  the code comments, the tests, the reviewer documents and the release notes of R5 and R9. No result moves.
- [x] **Step 28. R28: the first `ssthresh` sample, and each change of ssthresh (BD-69, BD-70).** Landed on master on 2026-12-02 as `603f390519` through the pull request #1558, with the statistics `a70dcd94`; gate B approved on 2026-12-02 (§6.3, R28). What a connection records while ssthresh is the
  "infinite" initial value. Baselines: the 85 statistical tests of R16.
- [x] **Step 29. Close.** Done on 2026-12-02: the summary above, and the move to `plan/done/`. Write the summary of the changes and the closed entries at the top of this plan. Move it to
  `plan/done/`.
  - **C(last): `plan: location: move the plan of the defect repairs of the baseline catch-up to done`.**

Each commit of steps 1 to 19 carries `Plan: plan/pending/baseline-catch-up-defect-repairs.md` and a `Change:` trailer
of [classification.md](../../doc/project/rule/classification.md). The subjects above are proposals; step 3 of §6.1
fixes them.

### 6.3 The prepared commit entries

Step 3 of §6.1 writes the entries of each change here before its gate A.

#### R1: TCP comments and code without effect (BD-5, BD-13, BD-16, BD-6, BD-9), prepared 2026-11-24

**Re-check.** No commit from `bc39ec7571` to master `d8a58564ee` changes `src/inet/transportlayer/tcp`. The five
places are as §2.2 says.

**The fault.** No test can fail for BD-5, BD-13 and BD-16, because they are comments. BD-6 and BD-9 give the same
results as their repairs, by the text of the entries. So step 2 of §6.1 has no failing test for R1. The check is that
no fingerprint and no module test changes.

**A risk found in the preparation.** BD-6 changes the lower limit of the ssthresh after a timeout from `2 * snd_mss` to
`2 * snd_effmss`. Since `5118cd85ec` a connection with timestamps sends the TS option on each segment, so `snd_effmss`
is 12 bytes less than `snd_mss` there. RFC 5681 section 2 defines SMSS without the TCP options, so `snd_effmss` is the
correct value, but the limit binds only when FlightSize/2 is below 2*SMSS, and then results can move. If a fingerprint
moves at C4, BD-6 leaves R1 and becomes a change of its own with its re-record, by a revision of this plan.

**Commits.** [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol) does not apply: no commit changes
a protocol behavior, and C4 leaves R1 if it does.

- **C3: `tcp: comment: each comment is above its function, and no comment describes a removed function`** (BD-5,
  BD-13, BD-16). `TcpConnection.h`: the comment "Utility: update window information (snd_wnd, snd_wl1, snd_wl2)"
  moves from above the comment of `getFlightSize()` to above `updateWndInfo()`. `TcpReno.h`: delete the 4 lines of the
  comment of the removed `isInFastRecovery()` above `public:`. `Rfc5681CongestionControl.cc:100`: the comment says that
  a timeout sets cwnd to 1 SMSS (RFC 5681 section 3.1) and the reaction to an ECN-Echo can leave it at 1 SMSS, so the
  division needs no guard against a small cwnd, only against 0. `Change: src.transportlayer.tcp | comment | - |
  baseline-catch-up-defect-repairs`.
- **C4: `tcp: refactor: the ssthresh after a timeout comes from calculateSsthresh() with the effective MSS`** (BD-6).
  `TcpClassicAlgorithmBase::calculateSsthreshForRto()` returns `calculateSsthresh(state->snd_max - state->snd_una)`,
  as `TcpCubic` does with its own count. `Change: src.transportlayer.tcp | refactor | - |
  baseline-catch-up-defect-repairs`.
- **C5: `tcp: refactor: step (2) of RFC 6675 tests IsLost(HighACK + 1) at SND.UNA`** (BD-9).
  `Rfc6675Recovery.cc:332` tests `isLost(state->snd_una)`, and its comment names HighACK + 1 as SND.UNA. `Change:
  src.transportlayer.tcp | refactor | - | baseline-catch-up-defect-repairs`.

**Checks.** Build debug and release. Run the module tests of the places in debug mode: `tcp_rto_cwnd_1`,
`tcp_fastrexmit_rto_1`, `tcp_algorithm_reno`, `tcp_algorithm_newreno`, `tcp_sack_1` to `tcp_sack_8`,
`tcp_sack_old_ack_1` and `tcp_limited_transmit_sack_1`. Run all 5784 stored fingerprints in release mode once at the
base and once after C5, as two task groups of the editor; both must pass. A run of the fingerprints after each commit
is not necessary: if the run after C5 moves, the runs of C3 and C4 alone find the commit.

**Gate A** approved by the maintainer on 2026-11-24 ("yes to both": the design, and the two fingerprint runs).

**Result of the checks (2026-11-24).** The commits are C3 `6f3eb8a25c`, C4 `74882daa4e` and C5 `38958b1fb8`.

- The 14 module tests pass in debug mode.
- The fingerprints in the editor, release mode, default features of the worktree: the base gives 1776 PASS, 1 expected
  ERROR and 70 ERROR; after C5, 1769 PASS, 7 FAIL, 1 expected ERROR and the same 70 ERROR. The 70 runs need the
  features `TcpLwip` and `VoipStream`, which the worktree did not enable and the CI enables; they can not start here.
  The 1847 runs check the 5784 stored fingerprints.
- Two runs of the 11 configurations of the 7 failures find the cause. Without C4, only `examples/inet/shutdownrestart`
  `TCP` run 0 fails. Without C5, the other 6 fail: `examples/inet/bulktransfer` `inet__inet`, `inet_inet_2a` and
  `inet_inet_2b`, `examples/inet/nclients/filetransfer.ini` `Filetransfer` run 0, and `examples/inet/tcpclientserver`
  `inet-newreno` and `inet-reno` run 6. So C4 (BD-6) moves 6 runs and C5 (BD-9) moves 1 run. C3 moves none.
- BD-6 moves results as the risk of the preparation said. BD-9 moves results in the case that the message of C5 names:
  `shutdownrestart` sends Telnet keystrokes, segments of 1 byte, and then `isLost(snd_una + 1)` and `isLost(snd_una)`
  count different SACKed bytes. The entry of BD-9 said that the results are the same; that is wrong for segments of 1
  byte.
- A stop of the task of `tools/prun.sh` stopped the client of podman, but not its container; `podman stop` stopped it.

**Revision ([PLR-REVISION](../../doc/project/rule/planning.md#plr-revision)), approved by the maintainer on 2026-11-24** ("yes, run only release fingerprint tests, they are faster and debug tests is enough when landing").
R1 keeps only C3 (BD-5, BD-13, BD-16) and moves no result. BD-6 and BD-9 leave R1 and become the changes R20 and R21,
each with the whole cycle of §6.1: the attribution of each moved fingerprint and statistic to the mechanism, the
re-record in the image of the CI, and a protocol test and its reviewer document, because each changes a protocol
behavior. C4 and C5 left the branch on the same day, so that R1 lands alone; they are the patches `patches/0020-*.patch` and
`patches/0021-*.patch` of the folder of D10, the first attempts of R20 and R21.

**The check of the gate (2026-11-24).** In the image of the CI, with all features, release mode, at C3
`6f3eb8a25c`: 1847 runs, 1846 PASS and 1 ERROR that a marker declares as expected (`tests/fingerprint`
`ethernet-nonstandardspeed.ini`, 5 Gbit/s half duplex), in 2 min 24 s. The log is `runs/r1-c3/` of the folder of
D10. The debug mode of the job copy needs a debug build of OMNeT++ first (`MODE=debug tools/prun.sh
build-omnetpp`); it runs at the landing.

**The mechanical gates (2026-11-24)**, at C3 in the job copy, with the base `d8a58564ee`: `check-pull-request.sh`,
`check-source-seals.sh` and `check-architecture.sh src/inet/transportlayer/tcp` pass. `check-naming.sh` reports 24
violations and `check-interfaces.sh` 16 classes; master `d8a58564ee` gives the same 24 and the same 16, all of the whole
repository (folder names such as `tcp_common` and `flavours`, icon files, `site.yml`). The part of `check-naming.sh`
for the changed files passes. So R1 adds no violation. R1 is no protocol change, so it has no protocol test and no
reviewer document ([TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol)), and it moves no
baseline.

**Gate B** approved by the maintainer on 2026-11-24 ("yes"). The debug fingerprints of the landing run in the image
of the CI at `4e65771abb`, whose sources equal C3. Result: 1847 runs, 1846 PASS and 1 expected ERROR, in 12 min 28 s
(`runs/r1-landing/` of the folder of D10). R1 is ready to land.

**Landing (2026-11-24).** The maintainer said: "land it and continue". Master had moved to `ad34cc37dc` with 25
commits of other work (IPv6 Neighbor Discovery, 802.11 Block Ack, BD-31), none in `src/inet/transportlayer/tcp`. The
branch was rebased onto it with no conflict. C3 is the same patch, and it changes no compiled token, so the
fingerprint results of C3 hold on the new base. `check-pull-request.sh` passes on the rebased series. Master moves
to the head of the branch by a fast-forward.

#### R2: the override timer of the sender SWS avoidance (BD-21, BD-23), prepared 2026-11-24

**Re-check.** Master `08e3648c36` changes no TCP file after `d8a58564ee`. `TcpAlgorithmBase::processWindowUpdate()`
(`TcpAlgorithmBase.cc:1006-1026`) still treats each segment with SEG.ACK = SND.UNA, an open window and nothing in
flight as a window update: it cancels the persist timer, and `sendData()` starts it again with a full RTO
(`:724-729`, `startPersistTimer()` at `:751-757`). The persist timer has two roles: the zero-window probe of RFC 9293
section 3.8.6.1, and the override timeout of rule (4) of section 3.8.6.2.1 (`processPersistTimer()`, `:503-513`).

**The fault, shown.** The new module test `tests/module/tcp_sws_4.test` has the setup of `tcp_sws_2.test`, and the
server also sends 100 bytes every 0.3 s with the same window of 500 bytes. In debug mode on `08e3648c36` it fails:
the client holds 500 bytes from 1.207 s, each segment of the server cancels and starts the timer again ("The window
update opens the window: cancelling the PERSIST timer"), and the 500 bytes leave only at 5.053 s, one RTO after the
last segment of the server at 4.051 s. `tcp_sws_2.test` passes as the control. A server that never stops sending
holds the data for ever, as in `examples/inet/bulktransfer` `inet_inet_2b` (BD-21).

**Design questions for gate A.**

1. *How the override timer survives a segment that updates no window (BD-21).* (A) The persist timer gets its role
   when it starts: the override role when the window is open, the probe role when it is zero. `processWindowUpdate()`
   cancels the timer only in the probe role; in the override role it lets `sendData()` decide, and stops the timer
   when the held data leaves. (B) The connection keeps the window of the segment before this one, and
   `processWindowUpdate()` acts only when the window changed; R7 (BD-4) needs the same value. The assistant
   recommends (A): it stays in the algorithm and changes no processing of the connection; R7 makes its own choice.
2. *The override interval (BD-23).* RFC 9293: "The override timeout should be in the range 0.1 - 1.0 seconds." Now it
   is the RTO, at least 1 s in `~Tcp` and growing with the RTO. (i) The RTO, held in the range 0.1 s to 1.0 s, in
   both `~Tcp` and `~LinuxTcp`. (ii) The same in `~Tcp`, and a new parameter that keeps the RTO, set by `~LinuxTcp`,
   because Linux sends such a segment from its probe timer, whose interval is the RTO (`tcp_probe_timer()`), D7.
   The assistant recommends (ii), by rule 6 of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) §2.

**Commits** (with the recommended answers).

- **C6: `tcp: fix: a segment that updates no window keeps the override timer of the SWS avoidance running`** (BD-21).
  `TcpAlgorithmBase.cc`, and a state field for the role of the persist timer. Protocol gap: RFC 9293 section
  3.8.6.2.1, rule (4), asks for a timeout that forces the transmission; the restart at each segment of the peer
  prevents it. Tests: `tests/module/tcp_sws_4.test` (new, fails before C6), and the new protocol test
  `tests/protocol/tcp/rfc/Rfc9293SwsOverrideTimeout.test` with three cases: a hold with no traffic of the peer (the
  override expires), a hold while the peer sends data with the same window (the override expires at the same time),
  and a window update that opens the window to a full segment (the held data leaves at once). Expected before C6:
  the second case fails, as `tcp_sws_4.test` does. Reviewer document: `tests/protocol/tcp/sws-override-timer.md`.
- **C7: `tcp: add: a parameter for the override timeout of Linux, the RTO, set by LinuxTcp`** (BD-23). `Tcp.ned`,
  `LinuxTcp.ned`, the read of the parameter; no result moves, because `~Tcp` still uses the RTO here.
- **C8: `tcp: change: the override timeout of the sender SWS avoidance is the RTO held in 0.1 s to 1.0 s (RFC 9293)`**
  (BD-23). `startPersistTimer()` in the override role. The protocol test gets a fourth case: with an RTO above 1 s,
  the override comes after 1.0 s in `~Tcp` and after the RTO in `~LinuxTcp`. Whatsnew entries for C6 and C8.

**Expected baselines.** `examples/inet/bulktransfer` `inet_inet_2b`, whose flow from the server to client1 stops at
11.27 s on master, and each TCP run with held data and peer traffic (C6) or with an RTO above 1 s while data is held
(C8). The runs of the gate find them. Each moved value gets its line of attribution, and the re-record runs in the
image of the CI (D6).

**Checks.** The module tests `tcp_sws_1` to `tcp_sws_4` and `tcp_persist_*`, the new protocol test and
`tests/protocol/tcp/parameter/send/TcpMaxPersistTimeout*.test`, in debug mode; all fingerprints in release mode in the
editor; the statistical tests of the moved folders in the image of the CI.

**Gate A** approved by the maintainer on 2026-11-24 ("both agreed"): (A) and (ii).

**State (2026-11-24).** C6 is written, not committed: the field `persistOverride` of `TcpAlgorithmBaseState.msg`,
set by `startPersistTimer()`, cleared when the timer becomes a zero-window probe; `processWindowUpdate()` cancels only
a probe timer, and stops an override timer when the held data left. The 12 module tests `tcp_sws_1` to `tcp_sws_4`,
`tcp_persist_*`, `tcp_window_update_read_1` and `tcp_wnd_update_data_1` pass in debug mode; `tcp_sws_4` failed before
C6. The three protocol tests `Rfc9293SwsOverride`, `Rfc9293SwsOverridePeerData` and `Rfc9293SwsOverrideWindowUpdate`
are written, but the editor can not run protocol tests on this branch: `inet.opp` of master names the defaults of the
protocol runner `suite_folders`, `lib_folder` and `lib_name`, and the runner of omnet-julia takes `suite_per_subfolder`,
`library_folder` and `library_name`. The commit `4d3705af84` of `inet-julia` renames them; it is not on master, and
the editor reads the description of a project only when it opens the project. The worktree has all features except
the two OSG features, because the OMNeT++ of this machine has no OSG.

**The runner of the protocol tests (2026-11-24).** The keys of master are right: they are the keywords of
`get_opp_test_tasks` of `opp_repl` (`opp_repl/test/opp.py:212`), which the workflow "Test: protocol" reads, and the
message of `4d3705af84` was wrong in that point. The maintainer approved a repair of the editor in place of a change of
INET ("yes"): omnet-julia `0d35ce9a6`, on `main` and pushed on 2026-11-24, translates the three names of `opp_repl` in
`get_kind_opp_test_tasks`, with a test of a description as INET master writes it. Its checks, the smaller set that the
maintainer chose ("the smaller set"): `OmnetLegacyTest test_legacy` and `OmnetIdeTest test_ide`, 160 parts, 6242 pass,
0 fail, 0 error, 134 marked broken. `4d3705af84` left `inet-julia`, and its three plan commits above it were written
again. The running editor needs a restart to load `0d35ce9a6`; then the protocol tests of R2 run in it.

**The protocol tests and C6 (2026-11-25).** After the restart, the editor runs the protocol tests of the branch. The
first run, on the code of master, found three faults of the tests, not of master:

- The TS option takes 12 bytes of each segment, so a full segment holds 988 bytes, and a window of 3500 bytes left
  536 bytes after three segments, not 500. The window is now 3464 bytes: 3 × 988 + 500.
- The steps of a `ProtocolTest` run in order, and an `act` step waits for its time. So in
  `Rfc9293SwsOverridePeerData` the check of the window waited for the last send of host2 at 2.45 s, and the test
  passed on master. The guard "no held data" now runs with `meanwhile(never(...))`, host2 sends at 0.35 s, 0.65 s and
  0.95 s after the check of the window, and the held data must leave before 1.3 s. With the fault, it leaves at
  about 1.95 s, one RTO after the last segment of host2.
- `windowUpdateAfterRead` is `false` by default, so the read of host2 in `Rfc9293SwsOverrideWindowUpdate` sent no
  window update. The test sets it, and its read comes after the checks of the hold.

The protocol test of C6 above is three files, not one file with three cases. On the code of master in
debug mode, `Rfc9293SwsOverridePeerData` fails at the held data and the other two pass; with C6, all three pass. The
40 protocol tests of the send parameters, of `TcpWindow*` of the receive parameters, of the RFC 9293 tests of the
window and of Nagle give 34 PASS and 6 that can not run here: the Nagle tests of `linux/` and `packetdrill/` need
`inet_run_packetdrill` on the `PATH`, which the runner of the editor does not set, and then `inet-gpl`, which this
machine does not have, so they skip. C6 was committed then; its reviewer document and its whatsnew entry came into
it by fixups after the runs of the gate (§6.1, step 6), and the series below gives its final hash.

**C7 and C8 (2026-11-25).** The parameter is `swsOverrideAfterRto`, the name of gate A: `default(false)` in
`Tcp.ned` under the Linux behaviors of "sending data", with an item in the header text, and `default(true)` in
`LinuxTcp.ned` (D7). `LegacyTcp` sets no value, because it sets only the old values of parameters that existed
before. `TcpAlgorithm::initializeAlgorithm()` reads it. Facts and decisions of the implementation:

- The catalog check (`tests/protocol/tcp/parameter/check_catalog.py`) stops a default of a preset that no row names,
  so C7 needs a row and a parameter test of the class of `LinuxTcp`. C7 adds the class `linux`
  (`TcpSwsOverrideAfterRtoLinux.test`, an RTO of 2 s: the data leaves after 2 s), which passes before and after C8.
  C8 adds the classes `rfc-upper` (an RTO of 2 s: the data leaves after 1.0 s) and `rfc-lower` (an RTO of 10 ms: the
  data leaves after 0.1 s). These two parameter tests are the fourth case of the protocol test of C8 above; with the
  code of C7 both fail, with C8 both pass. The catalog has 117 parameters and 342 rows.
- In C7 the value `false` still gives the RTO, so the NED comment of C7 describes the behavior that C8 gives it. The
  message of C7 says so.
- C8 changes only `startPersistTimer()`: in the override role and with `false`, the interval is the RTO held in
  0.1 s to 1.0 s, and then at most `maxPersistTimeout`. The interval of a zero-window probe does not change. With
  the defaults of `~Tcp` the RTO is at least 1 s, so the override is 1.0 s; a result moves only where data is held
  while the RTO is above 1 s.
- Each commit carries its own whatsnew entry, as [doc/whatsnew/README.md](../../doc/whatsnew/README.md) asks
  (TR-SHIP-WITH): C6 `fixes/tcp-sws-override-peer-segments.txt`, C8
  `incompatible/tcp-sws-override-interval.txt`, which also names the parameter of C7.
- Debug mode, with C8: the 11 protocol tests of the override, of the parameter, of `TcpMaxPersistTimeout*` and of
  `TcpZeroWindowProbe*` pass, and the 11 module tests `tcp_sws_*`, `tcp_persist_*`, `tcp_window_update_read_1` and
  `tcp_wnd_update_data_1` pass.
- A start of a test verb of the editor, such as `run_protocol_tests!`, opens the page of its group in a tab, although
  the assistant guide says that a start opens no tab: `evaluate_operation(editor, ::StartLegacyTasksOperation)` of
  omnet-julia opens it for a press of Run, and the verbs use the same operation. The assistant closes such a tab after
  each start (the maintainer, 2026-11-25: "it's enough if the runs appear in the plan specific explorer").
- The first run of all fingerprints at C8 gave 1836 PASS and no FAIL, but it did not check the repair: the step
  "building inet" of `run_fingerprint_tests!` reported DONE and built nothing in release mode, so the runs used
  `src/libINET.so` of 2026-11-24 17:26, and `out/clang-release` did not exist. A gate therefore builds the release mode
  first with `build_simulation_project!(project; mode = "release")`, checks that `src/libINET.so` holds the change, and
  starts the fingerprints with `build = false`. **Correction (2026-11-25):** the step built the debug mode, which the
  runs use, so it built correctly; the release library was not what the runs loaded (§6.1, step 8). omnet-julia now
  names the mode in the step: "building inet in debug mode".

**The review of R2 against the RFC (2026-11-25, D9).** The `simulation-domain-expert` agent read C6 to C8. Its
findings:

- Defect, repaired: when the window closes while the override timer runs, the timer kept what was left of the
  override, so the first probe came early, against SHLD-29 ("send the first zero-window probe when a zero window has
  existed for the retransmission timeout period"); with C8 the clamped interval also became the base of the probe
  backoff. C6 now adds `restartOverrideTimerAsProbe()` too: at a zero window, an override timer
  starts again in the probe role. The new protocol test `Rfc9293SwsOverrideZeroWindow.test` shrinks the window of host2
  to 0 at 0.5 s with a tap; before the fix the first probe came at 1.2 s, with it at 2.5 s, one RTO later. With the fix,
  the 14 protocol tests of the override, of the parameter, of `TcpMaxPersistTimeout*`, of `TcpZeroWindowProbe*` and of
  `Rfc9293ShrunkWindow*` and the 11 module tests pass in debug mode.
- Correct: the start, the keep and the stop of the override timer; the reading of "0.1 - 1.0 seconds"; the interval of
  `~LinuxTcp`; no interaction with Nagle, the delayed ACK or the loss recovery.
- Limit, recorded in the reviewer document: by the memory of the reviewer, Linux restarts its probe timer at a pure ACK
  that leaves the head of the queue outside the window (`tcp_ack_probe()`), but not at the in-order data segment of
  BD-21; `~LinuxTcp` never restarts it.
- Two older faults, not part of R2, for the maintainer to decide: (1) data that TCP_CORK holds below one segment, with
  a window below it, waits as long as the cork stays set, because the expiry of the override does not bypass the hold
  of the cork, and the cork timer starts again; Linux `tcp_write_wakeup()` ignores the cork. (2) A retransmission
  timer that runs with nothing in flight (the ECN case of `processRexmitTimer()`) blocks the start of the override
  timer, so held data can wait one RTO more.

**The author of the commits (2026-11-25).** The maintainer: "please use levy@omnetpp.org author for all inet-cpp git
commits now and also in the future. I don't want the projectured user to be used there". Each INET repository of the
workspace, with its `statistics` and `media` clones, has the local `user.name` "Levente Meszaros" and `user.email`
`levy@omnetpp.org`, the form of the commits of levy on master. The ten unpushed commits of the topic branch were
made again with `git commit-tree`, with the same trees, messages and dates, so the worktree did not change during the
fingerprint run.

**The results of R2 (2026-11-25).** No recorded result moves, so R2 re-records nothing.

- The release library holds C6 to C8 (`build_simulation_project!` in release mode, then a check of `src/libINET.so`).
  All 1847 stored fingerprint runs in the editor, with all features but OSG: 1836 PASS, the 1 ERROR that a marker
  declares, and the 10 runs of `showcases/visualizer/osg` that a build without OSG can not start. These runs were in
  **debug** mode, not release (§6.1, step 8, correction). The release fingerprints of R2 ran after the landing, on
  the sources of master `7f7f77a00f` in the image of the CI: 1847 runs, 1846 PASS and 1 expected ERROR, in 1 min 41 s
  (`runs/r2-landed-release/` of the folder of D10).
- All statistical tests in the image of the CI (`tools/prun.sh` of the job copy, at the head of the series, against
  the pins of master `statistics` `76d45e4e68` and `media` `2ab7ae005b`, which the job copy fetched for this run):
  945 TOTAL, 934 PASS, 11 SKIP (expected), 0 unexpected; the logs are `evidence/runs/28413967e9/` of the job copy.
- The entry BD-21 found the fault in `examples/inet/bulktransfer` `inet_inet_2b` at step 30 of the catch-up, with
  3223 starts of the persist timer. A debug run of that configuration at the head of the series starts the persist
  timer 0 times: master no longer holds data there, and the series touches no condition of a hold. The "Expected
  baselines" of the preparation above were therefore wrong; the protocol tests are the only check of the case.
- The fixups are squashed. The series of R2 is C6 `0cb5166482`, the plan commit `5627d82b0b`, C7 `7e0fd12257` and C8
  `31c275f882`. The trailers of C6 and C8 name the obligations `test whatsnew`, and their messages say that no
  stored fingerprint changes. The reviewer document is `tests/protocol/tcp/sws-override-timer.md`.
- The gates of "Before every push", with the base `master` `08e3648c36`: `check-architecture.sh
  src/inet/transportlayer/tcp`, `check-pull-request.sh`, `check-source-seals.sh` and `check-baseline-attribution.sh
  plan` ("No commit of the series moves a pin over a result or a fingerprint value") pass. `check-naming.sh` reports 24
  violations and `check-interfaces.sh` 16 classes; a worktree of `master` gives the same 24 and 16, all of the whole
  repository, so R2 adds none. `whatsnew.py check` and `check_catalog.py` pass, and no link of the new files is broken.

**Gate B** approved by the maintainer on 2026-11-25 ("yes to all of your questions"). The same answer decides two
more things:

- The two older faults of the review become the entries BD-51 (TCP_CORK) and BD-52 (a retransmission timer with
  nothing in flight) of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). Both are new since v4.7.0, so
  they meet the criterion of this plan, but they stay outside its scope until a revision
  ([PLR-REVISION](../../doc/project/rule/planning.md#plr-revision)) takes them.
- The two faults of omnet-julia above are repaired in a separate change of omnet-julia: a start of a test verb opens
  a tab, and the build step of `run_fingerprint_tests!` builds nothing in release mode.

The repair commits of BD-21 and BD-23 are in the defect list. The gate B of R1 left out the repair commit of BD-5,
BD-13 and BD-16 (`519e772c16`); it is in the list now too. Next: the debug fingerprints of the landing in the image
of the CI, then the landing.

**The debug fingerprints of the landing (2026-11-25).** Master had moved to `b029add207` with 30 commits of other
work. None of them changes `src/inet/transportlayer/tcp`, but they re-record 36 values of
`tests/fingerprint/store.json`. So the check ran on the series rebased onto that master, as a detached head
`53ea79b3fd` of the job copy of the CI, with no conflict; the topic branch did not change. In debug mode with all
features: 1847 runs, 1846 PASS and 1 ERROR that a marker declares as expected, in 7 min 10 s (`runs/r2-landing/` of
the folder of D10). R2 is ready to land.

**Landing (2026-11-25).** The maintainer said: "land R2, master moved". Master had moved to `d88ae6c573` with 4
commits of IEEE 802.11 work (BD-27 and BD-43), none in `src/inet/transportlayer/tcp`. They re-record 42 values of
`tests/fingerprint/store.json`, move the pins of `statistics` and `media`, and change §3 and BD-27 of
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). The branch was rebased onto it with no conflict: C6 is
`54234c9502`, C7 `8411e13607` and C8 `4f05735a09`. `check-pull-request.sh --base origin/master` (0 violations) and
`check-baseline-attribution.sh plan` pass on the rebased series. The debug fingerprints ran again on its head in the
image of the CI, because the new values of IEEE 802.11 can reach TCP: 1847 runs, 1846 PASS and 1 expected ERROR, in
11 min 48 s (`runs/r2-landing-2/` of the folder of D10). Master moves to the head of the branch by a fast-forward. The
plan commits of R3 to R5 land with it; their tests are not committed yet.

#### R3: no priority tag on an untagged port (BD-44), prepared 2026-11-25

**Re-check.** Master `b029add207` (2026-11-25) changes no file of `src/inet/linklayer/vlan`, of the 802.1Q layer, of
`PacketDirectionReverser` or of the four configurations of step 3 after `08e3648c36`. `VlanReqMapper::processPacket()`
(`VlanReqMapper.cc:44-63`) still removes the `VlanReq` when the map of the port sends the VLAN untagged (-1), and then
requests the 802.1Q encapsulation when a `PcpReq` is present (`:61`). `PacketDirectionReverser` forwards the PCP by
default. `Ieee8021adPolicy` (from `6ccb36a0b8`) removes the `PcpReq` and the `DropEligibleReq` on an untagged port and
requests no encapsulation (`Ieee8021adPolicy.cc:286-297`). `VlanPolicyLayer` still uses `VlanReqMapper` by default
(`VlanPolicyLayer.ned:53`). Since `835ec66add`, the provider bridging example uses `Ieee8021adPolicy` and sets no
`forwardPcp`, so the shared core showcase (`FiltersAndMappers`) is the only example with the case.

**The fault, shown.** The new protocol test `tests/protocol/vlan/Ieee8021qVlanReqMapperUntaggedNoPriorityTag.test` is
`Ieee8021qUntaggedSetNoPriorityTag.test` with the default policy `VlanPolicyLayer` on the bridge in place of
`Ieee8021adPolicy`. In debug mode on the branch, whose VLAN code is that of master, it fails: b sends the frame of
VLAN 10 on the access port with a C-tag, and a1, which has no 802.1Q layer, stops with "Unknown protocol: protocolId =
32, protocolName = ieee8021qctag" at 0.10002538 s. The other four tests of `tests/protocol/vlan` pass.

**Design questions for gate A.** Revised on 2026-11-25, after the maintainer asked for the more correct, more generic,
more standard-conformant and more lasting form.

INET keeps two kinds of priority on a frame. `UserPriorityReq` is the priority of the frame, the priority parameter of
the EISS (IEEE 802.1Q-2018 6.9): the tag checker sets the user priority from the PCP of a received tag
(`Ieee8021qTagEpdHeaderChecker.cc:52`, 6.9.1 h), and the direction reverser forwards it always, whatever `forwardPcp`
says (`PacketDirectionReverser.cc:99-100`). `PcpReq` and `DropEligibleReq` of a tag type ask for the fields of the
tag of that type: the inserter takes the PCP from `PcpReq`, and else from the user priority
(`mapUserPriorityReqToPcpReq()`), and removes the request when it writes the tag. So `forwardPcp = true` only copies
the PCP of the received tag as a request for the same tag at the egress.

1. *The form of the repair.* (A) `VlanReqMapper` requests no 802.1Q encapsulation when its map sends the VLAN of the
   frame untagged, and keeps the `PcpReq`. (B) It requests no encapsulation and removes all the requests of that tag
   type: the `VlanReq`, the `PcpReq` and the `DropEligibleReq`, as `Ieee8021adPolicy::processSentPacket()` does
   (`Ieee8021adPolicy.cc:286-297`). The assistant recommends (B), in place of its first answer (A):
   - It is more correct: a frame that leaves untagged has no tag, so a request for the fields of that tag has no
     object. The priority of the frame stays as `UserPriorityReq`, the parameter that 6.9.2 passes down unchanged.
   - It is more generic: one rule for an untagged egress, "no tag, and no request for that tag", in both VLAN
     policies of INET, for the C-tag and the S-tag.
   - It lasts: a later module that reads a `PcpReq` finds one only on a frame that carries the tag, so it can not
     take it for a tag that exists.
   - The first answer (A) rested on the wrong reading that the `PcpReq` is the only carrier of the priority.
   `PcpTrafficClassClassifier` reads only `PcpReq` and `PcpInd`, not `UserPriorityReq`, so on an untagged egress it
   gives no class from the priority, with (B) as today with `forwardPcp = false`. Whether the classifier must fall
   back to the user priority (8.6.6) is outside R3.
2. *The four configurations with `forwardPcp = false`:* `examples/ethernet/vlan/omnetpp.ini:44`,
   `showcases/ethernet/sharedcore/omnetpp.ini:124-128` (with a comment that describes the fault),
   `tests/module/lib/vlan-access-trunk.ini:55` and `tests/module/EthernetUnknownEtherType_1.test:209`. Each one exists
   only to avoid BD-44. (i) All four keep the setting, and only the comment of the showcase changes. (ii) The setting
   goes from all four, so every one runs the default, which the repair makes correct. The assistant recommends (ii),
   in place of its first answer, which kept the two module tests: without the setting, the module tests of
   `vlan-access-trunk.ini`, whose hosts have no 802.1Q layer behind access ports, check the repair too, and no
   setting hides a later return of the fault. A fifth setting stays: `forwardPcp = false` in
   `tests/module/Ieee8021qTagEpd_stacked_2.test:162` is no workaround; that test checks that forwarded tags take their
   PCP from the user priority.

**Commits** (with the recommended answers).

- **C9: `linklayer.vlan: fix: VlanReqMapper sends a frame untagged, with no request for the tag, when its VLAN leaves
  untagged`** (BD-44). `VlanReqMapper.cc`, `processPacket()`. The items of
  [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol):
  1. Requirement: IEEE 802.1Q-2018 8.8.2 (the untagged set), with 8.6.4 and 6.9.1 h and 6.9.2. Bug: a priority tag
     (VLAN ID 0) on a port whose untagged set holds the VLAN of the frame. Evidence: the test above, and the
     experiments E1 of steps 78 and 79 of the catch-up.
  2. Existing tests: `Ieee8021qUntaggedSetNoPriorityTag.test` covers `Ieee8021adPolicy` only. No test covers
     `VlanReqMapper` with a PCP request on an untagged port: the module tests of `vlan-access-trunk.ini` set
     `forwardPcp = false`.
  3. New: `tests/protocol/vlan/Ieee8021qVlanReqMapperUntaggedNoPriorityTag.test`, one case.
  4. Initial state: bridge b with `VlanPolicyLayer`, eth0 an access port of VLAN 10, eth1 a trunk of VLAN 10,
     `forwardPcp` at its default `true`. Stimulus: t sends one UDP datagram with a C-tag of VLAN ID 10 and PCP 5 at
     0.1 s. Production path: `b.eth[1]`, the relay, the direction reverser (a `PcpReq` of 5), `VlanReqMapper` (the map
     10 to -1), `b.eth[0]`. Observation: `packetSentToLower` of `b.eth[0]` and `packetReceivedFromLower` of `a1.udp`.
     Assertion: the frame on eth0 has the IPv4 EtherType 2048 in its Ethernet header, and a1 gets the datagram, each
     within 0.15 s.
  5. Before C9: b sends a C-tag, and a1 stops with the error above. After C9: the test passes, because a frame that
     leaves untagged carries no request for the tag and no request of the 802.1Q encapsulation.
  6. Code action: in `VlanReqMapper::processPacket()`, a map to -1 removes the `VlanReq`, the `PcpReq` and the
     `DropEligibleReq` of the tag type and requests no encapsulation; a frame with no map entry keeps the behavior of
     today. No state changes.
  7. Runner: `run_protocol_tests!(project; suite = "vlan", mode = "debug")` in the editor, after a debug build of the
     branch; the module tests `tests/module/Vlan*`, `Ieee8021*` and `EthernetUnknownEtherType_1`. Limit: the test
     covers the C-tag; the S-tag of a provider edge bridge with `VlanPolicyLayer` takes the same line with
     `vlanTagType = "s"` and has no test of its own.
  8. Reviewer document: `tests/protocol/vlan/vlan-req-mapper-untagged.md`, in C9, with a whatsnew entry.
- **C10: `examples: change: the bridges of the VLAN examples and tests forward the PCP, as a bridge does by default`**
  (answer (ii)). The four files above.

**Expected baselines.** None for C9: each stored configuration with `VlanReqMapper` and an untagged port sets
`forwardPcp = false`. C10 can move the fingerprints and the results of `examples/ethernet/vlan` and
`showcases/ethernet/sharedcore`, and the expected output of the module tests of `vlan-access-trunk.ini` and of
`EthernetUnknownEtherType_1`. On a trunk, the forwarded PCP equals the PCP that the inserter takes from the user
priority, so the frames can stay the same. The runs of the gate find each moved value, and each gets its line of
attribution.

**Checks.** The new protocol test and the other four tests of `tests/protocol/vlan` in debug mode; the VLAN module
tests; the pings of `showcases/ethernet/sharedcore` `FiltersAndMappers` get answers (E1 of step 79: 0 of 80 with
`forwardPcp = true` before); all fingerprints in release mode (§6.1, step 8); the statistical tests of the moved
folders in the image of the CI.

**The examples before and after (2026-11-25).** The maintainer asked for a complete example, a flow figure and a
diff. The change of design B and the removal of the four settings are in the working tree, not committed; the diff is
the preview commit `3ac195fce8` on the ref `preview/r3`, which does not land. Debug runs of
`showcases/ethernet/sharedcore` `FiltersAndMappers` and of five configurations of `examples/ethernet/vlan`
(`runs/r3-run.sh` and `runs/r3/` of the folder of D10):

- Today, with `forwardPcp = true` for every bridge: the showcase answers 0 of 80 pings, and the inbound filters of
  `sp1w`, `sp1e`, `sp2w` and `sp2e` drop 4 frames each. On the wire at `pebW` eth0, 4 frames carry an S-tag of VLAN 0
  and PCP 0 over the C-tag (`802.1Q-QinQ (0x88a8), vlan 0, p 0`). So the fault hits frames of priority 0 too: the
  copied PCP request makes the tag by its presence. In the VLAN example, `DoubleTagged` stops with "Unknown protocol
  ... ieee8021qstag" at host2, `Asymmetric` transfers 0 bytes, and the other three transfer all data.
- Today, with the workaround: all six runs work.
- After the change, with the default: all six runs work, and each scalar of the six runs equals the run of today with
  the workaround. The new protocol test and the other four VLAN protocol tests pass, and so do the 11 module tests
  that use the changed files (`EthernetUnknownEtherType_1`, `Ieee8021adPolicy_1`, `Ieee8021adPolicy_runtime_1`,
  `VlanIndMapper_1`, `VlanPolicyLayer_runtime_1`, `VlanPolicyMapsInvalid_1` to `_6`).
- The documentation page of the showcase explained the workaround and included the removed lines; the change replaces
  that paragraph.

**Gate A** approved by the maintainer on 2026-11-26 ("I approve R3"): design B and the removal of the four settings,
as in the preview diff.

**The results of R3 (2026-11-26).** The series is C9 `d18a4b049a` and C10 `5d4c830ee4`. C9 holds the fix, its NED
comment, the new protocol test, the two module test configurations without their workaround, the reviewer document
`tests/protocol/vlan/vlan-req-mapper-untagged.md` and the release note
`doc/whatsnew/fixes/linklayer-vlan-req-mapper-untagged.txt`; a commit of the area `src` carries its tests, as C6 of
R2 did, so the plan entry C10 holds only the example and the showcase and its page. No recorded result moves, so R3
re-records nothing.

- The editor still runs the omnet-julia of before its restart, whose fingerprint verb runs debug only, so the gate ran
  the release fingerprints in the image of the CI at `73de36dae6`, whose tree equals the series: 1847 runs, 1846 PASS
  and 1 expected ERROR, in 1 min 27 s (`runs/r3-gate/` of the folder of D10).
- All statistical tests in the image of the CI, at the same tree, against the pins of master `statistics`
  `78d4dcbb63` and `media` `d3247e79c0`: 945 TOTAL, 934 PASS, 11 SKIP (expected), 0 unexpected (`evidence/runs/
  73de36dae6/` of the job copy).
- The gates of "Before every push", with the base `master` `7f7f77a00f`: `check-architecture.sh
  src/inet/linklayer/vlan`, `check-pull-request.sh` (0 violations), `check-source-seals.sh`,
  `check-baseline-attribution.sh plan` and `whatsnew.py check` pass. `check-naming.sh` reports 24 violations and
  `check-interfaces.sh` 16 classes, the same as master, none in the files of R3.
- The protocol tests and module tests of the section above ran on the same code before the commits; the debug
  fingerprints run when R3 lands.

**Gate B** approved by the maintainer on 2026-11-26 ("yes"). The repair commits of BD-44 are in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). Next: the debug fingerprints of the landing in the image
of the CI, then the landing.

**The debug fingerprints of the landing (2026-11-26).** Master had moved to `f0df1e5383` with 3 commits that change
only `README.md` and a plan file, so no compiled token differs from the base of the series. The check ran in the image
of the CI at `73de36dae6`, whose sources equal the series, in debug mode with all features: 1847 runs, 1846 PASS and 1
ERROR that a marker declares as expected, in 6 min 59 s (`runs/r3-landing/` of the folder of D10). R3 is ready to
land.

#### R4: the constants of copper and aluminium (BD-49), prepared 2026-11-25

**Re-check.** Master `b029add207` changes no file of `src/inet/environment` or of the obstacle loss after
`08e3648c36`. `MaterialRegistry::getMaterial()` still makes copper with `Ohmm(1.68), NaN, NaN` and aluminium with
`Ohmm(2.65), NaN, NaN` (`MaterialRegistry.cc:37-38`), below the comment `// TODO verify values`. No environment file of
the repository uses either: its 1803 objects are of brick, concrete, forest and glass.

**The fault, shown.** Two new unit tests, `tests/unit/ObstacleLoss_DielectricCopper.test` and
`ObstacleLoss_DielectricAluminium.test`, have the form of `ObstacleLoss_Dielectric.test`: one path crosses a plate 2 mm
thick at 2.4 GHz, 10 MHz and 100 kHz, with no reflection loss. In debug mode on the branch both fail with "ASSERT:
Condition '0 <= factor && factor <= 1' does not hold in function 'computeDielectricLoss'"; `ObstacleLoss_Dielectric`
passes. The expected values come from the skin depth of a good conductor, delta = sqrt(2 rho / (2 pi f mu_0)), as the
check outside INET ([TR-VALIDATE-EXTERNAL](../../doc/project/rule/testing.md#tr-validate-external)): for copper
842.111 dB at 10 MHz and 84.211 dB at 100 kHz, for aluminium 670.504 dB and 67.050 dB. At 2.4 GHz the factor is below
the smallest double, so it is 0 and the test expects `inf dB`. The formula of the model gives the same values to the
third decimal, because the loss tangent of a metal is about 10^8 and more.

**A limit found by the test.** The first form of the tests had a sheet 10 um thick and gave 0 dB at each frequency:
`computeObjectLoss()` takes a loss only when `intersection1 != intersection2`, and `Coord::operator==` compares with
`EPSILON` (`INETMath.h:86`, 1 mm). So an object thinner than 1 mm along the path takes no loss at all, also a metal
foil that blocks the signal. The code is older than v4.7.0 (it is older than the reformatting `a903d00920` of 2020)
and not part of BD-49; the maintainer decides whether it becomes an entry.

**Design question for gate A.** The values: the resistivities at 20 °C, 1.68e-8 Ω m for copper and 2.65e-8 Ω m for
aluminium, with a relative permittivity and permeability of 1. The permittivity of a metal does not change the
result, because the conduction term is about 10^8 times larger, and the real permeabilities (0.999994 and 1.000022)
differ from 1 by less than 3e-5. The comment `// TODO verify values` stays, because the other materials are not
checked (BD-46). The assistant has no alternative to propose; gate A approves the values.

**Commit.**

- **C11: `environment: fix: copper and aluminium have their real resistivity and a relative permittivity and
  permeability of 1`** (BD-49). `MaterialRegistry.cc`, the two new unit tests, and a whatsnew entry. This is no
  protocol change, so [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol) asks for no protocol
  test and no reviewer document. Expected before C11: both tests fail at the ASSERT, as above. After C11: both pass.

**Expected baselines.** None: no stored simulation uses copper or aluminium.

**Checks.** The three `ObstacleLoss_Dielectric*` unit tests in debug mode; all fingerprints in release mode (§6.1,
step 8), which must not move.

**Gate A** approved by the maintainer on 2026-11-26 ("yes"): the values above.

**The results of R4 (2026-11-26).** The commit is C11 `ac770b1913`: `MaterialRegistry.cc`, the two unit tests and the
release note `doc/whatsnew/fixes/environment-metal-constants.txt`. It sits on the branch after R3, which waits for its
landing. No recorded result moves, so R4 re-records nothing.

- The three `ObstacleLoss_Dielectric*` unit tests pass in debug mode in the editor; copper and aluminium failed at
  the assertion before.
- In the image of the CI at `45291e4886`, whose tree equals C11: all 1847 fingerprint runs in release mode, 1846 PASS
  and 1 expected ERROR (`runs/r4-gate/` of the folder of D10); all statistical tests, 945 TOTAL, 934 PASS, 11 SKIP
  (expected), 0 unexpected (`evidence/runs/45291e4886/` of the job copy).
- The gates of "Before every push" pass, with the base `master` `7f7f77a00f`. `check-architecture.sh
  src/inet/environment` reports one old candidate, `OsgEarthGround.cc` includes the visualizer, a file that R4 does
  not touch. `check-naming.sh` reports 24 violations and `check-interfaces.sh` 16 classes, the same as master.

**Gate B** approved by the maintainer on 2026-11-26 ("the R4 commit C11 looks good to me"). The repair commit of BD-49
is in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R4 lands with R3, when the maintainer asks; the
debug fingerprints of the landing run in the image of the CI.

**The debug fingerprints of the landing of R3 and R4 (2026-11-26).** In the image of the CI at `45291e4886`, whose
sources equal the branch with R3 and R4, in debug mode with all features: 1847 runs, 1846 PASS and 1 expected ERROR, in
8 min 7 s (`runs/r3-r4-landing/` of the folder of D10). R3 and R4 are ready to land. If master changes code before the
landing, the check runs again on the rebased branch.

#### R5: Tahoe and Westwood at the third duplicate ACK (BD-8, BD-39), prepared 2026-11-25

**Re-check.** Master `b029add207` changes no TCP file after `08e3648c36`. `TcpTahoe::resetToSlowStart()`
(`TcpTahoe.cc`), which the third duplicate ACK and the timeout call, still sets ssthresh to max(cwnd / 2, 2*SMSS).
`TcpTahoe::receivedDuplicateAck()` and `TcpWestwood::receivedDuplicateAck()` still test `dupacks == dupthresh` and
nothing else. Tahoe goes back to slow start from `snd_una` at its fast retransmit and at a timeout; Westwood
retransmits one segment and inflates cwnd at its fast retransmit, as Reno does, and goes back only at a timeout.
`recover` is a field of `TcpAlgorithmBaseState.msg` (`:71`), so both flavours have it already; only
`Rfc6582Recovery` and `TcpNewReno::ackProcessed()` use it, and `Rfc6582Recovery` starts it at ISS - 1
(`Rfc6582Recovery.cc:33`). The `recoveryPoint` of `TcpAlgorithmBase` at a timeout belongs to the SACK recovery.

**The faults, shown.** Three new protocol tests in `tests/protocol/tcp/rfc`, in debug mode on the branch:

- `Rfc5681TahoeThresholdFlightSize.test` (BD-8): host B offers 8 segments (11584 bytes), so cwnd grows beyond the
  window; the relay removes the 40th data segment. At the third duplicate ACK, cwnd is 33580 and FlightSize 10136:
  TcpTahoe sets ssthresh 16790, where equation (4) of RFC 5681 gives 5068. The test fails at that step.
- `Rfc6582TahoeOneFastRetransmitPerWindow.test` (BD-39): the relay removes the 40th, 42nd and 44th data segments.
  After the first fast retransmit and the go-back, the duplicates of the segments that host B already had start a
  second fast retransmit at t = 0.2089 s, with the cumulative ACK 117672 equal to the highest octet + 1 that host A had
  sent at the first; RFC 6582 needs an ACK above it. The guard fails.
- `Rfc6582WestwoodOneFastRetransmitPerWindow.test` (BD-39): the relay removes six data segments of one window, the
  retransmission timer expires at 1.208 s, and the go-back starts a fast retransmit at t = 1.2093 s, with the
  cumulative ACK 95952 below the highest octet + 1 that host A had sent at the timeout, 117672. The guard fails.

Two faults of the first forms of the tests, not of the model: the last data segment carries the FIN (`tClose = -1s`),
so no ACK covers exactly the last data octet, and the last step reads `tcp.ackNo >=`; and a first form of the
Westwood test with three losses and a guard from the fast retransmit had no second fast retransmit, because Westwood
does not go back there.

**The example before and after (2026-11-26).** As for R3, the recommended design is in the working tree, not
committed; the diff is the preview commit `274e642e46` on the ref `preview/r5`, which does not land. Debug runs of
`examples/inet/tcpclientserver` `inet-tahoe` and `inet-westwood`, runs 0 to 6 (`runs/r5-run.sh`, `runs/r5-summary.py`
and `runs/r5/` of the folder of D10), with the TCP vectors of client1; "99%" is the time when 99% of the data is
acknowledged, because the last segments can wait 200 ms each for a delayed ACK:

| run | fast retransmits | timeouts | segments | 99% acknowledged (s) |
| --- | --- | --- | --- | --- |
| inet-tahoe 0 | 163 -> 5 | 0 -> 0 | 1198 -> 719 | 1.816 -> 1.241 |
| inet-tahoe 1 | 5 -> 5 | 0 -> 0 | 697 -> 697 | 1.228 -> 1.229 |
| inet-tahoe 2 | 17 -> 5 | 0 -> 0 | 752 -> 719 | 1.282 -> 1.241 |
| inet-tahoe 3 | 35 -> 7 | 0 -> 1 | 802 -> 722 | 1.345 -> 2.244 |
| inet-tahoe 4 | 6 -> 5 | 1 -> 2 | 703 -> 703 | 2.224 -> 2.223 |
| inet-tahoe 5 | 14 -> 10 | 3 -> 3 | 727 -> 733 | 4.457 -> 4.462 |
| inet-tahoe 6 | 31 -> 25 | 8 -> 12 | 765 -> 759 | 12.671 -> 14.847 |
| inet-westwood 0 | 5 -> 3 | 1 -> 2 | 710 -> 709 | 2.841 -> 2.835 |
| inet-westwood 1 | 4 -> 4 | 1 -> 1 | 698 -> 698 | 4.029 -> 4.029 |
| inet-westwood 2 | 5 -> 4 | 1 -> 1 | 710 -> 709 | 3.037 -> 3.037 |
| inet-westwood 3 | 6 -> 6 | 2 -> 1 | 712 -> 711 | 4.040 -> 3.440 |
| inet-westwood 4 | 4 -> 4 | 4 -> 4 | 702 -> 702 | 4.615 -> 4.615 |
| inet-westwood 5 | 13 -> 11 | 8 -> 10 | 725 -> 725 | 12.254 -> 13.850 |
| inet-westwood 6 | 26 -> 25 | 15 -> 15 | 747 -> 746 | 21.662 -> 21.657 |

The time-sequence graph of `inet-tahoe` run 0 shows the cause of BD-39 today: from 0.47 s to the end, the sender
repeats one cycle about every 8 ms, three segments, three duplicates of the go-back, a fast retransmit and a go-back
with cwnd = 1 SMSS. With the repair the go-back finishes and slow start grows. The cost of the check of recover is
visible too: a real loss inside a go-back, below recover, no longer gets a fast retransmit and waits for the timer,
so Tahoe runs 3 and 6 and Westwood run 5, with high loss rates, get more timeouts and acknowledge 99% later. This is
the behavior that RFC 6582 specifies; its heuristics (section 4), which can tell such a loss from a duplicate of the
go-back, stay out, as in `~TcpNewReno` (question 3). With the repair, the 39 protocol tests of RFC 5681, RFC 6582,
RFC 6298 and the TCP algorithm classes, the three new tests among them, and the 28 module tests that use Tahoe or
Westwood pass in debug mode.

**Design questions for gate A.**

1. *The threshold of Tahoe (BD-8).* (A) `resetToSlowStart()` takes FlightSize as `~TcpReno` does: at the third
   duplicate ACK `conn->getFlightSize()`, which leaves out the data of limited transmit, and at a timeout the
   outstanding data `snd_max - snd_una`, as `calculateSsthreshForRto()` of `TcpClassicAlgorithmBase.h:66` does.
   RFC 5681 section 3.1 sets equation (4) for both. The assistant recommends (A). No alternative fits the RFC.
2. *Where Westwood sets recover (BD-39).* Tahoe sets recover at its fast retransmit and at a timeout, because both
   go back. For Westwood: (a) at a timeout only, the go-back that RFC 6582 section 6 names; its fast retransmit
   stays the one of Reno, so a second real loss in the window still gets a fast retransmit. (b) Also at its fast
   retransmit, as `~TcpNewReno` does; then a second loss in the window waits for the timer, because Westwood has no
   partial ACK of NewReno. The assistant recommends (a): it repairs the cause of BD-39 and changes nothing else of
   the recovery of Westwood.
3. *The test of recover.* Both flavours use the test of `Rfc6582Recovery`: a fast retransmit only when
   `snd_una - 1 > recover`, with `recover = snd_max - 1` when it is set, and `recover` starts at ISS - 1 when the
   connection is established. The heuristics of RFC 6582 section 4 (the ACK and the timestamp heuristics) stay out,
   as in `~TcpNewReno`.

**Commits** (with the recommended answers).

- **C12: `tcp: fix: TcpTahoe takes ssthresh from FlightSize, as RFC 5681 equation (4) says`** (BD-8).
  `TcpTahoe.cc`. The items of [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol):
  1. Requirement: RFC 5681 section 3.1, equation (4), and its note against cwnd; section 3.2, step 2. Bug: ssthresh
     from cwnd. Evidence: the test above; `inet-tahoe` run 0 at t = 0.412 s (BD-8).
  2. Existing tests: `TcpAlgorithmClassTahoe.test` checks the window of one MSS at a fast retransmit, not the
     threshold; `Rfc5681FastRetransmit.test` runs `TcpReno`. None exposes the gap.
  3. New: `tests/protocol/tcp/rfc/Rfc5681TahoeThresholdFlightSize.test`, one case.
  4. Initial state: TcpTahoe without SACK and without limited transmit, host B with an advertised window of
     11584 bytes. Stimulus: 300000 bytes, the relay removes the 40th data segment. Production path:
     `receivedDuplicateAck()`, `resetToSlowStart()`. Observation: the segments, the ACKs and the cwnd signal of host A,
     and its ssthresh signal after the third duplicate. Assertion: cwnd > FlightSize at the third duplicate, and
     ssthresh = max(FlightSize / 2, 2*SMSS).
  5. Before C12: ssthresh 16790, expected 5068. After C12: equal, because the formula takes FlightSize.
  6. Code action: `resetToSlowStart()` of `TcpTahoe`; ssthresh changes, cwnd is still one SMSS.
  7. Runner: `run_protocol_tests!(project; file = "Rfc5681Tahoe|Rfc6582|TcpAlgorithmClass", mode = "debug")` in
     the editor, after a debug build. Limit: the timeout path of the formula has no test of its own.
  8. Reviewer document: `tests/protocol/tcp/tahoe-threshold-flight-size.md`, in C12, with a whatsnew entry.
- **C13: `tcp: fix: TcpTahoe and TcpWestwood start one fast retransmit in each window (RFC 6582 section 6)`**
  (BD-39). `TcpTahoe.cc` and `TcpWestwood.cc`.
  1. Requirement: RFC 6582 section 6 and the steps "Three duplicate ACKs" and "Retransmit timeouts" of section
     3.2. Bug: a second fast retransmit from the duplicates of the go-back. Evidence: the two tests above; `inet-tahoe`
     run 0 does 164 fast retransmits in place of 7 after `07722bc21b` (BD-39).
  2. Existing tests: none for Tahoe or Westwood; `~TcpNewReno` has the guard and its tests.
  3. New: `Rfc6582TahoeOneFastRetransmitPerWindow.test` and `Rfc6582WestwoodOneFastRetransmitPerWindow.test`, one
     case each.
  4. Initial state: the flavour without SACK. Stimulus: 300000 bytes, the relay removes three (Tahoe) or six
     (Westwood) data segments of one window, once each. Production path: `receivedDuplicateAck()`, the go-back of
     `resetToSlowStart()` (Tahoe) or of `processRexmitTimer()` (Westwood). Observation: the ACKs and the segments of
     host A, and its `numRtos` signal. Assertion: no fast retransmit while the cumulative ACK does not cover more than
     the highest octet that host A had sent at the last fast retransmit (Tahoe) or timeout (Westwood), and the run ends
     with the ACK of all data.
  5. Before C13: both guards fail, at t = 0.2089 s and t = 1.2093 s. After C13: both pass, because the third
     duplicate below recover starts no fast retransmit.
  6. Code action: `receivedDuplicateAck()` of both flavours reads `recover`; `resetToSlowStart()` (Tahoe) and
     `processRexmitTimer()` (Westwood) set it.
  7. Runner: as for C12. Limit: the timeout path of Tahoe and the fast retransmit of Westwood after a second real
     loss have no test of their own.
  8. Reviewer document: `tests/protocol/tcp/one-fast-retransmit-per-window.md`, in C13, with a whatsnew entry.

**Expected baselines.** `examples/inet/tcpclientserver` `inet-tahoe` and `inet-westwood` (C12 moves `inet-tahoe`,
C13 both), and each fingerprint of a run with TcpTahoe or TcpWestwood. The numbers of `inet-westwood` in BD-39 come
from before `7beeb0dc88`, so the gate measures them again. Each moved value gets its line of attribution, and the
re-record runs in the image of the CI.

**Checks.** The three new protocol tests, `Rfc5681FastRetransmit`, `Rfc5681TimeoutResponse` and the
`TcpAlgorithmClass*` tests in debug mode; all fingerprints in release mode (§6.1, step 8); the statistical tests of
`examples/inet/tcpclientserver` in the image of the CI.

**Gate A** approved by the maintainer on 2026-11-26 ("I accept R5"): the recommended answers, (A) for question 1 and
(a) for question 2, and the test of question 3.

**The results of R5 (2026-11-26).** C12 and C13 hold the repairs, the three protocol tests, the two reviewer documents
and the two release notes, as above.

- The measurement in the image of the CI, before the landing (C12 `6b9b606e1c` and C13 `db21272722` on master
  `7f7f77a00f`): at C12 the release fingerprints give 1840 PASS, 6 FAIL and 1 expected ERROR, and the statistical
  tests 933 PASS, 11 SKIP and 1 FAIL; at C13, 1834 PASS, 12 FAIL and 1 expected ERROR, and 932 PASS, 11 SKIP and 2
  FAIL. Only `examples/inet/tcpclientserver` moves, as the expected baselines say (`runs/r5-c12/` and `runs/r5-c13/`
  of the folder of D10, `evidence/runs/6b9b606e1c/` and `evidence/runs/db21272722/` of the job copy).
  - C12 moves the fingerprints of `inet-tahoe` runs 1 to 6, and 4 of 1858 statistics of `inet-tahoe`: the ssthresh
    vector of `client1`, whose highest value is 13032 in place of 13140. Run 0 keeps its fingerprint.
  - C13 moves the fingerprints of `inet-tahoe` and `inet-westwood` runs 0, 2, 3, 5 and 6, and the statistics of both
    tests: 344 of 1518 and 329 of 1532. In `inet-tahoe` run 0, `client1` sends 719 segments in place of 1198, and the
    server gets 75 segments out of order in place of 16; in `inet-westwood` run 0, `client1` gets 2 timeouts in place
    of 1. Runs 1 and 4 of both keep the fingerprint of C12.
- The maintainer approved the re-record of exactly these values on 2026-11-26 ("yes I approve and you can land the
  changes up to R5"), after the list with a reason for each line
  ([change-a-baseline.md](../../doc/project/guide/change-a-baseline.md) §2).
- Master had moved to `4e768408d2`, with 32 commits. Among them, `004ac5c214` moves the baseline pins into commit
  trailers: the cause commit names its baseline commit in a trailer `Statistical-Baseline:`, and `inet.opp` does not
  change. The series was rebased onto that master with no conflict, and the values were recorded on the rebased
  series, in the image of the CI, with `statistics` at the head of its master `17be4498`
  (`runs/r5-record.sh`, `runs/r5-record-c12/` and `runs/r5-record-c13/` of the folder of D10):
  - C12 `9facdcab8b`: 18 fingerprint values, and the `statistics` commit `0f47b1d8b9`.
  - C13 `8a687bf056`: 30 fingerprint values, and the `statistics` commit `bbd9999454` after it.
  - Both `statistics` commits are on the branch `topic/baseline-catch-up-defect-repairs` of `statistics`, with their
    record. The trailers `Change:` of C12 and C13 name `fingerprint statistical test whatsnew`, and their messages
    hold the `Baseline changes:` lines with a reason on each.
- The gates on the head `5f2fb71e7c`, whose sources equal the landed head `8a687bf056`:
  - `check-baselines.sh` with the local clones passes. `check-pull-request.sh --base origin/master` passes, except
    that the two pinned `statistics` commits are not on GitHub before the push of their branch.
    `check-baseline-attribution.sh plan` passes, and its `run` in the job copy (`runs/r5-attribution.sh`, with the
    commands of the image of the CI): the parent and the commit of C12 and of C13 pass, each against its own baseline, with 1 or 2
    statistical tests and 7 or 14 fingerprint runs (`runs/r5-attribution/` of the folder of D10).
  - In the image of the CI, all fingerprints in release mode: 1847 runs, 1846 PASS and 1 expected ERROR, in 3 min 4 s (`runs/r5-landing/` of the folder
    of D10); all statistical tests: 945 TOTAL, 934 PASS, 11 SKIP (expected), 0 unexpected, in 11 min 6 s, with `statistics` at
    `bbd9999454` (`evidence/runs/5f2fb71e7c/` of the job copy); all
    fingerprints in debug mode, for the landing: 1847 runs, 1846 PASS and 1 expected ERROR, in 17 min 34 s
    (`runs/r5-landing/`).
  - `check-architecture.sh` of the three places, `check-naming.sh`, `check-interfaces.sh` and
    `check-source-seals.sh` give the results of master: the old candidate `OsgEarthGround.cc`, 24 naming violations
    and 16 classes.

**Gate B** approved by the maintainer on 2026-11-26, with the same answer. The repair commits of BD-8 and BD-39 are in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**Landing of R3 to R5 (2026-11-26).** The maintainer asked for it in the same answer. R3 is C9 `5ea3dcb616` and C10
`2138b73fc5`, and R4 is C11 `b3757616e3`, on the rebased series. The branch `topic/baseline-catch-up-defect-repairs`
of `statistics` goes to GitHub first, then master of INET moves to the head of the series by a fast-forward. The
workflow `check-baseline-masters.yml` puts the two `statistics` commits onto master of `statistics` and marks them.
Before the push, master moved to `25bb4dee13` with three commits of another plan, so the series was rebased once more:
C9 is `5ea3dcb616`, C10 `2138b73fc5`, C11 `b3757616e3`, C12 `9facdcab8b` and C13 `8a687bf056`. Only plan files differ
from the tested head `5f2fb71e7c`, so the gates hold.

#### R6: RACK at an ACK with data (BD-35), re-checked 2026-11-26

**Re-check.** On master `f1670fb2e4`, BD-35 does not hold as written:

- When an ACK marks a new loss, `Rfc6675Recovery::rackDetectAndMarkLost()` arms the RACK timer with zero delay, and
  its handler `TcpConnection::processRackReoTimeout()` calls `reoTimeout()`, which calls `step4()` at the same time.
  So a loss that RACK marks at an ACK with data starts the recovery at that ACK. The code is from `4b53fe828a`
  (2026-10-08), before step 50, where the entry was found.
- An INET receiver puts SACK blocks only on the ACK that it sends at once for an out-of-order segment
  (`TcpConnection::addSacks()` clears `snd_sack`). Its data segments carry none, so between INET hosts an ACK with data
  brings no new SACK information, and RACK marks nothing at it.

An exploration test shows both (`runs/r6/` of the folder of D10, with its traces; not committed): host A sends
300000 bytes, host B echoes them twice on the same connection, and the relay removes the 40th, 42nd and 44th data
segment of host A. Host A retransmits the 40th segment at the RACK timer, after the reordering window of the first
SACK. During the recovery, host B sends 10 ACKs with data and no SACK block, and the 42nd segment goes when PRR allows
it at a pure duplicate ACK. A first form with an initial window of 1000 segments at host B looked like a wait of 90
ms, but there the ACKs with the SACK blocks waited in the interface queue of host B behind its data.

Two narrower faults remain, both already in v4.7.0: the receiver does not repeat the SACK blocks on all ACKs while it
holds out-of-order data (RFC 2018 section 4, a SHOULD), and in a recovery an ACK with data and new SACK information runs
neither PRR nor step C (RFC 6675 section 2, RFC 6937). The maintainer agreed on 2026-11-26 ("agreed") to close BD-35
and to add the two faults as BD-53 and BD-54 of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md), outside
the scope of this plan until a revision takes them. R6 makes no commit of code.

#### R7: a window update is no duplicate ACK (BD-4), prepared 2026-11-26

**Re-check.** On master `f1670fb2e4`, `TcpConnection::processAckInEstabEtc()` still writes the window of an ACK at
SND.UNA into `snd_wnd` (`updateWndInfo()`) before `receivedAckForAlreadyAckedData()`, and
`Rfc5681Recovery::isDuplicateAck()` compares the window of the ACK with that `snd_wnd`. So condition (e) of RFC 5681
section 2 always holds, and a window update counts as a duplicate ACK. `Rfc6582Recovery` uses the same test.
`TcpAlgorithmBase::isDuplicateAck()`, which `TcpTahoe`, `TcpVegas`, `TcpWestwood` and `TcpNoCongestionControl` use,
has no condition (e) at all. The SACK recovery (`Rfc6675Recovery`) defines a duplicate ACK by its SACK blocks and has
no window condition, so BD-4 acts only without SACK. The baselines of the entry come from step 7, when SACK was off by
default; with SACK on by default, `examples/inet/bulktransfer` no longer uses this test.

**The fault, shown.** `tests/protocol/tcp/rfc/Rfc5681WindowUpdateNoDuplicateAck.test`, in debug mode on the branch:
`TcpNewReno` without SACK, and host B advertises 60000 bytes. The relay sends the third ACK of host B three more times,
10 microseconds apart, with the windows 60100, 60200 and 60300. Host A counts them as duplicate ACKs 1 to 3 and starts a
fast retransmit of the segment at 33688, with no segment lost. The test fails at that retransmission.

**The design before gate A (preview, 2026-11-26).** The recommended design is in the working tree, not committed; its
diff is the preview commit `56ecbbe58b` on the branch `preview/r7`, which does not land. `updateWndInfo()` answers
whether the ACK is a window update. The connection keeps the answer in the state variable `snd_wnd_updated` for the
ACK at SND.UNA in process, and both duplicate ACK tests read it as condition (e). The diff has 20 added and 10
removed lines in 6 files, with the comments.

- A first form took any change of the window. It fails `tests/module/tcp_rcvbuf_shrink_3.test`: there the receiver
  offers a smaller window with each out-of-order segment (`windowShrinkAllowed`), so these ACKs are no duplicates, and
  the expected fast retransmit does not come. Linux takes the window of an ACK that acknowledges nothing new only when
  it grows or is zero (`tcp_may_update_window()`), and only then sets `FLAG_WIN_UPDATE`, which makes the ACK no
  duplicate. The second form, the preview, does the same.
- With the second form, the new test passes, and so do the 40 protocol tests of RFC 5681, RFC 6582, the window and the
  algorithm classes, and 45 of the 49 module tests of the duplicate ACK and of the window, in debug mode. The other 4
  are `tcp_stresstest_*`. They fail on this machine with and without the change: the OMNeT++ of the editor
  (`omnet-cpp` `ee5ed4066b`) prints a line "Network hash", which their expected output does not hold.
- In the image of the CI, the first form moves no stored fingerprint: 1847 runs, 1846 PASS and 1 expected ERROR
  (`runs/r7-preview/` of the folder of D10). The second form: 1847 runs, 1846 PASS and 1 expected ERROR (`runs/r7-preview-b/`), and
  all statistical tests, 945 TOTAL, 934 PASS and 11 SKIP (expected), 0 unexpected (`evidence/runs/56ecbbe58b/` of the
  job copy). So the design moves no stored result.

**Design questions for gate A.**

1. *Which window change makes an ACK no duplicate.* (A) A larger window or a zero window, as Linux
   `FLAG_WIN_UPDATE`. A smaller window that out-of-order data leaves keeps the duplicate, so a receiver that counts
   the buffer of out-of-order data still gets its fast retransmit. (B) Any change, as the text of condition (e) says;
   then `tcp_rcvbuf_shrink_3` changes, and its fast retransmit waits for the timer. The assistant recommends (A).
2. *The scope.* (a) Both tests: the recoveries of RFC 5681 and RFC 6582 (`TcpReno`, `TcpNewReno`, `TcpCubic` and
   `DcTcp` without SACK), and `TcpAlgorithmBase::isDuplicateAck()` (`TcpTahoe`, `TcpVegas`, `TcpWestwood`,
   `TcpNoCongestionControl`), which has no condition (e) at all. (b) Only the place of the entry, the two recoveries.
   The assistant recommends (a): it is the same definition, and the same fault.

**Commit** (with the recommended answers).

- **C14: `tcp: fix: a window update is no duplicate ACK (RFC 5681 section 2)`** (BD-4). `TcpConnectionState.msg`,
  `TcpConnection.h`, `TcpConnectionUtil.cc`, `TcpConnectionRcvSegment.cc`, `Rfc5681Recovery.cc`,
  `TcpAlgorithmBase.cc`. The items of [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol):
  1. Requirement: RFC 5681 section 2, the definition of a duplicate acknowledgment, condition (e). Bug: the comparison
     uses the window that the same ACK has just written. Evidence: the test above.
  2. Existing tests: `Rfc5681FastRetransmit.test` and the module tests of the algorithms send no window update in a
     loss; `tcp_rcvbuf_shrink_3.test` sends smaller windows, which stay duplicates. None exposes the gap.
  3. New: `tests/protocol/tcp/rfc/Rfc5681WindowUpdateNoDuplicateAck.test`, one case.
  4. Initial state: `TcpNewReno` without SACK, host B with an advertised window of 60000 bytes. Stimulus: 300000
     bytes, and three copies of the third ACK of host B with a larger window each. Production path:
     `processAckInEstabEtc()`, `updateWndInfo()`, `countDuplicateAck()`, `Rfc6582Recovery::isDuplicateAck()`.
     Observation: the segments of host A. Assertion: no retransmission, and the ACK of all data.
  5. Before C14: a fast retransmit at the third copy. After C14: none, because each copy is a window update.
  6. Code action: `updateWndInfo()` answers whether the ACK is a window update, `snd_wnd_updated` keeps it, and
     both duplicate ACK tests read it.
  7. Runner: `run_protocol_tests!(project; file = "Rfc5681|Rfc6582|TcpAlgorithmClass|Rfc9293", mode = "debug")` and
     the module tests of the algorithms and of the window in the editor, after a debug build. Limit: the test runs one
     algorithm; the module tests of `TcpTahoe`, `TcpVegas` and `TcpWestwood` cover the other test without a window
     update.
  8. Reviewer document: `tests/protocol/tcp/window-update-no-duplicate-ack.md`, in C14, with the release note
     `doc/whatsnew/fixes/tcp-window-update-no-duplicate-ack.txt`.

**Expected baselines.** None. The preview moves no stored fingerprint and no statistic (above): the stored runs use SACK, or they get no
window update during a loss. The baselines of the entry (`examples/inet/bulktransfer`, from step 7) date from before
SACK was on by default.

**Checks.** The new test, the protocol tests of RFC 5681, RFC 6582, RFC 9293 and the algorithm classes, and the
module tests of the algorithms and of the window, in debug mode; all fingerprints in release mode and all statistical
tests in the image of the CI (§6.1, step 8).

**Gate A** approved by the maintainer on 2026-11-26, with a change. The maintainer agreed with the recommended answers
and asked: "is there a distinction to be made for the RFC variant Tcp and for the LinuxTcp variant?" There is: Linux
departs from the text of condition (e) for a smaller window (Linux: a duplicate; RFC 5681: none) and for a repeated
zero window (Linux: no duplicate; RFC 5681: a duplicate). The rule of `Tcp.ned` is that `~Tcp` follows the RFCs and a
parameter selects the behavior of Linux, which `~LinuxTcp` sets. So the maintainer approved ("yes") this design:

- `~Tcp` takes any change of the window as a window update, as condition (e) says; this was the first form above.
- The new parameter `duplicateAckWindowRule = "linux"` takes a larger or a zero window only, as Linux;
  `~LinuxTcp` sets it, and `~LegacyTcp` keeps the default of `~Tcp`.
- `tests/module/tcp_rcvbuf_shrink_3.test`, whose receiver shrinks its window with out-of-order data, selects the rule of
  Linux for its sender, so its expected output stays.
- Both duplicate ACK tests read the rule (answer (a)).

**The results of R7 (2026-11-26).** The commit is C14 `e5e54f2661`: the 6 files of the design, `Tcp.ned` and
`LinuxTcp.ned` with the parameter, the two protocol tests `Rfc5681WindowUpdateNoDuplicateAck.test` and
`Rfc5681SmallerWindowNoDuplicateAck.test` (the second checks the rule of the RFC with smaller windows), the change of
`tcp_rcvbuf_shrink_3.test`, the reviewer document `tests/protocol/tcp/window-update-no-duplicate-ack.md` and the
release note `doc/whatsnew/fixes/tcp-window-update-no-duplicate-ack.txt`. The preview branch `preview/r7` is deleted.

- Both new tests fail without the repair, at the fast retransmit of 0.2009128 s, and pass with it, in debug mode.
- With C14, the 41 protocol tests of RFC 5681, RFC 6582, the window of RFC 9293 and the algorithm classes pass, and 45
  of the 49 module tests of the algorithms and of the window. The other 4 are `tcp_stresstest_*`, which fail on this
  machine with and without the repair (the line "Network hash" of the OMNeT++ of the editor).
- The gates of "Before every push" pass with the base `master` `f1670fb2e4`: `check-pull-request.sh` (with
  `check-ned-params.sh` and `check-whatsnew.sh`), `check-architecture.sh src/inet/transportlayer/tcp`,
  `check-source-seals.sh` and `whatsnew.py check`; `check-naming.sh` reports the 24 violations and
  `check-interfaces.sh` the 16 classes of master.
- In the image of the CI at C14: all 1847 fingerprint runs in release mode, 1846 PASS and 1 expected ERROR
  (`runs/r7-gate/` of the folder of D10), and all statistical tests, 945 TOTAL, 934 PASS, 11 SKIP (expected), 0
  unexpected (`evidence/runs/ad63065ecf/` of the job copy). So R7 moves no baseline and re-records nothing, and
  `check-baseline-attribution.sh plan` finds no commit that moves a result.

**Gate B** approved by the maintainer on 2026-11-26 ("I approve"). The repair commit of BD-4 is in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R7 lands when the maintainer asks; the debug fingerprints
of the landing run in the image of the CI.

**Landing (2026-11-27).** The maintainer said: "R7 is completely accepted" and "R7 can be landed". R7 lands alone,
before R8, which stays on the branch. Master had moved to `22df607673` with three commits (two CI workflows and two plan
files), and the series was rebased onto it with no conflict: C14 is `e5e54f2661`. Only plan files differ from the tree
of the gates, so they hold. The debug fingerprints ran on the rebased head of R7 in the image of the CI: 1847 runs, 1846
PASS and 1 expected ERROR, in 12 min 51 s (`runs/r7-landing/` of the folder of D10). Before the push, master moved
to `0fec958a59` with eight commits (gate scripts, two workflows, documents, plan files and four IEEE 802.11 module
tests), none in `src` or in the fingerprint store, so the series was rebased once more and C14 is `e5e54f2661`. Master
moves to this commit by a fast-forward.

#### R8: the ECN-Echo at a congestion window of one segment (BD-7), prepared 2026-11-26

**Re-check.** On master `f1670fb2e4`, `TcpClassicAlgorithmBase::processEce()` still halves cwnd to at least one MSS
(`calculateSsthreshForEce()`), and it restarts the retransmission timer when cwnd is one MSS *after* the halving, so
also when it was up to two MSS before. Nothing holds new data afterwards: `sendData()` after the ECN-Echo sends at once.
The expiry of the retransmission timer with nothing in flight already sends new data and is no loss (`e01c747832`).
`TcpCubic` uses the same `processEce()`; `DcTcp` has its own response (RFC 8257) and no timer reset.

RFC 3168 section 6.1.2: "The value of the congestion window is bounded below by a value of one MSS. However, the
sending TCP should still decrease its congestion window in response to the receipt of an ECN-Echo ACK packet. The
sending TCP MUST reset the retransmit timer on receiving the ECN-Echo packet when the congestion window is one. The
sending TCP will then be able to send a new packet only when the retransmit timer expires." Linux does not do this:
at an ECE it enters CWR (`tcp_enter_cwr()`, `tcp_init_cwnd_reduction()`), PRR reduces cwnd as the ACKs arrive
(`tcp_cwnd_reduction()`), and a web read of `net/ipv4/tcp_input.c` and `tcp_output.c` of Linux master found no reset
of the timer and no hold for an ECE at one segment (a part of the source was read only as a summary).

**The fault, shown.** `tests/protocol/tcp/rfc/Rfc3168EceAtOneSegmentWaitsForTimer.test`, in debug mode on the
branch: host A starts with a window of one segment (`initialWindow = "rfc2001"`) and `tcpEcnMode = "rfc3168"`, and the
relay marks its first data segment CE. The ACK of host B with ECE acknowledges all data at 0.40025684 s; host A resets
the timer and sends its next data segment in the same event. The test fails at that segment.

**The design before gate A (preview, 2026-11-26).** The recommended design is in the working tree, not committed; its
diff is the preview commit `f93d0cb088` on the branch `preview/r8`, which does not land. `processEce()` notes whether
cwnd is one segment before the halving; then it restarts the timer and sets the state variable `eceHold`. While it
holds, `TcpAlgorithmBase::sendData()` sends no new data; the expiry of the retransmission timer ends it, and that
expiry sends new data. The new parameter `eceAtOneSegment = "linux"`, which `~LinuxTcp` sets, does neither, as Linux.
28 added and 3 removed lines in 6 files, with the comments.

- A second test, `Rfc3168EceAtTwoSegmentsSendsAtOnce.test`, starts with two segments: the ECN-Echo halves the window to
  one segment, which is a decrease, so the next data segment leaves at once. It passes today and with the design.
- With the preview, both tests pass, and so do the 45 protocol tests of RFC 3168, ECN, DCTCP and the algorithm classes
  and the 36 module tests of ECN, DCTCP, the algorithms and the window, in debug mode.
- In the image of the CI: the release fingerprints give 1845 PASS, 1 FAIL and 1 expected ERROR: only `examples/inet/dctcp`
  `TcpRenoIncast` moves, in its three ingredients (`runs/r8-preview/` of the folder of D10). The statistical tests give
  933 PASS, 11 SKIP and 1 FAIL: only `TcpRenoIncast` moves, 10193 of 34493 values (`evidence/runs/f93d0cb088/` of the
  job copy). Its applications receive 0.75 % less data, 88683320 bytes in place of 89349080 (60742 packets in place of
  61198), because a Reno sender at a window of one segment now waits for its retransmission timer after an ECN-Echo.

**Design questions for gate A.**

1. *The form of the hold.* (a) A state variable `eceHold`: the ECN-Echo sets it, the expiry of the retransmission
   timer ends it, and `sendData()` sends no new data while it holds. (b) A congestion window below one segment until
   the expiry: less code, but RFC 3168 bounds the window below by one MSS, and the statistic `cwnd` would show 0. The
   assistant recommends (a).
2. *When the window counts as one segment.* (i) At the ECN-Echo, before the halving: RFC 3168 lets the window decrease
   and asks for the wait only when it cannot. (ii) After the halving, as today: then a window of two segments also
   waits. The assistant recommends (i), the repair of the entry.
3. *The variants.* `~Tcp` follows RFC 3168, and the parameter `eceAtOneSegment = "linux"`, which `~LinuxTcp` sets,
   resets no timer and holds no data, as Linux; `~LegacyTcp` keeps the default of `~Tcp`. This is the rule of
   `Tcp.ned`, which the maintainer applied to R7. The assistant recommends it.

**Commit** (with the recommended answers).

- **C15: `tcp: fix: an ECN-Echo at a window of one segment holds new data until the RTO (RFC 3168)`** (BD-7). `Tcp.ned`, `LinuxTcp.ned`, `TcpAlgorithm.h`, `TcpConnectionState.msg`,
  `TcpAlgorithmBase.cc`, `TcpClassicAlgorithmBase.cc`. The items of
  [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol):
  1. Requirement: RFC 3168 section 6.1.2, the window of one MSS. Bug: no hold of new data, and the reset also after a
     halving to one segment. Evidence: the test above; `examples/inet/dctcp` `TcpRenoIncast` client18 at t=62.059170 s
     (BD-7).
  2. Existing tests: `tcp_ecn_cwnd_1.test` checks that the expiry with nothing in flight is no loss; no test checks the
     hold.
  3. New: `Rfc3168EceAtOneSegmentWaitsForTimer.test` and `Rfc3168EceAtTwoSegmentsSendsAtOnce.test`, one case each.
  4. Initial state: a classic algorithm with ECN and a window of one (two) segments. Stimulus: the relay marks the
     first data segment CE. Production path: `processEce()`, `restartRexmitTimer()`, `sendData()`, `processTimer()`.
     Observation: the segments of host A. Assertion: no data segment before the expiry of the timer (at once, for two
     segments), and the ACK of all data.
  5. Before C15: a data segment at the ECN-Echo. After C15: the next data segment at the expiry of the timer.
  6. Code action: `processEce()` sets `eceHold` at a window of one segment before the halving, `sendData()` holds, and
     the expiry of the retransmission timer ends the hold.
  7. Runner: `run_protocol_tests!(project; file = "Rfc3168|TcpAlgorithmClass|DcTcp|Ecn", mode = "debug")` and the module
     tests of ECN, DCTCP and the algorithms in the editor, after a debug build. Limit: Limited Transmit and the SACK
     recovery send new data in paths of their own, which need data in flight; at an ECN-Echo at one segment the ACK
     normally acknowledges all data. No test runs `eceAtOneSegment = "linux"`.
  8. Reviewer document: `tests/protocol/tcp/ece-at-one-segment.md`, in C15, with the release note
     `doc/whatsnew/fixes/tcp-ece-at-one-segment.txt`.

**Expected baselines.** `examples/inet/dctcp` `TcpRenoIncast`, as the entry says: its fingerprint (one run, three ingredients) and its
statistics. No other stored result moves. The re-record needs the approval of the exact values, after the commit.

**Checks.** The two new tests, the protocol tests of RFC 3168, ECN, DCTCP and the algorithm classes, and the module
tests of ECN, DCTCP and the algorithms, in debug mode; all fingerprints in release mode and all statistical tests in
the image of the CI (§6.1, step 8). BD-52 (a retransmission timer that runs with nothing in flight delays the override
timer) touches the same case; it stays outside this plan.

**Gate A** approved by the maintainer on 2026-11-26 ("yes I approve the design and the answers"): (a) the state
variable `eceHold`, (i) the window of one segment at the ECN-Echo, before the halving, and the parameter
`eceAtOneSegment = "linux"` for `~LinuxTcp`.

**The results of R8 (2026-11-26).** Master moved to `22df607673` with three commits (two CI workflows and two plan
files), and the series was rebased onto it, and on 2026-11-27 onto `0fec958a59` (no change of `src`): C14 is
`e5e54f2661`, and C15 is `847f6348c0`, with both tests, the reviewer
document `tests/protocol/tcp/ece-at-one-segment.md` and the release note `doc/whatsnew/fixes/tcp-ece-at-one-segment.txt`.
`check-pull-request.sh` passes; its note on the length of the first subject of C15 led to the shorter subject.

- In the image of the CI at the tree of C15 (`9116bbf901`, the same code before the change of the subject): the release
  fingerprints give 1845 PASS, 1 FAIL and 1 expected ERROR, and the statistical tests 933 PASS, 11 SKIP and 1 FAIL
  (`runs/r8-gate/` of the folder of D10, `evidence/runs/9116bbf901/` of the job copy). Only `examples/inet/dctcp`
  `TcpRenoIncast` moves, with the values of the preview:
  - fingerprint, run 0: `3c90-c807/tplx` to `ac67-fe19/tplx`, `6def-df14/~tNl` to `8ab0-4000/~tNl`, `e2bf-bdfc/~tND` to
    `2cb2-29fe/~tND`;
  - statistics: 10193 of 34493 values; the applications receive 88683320 bytes in place of 89349080 (60742 packets in
    place of 61198), because a Reno sender at a window of one segment waits for its retransmission timer after an
    ECN-Echo.
- The re-record of these values waits for the approval of the maintainer
  ([change-a-baseline.md](../../doc/project/guide/change-a-baseline.md) §2).

**The re-record (2026-11-27).** The maintainer approved the re-record of exactly these values ("yes, I approve the
re-record"). In the image of the CI, on the series on master `22df607673`, with `statistics` at the head of its master
`7a315175` (`runs/record-baselines.sh` and `runs/r8-record/` of the folder of D10): the three fingerprint values of
`TcpRenoIncast` go into C15, and its statistics into the commit `593ba94baa` of the branch
`topic/baseline-catch-up-defect-repairs` of `statistics`, after `7a315175`. C15 has the trailer `Statistical-Baseline:`
with that commit, the obligations `fingerprint statistical test whatsnew`, and the `Baseline changes:` lines.

- R7 landed in between (§6.3, R7), so the series stands on master `e2648b2c79`; C15 is `847f6348c0`. Master changed no
  source file after the record.
- The gates on the head `4cd7c95000`: `check-baselines.sh` with the local clones passes, and so do
  `check-baseline-attribution.sh plan` and its run in the job copy (`runs/r8-attribution/`): the parent against the old
  baseline and C15 against the new one, 1 statistical test and 3 fingerprint runs each. `check-pull-request.sh` passes
  but for the pin that is not on GitHub before the push of the `statistics` branch, with two notes: C15 changes 31
  source lines, above 30, and no description is given. All fingerprints in release mode, 1846 PASS and 1 expected ERROR
  (`runs/r8-gate-after-record/`); all statistical tests, 945 TOTAL, 934 PASS, 11 SKIP (expected), 0 unexpected
  (`evidence/runs/4cd7c95000/` of the job copy).

**Gate B** approved by the maintainer on 2026-11-27 ("yes"). The repair commit of BD-7 is in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R8 lands when the maintainer asks: first the branch of
`statistics` goes to GitHub, then the debug fingerprints of the landing run in the image of the CI.

**Landing (2026-11-27).** The maintainer said: "land R8". Master had moved to `ca27c6797d` with four commits (CI
workflows, a plan file, and the NED packages of `aodv` and `dymo`, which declare their C++ namespace); the fingerprint
store and the master of `statistics` did not change. The series was rebased onto it with no conflict: C15 is
`847f6348c0`. The branch `topic/baseline-catch-up-defect-repairs` of `statistics` went to GitHub (`bbd99994..593ba94b`).
`check-pull-request.sh` passes with three notes (C15 changes 31 source lines; no description), and
`baseline_masters.py check` finds that the `statistics` commit applies to master `7a315175`. The debug fingerprints ran
on the rebased head in the image of the CI: 1847 runs, 1846 PASS and 1 expected ERROR, in 9 min 48 s
(`runs/r8-landing/` of the folder of D10). Before the push, master moved to `e979ed340d` with two commits of IEEE
802.11 (A-MSDU padding), which change `src`, fingerprints and the statistics (master of `statistics` `f5ed0d42`). The
series was rebased once more with no conflict: C15 is `847f6348c0`. `baseline_masters.py check` finds that the
`statistics` commit applies to master `f5ed0d42`, and the debug fingerprints ran again on the new head: 1846 PASS and 1
expected ERROR, in 7 min 37 s (`runs/r8-landing-2/`). Then master moved to `bcf0842b55` with two commits of documents
and gate scripts only, and the series was rebased again. Master moves to this commit by a fast-forward, and the workflow
`check-baseline-masters.yml` puts the `statistics` commit onto master of `statistics`. C15 is `bf536e41bb` on master,
and its `statistics` commit is `4882aeb9` on master of `statistics`, with the mark `9c8912f0`.

#### R9: the fast retransmit of TcpReno after a timeout (BD-14), prepared 2026-11-27

**Re-check.** On master `bcf0842b55`, the two counts are as the entries say: the room to send uses the count of Linux
(`TcpClassicAlgorithmBase::getBytesInFlight()`), and the threshold of a fast retransmit uses FlightSize
(`TcpConnection::getFlightSize()`, `snd_max - snd_una`). They did not change since `958dee5cf3`.

**The fault, shown, and what it is.** `tests/protocol/tcp/rfc/Rfc6582RenoNoFastRetransmitAfterTimeout.test`, in debug
mode on the branch: `TcpReno` without SACK, as `examples/inet/tcpwindowscale`. The relay removes every data segment of
host A for 50 ms from its 301st segment on, so the retransmission timer expires at 1.4256 s; in the go-back it removes
the 12th data segment, so the later segments bring duplicate ACKs. At the third one (1.42777008 s) TcpReno starts a fast
retransmit, takes ssthresh and cwnd 68056 from the FlightSize of before the timeout, and sends 35 segments at once. All
35 are retransmissions of the go-back, not new data. RFC 5681 section 3.1 limits only the sequence numbers to
`snd_una + cwnd`, so it allows them too: the sentence of BD-14 that RFC 5681 lets no segment leave holds only for new
data. The cause is the fast retransmit in the recovery of a timeout, with a FlightSize that holds the data of before
the timeout. RFC 6582 section 6 names this problem, and its guard `recover` forbids that fast retransmit. `TcpNewReno`
has the guard (`Rfc6582Recovery::onRexmitTimeout()`, since 2014), and R5 gave it to `TcpTahoe` and `TcpWestwood`.
`TcpReno` and `DcTcp` without SACK (`Rfc5681Recovery`) have none. The test fails at that fast retransmit.

**BD-19 and BD-20 do not follow from this.** The difference of BD-19 (a duplicate ACK does not take a segment that a
timeout marked lost out of the count, `tcp_limit_reno_sacked()`) showed at step 16 also in runs of `TcpNewReno`, which
had the guard then, so the guard does not remove it. The sentence of BD-20 that RFC 6675 defines its pipe only for the
recovery is not exact: step (3) of RFC 6675 section 5, Limited Transmit before the recovery, also sends by the pipe.
Both entries need an analysis of their own before a design.

**The design before gate A (preview, 2026-11-27).** The recommended design is in the working tree, not committed; its
diff is the preview commit `2f5409fb53` on the branch `preview/r9`, which does not land. `Rfc5681Recovery` gets the flag
`recoverAfterTimeout`, which only `TcpReno` sets, and so `DcTcp`, which extends it: a timeout sets
`recover = snd_max - 1`, and the third duplicate ACK starts a fast retransmit only when `snd_una - 1 > recover`.
`TcpNewReno` builds a temporary `Rfc5681Recovery` for each step of RFC 5681 and keeps `recover` itself, so the class
touches `recover` only with the flag; a first preview without the flag failed three tests of NewReno. 33 added and 5
removed lines in 3 files, with the comments.

- With the preview, the new test passes, and so do the 42 protocol tests of RFC 5681, RFC 6582, RFC 6298, DCTCP and the
  algorithm classes and the 38 module tests of the algorithms, the retransmission and DCTCP, in debug mode. Without the
  guard the new test fails at 1.42777008 s.
- The price, as in R5: a loss inside the go-back waits for the timer. In the test, the lost retransmission leaves at a
  second timeout (2.4273 s), and the go-back goes on in slow start with no burst.
- In the image of the CI (`runs/r9-preview/` of the folder of D10, `evidence/runs/2f5409fb53/` of the job copy): all
  1847 fingerprint runs in release mode give 1846 PASS and 1 expected ERROR, so no fingerprint moves; the statistical
  tests give 933 PASS, 11 SKIP and 1 FAIL: only `examples/inet/tcpwindowscale` `WS_enabled` moves, 414 of 1451 values.
  Its server receives 270253500 bytes in place of 180130764 in the 600 s, with the same two timeouts, because the go-back
  makes no burst and cwnd stays higher (lowest ssthresh 163350 in place of 17424).

**Design questions for gate A.**

1. *The scope (a revision of the plan).* R9 repairs BD-14 alone, by the guard; BD-19 and BD-20 leave R9, and a later
   change re-checks them and decides their count and parameter (D7). The assistant recommends it: the plan joined the
   three by "one count", but the cause of BD-14 is the missing guard, and the premises of BD-19 and BD-20 need checks.
2. *Where TcpReno sets recover.* (a) At a timeout only: the fast retransmit of Reno stays as RFC 5681 defines it, and a
   second loss in a window still gets one. (b) Also at each fast retransmit, as `TcpNewReno`: then a second loss in a
   window waits for the timer, as in R5 for Tahoe. The assistant recommends (a), as for Westwood in R5.

**Gate A (2026-11-27).** The owner accepted both recommendations: R9 repairs BD-14 alone, by the guard, and `TcpReno`
sets recover at a timeout only. BD-19 and BD-20 stay open in the defect list; a later change re-checks them and decides
their count and parameter (D7). No parameter of Linux: Linux has the same guard (the state `TCP_CA_Loss` ends only when
`snd_una` passes `high_seq`), and `LinuxTcp` does not use `TcpReno`.

**The figures** (editor tab "R9 charts"; runs `runs/r9/today` and `runs/r9/after` of the folder of D10, by
`runs/r9-run.sh`, debug build of the worktree). In `examples/inet/tcpwindowscale` `WS_enabled`, both runs are equal
until the cumulative ACK at 22.602707 s in the go-back of the timeout at 14.34 s, where the client sends 28 segments in
both. At the third duplicate ACK, 22.602743 s, the client of today starts a fast retransmit with ssthresh 217800 and sends
123 segments (178 kB) at once; with the guard it sends none. Its second timeout moves from 25.50 s to 30.22 s, and in
the 600 s the server acknowledges 269.4 MB in place of 179.4 MB.

**Commit** (with the answers of gate A).

- **C16: `tcp: fix: TcpReno starts no fast retransmit in the recovery of a timeout (RFC 6582 section 6)`** (BD-14).
  `Rfc5681Recovery.h`, `Rfc5681Recovery.cc`, `TcpReno.cc`. The items of
  [TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol):
  1. Requirement: RFC 6582 section 6 and the step "Retransmit timeouts" of section 3.2; RFC 5681 equation (4). Bug: a
     fast retransmit in the go-back after a timeout takes ssthresh from the data of before the timeout. Evidence: the
     test above; `examples/inet/tcpwindowscale` `WS_enabled` at t=22.6027 s (BD-14).
  2. Existing tests: `Rfc5681FastRetransmit.test` and the module tests of Reno have no timeout before a fast
     retransmit; the guard has tests only for NewReno, Tahoe and Westwood.
  3. New: `tests/protocol/tcp/rfc/Rfc6582RenoNoFastRetransmitAfterTimeout.test`, one case.
  4. Initial state: TcpReno without SACK, host B with a window of 1000000 bytes. Stimulus: 1000000 bytes; the relay
     removes the data of host A for 50 ms, then the 12th segment of the go-back. Production path:
     `onRexmitTimeout()`, `receivedDuplicateAck()` of `Rfc5681Recovery`. Observation: the ACKs and the segments of host
     A and its `numRtos` signal. Assertion: no fast retransmit while the cumulative ACK does not cover more than the
     highest octet that host A had sent at the timeout, and the ACK of all data.
  5. Before C16: a fast retransmit at 1.42777008 s. After C16: none; the segment leaves at the next timeout.
  6. Code action: a timeout sets `recover`, and the third duplicate ACK below it starts no fast retransmit, for
     `TcpReno` and `DcTcp` only.
  7. Runner: `run_protocol_tests!(project; file = "Rfc5681|Rfc6582|TcpAlgorithmClass|DcTcp|Rfc6298", mode = "debug")`
     and the module tests of the algorithms, after a debug build. Limit: no test runs DcTcp without SACK.
  8. Reviewer document: `tests/protocol/tcp/reno-no-fast-retransmit-after-timeout.md`, in C16, with the release note
     `doc/whatsnew/fixes/tcp-reno-no-fast-retransmit-after-timeout.txt`.

**Expected baselines.** The statistics of `examples/inet/tcpwindowscale` `WS_enabled`; no fingerprint.

**The re-record (2026-11-27).** In the image of the CI, on the series on master `af8748b1a6`, with `statistics` at the
head of its master `9c8912f0` (`runs/record-baselines.sh` and `runs/r9-record/` of the folder of D10): the statistics
of `WS_enabled` go into the commit `afc1807da3` of the branch `topic/baseline-catch-up-defect-repairs` of
`statistics`, after `9c8912f0`. 470 of its 1969 values move. C16 has the trailer `Statistical-Baseline:` with that
commit and the obligations `statistical test whatsnew`. It changes no fingerprint, so it has no `Baseline changes:`
lines; the `statistics` commit has them. The assistant recorded the values before the maintainer approved them, so gate
B asks for the approval of these exact values.

| value of `WS_enabled` | stored | new |
| --- | --- | --- |
| `server.app[0]` `packetReceived:sum(packetBytes)` | 180130764 | 270253500 |
| `client.tcp.conn-4` `ssthresh:vector:min` | 17424 | 163350 |
| `client.tcp.conn-4` `cwnd:vector:mean` | 457910 | 597805 |
| `client.tcp.conn-4` `cwnd:vector:max` | 681097 | 835043 |
| `client.tcp.conn-4` `dupAcks:vector:count` | 123866 | 185834 |
| `client.tcp.conn-4` `numRtos:vector:count` | 2 | 2 |

- INET master `184493ebeb` added the aspect `sim_time_limits` to `inet.opp`, which the `opp_repl` `155ac508b9` of the
  job copy does not know. The job copy now installs `opp_repl` `78dcb602f7` of its branch `github_ci`, in the venv
  `venv-78dcb602f7`; the venv `venv` keeps `155ac508b9`, with which R1 to R8 were recorded. The record before the
  rebase, with the old `opp_repl`, and the record after it, with the new one, give the same values.
- On 2026-11-28 master was at `8aa6f3148f`: 13 commits of CI files and of the test selection in `inet.opp`, and no
  source file or fingerprint store. The series is rebased on it, and C16 is `5374672b81`. No file that a simulation
  reads changed, so the record stays valid. Later on 2026-11-28 master moved to `1a8c5fe519` in the same way (§6.3,
  R10), and C16 is `1a1b3e79f4`.

**The gates (2026-11-28)**, on the head `e12e818039`:

- `check-baselines.sh` with the local clones passes, and so does `check-baseline-attribution.sh plan`.
- The attribution run in the job copy passes (`runs/r9-attribution/`): the parent of C16 matches the stored values of
  `WS_enabled`, and C16 matches the new values.
- All 1847 release fingerprints in the image of the CI give 1846 PASS and 1 expected ERROR
  (`runs/r9-gate-after-record/`).
- The statistical tests give 934 PASS and 11 expected SKIP (`evidence/runs/e12e818039/` of the job copy).
- `check-pull-request.sh --base origin/master` has one expected violation: the `statistics` commit is not on GitHub
  yet. Its branch goes there at the landing. The branch on GitHub holds `593ba94b` of R8, which landed on the master of
  `statistics` as `4882aeb9`, so the push replaces it with a lease.

**Gate B** approved by the maintainer on 2026-11-28 ("yes, I approve R9 results"), with the re-record of the values
above. The repair commit of BD-14 is in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R9 lands when the
maintainer asks: first the branch of `statistics` goes to GitHub, then the debug fingerprints of the landing run in the
image of the CI.

#### R10: a data segment of 1 byte gets a delayed ACK (BD-32), prepared 2026-11-27

A background agent prepared R10 in a detached worktree of its own (`inet-cpp-r10`), and the assistant checked its work.

**Re-check.** On the head of the branch, `TcpConnection::processSegment1stThru8th()` still sets `ack_now` for each
in-order data segment of 1 byte (`TcpConnectionRcvSegment.cc`, the lines after "check for persist probe", with "TODO how
to check if it is really a persist probe?").

**The fault, shown.** `tests/protocol/tcp/rfc/Rfc9293OneByteSegmentDelayedAck.test`: host A sends one byte into the
open window of host B, which has delayed ACKs with 200 ms. Host B sends the ACK at once, at 0.20001264 s, when the byte
arrives; RFC 9293 SHLD-18 asks for a delayed ACK. The test fails there (checked again in the worktree of the plan).
`Rfc9293ZeroWindowProbeAckAtOnce.test` guards the real case: a probe of 1 byte into a zero window is not acceptable
(RFC 9293 section 3.10.7.4) and gets its ACK at once on that path; it passes before and after the repair.

**The design before gate A (preview, 2026-11-27).** The plan's repair: delete the three lines of the special case. Its
diff and the two tests are the preview commit `98fe34c6e0` on the branch `preview/r10`, which does not land.

- With the repair, both tests pass; the protocol tests of RFC 9293 keep their results (24, with the one known failure
  that a marker declares), and of 118 module tests of the delayed ACK, the persist timer, the window, the receive
  buffer, SACK and the retransmission, 116 pass and two fail. `tcp_nagle_2.test` expects the ACK of a 1-byte segment at once, the
  behavior of BD-32: its trace now has that ACK after the delay, at 1.203 s, and its later segments move accordingly.
  `tcp_nagle_1.test` fails only on the line "Network hash" of the OMNeT++ of the editor, as the stress tests.
- In the image of the CI (`runs/r10-preview/` of the folder of D10, `evidence/runs/98fe34c6e0/` of the job copy), the
  repair moves results, which the entry did not know: 11 fingerprint runs (`examples/inet/nclients` with 6
  configurations, `examples/ipv6/nclients` `ETH` and `PPP`, `examples/inet/shutdownrestart` `TCP` runs 0 to 2) and 9
  statistical tests of the same examples. These examples run interactive applications, whose segments of 1 byte now
  get a delayed ACK.

**The effect in a run (2026-11-28).** `examples/inet/nclients` `inet__inet` (Telnet over `Tcp`, 3000 s), in debug
mode: the head of the branch, today, against the worktree `inet-cpp-r10`, with the repair (`runs/r10-run.sh` and
`runs/r10/` of the folder of D10; editor tab "R10 charts"). R9 moves nothing in `nclients`, so only the repair makes
the difference. The data segments are the same in both runs: the clients send 304, all of 1 byte, and the server sends
304, which are 268 echoes of 1 byte and 36 outputs of commands.

| segments that TCP sends in 3000 s | today | with the repair |
| --- | --- | --- |
| server: pure ACKs | 316 | 12 |
| clients: pure ACKs | 320 | 95 |
| all, with the 608 data segments | 1244 | 715 |

- Today each data segment of 1 byte gets a pure ACK at once.
- With the repair, the server sends its ACK with the echo. A client sends the ACK of an echo with its next keystroke,
  or when the delayed-ACK timer expires: a median of 72 ms after the echo, and 43 of the 268 echoes wait the full
  200 ms.
- A data segment larger than 1 byte gets its ACK after 200 ms in both runs.

**Design questions for gate A.**

1. *The repair.* Delete the special case, as the plan says; a probe into a zero window keeps its ACK at once on the
   path of a segment that is not acceptable. The assistant recommends it. Linux has no such special case either.
2. *`tcp_nagle_2.test`.* Its expected trace changes in the same commit as the repair, to the trace with the delayed ACK.
   The assistant recommends it.

**Gate A (2026-11-28).** The owner accepted both recommendations ("I approve R9 and R10 changes too"): the repair
deletes the special case, and the expected trace of `tcp_nagle_2.test` changes in C17. No parameter of Linux: Linux has
no special case for a segment of 1 byte. The unused helper `fieldOf()` of `Rfc9293OneByteSegmentDelayedAck.test`
leaves the test.

**Commit** (with the recommended answers): **C17: `tcp: fix: a data segment of 1 byte in an open window gets a delayed
ACK (RFC 9293 SHLD-18)`** (BD-32), `TcpConnectionRcvSegment.cc`, the two tests, `tcp_nagle_2.test`, the reviewer
document `tests/protocol/tcp/one-byte-segment-delayed-ack.md` and the release note
`doc/whatsnew/fixes/tcp-one-byte-segment-delayed-ack.txt`.

**Expected baselines.** The fingerprints and the statistics of the examples above; their re-record needs the approval of
the exact values, after the commit.

**C17 and its checks (2026-11-28).** C17 has the repair, the two tests, the new trace of `tcp_nagle_2.test`, the
reviewer document and the release note.

- In debug mode, the 24 protocol tests of RFC 9293 give 23 PASS and the 1 marked failure. 134 module tests of the
  delayed ACK, Nagle, the persist timer, SWS, the window, the receive buffer, keep-alive, SACK, the retransmission,
  RACK, TLP and FIN pass, except `tcp_nagle_1` and `tcp_send_1`. These two fail only on the line "Network hash" of the
  OMNeT++ of the editor; their traces match.
- `check-pull-request.sh` finds nothing in C17. Its one violation is the `statistics` commit of R9, which is not on
  GitHub yet.
- Master moved to `1a8c5fe519`: 13 commits of CI files, documents and the test selection in `inet.opp`, and no source
  file or fingerprint store. The series is rebased on it: C16 is `1a1b3e79f4`, and C17 is `4f847d057a` (first
  `03695d1c88`).

**What C17 moves** (image of the CI; `runs/r10-c17/` of the folder of D10, `evidence/runs/4f847d057a/` of the job
copy). All release fingerprints give 1835 PASS, 11 FAIL and 1 expected ERROR. The statistical tests give 925 PASS, 11
expected SKIP and 9 FAIL. These are the runs and the tests of the preview, and the fingerprints have the same new
values.

| fingerprint run | `tplx` | `~tNl` | `~tND` |
| --- | --- | --- | --- |
| `examples/inet/nclients` (`General`, 3000 s) | `2ea6-901a` → `3425-e049` | `3ef7-8493` → `483f-bcc2` | `d4a6-6905` → `0b1d-c56b` |
| `examples/inet/nclients` `inet__inet` (200 s) | `541c-e50f` → `e66f-0e26` | `3ef7-8493` → `483f-bcc2` | `d4a6-6905` → `0b1d-c56b` |
| `examples/inet/nclients` `inet__lwip` (200 s) | `e51f-3d37` → `a81f-6288` | `75fb-b1ee` → `a2c1-a373` | `3f15-fa23` → `4082-9544` |
| `examples/inet/nclients` `lwip__inet` (200 s) | `90ea-4892` → `69f8-e4c2` | `3463-5037` → `53c7-1f31` | same |
| `examples/inet/nclients` `basicHTTP.ini` (1 d) | `625f-b47e` → `cd4d-aac3` | `8b81-d51e` → `c6cf-eeae` | `e972-57bf` → `bbc2-3fe8` |
| `examples/inet/nclients` `omnetpp-ping.ini` `Ping` (10 s) | `ab1a-b6af` → `26f3-8312` | `3873-7716` → `3ecc-98c4` | `ed0d-e69d` → `afbd-40ca` |
| `examples/inet/shutdownrestart` `TCP` run 0 | `c367-1f36` → `daad-a58a` | `c796-b17a` → `c50a-cf39` | `fae1-1fc0` → `cd31-308a` |
| `examples/inet/shutdownrestart` `TCP` run 1 | `6c10-4ca4` → `61be-6b14` | `f990-c254` → `14eb-d9c9` | same |
| `examples/inet/shutdownrestart` `TCP` run 2 | `1da9-9104` → `b571-8944` | `9253-3915` → `fd11-954a` | same |
| `examples/ipv6/nclients` `ETH` (1000 s) | `cc2a-599d` → `994b-30a1` | `c921-2deb` → `3c12-64a4` | `ec0f-94f2` → `5a22-f37c` |
| `examples/ipv6/nclients` `PPP` (1000 s) | `5baf-4a30` → `eb26-14c1` | `fadc-b650` → `1810-24e0` | `3237-6571` → `5097-35d3` |

| statistical test | values that move | frames on the links | data that the applications receive (bytes) |
| --- | --- | --- | --- |
| `nclients` (`General`) | 1808 of 5957 | 4976 → 2860 | 1890, same |
| `nclients` `inet__inet` | 1808 of 5957 | 4976 → 2860 | 1890, same |
| `nclients` `inet__lwip` | 2440 of 5013; 338 only stored, 87 only new | 2972 → 1364 | 2226 → 1038 |
| `nclients` `lwip__inet` | 2094 of 4690; 205 only stored, 205 only new | 2288 → 2676 | 1075 → 1471 |
| `nclients` `basicHTTP.ini` | 669 of 53590 | 3944 → 3940 | 235560, same |
| `nclients` `omnetpp-ping.ini` `Ping` | 1176 of 6589 | 416 → 260 | 63, same |
| `shutdownrestart` `TCP` | 2327 of 5501; 12 only stored, 6 only new | 3570 → 2685 | 450 → 587 |
| `ipv6/nclients` `ETH` | 2613 of 11080 | 2477 → 1469 | 582, same |
| `ipv6/nclients` `PPP` | 1385 of 5703; 13 only stored | 2467 → 1451 | 582, same |

The frames are the `txPk:count` of the PPP and Ethernet interfaces, and the data is the `packetReceived:sum(packetBytes)`
of the applications (`runs/r10/stat-summary.py`, on the `.diff` files of the statistical tests).

**Why the lwIP configurations and `shutdownrestart` move more.** In `inet__inet`, `basicHTTP.ini`, `Ping` and
`ipv6/nclients` the applications receive the same data, and only the pure ACKs go away. In `inet__lwip`, `lwip__inet`
and `shutdownrestart` `TCP` the data of the applications changes too. Runs of `nclients` with the debug builds before
and after (`runs/r10-run2.sh`, `runs/r10/compare-apps.py`, the folders `before-*` and `after-*` of `runs/r10/`), with
one random number generator for all modules and with one for each client application, show two causes. Neither is a
fault of the repair:

1. All modules draw from one generator. A shift in time changes the order of the draws, so the clients get other
   numbers of commands, other lengths and other pauses. With a generator for each client application, `inet__inet`
   stays equal, and so do 5 of the 8 clients of the two lwIP configurations.
2. `TelnetApp::socketDataArrived()` takes a received segment of 1 byte for an echo, and each longer segment for the
   output of a command. When the ACK of an echo waits, a peer with Nagle joins bytes in other ways. With a generator for
   each client, client 0 of `lwip__inet` receives 117, 37 and 21 segments of 1 byte, 2 to 5 bytes and more before,
   and 240, 33 and 25 after (`runs/r10/lwip__inet-own-*`). So the sessions of the other 3 clients take another course.

No run has a retransmission timeout, before or after. That `TelnetApp` depends on the segmentation of a byte stream is
older than the repair, and the defect list has no entry for it.

The re-record of these values needs the approval of the maintainer.

**The re-record (2026-11-28).** The maintainer approved the re-record of exactly these values ("yes"). In the image of
the CI, at C17 on master `1a8c5fe519`, with `statistics` at `afc1807da3` of R9 (`runs/record-baselines.sh` in five
sets, `runs/r10-record-a/` to `runs/r10-record-e/` of the folder of D10). The script got the filter `INI_FILTER`
(`-i`), because several ini files of `examples/inet/nclients` have a configuration `General`.

- The 11 fingerprint runs go into C17, and the 9 statistics files into the commit `76f97c7fa4` of the branch
  `topic/baseline-catch-up-defect-repairs` of `statistics`, after `afc1807da3`.
- The new values equal the tables above: the same fingerprints, and the same frames and application data.
- C17 has the trailer `Statistical-Baseline:`, the obligations `fingerprint statistical test whatsnew` and the
  `Baseline changes:` lines. It is now `bed9589880`.

**The gates (2026-11-28)**, on the head `1b615d4559`:

- `check-baselines.sh` with the local clones passes, and so does `check-baseline-attribution.sh plan`.
- The attribution run in the job copy passes (`runs/r10-attribution/`). For C16 and for C17, the parent matches the
  stored values, and the commit matches the new values: 1 statistical test for C16, and 9 statistical tests and 11
  fingerprint runs for C17.
- All 1847 release fingerprints give 1846 PASS and 1 expected ERROR (`runs/r10-gate-after-record/`).
- The statistical tests give 934 PASS and 11 expected SKIP (`evidence/runs/1b615d4559/` of the job copy).
- `check-pull-request.sh --base origin/master` has two expected violations: the `statistics` commits `afc1807da3` and
  `76f97c7fa4` are not on GitHub yet. Its two notes ask whether the fingerprint moves of C17 in two ways, with and
  without `~tND`, have one cause. They have: the delayed ACK of a segment of 1 byte.

**Gate B** approved by the maintainer on 2026-11-28 ("yes I do"). The repair commit of BD-32 is in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R10 lands when the maintainer asks, with R9: first the
branch of `statistics` goes to GitHub, then the debug fingerprints of the landing run in the image of the CI.

**Landing of R9 and R10 (2026-11-28).** The maintainer said: "wait with R11, land R9 and R10 instead". Since master
`1a8c5fe519`, the rules PR-LAND of [pull-request.md](../../doc/project/rule/pull-request.md#landing-on-master-pr-land)
hold: a change that is not trivial lands only through a pull request with "Rebase and merge", a direct push to master
is refused, and a landing waits for the status `Master green`. So R9 and R10 landed through a pull request, the first
one of this plan.

- Master had moved to `fa90659167` (two CI workflows). The series was rebased onto it with no conflict, and the debug
  fingerprints of its head `d13170987e` in the image of the CI gave 1846 PASS and 1 expected ERROR
  (`runs/r9-r10-landing/` of the folder of D10).
- The branch `topic/baseline-catch-up-defect-repairs` of `statistics` started again on master `9c8912f0`, as
  [change-a-baseline.md](../../doc/project/guide/change-a-baseline.md) says for a baseline branch whose steps landed by
  a rebase. Its push replaced `593ba94b` of R8 with a lease: that commit is on master of `statistics` as `4882aeb9`,
  and the mark `9c8912f0` names it.
- R9 and R10 went into one pull request: they are the TCP entries of this plan, with the same reviewers, and each has
  its own commit, design approval and result approval. `check-pull-request.sh` with the description passed, and
  `baseline_masters.py check` found that both `statistics` commits apply to master `9c8912f012`.
- The pull request [#1508](https://github.com/inet-framework/inet/pull/1508) passed its 28 checks, and `Master green`
  was green. "Rebase and merge" on 2026-11-28 made C16 `bcf0735586` and C17 `2a2c1cdc28`, on master `cca7bf83a8`.
- The workflow `check-baseline-masters.yml` (run 46172833687) moved master of `statistics` by a fast-forward over
  `afc1807da3` and `76f97c7fa4`, and added the mark `8f59814f91`.
- This plan commit is a trivial change, and it goes to master by the push check.

**Master is red after the landing (2026-11-28).** The full run of master `cca7bf83a8` failed in the module tests
`tcp_stresstest_3` and `tcp_stresstest_msgq_1`, and GitHub refused the push of the plan commit above, because
`Master green` waited for that run. Runs of the module tests in the image of the CI (`runs/module-in-ci-image.sh`,
`runs/stress-*` of the folder of D10) attribute the moves: both tests pass at the parent of C16, C16 moves both, and
C17 moves `tcp_stresstest_msgq_1` again.

| test | expected | after C16 and C17 |
| --- | --- | --- |
| `tcp_stresstest_3` | 655360 bytes in 410 packets, end at 270.685 s, A:822 B:955 | 655360 bytes in 366 packets, end at 452.961 s, A:815 B:936 |
| `tcp_stresstest_msgq_1` | 252372 bytes in 141 packets, end at 135.977 s, A:335 B:401 | 252372 bytes in 146 packets, end at 106.345 s, A:311 B:362 |

- The tests are regression snapshots of a long transfer of `TcpReno` over a channel with 5 % loss, 20 % delays and 20
  % duplicates. The guard of R9 lets a loss in a go-back wait for the next timeout, so `tcp_stresstest_3` ends 182 s
  later, with 73 expiries of the retransmission timer. The script of `tcp_stresstest_msgq_1` writes single bytes, so
  R10 moves it too.
- Nobody saw the moves before the landing: the pull request ran no module tests, and on the machine of the change
  each `tcp_stresstest` fails on the line "Network hash" that its OMNeT++ prints, before the traces are compared.
  The module tests of a TCP change must run in the image of the CI before its landing.
- The repair `tests: fix: two TCP stress tests expect the new recovery after a timeout and the delayed ACK` sets the new
  expected texts. In the image of the CI the four stress tests pass with it, and so do the 385 TCP protocol tests of
  `tcp/rfc`, `tcp/parameter` and `tcp/app`, apart from the one marked failure.
- The protocol job of master passed, in about 68 minutes, where it took 26 to 38 minutes before. All other workflows
  of the full run passed, so the two stress tests are the only failures.
- Master is red, so the repair lands through a pull request with the bypass (PR-LAND-BYPASS), with this plan commit.
- The maintainer allowed the bypass ("yes"). The pull request [#1509](https://github.com/inet-framework/inet/pull/1509)
  passed its other 25 checks, and "Rebase and merge" with the bypass made the plan commit `09c7539723`, the repair
  `a07a1cbffc` and the plan commit `3139b4b2de` on master. The full run of master `3139b4b2de` passed, and `Master
  green` was green again on 2026-11-28.

#### R18: a random stream for each client of `shutdownrestart` (BD-36), prepared 2026-11-28

The maintainer asked to continue with several independent defects ("continue fixing defects, you can go on with
multiple independent ones"). Background agents prepare R11, R12 and R13 in worktrees of their own; the assistant
prepares R18.

**Re-check.** On master `3139b4b2de`, `examples/inet/shutdownrestart/omnetpp.ini` maps no random stream: the two client
applications of each configuration, and all other modules, draw from rng-0.

**The fault, shown again.** R10 is the change of the timing that the check of the plan asks for ("the experiment of
step 52 again"). Runs of `TCP` in the image of the CI before and after C17 of R10 (`runs/r18-experiment.sh` and
`runs/r18/` of the folder of D10), with the streams of the ini file and with one stream for each client:

| scenario | streams of the ini file, before → after R10 | one stream for each client, before → after R10 |
| --- | --- | --- |
| `scenario_node` | server receives 191 → 240 bytes; client 0 sends 24 → 141 keystrokes, client 1 167 → 99 | server 221 → 221; clients 163 and 58 → the same |
| `scenario_app` | no change (server 304) | no change (server 229) |
| `scenario_iface` | no change (server 129) | no change (server 267) |

So with a stream for each client, the change of R10 moves no value of the applications; with the shared stream, it
changes the course of the sessions.

**The design (preview `54bd8c1973` on the branch `preview/r18`, which does not land).** In `[General]`:
`num-rngs = 3`, `**.cli[0].app[*].rng-0 = 1` and `**.cli[1].app[*].rng-0 = 2`, with a comment. `[General]` reaches
each configuration: `TelnetApp` of `TCP`, `TcpBasicClientApp` of `TcpLwip` and `PingApp` of `Ping` draw random
numbers; the UDP applications of the example draw none.

**What the preview moves** (image of the CI, `runs/r18-preview/`, only `examples/inet/shutdownrestart`): 9 of its 18
fingerprint runs and 3 of its 6 statistical tests.

| fingerprint run | `tplx` | `~tNl` | `~tND` |
| --- | --- | --- | --- |
| `Ping` run 0 | `b920-b920` → `4936-2262` | `861e-668f` → `ccf1-f5bb` | `32af-cfa9` → `6f93-62df` |
| `Ping` run 1 | `9956-8910` → `c304-00f2` | `152e-6a75` → `76ed-059e` | `f3f3-1c1f` → `17bb-a268` |
| `Ping` run 2 | `823c-70da` → `0e8e-ee12` | `0c57-061a` → `b9e7-a489` | `8756-2838` → `f936-2782` |
| `TCP` run 0 | `daad-a58a` → `95b0-774c` | `c50a-cf39` → `0136-85cf` | `cd31-308a` → `b1b4-5030` |
| `TCP` run 1 | `61be-6b14` → `d714-7c36` | `14eb-d9c9` → `c3b2-7f6f` | same |
| `TCP` run 2 | `b571-8944` → `a87e-5523` | `fd11-954a` → `5468-ef0c` | same |
| `TcpLwip` run 0 | `8ae1-b60d` → `352d-8bc4` | `c393-4591` → `59ff-e9e4` | `fd84-01fe` → `0778-9548` |
| `TcpLwip` run 1 | `bbdf-fe86` → `3606-6e9e` | same | same |
| `TcpLwip` run 2 | `cd3e-3242` → `fefe-b588` | same | same |

The statistical tests of `Ping` (215 of 4703 values), `TCP` (2546 of 4733; 432 only stored, 23 only new) and
`TcpLwip` (2304 of 5179; 358 only stored, 87 only new) move; those of `UDP_Basic_Echo`, `UDP_Burst_Sink` and
`UDP_VideoStream` do not.

**The same fault elsewhere.** R10 found it in `examples/inet/nclients` and `examples/ipv6/nclients`: their four
`TelnetApp` clients share rng-0 too (§6.3, R10). The defect list has no entry for them.

**Design questions for gate A.**

1. *The scope in `shutdownrestart`.* (a) `[General]`, each client application of each configuration (recommended: the
   fault is the same in `TcpLwip` and `Ping`, and one re-record covers all). (b) Only `[Config TCP_common]`, the
   `TelnetApp` clients that the entry names; then `Ping` and `TcpLwip` keep the fault and their values.
2. *`nclients`.* (a) A new entry for `examples/inet/nclients` and `examples/ipv6/nclients`, repaired later in a change of
   its own (recommended: R18 stays the size that the plan approved). (b) Repair them in R18 too.

**Gate A (2026-11-29).** The maintainer accepted both recommendations ("I approve R18 gate A with your
recommendations"): the mapping goes into `[General]`, and `nclients` is the new entry BD-55 of
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md), which a later change repairs.

**A later start in place of the streams?** The maintainer asked: "for R18, perhaps it would be more realistic to use a
start time to desync?" Runs of `TCP` in the image of the CI (`runs/r18-variant.sh`, `runs/r18/compare.py` and
`compare-tweak.py`), with the shared stream and client 1 started 10 s later (`startTime = 10s + exponential(3s)`),
against a stream for each client:

| change | later start of client 1, shared stream | a stream for each client |
| --- | --- | --- |
| R10, before → after C17 | no value of the applications changes | no value changes |
| client 0 only: `thinkTime` `truncnormal(1s,2s)` → `truncnormal(1.1s,2s)` | client 1 changes in each scenario: 211 → 259, 87 → 126, 175 → 231 keystrokes | client 1 does not change: 58, 128, 175 keystrokes |

So a later start keeps the order of the draws when a change only shifts the time, but a change that alters the draws of
one client still changes the random values of the other one. The streams make the clients independent by
construction. The first run of the variants had a fault in its script: it read the commit after a `shift`, so both
sides ran at master `3139b4b2de` and agreed for that reason; the table holds the runs of the corrected script.

**Commit** (with the recommended answers): **C18: `examples: fix: each client application of shutdownrestart draws
from its own random stream`** (BD-36), `examples/inet/shutdownrestart/omnetpp.ini`. No protocol test: the change is an
ini file of an example. Its check is the experiment above.

**Expected baselines.** The 9 fingerprint runs and the 3 statistical tests above; their re-record needs the approval of
the exact values.

**The re-record (2026-11-29).** The maintainer kept the streams and approved the re-record of exactly these values
("yes, I approve R18"). Master was at `a3947d6101` (two CI commits and the test selection of the chart tests in
`inet.opp`), so the series was rebased first. In the image of the CI, at C18, with `statistics` at the head of its
master `8f59814f` (`runs/record-baselines.sh`, `runs/r18-record/` of the folder of D10): the 9 fingerprint runs got
exactly the values of the table, and the statistics of `Ping`, `TCP` and `TcpLwip` went into the commit `44d06bde86` of
the branch `topic/baseline-catch-up-defect-repairs` of `statistics`. C18 is `632c010ba3` (`6a74edfc82` after the rebase onto `837e2876fa`), with the store, the
`Baseline changes:` lines, the obligations `fingerprint statistical whatsnew` and the trailer `Statistical-Baseline:`.

**The gates (2026-11-29)**, on the head `728877f8e4`:

- `check-baselines.sh` with the local clones and `check-baseline-attribution.sh plan` pass. The first run of
  `check-baselines.sh` failed because the local clone of `statistics` had not fetched since the landing of R9 and R10:
  it took the step from `9c8912f0`. After a fetch it passes.
- The attribution run in the job copy passes (`runs/r18-attribution/`): the parent of C18 matches the stored values of
  the 3 statistical tests and the 9 fingerprint runs, and C18 matches the new values.
- All release fingerprints give 1846 PASS and 1 expected ERROR (`runs/r18-gate-after-record/`), and all statistical
  tests give 934 PASS and 11 expected SKIP (`evidence/runs/728877f8e4/` of the job copy).
- `check-pull-request.sh` has the one expected violation: the `statistics` commit is not on GitHub yet.

**Gate B** approved by the maintainer on 2026-11-29 ("yes"). The repair commit of BD-36 is in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R18 lands when the maintainer asks, through a pull
request; its `statistics` branch goes to GitHub first.

#### R13: one recorder for each QUIC signal name (BD-41), prepared 2026-11-29

A background agent prepared R13 in a worktree of its own (`inet-cpp-r13`, at master `3139b4b2de`), and the assistant
checked its work. Its report is `runs/r13/prepare-report.md` of the folder of D10.

**Re-check.** `Statistics::createStatisticEntry()` still calls `getEnvir()->addResultRecorders()` at each call, and
`Dplpmtud::initPmtuValidator()` makes a new `PmtuValidator` at each entry into the state COMPLETE, whose constructor
asks for its three entries again. The other callers of `createStatisticEntry()` run once for each object, with a postfix
of their own, so BD-41 has this one cause. A debug run of `DecreasingPmtuWithoutPtb` equals its stored result row by
row, and writes two vectors of each of the names `pmtuValidatorNumberOfLostPackets_cid=0_pid=0`,
`pmtuValidatorTimeBetweenLostPackets_cid=0_pid=0` and `pmtuValidatorPersistentCongestions_cid=0_pid=0`: the first holds
the samples (1, 0 and 1), the second none. Of the 24 stored QUIC configurations, 4 have the duplicates:
`DecreasingPmtu`, `DecreasingPmtuWithoutPtb`, `IncreasingPmtu` and `IncreasingPmtuWithoutPtb`, the configurations that
complete the search twice; only `DecreasingPmtuWithoutPtb` has samples in them.

**The fault, shown.** `tests/module/QuicUniqueVectorNames_1.test` runs the network and the configuration of
`DecreasingPmtuWithoutPtb` (same event count and network hash as the example) and counts the vectors of each name in
the `.vec` file. It fails on master with two vectors of each of the three names, and passes with the repair.

**The design (preview `53e7f393c9` on the branch `preview/r13`, which does not land).** `Statistics` keeps the set of
the signals that have their result recorders, and `createStatisticEntry()` adds the recorders only for a new signal: 6
lines in `Statistics.h` and `Statistics.cc`, and a release note. A probe shows that the single vector holds what the
first vector holds today; the second vector only repeated its tail.

- In debug mode, the 3 QUIC module tests pass with the repair (the new one fails on master), and the 11 QUIC protocol
  tests give the same result before and after (10 PASS, 1 marked failure).
- In the image of the CI (`runs/r13-preview/`, only `examples/quic` and `showcases/quic`): the 43 stored fingerprint
  runs pass, so no fingerprint moves. Of the 24 statistical tests, 23 pass and `DecreasingPmtuWithoutPtb` fails (10
  different, 6 only new): the comparison pairs the rows of the duplicate vectors crosswise, as the entry says. Locally,
  each of the 4 files loses its 27 rows of the duplicate vectors (3 vectors of 9 fields), and no other row changes.

**Two findings outside BD-41.**

- Three callers keep their signal in a `static` local, so the recorders exist once for each process, not for each
  connection: `Connection.cc:398` (`totalRcvAppData`, also with a `static` byte counter), `ReliabilityManager.cc:144`
  (`latestRtt`) and `ReliabilityManager.cc:508` (`persistentCongestionPeriod`). In `examples/quic/multiserver`
  `oneclienthost_reconnect`, the vector `latestRtt_cid=0` of the client also holds the samples of connection 1, and the
  server records no `latestRtt` vector.
- The statistical comparison of `opp_repl` (`github_ci` `93ee86dbe7`, `opp_repl/common/util.py:824`) merges the rows
  with `how='outer'` on keys without an occurrence number, as the old INET tool did. With one unrelated changed row in
  the stored `DecreasingPmtuWithoutPtb`, it reported 21 differences, 20 of them false pairs; with an occurrence column
  in the key, 1. The `statistics` repository has 702 `.sca` files with a duplicated key, mostly of TSN and measurement
  showcases, which are not QUIC.

**Design questions for gate A.**

1. *The repair.* (a) `Statistics` adds the recorders once for each signal (recommended: 6 lines, it covers each caller).
   (b) One `PmtuValidator` that the search resets (about 25 lines in four files).
2. *The re-record.* The 4 files lose their duplicate rows. Re-record all 4 (recommended), or only
   `DecreasingPmtuWithoutPtb`, the one that the comparison sees, if the update tool writes no file whose test passes.
3. *The `static` signals.* A new entry, repaired later (recommended: its repair adds vectors and moves other QUIC
   baselines).
4. *opp_repl.* A note to its maintainers about the occurrence column (recommended), not a change in this plan.

**Gate A (2026-11-30).** The maintainer asked for the diff ("show me the diff for R13, I always want to see the diff")
and then approved the change with the four recommendations ("I approve this change"): `Statistics` adds the recorders
once for each signal; the re-record takes the files that the update tool writes; the three `static` QUIC signals are
the new entry BD-58 of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md); and the duplicate rows of the
comparison of `opp_repl` stay a note for its maintainers, here and in BD-58. From now on each gate A shows the diff of
its preview. The commit is C21.

**Commit** (with the recommended answers): **C21: `quic: fix: a statistic entry adds its result recorders once for
each signal name`** (BD-41), `Statistics.h`, `Statistics.cc`, the module test and the release note
`doc/whatsnew/fixes/quic-statistic-recorded-once.txt`. No protocol test and no reviewer document: the commit changes no
protocol behavior.

**Expected baselines.** The statistics of `DecreasingPmtuWithoutPtb`; no fingerprint. The 4 `dplpmtud` configurations
above lose their duplicate rows, but only that one in its values (the re-record below).

**What C21 moves (2026-11-30).** C21 is `9e8a6b42b3`, on master `2f59618e7c` after the plan commits. In the image of
the CI (`runs/r13-c21-module/`, `runs/r13-c21/`): the 3 QUIC module tests pass, the 43 QUIC fingerprint runs pass, and
of the 24 QUIC statistical tests only `DecreasingPmtuWithoutPtb` fails ("10 different, 6 only current", the crosswise
pairs of the duplicate rows). The other three `dplpmtud` tests pass, because their duplicate vectors hold equal values.
The file of `DecreasingPmtuWithoutPtb` loses the 27 rows of the three duplicate vectors (3 vectors of 9 fields, 4312 to
4285 rows locally), and no other row changes. The re-record of this file needs the approval of the maintainer. (This
paragraph first said that the update tool writes only this file; the record below showed that it writes all four.)

**The re-record (2026-11-30).** The maintainer approved the re-record of `DecreasingPmtuWithoutPtb` ("yes, I
approve"). Master had moved to `bc3e379396` (documents of `doc/project/enforcement` only), so the series was rebased
first. The record in the image of the CI (`runs/r13-record/`, `record-baselines.sh` with `-w (examples|showcases)/quic
-c .`, statistical) wrote all four `dplpmtud` files: each loses its 27 duplicate rows, and in the three that pass,
those rows were exact copies of the rows that stay. The assistant asked whether the three other files go into the
commit too, and the maintainer said "yes". But `check-baselines.sh` refused them, by TR-BASELINE-PARENT of
`doc/project/rule/testing.md`: "A baseline file whose values do not change is not a part of a baseline commit." So the
three files keep their copies, and the statistics commit `0e445c8692` (on statistics master `0bcdeccc1d`) holds only
`DecreasingPmtuWithoutPtb`, the change of the first approval. C21 is now `279a9c1ad8`, with the obligations
`statistical test whatsnew` and the trailer `Statistical-Baseline: 0e445c8692…`. `check-baselines.sh` passes with the
local clone, and the attribution plan names 1 statistical test.

**The gates (2026-11-30)**, in the image of the CI at the head `b1613b5a26`:

- The attribution run (`runs/r13-attribution/`): `DecreasingPmtuWithoutPtb` passes at the parent against statistics
  `0bcdeccc1d`, and at C21 against `0e445c8692`: "PASS: each run proves its attribution".
- All release fingerprints (`runs/r13-gate-after-record/`): 1846 PASS and 1 expected ERROR.
- All statistical tests (`evidence/runs/b1613b5a26/`): 934 PASS and 11 expected SKIP; nothing unexpected.

**Gate B** approved by the maintainer on 2026-11-30, with the landing ("I approve R13 results and landing"). The
repair commit of BD-41 is in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R13 lands through a pull
request; its `statistics` branch goes to GitHub first.

Lesson for a record: the update tool writes a file whose text differs, also when the statistical test passes. Restore
each written file whose test passes before the statistics commit, as TR-BASELINE-PARENT asks.

#### R11: the ACK of the SYN-ACK that carries data does not grow cwnd (BD-15), prepared 2026-11-29

A background agent prepared R11 in a worktree of its own (`inet-cpp-r11`), and the assistant checked its work. Its
report is `runs/r11/prepare-report.md` of the folder of D10.

**Re-check, and a correction of §2.4.** `processAckInEstabEtc()` keeps the algorithm out of the ACK of the SYN-ACK
without data, and `processSegment1stThru8th()` tells it about that ACK when it carries data, as an ACK of 1 byte. What
the algorithm does with that byte differs by flavour:

| flavour | at the ACK of the SYN-ACK with data, on master |
| --- | --- |
| `TcpTahoe`, `TcpWestwood` | cwnd grows by one SMSS |
| `TcpNewReno`, `TcpReno`, `DcTcp` | no growth, only because the cwnd-limited check of slow start (`f7ff78102b`, BD-18) holds the byte back; R15 removes that check from `~Tcp` |
| `TcpCubic` (`LinuxTcp`), `TcpVegas` | no growth |
| `DcTcp` with ECN | `processEce()` counts the byte |

So the "4 cwnd rows" of the entry come from step 17, before `f7ff78102b`: on master the case occurs in `tcpapp`
`BurstyTraffic` and `RequestResponseTraffic` with `TcpNewReno`, and it moves nothing there.

**The fault, shown.** `Rfc5681HandshakeAckNoWindowGrowthTahoe.test` and `...Westwood.test`: host A sends data with its
ACK of the SYN-ACK, and host B must publish no cwnd other than the initial window until the first ACK of data. Both fail
on master at 0.16019424 s (cwnd 3000 for an initial window of 2000) and pass with the repair.
`Rfc5681HandshakeAckNoWindowGrowth.test` runs the default `TcpNewReno` and passes before and after: it guards the case
for R15.

**The design (preview `b86d44c4c6` on the branch `preview/r11`, which does not land).** In
`processSegment1stThru8th()`, the call `receivedAckForUnackedData()` gets the condition of the path without data: not in
SYN_RCVD, unless a TCP Fast Open server has sent data that the ACK acknowledges (8 lines with the comment). Linux agrees:
the ACK of the SYN-ACK acknowledges nothing in the write queue of the child socket, and `tcp_init_transfer()` sets the
initial window; this is from the memory of the agent, as no Linux source is on this machine. So no parameter of Linux
(D7).

- In the image of the CI (`runs/r11-module/`, `runs/r11-protocol/`, `runs/r11-preview/`, `evidence/runs/b86d44c4c6/`):
  all 387 TCP module tests pass, 387 of the 388 TCP protocol tests pass (the one marked failure), all fingerprints pass
  (1846 PASS, 1 expected ERROR), and all statistical tests pass (934 PASS, 11 SKIP). R11 moves no stored result.
- Not run: the packetdrill tests of `tcp/linux` and `tcp/packetdrill`, which need `inet-gpl`; the pull request runs
  them.

**Design questions for gate A.**

1. *The repair.* Skip the call for the ACK that completes the handshake in SYN_RCVD, as the path without data does
   (recommended). The alternative, the call with `iss + 1`, still lets Tahoe and Westwood grow by a segment.
2. *TCP Fast Open.* Its count of the SYN as 1 byte stays as it is in both paths (recommended); no fault is shown.
3. *The three tests.* Keep all three (recommended): the test of the default flavour is the guard that R15 needs.
4. *The order and the entry.* R11 lands before R15, and the entry BD-15 gets the table above (recommended).

**Gate A (2026-11-29).** The maintainer accepted the four recommendations ("all 4 is agreed"). The entry BD-15 of
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md) has the table. The commit is C19. A web agent read the
Linux source (`net/ipv4/tcp_input.c` and `tcp_minisocks.c` of the master of Linux, 2026-11-29) and confirmed the
statement of the reviewer document for a passive open without TCP Fast Open: `tcp_create_openreq_child()` sets
`snd_una = snt_isn + 1`, so in `tcp_rcv_state_process()` for `TCP_SYN_RECV` the call `tcp_ack()` takes the path
`no_queue` (`prior_packets` is 0), which calls no `tcp_cong_control()`; then `tcp_init_transfer()` sets `snd_cwnd` to
`tcp_init_cwnd()`, and only then `tcp_data_queue()` takes the data of the segment. The path of TCP Fast Open was not
read.

**Commit** (with the recommended answers): **C19: `tcp: fix: the ACK of the SYN-ACK that carries data does not grow
cwnd (RFC 5681)`** (BD-15), `TcpConnectionRcvSegment.cc`, the three tests, the reviewer document
`tests/protocol/tcp/handshake-ack-no-window-growth.md` and the release note
`doc/whatsnew/fixes/tcp-handshake-ack-no-window-growth.txt`.

**Expected baselines.** None.

**C19 and its gates (2026-11-29).** C19 is `5097235939` (`a3d4064df9` after the rebase onto `837e2876fa`), on master `a3947d6101` after C18; it carries the preview with
the reviewer document corrected to name C19. In the image of the CI (`runs/r11-c19-module/`, `runs/r11-c19-protocol/`,
`runs/r11-c19/`, `evidence/runs/5097235939/`): 387 TCP module tests pass, 387 of 388 TCP protocol tests pass (the one
marked failure), all release fingerprints give 1846 PASS and 1 expected ERROR, and all statistical tests give 934 PASS
and 11 expected SKIP. `check-pull-request.sh` finds nothing in C19.

**Gate B** approved by the maintainer on 2026-11-29 ("yes"). The repair commit of BD-15 is in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R11 lands when the maintainer asks, before R15.

#### R12: the compound queue counts the packets that enter (BD-24), prepared 2026-11-29

A background agent prepared R12 in a worktree of its own (`inet-cpp-r12`), and the assistant checked its work. Its
report is `runs/r12/prepare-report.md` of the folder of D10.

**Re-check, and a correction of §2.4.** A debug run of `netperfmeter` gives the stored values: in `TraceFile-Udp`,
`queueLength:last` -3443, `incomingPackets:count` 0 and `outgoingPackets:count` 3443 at the compound, while `queue.red`
counts 3443 incoming packets. The cause of §2.4 holds in effect, but not its mechanism and its scope:

- The network layer does not push into the interface: `Ipv4::sendPacketToNIC()` sends a message, and OMNeT++ delivers a
  message sent into a gate of a compound module to the first simple module on the path, here `red`. So
  `CompoundPacketQueueBase::pushPacket()` does not run, and the compound emits no `packetPushStarted`, but the MAC pulls
  through the compound, which emits `packetPulled`.
- Each compound queue that extends `CompoundPacketQueueBase` and gets its packets by message has the fault, not only
  `REDQueue` and `RedDropperQueue`. The main case in the stored results is `EthernetQosQueue` of the Ethernet
  interfaces. A pusher that calls `pushPacket()` of the compound counts right.

**The fault, shown.** `tests/queueing/CompoundQueue_2.test`: a simple module sends six packets by message into a
`RedDropperQueue`, and a sink pulls four. On master the compound reads `incomingPackets=0 outgoingPackets=4` and
`queueLength=-4`; with the repair `incomingPackets=6`, `queueLength=2`. `CompoundQueue_3.test` feeds the same compound
by pushes and passes before and after, so the repair counts no packet twice.

**The design (preview `b1490e2e0c` on the branch `preview/r12`, which does not land).** `CompoundPacketQueueBase` makes
its input gates of its own class (`createGateObject()`), whose `deliver()` counts a packet that arrives at the gate `in`
by emitting `packetPushStarted` and `packetPushEnded` from the compound, and then delivers the message unchanged, as
`NetworkInterface::LocalGate` does. 40 added lines in two files, two tests and a release note. No NED file changes, no
packet takes another path, and no event moves.

- In the image of the CI (`runs/r12-preview/`, `evidence/runs/b1490e2e0c/`): all fingerprints pass (1846 PASS, 1
  expected ERROR), so no event moves. 41 statistical tests move: `arptest` and `arptest2`, `dctcp` (2), `netperfmeter`
  (4), `redmarker`, `ipv6/mipv6` (2), `mipv6roaming`, `mld` (2), `ipv6/nclients` `ETH`, `pmipv6`, `pim/dm_ipv6`,
  `sm_ipv6` and `ssm_ipv6`, `voipstream`, `showcases/general/diffserv` `WithQueueing`,
  `showcases/visualizer/canvas/packetdrop`, 5 Ethernet ini files of `tests/fingerprint`, and the 14 steps of
  `tutorials/bgp`. Locally, each compound queue that moves changes its incoming counts and its queue length, and
  nothing else changes.
- All module tests in the image of the CI (`runs/r12-module/`): 840 PASS. The other 7 fail at master in that image too
  (`runs/env-check-master/`): 3 call `gawk`, which the image lacks, and 4 are the `ExternalProcess_*` tests.
- Not covered: a channel with a delay before the gate `in` (the count happens at the send), and two older faults of the
  push path that the agent found: a drop inside a submodule is not counted (N1), and a drop in `pushPacket()` subtracts
  twice (N2). No stored result has such a drop.

**Design questions for gate A.**

1. *The place and the form.* (A1) A gate of the compound counts the arrival and leaves the delivery unchanged
   (recommended: one place, no NED change, no change of behavior). (A2) The arrival becomes a `pushPacket()` of the
   compound: a fuller model, but the capacity and the dropper of the compound begin to act, and fingerprints move.
   (A3) Listen to the first submodule. (A4) Change each NED compound.
2. *The scope.* R12 counts the arrivals only; N1 and N2 become entries of their own (recommended).
3. *The entry.* A plan commit corrects §2.4 and BD-24 with the mechanism and the scope above (recommended).

**Gate A (2026-11-29).** The maintainer asked first: "why don't we do this in handleMessage? the packet is surely
delivered there, so we would not need to derive from cGate, no?" The answer: `cGate::deliver()`
(`omnetpp/src/sim/cgate.cc:483`) calls `arrived()`, and so `handleMessage()`, only for the last gate of a path; a gate
with a `nextGate` passes the message on. The gate `in` of each compound queue is connected to a submodule
(`RedMarkerQueue.ned:26`, `EthernetQosQueue.ned:55`), so the message reaches `handleMessage()` of `red` or
`classifier`, never the one of the compound. To use `handleMessage()`, each compound NED would drop its inner
connection from `in`, which is A2/A4 with its costs. Then the maintainer approved the three recommendations ("I approve,
yes"): A1, the arrivals only, and the correction of §2.4 and BD-24. N1 and N2 are the new entries BD-56 and BD-57 of
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**Commit** (with the recommended answers): **C20: `queueing: fix: a compound queue counts the packets that enter
through its input gate`** (BD-24), `CompoundPacketQueueBase.h`, `CompoundPacketQueueBase.cc`, the two tests and the
release note `doc/whatsnew/fixes/queueing-compound-queue-counts-arriving-packets.txt`.

**Expected baselines.** The 41 statistical tests above; no fingerprint.

**What C20 moves (2026-11-29).** C20 is `cd4633dcc8`, on master `a3947d6101` after C18 and C19 (`835f18f00f` after the re-record below). In the image of the
CI (`runs/r12-c20/`, `evidence/runs/cd4633dcc8/`): all release fingerprints pass (1846 PASS, 1 expected ERROR), and
the same 41 statistical tests as with the preview move, 893 pass and 11 are skipped. In each, the rows of the compound
queues change: the incoming counts, the incoming lengths and the queue length and bit length (last, max, time average),
and rows of the incoming lengths appear that a queue with 0 incoming packets did not record ("only new"). The largest
are `tutorials/bgp` `Step3` (1635 of 61202 values; 352 only new) and `Step7` (1544 of 46555; 288 only new); the
smallest `netperfmeter` `TraceFile-Udp` (13 of 4349; 4 only new), where `queueLength:last` goes from -3443 to 0 and
`incomingPackets:count` from 0 to 3443. The re-record of these values needs the approval of the maintainer.

**The re-record (2026-11-29).** The maintainer approved the re-record of exactly these values ("yes, I approve").
Master was at `837e2876fa` (documents, and the gate `check-source-lines.sh`, which passes on the series), so the series
was rebased first: C18 is `6a74edfc82`, C19 `a3d4064df9`. In the image of the CI, at C20, with `statistics` at
`44d06bde86` of R18 (`runs/record-baselines.sh` over all statistical tests, `runs/r12-record/` of the folder of D10):
41 UPDATE, 893 KEEP and 11 expected SKIP, so the update wrote exactly the 41 approved tests, and no fingerprint
changed. In `netperfmeter` `TraceFile-Udp`, `queueLength:last` is 0 and `incomingPackets:count` 3443. The statistics
went into the commit `c8f363cc0f` of the branch `topic/baseline-catch-up-defect-repairs` of `statistics`, after
`44d06bde86`. C20 is `835f18f00f`, with the obligations `statistical test whatsnew` and the trailer
`Statistical-Baseline:`; it changes no fingerprint, so it has no `Baseline changes:` lines.

**The gates (2026-11-29)**, on the head `a9a019c9d2`:

- `check-baselines.sh` with the local clones and `check-baseline-attribution.sh plan` pass, and so does
  `check-source-lines.sh`.
- The attribution run in the job copy passes (`runs/r12-attribution/`): for C18 and for C20, the parent matches the
  stored values, and the commit matches the new values (3 statistical tests and 9 fingerprint runs of C18, 41
  statistical tests of C20).
- All release fingerprints give 1846 PASS and 1 expected ERROR (`runs/r12-gate-after-record/`), and all statistical
  tests give 934 PASS and 11 expected SKIP (`evidence/runs/a9a019c9d2/` of the job copy).
- `check-pull-request.sh` has two expected violations: the `statistics` commits of R18 and R12 are not on GitHub yet.
- The module tests of the code of C20 ran with the preview in the image of the CI (840 PASS; the other 7 fail at master
  in that image too).

**Gate B** approved by the maintainer on 2026-11-30 ("yes, I approve"). The repair commit of BD-24 is in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R12 lands when the maintainer asks, through a pull
request; its `statistics` branch goes to GitHub first.

**Landing of R11, R12 and R18 (2026-11-30).** The maintainer said: "land what is repaired".

- The branch of `statistics` went to GitHub by a fast-forward (`76f97c7f..c8f363cc`), and so did the INET branch.
- After the red master of R9 and R10, the module tests and the protocol tests, with the packetdrill scripts of
  `inet-gpl`, ran on the INET branch by `workflow_dispatch` before the merge, because a pull request does not run them:
  both passed (runs 46385299254 and 46385303742).
- The pull request [#1516](https://github.com/inet-framework/inet/pull/1516) passed its 29 checks, and `Master green`
  was green after the full run of master `505449eb35` (a fix of the coverage workflow).
- "Rebase and merge" made C18 `dfc4f042f4`, C19 `04ef5ba63b` and C20 `e9b409eb00`, on master `1c6b64d368`.
- The workflow `check-baseline-masters.yml` (run 46391834380) moved master of `statistics` by a fast-forward over
  `44d06bde86` and `c8f363cc0f`, and added the mark `0bcdeccc1d`.
- This plan commit is a trivial change, and it goes to master by the push check after the full run of the new master.
  The push check had to run again after the full run, so that its status `Master green` took the green state; then
  the commit went to master.

#### R16: a connection records its initial cwnd and ssthresh (BD-3), prepared 2026-11-30

The maintainer said: "you can continue with other steps if that is possible". Background agents prepared R16, R17 and
R20 in worktrees of their own (`inet-cpp-r16`, `-r17`, `-r20`), and the assistant checked their work. The report of R16
is `runs/r16/prepare-report.md` of the folder of D10.

**Re-check.** No flavour publishes `cwnd` or `ssthresh` at the establishment: the first `cwnd` sample comes with the
first growth, a round trip later, and the first `ssthresh` sample with the first loss, if any. A connection that only
receives, and each BGP session, has no sample at all. The places: `cwnd` is set in `TcpAlgorithmBase::established()`
for each flavour with a window, and `ssthresh` lives in four places (`TcpClassicAlgorithmBase`, `TcpTahoe`,
`TcpWestwood`, `TcpVegas`). `TcpNoCongestionControl` and `DumbTcp` have neither value to publish.

**The fault, shown.** `Rfc5681InitialWindowRecorded.test` and its variants `...Tahoe`, `...Westwood`, `...Vegas` and
`...Cubic` read the first `cwnd` and `ssthresh` of each host: with `initialCwnd = 2` and `initialSsthresh = 8000`, they
must be 2000 and 8000, at the time of the establishment. Before the repair all five fail at the first step: the first
`cwnd` of host A is 3000 (4000 with `TcpCubic`), at the first ACK of data. A mutation check shows that the `ssthresh`
steps read the signal too.

**The design (preview `c06f9d17d6` on the branch `preview/r16`, which does not land).** `TcpAlgorithmBase::established()`
emits `cwnd` after it sets the initial window, and the four flavours that own `ssthresh` emit it in their
`established()` (`TcpVegas` gets one): +25 and -2 lines in 8 files. No state, timer, parameter or NED file changes, so
no event moves. Four test descriptions and the reviewer document of R11, which said that the model publishes no initial
value, are corrected.

- In the image of the CI (`runs/r16-module/`, `runs/r16-protocol/`, `runs/r16-preview/`, `evidence/runs/c06f9d17d6/`):
  387 TCP module tests pass, 392 of 393 TCP protocol tests pass (the one marked failure), all fingerprints pass (no
  move), and 85 statistical tests move. In each, only the rows `cwnd:vector:*` and `ssthresh:vector:*` of the
  established connections change, by one sample at the front.
- The default `initialSsthresh` is 4294967295, so the first sample makes the sum, the mean and the standard deviation
  of each `ssthresh` vector very large.

**Design questions for gate A.**

1. *The place.* `cwnd` once in `TcpAlgorithmBase::established()`, `ssthresh` in the four flavours that own it
   (recommended). The alternative moves `ssthresh` into the base state, which changes three message files.
2. *The flavours without the values.* `TcpNoCongestionControl` and `DumbTcp` publish nothing (recommended).
3. *The first `ssthresh` value.* Publish it as it is, 4294967295 by default (recommended: the record starts with the
   initial threshold, as BD-3 asks; the cost is the very large sum, mean and standard deviation). The alternative
   publishes nothing while the threshold is "infinite".
4. *The tests and documents.* The five tests, the reviewer document, the release note and the four corrected
   descriptions (recommended).
5. *A TCP Fast Open server* publishes its first values at the SYN, where it sets its window (accept, recommended).

**Gate A (2026-11-30).** The maintainer saw the diff of the preview and approved the design with the five recommended
answers ("Yes, approve"): `cwnd` once in `TcpAlgorithmBase::established()` and `ssthresh` in the four flavours that
own it; `TcpNoCongestionControl` and `DumbTcp` publish nothing; the first `ssthresh` sample is the initial threshold as
it is, 4294967295 by default; the five tests, the reviewer document, the release note and the four corrected
descriptions; and a TCP Fast Open server publishes its first values at the SYN. The commit is C22.

**Commit** (with the recommended answers): `tcp: fix: a connection records its initial cwnd and ssthresh` (BD-3), with
the obligations `statistical test whatsnew` and the trailer `Statistical-Baseline:`.

**Expected baselines.** The 85 statistical tests; no fingerprint.

**What C22 moves (2026-11-30).** C22 is `61d136a8be`, local, after the plan commits of R13 at the head of the pull
request #1524. In the image of the CI (`runs/r16-c22-module/`, `-module-tcpapp/`, `-protocol/`, `runs/r16-c22/`,
`evidence/runs/61d136a8be/`): the 379 TCP module tests and the 8 `tcpapp_lifecycle` tests pass; 392 of the 393 TCP
protocol tests of `tcp/rfc`, `tcp/parameter` and `tcp/app` pass (the one marked failure); the 1847 release fingerprint
runs give 1846 PASS and 1 expected ERROR, so no event moves; 85 statistical tests move, the same 85 as with the
preview. A measurement of the update (`runs/r16-update-measure/`, nothing committed) gives the moved rows:

- In the 85 files, 2663 connections get one sample more at the front of `cwnd:vector` and of `ssthresh:vector`: their
  `count`, `sum`, `sumweights`, `mean` and `starttime` move, and `min`, `max`, `endtime` and `stddev` where the new
  sample sets them.
- 2534 of the 2663 connections had no `ssthresh` sample before; now they have the one sample 4294967295. In each
  connection, `ssthresh:vector:max` becomes 4294967295, and the sum, the mean and the standard deviation become large:
  in `examples/ethernet/arptest` `ARPTest`, the mean of `client.tcp.conn-2` goes from 11765 to 477229046.
- 43 rows of other vectors (`rtt`, `queueingTime`, `endToEndDelay`, `incomingDataRate`, `outgoingDataRate`,
  `throughput`, `nav`, `utilization`) in 12 of the 85 files change in the last digits only (relative 1e-16 to 3e-14).
  No count changes, and the fingerprints show that no event moves. Probably the new samples change the blocks of the
  vector file, and so the order of the additions of a sum.
- The update tool also wrote the three QUIC copy files of R13 again; they are restored (TR-BASELINE-PARENT).

**The re-record (2026-11-30).** The maintainer approved the re-record of exactly these 85 files ("I approve these
changes"). The measurement of the update above is the record: the statistics commit `e4bd529b61` holds the 85 files,
after the commit `0e445c8692` of R13 on the branch of `statistics`. C22 is now `2c3c005564`, with the obligations
`statistical test whatsnew` and the trailer `Statistical-Baseline: e4bd529b61…`. `check-baselines.sh` passes with the
local clone, and the attribution plan names 85 statistical tests.

**The gates (2026-11-30)**, in the image of the CI at the head `ccdc700715`:

- The attribution run (`runs/r16-attribution/`): the 85 tests pass at the parent against `0e445c8692` and at C22
  against `e4bd529b61`; the test of R13 passes as before.
- All release fingerprints (`runs/r16-gate-after-record/`): 1846 PASS and 1 expected ERROR.
- All statistical tests (`evidence/runs/ccdc700715/`): 934 PASS and 11 expected SKIP; nothing unexpected.

**Gate B** approved by the maintainer on 2026-11-30, with the landing together with R13 in the pull request #1524
("yes", to the question whether R16 joins that landing). The repair commit of BD-3 is in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**Landing of R13 and R16 (2026-11-30).**

- The branch of `statistics` went to GitHub by fast-forwards (`c8f363cc..0e445c86..e4bd529b`), and so did the INET
  branch; the pull request [#1524](https://github.com/inet-framework/inet/pull/1524) holds both changes.
- Master moved three times during the landing (workflows, documents and plans only), so the series was rebased each
  time. The last move, `1f728d0194`, made the merge queue the way to land (PR-LAND-WAYS): the required checks are
  aggregate checks of the new workflows, so the pull request got the rebased series again.
- The debug fingerprints of the head in the image of the CI passed (`runs/r13-r16-landing/`), and the required checks
  of the pull request passed. The maintainer put #1524 into the merge queue, and the queue merged it at 20:59 UTC: C21
  `adfd99ce3b` and C22 `c1d5ede7d9`, on master `7cb5a6c643`.
- The workflow `check-baseline-masters.yml` (run 46511991112) moved master of `statistics` by a fast-forward over
  `0e445c8692` and `e4bd529b61`, and added the mark `7b7e9dcf`.
- This plan commit goes to master with the pull request of R17.

#### R17: the SACK recovery publishes `unacked` when it sends new data (BD-10), prepared 2026-11-30

A background agent prepared R17 (report `runs/r17/prepare-report.md`), and the assistant checked its work.

**Re-check, and a correction of BD-10.** `Rfc6675Recovery::stepC()` and its Limited Transmit loop call `sendSegment()`,
which moves SND.MAX but does not emit `unacked`; the other send paths emit it, and a retransmission needs no sample,
because it leaves SND.MAX - SND.UNA as it is. The sentence of BD-10 that `unacked` does not change for a second is not
exact: the ACKs publish it. What is missing are the samples of the new data that step (C) and the Limited Transmit send
between two ACKs: 247 samples of conn-17 of `bulktransfer` `inet_inet_2b`. The new data of the tail loss probe
(`sendTlpProbe()`) has the same gap.

**The fault, shown.** `Rfc6675RecoveryUnackedFollowsSends.test` (the default, RACK, which reaches step C) and
`...Dupthresh.test` (which reaches the Limited Transmit too): at each ACK, the last `unacked` must equal the bytes sent
and not acknowledged. Before the repair both fail (20000 against 21000 bytes, at 0.40134256 s and 0.40125632 s); with
it, both pass. Each of the two places is needed.

**The design (preview `4c1fef6366` on the branch `preview/r17`, which does not land).** After each segment of new data
in step (C) and in the Limited Transmit, `emit(unackedSignal, snd_max - snd_una)`: 6 lines in `Rfc6675Recovery.cc`. No
event moves.

- In the image of the CI (`runs/r17-module/`, `runs/r17-protocol/`, `runs/r17-preview/`, `evidence/runs/4c1fef6366/`):
  387 TCP module tests pass, 389 of 390 TCP protocol tests pass (the one marked failure), all fingerprints pass (no
  move), and 23 statistical tests move, in the rows `unacked:vector:*` only, as the agent predicted.

**Design questions for gate A.**

1. *Which sends publish.* Only new data of step (C) and the Limited Transmit (recommended). Each send of step (C), also
   a retransmission, as before `d6da042a42`, adds 2853 repeated samples in the same 23 files.
2. *The tail loss probe.* A new entry, repaired later (recommended: it is no send of the recovery and moves other
   files), or the same commit.
3. *The tests.* Keep both (recommended).
4. *The entry.* BD-10 gets the correction above (recommended).

**Gate A (2026-11-30).** The maintainer saw the diff of the preview and approved the design with the four
recommended answers ("I approve R17"): only the new data of step (C) and of the Limited Transmit publishes `unacked`;
the tail loss probe is the new entry BD-59 of [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md), repaired
later; both tests stay; and BD-10 gets the correction above. The commit is C23.

**Commit** (with the recommended answers): `tcp: fix: the RFC 6675 recovery publishes unacked when it sends new data`
(BD-10), with the obligations `statistical test whatsnew` and the trailer `Statistical-Baseline:`.

**Expected baselines.** The 23 statistical tests; no fingerprint.

**What C23 moves (2026-11-30).** C23 is `27ec625c4a`, local, after the commits of R16 at the head of the pull
request #1524. In the image of the CI (`runs/r17-c23-module/`, `-protocol/`, `runs/r17-c23/`,
`evidence/runs/27ec625c4a/`): the 387 TCP module tests pass (`tcp_*` and `tcpapp_lifecycle`); 394 of the 395 TCP
protocol tests of `tcp/rfc`, `tcp/parameter` and `tcp/app` pass (the one marked failure); the 1847 release
fingerprint runs give 1846 PASS and 1 expected ERROR, so no event moves; 23 statistical tests move, the same 23 as
with the preview. A measurement of the update (`runs/r17-update-measure/`, nothing committed) gives the moved rows:

- In the 23 files, the `unacked:vector` rows of 73 connections move: `count`, `sum`, `sumweights`, `mean` and
  `stddev` in each, `max` in 68 and `endtime` in 6. In `examples/inet/bulktransfer` `inet_inet_2b`, server conn-17
  goes from 4750 to 4997 samples, and its maximum from 28800 to 33120 bytes.
- 102 rows of other vectors (`rtt`, `srtt`, `rttvar`, `rcvSeq`, `rcvAck`, `sndNxt`, `queueingTime`, `endToEndDelay`,
  `incomingDataRate`) in 7 of the 23 files change in the last digits only (relative 1e-16 to 2.1e-14), as with R16.
  Some of them go back to the stored value of before R16: the sum of `rtt` of server conn-17 of `inet__inet` was
  278.53999999999996, R16 made it 278.54, and C23 makes it 278.53999999999996 again. So the last digit follows the
  blocks of the vector file, not a value of the model.
- The update tool also wrote the three QUIC copy files of R13 again; they are restored (TR-BASELINE-PARENT).

**The re-record (2026-11-30).** The maintainer approved the re-record of exactly these 23 files ("I approve
them"). The measurement of the update above is the record: the statistics commit `e1c3e979ef` holds the 23 files,
after the commit `e4bd529b61` of R16 on the branch of `statistics`. C23 has the obligations `statistical test
whatsnew` and the trailer `Statistical-Baseline: e1c3e979ef…`. `check-baselines.sh` passes with the local clone.
Master moved to `1f728d0194` (workflows, documents and a plan: the landing goes through the merge queue), and the
series was rebased; C23 is now `981659de18`. After the landing of R13 and R16, the statistics commit moved onto the
new master of `statistics` as `e07b15e02d` (the same tree as `e1c3e979ef`), and C23 with its new pin is `f0a591dd66`.

**The gates (2026-11-30)**, in the image of the CI at the head `40d0ead0c0` before that rebase (the same tree apart
from the workflows):

- The attribution run (`runs/r17-attribution/`): the 23 tests pass at the parent against `e4bd529b61` and at C23
  against `e1c3e979ef`; the tests of R13 and R16 pass as before.
- All release fingerprints (`runs/r17-gate-after-record/`): 1846 PASS and 1 expected ERROR.
- All statistical tests (`evidence/runs/40d0ead0c0/`): 934 PASS and 11 expected SKIP; nothing unexpected.

**Gate B** approved by the maintainer on 2026-11-30, with the landing after the pull request #1524 ("yes, I
approve"). The repair commit of BD-10 is in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md). R17 lands
through a pull request of its own, through the merge queue.

**Landing of R17 (2026-12-01).**

- The branch of `statistics` went to GitHub by a fast-forward (`e4bd529b..e07b15e0`), and the INET branch became the
  pull request [#1541](https://github.com/inet-framework/inet/pull/1541), with the plan commit of the landing of R13
  and R16.
- The required checks of #1541 passed on 2026-11-30, but the pull request did not enter the merge queue: `gh pr merge`
  asks for auto-merge, which the repository does not allow, and the script of the wait hid the error. On 2026-12-01
  the assistant put it into the queue with the GraphQL mutation `enqueuePullRequest` at 08:28 UTC; the script uses it
  now. In the merge group the workflows "Test: unit", "Test: packet" and "Test: queueing" ended as failures in their
  job "Test map" ("error: no records of split 0"), but each required check passed.
- The queue merged #1541 at 09:24 UTC: C23 `3e44feca76`, on master `70b2a3a7b1`.
- The workflow `check-baseline-masters.yml` (run 46616100740) moved master of `statistics` by a fast-forward over
  `e07b15e02d`, and added the mark `7c44ee5e`.
- This plan commit goes to master with the pull request of R20.
- Master had moved before the merge by workflows, scripts and documents only (`186f72e229`, `a516ebeaa9`,
  `ee4b0f2b0a`), so the measurements of C24 and of the previews of R21 and R22 stay valid. After the rebase onto
  `70b2a3a7b1`, C24 is `42962af605`.

#### R20: the floor 2*SMSS of the ssthresh after a loss counts SMSS without the timestamp option (BD-6), prepared 2026-11-30

A background agent prepared R20 in the worktree `inet-cpp-r20` (report `runs/r20/prepare-report.md` of the folder of
D10), and the assistant checked its work. The preview is the commit `8665789ec4` on the branch `preview/r20`.

**Re-check, and a correction of BD-6.** The code is as BD-6 says, but the entry is wrong in two points. First,
`snd_effmss` is 12 bytes smaller than `snd_mss` in nearly every connection, because the timestamp option is on each
segment (`5118cd85ec`, `timestampSupport = true`); so "no result changes" is false. Second, the floor of equation (4)
of RFC 5681 has three places, not two:

| Function | Formula on the head | Used at |
| --- | --- | --- |
| `TcpAlgorithmBase::calculateSsthresh(bytes)` | `max(bytes/2, 2*snd_effmss)` | the third duplicate ACK without SACK |
| `TcpClassicAlgorithmBase::calculateSsthreshForRto()` | `max((snd_max - snd_una)/2, 2*snd_mss)` | the first timeout of a segment |
| `TcpAlgorithmBase::calculateSsthreshForFastRecovery()` | `max(getFlightSize()/2, 2*snd_mss)` | the entry of the SACK recovery (the default) and the tail loss probe |

So in the default configuration (`TcpNewReno`, SACK and timestamps on), the floor is 2920 at a timeout and at a fast
retransmit, but 2896 at a fast retransmit without SACK. The two floors with `snd_mss` came two days before
`ecd0f4c8ed`, which converted the other uses of SMSS to `snd_effmss` and named the reading.

**What SMSS means.** RFC 5681 section 2: SMSS is "the size of the largest segment that the sender can transmit",
without "the TCP/IP headers and options". RFC 1122 section 4.2.2.6 (the effective send MSS) and RFC 6691 section 2 ("the
sender MUST reduce the TCP data length to account for any IP or TCP options that it is including") agree. With the
timestamp option on each segment, SMSS is 1448 where the MSS option is 1460. The initial window, the growth and the
loss window of the model already count `snd_effmss`.

**The fault, shown.** `Rfc5681TimeoutThresholdSmss.test` (a timeout) and `Rfc5681FastRetransmitThresholdSmss.test` (a
fast retransmit with SACK) read FlightSize and SMSS from the wire. Before the repair both fail with ssthresh 2920
against 2896; with it, both pass. `Rfc5681FastRetransmitThresholdSmssReno.test` (without SACK) passes before and
after, as a guard. `tcp/parameter/recovery/TcpFrtoEnabledOff.test` asserts 2920 and changes to 2896.

**The design (preview `8665789ec4`).** `calculateSsthreshForRto()` returns `calculateSsthresh(snd_max - snd_una)`, and
`calculateSsthreshForFastRecovery()` returns `calculateSsthresh(conn->getFlightSize())`: 3 lines in 2 files, so one
function has equation (4). No parameter changes, and `TcpCubic` keeps its own formulas.

- In the image of the CI on the base of 2026-11-30 (before R16): 8 fingerprint runs move (`bulktransfer` `inet__inet`,
  `inet_inet_2a`, `inet_inet_2b`; `nclients/filetransfer.ini` run 0; `tcpclientserver` `inet-newreno` and `inet-reno`
  runs 5 and 6), and 7 statistical tests (`ethernet/arptest`, `bulktransfer` 3, `flatnet`, `nclients/filetransfer.ini`,
  `shutdownrestart` `TCP` run 0). Each difference starts with a floor that is 24 bytes lower (2920 to 2896).
- The commit of R20 is measured again on the branch after R16 and R17, because R16 adds the first `ssthresh` sample to
  the same vectors.

**Design questions for gate A.**

1. *The reading of SMSS.* The floor counts `snd_effmss` (recommended). The alternative keeps `snd_mss` and closes
   BD-6 with no change.
2. *The scope.* (A) only the timeout, as BD-6 says: 6 runs, but the default then has 2896 at a timeout and 2920 at a
   fast retransmit, and the second test fails. (B) both functions (recommended): 2 more runs, the same statistical
   tests. (C) two commits: more attribution work for the same result.
3. *The tests.* The three tests and the new expectation of `TcpFrtoEnabledOff.test` (recommended).
4. *Findings left out of R20.* One new entry for each, repaired later (recommended): `snd_mss` where SMSS is meant in
   `TcpTahoe`, `TcpWestwood`, `TcpVegas`, `DcTcp`, `calculateSsthreshForEce()` and `Rfc6582Recovery`; and the probe of the
   tail loss probe, which starts at `snd_max - snd_mss` and so sends the last 12 bytes of the segment before the last.
5. *The assertion at the ACK of a FIN that went alone* (the finding below): a new entry with a change of its own, one
   line out of `Rfc6675Recovery::stepA()` and the test `Rfc6675FinAckedInRecovery.test` (recommended: it is older than
   R20 and independent of it, and it moves no stored result), or a part of R20.
6. *The re-record.* Ask for the exact values after the image of the CI measures the commit on the branch
   (recommended).

**Gate A (2026-12-01).** The maintainer saw the diff of the preview and approved the design with the six recommended
answers ("I approve this with your recommendations"): the floor counts `snd_effmss`; both functions call
`calculateSsthresh()`; the three tests stay and `TcpFrtoEnabledOff.test` expects 2896; BD-6 gets the correction above;
the other uses of `snd_mss` where SMSS is meant are the new entry BD-60, and the start of the probe of the tail loss
probe is the new entry BD-61, both repaired later; the assertion at the ACK of a FIN that went alone is the new entry
BD-62 with a change of its own, R22 (step 22 of §6.2); and the re-record waits for the measurement of the commit on the
branch. The commit is C24.

**Commit** (with the recommended answers): `tcp: fix: the floor of ssthresh counts SMSS without the timestamp option
(RFC 5681)` (BD-6), with the obligations `fingerprint statistical test whatsnew`, the trailer `Statistical-Baseline:`
and the list `Baseline changes:`.

**What C24 moves (2026-12-01).** C24 is `78b061b2b6`, on the branch after R17. In the image of the CI (`runs/r20-c24*`
of the folder of D10, `evidence/runs/78b061b2b6/`): 387 TCP module tests pass; 397 TCP protocol tests pass, with the
one expected failure; the same 8 fingerprint runs as the preview move (22 values: `tplx`, `~tNl` and `~tND` of 6 runs,
`tplx` and `~tND` of `tcpclientserver` `inet-newreno` and `inet-reno` run 5), and 1838 pass; the same 7 statistical
tests as the preview move, and 927 pass. R16 did not change the list.

The update, run as a measurement (`runs/r20-update-measure/`; the job copy holds the new values, nothing is
committed), writes the 22 fingerprint values and exactly the 7 `.sca` files, with no added and no removed row:

| Statistical test | Changed rows | What moves |
| --- | --- | --- |
| `ethernet/arptest` `ARPTest` | 4 of 8912 | `ssthresh` of `client` conn-6: the minimum 2920 to 2896, and its mean, sum and stddev |
| `inet/flatnet` `General` | 8 of 53601 | the same for `cli[0]` conn-171 and `cli[1]` conn-173 |
| `inet/shutdownrestart` `TCP` | 12 of 7301 | the same for `cli[0]` conn-9, `cli[1]` conn-11 and `srv` conn-10 |
| `inet/bulktransfer` `inet__inet` | 1433 of 5765 | the floor 2920 to 2896 at `client2` conn-15 and `server` conn-18 and -19 changes the later window, so the packets, the queues and the delays of 24 connections move |
| `inet/bulktransfer` `inet_inet_2a`, `inet_inet_2b` | 1449 of 5765 each | the same, with the floor 2904 to 2880 (an MSS option of 1452) |
| `inet/nclients` `filetransfer.ini` `Filetransfer` | 913 of 9106 | the floor 2920 to 2896 at `cli[1]` conn-24 changes the later window of 32 connections |

`baseline_summary.py`: "statistical tests changed, large (4; examples/inet 4)" and "statistical tests changed, minor
(3; examples/inet 2, examples/ethernet 1): ssthresh:vector:mean, ssthresh:vector:min, ssthresh:vector:stddev,
ssthresh:vector:sum". The re-record waits for the approval of the maintainer.

**The re-record (2026-12-01).** The maintainer approved the re-record of exactly these values ("I approve the
re-record"). The `statistics` commit `8160a3491c` holds the 7 files, on the master of `statistics` `7c44ee5e` (job copy
and the clone of the worktree). C24 got the 22 fingerprint values of the update, the obligations
`fingerprint statistical test whatsnew`, the trailer `Statistical-Baseline: 8160a3491c…` and the list
`Baseline changes:`; C24 is now `e7ef08505d`, and C25 of R22 after it is `df42037931`. `check-baselines.sh` passes.

**The gates (2026-12-01)**, in the image of the CI at the head `df42037931`:

- The attribution run (`runs/r20-attribution/`): the parent `3bad7b3a0d` and C24 each pass their own expectations, 7
  statistical tests and 18 fingerprint tests.
- All release fingerprints (`runs/r20-gate-after-record/`): 1846 PASS and 1 expected ERROR.
- All statistical tests (`evidence/runs/df42037931/`): 934 PASS and 11 expected SKIP; nothing unexpected.

**Gate B** of R20 and R22 approved by the maintainer on 2026-12-01, with their landing together in one pull request
through the merge queue ("yes"). The repair commits of BD-6 and BD-62 are in
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).
Master moved to `6c640b178c` after the gates (two workflows of the Claude agent only), so the series was rebased and
the gates stay valid: C24 is now `4106d3102a` and C25 is `10dd915268`.

#### A finding of R20: an assertion at the ACK of a FIN that went alone (older than R20), 2026-11-30

A protocol test of R20 stopped in a debug build with the assertion `seqLE(begin, seqNum) && seqLE(seqNum, end)` of
`TcpSackRexmitQueue::discardUpTo()` (`TcpSackRexmitQueue.cc:81`). A background agent found the cause (report
`runs/rexmit-assert/report.md` of the folder of D10), and the assistant read the code that it names.

- **The cause.** `Rfc6675Recovery::stepA()` calls `discardUpTo(snd_una)` when an ACK ends the SACK recovery.
  `sendFin()` sends a FIN that goes alone, but no caller puts it into the rexmit queue. When the ACK of that FIN ends
  the recovery, `snd_una` is one past the end of the queue, and the assertion fails. `processAckInEstabEtc()` discarded
  the acknowledged data before, at `TcpConnectionRcvSegment.cc:1795`, so the discard of `stepA()` does nothing in each
  other case.
- **Older than R20.** The fault occurs on the source of master at the same event, with the old lower limit. In 24
  variants of the scenario, 12 stop on master; the 12 others close after the recovery, or have no SACK recovery. The
  first report, "with the old limit it does not stop", was wrong: that run ended at a failed step of the test before
  the ACK of the FIN. A release build has no assertion, and the queue gets `begin > end` on a connection that sends no
  more data.
- **The stored runs.** No stored fingerprint run or statistical run of R20 reaches the case.
- **The proposed repair.** Delete the discard in `stepA()` (`repair-stepA.diff`). With it, the 24 variants and 15
  variants with the FIN on the last data segment pass, 693 of 694 TCP protocol tests pass (the one marked failure), and
  368 of 378 TCP module tests pass (the 10 that print "Network hash" on this machine). The event logs of four scenarios
  are identical with and without the repair.
- **The proposed test.** `Rfc6675FinAckedInRecovery.test`: it fails on master in a debug run and passes with the repair.
- **Decided at gate A of R20 (2026-12-01).** The fault is the new entry BD-62, and the change R22 (step 22 of §6.2)
  repairs it with `repair-stepA.diff` and the test `Rfc6675FinAckedInRecovery.test`.
- **The preview of R22** is the commit `0d072ca464` on the branch `preview/r22`, on top of C24: the repair, the test,
  the reviewer document `tests/protocol/tcp/fin-acked-in-sack-recovery.md` and the release note
  `doc/whatsnew/fixes/tcp-fin-acked-in-sack-recovery.txt`. Gate A of R22 asks for the approval of this diff.
- **What the preview of R22 moves: nothing.** In the image of the CI, with the values of the update of R20 in place
  (`runs/r22-preview*` of the folder of D10, `evidence/runs/0d072ca464/`): 1846 fingerprint runs pass and the one
  expected error; 387 TCP module tests pass; 398 TCP protocol tests pass, the new test among them in debug, with the
  one expected failure; 934 statistical tests pass and 11 skip.
- **The previews after the landing of R17.** The previews of R21 and R22 moved onto the rebased C24 `42962af605`:
  `preview/r21` is `46099eadc7` and `preview/r22` is `750f9b10cb`, with the same files.
- **Gate A of R22 (2026-12-01).** The maintainer saw the diff of the preview and its measurement, and approved the
  design ("I approve R22"): the discard of `stepA()` goes, and the test, the reviewer document and the release note
  come with it. R22 moves no stored result, so it needs no re-record. The commit is C25.

#### R21: step (2) of RFC 6675 tests `IsLost(HighACK + 1)` at SND.UNA (BD-9), prepared 2026-12-01

A background agent prepared R21 in the worktree `inet-cpp-r21` (report `runs/r21/prepare-report.md` of the folder of
D10), and the assistant checked its work. The preview is the commit `91e57b1250` on the branch `preview/r21`, on top
of C24.

**Re-check.** The place holds: `Rfc6675Recovery.cc:337` (line 332 before R17), `receivedDuplicateAck()`, step (2),
`isLost(state->snd_una + 1)`. RFC 6675 section 2 defines HighACK as the highest byte that is cumulatively acknowledged,
so HighACK + 1 is SND.UNA. No other call of `isLost()` (`setPipe()` rule (a), `nextSeg()` rule (1.a)), no code of
`TcpSackRexmitQueue` and no code of RACK has the same shift.

**A correction of BD-9 and of step 21.** BD-9 says that the results are the same, because the segment at SND.UNA is
never SACKed. That holds only for the loss detection by DupThresh, which counts the SACKed bytes above a byte. With
RACK, the default, `isLost(x)` is the lost mark of the segment that holds `x`. When the segment at SND.UNA is 1 byte
long, SND.UNA + 1 is a byte of the next segment, so the two calls answer differently when RACK marked the segment at
SND.UNA and not the next one. Step 21 says that the first attempt moved run 0 of `shutdownrestart` `TCP`. That was
true before R18: with the ini file of before R18, at 6.094179 s, `cli[0]` conn-9 has a keystroke of 1 byte at SND.UNA
that RACK marks lost, and a probe of 5 bytes above it is SACKed. Today the recovery starts one event later, from the
reordering timer of RACK; with the repair it starts at the ACK. Since R18 the run draws other values and does not
reach the case.

**The fault, shown.** `Rfc6675RecoveryStepTwoAtSndUna.test`: host A (no timestamps, Nagle on) sends 1 byte, a
full-sized segment and 500 bytes that Nagle holds; the relay removes the byte once. At the first duplicate ACK RACK
marks the byte lost, and DupThresh is not reached, so step (2) decides. The first data segment of host A after that
ACK must be the retransmission of the byte. Before the repair the test fails at 0.25618304 s: the Limited Transmit
sends the held bytes first. With the repair it passes.

**The design (preview `91e57b1250`).** `isLost(state->snd_una)`, with a comment that cites RFC 6675 section 5 step
(2) and says why SND.UNA + 1 is wrong. One line; also the test, the reviewer document
`tests/protocol/tcp/sack-recovery-step-two-at-snd-una.md` and the release note
`doc/whatsnew/fixes/tcp-sack-recovery-step-two-at-snd-una.txt`.

- Local tests, debug: `tcp/rfc/` 52 of 53 pass (the one expected failure), `tcp/parameter/` 342 pass, 376 of 386 TCP
  module tests pass (the ten that print an extra `Network hash` line on this machine).
- No stored result is expected to move: a build that writes a line where the two calls differ ran 1645 of the 1847
  stored fingerprint runs and the 111 stored statistical configurations with TCP, and no run reaches the case. The
  image of the CI measures the preview.

**A finding of R21.** In the case of the old run 0, the repair sends the retransmission at the ACK, and the reordering
timer of RACK, which the same ACK armed with no delay, then presumes that retransmission lost and sends it again at the
same instant. No stored run reaches it, and the test of R21 does not reach it either.

**Design questions for gate A.**

1. *The class.* `fix` (recommended): the sender sends new data before the retransmission of a segment that RACK
   marked lost, which is wrong today. The plan proposed `change`.
2. *The finding.* A new entry, BD-63, repaired later (recommended); or a second change of the RACK code in R21.
3. *The test.* One test with RACK (recommended); with DupThresh both calls answer the same, so a test there shows
   nothing.
4. *The entry.* BD-9 and step 21 get the corrections above (recommended).
5. *The baselines.* If the image of the CI moves a result, ask for the exact values (recommended); else the commit has
   no `Statistical-Baseline:` trailer.

**Commit** (with the recommended answers): `tcp: fix: step (2) of RFC 6675 tests IsLost(HighACK + 1) at SND.UNA`
(BD-9), with the obligations `test whatsnew`.

**What the preview moves: nothing (2026-12-01).** In the image of the CI, the preview on C24 with the values of the
update of R20 in place (`runs/r21-preview*` of the folder of D10, `evidence/runs/91e57b1250/`): 1846 fingerprint runs
pass and the one expected error; 387 TCP module tests pass; 398 TCP protocol tests pass, the new test among them, with
the one expected failure; 934 statistical tests pass and 11 skip. After the landing of R17 the preview is
`46099eadc7`.

**Gate A (2026-12-01).** The maintainer saw the diff of the preview and its measurement, and approved the design with
the five recommended answers ("I approve R21"): the class `fix`; the second retransmission is the new entry BD-63 of
[baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md), repaired later; one test, with RACK; BD-9 and step 21
get the corrections above; and the commit has no `Statistical-Baseline:` trailer, because no stored result moves.
The commit is C26.

**The gates (2026-12-01)**, in the image of the CI at C26 `808070c7f8`, on top of C25 of R22 (no re-record, so no
attribution run):

- All release fingerprints (`runs/r21-gate/`): 1846 PASS and 1 expected ERROR.
- The TCP module tests (`runs/r21-gate-module/`): 387 PASS. The TCP protocol tests, debug (`runs/r21-gate-protocol/`):
  399 PASS, the tests of R20, R21 and R22 among them, and the one expected failure.
- All statistical tests (`evidence/runs/808070c7f8/`): 934 PASS and 11 expected SKIP; nothing unexpected.

**Gate B** approved by the maintainer on 2026-12-01, with the landing in the pull request #1546 together with R20 and
R22 ("yes, I approve"). The repair commit of BD-9 is in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**Landing of R20, R21 and R22 (2026-12-01).**

- The branch of `statistics` went to GitHub by a fast-forward (`e07b15e0..8160a349`), and the INET branch became the
  pull request [#1546](https://github.com/inet-framework/inet/pull/1546) with R20 and R22; R21 joined it after its
  gate B, before the checks of #1546 started.
- The script of the wait put #1546 into the merge queue by the GraphQL mutation when the required checks passed, and
  the queue merged it at 12:01 UTC, on top of `bf32ef5f54` (the repair of the job "Test map" of the merge group): C24
  `5be047aed2`, C25 `67e0ec8fed` and C26 `1d91b3d965`, on master `f8c809358f`.
- The workflow `check-baseline-masters.yml` (run 46642048247) moved master of `statistics` by a fast-forward over
  `8160a3491c`, and added the mark `832f8d68`.
- This plan commit goes to master with the next pull request.

#### R19: the deprecated alias parameters go (BD-34), prepared 2026-12-01

A background agent prepared R19 in the worktree `inet-cpp-r19` (report `runs/r19/prepare-report.md` of the folder of
D10), and the assistant checked its work. The preview is two commits on the branch `preview/r19`, on top of
`516e8adce9`: `8b185d759b` (the uses, 70 files) and `ad194ca4c7` (the removal, 14 files). `check-pull-request.sh`
passes on them, `check-classification.sh` among its gates.

**What the old names do** (`TcpConnection::configureStateVariables()` on the head):

| Setting | Effect |
| --- | --- |
| `increasedIWEnabled = false`, `ecnWillingness = false` | nothing |
| `increasedIWEnabled = true` | `initialWindow` "rfc2001" or "rfc3390" becomes "rfc3390"; "rfc6928" is an error. So nothing for `Tcp` (default "rfc3390"), a real change for `LegacyTcp` (default "rfc2001"), an error for `LinuxTcp` |
| `ecnWillingness = true` | `tcpEcnMode` "off" or "passive" becomes "rfc3168"; another mode is an error |

**The uses** (111 lines in 82 files): 39 module tests (`LegacyTcp`) get `initialWindow = "rfc3390"` for
`increasedIWEnabled = true`; 10 module tests and the examples `redmarker` and `dctcp` get `tcpEcnMode = "rfc3168"` for
`ecnWillingness = true`; a line that sets `false` goes, in 13 module tests and 6 example ini files; the users guide,
the developers guide and the comments of `Tcp.ned` name `initialWindow`. The module test `tcp_iw_4` and the six
protocol tests `TcpIncreasedIWEnabled{Off,On,Conflict}` and `TcpEcnWillingness{Off,On,Conflict}` test only the
aliases, so the second commit deletes them with their rows of `parameters.md`; `TcpInitialWindowRfc3390` and
`TcpTcpEcnModeRfc3168` keep the claims of the new values.

**The removal**: the two parameters of `Tcp.ned`, their reads and their two errors in `TcpConnectionUtil.cc`, the state
variable `increased_IW_enabled` and its line of the state dump. The state variable `ecnWillingness` stays: it is
derived from `tcpEcnMode`. A new release note `doc/whatsnew/incompatible/tcp-increasediwenabled-ecnwillingness-removed.txt`
says what to write in place of each line.

**A correction of §5 (the risk for users).** The table of §5 says that an ini file that sets a removed parameter
gets an error. It does not: OMNeT++ runs, and at the end it writes the warning "configuration entry had no effect"
and exits with 0 (`unused-entry-check = warning`, the default). A user who misses the warning gets another result in
silence: with `LegacyTcp` the initial window falls from 3 segments to 1, and with `ecnWillingness = true` the host no
longer requests ECN. The release note names `unused-entry-check = error`.

- Local tests of the agent, debug: the 62 changed module tests pass, and the 17 protocol tests of the initial window,
  the initial cwnd, the initial ssthresh and `tcpEcnMode` pass.
- No stored result may move. The stored fingerprint runs of the changed examples: `ber` (2), `dctcp` (2),
  `netperfmeter` (4), `redmarker` (1), `tcpwindowscale` (2); no statistical test names these examples.
- In the image of the CI, at `ad194ca4c7` (`runs/r19-preview*` of the folder of D10, `evidence/runs/ad194ca4c7/`):
  1846 fingerprint runs pass and the one expected error, so no fingerprint moves; 386 TCP module tests pass (one less:
  `tcp_iw_4` goes); 393 TCP protocol tests pass with the one expected failure (six less: the tests of the aliases go);
  934 statistical tests pass and 11 skip.

**Design questions for gate A.**

1. *The risk.* Accept the warning of OMNeT++, the release note, and the correction of §5 (recommended); or also set
   `unused-entry-check = error` in the ini files of INET, a wider policy; or keep a parameter that only throws an
   error, which D-120 does not allow.
2. *A line that sets `false`.* It goes, because it does nothing (recommended).
3. *The tests of the aliases.* `tcp_iw_4` and the six protocol tests go (recommended).
4. *`tcp_iw_2`.* It stays: a module test of `initialWindow = "rfc3390"` at `LegacyTcp` (recommended).
5. *The first commit.* One commit for the tests, the examples and the guides, one mechanical change of one idea
   (recommended; `check-classification.sh` accepts it).
6. *The state variable `ecnWillingness`.* It stays (recommended); a rename is not in scope.
7. *The release notes.* The new note in `incompatible/`, and the old note of the defaults now says that the parameters
   are removed (recommended).

**Commits** (with the recommended answers): `tests: change: the tests and examples use initialWindow and tcpEcnMode`
(no result moves) and `tcp: remove: the parameters increasedIWEnabled and ecnWillingness` (BD-34), with the
obligations `test whatsnew migration`.

**Gate A (2026-12-01).** The maintainer saw the diff of the preview and its measurement, and approved the design with
the seven recommended answers ("I approve R19"). The table of §5 has the correction. The assistant read each changed
line of the first commit: 37 lines set `initialWindow = "rfc3390"` for `increasedIWEnabled = true`, 12 lines set
`tcpEcnMode = "rfc3168"` for `ecnWillingness = true`, 19 lines that set `false` go, and the texts of the guides and the
tests name the new parameters. After the landing of R20, R21 and R22 the preview moved onto `e4caf0870b` with the same
content; its commits are C27 (the uses) and C28 (the removal).

**Gate B** approved by the maintainer on 2026-12-01, with the landing in a pull request of its own through the merge
queue ("I approve it"). C27 and C28 have the content of the measured preview, so its measurement is the gate: no
fingerprint and no statistical result moves, and the TCP module and protocol tests pass but the seven tests of the
aliases, which go. The repair commit of BD-34 is in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**Landing of R19 (2026-12-01).** The pull request [#1548](https://github.com/inet-framework/inet/pull/1548) failed its
check "Fingerprint tests" twice, only because two jobs could not fetch the packages of Ubuntu from
`security.ubuntu.com` in their step "Install the tools" (exit code 100; the merge group of #1502 failed the same way).
Two runs of the failed jobs again passed, the script put #1548 into the merge queue, and the queue merged it at 16:42
UTC: C27 `0249caa2e1` and C28 `0f486ad30e`, on master `0b1837109a`. R19 has no baseline commit. This plan commit goes
to master with the next pull request.

#### R14: `~Tcp` answers a repeated SYN in SYN_RCVD with a SYN-ACK (BD-17), prepared 2026-12-01

A background agent prepared R14 in the worktree `inet-cpp-r14` (report `runs/r14/prepare-report.md` of the folder of
D10), and the assistant checked its work. The preview is the commit `51f7050c2d` on the branch `preview/r14`.

**Re-check.** BD-17 holds: `TcpConnectionRcvSegment.cc:222` (the branch is `:202-239` now, not `:211-239`) re-sends the
SYN-ACK for a SYN that arrives again in SYN_RCVD of a passive open, with no parameter, in `Tcp`, `LinuxTcp` and
`LegacyTcp`. RFC 9293 section 3.10.7.4 treats that SYN as an unacceptable segment and answers it with a plain ACK
`<SEQ=SND.NXT><ACK=RCV.NXT><CTL=ACK>`. Linux `tcp_check_req()` re-sends the SYN-ACK for a pure SYN at `rcv_isn`,
with a rate limit (`tcp_oow_rate_limited()`) that the model does not have.

**The fault, shown.** `Rfc9293RepeatedSynInSynReceived.test`: the first SYN-ACK of host2 is lost, host1 sends its SYN
again, and host2 must answer with an ACK and no SYN-ACK. It fails on the head and passes with the preview.

**The design (preview `51f7050c2d`).** `bool resendSynAckForRepeatedSyn`, `default(false)` in `Tcp.ned` (the ACK of
RFC 9293), `true` in `LinuxTcp.ned` and in `LegacyTcp.ned`; the test of each value
(`TcpResendSynAckForRepeatedSyn{Off,On}.test`), a reviewer document and a release note in `doc/whatsnew/incompatible/`.

- In the image of the CI (`runs/r14-preview*`, `evidence/runs/51f7050c2d/`): 386 TCP module tests and 396 TCP protocol
  tests pass, with the one expected failure; 3 fingerprint runs move (`bgpv4/BgpAndOspfv3`, `ipsec` `ipv6.ini`
  `TCPTraffic6`, `manetrouting/multiradio` `MultiRadio`), and 6 statistical tests (the same three, `tcpwindowscale`
  `WS_disabled` and `WS_enabled`, and `visualizer/canvas/styling` `Annotation`).

**Design questions for gate A.** (1) The name and the type: the bool `resendSynAckForRepeatedSyn`, as D7
(recommended), or `@enum("rfc","linux")` as R7 and R8. (2) The defaults: `Tcp` false, `LinuxTcp` true (recommended).
(3) `LegacyTcp`: it sets `true`, as `LegacyTcp.ned` says ("a change of a default of ~Tcp adds the old value here"), so
the seven module tests that expect the SYN-ACK stay as they are (recommended); R7 and R8 changed the tests instead, and
R15 needs the same answer. (4) The simultaneous open keeps the plain ACK (recommended). (5) The rate limit of Linux
stays out of the model, with no new entry (recommended). (6) Two commits, the parameter with `default(true)` and then
the change of the default with the re-record (recommended). (7) Ask for the exact values of the re-record after the
image of the CI measures the second commit (recommended). (8) BD-17 and §2.2 get the place `:202-239`.

**Gate A (2026-12-01).** The maintainer saw the diff of the preview and its measurement, and approved the design with
the eight recommended answers ("I approve R14"). So `LegacyTcp` keeps the old value of each changed default, and R15
gets the same answer for its question 4. §2.2 has the place `:202-239`. The commits are C29 (the parameter, with the
old behavior as its default) and C30 (the change of the default).

**What C29 and C30 move (2026-12-01).** In the image of the CI: C29 `f981f32026` moves nothing (1846 fingerprint runs
pass with the one expected error; 934 statistical tests pass). C30 `8ee1ab8117`: 386 TCP module tests and 396 TCP
protocol tests pass, with the one expected failure; 4 fingerprint runs move, not 3 as the preview entry says (the run
of `styling` `Annotation` moves too); the same 6 statistical tests as the preview move. The update, run as a measurement
(`runs/r14-update-measure/`; the job copy holds the new values, nothing is committed), writes these 8 fingerprint
values and exactly the 6 `.sca` files, with no added and no removed row:

| Run | Old | New |
| --- | --- | --- |
| `bgpv4/BgpAndOspfv3` | `d736-5241/tplx` | `ac9c-f0ee/tplx` |
| `ipsec` `ipv6.ini` `TCPTraffic6` | `53e8-3de2/tplx` `667c-7b22/~tNl` | `ee66-e63e/tplx` `7924-30c5/~tNl` |
| `manetrouting/multiradio` `MultiRadio` | `2c84-6f6f/tplx` `92b9-416a/~tNl` | `1eb5-0f0c/tplx` `0411-caf7/~tNl` |
| `visualizer/canvas/styling` `Annotation` | `c92b-a1f5/tplx` `d029-ac40/~tNl` `f491-bef8/~tND` | `2cc2-af1d/tplx` `8353-76e7/~tNl` `471f-066e/~tND` |

| Statistical test | Changed rows | What moves |
| --- | --- | --- |
| `bgpv4/BgpAndOspfv3` | 10 of 14309 | the bytes that one router passes up and gets from the upper layer: the handshake of a BGP session ends later |
| `ipsec` `ipv6.ini` `TCPTraffic6` | 643 of 3452 | the delays and the packets of 16 connections |
| `tcpwindowscale` `WS_disabled`, `WS_enabled` | 171 and 180 of 1865 | the packets, the queues and the windows of 6 connections |
| `manetrouting/multiradio` `MultiRadio` | 648 of 28443 | the drops and the receptions of the radios |
| `visualizer/canvas/styling` `Annotation` | 3406 of 10845 | the delays, the RTT and the windows of 73 connections |

In each run the server answers a SYN that arrives again with an ACK and sends its SYN-ACK again only when its timer
expires, so the handshake ends later and the later events move. `baseline_summary.py`: "statistical tests changed,
large (5; examples/inet 3, examples/manetrouting 1, showcases/visualizer 1)" and "statistical tests changed, large (1;
examples/bgpv4 1)". The re-record waits for the approval of the maintainer.

**The first difference of each moved run (2026-12-01).** The maintainer asked how sure the direction is. Each of the
6 runs ran twice at C30 in the image of the CI, with `resendSynAckForRepeatedSyn` true (the behavior before C30) and
false, with the log of the TCP modules only (`runs/r14-divergence/` of the folder of D10). In each run, the two logs
are equal up to a SYN that arrives again in SYN_RCVD ("SYN with unacceptable seqNum in SYN_RCVD state received"):
there the old run re-sends the SYN-ACK, and the new run sends `<SEQ=SND.NXT><ACK=RCV.NXT><CTL=ACK>`.

| Run | Repeated SYNs | The first one |
| --- | --- | --- |
| `bgpv4/BgpAndOspfv3` | 5 | 9.00000853 s, `rA3.tcp` |
| `ipsec` `ipv6.ini` `TCPTraffic6` | 2 | 2.609049059484 s, `server.tcp` |
| `tcpwindowscale` `WS_disabled`, `WS_enabled` | 1 each | 1.565 s, `server.tcp` |
| `manetrouting/multiradio` `MultiRadio` | 1 | 2.000085501038 s, `mobileHost[15].tcp` |
| `visualizer/canvas/styling` `Annotation` | 9 | 1.010353861167 s, `host2.tcp` |

So each moved value has this one cause. The strength of the rule is another matter: RFC 9293 section 3.10.7.4 says
that an unacceptable segment "should" get an ACK (lowercase), RFC 793 drew a SYN-ACK in its figures, and Linux
re-sends the SYN-ACK on purpose; `~Tcp` takes the ACK because `Tcp.ned` puts the behavior of Linux behind a parameter.

**The re-record (2026-12-01).** The maintainer approved the re-record of exactly these values ("I approve R14"). The
`statistics` commit `44a949280d` holds the 6 files, on the master of `statistics` `832f8d68` (job copy and the clone
of the worktree). C30 got the 8 fingerprint values, the obligations `fingerprint statistical test whatsnew`, the
trailer `Statistical-Baseline: 44a949280d…` and the list `Baseline changes:`; C30 is now `e1ae60cfe2`, and after it C31
is `050266afde` and C32 `3b218ce463`. `check-baselines.sh` passes.

**The gates (2026-12-01)**, in the image of the CI at C30 `e1ae60cfe2`:

- The attribution run (`runs/r14-attribution/`): the parent `f981f32026` and C30 each pass their own expectations, 6
  statistical tests and 4 fingerprint tests.
- All release fingerprints (`runs/r14-gate-after-record/`): 1846 PASS and 1 expected ERROR.
- All statistical tests (`evidence/runs/e1ae60cfe2/`): 934 PASS and 11 expected SKIP; nothing unexpected.
- The TCP module and protocol tests passed at the same tree before the re-record (386 and 396 PASS).

**Gate B** approved by the maintainer on 2026-12-01 ("yes"). R14 lands together with R15, in one pull request. The
repair commit of BD-17 is in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**The decision after the review: the SYN-ACK stays the default (2026-12-01).** The review of the direction (§6.4) rated
the default of C30 "reconsider": INET 4.7 sent the plain ACK, and `e8c4285dcd` (2026-10-08) changed it to the SYN-ACK
because "the active side in SYN_SENT drops an ACK without SYN, so the connection waited for the SYN-ACK timer of the
passive side"; RFC 9293 3.10.7.3 confirms that drop ("Fifth, if neither of the SYN or RST bits is set, then drop the
segment and return"); the "should" of 3.10.7.4 is lowercase, not a key word (RFC 9293 section 2.1); Linux re-sends the
SYN-ACK. The maintainer chose the SYN-ACK as the default ("yes, I agree"), as for R15. C30 and the `statistics` commit
`44a949280d` are dropped; the clones of `statistics` are back on its master `832f8d68`. C29 is now `194c8bc9c4`:
`resendSynAckForRepeatedSyn = default(true)` in `Tcp`, next to the parameters of the connection setup and outside the
group "Linux behaviors"; `Tcp.ned` lists the SYN-ACK as a deliberate deviation from the text of RFC 9293; `false` gives
the plain ACK of the text, as INET 4.7 had it. Its code and its tests are those of the measured C29, which moved
nothing. After the rebase onto master `0b1837109a`, C31 of R15 is `c49ca757c7`.

#### R15: the slow-start limit of Linux (BD-18), prepared 2026-12-01

A background agent prepared R15 in the worktree `inet-cpp-r15` (report `runs/r15/prepare-report.md` of the folder of
D10), and the assistant checked its work. The preview is the commit `76f396ab10` on the branch `preview/r15`.

**Re-check.** BD-18 holds: the check of `f7ff78102b` is in `Rfc5681CongestionControl.cc:57` (`TcpReno`, `TcpNewReno`,
`DcTcp`) and in `TcpCubic.cc:165`; `TcpTahoe`, `TcpWestwood` and `TcpVegas` do not have it. RFC 5681 section 3.1 has
no such limit; RFC 7661 (experimental) forbids the growth only in its non-validated phase; RFC 9438 section 5.8 says
that CUBIC does not grow cwnd for a flow that the application limits.

**The fault, shown.** `Rfc5681SlowStartApplicationLimited.test`: a sender that the application limits, in slow
start; cwnd stays at 2000 bytes with the head code and grows with the preview.

**The design (preview `76f396ab10`).** `bool cwndLimitedSlowStart`, `default(false)` in `Tcp.ned`, `true` in
`LinuxTcp.ned`; `TcpCubic` keeps the limit with either value; `DcTcp` follows the parameter through the shared code;
`LegacyTcp` sets nothing; five module tests that encode the limit set it to `true`; four new tests, a reviewer document
and a release note in `doc/whatsnew/incompatible/`.

- In the image of the CI (`runs/r15-preview*`, `evidence/runs/76f396ab10/`): 386 TCP module tests and 397 TCP protocol
  tests pass, with the one expected failure; no fingerprint moves; 57 statistical tests move, mostly in the rows
  `cwnd:vector:sum`, `cwnd:vector:endtime` and `cwnd:vector:stddev` (a sender that the application limits grows cwnd
  but sends the same packets), and `nclients` `nclients2.ini` in 11841 of 541648 rows.

**Design questions for gate A.** (1) The bool `cwndLimitedSlowStart` (recommended). (2) `TcpCubic` keeps the limit
without the parameter (recommended). (3) `DcTcp` follows the parameter (recommended). (4) `LegacyTcp`: the same answer
as question 3 of R14. (5) Two commits, as R14 (recommended). (6) Ask for the exact values of the re-record after the
measurement of the second commit (recommended).

**Gate A (2026-12-01).** The maintainer saw the diff of the preview and its measurement, and approved the design with
the recommended answers ("Yes, I approve R15"). After gate A of R14 the preview became `a3fed583ad`: `LegacyTcp` sets
`cwndLimitedSlowStart = default(true)`, the old behavior, and `tcp_undo_1` and `tcp_rack_3` lose their line; the three
module tests of the limit itself keep their explicit line. The commits are C31 (the parameter, with the old behavior as
its default) and C32 (the change of the default).

**What C31 and C32 move (2026-12-01)**, in the image of the CI, on top of the values of R14: C31 `050266afde` moves
nothing (1846 fingerprint runs pass with the one expected error; 934 statistical tests pass). C32 `3b218ce463`: no
fingerprint moves; 386 TCP module tests and 400 TCP protocol tests pass, with the one expected failure; 56
statistical tests move, one less than the preview: `visualizer/canvas/instrumentfigures` selects `LegacyTcp`, which
keeps the limit now. The update, run as a measurement (`runs/r15-update-measure/`), writes the 56 files and the 3
files of `quic/dplpmtud` with no changed value, which go back. The 56 files change 17129 rows and add none: 16927 are
`cwnd` rows; the other rows change only in the last digits (at most 1.8e-8 relative), except the `srtt` stddev of one
connection of `tcpwindowscale` `WS_disabled`, which is rounding noise around a constant (2.7e-8 to 3.5e-8 s). So the
packets stay the same, and only cwnd differs. A sender that the application or the receive window limits now grows
cwnd at each ACK of new data with no bound: `client` conn-4 of `tcpwindowscale` `WS_disabled` reaches 34265748 bytes (before 130680), and
`nclients2.ini` changes the cwnd of 1931 connections.

**The decision: the limit stays the default (2026-12-01).** The maintainer asked whether the unbounded growth is the
default, whether the RFC intends it, and how INET worked before. The answers: INET 4.7 and older grew cwnd with no
limit (`if (snd_cwnd < ssthresh) snd_cwnd += snd_mss`); `f7ff78102b` (2026-10-08) added the limit of Linux to stop
the burst of a window that the path never carried. RFC 5681 section 3.1 grows cwnd "for each ACK received that
cumulatively acknowledges new data", with no condition of use, and does not mention a sender that the application
limits; its section 4.1 resets an idle window, which INET does. RFC 7661 (experimental) says that "Standard TCP does
not impose additional restrictions on the growth of the congestion window", calls such a window "invalid
(inappropriately large)", and says that "a sender that is not cwnd-limited MUST NOT increase the cwnd" (section 4.4).
So the text allows the growth, and the IETF calls it a weakness. The maintainer chose to keep the limit as the default
("I agree with you, keep the limit as the default (C31 only)"). C32 and its re-record are dropped. C31 is now
`575cf29e36`: `cwndLimitedSlowStart = default(true)` in `Tcp`, outside the group "Linux behaviors"; `Tcp.ned` lists
the limit as a deliberate deviation from the text of RFC 5681; `false` gives the text of RFC 5681, as INET 4.7 had
it. Its code and its tests are those of the measured C31, so it moves no result. The messages of C30 and C31 were
reworded, so C30 is now `01a65ca84a`, with the same tree.

The maintainer also asked for a review of the direction of every change of this plan: strict RFC text, the intent of
the RFC, Linux and the old INET, with a parameter for each behavior and a default that makes sense for a user who
changes nothing. A background review writes `runs/direction-review/report.md` of the folder of D10.

#### R23: the congestion avoidance of `TcpCubic` for a flow that the application limits (BD-64), prepared 2026-12-02

A background agent prepared R23, R24 and R25 in the worktree `inet-cpp-r23` (evidence `runs/r23-r25/` of the folder of
D10; the shutdown of 2026-12-01 stopped the agent before its report, so the assistant read the commits and the logs).
The previews are three commits on the branch `preview/r23-r25`, on the base `d960965c98`: `f558b6314e` (R23),
`7492e4761d` (R24) and `0f406e3b94` (R25).

**Re-check.** BD-64 holds: `TcpCubic::slowStart()` has the check of `f7ff78102b`, and `TcpCubic::congestionAvoidance()`
has none, so a flow that never fills its window grows it by one segment for each `cnt` ACKs. Linux
`cubictcp_cong_avoid()` returns at once when `tcp_is_cwnd_limited()` is false, in both phases.

**The fault, shown.** `Rfc9438CongestionAvoidanceApplicationLimited.test`: a sender that the application limits, in
congestion avoidance; cwnd grows to 3000 bytes at the second ACK with the code of before, and stays with the preview.

**The design (preview `f558b6314e`).** `TcpConnection::isCwndLimited(cwnd, ssthresh)` holds the check of Linux in one
place: in slow start, cwnd is below twice the peak segments in flight of the current window of data; in congestion
avoidance, the peak reaches cwnd. `TcpCubic::slowStart()` and `Rfc5681CongestionControl::slowStart()` call it in place
of their copies of the check, with the same result. `TcpCubic::congestionAvoidance()` returns first when the sender
does not use cwnd, before the curve and its counters take the ACK. No parameter, as in the slow start of `TcpCubic`.
A reviewer document and a release note.

- In the image of the CI (`runs/r23-preview*`, `evidence/runs/f558b6314e/`): no fingerprint moves (1846 pass and the one
  expected error); 386 TCP module tests and 399 TCP protocol tests pass, with the one expected failure; all 934
  statistical tests pass. No stored run selects `TcpCubic` or `LinuxTcp`.

**A finding: the time t of the curve.** RFC 9438 section 4.2: "The elapsed time _t_ in [Figure 1] MUST NOT include
periods during which _cwnd_ has not been updated due to application-limited behavior (see Section 5.8)." Section 5.8
repeats it: "it is required that _t_ in [Figure 1] not include application-limited periods, such as idle periods;
otherwise, Wcubic(_t_) might be very high after restarting from these periods." `TcpCubic` never moves
`cubic_epoch_start` for such a period: not after an idle period, which Linux excludes (`bictcp_cwnd_event()` at
`CA_EVENT_TX_START` moves `epoch_start` by the idle time), and not during a hold of R23, which Linux also does not
exclude. After a hold, the target of the curve can be far above cwnd, and cwnd grows at the largest rate that
`cubicUpdate()` allows (a `cnt` of 2: one segment for each two ACKs).

**Design questions for gate A.** (1) The check in the congestion avoidance of `TcpCubic`, as Linux, with no parameter
(recommended). (2) One function `TcpConnection::isCwndLimited()`, which the two slow starts also call (recommended).
(3) The time t: (a) R23 also moves the start of the epoch by the time of each idle period, as Linux, and of each hold,
as section 4.2 requires, so that one change repairs section 5.8 (recommended); or (b) R23 as it is, and a new entry
for t, repaired later. (4) The reviewer document and the release note (recommended).

**Commit** (with the recommended answers): `tcp: fix: TcpCubic grows cwnd in congestion avoidance only while the sender
uses it, and its curve does not count the time of an application limit (RFC 9438 section 5.8)` (BD-64).

**Gate A (2026-12-02).** The maintainer approved the design with the recommended answers ("yes, I agree with it"), so
R23 also moves the start of the epoch: by the time of an idle period, as Linux does at `CA_EVENT_TX_START`, and by the
time of each hold of the check, as section 4.2 requires. A background agent extends the R23 commit of the preview in the
worktree `inet-cpp-r23`, with a test for each of the two periods that fails with `f558b6314e` (report
`runs/r23-v2/prepare-report.md`); R24 and R25 move onto it. The image of the CI measures the new preview before the
commit goes onto the branch.

**On the branch (2026-12-02).** The agent added both shifts (`TcpCubic::dataSent()` for an idle period, and
`cubic_hold_start` for a hold) and two tests, `Rfc9438CongestionAvoidanceIdlePeriod` and `Rfc9438CongestionAvoidanceHold`,
which fail with the check alone and pass with the shifts. The assistant found that its first test of an idle period,
"the data starts at `snd_una`", is also true for the go-back-N send after a timeout, with older data in flight; the
agent changed it to the test of Linux: every byte sent so far is acknowledged (`cubic_sent_max`). R23 is on the branch
after R28 (the subject is shortened to 124 characters, the limit is 140); after the amend of R28 it is `941d9c5159`. In
the image of the CI at the same code (`fb7b89210a`, `runs/r23-commit*`): no fingerprint moves; 386 TCP module tests
and 409 TCP protocol tests pass, with the one expected failure.

#### R24 and R25: the other algorithms (BD-65, BD-66), measured 2026-12-02

**R24 (preview `7492e4761d`).** `Rfc5681CongestionControl::congestionAvoidance()` (`TcpReno`, `TcpNewReno`, `DcTcp`)
returns first, with the parameter true, when `isCwndLimited()` is false. The parameter reaches both phases, so the
preview renames `cwndLimitedSlowStart` to `cwndLimitedGrowth`. Three new tests. In the image of the CI
(`runs/r24-preview*`, `evidence/runs/7492e4761d/`): one fingerprint run moves (`examples/inet/tcp_pmtud` `PmtudProbe`,
`~tND`); 386 TCP module tests and 402 TCP protocol tests pass, with the one expected failure; 18 statistical tests
move, mostly in the `cwnd` rows (`arptest`, `pcaprecorder`, `tcp_eth_reconnect` (2), `tcp_pmtud` (2),
`tcp_ppp_reconnect`, `tcpclientserver` `default_tcp`, `inet-newreno`, `inet-reno`, `inet__inet`, `inet__inet_msg`,
`inet__inet_stream`, `tcpthroughput` (2), `instrumentfigures`, `styling` `Annotation` and `Icon`). Two facts for its
gate: RFC 7661 section 4.4 forbids the growth only in the non-validated phase ("A sender that is not cwnd-limited MUST
NOT increase the cwnd when ACK packets are received in this phase", with pipeACK < (1/2)*cwnd), so the check of Linux
in congestion avoidance is stricter than RFC 7661; and #1551 lands `cwndLimitedSlowStart`, so the rename changes a name
that master has, but that no release has.

**R25 (preview `0f406e3b94`).** `TcpTahoe`, `TcpWestwood` and `TcpVegas` take the same check, in both phases;
`TcpVegas` holds back only an increase. Six new tests. In the image of the CI (`runs/r25-preview*`,
`evidence/runs/0f406e3b94/`): no other fingerprint moves; 386 TCP module tests and 408 TCP protocol tests pass, with
the one expected failure; three more statistical tests move, `tcpclientserver` `inet-tahoe`, `inet-vegas` and
`inet-westwood`. A fact for its gate: Linux Westwood uses `tcp_reno_cong_avoid()`, which has the check, as R25 does;
Linux Vegas has no check on the path where its own algorithm runs, so the `TcpVegas` part goes past Linux.

The probes of R23 and R24 stopped once after about 200 of 947 statistical tests (the container died at a peak of 20 GB,
with no summary); the second runs are complete.

**Rebased (2026-12-02).** After the landing of #1551 and the gate B of R23 and R28, the previews of R24 and R25 are on
the head `ef4bef37e7`: R24 `91092cbc63` and R25 `dd5c285ea0` on the branch `preview/r24-r25` (worktree
`inet-cpp-r23`); only one line of context differs. The image of the CI measures them again against the statistics
with the values of R28.

**Three facts for the design.** (1) `cwndLimitedSlowStart` is on master since #1551, so the rename of the preview
changes a name that master has; no release has it. (2) `LegacyTcp` sets no value, so it inherits the new check in
congestion avoidance, and `visualizer/canvas/instrumentfigures`, which selects it, moves. Its role, which the
maintainer chose at R26, is the old value of each changed default; with one parameter it can keep the old behavior of
congestion avoidance only if it also drops the check of slow start, which it has now. (3) The parameter text of the
preview says that RFC 7661 section 4.4 "asks the same"; RFC 7661 forbids the growth only in its non-validated phase,
when less than half of cwnd is in use, so the check of Linux in congestion avoidance (the peak reaches cwnd) is
stricter.

**Design questions for gate A of R24 and R25.** (1) The parameters: (a) two parameters: `cwndLimitedSlowStart` stays,
and a new `bool cwndLimitedCongestionAvoidance` selects the check in congestion avoidance (recommended: one parameter
for each behavior, as the review of the direction asks; no rename of a name of master; `LegacyTcp` can keep its role);
or (b) one parameter, renamed `cwndLimitedGrowth`, as the preview. (2) The default of the check in congestion
avoidance is `true`, as Linux and as the check of slow start (recommended); or `false`, the text of RFC 5681. (3) The
condition in congestion avoidance is that of Linux, the peak segments in flight of the current window reach cwnd
(recommended); or that of RFC 7661, at least half of cwnd in use. (4) `LegacyTcp` sets
`cwndLimitedCongestionAvoidance = false`, the old behavior, by its role (recommended with (1a)). (5) R25: `TcpTahoe`
and `TcpWestwood` take both checks, as Linux Westwood through `tcp_reno_cong_avoid()` (recommended); `TcpVegas` takes
them too, beyond Linux Vegas, because its once-per-RTT increase otherwise grows the window of a sender that the
application limits by one segment per round trip with no bound (recommended); or `TcpVegas` keeps its own rule, as
Linux. (6) The parameter texts say what RFC 7661 forbids (recommended). (7) The new tests, the reviewer documents and
the release notes (recommended). (8) The re-record after the approval of the exact values (recommended). (9) R24 and
R25 as two commits in one pull request (recommended).

**Commits** (with the recommended answers): `tcp: add: a parameter for the check of Linux in the congestion avoidance
of TcpReno, TcpNewReno and DcTcp, on by default` (BD-65) and `tcp: fix: TcpTahoe, TcpWestwood and TcpVegas grow cwnd
only while the sender uses it` (BD-66).

**Gate A of R24 and R25 (2026-12-02).** The maintainer approved the design with the recommended answers ("I approve
them"): two parameters, `cwndLimitedSlowStart` as master has it and a new `cwndLimitedCongestionAvoidance`,
`default(true)`, with the condition of Linux; `LegacyTcp` sets it `false`; `TcpTahoe`, `TcpWestwood` and `TcpVegas`
take both checks, `TcpVegas` beyond Linux; exact texts about RFC 7661; two commits. The measurement of the rebased
previews stopped after the first steps, because the design changes. A background agent reworks both previews on the
branch `preview/r24-r25` (report `runs/r24-r25-v2/prepare-report.md`).

**What R24 and R25 move (2026-12-02).** The agent made R24 `1faffa4429` and R25 `daaeb3da20` with the approved design;
each of the 9 new tests fails before and passes after, and no other TCP protocol or module test changes. In the image
of the CI, against the statistics with the values of R28: R24 moves one fingerprint run and 17 statistical tests (the
old design moved 18: `instrumentfigures` no longer moves, because `LegacyTcp` keeps the old congestion avoidance);
386 TCP module tests and 412 TCP protocol tests pass, with the one expected failure. R25 moves no other fingerprint
and 3 more statistical tests; 418 TCP protocol tests pass. No run of `LegacyTcp` with `TcpTahoe`, `TcpWestwood` or
`TcpVegas` moves. After the landing of #1558, R24 is `f8a3a1079d` and R25 is `6b23e36f53` on the branch, with the
content of the previews. The updates, run as a measurement on the statistics master `96c0447e`
(`runs/r24-update-measure/`, `runs/r25-update-measure/`; the job copy keeps the 17 files of R24 staged and the 3 files
of R25 modified; the 3 files of `quic/dplpmtud` with no changed value went back), change:

| Change | Fingerprints | Statistical tests | Rows |
| --- | --- | --- | --- |
| R24 | `examples/inet/tcp_pmtud` `PmtudProbe`: `tplx` 6018-5404 → 1924-2df5, `~tNl` 52cf-2058 → 0a87-f9fb, `~tND` 98b7-a090 → 0da7-3629 | 17 | 330 rows of 47 modules |
| R25 | none | 3 (`tcpclientserver` `inet-tahoe`, `inet-vegas`, `inet-westwood`) | 33 rows of 5 connections |

- **The window of a sender that does not use it (both changes).** In 41 connections, the rows `cwnd:vector:count`,
  `sum`, `sumweights`, `mean`, `stddev` and `endtime` change, and `max` in 10: cwnd stops growing when the sender stops
  using it. For example, `tcpclientserver` `default_tcp` `client1.tcp.conn-4`: 532 → 527 samples, and its last sample
  is at 1.26 s in place of 25.0 s; `inet-westwood` `server.tcp.conn-5`: the maximum goes from 5840 to 4380, its initial
  window, so the vector has one sample and its stddev is `nan`.
- **The packets move in `tcp_pmtud`.** In `PmtudProbe` (135 rows) the window that no longer grows while it is
  not used changes the packets; `PmtudEnabled` (36 rows) changes only in the rows of `cwnd`. The vectors of `PmtudProbe` (`runs/r24-r25-charts/`) show
  how: the server answers each request with 10000 bytes in segments of 748 bytes, 3 or 4 per round trip; an earlier
  growth is held, so at 38.39 s cwnd is 2869 bytes in place of 3064, and the server sends 3 segments (2244 bytes) in
  place of 4 (2992 bytes). The client acknowledged the 4 segments after 18 ms, and acknowledges the 3 segments after
  0.216 s, its delayed-ACK time (probably because 2992 bytes is more than two segments of its MSS of 1460 bytes, and
  2244 bytes is less). So 4 chunks arrive 0.214 s later, once in each of 5 sessions: 20 of 728 chunks, and the reply
  still ends at the same time. The other rows: `srtt`, `rttvar`, `sndAck`, `rcvAck` and `rcvAdv` of 5 connections, and the
  end-to-end delay of the client of `PmtudProbe`, whose mean goes from 0.0894 s to 0.0949 s. The fingerprint of
  `PmtudProbe` moves with it.
- **The last digit only.** In `tcpthroughput` `Delay-100ms` and `Delay-100ms-advWin64K`, `queueingTime` and the stddev
  of `rtt` change in the last digit (about 1e-16 relative); their counts do not change. A recording of `Delay-100ms`
  before and after, with all vectors as the test records them (`runs/r24-r25-charts/throughput-all-*`), shows why:
  every value and time of `queueingTime` and `rtt` stays, but `cwnd` has 1082 samples in place of 10219. The vector
  writer of OMNeT++ ends its blocks by the memory of all vectors, so the first block of `queueingTime` ends at its
  sample 13313 in place of 13165, and the sum of the two block sums rounds otherwise: 13.608639199999999 →
  13.6086392.

**The re-record of R24 and R25 (2026-12-02).** The maintainer asked for charts of the changes (`runs/r24-r25-charts/`,
the tab "R24 and R25 charts"), and then approved the re-record on the condition that the assistant finds every change
acceptable and explained by the rules ("if you think that all of these changes are acceptable and can be explained by
the rules then I approve them"). The assistant checked each moved file: 15 of 17 files of R24 and all 3 of R25 change
only in the rows of `cwnd`, which the check selects (Linux `tcp_is_cwnd_limited()`, the intent of RFC 7661);
`PmtudProbe` moves its packets because 3 segments in place of 4 meet the delayed ACK of the receiver, which RFC 9293
allows; `tcpthroughput` changes in the last digit of two rows by the block statistics of OMNeT++, with no changed
value. The statistics commits are `8d309a29` (R24, 17 files, on the master `96c0447e`) and `65f8800f` (R25, 3 files),
in the job copy and in the clone of the worktree (messages `runs/r24-record/` and `runs/r25-record/`). R24 is amended to
`5fc72713de` (the 3 fingerprint values of `PmtudProbe` in `store.json`, `fingerprint` in its obligations, its
"Baseline changes" and `Statistical-Baseline: 8d309a29…`); R25 to `064f1d2c1b` (`Statistical-Baseline: 65f8800f…`).
The subject of R24 is `tcp: change: the congestion avoidance of TcpReno, TcpNewReno and DcTcp grows cwnd only while
the sender uses it`, not the `add:` of gate A: `check-classification.sh` asks `change:` of a commit that changes a
default behavior, as R24 does.

**The gates of R24 and R25 (2026-12-02)**, in the image of the CI, at the head `9542567154` with the statistics at the pin
`65f8800f`: the attribution run passes (`runs/r24-r25-attribution/`: the 17 statistical tests and the 3 fingerprint
values of R24 and the 3 statistical tests of R25 pass at each parent with the old pin and at each commit with the new
one); 1846 fingerprint runs pass with the one expected error (`runs/r24-r25-gate/`); the statistical probe passes all
934 tests, with 11 expected skips (`evidence/runs/9542567154/`, 12 workers). The TCP module and protocol tests ran at
the same code (`runs/r24-v2-preview*`, `runs/r25-v2-preview*`).

**Gate B of R24 and R25 (2026-12-02).** The maintainer approved the result of both changes and their landing in one
pull request through the merge queue ("I approve"). Master had moved to `52adbef18c` (workflows, enforcement scripts,
rules and a plan; no code and no baseline), so the measurements stay valid: R24 is `78c7a9edee`, R25 is `7935c52bfe`.
The repair commits are in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**Landing of R24 and R25 (2026-12-02).** The script put the pull request #1562 into the merge queue when its required
checks passed, and the queue merged it at 19:53 UTC: R24 `3fb3df775e`, R25 `582513d358`, the plan commits, on master
`ecac4a6649`. The landing job moved the master of `statistics` to the mark `5817e19f` over `8d309a29` and `65f8800f`.
This plan commit goes to master with the next pull request.

#### R26 and R27: the role of `LegacyTcp` and the citation of RFC 6582 (BD-67, BD-68), 2026-12-01

**R26.** The header of `LegacyTcp.ned` named two roles that no longer agree: "the defaults that ~Tcp had before it took
the defaults of the RFCs", which a reader takes for INET 4.7, and the old value of each changed default. After the
decisions of R14 and R15, `LegacyTcp` inherits the SYN-ACK for a repeated SYN and the slow-start limit, which 4.7 did
not have. The assistant offered (a) the behavior of 4.7 where a parameter allows it (about 9 module tests would set the
two parameters, and `instrumentfigures` would move) and (b) the old values of the changed defaults, with an honest
header, and recommended (b), because `LegacyTcp` cannot give the results of 4.7 after the repairs anyway. The
maintainer agreed ("agreed"). The commit `7021a050c3` changes only the header: `LegacyTcp` keeps the old value of each
default that `Tcp` changed, has each behavior that `Tcp` has by default and that no changed default selects, and is no
copy of an older release. No value and no result changes.

**R27.** A background agent corrected the citation in the commit `d3e35c769f`: 15 citations of "RFC 6582 section 6" in
11 files (comments, test descriptions, reviewer documents, release notes) now cite section 4, or section 4 and step 4 of
section 3.2 where they quote the rule. It checked the text of RFC 6582: section 6 is "Implementation Issues for the
Data Sender". Two places that say "(section 6)" without the RFC number, `TcpTahoe.cc:52` and `TcpWestwood.cc:94`, were
found by reading. The titles of the two reviewer documents quote the subjects of the landed commits `8a687bf056` and
`bcf0735586`, which end in "(RFC 6582 section 6)"; these quotes stay as the subjects are. No result moves.

Both commits change no code line and no result. They join the pull request #1551 of R14 and R15, whose checks had just
started.

**Landing of R14, R15, R26 and R27 (2026-12-02).** The editor of the assistant stopped with the computer on the evening
of 2026-12-01, before #1551 went into the merge queue. On 2026-12-02 its required checks were green; the script put it
into the queue at 08:37 UTC, and the queue merged it at 10:16 UTC: R14 `2239744d72`, R15 `6a44294ba4`, R26
`23e2f2b622`, R27 `40c9ac6c79`, the plan commits, on master `2d92e94dc9`. No baseline commit belongs to them. This
plan commit goes to master with the next pull request.

#### R28: a connection records no `ssthresh` sample while the threshold is infinite (BD-69), prepared 2026-12-01

A background agent prepared R28 in the worktree `inet-cpp-r28` (report `runs/r28/prepare-report.md` of the folder of
D10), and the assistant checked its work. The preview is the commit `f831d7f156` on the branch `preview/r28`.

**Re-check.** The sample 4294967295 comes only from the four calls of `established()` that R16 added
(`TcpClassicAlgorithmBase.cc:64`, `TcpTahoe.cc:36`, `TcpWestwood.cc:78`, `TcpVegas.cc:61`); each emit at a loss, a
timeout or an ECN-Echo is finite. Two other places: the undo of `Rfc6675Recovery.cc:947` can restore 4294967295
(only with `lossUndoEnabled`, which `LinuxTcp` sets), and the exit of HyStart (`TcpCubic.cc:367`) sets ssthresh and
emits no sample.

**The design (preview `f831d7f156`).** The helper `TcpAlgorithmBase::recordInitialSsthresh()` emits the initial
threshold only when it is not 0xFFFFFFFF, the default of `initialSsthresh` that stands for "arbitrarily high"; the four
algorithms call it. The record of `ssthresh` starts with the first finite threshold; `cwnd` keeps its initial sample of
R16. Five protocol tests (`Rfc5681InfiniteSsthreshNotRecorded` for each of the four algorithms, and
`Rfc5681InfiniteSsthreshFirstLoss`) fail before and pass after; `Rfc5681SlowStartGrowth.test` changes its expectation;
a reviewer document and a release note.

- In the image of the CI (`runs/r28-preview*`, `evidence/runs/f831d7f156/`): no fingerprint moves (1846 pass and the
  one expected error); 386 TCP module tests and 403 TCP protocol tests pass, with the one expected failure; the same 85
  statistical tests as R16 move, in the rows `ssthresh:vector:count`, `starttime`, `max`, `mean`, `sum` and `stddev`.

**Design questions for gate A.** (1) No sample while the threshold is 4294967295 (recommended); or keep it with a note;
or a parameter. (2) "Infinite" is exactly 0xFFFFFFFF (recommended); a user who sets a finite value gets its sample.
(3) One helper that the four algorithms call (recommended). (4) The undo that restores 4294967295 keeps its sample,
because the variable does change (recommended). (5) The exit of HyStart, which sets ssthresh with no sample, is a new
entry, BD-70, repaired later (recommended). (6) The five tests (recommended). (7) The reviewer document, the release
note and the correction of the note of R16 (recommended). (8) The re-record of the 85 files, after the approval of the
exact values (recommended).

**Commit** (with the recommended answers): `tcp: fix: no ssthresh sample while the threshold is infinite` (BD-69).

**Gate A, a new design (2026-12-02).** The maintainer did not approve this design: it drops only the initial sample,
but the undo of `Rfc6675Recovery.cc:943` can make the threshold infinite again later and keeps its sample, and a missing
sample hides when the threshold was set ("not recording is weird because it looks like the threshold did not change
during that time while it was infinite"). The assistant offered (1) the raw value always, with a note, and (2) a sample
at each change, where one helper emits every sample of `ssthresh` as a `double` and writes 0xFFFFFFFF as `+inf`. The
maintainer chose (2) ("I prefer option 2"). The record format does not change, because the result recorders store each
value as a double; the signal carries a double in place of an unsigned integer, which the recorders and the
`ProtocolTester` accept. A plot shows a gap while the threshold is infinite; max, mean and sum are `inf`; the
statistical test compares with `DataFrame.equals`, which takes `inf` and `nan` as equal. A background agent makes the
new preview in the worktree `inet-cpp-r28` (report `runs/r28-v2/prepare-report.md`); the exit of HyStart stays out
of R28, as the proposed entry BD-70.

**The new design (preview `9fb23f26a4`, 2026-12-02).** `TcpConnection::emitSsthresh(uint32_t)` makes every sample of
`ssthresh`: it emits a `double`, and 0xFFFFFFFF becomes `+inf`. The establishment of the four algorithms, the timeout,
the TLP, the ECN-Echo, `Rfc5681Recovery`, `Rfc6675Recovery` (the entry and the undo), `TcpTahoe`, `TcpWestwood`,
`TcpVegas` and `DcTcp` call it; no other emit of the signal is left. Six protocol tests,
`Rfc5681InfiniteSsthreshRecordedAsInf` for the four algorithms, `...FirstLoss` and `...OnUndo` (with
`lossUndoEnabled`), fail before ("the value is 4.29497e+09, and it must be equal to inf") and pass after. A reviewer
document `infinite-ssthresh-recorded-as-inf.md`, a release note, and the correction of the note of R16.

- In the image of the CI (`runs/r28-v2-preview*`, `evidence/runs/9fb23f26a4/`): no fingerprint moves (1846 pass and the
  one expected error); 386 TCP module tests and 404 TCP protocol tests pass, with the one expected failure; the same
  85 statistical tests as R16 move. They end as ERROR, not FAIL: the comparison of `opp_repl` gives the error `NaN`
  to a row that goes to `inf` (`symmetric_relative_error()` computes inf/inf), and `idxmax()` of pandas 3 raises
  "Encountered all NA values" when each changed row of a test has the error `NaN`. After the re-record, the stored and
  the current files are equal (`DataFrame.equals` takes `inf` and `nan` as equal), so the tests pass, and the
  attribution check, whose runs must all pass, does not meet the fault. The comparison also counts a value that is
  `nan` (the stddev of a vector with an `inf` sample) as a missing row. Both are faults of `opp_repl`, not of INET.
- Two changes of ssthresh have no sample: the exit of HyStart (`TcpCubic.cc:367`; `hystartEnabled` is off by default)
  sets it to cwnd; and `TcpWestwood::processRexmitTimer()` raises it to 2*SMSS (`TcpWestwood.cc:115`) after
  `recalculateSlowStartThreshold()` recorded the lower value, so the record shows a value that the connection never
  used.

**Design questions for gate A.** (1) One helper that records each sample as a `double` and 0xFFFFFFFF as `inf`
(recommended). (2) The two changes with no sample: (a) R28 records both, so that each change of ssthresh has its
sample and BD-70 joins R28 (recommended); or (b) the separate entry BD-70, repaired later. (3) The six tests
(recommended). (4) The reviewer document, the release note and the correction of the note of R16 (recommended).
(5) The re-record of the 85 files, after the approval of the exact values (recommended). (6) The faults of `opp_repl`
become a separate change of `opp_repl`, after this plan (recommended).

**Commit** (with the recommended answers): `tcp: fix: each change of ssthresh is recorded, and an infinite threshold as
inf` (BD-69).

**Gate A (2026-12-02).** The maintainer saw the diff of the preview and approved the design with the recommended answers
("yes, I approve"). So the exit of HyStart and the floor of `TcpWestwood` after a timeout get their sample in R28, and
the proposed entry joins the list as BD-70, in scope as a part of R28. A background agent amends the preview in the
worktree `inet-cpp-r28`, with a test for each of the two places that fails with `9fb23f26a4` (report
`runs/r28-v3/prepare-report.md`). The faults of `opp_repl` (the error `NaN` of a row that goes to `inf`, `idxmax()` of
pandas 3 on errors that are all `NaN`, and a `nan` value counted as a missing row) become a change of `opp_repl` after
this plan.

**What the re-record of R28 changes (2026-12-02).** The preview v3 `bb40b4ed60` (the exit of HyStart and the floor of
`TcpWestwood` get their sample) moves the same 85 statistical tests and no fingerprint; 386 TCP module tests and 406 TCP
protocol tests pass. R28 is on the branch as `2f935da19e`, with no pin trailer. The update at `2f935da19e`, run as a
measurement (`runs/r28-update-measure/`; the job copy keeps the 85 files modified; the 3 files of `quic/dplpmtud` with
no changed value went back), changes 10652 rows of 85 files, all of them rows of `ssthresh`:

| Rows | Statistic | Before | After |
| --- | --- | --- | --- |
| 2663 | `ssthresh:vector:max` | 4294967295 | `inf` |
| 2534 | `ssthresh:vector:min` (a connection whose only sample is the initial one) | 4294967295 | `inf` |
| 2663 | `ssthresh:vector:sum` | 4294967295 or more | `nan` |
| 2663 | `ssthresh:vector:mean` | 4294967295 or less | `nan` |
| 129 | `ssthresh:vector:stddev` (a connection with more than one sample) | a number | `nan` |

`count`, `starttime` and `endtime` do not change, and no other statistic changes. For example, `ARPTest`
`client.tcp.conn-6` (7 samples): `sum` 4295033179 → `nan`, `mean` 613576168.4 → `nan`, `stddev` 1623340899.95 → `nan`,
`max` 4294967295 → `inf`, `min` 2896.

**A fault of OMNeT++.** The sum and the mean are `nan`, not `inf`, as the assistant had said at gate A. OMNeT++ sums the
values of a vector with a compensated sum, `NeumaierSum` in `src/common/statsum_t.h`, which the vector writer and the
index of `opp_scavetool` use through `Statistics`. For an infinite value, its compensation term computes `inf - inf`,
so the sum, the sum of the squares, the mean and the standard deviation become `nan`. A vector file with the one sample
`inf` gives `sum nan` and `max inf` in the image of the CI (`runs/r28-update-measure/inf-experiment/`). The stored
baselines already hold this fault: 18 rows `vector:sum nan` in 17 files, for example `incomingDataRate` of
`tutorials/wireless` `Wireless11` with `max inf`. A repair of `NeumaierSum` (keep a sum that is not finite, with no
compensation) is a change of OMNeT++; it moves these rows of R28 and the 18 stored rows from `nan` to `inf`.

**Question for the re-record.** Record the 85 files with these values (recommended), and make the repair of OMNeT++ a
change of its own after this plan, which re-records the rows that it moves; or repair OMNeT++ first. The release note
and the reviewer document of R28 say that the mean and the sum are `inf`; the amend of the re-record corrects them.

**The re-record (2026-12-02).** The maintainer approved the re-record with these values ("Yes, approved. Thanks for
finding the omnet++ bug, we will fix that later and re-record later with the fix"). The statistics commit is `a70dcd94`
(85 files, on the master `832f8d68` of `statistics`; message `runs/r28-record/statistics-message.txt`, with three lines
"Baseline changes" from `baseline_summary.py`), in the job copy and in the clone of the worktree. R28 is amended to
`f2cd347022`: the trailer `Statistical-Baseline: a70dcd94…`, and the release note, the note of R16 and the reviewer
document say that the sum, the mean and the standard deviation are `nan` and why. `check-pull-request.sh` fails only
because the pin is not pushed yet. The repair of `NeumaierSum` in OMNeT++, and the re-record that it needs, come after
this plan. A statistical probe stopped three times at about test 210 of 947, when its container reached 19 to 20 GB
while other jobs ran on the machine; the probes of the gates run with 12 workers.

**The gates of R23 and R28 (2026-12-02)**, in the image of the CI, at the head `941d9c5159` (R28 `f2cd347022` and R23
on it), with the statistics at the pin `a70dcd94`: the attribution run passes (`runs/r28-attribution/`: the 85
statistical tests pass at the parent with the old pin and at `f2cd347022` with the new one); 1846 fingerprint runs pass
with the one expected error (`runs/r28-r23-gate/`); the statistical probe passes all 934 tests, with 11 expected skips
(`evidence/runs/941d9c5159/`, 12 workers). The TCP module and protocol tests ran at the same code (`runs/r23-commit*`,
`runs/r28-v3-preview*`).

**Gate B of R23 and R28 (2026-12-02).** The maintainer approved the result of both changes and their landing in one pull
request through the merge queue ("yes"). Master had moved to `7732f3e1a0` (workflows, scripts, a rule and a plan, no
code and no baseline), so the measurements stay valid: R28 is `4cd860106b`, R23 is `41b9d79737`. The repair commits are
in [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md).

**Landing of R23 and R28 (2026-12-02).** The script put the pull request #1558 into the merge queue when its required
checks passed, and the queue merged it at 16:49 UTC: R28 `603f390519`, R23 `40bb5d810d`, the plan commits, on master
`6965a630e1`. The landing job moved the master of `statistics` to the mark `96c0447e` over `a70dcd94`. This plan
commit goes to master with the next pull request.

### 6.4 The review of the direction (2026-12-01)

The maintainer asked whether each change of this plan goes in the right direction: the strict text of the RFC, its
intent, Linux and the old INET, with a parameter for each behavior and a default that makes sense for a user who
changes nothing. A background review read each change (`runs/direction-review/report.md` of the folder of D10; the
statements about FreeBSD and parts of Linux are from memory).

| Verdict | Changes |
| --- | --- |
| keep | R1, R2, R3, R4, R7, R10, R11, R12, R13, R15 (as decided), R17, R18, R19, R20, R21, R22 |
| keep, with a note | R5 and R9 (they cite "RFC 6582 section 6"; the guard is in section 4 and in step 4 of section 3.2), R8 (the hold lasts one RTO of at least 1 s; `Tcp` requests no ECN by default), R16 (the first `ssthresh` sample is 4294967295, so the max, mean, sum and stddev of `ssthresh` mean nothing in 2534 of 2663 connections) |
| reconsider the default | R14, decided: the SYN-ACK stays the default (§6.3, R14) |
| closed | R6 |

What the review found missing, for later decisions of the maintainer, one at a time:

1. The check of a window that the sender does not use acts only in slow start: `Rfc5681CongestionControl::
   congestionAvoidance()` and `TcpCubic::congestionAvoidance()` have none (read in the code). For `TcpCubic` this is a
   fault of RFC 9438 section 5.8 ("CUBIC does not increase the congestion window if a flow is application limited").
2. `cwndLimitedSlowStart` does not reach `TcpTahoe`, `TcpWestwood` and `TcpVegas`.
3. `LegacyTcp` does not match INET 4.7: it sends the SYN-ACK and has the slow-start limit, and 4.7 had neither. Its role
   (the defaults of 4.7, or the defaults before each change) needs a decision and a sentence in its header.
4. The citation of RFC 6582 in R5 and R9.
5. The first `ssthresh` sample of R16.

## 7. Verification

### 7.1 The checks of each change

| Criterion | Check |
| --- | --- |
| 1 | The new test of §6.2 fails before the repair and passes after it, in debug mode and, for a TCP change, in release mode. The log of both runs is a task group of the editor. |
| 2 | `check-baselines.sh origin/master..HEAD` and `check-baseline-attribution.sh run`, in the job copy of the CI. |
| 3 | The reviewer document exists beside the test, and the review checklist of [review-a-code-change.md](../../doc/project/guide/review-a-code-change.md) passes. |
| 4 | For R9, R14 and R15: the fingerprints and the statistical baselines of the `~LinuxTcp` tests do not move. |
| 5 | "Before every push" of [run-the-gates.md](../../doc/project/guide/run-the-gates.md). |
| 6, 7 | The maintainer reads the defect list and the view at gate B. |

The existing tests of each place, which the focused run of step 5 of §6.1 includes, are in the module tests
`tests/module/tcp_*.test`, the protocol tests `tests/protocol/tcp/rfc/` and `tests/protocol/tcp/parameter/`, and for
the other changes `tests/protocol/vlan/`, `tests/unit/ObstacleLoss_Dielectric.test`, `tests/queueing/CompoundQueue_1.test`
and `tests/protocol/quic/`. Step 3 of §6.1 names the exact files.

### 7.2 Limits

- A test shows one scenario of a fault. A repair can leave the fault in a case that no test reaches.
- A statistical baseline holds the configured runs and seeds only.
- The checks of this plan come from the code of 2026-11-24. A change of master can repair, change or break an entry
  later; step 1 of §6.1 finds that.
- The record in the image of the CI matches the CI of 2026-11-24. If GitHub changes `ubuntu-latest`, some rows move
  with no change of INET (§2.1).

## 8. Risks, assumptions and approval scope

**Assumptions that the steps check:**

- **A1.** The job copy of the CI builds OMNeT++ and INET again in the image (step 0).
- **A2.** The cause of BD-24 is the one of §2.4 (step 12).
- **A3.** The tests of `tcpapp` have an ACK of the SYN-ACK with data (step 11).

**Risks:**

- Many TCP changes move the same baselines, such as `examples/inet/bulktransfer`. Each change records its own move,
  so the statistics branch has one commit for each such change, in order. A rebase of a baseline branch follows
  [change-a-baseline.md](../../doc/project/guide/change-a-baseline.md), "After a baseline commit or the base changes".
- R9, R14 and R15 change the defaults of `~Tcp`. Their moves are large: step 18 of the catch-up moved 42 tests.
- R19 changes about 80 files. A wrong edit of a test file changes what the test checks; the assistant reads each
  file that the subagent changed.
- Other work can change TCP on master during this plan. Step 1 of §6.1 runs at the start of each change.

**Answered questions** (the approval of 2026-11-24 kept the proposed answers):

1. The scope is §2.2: BD-31 is out as an 802.11 entry; BD-33 is out because its 802.11 part is repaired and the rest
   needs a decision; BD-24 and BD-39 are in as easy entries.
2. The order is D4, with R1 as the first change.
3. D2 holds: the plan goes into git, also on master. D10 changed on the same day: the files of the view stay
   outside git.

**Approval scope:** an approval of this plan covers step 0 and the cycle of §6.1 for each change up to its gate A. The
code of each change needs gate A, and its landing needs gate B. The approval does not cover a push, a change of a
sealed file, or a change of another repository. This plan changes no sealed file.

## 9. The live view in the editor

The maintainer follows the work in the window of `omnet_ide`, where the assistant drives it (D8). The verbs below
exist in the editor of 2026-11-24.

### 9.1 What the maintainer sees

| View | It shows | Made with |
| --- | --- | --- |
| **Workflow**, a tab above the conversation | One line for each step of §6.2, with a short title such as "R2 TCP override timer" and its state (`:open`, `:active`, `:done`, `:dropped`). A step gets an entry only at gate A and at gate B, with the words of the maintainer, and when it ends with no repair. No sub-steps and no embedded files | `change_workflow_state!`, `add_workflow_entry!` |
| **Progress**, a tab of three charts | (1) the 27 entries in scope in four groups of states: not started, in work, repaired, landed or closed; (2) a stacked bar for each change R1 to R19, with its entries in the same four groups; (3) the count of the entries repaired and of the entries landed or closed, on each day of the work | `Dashboard` of three `DashboardCard`s, each a `Chart` (`ChartBarSeries`, `ChartLineSeries`) that the helper `refresh_progress_1()` draws again from the table |
| **Defects**, a tab with a table | One row for each of the 44 entries: BD, title, area, change, state, scope, reason, origin, repair commit, `repaired_on`, `landed_on`. The states of an entry in scope are `1 open`, `2 re-checked`, `3 fault shown`, `4 design approved`, `5 repaired`, `6 result approved`, `7 landed` and `8 closed`; an entry out of scope is `left out` or `closed`. The maintainer filters and sorts it | `RecordTable` in a `.pred` file; the helper `set_defect_state_1(number, state; commit)` writes a state and its date, saves the table and refreshes the charts |
| **Tasks**, in the explorer tab | Each build, test, update and attribution run as a group with a progress ring, counts and the log of each task, under "Tasks of the editor". A group gets no tab of its own (the maintainer, 2026-11-24: "you should not open each build in a new tab pane, that's too much"); only the runs of a gate open in its page | `build_simulation_project!`, `run_protocol_tests!`, `run_module_tests!`, `run_unit_tests!`, `run_fingerprint_tests!`, `update_fingerprint_test_results!`; `run_tasks!` with `ProgramTask` for `tools/prun.sh` |
| **Moved values** | The scalars that a statistical test found different, and the differences of two result files | the page of a statistical test task (`LegacyStatisticalTaskDocument`, `LegacyScalarDifferences`), `LegacyResultComparison`, `LegacyTestLog` for the log of a run in the image |
| **Commits** | The commits of the topic branch and of the statistics branch, each with its changed files and diffs | `GitCommitRange("…/inet-cpp-defect-repairs", "master..topic/baseline-catch-up-defect-repairs")`, `GitCommit` |
| **Explorer "Defect repairs"**, a tab | The workflow, the table, the charts, this plan, [baseline-catch-up-defects.md](../pending/baseline-catch-up-defects.md), the two commits that repaired entries before the plan, the TCP commits since v4.7.0, the project of the worktree, the two commit ranges, and the tasks of the editor | `ExplorerSection`, `Explorer`, `open_file_document!`, `get_session_task_group_list()` |
| **The page of a gate** | At gate A the prepared entry of §6.3; at gate B the reviewer document, the moved values and the commits, each in a tab | `open_pane!`, `show_pane!` |

A pivot table of the editor can draw the same charts, but it shows its field controls above each chart and no labels
of the categories, so the charts are plain `Chart` documents. A pivot and a chart keep a copy of their rows, so the
assistant draws the charts again after each change of the table.

### 9.2 How the assistant keeps the view current

1. When an entry changes its state, call `set_defect_state_1(number, state; commit)`. It writes the state and the
   date, saves the table and draws the charts again.
2. When a step starts, mark it `:active`. When it ends, mark it `:done`, or `:dropped` with an entry that says why.
3. At gate A and gate B, add one entry to the step with the words of the maintainer.
4. When a task group starts, open no tab for it: it shows under "Tasks of the editor" in the explorer tab. The
   workflow gets no entry for a task group.
5. After each change of the workflow, call `save_workflow_1()`.
6. When a program rewrites a file that a tab shows, load it again with `reload_file_from_disk!`.

### 9.3 The files

The folder of D10, `/home/projectured/workspace/ghci-baseline-catch-up/evidence/defect-repairs/`, outside git,
holds:

- `workflow.pred`: the workflow.
- `defects.pred`: the table of the defects. The charts come from it, so no other file keeps the progress.
- `ide-session.jl`: the code that opens the four tabs of §9.1 again after a restart of the editor, and defines the
  helpers of §9.2. The assistant passes its text to one `execute_julia_code` call. It reads the plan from the
  worktree and the two other files from this folder.
