# INET Framework for OMNEST/OMNeT++

INET is an open-source network simulation framework for OMNEST/OMNeT++.
It provides wired and wireless protocol models, application models, and detailed
physical-layer models. Validate the models and results for your own scenarios.
[INET website](https://inet.omnetpp.org) · [OMNeT++ website](https://omnetpp.org)

[![Test: speed](https://github.com/inet-framework/inet/actions/workflows/speed-tests.yml/badge.svg)](https://github.com/inet-framework/inet/actions/workflows/speed-tests.yml)

## Getting started

1. Install INET and OMNeT++. The installation guide recommends `opp_env`.
   [Installation guide](INSTALL.md)
2. Run an example or follow a tutorial to get familiar with the models.
   [Examples](examples/) · [Showcases](showcases/) · [Tutorials](tutorials/)
3. Define your topology in NED and configure each run in `omnetpp.ini`.
   You can build simulations entirely from existing modules. If you add source
   files under `src/inet`, run `make makefiles`. For external interfaces,
   enable the Emulation feature and regenerate the makefiles.

[Build and test workflows](https://github.com/inet-framework/inet/actions) ·
[Release history](WHATSNEW) · [Changes in development](doc/whatsnew/) ·
[Contributor guide](doc/project/guide/contribute-a-change.md) · [Credits](CREDITS.md)

## Maritime AIS in INET

[Standalone AIS implementation guide](doc/src/users-guide/ais-implementation.md)

The Automatic Identification System (AIS) lets ships broadcast their identity,
position, and motion over VHF. INET models what each vessel can hear, how it
chooses when to transmit, and which reports a shore station decodes. Shore can
also announce reserved slots and change reporting or channel settings. The
model implements a terrestrial subset of ITU-R M.1371-6. The [coverage
map](doc/project/evidence/model/ais/coverage.md) links individual behaviors to
their protocol tests.

### Architecture

A simulation places one or more `AisVessel` nodes and, optionally, an
`AisBaseStation` on a shared `AisRadioMedium`. Each node has a unique MMSI,
mobility, a reporting module, a MAC, and a radio port. In the shipped scenarios,
a WGS84 coordinate system anchored at 52° N, 4.5° E converts positions from
scene meters to latitude and longitude.

| Component | Responsibility |
| --- | --- |
| `AisReporting` | Reads position, velocity, and orientation through `IMobility`. Builds typed reports using those values and the configured static data. Emits `reportReceived` when the MAC delivers a decoded report. |
| `AisMac` and `AisSlotMap` | The MAC owns scheduling, synchronization, shore commands, and channel selection. Each station keeps a local slot map keyed by frequency and slot, so ships that cannot hear one another can choose overlapping slots. |
| `AisMessageSerializer` and frame codec | The serializer converts typed `AisMessage` chunks to payload bits. The codec adds training bits, flags, a 16-bit frame check sequence, bit stuffing, and NRZI encoding, then reverses those steps on reception. |
| `AisRadioPort` | Holds one transmit chain and two independently tunable receive chains. Both can receive in parallel while the station is listening. The MAC puts both receivers to sleep during the station's own burst. |
| `AisRadioMedium` | Uses INET's scalar radio model for propagation, received power, noise, and interference. The default receive channels are 161.975 and 162.025 MHz, each 25 kHz wide. The [AIS physical layer](#ais-physical-layer) offers threshold and calibrated packet-level GMSK reception. |

[Station definitions](src/inet/node/ais/) ·
[Reporting source](src/inet/applications/ais/) ·
[MAC and framing source](src/inet/linklayer/ais/) ·
[Radio source](src/inet/physicallayer/wireless/ais/)

#### Class diagram

The boxes marked NED are compound modules. The other boxes show selected C++
classes and interfaces. Composition inside a NED module follows its submodule
definitions.

```mermaid
classDiagram
    direction TB
    class AisVessel {
        <<NED>>
    }
    class AisBaseStation {
        <<NED>>
    }
    class AisRadioPort {
        <<NED>>
    }
    class AisReporting {
        +getMotion()
        +makeReport()
    }
    class AisMac
    class AisSlotMap
    class IMobility {
        <<interface>>
    }
    class IGeographicCoordinateSystem {
        <<interface>>
    }
    class AisMessage
    class AisClassAPositionReport
    class AisClassBPositionReport
    class AisVhfFrame
    class BitsChunk
    class Radio
    class AisTunableRadio
    class AisReceiver
    class AisTransmitter

    AisVessel *-- AisReporting
    AisVessel *-- AisMac
    AisVessel *-- AisRadioPort
    AisBaseStation *-- AisReporting
    AisBaseStation *-- AisMac
    AisBaseStation *-- AisRadioPort
    AisMac --> AisReporting : requests and delivers reports
    AisMac *-- AisSlotMap
    AisMac ..> AisRadioPort : exchanges frames
    AisReporting ..> IMobility : reads motion
    AisReporting ..> IGeographicCoordinateSystem : converts coordinates
    AisReporting ..> AisMessage : creates payload
    AisMessage <|-- AisClassAPositionReport
    AisMessage <|-- AisClassBPositionReport
    BitsChunk <|-- AisVhfFrame
    AisVhfFrame ..> AisMessage : exposes decoded view
    AisRadioPort *-- Radio : transmit chain
    AisRadioPort *-- "2" AisTunableRadio : receive chains
    Radio <|-- AisTunableRadio
    Radio *-- AisTransmitter : on transmit chain
    AisTunableRadio *-- AisReceiver
```

#### Station profiles

Each frequency has 2,250 slots per minute, or about 26.67 ms per slot at
9,600 bit/s. Vessels spend their first 60 seconds listening. What happens after
that depends on the station profile.

| Profile | Channel access and reports |
| --- | --- |
| `classA` | Enters with Message 3. Regular autonomous position reports use Message 1 and self-organizing TDMA (SOTDMA). Assigned position reports use Message 2. Static and voyage data use Message 5, which takes two consecutive slots on one channel. |
| `classBSo` | Self-organizes slots for Message 18 position reports and Message 24 static data. Sustained congestion can slow position reporting. |
| `classBCs` | Sends Messages 18 and 24. It measures energy in a short window within a candidate slot and tries another candidate when the first is busy. It skips the report if all candidates are exhausted. |
| `shore` | Sends Message 4 for time and position and Message 20 for reserved slots. Configured commands can carry individual assignments (16), channel management (22), and group assignments (23). |

[Profile and framing checks](doc/project/evidence/protocol/ais/checks.md)

### From a moving ship to a decoded shore report

When a Class A report is due, the vessel MAC chooses a channel and a slot using
its local observations and the reporting interval it has calculated. At
transmit time, reporting samples the vessel's current motion. The example
below follows a regular Message 1 from an eastbound vessel.

```mermaid
sequenceDiagram
    participant M as Vessel MAC
    participant A as Vessel reporting
    participant R as Vessel transmit chain
    participant V as Shared VHF medium
    participant S as Shore radio and MAC
    participant B as Shore reporting
    Note over M: Select channel and slot from local state
    M->>A: Request Message 1 at transmit time
    A-->>M: Typed report with MMSI, position, speed, and course
    M->>R: Encoded burst with frequency and power
    R->>V: Timed scalar transmission
    V-->>S: Propagated signal for the listening band
    Note over S: Check reception and frame, then update slot and peer state
    S->>B: Decoded report with channel and arrival timing
    Note over B: Emit reportReceived
```

Shore commands take the reverse path. In `ShoreControl`, shore schedules
Message 16 at 86 s and a regional Message 22 at 130 s. Message 16 addresses a
specific vessel and changes its reporting schedule. Message 22 provides
channel settings for an area. For an addressed command, the shore MAC uses the
target's last-heard channel when known. A broadcast uses its configured
channel. [Shore command configuration](examples/ais/omnetpp.ini)

### AIS physical layer

The AIS transmitter models 9,600 bit/s VHF bursts, including the RF ramp
and the encoded frame duration. Each station has one transmitter and two
independently tunable receive chains. They can receive simultaneously on
different channels while the station is listening. Both receivers sleep
during local transmission.

| Reception mode | How the receiver decides |
| --- | --- |
| `threshold` (default) | A burst must reach the configured sensitivity (−107 dBm by default). At burst end, its minimum signal-to-noise-and-interference ratio (SNIR) must exceed 6 dB by default. |
| `gmsk` | Eligible AIS bursts can be attempted below the threshold mode's sensitivity. The receiver uses calibrated Gaussian minimum shift keying (GMSK) tables to estimate acquisition from the minimum SNIR across the 24 training bits. For the remaining encoded bits, it accumulates error exposure using the SNIR and duration of each interval. It samples once at burst end when the resulting packet-error probability is between 0 and 1. |

Set `*.node.radio.receptionModel = "gmsk"` in `omnetpp.ini`, replacing
`node` with the station's submodule name or pattern. The model uses scalar
power and timing at runtime. The two nominal AIS channels are treated as
independent. Class B CS still bases its slot decision on sensed energy, so a
burst can make a slot busy even when decoding fails.
[PHY configuration](src/inet/physicallayer/wireless/ais/AisRadioPort.ned) ·
[Calibration and protocol checks](tests/protocol/ais/phy-gmsk-reception.md)

#### PHY class diagram

The NED compound modules configure the transmit and receive chains and the
shared scalar medium. The other boxes show the C++ classes used in the PHY.

```mermaid
classDiagram
    direction TB
    class AisRadioPort {
        <<NED>>
        receptionModel
    }
    class AisRadioMedium {
        <<NED>>
    }
    class AisTunableRadio {
        +tune(Hz)
    }
    AisRadioPort *-- "1" Radio : transmit chain
    AisRadioPort *-- "2" AisTunableRadio : receive chains
    Radio <|-- AisTunableRadio
    Radio *-- AisTransmitter : on transmit chain
    AisTunableRadio *-- AisReceiver : on each receive chain
    GenericReceiver <|-- AisReceiver
    Radio ..> RadioMedium : sends bursts and requests results
    AisRadioMedium ..> RadioMedium : configures
    AisReceiver ..> ScalarNoise : reads in-band noise and interference
```

#### PHY reception interaction

An interferer can arrive after reception has started. The receiver
accounts for the overlap when the complete burst is evaluated. A successful
PHY result still goes through the MAC's frame and checksum checks.

```mermaid
sequenceDiagram
    participant T as Transmitting radio
    participant M as Scalar radio medium
    participant R as AisTunableRadio
    participant P as AisReceiver
    participant A as Receiving AisMac
    T->>M: Send timed AIS burst
    M-->>R: Burst arrives on the tuned channel
    R->>M: Request reception attempt
    M->>P: Check eligibility
    Note over M,R: A second burst arrives on the same channel.
    R->>M: Request reception result at burst end
    M->>P: Evaluate burst with the full interference history
    P-->>M: PHY success or error
    M-->>R: Return result from cached decision
    R->>A: Pass frame with arrival timing and bit-error flag
    Note over A: Deliver a report only if PHY and frame checks pass.
```

#### PHY reception performance

In the PHY showcase, the GMSK receiver decoded 35 of 43 weak-link reports at
about −114 dBm. The threshold receiver decoded zero. On the same channel, the
early and late overlap cases had the same minimum SNIR of about 1.83 dB. The
wanted burst's GMSK packet-error probability fell from 45.6% with interference
during training to 11.7% with interference near the end. On separate channels,
the monitor decoded both overlapping reports in either mode.
[PHY showcase and run commands](showcases/ais/phy/doc/index.rst)

![Share of reports decoded in the weak-link, training-overlap, late-overlap, and separate-channel showcase scenarios](doc/src/users-guide/ais-implementation/phy-showcase-reception.png)

The bars divide the shore monitor's decoded-report count by the sum of the
sending MACs' transmitted-report counts. There is one run per case and mode
with seed set 1. The weak-link run covers 300 s, each same-channel run covers
60 ms, and the separate-channel run records from 9.99 to 10.06 s. These
fractions describe the selected runs.

![Isolated-burst packet-error rate versus input SNR for AIS Messages 1, 5, and 18, comparing scalar predictions with held-out waveform trials](doc/src/users-guide/ais-implementation/phy-gmsk-calibration.png)

The calibration figure compares the scalar model with independent, isolated
waveform trials for three held-out AIS frames. Points show the fraction of
2,500 trials at each signal-to-noise ratio (SNR) that failed to produce the
exact encoded bitstream, with 95% Wilson intervals. At comparable SNR near
the transition, the longer two-slot Message 5 burst has more opportunity for
bit errors. The isolated 10%, 20%, 50%, and 90% packet-error crossings agree
within 0.21 dB for these frames.
[Calibration manifest and overlap checks](tests/protocol/ais/phy-gmsk-reception.md#reference-and-fit)

With the INET and OMNeT++ environments loaded, run these commands from the
repository root. The showcase plot uses OMNeT++ result analysis and
Matplotlib. The calibration plot uses the saved trial counts and also needs
NumPy and SciPy.

```sh
result_root=$(mktemp -d)
for config in WeakLink TrainingOverlap LateOverlap SeparateChannels; do
  (cd showcases/ais/phy &&
    inet -u Cmdenv -c "$config" -r 0..1 --result-dir="$result_root") || exit 1
done
python3 showcases/ais/phy/plot.py "$result_root" "$result_root/phy-showcase-reception.png"
python3 tests/protocol/ais/plot_gmsk_calibration.py "$result_root/phy-gmsk-calibration.png"
```

### Runnable examples and showcases

With the OMNeT++ and INET environments loaded, run the launcher from the
scenario directory. Enable `AisExamples` and `AisShowcases` for their NED
packages. Both features depend on `Ais` and `VisualizationCanvas`.

| Directory | Configuration | What to watch |
| --- | --- | --- |
| `examples/ais` | `MixedFleet` | One Class A, one Class B SO, and one Class B CS vessel. Watch the shore messages during the listening minute, then compare the position reports from the three profiles. |
| `examples/ais` | `ShoreControl` | Watch Messages 16 and 22 in the packet log. Follow the addressed vessel's assigned reports and the regional channel change. |
| `examples/ais` | `CongestedHarbor` | Runs `-r 0` and `-r 1` select 2 and 12 Class A ships. Ships sit on both sides of shore. Their receive sensitivity makes the opposite side hard to hear, while both sides can reach shore. |
| `showcases/ais/phy` | `WeakLink`, `TrainingOverlap`, `LateOverlap`, `SeparateChannels` | Run `-r 0` for threshold reception and `-r 1` for calibrated GMSK. Compare decoded reports under matched propagation and traffic. |
| `showcases/ais/vesselmobility` | `OpposingTraffic` | A Class A vessel travels east at 7 m/s and a Class B SO vessel travels west at 5 m/s. They pass on parallel lanes roughly 142 s into the run. |
| `showcases/ais/vesselmobility` | `HarborManeuver` | One Class A vessel follows a BonnMotion trace. It turns north at 100 s, stops from 200 to 260 s, then resumes eastbound travel. Reports during the stop carry zero speed and unavailable course. |

For example, launch `inet -u Qtenv -c ShoreControl` in `examples/ais`, or
`inet -u Qtenv -c HarborManeuver` in `showcases/ais/vesselmobility`. Use
`-u Cmdenv` for batch runs.

[Harbor examples](examples/ais/README.md) ·
[Mobility showcase](showcases/ais/vesselmobility/doc/index.rst)

### Qtenv captures

**Passing vessels.** `OpposingTraffic` at 144.212 s, just after the vessels
pass. The trails show their routes and the white arrows show opposite
velocities. The packet log includes Message 20 from shore and Message 1 from
the Class A ship.

![Qtenv OpposingTraffic just after the two ships pass](doc/src/users-guide/ais-implementation/qtenv-opposing-traffic.png)

**Inside a VHF burst.** Double-click the ship-to-shore Message 1 at 144.133 s
in the packet log and expand **encapsulatedPacket → dissected data → decoded
AIS message**. This report has MMSI 244001001, speed over ground 136 in tenths
of a knot (13.6 kn), and course over ground 900 in tenths of a degree (90.0°).
The inspector keeps the 224 encoded frame bits and shows the decoded
168-bit payload in the same tree.

![Qtenv inspector with encoded AIS bits and the decoded Class A position report](doc/src/users-guide/ais-implementation/qtenv-decoded-report.png)

**Reporting while stopped.** `HarborManeuver` at 229.947 s. The trail shows
the east-to-north turn and ends at the stopped ship. The packet log shows
the ship still sending Message 1 to shore, including the burst at 225.893 s.

![Qtenv HarborManeuver with the stopped ship at the end of its trail](doc/src/users-guide/ais-implementation/qtenv-harbor-maneuver.png)

### Measured performance

#### Shore delivery as the fleet grows

The 12-vessel run delivered a smaller share of reports than the 2-vessel run
in all ten matched seeds. The mean fell by 5.61 percentage points, while the
absolute number of reports reaching shore increased. The example uses its
shipped geometry and receiver settings.

| Class A vessels | Runs | Mean delivery | Observed range | Reports decoded at shore per run |
| ---: | ---: | ---: | ---: | ---: |
| 2 | 10 | 99.76% | 97.62–100.00% | 82–84 |
| 12 | 10 | 94.15% | 91.20–96.41% | 456–483 |

![Paired shore delivery per seed for 2 and 12 vessels](doc/src/users-guide/ais-implementation/harbor-delivery.png)

Each line joins the two fleet sizes for one seed. Each point divides the shore
`reportsReceived:count` by the sum of vessel MACs'
`reportsTransmitted:count`. The counters include position and static reports
over the full 480 s run, with zero vessel transmissions during the first
60 s. Each run contributes equally to its fleet-size mean. The ranges show
the observed spread across seeds. [Per-run counts](doc/src/users-guide/ais-implementation/harbor-runs.csv)

#### Reports from moving and stopped vessels

The shore station decoded 24 reports over 240 s in `OpposingTraffic` and 45
over 360 s in `HarborManeuver`. In `HarborManeuver`, six reports arrived
while the vessel was stopped. Both traces are seed 1. Each step represents a
decoded report delivered to `shore.reporting`. The configurations differ in
fleet composition, movement, and duration.

![Cumulative shore report counts with listen-only and stopped intervals shaded](doc/src/users-guide/ais-implementation/mobility-reports.png)

#### Reproduce the figures

These runs used INET commit `22b73245bb` and OMNeT++ 6.5 release libraries.
From the INET root, with the OMNeT++ environment loaded and Python able to
import `matplotlib`, `numpy`, and `pandas`:

```sh
result_root=$(mktemp -d)
for run in 0 1; do
  for seed in 1 2 3 4 5 6 7 8 9 10; do
    (cd examples/ais &&
      inet -u Cmdenv -c CongestedHarbor -r "$run" --seed-set="$seed" \
        --result-dir="$result_root/CongestedHarbor/$seed") || exit 1
  done
done
for config in OpposingTraffic HarborManeuver; do
  (cd showcases/ais/vesselmobility &&
    inet -u Cmdenv -c "$config" -r 0 --result-dir="$result_root/$config" \
      '--**.shore.reporting.reportsReceived.result-recording-modes=+vector(count)') || exit 1
done
python3 doc/src/users-guide/ais-implementation/plot-results.py \
  "$result_root" "$result_root/figures"
```

The script reads the `.sca` and `.vec` files through `omnetpp.scave.results`.
It checks the matched seed and fleet selections, and checks each showcase
vector against its corresponding scalar. [Plot script](doc/src/users-guide/ais-implementation/plot-results.py)
