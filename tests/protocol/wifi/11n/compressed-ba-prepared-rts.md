# RTS-protected Compressed Block Ack

`N_CompressedBaPreparedRts.test` uses production 802.11n station and AP MACs. The station sends 1,000-byte UDP datagrams with a 500 µs interval, and its 800-byte RTS threshold protects these DATA frames. The 2,500 µs positive multiple-protection grant and 1 µs one-way propagation allow one protected DATA exchange per grant. Seed 0 establishes a Compressed Block Ack agreement with the AP.

## Forecasting a queued successor

The test waits for ADDBA, observes RTS and CTS, and requires DATA after SIFS in the same grant. The AP must receive that sequence number. The second protected DATA must use the next cyclic sequence number without a retry. The Compressed Block Ack must confirm receipt of the second DATA.

```mermaid
sequenceDiagram
    participant S as Station with queued QoS DATA
    participant A as Access point
    A-->>S: ADDBA response
    loop Two protected DATA frames
        S->>A: RTS
        A-->>S: CTS
        S->>A: DATA after SIFS
    end
    S->>A: Compressed BAR
    A-->>S: Compressed Block Ack confirms DATA
```

In the matched debug run on the parent, HCF aborts at 1.002702 s before sending the prepared RTS. The next queued MSDU has no assigned sequence number, and the ACK policy tries to check it against the agreement window. The fix projects the number on a scratch copy. A prepared DATA frame still awaiting commitment consumes one number in its own peer and TID space. An in-progress frame already carries its assigned number. The fixed run passes the DATA sequence and feedback assertions. The projection leaves queue ownership and live sequence assignment with the DATA service.

IEEE Std 802.11-2024, 9.2.5.2(b) gives the pending-exchange Duration/ID bounds. The speculative sequence number is a model input to the existing agreement check.

## Completing the opening exchange after a late CTS

Runs 1 and 2 use 10 µs one-way propagation and a 3 ms datagram interval. Each checks that the first Block Ack DATA after ADDBA follows CTS by SIFS in the original grant and reaches the AP. The 2,500 µs limit is the same as in run 0.

| Run | Configured round-trip bound | Required result |
|---|---:|---|
| 1 | 0 µs | Complete the opening DATA exchange inside the grant. |
| 2 | 20 µs | Complete the exchange inside the grant and the reservation advertised by RTS. |

```mermaid
sequenceDiagram
    participant S as Station starting a grant
    participant A as Access point
    S->>A: RTS
    A-->>S: CTS after 20 µs of combined propagation
    S->>A: Prepared DATA after SIFS in the same grant
    Note over S,A: With the configured bound the RTS covers the DATA PPDU
```

In the matched runs against the sequence-number fix, CTS arrives but the holder refuses the opening DATA. The old guard treats it as an additional exchange after RTS/CTS. The holder has enough TXOP time and too little TXNAV for that second admission check. IEEE Std 802.11-2024, 10.23.2.8 checks TXNAV before starting an additional frame exchange sequence. The fix classifies DATA after the opening CTS as part of the opening exchange. Forecast and admission also include the configured propagation bound for each outstanding CTS or immediate ACK. A zero bound retains nominal response timing.

## Preserving the reservation after an earlier CTS

Runs 3 and 4 use a 1,584 µs TXOP limit and 1 µs one-way propagation. The DATA PPDU ends at 1,572 µs after grant start in both runs.

| Run | Configured round-trip bound | Reservation advertised by the opening RTS | Outcome |
|---|---:|---:|---|
| 3 | 2 µs | 1,572 µs | DATA follows CTS by SIFS and reaches the AP on both revisions. |
| 4 | 20 µs | 1,590 µs | The parent aborts after CTS with an empty duration interval. The fixed DATA preserves the 1,590 µs endpoint and reaches the AP in the opening grant. |

The longer bound puts the advertised endpoint 6 µs past the nominal deadline. CTS arrives early enough that the remaining DATA itself fits within the nominal limit. DATA finishes the exchange covered by the opening RTS. Later exchanges still use the nominal deadline.

The later VHT80 aggregate deadline check also reached the single-MPDU path and rejected run 4 after CTS. The STA had already advertised the endpoint and the DATA itself still fit. Admission now lets that single MPDU finish the opening exchange under the existing reservation. The tighter checks continue to apply to an aggregate or a later exchange. No assertion in the five-run fixture changes.
