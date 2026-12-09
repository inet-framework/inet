# Satellite bulletin board

The pair-A discovery receiver monitors the BBSC at the start of the UTC minute. A 90-slot window carries six mode-32 information blocks of 15 slots each. The scheduler abandons a window if an uplink reception prevents the satellite from starting one of the fragments. The receiver accepts a board after decoding all six fragments in order within one window. Signature bytes are retained under scenario trust.

```mermaid
sequenceDiagram
    participant Satellite
    participant Vessel
    Satellite->>Vessel: BBSC #1 through #6 for version 1
    Satellite->>Vessel: ASC #10 for version 1
    Satellite->>Vessel: BBSC #1 through #6 for future version 2
    Satellite->>Vessel: ASC #10 for version 2
    Note over Vessel: Keep version 1 until version 2 starts
    Note over Vessel: Use version 2 and its access settings
    Satellite-->>Vessel: Incomplete version 3
    Note over Vessel: Version 2 expires, restore version 1 and its settings
```

| Fixture | Evidence |
|---|---|
| `M20922VdeSatSbbEncoding` | Independent packed channel-pair and MAC settings blocks including CRCs. Rejects invalid map lengths and verifies the 64 opaque signature bytes. |
| `M20922VdeSatChannelPairs` | Checks the six pair directions and bandwidths. Compares every pair-A slot with Figure 52. The nominal subframe starts are 0, 810 and 1530. |
| `M20922VdeSatSbbBroadcast` | Observes six production bursts in the 50 kHz downlink at 161.9125 MHz. A scripted uplink reaches the production satellite between the first and second fragments in one run. The first window remains incomplete and the vessel acquires the next. |
| `M20922VdeSatSbbReception` | Decodes actual RF for three versions, including an incomplete replacement and a foreign settings update. Checks activation, fallback and expiry. The actual local TER request starts during discovery and reaches RF after the protected reception interval. |
| `M20922VdeSatGuardSlots` | Checks the last complete five-slot RAC burst and an intentionally illegal burst that overlaps the guard. The independent physical arrival times use a 3,000 km slant range. |

```mermaid
flowchart LR
    A["RAC slots 630 through 808"] --> B["Guard slot 809"]
    B --> C["Next ASC starts at 810"]
    D["Five-slot start at 800 fits RAC"] --> E["Burst reaches satellite before its next downlink"]
    F["Five-slot start at 805 enters guard"] --> G["At 3,000 km the burst would reach into the next downlink"]
```

The satellite initiates downlink RF 2 ms before the nominal slot boundary. Ship RF starts on the slot boundary. At 600 km the path adds 2.001385 ms, and at 3,000 km it adds 10.006923 ms. The model uses the computed maximum signal delay in the reception window. The standard's illustrative differential guard rounds to 8 ms.
