# Terrestrial random access and short data

The ship takes its controlled simplex RAC opportunities from the active decoded bulletin. Mobile Tx permission, the per-frame allowance, local observations and the shared equipment checks apply before admission. Selection uses the first cumulative group of preferred candidate tiers with at least eight starts and draws uniformly from that group. A failed search or final admission can trigger three further search intervals.

```mermaid
sequenceDiagram
    participant Ship
    participant Shore
    Shore->>Ship: Bulletin specifying RAC, ASC and access conditions
    Ship->>Shore: Message 92 on selected RAC
    Shore->>Ship: Message 13 on its first usable ASC
    Note over Ship: Check peer and the window captured for actual RF
    Ship->>Shore: Message 93 on RAC
    Note over Ship: Complete unacknowledged service on local RF end
```

In the Link ID 17 profile, #92 and #93 carry at most 217 and 218 application bytes. An acknowledged send holds its peer's next acknowledged submission until success or terminal failure. The #92 retry number advances only after a response timeout or a matching negative acknowledgment. The sender retains the access interval captured at the start of the actual burst. The shore selects its reply opportunity from its own advertised interval.

An accepted #0 comes from the current bulletin's controller on its ASC. A nonzero interval is in hexslots, with six physical slots per hexslot. A zero interval uses the bulletin. The latest accepted override replaces that controller's current override for a seeded duration of 4–8 minutes.

| Fixture | Observed behavior |
|---|---|
| `M20922VdeTerRacSelection.test` | With the same decoded nondefault interval, eight opportunities permit RF and seven prevent RF in that interval. |
| `M20922VdeTerShortData.test` | Two acknowledged sends to one peer and an unacknowledged send use actual RAC and ASC. Both maximum payloads reach the shore application and both oversized submissions fail. |
| `M20922VdeTerRacRetry.test` | Four insufficient searches end in a single no-access result. An authorized update enables a later legal opportunity in a separate run. |
| `M20922VdeTerMacOverride.test` | The matching override sets a one-burst quota while retaining the advertised interval. A foreign override leaves the result unchanged. After the maximum override lifetime, multiple actual short-data bursts in a frame confirm restoration of the bulletin quota. |
| `M20922VdeTerShortAckWindow.test` | A wrong-peer #13 arrives at the first ASC opportunity and leaves the request pending. The matching peer's #13 at the final ASC opportunity completes it. |
| `M20922VdeTerPriority.test` | Actual AIS prevents an overlapping fixed ASM transmission. ASM later uses its disjoint slot, and the same equipment completes a RAC transmission without overlap. |

The controlled tests cover the selected simplex request direction. Independent production cases for all five RAC tiers remain open.

The extended `M20922VdesOwnEquipmentReception.test` passed all nine combinations of local and remote AIS, ASM and TER under both configured isolation policies in the allocation build. Actual shore TER bulletin RF provides the local TER stimulus.
