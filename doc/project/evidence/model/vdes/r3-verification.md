# Satellite VDES research workloads

The examples use seed set 1. `VdeSatAccess` runs for 190 seconds. The assigned, shared-band and integrated cases run for 240 seconds. The satellite follows the same prescribed ECEF track through the examples. The integrated comparison uses three vessels and one shore station. Its matched control retains AIS, ASM, discovery, geometry and the seed, with all three VDE application send times disabled.

## Application and RF results

The byte counts include VDE application submissions only. Each enabled submission names one application recipient. Delivery delay ends at the first correct receive indication. Access delay ends at first application-data RF and excludes the preceding protocol messages. The RF grant count includes all actual #12 bursts. Fragment retries count actual repeat transmissions, independent of grant or paging repetitions.

| Configuration | VDE offered and delivered bytes | Delivered/submitted | First-data access delays (s) | Delivery delays (s) | Goodput (bit/s) | Satellite grants | Satellite fragment retries |
|---|---:|---:|---|---|---:|---:|---:|
| VdeSatAccess | 16 / 16 | 2 / 2 | 12.800, 16.398 | 12.927, 16.792 | 0.67 | 0 | 0 |
| VdeSatDataTransfer | 3,700 / 3,700 | 2 / 2 | 30.400, 38.798 | 30.954, 101.192 | 123.33 | 5 | 0 |
| TerrestrialSatelliteSharing | 1,814 / 1,814 | 3 / 3 | 13.200, 25.598, 0.107 | 13.327, 27.992, 0.133 | 60.47 | 1 | 0 |
| IntegratedVdes with data | 1,814 / 1,814 | 3 / 3 | 6.400, 39.798, 0.707 | 6.527, 82.992, 0.733 | 60.47 | 3 | 1 |
| IntegratedVdes control | 0 / 0 | 0 / 0 | — | — | 0 | 0 | 0 |

Both acknowledged requests in each satellite-only case succeeded. In each shared or integrated data case the two acknowledged satellite requests succeeded and the unacknowledged terrestrial request completed at RF end. There were no censored requests in these sampled runs.

In the pair-A allocated run, the ship transmitted #20 at 76.800 seconds and received #12 at 81.992 seconds. The uplink's first data RF followed at 94.400 seconds. For the downlink, paging started at 122.398 seconds and #21 began RF at 136.800 seconds. The first grant reached RF at 141.598 seconds and the first downlink data followed at 144.798 seconds.

At vessel 1's satellite receivers, the union of same-band arrival intervals during the integrated data run was 11.750 seconds on pair A and 4.784 seconds on pair C. The control recorded 9.792 seconds on pair A. The shared-band example recorded 8.617 seconds on pair A and 2.392 seconds on pair C. Intervals were clipped to the observation window and deduplicated by transmission ID.

The integrated data and control cases each recorded 93 AIS reports transmitted, including 54 from the three ships. Shore received 52 reports with data enabled and 51 in the control. Both runs retained the ASM send and recorded zero late-priority conflicts. These are observations from one seed.

## Scalability

Every case runs to 130 simulation seconds with one offered short message and scalar recording enabled. The churn cases stop vessel 1 at 75 seconds and restart it at 87 seconds. The table uses release artifacts on an Intel Core i7-4790 host with eight logical CPUs. Wall time includes launcher and network setup under concurrent verification load. Peak RSS is from GNU time. The event and FES counts are the final Cmdenv counters.

| Vessels | Churn | Events | Final scheduled events | Wall time (s) | Peak RSS (MiB) |
|---:|---|---:|---:|---:|---:|
| 10 | No | 3,083 | 13 | 1.12 | 109.7 |
| 10 | Yes | 3,066 | 13 | 1.27 | 109.8 |
| 100 | No | 18,293 | 103 | 3.66 | 138.5 |
| 100 | Yes | 18,276 | 103 | 3.39 | 138.5 |
| 1,000 | No | 170,393 | 1,003 | 56.73 | 433.2 |
| 1,000 | Yes | 170,376 | 1,003 | 55.08 | 431.8 |

These are bounded populations with one short submission per run. They measure discovery and stop/restart overhead as well as that short transfer. The 1,000-vessel cases finish with 51,018 messages present and 1,003 scheduled. Long-running per-peer or session-state growth requires a separate workload.

## PHY assumptions

The mode arithmetic comes from the decoded information sizes and symbol counts in Tables 9–11. The verification fixtures check exact packet content and RF duration separately.

| Link ID | Information bytes | Reserved slots | RF duration (s) |
|---:|---:|---:|---:|
| 20 | 12 | 5 | 263 / 2100 |
| 21 | 92 | 1 | 627 / 33600 |
| 25 | 597 | 90 | 10046 / 4200 |
| 28 | 2,640 | 90 | 86112 / 36000 |
| 32 | 39 | 15 | 1645 / 4200 |

Pair A uses 50 kHz bands. Pair C uses 100 kHz on downlink and 50 kHz on uplink. Reception uses a functional 6 dB mean-SNIR threshold. The paired interference fixture checks modeled exact-band loss and recovery. Calibration for maritime error rates and partial-band interference remains outside these measurements.

## Reproduction

```sh
cd examples/vdes
inet --debug -u Cmdenv -f omnetpp.ini -c VdeSatAccess -r 0
inet --debug -u Cmdenv -f omnetpp.ini -c VdeSatDataTransfer -r 0
inet --debug -u Cmdenv -f omnetpp.ini -c TerrestrialSatelliteSharing -r 0
inet --debug -u Cmdenv -f omnetpp.ini -c IntegratedVdes -r 0,1
inet -u Cmdenv -f omnetpp.ini -c VdesScalability -r 0,1,2,3,4,5
```

The logs record the message type, pair, Link ID and end of admitted satellite RF, followed by the session and fragment index for allocated data. Application logs contain submission, delivery and completion. Radio reception logs contain transmission IDs and actual arrival intervals. AIS report counts and late conflicts are recorded in scalars.

## Verification scope

The earlier R1 and R2 example configurations were rerun with the satellite implementation in the same model tree. `Vdes` depends on `Ais`, and the examples and protocol suites have separate dependent feature entries. The feature-off matrix uses isolated checkouts.

| OMNeT++ 6.5 build | Features | Verified result |
|---|---|---|
| Debug | AIS and VDES enabled | 155 of 155 protocol test files passed in 148.930 s. |
| Release | AIS and VDES enabled | 155 of 155 protocol test files passed in 155.527 s. |
| Debug, isolated | AIS enabled and VDES disabled | 57 of 57 AIS protocol test files passed in 86.777 s. The library exports AIS MAC symbols and excludes the ASM, VDE-TER and VDE-SAT MACs. |
| Debug, isolated | AIS and VDES disabled | Empty-network smoke run completed. The library excludes the AIS, ASM, VDE-TER and VDE-SAT MACs. |

The counts are test files. The co-site file includes all 16 service pairs under both isolation policies. The first debug attempt overlapped edits to a shared test header and encountered two compiler errors. The recorded debug and release runs used the completed fixtures.

The enabled suites used `opp_run_protocol_tests --load . -p inet --no-build -w '^tests/protocol/(vdes|ais)$'` with `-m debug` and `-m release`. The AIS-only build used the same command in debug with `-w '^tests/protocol/ais$'`. The feature-off snapshots used C21b, the final protocol implementation commit.

The source seal and commit gates passed. Scoped VDES documentation links resolved. The repository-wide documentation check reports missing standards files in other areas of the checkout. The namespace and file-stem candidates are recorded as open in the [naming ledger](../../../audit/naming-exceptions.md). The historical NED parameter scan flags the C2 read of `vdesEquipment`. C2 tests `hasPar` before that read, and C4 introduces the optional node parameter.

Individual protocol fixtures and unverified variants are tracked in the [assigned satellite sessions evidence](../../../../../tests/protocol/vdes/vde-sat-sessions.md), [shore coordination evidence](../../../../../tests/protocol/vdes/vde-ter-shore-coordination.md) and [shared resource evidence](../../../../../tests/protocol/vdes/vdes-sharing.md).

Earlier open cases are documented with the [AIS and ASM integration evidence](../../../../../tests/protocol/vdes/ais-asm-coexistence.md), [ASM scheduling and delivery evidence](../../../../../tests/protocol/vdes/asm-mitdma.md) and [terrestrial access and session evidence](../../../../../tests/protocol/vdes/vde-ter-rac.md).

## First statistical references

The combined maritime release build recorded run 0 with seed set 1 for
13 example and five showcase configurations. All 18 passed fresh
statistical comparisons against their first references. Live application
logs independently confirmed the configured payload deliveries and request
outcomes, including the interrupted controlled upload and successful
autonomous follow-up in the terrestrial coverage case.
