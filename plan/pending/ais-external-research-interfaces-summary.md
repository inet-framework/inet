# AIS research interfaces in INET

This companion explains the workflows implemented from revision 13 of the [implementation plan](ais-external-research-interfaces.md). The plan records verification results and remaining acceptance checks.

## The research workflow

Imagine replaying traffic near a harbor and asking what two vessels learn about the same ship. Start from timestamped positions, select a common time window, and configure each vessel’s Automatic Identification System (AIS) station type. INET generates AIS traffic from the replayed motion. Each receiver sees the traffic it can decode under its own radio conditions. The interfaces let a researcher export those views, compare them offline, or use one view to change a vessel’s future motion.

| Interface | What a researcher can do | Working example or guide |
| --- | --- | --- |
| Vessel trajectories | Generate an AIS simulation from timestamped positions produced by a simulator or collected from historical reports. | [Imported fleet](../../examples/ais/imported-fleet.md) |
| NMEA 0183 | Recover tracks from a timestamped capture. Record one station’s received and own reports as NMEA sentences, with optional live loopback UDP output for a chart plotter. | [Maritime capture tools](../../examples/mobility/maritime/README.md) · [File recording](../../examples/ais/README.md) · [Live UDP](../../examples/aisnmea/README.md) |
| Research data | Analyze MAC submissions, radio starts, receptions, decoded deliveries and optional tracker samples in CSV. | [Analysis and export](../../showcases/ais/analysis/README.md) |
| Test vectors | Reproduce independent expected AIS payload bits and radio frames to test the serializers and codecs. | [Payload vectors](../../tests/protocol/ais/payload-encoding.md) · [VHF framing](../../tests/protocol/ais/vhf-framing.md) |
| PHY comparison and calibration replay | Compare measured packet error rates with the built-in packet-level GMSK model. Reproduce an experimental table from a complete compatible calibration manifest. | [External receiver guide](../../tests/protocol/ais/external-gmsk-comparison.md) · [Calibration replay](../../tests/protocol/ais/phy-gmsk-reception.md) |
| Maritime co-simulation | Have a local controller receive selected AIS observations and update vessel motion at fixed simulation-time boundaries. Record and replay the exchange. | [Controller example and launcher](../../examples/aiscosimulation/README.md) |

### Replay moving vessels from CSV

The track preparer keeps the timestamp group on either side of the requested window when the endpoints lie between observations. Suppose a ship has fixes at `12:00:00Z`, `12:00:10Z` and `12:00:20Z`, and the experiment spans `12:00:02.250Z` to `12:00:17Z`. Its track stores `0`, `10` and `20` seconds relative to the first retained fix. The manifest records `start_offset_us=-2250000`. The manifest includes a SHA-256 digest for each waypoint file. The scenario generator checks those files before writing output, so a truncated file fails even if the simulator could have held the last fix. Keep the validated files unchanged. Prepare a new bundle when a track changes. The generator uses the exact offset and sets `trackStartTime = -2.25s`, so `GnssTrackMobility` starts the experiment 2.25 seconds into the track and supplies the interpolated position. The scenario sets the UTC origin and station profiles for the AIS slot clock and reporting. Its origin must be on or after 1 January 1970. Class A and Class B SO use a direct UTC slot clock. Class B CS keeps its existing phase and radio-based synchronization while sharing the same epoch for report timestamps. The same workflow can start from a timestamped NMEA capture. A supported position report must fit in one valid VDM sentence. The importer skips multipart rows individually. A capture can contain two valid fragments from different reports after packet loss, and joining them can fabricate a fix. An identity such as `001234500` retains all nine digits in the input CSV and manifest. [Track preparation and scenario generation](ais-external-research-interfaces.md#c1--extend-maritime-track-preparation-for-common-window-research) · [Capture import](ais-external-research-interfaces.md#c5--convert-timestamped-nmea-captures-into-vessel-tracks)

For a 180-second example with 90 seconds of warm-up and a one-second outcome drain, eligible radio starts fall in `[90s, 179s)`. The simulation continues to 180 seconds so eligible bursts near the cutoff can finish and deliver. The experimenter passes `--drain-justification` with the bound on burst duration, propagation and delivery delay. The generator checks the time window and records that justification. The plan includes commands for building this fixture, running the generated scenario and counting eligible reports delivered to shore. Historical fixes describe observations, and the length of warm-up alone gives no evidence that the fleet reached steady operation. [Measurement window](ais-external-research-interfaces.md#c2--generate-ais-communication-scenarios-from-imported-tracks) · [Existing analysis](../../showcases/ais/analysis/README.md)

### Take a receiver’s view outside INET

With the recorder, one station produces an `AIVDM` sentence group when it receives a decoded report. A second station that misses the same burst produces no group for that burst. The sending station can log its own MAC submission as `AIVDO`. For example, a 424-bit Message 5 needs 71 armored characters, two fill bits in its final fragment and two sentences under the 82-byte limit. A file preserves the CRLF terminators, and the optional Linux bridge sends one sentence per loopback UDP datagram. The bridge uses the real-time scheduler at nanosecond resolution or finer. It checks both ports before binding and closes the socket on stop and error teardown. In the stop test, the bridge stops at 0.18 s between shore Messages 4 and 20. Both appear in the file, only the early report goes over UDP, and host tracing checks that the socket closed before simulation finish. A second test follows a four-slot shore Message 8 from MAC admission to UDP fragment reassembly. [NMEA encoding](ais-external-research-interfaces.md#c6--encode-ais-logical-payloads-as-nmea-sentences) · [Receiver-local recorder](ais-external-research-interfaces.md#c9--record-receiver-local-nmea-ais-streams) · [Live UDP fixtures](ais-external-research-interfaces.md#c10--stream-receiver-local-nmea-through-udp-emulation) · [GPSD sentence reference](https://gpsd.gitlab.io/gpsd/AIVDM.html#_aivdmaivdo_sentence_layer)

A receiver can decode a regional channel-management command on AIS 2 at 162.025 MHz and retune while the MAC handles it. The receiver copies the physical frequency and bandwidth onto the received packet, and the MAC carries it into the decoded report. The recorder can therefore label the command `B`. A later report actually received on 156.625 MHz appears in the measurement export and the selected controller’s observations. The NMEA recorder skips it and increments its unsupported-band count. A synthetic report with only a fallback frequency remains visible in measurement data. It supplies neither a VDM sentence nor a controller observation. [Retune fixture](../../tests/protocol/ais/M13716AisGmskRetune.test) · [Decoded-report change](ais-external-research-interfaces.md#c8--preserve-received-ais-band-in-decoded-reports)

```mermaid
sequenceDiagram
    participant S as Sender
    participant P as Radio
    participant M as MAC
    participant R as Reporting
    participant N as NMEA recorder
    S->>P: Message 22 on AIS 2
    P->>M: Burst tagged AIS 2
    M->>M: Decode and retune
    M->>R: Command still tagged AIS 2
    R->>N: reportReceived
    N->>N: Write VDM on channel B
    S->>P: Burst on regional band
    P->>M: Burst tagged 156.625 MHz
    M->>R: Report tagged 156.625 MHz
    R->>N: reportReceived
    N->>N: Count and skip regional report
```

The research CSV exporter gives analysts a wider view. Suppose the observer records only shore as a transmission source and selects a ship as a receiver. If that ship also decodes a position report from a passing vessel, `deliveries.csv` retains the observation, although the passing vessel’s admission and RF start are absent. The raw export preserves that delivery. The optional strict join fails the whole export if any recorded position delivery or admission lacks a unique match. Export the raw tables when the source selection intentionally leaves gaps. Encoded AIS unavailable values remain numeric in the CSV. Empty cells represent fields absent from the source record. Time is exported in integer simulation ticks along with the tick scale, and optional tracking samples retain their receiver and source identities. [Dataset contract](ais-external-research-interfaces.md#c3--export-normalized-ais-observation-datasets)

### Check the bits and compare reception models

The vector workflow compares INET against outputs derived independently with pyais or from the ITU-R field layout. A test can take a position with a negative longitude, check the exact signed field in the logical bit string, and decode the independent bit string back to the expected position. Radio framing tests start from logical bits and check the training sequence, flags, checksum, bit stuffing and independent frame representation. This lets a reviewer localize a failure to the AIS fields, the NMEA envelope or radio framing. [Vector plan](ais-external-research-interfaces.md#c4--add-reproducible-independent-ais-payload-and-frame-vectors) · [pyais API](https://pyais.readthedocs.io/en/latest/api.html)

The PHY workflow compares a receiver’s observed packet error rate (PER) with the model’s prediction for compatible conditions. For example, 820 exact decodes in 1,000 trials give 18% observed PER. The comparison reports the measured failure rate and confidence interval, plus the model prediction and difference for comparable outcomes whose wanted frames fit the supported AIS receive envelope. An experiment that counts only training lock or uses identical wanted and interfering payloads reports measured results alone. An optional error threshold applies only to rows the model evaluates within its calibration grids. [PER comparison](ais-external-research-interfaces.md#c11--compare-external-receiver-observations-with-ais-gmsk-model)

The AIS-catcher v0.71 run supplies an independent software receiver for simulated samples. It counts exact payload matches and other visible NMEA outcomes. The receiver’s internal training locks and frames rejected by CRC are outside that measurement. Calibration replay validates a complete reference-format manifest and can write a candidate table outside the checkout. It requires the training-acquisition and decode counts from the prescribed reference schedule. [Calibration replay](ais-external-research-interfaces.md#c12--document-reproducible-offline-gmsk-calibration-replay) · [AIS-catcher v0.71](https://github.com/jvde-github/AIS-catcher/releases/tag/v0.71)

### Close the loop with a controller

Consider two controlled vessels and a shore station. At `0.6s`, one vessel decodes a shore report. The other receives no decoded report. At the `1s` boundary, tick `1000000` at microsecond resolution, the controller gets both vessels’ own motion states and the decoded report tagged with the first receiver’s ID. It replies with each vessel’s next velocity and grid heading. For example, it can send the first vessel south at 2 m/s and leave the other stationary. Both positions remain continuous at the boundary. All updates are validated and installed before any mobility notification, so an observer responding to one vessel’s change can query the new state of both. In the operational fixture, shore can decode the changed vessel’s later position report. That delivery appears in the measurement file. The controller receives reports only from its selected receivers.

`grid_heading_deg` is measured clockwise from the scene’s fixed north axis. A vessel pointing along +X sends 90° even if local geographic east points in a different direction. In the high-latitude test, a vessel 4 km along +X from an anchor at 89.99°N has grid heading 90° and local geographic bearing about 164.4°. AIS reporting continues to compute geographic heading. With the default propagation model, a motion update changes the geometry used by later transmission starts. An in-flight burst retains the geometry the medium cached when it started.

The host TCP exchange pauses simulation event processing at each fixed boundary. A report delivered exactly at `1s` enters the following batch, `[1s, 2s)`. At the final boundary `T`, the coordinator sends the last state and report batch and waits for acknowledgment. The example uses a time limit of `T`. The final barrier runs before ordinary events and the observer records completion at that tick. The launcher publishes a recording only after the final acknowledgment, the coordinator's completion marker, a clean process exit and the observation footer agree, and the scientific export succeeds. For the `ClosedLoopOperational` reference fixture, replay checks hashes for the launched build and the fixture’s INI and NED files. It expects the same installed runtime and resolved NED dependencies. It compares incoming requests byte-for-byte before returning recorded replies. After both run commands succeed, validate and compare their exports with `python3 run_cosimulation.py --compare record-output replay-output` from the example directory, after recording and replaying the same configuration and seed. Local straight-line segments approximate motion within each step, up to 5 km from the scenario’s geographic anchor. The controller uses INET’s sequential scheduler and the live NMEA bridge requires real-time scheduling. Use file output to collect NMEA sentences during a controlled run. [Barrier and wire contract](ais-external-research-interfaces.md#c14--add-bounded-fixed-step-maritime-controller-exchange) · [Receiver-local feedback](ais-external-research-interfaces.md#c15--connect-receiver-local-ais-reports-to-maritime-controller) · [Recording and replay](ais-external-research-interfaces.md#c16--demonstrate-deterministic-maritime-controller-recording-and-replay)

```mermaid
sequenceDiagram
    participant R as Reporting
    participant C as Coordinator
    participant P as Controller
    participant M as Mobility
    C->>P: HELLO and initial STATEs
    P-->>C: READY
    R->>C: Decoded report at 0.6 s
    C->>M: Snapshots at 1 s
    C->>P: STEP with states and reports from before 1 s
    P-->>C: MOTION with one MOVE per vessel
    C->>M: Validate all segments
    C->>M: Install all segments, then notify
    R->>C: Delivery at 1 s goes into next batch
    Note over R,M: Ordinary events continue on the new segments
    C->>P: FINISH with states at T and reports from the final interval before T
    P-->>C: FINISHED
    Note over R,C: Observer marks the run complete at T
```

### Responsibilities in the model

The same AIS station handles slot access, radio reception and application reporting in both workflows. The recorded-trajectory scenario supplies `GnssTrackMobility`, while the controller scenario supplies `ExternalSegmentMobility`. Either provides motion to `AisReporting` through `IMobility`. Proposed observers consume report signals. The UDP bridge consumes completed sentences, and the controller can change motion through the dedicated segment API. [Existing vessel composition](../../src/inet/node/ais/AisVessel.ned) · [Existing radio composition](../../src/inet/physicallayer/wireless/ais/AisRadioPort.ned)

```mermaid
classDiagram
    class IMobility {
        <<interface>>
    }
    AisVessel *-- AisMac
    AisVessel *-- AisReporting
    AisVessel o-- IMobility : configured mobility
    AisReporting --> IMobility : reads motion
    IMobility <|.. GnssTrackMobility
    IMobility <|.. ExternalSegmentMobility
    AisMac --> AisReporting : decoded reports
    AisMeasurementObserver ..> AisReporting : observes deliveries
    AisMeasurementObserver ..> AisMac : observes submissions
    AisNmeaRecorder ..> AisMac : observes own submissions
    AisNmeaRecorder ..> AisReporting : observes deliveries
    AisNmeaRecorder ..> AisNmeaEncoder : encodes logical bits
    AisNmeaUdpApp ..> AisNmeaRecorder : observes sentences
    AisNmeaUdpApp --> ExtLowerUdp : sends datagrams via UdpSocket
    MaritimeCoSimulationCoordinator ..> AisReporting : observes selected deliveries
    MaritimeCoSimulationCoordinator --> ExternalSegmentMobility : updates segments at barriers
```

## What the examples verified

- The generated Class B SO and CS fleets each delivered all 12 eligible messages to shore in 180 seconds. The module fixture verified the UTC epoch and the distinct slot clocks.
- Pinned pyais decoded the file NMEA example and reassembled a 100-byte Message 8 from three datagrams in the live UDP example.
- The pinned vector generator reproduced the expected bit strings and the calibration replay reproduced the installed GMSK header byte-for-byte. The 3,000-trial AIS-catcher comparison measured 50.5% PER at 2 dB, where the model predicted 40.1%.
- The operational controller fixture changed a vessel’s track after a received report. A separate replay reproduced every wire exchange and matched the scientific exports. [Detailed verification and limits](ais-external-research-interfaces.md#7-definition-of-done-and-revision-record)
