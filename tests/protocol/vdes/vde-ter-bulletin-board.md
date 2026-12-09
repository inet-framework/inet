# Terrestrial bulletin-board discovery

A shore station with `enableTer` sends its configured lower-leg simplex map as a 117-byte bulletin-board payload. It uses Link ID 11 on its configured bulletin leg and the next four consecutive BBSC opportunities. The default first position is the last BBSC position of the frame. The first, two intermediate and final fragments carry 38, 39, 39 and one payload byte.

```mermaid
sequenceDiagram
    participant Shore
    participant Ship
    Shore->>Ship: Frame F, BBSC 2, Message 20
    Shore->>Ship: Frame F+1, BBSC 0, Message 21
    Shore->>Ship: Frame F+1, BBSC 1, Message 21
    Shore->>Ship: Frame F+1, BBSC 2, Message 22
    Ship->>Ship: Evaluate version at frame F+2 if valid
```

The ship keys partial boards by source, controller and version. Fragments must use the same leg, the expected number and the next designated opportunity. The board becomes eligible one terrestrial frame after the first frame when it is both complete and valid. Lower numerical priority wins, with start time and reception time breaking ties. Expiry revokes the active board immediately. The next terrestrial frame boundary can select a retained predecessor. The ship also checks its current position and the bulletin's mobile Tx flag.

The service-area coordinates are signed tenths of arcminutes with inclusive bounds. A west bound greater than the east bound crosses the antimeridian. The modeled authentication fields pass through as opaque bytes. For an operational shore, choose a scenario UTC epoch from 2000 onward or configure an explicit encodable bulletin start.

| Fixture | Observed behavior in OMNeT++ 6.5 debug |
|---|---|
| `M20922VdeTerTbbEncoding.test` | Independent 117-byte vector with a custom selection interval, short-data limit, service area and authentication bytes. An unsupported frame size and logical-channel repeat are rejected. |
| `M20922VdeTerTbbReception.test` | Cross-frame reception, each missing intermediate considered separately, malformed fragment count and length, unsupported map, and recovery with a new start of the same version. Real received versions exercise delayed eligibility, priority, mobile Tx disabled, immediate expiry and subsequent predecessor fallback. |
| `M20922VdeTerServiceArea.test` | Motion across the defined service edge revokes eligibility. Actual AIS RF at a scheduled shore BBSC opportunity prevents the overlapping bulletin burst. A ship's first configured ASM slot overlaps a BBSC receive window, and the broadcast uses the later disjoint slot. |

The three C9 PHY and slot-map fixtures also passed in the same debug build.
