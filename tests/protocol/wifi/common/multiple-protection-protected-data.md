# Encoded reservations for DATA after a later RTS and CTS

A later RTS can fit the positive multiple-protection TXOP on its own Duration/ID grid. The CTS response can place the protected DATA on a different grid. The DATA field must preserve the RTS reservation within the configured deadline. IEEE Std 802.11-2024 clauses 9.2.5.1 and 9.2.5.2(b)(4) define the field encoding and the calculated reservation interval. Clauses 10.23.2.8 and 10.23.2.9 govern further exchanges and the TXOP limit.

In the 607 µs case, the second RTS advertises 606.75 µs. Its protected DATA PPDU ends at 542.125 µs. It needs a Duration field between 64.625 and 64.875 µs. The parent writes 65 µs and advertises 607.125 µs, while the ACK arrives at 605.5 µs. HCF now checks the predicted DATA grid before starting the optional RTS and checks the actual grid before committing the DATA. A refusal ends the grant and leaves the DATA available for fresh contention without incrementing its retry state.

## Production HCF regression

`Ieee80211HcfMultipleProtection_1.test` uses production HCF, EDCA, Tx and Rx on an 802.11a link with an observer. The following cases queue two same-AC frames and force RTS at seed 0. The test records the transmitted Duration/ID and PPDU airtime, the actual grant starts and the peer responses. It checks each holder field against the previous endpoint in its own grant and the deadline, along with delivery, retry bits and final ACK times.

| Runs | One-way propagation | Round-trip bound | Limit | Parent | Fixed |
|---|---:|---:|---:|---|---|
| 31 | 1 µs | 2 µs | 600 µs | Both protected exchanges fit exactly. | Both share the grant. |
| 47–48 | 1.6875 µs | 3.375 µs | 607 µs | Later DATA advertises 607.125 µs and fails the endpoint assertion. | The second RTS waits for a fresh grant. Both DATA arrive without retry. |
| 49 | 1.6875 µs | 3.375 µs | 608 µs | Both exchanges fit. | Both share the grant. |
| 50 | 1.375 µs | 3.375 µs | 608 µs | Later DATA advertises 608.25 µs and fails the endpoint assertion. | The second RTS receives a CTS. HCF defers DATA when that actual phase leaves no encodable field. Fresh RTS/CTS protects the second DATA. |
| 51 | 7.9375 µs | 15.875 µs | 320 µs | Each mandatory opening RTS advertises 320 µs. Its DATA advertises 320.875 µs and its ACK arrives at 319.75 µs. | Both mandatory opening exchanges retain the model's existing completion allowance. |

Runs 47 and 48 exercise Block Ack disabled and Normal Ack fallback with Block Ack enabled and no agreement. The 608 µs phase-change case uses a round-trip bound larger than the actual round trip. It verifies the additional check at DATA submission after an accepted CTS.

```mermaid
sequenceDiagram
    participant H as TXOP holder
    participant P as Peer
    H->>P: First RTS and DATA exchange
    P-->>H: ACK
    alt 607 µs and predicted DATA field cannot fit
        Note over H: End grant before the second RTS
    else Predicted DATA field fits
        H->>P: Second RTS
        P-->>H: CTS
        alt Actual phase leaves no encodable DATA field
            Note over H: End grant with the DATA still eligible
        else Aligned or slack control
            H->>P: Second DATA in the same grant
            P-->>H: ACK within the active grant
        end
    end
```

```mermaid
sequenceDiagram
    participant H as Holder with a mandatory opening exchange
    participant P as Peer
    H->>P: Opening RTS advertises 320 µs
    P-->>H: CTS
    H->>P: Opening DATA carries the model allowance
    P-->>H: ACK arrives at 319.75 µs
```

The new cases exercise the optional RTS and protected DATA admission for Normal Ack. Existing scheduling and wire fixtures exercise Basic and Compressed Block Ack and zero-limit fragmentation separately.

```sh
opp_run_module_tests --load . -p inet --no-build -m debug \
  -f 'Ieee80211HcfMultipleProtection_1[.]test$'
```
