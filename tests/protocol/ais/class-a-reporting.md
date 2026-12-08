# Class A reporting

C4 derives Class A report times and static data transmission. The anchored
case observes alternating channels and the three-minute interval in position
reports. The observer decodes the first report's extended ITDMA increment
from the shore reception and checks that the next transmission on the same
channel starts at the announced slot. The static case receives a complete
424-bit Message 5 and verifies the configured vessel name. Both drive the
vessel and production radio configuration.

The static case changes the destination between reports, then observes the
next periodic Message 5 roughly six minutes after the field-triggered
transmission. It also runs across the first daily manufacturer report. The
shore decodes two Class A Message 24 Part B reports with the vessel MMSI and
configured 42-bit manufacturer identifier. The first is transmitted within
12 minutes of startup. The second follows the first by 24 hours plus the
slot-access delay. Exactly two Message 24 reports rule out a Part A report
or an early repeat in this run.

```mermaid
sequenceDiagram
    participant V as Class A vessel
    participant S as Shore receiver
    Note over V: Start and enter the link
    V->>S: First Message 24B within 12 minutes
    Note over V: Wait 24 hours, then select an eligible slot
    V->>S: Repeat Message 24B with the same manufacturer ID
```

[Anchored position reports](M13716AisClassAReporting.test) · [Static reports](M13716AisClassAStaticReport.test)

## Slot pairs for a field-triggered Message 5

At 132 s, the scenario changes the ship's destination and observes its first
Message 5 random-access search. The observer derives the occupied AIS 1 slots
from the Message 20 blocks decoded by the ship and checks the 150 candidate
start slots, including the second slot of a burst that starts at the end of
the window.

| Shore reservation | Expected outcome |
| --- | --- |
| Every third slot | The ship transmits once in an eligible pair on AIS 1. Shore decodes the complete 424-bit Message 5 with the changed destination. |
| Every second slot | The window contains isolated free slots. The search offers no pair and neither station observes a Message 5 exchange. |

Both runs use seed set 0 and stop at 245 s. Position reports bracket the
destination change and retain the three-minute cadence and channel alternation.

[Message 5 slot-pair access test](M13716AisClassAStaticPair.test)

## Speed thresholds and delayed rate reduction

The speed-cadence fixture runs at 7.20, 7.21, 11.83 and 11.84 m/s across
the 14- and 23-knot thresholds. It checks nominal Message 1 intervals of
10, 6, 6 and 2 s and alternation between the two channels. An underway
vessel with unavailable velocity transmits the unavailable speed and course
codes and uses the 10 s default.

Another run slows from 13 to 4 m/s at 140 s. The position reports show the
new speed while retaining the two-second cadence through the three-minute
hold. The spacing returns to approximately 10 s after the hold. The
network-entry report in that run starts after the listen window closes.
Its encoded longitude matches the moving vessel's position at transmission
and differs from the position at the end of the listen window. The six
runs use seed set 1. The slowdown run stops at 450 s and the other runs
stop at 175 s.

[Speed cadence and entry sampling](M13716AisClassASpeedCadence.test) · [Over-the-air reservation migration](autonomous-reservation-migration.md)

## Course changes and anchor drag

The course-change test uses a timestamped track and decodes transmitted RF
frames. Crossing north from 359° to 1° at 130 s leaves the regular Message 1
schedule in effect. The turn from 1° to 15° at 165 s produces the first
supplemental Message 3 at 165.653 s, within 150 slots of the turn. Regular
Message 1 reports continue during the turn and resume their ordinary cadence
after it. A matched run uses the same track with heading unavailable. The
RF frames encode true heading as 511, retain the same course over ground,
and meet the same report timing checks. A third run adds a shore Message 16
before the turn. The vessel uses Message 2 for regular reports and sends
two supplemental Message 3 reports between consecutive Message 2 reports
during the turn. All three runs use seed set 0 and stop at 250 s.

The anchor-drag test holds the ship's heading east and begins movement at
80 s at about 1.2 knots. Westward travel qualifies as anchor drag after ten
seconds and brings the reports to a ten-second cadence. Eastward travel at
the same speed retains the three-minute cadence. Both runs use seed set 0
and stop at 245 s.

[Course change](M13716AisClassACourseChange.test) · [Anchor drag](M13716AisClassAAnchorDrag.test)
