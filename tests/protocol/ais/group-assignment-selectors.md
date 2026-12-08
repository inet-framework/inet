# AIS group assignment selectors

The [selector fixture](M13716AisGroupAssignmentSelectors.test) uses five
northbound stations. All must decode both the controlling Message 4 and
the Message 23 command. The first variant addresses Class B SO cargo
stations in 51.95–52.05° N and 4.45–4.55° E. Four trajectories stay inside
that region during command reception. Echo remains at 4.6° E.

| Station | Class | Ship type | Selected by Class B SO cargo command |
| --- | --- | --- | --- |
| Alpha | A | 70 | No |
| Bravo | B SO | 70 | Yes |
| Charlie | B SO | 80 | No |
| Delta | B CS | 70 | No |
| Echo | B SO | 70 | No |

The Message 23 bounds are encoded as NE (2730, 31230) and SW (2670, 31170)
in units of 1/600 degree. Mode 1 selects AIS 1. The first command uses
station selector 4 and ship type 70. Five further runs set ship type 0
and test station selectors 0, 1, 2, 4, and 5. Reporting interval and quiet
time are zero. From 110 to 230 s, applicable position reports carry
the assignment indication and use AIS 1. Other vessels transmit position
reports on both channels. The fields and selectors come from ITU-R
M.1371-6 § A7-3.21, Tables 74 and 75.

## Message 23 range limit

The seventh run extends the command region to 54.4° N and places Echo
inside it near 54.2° N on the shore station's meridian. The shore's
transmitted coordinates place Echo more than 120 nautical miles away.
The command selects all station and ship types. Echo decodes the base
station's Message 4 and its Message 23 on the simulated radio path.
Within the 110–230 s observation window, Echo's transmitted Message 18
reports retain the autonomous flag and use both frequencies. Bravo, a
nearby Class B SO control inside the same region, reports in assigned
mode on AIS 1.

```mermaid
sequenceDiagram
    participant B as Nearby Bravo
    participant S as Shore station at 52° N
    participant E as Distant Echo
    participant O as Observer
    S->>B: Message 4 and regional Message 23
    S->>E: Same reports received beyond 120 nautical miles
    B-->>O: Assigned Message 18 transmission on AIS 1
    E-->>O: Autonomous Message 18 transmissions on AIS 1 and AIS 2
```

All seven variants passed the debug protocol runner with seed set 0.
Each run stops at 235 simulated seconds. The command below selects this
fixture from the AIS suite.

```sh
opp_run_protocol_tests --load . -p inet -m debug --no-build \
    -w '^tests/protocol/ais$' -f 'M13716AisGroupAssignmentSelectors\.test$'
```
