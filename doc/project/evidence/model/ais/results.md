# Terrestrial AIS verification

> **Kind:** measurement · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [AIS plan](../../../../../plan/done/ais.md), [Coverage](coverage.md)

The AIS working tree is based on INET commit `413f502e0d`. Verification used
OMNeT++ 6.5 in Cmdenv.

| Check | Result |
| --- | --- |
| Debug and release INET builds | Passed with all three AIS features enabled. |
| Isolated feature-disabled debug build | Passed with `Ais`, `AisExamples` and `AisTests` disabled. The generated makefile and library excluded AIS. |
| AIS protocol suite | 19 passed using `opp_test` against the debug INET library. |
| Shared radio and noise regressions | Four passed using `opp_test` against the debug INET library. The selected cases were `RadioMedium_ComputeInterference`, `RadioMedium_ListeningFilter_1`, `Radio_AbandonedReception` and `ScalarNoiseMaxMin_1`. |
| Examples | `MixedFleet`, `ShoreControl` and both `CongestedHarbor` runs reached 480 seconds in debug and release. |
| Scoped mechanical checks | Architecture and naming checks passed on the four AIS source packages. Release-note format checks passed. |

Build the debug INET library with `make MODE=debug`. Generate the tests from
`tests/protocol/ais/M13716Ais*.test` with `opp_test gen` in a scratch directory.
Build the generated program with `opp_makemake --deep`, INET's source and
AIS test directories on its include path, and a link to `libINET_dbg`.
Run it with `opp_test run` and put INET's source directory and the generated
test directory on the NED path. The current debug logs are in
`/tmp/inet-ais-verified.ib2cBk`. The release logs are in
`/tmp/inet-ais-release.pCwOwe`.

## Harbor comparison

Seed set 1. Each row is one run at the indicated fleet size. The window is
60 through 480 seconds. The Tx column counts vessel position bursts begun
in the window, and the Rx column counts those bursts with a successful
shore radio reception. Occupancy is the union of the logged vessel RF
arrival intervals at shore on each channel, divided by the 420-second
window. Only the vessel fleet size varies. Each position burst occupies
one slot and each static Message 5 occupies two. The shore's decoded
report count, including static reports, was 84 and 478 respectively.

| Vessels | Position bursts sent | Position bursts received | Delivery | AIS 1 occupancy | AIS 2 occupancy |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 2 | 82 | 82 | 100% | 0.267% | 0.231% |
| 12 | 490 | 466 | 95.1% | 1.563% | 1.348% |

In the 80-second hidden-terminal control, both ships used seed 4127 in
separate streams to align their first sends. Each ship alone reached shore
twice. With both ships active, neither of the four position bursts reached
the shore decoder. The first signals began arriving at 60.533363354 s and
60.533363387 s on AIS 1. Their arrival intervals overlapped for about 24 ms.

## Manufacturer cadence and region-store verification

The debug AIS protocol suite passed all 31 files. Both cases used seed set 0.

| Case | Runs | Observation |
| --- | ---: | --- |
| [Class A static reports](../../../../../tests/protocol/ais/M13716AisClassAStaticReport.test) | 1 | The shore decoded the startup and daily Message 24 Part B reports with the same manufacturer identifier. The check also passed on `4b4841ac44`. |
| [Message 22 regions](../../../../../tests/protocol/ais/M13716AisMessage22Regions.test) | 2 | Shared-boundary selection, addressed updates, overlap and capacity replacement, and both expiry modes passed. On `4b4841ac44`, the shared-boundary update changed the wrong region. After correcting that selection, the timed control exposed a second failure when an addressed command arrived after expiry and before cleanup. The corrected lookup applies the shared-boundary update to the active region and ignores the command received after expiry. |

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$'
```

## Maritime validation parent

The maritime validation parent was `4924f93513` on branch `inet-ais` with
OMNeT++ 6.5.0 and Clang 21.1.8 on Linux. Before implementation, the working
tree differed from the parent only in the local `AGENTS.md` and the untracked
maritime validation plan. AIS, AIS examples, AIS showcases and AIS tests
were enabled. Both `make -j12 MODE=debug` and `make -j8 MODE=release`
completed against the existing matching build directories.

The complete debug AIS protocol selection above passed 31 test files.
The debug module runner passed the five files selected by
`(Maritime(Mobility|IconRotation)_1|RadioMedium_(ComputeInterference|ListeningFilter_1)|Radio_AbandonedReception)\.test$`.
The debug unit runner passed `ScalarNoiseMaxMin_1\.test$`. The four shared
radio and noise checks retain the direct selection used in the original AIS
verification. The later change-selected review used the published unit and
module maps at `00de90b6c6` to locate the shared radio and scalar-noise
paths, then ran the overlapping focused selection on this checkout.

The release Cmdenv runs used seed set 1. Counts sum the recorded admissions
and decoded deliveries across the stations in each run. Runtime and peak RSS
are per configuration invocation, measured with GNU time. CongestedHarbor's
two iterations ran in one invocation.

| Configuration | Duration (s) | Admissions | Deliveries | Wall time (s) | Peak RSS (KiB) |
| --- | ---: | ---: | ---: | ---: | ---: |
| MixedFleet | 480 | 120 | 357 | 0.42 | 108856 |
| ShoreControl | 480 | 149 | 234 | 0.39 | 108804 |
| CongestedHarbor, 2 vessels | 480 | 152 | 218 | 0.63 combined | 111240 combined |
| CongestedHarbor, 12 vessels | 480 | 570 | 3749 | 0.63 combined | 111240 combined |
| GmskReception | 480 | 120 | 357 | 0.54 | 108440 |
| ChartedMixedFleet | 480 | 120 | 357 | 0.39 | 109204 |
| OpposingTraffic | 240 | 58 | 114 | 0.34 | 108804 |
| HarborManeuver | 360 | 95 | 95 | 0.34 | 108616 |

Logs and scalar files are in `/tmp/ais-maritime-validation.9tYDni`.

## Maritime validation implementation

The implementation was built in debug and release with OMNeT++ 6.5.0 and
Clang 21.1.8. An isolated debug build with the AIS feature disabled excluded
the AIS observer, tracker and MAC symbols and ran the generic spherical-Earth
showcase. An isolated release build with AIS enabled and VisualizationCanvas
disabled ran two nearby vessels and a tracked shore station through 100 s.
The eight parent example and mobility runs reproduced their per-station
admission and delivery counts.

| Selection | Executed result |
| --- | --- |
| Complete debug AIS protocol suite | 37 files passed, including six new files |
| Focused debug module suite | 19 files passed, including eight new files, the two maritime mobility checks, three radio-medium and reception checks, and six concurrent-radio checks |
| Direct propagation and scalar-noise debug unit selection | All three files passed |
| Python observation and tracking analysis | Seven tests passed |
| Focused debug smoke suite | Nine configurations passed, using the runner's smoke cutoff |
| Direct maritime validation tasks | Three passed with two measured power samples per task |
| Qtenv TrackedOpposingTraffic | At 119 s, ship[1]'s tooltip showed its actual motion, the shore's retained position, a fresh observation aged 25.78 s, and the predicted position |

Build, runner, and feature logs are under `/tmp/ais-maritime-validation.9tYDni`.
The Qtenv capture is `tracked-opposing-traffic-tooltip.png` in that directory.

The new synchronization files exercise four source-priority variants and one
source-loss and replacement run. The reuse fixture exercises six runs
including same-priority distance ordering and the later ITDMA reservation
request that excludes a recently reused source. The group-selector file
executes six variants. Assignment expiry runs three seeds, and the
repeated-quiet test runs one seed. The test-specific stimulus and assertion
descriptions are linked from the [coverage ledger](coverage.md).

### Propagation link budgets

The models' independent reference generators are under
`tests/unit/reference/`. In the generic radio validation, each transmitter
sent 1 W at 162 MHz. Two successfully completed receptions at the
receiver supplied the desired-signal power through the existing
`receptionMinSignalPower` result filter.

| Configuration | Geometry | Recorded desired power (dBm) | Reference (dBm) |
| --- | --- | ---: | ---: |
| FreeSpace | 1 km horizontal, 5 m / 20 m | −46.6391 | −46.6391 |
| LossyFlatSea | 1 km horizontal, 5 m / 20 m, vertical polarization | −51.5982 | −51.5982 |
| SphericalEarth | 30 km surface, 5 m / 5 m, vertical polarization | −119.660 | −119.660 |

Both co-located AIS radio-chain module fixtures exercised unit attenuation
and verified that the medium's effective interference range was unspecified.
The repository-wide validation wrapper attempted to construct its existing
TSN frame-replication task before filtering and encountered an empty
selection in this feature state. The three registered maritime tasks were
invoked directly through `ValidationTestTask`, using the validation
directory and the debug INET library.

### Traffic density and scalability

These are single release Cmdenv runs at seed set 0. RF counts come from
the transmitter's transmission-start signal. Each process had a 900 s wall
budget and a 16,000,000 KiB virtual memory limit.

| Configuration | Vessels | Requested duration (s) | Observed outcome | RF transmissions | Wall time (s) | Peak RSS (MiB) |
| --- | ---: | ---: | --- | ---: | ---: | ---: |
| LowLoad | 101 | 480 | Complete | 4,251 | 20.18 | 198.3 |
| MixedFleet | 100 | 720 | Complete | 5,847 | 31.87 | 195.4 |
| RegionalScalability | 100 | 480 | Complete | 4,233 | 35.20 | 138.2 |
| RegionalScalability | 500 | 480 | Complete | 20,797 | 558.23 | 538.6 |
| RegionalScalability | 1,000 | 480 | Wall cutoff at 205.547 simulated seconds | — | 900 | 816.8 observed |
| HighLoad | 501 | 720 | Wall cutoff at 563.891 simulated seconds | — | 900 | 704.8 observed |
| LowLoadFreshness | 101 | 480 | Complete | 4,251 | 24.45 | 198.0 |
| HighLoadFreshness | 501 | 120 | Bounded integration run | 3,009 | 102.20 | 343.1 |

The regional runs selected iterations 0, 1, and 2, respectively.
The wall-cutoff rows use the highest recorded periodic RSS. Incomplete
workloads supply no full-window performance estimate.

A separate 180 s run of the 100-vessel regional geometry recorded ship[0]
and ship[1] in distinct clusters. They completed 261 and 254 successful
vessel receptions, respectively, all from their own clusters. Ship[0] also
completed 25 receptions from shore.

The LowLoad control without the CSV observer matched all 306 per-station
RF, admission and delivery counts and the candidate and reception vector
data. The detailed CSV added 2,025,584 bytes. Wall time was 33.16 s for
the control and 20.18 s for the instrumented run, with different concurrent
host activity across the two invocations.

LowLoad delivered 2,113 of 4,061 eligible position reports at the shore.
The shore mean AoI was 15.10 s over the 94.01% of pair-time where it was
defined. MixedFleet delivered 3,782 of 5,517 at the shore, with 11.93 s mean
AoI and 97.41% defined pair-time. In both runs, measured maximum arrival-end
delay was below 52 ms. The analysis used a one-second outcome drain.

### Tracking experiments

Each release run used seed set 0 and sampled the shore's tracker once per
second over `[60,360)`. The trajectory CSV supplied geographic ground truth
independently of the tracker.

| Scenario | Usable position | Prediction available | Mean position error (m) | Mean prediction error (m) |
| --- | ---: | ---: | ---: | ---: |
| ReliableTracking | 299/300 | 299/300 | 36.39 | 0.19 |
| TrackingOutage | 165/300 | 160/300 | 43.85 | 0.20 |
| ManeuveringVessel | 299/300 | 299/300 | 28.96 | 1.15 |

Neither lifecycle transition interrupted a vessel transmission in
TrackingOutage. The last retained position became stale at the 157 s
sample. Prediction first became unavailable at 162 s, position expired
at 167 s, and a fresh observation restored tracking and prediction at
301 s. The two analytical loss sequences delivered 8/12 reports each.
Dispersed losses yielded mean AoI 9.333 s and 100% tracking availability.
Consecutive tail losses yielded mean AoI 14.333 s and 79.167% tracking
availability. AoI was defined for the whole measurement window in both
analytical cases.

### AIS propagation and height

These runs used seed set 0 and 900 simulated seconds. The table shows
the median desired-signal power of completed shore receptions. It also
shows eligible vessel position reports delivered over `[60,899)`.

| Model and geometry | 1 km | 5 km | 20 km | 40 km |
| --- | ---: | ---: | ---: | ---: |
| Free space, Cartesian | −35.67 dBm, 5/5 | −49.65 dBm, 5/5 | −61.69 dBm, 5/5 | −67.71 dBm, 5/5 |
| Lossy flat sea | −43.18 dBm, 5/5 | −69.26 dBm, 5/5 | −92.99 dBm, 5/5 | −104.97 dBm, 5/5 |
| Free space, ECEF | −35.68 dBm, 5/5 | −49.66 dBm, 5/5 | −61.70 dBm, 5/5 | −67.72 dBm, 5/5 |
| Spherical Earth | −40.14 dBm, 5/5 | −69.46 dBm, 5/5 | −96.48 dBm, 5/5 | No completed reception, 0/5 |

The 15 delivering threshold links had about 85.7 s mean AoI with over
99.9% defined pair-time. At 40 km with spherical diffraction the
shore had no defined position AoI. The modeled arrival records still
contained bursts. The 5 km lossy flat-sea GMSK check delivered 5/5.

At 20 km, raising the shore antenna from 10 to 30 and 50 m gave spherical
median powers of −96.48, −86.36, and −82.04 dBm. The three matched free-space
values rounded to −61.70 dBm. All six runs delivered 5/5 with the same
observed position-report cadence and mean AoI of about 85.7 s.

### Matched propagation and channel access

The paired release runs used 100 Class A vessels and one Class B SO vessel
in four clusters, the shipped paired WGS84 tracks, and seed set 0. Both
completed 900 s. Only the configured path-loss model differed.
The spherical-Earth case uses horizontal polarization because the vertical
case exceeded the supported admittance range on some short intra-cluster
links. The independent 30 km horizontal reference is about 49.49 dB
of additional diffraction loss for two 5 m antennas. For the fleet's
12.5 W Class A radios, this puts a representative inter-cluster link below
the −107 dBm receiver sensitivity. The matched free-space link is above it.

| Metric in `[60,899)` | Free space | Spherical Earth |
| --- | ---: | ---: |
| Fleet and shore RF starts | 8,357 | 8,318 |
| Median Class A position report interval | 10.453 s | 10.480 s |
| Median Class B SO position report interval | 15.373 s | 15.227 s |
| Shore position reports delivered | 4,526 / 7,935 | 5,491 / 7,896 |
| Shore completed-reception median power | −62.32 dBm | −90.44 dBm |
| Shore mean AoI / defined pair-time | 14.27 s / 96.50% | 10.33 s / 96.62% |
| Shore arrival occupancy, AIS 1 / AIS 2 | 9.56% / 8.91% | 10.55% / 9.65% |
| Class B SO position reports delivered | 5,017 / 7,882 | 1,670 / 7,838 |
| Class B SO completed-reception median power | −65.15 dBm | −55.14 dBm |
| Class B SO mean AoI / defined pair-time | 12.57 s / 97.24% | 7.53 s / 24.84% |
| Class B SO mean known occupied slots, 14 preceding-frame observations | 1,169.6 | 446.8 |
| Mean candidate count at sampled Class A station | 25.38 | 47.19 |
| Mean candidate count at Class B SO station | 34.24 | 61.42 |
| Class B SO selected priority-0 slots | 82 / 82 | 80 / 80 |
| Shore's usable observed position for tracked ship[0], sampled `[60,900)` | 808 / 840 | 818 / 840 |
| Shore's conditional observed position error for ship[0] | 58.34 m | 67.59 m |

Ship[100] received Class A position reports from all four clusters with
free space. With spherical diffraction it received its own cluster's
position reports, and its local allocation count fell by about 62%.
The increased candidate counts were observed without intentional reuse
in these sampled decisions. Shore arrivals were more spread in time
with spherical diffraction. Untresholded arrival occupancy uses cached
arrival intervals and by itself does not establish a detectable
interferer. The paired run establishes a scenario-specific difference
at one seed.

### Source and evidence checks

The scoped architecture and source-seal checks passed. The naming checks
found the existing `epsilon_r` and `PL0` declarations in the unchanged
legacy path-loss models. Release note layout and whitespace checks passed.
The working-tree semantic review checked notification ownership, application
lifecycle, stable CSV status values, phase and attenuation contracts,
default configuration behavior, and the independence of recorder callbacks.
No existing recorded expectations were updated.

A separate short LowLoad run stopped at the simulator's real-time limit
at 60.050939 s. Its CSV intentionally lacked the completion marker, and
the analysis reader rejected the incomplete recording.

The complete protocol selection and focused module and unit selections
were executed from the INET root in debug mode:

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/ais$'
opp_run_module_tests -m debug -f '(Ais(MeasurementObserver|RfOccupancy|SlotObservations|AntennaMobility|VesselTracker|VesselTrackerPrediction)|LossyTwoRayInterference|SphericalEarthDiffractionPathLoss|Maritime(Mobility|IconRotation)|RadioMedium_(ComputeInterference|ListeningFilter)|Radio_AbandonedReception|ConcurrentRadio)_?[1-6]?\.test$'
opp_run_unit_tests -m debug -f '(LossyTwoRayInterference_1|SphericalEarthDiffractionPathLoss_1|ScalarNoiseMaxMin_1)\.test$'
python3 -m unittest discover -s showcases/ais/analysis -v
```

## Maritime validation follow-up

Four debug module tests passed, including
[AisTrackingObservation_1](../../../../../tests/module/AisTrackingObservation_1.test).
The production observer sampled after decoded reports injected at 2 s and
6 s, recorded the stale and expired transitions at 4 s and 5 s, and
distinguished fresh position from available prediction. All ten offline
analysis tests passed. In a release `ReliableTracking` control, enabling
one-second sampling added 360 tracker rows and preserved every other
record, including 79 RF starts, 29 decoded deliveries, and 79 arrivals.

With a 30 s threshold, the existing `LowLoadFreshness` shore recording
had 81.13% true-information freshness over `[60,479)` across all eligible
transmitters. Its one selected tracking source was fresh in 84.01% of
samples. An 80 s `LowLoadResearch` smoke run at seed set 4 sampled all 101
vessels. The configured research window is 600 s of warm-up, 1,800 s of
measurement, and 1 s of outcome drain. The long replications were not run.

`LowLoadFingerprint`, run 0, passed all three debug fingerprint comparisons
at 120 s. The test added three new entries for `tplx`, `~tND`, and `~tNl`.
All 4,185 existing fingerprint entries retained their values.

Four release `LowLoad` runs used seed set 0, 480 simulated seconds,
the same logical CPU, and alternating pair order. The minimal runs
kept the scalar and vector settings and disabled the CSV observer.
All 306 RF start, admission and delivery counts and all 1,928 vector
time–value series matched. The CSV added 2,025,584 bytes per detailed run.

| Pair | Recording | Wall time (s) | User + system CPU (s) | Peak RSS (KiB) | Result files (bytes) |
| --- | --- | ---: | ---: | ---: | ---: |
| 1 | Minimal | 34.32 | 34.19 | 201708 | 24414077 |
| 1 | Detailed | 30.55 | 30.31 | 201684 | 26440278 |
| 2 | Detailed | 28.93 | 28.81 | 199456 | 26440278 |
| 2 | Minimal | 33.61 | 33.60 | 201588 | 24414077 |

Detailed wall times were lower in this sample. The four timings quantify
observed resource use. Recorder-specific CPU cost remains unresolved.

After adding the fleet-size iteration, `HighLoad` run 0 matched all 6,596
recorded rows from the earlier 501-vessel run through the 80 s control cutoff.
Run 1 used seed set 0, with 750 Class A vessels and one Class B SO vessel.
The 900 s wall limit stopped the 720 s workload at 216.051 simulated
seconds. The highest sampled RSS was 620.457 MiB. Its partial observation
file has no completion marker and supplies no full-window estimate.

The broader campaigns on the published implementation were stopped after
fingerprint and statistical cases encountered disabled VoIP and lwIP
modules, the chart run encountered a disabled Z3 module, and the workspace
filesystem ran low on space. The pinned statistical repository lacked
stored results for five AIS examples. Those cases and the incomplete
campaigns provide no passing project-wide verdict.

An isolated release build with the optional features enabled completed
the VoIP, lwIP and Z3 startup probes. Against statistical reference
`97690fa6464c9db13af033020d64a48d2ef8aa61`, the three VoIP and three lwIP
statistical comparisons that had failed to initialize all passed.
Both SAT showcase charts passed at media reference
`011b84ec1030adb77da7ae190525d47f6290e671` after the Eager and SAT simulations
completed at 0.2 s each.
The optional-feature debug build passed the 17 VoIP and lwIP fingerprint
cases that previously failed to initialize. `LowLoadFingerprint` and
`AisTrackingObservation_1` also passed on that build.

Follow-up logs and result files are in
`/opt/workspace-opt/inet-ais-comparison.9hVGyU/evidence`.

## RATDMA and Message 8

The implementation was verified against the AIS tree based on
`9d2e05b801080d17ecd0368a27a19eb72ba04579`. The two seed-1 RATDMA radio
cases ran against the original access code and the changed MAC. The
original MAC supplemented the retained set with slot 4955 and sent in
that slot. After a successful reuse at 4951 it also considered slot 7200.
The changed MAC used an original free candidate in the first case and
excluded 7200 while allowing the expiry slot 7201 in the second.

| Selection | Observed result |
|---|---|
| INET builds | Debug and release passed. |
| AIS protocol files | 43 passed in debug on the follow-up run. Includes eight RATDMA radio variants and nine Message 8 arbitration variants, in addition to the codec, state, allowance and multi-slot tests. |
| `BinaryBroadcast`, seed set 1, 155 s | Class A, Class B SO and shore requests all committed. Bound receivers decoded the application bytes from MMSIs 244001001, 244001002 and 1234500 on 161.975 MHz. |
| AIS fork statistical selections, run 0, release | Five passed against statistics revision `05a1623861b470dda80d246050c63d80f242fac0`. |
| `LowLoadFingerprint`, run 0, 120 s, debug | All three fingerprints match after accepting the event fingerprint `6780-3c68/tplx` in place of `71d1-7617/tplx`. |

The only parameter changed in the fingerprint control was the medium's maximum
transmission duration. With the former 54 ms limit, the same working tree
reproduced `71d1-7617/tplx`. With 134 ms, the medium can retain transmissions
long enough for five-slot reception. `RadioMedium` also adds that limit to
the latest arrival end time when scheduling interference-cache cleanup,
which changes the event fingerprint.
The one-entry update was authorized on 2026-12-08 after review
of the exact values and the medium-duration control. The comparison used
the same configuration, run, mode and 120 s limit as the stored entry.

The follow-up debug build used an isolated checkout of
`e66082bb26` with `Ais`, `AisExamples`, `AisShowcases` and `AisTests`
disabled. The makefile excluded the AIS source directories and the resulting
library exported no AIS socket, RATDMA state or Message 8 symbols.

The follow-up protocol selection adds the deadline, interruption and
reservation cases to the AIS suite. The test stimuli use seed set 1. The
deadline stimulus varies the request by one tick, and the shore comparison
uses matched startup or restart timing with and without the reservation.

The AIS protocol selector was `-w '^tests/protocol/ais$' -f 'M13716Ais.*\.test$'`
with `opp_run_protocol_tests --load . -p inet -m debug --no-build`.
The fingerprint selector was `-w '^showcases/ais/trafficdensity$'
-c '^LowLoadFingerprint$' -r 0` with
`opp_run_fingerprint_tests --load . -p inet -m debug --no-build`.
The statistical run used `opp_run_statistical_tests --load . -p inet -m release
--no-build -w '^examples/ais$' -i '^omnetpp\.ini$'
-c '^(ChartedMixedFleet|CongestedHarbor|GmskReception|MixedFleet|ShoreControl)$' -r 0`.

The [RATDMA fixtures](../../../../../tests/protocol/ais/ratdma-candidate-maintenance.md)
and [Message 8 service fixtures](../../../../../tests/protocol/ais/binary8-application-reception.md)
describe the checks exercised.

## First AIS statistical references

The companion statistics branch records `ChartedMixedFleet`,
`CongestedHarbor` with two vessels, `GmskReception`, `MixedFleet`, and
`ShoreControl`. All use release run 0, seed set 1 and 480 simulated seconds.
All five statistical comparisons passed. A separate release run reproduced
all 4,359 scalar rows after the same result conversion. The companion
commit adds five files and preserves the existing references.

A clean worktree at source commit `798bac698b` built in release and ran
the [fork-only verification procedure](../../../../../plan/done/ais-maritime-validation.md#verify-the-ais-statistical-references-on-the-fork).
The resolver replayed statistics pin `e068bd3355` onto the source branch's
baseline as `05a1623861`. The five checked-out files matched the published
files byte for byte, and both the baseline gate and all five comparisons
passed. The logs are in `/opt/workspace-opt/inet-ais-fork-validation.RV1zWJ`.

## Multi-slot Message 8 and reserved access

The implementation was built in debug and release on the AIS worktree based
on `e30ab05435575ce236292f899bf6b10bf91c8f64`. It sizes each application
transmission by the stuffed frame and uses one RF burst. The optional
`preferReservedBroadcastAccess` parameter enables advertised FATDMA on
shore and an ITDMA announcement in an existing mobile position-report slot.

| Selection | Observed result |
|---|---|
| Debug and release builds | Both passed with the AIS model enabled. |
| AIS protocol files, debug | All 46 passed, including 16 multi-slot RATDMA, 20 shore FATDMA and 23 mobile ITDMA scenario runs in the three new fixtures. |
| Isolated AIS-disabled debug build | The makefile excluded the AIS source trees and the library exported no `inet::ais` symbols. |
| `LowLoadFingerprint`, debug run 0, 120 s | Three comparisons passed against the existing expectations. |
| Five AIS example statistical selections, release run 0, 480 s each | All passed against statistics revision `05a1623861b470dda80d246050c63d80f242fac0`. |
| `BinaryBroadcast`, debug run 0, 155 s | All 558 scalar, statistic and field rows and all 603 vector definitions and samples match the pinned parent. |
| `BinaryBroadcastRatdma`, `BinaryBroadcastFatdma`, `BinaryBroadcastItdma`, debug run 0, seed set 1 | Each configuration submitted one application RF burst and delivered its payload. The measured RF times and decoded reservation fields are in the [examples README](../../../../../examples/ais/README.md). |
| FATDMA legacy timing, seed set 1 | Each matched enabled/default-off pair produced the same 36 Message 4/20 submissions with identical absolute slots, frequencies and order. |
| ITDMA legacy timing, seed set 1 | The matched Class A and Class B SO controls preserved the next legacy planning time. The immediately following previously advertised opportunities were used in both controls, at 10 and 20 s after the Class A carrier and 30 s after the Class B SO carrier. |
| M02 immediate parent `641be92111`, debug, seed set 1 | All 16 cases reached the first multi-slot request and received `AIS_FRAME_TOO_LONG`. The two allowance cases first completed their single-slot preloads. |
| M03 immediate parent `1f0b090f75`, debug, seed set 1 | Six of 20 cases passed on both revisions. The other 14 reached the parent's length refusal before the new FATDMA behavior. |
| M04 immediate parent `f08da6e74f`, debug, seed set 1 | Seven of 23 cases passed on both revisions. In the other 16, the parent reached the ITDMA assertion with an ordinary SOTDMA report at the planned slot. |
| Standalone stages, debug | Eight selected files passed at M02, nine at M03 and five at M04. Each selection includes the complete new fixture for its stage. |

Use the fingerprint and statistical selectors from the preceding section.
The AIS protocol suite used `-w '^tests/protocol/ais$'
-f 'M13716Ais.*\.test$'` with `opp_run_protocol_tests --load . -p inet
-m debug --no-build`. See the [RATDMA](../../../../../tests/protocol/ais/binary8-multislot-ratdma.md),
[FATDMA](../../../../../tests/protocol/ais/binary8-fatdma.md) and
[ITDMA](../../../../../tests/protocol/ais/binary8-itdma.md) fixtures for the
seeded stimuli, observed slots, decoded fields and access outcomes.

The matched single-slot example uses the unmodified `BinaryBroadcast`
configuration. The full protocol selection is recorded in
`complete-protocol.log` and `complete-protocol.json`. The final ITDMA
fixture rerun is recorded in `final-itdma.log` and `final-itdma.json`.
The same directory contains the baseline comparisons, parent control,
disabled build checks and raw matched example results. Artifacts are in
`/opt/workspace-opt/inet-ais-multislot-verification.K7K5Ko`.
The `parent-all-runs/summary.json` file indexes all 59 individual parent
executions and their outcomes. The `fatdma-legacy` and `itdma-legacy`
directories contain the matched wire and timing traces. The standalone
stage builds and protocol results are under
`/opt/workspace-opt/inet-ais-multislot-series.4PBTRK`.

The source seal and scoped architecture checks passed. The repository-wide
interface check reported the same 16 violations on the pinned parent and
the implementation worktree.

## AIS plan acceptance follow-up

The follow-up starts from `efae686b6d`. The expanded Class A synchronization
fixture reproduced incorrect source selection and semaphore reporting cadence
on the old implementation. The MAC now gives a qualified base relay priority
over a mobile semaphore, applies Class A eligibility to mobile-semaphore
elections, and restores ordinary reporting after the qualification hold.
The source-equivalent pre-change control passed ten of seventeen runs.
The corrected fixture passed all seventeen. The separate course-change
fixture brought the first supplemental Message 3 from 8.547 s to 0.653 s
after a qualifying turn in the matched seed-0 scenario.
[Synchronization evidence](../../../../../tests/protocol/ais/synchronization-source-transitions.md) ·
[Class A reporting evidence](../../../../../tests/protocol/ais/class-a-reporting.md)

The shore cadence fixture exposed a skipped Message 4 after release of
the semaphore cadence. The old planner chose Message 20 because its nominal
due time was earlier. Its actual reservation slot was at 310.106666666667 s,
after the fixed Message 4 opportunity at 310 s. The revised scheduler
dispatches the earlier fixed opportunity and restores the Message 4 there.
[Shore synchronization evidence](../../../../../tests/protocol/ais/shore-fixed-access.md)

The Message 8 follow-up exercises the socket through normal MAC gates,
over-the-air receive opt-in, FIFO ordering, lifecycle interruption and
restart. Matched RF cases check the Class A and Class B SO candidate
policy and expired shore advertisements. The 112-bit frame fixture also
checks the legacy 512-bit ceiling with a heavily stuffed Message 5.
[Application reception and lifecycle](../../../../../tests/protocol/ais/binary8-application-reception.md) ·
[Class B SO access](../../../../../tests/protocol/ais/binary8-class-b-so-access.md) ·
[Shore access](../../../../../tests/protocol/ais/binary8-shore-access.md)

| Selection | Observed result |
|---|---|
| INET builds | Debug and release passed. |
| AIS protocol files, debug | 56 passed in the full AIS selection. |
| AIS module tests, debug | Two passed, covering application association and invalid reservation configuration. |
| AIS-disabled debug build | `Ais`, `AisExamples`, `AisShowcases` and `AisTests` were disabled in an isolated worktree. The build passed and the resulting library exported no `inet::ais::` symbols. |
| `BinaryBroadcast`, debug run 0, seed set 1, 155 s | Class A, Class B SO and shore requests all committed. Bound receivers decoded the application bytes from all three senders on 161.975 MHz. |
| Multi-slot broadcast examples, debug run 0, seed set 1 | Each request committed and was decoded. The RATDMA, FATDMA and ITDMA submission times were 132.160000 s, 121.653333 s and 4627.813333 s respectively, matching the [example record](../../../../../examples/ais/README.md). |

The three fingerprints and five statistical comparisons matched the recorded
expectations with the synchronization and course corrections alone. Adding
the shore scheduling fix moved every selected expectation. The fingerprint
run is `LowLoadFingerprint`, debug run 0, 120 s.

| Ingredient | Recorded | Observed |
|---|---|---|
| `tplx` | `6780-3c68` | `d6bc-4520` |
| `~tNl` | `40db-be08` | `c81e-e291` |
| `~tND` | `fcd7-f64b` | `da40-8c7a` |

The statistical comparisons use release run 0, seed set 1, 480 s and
statistics revision `05a1623861b470dda80d246050c63d80f242fac0`.
The counts below refer to compared rows. The comparison also records
rows introduced or removed by the change.

| Configuration | Changed rows | Shore reports before → after |
|---|---:|---:|
| `ChartedMixedFleet` | 106 | 68 → 77 |
| `CongestedHarbor` | 72 | 68 → 77 |
| `GmskReception` | 106 | 68 → 77 |
| `MixedFleet` | 106 | 68 → 77 |
| `ShoreControl` | 101 | 70 → 79 |

The user approved replacing these three fingerprint entries and five
statistical references on 2026-12-08. The scoped updaters regenerated the
values above under the [baseline procedure](../../../guide/change-a-baseline.md).
The fingerprint changes are in `tests/fingerprint/store.json`, and the
five scalar files are in the local `statistics/examples/ais/` checkout.
The verification reruns passed all three fingerprint comparisons and all
five statistical comparisons. The rerun logs and JSON reports are in
`/tmp/inet-ais-approved-verify-*`.

Use the protocol, fingerprint and statistical selectors from the
[RATDMA and Message 8 section](#ratdma-and-message-8). The module selection
used `opp_run_module_tests --load . -p inet -m debug --no-build -f '(AisSocketAssociation|AisShoreReservationInvalid)_1\.test$'`.
The runner verdicts and JSON reports are in `/tmp/inet-ais-closeout-*`.
The feature-isolation run is in
`/opt/workspace-opt/inet-ais-closeout-disabled.LkIg1V`.

## Autonomous reporting interval migration

Starting from `5fd799cf50`, the shared Class A and Class B SO scheduler
changes a sustained SOTDMA reporting rate from the next allocated
opportunity. It carries the associated nominal slot into the new
selection intervals, spaced by twice the nominal increment on each
channel. It retains suitable allocations, advertises new ones with
ITDMA keep, and sends zero-timeout, zero-offset SOTDMA releases for
obsolete slots. The scheduler continues using the migrated reservations
after returning to steady operation. A change to low-rate ITDMA drains
the previous SOTDMA allocations.

The four matched RF runs check Class A and Class B SO speed decreases,
a Class B SO congestion transition and return to uncongested cadence,
and Class B SO's transition to 180-second ITDMA. The parent reached the
migration assertions in all four cases without the required wire
sequence. The current build passed all four. An independent receiver
control decoded an ITDMA keep allocation followed by a zero-offset
release. The parent used AIS 2 slot 9046 while the new receiver used the
released slot 9009. The original SOTDMA-only control used 9009 in both
builds. [Migration fixture and exact slot traces](../../../../../tests/protocol/ais/autonomous-reservation-migration.md) ·
[Receiver slot-release fixture](../../../../../tests/protocol/ais/M13716AisSlotRelease.test)

The scoped verification used the same protocol, fingerprint, statistical
and module selectors as the preceding acceptance sections. All 57 AIS
protocol files passed in debug. The three `LowLoadFingerprint` comparisons
passed in debug run 0 over 120 s. The five release statistical comparisons
passed at run 0 over 480 s. The runner
reported the local statistics checkout at `05a1623861`, while the
resolved reference is `cb19594a16`. All five scalar files used by the
runner matched their resolved-reference blobs byte for byte.

Debug and release builds passed. A separate debug build disabled
`Ais`, `AisExamples`, `AisShowcases` and `AisTests` and exported no
`inet::ais::` symbols. Both scoped module tests passed. The runner
reports are in `/tmp/inet-ais-migration-close-*` and the disabled build
is in `/opt/workspace-opt/inet-ais-migration-disabled.pUpoyC`.

## First references for the maritime examples

The combined maritime release build recorded run 0 at each configuration's
declared seed and duration. The 43 new references cover five AIS examples,
32 AIS showcase configurations, and six maritime propagation cases split
between the showcase and the analytical validation scenario.

The direct checks covered Message 8 payloads, NMEA decoding, received power,
vessel mobility, decoded report counts and completed fleet observations.
Independent statistical comparisons passed for 42 configurations.
`HighLoadResearch` ran for 2,401 s. With a 600 s warm-up and a one-second
drain, the shore decoded 13,452 of 85,147 eligible reports, compared with
11,476 of 17,263 in `LowLoadResearch`.
