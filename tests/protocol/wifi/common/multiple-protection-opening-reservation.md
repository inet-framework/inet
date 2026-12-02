# Forecasting an encodable multiple-protection reservation

HCF may reserve airtime for a second exchange on its opening RTS. Each later holder frame must preserve the reservation in whole microseconds on the grid set by the end of its own PPDU. Raw airtime can fit even when the sequence of encoded fields cannot preserve the endpoint within the TXOP limit. HCF now checks the predicted holder PPDU ends before including the successor. The later RTS and DATA submission checks still use the timing available at transmission. IEEE Std 802.11-2024 clauses 9.2.5.1 and 9.2.5.2(b) specify the field encoding and the reservation interval.

## Production-path test

`Ieee80211HcfMultipleProtection_1.test` queues two 26-byte QoS payloads in the same access category on an 802.11a link. It forces RTS and uses seed 0. The test records the actual grant starts, holder PPDU airtime and Duration/ID, peer responses and receiver delivery. The bounded cases use the actual ACK and CTS round-trip propagation as the configured bound. The sender's contention window is zero, so the next grant starts one 34 µs AIFS after its reservation expires.

| Runs | Limit | One-way propagation | Parent opening DATA endpoint | Fixed opening DATA endpoint | Parent and fixed next grant start |
|---|---:|---:|---:|---:|---:|
| 47–48, Normal Ack with Block Ack disabled and Normal Ack fallback | 607 µs | 1.6875 µs | 606.375 µs | 295.375 µs | 640.375 µs → 329.375 µs |
| 52, Normal Ack with Block Ack disabled | 608 µs | 1.9375 µs | 608.875 µs | 296.875 µs | 642.875 µs → 330.875 µs |

Times are relative to the first grant start. At 607 µs the parent already refuses the second RTS, yet its opening reservation leaves 311.625 µs of TXNAV after the first ACK. The fixed reservation leaves 0.625 µs. At 608 µs the first ACK arrives at 295.75 µs. The parent leaves 313.125 µs of TXNAV and the fix leaves 1.125 µs. The fixture checks the encoded deadline, less than two microseconds of first-exchange rounding, one AIFS before the next grant, both deliveries and the absence of retries.

```mermaid
sequenceDiagram
    participant H as TXOP holder with two queued MSDUs
    participant P as Peer
    Note over H: Candidate exchange fits in raw airtime
    alt Parent forecast checks opening RTS grid
        H->>P: RTS reserves two exchanges
        P-->>H: CTS
        H->>P: Opening DATA carries long reservation
        P-->>H: ACK
        Note over H: Second RTS cannot start within the grant
        Note over H: Wait through unused TXNAV and one AIFS
    else Forecast checks each predicted holder frame
        H->>P: RTS reserves just the opening exchange
        P-->>H: CTS
        H->>P: Opening DATA preserves the short reservation
        P-->>H: ACK
        Note over H: Wait through field rounding and one AIFS
    end
    H->>P: Fresh RTS for second DATA
```

**Aligned control, run 31.** At 600 µs and 1 µs one-way propagation, each encoded reservation fits and the final ACK arrives at 600 µs on both revisions.

```mermaid
sequenceDiagram
    participant H as Holder with a 600 µs grant
    participant P as Peer at 1 µs propagation
    H->>P: First protected DATA
    P-->>H: ACK
    H->>P: Second protected DATA in the same grant
    P-->>H: ACK arrives at 600 µs
```

**Slack control, run 49.** At 608 µs and 1.6875 µs one-way propagation, the last DATA advertises 607.125 µs and both exchanges share one grant on both revisions.

```mermaid
sequenceDiagram
    participant H as Holder with a 608 µs grant
    participant P as Peer at 1.6875 µs propagation
    H->>P: First protected DATA
    P-->>H: ACK
    H->>P: Second protected DATA advertises 607.125 µs
    P-->>H: ACK in the same grant
```

Runs 50 and 51 retain the [observed CTS phase and mandatory opening controls](multiple-protection-protected-data.md#production-hcf-regression). The predicted phase fits in run 50, then the actual CTS phase causes DATA to defer. In run 51 the model completes the one mandatory opening exchange with its existing rounding allowance.

```sh
opp_run_module_tests --load . -p inet --no-build -m debug \
  -f 'Ieee80211HcfMultipleProtection_1[.]test$'
```
