# ASM MITDMA broadcast

`AsmSocket::scheduledBroadcast()` submits one finite broadcast by default. The sender enters through one-slot RATDMA and sends any continuation on the same ASM channel. Each continuation uses the smallest legal mode for its remaining bytes, up to three slots. The sender chooses eligible future starts and advertises up to three differential offsets. Existing advertised opportunities remain assigned to that chain. A continuation that cannot be sent ends the request. The transmitted spans still count toward quiet time and the rolling allowance.

```mermaid
sequenceDiagram
    participant Sender
    participant Peer
    Sender->>Peer: Slot 100, announce +30, +50, +74
    Sender->>Peer: Slot 130, announce +50, +74, +26
    Sender->>Peer: Continue in slots 180, 254 and 280
    Peer->>Peer: Deliver after all blocks in the UTC frame
```

For a recurring stream, configure `periodicIntervalSlots` and set `recurring` per submission. Each accepted submission carries one occurrence. The first uses RATDMA. A subsequent occurrence can use the one-slot reservation if a request is queued at the reserved time. The interval occupies the combined first and second increment fields. If the scheduled opportunity has no queued occurrence, it expires without RF.

The functional PHY includes the Link ID prefix and independent information-block and RF lengths. M.2092-2 Tables 7 and 27 give these capacities. The information bytes include the CRC but exclude the Link ID prefix. Application bits include the 16-bit identifier in block zero.

| Link ID | Slots | Symbols | Information bytes | Application bits in Message 1 |
|---|---:|---:|---:|---:|
| 1 | 1 | 248 | 48 | 256 |
| 2 | 2 | 504 | 112 | 768 |
| 3 | 3 | 760 | 176 | 1280 |
| 5 | 1 | 248 | 36 | 160 |
| 6 | 2 | 504 | 84 | 544 |
| 7 | 3 | 760 | 132 | 928 |

| Fixture | Observed behavior |
|---|---|
| `M20922AsmMitdmaEncoding.test` | Independent vectors match the two sets of differential increments in the diagram. Bounds include increments 20 and 255, spans 1 and 3, and rejection of increment 19. |
| `M20922AsmFrameEncoding.test` | Independent vectors validate capacities, padding and CRC for Link IDs 2, 3, 6 and 7. |
| `M20922AsmPhyTiming.test` | Production radio emits the exact Table 7 RF duration and receives the full-capacity block in the new coded and uncoded modes. |
| `M20922AsmMitdmaChain.test` | Coded and uncoded transfers share one channel per chain. Decoded announcements match later RF, and the receiving socket delivers the original bytes once. An oversized request is rejected before RF. |
| `M20922AsmMitdmaPeriodic.test` | One on-air reservation spans a single slot across the UTC boundary. The queued occurrence uses that slot and an unserved follow-up expires. |
| `M20922AsmMitdmaExpiry.test` | A decoded three-slot reservation is visible to the peer. The continuation loses CRC validation. The same ID can carry different data in the following frame. |
| `M20922AsmMitdmaInterrupted.test` | New RF occupies an announced continuation. The sender reports interruption and follows the actual transmitted slot's quiet time before the next request. |
| `M20922VdesLateAisCommitment.test` | A scripted AIS report reaches the real admission point during a production multi-slot ASM burst. The local coordinator reports one conflict, and AIS transmits at the next scripted opportunity after the burst. |

OMNeT++ 6.5 debug passed 24 VDES and 57 AIS protocol test files. The focused fixtures use threshold reception. The Class A migration/retirement variant and the isolated tier 3 comparison remain open.
