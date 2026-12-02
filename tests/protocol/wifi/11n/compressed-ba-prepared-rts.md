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
