# Terrestrial VDE PHY and slot maps

The PHY fixture exercises a TBB start fragment (#20) and unacknowledged short data (#93) through the terrestrial MAC and scalar radio. It compares the bytes observed at the transmitter and at the receiving MAC, including validation of the real RF band indicated by the receiver.

| Link ID | Use | Bandwidth | Symbols / symbol rate | Information bytes including CRC | Example body / padding |
|---|---|---:|---|---:|---|
| 11 | BBSC | 25 kHz | 496 / 19,200 s⁻¹ | 54 | 16 bytes / 34 bytes |
| 17 | Lower-leg short data | 100 kHz | 1,984 / 76,800 s⁻¹ | 234 | 15 bytes / 215 bytes |

Both occupy 25.8333 ms within one physical slot. The logical Link ID prefix precedes the CRC-covered information. The two example vectors use the M.2092-2 single-byte padding message (81), repeated to fill the information block before its four-byte CRC. The independent CRC values are `9f054d65` for the TBB start and `7419c799` for short data.

```mermaid
flowchart LR
    A["Table 42 or 41 fields"] --> B["Message bytes and type 81 padding"]
    B --> C["Append CRC and prefix Link ID"]
    C --> D["Transmit for the mode's symbol interval"]
    D --> E["Validate received band, Link ID and CRC"]
```

In the 15-hexslot profile, consecutive physical slots rotate among TDMA lanes 0–5. The default lower leg repeats the map in Figure 27. The default upper leg uses Figure 28. The controlled simplex advertisement reserves part of lower-lane 0 for shore announcements.

| Map | Lane 0, positions 0–2 | Lane 0, positions 3–14 | Lanes 1–5 |
|---|---|---|---|
| Default lower | BBSC LC 0 | RAC LC 1 | DC for positions 0–13, then DSCH |
| Default upper | BBSC LC 12 | Alternating RAC LC 13 and ASC LC 14 | DC for positions 0–13, then DSCH |
| Controlled lower simplex | BBSC LC 0 | RAC LC 1 through position 8, then ASC LC 2 | DC for positions 0–13, then DSCH |

Radio Regulations 2024 Appendix 18 identifies channel 1024 at 157.200 MHz and channel 2024 at 161.800 MHz. These are the lower and upper BBSC frequencies. M.2092-2 §A4-4.13 lists the same correspondence in its mobile listening instruction. Its preceding sentence reverses the order of the channel numbers. The 100 kHz data-channel centers come from §A4-4.14 and are 157.2375 MHz and 161.8375 MHz.

| Fixture | Check |
|---|---|
| `M20922VdeTerPhyTiming.test` | Both BBSC frequencies, the lower data leg, exact mode RF durations, independent serialized vectors and a rejected oversized start fragment. |
| `M20922VdeTerSlotMap.test` | Each position in all three maps, including cyclic frame rollover. |
| `M20922VdeTerPhyReception.test` | Disjoint BBSC reception, equal-power co-channel loss, later recovery, and a valid frame on an illegal BBSC frequency excluded at ingress. |
