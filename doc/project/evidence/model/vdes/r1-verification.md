# R1 AIS and ASM verification

> **Kind:** measurement · **Status:** snapshot 2026-12-09 · **Seal:** none · **Owns:** — · **Stands on:** [coverage.md](coverage.md)

The examples ran in OMNeT++ 6.5 debug with signal checking enabled, seed 1 and a 190 s time limit. The compared application payload was `HARBOR` (hex `484152424f52`). The ASM and AIS applications were instantiated at the same stations in both variants. Only the selected application's source send timer was active. All offered messages reached actual sender RF in both pairs.

| Configuration and run | Shore deliveries / vessel offers | Shore bytes | Median / maximum delay (ms) | AIS non-Message-8 admissions | Late AIS conflicts |
|---|---:|---:|---:|---:|---:|
| AisAsmOffloading 0, AIS | 1 / 1 | 6 | 204.17 / 204.17 | 69 | 0 |
| AisAsmOffloading 1, ASM | 1 / 1 | 6 | 159.17 / 159.17 | 69 | 0 |
| CongestedHarbor 0, AIS | 10 / 12 | 60 | 280.06 / 595.86 | 186 | 0 |
| CongestedHarbor 1, ASM | 12 / 12 | 72 | 307.52 / 947.52 | 185 | 0 |

Delay is the difference between the source application's submission and the shore application's matching receive log, keyed by source MMSI. AIS admission counts come from `reportsTransmitted:count` minus the successful local Message 8 submissions. They include the event at the time limit. The one-admission difference belongs to ship 9. The conflict counters attribute no late AIS denial to either run. The reason for the difference in AIS admission counts and for the two absent shore application indications was not established.

| Configuration and run | ASM1 161.950 MHz | AIS1 161.975 MHz | ASM2 162.000 MHz | AIS2 162.025 MHz |
|---|---:|---:|---:|---:|
| AsmBroadcast 0 | 0.129167 s | 1.005833 s | 0.025833 s | 0.890000 s |
| AisAsmOffloading 0 | 0 s | 0.852292 s | 0 s | 0.719687 s |
| AisAsmOffloading 1 | 0.025833 s | 0.834792 s | 0 s | 0.719687 s |
| CongestedHarbor 0 | 0 s | 2.561667 s | 0 s | 1.962292 s |
| CongestedHarbor 1 | 0.310000 s | 2.368437 s | 0 s | 1.937812 s |

Channel occupancy is the union of actual RF transmit intervals by center frequency, clipped to `[0, 190 s)`. To reproduce the extraction, run each example with `--'*.radioMedium.cmdenv-log-level'=debug`. In the logs, index `Receiving GenericTransmission` start/end times by transmission ID and join them to `Reception started` center frequencies. Check the distinct ID count against the medium's sending lines in the observation interval. Count late conflicts from `latePriorityConflicts:count` in the scalar results. All runs are kept. These single-seed application observations describe this threshold-receiver scenario.

In the mixed `AsmBroadcast` run, shore received the ship's `HARBOR` and the ship received shore's `FIXED SHORE` (hex `46495845442053484f5245`) at 137.092505 s. The normal Cmdenv run exposed the missing NED declaration for the AIS base-station observation signal. Declaring it restored the mixed run with signal checking still enabled.

The controlled adversarial overlap fixture is [documented with the MITDMA tests](../../../../../tests/protocol/vdes/asm-mitdma.md). Scope and remaining variant coverage are recorded in the associated protocol fixtures.

## Builds and feature isolation

- OMNeT++ 6.5 debug and release builds completed. The scope was 57 AIS and 29 VDES protocol test files in each mode. All 86 passed in each mode. The initial release run exposed two existing AIS fixture insertions guarded by `ASSERT`. Moving those insertions into checked normal control flow restored both release cases without changing INET model code or test expectations.
- An isolated worktree with `Vdes`, `VdesExamples` and `VdesTests` disabled retained `Ais`, `AisExamples` and `AisTests`. All 57 AIS debug protocol test files passed. The standalone `examples/ais` `MixedFleet` configuration completed 480 s.

The pass counts report test files. The individual fixture reports identify additional parameter runs and unfinished scenario variants.
