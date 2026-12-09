# Terrestrial uplink resource allocation

The vessel sends Message 90 on a RAC opportunity from the active board. The request names both original and immediate endpoints. This profile uses identical endpoint pairs, reserved priority zero, and M.2092-2 terminal capability bits. Shore responds on an ASC opportunity. Within its response horizon it processes decoded inquiries by arrival time, source ID and arrival sequence and assigns the lowest available eligible lane.

```mermaid
sequenceDiagram
    participant Ship
    participant Shore
    Ship->>Shore: Message 90 on RAC
    Shore->>Ship: Message 4 on ASC, DC and DSCH pair plus frame delay
    Note over Ship,Shore: Reserve the observed resource over frames A through A+2
    Note over Ship: A valid grant authorizes assigned data at activation frame A
```

The ship accepts only an on-window response from its intended controller. Receipt in frame F with delay d identifies activation at F+d. The observation hold starts at activation and makes the lane unavailable to other conflicting allocations for three frames. The radio permission query accepts only assigned DC opportunities in the activation frame. A later data frame requires a renewal. Shore reserves its lane only after admitting actual grant RF. The ship has no local permission from an undecoded or unsolicited grant.

| Fixture | Observed behavior |
|---|---|
| `M20922VdeTerResourceRequest.test` | Production RAC request and ASC response with delays 1, 2 and 4, valid LC pairs, exact reserved fields, and permission beginning at activation. |
| `M20922VdeTerResourceExhaustion.test` | Two submission orders and one exclusive lane. The grants use disjoint protected intervals, including pending activation. |
| `M20922VdeTerAllocationLoss.test` | The physical interferer erases actual grant RF from the vessel's receive path. An unsolicited matching grant supplies no permission. Four attempted requests end with one terminal result, and a fresh request later succeeds. |
| `M20922VdeTerResourceRelease.test` | A delayed grant becomes visible at activation and remains protected for three frames. A different vessel can use the lane after expiry. |

These fixtures exercise the request and its resource permission query. The data and DSCH renewal sequence enters with the session implementation.
