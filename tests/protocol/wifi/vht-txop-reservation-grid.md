# Protected VHT80 reservation at a TXOP boundary

The [protocol test](common/WifiVhtTxopReservationGrid.test) checks the correction introduced by [the TXOP rounding fix](https://github.com/inet-framework/inet/commit/b0f0924b17102b5a5813174c4ae13b1dbe7bf2d7). IEEE Std 802.11-2024, 9.2.5.2(b)(4), constrains the encoded Duration/ID endpoint under multiple protection. Propagation and the whole-microsecond encoding can move an advertised endpoint beyond the grant even when the predicted exchange fits in raw airtime.

An associated STA sends a burst of 60 datagrams through the AP. A multi-member VHT80 aggregate requires RTS/CTS. The AP observes the received RTS and aggregate, subtracts the configured one-way propagation from each received PPDU end, and adds the decoded Duration/ID. The test compares these advertised endpoints with the originating STA's active TXOP deadline and requires successful delivery of the burst.

```mermaid
sequenceDiagram
    participant S as Originating STA
    participant A as AP
    S->>A: Static RTS for protected VHT80 DATA
    Note over A: Check RTS Duration/ID endpoint
    A-->>S: CTS after SIFS
    Note over S: DATA uses the actual CTS arrival time
    S->>A: VHT80 A-MPDU
    Note over A: Check DATA Duration/ID endpoint
    A-->>S: Compressed Block Ack
```

| Run | TXOP limit | One-way propagation | Modeled round-trip bound |
| --- | ---: | ---: | ---: |
| 0 | 436 µs | 1.875 µs | 3.75 µs |
| 1 | 437 µs | 1.875 µs | 3.75 µs |
| 2 | 436.75 µs | 1.475 µs | 3.75 µs |

The earlier audit's transmit-completion probe observed the 436 µs case exceeding the limit by 0.75 µs before the correction. The correction checks encoded endpoints and leaves room for the DATA rounding grid to shift after the RTS. With only that correction reversed on the follow-up branch, the receiving-side test detected the aggregate advertising past the deadline in runs 0 and 2. Run 1 passed with its wider grant. All three cases pass on the corrected branch in debug and release with seed set 0.

See the [follow-up plan](../../../plan/pending/ieee80211-vht-audit-followup.md) for the test selector and commands.
