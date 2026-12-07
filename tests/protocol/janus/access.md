# JANUS abstract PHY and channel access checks

The [JANUS plan](../../../plan/pending/janus.md) specifies the PHY (C4), channel observation (C5), ordinary access (C6), emergency request (C8) and announced occupancy (C9). [JanusIdleAccess.test](JanusIdleAccess.test) drives the production radio, medium, MAC and queue through thirteen scenarios in a single fixture. The pinned base lacked these JANUS paths.

| Run | Stimulus | Production evidence |
| --- | --- | --- |
| 0 | Queue an ordinary baseline on an idle channel at zero. | The MAC measures 22 windows and departs at 2.2 s. The dimensional transmission has the 64-bit payload, original band and 0.2/0.9 s timing. No contention draw. |
| 1 | Deliver four consecutive busy windows immediately before the initial decision, using a generic signal at three times the background power. | The MAC records four busy windows, waits for the idle completion at 2.3 s, and makes one draw at the end of the first slot. Seed 1 selects departure at 3.4 s. An independent call to the production observation function at 2.25 s measures 2.5 pW, which includes half a window of the signal that ended at 2.2 s. |
| 2 | Finish reception of an energy-idle reservation packet at the initial access decision, at 2.2 s. | The radio accepts it, the application receives it with the original receive timestamps, and the MAC treats the channel as occupied during the remainder of the run. There is no departure or draw in that interval. |
| 3 | Repeat run 2 with an invalid CRC. | The radio still delivers the physically valid packet. The MAC records one invalid reception, delivers no baseline to the app and departs at 2.2 s. |
| 4 | While a generic signal is present, push two emergency packets and an ordinary baseline into the node's queue. | Emergency departures are at 0.1 and 1.2 s. The ordinary packet then uses the initial observation period and departs at 4.5 s. |
| 5 | Begin receiving a valid reservation packet, then overlap it with a strong same-band signal. | The wanted packet was attempted before interference. The radio delivers a bit-error indication and the MAC rejects the packet. |
| 6 | Receive a 10 s repeat announcement starting at 1 s. Queue an ordinary packet at 8.3 s. | The predicted [11,12.1) interval blocks the otherwise eligible [10.5,11.6) transmission. The completed initial windows are idle. |
| 7 | Repeat run 6 with a 1 s repeat interval. | The application receives the broadcast, and the shorter-than-baseline repeat creates no occupancy. The local radio departs at 10.5 s. |
| 8 | Start the strong compatible generic interferer before the wanted JANUS signal. | The radio has an active reception during the wanted arrival and the wanted signal is never attempted. |
| 9 | Shift the interferer centre frequency in run 1 upward by half the bandwidth. | Half the energy overlaps in frequency. With the additional 50% time overlap, the production observation helper measures 1.75 pW. |
| 10 | Follow busy initial access with seven slots that each begin with interference. | The MAC drops the baseline at 9.0 s, the first busy completion of the seventh slot. The MAC consumes zero draws. |
| 11 | End the initial interference at 2.0 s. | The final initial window is idle, but the guard blocks direct access at 2.2 s. The first contention decision at 3.3 s grants access. |
| 12 | Reject the first eligible draw at 3.4 s, then interfere across four windows of the next slot. | The MAC consumes no draw at 4.5 s. The next eligible draw grants access at 5.6 s. The entire attempt consumes two draws. |

```mermaid
sequenceDiagram
    participant R as Local radio
    participant M as Local MAC
    participant A as Application
    Note over R,M: Reservation arrives during [1.1, 2.2)
    R->>M: Deliver received baseline at 2.2 s
    M->>M: Verify CRC and record interval [2.2, 12.2)
    M->>A: Deliver the valid message
    M->>M: Run the initial ordinary-access decision at 2.2 s
    Note over M: [2.2, 3.3) intersects the reservation
```

The fixture uses the selected ANEP-87 timing and fields. Fixed background, threshold reception, first contention slot alignment, and receiver-local occupancy are model choices. The tests do not establish adaptive estimation, an on-air modem implementation or preemption. The [node module test](../../module/JanusNode_1.test) separately observes successful delivery through a 150 m vertical acoustic path with real generated application traffic.
