# Encoded reservations for direct DATA continuations

HCF can have enough time to send DATA and receive its ACK within a positive multiple-protection TXOP even when no whole-microsecond Duration/ID value can preserve the previous reservation within the deadline. The continuation must have enough time for the exchange and a representable reservation. IEEE Std 802.11-2024 clauses 9.2.5.1 and 9.2.5.2(b)(4) define the field encoding and the calculated reservation interval. Clauses 10.23.2.8 and 10.23.2.9 govern further exchanges and the TXOP limit.

In the 352 µs module case, the first DATA reserves through 352 µs. At 3.875 µs one-way propagation, the next DATA PPDU ends at 283.75 µs. Both raw field bounds are 68.25 µs. The parent writes 69 µs and advertises 352.75 µs, while the ACK arrives at 351.5 µs. HCF now checks the encoded minimum before committing the direct DATA. A refusal ends the grant and leaves the frame available for fresh contention without a retry. The same check applies to Normal Ack fallback without an agreement.

## Associated station-to-AP wire test

`WifiMultipleProtectionNormalFallback.test` uses an associated 802.11a station and AP in Cmdenv, with 6 Mbit/s DATA and ACKs and seed 0. The station sends three UDP datagrams. The first starts a grant before the next two are queued. The test observes the station's outgoing DATA, the AP's reception of each matching sequence number, and the returning ACK. Each DATA must use Normal Ack without the retry bit, preserve the advertised endpoint within its own grant, and finish its ACK by its deadline. Each timing setting is run with Block Ack enabled and disabled.

| Runs | One-way propagation | Limit | Parent | Fixed |
|---|---:|---:|---|---|
| 0–1 | 0.500001 µs | 384 µs | The first DATA uses its own grant and the queued pair shares another. | The same grant sequence passes. |
| 2–3 | 4 µs | 384 µs | The queued pair fits at the exact encoded deadline. | The same grant sequence passes. |
| 4–5 | 3.875 µs | 384 µs | The pair shares a grant. Its second DATA advertises 384.75 µs and fails the encoded deadline assertion. | The second member of the pair uses a fresh grant. All three exchanges pass. |
| 6–7 | 3.875 µs | 416 µs | The queued pair fits with slack. | The same grant sequence passes. |

```mermaid
sequenceDiagram
    participant S as 802.11a station
    participant A as AP
    S->>A: First DATA in its own grant
    A-->>S: ACK
    S->>A: Next DATA in grant 2
    A-->>S: ACK
    alt Tight off-grid case
        Note over S: No legal Duration/ID for the final DATA in grant 2
        S->>A: Final DATA after fresh contention
    else Original, aligned or slack control
        S->>A: Final DATA after SIFS in grant 2
    end
    A-->>S: ACK inside the final DATA's grant
```

## HCF module regression

`Ieee80211HcfMultipleProtection_1.test` runs 43–46 with three same-AC frames initially ready, seed 0, and a matched round-trip allowance. Both the 352 µs aligned case and the 384 µs slack case keep two DATA in the first grant. The 352 µs off-grid case fails the encoded endpoint assertion on the parent with Block Ack enabled and disabled. On the fixed model each DATA uses a fresh grant. The tests check physical transmission records, peer delivery, retries and final ACK times.

```mermaid
flowchart LR
    Q[Queue three 802.11a DATA frames] --> A[Send first DATA and receive ACK]
    A --> G{Next encoded reservation fits}
    G -->|Aligned or slack| T[Second DATA in the first grant]
    G -->|Tight off-grid| F[Second DATA after fresh contention]
    T --> V[Check fields and ACK deadlines]
    F --> V
```

The new wire and module cases use direct DATA without RTS and cover both Normal Ack selection paths. Earlier module cases cover RTS. The existing reservation wire test covers fragmented DATA.

```sh
opp_run_module_tests --load . -p inet --no-build -m debug \
  -f 'Ieee80211HcfMultipleProtection_1[.]test$'
opp_run_protocol_tests --load . -p inet --no-build -m debug -w '^tests/protocol/wifi$' \
  -f 'WifiMultipleProtectionNormalFallback[.]test$'
```
