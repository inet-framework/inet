# Assigned satellite data sessions

The satellite assigns an association on pair A. The endpoints latch the active board and the configured retry count. They recover the original endpoints from fragment headers and deliver one complete unsigned segment. Link ID 21 allows 73 fragment payload bytes after the 15-byte header and CRC-32. Link ID 25 allows 578 and reserves 90 slots. An application segment includes its four-byte unsigned segment header.

```mermaid
sequenceDiagram
    participant Ship
    participant Satellite
    Ship->>Satellite: #20 in RAC
    Satellite->>Ship: #12 in next ASC
    Ship->>Satellite: #30 through #32 in assigned DC
    Satellite->>Ship: #13 in next ASC, mask and optional renewal
    Satellite->>Ship: #11 in ASC
    Ship->>Satellite: #21 in RAC
    Satellite->>Ship: #12 and addressed DC fragment
    Ship->>Satellite: #29 in the mapped DSCH subchannel
```

| Fixture | Observed behavior |
|---|---|
| `M20922VdeSatAllocation` | Interferes with four advertised #12 bursts. The waiting request fails once and a fresh request uses the fifth #20 and transfers its bytes. |
| `M20922VdeSatMacAccessClass` | Classes 1 and 2 distinguish actual #20 access from actual short-data access. |
| `M20922VdeSatAscContention` | Six separate ships solicit grants. A due short ACK occupies the first ASC opportunity, five disjoint grants follow, and the final requester retries. |
| `M20922VdeSatSbbTransition` | Replaces the active bulletin while the ship holds an uplink renewal. The old request is interrupted and new access succeeds on the remapped LC. |
| `M20922VdeSatUplinkSession` | Transfers lengths spanning one and multiple allocations and recovers a lost #30 after receiving later fragments. |
| `M20922VdeSatDownlinkSession` | Recovers a lost initial grant, a lost first fragment and a lost final #29. The ship sends no ACK for an unobserved grant. A continuing grant carries a scripted repeat of the delivered fragment. The ship acknowledges both the retained history and the repeat, delivers once, and accepts fresh bytes under the same ID after expiry. |
| `M20922VdeSatBroadcast` | A continuous four-grant sequence broadcasts a multi-fragment segment without #29. In separate runs, one ship's receiver is off during the final fragment or its grant. The sender emits all four grants and the final fragment, and only the other ship delivers the complete payload. |
| `M20922VdeSatRetry` | In each direction, RF interference corrupts the first fragment with the advertised retry count set to zero. The sender transmits that fragment once and reports one failure. The receiver delivers nothing. The retry-enabled downlink fixture recovers from the same first-fragment loss. |
| `M20922VdeSatUplinkAckRollover` | A 15,000-byte segment advertises bin 12 and first renews seven subframes. RF occupies positions 1–176 in the lease after the initial ACK, then idles through position 200. Positions 201–210 retransmit the ten oldest unconfirmed fragments, and the receiver delivers once. |
| `M20922VdeSatVisibilityLoss` | The satellite leaves line of sight during a transfer. The sender times out, then starts a fresh transfer when the satellite returns. |
| `M20922VdeSatModes` | Independent information-block limits, fragment capacities, and symbol durations for the fixed uplink and downlink modes. |

The retry, broadcast and downlink-session files passed on the combined
maritime release build with seed set 0. A scripted satellite reuses the
downlink ID, exercising receiver expiry and fresh delivery.
