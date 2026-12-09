# ASM fixed and designated access

The local ASM MAC uses the station's `fixedSchedule` to decide when it may use fixed access. A shore station can advertise that schedule with Message 7. A received advertisement only excludes remote access opportunities. The scenario supplies a mobile's designation directly.

```xml
<schedule firstFrame="0" endFrame="2">
    <advertisement channel="1" slot="300" timeout="1"/>
    <block channel="2" slot="400" span="2" incrementCode="0"/>
</schedule>
```

`firstFrame` and `endFrame` are UTC minutes since the POSIX epoch, with an inclusive start and exclusive end. The defaults are frame zero and no expiration. A block's `slot` is its phase within a UTC frame. Channels 1 and 2 mean ASM1 and ASM2. Each block gives one or more consecutive one-slot opportunities. The default `span` is one. `incrementCode` follows M.2092-2 Table 33, with zero repeating the block once per minute. Configure the schedule against the node's `utcEpochSeconds`. A mobile supplies the same block format and omits the shore-only advertisement element.

The model resolves fixed opportunities against quiet time, actual-RF allowance for a mobile, and AIS equipment admission. A submission can set `requireDesignatedAccess` to require an applicable local schedule. Ordinary Message 2 submissions with no applicable schedule enter RATDMA. Message 0 uses RATDMA.

```mermaid
sequenceDiagram
    participant Shore
    participant Mobile AIS
    participant Mobile ASM
    Shore->>Mobile AIS: AIS Message 4 carrying MMSI and position
    Shore->>Mobile ASM: ASM Message 7 in Link ID 5
    Mobile ASM->>Mobile AIS: Query matching base position
    Mobile ASM->>Mobile ASM: Exclude accepted blocks through their timeout
    Shore->>Mobile ASM: Transmit Message 2 in a configured opportunity
```

A Message 4 received after Message 7 can qualify the pending reservation if its own expiry has not passed. The two messages must carry the same source ID and the AIS position must be within 120 nautical miles. The receiver derives each block from the Message 7 arrival slot, relative offset, span, repetition increment and timeout. It applies the exclusion across its available ASM channels, including candidate tiers that permit ordinary occupancy on another ASM channel. Timeouts here are whole minutes measured from the management reception slot. Shore advertisements refresh matching block phases.

The Message 7 wire fixture uses an independent Table 33 vector. Link ID 5 carries a 32-byte message body and four bytes of CRC-32/MPEG-2. The 256 information bits contain a 45-bit header, eight 26-bit block records and three spare bits. The prefix represents the decoded Link ID. The 248-symbol RF occupation lasts 25.8333 ms at 9600 symbols per second.

| Fixture | Observed behavior |
|---|---|
| `M20922AsmFatdma.test` | Actual shore RF carries the management frame and fixed shore broadcast. At the mobile, the reservation spans two slots, expires or refreshes as configured, and requires a nearby base position. The independent wire case also rejects a reserved increment with a valid CRC. |
| `M20922AsmDesignatedAccess.test` | A designated broadcast sends in its assigned slot. The expired designation produces no RF. |
| `M20922AsmShoreRandomAccess.test` | A shore station without a fixed schedule uses autonomous access on clear and reserved maps and avoids the other station's decoded AIS Message 20 blocks. |

The fixture does not yet isolate the missing-Message-4 and candidate tier 3 comparisons requested by the plan.
