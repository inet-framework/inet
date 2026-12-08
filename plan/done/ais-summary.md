# AIS in INET

The maritime Automatic Identification System (AIS) model simulates what vessels and shore stations hear on a shared VHF radio link. Ships broadcast their position and identity. A shore station can also provide synchronization, announce reservations, assign reporting schedules and change which channels ships use. See the [detailed AIS plan](ais.md) and [verification results](../../doc/project/evidence/model/ais/results.md).

When a sustained rate change moves the Class A or Class B SO position
schedule, the vessel retains suitable slots, announces new slots and
explicitly releases obsolete ones. This lets receiving stations update
their reservation maps as the vessel changes cadence.

## What each station does

| Station | Behavior in the simulation |
| --- | --- |
| Class A vessel | Listens for one minute and enters with a Message 3 position report. It uses Message 1 for regular autonomous slot reservations, Message 2 on an assigned schedule and Message 3 for low-rate and supplemental reports. A Message 5 with ship and voyage details occupies two consecutive slots on one channel. |
| Class B “SO” vessel | Uses self-organizing slot reservations. Sends position in Message 18 and static data in two Message 24 parts. Sustained congestion can slow its position reporting. |
| Class B “CS” vessel | Listens for radio energy before transmitting in a candidate period. If every candidate is busy, it skips that report. Uses the same position and static message types as Class B “SO”. |
| Shore base station | Sends its time and position in Message 4 and announces fixed slot reservations in Message 20. It can also send addressed assignments, group commands and channel changes. |

## How the classes and modules fit together

Ships and shore stations use the same reporting, channel access and radio components. The configured equipment profile selects the reports and access rules.

| Status | Types |
| --- | --- |
| **New AIS NED modules** | `AisVessel` and `AisBaseStation` compose the stations. `AisRadioPort` connects the MAC to the radio chains. |
| **New AIS classes** | `AisReporting` builds and delivers reports. `AisMac` runs channel access. `AisSlotMap` stores local slot observations and `AisMessage` represents decoded payloads. |
| **New AIS radio classes** | `AisTransmitter` sets burst timing, frequency and power. `AisTunableRadio` and `AisReceiver` add retuning. |
| **Existing INET types** | `IMobility` provides motion and `IGeographicCoordinateSystem` converts coordinates. `BitsChunk` holds the encoded frame. `Radio`, `GenericReceiver`, `GenericTransmission` and the scalar `RadioMedium` carry the bursts. |

```mermaid
classDiagram
    direction TB
    class AisVessel {
        <<new>>
    }
    class AisBaseStation {
        <<new>>
    }
    class AisReporting {
        <<new>>
    }
    class AisMac {
        <<new>>
    }
    class AisRadioPort {
        <<new>>
    }
    class AisSlotMap {
        <<new>>
    }
    class AisMessage {
        <<new>>
    }
    class AisTransmitter {
        <<new>>
    }
    class AisTunableRadio {
        <<new>>
    }
    class AisReceiver {
        <<new>>
    }
    class BitsChunk {
        <<existing>>
    }
    class IMobility {
        <<existing>>
    }
    class IGeographicCoordinateSystem {
        <<existing>>
    }
    class Radio {
        <<existing>>
    }
    class GenericReceiver {
        <<existing>>
    }
    class GenericTransmission {
        <<existing>>
    }
    class RadioMedium {
        <<existing>>
    }
    AisVessel *-- AisReporting
    AisBaseStation *-- AisReporting
    AisVessel *-- AisMac
    AisBaseStation *-- AisMac
    AisVessel *-- AisRadioPort
    AisBaseStation *-- AisRadioPort
    AisReporting <--> AisMac : exchanges reports
    AisReporting ..> IMobility : reads motion
    AisReporting ..> IGeographicCoordinateSystem : converts coordinates
    AisMac *-- AisSlotMap : owns local slot state
    AisMac ..> AisMessage : handles payloads
    AisMac ..> BitsChunk : encodes and decodes frames
    AisMac <--> AisRadioPort : frames and observations
    AisRadioPort *-- Radio : transmit chain
    AisRadioPort *-- AisTunableRadio : two receive chains
    Radio *-- AisTransmitter : transmit chain only
    AisTunableRadio *-- AisReceiver
    Radio <|-- AisTunableRadio
    GenericReceiver <|-- AisReceiver
    AisTransmitter ..> GenericTransmission : creates bursts
    Radio <--> RadioMedium : carries the signal
```

Follow a regular Class A position report from ship to shore.

1. **Choose when to send.** `AisReporting` supplies the reporting interval. `AisMac` consults its local `AisSlotMap` to select a channel and slot.
2. **Build the report.** At transmission time, `AisReporting` reads the vessel's motion through `IMobility` and creates an `AisMessage` with the current latitude and longitude. `AisMac` encodes it and hands the frame bits to `AisRadioPort`.
3. **Carry the signal.** The radio transmits through the shared INET medium, which models propagation and interference. The shore radio port passes the received frame, channel and timing to its own `AisMac`.
4. **Use the report.** The shore MAC checks the frame checksum, learns any slot reservation carried in the report and passes the decoded position to `AisReporting`. Shore control messages travel through the same components in the opposite direction. For a Class B “CS” transmission, the radio port also provides the power measurement the MAC uses to decide whether to send.

## A ship joins a busy harbor

Each VHF channel has 2,250 slots per minute, or about 26.7 ms per slot. A station can listen on both channels in parallel and transmit on one at a time. Each station builds its own view of channel activity from what it can hear.

In this example, a Class A ship powers up within 120 nautical miles of a shore station. During its first minute of listening it receives the shore station's position and matching reservation announcement. The ship then makes its first transmission in a permitted slot.

```mermaid
sequenceDiagram
    participant Shore as Shore station
    participant Ship as New Class A vessel
    Note over Ship: Listen on both channels for one minute
    Shore->>Ship: Message 4 provides the shore position and identity
    Shore->>Ship: Message 20 announces reserved slots
    Note over Ship: Choose a permitted entry slot
    Ship->>Shore: Message 3 starts network entry
    Note over Ship: Announce upcoming slots during the first frame
    Ship->>Shore: Regular Message 1 position reports
```

## A Class B vessel encounters a busy channel

A Class B “CS” vessel may skip a candidate because it hears a burst it cannot decode. For example, with a threshold of −97 dBm, a vessel measuring −92 dBm during its sensing window tries a later candidate. Another vessel measuring −102 dBm on the same channel may transmit.

```mermaid
flowchart LR
    A["Check energy in the candidate period"] --> B{"Above the sensing threshold?"}
    B -->|No| C["Transmit the report"]
    B -->|Yes| D{"Another candidate available?"}
    D -->|Yes| A
    D -->|No| E["Skip this report"]
```

## A shore station changes a vessel's settings

Suppose the shore station assigns a schedule to one Class A vessel and later broadcasts new frequencies for part of the harbor. The addressed vessel uses Message 2 on its assigned schedule. An eligible ship in the announced area retunes, while a ship outside continues on its applicable channels. To restrict transmission to one of the two channels, shore uses Message 23. Both receivers stay active.

```mermaid
sequenceDiagram
    participant Shore as Shore station
    participant Inside as Addressed vessel in the area
    participant Outside as Other vessel outside the area
    Shore->>Inside: Message 16 assigns a schedule
    Inside->>Shore: Message 2 on the assigned schedule
    Note over Shore,Outside: Both vessels receive the shore position in Message 4
    Shore->>Inside: Message 22 announces regional channels
    Shore->>Outside: Same regional broadcast
    Note over Inside: Apply the new channel settings
    Note over Outside: Continue on its applicable channels
```

## What the examples will show

| Planned example | What to look for |
| --- | --- |
| `MixedFleet` | One vessel of each class and a shore station. Compare which reports arrive, when they arrive and on which channel. |
| `ShoreControl` | Follow an assignment and a regional channel change. Compare the stations that apply each command with those outside its scope. |
| `CongestedHarbor` | Two ships can reach shore but cannot hear one another. Each report reaches shore in isolation. Overlap the reports on one channel and observe the resulting loss. Compare delivery and channel occupancy as the fleet grows. |

The model will use bit-accurate framing for supported messages and packet-level radio propagation and interference. Satellite AIS, hardware waveforms and NMEA integration are follow-up work. The [verification plan](ais.md#execution-and-completion) describes the checks that will establish the modeled behavior.
