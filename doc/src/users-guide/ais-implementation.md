# Maritime AIS in INET

The Automatic Identification System (AIS) lets ships broadcast their identity,
position, and motion over VHF. INET models what each vessel can hear, how it
chooses when to transmit, and which reports a shore station decodes. Shore can
also announce reserved slots and change reporting or channel settings. The
model implements a terrestrial subset of ITU-R M.1371-6. The [coverage
map](../../project/evidence/model/ais/coverage.md) links individual behaviors to
their protocol tests.

## Architecture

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
| `AisRadioMedium` | Uses INET's scalar radio model for propagation, received power, and interference. The default receive channels are 161.975 and 162.025 MHz, each with a 25 kHz band. The model accounts for RF burst timing and abstracts the GMSK waveform, adjacent-channel leakage, and antenna desensitization. |

[Station definitions](../../../src/inet/node/ais/) ·
[Reporting source](../../../src/inet/applications/ais/) ·
[MAC and framing source](../../../src/inet/linklayer/ais/) ·
[Radio source](../../../src/inet/physicallayer/wireless/ais/)

### Class diagram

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

### Station profiles

Each frequency has 2,250 slots per minute, or about 26.67 ms per slot at
9,600 bit/s. Vessels spend their first 60 seconds listening. What happens after
that depends on the station profile.

| Profile | Channel access and reports |
| --- | --- |
| `classA` | Enters with Message 3. Regular autonomous position reports use Message 1 and self-organizing TDMA (SOTDMA). Assigned position reports use Message 2. Static and voyage data use Message 5, which takes two consecutive slots on one channel. |
| `classBSo` | Self-organizes slots for Message 18 position reports and Message 24 static data. Sustained congestion can slow position reporting. |
| `classBCs` | Sends Messages 18 and 24. It measures energy in a short window within a candidate slot and tries another candidate when the first is busy. It skips the report if all candidates are exhausted. |
| `shore` | Sends Message 4 for time and position and Message 20 for reserved slots. Configured commands can carry individual assignments (16), channel management (22), and group assignments (23). |

[Profile and framing checks](../../project/evidence/protocol/ais/checks.md)

## From a moving ship to a decoded shore report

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
channel. [Shore command configuration](../../../examples/ais/omnetpp.ini)

## Binary broadcast applications

Set `hasApp = true` on an `AisVessel` or `AisBaseStation` and select
an `IApp` through `app.typename`. Use `AisSocket` to bind, wait for
confirmation and submit DAC, FI and application octets. The local outcome
identifies the request and reports whether the MAC submitted it to the radio.

Direct-UTC Class A, Class B SO and shore stations can transmit Message 8
in up to three consecutive slots using RATDMA. Mobiles must finish network
entry first and can commit at most twenty Message 8 RATDMA slots per AIS
frame across both channels. Set `mac.preferReservedBroadcastAccess = true`
to enable mobile ITDMA announcements through a suitable scheduled position
report or shore FATDMA transmission in an eligible advertised Message 20
block. FATDMA permits a shore burst of up to five slots. The option defaults
to false and the MAC can use RATDMA for a burst of up to three slots if an
eligible reserved opportunity is unavailable. Annex 2 stations can receive
bursts that fit up to five slots.
Class B CS can opt into single-slot application delivery with
`mac.receiveBinaryBroadcasts = true`.

## Runnable examples and showcases

With the OMNeT++ and INET environments loaded, run the launcher from the
scenario directory. Enable `AisExamples` and `AisShowcases` for their NED
packages. Both features depend on `Ais` and `VisualizationCanvas`.

| Directory | Configuration | What to watch |
| --- | --- | --- |
| `examples/ais` | `MixedFleet` | One Class A, one Class B SO, and one Class B CS vessel. Watch the shore messages during the listening minute, then compare the position reports from the three profiles. |
| `examples/ais` | `ShoreControl` | Watch Messages 16 and 22 in the packet log. Follow the addressed vessel's assigned reports and the regional channel change. |
| `examples/ais` | `CongestedHarbor` | Runs `-r 0` and `-r 1` select 2 and 12 Class A ships. Ships sit on both sides of shore. Their receive sensitivity makes the opposite side hard to hear, while both sides can reach shore. |
| `showcases/ais/vesselmobility` | `OpposingTraffic` | A Class A vessel travels east at 7 m/s and a Class B SO vessel travels west at 5 m/s. They pass on parallel lanes roughly 142 s into the run. |
| `showcases/ais/vesselmobility` | `HarborManeuver` | One Class A vessel follows a BonnMotion trace. It turns north at 100 s, stops from 200 to 260 s, then resumes eastbound travel. Reports during the stop carry zero speed and unavailable course. |

For example, launch `inet -u Qtenv -c ShoreControl` in `examples/ais`, or
`inet -u Qtenv -c HarborManeuver` in `showcases/ais/vesselmobility`. Use
`-u Cmdenv` for batch runs.

[Harbor examples](../../../examples/ais/README.md) ·
[Mobility showcase](../../../showcases/ais/vesselmobility/doc/index.rst)

## Qtenv captures

**Passing vessels.** `OpposingTraffic` at 144.212 s, just after the vessels
pass. The trails show their routes and the white arrows show opposite
velocities. The packet log includes Message 20 from shore and Message 1 from
the Class A ship.

![Qtenv OpposingTraffic just after the two ships pass](ais-implementation/qtenv-opposing-traffic.png)

**Inside a VHF burst.** Double-click the ship-to-shore Message 1 at 144.133 s
in the packet log and expand **encapsulatedPacket → dissected data → decoded
AIS message**. This report has MMSI 244001001, speed over ground 136 in tenths
of a knot (13.6 kn), and course over ground 900 in tenths of a degree (90.0°).
The inspector keeps the 224 encoded frame bits and shows the decoded
168-bit payload in the same tree.

![Qtenv inspector with encoded AIS bits and the decoded Class A position report](ais-implementation/qtenv-decoded-report.png)

**Reporting while stopped.** `HarborManeuver` at 229.947 s. The trail shows
the east-to-north turn and ends at the stopped ship. The packet log shows
the ship still sending Message 1 to shore, including the burst at 225.893 s.

![Qtenv HarborManeuver with the stopped ship at the end of its trail](ais-implementation/qtenv-harbor-maneuver.png)

## Measured performance

### Shore delivery as the fleet grows

The 12-vessel run delivered a smaller share of reports than the 2-vessel run
in all ten matched seeds. The mean fell by 5.61 percentage points, while the
absolute number of reports reaching shore increased. The example uses its
shipped geometry and receiver settings.

| Class A vessels | Runs | Mean delivery | Observed range | Reports decoded at shore per run |
| ---: | ---: | ---: | ---: | ---: |
| 2 | 10 | 99.76% | 97.62–100.00% | 82–84 |
| 12 | 10 | 94.15% | 91.20–96.41% | 456–483 |

![Paired shore delivery per seed for 2 and 12 vessels](ais-implementation/harbor-delivery.png)

Each line joins the two fleet sizes for one seed. Each point divides the shore
`reportsReceived:count` by the sum of vessel MACs'
`reportsTransmitted:count`. The counters include position and static reports
over the full 480 s run, with zero vessel transmissions during the first
60 s. Each run contributes equally to its fleet-size mean. The ranges show
the observed spread across seeds. [Per-run counts](ais-implementation/harbor-runs.csv)

### Reports from moving and stopped vessels

The shore station decoded 24 reports over 240 s in `OpposingTraffic` and 45
over 360 s in `HarborManeuver`. In `HarborManeuver`, six reports arrived
while the vessel was stopped. Both traces are seed 1. Each step represents a
decoded report delivered to `shore.reporting`. The configurations differ in
fleet composition, movement, and duration.

![Cumulative shore report counts with listen-only and stopped intervals shaded](ais-implementation/mobility-reports.png)

### Reproduce the figures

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
vector against its corresponding scalar. [Plot script](ais-implementation/plot-results.py)
