# Satellite random access and short data

The vessel selects complete five-slot mode-20 starts from the active board's RAC blocks. The selection interval in Message 10 counts units of 15 slots and includes offset zero. In the default map the first block supplies 35 starts. Offsets 175 and 180 select the first two starts in the next block. The co-site coordinator checks the full selected interval before RF admission. Only a submitted RF burst consumes the per-vessel rolling quota.

```mermaid
sequenceDiagram
    participant Vessel
    participant Satellite
    Vessel->>Satellite: #33 in RAC of subframe j
    Satellite->>Vessel: #34 in ASC of j+1
    Satellite->>Vessel: #14 in ASC of subframe k
    Vessel->>Satellite: #36 in RAC of k or k+1
    Satellite->>Vessel: #11 in ASC of subframe m
    Vessel-->>Satellite: #21 lost on the first attempt
    Satellite->>Vessel: #11 in the next ASC after timeout
    Vessel->>Satellite: #21 in either legal response RAC
```

| Fixture | Evidence |
|---|---|
| `M20922VdeSatRac` | Independent legal starts across RAC blocks, including the guard boundary. Four actual candidate admissions are denied before RF. A fresh request sends with a quota of one. |
| `M20922VdeSatRacLimit` | Three RF starts consume the quota. A fourth proceeds after the oldest start ages out. Graceful restart and crash during the third burst preserve the timestamp. |
| `M20922VdeSatMacVersion` | A scoped future #10 blocks RF only when the corresponding board activates. Previous settings return on fallback. A foreign #10 has no effect. |
| `M20922VdeSatPaging` | Clean response, recovery after co-channel loss of the first response, and two expired windows. Class 2 blocks #21 and permits an actual #36. |
| `M20922VdeSatShortUplink` and `M20922VdeSatShortDownlink` | Both acknowledgment variants, payload bytes, one-byte uplink and 23-byte downlink limits, ACK on the last mapped resource, late ACK, in-window NACK, and one result per submission. |
| `M20922VdeSatPriority` | Higher-priority AIS, ASM and TER commitments through the coordinator defer selected SAT starts. A later legal start reaches RF. |
| `M20922VdesOwnEquipmentReception` | Sixteen pairs of actual local RF and arriving RF under conservative and ideal isolation. The same-service satellite case uses an independent scripted downlink. |

The deadline includes the final complete response opportunity's RF duration and the maximum one-way delay. A negative acknowledgment or missing response terminates the current request and allows the next queued request to proceed. No post-RF retransmission is scheduled for short data.
