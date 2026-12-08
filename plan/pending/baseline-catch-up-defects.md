# Repair the defects that the baseline catch-up found

Status: **planned**, not approved. Created 2026-11-23 at the request of the maintainer: "save the defect list as a
pending plan in inet which needs to be done separately".

Checkout: INET `master` at `b436a63418` (2026-11-23), with the baseline pins statistics `853dd92020` and media
`cd94c731e7`. No local change.

Approval: pending. The request for this plan does not approve a repair ([PLR-APPROVAL](../../doc/project/rule/planning.md#plr-approval)).
Each repair needs its own approval before its implementation starts.

## 1. Where the list comes from

The baseline catch-up of 2026-11-12 to 2026-11-23 brought the statistical and chart baselines from the green point
`9ccb5c8e59` (2026-09-22, "G" below) up to master `bc39ec7571`, in 93 steps. For each commit that moved a result, the
catch-up found the cause and checked whether the change is correct. Each genuine bug that it found in a commit that it
examined went into a defect list as BD-n. The list holds old bugs and bugs with no effect on the results too.

A step whose cause is a defect kept the new values in the baseline, with the mark `Defect: BD-n` in the message of
the baseline commit. So the baselines of master hold the values of the open defects. A repair moves them again, with
its own explanation.

The list has 51 entries. Seven are repaired: BD-0, BD-1, BD-2, BD-22 and BD-45 by commits of the catch-up, and BD-42
and BD-50 by `858477687b` and `dd73c4376b` after it. This plan holds the 44 open entries. On 2026-11-25 the review of
change R2 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) against the RFC found two
more faults, and the maintainer added them as BD-51 and BD-52 ("yes to all of your questions"), so the list has 53
entries. On 2026-11-26 the re-check of change R6 closed BD-35 and found two narrower faults, and the maintainer added
them as BD-53 and BD-54 ("agreed"), so the list has 55 entries. On 2026-11-29 the preparation of change R18 found the
fault of BD-36 in two more examples, and the maintainer added it as BD-55 ("I approve R18 gate A with your
recommendations"), so the list has 56 entries. On 2026-11-29 the preparation of change R12 found two older faults
of the compound queues, and the maintainer added them as BD-56 and BD-57 ("I approve, yes"), so the list has 58
entries. On 2026-11-30 the preparation of change R13 found that three QUIC signals exist once for each process, and
the maintainer added it as BD-58 ("I approve this change"), so the list has 59 entries. On 2026-11-30 the
preparation of change R17 found the fault of BD-10 at the tail loss probe, and the maintainer added it as BD-59 ("I
approve R17"), so the list has 60 entries. On 2026-12-01 the preparation of change R20 found three more faults, and
the maintainer added them as BD-60, BD-61 and BD-62 ("I approve this with your recommendations"), so the list has 63
entries. On 2026-12-01 the preparation of change R21 found a fault of the reordering timer of RACK, and the maintainer
added it as BD-63 ("I approve R21"), so the list has 64 entries. On 2026-12-01 the review of the direction of the repairs found six more, and the
maintainer added them as BD-64 to BD-69 ("yes, we should do them"), so the list has 70 entries. On 2026-12-02 the
preparation of change R28 found two changes of ssthresh with no sample, and the maintainer added them as BD-70 ("yes,
I approve"), so the list has 71 entries. On 2026-12-03 the analysis of change F2 of
[baseline-catch-up-defect-repairs-follow-up.md](../done/baseline-catch-up-defect-repairs-follow-up.md) found four more, and the
maintainer added them as BD-71 to BD-74 ("I approve F2"), so the list has 75 entries. On 2026-12-03 the preview of
change F6 found a gap of RACK at the cumulative ACK, and the maintainer added it as BD-75 ("yes I approve"), so the list
has 76 entries. On 2026-12-03 the preview of change F7 found two faults of the tail loss probe and of Karn's rule, and
the maintainer added them as BD-76 and BD-77 ("I approve all"), so the list has 78 entries. On 2026-12-04, at gate B of
F5, F6 and F7, the stall that F6 shows in `examples/inet/bulktransfer` gave two more faults, and the maintainer kept F6
back until the faults that it shows are repaired with it ("yes"), so BD-78 and BD-79 join and the list has 80 entries.
On 2026-12-05, at gate A of F6 with BD-78 and BD-75, the maintainer added four faults that its preview found, BD-80 to
BD-83 ("I approve with all recommended answers"), so the list has 84 entries.
From 2026-12-06 to 2026-12-08 the changes F8 and F9 of that plan found ten more, and the maintainer added them as BD-84
to BD-93, so the list has 94 entries. That plan closed on 2026-12-08; of its entries only BD-55 is open.
The list itself is a file of
the job copy of the catch-up (`evidence/defects.json`), outside git, so this plan gives the complete facts of each
entry. The evidence of each step (logs, experiments, row differences) is in `evidence/steps/step-NNN/` of that job
copy. The baseline commit of each step in `statistics` and `media` gives the explanation of the step.

A check of master `d8a58564ee` on 2026-11-24 found BD-40 repaired before this list was written, BD-28 repaired, and
the IEEE 802.11 part of BD-33 repaired. An entry that the check changed has a line "State (2026-11-24)". So 42 entries
are open. The plan [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) repairs 27 of them: the
entries outside IEEE 802.11 that are new since v4.7.0 or easy. Later commits of that day address BD-29 and BD-30
(`bdd73c5a60`) and BD-31 (`ad34cc37dc`); their subsections of §3 describe them.

Each entry was found and checked at the commit that it names. The entries that say "master" were checked at
`bc39ec7571` or earlier. The commits from `bc39ec7571` to `b436a63418` change no source file of an entry: they change
LMac, one comment of the visualizer, the build and the baselines. A spot check at `b436a63418` finds the code of
BD-9, BD-30, BD-33, BD-34 and BD-37 unchanged.

## 2. Rules for each repair

1. Before the work, check the entry again on the master of that day. Master changes, and an entry can be repaired or
   changed by other work ([PLR-GROUNDED](../../doc/project/rule/planning.md#plr-grounded)).
2. Repair each entry, or each group of section 3 that shares one cause, as its own change: its own commit or series,
   its own classification and its own approval. Do not mix a repair with other work
   ([PR-SPLIT-DRIVEBY](../../doc/project/rule/pull-request.md#pr-split-driveby)).
3. Before the repair, write the test that shows the fault. Several entries were found by reading the code and never
   run (BD-25, BD-26, BD-29, BD-30, BD-32, BD-49; BD-11 on master). If the test does not show the fault, record that
   and close the entry.
4. A protocol repair needs its protocol tests and its reviewer document
   ([TR-PLAN-PROTOCOL](../../doc/project/rule/testing.md#tr-plan-protocol)). The "Check" line of each entry gives the
   idea of the test, not the test.
5. If a repair moves recorded results, re-record them in the same change, with the reason of each move
   ([change-a-baseline.md](../../doc/project/guide/change-a-baseline.md)). The "Baselines" line of each entry names the
   tests that hold values of the defect. "None" means that no test of the suites is known to show it.
6. TCP: the defaults of `~Tcp` follow the RFCs. A behavior that only Linux has gets a parameter, and `~LinuxTcp` sets
   it ([Tcp.ned](../../src/inet/transportlayer/tcp/Tcp.ned)).
7. An entry that is a limit of a model (BD-46, BD-47, BD-48) can end as a documented limit, if the maintainer decides
   not to extend the model.

## 3. Proposed order and groups

The maintainer decides the order. This proposal starts with the faults that stop a flow or a run, lose traffic, or
give values with no meaning.

| Priority | Entries | Reason |
| --- | --- | --- |
| 1 | BD-21, BD-44, BD-49, BD-33, BD-40, BD-39, BD-29, BD-30 | a TCP flow stops; pings get no answer with default bridge settings; NaN and a failed assertion; a run stops; a congestion window with no bound; a missing MPDU counts as received |
| 2 | BD-43, BD-38, BD-27, BD-26, BD-25, BD-35, BD-4, BD-7, BD-8, BD-14, BD-11, BD-32, BD-15, BD-24, BD-41, BD-37, BD-28 | the model departs from its standard or its own rules, and results move |
| 3 | BD-17, BD-18, BD-19, BD-20 | the defaults of `~Tcp` have a behavior of Linux with no parameter |
| 4 | BD-3, BD-10 | a value is not recorded, or keeps an old value |
| 5 | BD-31, BD-36 | the baselines of two examples show chance, not the effect of a commit |
| 6 | BD-5, BD-6, BD-9, BD-12, BD-13, BD-16, BD-23, BD-34 | text, documentation and small code faults with no known effect on the results |
| 7 | BD-46, BD-47, BD-48 | the limits of the obstacle loss model |

These entries share a cause or a place, so one change can repair each group:

- BD-14, BD-19 and BD-20: the count of the bytes in flight of TCP.
- BD-21 and BD-23: the override timer of the sender SWS avoidance.
- BD-29 and BD-30: `BlockAckRecord::getAckState()`.
- BD-8 and BD-39: the reaction of `TcpTahoe` to duplicate ACKs.
- BD-5, BD-13 and BD-16: comments of TCP, one commit.
- BD-46, BD-48 and BD-49: the constants and the equations of the material model.
- BD-31 and BD-36: the mapping of random streams in two examples.

The commit entries of each change ([PR-SERIES-PLAN](../../doc/project/rule/pull-request.md#pr-series-plan)) go into
this plan when the maintainer approves that change.

### Arithmetic 5 GHz band centers, BD-28

The maintainer requested implementation of this repair on 2026-11-23.

Commit `BD-28`, “ieee80211: fix: align 5 GHz arithmetic band centers to 5 MHz grid”.
Update `Ieee80211CompliantBands::band5GHz` in
[Ieee80211Band.cc](../../src/inet/physicallayer/wireless/ieee80211/mode/Ieee80211Band.cc) to pass `start = MHz(5002.5)`
so `Ieee80211ArithmeticalBand::getCenterFrequency(channelIndex)` produces `5000 + 5 * (channelIndex + 1)` MHz
(`5005..6000` MHz for indices `0..199`), following IEEE Std 802.11-2024 Clause 17.3.8.4.2 Equation (17-27) and
Clause 19.3.15.3 Equation (19-88) for `n_ch = 1..200` with 0-based `channelIndex = n_ch - 1`. Keep all other
bands and the unmapped standard-channel rejection of `"5 GHz"` unchanged.

- Extend [Ieee80211Band_1.test](../../tests/unit/Ieee80211Band_1.test) to assert all 200 center frequencies
  (`5005..6000` MHz), index `35` matching `"5 GHz (mapped 20 MHz)"` index `0` at `5180` MHz, out-of-bounds
  rejection (`-1`, `200`), and preserved `"5.9 GHz"` centers (`5860..5920` MHz). Before the fix, index `0` fails
  at `5002.5 MHz != 5005 MHz`.
- Add [A_5ghzBandCenters.test](../../tests/protocol/wifi/11a/A_5ghzBandCenters.test).
  An 802.11a infrastructure network (`ap`, `sta1`, `sta2`) runs on `"5 GHz"` channels `0` (`5005` MHz), `35`
  (`5180` MHz), and `199` (`6000` MHz) beside a passive ad-hoc `"5 GHz (mapped 20 MHz)"` index `0` listener
  (`5180` MHz). Check on-air `Ieee80211Channel` and `INarrowbandSignalAnalogModel` carrier frequencies on both
  initial management and `ST_DATA` transmissions, UDP delivery at `sta2`, and cross-band reception on `5180` MHz
  only in Run 1. On parent `0cb56f4a6f`, Runs 0 and 2 fail on the `2.5` MHz carrier mismatch (`5.0025` and
  `5.9975` GHz) and Run 1 fails with a scalar partial-interference error between `5.1775` GHz and `5.18` GHz.
- Re-record the moved `minSnir:histogram` statistical baselines for `showcases/wireless/multiradio` and
  `examples/wireless/nic` `Ieee80211MacV2X` in `inet-framework/statistics#5` and update the `inet.opp` pin.
- Build both `MODE=debug` and `MODE=release` (`make -j$(nproc) MODE=debug` and `make -j$(nproc) MODE=release`) and run:
  `opp_run_unit_tests --load . -p inet -m debug --no-build -f 'Ieee80211Band_1\.test'`,
  `opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/wifi$' -f '/(A_5ghzBandCenters|A_5ghz)\.test$'`,
  and `opp_run_protocol_tests --load . -p inet -m release --no-build -w '^tests/protocol/wifi$' -f '/A_5ghzBandCenters\.test$'`.
  Coverage limits: `A_5ghzBandCenters.test` exercises scalar-medium 802.11a OFDM transmissions on channels `0`,
  `35`, and `199`; `Ieee80211Band_1.test` checks all 200 indices; `"5 GHz"` intentionally retains no
  standard-channel mapping for HT management and provides no regulatory-domain model.
- Write [Arithmetic 5 GHz band centers](../../tests/protocol/wifi/5ghz-band-centers.md) beside the protocol test
  with the executed before/after comparison and reproducible commands.

### Basic Block Ack bitmap, BD-29 and BD-30

The maintainer approved implementation of this repair on 2026-11-23.

Commit `BD-29/30`, “ieee80211: fix: false acknowledgments in the Basic Block Ack bitmap”.
Adapt the receipt boundary from `5eb3f31938` for current Basic agreements. Seed the boundary from ADDBA and
advance it when Basic receipt history is retired, including receive-window advances that release no complete
MSDU. The bitmap uses cyclic ordering for old positions and exact sequence and fragment receipts otherwise.
See IEEE Std 802.11e-2005, 9.10.3.

- Add [Ieee80211BlockAckRecord_1.test](../../tests/unit/Ieee80211BlockAckRecord_1.test) for an empty record,
  a missing sequence across wrap, fragment-specific receipts, and retirement. Current master returns true
  for an in-range position in the empty record and can mistake the hole at 4094 for an old position.
- Add [WifiBasicBlockAckMissingData.test](../../tests/protocol/wifi/common/WifiBasicBlockAckMissingData.test).
  A station negotiates a Basic agreement with the AP, loses its first Block Ack policy DATA at the AP,
  and requests feedback after one MPDU. Check the AP's actual bitmap and the station's retry of the
  original sequence and TID. The empty record on the parent falsely acknowledges the missing DATA.
  Repeat with an out-of-window group frame in place of the missing unicast. Its sequence must leave the
  individual agreement untouched, so the bitmap still leaves the missing bit clear and the sender retries.
  Repeat with a group frame bearing the same sequence and fragment as the missing unicast. Check that the
  reply to the first received unicast retry sets the receipt bit.
- Extend [Ieee80211BlockAckReordering_1.test](../../tests/module/Ieee80211BlockAckReordering_1.test)
  with cases 11–17. In cases 11–13, drive successive BARs, one BAR exactly half a cycle past the last delivered receipt,
  and DATA beyond the receive window. Keep a live sequence partially received and check its positive and
  missing fragment bits in the Basic response. Check that a stale BAR leaves the current window intact.
  In case 14, receive fragment 0 at sequence 4095 and use three forward BARs to advance the window through
  a full cycle without new DATA. Check that the old receipt no longer sets fragment 0's bit when 4095 is reused.
  In cases 15–16, deliver a broadcast from the same peer and TID as an active Basic or Compressed agreement.
  The broadcast must reach ordinary delivery and leave the individual window and its receipts intact.
  Follow a broadcast with a matching first unicast retry and then a duplicate of that retry. Deliver the
  first retry once with either agreement and without an agreement (case 17).
- Build INET in debug mode and select these files with the unit and Wi-Fi protocol runners. Check the
  existing Compressed record and exchange tests as controls. The air-interface test covers an empty
  receiver record. The unit test covers sequence wrap and receipt retirement.
- Write [Basic Block Ack receipt reporting](../../tests/protocol/wifi/basic-blockack-receipts.md) beside
  the protocol test. Record the exact parent and repaired runs and their outcomes.

### Block Ack duplicate-drop reporting

The maintainer approved the six failing run-0 statistical baseline refreshes on 2026-11-24.

Commit `BA-REPORT`, “ieee80211: fix: report duplicate retries from the Block Ack receive window”.
Implement IEEE Std 802.11-2024, Table 10-6, RC9/RR4. The receive window handles duplicate
filtering under an agreement and the recipient reports confirmed retry drops. Extend
`Ieee80211BlockAckReordering_1` cases 15 and 16 to check the signal for both buffered and
previously delivered duplicates. Reuse the matching-sequence over-the-air test and the
[reviewer evidence](../../tests/protocol/wifi/basic-blockack-receipts.md).
Extend case 17 to leave a matching unicast entry in the ordinary cache before accepting
a Basic agreement. The first in-window retry must be delivered and emit no duplicate drop.

### Basic Normal Ack retry reporting

Commit `BA-BASIC-NORMAL-ACK`, “ieee80211: fix: count Normal Ack retries under Basic Block Ack”.
Depends on `BA-REPORT`. The Basic receipt record and reordering service retain evidence
of received Normal Ack fragments while keeping their bitmap bits clear. In the parent
the delivered sequence 100 leaves no receipt at the duplicate check, so its retry
is discarded without a signal.

- Add case 18 to [Ieee80211BlockAckReordering_1](../../tests/module/Ieee80211BlockAckReordering_1.test).
  An unseen fragment emits no duplicate signal. A repeat of the delivered Normal Ack fragment
  emits one. The Basic bitmap bit remains clear.
- Verify the approved release-mode `MixedTraffic` run-0 result. The receiver counts
  the retry of `Large-12`, raising the duplicate count from 12 to 13. The five other
  focused statistical comparisons retain their expectations.
- Build `MODE=debug` for the module fixture and `MODE=release` for the statistical comparisons. Run from the INET worktree root with the [module and statistical commands and filters](../../tests/protocol/wifi/basic-blockack-normal-ack-retries.md#verification).
- Record case 18 and the baseline comparison in [Basic Normal Ack retry reporting](../../tests/protocol/wifi/basic-blockack-normal-ack-retries.md).

### Compressed duplicate reporting after a reorder gap

Commit `BA-COMPRESSED-PRIOR-RECEIPT`, “ieee80211: fix: classify late Compressed retries using prior receipts”.
Follows `BA-BASIC-NORMAL-ACK` in the series and uses the duplicate callback from `BA-REPORT`.
The recipient service reads the Compressed receipt before updating it and passes that result
to `BlockAckReordering::processReceivedQoSFrame`. The declaration specifies the required order.
In the parent, a first-seen retry of sequence 101 can create the receipt that marks itself as a duplicate.

- Add case 19 to [Ieee80211BlockAckReordering_1](../../tests/module/Ieee80211BlockAckReordering_1.test).
  After reordering skips 101, the first arrival sets the Compressed bit and emits no duplicate
  signal. The next retry emits one signal.
- Run the six focused release statistical comparisons against the Basic follow-up's pin.
  Each is expected to match its reference.
- Build `MODE=debug` for the module fixture and `MODE=release` for the statistical comparisons. Run from the INET worktree root with the [module and statistical commands and filters](../../tests/protocol/wifi/compressed-blockack-retry-receipts.md#verification).
- Record case 19 and the baseline comparison in [Compressed retries after a reorder gap](../../tests/protocol/wifi/compressed-blockack-retry-receipts.md).

### LAN mobility random stream, BD-31

The maintainer approved implementation and the scoped baseline refresh on 2026-11-23.

Commit `BD-31`, “examples: fix: isolate lan80211 mobility from Wi-Fi backoff”.
Give the moving hosts RNG 1 in all three `lan80211` INI files. Wi-Fi backoff continues to draw from RNG 0.
Re-record the run-0 fingerprints and statistics for `TwoHosts`, `Streaming1` and `Ping1` in the same change.

- Automate the paired 100 s FTP `TwoHosts` run in
  [Lan80211MobilityIndependence_1.test](../../tests/module/Lan80211MobilityIndependence_1.test).
  At seed 0, vary TCP window scaling and check that both hosts keep their waypoint coordinates and change times
  even though the sink receives different amounts of data. The original runs diverge at 68.74 s. The fixed
  runs agree on all 101 logged waypoints.
- Check the run-0 baselines for the three configurations against the original and refreshed expectations. Use
  `tplx`, `~tND` and `~tNl` for fingerprints and release mode for statistics. Smoke-test `NHosts`, `Streaming2` and
  `Ping2` with four hosts.

### Group-frame Duration/ID, BD-25

The maintainer requested implementation on 2026-11-23.

Commit `BD-25`, “ieee80211: fix: stop reserving a successor for single-protection group frames”.
Apply IEEE Std 802.11-2024, 9.2.5.2 a) 9), to HCF's one-frame group sequence. Follow the
existing Block Ack-disabled forecast and omit the successor in the Block Ack-enabled path.
Keep the Duration/ID equation in single protection.

- Add [WifiSingleProtectionGroupDuration.test](../../tests/protocol/wifi/common/WifiSingleProtectionGroupDuration.test).
  Send group DATA with an already extracted successor, a positive TXOP limit, and single
  protection. Observe the transmitted headers and verify that each group frame ends its TXOP
  with zero Duration/ID. Use the model's fragmentation path to make the successor available.
  The legacy forecast can reserve it even though the group sequence ends. Run without Block
  Ack and with the Basic and Compressed profiles as separate cases.
- Run the same fixture before and after the fix with the debug Wi-Fi protocol runner and
  rerun `Ieee80211SingleProtectionGroup_1` as a control for the protection equation.
  Record the comparison in [Group-frame Duration/ID](../../tests/protocol/wifi/single-protection-group-duration.md).

### Basic Block Ack TXOP admission, BD-27

Commit `BD-27`, “ieee80211: fix: bound Basic Block Ack TXOP continuations”.
Use the group-frame reservation fix from PR #1481 as the parent. HCF checks the selected unicast
exchange before transmission, including RTS/CTS and any immediate ACK. Apply the strict TXNAV
comparison in IEEE Std 802.11-2024, 10.23.2.8, and count the leading SIFS against the nonzero TXOP
limit in 10.23.2.9. Keep the protected DATA rate selected before RTS through the CTS step.

- Add [WifiBasicTxopAdmission.test](../../tests/protocol/wifi/common/WifiBasicTxopAdmission.test).
  Use associated non-HT stations and queued UDP traffic to exercise Basic DATA in the production
  MAC. Check multiple protection with and without RTS, and use already extracted unicast fragments
  to exercise single protection. Check a tight TXOP deadline and a reservation too short for RTS/CTS
  plus DATA. Verify that fitting continuations can proceed and that deferred airtime does not
  prevent subsequent Basic DATA and feedback.
- Run the same fixture before and after the fix with a debug library and the Wi-Fi protocol runner
  filtered to `WifiBasicTxopAdmission.test`. The fixture covers continuations with positive
  limits at fixed rates and observes Block Ack feedback as evidence of progress.
  Record the results and controls in [Basic Block Ack TXOP admission](../../tests/protocol/wifi/basic-txop-admission.md).

### Basic Block Ack feedback scheduling, BD-43

Build on the Basic continuation admission from PR #1483.

1. “ieee80211: add: forecast Basic Block Ack requests before DATA transmission” adds the
   read-only query with the active TXOP and shares the existing ACK policy's selection rules.
   Extend [Ieee80211BlockAckScheduling_1.test](../../tests/unit/Ieee80211BlockAckScheduling_1.test)
   with one below-threshold case with an in-window successor and one with an empty queue
   after the current DATA. Check the forecast against live selection after transmission and
   verify that forecasting leaves the queue and ACK state intact. Verify that the ordinary
   and exclusion-aware peeks share a custom queue's ordering. Run the focused debug unit test
   and compare the selected run-0 release fingerprints against PR #1483.
2. “ieee80211: fix: reserve TXOP airtime for a due Basic Block Ack request” calls the forecast
   before HCF sends Basic DATA under single protection. Reserve the full feedback interval in
   the DATA Duration/ID if it fits the deadline. Check the actual request and reply against the
   live reservation and TXOP before submission. Add
   [WifiBasicBarReservation.test](../../tests/protocol/wifi/common/WifiBasicBarReservation.test)
   and compare a fitting request with one that must contend again. Verify the SIFS gap, grant
   identity, advertised duration and matching Basic bitmap in debug and release. Install a
   test ACK policy that checks the active TXOP and its remaining time when HCF calls the
   forecast for the observed DATA.

Compare the affected QoS and fragmentation configurations with matched seeds, using BARs that
open a grant and BARs that follow DATA to explain the change in contention. Keep agreement
retention a separate change. Record the test, workload and fingerprint comparisons in
[Basic Block Ack feedback scheduling](../../tests/protocol/wifi/basic-bar-reservation.md).

## 4. The entries

Each entry gives the place, the fault with its basis, the baselines that hold values of the fault, a proposed repair
and a proposed check. "Step N" is the step of the catch-up that found the entry.

### 4.1 TCP

#### BD-3: TCP does not record the initial cwnd and ssthresh

- **State (2026-11-30):** repaired by `c1d5ede7d9`, on master on 2026-11-30 through the pull request #1524 (change R16
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), with the protocol tests
  `Rfc5681InitialWindowRecorded.test` and its variants for `TcpTahoe`, `TcpWestwood`, `TcpVegas` and `TcpCubic`. Each
  flavour with a window publishes `cwnd` and `ssthresh` at the establishment. It moves 85 statistical tests
  (`statistics` `e4bd529b61`) and no fingerprint; the first `ssthresh` sample is the initial threshold, 4294967295 by
  default.
- **Place:** the TCP flavours, at the establishment of a connection. Older than G; shown by `13b4b270cc` (step 5).
- **Fault:** TCP does not emit cwnd and ssthresh when a connection is established. Before `13b4b270cc`, the initial
  ssthresh was visible only because Reno emitted the unchanged value at each growth step.
- **Baselines:** none. A repair adds rows to many statistical baselines.
- **Repair:** emit both values once, when the algorithm sets the initial window.
- **Check:** the first samples of the two vectors have the time of the establishment.

#### BD-4: a window update counts as a duplicate ACK

- **State (2026-11-27):** repaired by `e5e54f2661` (change R7 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on
  2026-11-27, with the protocol tests `Rfc5681WindowUpdateNoDuplicateAck.test` and
  `Rfc5681SmallerWindowNoDuplicateAck.test` and the reviewer document
  `tests/protocol/tcp/window-update-no-duplicate-ack.md`. `~Tcp` takes any change of the window as a window update, as
  condition (e) says; the new parameter `duplicateAckWindowRule = "linux"`, which `~LinuxTcp` sets, takes a larger or a
  zero window only, as Linux. The fault acts only without SACK, so no stored fingerprint or statistic moves; the
  baselines below date from before SACK was on by default.
- **Place:** [TcpConnectionRcvSegment.cc](../../src/inet/transportlayer/tcp/TcpConnectionRcvSegment.cc), the update of
  the window before `receivedAckForAlreadyAckedData()`. From `45199ea23d` (step 7).
- **Fault:** condition (e) of the duplicate ACK of RFC 5681 (the advertised window does not change) compares the
  window of the ACK with `snd_wnd` after the connection wrote the window of this ACK into `snd_wnd`. So a window update
  (the same ACK number, a new window) still counts as a duplicate ACK. Only stale ACKs are excluded. Experiment W1 of
  step 7 (a test against the old window) moves 3 bulktransfer tests.
- **Baselines:** from step 7, at least `examples/inet/bulktransfer` `inet__inet`, `inet_inet_2a` and `inet_inet_2b`.
- **Repair:** compare the window of the ACK with the value of `snd_wnd` before the update.
- **Check:** a peer sends three ACKs with the same number and a larger window during a transfer. The sender must not
  start a fast retransmit.

#### BD-5: `updateWndInfo()` lost its comment

- **State (2026-11-24):** repaired by `519e772c16` (change R1 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-24.
- **Place:** [TcpConnection.h](../../src/inet/transportlayer/tcp/TcpConnection.h), `getFlightSize()` and
  `updateWndInfo()`. From `b2313324ef` (step 8).
- **Fault:** the new comment of `getFlightSize()` is below the comment of `updateWndInfo()`. The documentation tool
  attaches only the second comment to `getFlightSize()`, and `updateWndInfo()` has no comment.
- **Baselines:** none.
- **Repair:** put each comment above its function.
- **Check:** the fingerprints do not change.

#### BD-6: `calculateSsthreshForRto()` repeats the formula of `calculateSsthresh()`

- **State (2026-12-01):** repaired by `5be047aed2`, on master on 2026-12-01 through the pull request #1546 (change R20
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), with the protocol tests
  `Rfc5681TimeoutThresholdSmss.test`, `Rfc5681FastRetransmitThresholdSmss.test` and
  `Rfc5681FastRetransmitThresholdSmssReno.test`. Both floors call `calculateSsthresh()`. It moves 8 fingerprint runs
  and 7 statistical tests (`statistics` `8160a3491c`). BD-60 and BD-61 take the other uses of `snd_mss`.
- **Place:** [TcpClassicAlgorithmBase.cc](../../src/inet/transportlayer/tcp/flavours/TcpClassicAlgorithmBase.cc),
  `calculateSsthreshForRto()`. From `b2313324ef` (step 8).
- **Fault:** the function repeats the formula of `calculateSsthresh()` with `2*snd_mss` in place of `2*snd_effmss`.
  `TcpAlgorithmBase::calculateSsthreshForFastRecovery()`, the floor at the entry of the SACK recovery and at the tail
  loss probe, has the same fault. SMSS of RFC 5681 equation (4) does not include the TCP options, so it is
  `snd_effmss`. Corrected at gate A of R20 (2026-12-01): the first text said that `snd_effmss` equals `snd_mss`, so no
  result changes. That does not hold: the timestamp option is on each segment (`5118cd85ec`), so `snd_effmss` is 12
  bytes smaller in nearly every connection, and the floor is 2920 where it must be 2896.
- **Baselines:** in the image of the CI before R16, 8 fingerprint runs and 7 statistical tests (§6.3, R20 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)).
- **Repair:** both functions call `calculateSsthresh()`, which counts `snd_effmss`.
- **Check:** after a timeout and at the entry of a SACK recovery, the first `ssthresh` is `max(FlightSize/2, 2*SMSS)`
  with SMSS from the wire.

#### BD-7: after an ECN-Echo at a cwnd of one MSS, new data leaves at once

- **State (2026-11-27):** repaired by `bf536e41bb` (change R8 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on
  2026-11-27, with the protocol tests `Rfc3168EceAtOneSegmentWaitsForTimer.test` and
  `Rfc3168EceAtTwoSegmentsSendsAtOnce.test` and the reviewer document `tests/protocol/tcp/ece-at-one-segment.md`. The wait
  starts only when cwnd is one segment at the ECN-Echo, before the halving; the new parameter
  `eceAtOneSegment = "linux"`, which `~LinuxTcp` sets, does not wait, as Linux. It moves the fingerprint and the
  statistics of `examples/inet/dctcp` `TcpRenoIncast` (`statistics` `593ba94baa`).
- **Place:** `processEce()` and `sendData()` of the connection. From `c875220148` (step 9); the missing effect is older
  than G.
- **Fault:** RFC 3168 section 6.1.2: at an ECN-Echo with a cwnd of one MSS, the sender resets the retransmission timer
  and sends a new packet only when the timer expires. INET restarts the timer, but `sendData()` after `processEce()`
  and the next ACKs send new data at once. In `TcpRenoIncast` client18, a new segment leaves in the same event at
  t=62.059170 s, and 1.2 ms after the reaction at t=62.173818 s, with an RTO of 1 s. The restart also occurs when the
  halving gives one MSS (up to 2 MSS before the halving), where the RFC does not ask for it.
- **Baselines:** `examples/inet/dctcp` `TcpRenoIncast` (from step 9).
- **Repair:** restart the timer only when cwnd is one MSS at the ECN-Echo, and send no new data until the timer
  expires.
- **Check:** an ECN-Echo arrives at a cwnd of one MSS. No new segment leaves before the timer expires.

#### BD-8: `TcpTahoe` takes ssthresh from cwnd, not from FlightSize

- **State (2026-11-26):** repaired by `9facdcab8b` (change R5 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-26, with the protocol test `Rfc5681TahoeThresholdFlightSize.test` and the reviewer document `tests/protocol/tcp/tahoe-threshold-flight-size.md`. It moves the fingerprints of `examples/inet/tcpclientserver` `inet-tahoe` runs 1 to 6, and four ssthresh statistics of `inet-tahoe` run 0 (`statistics` `0f47b1d8b9`).
- **Place:** [TcpTahoe.cc](../../src/inet/transportlayer/tcp/flavours/TcpTahoe.cc) (line 107 at `bc39ec7571`). From
  `b1b214c002` (step 11).
- **Fault:** `TcpTahoe` sets ssthresh to max(cwnd/2, 2*SMSS) at the third duplicate ACK and at a timeout. RFC 5681
  equation (4) uses FlightSize, and RFC 5681 section 3.1 warns against the use of cwnd. When cwnd is larger than
  `snd_wnd`, the value is more than half of the data in flight. In `inet-tahoe` run 0 at t=0.412 s: cwnd 12328,
  `snd_wnd` and FlightSize 7504, ssthresh 6164, where equation (4) gives 3752. The value is above equation (4) at 222
  of the 240 third duplicate ACKs of `inet-tahoe` runs 0 to 6. Reno and NewReno use FlightSize since `b2313324ef`.
- **Baselines:** `examples/inet/tcpclientserver` `inet-tahoe` (from step 11).
- **Repair:** use the calculation of Reno, with FlightSize.
- **Check:** at the third duplicate ACK, with cwnd larger than the receiver window, ssthresh equals
  max(FlightSize/2, 2*SMSS).

#### BD-9: `Rfc6675Recovery` tests `isLost(snd_una + 1)`

- **State (2026-12-01):** repaired by `1d91b3d965`, on master on 2026-12-01 through the pull request #1546 (change R21
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), with the protocol test
  `Rfc6675RecoveryStepTwoAtSndUna.test`. It moves no stored result. BD-63 takes the reordering timer of RACK.
- **Place:** [Rfc6675Recovery.cc](../../src/inet/transportlayer/tcp/flavours/Rfc6675Recovery.cc),
  `receivedDuplicateAck()`, line 332 (337 after R17). From `d6da042a42` (step 12).
- **Fault:** RFC 6675 section 5, step (2), tests IsLost(HighACK + 1), that is the sequence number `snd_una`. The code
  tests `snd_una + 1`. Corrected at gate A of R21 (2026-12-01): the first text said that the results are the same,
  because the segment at `snd_una` is never SACKed. That holds only for the loss detection by DupThresh. With RACK,
  the default, `isLost(x)` is the lost mark of the segment that holds `x`; when the segment at `snd_una` is 1 byte
  long, `snd_una + 1` is a byte of the next segment, so step (2) misses the RACK mark of the segment at `snd_una`, the
  Limited Transmit sends new data first, and the recovery starts one event later.
- **Baselines:** none since R18; before R18, `examples/inet/shutdownrestart` `TCP` run 0.
- **Repair:** test `isLost(snd_una)`.
- **Check:** `Rfc6675RecoveryStepTwoAtSndUna.test`: after the duplicate ACK, the first data segment is the
  retransmission of the byte at `snd_una`.

#### BD-10: the `unacked` vector keeps an old value during SACK recovery

- **State (2026-12-01):** repaired by `3e44feca76`, on master on 2026-12-01 through the pull request #1541 (change R17
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), with the protocol tests
  `Rfc6675RecoveryUnackedFollowsSends.test` and `Rfc6675RecoveryUnackedFollowsSendsDupthresh.test`. The recovery
  publishes `unacked` after each segment of new data of step (C) and of the Limited Transmit. It moves 23 statistical
  tests (`statistics` `e07b15e02d`) and no fingerprint. BD-59 takes the same gap at the tail loss probe.
- **Place:** `Rfc6675Recovery::stepC()` and its Limited Transmit loop. From `d6da042a42` (step 12).
- **Fault:** these sends call `conn->sendSegment()`, which moves SND.MAX but does not emit `unacked`. Before
  `d6da042a42`, the recovery path of the connection emitted it. On master, `Rfc6675Recovery` emits `unacked` nowhere.
  Corrected at gate A of R17 (2026-11-30): the first text said that more than 40 segments leave from t=20.81 s to
  21.81 s and `unacked` does not change. That does not hold: the ACKs publish it, 110 samples in that window, and most
  sends there are retransmissions, which leave SND.MAX - SND.UNA as it is. What is missing are the samples of the new
  data that step (C) and the Limited Transmit send between two ACKs: 247 of the 4997 samples of server conn-17 of
  `inet_inet_2b`, and its recorded maximum is 28800 bytes where the connection had 33120.
- **Baselines:** `examples/inet/bulktransfer` `inet_inet_2b` (from step 12).
- **Repair:** emit `unacked` after each segment of new data that the recovery sends, as the normal send path does.
- **Check:** at each ACK that arrives at the sender during a SACK recovery, the last `unacked` equals the bytes sent
  and not acknowledged.

#### BD-11: with SACK, the sender sends beyond the right edge of the window after a timeout

- **Place:** `TcpConnection::sendData()` ([TcpConnectionUtil.cc](../../src/inet/transportlayer/tcp/TcpConnectionUtil.cc),
  line 2042 at `bc39ec7571`) and `sendSegment()`. Older than G; shown by `d6da042a42` (step 12).
- **Fault:** after a timeout, `sendData()` checks the window with `unackedInWindow = snd_nxt - snd_una`, and `snd_nxt`
  is back at `snd_una`. Then `sendSegment()` skips the SACKed data and sends at `snd_max`. In `inet_inet_2b`, client1
  at t=2.768369 s sends 383585..385037, and the right edge of the window is 383780: 1257 bytes beyond it. The send
  window ends at SND.UNA + SND.WND (RFC 9293 section 3.8.6). The parent of `d6da042a42` sent 51 such segments of
  client1, up to 47721 bytes beyond the edge; `d6da042a42` leaves 1. Master has the same window check; the case was
  not run on master.
- **Baselines:** `examples/inet/bulktransfer` `inet_inet_2b`.
- **Repair:** check the window against the sequence numbers that `sendSegment()` really sends.
- **Check:** with SACK, a timeout occurs when the next data that is not SACKed is near the edge of the window. No
  segment passes the edge.

#### BD-13: `TcpReno.h` keeps the comment of a removed function

- **State (2026-11-24):** repaired by `519e772c16` (change R1 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-24.
- **Place:** [TcpReno.h](../../src/inet/transportlayer/tcp/flavours/TcpReno.h). From `985edc2057` (step 15).
- **Fault:** the commit removes `TcpReno::isInFastRecovery()` but keeps its comment. The comment is now above
  `public:` and describes a function that does not exist.
- **Baselines:** none.
- **Repair:** delete the comment.
- **Check:** the fingerprints do not change.

#### BD-14: a fast retransmit after a timeout gives a burst

- **State (2026-11-27):** the cause is the missing guard of RFC 6582 section 6 in `Rfc5681Recovery`, which `TcpReno`
  and `DcTcp` without SACK use: a fast retransmit in the go-back of a timeout. The burst is go-back retransmissions,
  which RFC 5681 section 3.1 allows, so the sentence below that no new segment can leave holds only for new data. Gate
  A of change R9 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) decided to repair BD-14
  alone, by the guard, at a timeout only; C16 does it.
- **State (2026-11-28):** repaired by `bcf0735586` (change R9 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-28 through the
  pull request #1508, with the protocol test
  `Rfc6582RenoNoFastRetransmitAfterTimeout.test` and the reviewer document
  `tests/protocol/tcp/reno-no-fast-retransmit-after-timeout.md`. A timeout of `TcpReno` and `DcTcp` without SACK sets
  `recover`, and a duplicate ACK below it starts no fast retransmit. It moves the statistics of
  `examples/inet/tcpwindowscale` `WS_enabled` (`statistics` `afc1807da3`) and no fingerprint.
- **Place:** `TcpConnection::getFlightSize()` and `TcpClassicAlgorithmBase::getBytesInFlight()`. From `b2313324ef`
  (step 8); found at step 16.
- **Fault:** after a timeout, the go-back-N slow start sends the window again. A fast retransmit of Reno or NewReno
  without SACK in that time sets ssthresh from FlightSize = `snd_max - snd_una`, which still holds the data sent
  before the timeout. The room to send comes from a smaller count of bytes in flight: `snd_nxt - snd_una` before
  `5414ba0b34`, and the count of Linux without the lost bytes after it. So cwnd jumps, and the sender sends a burst.
  In `tcpwindowscale` `WS_enabled` at t=22.6027 s: cwnd 40656, outstanding 435600, ssthresh 217800, and about 150
  segments leave at once. In the terms of RFC 5681, FlightSize (435600) is larger than cwnd (222156), so no new
  segment can leave. Linux takes ssthresh from cwnd.
- **Baselines:** `examples/inet/tcpwindowscale` `WS_enabled`, and the other tests with a fast retransmit after a
  timeout (from step 8).
- **Repair:** use one count of the data in flight for ssthresh and for the room to send. Repair it with BD-19 and
  BD-20, which change the same count.
- **Check:** a timeout, then three duplicate ACKs during the go-back. The segments that leave after the fast
  retransmit fit in the room that RFC 5681 gives.

#### BD-15: the ACK of the SYN-ACK grows cwnd on the passive side

- **State (2026-11-24):** open on master `d8a58564ee`. A pure ACK of the SYN-ACK does not reach the algorithm (`TcpConnectionRcvSegment.cc:1858` skips it in SYN_RCVD), so the fault occurs only when the ACK of the SYN-ACK carries data (`:750-756`). Change R11 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) repairs it.
- **State (2026-11-29):** the re-check of R11 found that the effect of the 1 byte depends on the flavour on master.
  `TcpTahoe` and `TcpWestwood` grow cwnd by one SMSS at that ACK. `TcpNewReno`, `TcpReno` and `DcTcp` do not grow it,
  only because the cwnd-limited check of slow start (`f7ff78102b`, BD-18) holds the byte back; R15 removes that check
  from `~Tcp`, so R11 lands before R15. `TcpCubic` (`LinuxTcp`) and `TcpVegas` do not grow it. `DcTcp` with ECN counts
  the byte in `processEce()`. So the "4 cwnd rows" below come from step 17, before `f7ff78102b`: on master the case
  occurs in `tcpapp` with `TcpNewReno`, and no stored result moves. Gate A of R11 approved the repair on 2026-11-29.
- **State (2026-11-29, later):** repaired by `04ef5ba63b`, on master on 2026-11-30 through the pull request #1516
  (change R11), with the protocol tests `Rfc5681HandshakeAckNoWindowGrowth.test`, `...Tahoe.test` and
  `...Westwood.test` and the reviewer document `tests/protocol/tcp/handshake-ack-no-window-growth.md`. The ACK that
  completes the handshake in SYN_RCVD no longer reaches the congestion control, with or without data, except for the
  data of a TCP Fast Open server. No stored result moves.
- **Place:** `TcpClassicAlgorithmBase::established()` and `receivedAckForUnackedData()`. From `a653d3bfbc` (step 17);
  the form with one MSS is older than G.
- **Fault:** `established()` sets cwnd to the initial window. Then the same ACK reaches `receivedAckForUnackedData()`
  with 1 acknowledged byte, the SYN. Before `a653d3bfbc`, cwnd grew by one MSS; after it, by 1 byte. RFC 5681 starts
  the data transfer with cwnd at the initial window, and the SYN is no data.
- **Baselines:** `examples/inet/tcpapp` `BurstyTraffic` and `RequestResponseTraffic`. Without the SYN byte, 4 cwnd
  rows of each change.
- **Repair:** do not count the SYN as acknowledged data for the congestion control.
- **Check:** on the passive side, cwnd after the ACK of the SYN-ACK equals the initial window.

#### BD-16: a wrong comment in `Rfc5681CongestionControl::congestionAvoidance()`

- **State (2026-11-24):** repaired by `519e772c16` (change R1 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-24.
- **Place:** [Rfc5681CongestionControl.cc](../../src/inet/transportlayer/tcp/flavours/Rfc5681CongestionControl.cc).
  From `80357d0e09`; found at step 19.
- **Fault:** the comment "cwnd is floored at 2*SMSS everywhere it is reduced" is wrong. A timeout sets cwnd to 1 MSS
  (`TcpClassicAlgorithmBase::processRexmitTimer()`), and the ECN-Echo reaction can leave it at 1 MSS. The code guards
  the division, so no result changes.
- **Baselines:** none.
- **Repair:** correct the comment.
- **Check:** the fingerprints do not change.

#### BD-17: `~Tcp` answers a repeated SYN in SYN_RCVD with a SYN-ACK

- **State (2026-12-02):** repaired by `2239744d72`, on master on 2026-12-02 through the pull request #1551 (change R14
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)): the parameter
  `resendSynAckForRepeatedSyn` selects the answer, and `Tcp.ned` lists the SYN-ACK as a deliberate deviation from the
  text of RFC 9293 3.10.7.4. The default keeps the SYN-ACK by the decision of the maintainer, against the repair that
  this entry proposed: the peer in SYN-SENT drops the plain ACK (RFC 9293 3.10.7.3), so the handshake would wait for
  the timer of the SYN-ACK. No result moves.
- **Place:** the processing of a SYN in SYN_RCVD of a passive open
  ([TcpConnectionRcvSegment.cc](../../src/inet/transportlayer/tcp/TcpConnectionRcvSegment.cc), lines 202 to 239 on
  2026-12-01). From `e8c4285dcd` (step 24).
- **Fault:** `~Tcp` sends the SYN-ACK again for a SYN that arrives again, as Linux `tcp_check_req()` does. RFC 9293
  answers such an unacceptable segment with a plain ACK. This behavior has no parameter and is always on, against the
  rule of `Tcp.ned`.
- **Baselines:** `examples/bgpv4/BgpAndOspfv3`, `examples/manetrouting/multiradio` `MultiRadio` (from step 24).
- **Repair:** a parameter for the behavior of Linux. `~Tcp` answers with an ACK, and `~LinuxTcp` sets the parameter.
- **Check:** a test for each value of the parameter.

#### BD-18: slow start of `~Tcp` has the limit of Linux `tcp_is_cwnd_limited()`

- **State (2026-12-02):** repaired by `6a44294ba4`, on master on 2026-12-02 through the pull request #1551 (change R15
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)): the parameter `cwndLimitedSlowStart`
  selects the limit, and `Tcp.ned` lists it as a deliberate deviation. The default keeps the limit by the decision of
  the maintainer (RFC 7661 section 4.4, Linux), against the repair that this entry proposed: the text of RFC 5681 lets
  a sender that the application or the receive window limits grow cwnd without a bound. No result moves.
- **Place:** the slow start of the classic flavours. From `f7ff78102b` (step 18).
- **Fault:** the slow start of `~Tcp` grows cwnd only while cwnd is below twice the peak of the segments in flight of
  the current window, as Linux `tcp_is_cwnd_limited()` does, always. `Tcp.ned` says that the defaults of `~Tcp` have
  no mechanism that only Linux has, and this one has no parameter.
- **Baselines:** the 42 tests of step 18, and `DcTcpIncast` from step 19.
- **Repair:** a parameter, off in `~Tcp` and on in `~LinuxTcp`.
- **Check:** a sender that the application limits, in slow start, for each value of the parameter.

#### BD-19: without SACK, the classic flavours count the bytes in flight as Linux does

- **State (2026-11-27):** open. It left change R9 at its gate A: the guard of BD-14 does not remove it, because the
  difference showed at step 16 also in runs of `TcpNewReno`, which had the guard then. It needs an analysis of its own
  before a design.
- **State (2026-12-06):** repaired by `c5325d4448` on the branch `topic/baseline-catch-up-defect-repairs` (change F2,
  part 2; part 1 `5336c633f8` adds the parameter `bytesInFlightRule`): `~Tcp` counts the bytes in flight by the rules of
  the RFCs, without SACK the sequence rule of RFC 5681 less the window inflation of a fast recovery, and `LinuxTcp` and
  `LegacyTcp` keep the count of Linux. The re-record is approved.
- **State (2026-12-06):** repaired by `9a98581261`, on master on 2026-12-06 through the pull request #1597 (change F2,
  part 2; part 1 `996a64bc51` adds the parameter).
- **Place:** `TcpClassicAlgorithmBase::getBytesInFlight()`. From `5414ba0b34` (step 16).
- **Fault:** the count has an inferred SACK for each duplicate ACK and lost marks, always. The room to send equals the
  room of RFC 5681, except after a timeout, where the lost marks keep the room smaller. That difference is a mechanism
  that only Linux has, with no parameter.
- **Baselines:** the 6 behavior tests of step 16: `arptest2`, `bulktransfer` `inet__inet` and `inet_inet_2a`,
  `tcp_ppp_reconnect`, `tcpthroughput` `Delay-100ms-advWin64K`, and `tcpwindowscale` `WS_enabled`.
- **Repair:** a parameter. `~Tcp` uses the count of RFC 5681. Repair it with BD-14 and BD-20.
- **Check:** after a timeout, the room to send of `~Tcp` equals the room of RFC 5681.

#### BD-20: with SACK, outside a recovery, `~Tcp` counts the bytes in flight as Linux does

- **State (2026-11-27):** open. It left change R9 at its gate A. The sentence below that RFC 6675 defines its pipe only
  for the recovery is not exact: step (3) of RFC 6675 section 5, Limited Transmit before the recovery, also sends by the
  pipe. It needs an analysis of its own before a design.
- **State (2026-12-06):** repaired by `c5325d4448` on the branch `topic/baseline-catch-up-defect-repairs` (change F2,
  part 2; part 1 `5336c633f8` adds the parameter `bytesInFlightRule`): `~Tcp` counts the bytes in flight by the rules of
  the RFCs, with SACK the sequence rule outside a recovery and the pipe of RFC 6675 in it, and `LinuxTcp` and
  `LegacyTcp` keep the count of Linux. The re-record is approved.
- **State (2026-12-06):** repaired by `9a98581261`, on master on 2026-12-06 through the pull request #1597 (change F2,
  part 2; part 1 `996a64bc51` adds the parameter).
- **Place:** the count of the bytes in flight with SACK. From `958dee5cf3` (step 21).
- **Fault:** the count is the outstanding bytes less the SACKed and lost bytes, plus the retransmitted bytes, always.
  RFC 6675 defines its pipe only for the recovery, so this is a mechanism of Linux with no parameter. The maintainer
  counts it as a defect, although no RFC sets the old count either.
- **Baselines:** `examples/inet/bulktransfer` `inet_inet_2b` (from step 21).
- **Repair:** with BD-19.
- **Check:** outside a recovery, the room to send of `~Tcp` with SACK does not use the count of Linux.

#### BD-21: held data waits for ever, because the override timer does not expire while segments arrive

- **State (2026-11-25):** repaired by `54234c9502` (change R2 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-25, with the protocol tests and the reviewer document `tests/protocol/tcp/sws-override-timer.md`. No stored fingerprint or statistic moves.
- **Place:** `processWindowUpdate()` (from `40b842fc88`) and the persist timer. Shown by `6148d90738` (step 30).
- **Fault:** RFC 9293 section 3.8.6.2.1, rule (4), gives the sender SWS avoidance an override timeout. The persist
  timer is the override timer while the window is open. But `processWindowUpdate()` treats each segment with
  SEG.ACK = SND.UNA, an open window and nothing in flight as a window update. It cancels the persist timer, and
  `sendData()` starts it again with a full RTO. When the peer sends segments at intervals shorter than the RTO, held
  data waits for ever. This is the deadlock that rule (4) prevents. In `inet_inet_2b`: 3223 starts, 3222 cancels and
  0 expiries; the flow from the server to client1 stops at t=11.27 s.
- **Baselines:** `examples/inet/bulktransfer` `inet_inet_2b` (from step 30).
- **Repair:** do not restart a running override timer for a segment that does not change the window. Repair it with
  BD-23.
- **Check:** a sender holds a small segment, and the peer sends data at intervals shorter than the RTO with no change
  of the window. The held segment leaves when the override timer expires.

#### BD-23: the override timeout is one RTO, so at least 1 s

- **State (2026-11-25):** repaired by `8411e13607` and `4f05735a09` (change R2 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-25: the override timeout of `~Tcp` is the RTO held in 0.1 s to 1.0 s, and the parameter `swsOverrideAfterRto` keeps the RTO in `~LinuxTcp`. No stored fingerprint or statistic moves.
- **State (2026-11-24):** open on master `d8a58564ee`. The first interval is at least `minRexmitTimeout`: 1 s in `~Tcp` and 200 ms in `~LinuxTcp`. Change R2 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) repairs it with BD-21.
- **Place:** `startPersistTimer()`. From `6148d90738` (step 30).
- **Fault:** RFC 9293 section 3.8.6.2.1: "The override timeout should be in the range 0.1 - 1.0 seconds." The persist
  timer starts at the RTO, and `minRexmitTimeout` is 1 s, so the override comes after 1 s or more. The RFC also
  suggests the combination with the zero-window probe timer, whose first interval is the RTO (SHLD-29).
- **Baselines:** none at step 30. A repair can move the TCP tests with held data.
- **Repair:** an override interval in the range 0.1 s to 1.0 s, or a documented choice. Decide it with BD-21.
- **Check:** the time from the hold to the send is in the range.

#### BD-32: a data segment of 1 byte gets an ACK at once

- **State (2026-11-28):** repaired by `2a2c1cdc28` (change R10 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-28 through the
  pull request #1508, with the protocol tests
  `Rfc9293OneByteSegmentDelayedAck.test` and `Rfc9293ZeroWindowProbeAckAtOnce.test` and the reviewer document
  `tests/protocol/tcp/one-byte-segment-delayed-ack.md`. The special case is deleted, and the expected trace of
  `tcp_nagle_2.test` has the delayed ACK. Not "none known": it moves 11 fingerprint runs and 9 statistical tests of
  `examples/inet/nclients`, `examples/ipv6/nclients` and `examples/inet/shutdownrestart` `TCP` (`statistics`
  `76f97c7fa4`).
- **Place:** [TcpConnectionRcvSegment.cc](../../src/inet/transportlayer/tcp/TcpConnectionRcvSegment.cc), "check for
  persist probe" ("TODO how to check if it is really a persist probe?"). Older than G; active by default from
  `fce9274b35` (step 44).
- **Fault:** the code sets `ack_now` for each data segment of 1 byte. So with delayed ACKs, 1 byte of data in an open
  window gets an ACK at once, where RFC 9293 SHLD-18 asks for a delayed ACK. A real zero-window probe is not
  acceptable (RFC 9293 section 3.10.7.4) and gets its ACK on that path already. Found in the code; not run.
- **Baselines:** none known.
- **Repair:** delete the special case.
- **Check:** with delayed ACKs, a segment of 1 byte in an open window gets a delayed ACK.

#### BD-34: two deprecated alias parameters of `Tcp.ned` still act

- **State (2026-12-01):** repaired by `0249caa2e1` and `0f486ad30e`, on master on 2026-12-01 through the pull
  request #1548 (change R19 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)). The uses name `initialWindow` and
  `tcpEcnMode`, and the two parameters are gone. An ini file that still sets one gets the warning "configuration
  entry had no effect" of OMNeT++. No stored result moves.
- **Place:** [Tcp.ned](../../src/inet/transportlayer/tcp/Tcp.ned): `increasedIWEnabled` and `ecnWillingness`. Found at
  step 48 (`588034dc8a`).
- **Fault:** `increasedIWEnabled` is the same as `initialWindow = "rfc3390"` (since `ed18cbd7ce`), and
  `ecnWillingness = true` is `tcpEcnMode = "rfc3168"` (since `88d161714a`). The maintainer decided on 2026-10-15
  (D-120) that a moved or renamed parameter loses its old name, with no deprecated alias. The aliases are older than
  that decision.
- **Baselines:** none.
- **Repair:** delete the two parameters and their code, change each use in the repository to the new parameter, and
  add a whatsnew entry.
- **Check:** no use of the old names remains; the fingerprints do not change.

#### BD-35: a loss that RACK found waits for a duplicate ACK, the RACK timer or the RTO

- **State (2026-11-26):** **closed** by the re-check of change R6 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) on master
  `f1670fb2e4`; the maintainer agreed. The fault does not hold as written. When an ACK marks a new loss,
  `rackDetectAndMarkLost()` arms the RACK timer with zero delay, and its handler `processRackReoTimeout()` calls
  `reoTimeout()` and `step4()` at the same time; this code is from `4b53fe828a` (2026-10-08), before step 50. And an
  INET receiver puts SACK blocks only on the ACK that it sends at once for an out-of-order segment (BD-53), so between
  INET hosts an ACK with data brings no new SACK information, and RACK marks nothing at it. The exploration test of R6
  shows both (`runs/r6/` of the folder of D10). Check R1 of step 50 acted on the standing marks at every ACK with data,
  also outside this case; the re-check did not explain its moves. The narrower faults are BD-53 and BD-54.
- **Place:** `Rfc6675Recovery::processSACKOption()`, `reoTimeout()` and `step4()`. Active by default from `eca05a10b4`
  (step 50).
- **Fault:** RACK marks losses at each ACK with new SACK information, also at an ACK that carries data. But only a
  duplicate ACK (with no data), the RACK reordering timer or the RTO acts on the marks. In a two-way transfer, whose
  ACKs come with data, a loss that RACK found waits. RFC 8985 section 6.2 runs the detection at each ACK, and its
  result starts the recovery. Check R1 of step 50 (act on the marks at once): the RTOs of three bulktransfer flows
  fall from 5 to 2, 3 to 1 and 3 to 1.
- **Baselines:** none hold a value of the defect alone. A repair moves `examples/inet/bulktransfer` (check R1).
- **Repair:** start the recovery when an ACK with data brings new loss marks.
- **Check:** in a two-way transfer, a loss that RACK finds starts the recovery at that ACK.

#### BD-39: `TcpTahoe` and `TcpWestwood` start a second fast retransmit in the same window

- **State (2026-11-26):** repaired by `8a687bf056` (change R5 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-26, with the protocol tests `Rfc6582TahoeOneFastRetransmitPerWindow.test` and `Rfc6582WestwoodOneFastRetransmitPerWindow.test` and the reviewer document `tests/protocol/tcp/one-fast-retransmit-per-window.md`. It moves the fingerprints of `examples/inet/tcpclientserver` `inet-tahoe` and `inet-westwood` runs 0, 2, 3, 5 and 6, and the statistics of both (`statistics` `bbd9999454`): `inet-tahoe` run 0 does 5 fast retransmits in place of 163, and `inet-westwood` run 0 gets 2 timeouts in place of 1. The numbers of `inet-westwood` above come from before `7beeb0dc88`.
- **Place:** `TcpTahoe::receivedDuplicateAck()` and `TcpWestwood::receivedDuplicateAck()`. Older than G; shown by
  `07722bc21b` (step 59).
- **Fault:** the two flavours have no guard against a second fast retransmit in the same window. A third duplicate
  ACK that their own go-back retransmissions cause starts another fast retransmit and go-back: the functions test
  `dupacks == dupthresh` and nothing else. RFC 6582 section 6 names the problem and its guard, the variable `recover`,
  which `TcpNewReno` has ([TcpNewReno.cc](../../src/inet/transportlayer/tcp/flavours/TcpNewReno.cc), line 47). The
  hold of Nagle on the partial segment of a go-back hid most of it. After `07722bc21b`, `inet-tahoe` run 0 does 164
  fast retransmits in place of 7, with 8 queue drops, and sends 1198 segments in place of 721 for 1 MB (the data
  arrives at 1.83 s in place of 1.26 s). `inet-westwood` run 0 sends 2439 segments in place of 1497 and needs 36
  timeout periods in place of 21 (37.7 s in place of 22.5 s).
- **Baselines:** `examples/inet/tcpclientserver` `inet-tahoe` and `inet-westwood` (from step 59).
- **Repair:** the guard of RFC 6582 section 6 in both flavours.
- **Check:** after a loss and a go-back, one fast retransmit occurs in each window.

#### BD-40: `TcpWestwood` never measures the RTT, so its threshold never moves

- **State (2026-11-24):** **closed.** `7beeb0dc88` (2026-11-04, "tcp: fix: TcpWestwood takes an RTT sample from each ACK of new data") repairs it, with the tests `TcpAlgorithmClassWestwood.test` and `TcpAlgorithmClassWestwoodRto.test` and the reviewer document `tests/protocol/tcp/westwood-rtt-sample.md`. That commit is older than `bc39ec7571`, so the entry was already repaired when this list was written.
- **Place:** `TcpWestwood::receivedAckForUnackedData()`
  ([TcpWestwood.cc](../../src/inet/transportlayer/tcp/flavours/TcpWestwood.cc)). Older than G; shown by `db81577ca0`
  (step 64).
- **Fault:** the function calls `state->sentInfo.clearTo(state->snd_una)` before
  `state->sentInfo.get(firstSeqAcked)`, after the base class moved `snd_una` past the acknowledged segment. So the
  entry of that segment is gone. The RTT of the segment and `w_RTTmin` are never measured, and
  `recalculateSlowStartThreshold()`, which the duplicate ACK path and the timeout path guard with
  `w_RTTmin != SIMTIME_MAX`, never runs. The bandwidth estimate never sets the threshold: the ssthresh vector of the
  client of `inet-westwood` run 0 has no sample. The threshold keeps its initial value, and at the end of each fast
  recovery the window takes it: 65535 before `db81577ca0`, and 4294967295, the default `initialSsthresh`, after it,
  which is no bound. `TcpVegas` reads the entry first and clears the list later. The Westwood paper sets the
  threshold to the estimated bandwidth times the smallest RTT at each loss event.
- **Baselines:** `examples/inet/tcpclientserver` `inet-westwood` (from step 64).
- **Repair:** read the entry before `clearTo()`, as `TcpVegas` does.
- **Check:** the ssthresh vector of `inet-westwood` has samples, and after a loss the threshold equals the estimated
  bandwidth times the smallest RTT.

#### BD-51: data that TCP_CORK holds below the window waits as long as the cork stays set

- **State (2026-11-25):** open. Added by the maintainer on 2026-11-25. Not in the scope of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) until a revision of that plan takes it.
- **Place:** `TcpAlgorithmBase::sendData()` and the cork timer
  ([TcpAlgorithmBase.cc](../../src/inet/transportlayer/tcp/flavours/TcpAlgorithmBase.cc)). From `6db7d1a459`
  (2026-10-13, "tcp: add: TCP_CORK and MSG_MORE, with the cork timer"), new since v4.7.0. Found by the review of R2
  against the RFC, not by a step of the catch-up.
- **Fault:** a partial segment that TCP_CORK holds, with a window below one segment, is also held by the sender SWS
  avoidance. The persist timer starts only when the cork timer does not run, so the override of RFC 9293 section
  3.8.6.2.1, rule (4), never starts. The expiry of the cork timer does not bypass the SWS hold, and the cork timer
  starts again. So the data waits as long as the cork stays set and the window does not grow. Linux
  `tcp_write_wakeup()` ignores the cork. Found in the code; not run.
- **Baselines:** none known.
- **Repair:** the expiry of the override sends the held data also under the cork, as Linux does. Decide the form at
  gate A.
- **Check:** a protocol test: the application sets TCP_CORK and writes less than one segment, and the peer advertises
  a window below one segment with no change. The data leaves at the expiry of the override timer.

#### BD-52: a retransmission timer that runs with nothing in flight delays the override timer

- **State (2026-11-25):** open. Added by the maintainer on 2026-11-25. Not in the scope of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) until a revision of that plan takes it.
- **Place:** `TcpAlgorithmBase::sendData()`, the condition that starts the persist timer, and
  `TcpAlgorithmBase::processTimer()` ([TcpAlgorithmBase.cc](../../src/inet/transportlayer/tcp/flavours/TcpAlgorithmBase.cc)).
  From `e01c747832` (2026-10-09, "tcp: fix: no retransmission at a timeout with nothing in flight") and `6148d90738`
  (2026-10-13, "tcp: fix: the sender avoids the silly window syndrome (RFC 9293 MUST-38)"), new since v4.7.0. Found by
  the review of R2 against the RFC.
- **Fault:** after an ECN-Echo at a congestion window of one segment, RFC 3168 section 6.1.2 resets the retransmission
  timer also with nothing in flight. The persist timer starts only when the retransmission timer does not run. So data
  that the sender SWS avoidance holds in that time gets no override timer until the retransmission timer expires, and
  it can wait one RTO more than rule (4) of RFC 9293 section 3.8.6.2.1 permits. Found in the code; not run. BD-7
  (change R8) changes the same case of RFC 3168.
- **Baselines:** none known.
- **Repair:** start the override timer also while the retransmission timer runs with nothing in flight, or let the
  expiry of that timer send the held data. Decide it with BD-7.
- **Check:** a protocol test: an ECN-Echo at a cwnd of one MSS, then a write that the SWS avoidance holds. The held
  data leaves at the expiry of the override timer.

#### BD-53: an INET receiver puts SACK blocks only on the first ACK after an out-of-order segment

- **State (2026-11-26):** open. Added by the maintainer on 2026-11-26 ("agreed"). Not in the scope of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) until a revision of that plan takes it.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): in the scope of F8, with BD-54 and N3 in one change: the
  receiver puts the SACK blocks on each segment while out-of-order data stays (RFC 2018 section 4), with no parameter,
  LegacyTcp included; the third change.
- **State (2026-12-08):** repaired by `6e88348001`, on master on 2026-12-08 through the pull request #1616 (F8, the
  second set).
- **Place:** `TcpConnection::addSacks()` clears `snd_sack` after one segment
  ([TcpConnectionSackUtil.cc](../../src/inet/transportlayer/tcp/TcpConnectionSackUtil.cc)), and
  `TcpConnection::writeHeaderOptions()` adds SACK blocks only while `snd_sack` or `snd_dsack` is set
  ([TcpConnectionUtil.cc](../../src/inet/transportlayer/tcp/TcpConnectionUtil.cc)). Already in v4.7.0. Found by the
  re-check of change R6, not by a step of the catch-up.
- **Fault:** RFC 2018 section 4: "If sent at all, SACK options SHOULD be included in all ACKs which do not ACK the
  highest sequence number in the data receiver's queue." An INET receiver sends the SACK blocks only on the ACK that it
  sends at once for an out-of-order segment. Its later segments, its data segments among them, carry none while the
  hole stays. Linux puts the SACK blocks on every segment while its out-of-order queue holds data
  (`tcp_established_options()`). So between INET hosts an ACK with data never brings SACK information, and the SACK
  information of a lost ACK does not come again. In the exploration test of R6 (`runs/r6/` of the folder of D10), the 10
  ACKs with data of host B during the recovery of host A carry no SACK block.
- **Baselines:** each stored run with SACK, data in both directions and a loss; not measured.
- **Repair:** put the SACK blocks on every segment while the receive queue holds out-of-order data, as RFC 2018 and
  Linux do.
- **Check:** a protocol test: during a hole, a data segment of the receiver carries the SACK blocks.

#### BD-54: in a recovery, an ACK with data and new SACK information runs neither PRR nor step C

- **State (2026-11-26):** open. Added by the maintainer on 2026-11-26 ("agreed"). Not in the scope of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) until a revision of that plan takes it.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): in the scope of F8, in one change with BD-53 and N3: an ACK with
  new SACK information counts as a duplicate ACK with or without data (DupThresh counting, PRR and step (C) in a
  recovery), and only a cumulative ACK resets DupAcks (N3, below); no parameter.
- **State (2026-12-08):** repaired by `6e88348001`, with its part N3, on master on 2026-12-08 through the pull request
  #1616 (F8, the second set).
- **Place:** `Rfc6675Recovery::isDuplicateAck()` asks for an ACK with no data
  ([Rfc6675Recovery.cc](../../src/inet/transportlayer/tcp/flavours/Rfc6675Recovery.cc)), and
  `TcpAlgorithmBase::countDuplicateAck()` calls `receivedDuplicateAck()` only for a duplicate ACK
  ([TcpAlgorithmBase.cc](../../src/inet/transportlayer/tcp/flavours/TcpAlgorithmBase.cc)). Already in v4.7.0, where
  the duplicate ACK of `TcpConnectionRcvSegment.cc` asks for no data. Found by the re-check of change R6.
- **Fault:** RFC 6675 section 2 counts an ACK that carries new SACK information as a duplicate acknowledgment "even if
  it carries new data". RFC 6937 computes DeliveredData on every ACK of a recovery, and Linux `tcp_fastretrans_alert()`
  runs on each ACK of a recovery. In INET, an ACK at SND.UNA with data and new SACK information runs no PRR
  (`prrCwndReduction()`) and no step C, so its delivered data counts only at the next pure duplicate ACK, and the
  retransmissions wait for it. Only a peer that puts SACK blocks on data segments sends such ACKs: Linux, or INET after
  a repair of BD-53. Found in the code; not run.
- **Fault, second part (N3, the correctness review of F8, 2026-12-07):** `TcpAlgorithmBase::countDuplicateAck()`
  resets DupAcks and limitedTransmitBytes at each ACK at SND.UNA that is not a duplicate ACK, such as a data segment or a
  window update. RFC 6675 section 2 counts the duplicate ACKs "since the last cumulative acknowledgment", and section 5
  resets them only at a cumulative ACK; Linux resets them only when SND.UNA advances (`tcp_reset_reno_sack()`). With
  data in both directions this delays the recovery of DupThresh.
- **Baselines:** none between INET hosts (BD-53).
- **Repair:** count an ACK with new SACK information as a duplicate ACK in `Rfc6675Recovery::isDuplicateAck()`, with or
  without data, as RFC 6675 section 2 says. Decide it with BD-53.
- **Check:** a protocol test with a peer that puts SACK blocks on its data segments: in a recovery, the delivered data
  of an ACK with data lets PRR send.

### 4.2 IEEE 802.11

#### BD-12: the text of the QoS showcase gives the delays of an old run

- **Place:** [showcases/wireless/qos/doc/index.rst](../../showcases/wireless/qos/doc/index.rst). From `fb7aeea94a`
  (step 14); the best effort value is older than G.
- **Fault:** the table "Average end-to-end delay" gives 1300 ms (background) and 345 ms (best effort) for the QoS run.
  The run gave 1312 ms and 414 ms before `fb7aeea94a`, and 750 ms and 233 ms after it. The description of the delay
  and jitter charts and the jitter table come from the same run. The commit updated the charts but not the text.
- **Baselines:** none (text).
- **Repair:** prior commits on `master` (`fa5de30a6d`, `42dbb75bfb`, `28f1dc534c`) updated the end-to-end delay
  table (`112, 112, 112, 115 ms` non-QoS; `698, 256, 1.5, 0.8 ms` QoS), background delay fluctuation onset
  (`1.6 s`), throughput chart y-axis (`7 Mbps`), and post-6 s throughput text (`increases sharply`). Commit
  `BD-12` (“showcases: fix: match the QoS jitter table and text to the current runs”) repairs the remaining stale
  jitter table (mean absolute instantaneous packet delay variation: `0.77, 0.68, 1.6, 5.9 ms` non-QoS and
  `6.7, 1.1, 0.75, 0.45 ms` QoS) and jitter prose (non-QoS voice spacing, post-6 s queue-drain negative
  delay variation, and the `-0.3 ms` background A-MSDU band in the zoomed plot).
- **Check:** verified against release runs of `NonQos` and `Qos` (`run 0`) on `master` `e74ac35bbf` (identical in
  code and baselines to `36cac8abf2`, PR #1489): all compared scalar and vector-summary metrics match the
  `statistics` pin `0efeed37319c` (`2,049` `NonQos`, `4,888` `Qos`, `0` diffs) and all 8 exported 150 DPI
  `Qos.anf` charts match the `media` pin `838086b3f96d` pixel for pixel (`0` differing pixels; no baselines move).

#### BD-25: the Duration/ID of a group frame can reserve a successor that does not come

- **Place:** the Duration/ID of a group frame that is not the final fragment. From the commit message of `c493ce2aa9`
  (step 35).
- **Fault:** with Block Ack support enabled, the legacy Duration/ID calculation can include an already extracted
  successor even when the group frame ends the TXOP. The regression reproduces a 96 µs reservation for a frame
  that transmits in a later TXOP.
- **Baselines:** none.
- **Repair:** apply IEEE Std 802.11-2024, 9.2.5.2 a) 9), by omitting the successor from the single-protection
  estimate when HCF ends the TXOP after the group frame.
- **Check:** the two group MPDUs each advertise zero Duration/ID in their own TXOPs with Block Ack disabled
  and with Basic or Compressed support enabled.
  [Regression evidence](../../tests/protocol/wifi/single-protection-group-duration.md).

#### BD-26: a zero-limit TXOP loses the rest of a fragment burst

- **Place:** [HcfFs.cc](../../src/inet/linklayer/ieee80211/mac/framesequence/HcfFs.cc) `hasMoreTxOps()`, and
  [Hcf.cc](../../src/inet/linklayer/ieee80211/mac/coordinationfunction/Hcf.cc) `transmitFrame()` and
  `canAdmitPreparedData()`. Older than `6e812198d4` (step 37).
- **Fault:** with a TXOP limit of 0 (the default of AC_BE and AC_BK), HCF sends one frame exchange in each TXOP.
  `HcfFs::hasMoreTxOps()` stops at `getRemaining() <= 0`, and from `6e812198d4` `Hcf::transmitFrame()` also refuses
  each later step at `txop->getLimit() == 0`. IEEE Std 802.11-2024 10.23.2.9 a) 1) permits "One or more SU PPDUs
  carrying fragments of a single MSDU or MMPDU" in such a TXOP, with the required acknowledgments. So each fragment of
  one MSDU needs a new channel access. Found in the code; not run.
- **Baselines:** the zero-limit repair changes the three default fingerprints and the statistical
  baseline in run 0 of `showcases/wireless/blockack / Fragmentation` and
  `examples/wireless/mactest / MacEdca`. The first uses AC_BE. In MacEdca, the fragmented
  FTP traffic uses AC_BK. The HCF fragmentation showcase uses port 4000 mapped to AC_VI.
  Its Basic Block Ack packet-size and SNIR charts move when HCF starts checking the lifetime
  of outgoing DATA in the Basic BAR forecast.
- **Preparation BD-26-IDENTITY**, “ieee80211: add: identify and forecast a fragment continuation”.
  Add the shared fragment match, accepted-ACK query and HCF airtime forecast before enabling continuation. The
  [identity unit test](../../tests/unit/Ieee80211FragmentContinuation_1.test) checks the immediate successor
  and rejects different receiver, TID, sequence, allocation, skipped fragment, finished MSDU and A-MSDU cases.
  The preparation leaves transmission behavior unchanged.
- **Commit BD-26**, “ieee80211: fix: continue fragment bursts in zero-limit TXOPs”. Use the accepted
  ACK and preceding transmit step to match the eligible in-progress successor in HCF selection and
  submission. Compare the receiver, type, sequence number, fragment number, and, for DATA, TID and local
  sequence allocation. A single-protection fragment advertises the next exchange. Multiple protection
  budgets the eligible fragment burst when it establishes its reservation. HCF rechecks TXNAV at submission.
- **Protocol tests:** Add [N_TxopFragments.test](../../tests/protocol/wifi/11n/N_TxopFragments.test)
  and [N_TxopFragmentRetry.test](../../tests/protocol/wifi/11n/N_TxopFragmentRetry.test), adapting the
  fixtures from `98cc0c7f99`. After infrastructure association, a sender queues two AC_BE MSDUs.
  Check SIFS between the ACK and the next fragment, Duration/ID through the final ACK, and fresh
  contention for the second MSDU. In the loss fixture, suppress one addressed ACK and check that the
  same fragment retries in a fresh grant, then the next fragment follows the successful retry at SIFS.
  The parent splits the fragments across grants. The tests cover Normal Ack at zero TXOP limit and
  exercise protection modes with fixed rates. The multiple-protection cases also use a 1 µs
  propagation delay to check ACK coverage with a 2 µs round-trip allowance and fresh contention
  when the allowance is zero.
- **Reviewer document:** [zero-txop-fragment-continuation.md](../../tests/protocol/wifi/zero-txop-fragment-continuation.md).
  Run `opp_run_protocol_tests --load . -p inet -m <mode> --no-build
  -w '^tests/protocol/wifi$' -f 'N_TxopFragment(s|Retry)\.test$'` on the release parent build
  and the debug and release builds of the repair.

- **Commit BD-26-BASIC-BAR-EXPIRY**, “ieee80211: fix: exclude expiring DATA from the Basic BAR forecast”.
  Following BD-26 and the BD-43 BAR forecast, make HCF pass the scheduled DATA completion time
  to the originator QoS ACK policy. Filter outstanding DATA and the transmitting frame at that time
  before deciding whether a BAR is due. In run 2 of
  [WifiBasicBarReservation](../../tests/protocol/wifi/common/WifiBasicBarReservation.test),
  the 920 µs lifetime ends during transmission. The parent advertises 128 µs for a BAR and reply
  that HCF skips. Require zero Duration/ID and no matching BAR. Keep the live-DATA controls.
  Run the fixture in debug and release and compare the Basic packet-size and SNIR charts.
  The [reviewer notes](../../tests/protocol/wifi/basic-bar-reservation.md) cover the exchange.

- **Commit BD-26-BASIC-SUCCESSOR-EXPIRY**, “ieee80211: fix: skip single-protection reservations for expiring successors”.
  This follows BD-26-BASIC-BAR-EXPIRY. In
  [Hcf::transmitFrame()](../../src/inet/linklayer/ieee80211/mac/coordinationfunction/Hcf.cc),
  the fallback still reserves 140 µs for the queued sibling of a Basic Block Ack fragment that expires
  during its PPDU. The sibling shares that deadline and HCF discards it before it can transmit.
  Check the already in-progress candidate at DATA completion plus SIFS before advertising the
  following exchange under IEEE Std 802.11-2024 §9.2.5.2(a)(9).
  The Basic series in the fragmentation showcase moves in the packet-size and SNIR charts.
  In the 6,000-byte run, the first changed frame advertises zero Duration/ID after the check.
  Extend [WifiBasicBarReservation.test](../../tests/protocol/wifi/common/WifiBasicBarReservation.test).
  In run 3, establish a Basic Block Ack agreement, fragment at 850 bytes, and give voice DATA a
  1,300 µs lifetime. Assert that fragment 0 starts live and expires during its PPDU. The parent
  fails the zero-Duration/ID assertion. The repair advertises zero, discards fragment 1, and sends
  no BAR for that sequence. Run 4 keeps the sibling live and checks coverage of SIFS plus DATA and
  same-grant continuation with RTS deferred and a BAR threshold of two.
  Record the cases in [basic-bar-reservation.md](../../tests/protocol/wifi/basic-bar-reservation.md#fragment-successor-lifetime).
  Use seed 0 with `opp_run_protocol_tests --load . -p inet -m <mode> --no-build
  -w '^tests/protocol/wifi$' -f 'WifiBasicBarReservation\.test$'` on the release parent
  and on the repair in debug and release. The assertions observe originator behavior.
- **Preparation BD-26-BASIC-RETRY-LOOKUP**, “ieee80211: refactor: expose timed in-progress DATA selection”.
  Extract the ordered lookup in [InProgressFrames](../../src/inet/linklayer/ieee80211/mac/queue/InProgressFrames.cc).
  Route peeking, live extraction and successor selection through one overridable in-progress
  ordering operation. Use the current simulation time for the ordinary peek and retain its pending-queue fallback.
  Check order, exclusion, ACK eligibility, and the exact expiry boundary in
  [Ieee80211BlockAckScheduling_1.test](../../tests/unit/Ieee80211BlockAckScheduling_1.test) with
  `opp_run_unit_tests --load . -p inet -m debug --no-build -f 'Ieee80211BlockAckScheduling_1\.test$'`.
  The default queue retains storage order. Custom queues implement their retry ordering once
  for forecasts and actual transmissions.
- **Commit BD-26-FRAGMENT-BATCH-ORDER**, “ieee80211: fix: honor queue ordering after fragment batch extraction”.
  When successor selection extracts several fragments, register the full batch and ask the queue
  which eligible fragment comes next. In `Ieee80211BlockAckScheduling_1`, a queue that prefers
  fragment 1 must return it both immediately after extraction and at live transmission selection.
- **Commit BD-26-BASIC-RETRY-SUCCESSOR**, “ieee80211: fix: reserve the next live Basic Block Ack retry”.
  This uses BD-26-BASIC-RETRY-LOOKUP and extends BD-26-BASIC-SUCCESSOR-EXPIRY. A missed Basic Block Ack leaves retries from two
  MSDUs in progress. During the first retry PPDU, the first MSDU's sibling expires, while a later
  retry stays live. The parent clears the reservation and the later retry contends again.
  Have HCF and [InProgressFrames](../../src/inet/linklayer/ieee80211/mac/queue/InProgressFrames.cc)
  forecast the first in-progress successor eligible at DATA completion. Reserve airtime only
  if that candidate still has lifetime at its earliest start after SIFS and the full exchange
  fits the TXOP. Include RTS/CTS and the immediate response when required. Check the complete
  exchange against the encoded single-protection field and the strict TXNAV admission rule.
  The Basic series in the SNIR chart moves. In its 0.07 mW run, a fitting replacement starts
  at SIFS in the original grant, 600 µs before the previous run starts that retry.
  Add [WifiBasicBarRetrySuccessor.test](../../tests/protocol/wifi/common/WifiBasicBarRetrySuccessor.test).
  Establish a real Basic Block Ack agreement and lose a reply covering two MSDUs. With no BAR due
  after the expiring retry, assert that the first retry advertises airtime for a live later
  sequence and that this sequence follows after SIFS in the original retry's grant.
  Repeat with a custom voice queue that prefers the second MSDU's shorter fragment 1.
  Require the opening Duration/ID to equal SIFS plus the airtime of the actual selected retry.
  Repeat with a 300 µs grant and a 2,710 µs lifetime. The live replacement needs
  160 µs including SIFS, while only 150 µs remain. Check zero Duration/ID at the sibling drop.
  The previous activation without the deadline check advertised 160 µs in this case.
  Retain the expired-sibling and live-sibling controls from BD-26-BASIC-SUCCESSOR-EXPIRY.
  Record the cases in [basic-bar-reservation.md](../../tests/protocol/wifi/basic-bar-reservation.md).
  Use seed 0 with `opp_run_protocol_tests --load . -p inet -m <mode> --no-build
  -w '^tests/protocol/wifi$' -f '(WifiBasicBarRetrySuccessor|WifiBasicBarReservation)\.test$'`
  on the release parent and on the repair in debug and release. The test observes originator
  selection, reservation and retry timing.
  In the same commit, extend [WifiBasicBarRetrySuccessor.test](../../tests/protocol/wifi/common/WifiBasicBarRetrySuccessor.test)
  to check response airtime. Use the opening retry's PHY mode for SIFS.
  In a 350 µs grant, have a fixture ACK policy choose Normal Ack for the identified replacement
  after the lost Block Ack. Check that DATA and the two SIFS intervals fit, that the configured
  immediate ACK pushes the exchange over the deadline, and that Duration/ID is zero.
  In a 4 ms grant, have a fixture RTS policy protect the identified replacement. Check that
  the complete exchange fits the TXOP and that the advertised reservation stays zero because
  single protection cannot encode enough airtime to satisfy strict TXNAV admission. Check the
  estimator's RTS, SIFS, CTS and DATA cost using 6 Mbps RTS and a 12 Mbps CTS override so the TXNAV
  refusal does not mask a missing airtime component or an ignored CTS override. Run the existing
  focused selector in debug and release. These are test cases for the existing estimator and do
  not change production behavior.

#### BD-27: with Basic Block Ack, HCF keeps the legacy admission of a further exchange

- **Place:** `Hcf::prepareDataTransmission()`. From the commit message of `6e812198d4` (step 37).
- **Fault:** with `isBlockAckSupported = true`, HCF keeps the legacy admission of a further exchange in a TXOP ("Block
  Ack support retains legacy admission"). The forecast of an RTS covers only RTS, SIFS and CTS. So an exchange can
  run past the remaining TXNAV and the TXOP limit (IEEE Std 802.11-2024 10.23.2.8 and 10.23.2.9). `6e812198d4` repairs
  this fault without Block Ack support. `ad59ba2ec1` admits prepared DATA with the complete cost of the exchange only
  for Compressed Block Ack: `Hcf::prepareDataTransmission()` answers LEGACY unless `blockAckVariant` is COMPRESSED.
  So Basic Block Ack keeps the fault (checked at `292582ba24` and at `bc39ec7571`).
- **Baselines:** five run-0 fingerprint cases change when a DATA continuation after an expired
  reservation waits for a fresh grant. See the [fingerprint comparison](../../tests/protocol/wifi/basic-txop-admission.md#fingerprint-comparison).
- **Repair:** the complete cost of the exchange for Basic Block Ack too.
- **Check:** a Basic DATA continuation fits the remaining TXNAV and the TXOP deadline, including
  protection and any immediate response. [Regression evidence](../../tests/protocol/wifi/basic-txop-admission.md).

#### BD-28: the centers of the arithmetic band "5 GHz" are 2.5 MHz off the grid

- **State (2026-11-24):** repaired by `d69fc0eaff` (2026-11-24).
- **Place:** `Ieee80211CompliantBands::band5GHz` in
  [Ieee80211Band.cc](../../src/inet/physicallayer/wireless/ieee80211/mode/Ieee80211Band.cc). Older than G; found at
  step 38 (`51721609f8`).
- **Fault:** the band has the start 5 GHz, the spacing 5 MHz and 200 channels. It puts the center of the channel index
  i at 5002.5 + 5i MHz (start + spacing/2 + spacing * i). IEEE Std 802.11-2024 equation (17-27) puts the centers at
  5000 + 5 * nch MHz. So every center of this band is 2.5 MHz off the grid. Users: `showcases/wireless/multiradio`,
  `examples/wireless/nic`, `tests/module/Ieee80211BeaconSchedule_1.test`.
- **Baselines:** `showcases/wireless/multiradio` (`General`) and `examples/wireless/nic` (`Ieee80211MacV2X`) move by
  ~0.10% in `minSnir:histogram` due to the `+2.5 MHz` carrier shift; wireless fingerprints do not move.
- **Repair:** set `start = MHz(5002.5)` so 0-based `channelIndex = i` maps to `n_ch = i + 1` (`5000 + 5 * (i + 1)`
  MHz, `5005..6000` MHz for `i = 0..199`), matching `band2_4GHz`'s zero-based convention.
- **Check:** [Ieee80211Band_1.test](../../tests/unit/Ieee80211Band_1.test) and
  [A_5ghzBandCenters.test](../../tests/protocol/wifi/11a/A_5ghzBandCenters.test)
  ([Arithmetic 5 GHz band centers](../../tests/protocol/wifi/5ghz-band-centers.md)).

#### BD-29: `BlockAckRecord::getAckState()` reports a missing MPDU as received across the wrap of the sequence number

- **Place:** [BlockAckRecord.cc](../../src/inet/linklayer/ieee80211/mac/blockack/BlockAckRecord.cc),
  `getAckState()`. Older than G; found at step 40 (`5891b964df`).
- **Fault:** the function takes `acknowledgmentState.begin()` as the earliest stored state, but the map orders by the
  plain sequence number. Across the wrap from 4095 to 0, it reports a missing MPDU as received: with the states
  {4093, 4095, 0}, the query 4094 gives true. So the originator does not send that MPDU again. Found in the code; not
  run.
- **Baselines:** none known.
- **Repair:** compare the sequence numbers modulo 4096, relative to the start of the window. Repair it with BD-30.
- **Check:** a unit test of `getAckState()` across the wrap.

#### BD-30: `BlockAckRecord::getAckState()` reports each MPDU as received when no state is stored

- **Place:** [BlockAckRecord.cc](../../src/inet/linklayer/ieee80211/mac/blockack/BlockAckRecord.cc), line 37
  (`return true; // TODO old?`). Older than G; found at step 40.
- **Fault:** when no state is stored, for example for a BAR before any Block Ack DATA arrived, the function reports
  each MPDU as received. Within the window, an MPDU that was not received must report 0. Found in the code; not run.
- **Baselines:** none known.
- **Repair:** within the window, report "not received" when no state is stored. Decide the answer for an MPDU before
  the window.
- **Check:** a unit test of `getAckState()` with no stored state.

#### BD-43: after `f874a26bd9`, Block Ack delivers less than Normal Ack

- **Place:** `Hcf::completeTransfers()` and the frame sequences of `f874a26bd9` (step 76).
- **Fault:** after `f874a26bd9`, Block Ack delivers less than Normal Ack in four of the five pairs of the statistical
  suite. Before, it delivered more in each pair:
  - `examples/wireless/qos` `MacQosWithBlockAck` against `MacQos`, in each access category: background 636 against
    902, best effort 4995, video 4861 and voice 4823 against 5000.
  - `showcases/wireless/fragmentation`: `PacketSizeHCFfragblockack` against `PacketSizeHCFfrag` 259 against 406,
    `ThresholdHCFfragblockack` against `ThresholdHCFfrag` 2238 against 2929, `OnlyPacketSizeHCFfragblockack` against
    `OnlyPacketSizeHCFfrag` 19795 against 19994.

  In the fragmentation runs, the BAR after each burst of fragments waits for a contention of its own ("BAR obtains a
  separate TXOP"). `PacketSizeHCFfragblockack` runs 1741 frame sequences in place of 665, and the medium has no frame
  sequence for 553 ms of 1000 ms in place of 142 ms. In the QoS run, `Hcf::completeTransfers()` also tears an agreement
  down each time the queue of its TID becomes empty (2418 agreements at the access point in place of 8). But an
  experiment without that teardown keeps the loss (557, 4036, 4965 and 5000 packets), so the loss comes from the
  changes of the frame sequence and the extraction. The EDCA rules let a TXOP holder send a further frame exchange,
  such as a BAR, within its TXOP limit, so the separate contention is a choice of the model, not of the standard. No
  Block Ack result moved after step 76, also not with the Compressed Block Ack commits `766ed7c015`, `0fe3286d55` and
  `ad59ba2ec1`.
- **Baselines:** `examples/wireless/qos` `MacQosWithBlockAck`, `showcases/wireless/fragmentation` (from step 76).
- **Repair:** let the TXOP holder send the BAR in its TXOP when the limit permits it. Examine the teardown of an
  agreement at each empty queue as a second change.
- **Check:** the BAR follows the burst in the same TXOP when the limit permits it. Compare the four pairs again.

### 4.3 The radio medium, the obstacle loss and the materials

#### BD-33: the default `maxTransmissionDuration` of the radio medium is shorter than a full-size 802.11 frame at 1 Mbit/s

- **State (2026-11-24):** the part of IEEE 802.11 is repaired by `0cb56f4a6f` (2026-11-24), which sets `mediumLimitCache.maxTransmissionDuration = default(35ms)` in `Ieee80211RadioMedium`. The generic default stays 10 ms, and `LMac`, `BMac` and `XMac` send at 19200 bps by default, so the rest stays open.
- **Place:** [MediumLimitCache.ned](../../src/inet/physicallayer/wireless/common/medium/MediumLimitCache.ned), line 30
  (`default(10ms)`). Older than G; found at step 47 (`ceb825e500`).
- **Fault:** a full-size 802.11 frame (about 1536 bytes with the headers) at DSSS 1 Mbit/s takes 12.3 ms, plus 192 µs
  of preamble. A run stops with "Maximum transmission duration is exceeded" when the rate control falls to 1 Mbit/s
  with full-size segments: `showcases/visualizer/canvas/instrumentfigures` at `ceb825e500`. The module test of the
  LMac repair (`tests/module/LMac_slot_too_short.test`) also sets the limit to 100 ms, because its frames at
  19200 bps are longer than 10 ms.
- **Baselines:** none.
- **Repair:** compute the limit from the radios of the network, or raise the default above the longest frame of the
  supported modes. Decide it with the maintainer. A different limit can move fingerprints.
- **Check:** an 802.11 host at DSSS 1 Mbit/s sends frames of 1500 bytes, and the run ends normally.

#### BD-46: the material model has constants that do not change with the frequency

- **Place:** [Material.cc](../../src/inet/environment/common/Material.cc) and
  [MaterialRegistry.cc](../../src/inet/environment/common/MaterialRegistry.cc). Older than G; found at step 91
  (`4c3c881815`).
- **Fault:** each material has a constant resistivity and relative permittivity, so its loss tangent is
  1 / (2 π f ρ εr ε0) at every frequency. Real materials change both values with the frequency. For example, real
  concrete takes much more loss at 60 GHz than the model gives (1.54 dB for 0.2 m). So `DielectricObstacleLoss` is
  only as good as these two constants at the frequency of the run.
- **Baselines:** none. This is a limit of the model.
- **Repair:** a decision of the maintainer: values that change with the frequency (for example the model of
  Recommendation ITU-R P.2040, which gives the permittivity and the conductivity as functions of the frequency), or a
  documented limit.
- **Check:** a unit test of the loss tangent at two frequencies.

#### BD-47: `DielectricObstacleLoss` ignores refraction, reflections inside the object and diffraction

- **State (2026-11-24):** open on master `d8a58564ee`. Also, `computeObjectLoss()` takes no reflection at the second surface: that code is a comment with `// TODO this returns NaN because n1 > n2` (`DielectricObstacleLoss.cc:116-121`).
- **Place:** `DielectricObstacleLoss::computeObjectLoss()`
  ([DielectricObstacleLoss.cc](../../src/inet/physicallayer/wireless/common/obstacleloss/DielectricObstacleLoss.cc)).
  Older than G; found at step 91.
- **Fault:** the function takes the loss along the straight line from the transmitter to the receiver through the
  object: the decay of a plane wave over the length of that line inside the object, and the reflection loss at the two
  surfaces. It ignores the refraction of the path, the reflections inside the object and the diffraction around it.
  Where the wavelength is comparable to the object or larger (below about 100 MHz for the walls of a building),
  diffraction dominates, and the model does not show it.
- **Baselines:** none. This is a limit of the model.
- **Repair:** a documented limit in the NED documentation of `DielectricObstacleLoss`, or a different model for low
  frequencies. A decision of the maintainer.
- **Check:** the documentation states the range of frequencies and sizes where the model applies.

#### BD-48: `computeReflectionLoss()` ignores the conductivity

- **Place:** `DielectricObstacleLoss::computeReflectionLoss()`. Older than G; found at step 91.
- **Fault:** the function takes the Fresnel equations with the real refractive index sqrt(εr μr) of the material and
  ignores its conductivity, that is the imaginary part of the permittivity. For a large loss tangent (a conductive
  material, or a low frequency: concrete has tan δ 3.99 at 10 MHz and 39.9 at 1 MHz), it gives too little reflection
  at the surfaces.
- **Baselines:** none.
- **Repair:** the Fresnel equations with the complex permittivity εr − jσ/(ω ε0).
- **Check:** a unit test against a value that is computed by hand for concrete at 10 MHz.

#### BD-49: copper and aluminium have NaN constants and wrong resistivities

- **State (2026-11-26):** repaired by `b3757616e3` (change R4 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-26, with the unit tests `ObstacleLoss_DielectricCopper.test` and `ObstacleLoss_DielectricAluminium.test`. No stored fingerprint or statistic moves.
- **Place:** [MaterialRegistry.cc](../../src/inet/environment/common/MaterialRegistry.cc). Older than G; found at
  step 91.
- **Fault:** copper and aluminium have the relative permittivity and permeability NaN, and the resistivities 1.68 and
  2.65 Ω m, which are 10^8 times the real values (1.68e-8 and 2.65e-8 Ω m). So their loss tangent and their
  propagation speed are NaN. `DielectricObstacleLoss` computes the factor NaN for an object of these materials, and
  `ASSERT(0 <= factor && factor <= 1)` fails where it is active. Found by reading the code; not run.
- **Baselines:** none. No example uses a metal object with `DielectricObstacleLoss`.
- **Repair:** the real resistivities, and a relative permittivity and permeability of 1.
- **Check:** a module test with a copper object and `DielectricObstacleLoss`. The factor is a number from 0 to 1.

### 4.4 Other protocols and modules

#### BD-24: the queue length of the compound `REDQueue` of netperfmeter becomes negative

- **State (2026-11-24):** open on master `d8a58564ee`. A code read finds the probable cause: the upper layer pushes through the gate `in`, which is connected to `red.in`, so `CompoundPacketQueueBase::pushPacket()` does not run and the compound emits no `packetPushStarted`, but the MAC pulls through the module, so the compound emits `packetPulled`. `queueLength` counts only the local signals of the compound (`CompoundPacketQueueBase.ned:33`). `RedDropperQueue` has the same connection. Change R12 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) checks the cause with a run and repairs it.
- **State (2026-11-29):** the run of R12 confirms the effect and corrects the mechanism and the scope. The network layer
  does not push: `Ipv4::sendPacketToNIC()` sends a message, and `cGate::deliver()` of OMNeT++ passes it through the gate
  `in` of the compound to the first submodule, so `pushPacket()` and `handleMessage()` of the compound never run. Each
  compound queue that extends `CompoundPacketQueueBase` and gets its packets by message has the fault, not only
  `REDQueue` and `RedDropperQueue`: mainly `EthernetQosQueue` of the Ethernet interfaces, with 41 stored statistical
  tests. A sender that calls `pushPacket()` of the compound counts right. Gate A of R12 approved the repair: the input
  gate of the compound counts the arrival. BD-56 and BD-57 take two older faults of the same class.
- **State (2026-11-30):** repaired by `e9b409eb00`, on master on 2026-11-30 through the pull request #1516 (change R12
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), with the queueing tests
  `CompoundQueue_2.test` and `CompoundQueue_3.test`. It moves 41 statistical tests (`statistics` `c8f363cc0f`) and no
  fingerprint: in `netperfmeter` `TraceFile-Udp`, `queueLength:last` goes from -3443 to 0.
- **Place:** [netperfmeter.ned](../../examples/inet/netperfmeter/netperfmeter.ned) (in --> red.in, red.out --> fifo.in,
  fifo.out --> out, with the base `CompoundPacketQueueBase`) and
  [CompoundPacketQueueBase.cc](../../src/inet/queueing/queue/CompoundPacketQueueBase.cc). Older than G; found in the
  results of step 31 (`5118cd85ec`).
- **Fault:** `westernCoreRouter.ppp[0].queue` has `queueLength:last` -1977 and `queueBitLength:last` -4774528, which is
  minus the bits of all outgoing packets. The compound records `outgoingPacketLengths` but no
  `incomingPacketLengths`, so it counts the packets that leave but not the packets that enter. The cause (the example
  or `CompoundPacketQueueBase`) is not examined.
- **Baselines:** the three netperfmeter tests `TraceFile-Tcp`, `TraceFile-Sctp` and `TraceFile-Udp` (from before G).
- **Repair:** find the cause first, then count the packets that enter.
- **Check:** `queueLength:last` is 0 or more in the three runs; a module test of a compound queue.

#### BD-37: `PassivePacketSource::canPullPacket()` makes the packet

- **Place:** [PassivePacketSource.cc](../../src/inet/queueing/source/PassivePacketSource.cc), line 56 (`// KLUDGE`).
  Older than G; found at step 53 (`590ec7c85d`).
- **Fault:** `canPullPacket()`, a const query, makes the offered packet through a cast. So the creation time of a
  packet and the draw of its random length occur at the first query, not when the packet is pulled. This breaks the
  rule AR-QUEUE-QUERIES (a query changes nothing). `plan/done/queueing-pure-queries.md` records it as F1 and leaves
  it out of its scope. The lifetime of a packet depends on which module asks first: in `tutorials/queueing` `Filter2`,
  the collected packets have 0 s before step 53 and 1 s after it, with the same packets at the same collection times.
- **Baselines:** `tutorials/queueing` `Filter2` (from step 53).
- **Repair:** this needs its own design, because a filter after the source must see the packet before the pull.
  Start from F1 of `plan/done/queueing-pure-queries.md`.
- **Check:** a module test: a query does not change the creation time or the length of the next packet.

#### BD-38: BGP resolves a connection collision when it accepts the TCP connection

- **Place:** [BgpRouter.cc](../../src/inet/routing/bgpv4/BgpRouter.cc) `processMessageFromTcp()`, and
  [BgpFsm.cc](../../src/inet/routing/bgpv4/BgpFsm.cc) `OpenConfirm::BgpOpen` (a TODO). Older than G (`918c20d31c`,
  2026-06-30); found at step 57 (`55ed59fe28`).
- **Fault:** when the router accepts a TCP connection and the socket of the session is CONNECTING (BGP Connect state,
  TCP SYN_SENT) or CONNECTED, and the local address is higher, it aborts the incoming connection. RFC 4271 section 6.8
  detects a collision only when an OPEN arrives, against connections in OpenConfirm (or OpenSent). It says that "a
  connection collision cannot be detected with connections that are in Idle, Connect, or Active states", and it
  closes the loser with a NOTIFICATION (Cease), not with a TCP abort. In `examples/bgpv4/BgpLifecycle` after step 57,
  at 364 s router B aborts the open of the restarted router A, because the open of B (SYN_SENT since 240 s) still
  runs. The session comes up only at 367 s with the 7th SYN of B. If the SYNs of B could not reach A, the session
  would not come up until the open of B ends.
- **Baselines:** `examples/bgpv4/BgpLifecycle` `General` (from step 57).
- **Repair:** accept the connection, detect the collision when an OPEN arrives in OpenSent or OpenConfirm, and close
  the loser with NOTIFICATION Cease.
- **Check:** two routers open at the same time: one session stays, and the other connection gets Cease. Also the
  restart case of `BgpLifecycle`.

#### BD-41: QUIC records two vectors with the same name

- **State (2026-11-30):** repaired by `adfd99ce3b`, on master on 2026-11-30 through the pull request #1524 (change R13
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), with the module test
  `QuicUniqueVectorNames_1.test`. `Statistics` adds the result recorders once for each signal. It moves 1 statistical
  test (`statistics` `0e445c8692`) and no fingerprint: `DecreasingPmtuWithoutPtb` loses the 27 rows of its second
  vectors. Three other `dplpmtud` configurations lose exact copies only, so their stored files stay. BD-58 takes the
  `static` QUIC signals.
- **Place:** [Statistics.cc](../../src/inet/transportlayer/quic/Statistics.cc) `createStatisticEntry()` and
  [Dplpmtud.cc](../../src/inet/transportlayer/quic/dplpmtud/Dplpmtud.cc) `initPmtuValidator()`. Older than G; found at
  step 70 (`666f0f0bc2`).
- **Fault:** `createStatisticEntry()` calls `getEnvir()->addResultRecorders()` at every call with the same signal
  name, and `initPmtuValidator()` makes a new `PmtuValidator` each time the DPLPMTUD search completes. So a run whose
  search completes twice records two vectors named `pmtuValidatorNumberOfLostPackets_cid=0_pid=0`, and two each of
  `pmtuValidatorTimeBetweenLostPackets` and `pmtuValidatorPersistentCongestions`, on `sender.quic`. The second recorder
  gets only the samples emitted after its creation: in `examples/quic/dplpmtud` `DecreasingPmtuWithoutPtb`, the first
  vector holds the lost packet of 5.0151 s, and the second is empty. The old statistical test tool of INET
  (`python/inet/test/statistical.py`, not on master now) merged the rows with `how='outer'`, so the duplicate rows
  paired crosswise and gave false differences when any other row of the file changed.
- **Baselines:** `examples/quic/dplpmtud` `DecreasingPmtuWithoutPtb` (from step 70).
- **Repair:** add the result recorders once for each signal name, or keep one `PmtuValidator` and reset it when the
  search completes again. Also check whether the comparison of the opp_repl runner has the same problem with
  duplicate rows.
- **Check:** the result file of the run has one vector of each name.

#### BD-44: `VlanReqMapper` sends priority-tagged frames on untagged ports

- **State (2026-11-26):** repaired by `5ea3dcb616` and `2138b73fc5` (change R3 of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), on master on 2026-11-26, with the protocol test `Ieee8021qVlanReqMapperUntaggedNoPriorityTag.test` and the reviewer document `tests/protocol/vlan/vlan-req-mapper-untagged.md`. The four configurations no longer set `forwardPcp = false`. No stored fingerprint or statistic moves.
- **Place:** [VlanReqMapper.cc](../../src/inet/linklayer/vlan/VlanReqMapper.cc) `processPacket()`, and
  [PacketDirectionReverser.ned](../../src/inet/linklayer/ethernet/common/PacketDirectionReverser.ned)
  (`forwardPcp = true` by default). From `4a63e09916` (2023-01-17, older than G); found at step 78 (`688c3d74f2`) from
  its commit message.
- **Fault:** `processPacket()` removes the `VlanReq` of a frame when the port sends its VLAN untagged (a mapping to
  -1). But it still requests the 802.1Q encapsulation when a `PcpReq` is present
  (`ensureEncapsulationProtocolReq(..., hasTag<VlanReq>() || hasTag<PcpReq>())`). The tag inserter then writes a tag
  with the PCP and VID 0. So the frame leaves priority-tagged on a port where its VLAN must leave untagged. On the
  customer port of a provider edge bridge, the removed S-tag becomes an S-tag with VID 0. `PacketDirectionReverser`
  forwards the PCP by default, so each bridge with default settings has the fault on its untagged ports.
  `examples/ethernet/vlan` and the provider bridging example set `forwardPcp = false` to avoid it. Experiment E1 of
  step 78: with `forwardPcp = true` in the provider bridging example, no ping gets an answer (0 of 35 in 100 ms), and
  the customer bridges drop 12 frames at their inbound filters. Experiment E1 of step 79 (`d47fa914fb`, the form of
  the code on master): with `forwardPcp = true` in the shared core example, no ping gets an answer (0 of 80), and the
  bridges of the service providers drop 16 frames at their inbound filters.
- **Baselines:** none, because the examples set `forwardPcp = false`.
- **Repair:** do not request the 802.1Q encapsulation for a `PcpReq` alone when the VLAN leaves untagged. Then decide
  whether the examples keep `forwardPcp = false`.
- **Check:** a bridge with default settings sends a frame of an untagged VLAN with no tag. The pings of the provider
  bridging and shared core examples get answers with `forwardPcp = true`.

### 4.5 Examples whose results show chance

#### BD-31: `examples/wireless/lan80211` maps no random stream

- **Place:** `examples/wireless/lan80211/omnetpp.ini`, `omnetpp-ftp.ini` and `omnetpp-streaming.ini`. Older than G;
  found at step 43 (`45a6fb3016`).
- **Fault:** the `MassMobility` of the hosts and the MAC backoff draw from the same stream rng-0. Each change of the
  frame flow changes the number of backoff draws, and so the paths of the hosts and the times of their link breaks.
  The statistical baseline of `omnetpp-ftp.ini` `TwoHosts` moves by +116 %, -52 % and +347 % of the received bytes in
  steps 41 to 43. With the mobility on its own stream (`--num-rngs=2`, `**.mobility.rng-0=1`), the change of step 43
  is -0.6 %. So the test shows chance, not the effect of a commit.
- **Baselines:** the tests of `examples/wireless/lan80211` move with each repair. A repair re-records them once.
- **Repair:** give the mobility and the MAC their own streams in the three ini files.
- **Check:** the experiment of step 43 again: a small change of the frame flow moves the received bytes by a small
  amount.

#### BD-36: `examples/inet/shutdownrestart` maps no random stream

- **State (2026-11-29):** repaired by `dfc4f042f4`, on master on 2026-11-30 through the pull request #1516 (change R18
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)): `[General]` sets `num-rngs = 3` and
  gives the application of each client a stream of its own. With it, neither a change of the timing (R10) nor a change
  of the draws of one client changes the values of the other client. It moves 9 fingerprint runs and the statistics of
  `Ping`, `TCP` and `TcpLwip` (`statistics` `44d06bde86`). BD-55 takes the same fault in `nclients`.
- **Place:** [examples/inet/shutdownrestart/omnetpp.ini](../../examples/inet/shutdownrestart/omnetpp.ini). Older than
  G; found at step 52 (`d1172eff41`).
- **Fault:** the random draws of the two `TelnetApp` clients (command counts, keystroke delays, think times) share the
  stream rng-0. Each change of the timing gives the clients other random values, and the statistical baseline of TCP
  moves: at step 52, the received bytes fall by 45 %. With one stream for each client (`--num-rngs=3`,
  `**.cli[0].app[0].rng-0=1`, `**.cli[1].app[0].rng-0=2`), the change is 232 -> 221 bytes at the server and none at
  the clients.
- **Baselines:** the tests of `examples/inet/shutdownrestart`. A repair re-records them once.
- **Repair:** one stream for each client.
- **Check:** the experiment of step 52 again.

#### BD-55: `examples/inet/nclients` and `examples/ipv6/nclients` map no random stream

- **State (2026-11-29):** open. Found by change R10 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) and named at the gate A of R18; a later
  change of that plan repairs it.
- **State (2026-12-08):** open. It was change F1 of the follow-up plan, deferred on 2026-12-02; the maintainer left it
  out of that plan at its close ("F1 and F3 and deferred and won't be done in this plan"). Its repair starts when the
  maintainer says so.
- **Place:** the ini files of [examples/inet/nclients](../../examples/inet/nclients) and
  [examples/ipv6/nclients](../../examples/ipv6/nclients).
- **Fault:** the random draws of the four `TelnetApp` clients share the stream rng-0, as in BD-36. R10 (C17, the delayed
  ACK of a data segment of 1 byte) changed the application data of `nclients` `inet__lwip` from 2226 to 1038 bytes and
  of `lwip__inet` from 1075 to 1471 bytes. With one stream for each client, 5 of the 8 clients of these two
  configurations kept their values (§6.3, R10 of the plan of the repairs); the other 3 changed through the segment
  sizes that `TelnetApp` reads.
- **Baselines:** the statistical tests and the fingerprints of the configurations of both examples with `TelnetApp`. A
  repair re-records them once.
- **Repair:** one stream for each client application, as in BD-36.
- **Check:** a small change of the timing moves the values of a client only through its own traffic.

#### BD-56: a compound queue does not count a packet that a submodule drops

- **State (2026-11-29):** left out; found by the preparation of change R12 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) (N1) and added by the maintainer at its
  gate A. It waits for a revision of that plan.
- **Place:** [CompoundPacketQueueBase.ned](../../src/inet/queueing/queue/CompoundPacketQueueBase.ned) and
  `CompoundPacketQueueBase.cc`: `queueLength` counts only the local signals of the compound, and the `packetDropped` of a
  submodule is none.
- **Fault:** a `RedDropperQueue` fed by pushes with RED `minth = 0`, `maxth = 1` and `wq = 1` counts 31 incoming
  packets, 4 outgoing and 27 RED drops, and `queueLength:last` is 27 while the queue is empty. Older than v4.7.0.
- **Baselines:** none known: no stored result has a drop inside a compound queue (`queue.red droppedPackets:count` is 0
  in `netperfmeter`, `redmarker` and `dctcp`).
- **Repair:** count the drops of the submodules as drops of the compound.
- **Check:** a queueing test of a compound queue whose submodule drops: the queue length equals the packets in it.

#### BD-57: the drop path of `CompoundPacketQueueBase::pushPacket()` subtracts a packet twice

- **State (2026-11-29):** left out; found by the preparation of change R12 (N2) and added by the maintainer at its
  gate A. It waits for a revision of that plan.
- **Place:** [CompoundPacketQueueBase.cc](../../src/inet/queueing/queue/CompoundPacketQueueBase.cc) `pushPacket()`.
- **Fault:** when the compound is overloaded, `pushPacket()` calls its own `removePacket()`, which emits the local
  `packetRemoved`, and then `dropPacket()`, which emits the local `packetDropped`, so each drop counts -2. A
  `RedDropperQueue` fed by pushes with `packetCapacity = 2` and `PacketAtCollectionEndDropper` counts 31 incoming
  packets, 4 outgoing and 25 drops, and `queueLength:last` is -23 while the fifo holds 2. Older than v4.7.0.
- **Baselines:** none known: no stored result has such a drop.
- **Repair:** emit one signal for a dropped packet.
- **Check:** a queueing test of an overloaded compound queue with a dropper: the queue length equals the packets in it.

#### BD-58: three QUIC signals exist once for each process, not for each connection

- **State (2026-11-30):** left out; found by the preparation of change R13 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) and added by the maintainer at its gate
  A. It waits for a revision of that plan.
- **Place:** [Connection.cc](../../src/inet/transportlayer/quic/Connection.cc) line 398 (`totalRcvAppData`, with a
  `static` byte counter of the whole process) and
  [ReliabilityManager.cc](../../src/inet/transportlayer/quic/ReliabilityManager.cc) lines 144 (`latestRtt`) and 508
  (`persistentCongestionPeriod`): each keeps its signal in a `static` local, so `createStatisticEntry()` runs once for
  the whole process.
- **Fault:** the second connection and the second QUIC module get no recorders of their own. In
  `examples/quic/multiserver` `oneclienthost_reconnect`, the vector `latestRtt_cid=0` of the client also holds the
  samples of connection 1, there is no `latestRtt_cid=1`, the server records no `latestRtt` vector, and
  `server.quic totalRcvAppData_cid=0` also counts the bytes of connection 1. `twoclienthosts` has `latestRtt` for
  `client1.quic` only. Older than v4.7.0.
- **Baselines:** the QUIC examples with more than one connection or more than one QUIC module; a repair adds vectors.
- **Repair:** create the entries for each connection, as the other callers of `createStatisticEntry()` do.
- **Check:** each connection records its own `latestRtt`, `persistentCongestionPeriod` and `totalRcvAppData`.
- **A note for `opp_repl`:** its statistical comparison (`opp_repl/common/util.py:824`, branch `github_ci`
  `93ee86dbe7`) merges rows with `how='outer'` on keys without an occurrence number, so duplicate rows pair crosswise
  and give false differences (21 reported for 1 real in a test of R13); an occurrence column in the key reports the 1.
  702 stored `.sca` files have a duplicated key. This is for the maintainers of `opp_repl`, not a change of this plan.

#### BD-59: a tail loss probe of new data does not publish `unacked`

- **State (2026-11-30):** left out; found by the preparation of change R17 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) and added by the maintainer at its gate
  A. It waits for a revision of that plan.
- **Place:** `TcpConnection::sendTlpProbe()` ([TcpConnectionUtil.cc](../../src/inet/transportlayer/tcp/TcpConnectionUtil.cc)
  line 2457), the probe of new data.
- **Fault:** the probe of new data calls `sendSegment()`, which moves SND.MAX but does not emit `unacked`, as at the
  sends of the SACK recovery of BD-10. In an experiment of R17 (`runs/r17/tlp-experiment/` of the folder of the
  repairs), the relay removes the ACKs of host B for 1 s, the probe timeout at 1.2 s sends 1000 bytes of new data,
  and the next ACK finds the last `unacked` at 4000 bytes against 5000 sent and not acknowledged.
- **Baselines:** the stored runs with a tail loss probe of new data; a repair moves rows `unacked:vector:*`.
- **Repair:** emit `unacked` after the probe of new data, as `sendData()` does.
- **Check:** after a probe of new data, the last `unacked` equals the bytes sent and not acknowledged.

#### BD-60: other TCP flavours count `snd_mss` where RFC 5681 means SMSS

- **State (2026-12-01):** left out; found by the preparation of change R20 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) and added by the maintainer at its gate
  A. It waits for a revision of that plan.
- **Place:** the floor of the ssthresh in `TcpTahoe.cc:135`, `TcpWestwood.cc:114-115`, `TcpVegas.cc:82` and
  `DcTcp.cc:82`; `TcpClassicAlgorithmBase::calculateSsthreshForEce()` (`TcpClassicAlgorithmBase.h:72`); the loss
  window of `TcpTahoe.cc:137` and `TcpWestwood.cc:117`; and `Rfc6582Recovery.cc:62`. Lines of the topic branch on
  2026-12-01.
- **Fault:** these lines count SMSS as `snd_mss`, the MSS option without the timestamp option. With the timestamp
  option on each segment, SMSS is `snd_effmss`, 12 bytes smaller (BD-6, and RFC 5681 section 2). The other parts of
  the model count `snd_effmss`.
- **Baselines:** the stored runs of these flavours, and the ECN runs; not measured.
- **Repair:** count `snd_effmss` where SMSS is meant, one flavour at a time.
- **Check:** a protocol test of each floor, with SMSS from the wire, as the tests of R20.

#### BD-61: the tail loss probe retransmits from 12 bytes before the last segment

- **State (2026-12-01):** left out; found by the preparation of change R20 and added by the maintainer at its gate A.
  It waits for a revision of the plan of the repairs.
- **Place:** `TcpConnection::sendTlpProbe()` ([TcpConnectionUtil.cc](../../src/inet/transportlayer/tcp/TcpConnectionUtil.cc)
  line 2498), the probe that retransmits.
- **Fault:** the probe starts at `snd_max - min(snd_mss, ...)`. With the timestamp option, a segment holds `snd_effmss`
  bytes, 12 fewer than `snd_mss`, so the probe starts 12 bytes before the last segment. In the scenario of
  `Rfc5681TimeoutThresholdSmss.test` with `tlpEnabled = true`, the log says "TLP: probing by retransmitting the last
  12 bytes" (`runs/r20/base-tests/finding-tlp.out` of the folder of the repairs). RFC 8985 section 7.3 retransmits the
  last segment that the sender sent.
- **Baselines:** the stored runs with a tail loss probe that retransmits; not measured.
- **Repair:** start the probe at the start of the last segment that the connection sent.
- **Check:** a protocol test where the probe retransmits: the probe holds the whole last segment.

#### BD-62: the ACK of a FIN that went alone ends a SACK recovery with a failed assertion

- **State (2026-12-01):** repaired by `67e0ec8fed`, on master on 2026-12-01 through the pull request #1546 (change R22
  of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md)), with the protocol test
  `Rfc6675FinAckedInRecovery.test`; found by the preparation of change R20 and added by the maintainer at its gate A.
  It moves no stored result.
- **Place:** `Rfc6675Recovery::stepA()`
  ([Rfc6675Recovery.cc](../../src/inet/transportlayer/tcp/flavours/Rfc6675Recovery.cc) line 69). Older than R20.
- **Fault:** when an ACK ends the SACK recovery, `stepA()` calls `discardUpTo(snd_una)`. `sendFin()` sends a FIN that
  goes alone and does not put it into the rexmit queue. So when the ACK of that FIN ends the recovery, `snd_una` is
  one past the end of the queue, and the debug assertion `seqLE(seqNum, end)` of `TcpSackRexmitQueue::discardUpTo()`
  fails. A release build has no assertion, and the queue gets `begin > end`. In 24 variants of the scenario, 12 stop on
  master (`runs/rexmit-assert/report.md` of the folder of the repairs). `processAckInEstabEtc()` already discards the
  acknowledged data, so the discard of `stepA()` does nothing in each other case.
- **Baselines:** none is expected: no stored run reaches the case.
- **Repair:** delete the discard of `stepA()`.
- **Check:** `Rfc6675FinAckedInRecovery.test` fails in a debug build before the repair and passes after it.

#### BD-63: the reordering timer of RACK presumes lost the retransmission that the same ACK sent

- **State (2026-12-01):** left out; found by the preparation of change R21 of
  [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) and added by the maintainer at its gate
  A. It waits for a revision of that plan.
- **Place:** the reordering timer of RACK in
  [Rfc6675Recovery.cc](../../src/inet/transportlayer/tcp/flavours/Rfc6675Recovery.cc), `rackDetectAndMarkLost()` with
  `fromReoTimer = true`.
- **Fault:** an ACK marks a segment lost and arms the reordering timer with no delay; when step (4) retransmits the
  segment in the same ACK, the timer then finds `RACK.rtt = 0`, presumes the retransmission lost and sends it a second
  time at the same instant. With the repair of R21 it occurs in the case of the old `shutdownrestart` `TCP` run 0 (the
  ini file of before R18, at 6.094179 s, `runs/r21/` of the folder of the repairs).
- **Baselines:** none: no stored run reaches the case.
- **Repair:** to be designed: where RACK may stamp a retransmission, and when the timer may fire after the ACK that
  armed it.
- **Check:** a protocol test with a segment of 1 byte at SND.UNA and a SACKed segment above it that the recovery
  retransmits as one region: the retransmission leaves once.

#### BD-64: `TcpCubic` grows cwnd in congestion avoidance for a flow that the application limits

- **State (2026-12-01):** in scope as change R23; found by the review of the direction of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) §6.4 on 2026-12-01.
- **State (2026-12-02):** repaired by `40bb5d810d`, on master on 2026-12-02 through the pull request #1558 (change R23):
  `TcpCubic` grows cwnd in congestion avoidance only while the sender uses it, and the time t of its curve skips each
  idle period and each hold (RFC 9438 section 4.2).
- **Place:** `TcpCubic::congestionAvoidance()` ([TcpCubic.cc](../../src/inet/transportlayer/tcp/flavours/TcpCubic.cc)
  line 175). `TcpCubic::slowStart()` has the gate of `f7ff78102b` (line 167); congestion avoidance has none.
- **Fault:** RFC 9438 section 5.8: "CUBIC does not increase the congestion window if a flow is application limited".
  Linux gates both phases (`tcp_is_cwnd_limited()`, `bictcp_cong_avoid()`; from memory).
- **Baselines:** the runs of `TcpCubic` and of `LinuxTcp` with such a flow.
- **Repair:** the gate of slow start in congestion avoidance.
- **Check:** a sender that the application limits, in congestion avoidance, keeps cwnd.

#### BD-65: the congestion avoidance of the Reno family grows a window that the sender does not use

- **State (2026-12-01):** in scope as change R24; found by the review of the direction of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) §6.4 on 2026-12-01.
- **State (2026-12-02):** repaired by `3fb3df775e`, on master on 2026-12-02 through the pull request #1562 (change R24):
  a new parameter `cwndLimitedCongestionAvoidance`, true by default, gives the congestion avoidance of `TcpReno`,
  `TcpNewReno` and `DcTcp` the check of Linux; `LegacyTcp` sets it false.
- **Place:** `Rfc5681CongestionControl::congestionAvoidance()`
  ([Rfc5681CongestionControl.cc](../../src/inet/transportlayer/tcp/flavours/Rfc5681CongestionControl.cc)).
- **Fault:** the decision of R15 keeps the limit of an unused window in slow start, but congestion avoidance still
  grows cwnd for a sender that the application or the receive window limits, so after a loss the window can grow
  without a bound that the path carried. RFC 5681 has no limit; RFC 7661 (experimental) covers both phases.
- **Baselines:** the runs of `Tcp` with such a sender in congestion avoidance.
- **Repair:** the gate in congestion avoidance, with the default and the parameter that the decision of R15 gives.
- **Check:** a sender that the receive window limits, in congestion avoidance, for each value.

#### BD-66: `cwndLimitedSlowStart` does not reach `TcpTahoe`, `TcpWestwood` and `TcpVegas`

- **State (2026-12-01):** in scope as change R25; found by the review of the direction of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) §6.4 on 2026-12-01.
- **State (2026-12-02):** repaired by `582513d358`, on master on 2026-12-02 through the pull request #1562 (change R25):
  `TcpTahoe`, `TcpWestwood` and `TcpVegas` take the check of `cwndLimitedSlowStart` and of
  `cwndLimitedCongestionAvoidance`, each in its phase.
- **Place:** the slow start of `TcpTahoe`, `TcpWestwood` and `TcpVegas`.
- **Fault:** their slow start grows cwnd with no gate with either value of the parameter, and `Tcp.ned` names only
  `TcpReno`, `TcpNewReno` and `DcTcp` for it.
- **Baselines:** the runs of these algorithms with a sender that does not use its window.
- **Repair:** the same gate, or a sentence in the parameter text that excludes them.
- **Check:** the slow start of each with a sender that the application limits.

#### BD-67: `LegacyTcp` does not hold the defaults of INET 4.7 that its header names

- **State (2026-12-02):** repaired by `23e2f2b622`, on master on 2026-12-02 through the pull request #1551 (change R26):
  the maintainer chose the old values of the changed defaults as the role of `LegacyTcp`, and its header says it.
- **Place:** [LegacyTcp.ned](../../src/inet/transportlayer/tcp/LegacyTcp.ned).
- **Fault:** its header says that it holds "the defaults that ~Tcp had before it took the defaults of the RFCs", and
  that each change of a default of `~Tcp` adds the old value. It inherits the SYN-ACK of R14 and the slow-start limit
  of R15, and INET 4.7 had neither.
- **Baselines:** the module tests, which select it, and `visualizer/canvas/instrumentfigures`.
- **Repair:** the maintainer chooses its role; the header says it.
- **Check:** the header and the values agree.

#### BD-68: R5 and R9 cite RFC 6582 section 6 for the guard of section 4

- **State (2026-12-02):** repaired by `40c9ac6c79`, on master on 2026-12-02 through the pull request #1551 (change R27):
  15 citations in 11 files cite section 4.
- **Place:** `TcpTahoe.cc:117`, `TcpWestwood.cc:229`, `Rfc5681Recovery.h:25,40`, `Rfc5681Recovery.cc:23,31,98`, the
  three `Rfc6582*.test` files, `tests/protocol/tcp/reno-no-fast-retransmit-after-timeout.md`,
  `tests/protocol/tcp/one-fast-retransmit-per-window.md` and the two release notes.
- **Fault:** RFC 6582 section 6 is "Implementation Issues for the Data Sender". The guard after a timeout is in section
  4, "Handling Duplicate Acknowledgments after a Timeout", and in step 4 of section 3.2. "Section 6" is probably the
  numbering of RFC 3782.
- **Baselines:** none.
- **Repair:** cite section 4 and step 4 of section 3.2.
- **Check:** no citation of RFC 6582 section 6 for the guard remains.

#### BD-69: the first `ssthresh` sample is the "infinite" 4294967295

- **State (2026-12-01):** in scope as change R28; found by the review of the direction of [baseline-catch-up-defect-repairs.md](../done/baseline-catch-up-defect-repairs.md) §6.4 on 2026-12-01.
- **State (2026-12-02):** the design of R28 is approved: each sample of ssthresh is a `double`, and 4294967295 is
  recorded as `inf`, through one function `TcpConnection::emitSsthresh()`.
- **State (2026-12-02):** repaired by `603f390519`, on master on 2026-12-02 through the pull request #1558 (change R28),
  with the statistics `a70dcd94`: the maximum of the vector is `inf`; its sum and mean are `nan`, a fault of OMNeT++
  (`NeumaierSum`) that a later change repairs.
- **Place:** the record of the initial values of R16 (`TcpAlgorithmBase.cc`, `TcpClassicAlgorithmBase.cc`).
- **Fault:** a connection records the initial ssthresh, 4294967295, at the establishment. In 2534 of 2663 connections
  of the stored runs it is the only `ssthresh` sample, so the max, mean, sum and stddev of `ssthresh` mean nothing;
  in `ARPTest`, the mean of `client.tcp.conn-2` goes from 11765 to 477229046.
- **Baselines:** the 85 statistical tests of R16.
- **Repair:** to choose: record no `ssthresh` sample while it is the initial value, or keep it.
- **Check:** the statistics of `ssthresh` of a connection with no loss.

#### BD-70: two changes of ssthresh have no sample

- **State (2026-12-02):** in scope as a part of change R28; found by the preparation of R28 on 2026-12-02.
- **State (2026-12-02):** repaired by `603f390519`, on master on 2026-12-02 through the pull request #1558 (change R28):
  the exit of HyStart and the floor of `TcpWestwood` after a timeout record their sample. No stored value moves.
- **Place:** the exit of HyStart, `TcpCubic.cc:367`; the floor after a timeout, `TcpWestwood::processRexmitTimer()`
  (`TcpWestwood.cc:113-115`).
- **Fault:** the exit of HyStart sets ssthresh to cwnd and records no sample. `TcpWestwood` records the threshold of
  `recalculateSlowStartThreshold()` and then raises it to 2*SMSS with no sample, so the record shows a value that the
  connection never used.
- **Baselines:** no stored run enables HyStart (`hystartEnabled` is off by default); the runs of `TcpWestwood` with a
  timeout where the computed threshold is below 2*SMSS.
- **Repair:** each change of ssthresh records its sample, with the value that the connection uses.
- **Check:** a test for each place.

#### BD-71: an ACK that marks a loss sends new data before the recovery starts

- **State (2026-12-03):** in scope as change F6 of
  [baseline-catch-up-defect-repairs-follow-up.md](../done/baseline-catch-up-defect-repairs-follow-up.md); found by the analysis
  of F2 on 2026-12-02.
- **State (2026-12-06):** repaired by `4be5dba767` on the branch `topic/baseline-catch-up-defect-repairs` (change F6,
  the last commit of the set with BD-78, BD-80 and BD-75): an ACK at which RACK marks a loss starts the recovery before
  it sends new data. The re-record is approved.
- **State (2026-12-06):** repaired by `0906ba118a`, on master on 2026-12-06 through the pull request #1596 (change F6).
- **Place:** `Rfc6675Recovery::rackDetectAndMarkLost()` arms the reordering timer of RACK with zero delay
  (`Rfc6675Recovery.cc:729-743`); the timer enters the recovery (`TcpConnectionBase.cc:651-667`,
  `Rfc6675Recovery.cc:973-984`); the ACK sends new data by `sendData()` first (`TcpClassicAlgorithmBase.cc:154`).
- **Fault:** with RACK, the default, an ACK of new data that marks a segment lost first sends new data by the count of
  the bytes in flight, and the recovery starts only at the zero-delay timer after it. Linux enters the recovery inside
  the same ACK (`tcp_ack()` → `tcp_fastretrans_alert()` → `tcp_xmit_recovery()`), before it sends; RFC 6675 section 5
  and RFC 5681 section 4.3 start the recovery at that ACK too.
- **Baselines:** 23 of the 25 stored runs that F2 moves first differ at such an ACK; the repair moves them with either
  count.
- **State (2026-12-03):** gate A of F6 approved the repair for RACK only ("yes I approve"); an ACK of new data with the
  loss detection of DupThresh belongs to BD-74.
- **State (2026-12-04):** F6 is kept back at gate B ("yes"): with F6, the server `conn-19` of `bulktransfer`
  `inet__inet` stalls from 9.65 s to its timeout at 10.65 s, and four stored runs get more timeouts. The order of F6 is
  correct; the stall comes from BD-75 and BD-78, which the new data of the wrong order hid. F6 lands later, together with
  their repair (and BD-79 if the maintainer decides so), so that no run gets worse.
- **State (2026-12-05):** gate A of F6 with BD-78, BD-80 and BD-75 approved ("I approve with all recommended
  answers"). The recovery starts only if a lost segment stays after the cumulative ACK, as Linux
  `tcp_time_to_recover()` checks `lost_out`: the first preview started a recovery for segments that the same ACK
  acknowledges. F6 is the last commit of the set, after BD-78, BD-80 and BD-75, if the measurement in the image of
  the CI confirms that no commit is worse than the one before it.
- **Repair:** an ACK that marks a loss enters the recovery before it sends new data.
- **Check:** an ACK of new data that marks a loss sends no new data before the retransmission of the lost segment.

#### BD-72: the SACK option is refused in CLOSE_WAIT, CLOSING and LAST_ACK

- **State (2026-12-03):** in scope as change F5 of the follow-up plan; found by the analysis of F2 on 2026-12-03.
- **State (2026-12-03):** gate A of F5 approved ("I approve all").
- **State (2026-12-04):** repaired by `b729f87240` on the branch `topic/baseline-catch-up-defect-repairs` (change
  F5): the SACK option is processed in the seven states in which the ACK is processed.
- **State (2026-12-04):** repaired by `8d13c60882`, on master on 2026-12-04 through the pull request #1577 (change F5).
- **Place:** `Rfc6675Recovery::processSACKOption()` (`Rfc6675Recovery.cc:427-432`); in INET 4.5 already
  (`TcpConnectionSackUtil.cc:44-47` at v4.5.0).
- **Fault:** the SACK option is processed only in SYN_RCVD, ESTABLISHED, FIN_WAIT_1 and FIN_WAIT_2. A connection that
  still sends data in CLOSE_WAIT, CLOSING or LAST_ACK gets no SACK information, so RACK marks no loss, the recovery never
  starts, and each loss waits for a retransmission timeout. RFC 9293 section 3.10.7.4 processes the ACK in CLOSE-WAIT
  "as for the ESTABLISHED state", and Linux tags SACK in every synchronized state.
- **Baselines:** `examples/ethernet/arptest2` (5 timeouts of the server in CLOSE_WAIT in its stored baseline); with the
  count of Linux, no other stored TCP run moves.
- **Repair:** process the SACK option in every state in which data can be in flight.
- **Check:** a sender in CLOSE_WAIT that loses a segment repairs it in a SACK recovery, with no timeout.

#### BD-73: the tail loss probe of a FIN that went with data resends only the FIN

- **State (2026-12-03):** in scope as change F7 of the follow-up plan; found by the analysis of F2 on 2026-12-03.
- **State (2026-12-03):** gate A of F7 approved ("I approve all"), with a hook that keeps Karn's rule for this probe
  only; the general rule is BD-76.
- **State (2026-12-04):** repaired by `57c4ab5ed9` on the branch `topic/baseline-catch-up-defect-repairs` (change
  F7, on F5 without F6): the probe of a FIN with data sends the last segment again with its data and the FIN.
- **State (2026-12-04):** repaired by `0c838651b8`, on master on 2026-12-04 through the pull request #1577 (change F7).
- **Place:** `TcpConnection::sendTlpProbe()` (`TcpConnectionUtil.cc:2467-2480`).
- **Fault:** when the last segment carried data and the FIN, the probe resends a bare FIN, so the missing data stays
  missing and the sender waits for its timeout. Linux merges the FIN into the last segment (`tcp_send_fin()`) and its
  probe resends that segment with its data.
- **Baselines:** `examples/ethernet/arptest` (the client waits for its timeout at 2.40 s).
- **Repair:** the probe of such a FIN resends the last segment with its data and the FIN.
- **Check:** a lost last segment with data and FIN is repaired by the probe, with no timeout.

#### BD-74: with SACK, an ACK that moves SND.UNA and carries new SACK information is no duplicate ACK

- **State (2026-12-03):** open; the maintainer decides it later (gate A of F2 of the follow-up plan).
- **State (2026-12-06):** in scope as a part of F8 of the follow-up plan (the maintainer: "yes"): the analysis of F8
  ranks it by the timeouts that it causes in the stored runs, and the repair follows its gate A.
- **State (2026-12-07):** gate A of F8 approved ("yes I approve", with the recommended answers): the repair, steps (1)
  to (3) of RFC 6675 for an ACK that moves SND.UNA with new SACK information, because step (1) is a MUST in the mode
  DupThresh; after the set of BD-83, BD-77, BD-79 and BD-76.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): a defect only in the mode DupThresh (RFC 6675 section 5 MUST);
  with RACK, RFC 8985 section 9.2 excludes RFC 6675 and INET follows RFC 5681. The repair counts the duplicate ACK and
  runs steps (1) to (3) in DupThresh only, not in a recovery after a timeout, with the reading (b) of FlightSize (RFC
  5681 section 3.2: only the data beyond cwnd is Limited Transmit) at each step (3); no parameter; the fourth change.
- **State (2026-12-08):** the maintainer approved the previews (2026-12-08, "I approve"): the reading (b) applies at
  each step (3) in both modes, because RFC 5681 section 3.2 defines FlightSize for the fast retransmit in either mode;
  the commit is split into a move-only refactor, the reading (b), and the duplicate ACK of DupThresh.
- **State (2026-12-08):** repaired by `0c03260fc2` and `72d5d45d3d`, after the refactor `c55b25aef4`, on master on
  2026-12-08 through the pull request #1616 (F8, the second set).
- **Place:** `Rfc6675Recovery::isDuplicateAck()` (`Rfc6675Recovery.cc:37-40`).
- **Fault:** RFC 6675 section 2 counts an ACK that carries new SACK information as a duplicate ACK "even if it carries new
  data, changes the advertised window, or moves the cumulative acknowledgment point"; INET counts it only when it does
  not move SND.UNA, so steps (1) to (3) of section 5 do not run for it.
- **Baselines:** to measure.
- **Repair:** to decide.
- **Check:** to decide.

#### BD-75: RACK takes no reference from a segment that only the cumulative ACK acknowledges

- **State (2026-12-03):** open; found by the preview of F6 of the follow-up plan, and added by the maintainer at gate A
  of F6 ("yes I approve"); analyzed separately, after F2.
- **State (2026-12-06):** repaired by `457c99ba71` on the branch `topic/baseline-catch-up-defect-repairs` (change F6,
  the third commit of the set): RACK takes its reference from the cumulatively acknowledged segments too, and in a
  recovery it detects after the cumulative ACK. The re-record is approved; the commit gives a reverse reduction of 20
  lines.
- **State (2026-12-06):** repaired by `57558d75c5`, on master on 2026-12-06 through the pull request #1596 (change F6,
  the commit of BD-75).
- **Place:** `Rfc6675Recovery::rackDetectAndMarkLost()` advances the reference of RACK only from SACKed regions
  (`Rfc6675Recovery.cc:617-648`), and `processSACKOption()` calls it only for an ACK with new SACK information
  (`Rfc6675Recovery.cc:567-570`).
- **Fault:** RFC 8985 section 6.2 step 2 updates the reference "for each Segment newly acknowledged, cumulatively or
  selectively", and Linux `tcp_clean_rtx_queue()` calls `tcp_rack_advance()` for the segments that the cumulative ACK
  acknowledges. In INET, a partial ACK without SACK blocks in a recovery advances no reference and runs no detection,
  so a lost tail behind it waits for the retransmission timeout.
- **Baselines:** `examples/inet/bulktransfer` `inet__inet`, server `conn-19` at 9.55 s with F6 (a partial ACK at
  9.65 s, then the timeout at 10.65 s). A scratch repair (step 2 for the cumulative ACK, and the detection on each ACK
  in a recovery) removes 2 of the 3 timeouts that F6 adds there, but adds timeouts in `inet_inet_2a`, `inet_inet_2b`
  and `arptest` (the preview report of F6, `runs/f6/scratch-seven-runs.txt`).
- **State (2026-12-04):** joins F6, which is kept back until this entry and BD-78 are repaired with it ("yes").
- **State (2026-12-05):** gate A approved ("I approve with all recommended answers"), as a commit of its own in the
  set of F6. The scratch repair made runs worse because it deviated from Linux elsewhere: NextSeg did not send a marked
  tail above every SACK block, a retransmission had no rule for an ambiguous ACK, and the reordering check and the
  detection did not run for a cumulative ACK outside a recovery.
- **Repair:** RFC 8985 section 6.2 steps 2, 3 and 5 for the cumulatively acknowledged segments, as Linux
  `tcp_clean_rtx_queue()`, `tcp_rack_advance()` and `tcp_rack_mark_lost()`: a retransmission is no reference when the
  TSecr of the ACK is older than its last send or when its RTT is below the minimum RTT; the detection runs after
  SND.UNA moves and before PRR; NextSeg walks up to snd_max, as `tcp_xmit_retransmit_queue()`. RACK.rtt takes the order
  of Linux (the last segment processed: the SACKed ones first, then the cumulative ones in the order of the sequence),
  not that of RFC 8985 (the segment sent last); a comment names the difference.
- **Check:** a lost tail behind a partial ACK without SACK blocks is repaired by RACK, with no timeout.

#### BD-76: the RTT measurement ends only at the retransmission timeout, so Karn's rule breaks at other retransmissions

- **State (2026-12-03):** open; found by the preview of F7 of the follow-up plan, and added by the maintainer at gate A
  of F5 and F7 ("I approve all"); decided later.
- **State (2026-12-06):** in scope as a part of F8 of the follow-up plan (the maintainer: "yes"): the analysis of F8
  ranks it by the timeouts that it causes in the stored runs, and the repair follows its gate A.
- **State (2026-12-07):** gate A of F8 approved ("yes I approve", with the recommended answers): a small commit with no
  parameter; it moves no stored result, so it gets a protocol test and no re-record.
- **State (2026-12-07):** repaired by `6c7bd465d7`, on master on 2026-12-07 through the pull request #1606 (F8, the set
  of six).
- **Place:** `TcpAlgorithmBase::rexmitTimerExpired()` ends the measurement (`TcpAlgorithmBase.cc:450`); no other
  retransmission does, and `TcpAlgorithmBase::segmentRetransmitted()` does not (`TcpAlgorithmBase.cc:1204-1208`).
- **Fault:** RFC 6298 section 3: "RTT samples MUST NOT be made using segments that were retransmitted". Without the
  timestamp option, a fast retransmit or the tail loss probe of a tail without a FIN sends a timed segment again, and its
  ACK gives a sample from the first copy. A scratch run of the probe gave a sample of 800 ms
  (`runs/f5-f7/data/scratch-karn-no-fin-probe.log`); the fast retransmit follows from the code and has no run yet. F7 ends
  the measurement for the probe of a FIN with data only, by the hook `TcpAlgorithm::cancelRttMeasurement()`.
- **Baselines:** to measure; a general repair moves the runs without SACK and without timestamps that retransmit, such
  as `examples/inet/ber`, `tcpwindowscale`, `redmarker`, `dctcp` and `extserver`.
- **Repair:** to decide: end the measurement at each retransmission of a timed byte, as Linux takes no RTT sample from a
  retransmitted segment (`FLAG_RETRANS_DATA_ACKED`).
- **Check:** a fast retransmit and a probe without timestamps give no RTT sample.

#### BD-77: the tail loss probe takes snd_mss, not snd_effmss

- **State (2026-12-03):** open; found by the preview of F7 of the follow-up plan, and added by the maintainer at gate A
  of F5 and F7 ("I approve all"); decided later.
- **State (2026-12-06):** in scope as a part of F8 of the follow-up plan (the maintainer: "yes"): the analysis of F8
  ranks it by the timeouts that it causes in the stored runs, and the repair follows its gate A.
- **State (2026-12-07):** gate A of F8 approved ("yes I approve", with the recommended answers): a small commit with no
  parameter.
- **State (2026-12-07):** repaired by `b4af8858ad`, on master on 2026-12-07 through the pull request #1606 (F8, the set
  of six).
- **Place:** `TcpConnection::sendTlpProbe()`, the last segment (`TcpConnectionUtil.cc:2486-2507` after F7).
- **Fault:** the probe sends the last `snd_mss` bytes, but with the timestamp option a segment holds only `snd_effmss`
  bytes, so with a full-size tail and an earlier unacknowledged segment `sendSegment()` cuts it at the original boundary
  and the probe sends only the last bytes of the segment before: a scratch run sent a probe of 12 bytes
  (`runs/f5-f7/data/scratch-probe-full-sized-tail-no-fin.log`).
- **Baselines:** to measure.
- **Repair:** to decide: the probe takes the last segment that the connection sent, as Linux retransmits the last skb.
- **Check:** the probe of a full-size tail with the timestamp option sends that whole segment.

#### BD-78: PRR counts in bytes, so a budget below one segment sends nothing

- **State (2026-12-04):** open; found at gate B of F5, F6 and F7 of the follow-up plan, and added by the maintainer when
  F6 was kept back ("yes"); joins F6.
- **State (2026-12-06):** repaired by `f8e9fde360` on the branch `topic/baseline-catch-up-defect-repairs` (change F6,
  the first commit of the set): PRR counts its proportional quota in whole segments. The re-record is approved.
- **State (2026-12-06):** repaired by `2570881ddf`, on master on 2026-12-06 through the pull request #1596 (change F6,
  the commit of BD-78).
- **Place:** `Rfc6675Recovery::prrCwndReduction()` (`Rfc6675Recovery.cc:762-797`): "All quantities are in bytes (Linux
  counts packets)".
- **Fault:** in the proportional phase, `sndcnt` is rounded up to a byte, so it can be a part of a segment, and the
  connection sends no segment for that ACK. Linux `tcp_cwnd_reduction()` does the same division in packets, so a part of
  a packet rounds up to one whole packet. In `bulktransfer` `inet__inet` with F6 (server `conn-19`, partial ACK at
  9.6516894 s: pipe 7240, ssthresh 5792, prrDelivered 5792, prrOut 1448, priorCwnd 13354), INET gives 1065 bytes and
  sends nothing; Linux, with 5, 4, 4, 1 and 9 packets, gives 1 packet, whose new data would bring back the SACK that lets
  RACK find the lost tail (`runs/f6/bulktransfer-inet__inet-server-conn19-stall.txt` of the follow-up evidence).
- **Baselines:** to measure; every run with SACK recovery and PRR can move.
- **State (2026-12-05):** gate A approved ("I approve with all recommended answers"), as a commit of its own in the
  set of F6, with no parameter: RFC 6937 section 8 allows an implementation that counts segments, and `Tcp.ned` says
  so. With F6 and this repair, the 105 stored TCP runs have the timeouts of the base (408, debug).
- **Repair:** the proportional quota `CEIL(ssthresh * prrDelivered / priorCwnd)` is rounded up to whole segments of
  `snd_effmss` before `prrOut` is subtracted, as Linux does the division in packets; the slow-start reduction bound
  stays as it is.
- **Check:** a partial ACK whose budget is a part of a segment sends one segment.

#### BD-79: the restart after an idle period cuts cwnd while data is outstanding

- **State (2026-12-04):** open; found at gate B of F5, F6 and F7 of the follow-up plan; the maintainer decides later
  whether it joins F6.
- **State (2026-12-06):** in scope as a part of F8 of the follow-up plan (the maintainer: "yes"): the analysis of F8
  ranks it by the timeouts that it causes in the stored runs, and the repair follows its gate A.
- **State (2026-12-07):** gate A of F8 approved ("yes I approve", with the recommended answers): a small commit with no
  parameter.
- **State (2026-12-07):** repaired by `fb1d4fb68c`, on master on 2026-12-07 through the pull request #1606 (F8, the set
  of six).
- **Place:** `TcpAlgorithmBase::sendData()` (`TcpAlgorithmBase.cc:712-721`); `time_last_data_sent` is set for new data
  (`TcpAlgorithmBase.cc:1194`) and at the retransmission timeout (`:482`), not at a fast retransmit
  (`segmentRetransmitted()`, `:1204-1208`).
- **Fault:** the restart window of RFC 5681 section 4.1 applies when the connection "has not sent data in an interval
  exceeding the retransmission timeout". INET applies it also while a recovery has data outstanding and only waits for
  its timeout, and it does not count a fast retransmit as sent data. Linux restarts only with no packet out
  (`tcp_slow_start_after_idle_check()`: `tp->packets_out` returns). In `bulktransfer` `inet__inet` with F6, cwnd falls
  from 8305 to 4380 at 10.4878 s, during the stall.
- **Baselines:** to measure.
- **State (2026-12-05):** open; it does not join F6 (gate A of F6, "I approve with all recommended answers"). On top
  of F6, BD-78 and BD-75, a scratch repair moves one of the 105 stored TCP runs (`lan80211` `TwoHosts`, 8 timeouts
  before and after) and changes no count of timeouts. Decided later.
- **Repair:** to decide: restart only when no data is outstanding, as Linux.
- **Check:** a recovery that waits for its timeout keeps cwnd until the timeout.

#### BD-80: the bound of the reordering window of RACK is SRTT / 8, not SRTT

- **State (2026-12-05):** in scope as a part of change F6 of the follow-up plan, as a commit of its own; found by the
  preview of F6 with BD-78 and BD-75 on 2026-12-04; gate A approved it ("I approve with all recommended answers").
- **State (2026-12-06):** repaired by `3e400032a1` on the branch `topic/baseline-catch-up-defect-repairs` (change F6,
  the second commit of the set): the reordering window of RACK is bounded by SRTT. The re-record is approved.
- **State (2026-12-06):** repaired by `c065a10cc4`, on master on 2026-12-06 through the pull request #1596 (change F6,
  the commit of BD-80).
- **Place:** `Rfc6675Recovery::rackDetectAndMarkLost()` (`Rfc6675Recovery.cc:680-681`).
- **Fault:** RFC 8985 section 6.2 step 4 returns `min(RACK.reo_wnd_mult * RACK.min_RTT / 4, SRTT)`. Linux
  `tcp_rack_reo_wnd()` writes the bound as `tp->srtt_us >> 3`, and `srtt_us` holds 8 * SRTT, so its bound is SRTT.
  INET divides its SRTT, which has no such scale, by 8. The window is then too small, and RACK marks a segment lost
  that only arrives late.
- **Baselines:** to measure in the image of the CI, in the chain of F6. The repair of BD-75 without step 3 and without
  this bound fails two more Linux packetdrill scripts (`fast_recovery`, `prr-ss-ack-below-snd_una-cubic`).
- **Repair:** the bound is SRTT.
- **Check:** a segment that arrives late, inside a window above SRTT / 8 and below SRTT, is not sent again.

#### BD-81: the minimum RTT has the 1-ms step of the timestamp clock, so RACK refuses the ACK of a fast retransmission

- **State (2026-12-05):** open; found by the preview of F6 with BD-78 and BD-75 on 2026-12-04; added by the maintainer
  at gate A of F6 ("I approve with all recommended answers"), which accepts its effect on `arptest` in the set of F6;
  decided later.
- **State (2026-12-06):** in scope as a part of F8 of the follow-up plan (the maintainer: "yes"): the analysis of F8
  ranks it by the timeouts that it causes in the stored runs, and the repair follows its gate A.
- **State (2026-12-07):** gate A of F8 approved ("yes I approve", with the recommended answers): the form of Linux, one
  RACK.min_RTT from the send times, a global minimum, which also sets the reordering window; the windowed filter of
  Linux is BD-88; the second change of F8.
- **State (2026-12-07):** repaired by `0b65540090`, on master on 2026-12-07 through the pull request #1606 (F8, the set
  of six).
- **Place:** `TcpAlgorithmBase::rttMeasurementCompleteUsingTS()` (`TcpAlgorithmBase.cc:680`) and the minimum RTT that
  it feeds (`TcpAlgorithmBase.cc:630-631`); the rule of RACK for a retransmission whose RTT is below the minimum RTT.
- **Fault:** with the timestamp option, INET takes each RTT sample from the timestamp clock, whose step is 1 ms, so
  the minimum RTT is never below 1 ms. RACK takes a retransmission as a reference only when its RTT is not below the
  minimum RTT (Linux `tcp_rack_advance()`). On a path with an RTT below 1 ms, the ACK of a fast retransmission is
  then always ambiguous, and a segment that was sent before the retransmission and is lost is never marked. Linux
  `tcp_ack_update_rtt()` prefers the RTT of the send stamps, in microseconds, so its minimum RTT is the true one.
- **Baselines:** `examples/ethernet/arptest`, the client `conn-6`, with the set of F6: the ACK of the retransmission
  comes after 0.79 ms, the FIN segment that was sent before it stays unmarked, and the timeout at 2.1962 s sends it
  again (0 timeouts before the set, 1 with it).
- **Repair:** to decide: the minimum RTT of RACK from the send times, as Linux.
- **Check:** to decide.

#### BD-82: an ACK that ends a recovery starts no new recovery for a loss that it finds

- **State (2026-12-05):** open; found by the preview of F6 with BD-78 and BD-75 on 2026-12-04; added by the maintainer
  at gate A of F6 ("I approve with all recommended answers"); decided later.
- **State (2026-12-06):** in scope as a part of F8 of the follow-up plan (the maintainer: "yes"): the analysis of F8
  ranks it by the timeouts that it causes in the stored runs, and the repair follows its gate A.
- **State (2026-12-07):** gate A of F8 ("yes I approve"): it stays open until BD-85 lands, because both act at the ACK
  that ends a recovery.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): the form of Linux: after step (A), a new recovery (a new
  ssthresh, a new PRR episode) while marked-lost data stays, or by the duplicate-ACK steps in DupThresh, with no forced
  resend of an already retransmitted SND.UNA (RFC 5681 section 4.3 MUST lower twice); no parameter; the fifth change.
- **State (2026-12-08):** repaired by `07d2386061`, on master on 2026-12-08 through the pull request #1616 (F8, the
  second set).
- **Place:** the end of the recovery in `Rfc6675Recovery` (the ACK that covers the recovery point).
- **Fault:** at the ACK that ends a recovery, Linux first leaves the recovery and then starts a new one for a loss
  that this ACK marks (`tcp_fastretrans_alert()`, step D and then step E). INET ends the recovery and starts no new
  one at that ACK.
- **Baselines:** a scratch repair on the set of F6 gives a mixed result over the 105 stored TCP runs: the three
  `bulktransfer` runs have 1 timeout each, and `arptest2` and `nclients` have one more
  (`e1-recovery-ending-ack.patch` of the scratch of the preview).
- **Repair:** to decide.
- **Check:** to decide.

#### BD-83: PRR never gets the count of the newly lost bytes

- **State (2026-12-05):** open; found by the preview of F6 with BD-78 and BD-75 on 2026-12-04; added by the maintainer
  at gate A of F6 ("I approve with all recommended answers"); decided later.
- **State (2026-12-06):** in scope as a part of F8 of the follow-up plan (the maintainer: "yes"): the analysis of F8
  ranks it by the timeouts that it causes in the stored runs, and the repair follows its gate A.
- **State (2026-12-07):** gate A of F8 approved ("yes I approve", with the recommended answers): a small commit with no
  parameter, which cites RFC 9937 (it obsoletes RFC 6937).
- **State (2026-12-07):** repaired by `7d6135142b`, on master on 2026-12-07 through the pull request #1606 (F8, the set
  of six).
- **Place:** `Rfc6675Recovery::prrCwndReduction()` and its callers.
- **Fault:** the reduction of PRR always gets 0 for the newly lost data of the ACK. Linux `tcp_cwnd_reduction()` gets
  `rs->losses`, the packets that the ACK marked lost, and the choice between the two bounds of the slow-start
  reduction uses it.
- **Baselines:** to measure.
- **Repair:** to decide: pass the newly lost data of the ACK, as Linux.
- **Check:** to decide.

#### BD-84: after a timeout, a go-back retransmission that RACK marks lost again waits for the next timeout

- **State (2026-12-06):** open; found by the preview of F6 in the approved order on 2026-12-05; added by the
  maintainer on 2026-12-06 ("yes": the open entries of TCP join the follow-up plan as F8).
- **State (2026-12-07):** gate A of F8 ("yes I approve"): it stays open, and its sentence about Linux is corrected
  below. The analysis of F8 found no stored run on master `f3fad51f97` with a timeout of this cause, and its two scratch
  repairs move no stored run; a repair comes only with a protocol test.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): in a recovery after a timeout, the segments below snd_nxt that
  are marked lost and not resent since the mark go first (RFC 6675 section 5.1, both modes); with RACK a lost
  retransmission or a mark of the reordering timer starts a fast recovery with a reduction (RFC 5681 section 4.3, RFC
  8985 section 9.3); DupThresh keeps the block of RFC 6675 section 5.1; no parameter; the sixth change.
- **State (2026-12-08):** the maintainer approved the previews (2026-12-08, "I approve"): part 1 (the marked holes first
  in a recovery after a timeout, RFC 6675 section 5.1 SHOULD) stays, although it rarely acts after BD-86 and BD-82.
- **State (2026-12-08):** repaired by `bfa9a66153`, on master on 2026-12-08 through the pull request #1616 (F8, the
  second set).
- **Place:** the go-back after a timeout and the block of RFC 6675 section 5.1 in `Rfc6675Recovery`, which starts no
  recovery before the RecoveryPoint of a timeout.
- **Fault:** after a timeout, the go-back resends the outstanding data. When a retransmission of the go-back is lost
  again, RACK marks it, but no recovery starts before the RecoveryPoint, and the go-back sends from snd_nxt, so the
  marked segment waits for the next timeout. Linux, in its Loss state after a timeout, resends the segments marked lost
  from the head of the queue (`tcp_process_loss()` sets `REXMIT_LOST`, then `tcp_xmit_retransmit_queue()`), and when
  RACK finds a lost retransmission (`FLAG_LOST_RETRANS`) it leaves Loss for Recovery (the analysis of F8, Linux v7.0.14).
  RFC 8985 section 9.2 says that RFC 6675 must not be used with RACK-TLP, because it does not handle lost
  retransmissions.
- **Baselines:** `examples/inet/nclients` `filetransfer`, `cli[0]`, the timeout at 4.3137 s (debug, the preview of F6).
  The analysis of F8 counts it over the stored runs.
- **Repair:** to decide.
- **Check:** to decide.

#### BD-85: no tail loss probe is armed after the ACK that ends a recovery

- **State (2026-12-06):** open; found by the preview of F6 in the approved order on 2026-12-05; added by the
  maintainer on 2026-12-06 ("yes": the open entries of TCP join the follow-up plan as F8).
- **State (2026-12-07):** gate A of F8 approved ("yes I approve", with the recommended answers): the probe is armed at
  the ACK that ends a recovery, by RFC 8985 section 7.2 with its condition of no SACKed segments, with no parameter; the
  first change of F8.
- **State (2026-12-07):** repaired by `eb10bf6569`, on master on 2026-12-07 through the pull request #1606 (F8, the set
  of six).
- **Place:** the arming of the probe timeout of RFC 8985 section 7 at the ACK that ends a recovery; the analysis of F8
  finds the exact place.
- **Fault:** a recovery ends with segments in flight that are all lost, and the ACK that ends it arms no probe
  timeout, so the connection waits for its retransmission timeout. RFC 8985 section 7.2 schedules the probe after an
  ACK while the sender has data in flight and is in no recovery; the analysis of F8 checks what Linux does at this ACK.
- **Baselines:** `examples/inet/nclients` `filetransfer`, `cli[2]`, the timeout at 3.136 s (debug, the preview of F6).
  The analysis of F8 counts it over the stored runs.
- **Repair:** to decide.
- **Check:** to decide.

#### BD-86: the reordering timer of RACK in a recovery sends by a stale pipe

- **State (2026-12-07):** open; found by the analysis of F8 of the follow-up plan on 2026-12-07 (N1 of its report);
  added at gate A of F8 ("yes I approve"); decided later.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): at the reordering timer the pipe is computed again, and step (C)
  sends only when the timer marked a loss (the condition of Linux), with no parameter; the second change.
- **State (2026-12-08):** repaired by `de138239d9`, on master on 2026-12-08 through the pull request #1616 (F8, the
  second set).
- **Place:** `Rfc6675Recovery::reoTimeout()` (`Rfc6675Recovery.cc:1077` on `f3fad51f97`) calls `stepC()` without
  `setPipe()`.
- **Fault:** in a recovery, the reordering timer marks segments lost and sends by step (C) with the pipe of the last
  ACK, which still counts the marked segments. Linux `tcp_rack_reo_timeout()` sends by the current
  `tcp_packets_in_flight()`, and only when the timer changed it.
- **Baselines:** no timeout of the stored runs has it as its first cause. In `examples/inet/nclients` at 0.142 s and
  0.148 s the segments that the timer marks wait for the next ACK. Its scratch repairs give 409 and 411 timeouts in
  place of 407 over the 105 stored TCP runs, by changes of trajectory in `bulktransfer`.
- **Repair:** to decide.
- **Check:** to decide.

#### BD-87: a fast retransmit does not restart the retransmission timer

- **State (2026-12-07):** open; found by the analysis of F8 of the follow-up plan on 2026-12-07 (N2 of its report);
  added at gate A of F8 ("yes I approve"); decided later.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): INET breaks the MUST of RFC 6298 section 5; the retransmission
  timer restarts when the segment at SND.UNA is retransmitted outside a timeout (fast retransmit, step (C), a
  retransmission of RACK or the probe), in all flavours, with no parameter; the first change after the set of six.
- **State (2026-12-08):** repaired by `b27735d894`, on master on 2026-12-08 through the pull request #1616 (F8, the
  second set).
- **Place:** the retransmission timer at a fast retransmit of `TcpReno` (the flavours without SACK and TLP).
- **Fault:** the timer counts from the last ACK of new data, also when the fast retransmit leaves much later, so the
  timeout can fire before the ACK of the fast retransmission can come back. RFC 6298 section 5 starts the timer only
  when it does not run, and restarts it only at an ACK of new data; Linux `tcp_xmit_retransmit_queue()` rearms it when
  it resends the head of the queue.
- **Baselines:** `examples/inet/tcpwindowscale` `WS_enabled`: its 2 timeouts, at 14.340 s and 30.217 s, are spurious
  (RTT 1.13 s, RTO 1.91 s and 1.96 s; the ACK of the fast retransmission comes at 14.693 s and 30.514 s). Its scratch
  repair gives 408 timeouts in place of 407 over the 105 stored TCP runs: `tcpwindowscale` keeps 2, later, and
  `nclients` gets 1 more.
- **Repair:** to decide.
- **Check:** to decide.

#### BD-88: the minimum RTT of RACK is a global minimum, not the windowed filter of Linux

- **State (2026-12-07):** open; added at gate A of F8 ("yes I approve"), with the form of Linux for BD-81; decided
  later.
- **State (2026-12-07):** the second gate A of F8 approved ("yes, I approve", with the recommended answers of the
  correctness review, `runs/f8/correctness-review.md`): a windowed filter of the minimum RTT (RFC 8985 section 6.2 step
  1 SHOULD), with a parameter for the window, because the RFC gives no length: 300 s in Tcp, infinite in LegacyTcp; the
  skip of the samples of delayed ACKs of Linux stays out for now; the seventh change.
- **State (2026-12-08):** repaired by `b2a8f37cf7`, on master on 2026-12-08 through the pull request #1616 (F8, the
  second set).
- **Place:** the minimum RTT that RACK takes (`TcpAlgorithmBase`, the variable `minRtt`).
- **Fault:** after BD-81, RACK.min_RTT is the minimum of all RTT samples of the connection. Linux keeps a windowed
  minimum (`tcp_min_rtt()`, a filter over the time `tcp_min_rtt_wlen`, 300 s by default from memory, not checked in
  the source), so a path whose RTT grows forgets its old minimum.
- **Baselines:** to measure.
- **Repair:** to decide.
- **Check:** to decide.

#### BD-89: the first burst after a PMTUD restore of the MSS still uses the reduced MSS

- **State (2026-12-07):** found by the previews of F8 (2026-12-07); added at the second gate A of F8 ("yes, I approve"),
  with a low priority; the eighth change of F8.
- **State (2026-12-08):** repaired by `790c37a2ec`, on master on 2026-12-08 through the pull request #1616 (F8, the
  second set).
- **Place:** `TcpConnection::sendData()` sizes the segments of a burst (`TcpConnectionUtil.cc:2082` on `f3fad51f97`)
  before `sendSegment()` restores the MSS after the timeout of PMTUD (`TcpConnectionUtil.cc:1682-1704`).
- **Fault:** the restored MSS takes effect one burst late; `tcp_pmtud_restore_1` shows it at 3.001 s. No RFC is broken:
  RFC 1191 section 6.3 lets a host detect increases (MAY), and a segment smaller than Eff.snd.MSS is allowed. Linux
  `tcp_current_mss()` takes the PMTU of the route before each push is sized.
- **Baselines:** to measure.
- **Repair:** check the timeout of the restore before the burst is sized; no parameter.
- **Check:** `tcp_pmtud_restore_1`, whose expectations change again, or a protocol test.

#### BD-90: the sender compares its window with the size of a segment without its SACK option

- **State (2026-12-08):** found by the previews of the second set of F8 (N4 of their report) as "the slow-start
  reduction bound of PRR counts bytes, not segments"; added by the maintainer with the approval of the previews ("I
  approve"); analysed later.
- **State (2026-12-08):** the analysis of F9 (`runs/f9/bd90`) corrects the fault. RFC 9937 counts bytes, and INET
  follows it. On master `a60e52cfd3`, the budget of PRR is a part of a segment at 223 of the 2180 ACKs of `bulktransfer`
  `inet__inet`; counted in packets, as Linux counts, 211 of them send nothing either, and at 12 the delivered segments
  were shorter by their SACK option. Gate A of F9 approved ("I approve"): the third change of F9, for step (C) and for
  the sender SWS avoidance.
- **State (2026-12-08):** repaired by `6b56624584`, on master on 2026-12-08 through the pull request #1618 (F9).
- **Place:** the gate of step (C) in `Rfc6675Recovery::stepC()`, and `swsHold` in `TcpConnection::sendData()`.
- **Fault:** while a host holds out-of-order data, its data segments carry a SACK option (since BD-53) and less data,
  but both places compare with `snd_effmss`, which counts only the timestamp option. In a recovery, the delivery of one
  such segment gives a budget that is 8 to 24 bytes too small, and the ACK sends nothing; outside, a full-sized segment
  is held when the window has room for it, but not for the option. RFC 9293 section 3.7.1 counts the options of the
  segment, and Linux `tcp_current_mss()` takes the SACK blocks off.
- **Baselines:** 11 fingerprint runs and 11 statistics files; the three `bulktransfer` runs lose their timeout (the
  previews).
- **Repair:** the new `TcpConnection::calculateCurrentMss()`, the effective MSS less the SACK option of now, in both
  places; no parameter.
- **Check:** `Rfc9937PrrBudgetWithSackOption.test` and `Rfc9293SwsWithSackOption.test`.

#### BD-91: a receiver that reads explicitly acknowledges each segment at once

- **State (2026-12-08):** in scope as a part of F9 of the follow-up plan (the maintainer: "yes"); found by the
  correction of the commit of BD-53 (the candidate N5).
- **State (2026-12-08):** gate A of F9 approved ("I approve"): the first change of F9. It also moves two runs of
  `examples/inet/tcpapp`, whose first data come with the ACK of the handshake, before the application accepts the
  connection.
- **State (2026-12-08):** repaired by `c5f6c3ac45`, on master on 2026-12-08 through the pull request #1618 (F9).
- **Place:** `TcpConnection::processSegment1stThru8th()` (`TcpConnectionRcvSegment.cc:962` on `a60e52cfd3`), the branch
  that sets `snd_sack` and `ack_now` when RCV.NXT moved.
- **Fault:** the branch asks whether the receive queue holds any data (`getQueueLength() != 0`), also in-order data that
  the application did not read. With `autoRead = false` each in-order segment then gets an ACK at once and loses the two
  NOP options before the timestamp option, and the delayed ACK of RFC 9293 section 3.8.6.3 and RFC 5681 section 4.2 does
  not work. RFC 5681 section 4.2 asks for an immediate ACK only for out-of-order data and for a segment that fills all
  or part of a gap, and the code has that rule in another place. Linux `__tcp_ack_snd_check()` sends an ACK at once for
  data in its out-of-order queue, not for data that the application did not read.
- **Baselines:** to measure. No example, showcase or tutorial sets `autoRead = false`; 27 module tests do.
- **Repair:** ask for data behind a hole, `TcpReceiveQueue::hasOutOfOrderData()`, as `hasSacksToSend()` does since
  BD-53; no parameter.
- **Check:** a protocol test: a host that reads explicitly receives 21 segments with no loss; today it sends 20 ACKs,
  and with `autoRead = true` 11 (`runs/n5` of the evidence folder).

#### BD-92: the retransmission timer does not restart in a recovery while a probe timeout is pending

- **State (2026-12-08):** found by the analysis of BD-90, a gap of the repair of BD-87; gate A of F9 approved ("I
  approve"): the second change of F9.
- **State (2026-12-08):** repaired by `3921931951`, on master on 2026-12-08 through the pull request #1618 (F9).
- **Place:** `TcpAlgorithmBase::rearmRexmitTimerOnRetransmission()`.
- **Fault:** the function returns while the probe timer (TLP) is scheduled, because the probe restarts the
  retransmission timer. But an ACK of new data armed the probe timer before the recovery, nothing cancels it at the
  start of the recovery, and in a recovery it expires without a probe (RFC 8985 section 7.2) and without a restart. So
  with RACK a fast retransmission of SND.UNA usually did not restart the timer, and the timeout could send the segment
  again less than one RTO after it (RFC 6298 section 5, MUST). RFC 8985 section 8: the timers "are mutually exclusive".
  Linux has one timer, and `tcp_xmit_retransmit_queue()` sets it to the retransmission timeout.
- **Baselines:** 8 fingerprint runs and 5 statistics files (the previews).
- **Repair:** in a recovery, cancel the probe timer and restart the retransmission timer; no parameter.
- **Check:** `Rfc6298TimerInRackRecovery.test`; the timeout comes 30 ms too early before the repair.

#### BD-93: new data at the arrival of an out-of-order segment has no SACK block

- **State (2026-12-08):** found by the analysis of BD-90, a gap of the repair of BD-53; gate A of F9 approved ("I
  approve"): the fourth change of F9.
- **State (2026-12-08):** repaired by `d204897a1a`, on master on 2026-12-08 through the pull request #1618 (F9).
- **Place:** `TcpConnection::processSegment1stThru8th()`, the order of the notification of the ACK and of the record of
  the SACK block.
- **Fault:** when an out-of-order segment also acknowledges data, the notification sends new data before the block of
  the segment is recorded. Such a data segment has room for a SACK option and no SACK option (RFC 2018 section 4); the
  ACK that follows has the block. Linux puts the segment into its out-of-order queue (`tcp_data_queue_ofo()`) before it
  sends new data (`tcp_data_snd_check()`).
- **Baselines:** 11 fingerprint runs and 11 statistics files (the previews).
- **Repair:** record the block before the notification; no parameter.
- **Check:** `Rfc2018SackOnDataAtArrival.test`.

## 5. What this plan does not establish

- The facts of each entry come from the catch-up, at the commit that the entry names. They are not checked again on
  `b436a63418`, except the spot check of section 1.
- The "Repair" and "Check" lines are proposals. They are not designs, and no code or test for them exists.
- The order of section 3 is a proposal. The maintainer decides the order and the scope of each change.

## 6. Work of INET that waits for a repair of OMNeT++

- **The re-record after the repair of `NeumaierSum`.** It was change F3 of the follow-up plan, deferred on 2026-12-02;
  the maintainer left it out of that plan at its close on 2026-12-08.
- **Fault, in OMNeT++:** `NeumaierSum` (`src/common/statsum_t.h`) computes `inf - inf` in its compensation term, so the
  sum and the mean of a vector with an `inf` sample are `nan`, where they must be `inf`. It is reported as
  omnetpp/omnetpp#1545 (2026-12-03), which is open on 2026-12-08.
- **Baselines:** the rows `ssthresh:vector:sum` and `ssthresh:vector:mean` of the 2663 connections of change R28, and 18
  other rows `vector:sum nan` of 17 files, such as `incomingDataRate` of `tutorials/wireless` `Wireless11` (counted on
  2026-12-02).
- **Work:** none in INET until the CI of INET runs an OMNeT++ with the repair. Then the statistical tests fail in these
  rows; a measurement in the image of the CI finds every row that moves, the maintainer approves the values, and one
  commit re-records them.
