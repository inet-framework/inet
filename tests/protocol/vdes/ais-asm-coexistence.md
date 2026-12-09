# AIS and ASM coexistence

The integrated radio ports share the vessel's mobility, UTC epoch and transmission coordinator. The coordinator grants a half-open RF interval before either MAC hands a packet to its radio. A granted interval survives a node crash until its RF end. Each receiving radio checks its local coordinator for overlap with the wanted reception.

```mermaid
sequenceDiagram
    participant MAC
    participant Coordinator
    participant Radio
    MAC->>Coordinator: Request RF interval
    alt Interval admitted
        Coordinator-->>MAC: Grant
        MAC->>MAC: Commit announcement and access state
        MAC->>Radio: Start RF
    else Conflicting commitment
        Coordinator-->>MAC: Deny
        MAC->>MAC: Reconsider access
    end
```

| Fixture | Observed behavior |
|---|---|
| `M20922VdesAisAsmCandidateRules.test` | A decoded AIS timeout-zero announcement excludes the announced slot. An ordinary other-band observation changes the ASM candidate tier. |
| `M20922VdesAisAsmPriority.test` | A production AIS transmission occupies the contested interval. A fixture ASM claimant obtains a later disjoint interval. |
| `M20922VdesLateAisCommitment.test` | A production AIS request that reaches admission during an already committed fixture ASM transmission is denied. |
| `M20922VdesOwnEquipmentReception.test` | Production local AIS RF overlaps an arrival from the remote ASM service. The integrated receiver reports the co-site drop. |
| `M20922VdesAisAsmNoise.test` | The shared medium integrates one noise density over the 25 kHz and 16 kHz listening bands in both start orders. |
| `M20922VdesAisAsmRestart.test` | Crash and restart during production AIS RF preserve its RF interval for a subsequent admission check. |
| `M20922VdesAisAdmissionState.test` | A fixture admission hook denies the first production AIS transmission. A later permitted report reaches RF. |

OMNeT++ 6.5 debug verification passed 16 VDES and 57 AIS protocol test files. The table records the exercised cases. The additional variant coverage listed in the plan remains open.
