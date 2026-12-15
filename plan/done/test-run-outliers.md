# Shorter outlier runs in the tests

## 1. The problem

A small part of the test runs takes most of the test time. In the newest full maps of the 8 mapped kinds, 132 configs
and opp test files have runs of at least 30 s that take at least 10 times the median run of their kind. These entries
take 642 of the 1046 min of all runs (61 %), and the first 10 take 302 min. The full run of each group of the merge
queue runs all of them, so they set the runner minutes of a group and the length of its longest jobs: the folder
`showcases/wireless/fragmentation` alone has 190 of the 537 min of the chart map, and it sets the limit of the chart
splits (`ci-turnaround.md`, 3.18).

The aim: shorter runs for these entries, with a smaller simulation time limit, fewer runs or smaller parameters,
while each test still checks the behavior that it checks now.

## 2. Facts (2026-12-03)

**The data.** The last full map of each kind: chart and fingerprint of 4264b27f66; module, packet, protocol, queueing,
statistical and unit of f0aa4f2fec. The time of a run is its elapsed time in coverage mode, in the records job of the
map. Release mode is faster, but the order of the runs is about the same. The speed of the runners changes: the chart
runs of 4264b27f66 took 1.8 times as long as the same runs of 98e4aba6a6 (p10 1.70, p90 2.09). The scripts and the full
list of 132 entries are in `/var/tmp/claude-coverage-build/p5/outliers/` (`outliers.md`, `outliers.csv`), outside git.

| Kind | Runs | Total min | Median s | p99 s | Max s | Outlier runs | Their share |
|---|---|---|---|---|---|---|---|
| fingerprint | 1847 | 256.5 | 2.45 | 111.2 | 282.5 | 120 | 53.5 % |
| chart | 4751 | 536.6 | 1.76 | 120.0 | 367.6 | 235 | 63.8 % |
| statistical | 944 | 166.9 | 2.34 | 124.8 | 391.1 | 76 | 62.3 % |
| protocol | 1256 | 49.9 | 1.33 | 24.5 | 75.6 | 11 | 17.7 % |
| module | 848 | 27.6 | 1.45 | 20.6 | 67.0 | 5 | 13.6 % |
| unit | 160 | 7.3 | 1.09 | 17.7 | 208.6 | 1 | 47.6 % |
| queueing | 79 | 1.5 | 1.11 | 1.6 | 1.6 | 0 | 0 % |
| packet | 1 | 0.0 | 0.48 | 0.5 | 0.5 | 0 | 0 % |

**The families.** `showcases/wireless/fragmentation/parameterstudy.ini` has 10 configs with outlier runs and 184.5
min, `showcases/ethernet/tenbaset1s/omnetpp.ini` 5 configs and 112.7 min (together 28 % of all run time, mostly chart
runs), and `examples/mrp/omnetpp.ini` 6 configs and 70.5 min (mostly fingerprint runs: `LargeNetworkWithTraffic` has
16 run numbers of 3 s, and the slowest takes 283 s).

**The functions.** For each function, the map names the runs that ran it. 119 of the 132 entries (558 min) run no
function that only they run, over the maps of all kinds. 13 entries run such functions, for example
`examples/inet/hierarchical99/networklayer.ini` [WiseRoute] (41) and [Flooding] (35), and
`examples/inet/netperfmeter/omnetpp.ini` [SCTP-with-OLIA] (10). The function data does not show that two runs check
the same behavior; it only shows which code a run reaches.

**The rate of events.** Most simulation runs do 10k to 45k events in a second. Some do 6k or less:
`showcases/wireless/coexistence` (4k), `showcases/measurement/flow` (4k to 6k) and `examples/inet/hierarchical`
Hosts1280 (1.5k). `tests/unit/ConvolutionalCoder_1.test` takes 209 s in one event.

**The limits of each kind.**
- Fingerprint tests: each entry of `tests/fingerprint/store.json` has its own `sim_time_limit`, for example `3s`. The
  project selects the fingerprint with the shortest limit of a run (`"select_fingerprint": "shortest"` in `inet.opp`),
  and the store can insert, update and remove entries.
- Statistical and chart tests: they take the `sim-time-limit` of the ini config
  (`get_statistical_test_sim_time_limit` and `get_chart_test_sim_time_limit` of opp_repl), and the runs of the
  iteration variables of the config. A change of the ini also changes the example or the showcase for its users.
- Smoke tests: opp_repl reads a file of a limit for each config (`"sim_time_limits": "tests/smoke/sim-time-limits.json"`
  in `inet.opp`, decision D2 of the smoke tests). No other kind uses this aspect now.
- Opp tests: the test file holds the limit and the parameters.

**The charts are the figures of the documentation.** The chart baseline is the repository `inet-framework/media`, and
the documentation of a showcase reads the same images through `doc/media` (`inet.opp`). So a change of a chart
config changes a figure of the documentation.

**The rules.** A change of a limit moves results, so the baseline rules apply: TR-BASELINE-DELIBERATE (each moved
baseline needs explicit approval), TR-BASELINE-PARENT, TR-BASELINE-PROVENANCE, TR-BASELINE-PIN (the trailers
`Statistical-Baseline` and `Chart-Baseline`) and TR-BASELINE-REPOSITORY. TR-FP-NOT-ENOUGH: a fingerprint is never the
only test of new behavior.

## 3. Design

### 3.1 The same behavior: the check for each kind

A change of an entry is correct only if it passes the check of its kind. The commit message gives the evidence.

- **Fingerprint test.** The new runs of the config run each function that the old runs ran, or another run of the
  fingerprint map also runs that function. The new limit is after the last scenario event of the config (a scripted
  failure, a lifecycle operation, the end of a traffic phase) and after the reaction to it. With fewer run numbers,
  the run numbers that stay run together each function of the removed run numbers, with the same condition.
- **Fingerprint test, fewer run numbers (the rule of step 2a, chosen by the user on 2026-12-04).** A fingerprint test
  checks the trajectory of the code that its run reaches, so a run that reaches no other code than the runs that stay
  checks the same behavior again. The own functions of a config are the functions that its runs run and no run of
  another fingerprint config runs. A config whose own functions are none, or only the NED functions of its ini
  expressions (`NedFunctions.cc`), adds no behavior: it keeps its cheapest runs that run its own functions, at least
  one run. Another config keeps every function of its runs, every value of each iteration variable and every pair
  of values of two variables. Runs that differ only in `$repetition` count as one scenario. Then each function that
  the fingerprint runs run today must still run: for a lost function, the cheapest removed run that runs it comes
  back. The kept entries do not change, so the map gives their functions exactly.
- **Opp test.** The test keeps each check: the same expected output, the same assertions and the same verdict. A
  protocol test also keeps its claim and its reference to the standard, and an expected FAIL stays an expected FAIL.
  The new run keeps each function that no other opp test runs.
- **Statistical test.** The same check of the functions as for a fingerprint test, in the statistical map. The run
  records the same statistics, and no statistic becomes empty. A change that shows only after the new limit is no
  longer found by this test; the commit names this cost.
- **Chart test.** The figure still shows the effect that the text of the showcase explains, and each number that the
  text names stays true, or the text changes in the same commit. The maintainer of the showcase approves each new
  figure. The charts of a folder share their runs, so a change of a config changes all charts that read it.

### 3.2 The tools (opp_repl)

- A command that writes the outlier list from the maps of a project: the scripts of
  `/var/tmp/claude-coverage-build/p5/outliers/` as one command, with the thresholds as options. Each step measures
  with it.
- A command that compares the functions of the runs of a records folder (a run in coverage mode with
  `--test-map-records`) with the runs of the same config in a map, and names each lost function and the other runs of
  the map that run it. This command gives the evidence of 3.1.

### 3.3 The changes of the limits

- **Fingerprint tests:** the new entry replaces the old entry of the run in the store. A second entry would stay in
  the store with no job that checks it, and the next change of the trajectory would make it wrong.
- **Statistical tests:** a file of a limit for each config, as for the smoke tests: the aspect `sim_time_limits` of
  the statistical kind in `inet.opp`, read by `get_statistical_test_sim_time_limit` (an opp_repl change). The example
  stays as its users know it. A config without an entry keeps the limit of its ini.
- **Chart tests:** the ini of the showcase changes (the limit or the iteration values), because the chart baseline is
  the figure of the documentation. A file of limits only for the tests would give charts that differ from the
  documentation.
- **Opp tests:** the test file changes.

### 3.4 The order

The steps go from a low risk to a high gain. Steps 2 and 3 change no documentation and no example. Step 4 needs an
opp_repl change. Step 5 can repair a model, and a repair makes the simulations faster for the users too. Step 6 has
the largest gain, but it changes figures of the documentation.

### 3.5 Not chosen

- Tests that run only in a weekly run (a label for slow tests): the full run of a group would no longer check them.
- More splits: they do not shorten one run or one folder of charts.
- One shorter limit for all runs of a kind: it also changes the short runs, and it can cut the scenario events of a
  config.
- A second, shorter fingerprint next to the old one: see 3.3.

## 4. Steps

- [x] 1. The tools (3.2) in opp_repl: the outlier list and the comparison of the functions. Check: the list of
  2026-12-03 again from the same maps; the comparison of a run with itself gives no lost function.
  Done on 2026-12-03 as opp_repl cd8a1c0: `opp_list_test_outliers MAP...` (markdown, csv or json, with
  `--min-seconds`, `--factor` and `--top`) and `opp_compare_test_map_runs --map FOLDER --records FOLDER` (exit
  code 1 if no other run of the map runs a lost function). An entry is `<ini file> [<config>]` or an opp test
  file. The comparison takes the build tables of the map for the mangled names of the records, so the C++ code
  of the new runs must be the code of the map commit, and it counts the names that the map does not have.
  Checked: 6 self tests with a small map; the list of the 8 maps of 2026-12-03 gives the same 132 entries, 643
  min (the scripts gave 642 with rounding), the first 10 with 302 min, and 13 entries with unique functions;
  records made from the 16 map runs of `examples/mrp/omnetpp.ini` [LargeNetworkWithTraffic] lose no function,
  and without its one unique function the command names it and exits with 1.
- [x] 2. The fingerprint entries (3.1, 3.3): first `examples/mrp/omnetpp.ini` (6 configs, 70.5 min), then the
  fingerprint runs of the other entries of the ledger. For each config: the scenario events and the new limit, the
  comparison of the functions, the old and the new time, the new fingerprints.
  First fact (2026-12-03, from the fingerprint map of 4264b27f66): run 0 of `examples/mrp/omnetpp.ini`
  [LargeNetworkWithTraffic] runs 3322 of the 3325 functions of its 16 runs, and other fingerprint runs run the
  other 3. The 16 runs take 2548 s, and run 0 takes 135 s.
  - [x] 2a. Fewer run numbers (3.1, the rule of step 2a). Facts (2026-12-04, from the fingerprint map of
    4264b27f66 and the store of master): 62 of the 926 configs of the store have more than one run number, and they
    take 127.9 of the 256.5 min of the map. 57 of them name their runs with numbers (120.6 min, 846 runs); the 5
    others name them with expressions of iteration variables and wait for later. Of the 57, 41 have no own
    function. The traffic of `examples/mrp/omnetpp.ini` [LargeNetworkWithTraffic] (50 hosts, a request and a reply
    of 75 B every 10 ms to the host 12 switches away) adds about 3.5 M events to each run (2548 s for the 16 runs,
    529 s without traffic), and its only own function is `nedf_par` of its address expression. The rule keeps 136
    of the 846 runs (13.4 min): 42 configs keep their cheapest runs, 15 configs that add behavior keep every pair
    (the TCP algorithms of `tcpclientserver`, `shutdownrestart`, two QUIC examples, `mrp` [MediumNetworkRC] and two
    configs of `wireless/combo`), and the check over the whole map brings back 2 runs for 2 MRP functions
    (`LargeNetwork` #15, `SmallNetworkMRA` #1). The store loses 1599 of its 5784 entries, and no entry changes.
    Expected: all fingerprint tests take about 149 instead of 256.5 min in coverage mode (−42 %); the longest
    fingerprint split of a group about 6 to 10 instead of 10 to 17 min; a group uses about 45 runner minutes less.
    Landed through the merge queue on 2026-12-04 as #1580 (18 commits, cc52625cce to 2d1e3079bf). Measured in its
    group (run 47345190908): the 8 coverage splits took 5 to 10 min (10 to 17 before) and the 2 release splits 3 to
    5 min (5 to 8 before); the group took 11 min, because only the fingerprint kind ran. In a full group, the chart
    splits (up to 15 min) and the protocol splits (up to 13 min) now set the length.
- [x] 3. The opp test files of the ledger: `tests/unit/ConvolutionalCoder_1.test` (209 s), the TCP CUBIC HyStart
  parameter tests, the IEEE 802.11 A-MPDU tests and the module tests. Facts (2026-12-04, from the protocol, module
  and unit maps of the group of #1591, 4d21b5cb26, and from runs on a local machine):
  - The 383 tests that include `tests/protocol/tcp/parameter/ini/_base.ini` (350 parameter tests and 33 RFC tests)
    run Cmdenv in the normal mode, the default of opp_test, so Cmdenv writes the log of each event. The slow tests
    send megabytes (`TcpCubicHystartDetectDelay` sends 10 MB at 100 Mbps), and the log takes most of their time.
    In the protocol map, the 424 tests of `tcp/parameter` and `tcp/rfc` take 20.8 of the 49.9 min of the kind.
  - `tests/module/DHCP_2.test` simulates 379 events in 0.3 s. Its `%contains-regex` of the standard output has 21
    gaps `.*` between 22 blocks of repeated lines, and opp_test searches with `re.DOTALL`. The search backtracks
    through the combinations of the repeated lines of the 1 MB output: 27 s on the local machine, 88 s in the map.
    A lazy `.*?` passes at once, but a missing block then takes 277 s instead of 25 s.
  - The other entries of this step have other causes, and they go to step 5 (chosen by the user on 2026-12-04).
  Design: `_base.ini` sets `cmdenv-express-mode = true` and `**.cmdenv-log-level = off`; a test that needs its log
  sets the two keys itself, because the first line that matches a key wins. In `DHCP_2`, each gap and the block
  after it become `(?=(\n.*?\n<block>))\N`: the lookahead takes the first next block, and Python does not backtrack
  into a lookahead. For blocks in a fixed order, the first next block is always a correct choice, so the pattern
  matches the same texts. An atomic group `(?>...)` does the same, but it needs Python 3.11, and OMNeT++ 6.x needs
  only Python 3.10.
  Checked (3.1): the 424 tests give the same verdicts with and without the new lines, in release and in coverage
  mode (423 PASS and the expected FAIL of `Rfc9293ChecksumDefault`), and no `.test` file of them changes. In the
  protocol map, 156 functions run only in these 424 tests; the new runs (records of the coverage mode, checked as one
  group) run 153 of them, and the module tests run the other 3, the text functions of the log
  `TcpSackRexmitQueue::detailedInfo` (8 runs), `DcTcpFamilyStateVariables::str` (10 runs) and
  `TcpVegasStateVariables::str` (`tcp_vegas_ssthresh_1` and `tcp_vegas_steps_1`). The old and the new pattern of
  `DHCP_2` give the same result for its output and for 5 changed copies of it (a block removed at 5 places): the
  old one in 13 to 26 s each, the new one in 0.004 s. The simulation of `DHCP_2` does not change.
  Expected: in coverage mode on the local machine, the 424 TCP tests take 9.1 instead of 13.9 min of CPU time
  (−34 %), each HyStart test 6 to 8 instead of 24 to 34 s, and `DHCP_2` 0.7 instead of 31.5 s. In a group, about
  7.5 runner minutes less for the protocol kind (about 1 min for each of its 6 splits) and 1.4 for the module kind.
  Landed through the merge queue on 2026-12-05 as #1593 (3868ddf9e2 to cb333d25e9); the group took 23 min. Measured
  in its group against the group of #1590, with the same tests in each split: the 6 protocol test phases took 28.4
  instead of 34.8 min together (−18 %), 3.8 to 6.8 instead of 4.1 to 7.4 min; the 3 module test phases took 4.1 to
  6.1 instead of 3.5 to 6.1 min (the module splits of the two groups hold other tests). The longest protocol split
  holds most of the IEEE 802.11 tests of step 5.
- [x] 4. The limits of the statistical tests: the aspect `sim_time_limits` of the statistical kind (opp_repl 693d245 and
  `inet.opp`), and `tests/statistical/sim-time-limits.json` with 31 configs. The limits were approved by the user on
  2026-12-08. The ini files do not change, so each example, tutorial and figure stays.
  - The facts, from all 942 tests in release mode in the CI image on a machine with 32 threads. The simulations need
    1361 s of CPU time and write 47 GB of vector files. The first limit was the Python process of opp_repl, which made
    two data frames for each test. The second one was the disk: the 8 configs of `hierarchical99` wrote 25 GB, because
    330 interfaces record their data rate each 0.1 s for 10000 s after the traffic ended.
  - opp_repl compares the text of the two result files first (763e4da, on `main` and `github_ci`). About 140 tests still
    need the data frames, because their baselines have an older number format.
  - The 31 configs need 82 in place of 505 s of CPU time. Three commits hold them, by what the tests lose: 9 idle
    configs (nothing), 6 OSPFv2 configs (only calls of `validateLSChecksum()`, which is not implemented) and 16 configs
    with repeated traffic (the later repetitions).
  - The check of 3.1, with the statistical map of f5977c59d5: only the 6 OSPFv2 configs lose functions, at most 4 each,
    and other statistical tests run them. Each file of results has the same rows, and no statistic becomes empty.
  - The order of the landing: a pull request tests with the opp_repl commit of its test map, and an older opp_repl runs
    the 31 tests to the limits of the ini files, so they fail. So the limits land only after the first full statistical
    map with opp_repl 693d245.
  - Limits that were too short: `mpls/net37` loses `RsvpTe::processPSB_TIMEOUT` with 100 s, and
    `streamfiltering/statistical` loses the drops of the queue with 0.2 s.
  - Not changed: the 4 configs of `tsn/trafficshaping` (2 s would show a third of their load cycle of 6.3 s), `nclients`
    basicHTTP (4 h would lose the rows of 71 % of its connections), `vectorrecovery` Wraparound (it needs the wrap of
    the sequence number), `mrp` (a scenario until 2.5 s), and `hierarchical` Hosts1280 and Hosts256 (the setup takes the
    time).
- [x] 5. Profiles of the entries of the ledger with step 5, which have a high cost for each event: a profile in
  release mode, and its top functions in this plan. A repair of the model goes on its own branch, and it must keep
  all fingerprints. If the profile shows that the network or the setup is the cost, the entry goes to step 2, 4 or 6.
  The entries from step 3 (2026-12-04):
  - `tests/unit/ConvolutionalCoder_1.test`: 18.7 s in release mode and 86 s in coverage mode on the local machine.
    85 % of the time is in INET: `BitVector::setBit` (29 %, a function of `BitVector.cc` for each bit),
    `ConvolutionalCoder::updateTrellisGraph` (13 %), `BitVector::getBit` (8 %) and the encoder. A faster
    implementation keeps the exact output that the test compares; fewer bits would change it.
  - `tests/module/Polyhedron_5.test`: the convex hull of 1000 points and 1000 random points in it. No function runs
    only in this test (nor in `Polyhedron_4`, with 100 points).
  - The OSPF module tests (`ospf_backbone_and_2_stub`, `ospf_backbone_and_2_areas` and the `HostInterface` tests):
    they run in express mode already, at about 5 k events in a second.
  - `tests/module/Lan80211MobilityIndependence_1.test`: it runs `examples/wireless/lan80211` [TwoHosts] two times to
    its limit with the log, and it reads only the lines of the mobility.
  - The IEEE 802.11 protocol tests (`tests/protocol/wifi`, also `Ac_Ampdu`, `N_Ampdu` and `Ac_MultiTidBa` of the
    ledger) write the log of each event, as the TCP tests did. With express mode and no log for all protocol tests,
    the 104 wifi tests took 114 instead of 162 s in release mode (`Ac_Ampdu` 2.7 instead of 10.5 s, `N_Ampdu` 2.5
    instead of 9.6 s), but 7 tests of `wifi/common` compare log lines and fail without the log.
  The results (2026-12-07 and 2026-12-08). All changes are on master, except the one of OMNeT++:
  - The coverage mode of the jobs compiles with `-O1` in place of `-O0` (#1608). All 3132 compared runs record the same
    INET functions. The optimization showed three pointers into temporary IPv6 addresses, in TCP, BGP and OSPFv3; their
    repair landed before it (#1607).
  - The wifi protocol tests run without the log (#1609): 86 instead of 249 s in coverage mode with `-O1`. 12 tests keep
    a log. `Polyhedron_5` takes 0.25 instead of 15.4 s, because it draws its random weights directly (#1609).
  - `PingApp` searches all addresses with fewer casts, and `BitVector` has inline access to its bits (#1610):
    `hierarchical` with 1280 hosts takes 10.9 instead of 15.5 s, and `ConvolutionalCoder_1` 12.6 instead of 16.8 s, in
    release mode.
  - The models of `showcases/ethernet/tenbaset1s` (a profile on 2026-12-08, for the chart tests of step 6).
    `EthernetCsmaPhy` copied a checked pointer to the MAC at each reception, and `ChannelOwnerRecorder` searched for the
    network node of the sender at each signal. Without both, its 89 runs need 30 % fewer instructions, and all results
    stay the same. The profile has one more hot spot: in the two Utilization configs the queues are full, and the drop
    of the last packet goes through the full queue two times, in `cQueue::get()` and `cQueue::remove()`. A repair of only
    the first one saves 1 %, because the second one then loads the same queue elements. `cQueue` is in OMNeT++.
  - Open: a result listener of OMNeT++ repeats a failed `dynamic_cast` for each object signal. The repair makes 15 INET
    configurations 3 to 29 % faster. It is omnetpp #1549, which waits for a review.
  - The 8 fingerprint coverage jobs of a full group took 40.7 instead of 63.9 min together, and the longest one 7.4
    instead of 9.8 min (group of #1517 against #1607, both with warm caches).
  - The group did not become shorter with this (16.2 and 15.7 min), because the 4 large runners of fw were the limit.
    Each had 4 fixed cores, which were idle in the setup of its jobs. Since 2026-12-08, 8 large runners share all cores
    (`omnetpp/fw-runner` f5d583a). In the next full group (#1613), the last job on fw ended after 10.1 min. fw had at
    least 34 of its 61 GB free.
  - The statistical tests were limited by the Python process of opp_repl, which converted the units of results that
    have no units. Without the conversion (opp_repl 4c698ad, on `main` and `github_ci`), all 942 tests as one job on a
    machine with 32 threads take 176 instead of 411 s. The gain in a group is not measured yet. The next limits are in
    step 4.
- [x] 6. The chart configs: first `fragmentation/parameterstudy.ini` and `tenbaset1s/omnetpp.ini`, then the other
  chart entries of the ledger. For each config: the new limit or iteration values, the new figures, the text of the
  showcase, and the approval of the maintainer; new chart baselines with their pins.
  - [x] 6a. The charts of `fragmentation` in more than one split, with no change of a figure (chosen by the user on
    2026-12-04). Facts: the chart tests of a group run in release mode. In the last full group (the second group of
    #1574), the 6 chart splits took 12.3, 5.7, 4.7, 0.9, 0.3 and 0.3 min of tests, and the longest one held
    `fragmentation` (210 runs, 2245 s on the CI runner, up to 27 s for one run) and `sensornetwork` (603 runs,
    613 s). opp_repl put all chart tests of a folder into one split. `Fragmentation.anf` holds 6 charts: 2 of them
    read the 4 base configs of `omnetpp.ini`, and the 4 others each read one study of `parameterstudy.ini`
    (OnlyPacketSize, PacketSize, Threshold and TxPower). A profile in release mode found no large hot spot: the
    Basic Block Ack loops of the HCF block-ack configs take about 5 % of their time (the repair is on the branch
    `topic/ieee80211-basic-block-ack-window`). Design: opp_repl reads the inputs of an `.anf` file as a folder
    and a file name pattern, and groups the chart tests by `.anf` file (opp_repl 18b989c); `Fragmentation.anf`
    becomes one file for the base configs and one file for each study, with each chart block unchanged. With the
    map of 4264b27f66, the 5 files read 4, 52, 30, 40 and 84 runs, and 6 splits get [110, 105, 81, 81, 81, 81]
    instead of [190, 105, 65, 59, 59, 59] min. Checked locally: the 6 chart blocks of the 5 files are the same text
    as before; in one environment, the charts of the 5 files and of the single file give images that are the same
    byte for byte (the local matplotlib differs from the one of the CI, so both differ from the baseline by the
    same metric); no input names the configs BMac, LMac and XMac of `sensornetwork`, so their 3 runs no longer run.
    Landed through the merge queue on 2026-12-04 as #1589 (0131bf10ca and a55df01166), with opp_repl 18b989c on
    `main` and `github_ci`. Measured in its group (chart run 47364377663, release mode): the 6 test phases took
    7.0, 6.2, 4.3, 2.1, 1.6 and 1.6 min (12.3, 5.7, 4.7, 0.9, 0.3 and 0.3 before), and the longest chart job 8 min
    (about 15 before); all charts passed. The protocol splits (up to 13 min) are now the longest jobs of a group.
  - [x] 6c. `fragmentation/parameterstudy.ini`: the studies OnlyPacketSize, Threshold and TxPower simulate 2 s instead
    of 10 s (the figures were approved by the user on 2026-12-08). Measured in the CI image: the chart tests of the
    showcase need 375 instead of about 1240 s of CPU time; with 5 s they need about 660 s, and with 1 s about 255 s.
    With 2 s, the points of the 3 changed figures move by 0.05 Mbps on average and 0.64 Mbps at most (the steep part
    of the SNIR curve). A 10 s run with other random numbers moves them by 0.04 and 0.24 Mbps, and 1 s by up to
    1.11 Mbps. The text of the page stays. New baselines: 3 charts, 11 statistical results and 11 speed numbers.
  - `tenbaset1s/omnetpp.ini` keeps its simulation time: with 1 s instead of 2 s, most measured numbers of the page
    change. The charts read only 60 of its 89 runs, but an analysis file that names only these runs hides the others
    from the user of the showcase, so its inputs stay (decided by the user on 2026-12-08).
- [x] 7. The measurement: the outlier list again from the next full maps, the time before and after for each entry
  in the ledger, the runner minutes of a group, and the longest splits of the fingerprint and chart tests.
  Done on 2026-12-11. The scripts and the data are in `/var/tmp/claude-speed/step7/`, outside git.
  - The maps: the newest full map of each kind, all with opp_repl 693d245 and on the runners of GitHub, as on
    2026-12-03: fingerprint, protocol, module, unit, queueing and packet of 92433af446, chart and statistical of
    9ad46731b0.
  - The speed of the environment: the same runs with the same number of events take 1.9 to 3.1 times less time than
    on 2026-12-03 (the median for each kind: chart 3.05, fingerprint 3.00, queueing 2.48, protocol 2.05, unit 2.01,
    module 1.93, statistical 1.88). The main cause is the coverage build with `-O1` (#1608). Below, an old time in
    the environment of today is the old time divided by the factor of its kind.
  - All runs of the 8 maps take 205 instead of 393 min (−48 %): chart 84 instead of 176, statistical 47 instead of
    89, fingerprint 34 instead of 85 (1137 instead of 1847 runs), protocol 23.7 instead of 24.4 (63 more runs),
    module 12 instead of 14, unit 2.8 instead of 3.6.
  - The 132 entries of 2026-12-03 take 76 instead of 238 min (−68 %): the first 40 configs of the ledger 50 instead
    of 176, the other 92 configs 25 instead of 62, and the 17 opp test files of the ledger 1.9 instead of 8.0. The
    ledger shows the time of each entry.
  - The outlier list with the same thresholds (30 s and 10 times the median of the kind): 19 entries, which take 22
    of the 205 min (11 %; 61 % on 2026-12-03). No entry is new. The longest run takes 88 s
    (`vectorrecovery` [Wraparound], statistical). 14 of the 19 entries are showcases, and 13 of them have one chart,
    one fingerprint and one statistical run.
  - The groups of the merge queue in which all kinds ran, from the creation of the group to the end of its last
    required job (the jobs of the map workflows and of the review are not counted). The runner minutes also contain the
    `Test map` jobs of the test workflows, about 7 to 8 min for each group, which no group waits for:

    | Groups | Number | Length | Runner minutes | Longest test job | Longest fingerprint job | Longest chart job |
    |---|---|---|---|---|---|---|
    | 2026-12-04 and 2026-12-05, all on the runners of GitHub | 14 | 16.8 to 26.9 min (median 21.9) | 216 to 261 (median 236) | 11.0 to 15.6 min | 8.9 to 15.6 min | 8.4 to 15.2 min |
    | 2026-12-09 to 2026-12-11, #1629 to #1641 | 7 | 8.5 to 11.4 min (median 9.8) | 127 to 155 (median 139) | 7.1 to 9.3 min | 4.7 to 7.4 min | 5.1 to 9.3 min |

    Corrected on 2026-12-15: the first version of this table gave 23.2 and 11.3 min as the medians of the length,
    because it also counted the `Test map` jobs, which end after the last required job.

    This plan is not the only cause: since 2026-12-07, a group also uses the runners of fw (MERGE_QUEUE_RUNNER=both,
    3.26 of `plan/done/ci-turnaround.md`), and the coverage build uses `-O1`.
  - The new limit of a group is not an outlier run. In 6 of the last 7 groups, the longest job is the unit tests or
    split 0 of the module tests (7.1 to 9.1 min); in #1632 it is a chart split (9.3 min). In the group of #1635, the
    unit tests took 4.5 min on ubuntu-latest, mostly for the build of the 162 test programs (6 s each, 4 at a time), and
    then the same job made the build tables of the test map for 2.2 min. Split 0 of the module tests also makes these
    tables, for 2 min, so it ends 2 min after the other two splits. The test jobs of the fingerprint, protocol, packet
    and queueing tests make them too.
  - Two map jobs of the groups (unit of #1639, fingerprint of #1640) failed, because apt on their runner of GitHub had
    no source of the Ubuntu archive. 150 other map jobs on the runners of GitHub passed. Both groups landed.

The plan closed on 2026-12-11, after step 7. Steps 2, 5 and 6 closed with the changes that landed: the fingerprint and
chart jobs no longer set the length of a group, so their other entries stay as they are. The open points:

- The 19 entries of the outlier list of step 7 (22 of the 205 min of the maps). A change of one of them needs the check
  of its kind (3.1) and, for a chart, the approval of the figures.
- The chart tests in batches of runs (opp_repl f785f91, `batch_size` 50 in `inet.opp`): prepared on the branch
  `topic/chart-test-batches`, not pushed; it waits for omnetpp #1551, which resets the simulation time in the setup of
  a run.
- The result listener of OMNeT++ (step 5): omnetpp #1549 waits for a review.
- The build tables of the test maps in the required test jobs (step 7) are not an outlier run, so a plan of their own
  takes them.

Each step is one pull request, and each changed config or test file is one commit. Nothing goes to GitHub without the
OK of the user.

## 5. The ledger

The first 40 configs by their time over all kinds, and the opp test files with outlier runs. "Min" is the time of all
runs of the entry in all kinds, also its runs that are not outliers. "Min 2026-12-11" gives the same time before and
after the steps, both in the environment of 2026-12-11 (step 7): the old time divided by the speed factor of its kind,
and the time in the new maps. An entry has the status [x] when it is no longer an outlier in the maps of 2026-12-11.
"Steps" names the steps of section 4 that apply. The other 92 configs (3.5 min or less each) wait for the measurement of
step 7.

| Status | # | Entry | Min | Min 2026-12-11 | Runs by kind | Slowest run | Limit | k events/s | Unique functions | Steps |
|---|---|---|---|---|---|---|---|---|---|---|
| [x] | 1 | `showcases/ethernet/tenbaset1s/omnetpp.ini [PlcaLatency]` | 53.2 | 17.6 → 6.6 | chart:24, fingerprint:1, statistical:1 | 170 s (96×) | 2s | 43.8 | 0 | 2, 4, 6 |
| [ ] | 2 | `examples/mrp/omnetpp.ini [LargeNetworkWithTraffic]` | 43.9 | 14.9 → 0.9 | fingerprint:16, statistical:1 | 283 s (115×) | 3s | 19.4 | 1 | 2, 4 |
| [x] | 3 | `showcases/wireless/fragmentation/parameterstudy.ini [TxPowerHCFfragblockack]` | 40.4 | 13.3 → 1.9 | chart:21, fingerprint:1, statistical:1 | 126 s (71×) | 10s | 6.8 | 0 | 2, 4, 6 |
| [x] | 4 | `showcases/wireless/fragmentation/parameterstudy.ini [TxPowerHCFfrag]` | 38.6 | 12.7 → 1.6 | chart:21, fingerprint:1, statistical:1 | 133 s (75×) | 10s | 9.3 | 0 | 2, 4, 6 |
| [x] | 5 | `showcases/ethernet/tenbaset1s/omnetpp.ini [CsmaCdLatency]` | 26.5 | 8.7 → 3.0 | chart:40, fingerprint:1, statistical:1 | 56 s (32×) | 2s | 34.5 | 0 | 2, 4, 6 |
| [x] | 6 | `showcases/wireless/fragmentation/parameterstudy.ini [TxPowerDCFfrag]` | 26.3 | 8.6 → 1.0 | chart:21, fingerprint:1, statistical:1 | 100 s (57×) | 10s | 10.4 | 0 | 2, 4, 6 |
| [x] | 7 | `showcases/wireless/fragmentation/parameterstudy.ini [OnlyPacketSizeHCFfragblockack]` | 20.5 | 6.9 → 1.2 | chart:10, fingerprint:1, statistical:1 | 117 s (66×) | 10s | 6.8 | 0 | 2, 4, 6 |
| [x] | 8 | `showcases/ethernet/tenbaset1s/omnetpp.ini [CsmaCdUtilization]` | 18.9 | 6.2 → 4.3 | chart:20, fingerprint:1, statistical:1 | 76 s (43×) | 2.1s | 29.9 | 0 | 2, 4, 6 |
| [x] | 9 | `showcases/wireless/fragmentation/parameterstudy.ini [ThresholdHCFfragblockack]` | 18.1 | 6.3 → 1.2 | chart:10, fingerprint:1, statistical:1 | 154 s (87×) | 10s | 6.5 | 0 | 2, 4, 6 |
| [x] | 10 | `showcases/wireless/coexistence/omnetpp.ini [WifiHosts]` | 15.5 | 5.2 → 1.3 | chart:8, fingerprint:8, statistical:1 | 65 s (27×) | 5s | 4.0 | 0 | 2, 4, 5, 6 |
| [x] | 11 | `showcases/wireless/coexistence/omnetpp.ini [Coexistence]` | 14.6 | 4.9 → 1.3 | chart:8, fingerprint:8, statistical:1 | 62 s (35×) | 5s | 4.1 | 0 | 2, 4, 5, 6 |
| [x] | 12 | `showcases/wireless/fragmentation/parameterstudy.ini [OnlyPacketSizeHCFfrag]` | 13.9 | 4.7 → 0.8 | chart:10, fingerprint:1, statistical:1 | 95 s (54×) | 10s | 9.6 | 0 | 2, 4, 6 |
| [x] | 13 | `showcases/wireless/fragmentation/parameterstudy.ini [ThresholdHCFfrag]` | 12.2 | 4.2 → 0.7 | chart:10, fingerprint:1, statistical:1 | 119 s (68×) | 10s | 9.2 | 0 | 2, 4, 6 |
| [ ] | 14 | `showcases/ethernet/tenbaset1s/omnetpp.ini [Scale40Plca]` | 10.6 | 4.0 → 1.5 | chart:1, fingerprint:1, statistical:1 | 368 s (208×) | 2s | 49.4 | 0 | 2, 4, 6 |
| [ ] | 15 | `showcases/measurement/flow/omnetpp.ini [Basic]` | 9.2 | 3.6 → 1.4 | chart:1, fingerprint:1, statistical:1 | 356 s (202×) | 5s | 4.2 | 0 | 2, 4, 5, 6 |
| [x] | 16 | `examples/mrp/omnetpp.ini [LargeNetwork]` | 8.9 | 3.0 → 0.3 | fingerprint:16, statistical:1 | 103 s (42×) | 3s | 18.0 | 0 | 2, 4 |
| [ ] | 17 | `showcases/tsn/streamfiltering/statistical/omnetpp.ini [StreamFiltering]` | 8.1 | 3.1 → 1.8 | chart:1, fingerprint:1, statistical:1 | 232 s (132×) | 1s | 8.1 | 5 | 2, 4, 6 |
| [ ] | 18 | `examples/ospfv2/fulltest/omnetpp.ini [General]` | 7.7 | 3.9 → 0.7 | fingerprint:1, statistical:1 | 391 s (167×) | 1000s | 46.5 | 1 | 2, 4 |
| [ ] | 19 | `showcases/wireless/aggregation/omnetpp.ini [VoicePriorityAggregation]` | 7.5 | 3.0 → 1.0 | chart:1, fingerprint:1, statistical:1 | 274 s (155×) | 10s | 12.8 | 0 | 2, 4, 6 |
| [x] | 20 | `examples/mrp/omnetpp.ini [SmallNetworkMRAWithTraffic]` | 6.8 | 2.3 → 0.2 | fingerprint:16, statistical:1 | 44 s (18×) | 3s | 18.7 | 0 | 2, 4 |
| [x] | 21 | `examples/mrp/omnetpp.ini [SmallNetworkWithTraffic]` | 6.8 | 2.3 → 0.2 | fingerprint:16, statistical:1 | 42 s (17×) | 3s | 18.4 | 0 | 2, 4 |
| [ ] | 22 | `showcases/tsn/streamfiltering/statistical/omnetpp.ini [NoStreamFiltering]` | 6.7 | 2.5 → 1.4 | chart:1, fingerprint:1, statistical:1 | 198 s (112×) | 1s | 9.9 | 0 | 2, 4, 6 |
| [ ] | 23 | `showcases/measurement/flow/omnetpp.ini [AnyLocation]` | 6.6 | 2.6 → 1.0 | chart:1, fingerprint:1, statistical:1 | 259 s (147×) | 5s | 6.0 | 0 | 2, 4, 5, 6 |
| [ ] | 24 | `showcases/wireless/ratecontrol/omnetpp.ini [AarfRateControl]` | 6.0 | 2.4 → 1.1 | chart:1, fingerprint:1, statistical:1 | 178 s (101×) | 25s | 13.9 | 0 | 2, 4, 6 |
| [x] | 25 | `showcases/wireless/fragmentation/parameterstudy.ini [OnlyPacketSizeDCFfrag]` | 5.9 | 2.0 → 0.4 | chart:10, fingerprint:1, statistical:1 | 38 s (21×) | 10s | 11.6 | 0 | 2, 4, 6 |
| [ ] | 26 | `showcases/tsn/framereplication/vectorrecovery/omnetpp.ini [Wraparound]` | 5.5 | 2.9 → 1.5 | statistical:1 | 329 s (141×) | 7s | 11.4 | 0 | 4 |
| [ ] | 27 | `showcases/tsn/trafficshaping/asynchronousshaper/omnetpp.ini [General]` | 5.3 | 2.1 → 1.7 | chart:1, fingerprint:1, statistical:1 | 188 s (107×) | 10s | 8.2 | 0 | 2, 4, 6 |
| [ ] | 28 | `examples/inet/hierarchical/omnetpp.ini [Hosts1280]` | 5.1 | 2.1 → 1.3 | fingerprint:1, statistical:1 | 188 s (77×) | 1s | 1.5 | 0 | 2, 4, 5 |
| [x] | 29 | `showcases/wireless/fragmentation/parameterstudy.ini [ThresholdDCFfrag]` | 5.1 | 1.8 → 0.4 | chart:10, fingerprint:1, statistical:1 | 61 s (34×) | 10s | 10.9 | 0 | 2, 4, 6 |
| [ ] | 30 | `showcases/tsn/trafficshaping/cbsandats/omnetpp.ini [General]` | 5.0 | 2.0 → 1.2 | chart:1, fingerprint:1, statistical:1 | 187 s (106×) | 10s | 8.4 | 0 | 2, 4, 6 |
| [ ] | 31 | `showcases/wireless/aggregation/omnetpp.ini [Aggregation]` | 4.9 | 2.0 → 0.7 | chart:1, fingerprint:1, statistical:1 | 178 s (101×) | 10s | 12.0 | 0 | 2, 4, 6 |
| [ ] | 32 | `showcases/tsn/trafficshaping/cbsandtas/omnetpp.ini [General]` | 4.6 | 1.8 → 1.5 | chart:1, fingerprint:1, statistical:1 | 169 s (95×) | 10s | 8.5 | 0 | 2, 4, 6 |
| [x] | 33 | `showcases/wireless/throughput/omnetpp.ini [General]` | 4.6 | 1.5 → 0.9 | chart:24, fingerprint:1, statistical:1 | 36 s (20×) | 1s | 14.1 | 4 | 2, 4, 6 |
| [ ] | 34 | `showcases/tsn/trafficshaping/creditbasedshaper/omnetpp.ini [General]` | 4.4 | 1.8 → 1.0 | chart:1, fingerprint:1, statistical:1 | 164 s (93×) | 10s | 8.9 | 0 | 2, 4, 6 |
| [x] | 35 | `showcases/wireless/ratecontrol/omnetpp.ini [NoRateControl]` | 4.4 | 1.7 → 0.7 | chart:1, fingerprint:1, statistical:1 | 120 s (68×) | 25s | 14.8 | 0 | 2, 4, 6 |
| [x] | 36 | `examples/adhoc/qos/omnetpp.ini [MacQos]` | 4.2 | 1.5 → 0.4 | fingerprint:2, statistical:1 | 139 s (57×) | 10s | 11.6 | 0 | 2, 4 |
| [ ] | 37 | `examples/mpls/net37/omnetpp.ini [General]` | 3.7 | 1.8 → 0.8 | fingerprint:1, statistical:1 | 187 s (80×) | 500s | 38.4 | 2 | 2, 4 |
| [x] | 38 | `examples/inet/tcpthroughput/omnetpp.ini [Experiment]` | 3.7 | 1.5 → 0.4 | fingerprint:1, statistical:1 | 162 s (66×) | 240s | 12.3 | 0 | 2, 4 |
| [x] | 39 | `showcases/wireless/fragmentation/parameterstudy.ini [OnlyPacketSizeDCFnofrag]` | 3.5 | 1.2 → 0.3 | chart:10, fingerprint:1, statistical:1 | 34 s (19×) | 10s | 12.4 | 0 | 2, 4, 6 |
| [x] | 40 | `showcases/ethernet/tenbaset1s/omnetpp.ini [PlcaUtilization]` | 3.5 | 1.2 → 0.7 | chart:2, fingerprint:1, statistical:1 | 116 s (66×) | 2.1s | 33.3 | 0 | 2, 4, 6 |
| [ ] | 41 | `tests/unit/ConvolutionalCoder_1.test` | 3.5 | 1.7 → 0.8 | unit:1 | 209 s (191×) | - | 0.0 | 2 | 5 |
| [x] | 42 | `tests/protocol/wifi/11ac/Ac_Ampdu.test` | 1.3 | 0.6 → 0.1 | protocol:1 | 76 s (57×) | - | 2.1 | 0 | 5 |
| [x] | 43 | `tests/module/Lan80211MobilityIndependence_1.test` | 1.1 | 0.6 → 0.3 | module:1 | 67 s (46×) | - | - | 0 | 5 |
| [x] | 44 | `tests/protocol/tcp/parameter/congestion/TcpCubicHystartDelayMinLinux.test` | 1.0 | 0.5 → 0.0 | protocol:1 | 60 s (45×) | - | 2.2 | 0 | 3 |
| [x] | 45 | `tests/protocol/tcp/parameter/congestion/TcpCubicHystartDetectNone.test` | 0.9 | 0.4 → 0.0 | protocol:1 | 51 s (39×) | - | 3.2 | 0 | 3 |
| [x] | 46 | `tests/protocol/tcp/parameter/congestion/TcpCubicHystartDetectDelay.test` | 0.9 | 0.4 → 0.0 | protocol:1 | 52 s (39×) | - | 3.2 | 0 | 3 |
| [x] | 47 | `tests/protocol/tcp/parameter/congestion/TcpCubicHystartDetectTrain.test` | 0.9 | 0.4 → 0.0 | protocol:1 | 52 s (39×) | - | 3.2 | 0 | 3 |
| [x] | 48 | `tests/module/DHCP_2.test` | 0.9 | 0.5 → 0.0 | module:1 | 54 s (38×) | - | 0.0 | 0 | 3 |
| [x] | 49 | `tests/protocol/tcp/parameter/congestion/TcpCubicHystartDetectBoth.test` | 0.8 | 0.4 → 0.0 | protocol:1 | 50 s (38×) | - | 3.3 | 0 | 3 |
| [x] | 50 | `tests/protocol/wifi/11n/N_Ampdu.test` | 0.8 | 0.4 → 0.1 | protocol:1 | 48 s (36×) | - | 3.1 | 0 | 5 |
| [x] | 51 | `tests/protocol/tcp/parameter/keepalive/TcpKeepAliveEnabledOnBusy.test` | 0.7 | 0.4 → 0.0 | protocol:1 | 45 s (34×) | - | 2.0 | 0 | 3 |
| [x] | 52 | `tests/protocol/tcp/parameter/congestion/TcpCubicHystartDelayMinOther.test` | 0.6 | 0.3 → 0.1 | protocol:1 | 36 s (27×) | - | 3.2 | 0 | 3 |
| [x] | 53 | `tests/module/Polyhedron_5.test` | 0.6 | 0.3 → 0.0 | module:1 | 33 s (23×) | - | - | 0 | 5 |
| [x] | 54 | `tests/module/ospf_backbone_and_2_stub.test` | 0.6 | 0.3 → 0.1 | module:1 | 36 s (25×) | - | 5.0 | 0 | 5 |
| [x] | 55 | `tests/module/ospf_backbone_and_2_areas.test` | 0.6 | 0.3 → 0.2 | module:1 | 35 s (24×) | - | 5.1 | 0 | 5 |
| [x] | 56 | `tests/protocol/tcp/rfc/Rfc5681SsthreshRecordedAtHystartExit.test` | 0.5 | 0.3 → 0.0 | protocol:1 | 31 s (24×) | - | 3.3 | 0 | 3 |
| [x] | 57 | `tests/protocol/wifi/11ac/Ac_MultiTidBa.test` | 0.5 | 0.3 → 0.1 | protocol:1 | 31 s (24×) | - | 2.1 | 0 | 5 |

## 6. Commits

Each step gets its commit entries before its pull request. The INET commits use the form of the test changes:

- `plan: change: <summary>` with `Change: plan | behavior.change | - | test-run-outliers`.
- `tests: change: <the entry, in words> ...` with `Change: tests | behavior.change | fingerprint | test-run-outliers`
  (`fingerprint` when the fingerprint store changes), the evidence of 3.1 and the list `Baseline changes:` in the body,
  and the pin trailer when a statistical or chart baseline moves.

### Step 2a

None of these commits changes a protocol, a model or a baseline value: they only remove entries of the fingerprint
store.

- **TRO-2a-1** `plan: change: the facts and the rule of step 2a`. Files: `plan/pending/test-run-outliers.md`.
- **TRO-2a-2** `tests: change: the fingerprint tests of the MRP example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/mrp/omnetpp.ini`.
- **TRO-2a-3** `tests: change: the fingerprint tests of the coexistence showcase keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `showcases/wireless/coexistence/omnetpp.ini`.
- **TRO-2a-4** `tests: change: the fingerprint tests of the wireless combo example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/wireless/combo/omnetpp.ini`.
- **TRO-2a-5** `tests: change: the fingerprint tests of the 10BASE-T1S validation keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/ethernet/TenBaseT1S/validation.ini`.
- **TRO-2a-6** `tests: change: the fingerprint tests of the VoIP stream test example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/voipstream/VoIPStreamTest/omnetpp.ini`.
- **TRO-2a-7** `tests: change: the fingerprint tests of the ad hoc QoS example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/adhoc/qos/omnetpp.ini`.
- **TRO-2a-8** `tests: change: the fingerprint tests of the Ethernet bus reconnect test keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `tests/fingerprint/ethernet-bus-reconnect.ini`.
- **TRO-2a-9** `tests: change: the fingerprint tests of the Ethernet hub reconnect test keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `tests/fingerprint/ethernet-hub-reconnect.ini`.
- **TRO-2a-10** `tests: change: the fingerprint tests of the QUIC shared link example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/quic/shared_link/omnetpp.ini`.
- **TRO-2a-11** `tests: change: the fingerprint tests of the Ethernet switch test keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `tests/fingerprint/ethernet-switch.ini`.
- **TRO-2a-12** `tests: change: the fingerprint tests of the TCP client and server example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/inet/tcpclientserver/omnetpp.ini`.
- **TRO-2a-13** `tests: change: the fingerprint tests of the Ethernet hub test keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `tests/fingerprint/ethernet-hub.ini`.
- **TRO-2a-14** `tests: change: the fingerprint tests of the second nclients example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/inet/nclients/nclients2.ini`.
- **TRO-2a-15** `tests: change: the fingerprint tests of the TCP Ethernet reconnect example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/inet/tcp_eth_reconnect/omnetpp.ini`.
- **TRO-2a-16** `tests: change: the fingerprint tests of the QUIC link utilization example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/quic/link_utilization/omnetpp.ini`.
- **TRO-2a-17** `tests: change: the fingerprint tests of the sensor network showcase keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `showcases/wireless/sensornetwork/omnetpp.ini`.
- **TRO-2a-18** `tests: change: the fingerprint tests of the shutdown and restart example keep fewer runs`.
  Files: `tests/fingerprint/store.json`, the entries of `examples/inet/shutdownrestart/omnetpp.ini`.
- Check of each commit: the kept runs and the runs of the other configs run each function of the fingerprint runs
  of today (the map of 4264b27f66); no kept entry changes.

### Step 3

None of these commits changes a model, a protocol or a baseline: the tests check the same, and the trailer of the
test commits is `Change: tests | behavior.change | - | test-run-outliers`.

- **TRO-3-1** `plan: change: the facts and the changes of step 3`. Files: `plan/pending/test-run-outliers.md`.
- **TRO-3-2** `tests: change: the TCP parameter tests run without the log`.
  Files: `tests/protocol/tcp/parameter/ini/_base.ini`.
- **TRO-3-3** `tests: change: the regex check of DHCP_2 does not backtrack`. Files: `tests/module/DHCP_2.test`.
- Check of each commit: the check of an opp test in 3.1, with the evidence of step 3 in the body.

### Step 7 and the end of the plan

None of these commits changes a test, a model or a baseline.

- **TRO-7-1** `plan: change: the measurement of step 7 of the shorter outlier runs`. Files:
  `plan/pending/test-run-outliers.md`.
- **TRO-END-1** `plan: change: steps 2, 5 and 6 close, and the open points of the plan`. Files:
  `plan/pending/test-run-outliers.md`.
- **TRO-END-2** `plan: location: move the plan of the shorter outlier runs to done`. Files:
  `plan/pending/test-run-outliers.md` to `plan/done/test-run-outliers.md`.
- **TRO-END-3** `plan: change: the links name the plan of the shorter outlier runs in plan/done`. Files:
  `plan/done/ci-turnaround.md`.
