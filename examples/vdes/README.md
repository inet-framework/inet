# Maritime VDES examples

Run the examples from this directory after building INET with the `Vdes` and `VdesExamples` features enabled.

```sh
inet --debug -u Cmdenv -f omnetpp.ini -c AsmBroadcast -r 0
inet --debug -u Cmdenv -f omnetpp.ini -c AisAsmOffloading -r 0,1
inet --debug -u Cmdenv -f omnetpp.ini -c CongestedHarbor -r 0,1
```

`AsmBroadcast` runs a Class A legacy vessel alongside integrated ships. One ship sends an autonomous ASM broadcast to shore. Shore advertises a fixed ASM slot and sends its own broadcast in that slot.

`AisAsmOffloading` sends the same six-byte broadcast from one vessel over AIS Message 8 in run 0 and ASM Message 2 in run 1. `CongestedHarbor` repeats the comparison with 12 vessels offering one broadcast each in a 275 ms interval. Each pair keeps its station types, locations, seed, application modules and observation window. The application receive logs show the source and decoded bytes.

The [verification record](../../doc/project/evidence/model/vdes/r1-verification.md) gives the measured delays, received bytes and occupied time in the selected runs.

| Terrestrial configuration | Exchange |
|---|---|
| `VdeTerControlled` | Addressed uplink and downlink on the advertised duplex map, with AIS and ASM traffic in the same fleet. |
| `VdeTerAutonomous` | An allocated peer segment and a short acknowledged message on the default upper leg. |
| `VdeTerCoverageTransition` | Shore bulletin expiry interrupts an active uplink. A subsequent peer segment uses autonomous resources. |
| `VdeTerRateAdaptation` | Both directions use decoded Link ID recommendations and future assignments to change modes. |

Use the configuration name with the command above and run 0. The TER examples use seed set 1 and run for 190 seconds.

| Satellite configuration | Exchange |
|---|---|
| `VdeSatAccess` | Pair-A discovery and acknowledged short messages in both directions. |
| `VdeSatDataTransfer` | Addressed unsigned segments on pair A. |
| `TerrestrialSatelliteSharing` | Pair-C mode-28 data and acknowledgment with terrestrial service from shore. |
| `IntegratedVdes` | AIS, ASM and both VDE services in one workload. Run 0 offers VDE traffic and run 1 is the matched control. |
| `VdesScalability` | Populations of 10, 100 and 1,000 vessels with and without a single stop/restart. Run numbers 0–5 cover the six combinations. |

The satellite scenarios use ECEF positions and a prescribed track. The [R3 verification record](../../doc/project/evidence/model/vdes/r3-verification.md) gives the measured workloads, model assumptions and verification scope.
