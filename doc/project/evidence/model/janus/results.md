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

The [access reviewer document](../../../../../tests/protocol/janus/access.md) lists the fixtures and their limits. The focused suite does not exhaust every scenario from the implementation plan. Examples provide illustrative traffic and power settings. The results are not a calibration or standards certification.
