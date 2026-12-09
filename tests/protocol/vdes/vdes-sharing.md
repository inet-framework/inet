# Terrestrial and satellite sharing

Pair A carries bulletin discovery, random access and assignments. A pair-C data assignment identifies its DC and acknowledgment subchannel on the shared band's resource map. The satellite applies one half-duplex schedule across both pairs. A vessel monitors applicable terrestrial maps regardless of which shore serves it. At shared-band uplink admission it checks fixed resources and decoded assignments, including DSCH renewals.

```mermaid
sequenceDiagram
    participant Foreign shore
    participant Satellite
    participant Vessel
    Satellite->>Vessel: Pair A ASC, #12 assigns pair-C DC1
    Foreign shore->>Vessel: Lower terrestrial ASC, #4 overlaps the future shared ACK
    Satellite->>Vessel: Pair C, 100 kHz mode-28 downlink
    Note over Vessel: The decoded TER assignment protects the shared uplink
    Satellite->>Vessel: Later grant on pair A and retry on pair C
    Vessel->>Satellite: Pair C DSCH, #29 at a clear opportunity
```

In the first default subframe, DC1 starts at slot 210 and its acknowledgment starts at slot 605. A mode-28 frame uses 90 mapped slots and 2.392 seconds of RF. The ship transmits #29 with Link ID 20 on the 50 kHz shared lower band. An otherwise matching #29 on pair A has no effect on a pair-C assignment.

| Fixture | Evidence |
|---|---|
| `M20922VdesSharedMode28` | Tests clear shared downlink, foreign-shore assignment protection, exact propagation of the shared acknowledgment, an injected acknowledgment on pair A and eventual recovery. After an initial assignment expires, a separate pair of runs compares a decoded DSCH renewal with a control without the renewal. |
| `M20922VdesTerSatelliteSharing` | Tests a mode-21 uplink on pair C outside shore coverage alongside autonomous terrestrial use. |
| `M20922VdesSharedInterference` | Applies actual 100 kHz upper-band terrestrial RF during the shared downlink. The first acknowledgment reports loss, and recovery follows in a later opportunity. |

Coverage is limited to the configured pair-A and pair-C maps, functional scalar reception and the named resources. The fixtures do not establish quantitative partial-band behavior.
