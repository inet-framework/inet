# JANUS verification results

> **Kind:** measurement · **Status:** current · **Seal:** none · **Owns:** — · **Stands on:** [JANUS coverage](coverage.md)

## Focused verification

The base was `798bac698bd269529a739211c46895a9f713c741`. Both debug and release libraries built using the local OMNeT++ 6.5.0 toolchain. The focused cases use the debug library and the repository-root working directory. Load the OMNeT++, INET and opp_repl environments first.

```sh
make -j6 MODE=debug
make -j6 MODE=release
opp_run_unit_tests --load . -p inet -m debug --no-build \
  -f '(AcousticPathLoss|JanusBaselineFormat|JanusIntervals|JanusContentionProbability)_1\.test$'
opp_run_module_tests --load . -p inet -m debug --no-build \
  -f '(AcousticMedium|JanusNode|JanusMacDestruction)_1\.test$'
opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/janus$'
```

| Selection | Observed result |
| --- | --- |
| Four unit tests | All pass. Analytical loss/inversion, baseline packing and CRC, all 256 interval lookups and contention probabilities. |
| Three module tests | All pass. Five acoustic medium configurations, application and node delivery at 150 m, and destruction with an owned packet and scheduled observation. |
| Two protocol test files | Both pass. The format case inspects the registered packet path. The access fixture executes 25 runs covering timing, band, energy overlap, first-attempt arbitration, half duplex, CRC and PHY rejection, guard, contention, and scheduling. The added cases pin reservation expiry and overlap, emergency departure during a reservation, sensitivity and SNIR boundaries, and combined sub-threshold interference. |

The independent reference toolkit produced `3201020000000026` and matched all 256 printed intervals. The [format reviewer document](../../../../../tests/protocol/janus/baseline-format.md) records its version, revision and comparison.

At run 0, seed-set 0 and 30 s, the PointToPoint and MobileNodes listeners each received six valid baselines. The Contention listener received eight. The observed counts were the same in debug and release. An additional MobileNodes trace put the first two departures at 2.2 s and 7.2 s and the corresponding arrivals at 2.3 s and 7.4 s. A Contention control started both senders at zero. Both departed at 2.2 s, both arrived at 2.3 s, and the listener attempted the first signal without a successful delivery. [Example configurations](../../../../../examples/janus/omnetpp.ini)

All three smoke conditions and five stored fingerprints passed. The fingerprint run explicitly selected `tplx` and `~tND`. Qtenv displayed Contention and reached 30 s. The pinned control and the JANUS build both passed the two dimensional unit tests, the queue-drop module test, and the two AIS GMSK reception and interference protocol files.

Release compilation passed in three isolated feature combinations: Acoustic with JANUS, AIS, and GenericRadio disabled, JANUS examples with AIS disabled, and AIS with both new features disabled. PointToPoint also completed in the isolated JANUS build.

The [access reviewer document](../../../../../tests/protocol/janus/access.md) lists the fixtures and their limits. Examples provide illustrative traffic and power settings. The [conformance record](conformance.md) describes the scope of the model claims.

## Follow-up verification

The added fixtures ran in debug mode from the repository root against the already-published model at `8642d6b175`. The two negative module fixtures expect and check the production error exit. Debug and release builds and all three focused test commands exited zero.

```sh
make -j6 MODE=debug
make -j6 MODE=release
opp_run_unit_tests --load . -p inet -m debug --no-build \
  -f '(AcousticPathLoss|JanusBaselineFormat|JanusIntervals|JanusContentionProbability)_1\.test$'
opp_run_module_tests --load . -p inet -m debug --no-build \
  -f '(AcousticMedium(DurationInvalid)?|JanusNode(InvalidApplication)?|JanusMacDestruction)_1\.test$'
opp_run_protocol_tests --load . -p inet -m debug --no-build \
  -w '^tests/protocol/janus$' --keep-output all
```

| Selection | Observed result |
| --- | --- |
| Four unit files | All pass. |
| Five module files | All pass. `AcousticMediumDurationInvalid_1` rejects a 1.2 s transmission under a 1.1 s limit. `JanusNodeInvalidApplication_1` checks eight invalid configurations covering field-width bounds and nonpositive send intervals. |
| Two protocol files | Both pass. The access fixture executes 36 runs. It adds checks for disjoint bands, an interrupted half-duplex reception, CRC-correct unsupported versions, foreign or missing protocol tags, the strict busy threshold, adjacent observation windows, restart after contention exhaustion, repeat expiry and the effect of a corrupted reservation on subsequent access. |

Generated test output is under `tests/unit/work`, `tests/module/work` and `tests/protocol/janus/work`. The [access reviewer document](../../../../../tests/protocol/janus/access.md) gives the per-run stimuli and RNG inputs. The [reference reproduction procedure](../../../../../tests/protocol/janus/baseline-format.md#reproduce-the-comparison) reproduced the baseline and all interval lookups using GCC 15.2.0 and Poppler 26.01.0.

The two AIS GMSK protocol controls passed again in debug mode with the suite filter `^tests/protocol/ais$` and the file filter `M13716AisGmsk(Reception|Interference)\.test$`. In release mode, the JANUS examples passed five fingerprint checks across three simulations at run 0 and 30 s. The fingerprint wrapper selected the example directory and each ingredient separately.

```sh
opp_run_fingerprint_tests --load . -p inet -m release --no-build \
  -w '^examples/janus$' --ingredients tplx --ingredients '~tND'
```

An unfiltered smoke selection for the example directory initially tried the shared `General` configuration, which has incomplete node coordinates. Declaring it abstract limited discovery to the named scenarios and preserved all five stored fingerprints. The combined example and showcase smoke selection passed all five discovered runs. All five named configurations also reached 30 s in release Cmdenv from the showcase directory at run 0.

```sh
opp_run_smoke_tests --load . -p inet -m release --no-build \
  -w '^(examples|showcases)/janus$'
```

## Integration gates

The fork's draft PR targets `inet-ais`. The integration previews below used the target at `0d0cd31df1`, whose merge base with JANUS was the pinned base `798bac698b`. The source and document seal checks passed. The architecture, naming and interface checks reported the same diagnostics on that target revision and the JANUS tree.

Official test-map selection was previewed in a clean checkout at `8642d6b175` using opp_repl `dbdfb41be`. For each kind, download the ancestor map with `_scripts/github/get-test-map.sh` and use its destination as the map directory.

```sh
opp_select_tests --load . -p inet --changes 0d0cd31df1...HEAD \
  --map "$test_map" --kind "$kind" --summary --ignore-environment -l INFO
```

| Kind | Published INET map revision | Entries in map | Preview |
| --- | --- | ---: | --- |
| Fingerprint | `908c7f07c` | 3,267 | All |
| Statistical | `908c7f07c` | 942 | All |
| Chart | `da17fbc97` | 236 | All |

Each preview selected all tests under rule R11 because `.oppfeatures` differs between the map revision and the pinned base. The map entry counts are catalog sizes. The previews did not report current candidate test counts. The preview ignored differences in OMNeT++, opp_repl and enabled features, and a Python version difference for the chart map. The full integration runs remain pending in a matching environment.

### Current AIS target

The release build passed in integration commit `7c459e9fb6937804de6b3d696a010a1f56c82dfc`, which merges published JANUS `c364255ccf` with AIS `43722ce8c8`. Five smoke cases and five stored JANUS fingerprints passed. Both JANUS protocol files and both AIS GMSK protocol controls passed. All five showcase configurations completed 30 s at run 0, and all three SVGs regenerated byte for byte. The baseline checkout resolved statistical revision `cb19594a16bae00794378512eecea308aded57b5` and chart revision `011b84ec1030adb77da7ae190525d47f6290e671`.

The five AIS statistical controls passed in release at run 0 and 480 s against the resolved pin. They exercised `ChartedMixedFleet`, `CongestedHarbor`, `GmskReception`, `MixedFleet` and `ShoreControl`.

The official-map previews were repeated with `--changes 43722ce8...HEAD` on the integration checkout and without `--ignore-environment`. The fingerprint and statistical maps were 99 commits before the target, and the chart map was 100 commits before it. All three again selected the full suite under R11 because `.oppfeatures` changed between the map and the target. No current-universe counts were reported.

The full suites were dispatched on that merge commit using a dedicated branch in the source fork. [Fingerprint run](https://github.com/mgonzalezlopezudc/inet/actions/runs/48277592018) · [Statistical run](https://github.com/mgonzalezlopezudc/inet/actions/runs/48277592084) · [Chart run](https://github.com/mgonzalezlopezudc/inet/actions/runs/48277591914)

### Matched PHY, queue and scheduling controls

The expanded JANUS protocol fixture passed all 40 scenarios in debug with `opp_run_protocol_tests --load . -p inet -m debug --no-build -w '^tests/protocol/janus$' --keep-output all` from the repository root. Runs 36–39 drive the existing production model from `c364255ccf`. They check that the same interferer ending 1 ns before the wanted arrival permits reception, early busy history allows direct access after the guard, a synchronous queue notification at TX commitment preserves FIFO and starts the next observation after RX returns, and a CRC-valid announcement with its schedule flag clear permits departure at the admission timestamp. [Stimuli and controls](../../../../../tests/protocol/janus/access.md)

Both protocol files also passed in release against the AIS integration tree. The same 40-run fixture was copied into the integration checkout and tested with the same command using `-m release`. The two reviewer sequence diagrams rendered in headless Firefox.

### Feature-off showcase discovery

The original feature definition left two showcase smoke configurations discoverable with `JanusExamples` disabled, even though their network was excluded. Registering both directories under `JanusExamples` makes the disabled smoke preview select zero JANUS configurations. With the feature re-enabled, all five example and showcase smoke cases passed in release in the integration checkout. The A/B check used `opp_featuretool disable JanusExamples` and the example-and-showcase smoke selector above with `--dry-run` for the disabled cases. A temporary project definition first limited INI discovery to the two JANUS directories. Repeating the check with the normal project definition gave the same 2, 0 and 5 case counts, with all five enabled cases passing.
