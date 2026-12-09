# Reliable terrestrial uplink sessions

The application submits a single unsigned segment through `VdeSocket::sendSegment`. Its four-byte segment header carries the type, 14-bit transaction sequence and 16-bit application length. Link ID 17 leaves 215 bytes per fragment after the message header and block CRC. A 65,535-byte payload therefore uses 305 fragments. Each frame has its own count and positions. The wire fragment number is the low eight bits of the segment ordinal. Transmit history records the ordinal and the actual RF outcome for each announced position.

```mermaid
sequenceDiagram
    participant Ship
    participant Shore
    Ship->>Shore: Message 90 on RAC
    Shore->>Ship: Message 4 on ASC
    Note over Ship,Shore: Grant activates at the decoded absolute frame
    Ship->>Shore: Messages 74, 75 and 76 on assigned DC
    Shore->>Ship: Message 13 and 4 in one assigned DSCH block
    Ship->>Shore: Selective retry and new fragments in renewed frame
    Shore->>Ship: Final Message 13 on assigned DSCH
```

The receiver reports a missing first position with bit 0. If only position ten is missing, its mask is `0x0200`. One message CRC covers the entire compound information block, including its type-81 padding. The receiver can use a surviving middle or end header to establish the count. It sends no acknowledgment if every header in the row is lost. If its next acknowledgment covers that row, it uses `0x3fff`.

The transmitter applies the three masks to its saved frame positions. A decoded renewal permits data RF in its activation frame. Each of the next three frames remains protected after actual use for resource observation. The transmit session independently counts three absolute frames from the first missed acknowledgment. It accepts a matching response through the applicable arrival margin. A final lost acknowledgment can therefore leave one delivered segment at shore and one failed send result at the vessel. An explicit EDN of 3 ends an incomplete transfer. An acknowledgment missing its required renewal ends it at the current DSCH receive deadline.

| Fixture | What it checks |
|---|---|
| `M20922VdeTerFragmentation.test` | 211, 212, 500 and 65,535 bytes through the allocated RF path. The maximum-length case loses ordinal 255 while wire values zero and one arrive, then recovers 255. Every completed payload is compared byte for byte. A 65,536-byte request is rejected. |
| `M20922VdeTerFragmentLoss.test` | First, middle and last fragment interference, actual NACK and grant in the same DSCH, complete loss of a frame, retry exhaustion, and an AIS transmission introduced after the frame count was announced. |
| `M20922VdeTerAckLoss.test` | Radio loss of a final acknowledgment and of a compound acknowledgment/grant. Independently removes either constituent between successful radio reception and MAC processing. Verifies recovery from an older mask, three successive missed acknowledgments, missing-renewal failure and successful fresh access. |
| `M20922VdeTerSessionConcurrency.test` | Overlapping frames from two vessels on different logical channels with independent payloads and terminal results. |
| `M20922VdeTerSessionLifecycle.test` | Shuts down or crashes a vessel after actual data RF and restarts it. The incomplete segment expires at the peer and a new request delivers independently. |

The fixtures still need the exact known-AIS reductions from 14 positions to 13 and to one, a ship receiving a competing active grant during its own session, and a later historical `0x3fff` observation after an entirely lost row with a separately issued later grant.
