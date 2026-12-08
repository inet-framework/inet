# AIS maritime validation, tracking and propagation

**Plan:** `plan/done/ais-maritime-validation.md`

**Revision:** 7

**Repository:** `mgonzalezlopezudc/inet`

**Branch:** `inet-ais`

**Reviewed revision:** `4924f93513caafd913ab9e70142c247b7c9f058e`

**Commit group:** `ais-maritime-validation`

**Status:** Completed on the published `inet-ais` fork at `bcd062326e`.
The evidence ledger records the required implementation checks, the matched
900-second propagation comparison, and the five passing fork statistical
references. The [traffic-density showcase](../../showcases/ais/trafficdensity/doc/index.rst)
adds the five-seed load and geometry comparisons. The largest initial
workloads reached their wall-time limits, and the optional long research
campaign remains unexecuted.

Sealed-source modifications and changes to existing recorded expectations require their applicable approvals.

See the [verification record](../../doc/project/evidence/model/ais/results.md#maritime-validation-parent) for the local parent runs and implementation evidence.

---

# 1. Objective and scope

Extend the existing terrestrial AIS implementation to evaluate the relationship between maritime propagation, reception reliability, distributed channel access and observer-local vessel tracking.

```mermaid
flowchart LR
    P[Radio propagation] --> R[Reception]
    R --> S[Local slot knowledge]
    S --> A[Channel access and congestion]
    A --> R
    R --> I[Information freshness]
    I --> T[Vessel tracking accuracy]
```

| Phase | Objective |
|---|---|
| 0 | Reproducible baseline and targeted investigation |
| 1 | Observability, protocol verification and scalability |
| 2 | Vessel tracking, prediction and information freshness |
| 3 | Independent antenna geometry and maritime propagation |

Preserve existing terrestrial AIS station profiles, supported messages, receiver abstractions, access procedures and default configurations except where a separately justified protocol correction is required.

## 1.1. Technical references

| Reference | Application |
|---|---|
| ITU-R M.1371-6, February 2026 | AIS protocol behavior |
| ITU-R P.526-16, November 2025 | Smooth spherical-Earth diffraction |
| ITU-R P.525-5, November 2024 | Free-space attenuation |
| ITU-R P.527-6, September 2021 | Surface electrical properties |
| ITU-R P.834-9, December 2017 | Effective Earth radius |
| ITU-R Handbook on Earth-Space Propagation, 1996, §8.2.1.1 | Plane-surface complex reflection |

Use the pinned editions and cite exact clauses and equations beside normative or reference-model implementations under `QR-CMT-STANDARD`.

Distinguish standard requirements, physical approximations, experimental choices and executed verification evidence.

## 1.2. Deferred functionality

Do not implement:

- Additional AIS message families or station profiles.
- General-purpose AIS application sockets.
- Satellite AIS, VDES or NMEA interoperability.
- New GNSS, navigation sensor or clock models.
- Adjacent-channel interference.
- New fading models.
- Terrain, DEM or GIS infrastructure.
- Tropospheric ducting or sea-state-dependent models.
- Waveform-level radio simulation.
- General maritime environment or geographic-coordinate frameworks.
- Advanced tracking filters or data fusion.
- General spectrum monitoring or aggregate energy-detection statistics.

Existing fading and obstacle-loss components may be used in optional configurations without expanding the mandatory implementation scope.

---

# 2. Project compliance

Follow the authoritative project documents rather than duplicating their policies.

| Concern | Authoritative document |
|---|---|
| Planning | [write-an-implementation-plan.md](../../doc/project/guide/write-an-implementation-plan.md) |
| Contribution | [contribute-a-change.md](../../doc/project/guide/contribute-a-change.md) |
| Architecture | [architecture.md](../../doc/project/rule/architecture.md) |
| Minimal design | [quality.md](../../doc/project/rule/quality.md) |
| Testing | [testing.md](../../doc/project/rule/testing.md) |
| Commit series | [pull-request.md](../../doc/project/rule/pull-request.md) |
| Classification | [classification.md](../../doc/project/rule/classification.md) |
| Documentation | [documentation.md](../../doc/project/rule/documentation.md) |
| Release obligations | [release.md](../../doc/project/rule/release.md) |
| Sealing | [sealing.md](../../doc/project/rule/sealing.md) |
| Seal registry | [seal-list.md](../../doc/project/audit/seal-list.md) |
| Verification | [run-the-gates.md](../../doc/project/guide/run-the-gates.md) |
| Standards evidence | [derive-tests-from-a-standard.md](../../doc/project/guide/derive-tests-from-a-standard.md) |
| Result analysis | [analyze-simulation-results.md](../../doc/project/guide/analyze-simulation-results.md) |
| Baselines | [change-a-baseline.md](../../doc/project/guide/change-a-baseline.md) |

The current `PR-SERIES-PLAN` and `TR-PLAN-PROTOCOL` requirements apply independently of the draft planning approval process.

## 2.1. Restrictions

The recursively sealed `src/inet/common/packet/` subtree is outside the proposed modification scope. Recheck the seal registry before implementation.

Existing recorded expectations require separate explicit approval under `TR-BASELINE-DELIBERATE`. Follow the causal-commit, parent-verification and baseline-pin requirements.

Do not modify unrelated source, rename existing public parameters, introduce speculative interfaces or perform unrelated refactoring.

## 2.2. Commit and verification conventions

Each final commit must have one coherent purpose, build independently and pass its applicable tests.

The implementation commits referenced the plan at its original path:

```text
Plan: plan/pending/ais-maritime-validation.md
Change: <actual classification> | ais-maritime-validation
```

Determine the complete classification from the actual diff.

After compiled-source or generated-input changes, build a fresh matching INET library before verification.

```bash
make -j$(nproc) MODE=debug
```

For release-mode simulations, build the release library.

Use the current repository runner conventions. The existing AIS evidence uses:

```bash
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$'
```

For focused execution, append:

```bash
-f '<explicit-test-file-regex>'
```

The commands below are proposed execution commands, not executed results. Confirm installed runner behavior and selected case counts.

Apply `TR-FOCUSED-EVIDENCE` and the applicable canonical gates before every push, not only after completing the final milestone.

User-visible additions and corrections must include the applicable release-note artifacts in their causal commits.

---

# 3. Shared design decisions

## 3.1. Measurement architecture

Use existing INET radio, medium and AIS reporting signals.

```mermaid
flowchart TD
    T[ITransmission] --> O[AIS measurement observer]
    M[RadioMedium] --> C[Cached arrival intervals]
    C --> O
    R[IReception] --> O
    A[AisReporting] --> O
    S[AisMac observation signals] --> O
    K[AisVesselTracker] --> O
    O --> D[Run-specific observation records]
    D --> P[Offline measurement analysis]
    D --> E[Offline AoI and tracking analysis]
```

The experimental observer must not modify packets, query additional probabilistic reception decisions or influence protocol behavior.

Use existing transmission and reception identities rather than transmitted correlation tags.

## 3.2. State ownership

| Information | Authoritative owner |
|---|---|
| RF transmission identity and timing | Existing transmission object |
| Arrival interval | Existing medium arrival cache |
| Completed reception | Existing reception object |
| Delivered decoded AIS information | `AisReporting` |
| Local slot allocations | `AisSlotMap` |
| Candidate-selection decisions | `AisMac` |
| Observer-local vessel information | `AisVesselTracker` |
| Experimental aggregate metrics | Offline analysis |

Protocol modules publish existing facts through declared signals. They do not accumulate research-specific histories or calculate experimental aggregate results.

## 3.3. Propagation architecture

Provide three independently selectable alternatives.

| Model | Purpose |
|---|---|
| `FreeSpacePathLoss` | Existing reference |
| `LossyTwoRayInterference` | Coherent flat-surface reflection with complex permittivity |
| `SphericalEarthDiffractionPathLoss` | Smooth spherical-Earth diffraction |

Leave the existing `TwoRayInterference` implementation unchanged.

The separately named lossy model avoids changing its real-valued protected virtual-method contracts. The limited duplication of geometric calculations is preferable to a compatibility-breaking refactor or speculative reflection hierarchy.

Generic propagation functionality must remain independent of AIS.

---

# 4. Future commit series

The default proposed parent is the preceding active commit. Functional dependencies identify actual prerequisites.

C9 remains incorporated into C1. Its identifier is reserved for traceability; no empty or duplicate documentation commit is required.

| Commit | Milestone | Proposed subject | Functional dependencies |
|---|---|---|---|
| C1 | M0 | `ais: record the maritime validation baseline` | None |
| C2 | M1 | `ais: add transmission and reception observation support` | C1 |
| C3 | M2 | `ais: observe cached RF arrival intervals` | C2 |
| C4 | M2 | `ais: expose slot selection and congestion observations` | C1 |
| C5 | M3 | `tests: extend AIS synchronization verification` | C1 |
| C6 | M3 | `tests: extend AIS intentional slot reuse verification` | C4 |
| C7 | M3 | `tests: verify AIS group assignment selectors` | C1 |
| C8 | M3 | `tests: extend AIS assignment timer verification` | C1 |
| C9 | M3 | Incorporated into C1 | — |
| C10 | M4 | `ais: add congestion and scalability scenarios` | C2–C8 |
| C11 | M5 | `ais: add observer-local vessel tracking` | C1 |
| C12 | M6 | `ais: add short-horizon vessel position prediction` | C11 |
| C13 | M6 | `ais: add information freshness and tracking evaluation` | C2, C11, C12 |
| C14 | M6 | `ais: integrate tracking with the vessel tooltip visualizer` | C12 |
| C15 | M7 | `ais: allow independent antenna mobility configuration` | C1 |
| C16 | M8 | `wireless: add lossy coherent two-ray path loss` | C1 |
| C17 | M9 | `wireless: add smooth spherical Earth diffraction path loss` | C1 |
| C18 | M10 | `wireless: validate and demonstrate maritime propagation models` | C16, C17 |
| C19 | M10 | `ais: demonstrate maritime coverage and vessel tracking` | C10, C13–C18 |
| C20 | M10 | `examples: add: extend AIS traffic-density workloads` | C10, C19 |
| C21 | M10 | `examples: add: measure AIS information freshness and awareness` | C13, C20 |
| C22 | M10 | `doc: add: record the first AIS statistical references` | C21 |

C4 uses ordinary result recording for scalar observations and focused test listeners for detailed candidate membership. It does not need to modify the C2 observer.

The shared AIS traffic-density topology first appears in C2 so the observation module tests can run before the traffic-density configurations arrive in C10. C15 adds independent antenna providers to that topology and C19 adds the paired geographic trajectory input.

C5–C8 extend protocol verification without assuming that the parent implementation is defective.

C20 owns the traffic-density INI, showcase guide and the first fingerprint records for the new `LowLoadFingerprint` configuration. Verify the 501-vessel control, the bounded 751-vessel run, the research preset, and all three fingerprint ingredients.

C21 owns the offline reducers, analysis commands and tracker-observation module fixture. Verify exact age integration, sampled freshness, equal-time report ordering and measurement neutrality. Both follow-up commits exercise existing AIS behavior without changing protocol logic.

C22 pins the first five statistical references for `examples/ais`. Verify run 0 at seed set 1 against the companion statistics commit and confirm that it adds only the approved datasets.

If they establish a protocol defect, introduce a concrete correction entry before dependent work proceeds.

Do not retain a newly failing intermediate commit unless the project's expected-failure rules explicitly permit it.

---

# Phase 0 — Baseline

## 5. C1 — Record the maritime validation baseline

### Purpose

Establish the reproducible starting state of the existing AIS implementation.

The reviewed branch has advanced five commits since revision 6 of this plan.

The additional work includes:

- Message 22 region precedence and expiration corrections.
- `M13716AisMessage22Regions.test`.
- Expanded Class A startup and daily manufacturer-report verification.
- Additional AIS PHY calibration and reception documentation.
- Completion and relocation of the AIS PHY implementation plans.

The existing results document reports that all 31 AIS protocol test files passed in debug mode.

Treat this as historical repository evidence. Do not claim that the tests have been rerun locally until they actually have.

### Artifacts

Update:

```text
plan/done/ais-maritime-validation.md
doc/project/evidence/model/ais/results.md
doc/project/evidence/model/ais/coverage.md
```

The PHY plans now reside under `plan/done/`.

Do not modify production source.

### Verification

Record the actual checkout, local changes, compiler, OMNeT++ version, build modes and enabled features.

Build debug and release libraries and verify the AIS-disabled configuration.

Execute the complete existing AIS protocol suite.

```bash
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$'
```

Execute the directly related existing maritime mobility tests:

```text
tests/module/MaritimeMobility_1.test
tests/module/MaritimeIconRotation_1.test
```

Use:

```bash
opp_run_module_tests -m debug \
    -f 'Maritime(Mobility|IconRotation)_1\.test$'
```

Identify directly related shared radio and analog-model tests through the current test map and focused selection procedure.

Record exact selected cases and selectors. Do not claim shared regression coverage based only on the AIS suite.

Execute the existing configurations:

| Configuration | Directory |
|---|---|
| `MixedFleet` | `examples/ais/` |
| `ShoreControl` | `examples/ais/` |
| `CongestedHarbor` | `examples/ais/` |
| `GmskReception` | `examples/ais/` |
| `ChartedMixedFleet` | `examples/ais/` |
| `OpposingTraffic` | `showcases/ais/vesselmobility/` |
| `HarborManeuver` | `showcases/ais/vesselmobility/` |

Record actual counts, seeds, runtime, memory and verification limitations.

### Feature baseline

The reviewed `.oppfeatures` declares:

| Feature | Dependencies |
|---|---|
| `Ais` | `GenericRadio Mobility PhysicalLayerWirelessCommon` |
| `AisExamples` | `Ais VisualizationCanvas` |
| `AisShowcases` | `Ais VisualizationCanvas` |
| `AisTests` | `Ais Queueing` |

Preserve these boundaries unless a new artifact demonstrably needs another dependency.

### Incorporated C9 finding

Document the existing peer-retention limitation.

`AisMac::getReceivedStationCount()` excludes sufficiently old observations from its count, but `peers` and `reusedUntil` do not generally remove entries through an independent age-based cleanup policy.

This is a source-grounded finding, not evidence of measured memory growth.

The mandatory scalability workloads use fixed source populations. Do not introduce peer-expiration timers, public state queries or garbage-collection infrastructure.

Defer a separate population-churn investigation until a concrete scenario establishes its relevance.

### Acceptance

The baseline is reproducible and distinguishes pre-existing failures, source-grounded findings and executed results.

The new Message 22 and manufacturer-report evidence is incorporated without duplicating existing tests.

No protocol reviewer document or release note is required for this documentation-only commit.

---

# Phase 1 — Observability and protocol verification

## 6. C2 — Add transmission and reception observation support

### Problem

The existing `reportTransmitted` signal represents MAC admission, while `reportReceived` represents successful decoded delivery.

Neither alone identifies the physical transmission and reception relationships needed for receiver-specific delivery ratios and information-age evaluation.

### Source-grounded design

Relevant production paths are:

```text
AisReporting::makeReport()
AisMac::tryTransmit()
AisTransmitter::createTransmission()
Radio::startTransmission()
Radio::endReception()
AisMac::receiveFrame()
```

The autonomous report builder samples vessel motion before MAC admission. The reviewed radio composition does not introduce a modeled transmission queue between admission and RF start.

Verify this timing relationship rather than introducing separate generation-time metadata.

### Observer placement

Introduce:

```text
src/inet/applications/ais/measurement/
    AisMeasurementObserver.ned
    AisMeasurementObserver.h
    AisMeasurementObserver.cc
```

Use package:

```text
inet.applications.ais.measurement
```

Compile through the normal INET source build and include the package in the existing AIS feature as required by the actual feature-selection mechanism.

Instantiate the observer only in experimental configurations.

Do not add it to default AIS node composition.

### Observation sources

| Source | Observation |
|---|---|
| `AisMac::reportTransmitted` | Admitted logical report |
| Radio `transmissionStarted` | Transmission identity and modeled RF interval |
| Radio `receptionEnded` | Completed reception and originating transmission |
| `AisReporting::reportReceived` | Successfully delivered decoded report |

Subscribe to the narrowest applicable scopes.

Copy scalar values from borrowed signal payloads. Do not retain unsafe packet, transmission or reception pointers.

### PHY outcome and received power

The existing `ReceiverBase::computeReceivedPacket()` marks unsuccessful receptions with the packet bit-error flag.

Use this representation to classify completed AIS receptions under the supported threshold and GMSK modes.

Obtain desired-signal received power from the existing scalar reception analog model:

```cpp
const auto analog =
    check_and_cast<const ScalarReceptionAnalogModel *>(
        reception->getAnalogModel());

const auto wantedPower = analog->getPower();
```

Do not repeat the reception decision.

Do not interpret `SignalPowerInd` automatically as isolated desired-signal power. Its existing calculation can include noise.

The resulting power samples describe the recorded reception population, not every transmitted burst.

### Observation population

| Record | Population |
|---|---|
| `ADMISSION` | All configured eligible transmitters |
| `TX` | All configured eligible transmitters |
| `RX` | Selected receiving stations |
| `DELIVERY` | Selected receiving stations |

Receiver-specific delivery ratios require complete transmission observations for the eligible source population, not detailed reception recording throughout the entire fleet.

Record the configured station identity, MMSI and profile mapping once per run or obtain it from verified run configuration.

Do not repeat fixed profile information in every record.

### Observation format

Use one small versioned CSV experimental event format.

The file or accompanying run metadata shall identify:

- Schema version.
- Simulation run ID.
- Simulation-time scale exponent.
- Selected source and receiver populations.
- Effective recording configuration.
- Actual observation start and end.
- Whether recording completed successfully.

Use exact raw simulation ticks, integer identities and explicitly documented units.

Use one output file per run.

Write records directly to the configured output rather than retaining a complete event history in memory.

Use a documented missing-value representation.

A completion marker is written only after successful finalization. Missing completion markers, output errors and premature termination invalidate analyses requiring complete recording.

Do not introduce a schema migration framework or multiple interchangeable output backends.

### Record contracts

| Record | Fields |
|---|---|
| `ADMISSION` | Source station identity, MMSI, message ID, frequency in Hz, admission tick |
| `TX` | Transmission ID, source station identity, transmitter-radio identity, frequency in Hz, start tick, modeled end tick |
| `RX` | Transmission ID, receiver station identity, receiver-radio identity, arrival start/end ticks, completed-reception success, desired-signal power in W |
| `DELIVERY` | Receiver station identity, decoded source MMSI, message ID, reported frequency indication, arrival start/end ticks, delivery tick, optional encoded latitude, longitude, SOG and COG |

Use module paths or another existing stable per-run module identity.

Obtain logical report identity primarily from `ADMISSION`. Do not repeatedly decode transmitted frames solely for measurement.

Include position and motion fields directly in `DELIVERY`. A separate position-record identifier is unnecessary.

For Messages 1–3 and 18, preserve original encoded latitude, longitude, speed and course values.

For nondynamic messages, leave these fields unavailable.

### Correlation scope and reception-frequency metadata

The current `AisMac::receiveFrame()` processes a decoded message through `observe()` before constructing the delivered report's `SignalBandInd`.

A Message 22 can change regional frequencies during that processing. Therefore, the delivered frequency indication is not necessarily authoritative for the physical frequency of the originating reception.

Do not modify the existing delivery metadata in C2.

Instead:

1. Record the delivered frequency indication for diagnosis.
2. Obtain authoritative physical transmission frequency from the originating radio transmission.
3. Restrict exact delivery correlation and primary delivery-ratio claims to Messages 1–3 and 18.
4. Do not use the delivered `SignalBandInd` as a mandatory matching key.

This also avoids assuming that receiver tuning cannot change between radio reception completion and MAC processing.

A separately reproduced reception-frequency metadata defect may justify a subsequent independent correction. It is not required for the initial position-information experiments.

### Offline association

Implement the association calculation in C2 itself.

```mermaid
flowchart LR
    A[ADMISSION] --> J[Join by station, frequency, start tick]
    T[TX] --> J
    J --> E[Enriched transmission records]
    R[RX] --> K[Join by transmission ID]
    E --> K
    K --> L[Enriched reception records]
    D[DELIVERY] --> M[Exact receiver and arrival matching]
    L --> M
    M --> C[Correlated position deliveries]
```

First associate `ADMISSION` and `TX` using:

```text
source station identity
physical frequency
exact admission/RF-start timestamp
```

Then join `RX` to enriched transmissions using the transmission ID.

Finally associate position `DELIVERY` records using:

```text
receiver station identity
exact arrival start tick
exact arrival end tick
originating MMSI
message ID
```

Obtain physical frequency from the joined transmission.

Compare delivered frequency indications diagnostically without requiring them to equal the physical frequency for successful association.

Use exact simulation ticks rather than approximate decimal-time matching.

Transmission IDs are unique within one simulation. Use run identity together with transmission ID when processing multiple runs.

Initial experiments require unique source MMSIs and the existing autonomous station composition.

Reject ambiguous or duplicate associations.

Do not silently choose a match when more than one eligible reception remains.

### Missing observations and delivery outcomes

| Situation | Interpretation |
|---|---|
| Complete TX record without a corresponding delivery | Unsuccessful delivery, provided the observation window is complete |
| Completed RX without valid delivery | Reception did not produce an accepted position report |
| Delivery without an identifiable originating transmission | Measurement inconsistency |
| Missing recording completion | Incomplete experiment |
| Final transmission whose outcome is not yet observable | Right-censored outcome |

A missing `RX` record does not necessarily indicate a measurement error. The radio may never attempt reception, or an attempted reception may be abandoned.

Do not require every selected transmission to have an `RX` record.

Do not infer the physical cause of failure from a missing reception observation.

### Information generation time

For normal autonomous position reports, verify:

$$
t_{\mathrm{generation}}
=
t_{\mathrm{admission}}
=
t_{\mathrm{RF,start}}
$$

Establish this from the inspected generation path and exact admission/transmission timestamps.

A moving-vessel fixture additionally verifies that encoded motion represents the sampled position.

Do not attempt to establish exact timestamp equality solely from quantized coordinates.

Scripted reports whose generation time cannot independently be established remain outside exact-AoI claims.

### Artifacts and tests

Introduce:

```text
tests/module/AisMeasurementObserver_1.test

showcases/ais/analysis/
    measurements.py
    test_measurements.py
```

The module test checks:

| Case | Expected result |
|---|---|
| Moving Class A vessel | Admission and RF-start timestamps equal |
| One broadcast, two receivers | One transmission ID associates with both deliveries |
| Distinct simultaneous frequencies | Correct separate associations |
| Overlapping transmissions | Completed and successful receptions distinguished |
| Repeated identical payloads | Exact timing distinguishes transmissions |
| Completed erroneous reception | Not classified as successful PHY reception or valid delivery |
| Receiver retuning between bursts | Subsequent observations retain authoritative transmitted frequency |
| Valid and unavailable position reports | Original encoded position and motion fields recorded |

Offline tests cover:

- Exact association keys.
- Different simulation-run namespaces.
- Duplicate and ambiguous associations.
- Missing completed receptions representing ordinary loss.
- Unmatched deliveries representing inconsistent records.
- Incomplete recording.
- Right-censored final transmissions.

### Verification

```bash
opp_run_module_tests -m debug \
    -f 'AisMeasurementObserver_1\.test$'

opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(ParallelReception|GmskReception|GmskInterference|GmskRetune|VhfFraming|Message22Regions)\.test$'
```

From the analysis directory:

```bash
python3 -m unittest -v test_measurements
```

Compare instrumented and uninstrumented communication trajectories.

### Release note

```text
doc/whatsnew/compatible/ais-measurement-observer.txt
```

### Acceptance

C2 independently produces and verifies position-report correlation and the records required by subsequent experiments.

No later analysis commit is needed to verify C2.

No transmitted metadata or modifications to sealed packet infrastructure are introduced.

No protocol reviewer document is required because the commit does not change normative AIS exchanges.

---

## 7. C3 — Observe cached RF arrival intervals

### Problem

Summed burst durations do not measure occupied time when transmissions overlap.

An operational receiver may also be unavailable during its own transmissions.

### Existing mechanism

`RadioMedium` calculates and caches arrival geometry for registered receiving radios before emitting `signalAddedSignal`.

Its existing `getArrival(receiverRadio, transmission)` returns the cached arrival.

Use this mechanism without adding another monitoring radio.

### Change

Extend the C2 observer to subscribe to the medium's transmission-added signal.

For a configured observation radio, obtain the existing cached arrival interval and copy its scalar timing values.

Record:

```text
ARRIVAL:
transmissionId,
observer,
frequencyHz,
arrivalStartTick,
arrivalEndTick
```

The enclosing file supplies the run identity.

Do not calculate a new reception or request an additional reception decision.

The selected observation radio must already be registered when the transmission is added.

Handle missing cached arrivals explicitly. Do not invent intervals.

### Metric scope

The initial metric is unthresholded modeled RF arrival occupancy for a selected source population and physical frequency.

This metric describes temporal overlap of modeled arrivals, including very weak arrivals.

It is not:

- Aggregate energy-detection occupancy.
- Actual local RF congestion.
- Successful reception occupancy.
- Slot-map occupancy.

For vessel-only occupancy at a shore observation location, exclude the shore station's own transmissions.

### Analysis and tests

Extend `measurements.py` with exact interval clipping, union and occupancy calculations.

For observation window \(W\):

$$
U_{\mathrm{arrival}}=
\frac{\left|\bigcup_i(I_i\cap W)\right|}{|W|}
$$

Extend `test_measurements.py` with these analytical cases for a 100 ms observation window:

| Intervals | Expected occupancy |
|---|---:|
| [10,30), [50,70) ms | 40% |
| [10,40), [30,60) ms | 50% |
| [-10,20), [80,120) ms | 40% |

Add:

```text
tests/module/AisRfOccupancy_1.test
```

Use valid encoded AIS bursts rather than arbitrary long transmissions.

Verify cached arrival availability at `signalAdded`, observation while the operational receiver is asleep, separate physical-frequency accounting, overlapping arrivals and measurement neutrality.

### Verification

```bash
opp_run_module_tests -m debug \
    -f 'AisRfOccupancy_1\.test$'
```

From the analysis directory:

```bash
python3 -m unittest -v test_measurements
```

### Release note

Extend:

```text
doc/whatsnew/compatible/ais-measurement-observer.txt
```

Describe the additional cached-arrival observation capability.

### Acceptance

C3 independently measures and calculates arrival occupancy using existing medium state.

No additional passive radio or spectrum-monitoring framework is introduced.

---

## 8. C4 — Expose slot selection and congestion observations

### Problem

The existing MAC computes candidate membership, reuse priorities and local occupancy but does not sufficiently expose those decisions.

C6 needs complete candidate membership. C10 and C19 need compact aggregate observations.

### Affected artifacts

```text
src/inet/linklayer/ais/AisMac.h
src/inet/linklayer/ais/AisMac.cc
src/inet/linklayer/ais/AisMac.ned

tests/module/AisSlotObservations_1.test
```

Reuse values computed in `selectSlot()` and `updateCongestion()`.

Do not create a second slot map or periodic statistics scheduler.

### Detailed candidate-set signal

Introduce a declared signal provisionally named:

```text
candidateSetEvaluated
```

Use a small borrowed immutable structured observation.

The payload contains:

| Field | Meaning |
|---|---|
| Selection purpose | Current report, random-access candidate construction, static announcement or future reservation |
| Frequency | Actual physical selection frequency |
| First and last slots | Evaluated selection interval |
| Span | Requested consecutive-slot allocation length |
| Candidate slots | Final eligible candidate membership |
| Candidate priorities | Applicable reuse classifications |
| Selected slot | Present only when an actual selection occurred |

Represent candidate membership as a set. Do not make iteration ordering part of the measurement contract.

Determine selection purpose from existing call sites:

- Current report scheduling in `scheduleReport()`.
- Candidate-vector construction in random-access processing.
- Future static-report announcement in `transmitReport()`.
- Future reservation selection in `makeCommunicationState()`.

Define empty candidate sets explicitly.

Do not introduce a persistent access-decision object.

Construct the detailed observation only when required by a subscriber. Use existing temporary candidate data rather than maintaining another candidate representation.

Emit the completed fact after relevant selection and reuse-state updates.

### Selection semantics

A candidate-vector request is not an actual random selection.

A selection for a future reservation is not an actual RF transmission.

Distinguish raw allocation presence in `AisSlotMap` from effective eligibility after applying reuse rules.

Do not count opposite-frequency restrictions as occupation of the selected frequency.

### Compact statistics

Use ordinary INET signal-based scalar or vector recording for:

| Observation | Consumer |
|---|---|
| Candidate count | Load and access analysis |
| Selected reuse priority | Selection statistics |
| Selected-frequency allocation presence | Reuse interpretation |
| Known occupied-slot count | Class B SO congestion analysis |
| Congestion-state transition | Reporting cadence analysis |

Use the existing result-recording mechanism rather than extending the experimental CSV format unnecessarily.

Record the evaluated physical frequency for frequency-specific observations.

The detailed candidate-set observation is consumed by focused test listeners. Do not record full candidate membership throughout large-fleet simulations.

### Previous-frame occupancy

`AisMac::updateCongestion()` evaluates allocations belonging to the preceding local frame.

Record:

```text
observationTime
evaluatedFrameNumber
physicalFrequencies
knownOccupiedSlotCount
```

The evaluated frame number is the preceding frame, not the current frame in which evaluation occurs.

Reuse the existing computed free-slot count.

Do not claim that every intervening frame is evaluated if the existing procedure skips frame boundaries between calls.

### Profile-specific scope

| Profile | Initial access observations |
|---|---|
| Class A | SOTDMA/ITDMA-related candidate observations |
| Class B SO | Candidate observations and existing congestion evaluation |
| Class B CS | Existing busy-candidate observations and reporting intervals |

The Class B CS path constructs its own candidate sequence outside `selectSlot()`.

Do not present the new SOTDMA/ITDMA candidate statistics as equivalent measurements of CSTDMA access.

No additional CSTDMA candidate-count mechanism is required initially.

### Tests

Verify:

- Candidate-set construction without final selection.
- Empty candidate sets.
- Actual selection belonging to the candidate set.
- Future reservation distinguished from current-report selection.
- Correct candidate priority.
- Distinction between selected-frequency occupation and opposite-frequency restrictions.
- Correct evaluated-frame identity.
- Occupancy counts corresponding to the existing congestion calculation.
- Unchanged generated messages, selected slots and protocol timing.

### Verification

```bash
opp_run_module_tests -m debug \
    -f 'AisSlotObservations_1\.test$'

opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(SlotReuse|ClassBSoCongestion|ReservationRollover)\.test$'
```

### Release note

```text
doc/whatsnew/compatible/ais-channel-access-statistics.txt
```

### Acceptance

Existing MAC decisions become observable without altering access behavior, adding experimental histories or introducing a general access instrumentation framework.

---

## 9. C5 — Extend AIS synchronization verification

### Normative reference

M.1371-6 Annex 2, §§ A2-3.1.1.2–A2-3.1.1.4 and applicable synchronization-state definitions.

Existing evidence identifiers:

```text
M13716-SYNC
AIS-F-AUTONOMOUS
AIS-F-SHORE
```

### Scope

Verify UTC-indirect synchronization, direct base-station synchronization, source qualification, source priority and source loss/replacement.

Mobile-semaphore selection and other Annex 2 transitions not reached by these fixtures remain explicit verification debt.

Do not claim complete synchronization conformance.

### Existing evidence

`M13716AisMobileSynchronization.test` establishes initial shore-clock acquisition and first-report alignment.

Relevant production methods:

```text
AisMac::observe()
AisMac::updateSynchronization()
AisMac::updateTiming()
```

The current `updateTiming()` implementation uses the newest source observation for indirect UTC and the preceding source observation for the applicable two-report qualification condition.

### Proposed tests

```text
tests/protocol/ais/M13716AisSynchronizationSourceSelection.test
tests/protocol/ais/M13716AisSynchronizationSourceLoss.test
```

Reuse the scripted station mechanism from `M13716AisPendingShoreReservation.test`.

Configure the Class A target without direct UTC and with a displaced initial phase.

Use stable underway motion producing a nominal ten-second reporting interval.

### Source qualification and loss

Provide non-UTC-direct base reports near nominal RF start times of 70 and 90 seconds.

Use Message 4 reports carrying valid synchronization and SOTDMA communication-state fields.

Use state 2 for a qualified base-derived timing source and a received-station-count submessage where count-based selection is tested.

For a count-bearing SOTDMA communication state, use the applicable timeout encoding and construct the field from its specified bit layout. Verify the selected encoding against the pinned standard before fixture execution.

Let actual decoded reception times be \(r_1\) and \(r_2\).

Require:

- One qualifying report alone does not establish direct-base synchronization.
- The second qualifying report permits synchronization state 2.
- Subsequent transmission alignment corresponds to the selected source.
- Loss of the two-report qualification condition results in discontinuation of direct-base synchronization to that source.

The qualification-loss boundary is based on the applicable preceding 40-second observation window.

Introduce replacement base reports near 130 and 140 seconds and verify reacquisition after qualification.

### Source priority

Use distinct source MMSIs and distinguishable timing references.

| Eligible source combination | Expected result |
|---|---|
| Direct-UTC source and base source | UTC-indirect synchronization |
| Qualified bases with different advertised received-station counts | Higher applicable count |
| Qualified bases with equal counts | Lower MMSI |
| Qualified and unqualified base | Qualified source |

Use count-bearing SOTDMA communication-state fields where required.

For example, use advertised counts of 10 and 20 for the unequal-count case, and equal counts of 20 for the MMSI tie-breaking case.

Use distinct source phases separated sufficiently to distinguish source choice.

Account for physical propagation delay in phase comparisons.

Do not require transmission exactly at a qualification boundary. Assert an applicable observable report after that boundary.

### Evidence artifacts

Add:

```text
tests/protocol/ais/synchronization-source-transitions.md
```

Extend the applicable synchronization checks in:

```text
doc/project/evidence/protocol/ais/checks.md
```

Update executed coverage and results in:

```text
doc/project/evidence/model/ais/coverage.md
doc/project/evidence/model/ais/results.md
```

Reuse the existing normative catalog and feature identifiers.

Do not rewrite normative statements from observed model behavior.

The reviewer document includes the exact encoded stimuli, qualification timing and source-replacement diagrams.

### Verification

```bash
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(MobileSynchronization|ShoreSynchronization|ReceivedStationCount|SynchronizationSourceSelection|SynchronizationSourceLoss)\.test$'
```

### Acceptance

The stated UTC and base-source transitions are verified, or a specific failed assertion identifies a gap requiring a separately planned correction.

---

## 10. C6 — Extend AIS intentional slot reuse verification

### Normative reference

M.1371-6 §§ A2-3.1.6, A2-3.3.1.2 and A2-4.4.1.

Existing evidence identifiers:

```text
M13716-ACCESS
AIS-F-AUTONOMOUS
```

The existing `M13716AisSlotReuse.test` principally verifies shore-reservation protection according to distance.

The new test addresses the mobile reuse decision.

### Proposed test

```text
tests/protocol/ais/M13716AisIntentionalMobileSlotReuse.test
```

### Initial fixture

Configure a Class A target at anchor, with valid own position, direct UTC and no movement.

Use the existing listen-only startup.

Under the reviewed scheduler, the first report-selection interval for this fixture is expected to cover absolute slots 2251–2259.

Confirm this using C4 before relying on the interval.

This is a source-grounded fixture for testing candidate selection, not a claim that the interval establishes complete normative network-entry scheduling.

Populate the interval through valid scripted ITDMA announcements received before network entry.

Use actual Message 3 frames transmitted through the production radio path.

### Baseline candidate matrix

For selection on channel A:

- F: free.
- A: allocated and available for intentional reuse.
- U: unavailable for intentional reuse.

| Slot | Channel A | Channel B | Classification |
|---:|---|---|---|
| 2251 | F | F | Initial free candidate |
| 2252 | F | F | Initial free candidate |
| 2253 | F | A | Rule 1 |
| 2254 | A | F | Rule 2 |
| 2255 | A | A | Rule 3 |
| 2256 | F | U | Rule 4 |
| 2257 | A | U | Rule 5 |
| 2258 | U | F | Excluded |
| 2259 | U | A | Excluded |

Expected candidate set:

```text
2251, 2252, 2253, 2254
```

Any member may be selected.

### Reservation construction

For a scripted Message 3 transmitted in slot \(s\) and announcing a one-slot allocation at slot \(t\), use the applicable ITDMA offset \(t-s\), slot-count encoding and retain flag.

Use earlier nonoverlapping transmission slots, beginning approximately at slot 2100.

Confirm that each announcement creates the intended allocation in the target's local slot numbering.

For A, use mobile sources with valid geographic position.

For U, use a mobile source with the applicable unavailable-position encoding where that is sufficient to exercise the intended unavailable classification.

Do not represent a protected shore reservation using a mobile Message 3. A separate shore-protection variant must use valid Message 4 and Message 20 stimuli.

The existing shore-distance test remains relevant evidence.

### Exact matrix variants

| Variant | Modification to baseline | Expected candidate set |
|---|---|---|
| Baseline | None | 2251, 2252, 2253, 2254 |
| Rule 1 disabled | Set selected-channel state of 2253 to U | 2251, 2252, 2254, 2255 |
| Rules 1 and 2 disabled | Set selected-channel states of 2253–2254 to U | 2251, 2252, 2255, 2256 |
| Rules 1–4 disabled | Set selected-channel states of 2253–2256 to U | 2251, 2252, 2257 |

Require successful reception of every announcement necessary to establish the matrix.

Do not remove an allocation when the intended change is to make the candidate unavailable.

### Distance ordering

Create a separate fixture with three free candidates and two otherwise equivalent eligible reuse candidates competing for the final place.

Use source distances of 10 NM and 30 NM, with valid received position reports.

Require the candidate associated with the more distant source to be admitted when the applicable same-priority distance rule requires it.

### Recently reused source

Use a fast-reporting fixture where two relevant selections occur within one frame.

Establish:

1. A selected candidate involves reuse of an identified source.
2. A later selection encounters a candidate involving the same source while the restriction remains active.
3. That source's candidate is not classified as available contrary to the applicable reuse restriction.

A run that never performs the first reuse does not establish the restriction.

Do not expand the production scheduler or introduce private-state injection solely for testing.

### Evidence artifacts

Add:

```text
tests/protocol/ais/intentional-mobile-slot-reuse.md
```

Update the applicable autonomous-access checks, coverage and executed results.

The reviewer document includes transmitted reservation announcements, slot matrices, expected candidate membership and coverage limits.

### Verification

```bash
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(SlotReuse|SlotRelease|OverlappingSlotRelease|ReservationRollover|PendingShoreReservation|IntentionalMobileSlotReuse)\.test$'
```

### Acceptance

The five reuse-priority combinations, initial free-candidate rule and stated distance-ordering behavior have direct independent assertions.

Recently reused-source restrictions are claimed as verified only if the corresponding fixture reaches its required production conditions.

Any remaining inability to verify claimed behavior is handled under the standards-derived verification procedure.

---

## 11. C7 — Verify AIS group assignment selectors

### Normative reference

M.1371-6 § A7-3.21, Tables 74 and 75, with applicable terrestrial station procedures.

Existing evidence identifiers:

```text
M13716-CONTROL
AIS-F-CONTROL
```

### Proposed test

```text
tests/protocol/ais/M13716AisGroupAssignmentSelectors.test
```

### Fixture

Define the command region:

```text
South-west: 51.95° N, 4.45° E
North-east: 52.05° N, 4.55° E
```

Place the controlling shore near 52° N, 4.5° E.

Configure:

| Station | Profile | Ship type | Initial position |
|---|---|---:|---|
| A | Class A | 70 | 52.000° N, 4.490° E |
| B | Class B SO | 70 | 52.000° N, 4.500° E |
| C | Class B SO | 80 | 52.010° N, 4.500° E |
| D | Class B CS | 70 | 51.990° N, 4.500° E |
| E | Class B SO | 70 | 52.000° N, 4.600° E |

Use stable northbound movement at 5 m/s for Class A and 8 m/s for Class B.

These initial positions and movement conditions must preserve the intended geographic membership during command reception.

Verify actual region membership from scenario geometry.

Establish controlling Message 4 reception before the group command.

At nominal time 100 seconds, issue:

```text
stationType = 4
shipType = 70
mode = 1
reportingInterval = 0
quietTime = 0
```

Encode geographic bounds in the prescribed Message 23 units.

### Assertions

| Station | Expected subsequent behavior |
|---|---|
| A | Autonomous channel behavior retained |
| B | Applicable transmissions restricted to channel A |
| C | Autonomous channel behavior retained |
| D | Autonomous channel behavior retained |
| E | Autonomous channel behavior retained |

Require actual successful command reception for every tested station.

Require nonmatching stations to continue producing applicable reports, including transmissions on both channels.

Use 110–230 seconds as the initial observation interval.

For station-selector variants, use ship type 0 to isolate station-type selection:

| Station selector | Matching inside-region profiles |
|---:|---|
| 0 | Class A, Class B SO, Class B CS |
| 1 | Class A |
| 2 | Class B SO, Class B CS |
| 4 | Class B SO |
| 5 | Class B CS |

Station E remains excluded by geographic selection.

Use Class A and Class B assignment indications according to their respective message formats.

### Evidence artifacts

Add:

```text
tests/protocol/ais/group-assignment-selectors.md
```

Extend the applicable control checks, coverage ledger and executed results.

### Verification

```bash
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(ShoreAssignments|ClassBCsAssignmentQuiet|GroupAssignmentSelectors)\.test$'
```

### Acceptance

Supported terrestrial geographic, station-type and ship-type selectors have direct assertions.

Unsupported station types remain outside scope.

---

## 12. C8 — Extend AIS assignment timer verification

### Normative reference

M.1371-6 §§ A2-4.3.2, A7-3.14, A7-3.21 and A6-4.3.3.3.2.

Existing evidence identifiers:

```text
M13716-CONTROL
M13716-CS
AIS-F-CONTROL
AIS-F-CARRIER-SENSE
```

### Proposed tests

```text
tests/protocol/ais/M13716AisAssignmentExpiry.test
tests/protocol/ais/M13716AisRepeatedQuietCommand.test
```

### Assignment expiry

Reuse the existing addressed assignment mechanism.

Configure one Class A vessel with nominal autonomous ten-second reporting.

Use the supported Message 16 rate-assignment representation:

```text
destination = target MMSI
increment = 0
offset = 120
```

This represents the intended rate of 120 reports per ten minutes, corresponding to a nominal five-second interval in the reviewed implementation.

Verify the encoding against the pinned Message 16 requirement.

Issue the command at approximately 86 seconds.

Require actual command reception and assigned-mode transmissions.

Let \(t_a\) be the first assigned transmission.

Verify the applicable randomized four-to-eight-minute assignment lifetime relative to \(t_a\).

Distinguish the internal timeout from the first subsequently observable autonomous transmission.

Before freezing the upper-bound assertion, derive the maximum additional reporting/access delay permitted by the chosen clear-channel fixture from the existing scheduling path.

Require that the observation reaches both assigned operation and subsequent autonomous behavior.

Do not require a report exactly at expiration or assume one specific RNG result.

Use 900 seconds as the initial simulation duration.

### Repeated quiet command

Configure a Class B CS vessel underway at 8 m/s.

Send valid Message 23 commands:

```text
First command:
    nominal time = 86s
    quietTime = 2 minutes

Second command:
    nominal time = 116s
    quietTime = 4 minutes
```

Use matching geographic and station selectors and a supported reporting-rate configuration.

Let \(q\) denote actual reception time of the first command and \(q_2\) that of the second.

Verify:

- Supported scheduled reports are suppressed during the original quiet period.
- The repeated command does not incorrectly replace or extend that period.
- Applicable reporting resumes after \(q+120s\).
- A successful resumed report occurs before the incorrectly extended deadline \(q_2+240s\).

Use a clear-channel fixture with a reporting interval short enough to establish the final assertion.

Retain the existing relative-rate/quiet interaction test.

### Evidence artifacts

Add:

```text
tests/protocol/ais/assignment-timer-interactions.md
```

Extend the applicable control and carrier-sense checks, coverage and executed results.

Include separate timing diagrams for assignment expiration and repeated quiet commands.

### Verification

```bash
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' \
    -f 'M13716Ais(ShoreAssignments|ClassAAssignmentPrecedence|PostAssignmentCadence|ClassBCsAssignmentQuiet|AssignmentExpiry|RepeatedQuietCommand)\.test$'
```

### Acceptance

The specified assignment and quiet-period interactions are verified through observable production behavior.

Confirmed defects receive separately planned causal corrections.

---

## 13. C10 — Add congestion and scalability scenarios

### Purpose

The existing `CongestedHarbor` example demonstrates controlled hidden terminals at low documented occupancy.

Introduce reproducible traffic-density experiments using valid reporting conditions.

### Artifacts

```text
showcases/ais/trafficdensity/
    AisTrafficDensity.ned
    omnetpp.ini
    doc/index.rst
    analyze-traffic-density.py
```

Reuse existing AIS node composition, mobility and C2–C3 analysis functions.

Do not introduce a separate measurement pipeline.

### Initial workloads

| Configuration | Population | Duration |
|---|---|---:|
| `LowLoad` | 100 Class A + 1 Class B SO | 480 s |
| `HighLoad` | 500 or 750 Class A + 1 Class B SO, runs 0 and 1 respectively | 720 s |
| `MixedFleet` | 60 A, 20 B SO, 20 B CS | 720 s |
| `RegionalScalability` | 100, 500 or 1,000 Class A | 480 s |

Use seed 0 for initial reproducible demonstrations.

The additional Class B SO station supplies observations of the existing congestion calculation under differing background load.

### Compact scenarios

Configure:

- Initial vessel spacing: 50 m.
- Class A motion: stable 5 m/s underway.
- Class B SO observation vessel: stable 8 m/s.
- Class B CS motion: 8 m/s.
- Constant heading.
- Free-space propagation.
- Existing threshold reception model.
- Scene extent sufficient for complete trajectories.

Place the shore near the traffic population.

Use valid geographic reporting coordinates and avoid artificial reporting-rate overrides.

### Regional scenario

| Parameter | Initial value |
|---|---|
| Fleet composition | Class A |
| Cluster count | Four |
| Cluster-center separation | 40 km on a square arrangement |
| Intra-cluster initial spacing | 100 m |
| Vessel motion | 5 m/s, constant common heading |
| Path-loss exponent | 3 |
| Reception model | Threshold |
| Detailed observers | Disabled in primary scalability runs |

This is a synthetic scalability scenario, not calibrated maritime propagation.

Verify whether the effective configuration produces differentiated reception domains.

Do not assume geographic separation alone establishes spatial reuse.

### Offered demand

For nominal ten-second Class A position reports:

$$
D_{\mathrm{position}}=\frac{60N}{10}
$$

| Class A population | Nominal position-slot demand | Combined nominal load |
|---:|---:|---:|
| 100 | 600/min | 13.3% |
| 500 | 3,000/min | 66.7% |
| 750 | 4,500/min | 100% |
| 1,000 | 6,000/min | 133.3% |

The values exclude Class B reports, static reports, supplemental traffic and shore transmissions.

They describe nominal configured demand, not actual utilization or achievable capacity.

### Separate experimental recording requirements

| Output | Detailed traffic-density runs | Primary scalability runs |
|---|---|---|
| Actual RF transmission counts | Required | Required |
| MAC-admission counts | Required | Optional |
| Offered airtime by frequency | Required | Optional |
| Receiver-specific position delivery | Required | Optional |
| Selected-location arrival occupancy | Required | Optional |
| Candidate and reuse statistics | Required | Optional |
| Class-specific reporting intervals | Required | Optional |
| Class B SO congestion observations | Required where applicable | Optional |
| Wall-clock runtime | Required | Required |
| Peak resident memory | Required | Required |

Use ordinary recording of existing transmission-start events for minimal RF counts.

If necessary, add an experiment-local NED statistic referencing the existing radio transmission signal. Do not enable the full structured observer solely to count transmissions.

Obtain station profiles from verified scenario configuration or the per-run station mapping.

### Interpretation

Use local slot knowledge, candidate availability and reporting behavior to interpret local congestion.

Do not interpret unthresholded arrival occupancy alone as evidence of detectable interference or local saturation.

Normative congestion entry and recovery are established by the existing `M13716AisClassBSoCongestion.test`.

Integrated congestion transitions are reported when observed, not predetermined.

### Instrumentation overhead

Execute one representative workload twice under identical communication conditions:

- Minimal recording.
- Detailed recording for the selected shore and Class B SO observer.

Record runtime, peak memory and output size.

Compare semantically relevant communication observations.

Do not require identical global object identifiers if adding observer modules changes unrelated identifier allocation.

### Bounded execution

Initial verification budget:

- Maximum wall-clock time: 15 minutes per workload.
- Maximum memory: 50% of available physical memory at campaign start, subject to a lower environment-specific limit.
- At most one diagnostic extension to twice the initial simulated duration.

Record actual limits and use an available process-level enforcement mechanism where appropriate.

If a workload exceeds its limit, report its configuration, completed simulated time and limiting condition.

Incomplete runs are computational-limit evidence, not completed traffic-performance observations.

Do not introduce speculative optimizations to force completion.

### Extended research campaign

Provide configurations for longer warm-up and measurement intervals and independent replications.

Initially suggest 600 s warm-up and 1,800 s measurement, subject to convergence analysis.

`LowLoadResearch` and `HighLoadResearch` use those intervals, with one
additional second for outcome drain and five seed sets per population.
They sample all vessels at the shore tracker for fleet awareness.

The full statistical campaign is not mandatory for software completion.

### Verification

Run the stated configurations using release-mode Cmdenv.

```bash
inet -u Cmdenv -c LowLoad -r 0
inet -u Cmdenv -c HighLoad -r 0
inet -u Cmdenv -c HighLoad -r 1
inet -u Cmdenv -c MixedFleet -r 0
inet -u Cmdenv -c RegionalScalability -r 0
inet -u Cmdenv -c RegionalScalability -r 1
inet -u Cmdenv -c RegionalScalability -r 2
```

Confirm actual iteration-variable mappings before execution.

Execute the existing congestion protocol test explicitly.

Add representative new fingerprint coverage. Do not record fingerprints for every expensive research workload.

`LowLoadFingerprint` covers 120 s at run 0 with the detailed observer enabled.

### Acceptance

The scenarios operate, provide reproducible traffic-density observations and establish representative scalability results.

The computational measurements distinguish simulator cost from detailed measurement overhead.

---

# Phase 2 — Observer-local vessel tracking

## 14. C11 — Add observer-local vessel tracking

### Design

Introduce:

```text
src/inet/applications/ais/
    AisVesselTracker.ned
    AisVesselTracker.h
    AisVesselTracker.cc
```

Modify:

```text
src/inet/node/ais/AisVessel.ned
src/inet/node/ais/AisBaseStation.ned
```

Provide an optional node-local tracker, disabled by default.

Use existing conditional NED composition.

Reuse `ApplicationBase` for application-layer lifecycle stages.

Do not introduce a general AIS application service or an abstract tracker interface.

### Lifecycle

Subscribe to the local `AisReporting::reportReceived` signal when the tracker becomes operational.

| Operation | Behavior |
|---|---|
| Initial operational start | Subscribe; empty volatile state |
| Shutdown | Unsubscribe; clear volatile state |
| Restart | Subscribe; empty state |
| Crash | Clear state and release subscription |
| Destruction | Release remaining resources |

Initialization must not be required again for restart.

Use existing lifecycle state rather than a separate operational flag.

Establish module context when processing the signal according to `AR-COM-NOTIFY`.

### Information ownership

Maintain one record per received MMSI.

Store:

- Last received dynamic observation.
- Last valid position observation and motion fields belonging to it.
- Applicable last-known static information.
- First observation time.
- Last dynamic reception time.
- Last valid position reception time.
- Last static reception time.

Process Messages 1–3, 5, 18 and 24.

Do not consult remote mobility, remote station configuration or private MAC peer state.

### Dynamic and static observations

A dynamic report carrying unavailable or invalid position does not refresh an older valid position observation.

Interpret the supported position encoding using its valid geographic domain, not merely inequality with one unavailable sentinel.

Retain motion information associated with the valid position. Do not combine speed and course from unrelated reports for prediction.

For static reports, use a last-known-valid policy:

- Valid applicable values replace retained values.
- Inapplicable fields do not overwrite existing information.
- Unavailable values do not create fabricated valid information.

Describe retained fields as last-known values.

Do not claim all retained fields were refreshed by the most recent static report.

For Message 24B received before station-class identification, retain only the interpretation justified by decoded fields and known observations.

Do not resolve ambiguity using the remote simulation module's configured profile.

### Freshness and retention

Provide:

```ini
staleAfter = 30s
expireAfter = 180s
retentionTime = 1800s
```

Require:

$$
0\leq staleAfter\leq expireAfter\leq retentionTime
$$

Position age uses the last valid position reception.

Record retention uses the most recent accepted supported dynamic or static report.

A dynamic report with unavailable position may refresh record retention but never position age.

Use the following boundaries:

- Fresh while age is below `staleAfter`.
- Stale once age reaches `staleAfter`.
- Unusable once age reaches `expireAfter`.
- Logically removable once record retention reaches `retentionTime`.

### Nonmutating queries

Distinguish logical expiration from physical deletion.

| Operation | Behavior |
|---|---|
| Receive supported report | Update state and perform applicable opportunistic cleanup |
| Query | Ignore logically removed records without modifying state |
| Visualization | Read-only access |
| Shutdown or crash | Clear state |
| Destruction | Release resources |

Do not delete records from a query or visualization callback.

Avoid a complete table scan on every received report.

Initially remove the matching expired MMSI record when encountered and perform occasional table cleanup during existing report-processing events, no more frequently than once per simulated minute.

No independent maintenance event or exact physical removal deadline is required.

Do not introduce an expiration heap or secondary index unless profiling establishes a need.

### Tests

```text
tests/module/AisVesselTracker_1.test
```

Verify dynamic and static observations, Message 24 part ordering, unknown-class Message 24B handling, preservation of applicable Class A static information, unavailable positions, staleness, expiration, logical retention, lifecycle behavior and subscription cleanup.

Use observable queries to establish that repeated read-only queries produce consistent results and do not change subsequent observable behavior.

Do not expose private container sizes or storage solely to test physical deletion timing.

Review physical cleanup through implementation inspection and measure retained memory only where necessary.

### Verification

```bash
opp_run_module_tests -m debug \
    -f 'AisVesselTracker_1\.test$'
```

Compare tracker-enabled and tracker-disabled communication trajectories.

Build AIS with `VisualizationCanvas` disabled.

### Release note

```text
doc/whatsnew/compatible/ais-vessel-tracking.txt
```

### Acceptance

The tracker provides reusable observer-local vessel information, implements its declared lifecycle policy and remains observationally neutral with respect to AIS communication.

---

## 15. C12 — Add short-horizon vessel position prediction

Extend `AisVesselTracker`.

Provide:

```ini
predictionMode = "none"
predictionHorizon = 60s
```

### Prediction semantics

| Mode | Result |
|---|---|
| `none` | Last valid observed position; no extrapolated prediction |
| `constantVelocity` | Short-horizon geographic displacement estimate |

Do not count the last observation returned in `none` mode as an extrapolated prediction.

Use position, speed and course from the same retained observation.

Use reception time as the observer-available reference.

For reported speed \(v\), elapsed reception age \(a\), and mean Earth radius \(R\):

$$
\delta=\frac{va}{R}
$$

Apply the spherical direct-geodesic equations using reported course as initial bearing.

Reuse `wgs84::MEAN_RADIUS`.

Normalize longitude after displacement.

This is a short-horizon constant-speed, initial-course approximation, not exact rhumb-line navigation.

### Validity

- Valid zero speed permits stationary prediction without a valid course.
- Unavailable or saturated speed produces no extrapolated prediction.
- Nonzero speed with unavailable course produces no extrapolated prediction.
- Expired observations are not extrapolated.
- Prediction becomes unavailable when age exceeds `predictionHorizon`.
- The last valid observation remains separately available.

### Reference and tests

At the equator, eastward movement at 10 knots for 60 seconds gives approximately 308.667 m of displacement and a longitude increase of approximately 0.002776°.

Add:

```text
tests/module/AisVesselTrackerPrediction_1.test
```

Check independent geographic reference values, stationary behavior, unavailable and saturated fields, antimeridian normalization and exact horizon/expiry validity.

Do not expose a private numerical helper solely for unit testing.

### Verification

```bash
opp_run_module_tests -m debug \
    -f 'AisVesselTracker(Prediction)?_1\.test$'
```

### Release note

```text
doc/whatsnew/compatible/ais-vessel-prediction.txt
```

### Acceptance

Prediction uses only receiver-available observations and has explicit unavailable-result semantics.

---

## 16. C13 — Add information freshness and tracking evaluation

### Artifacts

Extend the existing analysis directory:

```text
showcases/ais/analysis/
    tracking.py
    test_tracking.py
```

Reuse `measurements.py` for record parsing and exact delivery association.

Extend the existing experimental observer where actual tracker samples are required:

```text
src/inet/applications/ais/measurement/AisMeasurementObserver.*
```

Do not implement a second complete tracker in Python.

### Responsibility boundary

| Functionality | Owner |
|---|---|
| Operational vessel tracking | `AisVesselTracker` |
| Operational prediction | `AisVesselTracker` |
| True AoI and exact age integration | Offline analysis |
| Actual tracker evaluation | Read-only tracker samples |
| Analytical reference calculations | Small independent Python functions |

Do not reproduce static information merging, lifecycle behavior or physical record cleanup in Python.

### Reception age

For source \(i\) observed by receiver \(j\):

$$
A_{\mathrm{rx},ij}(t)=t-r_{ij}
$$

Here \(r_{ij}\) is the reception time of the last retained valid position observation.

### True Age of Information

$$
\Delta_{ij}(t)=t-u_{ij}(t)
$$

Here \(u_{ij}(t)\) is the generation time of the freshest usable position information received so far.

Use the verified autonomous generation-time relationship from C2.

Interpret position validity from recorded original encoded latitude and longitude.

Older or duplicate generation timestamps do not reduce theoretical freshest-information AoI.

Distinguish historical freshest-information AoI from the age of an observation actually retained by the tracker.

### Exact integration

For duration \(d\) beginning with age \(a\):

$$
I=ad+\frac{d^2}{2}
$$

Integrate exactly between events.

Calculate pair-time-weighted AoI:

$$
\overline{\Delta}
=
\frac{\sum_{ij}I_{ij}}
{\sum_{ij}T_{\mathrm{defined},ij}}
$$

and observation coverage:

$$
C=
\frac{\sum_{ij}T_{\mathrm{defined},ij}}
{\sum_{ij}T_{\mathrm{eligible},ij}}
$$

Undefined denominators produce undefined results.

Preserve relevant observations before the measurement-window start.

Position expiration and record removal do not reset historical freshest-information AoI.

Initially use fixed eligible source sets and continuously operational observing stations.

Exclude observer restart from the initial theoretical AoI comparisons.

### Actual tracker observations

For the selected tracking experiments, query the actual tracker on a configured one-second evaluation grid.

Use the existing experimental observer rather than adding a second production evaluator module.

The observer may schedule one measurement event stream for the selected trackers and vessels.

Do not create one timer per MMSI.

The measurement event reads:

| Value | Meaning |
|---|---|
| Receiver and source identity | Selected pair |
| Sample time | Evaluation-grid timestamp |
| Usable observed position | Available only while the retained position is valid and unexpired |
| Predicted position | Available only when actual tracker prediction is valid |
| Reception age | Actual tracker-reported age |
| Tracking status | Actual usable/stale/expired interpretation |

Obtain ground-truth positions independently from the selected mobility providers or the known analytical trajectories.

The sampling observer must not modify tracker state.

Document equal-time event ordering for samples. Use a defined observation priority that follows ordinary report processing in the selected fixture, and verify this behavior rather than relying on unspecified listener or insertion order.

### Ground truth

| Scenario | Ground-truth source |
|---|---|
| Stationary | Configured constant geographic position |
| Linear movement | Independently calculated configured trajectory |
| Maneuvering vessel | Explicit piecewise trajectory with known transition times |
| Optional GNSS track | Existing waypoint timing and documented interpolation |

Use recorded selected mobility positions when an exact independent trajectory cannot otherwise be established.

Do not introduce a general ground-truth framework.

### Additional metrics

| Metric | Definition |
|---|---|
| Tracking availability | Fraction of eligible samples or eligible time with a usable retained position |
| Observer freshness | Fraction satisfying the reception-age threshold |
| True-information freshness | Fraction of eligible time satisfying the true-AoI threshold |
| Awareness ratio | Fraction of eligible vessels with valid and fresh retained positions |
| Last-position error | Geographic error of an available usable observation |
| Prediction error | Geographic error of an available extrapolated prediction |
| Prediction availability | Fraction of eligible samples with an available extrapolated prediction |

Distinguish sampled availability from exact time-integrated availability.

Use actual tracker samples for integrated position-error and prediction claims.

Use exact interval calculations for controlled analytical cases where transition times are known.

Report conditional position and prediction errors together with their availability.

An unavailable estimate must not silently contribute zero error.

### Independent analytical tests

| Case | Expected result |
|---|---|
| Generations at 0, 10, 20 s; delay 1 s; window [1,21) | Mean AoI 6 s; peak 11 s |
| First generation at 4 s; reception at 5 s; window [0,10) | Conditional mean 3.5 s; coverage 50% |
| Generation at 0 s; reception at 1 s; expiry after 5 s; window [1,11) | Mean AoI 6 s; tracking availability 50% |
| Generation at 0 s; reception at 1 s; window [5,10) | Mean AoI 7.5 s |
| Older generation arrives after newer generation | Freshest-information AoI unchanged |
| Unavailable position received | Previous valid-position age not reset |
| Record removed | Historical AoI not reset |
| No valid observations | AoI undefined; coverage zero for nonzero eligibility |

For pair aggregation:

$$
\frac{100(5)+10(20)}{100+10}
=
6.363636\ldots\ \mathrm{s}
$$

Add:

```text
tests/module/AisTrackingObservation_1.test
```

Verify that selected actual tracker queries produce the expected sampled observations for valid, stale, expired and unavailable-prediction cases.

Verify that enabling the sampling observer does not alter communication behavior.

### Verification

```bash
opp_run_module_tests -m debug \
    -f 'Ais(VesselTracker|VesselTrackerPrediction|TrackingObservation)_1\.test$'
```

From the analysis directory:

```bash
python3 -m unittest -v test_measurements test_tracking
```

### Acceptance

The offline analysis calculates correctly defined information freshness metrics and evaluates actual tracker observations without recreating the operational tracker.

No oracle information is supplied to the production tracker.

---

## 17. C14 — Integrate tracking with the vessel tooltip visualizer

### Change

Modify:

```text
src/inet/visualizer/canvas/ais/AisVesselTooltipVisualizer.cc
src/inet/visualizer/canvas/ais/AisVesselTooltipVisualizer.ned

showcases/ais/vesselmobility/omnetpp.ini
```

Add a configurable tracker module reference.

When a tracker is configured, read observed and predicted vessel information through its necessary read-only queries.

Do not maintain a second full tracking table in this path.

When no tracker is configured, preserve existing lightweight behavior.

Display:

- Observing station.
- Last observed position.
- Predicted position or unavailable status.
- Reception age.
- Stale or expired status.

Clearly distinguish actual motion from receiver-observed motion.

### Verification configuration

Add a configuration in the existing vessel-mobility showcase:

```ini
[Config TrackedOpposingTraffic]
extends = OpposingTraffic
```

Enable the shore tracker, select constant-velocity prediction and configure the existing `vesselTooltipVisualizer` to reference the shore tracker.

Use the actual optional tracker parameter and verified module path introduced by C11.

Do not depend on the later C19 showcase to verify this commit.

### Verification

From `showcases/ais/vesselmobility/`:

```bash
inet -u Qtenv -c OpposingTraffic
inet -u Qtenv -c TrackedOpposingTraffic
```

Verify:

| Check | Method |
|---|---|
| Tracker state correctness | C11–C12 module tests |
| Tracker-enabled tooltip | `TrackedOpposingTraffic` |
| Legacy tooltip | `OpposingTraffic` |
| Simulation neutrality | Comparable protocol traces and applicable fingerprints |

The existing visualizer has an explicit GUI initialization guard.

Do not extract a new presentation-data API solely for headless testing.

Record unavailable GUI execution as unverified, not passed.

### Release note

```text
doc/whatsnew/compatible/ais-tracking-tooltips.txt
```

### Acceptance

The visualizer uses authoritative tracker state without mutating it.

Existing configurations remain operational, and C14 has its own verification configuration.

---

# Phase 3 — Maritime propagation

## 18. C15 — Allow independent antenna mobility configuration

### Existing behavior

The AIS vessel and shore definitions bind the radio-port mobility to navigation mobility through:

```ned
mobilityModule = "^.^.^.mobility";
```

The radio port already propagates the reference to all three radio antennas.

### Change

Modify the existing binding in:

```text
src/inet/node/ais/AisVessel.ned
src/inet/node/ais/AisBaseStation.ned
```

to:

```ned
mobilityModule = default("^.^.^.mobility");
```

Verify effective path resolution in the actual antenna context.

Preserve the current effective default.

Do not introduce a new AIS antenna-height parameter or mandatory antenna submodule.

### Cartesian composition

Use an extended experimental node:

```ned
module OffsetAntennaVessel extends AisVessel
{
    submodules:
        antennaMobility: AttachedMobility {
            parameters:
                mobilityModule = "^.mobility";
                offsetZ = 20m;
        }
}
```

Configure the radio-port mobility parameter to reference this provider from the actual consuming context.

All three radio chains share the provider.

`AisReporting` continues to read the original navigation mobility.

For local flat-sea AIS experiments, retain an existing geographic-coordinate system such as `Wgs84AnchoredGeographicCoordinateSystem`.

Its geographic conversions provide valid AIS position information while the flat-surface propagation model uses the explicitly documented local Cartesian approximation.

A purely Cartesian network without geographic conversions is sufficient for generic radio validation but not for valid geographic AIS tracking.

### Geographic composition

Use stationary WGS84 ECEF positions for mandatory geographic reference validation.

Configure a separate stationary antenna provider at the vessel's geographic latitude and longitude and intended antenna altitude.

Where moving geographic antenna positions are required, generate navigation and antenna tracks from one authoritative input trajectory.

Preserve identical horizontal waypoints, explicit timestamps and playback configuration, differing only in the intended altitude offset.

Do not independently derive the two playback schedules.

Do not introduce a new geographic antenna mobility class.

### Tests

```text
tests/module/AisAntennaMobility_1.test
```

Verify unchanged default antenna positions, configured Cartesian 20 m offset, consistency across the three radio chains, unchanged reporting-reference position and motion, actual antenna position represented by `ITransmission`, and correct geographic altitude separation.

### Verification

```bash
opp_run_module_tests -m debug \
    -f '(AisAntennaMobility|MaritimeMobility|MaritimeIconRotation)_1\.test$'
```

### Release note

```text
doc/whatsnew/compatible/ais-antenna-mobility.txt
```

### Acceptance

Existing mobility facilities provide independently configurable antenna positions without changing default AIS behavior.

---

## 19. C16 — Add lossy coherent two-ray path loss

### Design

Introduce:

```text
src/inet/physicallayer/wireless/common/pathloss/
    LossyTwoRayInterference.ned
    LossyTwoRayInterference.h
    LossyTwoRayInterference.cc
```

Leave `TwoRayInterference` unchanged, including its defaults, numerical behavior and protected virtual-method contracts.

Use existing `IPathLoss` and `IReceptionPathLoss` contracts.

Do not introduce a shared reflection hierarchy or material-provider interface.

### Parameters

| Parameter | Meaning | Default |
|---|---|---:|
| `relativePermittivity` | Real relative permittivity | 80 |
| `conductivity` | Effective surface conductivity | 5 S/m |
| `polarization` | Horizontal or vertical | vertical |

Use supported unit syntax where available. Otherwise, document scalar conductivity's S/m interpretation at its declaration.

The defaults are simplified sea-surface material inputs, not universal seawater properties.

### Geometry

Support a flat reflecting surface at Cartesian `z=0`.

Require antenna heights above that surface for the ordinary nondegenerate reflection calculation.

For horizontal separation \(d\) and heights \(h_t,h_r\):

$$
r_d=\sqrt{d^2+(h_t-h_r)^2}
$$

$$
r_r=\sqrt{d^2+(h_t+h_r)^2}
$$

Preserve the common direct-path spreading approximation used by the existing coherent model.

Do not apply these formulas directly to ECEF coordinates.

### Electromagnetic convention

Use \(e^{j\omega t}\), with propagation proportional to \(e^{-jkr}\).

$$
\eta=
\varepsilon_r-j\frac{\sigma}{2\pi f\varepsilon_0}
$$

Let \(s=\sin\theta\), \(c=\cos\theta\), where \(\theta\) is the grazing angle of the reflected path.

$$
q=\sqrt{\eta-c^2}
$$

Use the passive-medium square-root branch.

$$
\Gamma_H=\frac{s-q}{s+q}
$$

$$
\Gamma_V=\frac{\eta s-q}{\eta s+q}
$$

$$
\phi=\frac{2\pi(r_r-r_d)}{\lambda}
$$

The ordinary coherent attenuation factor is:

$$
G_{\mathrm{raw}}=
\left(\frac{\lambda}{4\pi r_d}\right)^2
\left|1+\Gamma e^{-j\phi}\right|^2
$$

Use actual evaluation frequency and consistent physical constants.

The explicitly selected vertical reflection convention need not reproduce the differently defined legacy vertical result when conductivity is zero.

Legacy compatibility follows from leaving the existing model unchanged.

### Co-located and short-distance geometry

Distinct radio chains within an AIS node may have co-located antennas. The existing medium excludes interference from the same radio ID, not necessarily every radio belonging to the same node.

Therefore, the path-loss implementation must handle zero separation.

Use:

$$
G=
\begin{cases}
1, & r_d=0\\
\min(1,G_{\mathrm{raw}}), & r_d>0
\end{cases}
$$

Apply the ordinary coherent calculation to supported nonzero geometry.

The unity saturation enforces the passive attenuation contract and regularizes short-distance results. It is not a physically validated near-field coupling model.

Validate reachable material and geometric configuration errors separately.

Do not use saturation to conceal NaN results or invalid material calculations.

Do not introduce a one-wavelength transition, a free-space/coherent switching threshold or an arbitrary interpolation between the two models.

Near-field antenna coupling remains outside scope.

### Reception object

Retain required geometry and model values according to `IReceptionPathLoss`.

Do not retain unsafe transmission, arrival or radio references.

Repeated evaluation at the same frequency must return the same value independently of evaluation time.

Return unspecified distance-only loss and range where endpoint heights are required.

### Supported medium configuration

Use:

```ini
radioMedium.rangeFilter = ""
```

Do not configure a finite interference-range override.

Do not enable a neighbor cache requiring a finite model-derived range.

Verify the effective interference range in `MediumLimitCache` is unspecified for the supported unrestricted configuration.

Disabling `rangeFilter` alone is not sufficient evidence that all modeled interference contributions are retained.

### Numerical references

Common inputs:

```text
frequency = 162 MHz
relativePermittivity = 80
transmitter height = 5 m
receiver height = 20 m
propagation speed = 299792458 m/s
```

Expected total path loss:

| Distance | Polarization | Conductivity | Path loss |
|---:|---|---|---:|
| 100 m | H | 0 S/m | 65.613 dB |
| 100 m | H | 5 S/m | 65.224 dB |
| 100 m | V | 0 S/m | 54.107 dB |
| 100 m | V | 5 S/m | 52.164 dB |
| 1 km | H | 5 S/m | 80.160 dB |
| 1 km | V | 0 S/m | 80.453 dB |
| 1 km | V | 5 S/m | 81.598 dB |
| 10 km | H | 5 S/m | 119.985 dB |
| 10 km | V | 5 S/m | 117.939 dB |

For the 1 km lossy vertical case:

$$
\Gamma_V\approx-0.289378-j0.344726
$$

$$
\left|1+\Gamma_Ve^{-j\phi}\right|^2
\approx0.319216
$$

This case detects an incorrect complex phase sign or accidental coefficient conjugation.

Use the previously independently reproduced values as initial verification targets.

Preserve an independent reference script:

```text
tests/unit/reference/lossy_two_ray_reference.py
```

The script generates reference values without calling the production C++ implementation.

Use it to establish and reproduce the reference evidence, not to regenerate test expectations automatically from production behavior.

### Tests

```text
tests/unit/LossyTwoRayInterference_1.test
tests/module/LossyTwoRayInterference_1.test
```

Verify:

- Reference attenuation values.
- Both polarizations.
- Zero and nonzero conductivity.
- Actual operating frequency.
- Reciprocal endpoint geometry.
- Co-located antennas.
- Short-distance saturation.
- Finite output in \([0,1]\).
- Repeated evaluation consistency.
- Co-located radio chains in an integrated radio fixture.

Include distances immediately below and above one wavelength, confirming that no arbitrary model-switching discontinuity is introduced there.

Use 0.1 dB agreement away from near-perfect cancellation.

For cancellation nulls, compare the normalized interference factor using an independently justified absolute tolerance.

### Verification

```bash
opp_run_unit_tests -m debug \
    -f 'LossyTwoRayInterference_1\.test$'

opp_run_module_tests -m debug \
    -f 'LossyTwoRayInterference_1\.test$'
```

Execute relevant existing propagation regressions selected through the current test map.

### Release note

```text
doc/whatsnew/compatible/wireless-lossy-two-ray.txt
```

### Acceptance

The new opt-in model implements the documented coherent lossy-surface calculation, respects the attenuation-factor contract and preserves the existing legacy model unchanged.

No arbitrary short-distance model transition is introduced.

---

## 20. C17 — Add smooth spherical-Earth diffraction path loss

### Model

Implement ITU-R P.526-16 Annex 1 §3.2, including its referenced numerical calculation in §3.1.1.

The model represents smooth spherical-Earth diffraction rather than complete maritime radio propagation.

### Artifacts

```text
src/inet/physicallayer/wireless/common/pathloss/
    SphericalEarthDiffractionPathLoss.ned
    SphericalEarthDiffractionPathLoss.h
    SphericalEarthDiffractionPathLoss.cc
```

Use existing path-loss contracts and geographic conversions.

### Coordinate contract

Require a configured geographic-coordinate-system module.

The initial supported configuration is `Wgs84EcefGeographicCoordinateSystem`.

Resolve the module through the existing module-reference mechanism and verify the required geographic contract.

Do not interpret unqualified Cartesian coordinates as ECEF.

### Parameters

| Parameter | Meaning | Default |
|---|---|---|
| `coordinateSystemModule` | Required geographic reference | Existing geographic module path |
| `effectiveEarthRadiusFactor` | Effective-radius multiplier | 4/3 |
| `seaLevelAltitude` | Idealized reference ellipsoidal altitude | 0 m |
| `relativePermittivity` | Effective surface permittivity | 80 |
| `conductivity` | Effective surface conductivity | 5 S/m |
| `polarization` | Surface calculation polarization | vertical |

Use typed NED parameters and supported unit declarations.

Do not introduce a geographic or atmospheric environment interface.

### Geometry

Convert actual antenna positions to geographic coordinates.

Calculate:

$$
h_i=altitude_i-seaLevelAltitude
$$

Use existing:

```cpp
wgs84::greatCircleDistance(...)
wgs84::MEAN_RADIUS
```

Define:

| Quantity | Purpose |
|---|---|
| Surface distance \(d_s\) | Input to P.526 diffraction |
| Actual slant distance \(d_r\) | Free-space reference |
| Existing propagation distance | Existing arrival-time calculation |
| Effective Earth radius \(a_e\) | Diffraction/refraction approximation |

$$
a_e=kR_E
$$

The effective radius must not alter physical vessel coordinates, actual antenna heights or ordinary propagation timing.

Use the explicit INET integration convention:

$$
G_{\mathrm{FS}}=
\left(\frac{\lambda}{4\pi d_r}\right)^2
$$

Apply the P.526 additional diffraction contribution calculated using surface distance.

### Numerical procedure

Use the self-consistent-unit equations of the pinned recommendation.

| Calculation | Reference |
|---|---|
| Surface admittance | Equations 11–12 |
| Diffraction field relative to free space | Equation 13 |
| Normalized distance and heights | Equations 14–15 |
| Surface and polarization factor | Equation 16 |
| Distance term | Equations 17a–17b |
| Height gain and lower limit | Equations 18–18b |
| Marginal LOS distance | Equation 21 |
| Path clearance | Equations 22–22e |
| Required clearance | Equation 23 |
| Modified effective radius | Equation 24 |
| Below-horizon interpolation | Equation 25 |

Evaluate:

1. At or beyond marginal LOS: §3.1.1 calculation.
2. Below marginal LOS with sufficient clearance: zero additional diffraction loss.
3. Below marginal LOS with insufficient clearance: modified-radius calculation and interpolation.
4. Negative marginal contribution in the specified interpolation procedure: zero additional loss as required by the selected method.

Recalculate all radius-dependent quantities using the modified radius when required.

### Valid domain

For the selected diffraction procedure:

- Frequency at least 10 MHz.
- Positive effective-radius factor.
- Positive antenna heights in the initial maritime domain.
- Valid surface electrical properties.
- Nonnegative conductivity.
- Normalized surface admittance \(K\leq1\) whenever the §3.1.1 numerical method is evaluated.

Do not reject small positive \(K\) merely because the surface electrical properties become negligible.

Evaluate the admittance restriction using the applicable effective radius, including the modified radius where required.

Do not implement LFMF-SmoothEarth.

If \(K>1\) requires that procedure, report the configuration as unsupported.

Document the first-term residue-series approximation and its applicable accuracy conditions.

### Co-located and vertical geometry

Distinct radio chains may be co-located, and distinct antennas may have identical latitude and longitude but different altitudes.

Use:

| Geometry | Policy |
|---|---|
| Identical physical antenna positions | Unity attenuation factor |
| Nonzero slant distance and zero surface distance | Bounded free-space reference, with zero additional diffraction |
| Supported positive surface distance | P.526 calculation |

For the zero-surface-distance case:

$$
G=
\min\left(1,
\left(\frac{\lambda}{4\pi d_r}\right)^2
\right)
$$

For ordinary short paths with positive surface distance, use the selected P.526 clearance procedure.

Do not introduce a separate one-wavelength model-selection boundary.

These degenerate-geometry policies are integration approximations, not near-field antenna coupling models.

### Complete attenuation

For additional diffraction loss \(A\) in dB:

$$
G_{\mathrm{raw}}=
G_{\mathrm{FS}}10^{-A/10}
$$

Return:

$$
G=\min(1,G_{\mathrm{raw}})
$$

for valid finite nonzero-distance calculations.

The saturation enforces the existing passive attenuation contract.

Do not use it to conceal invalid intermediate results or substitute for the prescribed P.526 branches.

Do not double-count free-space loss, coherent reflection, antenna gain, receiver sensitivity or PER.

### Reception lifetime and filtering

Resolve endpoint geometry during `computeReceptionPathLoss()`.

Retain necessary values rather than unsafe references to transmission, arrival or radio objects.

Evaluate frequency-dependent calculations through the existing reception path-loss interface.

Repeated evaluation at the same frequency must be deterministic and independent of evaluation time.

Return unspecified distance-only loss and range where geometry is required.

For mandatory maritime configurations:

```ini
radioMedium.rangeFilter = ""
```

Additionally:

- Leave explicit maximum communication and interference range overrides unspecified.
- Do not enable a neighbor cache requiring a finite model-derived range.
- Verify that the effective `MediumLimitCache` interference range is unspecified.
- Preserve existing listening and radio-mode filtering.

Support for arbitrary finite-range filtering is deferred.

Do not modify generic radio-medium filtering solely to extend the model's supported configuration.

### Numerical reference cases

Common inputs:

```text
frequency = 162 MHz
relativePermittivity = 80
conductivity = 5 S/m
effectiveEarthRadiusFactor = 4/3
physical Earth radius = wgs84::MEAN_RADIUS
propagation speed = 299792458 m/s
```

Expected additional diffraction losses, excluding free-space attenuation:

| Heights | Surface distance | Polarization | Expected loss |
|---|---|---|---:|
| 20/20 m | 1 km | V | 0 dB |
| 20/20 m | 2.8 km | V | 0 dB |
| 20/20 m | 2.85 km | V | 0.172 dB |
| 20/20 m | 5 km | V | 5.606 dB |
| 5/5 m | 18.430 km | V | 37.012 dB |
| 5/5 m | 18.440 km | V | 37.019 dB |
| 5/5 m | 30 km | V | 43.470 dB |
| 5/5 m | 30 km | H | 49.491 dB |
| 10/30 m | 40 km | V | 32.844 dB |
| 20/50 m | 50 km | V | 26.539 dB |

For the 5 m / 5 m case:

$$
d_{\mathrm{LOS}}\approx18\,433.316\ \mathrm{m}
$$

Preserve an independent reference generator:

```text
tests/unit/reference/spherical_earth_diffraction_reference.py
```

The generator identifies the pinned equations, physical constants and units, and reproduces the reference values independently of production C++.

Freeze the actual test expectations after checking reference provenance.

Do not automatically regenerate expected values from production behavior.

### Tests

```text
tests/unit/SphericalEarthDiffractionPathLoss_1.test
tests/module/SphericalEarthDiffractionPathLoss_1.test
```

Verify:

- Every selected calculation branch.
- Adequate-clearance and interpolation transition.
- Below- and beyond-horizon transition.
- Both polarizations.
- Asymmetric antenna heights.
- Reciprocal geometry.
- Effective-radius factors 1 and 4/3.
- Frequency dependence.
- Admittance applicability restriction.
- Co-located antennas.
- Vertical geometry.
- Short-distance output bounds.
- Repeated evaluation consistency.
- Complete attenuation and actual antenna geometry.
- Effective unrestricted interference-range configuration.

Use 0.1 dB agreement for independently calculated reference attenuation.

### Verification

```bash
opp_run_unit_tests -m debug \
    -f 'SphericalEarthDiffractionPathLoss_1\.test$'

opp_run_module_tests -m debug \
    -f 'SphericalEarthDiffractionPathLoss_1\.test$'
```

Verify operation with AIS disabled.

### Release note

```text
doc/whatsnew/compatible/wireless-spherical-earth-diffraction.txt
```

### Acceptance

The supported P.526 procedure is correctly integrated with existing geographic and radio contracts.

The model respects the attenuation-factor contract, handles co-located radio chains and does not impose a hard radio-horizon cutoff or arbitrary wavelength-based transition.

Numerical correctness does not constitute empirical maritime propagation validation.

---

## 21. C18 — Validate and demonstrate maritime propagation models

### Purpose

Establish end-to-end physical attenuation correctness independently of AIS MAC behavior.

### Artifacts

```text
showcases/wireless/maritimepropagation/
    MaritimePropagation.ned
    omnetpp.ini
    doc/index.rst
```

Add validation configurations under:

```text
tests/validation/wireless/maritimepropagation/
```

Extend:

```text
python/inet/test/validation.py
```

Reuse the existing `ValidationTestTask` organization.

Use one authoritative NED reference-network definition. Validation and showcase configurations reference that same network.

Do not duplicate the network topology and radio composition.

### Configurations

| Configuration | Model |
|---|---|
| `FreeSpace` | Existing free-space reference |
| `LossyFlatSea` | C16 |
| `SphericalEarth` | C17 |

Use stationary generic radios, fixed transmissions, isotropic antennas and explicitly configured transmit power.

Use no interfering traffic for the basic link-budget comparisons.

### Reuse existing received-power result filter

The existing `src/inet/common/ResultFilters.cc` registers:

```text
receptionMinSignalPower
```

Its implementation obtains the minimum received-signal power from the reception analog model.

For the scalar analog representation, this is the modeled desired-signal power.

Use the existing result filter in an experiment-local NED statistic, for example:

```ned
@statistic[desiredSignalPower](
    source=receptionMinSignalPower(receptionEnded);
    record=vector;
    unit=W);
```

Define the statistic in an experiment-local NED radio type extending the existing `GenericRadio` if required by NED composition.

This requires no new C++ measurement listener, no separate library and no AIS dependency.

Verify the actual statistic declaration and result-recording behavior in the fixture.

Do not use `SignalPowerInd` as a substitute for isolated desired-signal power.

### Reference values

For transmit power \(P_t\), antenna gains and verified total path loss:

$$
P_r=P_t+G_t+G_r-L
$$

Use compatible logarithmic units.

For the C16 1 km vertical reference:

$$
P_t=1\ \mathrm{W}=30\ \mathrm{dBm}
$$

$$
P_r=30-81.598=-51.598\ \mathrm{dBm}
$$

Configure antenna gains and additional losses consistently with this reference.

Require actual recorded reception observations. An absent power vector is not a zero-power measurement.

For the numerical reference links, configure an appropriate receiver capable of producing the required completed reception observations. Keep these generic physical-validation receiver parameters separate from the operational AIS scenarios.

### Verification

| Claim | Criterion |
|---|---|
| Free-space received power | Within 0.01 dB |
| Lossy two-ray received power | Within 0.1 dB |
| Spherical diffraction received power | Within 0.1 dB under matched numerical assumptions |
| Generic feature isolation | Operates with AIS disabled |

Register specific validation tasks and confirm the installed runner's accepted selectors.

Proposed invocation:

```bash
opp_run_validation_tests -m debug \
    -w 'maritimepropagation' \
    -c 'FreeSpace|LossyFlatSea|SphericalEarth'
```

Record actual selector discovery and execution results.

### Acceptance

The generic radio integration reproduces independently established link-budget calculations using existing result-recording infrastructure.

The showcase presents the physical behavior without duplicating the validation network.

C19 consumes this evidence rather than repeating the same generic physical validation.

---

## 22. C19 — Demonstrate maritime coverage and vessel tracking

### Purpose

Evaluate how verified propagation mechanisms affect AIS reception, distributed channel access and observer-local information freshness.

Reuse C10 traffic scenarios, C13 analysis and existing maritime mobility components.

### Artifacts

```text
showcases/ais/vesseltracking/
    AisVesselTrackingShowcase.ned
    omnetpp.ini
    doc/index.rst
```

Extend the AIS user guide and existing showcase index.

Reuse the traffic-density network for the matched multi-vessel comparison where its composition supports the required geometry.

Do not introduce another general maritime traffic network.

### Required configurations

| Configuration | Purpose |
|---|---|
| `ReliableTracking` | Regular received reports and prediction |
| `TrackingOutage` | Increasing age, stale and expired observations, recovery |
| `ManeuveringVessel` | Limitations of short-horizon prediction |
| `FreeSpaceCoverage` | AIS free-space reference |
| `LossyFlatSeaCoverage` | AIS lossy reflection |
| `SphericalEarthCoverage` | AIS smooth spherical-Earth diffraction |
| `AntennaHeightCoverage` | Coverage sensitivity to antenna height |
| `FleetCoverageFreeSpace` | Multi-vessel free-space reference |
| `FleetCoverageMaritime` | Matched multi-vessel maritime propagation |

### Experiment A — Tracking accuracy

Use an explicit linear trajectory for reliable prediction and a piecewise trajectory changing direction or speed for the maneuver case.

Use independently calculable motion or selected recorded mobility positions as ground truth.

Evaluate actual tracker queries on a one-second grid.

Report usable last-position error, conditional prediction error, tracking availability and prediction availability.

Do not recreate the tracker offline to obtain these actual-implementation measurements.

### Experiment B — Actual tracker outage

Use the existing `ScenarioManager` lifecycle mechanism.

Configure one transmitting vessel and one continuously operational observing station.

Use stable underway movement and reliable reception.

Initial settings:

```ini
staleAfter = 15s
expireAfter = 25s
predictionHorizon = 20s
```

Stop the transmitting vessel around 150 seconds and restart it around 240 seconds.

Choose lifecycle operation times that avoid a required assertion about truncating an already modeled burst.

Allow for existing startup/listening behavior after restart.

Use an initial simulation duration of 360 seconds.

Verify the actual observing tracker exhibits:

- Increasing reception age.
- Stale position status.
- Prediction becoming unavailable.
- Expired position status.
- Recovery after a valid new report.

No production packet-loss injection framework is required.

### Experiment C — Analytical temporal loss comparison

Use twelve position information opportunities generated at:

```text
0, 10, 20, ..., 110 seconds
```

Successful delivery delay: one second.

Compare:

```text
A: R R L R R L R R L R R L
B: R R R R R R R R L L L L
```

Observation window:

```text
[1,121) seconds
```

Position expiration threshold: 25 seconds.

| Metric | Sequence A | Sequence B |
|---|---:|---:|
| Delivery ratio | 8/12 | 8/12 |
| Observation coverage | 100% | 100% |
| Mean AoI | 9.333333 s | 14.333333 s |
| Tracking availability | 100% | 79.166667% |

Add these exact analytical cases to `test_tracking.py`.

This establishes the effect of temporal loss patterns on information freshness without requiring a stochastic simulation.

Do not claim prediction-error differences without an appropriate movement scenario.

### Experiment D — Single-link propagation comparison

Use stationary AIS reference geometries.

Initial vessel antenna height: 5 m.

Initial shore antenna height: 10 m.

Evaluate:

| Distance | Intended comparison |
|---|---|
| 1 km | Short link |
| 5 km | Reflection and below-horizon behavior |
| 20 km | Low-antenna horizon effects |
| 40 km | Longer maritime link |

Use valid stationary AIS reporting configurations, such as anchored Class A vessels.

Use an initial duration of 900 seconds to include multiple reporting cycles.

Use locally anchored Cartesian geometry with valid geographic reporting for flat-sea reflection.

Use explicit WGS84 ECEF geometry and antenna altitudes for spherical-Earth diffraction.

Provide corresponding free-space references for both coordinate representations.

Match physical antenna positions and distances within documented approximation tolerances.

Report:

- Desired received signal power for the observed reception population.
- Position-report delivery.
- Unthresholded arrival occupancy.
- Mean AoI and observation coverage.

Do not require meaningful contention, intentional reuse or Class B SO congestion in an isolated vessel-to-shore link.

Those effects are evaluated in Experiment F.

For isolated physical link-budget correctness, use C18's controlled validation results.

### Experiment E — Antenna-height comparison

Use shore heights of 10, 30 and 50 metres in otherwise matched reference scenarios.

Initially use a 20 km link.

Evaluate free space and spherical-Earth diffraction.

Preserve the vessel navigation-reference position.

Report observed delivery and freshness differences without inferring a universal AIS communication range.

### Experiment F — Matched multi-vessel propagation comparison

This experiment establishes the connection between propagation, reception, local slot knowledge and channel access.

Reuse the traffic-density scenario composition.

Provide:

```text
FleetCoverageFreeSpace
FleetCoverageMaritime
```

Use the same WGS84 ECEF scene for both configurations.

Select:

| Parameter | Initial value |
|---|---|
| Fleet | 100 Class A vessels plus one Class B SO observation vessel |
| Distribution | Four clusters of 25 Class A vessels |
| Cluster geometry | Square arrangement, initially 30 km between adjacent cluster centers |
| Intra-cluster spacing | 100 m |
| Class A movement | Stable 5 m/s underway |
| Class B SO movement | Stable 8 m/s |
| Vessel antenna height | 5 m |
| Shore antenna height | 30 m |
| Shore location | Near the center of the cluster arrangement |
| Class B SO observation vessel | In one of the clusters |
| Receiver model | Threshold |
| Initial duration | 900 s |
| Initial seed | 0 |

Use explicit timestamped geographic tracks where necessary.

Generate navigation and antenna trajectories from the same authoritative horizontal trajectory and timestamps.

Use:

- `FreeSpacePathLoss` for the reference.
- `SphericalEarthDiffractionPathLoss` for the maritime alternative.

Keep physical geometry, traffic profiles, transmit powers, receiver parameters and configured random seeds equivalent.

Use the existing AIS geographic, mobility and antenna configuration mechanisms.

Before the integrated runs, evaluate representative inter-cluster link geometries using the independently verified propagation calculations.

Confirm whether the models produce meaningfully different modeled reception relationships under the selected receiver configuration.

If the initial geometry does not distinguish the models, permit one documented adjustment to the cluster separation based on reference link budgets. Use the adjusted geometry for both configurations.

Do not arbitrarily tune sensitivity or reporting rates to force a desired conclusion.

### Matched comparison metrics

| Metric | Observer |
|---|---|
| Position-report delivery ratio | Shore station |
| Desired-signal power for completed receptions | Selected shore and Class B SO receivers |
| Local previous-frame allocation occupancy | Class B SO observation vessel |
| Candidate availability and reuse-related decisions | Selected Class A and Class B SO vessels |
| Reporting cadence | Selected source classes |
| True AoI and observation coverage | Shore station |
| Tracking availability and position error | Shore tracker where applicable |

Use existing C4 congestion observations at the Class B SO station.

Do not introduce a general slot-map monitoring API solely to report the same metric at the shore.

Do not require a particular congestion-state transition or reuse outcome.

Report whether the changed propagation model changes reception relationships and subsequent access observations.

If the experiment does not establish a meaningful difference, report that result and its conditions. Do not claim a causal effect that was not observed.

### Experiment G — Load and freshness

Reuse representative C10 low- and high-load configurations.

Enable one selected shore tracker and the required detailed recording.

Do not repeat the entire scalability campaign with tracking enabled.

### Receiver models

Demonstrate threshold and calibrated GMSK reception in selected integrated cases.

Do not execute the complete Cartesian product of propagation models, antenna heights, distances, fleet sizes and reception models.

### Verification

Execute the named configurations using explicit configuration and run selectors.

```bash
inet -u Cmdenv -c ReliableTracking -r 0
inet -u Cmdenv -c TrackingOutage -r 0
inet -u Cmdenv -c ManeuveringVessel -r 0

inet -u Cmdenv -c FreeSpaceCoverage -r 0
inet -u Cmdenv -c LossyFlatSeaCoverage -r 0
inet -u Cmdenv -c SphericalEarthCoverage -r 0

inet -u Cmdenv -c FleetCoverageFreeSpace -r 0
inet -u Cmdenv -c FleetCoverageMaritime -r 0
```

Execute required additional distance and height iterations according to the actual parameter mapping.

Use C10's bounded resource policy for expensive integrated cases.

Execute C13 analytical tests before interpreting results.

Add representative smoke or fingerprint coverage according to repository practice.

### Acceptance

The integrated experiments evaluate:

- Propagation and reception.
- Antenna-height sensitivity.
- Reception loss and information freshness.
- Actual tracker outage and recovery.
- Propagation-dependent reception relationships, local slot knowledge and channel access.

The matched multi-vessel experiment is required to support claims about propagation–MAC interaction.

Results distinguish numerical model correctness, deterministic scenario observations, statistical conclusions and empirical validation.

Historical AIS tracks are not treated as complete records of transmitted and lost radio packets.

---

# 23. Common measurement and analysis definitions

## 23.1. Offered RF airtime

For transmission intervals \(I_i\) and observation window \(W\):

$$
T_{\mathrm{offered}}(f,W)
=
\sum_i|I_i\cap W|
$$

Use the modeled RF intervals represented by existing transmission objects, including their modeled ramp contribution.

Do not substitute allocated TDMA slot durations.

The normalized sum can exceed 100%.

If a configuration includes transmission abortion, distinguish the modeled medium burst interval from separately observable local abortion behavior.

Do not assume aborting the local radio truncates an already created medium transmission.

## 23.2. RF arrival occupancy

$$
U_{\mathrm{arrival}}(r,f,W)
=
\frac{\left|\bigcup_i(I_i\cap W)\right|}{|W|}
$$

Use C3 cached arrival observations and the specified source population.

The result lies between zero and one.

This is an unthresholded temporal occupancy measure, not an energy-detection or local saturation measure.

## 23.3. Local slot-map occupancy

For the preceding frame evaluated by the existing Class B SO congestion procedure:

$$
U_{\mathrm{map}}
=
\frac{N_{\mathrm{distinct\ known\ allocated\ slots}}}
{N_{\mathrm{evaluated\ slots}}}
$$

For two nominal AIS frequencies, the denominator is 4,500.

Preserve the evaluated frame number, physical frequencies and observation time.

Do not introduce network-wide periodic snapshots.

## 23.4. Position-report delivery ratio

Select eligible position transmissions by actual RF start in \([t_0,t_1)\).

Define eligibility independently of successful reception.

Allow a drain interval covering final included bursts, propagation and report delivery.

For the initial geographically bounded scenarios, use a one-second drain interval only after verifying that it exceeds the maximum relevant modeled completion delay.

$$
P_{\mathrm{delivery}}(r)=
\frac{N_{\mathrm{eligible,delivered}}(r)}
{N_{\mathrm{eligible,transmitted}}}
$$

Count each selected transmission at most once per receiver.

Count complete, eligible transmissions without delivery as unsuccessful.

Do not exclude unmatched selected transmissions to improve the ratio.

Reject incomplete recordings and ambiguous delivery associations.

## 23.5. Recording scope

| Scope | Intended use |
|---|---|
| Minimal | Large-fleet runtime and memory |
| Detailed | Selected receiver delivery, arrival occupancy and AoI |
| Tracker samples | Actual selected observer state and position-error evaluation |
| Focused debugging | Small deterministic access-verification fixtures |

Use ordinary INET statistics for independent counters and scalar/vector observations.

Use structured records only where identities and exact event relationships must be preserved.

Do not record full candidate membership throughout scalability runs.

## 23.6. Analysis reproducibility

Follow the canonical `analyze-simulation-results.md` procedure.

Define the estimand, complete condition key, observation population, measurement window, reduction, weighting and independent repetition identifier before analysis.

Preserve pre-window state.

Report missing, ambiguous or incompatible observations.

Compute uncertainty across independent runs, not individual correlated packets.

---

# 24. Dependency structure

```mermaid
flowchart TD
    C1[Baseline and retention limits C1]

    C1 --> C2[Observation and correlation C2]
    C2 --> C3[Arrival and occupancy C3]
    C1 --> C4[MAC observations C4]

    C1 --> C5[Sync verification C5]
    C4 --> C6[Reuse verification C6]
    C1 --> C7[Selector verification C7]
    C1 --> C8[Timer verification C8]

    C3 --> C10[Traffic experiments C10]
    C4 --> C10
    C5 --> C10
    C6 --> C10
    C7 --> C10
    C8 --> C10

    C1 --> C11[Tracker C11]
    C11 --> C12[Prediction C12]
    C2 --> C13[AoI and tracking evaluation C13]
    C12 --> C13
    C12 --> C14[Visualizer and verification config C14]

    C1 --> C15[Antenna mobility C15]
    C1 --> C16[Lossy reflection C16]
    C1 --> C17[Spherical diffraction C17]

    C16 --> C18[Generic validation C18]
    C17 --> C18

    C10 --> C19[Integrated AIS evaluation C19]
    C13 --> C19
    C14 --> C19
    C15 --> C19
    C18 --> C19
```

C2 owns correlation and its tests.

C3 owns occupancy calculations and their tests.

C4 owns MAC observations and their direct verification.

C10 consumes these existing capabilities.

C13 introduces information-age calculation and selected actual tracker observations.

C14 introduces its own tracker-enabled verification configuration.

C18 uses the existing generic received-power result filter.

No earlier commit depends on analysis functionality or experimental configurations introduced later.

---

# 25. Conditional protocol corrections and verification debt

C5–C8 establish additional verification. They do not assume defects.

If a test establishes a genuine protocol defect:

1. Identify the exact normative requirement.
2. Trace the reachable production path.
3. Record the observed incorrect result.
4. Design the smallest correction.
5. Introduce a stable commit entry with dependencies and affected files.
6. Specify exact regression fixtures and assertions.
7. Assign the commit-specific reviewer document under `tests/protocol/ais/`.
8. Demonstrate parent failure and corrected success.
9. Obtain applicable approval for material revisions and recorded expectation changes.

Follow `TR-PLAN-PROTOCOL`.

The final causal correction commit contains its production repair, regression tests and reviewer document.

Do not leave newly failing intermediate commits in the final series.

### Standards evidence

C5–C8 use existing normative catalog identifiers and feature mappings.

The corresponding check descriptions remain standards-derived.

Current implementation behavior belongs in model evidence and test explanations, not in normative catalog definitions.

Update the existing checks, results and coverage artifacts in the applicable causal commits.

### Verification outcomes

| Outcome | Treatment |
|---|---|
| New test passes | Verified within its scope |
| New test reveals confirmed defect | Repair or explicitly approve a deferred limitation |
| Test cannot execute | Unverified; record the reason |
| Fixture cannot reach a claimed normative behavior | Record and classify the tooling limitation under the standards-derived expected-failure procedure |
| Intended check not yet implemented | Explicit verification debt |
| Standard interpretation unresolved | Block the affected claim |
| Behavior outside agreed support scope | Documented exclusion |

Do not silently remove claimed normative behavior from the verification inventory because it is difficult to test.

Do not declare ordinary near-term repairs as expected failures merely to retain a green intermediate commit.

---

# 26. Outstanding prerequisites and decision boundaries

| Commit | Remaining prerequisite | Required response if unsatisfied |
|---|---|---|
| C2 | Actual admission/RF timestamp relationship and unambiguous position correlation | Revise correlation design; no speculative tags |
| C3 | Cached arrival availability at `signalAdded` | Restrict observation scope or use an existing suitable monitoring mechanism |
| C4 | Actual structured signal and result-recording conventions | Resolve declarations and consumer contracts |
| C5–C8 | Fixtures reach their stated normative conditions | Correct fixtures or revise the plan; preserve normative assertions |
| C11 | Actual lifecycle and conditional submodule integration | Resolve before dependent implementation |
| C13 | Selected tracker sampling and equal-time observation ordering | Verify the experiment contract; do not modify tracker semantics |
| C15 | Effective antenna mobility path resolution | Correct NED configuration |
| C16–C17 | Conductivity unit syntax and independent reference artifact conventions | Resolve declarations and reference paths |
| C16–C17 | Co-located and short-distance integration behavior | Verify bounded attenuation through production radio paths |
| C17 | Geographic reference and effective unrestricted interference range | Restrict or revise dependent configurations |
| C18 | Actual NED result-filter declaration and validation-runner selectors | Establish executable focused verification |
| C19 | Matched fleet geometry produces useful propagation comparison | Adjust once from reference calculations or report the limitation |

These are explicit implementation and local-environment prerequisites, not authorization to introduce arbitrary additional mechanisms.

Where an unresolved fact changes component ownership, public contracts, supported behavior or acceptance criteria, update the plan before implementing the dependent change.

Independent approved work may continue.

The matched fleet uses horizontal polarization for the spherical-Earth case.
Vertical polarization exceeded the selected P.526 numerical procedure's
admittance domain on some short intra-cluster links. Both fleet scenarios use
the same shipped horizontal waypoints and times for navigation and antenna
mobility. The paired inputs are runnable in a clean checkout and reproducible
from their generator.

Both HighLoad populations and the 1,000-vessel RegionalScalability run stopped
at the 15-minute wall limit. HighLoadFreshness was verified through a 120-second
integration run. See the [traffic evidence](../../doc/project/evidence/model/ais/results.md#traffic-density-and-scalability)
for the completed populations, actual cutoffs, and measured results.

---

# 27. Documentation and final verification

Use existing authoritative documentation locations.

| Information | Location |
|---|---|
| Plan and decisions | `plan/done/ais-maritime-validation.md` |
| Normative statements | Existing standards catalogs |
| Protocol feature mapping and checks | `doc/project/evidence/protocol/ais/` |
| Executed results | `doc/project/evidence/model/ais/results.md` |
| Coverage and limitations | `doc/project/evidence/model/ais/coverage.md` |
| Protocol reviewer documents | `tests/protocol/ais/` |
| Public interfaces | NED and C++ declarations |
| Configuration guidance | User guide and showcase documentation |
| User-visible changes | `doc/whatsnew/` |

Follow `run-the-gates.md` before every push, including the applicable change-selected test-map procedure.

Verify:

- Fresh debug and release builds.
- AIS-disabled builds.
- AIS enabled without visualization.
- Directly related and integration-level AIS protocol tests.
- Tracker and prediction verification.
- Offline association, occupancy and AoI tests.
- Propagation unit, module and validation tests.
- Co-located-radio integration behavior.
- Effective unrestricted interference-range configuration.
- Instrumentation neutrality.
- Representative scalability results.
- Release notes and correct commit classifications.
- Required permissions for recorded-expectation changes.

Run the general T4 semantic checklist against the actual changes.

Report actual passes, expected failures, unexpected failures, setup errors, zero-case selections and unexecuted tests separately.

Do not claim unexecuted GUI checks or numerical validation results as passed.

Move the plan to `plan/done/` only according to the repository's landing procedure.

## Verify the AIS statistical references on the fork

From a clean checkout of `mgonzalezlopezudc/inet:inet-ais`, load the
OMNeT++, INET and `opp_repl` environments, then build and run the five AIS
comparisons.

```bash
make -j"$(nproc)" MODE=release
bash _scripts/github/checkout-ais-fork-statistics.sh
opp_run_statistical_tests --load . -p inet -m release --no-build \
  -w '^examples/ais$' -i '^omnetpp\.ini$' \
  -c '^(ChartedMixedFleet|CongestedHarbor|GmskReception|MixedFleet|ShoreControl)$' -r 0
doc/project/enforcement/check-baselines.sh b80dd49cd8..HEAD \
  --baseline-repository statistical=statistics
```

The setup uses upstream `master` to resolve baseline history and fetches
`Statistical-Baseline` pin data from `mgonzalezlopezudc/statistics:inet-ais`.
It checks out the baseline that the resolver derives for the current source
commit, including a local replay when the statistics and source bases differ.
On GitHub Actions, manually run **Test: statistical** on the fork's
`inet-ais` branch with the pull-request field empty to run the same five
configurations.

---

# 28. Definition of completion

| Capability | Required evidence |
|---|---|
| Reproducible updated baseline and retention limitations | C1 |
| Transmission, reception and delivery observations | C2 |
| Exact position-report association | C2 |
| Cached RF arrival occupancy | C3 |
| Slot and access observations | C4 |
| Targeted protocol verification | C5–C8 |
| Congestion and scalability | C10 |
| Observer-local tracking | C11 |
| Geographic prediction | C12 |
| Information freshness and actual tracker evaluation | C13 |
| Tracker-enabled visualization | C14 |
| Independent antenna geometry | C15 |
| Lossy coherent reflection | C16 |
| Smooth spherical-Earth diffraction | C17 |
| End-to-end propagation validation | C18 |
| Integrated AIS experiments | C19 |
| Matched propagation–channel-access comparison | C19, Experiment F |

Mandatory behavior must be implemented and verified within its declared supported scope.

Any confirmed defect requiring repair must receive a concrete planned correction and its applicable verification artifacts.

Documented exclusions, unverified claims and approved deferred limitations must remain distinguishable from verified functionality.

Extended research campaigns and optional environmental models are not software completion requirements.

Apply the repository's controlling design principle:

**DO NOT HARM. DO NOT OVERENGINEER.**
