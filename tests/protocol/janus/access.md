# JANUS abstract PHY and channel access checks

The [JANUS plan](../../../plan/pending/janus.md) specifies the PHY (C4), channel observation (C5), ordinary access (C6), emergency request (C8) and announced occupancy (C9). [JanusIdleAccess.test](JanusIdleAccess.test) drives the production radio, medium, MAC and queue through 40 scenarios in a single fixture. The pinned base lacked these JANUS paths.

| Run | Stimulus | Production evidence |
| --- | --- | --- |
| 0 | Queue an ordinary baseline on an idle channel at zero. | The MAC measures 22 windows and departs at 2.2 s. The dimensional transmission has the 64-bit payload, original band and 0.2/0.9 s timing. No contention draw. |
| 1 | Deliver four consecutive busy windows immediately before the initial decision, using a generic signal at three times the background power. | The MAC records four busy windows, waits for the idle completion at 2.3 s, and makes one draw at the end of the first slot. Seed 1 selects departure at 3.4 s. An independent call to the production observation function at 2.25 s measures 2.5 pW, which includes half a window of the signal that ended at 2.2 s. |
| 2 | Finish reception of an energy-idle reservation packet at the initial access decision, at 2.2 s. | The radio accepts it, the application receives it with the original receive timestamps, and the MAC treats the channel as occupied during the remainder of the run. There is no departure or draw in that interval. |
| 3 | Repeat run 2 with an invalid CRC. | The radio still delivers the physically valid packet. The MAC records one invalid reception, delivers no baseline to the app and departs at 2.2 s. |
| 4 | While a generic signal is present, push two emergency packets and an ordinary baseline into the node's queue. | Emergency departures are at 0.1 and 1.2 s. The ordinary packet then uses the initial observation period and departs at 4.5 s. |
| 5 | Begin receiving a valid reservation packet, then overlap it with a strong same-band signal. Queue an ordinary packet at 2.3 s. | The wanted packet was attempted before interference. Its logical CRC is valid, but the radio delivers a bit-error indication. The MAC rejects the packet and departs at 4.5 s after 22 idle windows. Compare run 35. |
| 6 | Receive a 10 s repeat announcement starting at 1 s. Queue an ordinary packet at 8.3 s. | The predicted [11,12.1) interval blocks the otherwise eligible [10.5,11.6) transmission. The completed initial windows are idle. |
| 7 | Repeat run 6 with a 1 s repeat interval. | The application receives the broadcast, and the shorter-than-baseline repeat creates no occupancy. The local radio departs at 10.5 s. |
| 8 | Start the strong compatible generic interferer before the wanted JANUS signal. | The radio has an active reception during the wanted arrival and the wanted signal is never attempted. |
| 9 | Shift the interferer centre frequency in run 1 upward by half the bandwidth. | Half the energy overlaps in frequency. With the additional 50% time overlap, the production observation helper measures 1.75 pW. |
| 10 | Follow busy initial access with seven slots that each begin with interference. Queue another ordinary packet at 8.95 s and make its last initial window busy. | The MAC drops the first baseline at 9.0 s without a draw. The next packet starts its own initial observation and departs at 12.4 s after one draw, using the initial contention probability. |
| 11 | End the initial interference at 2.0 s. | The final initial window is idle, but the guard blocks direct access at 2.2 s. The first contention decision at 3.3 s grants access. |
| 12 | Reject the first eligible draw at 3.4 s, then interfere across four windows of the next slot. | The MAC consumes no draw at 4.5 s. The next eligible draw grants access at 5.6 s. The entire attempt consumes two draws. |
| 13 | Receive a reservation covering [4.05, 5.05) while an ordinary packet is pending. | The window ending at 5.1 s is access-busy and the following window is idle. Both are energy-idle. The guard forces contention, and the seeded first draw grants departure at 6.3 s. |
| 14 | Receive reservations covering [5, 15) and [10, 20). Start ordinary observation at 12.9 s. | All 71 windows through 20 s are access-busy. The first idle completion is 20.1 s, and the seeded first draw grants departure at 21.2 s. |
| 15 | Receive the valid reservation from run 2 and enqueue an emergency packet at 2.3 s. | The emergency packet departs immediately while the reservation is active, with no energy observation or contention draw. |
| 16–18 | Send a compatible packet at 0.99, 1, or 1.01 pW with 1 pW receiver sensitivity and a permissive SNIR threshold. | Only the latter two receptions are attempted and delivered. |
| 19–21 | Use the same powers with a 0 dB SNIR threshold and lower sensitivity. | All three receptions are attempted. The indicated minimum SNIR is below, equal to, or above 1 respectively. Only the last packet is delivered to the application. |
| 22–24 | Use each of two 0.6 pW interferers alone, then both simultaneously. | The last initial window measures 1.6 pW, 1.6 pW, and 2.2 pW respectively. The MAC records four energy-busy windows only with both interferers and defers departure from 2.2 s to 3.4 s. |
| 25 | Send a strong baseline centered at 16 kHz, outside the local 4160 Hz band. | The local radio does not attempt reception. Sensed power stays at 1 pW and ordinary access occurs at 2.2 s. |
| 26 | Start receiving a compatible signal at 1 s, then inject an emergency request at 1.1 s. | The radio has started reception when it switches to transmit at 1.1 s. The interrupted reception reaches neither the application nor the MAC drop path. |
| 27–29 | Send a physically valid, CRC-correct version-4 reservation, receive a compatible foreign packet, or inject a baseline with no protocol tag directly at the MAC. | Each packet is rejected with the expected drop category. Ordinary access remains at 2.2 s. |
| 30–32 | Put 1.9 pW, exactly the 3 dB threshold, or 2.1 pW in the final window. | Only the above-threshold case is busy and defers departure to 3.4 s. The probe checks the integrated power against the exact threshold used by the MAC. |
| 33 | End a 3 pW interferer and start a 6 pW interferer at the observation boundary at 2.2 s. | The window ending at the first start measures 1 pW, the window ending at 2.2 s measures 4 pW, and the next window measures 7 pW. |
| 34 | Send the repeat announcement from run 6 and acquire an ordinary packet at 19 s. | The packet departs at 21.2 s, when a second prediction would overlap. The original prediction blocks the earlier candidate in run 6. |
| 35 | Repeat run 5 with the interfering signal removed. | The MAC delivers the reservation. Every ordinary observation is access-busy with idle energy. The ordinary packet cannot depart at 4.5 s. |
| 36 | Shift the 100 pW interferer from run 5 to end 1 ns before the wanted arrival at 1.1 s. | The local radio observes the interferer ending as scheduled. The wanted packet arrives with minimum SNIR 100 and no bit errors. The MAC delivers its reservation and holds ordinary access past 4.5 s. |
| 37 | Move the last busy endpoint in run 11 from 2.0 s to 1.0 s. | All four busy windows occur by 1.0 s. The guard has expired by 2.2 s, when the MAC departs without a contention draw. |
| 38 | Push an ordinary baseline with distinct application data synchronously during the first switch to TX at 2.2 s. | The first frame has been committed and the radio has yet to start it. The MAC pulls packets at 0 and 3.3 s, transmits them in order at 2.2 and 5.5 s, and restores RX at 3.3 and 6.6 s. The second observation starts with the window ending at 3.4 s. |
| 39 | Repeat run 2 with the schedule bit clear and a valid CRC, retaining the reservation index bits. | Both runs deliver at 2.2 s, ahead of the same-time access observation. The final window measures 1.5 pW in each run. With scheduling disabled, the MAC departs at 2.2 s without a contention draw. |

The fixture uses 1 pW integrated background power and 4160 Hz listening bands. This yields exactly 1.0 minimum SNIR for the 1 pW equality stimulus. Runs 13–24 passed in debug mode against `891e32abe8`. The expanded cases use the production implementation at `8642d6b175`.

The MAC uses the second simulation RNG. Independently scaling the first MT19937 outputs by 2⁻³² gives 0.41702200 for seed 1, 0.55079790 for seed 3, and 0.87342940 followed by 0.01111444 for seed 8. In run 10, seed 3 accepts at the fresh attempt's probability of 2/3 and would reject with a stale counter of 2 or higher. In run 12, seed 8 rejects at 3.4 s and accepts at 5.6 s. The probe checks the draw count at exhaustion and the final draw counts.

```mermaid
sequenceDiagram
    participant R as Local radio
    participant M as Local MAC
    participant A as Application
    Note over R,M: CRC-valid announcement arrives during [1.1, 2.2)
    R->>M: Deliver received baseline at 2.2 s
    M->>M: Verify CRC and record interval if schedule bit is set
    M->>A: Deliver the valid message
    M->>M: Run the initial ordinary-access decision at 2.2 s
    alt Schedule enabled
        Note over M: [2.2, 3.3) intersects the reservation
    else Schedule disabled
        M->>R: Transmit the queued baseline
    end
```

```mermaid
sequenceDiagram
    participant P as Test probe
    participant Q as Packet queue
    participant M as Local MAC
    participant R as Local radio
    M->>R: 2.2 s Switch to TX after committing first packet
    R->>P: Notify TX mode synchronously
    P->>Q: Enqueue the next ordinary packet
    Q->>M: Notify packet availability
    Note over Q,M: Leave the new packet queued
    M->>R: Send the committed packet
    R->>M: 3.3 s Transmission completed
    M->>R: Restore RX
    M->>Q: Pull the next packet
    M->>R: 5.5 s Transmit after a fresh observation period
```

The fixture uses the selected ANEP-87 timing and fields. Fixed background, threshold reception, first contention slot alignment, and receiver-local occupancy are model choices. The tests do not establish adaptive estimation, an on-air modem implementation or preemption. The [node module test](../../module/JanusNode_1.test) separately observes successful delivery through a 150 m vertical acoustic path with real generated application traffic.
