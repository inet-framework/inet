# Implement JANUS and reusable underwater acoustic communication in INET

> **Kind:** procedure · **Status:** draft · **Seal:** none · **Owns:** — · **Stands on:** [planning.md](../../doc/project/rule/planning.md), [add-a-protocol.md](../../doc/project/guide/add-a-protocol.md), [derive-tests-from-a-standard.md](../../doc/project/guide/derive-tests-from-a-standard.md)

**Revision 8 — reviewed design and verification plan.** The active `inet-janus` checkout and local `inet-ais` start from `798bac698bd269529a739211c46895a9f713c741` in `mgonzalezlopezudc/inet`. This is the pinned base for the topic. The plan was reviewed with a local `AGENTS.md` change. Implementation approval was given in the conversation on 2026-12-07 by the instruction “proceed” following the revision 8 review. The [verification record](../../doc/project/evidence/model/janus/results.md) identifies which planned checks ran.

## 1. Scope and compatibility

Build a reusable acoustic medium and a baseline JANUS node for simulations of underwater sensors, mobile platforms and surface buoys. For example, an idle sensor 150 m from a listening buoy starts transmitting 2.2 s after acquiring a message. The buoy receives the signal 100 ms later and can deliver the eight-byte message after the 1.1 s signal completes. Other transmitters can delay access or prevent reception. The medium models 3D propagation, attenuation, noise and interference. The radio enforces half-duplex operation. The model includes packet inspection, fixed-background energy sensing, contention, receive-side scheduling and head-of-line emergency access, with a traffic application, reusable node and three runnable examples.

Use ANEP-87 Edition A Version 1 (March 2017) consistently. The complete revised edition has not been verified. This is a partial abstract protocol model, not an interoperable physical modem, complete standards implementation or calibrated range predictor. Defer explicit FH-BFSK and FEC/interleaving/decoding, cargo, wake-up signaling, sender-side scheduled service, adaptive background estimation, realistic acquisition/capture, PER calibration, multipath, Doppler, runtime lifecycle operations, IP/routing, energy-management models and AIS/JANUS gateways. Support rectangular or piecewise-constant temporal power and spectral functions compatible with existing dimensional integration. Arbitrary time-varying waveforms are outside the initial supported contract.

The contribution is additive and optional. Existing AIS and INET configurations, public contracts and recorded trajectories are intended to remain unchanged when the new features are unused. No core modification or edit under the sealed `src/inet/common/packet/` subtree is authorized. Keep acoustic infrastructure independent of JANUS; JANUS must not depend on AIS. Use existing registrations instead of central dispatch changes.

## 2. References and prerequisites

Use ANEP-87 Edition A Version 1 (March 2017) as the normative source. The locators in this plan use one-based physical PDF pages, including the front matter. The JANUS reference toolkit is a candidate for an independent packet oracle. Verify its revision, supported operations and licensing under P2. The simulation has no runtime dependency on it. [ANEP-87 source](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf) · [JANUS reference toolkit](https://github.com/janus-uw/reference)

Follow the project guidance in the pinned checkout. `PR-SERIES-PLAN` and `TR-PLAN-PROTOCOL` apply to this plan independently of the draft approval process. Record the scope of any approval and follow the baseline-change procedure if an existing recorded expectation needs replacement. [Project map](../../doc/project/README.md) · [Baseline change procedure](../../doc/project/guide/change-a-baseline.md)

Use the existing topic checkout. Before implementation, compare its HEAD to the pinned base and inspect local changes. Keep the approved pin if `inet-ais` has advanced.

```sh
git remote get-url origin
git branch --show-current
test "$(git rev-parse HEAD)" = 798bac698bd269529a739211c46895a9f713c741
git status --short
```

Record the OMNeT++, compiler and test-tool versions and relevant local changes. Read-only preparation precedes approval; approved independent steps may proceed once their prerequisites are satisfied.

| ID | Required resolution | Blocks |
|---|---|---|
| P1 | The pinned source, examples and test trees have no JANUS or underwater acoustic path-loss files under those names. Confirm effective feature configuration and check for reusable components under other names. | C1–C3 |
| P2 | Pin and execute independent JANUS oracle; establish version, command, input/output vectors and redistribution rights; verify interval-table interpretation against source. | C3 |
| P3 | Compile/run exact existing dimensional integration specialization in §5; verify rectangular signals, partial overlaps and cache retention. | C5 |
| P4 | Verify staged initialization, queue and radio callbacks, and that same-time delivery of a valid announcement reaches the MAC before a completed-window access decision. | C6, C9, C10 |
| P5 | Pin contention RNG inputs and expected draws for the C6 scenarios. Verify the fixture hits both acceptance and rejection and that prohibited boundaries consume no draw. | C6 |
| P6 | Confirm installed runner selectors, default feature-state/exclusion conventions, isolated builds, test fixture dependencies, fingerprint ingredient selection and smoke discovery. | Associated commits |
| P7 | Build unchanged base, execute directly relevant existing AIS/wireless/queueing cases; record baseline revision, modes, failures and relevant test map. | Production changes |

If verification exposes a shared dependency change, record the failing scenario and affected caller before revising the commit series.

### Standards processing pipeline

Reuse the IEEE and AIS workflow for evidence. Identify the edition and source hash, extract page-preserving text, check clause and table locators against the PDF, then derive the document catalog, protocol features and English checks. Model coverage and run results consume those checks. This gives JANUS the same traceability from a test result to a printed requirement. [Standards-to-tests procedure](../../doc/project/guide/derive-tests-from-a-standard.md) · [AIS standards map](../../doc/project/evidence/protocol/ais/standards.md)

`inet_process_standards` uses reviewed document profiles. Its AIS profile demonstrates that the indexing and retrieval tools extend beyond IEEE. A build probe on the ANEP-87 PDF returned “no reviewed document profile.” For C0, use page-bounded `pdftotext -layout` output from a permitted local copy, then visually verify the selected pages. Keep sources and extractions outside the INET source tree and record the edition, hash, locator, extraction command and any transcription decisions. For example, run `pdftotext -layout -f 33 -l 36 anep-87-eda-v1.pdf -` and compare the Annex B and C tables with their following formula pages. The reviewed public copy has 38 pages and SHA-256 `df846a438cb21211ca2fa5beb63cf67ebf38c45920477a46cff9f9d05cd536fb`.

A dedicated ANEP-87 profile is worthwhile if additional editions or repeated cross-reference queries make manual indexing costly. A separate tooling change can reuse document fingerprints, page spans, search and lookup. It would need tests for Chapter 2 section nesting, Roman-numeral object labels, Annex B/C table columns and formula pages before C0 could cite canonical node IDs. The page-located workflow is enough for the current single-edition scope.

## 3. Architecture

```mermaid
flowchart TB
    subgraph NODE[JanusNode]
        APP[JanusApplication] --> Q[PacketQueue]
        Q --> MAC[JanusMac]
        MAC --> APP
        MAC <-->|Packets and radio control| R[JanusRadio]
        R --- TX[JanusTransmitter]
        R --- RX[JanusReceiver]
        MOB[IMobility] --> R
    end
    R <--> MED[AcousticRadioMedium]
    MED --- P[ConstantSpeedPropagation]
    MED --- L[AcousticPathLoss]
    MED --- A[DimensionalMediumAnalogModel]
    MED --- N[IsotropicDimensionalBackgroundNoise]
    MED --- C[VectorCommunicationCache]
```

Reuse `Radio`, `GenericTransmission`, `GenericReceiver` C++, dimensional analog models, `PacketQueue` and `IMobility`. Add `JanusTransmitter : TransmitterBase` because `GenericTransmitter` reads a `GenericPhyHeader`. Follow the existing AIS transmission construction pattern. `JanusRadio`, `JanusReceiver` and `AcousticRadioMedium` are NED declarations that bind existing radio, receiver and medium classes. `JanusMac` owns the access state and reservation intervals. Keep CRC, probability and interval decoding as ordinary functions. [Generic transmitter](../../src/inet/physicallayer/wireless/generic/GenericTransmitter.cc) · [AIS transmitter](../../src/inet/physicallayer/wireless/ais/AisTransmitter.cc) · [Extension and reuse rule](../../doc/project/rule/architecture.md#ar-ext-reuse)

The first class diagram shows packet creation, inspection and queue ownership. The second shows how the PHY and medium reuse existing C++ classes. The NED composition above shows where the classes run.

```mermaid
classDiagram
    IActivePacketSource <|.. JanusApplication
    IActivePacketSink <|.. JanusMac
    FieldsChunk <|-- JanusHeader
    JanusApplication ..> PacketQueue : push
    JanusMac ..> PacketQueue : pull
    JanusMac ..> JanusHeader : validate
    JanusHeaderSerializer ..> JanusHeader : serialize
```

```mermaid
classDiagram
    IRadio <|.. Radio
    TransmitterBase <|-- JanusTransmitter
    SnirReceiverBase <|-- GenericReceiver
    PathLossBase <|-- AcousticPathLoss
    Radio *-- JanusTransmitter
    Radio *-- GenericReceiver
    RadioMedium *-- AcousticPathLoss
```

ANEP-87 Figure I also describes an on-air encoding pipeline. For this simulator, use the existing call sequence: construct the logical fields and CRC, serialize on demand, attach band and duration in the transmitter, decide reception in the radio, then validate the logical packet in the MAC. The 1.1 s duration accounts for the preamble and encoded data without producing samples or coded symbols. This needs neither a runtime processing framework nor IEEE 802.11 MAC machinery. [ANEP-87 Figure I, PDF p. 16](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=16)

### Interaction example: idle sensor and listening buoy

The sensor and buoy are stationary and 150 m apart. Only the sensor generates traffic. Power and sensitivity allow reception, and the channel is idle before departure. Times are expected simulation times in seconds.

```mermaid
sequenceDiagram
    participant A as Sensor application
    participant Q as Sensor queue
    participant M as Sensor MAC
    participant R as Sensor radio
    participant C as Acoustic medium
    participant B as Buoy radio
    participant V as Buoy MAC
    participant D as Buoy application
    A->>Q: 0.0 Push baseline packet
    Q->>M: Queue can be pulled
    M->>Q: Pull the head packet
    loop 22 completed 100 ms windows
        M->>C: Measure mean in-band power
        C-->>M: Background power B
    end
    M->>R: 2.2 Switch to TX and send packet
    R->>C: Emit signal during [2.2, 3.3)
    C->>B: Signal arrives during [2.3, 3.4)
    R-->>M: 3.3 Transmission ended
    M->>R: Restore RX
    B->>V: 3.4 Deliver packet with arrival times
    V->>D: Deliver after protocol, length, version and CRC checks
```

## 4. Acoustic infrastructure and baseline PHY

### Acoustic medium

Reuse `ConstantSpeedPropagation` with configurable default 1500 m/s; delay for stationary nodes is distance divided by sound speed. Use 3D positions, straight-line propagation and INET's existing movement approximations; attenuation uses transmission/reception start positions. No continuous trajectory integration or acoustic refraction/reflections.

Implement `AcousticPathLoss : PathLossBase`, reusing inherited `computeReceptionPathLoss()`. For distance d (m), reference d0 (m), spreading k and frequency f (kHz):

```text
d' = max(d,d0)
alpha(f) = 0.11*f²/(1+f²) + 44*f²/(4100+f²) + 0.000275*f² + 0.003   [dB/km]
TL = 10*k*log10(d'/d0) + alpha(f)*(d'-d0)/1000                       [dB]
G = 10^(-TL/10)
```

Default to d0=1 m and k=1.5. Require finite positive parameters and frequency, and a finite nonnegative distance. Document that the empirical coefficient is intended for frequencies above a few hundred Hz, including the JANUS band. Use `computeDistancePathLoss()` and `computeRange()`. Return NaN for an unspecified frequency or loss as required by the cache. With a specified frequency, gain 0 maps to infinity, gain 1 to d0, and a gain strictly between 0 and 1 is inverted by bounded bisection. Reject gains outside [0,1] and report an unrepresentable result. Check relative distance error <1e-6 for the C1 cases. At d=1000 m and f=11.52 kHz, alpha=1.528227876500051 dB/km, TL=46.52669964862355 dB and G=2.225000101546413e-5. W denotes equivalent power referenced to d0 with unity isotropic gains. [Published attenuation model, §2, equation (2)](https://millitsa.coe.neu.edu/publications/journal/daniel-im.pdf#page=5)

`AcousticRadioMedium extends RadioMedium` defaults to dimensional representation, `ConstantSpeedPropagation`, `AcousticPathLoss`, `IsotropicDimensionalBackgroundNoise` and `VectorCommunicationCache`. Set `analogModel.attenuateWithCenterFrequency=true`, `sameTransmissionStartTimeCheck="ignore"`, `radioModeFilter=false`, `listeningFilter=false`, `rangeFilter=""`, and `mediumLimitCache.minInterferenceTime=0s`. Leave obstacle loss disabled. Leave the cache centre frequency and explicit interference range unspecified. C2 checks that effective interference filtering remains unrestricted, since the medium applies a separate range check. Attenuation is constant across the band of each signal and varies with the signal's centre frequency. Set `mediumLimitCache.maxTransmissionDuration` to at least 1.1 s for JANUS, or longer when the scenario uses longer interferers. The existing cache retention deadline is the latest arrival end plus the maximum transmission duration. C5 checks that an ended signal remains available to a completed 100 ms observation. [Radio medium](../../src/inet/physicallayer/wireless/common/medium/RadioMedium.cc) · [Communication cache](../../src/inet/physicallayer/wireless/common/communicationcache/VectorCommunicationCache.cc)

Configure flat `powerSpectralDensity` and leave integrated `power` unset so receivers can listen over different bandwidths. A single scenario reference B determines noise density B/4160 Hz and the MAC background estimate B. For B=1e-12 W, use approximately −66.19093330626742 dBmWpMHz (2.403846153846154e-16 W/Hz). Half-band receivers observe B/2. [Dimensional background noise](../../src/inet/physicallayer/wireless/common/backgroundnoise/IsotropicDimensionalBackgroundNoise.cc)

### Packet and profile

`JanusHeader.msg` defines a 64-bit FieldsChunk. The MSB-first fields are version (4), mobility/schedule/TxRx/forwarding (1 each), class user ID (8), application type (6), ADB (34, stored in a uint64_t), and CRC (8). Generate version 3, validate field widths before serialization, and preserve unknown application identifiers. Use polynomial 0x07 with initial value zero over the first 56 bits. Compute CRC on creation, preserve the stored value in serialization and verify it on reception. The vector `32 01 02 00 00 00 00 26` encodes version 3, flags 0/0/1/0, class 1, application type 0 and ADB `0x200000000`. The pinned reference toolkit reproduced it. Register the serializer, dissector, printer and protocol identity locally. Attach `PacketProtocolTag` at packet creation. The existing radio path requires it on transmitted packets and copies the protocol into the received packet. A missing-tag rejection test therefore injects at the MAC input. [ANEP-87 Table I and §2.1.2, PDF p. 17](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=17) · [Baseline test and reference evidence](../../tests/protocol/janus/baseline-format.md)

When schedule is set, the top ADB bit selects reservation (0) or repeat (1), and the next seven bits index the corresponding annex. Keep raw ADB in the header and derive the interval at lookup. The model uses the printed tables. For example, Annex B index 85 is 10.95620604 s in the table and 11 s by the recurrence. Annex C index 0 is 0.03321100 s in the table and 0.0033211 s in the formula. Check all 128 entries in each table against a separately verified transcription, with explicit rounding to simulation time. A reference tool's differing interval choice is recorded as a discrepancy. [ANEP-87 Annexes B and C, PDF pp. 33–36](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=33)

Default to the supported band in `JanusRadio.ned` (11520 Hz centre frequency and 4160 Hz bandwidth) and propagate these parameters to the transmitter and receiver analog models. `JanusPhyProfile.h` holds invariant counts and duration functions, not duplicate frequency settings. Transmitter uses NED-propagated bandwidth; MAC reads declared bandwidth from its configured radio module reference at initialization. Require compatible JanusRadio, no new provider interface. With chip duration 26/BW=6.25 ms, use 32 chips preamble (0.2 s), 144 chips encoded portion (0.9 s), total D=176 chips (1.1 s), observation W=16 chips (0.1 s), initial I=352 chips (2.2 s), contention slot S and guard G each 176 chips (1.1 s). Derive consistent simtime_t values at ns resolution.

The transmitter constructs `GenericTransmission` from the unchanged logical packet, with a 0.2 s preamble, zero header duration and 0.9 s of data. It supplies current position/orientation and uses the existing dimensional analog model with flat time/frequency gains. `JanusRadio extends Radio` and selects `JanusTransmitter` and `JanusReceiver`. Declare `JanusReceiver extends SnirReceiverBase` in NED with `@class(GenericReceiver)`, declare `energyDetection` and leave `snirThreshold` configurable. Extending the `GenericReceiver` NED type would inherit its fixed −100 dB assignment. Configure dimensional representation, receiver initial mode, zero switching delays, whole-signal reception, no concurrent reception, `snirThresholdMode="min"`, and `ignoreInterference=false`. Supply equivalent TX power, `receiver.analogModel.defaultSensitivity`, energy detection and SNIR threshold in the scenario. C4 verifies effective bindings and threshold behavior. [Generic receiver NED](../../src/inet/physicallayer/wireless/generic/GenericReceiver.ned) · [SNIR receiver decision](../../src/inet/physicallayer/wireless/common/base/packetlevel/SnirReceiverBase.cc)

`ReceiverBase` refuses a new attempt at arrival start while another attempt is active. A foreign compatible signal can acquire first or contribute interference to an existing JANUS attempt. Eligibility requires the same centre frequency, sufficient listening bandwidth and minimum received power at least the sensitivity. Success requires minimum SNIR strictly above the configured threshold. The radio can deliver an attempted but failed reception with a bit error. The MAC validates bit error, protocol identity, length and chunk, version and CRC in that order. Only a valid packet may update schedule state and be delivered to the application. Use `SignalTimeInd` for actual arrival start and end. [Receiver arbitration](../../src/inet/physicallayer/wireless/common/base/packetlevel/ReceiverBase.cc) · [Dimensional eligibility](../../src/inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalReceiverAnalogModel.cc)

## 5. Channel observation and access

`JanusChannelObservation.{h,cc}` supplies one stateless measurement function. Create listening for the completed half-open interval [t−W,t), get interference from the medium, compute dimensional noise, integrate its spectral power across frequency and average over the time window. Reuse the 2D-to-1D integration in `DimensionalNoise` with `getMean` over the interval. P3 verifies the exact instantiation and supported time shapes with production noise functions. Release temporary listening, interference and noise via their existing ownership contracts. Include contributions ending at t and exclude contributions starting at t. Measure only in RX. For instance, an interferer at 2B for the first 50 ms of a 100 ms window adds B to the mean. With background B, the resulting 2B exceeds the 3 dB threshold. [Existing integration](../../src/inet/physicallayer/wireless/common/analogmodel/dimensional/DimensionalNoise.cc) · [Function specialization](../../src/inet/common/math/CompoundFunctions.h)

Fixed positive B replaces actual background acquisition, explicitly a nonconforming abstraction of estimation (§2.2.1), not measured or adaptive noise tracking. Physical busy iff mean power > B*10^(3/10). Keep actual physical measurement separate from scheduling occupancy. Require 22 consecutive observation windows before initial ordinary access. No global omniscience: energy is local and delayed.

### MAC ownership and event boundaries

Use one phase (`IDLE`, `INITIAL_OBSERVATION`, `WAITING_FOR_IDLE`, `CONTENTION`, `TRANSMITTING`), one pending packet, one observation timer, attempt-local window count, last busy endpoint (absent initially), counter and current-slot busy indicator. Store only information needed across events. `TRANSMITTING` includes committed handover before the radio starts, not just physical TX. MAC implements `IActivePacketSink` against existing passive FIFO `PacketQueue`: `getProvider` returns connected source, `handleCanPullPacketChanged` tries acquisition only in IDLE, `handlePullPacketProcessed` unsupported for whole-packet pulling. Follow CsmaCaMac queue interaction without inheriting NetworkInterface responsibilities. Resolve references and subscribe during staged initialization; schedule traffic at startTime, including time zero after initialization. Enter INITIAL_OBSERVATION before pulling to prevent nested acquisition; own at most one packet. Queue remains owner of others. On drop release exactly once, clear attempt state, enter IDLE and try next packet; do not rearm the old timer after a new attempt starts.

Observation timer priority +1, ordinary radio/delivery priority 0 in supported composition, verified under P4. Process received reservations at the same timestamp before access decisions. Half-open energy intervals remain unchanged. Preserve existing gate delivery for packets; use direct radio mode calls and queue contracts. Use `Enter_Method` for behavior-driving callbacks, subscribe narrowly, treat signal payload as borrowed and never rely on listener ordering. On grant, cancel observation, set TRANSMITTING, switch radio to TX, relinquish owned pointer and send packet to existing radio gate. Subscribe to `transmissionEnded` on the selected radio (its completion handler updates radio state and part before emission); retain phase while restoring RX, then set IDLE and acquire next. No duplicate completion timer. Destruction cancels/deletes owned timer, deletes pending packet and releases subscription as existing lifetime contracts require. Runtime stop/crash/restart not supported.

### Ordinary access algorithm (C6 with C9 admission)

At acquisition t0, reset C=1 and clear busy history. Observe and classify 22 windows in RX, updating the last busy endpoint. If the final window is busy, enter WAITING_FOR_IDLE and continue observing without incrementing C. Enter contention when the first idle window completes. If the final window is idle, transmit directly without drawing when guard and admission both pass. Guard passes when there is no busy history or when at least G has elapsed since the last busy endpoint. If either check fails, enter contention at that boundary. Use the contention entry time as the slot origin and observe one full slot before the first decision. This alignment is a model choice. Before C9, power alone determines whether a window is busy and prospective admission always passes.

Each contention slot has 11 windows. At the first busy completion, mark the slot busy and increment C once. Update the last busy endpoint at every busy completion. Drop immediately on C=8. At slot end, draw one U in [0,1) only if the slot was idle, guard has elapsed and prospective admission succeeds. Transmit iff U<P(C). Otherwise observe the next slot with its busy marker clear. Random rejection leaves C unchanged. Use P(C)=1/(1+2^(C−2)) for C=1–4 and P(C)=1/5 for C=5–7. The published lower range has its inequalities reversed. Interpret it as 1 ≤ C ≤ 4 and apply the explicit drop rule before any decision at C=8. Waiting for an idle channel and successive random rejections can extend the delay indefinitely. [ANEP-87 §§2.2.2–2.2.3, PDF pp. 25–26](https://jedi-sec.us/downloads/MISC_PDF/ANEP-87%20EDA%20V1%20E.pdf#page=25)

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> INITIAL_OBSERVATION: ordinary packet
    IDLE --> TRANSMITTING: emergency
    INITIAL_OBSERVATION --> TRANSMITTING: idle and allowed
    INITIAL_OBSERVATION --> WAITING_FOR_IDLE: busy
    INITIAL_OBSERVATION --> CONTENTION: guard or admission fails
    WAITING_FOR_IDLE --> CONTENTION: first idle window
    CONTENTION --> CONTENTION: prohibited or RNG rejects
    CONTENTION --> TRANSMITTING: eligible draw succeeds
    CONTENTION --> IDLE: C reaches 8
    TRANSMITTING --> IDLE: completed and RX restored
```

Emergency request is `JanusEmergencyReq`, defined in `JanusEmergencyReq.msg`. This local tag lets an acquired packet bypass sensing, guard, contention and reservations. Switching to TX may abort local reception. An active TX or an ordinary FIFO head-of-line attempt completes before the next packet is acquired.

### Scheduling policy (C9)

For valid received baseline, use actual arrival timestamps. Reservation R occupies [rxEnd,rxEnd+R); repeat R predicts exactly one interval [rxStart+R,rxStart+R+D). For repeat R<D deliver valid baseline but omit prediction. These are explicit local modeling choices, not a promise about sender behavior. Use simple MAC-owned interval collection; no recurring timer, sender identity assumption, interval tree or manager. For each completed window set accessBusy = energyBusy OR any positive-duration overlap with known occupied interval. Update history/slot/guard using accessBusy, then remove intervals ending at or before t. When no active observation, lazily remove expired entries on next scheduling-state access. Admission at t additionally rejects prospective [t,t+D) overlapping any retained occupied interval. At same-time delivery, interval starting exactly at t affects prospective admission but not the past window. Emergency bypasses. Check representable simtime_t addition, do not overflow; ns resolution in supplied fixtures. Outgoing app makes no schedule promises.

```mermaid
sequenceDiagram
    participant R as Local radio
    participant M as Local MAC
    participant A as Local application
    Note over R,M: A valid reservation arrives during [1.1, 2.2)
    R->>M: 2.2 Deliver baseline with reservation index 84
    M->>M: Validate and record occupancy [2.2, 12.2)
    M->>A: Deliver valid baseline
    M->>M: 2.2 Complete final initial observation
    Note over M: Past window is energy-idle at 1.5B
    M->>M: Proposed TX [2.2, 3.3) overlaps occupancy
    Note over M: Defer ordinary transmission
```

### Application, node and observations

`JanusApplication` generates version 3, schedule=false, TxRx=true, forwarding=false; configurable classUserId, applicationType, applicationData (34 bits), mobilityFlag (declared platform nature), startTime and positive sendInterval. Validate widths/timing; calculate CRC, attach protocol tag; implement `IActivePacketSource`: `getConsumer`, `handleCanPushPacketChanged` (no additional production under supported unbounded FIFO), `handlePushPacketProcessed` (no streaming/retransmission), check sink acceptance then transfer via pushPacket. Follow ActivePacketSource pattern. Receive valid baseline via MAC; no socket, registry or sender-side scheduling. `JanusNode` composes app, queue, MAC, radio and replaceable mobility. Set shared configuration once, propagate through NED.

Declare NED observations with units and meaningful names: MAC measured channel power after each window, physical/access busy classification (access includes scheduling from C9), existing packet-drop signaling for abandonment; app valid-delivery signal; reuse radio TX/RX, SNIR indications and queue statistics. Record observed power, busy vectors/counts, drops and valid messages; expose ordinary packet fields through existing inspection/filtering. No duplicate counters or separate collector. Test observers consume these signals; use focused test probes for additional internal assertions without adding test-only production APIs. Assign stable numeric codes to any externally exposed categorical values per RR-NUMERIC-STABLE.

## 6. Commit series and verification design

The implementation shares one production-path fixture across the PHY and access mechanisms. The publication sequence follows the verification boundaries below. The detailed implementation steps retain their original identifiers and verification targets for comparison with the [executed checks](../../doc/project/evidence/model/janus/results.md).

| Published change | Implementation steps |
|---|---|
| Record the plan and ANEP-87 requirements | C0 |
| Add the independent acoustic medium | C1–C2 |
| Add baseline packet format and inspection | C3 |
| Add baseline JANUS communication through a complete node | C4–C11 |
| Add executable examples and their baselines | C12 |
| Document the model and observed coverage | C13 |

All paths below are repository-relative. Tests and observations are proposed. The series is linear, with the preceding entry as parent. The table names the mechanisms each commit consumes. The ordinary access algorithm lands in C6 as one behavior, eliminating the interim access policy previously planned for C6 and replaced in C7. C7's identifier is retired. Each applicable commit includes its tests, reviewer document and model evidence. The reviewer document explains the requirement, prior gap, scenario, production path, observations, before/after result and limits, and links to the stable commit identifier and test paths. Link it from the commit body. [Protocol test requirements](../../doc/project/rule/testing.md#tr-plan-protocol) · [Series requirements](../../doc/project/rule/pull-request.md#pr-series-plan)

| ID | Proposed subject | Required mechanisms |
|---|---|---|
| C0 | `doc: establish JANUS requirements and implementation plan` | Preparation and approval |
| C1 | `acoustic: add underwater transmission loss model` | C0 |
| C2 | `acoustic: add underwater acoustic medium` | C1 |
| C3 | `janus: add baseline packet format and inspection` | C0 |
| C4 | `janus: add abstract baseline physical layer` | C2, C3 |
| C5 | `janus: measure in-band acoustic energy` | C4 |
| C6 | `janus: implement ordinary channel access` | C5 |
| C8 | `janus: support emergency access requests` | C6 |
| C9 | `janus: account for received scheduling announcements` | C8 |
| C10 | `janus: add baseline message application` | C9 |
| C11 | `janus: add reusable underwater communication node` | C10 |
| C12 | `janus: add communication examples` | C11 |
| C13 | `janus: document the underwater communication model` | C12 |

### Common fixtures and evidence

Reuse self-contained `opp_test` suites, radio/medium observations and injection patterns in `tests/protocol/ais/M13716AisGmskReception.test` and `tests/protocol/lib/AUTHORING.md`. Use actual production components; test-only probes can observe or generate stimuli, not replace the mechanism being tested. Share fixture code only if multiple tests need it. Standard fixture: ns resolution, sound speed 1500 m/s, d0=1 m, k=1.5, unity gains, B=1e-12 W, sensitivity B (-90 dBm), SNIR threshold 3 dB, simultaneous starts allowed, flat noise PSD from §4, zero switch delays, seed-set=0. Place controlled-power transmitters at reference distance or calculate required TX power independently from attenuation. Specify arrival intervals and derive emission time from geometry; shift fixtures in time when necessary to allow nonnegative emission times. For fixtures that start at zero with preexisting busy energy, start local access after an equivalent lead-in and express times relative to acquisition, or use colocated zero-delay fixture sources. Assert stimulus occurrence as well as result. Exact equality checks require effective values demonstrably equal after conversion/integration; otherwise verify equality in a focused computation-level test and production cases on both sides. Do not change production thresholds to accommodate numerical artifacts.

For C4/C6/C9 use the discriminating PHY-failure fixture: wanted JANUS arrives [3.9,5.0), power 100B, compatible generic interferer arrives [4.1,4.6), power 100B, same band. Wanted acquisition precedes interference; minimum SNIR becomes 100/101 < threshold. Observe wanted acquisition, absence of replacement, unsuccessful result, original valid logical CRC, bit-error-marked radio delivery, MAC rejection when present, no scheduling update when present. Compare to no-interferer control. If generic source duration/header needs a fixture-specific configuration, use existing GenericRadio encapsulation and bitrate or the existing supported signal injection mechanism; do not make test signals require a new production PHY.

C3–C9 update applicable `doc/project/evidence/model/janus/{coverage,results,conformance}.md` alongside behavior, tests and reviewer documents. C10–C13 update claims and results as relevant. Record fixed background, SNIR threshold, slot alignment, repeat prediction, prospective admission and emergency FIFO as model choices. Use the guide's failure classifications for unsupported or failed standard checks.

### C0 — Standards evidence and plan

Create `plan/pending/janus.md` and the following evidence structure under `doc/project/evidence/` (use applicable metadata and exact existing conventions):

```text
standard/anep87-av1/catalog.md
protocol/janus/standards.md
protocol/janus/features.md
protocol/janus/checks.md
model/janus/categories.md
model/janus/coverage.md
model/janus/results.md
model/janus/conformance.md
```

Prepare the source catalog and checks for a partial Level 2 pass. Include source provenance and checkable statements for the selected edition, then derive the feature map and English procedures. Start with `checks.md` and split into the indicated feature files when the number of checks warrants it under the guide. Record ambiguities in the catalog and modeling decisions here or in model evidence. Initial results and conformance record zero executed checks. Later fault-injection and dynamics cases add evidence for individual features. Claim an achieved level only after its catalog and execution criteria are met.

### C1 — Underwater transmission loss

Artifacts: `src/inet/physicallayer/wireless/acoustic/AcousticPathLoss.{ned,h,cc}`, `tests/unit/AcousticPathLoss_1.test`, `.oppfeatures` (Acoustic). Implement §4's attenuation and inverse. No protocol requirement added; analytical unit tests suffice for this mathematical mechanism, not empirical ocean accuracy. Verify gain=1 at 0, 0.1 and 1 m; independent 1 km/11.52 kHz reference (relative tolerance 1e-8); monotonic distance/frequency over supported domain; inversion at independently chosen distances 10, 1000, 10000 m (relative tolerance 1e-6); NaN, zero and one boundary conditions; invalid parameter rejection. Before: no selected acoustic spreading/absorption model; after: reusable path-loss implementation. Protocol reviewer not applicable.

### C2 — Acoustic medium

Artifacts: `src/inet/physicallayer/wireless/acoustic/AcousticRadioMedium.ned`, `tests/module/AcousticMedium_1.test`. Compose the existing medium with C1 loss and §4 configuration. Fixtures require Acoustic, GenericRadio and Mobility; production Acoustic does not depend on these fixture consumers. Verify actual source/receiver/medium paths:

| Stimulus | Expected result |
|---|---|
| Stationary distance 1500 m; vertical separation 150 m in separate case | delays 1 s and 100 ms |
| 1.1 s signal at 10 km | arrival start 6.666666667 s, end 7.766666667 s relative to departure, ±1 ns; wanted retained through completion |
| Equal TX power, 10 and 13 kHz, 1000 m | independent analytical gains differ as predicted |
| Wideband signal | uniform within-band attenuation |
| Half-band overlap with flat received spectrum | half of interferer power contributes |
| Receivers listening over 4160 and 2080 Hz | noise B and B/2, no bandwidth error |
| Simultaneous signals; duration exceeding bound in separate case | both starts processed; overlong signal rejected by existing medium |
| Weak finite-distance signals | effective range unrestricted; relevant contributions retained |

Use controlled receive eligibility for timing tests; inspect actual arrival completion rather than infer it from departure. These generic integration tests do not establish JANUS conformance. Protocol reviewer not applicable.

### C3 — Baseline packet format and inspection

Artifacts: `src/inet/linklayer/janus/JanusHeader.msg`, `JanusHeaderSerializer.{h,cc}`, `JanusProtocolDissector.{h,cc}`, `JanusProtocolPrinter.{h,cc}`, `JanusIntervals.{h,cc}` (all under same directory); `.oppfeatures` (Janus, JanusTests); `tests/unit/JanusBaselineFormat_1.test`, `tests/unit/JanusIntervals_1.test`; `tests/protocol/janus/JanusBaselineFormat.test`, `reference-vectors.json`, `baseline-format.md` (same suite). Introduce the chunk and registered serializer together (AR-PKT-DUAL), with local protocol registration and inspection. The parent has no JANUS message representation. Source: Table I, §2.1.2, Annexes B/C. Unit tests cover exact packing, field boundaries, CRC, all table entries. Before C3 execution P2 obtains the reference tool revision, version, exact command, inputs, outputs and licensing; record in reviewer/fixture metadata, use a small regeneration script only if necessary. Compare independent vector in §4 and preserve deliberately corrupted CRC rather than recomputing it. Format suite exercises registered serializer/dissector with explicit PacketProtocolTag; inspect fields and printer/filter output; unknown version inspectable but not claimed supported; schedule disabled ignores apparent scheduling bits; enabled reservation 84 and repeat 35 -> 10 s; repeat 21 -> 1 s; reservation 60 -> 1 s; endpoints of both tables in unit tests. Verify round-trip with both typed and serialized representation via existing APIs. No radio or enforcement claim. Reviewer `tests/protocol/janus/baseline-format.md`.

### C4 — Abstract baseline physical layer

Artifacts: `src/inet/physicallayer/wireless/janus/JanusRadio.ned`, `JanusReceiver.ned`, `JanusTransmitter.{ned,h,cc}`, `JanusPhyProfile.h`, and the Janus feature. The shared protocol fixture observes the PHY directly at the radio. Parent C3 defines the logical format. C4 configures the radio and gives it the selected band and timing using ANEP-87 §§2.1.3, 2.1.7, 2.1.8 and 2.1.11 (PDF pp. 17–18, 21 and 23). The threshold decision is a model assumption.

| Test | Stimulus and observation |
|---|---|
| Baseline transmission | depart 1 s, end 2.1 s; preamble/data 0.2/0.9 s; 64-bit logical packet, correct protocol identity and band |
| Propagation/success | receiver 1500 m away, arrival [2,3.1), power 100B, no interference; identical fields and no bit error |
| Incompatible band | generic signal centre 15000 Hz, BW 1000 Hz, receiver fixed JANUS profile; no successful reception |
| Sensitivity | wanted powers 0.5B/B/2B, sensitivity B, permissive -10 dB SNIR threshold; eligibility begins at equality |
| SNIR | sensitivity 0.25B, threshold 0 dB, powers 0.5B/B/2B; all eligible and attempted, only ratio 2 succeeds |
| Interference | common PHY-failure fixture, observe wanted bit-error-marked delivery; no-interferer control succeeds |
| Non-overlap | same interferer ends before wanted arrival, wanted succeeds |
| Foreign first | foreign compatible arrival [3.7,4.6), wanted [3.9,5.0); equal 100B; wanted not attempted; compare JANUS-first fixture |
| Half duplex | switch wanted receiver to TX during arrival, no valid reception of wanted packet |
| Profile consistency | inspect transmitter and receiver band and profile-derived durations; logical packet identity preserved |

Observe actual attempts and receive decisions. See [the fixture evidence](../../tests/protocol/janus/access.md) for the subset exercised. The abstraction omits FEC and modulation and provides no measured acquisition or packet error rate.

### C5 — In-band acoustic energy measurement

Artifacts: `src/inet/physicallayer/wireless/janus/JanusChannelObservation.{h,cc}` and the observation cases in the shared fixture. The §5 helper computes mean energy using existing receiver, medium and mathematical contracts. This addresses the observation portion of §2.2.1. The design cases below use reference-distance stimuli and query [1.0,1.1) at completion.

| Received interference | Expected mean |
|---|---:|
| None | B |
| 3B throughout | 4B |
| 2B during [1.0,1.05) | 2B |
| Flat 4160 Hz band centred at 13600 Hz, total power 2B throughout | 2B (half overlaps) |
| 1000 Hz band centred at 15000 Hz | B |
| Two distinct sources, each 0.6B; first alone, second alone, both | 1.6B, 1.6B, 2.2B |
| B throughout preceding interval ending at 1.1; separately starting at 1.1 | 2B, B |
| 2B ending at 1.05 | 2B, historical contribution retained |

The shared fixture checks the production integration, including signal history and partial overlap in time and frequency. [Fixture evidence](../../tests/protocol/janus/access.md)

### C6 — Ordinary channel access

Artifacts: `src/inet/linklayer/janus/JanusMac.{ned,h,cc}`, `JanusAccess.h`, `.oppfeatures` (Queueing dependency), `tests/module/JanusMacDestruction_1.test`, `tests/unit/JanusContentionProbability_1.test`, and the ordinary access cases in the shared fixture. The parent supplies measurement. Implement the §5 queue contract, receive validation, observation, guard, direct access, contention, transmission completion and cleanup. Address the subset of §§2.1.2 and 2.2.1–2.2.3 represented by the model. C8 and C9 extend the resulting MAC.

| Stimulus | Observation |
|---|---|
| Packet acquired at 0, idle | depart at 2.2 |
| Total powers 1.9B, B*10^(3/10), 2.1B | only above threshold busy |
| 10B throughout initialization | no direct departure |
| Last busy endpoint 1.0 or 2.0 | direct access at 2.2 allowed or prohibited respectively |
| Two interferers 0.6B each | individually idle; combined busy; observable classification |
| Two queue arrivals, including callback between commitment and radio processing | one acquisition/commitment; no loss or duplication |
| Queued ordinary packet at TX completion | restore receiver, next observation starts; no premature departure |
| Common PHY-failure fixture | bit-error packet reaches MAC, no valid delivery; no-interferer control delivered |
| Valid PHY but CRC corrupt; valid CRC but unsupported version; foreign protocol | each rejected, explicit observation of received stimulus; foreign signal contributes energy |

The destruction test ends the simulation with a pending owned packet and a scheduled observation timer. The MAC emits measured power and busy classification after each completed window and reports discarded packets. [Fixture evidence](../../tests/protocol/janus/access.md)

In the contention tests, observe the production timer and actual busy-slot histories. The probability calculation covers C=1–7 (2/3, 1/2, 1/3, 1/5, 1/5, 1/5, 1/5). The exhaustion scenario verifies that C=8 drops without a draw.

| Scenario | Stimulus and expected behavior |
|---|---|
| Initial busy | Final initial window busy ending 2.2. First idle window ends 2.3. Observe the full first slot [2.3,3.4). First draw at 3.4. With U<2/3, depart at 3.4. |
| Recent busy guard | final window idle at 2.2, last busy 2.0; skip [2.2,3.3); no depart at 2.2 or 3.1; eligible decision 3.3 |
| Busy-slot counting | seed rejects at 3.4; several busy windows in [3.4,4.5); C becomes 2 once; no draw/depart at 4.5; next slot idle -> eligible draw with P=1/2 at 5.6 |
| Idle rejection | eligible U>=P; exactly one draw, no TX, C unchanged, next eligible slot retries |
| Exhaustion | initial busy/first idle as first scenario; seven slots starting 2.3 each have first completed window busy; abandon immediately at 9.0, once, C=8, no further draw/event for old packet; next queued packet starts C=1 |
| Propagation collision | A(-150,0,0), B(150,0,0), C(0,0,0); both acquire at 0 and depart 2.2; both arrive C 2.3, 100B each; zero successful JANUS deliveries, not necessarily two failed packets |

Map the contention RNG separately using `num-rngs=2`, `seed-set=0` and `*.node.mac.rng-0=1` for the single-sender fixture. Pin explicit `seed-1-mt` values under P5, independently calculate the expected draws and assert the resulting events and times. The contention reviewer document explains slot alignment, counter increments and the propagation collision. Run the focused cases and the full JANUS suite.

### C8 — Emergency access

Artifacts: `src/inet/linklayer/janus/JanusEmergencyReq.msg` and `JanusMac.{ned,h,cc}`. Add local emergency bypass per §2.2. With the packet at the head of the queue, verify immediate departure and zero contention draws even while the physical channel is busy. Inject two emergency packets before an ordinary packet in `tests/protocol/janus/JanusIdleAccess.test` and observe both departures and the subsequent ordinary access decision. The tag is local metadata and preserves the eight-byte serialized representation. The reviewer document `tests/protocol/janus/access.md` explains the FIFO limitation.

### C9 — Received scheduling announcements

Artifacts: `src/inet/linklayer/janus/JanusMac.{ned,h,cc}` and the scheduling cases in the shared fixture. Integrate the §5 interval policy, actual `SignalTimeInd` timestamps and access-busy decisions into the algorithm. The field meaning comes from §2.2 and Annexes B/C. Prediction and prospective admission use the model rules above.

| Scenario | Stimulus and expected observation |
|---|---|
| Reservation | valid reception completes 5, R=10 -> [5,15); ordinary departure prohibited inside |
| Overlap | valid announcements create [5,15), [10,20); continuous logical occupancy to 20 |
| Repeat and prospective overlap | baseline starts 1, R=10 -> [11,12.1); local packet acquired 8.3, direct decision 10.5 would overlap, prohibited despite idle energy; contention origin 10.5 |
| One prediction only | no renewed announcement, no periodic predictions |
| Short repeat | R=1, valid packet delivered, no prediction |
| Silent reservation | no physical interferer, mean remains B, accessBusy true |
| Partial-window expiry | valid reservation ends 5.05, completed window [5,5.1) busy; remove interval only afterward, guard history preserved |
| CRC failure | physically received invalid-CRC announcement, no interval; valid-CRC control creates interval |
| PHY failure | common fixture with R=10; valid logical CRC, bit-error delivery and rejection; ordinary packet acquired 5.1, depart 7.3 if otherwise idle; no-interferer control creates [5,15), prevents 7.3 departure |
| Equal-time admission | local packet acquired 0, valid baseline arrival [1.1,2.2), received power 0.5B, sensitivity 0.25B, threshold -6 dB; reservation R=10 creates [2.2,12.2); mean 1.5B remains idle; schedule enabled prevents departure 2.2, otherwise identical schedule-disabled control departs 2.2 |
| Emergency | eligible emergency at head of line during known reservation, bypasses occupancy |

Observe actual announcement reception and subsequent access. For partial expiry, an observation must span the boundary of the reservation beginning at 4.05 s with index 60. Local transmissions must leave time for the overlap and repeat stimuli to reach the receiver. [Executed scheduling cases](../../tests/protocol/janus/access.md)

### C10 — Baseline message application

Artifacts: `src/inet/applications/janus/JanusApplication.{ned,h,cc}`, `.oppfeatures` (package), and the application generation and delivery assertions in `tests/module/JanusNode_1.test`. Use the §5 application and existing queue contract. Verify time-zero startup, periodic generation, valid delivery and field preservation. The separate validity targets are rejected invalid widths and nonpositive send intervals. No normative application payload format is added.

### C11 — Reusable underwater communication node

Artifacts: `src/inet/node/janus/JanusNode.ned`, `.oppfeatures` (package), `tests/module/JanusNode_1.test`. Parent has individual components; compose §5 node, unbounded queue and mobility. Exercise actual app/MAC/PHY: 150 m horizontal and vertical separation -> 100 ms propagation, time-zero generation after initialized references, ordinary destruction. For mobility, stationary receiver at origin and transmitter at (150,0,0) then (300,0,0) in two stationary portions of deterministic trajectory; departures at known positions, delays 100 and 200 ms; observe departure positions and actual arrival delay. No new protocol mechanism, reviewer not applicable.

### C12 — Communication examples

Artifacts: `examples/janus/{JanusNetwork.ned,omnetpp.ini,README.md,mobile-node.trace}`, `.oppfeatures` (JanusExamples), `tests/smoke/sim-time-limits.json` and `tests/fingerprint/store.json`. Use one network for `PointToPoint`, `Contention` and `MobileNodes`. Each uses illustrative power, noise PSD, sensitivity and threshold with seed-set=0. Observe baseline departures and valid deliveries in 30 s and inspect the network in Qtenv. Generate smoke limits from the selected configurations. Check run 0 at 30 s with `tplx` for all three and `~tND` for PointToPoint and Contention. [Executed results](../../doc/project/evidence/model/janus/results.md)

Use the following starting configurations at 1500 m/s, equivalent TX power 1 µW, B=1 pW, sensitivity 1 pW and minimum SNIR threshold 3 dB. The link budget gives about 517 pW of received signal at 150 m and 173 pW at 300 m. Give receiving applications a start time beyond the 30 s run when they should stay silent. The example README should show which observations demonstrate each scenario.

| Config | Example setup | What to inspect |
|---|---|---|
| `PointToPoint` | Sensor at (0,0,−150 m) and buoy at the origin. Generate at 0 s and every 5 s. | First departure at 2.2 s, 100 ms delay, first delivery at 3.4 s. Compare the sent and received application fields. |
| `Contention` | Senders at (−150,0,−150 m) and (150,0,−150 m). Listener at (0,0,−150 m). Start senders at 0 and 0.5 s, then repeat every 5 s. | The first sender departs at 2.2 s. Its signal reaches the second sender at 2.4 s, so the second sender sees a busy final initial window at 2.7 s. Inspect its slot decisions and actual deliveries. The simultaneous-arrival collision is a separate C6 fixture. |
| `MobileNodes` | One transmitter moves in 3D with stationary portions at 150 m and 300 m from the buoy. Arrange the first two departures during those stationary portions. | Compare departure position, arrival start and delivery. The two propagation delays should be 100 and 200 ms. |

### C13 — User documentation

Artifacts: `doc/src/users-guide/ch-janus.rst`, `doc/src/users-guide/index.rst`, `doc/whatsnew/compatible/janus-underwater-communication.txt`. Explain scope, examples, equivalent-power convention, propagation and receiver arbitration, signal shape limits, sensing/estimation distinction, contention interpretation, scheduling and emergency limitations, observability and feature configuration. Cite NED parameter reference instead of duplicating full interfaces. Complete conformance summary from actual evidence; no new protocol behavior. Verify documentation build and links. Protocol reviewer not applicable.

## 7. Feature registration and isolation

Use `Acoustic` -> PhysicalLayerWirelessCommon; final `Janus` -> Acoustic GenericRadio Mobility Queueing; `JanusTests` -> Janus; `JanusExamples` -> Janus VisualizationCanvas. C1 adds Acoustic (inet.physicallayer.wireless.acoustic); C3 Janus (inet.linklayer.janus) and JanusTests (existing AisTests convention); C4 adds PHY package inet.physicallayer.wireless.janus and Acoustic/GenericRadio/Mobility dependencies; C6 adds Queueing; C10 adds inet.applications.janus; C11 adds inet.node.janus; C12 adds inet.examples.janus feature. Introduce feature descriptors incrementally; P6 verifies default feature state and exclusion conventions, add associated files to responsible commit if required. Test-only C2 consumers GenericRadio and Mobility enabled for module test; keep production Acoustic independent. No extra AcousticTests feature by default; only if verified mechanism requires it, amend C2 first. Keep feature IDs stable. Compile flags INET_WITH_ACOUSTIC and INET_WITH_JANUS consistent with existing conventions; no unnecessary conditional compilation.

Build isolated Acoustic with Janus and AIS disabled, GenericRadio disabled where dependency permits; Janus with AIS disabled; AIS without new features; existing INET with both new features off; combined all on. Distinguish tests with dependencies enabled from isolated production builds. Existing `.github/workflows/feature-tests.yml` uses `opp_run_feature_tests --load "$INET_ROOT" -p inet -m release --no-build` (runner builds each case); select affected feature cases using verified installed options. No new CI/test runner.

## 8. Execution and acceptance

Use `guide/run-the-gates.md` and `tests/protocol/lib/AUTHORING.md`. Run from the repository root with a matching debug library (`make -j$(nproc) MODE=debug`). Compile in release before push. Use suffix filters for paths as well as basenames and verify nonzero selection. Record commands and run modes in the verification record.

| Commit | Runner / focused file filter |
|---|---|
| C1 | unit `AcousticPathLoss_1\.test$` |
| C2 | module `AcousticMedium_1\.test$` |
| C3 | unit `Janus(BaselineFormat\|Intervals)_1\.test$` (Markdown escaping only); protocol `JanusBaselineFormat\.test$` |
| C4–C9 | protocol `JanusIdleAccess\.test$`. For C6 also module `JanusMacDestruction_1\.test$` and unit `JanusContentionProbability_1\.test$`. |
| C10–C11 | module `JanusNode_1\.test$` |
| C12 | smoke and fingerprint filtered to `examples/janus` and explicit ingredient combinations |

For avoidance of ambiguity, executable alternation examples (no escaped vertical bar):

```sh
opp_run_unit_tests -m debug -f 'Janus(BaselineFormat|Intervals)_1\.test$'
opp_run_protocol_tests -m debug -w '^tests/protocol/janus$'
```

Record exact working directory, build/test commands, library mode/freshness, config, run/seed, filters, nonzero selection, exit status, artifact paths, observed results and coverage limits per TR-FOCUSED-EVIDENCE. Run the applicable JANUS suite after behavior changes, directly related existing AIS/wireless/queueing tests selected from actual changes, feature isolation and docs checks. Before push, run the project gates using the pinned base for development and actual PR target for PR gates. Obtain explicit approval before replacing existing recorded expectations. Keep relevant baseline changes with the responsible commits. Use `Plan: plan/pending/janus.md` above the applicable `Change:` trailer. Every commit builds and passes applicable tests. Explain commits above 400 changed source lines per PR-SPLIT-SIZE. Update the plan under PLR-REVISION if findings change the approved scope or design. Move it to done at landing.

| Acceptance | Evidence |
|---|---|
| Analytical attenuation and inverse correct; generic medium delay, depth, spectral interference and noise correct | C1–C2 |
| Eight-byte baseline and CRC match independent reference; packet inspection works | C3 |
| 1.1 s physical baseline, unchanged logical length and identity, declared threshold/arbitration model | C4 |
| Completed mean in-band power, history, aggregate/partial overlaps and boundaries | C5 |
| Initial observation, guard, ownership, completion, invalid-packet rejection and contention slot/counter/probability behavior | C6 |
| Emergency bypass with documented FIFO limitation | C8 |
| Valid received reservations and one-occurrence repeat predictions influence access; invalid inputs cannot do so | C9 |
| Observable power, busy decisions, abandonment and valid deliveries; radio and queue observations reused | C6–C10 |
| Reusable application/node, actual communication and mobility | C10–C11 |
| Runnable examples, smoke and explicit fingerprint evidence | C12 |
| Accurate scope/conformance and compatible feature isolation; no unexplained regression | C13 and gates |

Milestones are baseline acoustic communication (C0–C4), medium access (C5–C9) and reusable node, examples and documentation (C10–C13). The working implementation and [evidence record](../../doc/project/evidence/model/janus/results.md) cover the reference oracle, selected dimensional integration shapes, same-time reservation ordering and the three examples. The record identifies the coverage limits of the executed fixtures.

The follow-up fixtures cover the overlong signal, invalid application inputs, half-duplex and disjoint-band reception, MAC rejection and observation boundaries, contention restart, repeat expiry and subsequent access after a failed reservation. The example's shared configuration is abstract so discovery selects the named scenarios with complete mobility inputs. The [verification record](../../doc/project/evidence/model/janus/results.md#follow-up-verification) records the focused outcomes and integration gate status.

The final C4, C6 and C9 controls compare adjacent and overlapping receptions, early and recent busy history, delivery of a queue callback at transmit commitment, and valid simultaneous arrivals with the schedule flag set or clear. The [fixture evidence](../../tests/protocol/janus/access.md) records the four controls and their matched observations.

The JANUS showcases use the example network and belong to the same `JanusExamples` feature, so a feature-off run excludes both directories from simulation discovery.
