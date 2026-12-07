# Terrestrial AIS verification

> **Kind:** measurement · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [AIS plan](../../../../../plan/pending/ais.md), [Coverage](coverage.md)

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
